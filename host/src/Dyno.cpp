// host/src/Dyno.cpp: the dyno runner (Dyno.h).
#include "tee/Dyno.h"

#include "tee/Timeline.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace tee
{
    namespace
    {
        constexpr double kPi = 3.14159265358979323846;
        constexpr int kModeDynoEngine = 2;
        constexpr int kModeDynoChassis = 3;

        std::uint64_t mix(std::uint64_t h, double v)
        {
            std::uint64_t bits = 0;
            std::memcpy(&bits, &v, sizeof bits);
            h ^= bits + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
            return h;
        }

        std::uint64_t mix(std::uint64_t h, const std::string& s)
        {
            for (const char c : s)
                h = (h ^ static_cast<unsigned char>(c)) * 1099511628211ull;
            return h;
        }
        // Whether the program says this build has a part with hysteresis (tel.engine.hysteresis: a two-stage cam's
        // switch today), read off a second of a host of its own: the key on and the absorber at `from`, as the run starts
        // (the valvetrain takes its Spec once the engine turns; at rest it says 0). The run's own host is untouched, so a
        // build without one runs bit for bit as before. False with a program that does not say
        // What the steps' approach needs to know of the engine before its timeline is planned, from a second of it
        // on the dyno: whether a part with hysteresis is fitted (tel.engine.hysteresis), and the speed its limiter
        // cuts at (tel.engine.redline: the layout's, moved by the dials; 0 where the program has no such field).
        struct Probe
        {
            bool hysteresis = false;
            double redline = 0.0;   // rad/s
        };

        Probe probeEngine(const std::shared_ptr<Sim>& sim, const Build& build, const LoadOptions& load, double from,
                          int mode)
        {
            Probe result;
            const bool hasH = sim->fields().find("tel.engine.hysteresis") != nullptr;
            const bool hasR = sim->fields().find("tel.engine.redline") != nullptr;
            if (!hasH && !hasR)
                return result;
            SimHost probe;
            std::string error;
            if (!probe.attach(sim, load, error))
                return result;
            Build copy(sim->fields());
            std::vector<std::string> warnings;
            if (!copy.load(build.save(), BuildPart::Whole, warnings, error))
                return result;
            copy.attach(&probe);
            Timeline t;
            t.rate = load.sampleRate;
            t.block = load.maxBlock;
            const auto at = [&](double time, const char* name, double value) {
                t.events.push_back({time, TimelineEvent::Kind::Control, name, value, {}, 0.0});
            };
            at(0.0, "mode", mode);
            at(0.0, "dynoSpeed", from);
            at(0.0, "dynoRate", 0.0);
            at(0.0, "ignition", 1);
            at(0.25, "ignition", 2);
            t.seconds = 1.0;
            t.sort();
            RunOptions options;
            options.keepAudio = false;
            if (hasH)
                options.telemetry.push_back("engine.hysteresis");
            if (hasR)
                options.telemetry.push_back("engine.redline");
            RunResult run;
            const bool ran = runTimeline(probe, copy, t, options, run, error);
            copy.attach(nullptr);
            if (!ran || run.rowCount() == 0)
                return result;
            const int c = hasH ? run.column("engine.hysteresis") : -1;
            for (std::size_t r = 0; c >= 0 && r < run.rowCount(); ++r)
                if (run.at(r, static_cast<std::size_t>(c)) >= 0.5)
                    result.hysteresis = true;
            const int rc = hasR ? run.column("engine.redline") : -1;
            if (rc >= 0)
                result.redline = run.at(run.rowCount() - 1, static_cast<std::size_t>(rc));
            return result;
        }
    } // namespace

    std::uint64_t DynoPlan::hash() const
    {
        std::uint64_t h = 1469598103934665603ull;
        for (const double v : {chassis ? 1.0 : 0.0, from, to, rate, spacing, settle, measure, pedal, warmup, sampleRate,
                               static_cast<double>(block), warm ? 1.0 : 0.0, settleExhaust ? 1.0 : 0.0, upward ? 1.0 : 0.0,
                               shaftDrift, shaftMostSeconds})
            h = mix(h, v);
        for (const double s : steps)
            h = mix(h, s);
        h = mix(h, torque);
        for (const std::string& f : fields)
            h = mix(h, f);
        return h;
    }

    double DynoPlan::warmupFor(const Build& build) const
    {
        if (warmup >= 0.0)
            return warmup;
        const bool turbo = build.fieldOf("boost.kind") >= 0 && build.get("boost.kind") != 0.0;
        const bool diesel = build.fieldOf("fuel.kind") >= 0 && build.get("fuel.kind") != 0.0;
        return turbo || diesel ? 8.0 : 2.0;
    }

    std::string DynoCurve::csv() const
    {
        std::string out = "speed_rad_s,rpm,torque_N_m,power_kW";
        for (const std::string& f : fields)
            out += "," + f;
        out += "\n";
        char buffer[64];
        for (const DynoPoint& p : points)
        {
            std::snprintf(buffer, sizeof buffer, "%.9g,%.9g,%.9g,%.9g", p.speed, p.speed * 60.0 / (2.0 * kPi), p.torque,
                          p.power / 1000.0);
            out += buffer;
            for (const double v : p.fields)
            {
                std::snprintf(buffer, sizeof buffer, ",%.9g", v);
                out += buffer;
            }
            out += "\n";
        }
        return out;
    }

    std::string DynoCurve::chart(int width, int height) const
    {
        if (points.empty() || width < 8 || height < 4)
            return "(no points)\n";
        double rpmLo = 1e300, rpmHi = -1e300, tMax = 1e-9, pMax = 1e-9;
        for (const DynoPoint& p : points)
        {
            const double rpm = p.speed * 60.0 / (2.0 * kPi);
            rpmLo = std::min(rpmLo, rpm);
            rpmHi = std::max(rpmHi, rpm);
            tMax = std::max(tMax, p.torque);
            pMax = std::max(pMax, p.power / 1000.0);
        }
        std::vector<std::string> rows(static_cast<std::size_t>(height), std::string(static_cast<std::size_t>(width), ' '));
        for (const DynoPoint& p : points)
        {
            const double rpm = p.speed * 60.0 / (2.0 * kPi);
            const int x = rpmHi > rpmLo ? static_cast<int>(std::lround((rpm - rpmLo) / (rpmHi - rpmLo) * (width - 1))) : 0;
            const auto put = [&](double v, double top, char mark) {
                const int y = static_cast<int>(std::lround(std::clamp(v / top, 0.0, 1.0) * (height - 1)));
                char& c = rows[static_cast<std::size_t>(height - 1 - y)][static_cast<std::size_t>(x)];
                c = (c == ' ' || c == mark) ? mark : '*';
            };
            put(p.torque, tMax, 'T');
            put(p.power / 1000.0, pMax, 'P');
        }
        char buffer[160];
        std::string out;
        std::snprintf(buffer, sizeof buffer, "T torque (top %.0f N m)   P power (top %.1f kW)\n", tMax, pMax);
        out += buffer;
        for (const std::string& r : rows)
            out += "|" + r + "\n";
        out += "+" + std::string(static_cast<std::size_t>(width), '-') + "\n";
        std::snprintf(buffer, sizeof buffer, " %.0f rpm%*s%.0f rpm\n", rpmLo, std::max(1, width - 16), "", rpmHi);
        out += buffer;
        return out;
    }

    bool runDyno(const std::shared_ptr<Sim>& sim, const Build& build, const DynoPlan& plan, DynoCurve& curve,
                 std::string& error, const std::function<void(double)>& progress, const std::atomic<bool>* cancel)
    {
        curve = DynoCurve{};
        curve.fields = plan.fields;
        curve.key = build.hash() ^ (plan.hash() * 31u);
        const Fields& fields = sim->fields();
        const FieldInfo* torque = nullptr;
        std::size_t torqueAt = 0;
        const FieldInfo* speed = fields.find("tel.engine.speed");
        std::string why;
        if (speed == nullptr || !telemetryElement(fields, plan.torque, torque, torqueAt, why))
        {
            error = "the dyno reads tel.engine.speed and tel." + plan.torque + ", and the program lacks "
                    + std::string(speed == nullptr ? "the first" : "the second (" + why + ")");
            return false;
        }
        // more telemetry at each point: a field or an element of one ("car.wheelSlip[2]")
        std::vector<const FieldInfo*> extra;
        std::vector<std::size_t> extraAt;
        for (const std::string& f : plan.fields)
        {
            const FieldInfo* info = nullptr;
            std::size_t at = 0;
            if (!telemetryElement(fields, f, info, at, why))
            {
                error = "the dyno is asked for tel." + f + ": " + why;
                return false;
            }
            extra.push_back(info);
            extraAt.push_back(at);
        }

        LoadOptions load;
        load.sim = sim->options();
        load.sampleRate = plan.sampleRate;
        load.maxBlock = std::max(plan.block, 16);
        load.worker = false;
        if (plan.warm)
            load.hold = warmEngine();
        // (asked before the run's host exists: a program compiled with the checks plays for one host at a time)
        const Probe probed = plan.steps.empty()
                                 ? Probe{}
                                 : probeEngine(sim, build, load, plan.from,
                                               plan.chassis ? kModeDynoChassis : kModeDynoEngine);
        const bool hysteresis = probed.hysteresis;
        // A step near the cut (within DynoPlan::cutApproachRpm, 300, of the redline) is reached as the predictor's top point is, from close
        // below: a big step up in the set speed overshoots (a PI's zero: some 13.5 % of the step) into the cut, and the
        // limiter's hysteresis then holds it there (VER, 21 Dec: the V12 at 8800 rpm, its redline 8900, stepped from the
        // warm-up's 150 rad/s read -204 N m, the cut's, where the predictor reads 635 unlimited; the twin-turbo six
        // and the rally five at 6900 likewise). So such a step is let down to 200 rpm under it, or the step before
        // where that is lower, and ramped up into it at the predictor's 100 rad/s^2. Where the cut still holds it, the
        // mark says so (DynoPoint::limited). A step further from the cut is set as before, bit for bit.
        constexpr double kRpm = 3.14159265358979323846 / 30.0;
        const auto nearCut = [&](double s) {
            return probed.redline > 0.0 && plan.cutApproachRpm > 0.0 && s >= probed.redline - plan.cutApproachRpm * kRpm;
        };
        const auto cutLow = [&](double s, double previous) { return std::min(s - 200.0 * kRpm, previous); };
        SimHost host;
        if (!host.attach(sim, load, error))
            return false;
        Build copy(fields);
        {
            std::vector<std::string> warnings;
            if (!copy.load(build.save(), BuildPart::Whole, warnings, error))
                return false;
        }
        copy.attach(&host);

        // the timeline: start on the dyno at `from`, warm up, then sweep or step
        Timeline t;
        t.rate = plan.sampleRate;
        t.block = plan.block;
        const int mode = plan.chassis ? kModeDynoChassis : kModeDynoEngine;
        const auto at = [&](double time, const char* name, double value) {
            t.events.push_back({time, TimelineEvent::Kind::Control, name, value, {}, 0.0});
        };
        at(0.0, "mode", mode);
        at(0.0, "dynoSpeed", plan.from);
        at(0.0, "dynoRate", 0.0);
        // the key as a person turns it: on, then start a moment later (an ECU with a key's state machine, a diesel
        // with glow plugs, wants on before start: from off straight to start it never cranked), released once it
        // has had time to run
        const double warmup = plan.warmupFor(build);
        at(0.0, "ignition", 1);
        at(0.25, "ignition", 2);
        at(std::max(1.0, std::min(2.0, 0.5 * warmup)), "ignition", 1);
        at(0.5 * warmup, "throttle", plan.pedal);
        const double start = warmup + plan.settle;
        // the exhaust's heat settled (G's spec.exhaust.heatSettle, a counter: each increase puts the gas and the walls
        // where the present flow holds them), as the predictor settles it: a held step then reads the steady state,
        // the same quantity as a predicted point, not a step's first seconds with the walls still warming
        // (with them the intake's charge heating and the boost's intercooler, where the program has their settles)
        std::vector<std::pair<std::string, double>> settles;   // each heatSettle field and its count
        if (plan.settleExhaust)
            for (const char* section : {"exhaust", "intake", "boost"})
            {
                const std::string field = std::string(section) + ".heatSettle";
                if (build.fieldOf(field) >= 0)
                    settles.emplace_back(field, build.get(field));
            }
        const auto settleAt = [&](double time) {
            for (auto& [field, count] : settles)
            {
                count += 1.0;
                t.events.push_back({time, TimelineEvent::Kind::Spec, field, count, {}, 0.0});
            }
        };
        struct Window
        {
            double from, to;
        };
        std::vector<Window> windows;
        double end = start;
        // a build with a turbine on the boost machine (boost.model 1, the model whose shaft turns): its steps held until
        // the shaft settles, each a timeline of its own (below); the timeline here is then the warm-up alone. A turbine
        // on the reference model (0) has no shaft (its tel.boost.shaftSpeed reads 0 always, boost.fm): a zero shaft
        // would read steady and the step be held on nothing, so it takes the planned steps' path as before (VER's
        // finding, 17 Dec: twelve shipped turbo builds are model 0)
        const FieldInfo* shaft = fields.find("tel.boost.shaftSpeed");
        const double kind = build.fieldOf("boost.kind") >= 0 ? build.get("boost.kind") : 0.0;
        const bool machine = build.fieldOf("boost.model") >= 0 && build.get("boost.model") != 0.0;
        const bool heldShaft = !plan.steps.empty() && shaft != nullptr && machine && kind >= 1.0 && kind <= 3.0;
        if (heldShaft)
            end = warmup;
        else if (plan.steps.empty())
        {
            const double rate = std::max(1e-6, std::fabs(plan.rate)) * (plan.to >= plan.from ? 1.0 : -1.0);
            settleAt(start - 0.5 * plan.settle);   // at the sweep's start (a sweep's walls then follow the sweep)
            at(start, "dynoRate", rate);
            end = start + (plan.to - plan.from) / rate;
        }
        else
        {
            double time = warmup;
            std::vector<double> steps = plan.steps;
            if (plan.upward)
                std::sort(steps.begin(), steps.end());
            double previous = plan.from;
            for (const double s : steps)
            {
                if (!hysteresis && nearCut(s))
                {
                    const double low = cutLow(s, previous);
                    constexpr double kRate = 100.0;   // rad/s^2, the predictor's
                    at(time, "dynoRate", 0.0);
                    at(time, "dynoSpeed", low);
                    at(time + 0.3, "dynoRate", kRate);
                    time += 0.3 + (s - low) / kRate;
                    at(time, "dynoRate", 0.0);
                }
                if (hysteresis)
                {
                    // A part with hysteresis holds its state across a band of speed, so a held step would read the
                    // state of the way the absorber came to it: from a step above, the state left latched; from below,
                    // the loop's overshoot of a step in its set speed (a PI's zero: some 13.5 % of the step) carrying
                    // it over the switch (card N1: the two-stage at 597 rad/s read 191.6 N m from the default `from`,
                    // 184.7 from 590). So each step is reached as an upward sweep reaches it, as the predictor reaches
                    // its points (Predict.cpp: approach): let down to a tenth under the lower of it and the step before
                    // (under the band of any part a dyno meets: the two-stage's is 5 %), held 0.3 s, then the set speed
                    // ramped up into it at 100 rad/s^2. The timeline is planned ahead, so the let-down is always made
                    // (the predictor's waits on tel.engine.latched)
                    const double low = 0.9 * std::min(s, previous);
                    constexpr double kRate = 100.0;   // rad/s^2, the predictor's
                    at(time, "dynoRate", 0.0);
                    at(time, "dynoSpeed", low);
                    at(time + 0.3, "dynoRate", kRate);
                    time += 0.3 + (s - low) / kRate;
                    at(time, "dynoRate", 0.0);
                }
                at(time, "dynoSpeed", s);
                previous = s;
                // twice: once the speed is there, and again later in the hold, the flow then the speed's own
                settleAt(time + std::min(0.3, 0.3 * plan.settle));
                settleAt(time + 0.6 * plan.settle);
                windows.push_back({time + plan.settle, time + plan.settle + plan.measure});
                time += plan.settle + plan.measure;
            }
            end = time;
        }
        t.seconds = end;
        t.sort();

        // the points: a sweep's binned by speed, a step's averaged over its window
        struct Sum
        {
            double speed = 0.0, torque = 0.0;
            std::vector<double> fields;
            int n = 0;
            double retardMin = 1e300, retardMax = -1e300;
            bool limited = false;   // FLAG_LIMITER in any block of its span
        };
        std::map<long, Sum> bins;
        std::vector<Sum> stepSums(windows.size());
        RunOptions options;
        options.keepAudio = false;
        options.telemetry = {"engine.speed"};
        const FieldInfo* flags = fields.find("tel.engine.flags");
        const FieldInfo* retard = fields.find("tel.ecu.knockRetard");
        bool faulted = false;
        options.cancelled = [cancel, &faulted] {
            return faulted || (cancel != nullptr && cancel->load(std::memory_order_relaxed));
        };
        double lastProgress = -1.0;
        options.afterBlock = [&](double time, const TelemetryFrame& frame) {
            const double w = frame.get(*speed);
            Sum* sum = nullptr;
            if (plan.steps.empty())
            {
                if (time >= start && time <= end)
                    sum = &bins[std::lround((w - plan.from) / plan.spacing)];
            }
            else
                for (std::size_t k = 0; k < windows.size(); ++k)
                    if (time > windows[k].from && time <= windows[k].to)
                        sum = &stepSums[k];
            if (flags != nullptr && (static_cast<long>(frame.get(*flags)) & 4) != 0)
            {
                // FLAG_FAULT: the engine was put at rest; the point being measured is no measure, and the run stops
                faulted = true;
                ++curve.faults;
                if (sum != nullptr)
                    sum->n = 0;
                return;
            }
            if (sum != nullptr)
            {
                sum->speed += w;
                sum->torque += frame.get(*torque, torqueAt);
                sum->fields.resize(extra.size(), 0.0);
                for (std::size_t k = 0; k < extra.size(); ++k)
                    sum->fields[k] += frame.get(*extra[k], extraAt[k]);
                if (retard != nullptr)
                {
                    const double r = frame.get(*retard);
                    sum->retardMin = std::min(sum->retardMin, r);
                    sum->retardMax = std::max(sum->retardMax, r);
                }
                // FLAG_LIMITER: the rev limiter held it here (the predictor's limiting_, Predict.cpp)
                if (flags != nullptr && (static_cast<long>(frame.get(*flags)) & 1) != 0)
                    sum->limited = true;
                ++sum->n;
            }
            if (progress && time - lastProgress > 0.25)
            {
                lastProgress = time;
                progress(std::clamp(time / end, 0.0, 1.0));
            }
        };
        RunResult result;
        if (!runTimeline(host, copy, t, options, result, error))
            return false;
        if (result.host.guardTrips > 0)
        {
            error = "the engine tripped the host's guard on the dyno: " + result.stopReason;
            return false;
        }
        std::vector<char> spooling;
        std::vector<double> heldFor;
        if (heldShaft && !faulted && !result.cancelled)
        {
            // Each step held until the turbo's shaft has settled, from the state the step before left. The shaft and
            // the exhaust's heat feed each other near the boost's threshold (hotter gas, more spool, more flow, hotter
            // gas): the step's heat settles, made in its first half second as the planned steps make them, land on the
            // flow of the shaft not yet spooled, and the two then creep up together over minutes (first.json at 1796
            // rpm: 213 N m at the step, 266 after 30 s, 384 held with its second settle at 12 s, card N1). So, as the
            // predictor settles its heat again once its point is steady (Predict.cpp: resettled), the step is held in
            // rounds, each a timeline of its own: the first reaches the step (let down and ramped up where a part has
            // hysteresis) with the step's two settles; each round holds until the shaft's mean over the last second is
            // within DynoPlan::shaftDrift of the second before (two seconds at least, the step's `settle` at least in
            // the first); then the heat is settled again and another round held, until a round ends with the shaft's
            // two-second mean within 3 % of the round before's (the settle moved nothing): then the step is measured for
            // `measure`. shaftMostSeconds in all at most: a step that reaches it is measured as it stands and marked
            // DynoPoint::spooling.
            std::vector<double> steps = plan.steps;
            if (plan.upward)
                std::sort(steps.begin(), steps.end());
            stepSums.assign(steps.size(), Sum{});
            spooling.assign(steps.size(), 0);
            heldFor.assign(steps.size(), 0.0);
            double previous = plan.from;
            double done = result.simulatedSeconds;
            const double total = done + static_cast<double>(steps.size()) * (plan.settle + plan.measure + 4.0);
            // a settle that moved the shaft by less than this share moved nothing: over the shaft's own swing (+-1.3 % at
            // first.json's 1503 rpm), a tenth of a settle that moves it (+29 % at 1796 rpm: 10101 to 13054)
            constexpr double kShaftUnmoved = 0.03;
            const auto shaftNow = [&](const TelemetryFrame& frame) {
                double sum = 0.0;
                for (std::size_t i = 0; i < shaft->count; ++i)
                    sum += frame.get(*shaft, i);
                return sum;
            };
            for (std::size_t k = 0; k < steps.size() && !faulted; ++k)
            {
                const double s = steps[k];
                double heldBefore = 0.0;     // the step's hold in the rounds before this one
                double levelBefore = -1.0;   // the shaft where the round before ended
                bool measuring = false, measured = false;
                for (int round = 0; !measured && !faulted; ++round)
                {
                    Timeline seg;
                    seg.rate = plan.sampleRate;
                    seg.block = plan.block;
                    const auto segAt = [&](double time, const char* name, double value) {
                        seg.events.push_back({time, TimelineEvent::Kind::Control, name, value, {}, 0.0});
                    };
                    const auto segSettle = [&](double time) {
                        for (auto& [field, count] : settles)
                        {
                            count += 1.0;
                            seg.events.push_back({time, TimelineEvent::Kind::Spec, field, count, {}, 0.0});
                        }
                    };
                    double holdFrom = 0.0;
                    if (round == 0)
                    {
                        if (!hysteresis && nearCut(s))
                        {
                            // near the cut: as the planned steps (above)
                            const double low = cutLow(s, previous);
                            constexpr double kRate = 100.0;
                            segAt(holdFrom, "dynoRate", 0.0);
                            segAt(holdFrom, "dynoSpeed", low);
                            segAt(holdFrom + 0.3, "dynoRate", kRate);
                            holdFrom += 0.3 + (s - low) / kRate;
                            segAt(holdFrom, "dynoRate", 0.0);
                        }
                        if (hysteresis)
                        {
                            // as the planned steps (above)
                            const double low = 0.9 * std::min(s, previous);
                            constexpr double kRate = 100.0;
                            segAt(holdFrom, "dynoRate", 0.0);
                            segAt(holdFrom, "dynoSpeed", low);
                            segAt(holdFrom + 0.3, "dynoRate", kRate);
                            holdFrom += 0.3 + (s - low) / kRate;
                            segAt(holdFrom, "dynoRate", 0.0);
                        }
                        segAt(holdFrom, "dynoSpeed", s);
                        previous = s;
                        segSettle(holdFrom + std::min(0.3, 0.3 * plan.settle));
                        segSettle(holdFrom + 0.6 * plan.settle);
                    }
                    else
                        segSettle(0.0);
                    const double least = round == 0 ? std::max(plan.settle, 2.0) : 2.0;
                    seg.seconds = holdFrom + std::max(least, plan.shaftMostSeconds - heldBefore) + plan.measure + 0.1;
                    seg.sort();
                    std::vector<std::pair<double, double>> shaftAt;
                    double measureFrom = -1.0, roundEnd = -1.0, level = 0.0;
                    RunOptions o = options;
                    o.cancelled = [cancel, &faulted, &measured, &roundEnd] {
                        return faulted || measured || roundEnd >= 0.0
                               || (cancel != nullptr && cancel->load(std::memory_order_relaxed));
                    };
                    o.afterBlock = [&](double now, const TelemetryFrame& frame) {
                        if (flags != nullptr && (static_cast<long>(frame.get(*flags)) & 4) != 0)
                        {
                            faulted = true;
                            ++curve.faults;
                            stepSums[k].n = 0;
                            return;
                        }
                        if (!measuring)
                        {
                            shaftAt.emplace_back(now, shaftNow(frame));
                            const double held = now - holdFrom;
                            if (held < least)
                                return;
                            double last = 0.0, before = 0.0;
                            int nl = 0, nb = 0;
                            for (auto it = shaftAt.rbegin(); it != shaftAt.rend() && it->first > now - 2.0; ++it)
                            {
                                if (it->first > now - 1.0)
                                {
                                    last += it->second;
                                    ++nl;
                                }
                                else
                                {
                                    before += it->second;
                                    ++nb;
                                }
                            }
                            last /= std::max(nl, 1);
                            before /= std::max(nb, 1);
                            const bool steady = std::fabs(last - before) <= plan.shaftDrift * std::fabs(last);
                            const bool most = heldBefore + held >= plan.shaftMostSeconds;
                            if (!steady && !most)
                                return;
                            // the round's level: the shaft's mean over both seconds (its swing near the threshold some
                            // +-1.3 %, a knock-limited point's sawtooth, at 1503 rpm), against the round before's
                            const double level2 = 0.5 * (last + before);
                            const bool unmoved = levelBefore >= 0.0 && std::fabs(level2 - levelBefore) <= kShaftUnmoved * level2;
                            if (steady && !unmoved && !most)
                            {
                                // the shaft has settled on this heat: settle the heat again (a round of its own)
                                level = level2;
                                roundEnd = now;
                                return;
                            }
                            measuring = true;
                            measureFrom = now;
                            spooling[k] = steady && unmoved ? 0 : 1;
                            heldFor[k] = heldBefore + held;
                            return;
                        }
                        Sum& sum = stepSums[k];
                        sum.speed += frame.get(*speed);
                        sum.torque += frame.get(*torque, torqueAt);
                        sum.fields.resize(extra.size(), 0.0);
                        for (std::size_t e = 0; e < extra.size(); ++e)
                            sum.fields[e] += frame.get(*extra[e], extraAt[e]);
                        if (retard != nullptr)
                        {
                            const double r = frame.get(*retard);
                            sum.retardMin = std::min(sum.retardMin, r);
                            sum.retardMax = std::max(sum.retardMax, r);
                        }
                        // the rev limiter held it in its measure (FLAG_LIMITER), as the planned steps' and the sweep's
                        if (flags != nullptr && (static_cast<long>(frame.get(*flags)) & 1) != 0)
                            sum.limited = true;
                        ++sum.n;
                        if (now >= measureFrom + plan.measure)
                            measured = true;
                        if (progress && done + now - lastProgress > 0.25)
                        {
                            lastProgress = done + now;
                            progress(std::clamp((done + now) / total, 0.0, 1.0));
                        }
                    };
                    RunResult part;
                    if (!runTimeline(host, copy, seg, o, part, error))
                        return false;
                    if (part.host.guardTrips > 0)
                    {
                        error = "the engine tripped the host's guard on the dyno: " + part.stopReason;
                        return false;
                    }
                    done += part.simulatedSeconds;
                    result.simulatedSeconds += part.simulatedSeconds;
                    result.wallSeconds += part.wallSeconds;
                    if (cancel != nullptr && cancel->load(std::memory_order_relaxed))
                    {
                        result.cancelled = true;
                        break;
                    }
                    if (!measured && roundEnd < 0.0)
                        break;   // the round ran out without a decision (it cannot, by its length): no point
                    if (roundEnd >= 0.0)
                    {
                        heldBefore += roundEnd - holdFrom;
                        levelBefore = level;
                    }
                }
                if (result.cancelled)
                    break;
            }
        }
        const auto point = [&](const Sum& s) {
            DynoPoint p;
            p.speed = s.speed / s.n;
            p.torque = s.torque / s.n;
            p.power = p.torque * p.speed;
            for (const double f : s.fields)
                p.fields.push_back(f / s.n);
            if (retard != nullptr)
            {
                p.retardMin = s.retardMin;
                p.retardMax = s.retardMax;
                p.knockLimited = s.retardMax >= 0.5;
            }
            p.limited = s.limited;
            curve.points.push_back(std::move(p));
        };
        if (plan.steps.empty())
        {
            for (const auto& [bin, s] : bins)
                if (s.n > 0)
                    point(s);
        }
        else
            for (std::size_t k = 0; k < stepSums.size(); ++k)
                if (stepSums[k].n > 0)
                {
                    point(stepSums[k]);
                    curve.points.back().spooling = k < spooling.size() && spooling[k] != 0;
                    curve.points.back().heldSeconds = k < heldFor.size() ? heldFor[k] : 0.0;
                }
        curve.simulatedSeconds = result.simulatedSeconds;
        curve.wallSeconds = result.wallSeconds;
        curve.cancelled = result.cancelled && !faulted;
        curve.settled = plan.settleExhaust && build.fieldOf("exhaust.heatSettle") >= 0;   // (the exhaust's: the one that matters most)
        if (progress)
            progress(1.0);
        return true;
    }

    // ---- the service ------------------------------------------------------------------------------------------------

    DynoService::DynoService(std::shared_ptr<Sim> sim) : sim_(std::move(sim))
    {
        thread_ = std::thread([this] { loop(); });
    }

    DynoService::~DynoService()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }
        cancel_ = true;
        wake_.notify_all();
        if (thread_.joinable())
            thread_.join();
    }

    bool DynoService::request(const Build& build, const DynoPlan& plan, DynoCurve& cached)
    {
        const std::uint64_t key = build.hash() ^ (plan.hash() * 31u);
        const std::lock_guard<std::mutex> lock(mutex_);
        // a curve finished for an earlier request and not yet taken is no answer to this one (X-062: take() gave the
        // dyno of the build before the owner's last edit); nor is an earlier request's error
        ready_ = false;
        error_.clear();
        // the one running, or waiting, is older: dropped, whether this one is at hand or has to be run (VER-S, 24 Dec: with
        // this one from the cache, an older run went on and could still say its own error)
        key_ = key;
        waiting_ = false;
        cancel_ = true;
        if (auto it = cache_.find(key); it != cache_.end())
        {
            cached = it->second;
            return true;
        }
        buildJson_ = build.save();
        plan_ = plan;
        waiting_ = true;
        wake_.notify_all();
        return false;
    }

    bool DynoService::take(DynoCurve& out)
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!ready_)
            return false;
        out = done_;
        ready_ = false;
        return true;
    }

    std::string DynoService::error() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return error_;
    }

    void DynoService::loop()
    {
        while (true)
        {
            std::string json;
            DynoPlan plan;
            std::uint64_t key = 0;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                wake_.wait(lock, [this] { return stop_ || waiting_; });
                if (stop_)
                    return;
                json = buildJson_;
                plan = plan_;
                key = key_;
                waiting_ = false;
                cancel_ = false;
            }
            busy_ = true;
            progress_ = 0.0;
            Build build(sim_->fields());
            std::vector<std::string> warnings;
            std::string error;
            DynoCurve curve;
            const bool ok = build.load(json, BuildPart::Whole, warnings, error)
                            && runDyno(sim_, build, plan, curve, error, [this](double p) { progress_ = p; }, &cancel_);
            busy_ = false;
            const std::lock_guard<std::mutex> lock(mutex_);
            if (!ok)
            {
                if (!waiting_ && key == key_)   // (a newer request came while it ran: not that one's error, as below)
                    error_ = error;
                continue;
            }
            if (curve.cancelled)
                continue;   // a newer request replaced it
            curve.key = key;
            cache_[key] = curve;   // right for its own build, kept for a request that asks for it again
            // a newer request came while it ran (its run ended before the cancel was read): not the answer to it
            // (X-062); the newer one runs next
            if (waiting_ || key != key_)
                continue;
            done_ = std::move(curve);
            ready_ = true;
            error_.clear();
        }
    }
} // namespace tee
