// tests/sim/combo/Combo.cpp: package X's harness (Combo.h).
#include "Combo.h"

#include "tee/Fields.h"
#include "tee/Sim.h"

#include <algorithm>
#include <atomic>
#include <cerrno>
#include <set>
#include <chrono>
#include <thread>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <regex>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <vector>
#if !defined(_WIN32)
#include <signal.h>
#include <unistd.h>
#endif

namespace combo
{
    namespace
    {
        const tee::Fields* programFields()
        {
            std::string errors;
            // A plain pointer into tee::test's cache, which is never destroyed: no static here owns a Program.
            static const tee::Sim* sim = nullptr;
            if (sim == nullptr)
                sim = tee::test::compiled(tee::test::simDirectory(), tee::Sim::Options{}, errors).get();
            if (sim == nullptr)
            {
                std::fprintf(stderr, "combo: the simulator does not compile:\n%s\n", errors.c_str());
                return nullptr;
            }
            return &sim->fields();
        }

        std::string underSpec(const std::string& path)
        {
            return path.rfind("spec.", 0) == 0 ? path.substr(5) : path;
        }

        bool rng01(std::mt19937_64& g, double p)
        {
            return std::uniform_real_distribution<double>(0.0, 1.0)(g) < p;
        }
        double uni(std::mt19937_64& g, double lo, double hi)
        {
            return std::uniform_real_distribution<double>(lo, hi)(g);
        }
    } // namespace

    const std::vector<Switch>& switches()
    {
        static const std::vector<Switch> list = [] {
            std::vector<Switch> out;
            const tee::Fields* f = programFields();
            if (f == nullptr)
                return out;
            for (const tee::FieldInfo& fi : f->all())
            {
                if (fi.block != "spec" || fi.count != 1)
                    continue;
                const std::string p = underSpec(fi.path);
                const auto dot = p.find('.');
                if (dot == std::string::npos || p.find('.', dot + 1) != std::string::npos)
                    continue;   // only a section's own field
                const std::string name = p.substr(dot + 1);
                if (name == "model" && fi.maximum.value_or(0.0) >= 1.0)
                    out.push_back({p, 1});
                else if (p == "engine.custom" || p == "engine.wallHeat")
                    out.push_back({p, 1});   // the engine's own switches: D's custom engine, the walls' heat
                // engine.cycle (card T's two-stroke) is no switch over these builds: a two-stroke wants its own
                // (content/builds/ two-stroke builds, played by the corpus and T's tests)
            }
            return out;
        }();
        return list;
    }

    std::string comboName(std::uint32_t mask)
    {
        const auto& s = switches();
        if (mask == 0)
            return "none";
        const std::uint32_t all = s.size() >= 32 ? 0xffffffffu : ((1u << s.size()) - 1u);
        if (mask == all && s.size() > 2)
            return "all";
        std::string n;
        for (std::size_t i = 0; i < s.size(); ++i)
            if ((mask >> i) & 1u)
                n += (n.empty() ? "" : "+") + s[i].path;
        return n;
    }

    std::vector<std::uint32_t> subsetsOfSize(int k)
    {
        std::vector<std::uint32_t> out;
        const int n = static_cast<int>(switches().size());
        for (std::uint32_t m = 0; m < (1u << n); ++m)
        {
            int bits = 0;
            for (int i = 0; i < n; ++i)
                bits += static_cast<int>((m >> i) & 1u);
            if (bits == k)
                out.push_back(m);
        }
        return out;
    }

    const std::vector<Archetype>& archetypes()
    {
        // The idle bands: wide on purpose (a plausible idle, not a tuned one). Petrol 450 to 1800 rpm: the reference's
        // V8 idles fast for a few seconds after a start (1400 rpm at 0.5 s) and at -20 C (1590 rpm), and settles to
        // 1221 warm (c-host-tools.md). The diesel 350 to 1500 rpm (the reference's warm diesel idles at 1129).
        static const std::vector<Archetype> list = {
            {"small-four", 47.1, 188.5, false},
            {"v8", 47.1, 188.5, false},
            {"turbo-six", 47.1, 188.5, false},
            {"large-diesel", 36.6, 157.1, true},
            {"turbo-v8-dual", 47.1, 188.5, false},
            // the turbo six's fair twin, a mild cam (its dial and the lab's cams stated equal; the lead's ruling, 26 Nov
            // 11:46): the lab's default-length cam judged model against model. Every loop over this list is nightly.
            {"turbo-six-mild", 47.1, 188.5, false},
        };
        return list;
    }

    const Archetype* archetype(const std::string& name)
    {
        for (const Archetype& a : archetypes())
            if (name == a.name)
                return &a;
        return nullptr;
    }

    std::string buildPath(const std::string& name)
    {
        return (tee::test::contentDirectory() / "builds" / "combo" / (name + ".json")).string();
    }

    const char* kindName(Kind k)
    {
        switch (k)
        {
        case Kind::Tour: return "tour";
        case Kind::Pull: return "pull";
        case Kind::Launch: return "launch";
        case Kind::Cold: return "cold";
        case Kind::Warm: return "warm";
        }
        return "?";
    }

    std::vector<Kind> allKinds()
    {
        return {Kind::Tour, Kind::Pull, Kind::Launch, Kind::Cold};
    }

    std::vector<Kind> savedKinds()
    {
        std::vector<Kind> k = allKinds();
        k.push_back(Kind::Warm);
        return k;
    }

    namespace
    {
        // One step of a timeline, so that a scenario is written once and both played (C++) and saved (JSON).
        struct Step
        {
            double t;
            std::string what;   // "ctl", "spec", "press"
            std::string name;
            double value;
            double ramp;
        };

        // drive: the build's box is an automatic or a CVT, whose gear the lever alone sets (R, N, D: gearbox.fm), not the
        // shift counters: the pull and the launch put it in D as they pull away and back in N as the car stops, as a driver
        // does (the owner's report, the lead's ruling 27 Nov 11:37: with the lever in N those boxes ran the pull in
        // neutral). A manual's lever is its H-pattern (1 is first), so no other box's lever is moved.
        std::vector<Step> steps(Kind kind, std::uint32_t mask, Times& tm, Driver driver)
        {
            std::vector<Step> s;
            auto ctl = [&](double t, const char* n, double v, double ramp = 0.0) { s.push_back({t, "ctl", n, v, ramp}); };
            auto press = [&](double t, const char* n) { s.push_back({t, "press", n, 0.0, 0.0}); };
            s.push_back({0.0, "spec", "env.temperature", kind == Kind::Cold ? 253.15 : 293.15, 0.0});
            const auto& sw = switches();
            for (std::size_t i = 0; i < sw.size(); ++i)
                if ((mask >> i) & 1u)
                    s.push_back({0.0, "spec", sw[i].path, static_cast<double>(sw[i].on), 0.0});
            ctl(0.0, "mode", 1);
            ctl(0.0, "lever", 0);
            ctl(0.0, "clutch", 0);
            ctl(0.0, "throttle", 0);
            ctl(0.0, "brake", 0);
            ctl(0.0, "ignition", 1);
            if (kind == Kind::Cold)
                tm.started = 4.25;
            ctl(tm.start, "ignition", 2);
            ctl(tm.started, "ignition", 1);
            switch (kind)
            {
            case Kind::Tour:
                tm.idleFrom = 3.0;
                tm.idleTo = 5.0;
                ctl(5.0, "throttle", 1.0, 0.15);
                tm.revFrom = 6.0;
                tm.revTo = 8.5;
                ctl(8.5, "throttle", 0.0, 0.05);
                ctl(9.3, "throttle", 0.5, 0.1);   // a blip
                ctl(9.6, "throttle", 0.0, 0.05);
                ctl(11.0, "ignition", 0);
                tm.off = 11.0;
                tm.end = 14.0;
                break;
            case Kind::Pull:
                tm.idleFrom = 2.5;
                tm.idleTo = 3.0;
                press(3.0, "shiftUp");   // first, on the paddle (its own clutch pulls away)
                if (driver == Driver::Lever)
                    ctl(3.0, "lever", 1);
                if (driver == Driver::Truck)
                {
                    // the eighteen-speed's pull-away in one gear (the lead's ruling 3(b), 27 Nov 12:07): the clutch
                    // floored at rest (the clutch brake stops the input shaft), the lever to the L slot (gear 1:
                    // roadranger.fm), the clutch let up over truckClutchRamp() as the throttle opens; no shifts (a
                    // shift wants a float or a double clutch: a driver, not a timeline; the presses do nothing to it)
                    ctl(2.5, "clutch", 1.0, 0.2);
                    ctl(2.8, "lever", truckSlot());
                    ctl(3.4, "clutch", 0.0, truckClutchRamp());
                }
                ctl(3.3, "throttle", 0.5, 0.2);
                ctl(4.5, "throttle", 1.0, 0.1);
                press(6.5, "shiftUp");
                press(8.5, "shiftUp");
                tm.driveFrom = 3.3;
                tm.driveTo = 10.5;
                ctl(10.5, "throttle", 0.0, 0.05);
                press(11.0, "shiftDown");
                ctl(12.0, "brake", 0.6, 0.2);
                ctl(13.5, "clutch", 1.0, 0.2);   // stopped: the clutch down before the key, as a driver does
                if (driver != Driver::Presses)
                    ctl(13.5, "lever", 0);
                ctl(14.0, "ignition", 0);
                tm.off = 14.0;
                tm.end = 17.0;
                break;
            case Kind::Launch:
                tm.idleFrom = 2.5;
                tm.idleTo = 3.0;
                ctl(3.0, "brake", 1.0);
                press(3.0, "shiftUp");
                if (driver == Driver::Lever)
                    ctl(3.0, "lever", 1);
                ctl(3.5, "throttle", 0.6, 0.3);   // held on the brake
                ctl(5.0, "brake", 0.0, 0.05);
                ctl(5.0, "throttle", 1.0, 0.1);
                press(7.5, "shiftUp");
                tm.driveFrom = 5.0;
                tm.driveTo = 9.0;
                ctl(9.0, "throttle", 0.0, 0.05);
                ctl(9.2, "brake", 0.8, 0.2);
                ctl(11.0, "clutch", 1.0, 0.2);
                if (driver == Driver::Lever)
                    ctl(11.0, "lever", 0);
                ctl(11.5, "ignition", 0);
                tm.off = 11.5;
                tm.end = 14.5;
                break;
            case Kind::Cold:
                // cranked for up to 4 s, as a driver does at -20 C (the key is let go once it runs, by the ECU's
                // own starter logic, or held to 4.25 s)
                tm.idleFrom = 6.0;
                tm.idleTo = 9.0;
                ctl(10.0, "ignition", 0);
                tm.off = 10.0;
                tm.end = 13.0;
                break;
            case Kind::Warm:
                // the engine at its working temperatures from the first block and kept there (the host holds Warm.h's
                // warmEngine() before each block): the warm idle every warm row and its reference read (the lead's
                // ruling of the warm seam, 24 Dec)
                tm.idleFrom = 3.0;
                tm.idleTo = 8.0;
                ctl(9.0, "ignition", 0);
                tm.off = 9.0;
                tm.end = 12.0;
                break;
            }
            std::stable_sort(s.begin(), s.end(), [](const Step& a, const Step& b) { return a.t < b.t; });
            return s;
        }
    } // namespace

    namespace
    {
        double gShiftNudgeNow = 0.0;   // ShiftNudgeScope's: added to every upshift after the pull-away
        tee::test::Scenario scenarioOn(Kind kind, const std::string& build, std::uint32_t mask, Times& times,
                                       double shiftPhase, bool reference);
    }

    tee::test::Scenario scenario(Kind kind, const std::string& build, std::uint32_t mask, Times& times,
                                 double shiftPhase)
    {
        return scenarioOn(kind, build, mask, times, shiftPhase, false);
    }

    tee::test::Scenario referenceScenario(Kind kind, const std::string& build, Times& times)
    {
        return scenarioOn(kind, build, 0u, times, 0.0, true);
    }

    void requireReferenceRuns(const tee::test::Run& run, const Times& times, const std::string& what)
    {
        if (times.driveFrom < 0.0)
            return;
        const double low = run.tel("engine.state").during(times.driveFrom, times.driveTo).min();
        if (low < 1.5)
        {
            char b[160];
            std::snprintf(b, sizeof b, "the reference stalled while driven (engine.state %.0f between %.1f and %.1f s): ",
                          low, times.driveFrom, times.driveTo);
            throw std::runtime_error(b + what);
        }
    }

    namespace
    {
    tee::test::Scenario scenarioOn(Kind kind, const std::string& build, std::uint32_t mask, Times& times,
                                   double shiftPhase, bool reference)
    {
        times = Times{};
        const std::string file = build.find('/') != std::string::npos ? build : buildPath(build);
        tee::test::Scenario sc(file);
        if (kind == Kind::Warm)
            sc.warm();   // the row and its reference alike (both come here)
        for (const Step& st : steps(kind, mask, times, reference ? Driver::Presses : driverFor(file)))
        {
            // shiftPhase moves the upshifts after the pull-away (3 s) by a few ms: where a shift cut ends among the
            // firings sets its bang's size, so a case reads the worst over a firing interval
            const bool moved = st.what == "press" && st.name == "shiftUp" && st.t > 3.0;
            sc.at(moved ? st.t + shiftPhase + gShiftNudgeNow : st.t);
            if (st.what == "ctl")
                sc.control(st.name, st.value);
            else if (st.what == "spec")
                sc.spec(st.name, st.value);
            else if (st.name == "shiftUp")
                sc.shiftUp();
            else
                sc.shiftDown();
            if (st.ramp > 0.0)
                sc.ramp(st.ramp);
        }
        return sc;
    }
    } // namespace

    std::filesystem::path scenarioDirectory()
    {
        return tee::test::contentDirectory() / "scenarios" / "combo";
    }

    double truckClutchRamp()
    {
        // COMBO_TRUCK_CLUTCH_RAMP: a measurement's override (the ramp is picked by 17 nudges without a stall)
        if (const char* r = std::getenv("COMBO_TRUCK_CLUTCH_RAMP"); r != nullptr)
            return std::atof(r);
        return kTruckClutchRamp;
    }

    int truckSlot()
    {
        // COMBO_TRUCK_SLOT: a measurement's override (5 the L slot, gear 1; 1 the low range's first position, gear 3)
        if (const char* r = std::getenv("COMBO_TRUCK_SLOT"); r != nullptr)
            return std::atoi(r);
        return kTruckSlot;
    }

    namespace
    {
        // the build's "gearbox" as written (the tee-build format's spec.car.gearbox, by its choice's name); empty if none
        std::string gearboxName(const std::string& buildFile)
        {
            std::ifstream in(buildFile, std::ios::binary);
            const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
            static const std::regex box("\"gearbox\"\\s*:\\s*\"([^\"]*)\"");
            std::smatch m;
            return std::regex_search(text, m, box) ? m[1].str() : std::string();
        }
    }

    Driver driverFor(const std::string& buildFile)
    {
        const std::string box = gearboxName(buildFile);
        if (box == "Automatic" || box == "CVT")
            return Driver::Lever;
        return box == "Eighteen-speed" ? Driver::Truck : Driver::Presses;
    }

    bool leverDrives(const std::string& buildFile)
    {
        return driverFor(buildFile) == Driver::Lever;
    }

    std::string scenarioJson(Kind kind, std::uint32_t mask, Driver driver)
    {
        Times tm;
        const auto s = steps(kind, mask, tm, driver);
        std::ostringstream o;
        o << "{\n  \"format\": \"tee-scenario\",\n  \"version\": 1,\n  \"name\": \"" << kindName(kind)
          << "\",\n  \"description\": \"Package X's " << kindName(kind)
          << " (tests/sim/combo/Combo.cpp writes it: edit there, not here).\",\n  \"seconds\": " << tm.end
          << (kind == Kind::Warm ? ",\n  \"warm\": true" : "") << ",\n  \"events\": [\n";
        for (std::size_t i = 0; i < s.size(); ++i)
        {
            const Step& st = s[i];
            o << "    { \"t\": " << st.t << ", ";
            if (st.what == "press")
                o << "\"press\": [\"" << st.name << "\"]";
            else
                o << "\"" << st.what << "\": { \"" << st.name << "\": " << st.value << " }";
            if (st.ramp > 0.0)
                o << ", \"ramp\": " << st.ramp;
            o << " }" << (i + 1 < s.size() ? "," : "") << "\n";
        }
        o << "  ],\n  \"assertions\": [\n    { \"audio\": \"finite\" },\n    { \"audio\": \"peak\", \"<=\": 1 }\n  ]\n}\n";
        return o.str();
    }

    namespace
    {
        // Physical bounds by a telemetry field's quantity: generous (a sane machine is far inside), so that a value
        // outside is a model gone wrong, not a hot engine.
        bool telBounds(const tee::FieldInfo& f, double& lo, double& hi)
        {
            const std::string& q = f.quantity;
            if (q == "temperature")
            {
                lo = 150.0;    // colder than any air on earth
                hi = 3500.0;   // hotter than a flame's peak
            }
            else if (q == "rotation")
            {
                lo = -3200.0;  // a clutch's slip runs either way
                hi = 3200.0;   // 30 000 rpm: no layout's limit is near
            }
            else if (q == "fraction")
            {
                // "0 to 1" by the contract's word, but a volumetric efficiency is a fraction too and passes 1 when
                // tuned or boosted: 4 is far beyond any
                lo = -0.05;
                hi = 4.0;
            }
            else if (q == "pressure" && f.path.find("mep") != std::string::npos)
            {
                // a mean effective pressure from the brake torque carries the inertia's torque in a transient: the
                // engine dyno pulling the diesel up from idle reads -63 bar, a build swapped while running -21 bar
                lo = -1.0e7;
                hi = 1.0e7;
            }
            else if (q == "pressure")
            {
                lo = -2.0e6;   // gauge readings may be below 0; never this far
                hi = 4.0e7;    // 400 bar: a diesel's peak is 200
            }
            else if (q == "speed")
            {
                lo = -100.0;
                hi = 200.0;    // m/s
            }
            else
                return false;
            return true;
        }
    } // namespace

    void judgeTelemetry(const tee::test::Run& run, Verdict& v)
    {
        const tee::Fields* f = programFields();
        const tee::RunResult& r = run.result();
        std::string nonFinite;
        for (std::size_t c = 0; c < r.columns.size(); ++c)
        {
            const tee::FieldInfo* fi = f ? f->find("tel." + r.columns[c]) : nullptr;
            double lo = -1e300, hi = 1e300;
            if (fi != nullptr && fi->hasRange())
            {
                lo = *fi->minimum;
                hi = *fi->maximum;
            }
            else if (fi == nullptr || !telBounds(*fi, lo, hi))
            {
                lo = -1e300;
                hi = 1e300;
            }
            bool bad = false, out = false;
            double worst = 0.0, worstAt = 0.0, badAt = -1.0;
            for (std::size_t row = 0; row < r.rowCount(); ++row)
            {
                const double x = r.at(row, c);
                if (!std::isfinite(x))
                {
                    if (!bad)
                        badAt = r.rowTime[row];
                    bad = true;
                }
                else if (x < lo || x > hi)
                {
                    if (!out || std::fabs(x) > std::fabs(worst))
                    {
                        worst = x;
                        worstAt = r.rowTime[row];
                    }
                    out = true;
                }
            }
            if (bad)
            {
                char b[96];
                std::snprintf(b, sizeof b, "%s from %.2f s", r.columns[c].c_str(), badAt);
                nonFinite += (nonFinite.empty() ? "" : ", ") + std::string(b);
            }
            if (out)
            {
                // one failure a field, named "tel-range:<field>", so that a known finding names its fields alone
                char b[200];
                std::snprintf(b, sizeof b, "%s=%g at %.2f s (bounds %g to %g)", r.columns[c].c_str(), worst, worstAt,
                              lo, hi);
                v.failures.push_back({"tel-range:" + r.columns[c], b});
            }
        }
        if (!nonFinite.empty())
            v.failures.push_back({"tel-finite", nonFinite});
    }

    double largestStepTime(std::span<const float> x, double rate)
    {
        // tee::measure::largestStep's measure (Measures.cpp), giving where it is: seconds from the span's start
        const std::size_t n = x.size();
        if (n < 3)
            return 0.0;
        const std::size_t half = std::max<std::size_t>(8, static_cast<std::size_t>(0.01 * rate));
        std::vector<double> prefix(n, 0.0);
        for (std::size_t i = 1; i < n; ++i)
        {
            const double d = static_cast<double>(x[i]) - x[i - 1];
            prefix[i] = prefix[i - 1] + d * d;
        }
        double worst = 0.0;
        std::size_t at = 0;
        for (std::size_t i = 1; i < n; ++i)
        {
            const double d = static_cast<double>(x[i]) - x[i - 1];
            const std::size_t lo = i > half ? i - half : 1;
            const std::size_t hi = std::min(n - 1, i + half);
            const double around = prefix[hi] - prefix[lo - 1] - d * d;
            const double count = static_cast<double>(hi - lo + 1) - 1.0;
            const double local = count > 0.0 ? std::sqrt(std::max(around, 0.0) / count) : 0.0;
            const double r = std::fabs(d) / std::max(local, 1e-4);
            if (r > worst)
            {
                worst = r;
                at = i;
            }
        }
        return static_cast<double>(at) / rate;
    }

    // The reference's step and excess (judge's bounds) from one run of the reference: a case that asks for both, as every
    // judged case does, plays the reference once per process (the fast tier's grouping, 26 Nov)
    double referenceStep(const std::string& build, Kind kind)
    {
        return referenceBound(build, kind).step;
    }

    // The excess of the step at `at` on one channel over its neighbouring firing periods, the neighbours inside
    // [from, to] (the running stretch)
    double excessAt(const tee::test::Run& run, bool left, double at, double from, double to, double* periodOut)
    {
        const double hz = run.firingHz(std::max(0.0, at - 0.25), at + 0.25);
        if (!(hz > 1.0))
            return -1.0;
        const double T = 1.0 / hz;
        if (periodOut != nullptr)
            *periodOut = T;
        const auto whole = left ? run.left() : run.right();
        auto stepIn = [&](double centre) {
            const double a = centre - 0.5 * T, b = centre + 0.5 * T;
            if (a < from || b > to)
                return -1.0;
            return whole.during(a, b).largestStep();
        };
        const double own = stepIn(at);
        std::vector<double> around;
        for (int k = 1; k <= 4; ++k)
            for (double c : {at - k * T, at + k * T})
                if (const double x = stepIn(c); x > 0.0)
                    around.push_back(x);
        if (around.size() < 4 || !(own > 0.0))
            return -1.0;
        std::sort(around.begin(), around.end());
        const std::size_t m = around.size() / 2;
        const double median = around.size() % 2 != 0 ? around[m] : 0.5 * (around[m - 1] + around[m]);
        return own / std::max(median, 1e-9);
    }

    double stepExcess(const tee::test::Run& run, double from, double to, double* atOut, double* periodOut)
    {
        const auto l = run.left().during(from, to), r = run.right().during(from, to);
        const bool left = l.largestStep() >= r.largestStep();
        const auto& ch = left ? l : r;
        const double at = from + largestStepTime(ch.samples(), ch.rate());
        if (atOut != nullptr)
            *atOut = at;
        return excessAt(run, left, at, from, to, periodOut);
    }

    std::vector<float> stepProfile(std::span<const float> x, double rate)
    {
        // largestStepTime's measure at every sample (the step over its local level), so a window picks its worst
        // sample from the run's own figures and its edges move no figure
        const std::size_t n = x.size();
        std::vector<float> out(n, 0.0f);
        if (n < 3)
            return out;
        const std::size_t half = std::max<std::size_t>(8, static_cast<std::size_t>(0.01 * rate));
        std::vector<double> prefix(n, 0.0);
        for (std::size_t i = 1; i < n; ++i)
        {
            const double d = static_cast<double>(x[i]) - x[i - 1];
            prefix[i] = prefix[i - 1] + d * d;
        }
        for (std::size_t i = 1; i < n; ++i)
        {
            const double d = static_cast<double>(x[i]) - x[i - 1];
            const std::size_t lo = i > half ? i - half : 1;
            const std::size_t hi = std::min(n - 1, i + half);
            const double around = prefix[hi] - prefix[lo - 1] - d * d;
            const double count = static_cast<double>(hi - lo + 1) - 1.0;
            const double local = count > 0.0 ? std::sqrt(std::max(around, 0.0) / count) : 0.0;
            out[i] = static_cast<float>(std::fabs(d) / std::max(local, 1e-4));
        }
        return out;
    }

    std::vector<Event> events(const tee::test::Run& run, const Times& tm, double from, double to)
    {
        // The run's events from what the scenario and the telemetry report (the lead's ruling, 26 Nov 08:07, part B):
        // each shift (each gear change, 0.3 s either side; and car.flags 16 shifting or 32 cut asked, from its rise to
        // 0.3 s after its fall; named by the gear before and after), each ECU cut outside a shift (ecu.flags 2 fuel, 4 spark, 8 overrun; the reference's
        // engine.flags 2), each limiter episode (ecu.flags 1, engine.flags 1), each lift (the throttle falling
        // through 0.1: 0.05 s before to 0.5 s after); the start (to 2 s after the key is let go) first of all; a
        // sample in two windows is the first's in that order (start, flip, shift, limiter, cut, lift); the rest of the running stretch is "the rest"
        std::vector<Event> out;
        if (tm.started + 2.0 > from)
            out.push_back({"start", from, std::min(to, tm.started + 2.0)});
        // a switch thrown while running (the scenario's flip times): 0.3 s from each (the lead's ruling, 26 Nov 11:11)
        for (double t : tm.flips)
            if (t + 0.3 > from && t < to)
                out.push_back({"flip", std::max(from, t), std::min(to, t + 0.3)});
        auto episodes = [&](const char* name, std::initializer_list<std::pair<const char*, int>> bits, double after) {
            std::vector<tee::test::Series> s;
            for (const auto& [path, bit] : bits)
                s.push_back(run.tel(path));
            if (s.empty() || s[0].empty())
                return;
            const auto& t = s[0].times();
            bool on = false;
            double rise = 0.0;
            for (std::size_t i = 0; i <= t.size(); ++i)
            {
                bool now = false;
                if (i < t.size())
                {
                    std::size_t k = 0;
                    for (const auto& [path, bit] : bits)
                    {
                        const auto& vals = s[k++].values();
                        if (i < vals.size() && (static_cast<int>(vals[i]) & bit) != 0)
                            now = true;
                    }
                }
                if (now && !on)
                    rise = t[i];
                if (!now && on)
                {
                    const double fall = i < t.size() ? t[i] : to;
                    Event e{name, std::max(from, rise - 0.05), std::min(to, fall + after)};
                    if (std::string(name) == "shift")
                    {
                        const auto gear = run.tel("car.gear");
                        char g[48];
                        std::snprintf(g, sizeof g, "shift %.0f-%.0f", gear.at(rise - 0.05), gear.at(fall + after));
                        e.name = g;
                    }
                    if (e.to > e.from)
                        out.push_back(e);
                }
                on = now;
            }
        };
        {
            // each gear change is a shift (the classic car raises no car.flags: the ECU cuts the spark while the gear
            // rises): 0.3 s either side of it, named by the gear before and after
            const auto gear = run.tel("car.gear");
            const auto& t = gear.times();
            const auto& x = gear.values();
            for (std::size_t i = 1; i < t.size(); ++i)
                if (x[i] != x[i - 1])
                {
                    char g[48];
                    std::snprintf(g, sizeof g, "shift %.0f-%.0f", x[i - 1], x[i]);
                    Event e{g, std::max(from, t[i] - 0.3), std::min(to, t[i] + 0.3)};
                    if (e.to > e.from)
                        out.push_back(e);
                }
        }
        episodes("shift", {{"car.flags", 16 | 32}}, 0.3);
        episodes("limiter", {{"ecu.flags", 1}, {"engine.flags", 1}}, 0.3);
        episodes("cut", {{"ecu.flags", 2 | 4 | 8}, {"engine.flags", 2}}, 0.3);
        {
            const auto th = run.tel("engine.throttle");
            const auto& t = th.times();
            const auto& x = th.values();
            for (std::size_t i = 1; i < t.size(); ++i)
                if (x[i - 1] >= 0.1 && x[i] < 0.1)
                {
                    Event e{"lift", std::max(from, t[i] - 0.05), std::min(to, t[i] + 0.5)};
                    if (e.to > e.from)
                        out.push_back(e);
                }
        }
        out.push_back({"the rest", from, to});
        return out;
    }

    double lowestExcess(const std::vector<double>& excess)
    {
        double lowest = -1.0;
        for (double e : excess)
            if (e >= 0.0 && (lowest < 0.0 || e < lowest))
                lowest = e;
        return lowest;
    }

    namespace
    {
        bool gNightlyCase = false;
    } // namespace

    void setNightlyCase(bool nightly)
    {
        gNightlyCase = nightly;
    }

    bool nightlyCase()
    {
        return gNightlyCase;
    }

    namespace
    {
        // how many copies the reference being drawn takes in a [nightly] case: kReferenceCopies for the 12 combination
        // references (an archetype through the tour or the pull), kOtherReferenceCopies for every other (the lead's
        // ruling, 23 Dec 22:57: the fallback, for the night's length)
        int gReferenceCopiesNow = kOtherReferenceCopies;
        struct ReferenceCopiesScope
        {
            int was;
            explicit ReferenceCopiesScope(int n) : was(gReferenceCopiesNow) { gReferenceCopiesNow = n; }
            ~ReferenceCopiesScope() { gReferenceCopiesNow = was; }
        };
        // how many seed families the reference being drawn takes (1: the night's own; kSteadyFamilies: the steady
        // reference, x-known-ceiling), and the family a copy is drawn in now (copySeed)
        int gReferenceFamiliesNow = 1;
        struct ReferenceFamiliesScope
        {
            int was;
            explicit ReferenceFamiliesScope(int n) : was(gReferenceFamiliesNow) { gReferenceFamiliesNow = n; }
            ~ReferenceFamiliesScope() { gReferenceFamiliesNow = was; }
        };
        int gSeedFamily = 0;
        // how many of a nightly reference's copies its by-time bound is played from (kByTimeCopies; the flip references
        // kFlipByTimeCopies: x-known-ceiling v3), each held whole in memory while the process lives
        std::size_t gByTimeCopiesNow = kByTimeCopies;
        struct ByTimeCopiesScope
        {
            std::size_t was;
            explicit ByTimeCopiesScope(std::size_t n) : was(gByTimeCopiesNow) { gByTimeCopiesNow = n; }
            ~ByTimeCopiesScope() { gByTimeCopiesNow = was; }
        };
    } // namespace

    double shiftNudgeFor(double dT)
    {
        const long k = std::lround(dT / kNudgeStep);
        if (kShiftNudge == 0.0 || (k == 0 && gSeedFamily == 0))
            return 0.0;
        if (gSeedFamily == 0)
            switch (k)
            {
            case -14: return -kShiftNudge;
            case -6: return kShiftNudge;
            case 6: return -0.5 * kShiftNudge;
            case 14: return 0.5 * kShiftNudge;
            default: break;
            }
        const double m = static_cast<double>(k + 1000L * gSeedFamily);
        const double u = m * 0.6180339887498949 - std::floor(m * 0.6180339887498949);
        return kShiftNudge * (2.0 * u - 1.0);
    }
    double shiftNudgeNow()
    {
        return gShiftNudgeNow;
    }
    ShiftNudgeScope::ShiftNudgeScope(double dT) : was(gShiftNudgeNow)
    {
        gShiftNudgeNow = shiftNudgeFor(dT);
    }
    ShiftNudgeScope::~ShiftNudgeScope()
    {
        gShiftNudgeNow = was;
    }
    SeedFamilyScope::SeedFamilyScope(int family) : was(gSeedFamily)
    {
        gSeedFamily = family;
    }
    SeedFamilyScope::~SeedFamilyScope()
    {
        gSeedFamily = was;
    }

    // ---- the reference copies kept across processes (the lead's ruling, 27 Nov 03:44) ----
    // CI runs each Catch case as its own process, and each judged its references afresh: the five copies behind every
    // nightly bound were played again in every entry (360 reference sets in one soak for 57 distinct). A set is kept in
    // a file named by a hash of everything that decides it: the test executable's bytes (any rebuild is a new key),
    // every file of the sim tree and of the content tree in use, the build's name, the scenario (its kind and its
    // timeline as tee-scenario JSON), the nudges, and whether copies are taken. The values are written exactly (hex
    // floats), so a kept set reads the same figures to the digit; a missing, partial or unreadable file is a miss and
    // the set is played. Written to a temporary name and renamed, so a reader never sees half a file.
    namespace refcache
    {
        std::uint64_t mix(std::uint64_t h, const void* data, std::size_t n)
        {
            const auto* p = static_cast<const unsigned char*>(data);
            for (std::size_t i = 0; i < n; ++i)
            {
                h ^= p[i];
                h *= 1099511628211ull;   // FNV-1a, 64 bits
            }
            return h;
        }
        std::uint64_t mixString(std::uint64_t h, const std::string& s)
        {
            const std::uint64_t n = s.size();
            h = mix(h, &n, sizeof n);
            return mix(h, s.data(), s.size());
        }
        // every regular file under dir, by its path relative to dir, in order; 0 when dir is not a directory
        std::uint64_t treeHash(const std::filesystem::path& dir)
        {
            std::error_code ec;
            if (!std::filesystem::is_directory(dir, ec))
                return 0;
            std::vector<std::filesystem::path> files;
            for (auto it = std::filesystem::recursive_directory_iterator(dir, ec);
                 !ec && it != std::filesystem::recursive_directory_iterator(); it.increment(ec))
                if (it->is_regular_file(ec))
                    files.push_back(it->path());
            if (ec)
                return 0;
            std::sort(files.begin(), files.end());
            std::uint64_t h = 14695981039346656037ull;
            std::vector<char> buf;
            for (const auto& f : files)
            {
                h = mixString(h, std::filesystem::relative(f, dir, ec).generic_string());
                std::ifstream in(f, std::ios::binary);
                buf.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
                h = mixString(h, std::string(buf.begin(), buf.end()));
            }
            return h;
        }
        std::uint64_t fileHash(const std::filesystem::path& f)
        {
            std::ifstream in(f, std::ios::binary);
            if (!in)
                return 0;
            std::uint64_t h = 14695981039346656037ull;
            char buf[1 << 16];
            while (in.read(buf, sizeof buf) || in.gcount() > 0)
                h = mix(h, buf, static_cast<std::size_t>(in.gcount()));
            return h;
        }
        // the directory the sets are kept in, or empty: none (TEE_COMBO_REFERENCES=off, or no executable to key on)
        const std::filesystem::path& directory()
        {
            static const std::filesystem::path dir = [] {
                const char* e = std::getenv("TEE_COMBO_REFERENCES");
                if (e != nullptr && std::strcmp(e, "off") == 0)
                    return std::filesystem::path();
                if (e != nullptr && *e != '\0')
                    return std::filesystem::path(e);
#ifdef TEE_COMBO_REFERENCE_DIR
                return std::filesystem::path(TEE_COMBO_REFERENCE_DIR);
#else
                return std::filesystem::path();
#endif
            }();
            return dir;
        }
        // the hash of what every set of this process shares (the executable, the trees); 0: keep nothing
        std::uint64_t processKey()
        {
            static const std::uint64_t key = [] {
                std::error_code ec;
                const auto exe = std::filesystem::read_symlink("/proc/self/exe", ec);
                if (ec)
                    return std::uint64_t(0);   // no executable to key on (not Linux): every set is played
                const std::uint64_t e = fileHash(exe), sim = treeHash(tee::test::simDirectory()),
                                    content = treeHash(tee::test::contentDirectory());
                if (e == 0 || sim == 0 || content == 0)
                    return std::uint64_t(0);
                std::uint64_t h = 14695981039346656037ull;
                for (std::uint64_t x : {e, sim, content})
                    h = mix(h, &x, sizeof x);
                return h;
            }();
            return key;
        }
    } // namespace refcache

    std::filesystem::path referenceDirectory()
    {
        return refcache::directory();
    }

    std::uint64_t referenceTreeHash(const std::filesystem::path& dir)
    {
        return refcache::treeHash(dir);
    }

    std::string referenceKey(const std::string& build, Kind kind, bool copies)
    {
        const std::uint64_t p = refcache::processKey();
        if (p == 0 || refcache::directory().empty())
            return std::string();
        std::uint64_t h = p;
        h = refcache::mixString(h, build);
        h = refcache::mixString(h, kindName(kind));
        h = refcache::mixString(h, scenarioJson(kind, 0u));   // a reference never moves the lever (referenceScenario)
        for (double d : referenceNudges(copies))
            h = refcache::mix(h, &d, sizeof d);
        const int c = copies ? 1 : 0;
        h = refcache::mix(h, &c, sizeof c);
        if (copies)   // (the timing nudge: no reference drawn without it is read with it)
            h = refcache::mix(h, &kShiftNudge, sizeof kShiftNudge);
        if (gReferenceFamiliesNow > 1)   // (a steady reference: the night's own keys unchanged, so their stores still read)
            h = refcache::mix(h, &gReferenceFamiliesNow, sizeof gReferenceFamiliesNow);
        char name[32];
        std::snprintf(name, sizeof name, "%016llx", static_cast<unsigned long long>(h));
        return name;
    }

    // Format 2 (X-068): "tee-combo-reference-2 <copies> <step>", then per copy "<whole-run excess> <events>" and per
    // event "<name's length> <name> <its worst window's excess>", then "end"; every number as %a (to the bit).
    bool readKeptReference(const std::string& key, double& step, std::vector<double>& excess,
                           std::vector<std::map<std::string, double>>& events)
    {
        if (key.empty())
            return false;
        std::ifstream in(refcache::directory() / (key + ".ref"));
        std::string tag;
        std::size_t n = 0;
        if (!(in >> tag >> n) || tag != "tee-combo-reference-2" || n == 0 || n > 4096)   // (16 before the 80 copies)
            return false;
        std::string word;
        if (!(in >> word))
            return false;
        step = std::strtod(word.c_str(), nullptr);
        excess.clear();
        events.clear();
        for (std::size_t i = 0; i < n; ++i)
        {
            std::size_t m = 0;
            if (!(in >> word >> m) || m > 4096)
                return false;
            excess.push_back(std::strtod(word.c_str(), nullptr));
            std::map<std::string, double> ev;
            for (std::size_t j = 0; j < m; ++j)
            {
                std::size_t len = 0;
                if (!(in >> len) || len == 0 || len > 256 || in.get() != ' ')
                    return false;
                std::string name(len, '\0');
                if (!in.read(name.data(), static_cast<std::streamsize>(len)) || !(in >> word))
                    return false;
                ev[name] = std::strtod(word.c_str(), nullptr);
            }
            events.push_back(std::move(ev));
        }
        return (in >> word) && word == "end";
    }

    void keepReference(const std::string& key, double step, const std::vector<double>& excess,
                       const std::vector<std::map<std::string, double>>& events)
    {
        if (key.empty() || events.size() != excess.size())
            return;
        std::error_code ec;
        std::filesystem::create_directories(refcache::directory(), ec);
        const auto final = refcache::directory() / (key + ".ref");
        auto tmp = final;
        tmp += ".tmp." + std::to_string(std::random_device{}()) + std::to_string(std::random_device{}());   // a name of its own
        {
            std::ofstream out(tmp);
            if (!out)
                return;
            char b[64];
            out << "tee-combo-reference-2 " << excess.size();
            std::snprintf(b, sizeof b, " %a", step);
            out << b;
            for (std::size_t i = 0; i < excess.size(); ++i)
            {
                std::snprintf(b, sizeof b, "\n%a %zu", excess[i], events[i].size());
                out << b;
                for (const auto& [name, x] : events[i])
                {
                    std::snprintf(b, sizeof b, " %a", x);
                    out << " " << name.size() << " " << name << b;
                }
            }
            out << " end\n";
            if (!out)
                return;
        }
        std::filesystem::rename(tmp, final, ec);
        if (ec)
            std::filesystem::remove(tmp, ec);
    }

    namespace
    {
        [[maybe_unused]] std::string bootId()   // empty: not Linux, or unread
        {
            std::ifstream in("/proc/sys/kernel/random/boot_id");
            std::string id;
            in >> id;
            return id;
        }
    } // namespace

    bool referenceLockHolderGone(const std::filesystem::path& lock)
    {
#if defined(_WIN32)
        (void)lock;
        return false;   // no holder told here: the age clears it (and no set is kept on Windows: referenceKey)
#else
        std::ifstream in(lock);
        long long pid = 0;
        if (!(in >> pid) || pid <= 0)
            return false;   // being written, or of another form: the age clears it
        std::string boot;
        in >> boot;
        const std::string here = bootId();
        if (!boot.empty() && !here.empty() && boot != here)
            return true;   // made on another machine or before this one's boot (a folder restored from a cache)
        return ::kill(static_cast<pid_t>(pid), 0) != 0 && errno == ESRCH;
#endif
    }

    void touchReferenceLock(const std::filesystem::path& lock)
    {
        std::error_code ec;
        std::filesystem::last_write_time(lock, std::filesystem::file_time_type::clock::now(), ec);
    }

    ReferenceLock takeReferenceLock(const std::filesystem::path& lock, const std::function<bool()>& keptNow,
                                    std::chrono::seconds stale, std::chrono::milliseconds poll)
    {
        for (;;)
        {
            errno = 0;
            if (FILE* f = std::fopen(lock.string().c_str(), "wx"))
            {
#if defined(_WIN32)
                std::fprintf(f, "0\n");
#else
                std::fprintf(f, "%lld %s\n", static_cast<long long>(::getpid()), bootId().c_str());
#endif
                std::fclose(f);
                return ReferenceLock::Held;
            }
            const int e = errno;
            if (e != EEXIST)
            {
                // an unwritable folder, or none: no lock can be made, and so none is waited for (the loop that ran for
                // ever here: VER-S's card 5); the set is drawn and not kept
                static std::atomic<bool> told{false};
                if (!told.exchange(true))
                {
                    std::printf("::warning::reference store: no lock can be made in %s (%s): each reference is drawn "
                                "and not kept\n",
                                lock.parent_path().string().c_str(), std::strerror(e));
                    std::fflush(stdout);
                }
                return ReferenceLock::Unkept;
            }
            if (keptNow())
                return ReferenceLock::Kept;
            std::error_code ec;
            if (referenceLockHolderGone(lock))
            {
                std::filesystem::remove(lock, ec);   // (two waiters at once: both may draw; the same set, kept once)
                continue;
            }
            const auto at = std::filesystem::last_write_time(lock, ec);
            if (!ec && std::filesystem::file_time_type::clock::now() - at > stale)
            {
                std::filesystem::remove(lock, ec);
                continue;
            }
            std::this_thread::sleep_for(poll);
        }
    }

    namespace
    {
        // A reference copy kept for the by-time read: its run, its running stretch and its step profiles
        struct TimedCopy
        {
            tee::test::Run run;
            double from = 0.0, to = 0.0, rate = 48000.0;
            std::vector<float> lp, rp;
        };

        // the reference's worst step over [a, b] in each copy, its excess, the lowest over the copies (-1: no copy runs
        // there): the same measure as a case window's (judge: the worst sample of the step profile, then excessAt)
        double medianOf(std::vector<double> xs)
        {
            if (xs.empty())
                return -1.0;
            std::sort(xs.begin(), xs.end());
            const std::size_t n = xs.size();
            return n % 2 != 0 ? xs[n / 2] : 0.5 * (xs[n / 2 - 1] + xs[n / 2]);
        }

        double pickByTime(const std::vector<TimedCopy>& copies, double a, double b, bool largest)
        {
            double lowest = -1.0;
            for (const TimedCopy& c : copies)
            {
                const double lo = std::max(a, c.from), hi = std::min(b, c.to);
                if (!(hi > lo))
                    continue;
                const auto i0 = static_cast<std::size_t>((lo - c.from) * c.rate);
                const auto i1 = std::min(c.lp.size(), static_cast<std::size_t>((hi - c.from) * c.rate));
                float best = -1.0f;
                std::size_t at = 0;
                bool left = true;
                for (std::size_t k = i0; k < i1; ++k)
                {
                    const bool l = c.lp[k] >= (k < c.rp.size() ? c.rp[k] : 0.0f);
                    const float r = l ? c.lp[k] : c.rp[k];
                    if (r > best)
                    {
                        best = r;
                        at = k;
                        left = l;
                    }
                }
                if (best < 0.0f)
                    continue;
                const double x = excessAt(c.run, left, c.from + static_cast<double>(at) / c.rate, c.from, c.to, nullptr);
                if (x >= 0.0 && (lowest < 0.0 || (largest ? x > lowest : x < lowest)))
                    lowest = x;
            }
            return lowest;
        }

        // the median over the copies of the same (-1: no copy runs there)
        double medianByTime(const std::vector<TimedCopy>& copies, double a, double b)
        {
            std::vector<double> xs;
            for (const TimedCopy& c : copies)
            {
                const std::vector<TimedCopy> one{c};
                const double x = pickByTime(one, a, b, false);
                if (x >= 0.0)
                    xs.push_back(x);
            }
            return medianOf(xs);
        }

        double lowestByTime(const std::vector<TimedCopy>& copies, double a, double b)
        {
            return pickByTime(copies, a, b, false);
        }

        TimedCopy timedCopy(tee::test::Run run, const Times& tm)
        {
            TimedCopy c{std::move(run), tm.started + 0.5, tm.off > 0.0 ? tm.off : tm.end, 48000.0, {}, {}};
            const auto l = c.run.left().during(c.from, c.to), r = c.run.right().during(c.from, c.to);
            c.lp = stepProfile(l.samples(), l.rate());
            c.rp = stepProfile(r.samples(), r.rate());
            c.rate = l.rate();
            return c;
        }

        // a copy's worst window per event name, as the case's windows are judged (judge(), no bound)
        std::map<std::string, double> worstByEvent(const tee::test::Run& r, const Times& tm, const Archetype* a, double step)
        {
            std::map<std::string, double> worst;
            const Verdict v0 = judge(r, tm, a, true, step, -1.0);
            std::map<std::string, int> seen;
            for (const auto& w : v0.windows)
            {
                if (w.excess >= 0.0 && (!worst.count(w.event) || w.excess > worst[w.event]))
                    worst[w.event] = w.excess;
                // and every window, kept beside the worst as "#w <event>|<i>" (the expected worst of N; X, 23 Dec)
                // every window counted, as the row counts them (one with no firing period kept at -1, out of the pool)
                const int i = seen[w.event]++;
                worst["#w " + w.event + "|" + std::to_string(i)] = w.excess;
            }
            return worst;
        }
    } // namespace

    const ReferenceBound& referenceBound(const std::string& name, Kind kind, const Archetype* arch,
                                         const ReferenceCopy& copy, const std::string& what, const std::string& script)
    {
        // (the default tier's single draw and the nightly's copies kept apart)
        // (and a steady reference apart from the night's own: its families in the key)
        static std::map<std::tuple<std::string, int, bool, int, int, std::size_t>, ReferenceBound>* cache =
            new std::map<std::tuple<std::string, int, bool, int, int, std::size_t>, ReferenceBound>();
        const bool copies = nightlyCase();
        const auto key = std::make_tuple(name, static_cast<int>(kind), copies, gReferenceFamiliesNow, gReferenceCopiesNow,
                                         gByTimeCopiesNow);
        if (auto it = cache->find(key); it != cache->end())
            return it->second;
        ReferenceBound ref;
        std::vector<double> excess;
        std::vector<std::map<std::string, double>> events;
        const std::string kept = referenceKey(name, kind, copies);
        bool fromFile = readKeptReference(kept, ref.step, excess, events);
        // One process draws a reference and the others wait for it to be kept (X, 23 Dec: at 80 copies, three processes
        // at once drew the same reference before any kept it). The lock is a file made exclusively beside the kept one,
        // taken away when this scope ends however it ends (takeReferenceLock: a dead holder's is cleared at once, an
        // untouched one after 15 minutes; where none can be made the set is drawn and not kept).
        struct LockGuard
        {
            std::filesystem::path path;
            ~LockGuard()
            {
                if (!path.empty())
                {
                    std::error_code e;
                    std::filesystem::remove(path, e);
                }
            }
        } lockGuard;
        bool keep = true;
        if (!fromFile && !kept.empty())
        {
            std::error_code ec;
            std::filesystem::create_directories(refcache::directory(), ec);
            const auto lock = refcache::directory() / (kept + ".lock");
            const auto readBack = [&] {
                excess.clear();
                events.clear();
                if (readKeptReference(kept, ref.step, excess, events))
                    return true;
                excess.clear();
                events.clear();
                return false;
            };
            switch (takeReferenceLock(lock, readBack))
            {
            case ReferenceLock::Held:
                lockGuard.path = lock;
                fromFile = readBack();   // kept between this process's first read and its lock: read it, draw nothing
                break;
            case ReferenceLock::Kept:
                fromFile = true;
                break;
            case ReferenceLock::Unkept:
                keep = false;
                break;
            }
        }
        const std::vector<double> nudges = referenceNudges(copies);
        // the night's own copies, then (a steady reference) the same temperatures again in each further seed family,
        // dT 0 left out of those (it is unseeded: its copy would be family 0's again)
        std::vector<std::pair<double, int>> draws;
        for (int fam = 0; fam < (copies ? gReferenceFamiliesNow : 1); ++fam)
            for (double dT : nudges)
                if (fam == 0 || dT != 0.0)
                    draws.emplace_back(dT, fam);
        ref.copiesDrawn = static_cast<int>(draws.size());
        for (const auto& [dT, fam] : draws)
        {
            if (fromFile)
                break;
            const SeedFamilyScope family(fam);
            Times tm;
            const ShiftNudgeScope nudge(dT);   // (the copy's own shift timing: x-timing-nudge.md)
            const tee::test::Run r = copy(dT, tm).run(tm.end);
            requireReferenceRuns(r, tm, what);
            const double from = tm.started + 0.5, to = tm.off > 0.0 ? tm.off : tm.end;
            if (dT == 0.0 && fam == 0)   // the step's bound stays the single draw's (the ruling is the excess's)
                ref.step = std::max(r.left().during(from, to).largestStep(), r.right().during(from, to).largestStep());
            excess.push_back(stepExcess(r, from, to));
            events.push_back(worstByEvent(r, tm, arch, ref.step));
            if (!lockGuard.path.empty())
                touchReferenceLock(lockGuard.path);
        }
        if (!fromFile && keep)
            keepReference(kept, ref.step, excess, events);
        // each copy's every window at an event, out of the per-event figures: pooled, and counted a copy, for the
        // expected worst of N (X, 23 Dec: the dual's limiter with car.model is 135 windows against its reference's 2)
        for (auto& ev : events)
        {
            std::map<std::string, int> count;
            for (auto it = ev.begin(); it != ev.end();)
                if (it->first.rfind("#w ", 0) == 0)
                {
                    const std::string event = it->first.substr(3, it->first.rfind('|') - 3);
                    if (it->second >= 0.0)
                        ref.perWindow[event].push_back(it->second);
                    ++count[event];
                    it = ev.erase(it);
                }
                else
                    ++it;
            for (const auto& [e, k] : count)
                ref.windowCounts[e].push_back(k);
        }
        for (auto& [e, xs] : ref.perWindow)
            std::sort(xs.begin(), xs.end());
        ref.script = script;
        // the steady reference (x-known-ceiling): the same copies in kSteadyFamilies seed families, asked only when a red
        // is to be confirmed or a list-mode night lists; kept and keyed apart (referenceKey holds its families)
        if (copies && gReferenceFamiliesNow == 1)
        {
            const int n = gReferenceCopiesNow;
            const std::size_t nt = gByTimeCopiesNow;
            ref.steady = [name, kind, arch, copy, what, script, n, nt]() -> const ReferenceBound& {
                const ReferenceCopiesScope c(n);
                const ByTimeCopiesScope t(nt);
                const ReferenceFamiliesScope f(kSteadyFamilies);
                return referenceBound(name, kind, arch, copy, what, script);
            };
        }
        ref.whole = lowestExcess(excess);
        for (double x : excess)
            ref.wholeHigh = std::max(ref.wholeHigh, x);
        for (const auto& ev : events)
            for (const auto& [e, x] : ev)
            {
                if (!ref.byName.count(e) || x < ref.byName[e])
                    ref.byName[e] = x;
                if (!ref.byNameHigh.count(e) || x > ref.byNameHigh[e])
                    ref.byNameHigh[e] = x;
            }
        // the nightly's bound (X, 23 Dec; docs/handoffs/x-combo-copies.md): kMedianFactor x the median over the copies,
        // stated through the same two figures (lowest = highest = half of it, so copyBound() gives it and nothing reads
        // "(raised)"): a re-draw of 80 copies moves it 1.6 % at the median, 5.0 % at the 95th (12 references, 79 cells)
        std::vector<double> wholeAll;
        std::map<std::string, std::vector<double>> byEventAll;
        if (copies)
        {
            for (double x : excess)
                if (x >= 0.0)
                    wholeAll.push_back(x);
            for (const auto& ev : events)
                for (const auto& [e, x] : ev)
                    if (x >= 0.0)
                        byEventAll[e].push_back(x);
            const double w = medianOf(wholeAll);
            ref.whole = ref.wholeHigh = w >= 0.0 ? 0.5 * kMedianFactor * w : -1.0;
            for (const auto& [e, xs] : byEventAll)
                ref.byName[e] = ref.byNameHigh[e] = 0.5 * kMedianFactor * medianOf(xs);
        }
        // by time: the copies played again on the first ask, and kept for the process (the nightly: its first
        // kByTimeCopies only, each a whole run held in memory; the median of those)
        auto timed = std::make_shared<std::vector<TimedCopy>>();
        auto played = std::make_shared<bool>(false);
        const std::size_t byTimeN = gByTimeCopiesNow;
        ref.byTimeCopies = copies ? static_cast<int>(std::min(byTimeN, nudges.size())) : static_cast<int>(nudges.size());
        ref.byTime = [timed, played, copy, nudges, what, copies, byTimeN](double a, double b) {
            if (!*played)
            {
                *played = true;
                for (std::size_t i = 0; i < nudges.size() && (!copies || i < byTimeN); ++i)
                {
                    const double dT = nudges[i];
                    Times tm;
                    const ShiftNudgeScope nudge(dT);   // (the copy's own shift timing: x-timing-nudge.md)
                    tee::test::Run r = copy(dT, tm).run(tm.end);
                    requireReferenceRuns(r, tm, what + " (by time)");
                    timed->push_back(timedCopy(std::move(r), tm));
                }
            }
            if (copies)
            {
                const double m = medianByTime(*timed, a, b);
                return m >= 0.0 ? 0.5 * kMedianFactor * m : -1.0;
            }
            return lowestByTime(*timed, a, b);
        };
        ref.byTimeHigh = [byT = ref.byTime, timed, copies](double a, double b) {
            const double x = byT(a, b);   // the copies played (once)
            return copies ? x : pickByTime(*timed, a, b, true);
        };
        if (copies)
        {
            // the bounds as copyBound() gives them, max(2 x lowest, highest copy); "(raised)" where the highest set it
            std::vector<double> sorted = wholeAll;
            std::sort(sorted.begin(), sorted.end());
            std::printf("reference | %-13s | %-6s | excess over its %zu copies (seeds k = -%d to %d%s)%s: lowest %.2f, median %.2f, highest %.2f",
                        what.c_str(), script.empty() ? kindName(kind) : script.c_str(), excess.size(), static_cast<int>(nudges.size() / 2), static_cast<int>(nudges.size() / 2),
                        gReferenceFamiliesNow > 1 ? ", in each of its seed families: the steady reference" : "", fromFile ? " (kept)" : "", sorted.empty() ? -1.0 : sorted.front(), medianOf(sorted), sorted.empty() ? -1.0 : sorted.back());
            // "(from N copies)" where a bound was drawn from fewer than all of them: a copy with none measured (-1) has
            // no say (lowestExcess(), worstByEvent()), so the lead's ruling of 29 Nov 04:00 asks the line to show it
            const auto fromFewer = [&](std::size_t n) {
                static char b[32];
                b[0] = 0;
                if (n < excess.size())
                    std::snprintf(b, sizeof b, " (from %zu copies)", n);
                return b;
            };
            std::size_t measured = 0;
            for (double e : excess)
                measured += e >= 0.0 ? 1 : 0;
            std::printf("; the whole-run bound %.2f x the median, %.2f%s; per event, the same of each copy's worst:", kMedianFactor,
                        copyBound(ref.whole, ref.wholeHigh), fromFewer(measured));
            for (const auto& [e, x] : ref.byName)
            {
                const double hi = ref.byNameHigh.count(e) ? ref.byNameHigh.at(e) : x;
                std::size_t have = 0;
                for (const auto& ev : events)
                    have += ev.count(e);
                std::printf(" %s %.2f%s%s,", e.c_str(), copyBound(x, hi), hi > 2.0 * x ? " (raised)" : "", fromFewer(have));
            }
            std::printf("\n");
        }
        return (*cache)[key] = ref;
    }

    std::pair<double, double> copyInterval(const std::vector<double>& sorted)
    {
        if (sorted.size() >= 40)
            return {sorted[13], sorted[26]};   // the 14th and 27th of 40, about 95 %
        if (sorted.size() >= 15)
            return {sorted[3], sorted[11]};    // the 4th and 12th of 15, about 96 %
        return {-1.0, -1.0};
    }

    namespace
    {
        std::function<void(std::size_t, Verdict&)>& copyHook()
        {
            static std::function<void(std::size_t, Verdict&)> hook;
            return hook;
        }
    } // namespace

    void setCopyHook(std::function<void(std::size_t, Verdict&)> hook)
    {
        copyHook() = std::move(hook);
    }

    void clipFault(Verdict& v)
    {
        if (v.clippedBlocks == 0)
            return;
        for (const Failure& f : v.failures)
            if (f.check == "clip")
                return;
        char b[128];
        std::snprintf(b, sizeof b, "%u blocks with a sample beyond full scale, clamped by the host's guard", v.clippedBlocks);
        v.failures.push_back({"clip", b});
    }

    std::pair<int, int> bimodalShare(const std::vector<Verdict>& copies, const std::string& event)
    {
        // of the first 15 copies, whatever another event took the row to (VER-S, 30 Dec 23:56)
        int over = 0, of = 0;
        for (std::size_t i = 0; i < copies.size() && i < 15; ++i)
        {
            double best = -1.0;
            for (const Verdict::Window& w : copies[i].windows)
                if (w.event == event && w.bound > 0.0 && w.excess >= 0.0)
                    best = std::max(best, w.excess / w.bound);
            if (best < 0.0)
                continue;
            ++of;
            over += best > 1.0 ? 1 : 0;
        }
        return {over, of};
    }

    Stage stageOf(const std::vector<double>& sorted, double width)
    {
        const auto [lo, hi] = copyInterval(sorted);
        if (lo < 0.0)
            return Stage::Undecided;
        if (lo > 1.0 + width)
            return Stage::Red;
        if (hi < 1.0)
            return Stage::Under;
        return Stage::Undecided;
    }

    bool copiesAreDraws(const std::vector<Verdict>& copies)
    {
        if (copies.size() < 2 || copies.front().windows.empty())
            return true;
        for (std::size_t i = 1; i < copies.size(); ++i)
        {
            const auto& w0 = copies.front().windows;
            const auto& wi = copies[i].windows;
            if (w0.size() != wi.size())
                return true;
            for (std::size_t j = 0; j < w0.size(); ++j)
                if (w0[j].excess != wi[j].excess)
                    return true;
        }
        return false;
    }

    std::vector<Failure> faultsInCopies(const std::vector<Verdict>& copies, bool peaks)
    {
        std::vector<Failure> out;
        for (std::size_t i = 1; i < copies.size(); ++i)
            for (const Failure& f : copies[i].failures)
                if (f.check == "finite" || (peaks && (f.check == "peak" || f.check == "clip")) || f.check == "guard" ||
                    f.check == "tel-finite")
                {
                    char b[48];
                    std::snprintf(b, sizeof b, " [in copy %zu of %zu]", i + 1, copies.size());
                    out.push_back({f.check, f.detail + b, f.event});
                }
        return out;
    }

    unsigned copySeed(double dT)
    {
        const long k = std::lround(dT / kNudgeStep);
        // a family past the night's own at the same temperature (x-known-ceiling): 7919 apart, under 2^31 for every k
        // a reference or the list mode takes (|k| <= 40: 1 + 1000003 x 1040 + 7919 x 3 < 1.05e9)
        if (gSeedFamily > 0)
            return static_cast<unsigned>(1 + 1000003L * (k + 1000) + 7919L * gSeedFamily);
        return k == 0 ? 0u : static_cast<unsigned>(1 + 1000003L * (k + 1000));
    }

    std::vector<double> referenceNudges(bool nightly)
    {
        if (!nightly)
            return {0.0};
        // kReferenceCopies copies: 0, then +-kNudgeStep, +-2 kNudgeStep, ... (their span +-0.2 K: over +-0.4 K the large
        // diesel's pull cut fell 1.31 to 1.11 at the warm end; copies 0.005 K apart are independent, lag-1 r 0.007)
        // (the 20 of the others: 0, then +-0.005 ... +-0.05 K, inside the 80's span)
        std::vector<double> out{0.0};
        for (int k = 1; static_cast<int>(out.size()) < gReferenceCopiesNow; ++k)
        {
            out.push_back(-kNudgeStep * k);
            if (static_cast<int>(out.size()) < gReferenceCopiesNow)
                out.push_back(kNudgeStep * k);
        }
        return out;
    }

    ReferenceCopy baselineCopy(std::function<tee::test::Scenario()> off, const Times& times, bool pops)
    {
        return [off = std::move(off), times, pops](double dT, Times& tm) {
            tm = times;
            tee::test::Scenario s = off();
            if (pops)
                s.at(0.0).spec("ecu.pops", 0.3);
            s.at(0.0).spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT));
            return s;
        };
    }

    const ReferenceBound& referenceBound(const std::string& build, Kind kind)
    {
        const bool combination = archetype(build) != nullptr && (kind == Kind::Tour || kind == Kind::Pull);
        const ReferenceCopiesScope scope(combination ? kReferenceCopies : kOtherReferenceCopies);
        return referenceBound(build, kind, archetype(build),
                              [build, kind](double dT, Times& tm) {
                                  tee::test::Scenario sc = referenceScenario(kind, build, tm);
                                  if (dT != 0.0)
                                      sc.at(0.0).spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT));
                                  return sc;
                              },
                              build, kindName(kind));
    }

    const ReferenceBound& ownReference(const std::string& name, const Archetype* a, const ReferenceCopy& copy,
                                       const std::string& script, int nightCopies, std::size_t byTimeCopies)
    {
        // (the Kind is a key's part only: the script is the copy's; the name tells the sets apart)
        const ReferenceCopiesScope c(nightCopies > 0 ? nightCopies : gReferenceCopiesNow);
        const ByTimeCopiesScope t(byTimeCopies > 0 ? byTimeCopies : gByTimeCopiesNow);
        return referenceBound(name, Kind::Tour, a, copy, name, script);
    }

    void everySwitchOff(tee::test::Scenario& sc)
    {
        for (const Switch& w : switches())
            sc.spec(w.path, 0);
    }

    double copyBound(double lowest, double highest)
    {
        if (!(lowest >= 0.0))
            return -1.0;
        return std::max(2.0 * lowest, highest);
    }

    bool scriptMade(const std::string& event)
    {
        return event == "start" || event == "lift" || event == "flip";
    }

    WindowBound windowBound(const ReferenceBound& rb, const std::string& event, double from, double to)
    {
        // the bound of a lowest and a highest copy, and whether the highest set it
        const auto of = [](double lo, double hi, const char* basis) {
            return WindowBound{copyBound(lo, hi), basis, lo >= 0.0 && hi > 2.0 * lo};
        };
        if (const auto it = rb.byName.find(event); it != rb.byName.end() && it->second >= 0.0)
        {
            const auto hi = rb.byNameHigh.find(event);
            return of(it->second, hi != rb.byNameHigh.end() ? hi->second : it->second, "event");
        }
        if (scriptMade(event) && rb.byTime)
        {
            const double lo = rb.byTime(from, to);
            if (lo >= 0.0)
                return of(lo, rb.byTimeHigh ? rb.byTimeHigh(from, to) : lo, "time");
        }
        WindowBound any;
        for (const auto& [name, lo] : rb.byName)
        {
            const auto hi = rb.byNameHigh.find(name);
            const WindowBound w = of(lo, hi != rb.byNameHigh.end() ? hi->second : lo, "any event");
            if (w.bound > any.bound)
                any = w;
        }
        if (any.bound >= 0.0)
            return any;
        const WindowBound whole = of(rb.whole, rb.wholeHigh >= 0.0 ? rb.wholeHigh : rb.whole, "whole run");
        return whole.bound >= 0.0 ? whole : WindowBound{};
    }

    bool referenceFits(const std::string& label, const std::string& script)
    {
        // strict (the lead, 29 Nov 02:24): no reference ("") fits only a label the table says is judged by none; a
        // real label needs a reference of its own script, or to be that reference's own row
        const char* want = scenarioScript(label);
        if (want == nullptr)
            return false;
        if (script.empty())
            return std::string(want) == "none";
        return script == want || script == kReferenceItself;
    }

    const char* scenarioScript(const std::string& label)
    {
        // each scenario label a case reports, and the script its reference plays (the lead's rulings, 29 Nov 00:01 and
        // 00:39): the generator's and the corpus's four; the targets' own baselines (the same timeline, the switches under
        // test off); the scenarios on a timeline of their own, each with a reference of that timeline; "none" where no
        // per-event reference judges the row (the step alone, or no click check)
        static const std::map<std::string, std::string> table = {
            {"tour", "tour"}, {"pull", "pull"}, {"launch", "launch"}, {"cold", "cold"}, {"warm", "warm"},
            {"X-003", "cold"},
            {"flip", "flip"}, {"dyno", "dyno"}, {"short-key", "short-key"}, {"step", "step"},
            {"boost-extras", "boost-extras"}, {"X-001", "X-001"}, {"X-007", "X-007"},
            {"launch-control", "launch-control"}, {"dog-box", "dog-box"}, {"wet-traction-on", "wet-traction-on"},
            {"wet-traction-off", "wet-traction-off"}, {"wet-rolling-traction-on", "wet-rolling-traction-on"},
            {"wet-rolling-traction-off", "wet-rolling-traction-off"}, {"limiter-0", "limiter-0"},
            {"limiter-1", "limiter-1"}, {"limiter-2", "limiter-2"}, {"limiter-3", "limiter-3"},
            {"random", "none"}, {"corners", "none"}, {"soak", "none"}, {"load", "none"}, {"keyfields", "none"},
            {"idle", "none"},
        };
        const auto it = table.find(label);
        return it == table.end() ? nullptr : it->second.c_str();
    }

    double referenceExcess(const std::string& build, Kind kind)
    {
        return referenceBound(build, kind).whole;
    }

    namespace
    {
        double gCostOfR = 0.0;
    }

    double referenceStepWithPops(const std::string& build, Kind kind)
    {
        double worst = 0.0;
        for (double dT : {0.0, 0.01, 0.02})
        {
            Times tm;
            tee::test::Scenario sc = referenceScenario(kind, build, tm);
            sc.at(0.0).spec("ecu.pops", 0.3).spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT));
            const tee::test::Run r = sc.run(tm.end);
            requireReferenceRuns(r, tm, build + " " + kindName(kind) + " (pops)");
            const double from = tm.started + 0.5, to = tm.off > 0.0 ? tm.off : tm.end;
            worst = std::max({worst, r.left().during(from, to).largestStep(), r.right().during(from, to).largestStep()});
        }
        return worst;
    }

    double costOfRIfMeasured()
    {
        return gCostOfR;
    }

    double costOfR()
    {
        double& cost = gCostOfR;
        if (cost > 0.0)
            return cost;
        std::vector<double> c;
        for (int i = 0; i < 3; ++i)
        {
            tee::test::Run r = tee::test::Scenario()
                                   .at(0.0).control("mode", 1).ignition(tee::On)
                                   .at(0.25).ignition(tee::Start)
                                   .at(2.0).ignition(tee::On)
                                   .at(3.0).throttle(1.0).ramp(0.2)
                                   .at(5.0).throttle(0.0)
                                   .run(6.0);
            if (r.result().simulatedSeconds > 0.0)
                c.push_back(r.result().wallSeconds / r.result().simulatedSeconds);
        }
        std::sort(c.begin(), c.end());
        cost = c.empty() ? 1.0 : c[c.size() / 2];
        return cost;
    }

    namespace
    {
        Verdict judgeWith(const tee::test::Run& run, const Times& tm, const Archetype* a, bool expectRunning,
                          double refStep, double refExcess, const ReferenceBound* rb);
    }

    Verdict judge(const tee::test::Run& run, const Times& tm, const Archetype* a, bool expectRunning, double refStep,
                  double refExcess)
    {
        return judgeWith(run, tm, a, expectRunning, refStep, refExcess, nullptr);
    }

    Verdict judge(const tee::test::Run& run, const Times& tm, const Archetype* a, bool expectRunning,
                  const ReferenceBound& reference)
    {
        Verdict v = judgeWith(run, tm, a, expectRunning, reference.step, reference.whole, &reference);
        v.referenceScript = reference.script;
        return v;
    }

    Verdict judgeCopies(const ReferenceCopy& make, const Archetype* a, bool expectRunning, const ReferenceBound& reference,
                        bool force, const std::vector<std::string>& bimodal, const std::vector<HeldRow>& held,
                        const std::vector<std::pair<std::string, double>>& forty)
    {
        Times tm;
        const tee::test::Run r0 = make(0.0, tm).run(tm.end);
        Verdict v0 = judge(r0, tm, a, expectRunning, reference);
        if (copyHook())
            copyHook()(0, v0);
        clipFault(v0);
        const auto isClick = [](const Failure& f) { return f.check == "click" || f.check == "click-shift-cut"; };
        bool near = v0.dcMax > 0.0035;
        for (const Failure& f : v0.failures)
            near = near || isClick(f) || f.check == "dc";
        for (const Verdict::Window& w : v0.windows)
            near = near || (w.bound > 0.0 && w.excess >= 0.0 && w.excess > kCopyGate * w.bound);
        // (x-known-ceiling: a held row always takes its copies; in the list mode every row takes 5, its candidates read
        // from them)
        near = near || force || !bimodal.empty() || !held.empty() || !forty.empty() || listMode();
        if (!nightlyCase() || !near)
            return v0;
        std::vector<Verdict> copies{v0};
        for (const double dT : kBoundNudges)
        {
            if (dT == 0.0)
                continue;
            Times t;
            const ShiftNudgeScope nudge(dT);   // (the copy's own shift timing: x-timing-nudge.md)
            const tee::test::Run r = make(dT, t).run(t.end);
            copies.push_back(judge(r, t, a, expectRunning, reference));
            if (copyHook())
                copyHook()(copies.size() - 1, copies.back());
            clipFault(copies.back());
        }
        const int n = static_cast<int>(copies.size());
        // copies that are all copy 0 are no copies (VER-S, 30 Dec 23:56: a seed lost reads "1.20 to 1.20" for a true 0.50)
        if (!copiesAreDraws(copies))
        {
            Verdict bad = v0;
            bad.failures.push_back({"copies", "every copy reads as copy 0 to the bit: the copies are not draws (a seed lost?)"});
            return bad;
        }
        const auto isBimodal = [&](const std::string& event) {
            return std::find(bimodal.begin(), bimodal.end(), event) != bimodal.end();
        };
        const auto clicksAt = [&](const std::string& event) {
            int k = 0;
            for (const Verdict& c : copies)
            {
                bool at = false;
                for (const Failure& f : c.failures)
                    at = at || (isClick(f) && f.event == event);
                k += at ? 1 : 0;
            }
            return k;
        };
        int dcs = 0;
        for (const Verdict& c : copies)
        {
            bool dc = false;
            for (const Failure& f : c.failures)
                dc = dc || f.check == "dc";
            dcs += dc ? 1 : 0;
        }
        // every event a click was failed at, in any copy, once each, the dT 0 copy's failure first
        std::vector<Failure> clicks;
        for (const Verdict& c : copies)
            for (const Failure& f : c.failures)
            {
                bool seen = false;
                for (const Failure& g : clicks)
                    seen = seen || g.event == f.event;
                if (isClick(f) && !seen)
                    clicks.push_back(f);
            }
        Verdict v = v0;
        v.failures.clear();
        char note[256];
        for (const Failure& f : v0.failures)
            if (!isClick(f) && f.check != "dc")
                v.failures.push_back(f);
        // the third stage (the lead's ruling, 23 Dec 22:57): an event's figure in a copy is its worst window's excess over
        // that window's bound; a median of five at or under kNearLow passes; over it the row takes copies to 15, then to 40, and is red or passed when the median's interval (order statistics 4 and 12 of 15,
        // about 96 %; 14 and 27 of 40, about 95 %) clears the bound; still undecided at 40 it is NEAR: said, not red
        const auto ratiosAt = [&](const std::string& event, std::size_t first = 0) {   // (0: every copy)
            std::vector<double> r;
            for (std::size_t i = 0; i < copies.size() && (first == 0 || i < first); ++i)
            {
                const Verdict& c = copies[i];
                double best = 0.0;
                for (const Verdict::Window& w : c.windows)
                    if (w.event == event && w.bound > 0.0 && w.excess >= 0.0)
                        best = std::max(best, w.excess / w.bound);
                r.push_back(best);
            }
            std::sort(r.begin(), r.end());
            return r;
        };
        const auto playTo = [&](std::size_t want) {
            for (std::size_t j = copies.size() - 5; copies.size() < want; ++j)
            {
                // +-0.005, +-0.015, ... K: none on kBoundNudges, all within +-0.2 K; past the 40th (the list mode's 80) the
                // same temperatures again in seed family 1 (x-known-ceiling), so no copy leaves that span
                const std::size_t jj = j % 35;
                const double dT = (jj % 2 == 0 ? 1.0 : -1.0) * (0.005 + 0.01 * static_cast<double>(jj / 2));
                const SeedFamilyScope family(static_cast<int>(j / 35));
                Times t;
                const ShiftNudgeScope nudge(dT);   // (the copy's own shift timing: x-timing-nudge.md)
                const tee::test::Run r = make(dT, t).run(t.end);
                copies.push_back(judge(r, t, a, expectRunning, reference));
                // (once each: VER-S's low of 31 Dec 06:03, the hook and the clip's check were pasted twice)
                if (copyHook())
                    copyHook()(copies.size() - 1, copies.back());
                clipFault(copies.back());
            }
        };
        // a filed record's row plays its 40 at once (VER-S's note: its figures are medians of 40)
        if (!forty.empty())
            playTo(40);
        const auto heldAt = [&](const std::string& event) -> const HeldRow* {
            for (const HeldRow& h : held)
                if (event == h.event)
                    return &h;
            return nullptr;
        };
        // the bound's own width at the row's N (the lead's ruling, 24 Dec 00:13): a re-draw of the reference moves it
        // about 2 % where N is the reference's own count, 5 % at 20, 6.5 % at 95 and over (measured by resampling and
        // by 500 copies, docs/handoffs/x-combo-copies.md); red only when the interval clears the bound by that width
        const auto widthAt = [&](const std::string& event) {
            double width = 0.02;
            if (const auto wc = v0.windowCount.find(event); wc != v0.windowCount.end() && wc->second.second > 0 &&
                wc->second.first > wc->second.second)
            {
                const double t = std::log(static_cast<double>(wc->second.first) / static_cast<double>(wc->second.second)) /
                                 std::log(95.0 / 2.0);
                width = 0.02 + 0.045 * std::min(1.0, std::max(0.0, t));
            }
            return width;
        };
        // an event's bound in the steady reference over its bound in the night's (x-known-ceiling): the factor its
        // figures are divided by to be read against the steady one (-1: not to be had: a reference made by hand without
        // one, or an event the steady reference did not name). By name, as the per-event bound is drawn; a row whose
        // windows outnumber its reference's is bounded by the pooled windows (the expected worst of N), and is read by the
        // same factor (an approximation: said)
        const auto steadyFactor = [&](const std::string& event, const ReferenceBound** steadyOut) {
            if (!reference.steady)
                return -1.0;
            const ReferenceBound& st = reference.steady();
            *steadyOut = &st;
            std::string basis = "event";
            for (const Verdict::Window& w : v0.windows)
                if (w.event == event)
                {
                    basis = w.basis;
                    break;
                }
            return steadyBoundFactor(reference, st, event, basis);
        };
        const auto basisAt = [&](const std::string& event) {
            for (const Verdict::Window& w : v0.windows)
                if (w.event == event)
                    return w.basis.empty() ? std::string("event") : w.basis;
            return std::string("event");
        };
        // an event's figure in each of the first `n` of `from` (all where n is 0), sorted: its worst window's excess
        // (byExcess) or that over the window's bound
        const auto figuresAt = [](const std::vector<Verdict>& from, const std::string& event, bool byExcess, std::size_t n) {
            std::vector<double> r;
            for (std::size_t i = 0; i < from.size() && (n == 0 || i < n); ++i)
            {
                double best = 0.0;
                for (const Verdict::Window& w : from[i].windows)
                    if (w.event == event && w.bound > 0.0 && w.excess >= 0.0)
                        best = std::max(best, byExcess ? w.excess : w.excess / w.bound);
                r.push_back(best);
            }
            std::sort(r.begin(), r.end());
            return r;
        };
        // kConfirmCopies fresh draws of the row (x-known-ceiling: the confirming), at the temperatures of its copies 5 to
        // 39 and on in seed families 2 and 3 (none of the night's own seeds), played once a row and kept apart from
        // `copies`, so no stage above reads them
        std::vector<Verdict> fresh;
        const auto playFresh = [&]() {
            for (std::size_t j = 0; fresh.size() < static_cast<std::size_t>(kConfirmCopies); ++j)
            {
                const std::size_t jj = j % 35;
                const double dT = (jj % 2 == 0 ? 1.0 : -1.0) * (0.005 + 0.01 * static_cast<double>(jj / 2));
                const SeedFamilyScope family(2 + static_cast<int>(j / 35));
                Times t;
                const ShiftNudgeScope nudge(dT);   // (the copy's own shift timing: x-timing-nudge.md)
                const tee::test::Run r = make(dT, t).run(t.end);
                fresh.push_back(judge(r, t, a, expectRunning, reference));
                if (copyHook())
                    copyHook()(100 + fresh.size() - 1, fresh.back());   // (a hook sees a fresh copy as 100 and on)
                clipFault(fresh.back());
            }
        };
        // the 80 pooled: the row's first 40 and the fresh 40, sorted
        const auto pooledAt = [&](const std::string& event, bool byExcess) {
            std::vector<double> p = figuresAt(copies, event, byExcess, 40);
            const std::vector<double> f = figuresAt(fresh, event, byExcess, 0);
            p.insert(p.end(), f.begin(), f.end());
            std::sort(p.begin(), p.end());
            return p;
        };
        // the gap test on the first five copies, every event the run has (a warning only: the lead's ruling, 13:36)
        std::vector<std::string> gapWarn;
        {
            std::set<std::string> seen;
            for (const Verdict::Window& w0 : v0.windows)
            {
                if (!seen.insert(w0.event).second || isBimodal(w0.event))
                    continue;
                // (the FIRST five: a filed record's row has its 40 by now, and the test is of five: VER-S, 31 Dec 18:48)
                std::vector<double> r = ratiosAt(w0.event, 5);
                const double m = r[r.size() / 2];
                int low = 0, high = 0;
                for (double x : r)
                {
                    low += x < 0.6 * m ? 1 : 0;
                    high += x > m ? 1 : 0;
                }
                if (low >= 2 && high >= 2 && r.back() > 0.80)
                {
                    std::string line = w0.event + ": the five copies";
                    char b[24];
                    for (double x : r)
                    {
                        std::snprintf(b, sizeof b, " %.2f", x);
                        line += b;
                    }
                    gapWarn.push_back(line + " of its bound");
                }
            }
        }
        // a recorded bimodal event: 15 copies, whatever the nominal, and the share over the bound
        if (!bimodal.empty())
            playTo(15);
        std::vector<Verdict> offCopies;   // the second line's engines off the line, played once per row when wanted
        const auto offLineAt = [&](const std::string& event) {
            if (kCopyKind != 2)
                return;
            if (offCopies.empty())
                for (int e = 1; e <= kOffLineEngines; ++e)
                {
                    Times t;
                    tee::test::Scenario s = make(0.0, t);
                    s.seed(copySeed(e * kNudgeStep));   // another engine: its biases drawn from this seed
                    const tee::test::Run r = s.run(t.end);
                    offCopies.push_back(judge(r, t, a, expectRunning, reference));
                }
            std::vector<double> off;
            for (const Verdict& c : offCopies)
            {
                double best = 0.0;
                for (const Verdict::Window& w : c.windows)
                    if (w.event == event && w.bound > 0.0 && w.excess >= 0.0)
                        best = std::max(best, w.excess / w.bound);
                off.push_back(best);
            }
            v.offLine[event] = off;
        };
        // the held rows (x-known-ceiling): each to kHeldCopies copies, red when tonight's 14th of 40 is over the listed
        // night's 27th (in excess: the bound's own draw is out of it), confirmed when the 31st of the 80 pooled with
        // kConfirmCopies fresh draws is over it too; else held, or back under kHeldBackUnder of its bound
        for (const HeldRow& h : held)
        {
            playTo(static_cast<std::size_t>(kHeldCopies));
            const std::vector<double> xs = figuresAt(copies, h.event, true, 40), rs = figuresAt(copies, h.event, false, 40);
            Verdict::HeldRead hr;
            hr.id = h.id;
            hr.event = h.event;
            hr.low = xs[13];
            hr.median = 0.5 * (xs[19] + xs[20]);
            hr.high = xs[26];
            hr.listedHigh = h.high;
            hr.ofBound = 0.5 * (rs[19] + rs[20]);
            hr.copies = static_cast<int>(xs.size());
            char b[320];
            if (hr.low > h.high)
            {
                playFresh();
                const std::vector<double> p = pooledAt(h.event, true);
                std::snprintf(b, sizeof b, "held %s: its 14th of 40 %.3f over the listed night's 27th %.3f (its listed median "
                              "%.3f); the 31st of 80 pooled with %d fresh draws %.3f", h.id, hr.low, h.high, h.median,
                              kConfirmCopies, p[30]);
                if (p[30] > h.high)
                {
                    hr.word = "red";
                    // a check of its own: no older record (Known, Filed, the shift cut's ruling) holds it (VER-S, 31 Dec
                    // 11:12: as a "click" X-043 took a held row grown to three times its interval as known)
                    v.failures.push_back({"held", std::string(b) + ": confirmed: it grew", h.event});
                }
                else
                {
                    hr.word = "red, not confirmed";
                    Verdict::Near nr{h.event, hr.ofBound, rs[13], rs[26], hr.copies, std::string(b) + ": not confirmed"};
                    v.nearRows.push_back(nr);
                }
            }
            else
                hr.word = hr.ofBound < kHeldBackUnder ? "back under 0.90 of its bound" : "held";
            v.heldRows.push_back(hr);
        }
        for (Failure f : clicks)
        {
            if (isBimodal(f.event) || heldAt(f.event) != nullptr)
                continue;
            std::vector<double> r = ratiosAt(f.event);
            const double m5 = r[r.size() / 2];
            const int k = clicksAt(f.event);
            // (no red on the median of five alone: on a row as wide as the mild six's cut, a median of five over 1.15 of
            // the bound comes 10.6 % of the time at 0.95 of it; every red is the interval's, at 15 copies or 40)
            if (m5 <= kNearLow)
            {
                // (a print only: no verdict reads this count; k is of every copy the row has, as is its n)
                std::printf("copies: %s at %s: over its bound in %d of %d copies, not a failure (their median %.2f of it)\n",
                            f.check.c_str(), f.event.c_str(), k, static_cast<int>(copies.size()), m5);
                continue;
            }
            const double width = widthAt(f.event);
            playTo(15);
            r = ratiosAt(f.event);
            // (by the count the row HAS: an earlier event may have taken it to 40 already, and the 4th and 12th of 40
            // are its 9 to 29 % quantiles, not an interval: VER-S's finding, 30 Dec 23:56)
            if (r.size() < 40 && stageOf(r, width) == Stage::Undecided)
            {
                playTo(40);
                r = ratiosAt(f.event);
            }
            const auto [lo, hi] = copyInterval(r);
            const double med = 0.5 * (r[(r.size() - 1) / 2] + r[r.size() / 2]);
            offLineAt(f.event);
            const Stage stage = stageOf(r, width);
            if (stage == Stage::Red)
            {
                // confirmed before it counts (x-known-ceiling): the row to 40, kConfirmCopies fresh draws pooled with them
                // to 80, read against the steady reference (the bound's own scatter halved): red when the 31st of the 80
                // clears it by the width, else NEAR with both readings
                const ReferenceBound* st = nullptr;
                const double s = steadyFactor(f.event, &st);
                if (s > 0.0)
                {
                    playTo(40);
                    playFresh();
                    std::vector<double> p = pooledAt(f.event, false);
                    for (double& x : p)
                        x /= s;
                    char conf[200];
                    std::snprintf(conf, sizeof conf, "the 80 pooled with %d fresh draws, against its steady reference (%d "
                                  "copies, by its %s bound): median %.2f of it, its 31st and 50th %.2f to %.2f", kConfirmCopies,
                                  st->copiesDrawn, basisAt(f.event) == "event" ? "own" : basisAt(f.event).c_str(),
                                  0.5 * (p[39] + p[40]), p[30], p[49]);
                    if (!(p[30] > 1.0 + width))
                    {
                        Verdict::Near nr{f.event, med, lo, hi, static_cast<int>(r.size()), std::string()};
                        nr.note = std::string("red against its reference, not confirmed: ") + conf;
                        v.nearRows.push_back(nr);
                        continue;
                    }
                    std::snprintf(note, sizeof note, " [over its bound over %zu copies: their median %.2f of it, its interval "
                                  "%.2f to %.2f; confirmed: %s]", r.size(), med, lo, hi, conf);
                }
                else
                    std::snprintf(note, sizeof note, " [over its bound over %zu copies: their median %.2f of it, its interval "
                                  "%.2f to %.2f; no steady reference to confirm it]", r.size(), med, lo, hi);
                f.detail += note;
                v.failures.push_back(f);
            }
            else if (stage == Stage::Under)
                std::printf("copies: %s at %s: under its bound over %zu copies, not a failure (their median %.2f of it, its "
                            "interval %.2f to %.2f)\n", f.check.c_str(), f.event.c_str(), r.size(), med, lo, hi);
            else
                v.nearRows.push_back({f.event, med, lo, hi, static_cast<int>(r.size()), std::string()});
        }
        // the list mode (x-known-ceiling): every row has taken 5 copies; an event any of whose 5 is over kListCandidate of
        // its bound, or held, is a candidate, taken to kListCopies copies whatever its copy 0 (no stop at 15) and read
        // against the steady reference. make-held.py writes the held list from these lines; it is never typed. Past the
        // stages above, so no verdict above reads more than 40 copies
        if (listMode())
        {
            std::vector<std::string> cand;
            for (std::size_t i = 0; i < copies.size() && i < 5; ++i)
                for (const Verdict::Window& w : copies[i].windows)
                    if (w.bound > 0.0 && w.excess >= 0.0 && w.excess > kListCandidate * w.bound &&
                        std::find(cand.begin(), cand.end(), w.event) == cand.end())
                        cand.push_back(w.event);
            for (const HeldRow& h : held)
                if (std::find(cand.begin(), cand.end(), h.event) == cand.end())
                    cand.push_back(h.event);
            for (const std::string& e : cand)
            {
                // to 15; on to 40 where their median is over kListStop15; on to kListCopies where the 40's is over
                // kListStop40 (a held row always to kListCopies). A row stopped short is listed with the copies it has
                playTo(15);
                const auto midAt = [&](std::size_t n) {
                    const std::vector<double> r = figuresAt(copies, e, false, n);
                    return 0.5 * (r[(r.size() - 1) / 2] + r[r.size() / 2]);
                };
                const bool isHeldHere = heldAt(e) != nullptr;
                if (isHeldHere || midAt(15) > kListStop15)
                {
                    playTo(40);
                    if (isHeldHere || midAt(40) > kListStop40)
                        playTo(static_cast<std::size_t>(kListCopies));
                }
                const ReferenceBound* st = nullptr;
                const double s = steadyFactor(e, &st);
                if (s <= 0.0)
                {
                    std::printf("copies: %s: no steady reference to list it against\n", e.c_str());
                    continue;
                }
                const std::vector<double> x40 = figuresAt(copies, e, true, 40), xAll = figuresAt(copies, e, true, 0),
                                          r40 = figuresAt(copies, e, false, 40), rAll = figuresAt(copies, e, false, 0);
                if (x40.size() < 40)   // (stopped at 15: no interval of 40 to write; listed with what it has)
                {
                    const auto m15 = [](const std::vector<double>& x) { return 0.5 * (x[(x.size() - 1) / 2] + x[x.size() / 2]); };
                    Verdict::Listed l;
                    l.event = e;
                    l.low40 = l.median40 = l.high40 = l.medianAll = m15(xAll);
                    l.ratio40 = l.ratioAll = m15(rAll) / s;
                    l.bound = l.ratioAll > 0.0 ? l.medianAll / l.ratioAll : -1.0;
                    l.width = widthAt(e);
                    l.copies = static_cast<int>(xAll.size());
                    l.referenceCopies = st->copiesDrawn;
                    l.basis = basisAt(e);
                    v.listRows.push_back(l);
                    continue;
                }
                const auto mid = [](const std::vector<double>& x) { return 0.5 * (x[(x.size() - 1) / 2] + x[x.size() / 2]); };
                Verdict::Listed l;
                l.event = e;
                l.low40 = x40[13];
                l.median40 = mid(x40);
                l.high40 = x40[26];
                l.medianAll = mid(xAll);
                l.ratio40 = mid(r40) / s;
                l.ratioAll = mid(rAll) / s;
                l.bound = l.ratioAll > 0.0 ? l.medianAll / l.ratioAll : -1.0;
                l.width = widthAt(e);
                l.copies = static_cast<int>(copies.size());
                l.referenceCopies = st->copiesDrawn;
                l.basis = basisAt(e);
                v.listRows.push_back(l);
            }
        }
        double dcs5[16];
        for (int i = 0; i < n; ++i)
            dcs5[i] = copies[static_cast<std::size_t>(i)].dcMax;
        std::sort(dcs5, dcs5 + n);
        if (dcs > 0)
        {
            std::snprintf(note, sizeof note, " [over in %d of %d copies; their median %.4f]", dcs, n, dcs5[n / 2]);
            if (2 * dcs > n)
            {
                for (const Failure& f : v0.failures)
                    if (f.check == "dc")
                        v.failures.push_back({f.check, f.detail + note, f.event});
                if (v0.dcMax <= 0.005)   // the dT 0 copy under, the median over: the median's failure
                {
                    char b[160];
                    std::snprintf(b, sizeof b, "the running stretch's mean's median over the copies is %.4f of full scale "
                                  "(bound 0.005)%s", dcs5[n / 2], note);
                    v.failures.push_back({"dc", b});
                }
            }
            else
                std::printf("copies: dc:%s, not a failure (the median is under 0.005)\n", note);
        }
        v.copiesTaken = static_cast<int>(copies.size());   // the third stage's included
        for (const Failure& f : faultsInCopies(copies))   // a fault in any copy is red, named with its copy (VER-S, 30 Dec)
            v.failures.push_back(f);
        // and in any confirming draw (VER-S, 31 Dec 11:12: they were read by no one; the lead's ruling of 30 Dec 23:57:
        // any copy)
        if (!fresh.empty())
        {
            std::vector<Verdict> withNominal{v0};
            withNominal.insert(withNominal.end(), fresh.begin(), fresh.end());
            for (Failure f : faultsInCopies(withNominal))
            {
                // (named by the hook's own number, 100 and on: VER-S, 31 Dec 13:05: "copy k of n" counts copy 0 too)
                f.detail += " (a confirming draw: its copy k is the hook's fresh copy 99 + k)";
                v.failures.push_back(f);
            }
        }
        // and in any engine off the line, not finite or the guard (the simulator's faults on any engine); a PEAK there is
        // that other engine's loudness, a figure: said, never red (the lead's rulings, 31 Dec 00:53 and 01:01)
        {
            std::vector<Verdict> off{v0};
            off.insert(off.end(), offCopies.begin(), offCopies.end());
            for (Failure f : faultsInCopies(off, false))
            {
                f.detail += " (an engine off the line)";
                v.failures.push_back(f);
            }
        }
        v.bimodalWarn = gapWarn;
        for (const std::string& e : bimodal)
        {
            v.shareOver[e] = bimodalShare(copies, e);
        }
        // each event's figure in a copy is its worst window of that name (a run cuts or meets its limiter more than once)
        std::map<std::string, std::vector<double>> byEvent;
        for (const Verdict& c : copies)
        {
            std::map<std::string, double> worst;
            for (const Verdict::Window& w : c.windows)
                if (w.excess >= 0.0 && (!worst.count(w.event) || w.excess > worst[w.event]))
                    worst[w.event] = w.excess;
            for (const auto& [e, x] : worst)
                byEvent[e].push_back(x);
        }
        v.copiesExcess = byEvent;
        for (auto& [e, xs] : byEvent)
        {
            std::sort(xs.begin(), xs.end());
            const std::size_t m = xs.size();
            v.medianExcess[e] = m % 2 != 0 ? xs[m / 2] : 0.5 * (xs[m / 2 - 1] + xs[m / 2]);
        }
        // a watch's red ceiling (Filed's "watch"): its event's median over the 40 over it is confirmed by kConfirmCopies
        // fresh draws, and the 80 pooled are kept for report() to read: RED only if they too are over it
        for (const auto& [e, ceiling] : forty)
            if (ceiling > 0.0 && v.medianExcess.count(e) && v.medianExcess[e] > ceiling)
            {
                playFresh();
                const std::vector<double> p = pooledAt(e, true);
                if (!p.empty())
                    v.watchPooled[e] = 0.5 * (p[(p.size() - 1) / 2] + p[p.size() / 2]);
            }
        return v;
    }

    namespace
    {
    Verdict judgeWith(const tee::test::Run& run, const Times& tm, const Archetype* a, bool expectRunning, double refStep,
                      double refExcess, const ReferenceBound* rb)
    {
        Verdict v;
        char b[512];
        if (!run.ok())
        {
            v.failures.push_back({"run", run.error()});
            return v;
        }
        const tee::HostStats& h = run.host();
        v.clippedBlocks = h.clippedBlocks;
        clipFault(v);
        if (h.guardTrips != 0 || h.stops != 0 || h.restarts != 0 || !run.stopReason().empty())
        {
            std::snprintf(b, sizeof b, "guard trips %u, stops %u, restarts %u: %s", h.guardTrips, h.stops, h.restarts,
                          run.stopReason().c_str());
            v.failures.push_back({"guard", b});
        }
        // the engine's own guard (D's ae5c99b): a crank not finite or past five times the redline is put at rest and
        // FLAG_FAULT (4) set in tel.engine.flags: a failure of the guard's kind
        {
            const auto flags = run.tel("engine.flags");
            for (std::size_t i = 0; i < flags.size(); ++i)
                if ((static_cast<int>(flags.values()[i]) & 4) != 0)
                {
                    std::snprintf(b, sizeof b, "the engine's guard put it at rest at %.2f s (FLAG_FAULT)",
                                  flags.times()[i]);
                    v.failures.push_back({"guard", b});
                    break;
                }
        }
        if (!run.left().finite() || !run.right().finite())
            v.failures.push_back({"finite", "a sample is not finite"});
        const double peak = std::max(run.left().peak(), run.right().peak());
        if (peak > 1.0)
        {
            std::snprintf(b, sizeof b, "peak %.3f over full scale", peak);
            v.failures.push_back({"peak", b});
        }

        // The running stretch: from half a second after the key is let go to the key off (or the end).
        const double from = tm.started + 0.5;
        const double to = tm.off > 0.0 ? tm.off : tm.end;
        // DC: the mean of the running stretch (at least 2 s) under 0.005 of full scale (-46 dBFS). A sound that has
        // a mean is a model's offset leaking to the output: inaudible as such, but it eats headroom and thumps at
        // every fade. (A 0.5 s window is no measure of it: an engine's rumble at 1 to 2 Hz moves such a mean.)
        const tee::test::Signal mid = run.audio();
        {
            const auto s = mid.during(from, to).samples();
            double m = 0.0;
            for (float x : s)
                m += x;
            v.dcMax = s.empty() ? 0.0 : std::fabs(m / static_cast<double>(s.size()));
        }
        if (v.dcMax > 0.005)
        {
            std::snprintf(b, sizeof b, "the running stretch's mean is %.4f of full scale (bound 0.005)", v.dcMax);
            v.failures.push_back({"dc", b});
        }
        // A click: the largest step over the local level (card C's measure), each channel, while running. Bound:
        // tee::test::clickLimit (12): a smooth sound stays under 4, a loud engine's firing reaches 6 to 8.
        // The reference's own sounds pass it (its turbos' and blow-off's reach 13 to 17 on the turbo builds), so the
        // bound is the larger of that and twice the reference's own largest step on the same build and scenario
        // (refStep; 0 when there is none to compare with). Twice, not less: a switch that moves the redline (the
        // custom engine's, by piston speed) moves where the limiter cuts, and the cut's steps with it (the turbo six
        // reaches 17 at 8100 rpm against the reference's 11 at 7100); a click proper is 30 to 100.
        v.stepMax = std::max(run.left().during(from, to).largestStep(), run.right().during(from, to).largestStep());
        v.stepExcess = stepExcess(run, from, to, &v.stepAt, &v.firingPeriod);
        const double clickBound = std::max(tee::test::clickLimit, 2.0 * refStep);
        // The lead's ruling (25 Nov 17:24): a click is a step its neighbouring firing periods do not have. Where the
        // engine fires and a period is defined (stepExcess >= 0) and the caller gives the reference's own excess, the
        // excess decides, against twice the reference's on the same build and scenario; where no period exists
        // (stopped, cranking before the first firing, the starter) or no reference excess is given, the step over
        // the local level decides as before. Both are printed in a click's detail for the next two windows. This
        // restates the check on its property; it is not a loosened bound: it still sees the cured clicks on their
        // old tree (X-015: 7.33 against 3.19 on the pull, 4.07 against 3.64 on the tour, its weakest proof; X-014:
        // 7.77 against 4.60) and clears the diesel's firing trains (X-033, X-034, X-035: 1.17 to 2.59 against 3.19).
        v.excessBound = rb != nullptr ? copyBound(rb->whole, rb->wholeHigh >= 0.0 ? rb->wholeHigh : rb->whole)
                                      : (refExcess >= 0.0 ? 2.0 * refExcess : -1.0);
        // Per event (the lead's ruling, 26 Nov 08:07, part B): each event window of the run (events(): each shift,
        // cut, limiter episode, lift, the start, the rest) is judged at its own worst step, so a row is "this event:
        // n of N" and never the run's one worst. The window's edges move no figure: a window only picks its worst
        // sample, from the run's own step profile (the step over its local level, stepProfile, computed on the whole
        // running stretch), and that step's excess is taken over neighbouring firing periods anywhere in the running
        // stretch, never clipped to the window (the steward read 2.64 in a window against 2.50 over the run, k = -4,
        // when edges clipped). A sample in two windows is judged in the first (start, flip, shift, limiter, cut, lift): a limiter's cuts are
        // the limiter's.
        const auto lch = run.left().during(from, to), rch = run.right().during(from, to);
        const std::vector<float> lp = stepProfile(lch.samples(), lch.rate());
        const std::vector<float> rp = stepProfile(rch.samples(), rch.rate());
        const double rate = lch.rate();
        const std::vector<Event> evs = events(run, tm, from, to);
        std::vector<int> owner(lp.size(), -1);
        for (std::size_t e = 0; e < evs.size(); ++e)
        {
            const auto i0 = static_cast<std::size_t>(std::max(0.0, (evs[e].from - from) * rate));
            const auto i1 = std::min(lp.size(), static_cast<std::size_t>(std::max(0.0, (evs[e].to - from) * rate)));
            for (std::size_t k = i0; k < i1; ++k)
                if (owner[k] < 0)
                    owner[k] = static_cast<int>(e);
        }
        std::vector<std::size_t> worst(evs.size(), 0);
        std::vector<float> worstR(evs.size(), -1.0f);
        std::vector<bool> worstLeft(evs.size(), true);
        for (std::size_t k = 0; k < lp.size(); ++k)
        {
            const int e = owner[k];
            if (e < 0)
                continue;
            const bool left = lp[k] >= (k < rp.size() ? rp[k] : 0.0f);
            const float r = left ? lp[k] : rp[k];
            if (r > worstR[static_cast<std::size_t>(e)])
            {
                worstR[static_cast<std::size_t>(e)] = r;
                worst[static_cast<std::size_t>(e)] = k;
                worstLeft[static_cast<std::size_t>(e)] = left;
            }
        }
        // the run's count of windows a name, as the judge has them: a window that owns no sample (a cut inside the
        // limiter's episode: the limiter's) is not one, in the row as in its reference (the expected worst of N)
        std::map<std::string, int> windowsOf;
        for (std::size_t e = 0; e < evs.size(); ++e)
            if (worstR[e] >= 0.0f)
                ++windowsOf[evs[e].name];
        if (rb != nullptr)   // (in every tier: the count check's null case is in the fast one)
            for (const auto& [name, counts] : rb->windowCounts)
            {
                std::vector<int> cs = counts;
                std::sort(cs.begin(), cs.end());
                const auto it = windowsOf.find(name);
                v.windowCount[name] = {it != windowsOf.end() ? it->second : 0, cs[cs.size() / 2]};
            }
        for (std::size_t e = 0; e < evs.size(); ++e)
        {
            if (worstR[e] < 0.0f)
                continue;
            const double at = from + static_cast<double>(worst[e]) / rate;
            const double step = worstR[e];
            const double excess = excessAt(run, worstLeft[e], at, from, to, nullptr);
            // Like for like (X-068, the lead's rulings, 28 Nov 19:15 and 29 Nov 00:01 and 00:39; windowBound()):
            //   - the reference is of the case's OWN script (scenarioScript(): report() fails a borrowed one);
            //   - the bound is max(twice the lowest of the reference's copies, their highest) (copyBound()), so the
            //     reference passes its own bound by construction (the count of 29 Nov: twice the lowest alone failed its
            //     own copies in 8 of 284 event windows, 0 of 1789 by time, and 3 of 58 sets on the whole run);
            //   - matched by NAME: each reference copy's worst window at the event of this name;
            //   - where the reference lacks the name and the SCRIPT makes the event at its own time (the start, a lift,
            //     a flip: scriptMade()), by TIME: the reference's worst step over this window's own span, the same
            //     moment of the same script (the tour's lift among them: the reference lifts there too, its samples
            //     owned by its own limiter and cut);
            //   - where the RUN makes it (a limiter, a cut, a shift the reference did not make, a box's change into
            //     neutral), against the reference's worst window over ANY of its events: its quiet span at that moment
            //     is no measure of an event it does not have, and the whole run would bring back the mismatch X-068
            //     removed;
            //   - a reference with no events at all: its whole run.
            // The window keeps which (basis), and the row's line names each fallback used.
            //   Why the default tier and the nightly differ: the default tier's reference is its 293.15 K copy alone
            // (one draw, as the case: its tripwire, kept cheap), the nightly's the LOWEST over its five copies at
            // kBoundNudges (a bound drawn on a copy that happened to step high is a loose bound). So a row can be over
            // in one tier and under in the other; Known.h gives each row its tier's own count.
            //   What it does with X's four caveats (the review, 28 Nov 18:13):
            //   (1) A name is not always the same event: a lever-driven build's "shift 1-2" is a handover with no cut,
            //       its reference's (the reference's own car, a manual on its presses) an upshift WITH a cut. Judged by
            //       name all the same: the reference's shift is that build's honest twin at its shift (referenceScenario),
            //       and the bound there is the looser for it; said here so a reader does not take it for the box's.
            //   (2) Window counts differ: a copy's worst over N windows rises with N (the limiter's episodes). Not
            //       corrected: the case fails on its own worst window, so the reference's worst is its like; a reader
            //       of a limiter row compares the two counts ([.boundproof] prints them).
            //   (3) "the rest" is each run's complement of its own events, so the two spans differ: matched by name,
            //       as the steady running it is on both sides.
            //   (4) Overlapping events: a sample belongs to the first event that covers it (owner, above) on each side
            //       alike; where a shift overlaps a cut in one run and not the other, the event's worst sample can sit
            //       in a different window on each side. Small; not corrected.
            //   Its cost (measured 28 Nov, the lead's ruling 20:33: taken as it lands): a window by time plays its
            //   reference's copies again once a process (the store keeps the by-name figures, not the runs), and about a
            //   quarter of the nightly's rows have one (32 of 132 and 31 of 120 in the triple shards 3 and 11), so nearly
            //   every reference of a shard is played again: shards 3 and 11 ran 505 s and 485 s with a full store against
            //   567 s and 514 s for the store's format 1 with none; scaled, about +13 min of soak wall at 4 in parallel.
            //   A known way to buy it back (not taken): keep a per-block summary of each copy's step profile in the store,
            //   exact only while every window's edges fall on telemetry blocks (docs/handoffs/x-combo.md).
            //   A row holding sound.model is judged against the model-0 reference (the other listener): the bound
            //   then measures the distance between the two listeners as well (the lead's ruling, 2: the same listener
            //   not adopted, so a change in Places stays visible to the nightly).
            double bound = v.excessBound;
            std::string basis;
            bool raised = false;
            if (rb != nullptr && excess >= 0.0)
            {
                const WindowBound wb = windowBound(*rb, evs[e].name, std::max(from, evs[e].from), std::min(to, evs[e].to));
                bound = wb.bound;
                basis = wb.basis;
                raised = wb.raised;
                // the expected worst of N (X, 23 Dec; the lead's question of 23:17): a row's event read as the worst of its
                // N windows grows with N, each window unchanged; where the row has more windows at the event than its
                // reference's copies had (their median count), the bound is kMedianFactor x the reference's pooled
                // per-window figure at the quantile 0.5^(1/N), the median of the worst of N, if that is higher
                const auto pw = rb->perWindow.find(evs[e].name);
                const auto wc = rb->windowCounts.find(evs[e].name);
                if (nightlyCase() && wb.basis == "event" && pw != rb->perWindow.end() && wc != rb->windowCounts.end() &&
                    !pw->second.empty() && !wc->second.empty())
                {
                    std::vector<int> counts = wc->second;
                    std::sort(counts.begin(), counts.end());
                    const int nRef = counts[counts.size() / 2], n = windowsOf[evs[e].name];
                    if (n > nRef)
                    {
                        const std::vector<double>& xs = pw->second;
                        const double p = std::pow(0.5, 1.0 / static_cast<double>(n));
                        double atQ = 0.0;
                        if (static_cast<double>(n) * 4.0 <= static_cast<double>(xs.size()))
                        {
                            const double q = p * static_cast<double>(xs.size() - 1);
                            const std::size_t i0 = static_cast<std::size_t>(q);
                            atQ = xs[i0] + (xs[std::min(i0 + 1, xs.size() - 1)] - xs[i0]) * (q - static_cast<double>(i0));
                        }
                        else
                        {
                            // N past a quarter of the pool: the pool's top fifth fitted with an exponential tail (its
                            // excess over the 80th percentile u falls off as exp(-y / mean)), the quantile read from it:
                            // u + mean x ln(0.2 / (1 - p)); the pool's own extreme windows alone would decide otherwise
                            const std::size_t k = static_cast<std::size_t>(0.8 * static_cast<double>(xs.size() - 1));
                            const double u = xs[k];
                            double sum = 0.0;
                            std::size_t m = 0;
                            for (std::size_t j = k + 1; j < xs.size(); ++j)
                            {
                                sum += xs[j] - u;
                                ++m;
                            }
                            const double mean = m > 0 ? sum / static_cast<double>(m) : 0.0;
                            atQ = u + mean * std::log(0.2 / (1.0 - p));
                        }
                        const double bN = kMedianFactor * atQ;
                        char nb[96];
                        std::snprintf(nb, sizeof nb, "; %d windows against its reference's %d%s", n, nRef,
                                      bN > bound ? ", so the expected worst of them" : "");
                        if (bN > bound)
                            bound = bN;
                        basis += nb;
                    }
                }
            }
            v.windows.push_back({evs[e].name, excess, step, at, bound, basis, raised});
            const bool byExcess = bound >= 0.0 && excess >= 0.0;
            if (!(byExcess ? excess > bound : step > clickBound))
                continue;
            // The lead's ruling (23:15, through the steward): an upshift's spark cut under the reference's burn
            // (ecu.model 1, fuel.model 0) is an event of the engine: about 70 ms of near silence and the charge sent
            // to the pipe lights after it (D's measure: 15 to 29 times the local level by the cut's phase; the small
            // four's pull 33.6 after the steward's 0cb535ae). At an upshift's cut (car.flags 32, cut asked) and the
            // 0.15 s after it (with the gear rising), the bound is that step and a margin, 42, and the failure is
            // "click-shift-cut", which report() accepts for that combination only (Report.cpp, shiftCutRuled); over
            // 42, or anywhere else, it is a click.
            constexpr double kShiftCutBound = 42.0;
            // An upshift's cut: the car asks it (car.flags 32, car.model 1) or the ECU cuts the spark (ecu.flags 4,
            // with the classic car), in the 0.15 s before the step, while the gear rises from 0.3 s before it to 0.15 s
            // after (so a limiter's spark cut is not one)
            bool atShiftCut = false;
            {
                const double cutFrom = std::max(from, at - 0.15), cutTo = at + 0.005;
                const auto carFlags = run.tel("car.flags").during(cutFrom, cutTo);
                const auto ecuFlags = run.tel("ecu.flags").during(cutFrom, cutTo);
                bool cut = false;
                for (double x : carFlags.values())
                    cut = cut || (static_cast<int>(x) & 32) != 0;
                for (double x : ecuFlags.values())
                    cut = cut || (static_cast<int>(x) & 4) != 0;
                // the gear may change after a step early in the cut (the small four's at 8.518 s, the gear at about
                // 8.55): the rise is looked for up to 0.15 s after the step too
                const auto gear = run.tel("car.gear").during(std::max(from, at - 0.3), at + 0.15);
                const bool up = gear.size() > 1 && gear.values().back() > gear.values().front();
                atShiftCut = cut && up;
            }
            char both[224];
            std::snprintf(both, sizeof both, "excess over its firing periods %.2f (bound %.2f%s%s%s%s)", excess, bound,
                          basis.empty() ? "" : ", by ", basis.c_str(),
                          raised ? ", raised by the reference's highest copy" : "",
                          byExcess ? ", which decides" : ", not deciding: no period or no reference's");
            if (atShiftCut && step <= kShiftCutBound)
            {
                std::snprintf(b, sizeof b,
                              "%s: largest step %.1f times the local level at %.3f s, at an upshift's cut (the bound "
                              "there %.0f, the lead's ruling for ecu.model 1 under fuel.model 0; elsewhere %.1f); %s",
                              evs[e].name.c_str(), step, at, kShiftCutBound, clickBound, both);
                v.failures.push_back({"click-shift-cut", b, evs[e].name});
            }
            else
            {
                std::snprintf(b, sizeof b,
                              "%s: largest step %.1f times the local level at %.3f s (bound %.1f; the reference's "
                              "%.1f%s); %s",
                              evs[e].name.c_str(), step, at, clickBound, refStep,
                              atShiftCut ? "; at an upshift's cut, over 42" : "", both);
                v.failures.push_back({"click", b, evs[e].name});
            }
        }

        judgeTelemetry(run, v);

        const auto state = run.tel("engine.state");
        const auto speed = run.tel("engine.speed");
        if (expectRunning)
        {
            const double ran = state.crossing(1.5);
            if (std::isnan(ran) || ran > tm.started + 0.5)
            {
                std::snprintf(b, sizeof b, "not running %.1f s after the key (state %.0f)", tm.started + 0.5 - tm.start,
                              state.at(tm.started + 0.5));
                v.failures.push_back({"start", b});
            }
            if (tm.idleFrom >= 0.0 && a != nullptr)
            {
                v.idle = speed.during(tm.idleFrom, tm.idleTo).mean();
                if (!(v.idle >= a->idleLow && v.idle <= a->idleHigh))
                {
                    std::snprintf(b, sizeof b, "idle %.0f rpm (bounds %.0f to %.0f)", v.idle * 30.0 / 3.14159265,
                                  a->idleLow * 30.0 / 3.14159265, a->idleHigh * 30.0 / 3.14159265);
                    v.failures.push_back({"idle", b});
                }
            }
            if (tm.revFrom >= 0.0)
            {
                v.revMax = speed.during(tm.revFrom, tm.revTo).max();
                const double red = run.tel("engine.redline").during(tm.revFrom, tm.revTo).max();
                if (!(v.revMax >= 0.85 * red))
                {
                    std::snprintf(b, sizeof b, "flat out in neutral it reached %.0f rpm, under 85 %% of its redline %.0f",
                                  v.revMax * 30.0 / 3.14159265, red * 30.0 / 3.14159265);
                    v.failures.push_back({"revs", b});
                }
            }
            if (tm.driveFrom >= 0.0)
            {
                const double vmax = run.tel("car.speed").during(tm.driveFrom, tm.driveTo).max();
                if (!(vmax > 2.0))   // it moves: a 4-tonne truck in first makes 5 m/s in 4 s
                {
                    std::snprintf(b, sizeof b, "in gear at full throttle the car reached %.1f m/s", vmax);
                    v.failures.push_back({"moves", b});
                }
                const double dead = state.during(tm.driveFrom, tm.driveTo).min();
                if (dead < 1.5)
                    v.failures.push_back({"stall", "it stopped running while driven"});
            }
            if (tm.off > 0.0 && tm.off + 3.0 <= tm.end + 1e-9)
            {
                // stopped: 3 s after the key off it no longer runs (state off, or running down: a heavy diesel's
                // flywheel still turns), and it has lost at least 40 % of its speed at the key
                const double st = state.at(tm.off + 3.0);
                const double w0 = std::fabs(speed.at(tm.off)), w = std::fabs(speed.at(tm.off + 3.0));
                if (st == 1.0 || st == 2.0 || w > 0.6 * w0 + 1.0)
                {
                    std::snprintf(b, sizeof b, "3 s after the key off: state %.0f, %.0f rpm (%.0f at the key)", st,
                                  w * 30.0 / 3.14159265, w0 * 30.0 / 3.14159265);
                    v.failures.push_back({"stop", b});
                }
            }
        }
        const double sim = run.result().simulatedSeconds;
        v.coreShare = sim > 0.0 ? run.result().wallSeconds / sim : 0.0;
        return v;
    }
    } // namespace

    // ---- the known findings ----

    namespace
    {
#include "Known.h"
#include "Filed.h"
#include "Held.h"
#include "Cards.h"

        bool matches(const char* pattern, const std::string& s)
        {
            return std::string(pattern) == "*" || s == pattern;
        }

        // A combination's pattern: "*", a comboName exactly, or "+a+b": every combination that has a and b on ("all"
        // and "load, all on" among them).
        bool comboMatches(const char* pattern, const std::string& c)
        {
            const std::string p = pattern;
            if (p.empty() || p[0] != '+')
                return matches(pattern, c);
            if (c == "all" || c.find("all on") != std::string::npos)
                return true;
            const std::string have = "+" + c + "+";
            std::size_t at = 1;
            while (at < p.size())
            {
                const auto next = p.find('+', at);
                const std::string one = p.substr(at, next == std::string::npos ? std::string::npos : next - at);
                if (have.find("+" + one + "+") == std::string::npos)
                    return false;
                if (next == std::string::npos)
                    break;
                at = next + 1;
            }
            return true;
        }
    } // namespace

    namespace
    {
        // a record's combination: comboMatches()'s ("+a+b": every combination with a and b on), and "-c" after it: and c off
        bool filedCombo(const char* pattern, const std::string& c)
        {
            const std::string p = pattern;
            const auto minus = p.find('-');
            if (minus == std::string::npos)
                return comboMatches(pattern, c);
            if (!comboMatches(p.substr(0, minus).c_str(), c))
                return false;
            const std::string have = "+" + c + "+";
            for (std::size_t at = minus; at != std::string::npos && at < p.size();)
            {
                const auto next = p.find('-', at + 1);
                const std::string off = p.substr(at + 1, next == std::string::npos ? std::string::npos : next - at - 1);
                if (c == "all" || have.find("+" + off + "+") != std::string::npos)
                    return false;
                at = next;
            }
            return true;
        }
    } // namespace

    const Filed* filedFor(const std::string& c, const std::string& build, const std::string& scenario, const std::string& event,
                          const char* check)
    {
        for (const Filed& f : kFiled)
            if (f.id != nullptr &&
                (std::string(f.check) == check || (std::string(check) == "click" && std::string(f.check) == "watch")) &&
                filedCombo(f.combo, c) && build == f.build && scenario == f.scenario && event == f.event)
                return &f;   // (a watch is a click's record: found with them)
        return nullptr;
    }

    std::vector<std::pair<std::string, double>> filedEventsFor(const std::string& c, const std::string& build,
                                                               const std::string& scenario)
    {
        std::vector<std::pair<std::string, double>> out;
        for (const Filed& f : kFiled)
            if (f.id != nullptr && f.copies >= 40 && std::string(f.check) != "bimodal" && std::string(f.check) != "count" &&
                filedCombo(f.combo, c) && build == f.build && scenario == f.scenario)
                out.emplace_back(f.event, std::string(f.check) == "watch" ? f.ceiling : 0.0);
        return out;
    }

    std::vector<std::string> bimodalEventsFor(const std::string& c, const std::string& build, const std::string& scenario)
    {
        std::vector<std::string> out;
        for (const Filed& f : kFiled)
            if (f.id != nullptr && std::string(f.check) == "bimodal" && filedCombo(f.combo, c) && build == f.build &&
                scenario == f.scenario)
                out.push_back(f.event);
        return out;
    }

    std::vector<HeldRow> heldFor(const std::string& c, const std::string& build, const std::string& scenario)
    {
        // (a held row is one row exactly: the list is made row by row, never by family)
        std::vector<HeldRow> out;
        for (const HeldRow& h : kHeld)
            if (h.id != nullptr && c == h.combo && build == h.build && scenario == h.scenario)
                out.push_back(h);
        return out;
    }

    const Card* cardFor(const char* id)
    {
        if (id == nullptr)
            return nullptr;
        for (const Card& k : kCards)
            if (k.id != nullptr && std::string(k.id) == id)
                return &k;
        return nullptr;
    }

    namespace
    {
        bool& listModeFlag()
        {
            static bool on = [] {
                const char* e = std::getenv("TEE_COMBO_LIST");
                return e != nullptr && std::strcmp(e, "1") == 0;
            }();
            return on;
        }
    } // namespace

    bool listMode()
    {
        return listModeFlag();
    }

    void setListMode(bool on)
    {
        listModeFlag() = on;
    }

    std::vector<std::string> heldListFaults(std::span<const HeldRow> held)
    {
        std::vector<std::string> out;
        std::set<std::string> seen;
        for (const HeldRow& h : held)
        {
            if (h.id == nullptr)
                continue;
            const std::string row = std::string(h.combo) + " / " + h.build + " / " + h.scenario + " / " + h.event;
            if (!seen.insert(row).second)
                out.push_back(row + ": held twice");
            const Card* k = cardFor(h.card);
            if (k == nullptr || k->cause == nullptr || *k->cause == '\0' || k->owner == nullptr || *k->owner == '\0')
                out.push_back(row + ": its card \"" + (h.card != nullptr ? h.card : "") + "\" has no cause and owner in Cards.h");
            if (!(h.low > 0.0) || !(h.low <= h.median) || !(h.median <= h.high))
                out.push_back(row + ": its interval is not low <= median <= high");
            if (!(h.ratio >= kListFrom))
                out.push_back(row + ": its median of its steady bound is under kListFrom");
            if (h.copies < kListCopies)
                out.push_back(row + ": drawn from fewer than kListCopies copies");
        }
        return out;
    }

    double steadyBoundFactor(const ReferenceBound& night, const ReferenceBound& steady, const std::string& event,
                             const std::string& basis)
    {
        const auto bound = [](const ReferenceBound& r, const std::string& e) {
            const auto lo = r.byName.find(e), hi = r.byNameHigh.find(e);
            return lo != r.byName.end() && hi != r.byNameHigh.end() ? copyBound(lo->second, hi->second) : -1.0;
        };
        const auto worst = [&](const ReferenceBound& r) {
            double w = -1.0;
            for (const auto& [e, x] : r.byName)
                w = std::max(w, bound(r, e));
            return w;
        };
        double a = -1.0, b = -1.0;
        if (basis == "event" || basis.empty())
        {
            a = bound(night, event);
            b = bound(steady, event);
        }
        if (!(a > 0.0 && b > 0.0) && (basis == "any event" || basis == "event" || basis.empty()))
        {
            a = worst(night);
            b = worst(steady);
        }
        if (!(a > 0.0 && b > 0.0))   // "time", "whole run", or nothing above: the whole run's bound
        {
            a = copyBound(night.whole, night.wholeHigh);
            b = copyBound(steady.whole, steady.wholeHigh);
        }
        return a > 0.0 && b > 0.0 ? b / a : -1.0;
    }

    std::vector<std::string> heldListFaults()
    {
        return heldListFaults(std::span<const HeldRow>(kHeld));
    }

    bool anyFiled(const std::string& c, const std::string& build, const std::string& scenario)
    {
        for (const Filed& f : kFiled)
            if (f.id != nullptr && std::string(f.check) == "click" && filedCombo(f.combo, c) && build == f.build &&
                scenario == f.scenario)
                return true;
        return false;
    }


    std::vector<const Known*> knownRecords(const std::string& c, const std::string& build, const std::string& scenario)
    {
        std::vector<const Known*> out;
        for (const Known& k : kKnown)
            if (k.id != nullptr && comboMatches(k.combo, c) && matches(k.build, build) && matches(k.scenario, scenario))
                out.push_back(&k);
        return out;
    }

    bool knownHolds(const Known& k, const Failure& f)
    {
        if (f.check == "held")   // a held row grown over its own interval: no record holds it, not even a "*" (x-known-ceiling)
            return false;
        if (!(k.event == nullptr || f.event == k.event))
            return false;
        // a record that names a SHIFT event holds a click there under either click name (the lead's ruling, 29 Nov
        // 00:39): "click" or "click-shift-cut" is one finding under two names, and which name a copy gives can differ
        // by copy (the step at the cut over or under 42)
        const bool clickName = std::string(k.check) == "click" || std::string(k.check) == "click-shift-cut";
        if (clickName && k.event != nullptr && std::string(k.event).rfind("shift ", 0) == 0 &&
            (f.check == "click" || f.check == "click-shift-cut"))
            return true;
        return matches(k.check, f.check);
    }

    namespace
    {
        int gPlayedKnown = 0, gSilentKnown = 0;
    }
    void resetSilentKnown()
    {
        gPlayedKnown = gSilentKnown = 0;
    }
    int silentKnown()
    {
        return gSilentKnown;
    }
    int playedKnown()
    {
        return gPlayedKnown;
    }
    void countKnown(int played, int silent)
    {
        gPlayedKnown += played;
        gSilentKnown += silent;
    }

    const Known* known(const std::string& c, const std::string& build, const std::string& scenario,
                       const std::string& check, const std::string& event)
    {
        // through the same two halves as the silent records' tally (the lead's ask, 28 Nov 21:59): the records that
        // apply to the row, and the first of them that holds this failure, so the two readings cannot drift apart
        const Failure f{check, std::string(), event};
        for (const Known* k : knownRecords(c, build, scenario))
            if (knownHolds(*k, f))
                return k;
        return nullptr;
    }

    // ---- fuzzing ----

    const std::vector<Field>& fuzzFields()
    {
        static const std::vector<Field> list = [] {
            std::vector<Field> out;
            const tee::Fields* f = programFields();
            if (f == nullptr)
                return out;
            for (const tee::FieldInfo& fi : f->all())
            {
                if (fi.block != "spec" || fi.hidden || fi.table() || fi.kind == tee::FieldKind::Rev)
                    continue;
                if (fi.scalar == tee::Scalar::None || fi.scalar == tee::Scalar::Char)
                    continue;
                Field x;
                x.integer = fi.scalar == tee::Scalar::Int || fi.scalar == tee::Scalar::Bool;
                if (fi.scalar == tee::Scalar::Bool)
                {
                    x.lo = 0.0;
                    x.hi = 1.0;
                }
                else if (fi.hasRange())
                {
                    x.lo = *fi.minimum;
                    x.hi = *fi.maximum;
                }
                else
                    continue;   // a number with no range: the contract's lint reports it, the fuzzer leaves it
                x.def = fi.fallback();
                x.log = fi.taper == "log" && x.lo > 0.0;
                x.choices = fi.scalar == tee::Scalar::Bool ? 2 : static_cast<int>(fi.choices.size());
                const std::string p = underSpec(fi.path);
                if (fi.count > 1)
                    for (std::size_t i = 0; i < fi.count; ++i)
                    {
                        x.path = p + "[" + std::to_string(i) + "]";
                        out.push_back(x);
                    }
                else
                {
                    x.path = p;
                    out.push_back(x);
                }
            }
            return out;
        }();
        return list;
    }

    // Each field draws from its own generator, seeded by the seed and the field's path (FNV-1a), so a field added to
    // the Schema or un-hidden leaves every other field's draw as it was: a seed names the same Spec across commits
    // (on 25 Nov un-hiding boost.seqRpm, 9b0bab54, redrew every seed, and four "new" soak reds were new territory).
    std::vector<Value> randomSpec(std::uint64_t seed, bool corners)
    {
        std::vector<Value> out;
        for (const Field& f : fuzzFields())
        {
            std::uint64_t h = 0xCBF29CE484222325ull;
            for (const char c : f.path)
                h = (h ^ static_cast<unsigned char>(c)) * 0x100000001B3ull;
            std::mt19937_64 g((seed * 0x9E3779B97F4A7C15ull + 1) ^ h);
            double v;
            if (corners)
                v = rng01(g, 0.5) ? f.lo : f.hi;
            else if (f.integer)
                v = std::floor(uni(g, f.lo, f.hi + 1.0 - 1e-9));
            else if (f.log)
                v = std::exp(uni(g, std::log(f.lo), std::log(f.hi)));
            else
                v = uni(g, f.lo, f.hi);
            out.push_back({f.path, std::clamp(v, f.lo, f.hi)});
        }
        return out;
    }

    tee::test::Scenario fuzzScenario(const std::vector<Value>& spec, std::uint64_t seed, double seconds, Times& tm)
    {
        tm = Times{};
        tm.idleFrom = -1.0;
        tm.end = tm.started + seconds;
        std::mt19937_64 g(seed ^ 0xD1B54A32D192ED03ull);
        tee::test::Scenario s;
        s.at(0.0);
        for (const Value& v : spec)
            s.spec(v.path, v.value);
        s.at(0.0).control("mode", 1).lever(0).clutch(0).ignition(tee::On);
        s.at(tm.start).ignition(tee::Start);
        s.at(tm.started).ignition(tee::On);
        for (double t = tm.started + 0.25; t < tm.end; t += 0.25)
        {
            s.at(t).throttle(rng01(g, 0.25) ? 0.0 : uni(g, 0.0, 1.0)).ramp(0.05);
            s.at(t).brake(rng01(g, 0.85) ? 0.0 : uni(g, 0.0, 1.0));
            s.at(t).clutch(rng01(g, 0.85) ? 0.0 : uni(g, 0.0, 1.0));
            const double r = uni(g, 0.0, 1.0);
            if (r < 0.06)
                s.at(t).shiftUp();
            else if (r < 0.10)
                s.at(t).shiftDown();
            else if (r < 0.12)
                s.at(t).lever(static_cast<int>(uni(g, -1.0, 4.0)));
        }
        return s;
    }

    Verdict judgeFuzz(const tee::test::Run& run, const Times& tm)
    {
        Verdict v = judge(run, tm, nullptr, false, 0.0);
        // the fuzz keeps only what any machine must do: finite, no guard, no blast, telemetry finite. A random build
        // may well click, idle oddly, or not start (a 1 cc single at -40 C): those are not findings by themselves.
        std::vector<Failure> keep;
        for (const Failure& f : v.failures)
            if (f.check == "run" || f.check == "guard" || f.check == "finite" || f.check == "peak" ||
                f.check == "tel-finite" || f.check == "dc")
                keep.push_back(f);
        v.failures = keep;
        // Silent while it says it runs: the whole last second running, and the output under -100 dBFS.
        const auto state = run.tel("engine.state").during(tm.end - 1.0, tm.end);
        if (!state.empty() && state.min() == 2.0)
        {
            const double db = run.audio().during(tm.end - 1.0, tm.end).level().db;
            if (db < -100.0)
            {
                char b[128];
                std::snprintf(b, sizeof b, "running (state 2) for the last second, the output at %.0f dBFS", db);
                v.failures.push_back({"silent", b});
            }
        }
        // Far over budget: eight times the reference's cost (the heaviest v1 build is 1.7 R: d-mechanics.md). R is two
        // wall clocks, the build's and the reference's (measured once a process, at another moment), so it moves with
        // the machine's load; the bound sits above that spread so that only a build's own cost crosses it (K, 24 Dec):
        // random 158 reads 2.28 R quiet and 2.07 to 3.95 under a load of 5 on four cores (G's); 2.72 to 2.75 quiet and
        // 2.08 to 2.91 under load here, and the thread's CPU clock spreads as far, 2.13 to 3.00; on CI's 19 long runs of
        // 20 to 24 Dec, random 104 read 2.19 to 3.94 and random 158 2.21 to 2.47; X-016's corners 1 read 2.1 to 4.9
        // against Q's quiet 2.1 to 2.4. At 4 R a loaded runner could fail a build of 2.3; at 8, only one of 4.6 or more,
        // which is over four times on a quiet machine too. The row prints R for every build, and a build over 4 R is
        // warned of (costWarning, Report.cpp), so one between 4 and 8 is seen each night it happens without a failure.
        const double r = costOfR();
        v.costR = r > 0.0 ? v.coreShare / r : 0.0;
        if (v.costR > 8.0)
        {
            char b[128];
            std::snprintf(b, sizeof b, "cost %.1f R", v.costR);
            v.failures.push_back({"cost", b});
        }
        return v;
    }

    std::string buildJson(const std::vector<Value>& spec, const std::string& name, const std::string& notes)
    {
        // section -> field -> values (an array's elements by index; the rest of an array at its default)
        std::map<std::string, std::map<std::string, std::map<int, double>>> tree;
        std::map<std::string, double> defaults;
        for (const Field& f : fuzzFields())
            defaults[f.path] = f.def;
        for (const Value& v : spec)
        {
            const auto dot = v.path.find('.');
            const std::string sec = v.path.substr(0, dot);
            std::string field = v.path.substr(dot + 1);
            int index = -1;
            const auto br = field.find('[');
            if (br != std::string::npos)
            {
                index = std::stoi(field.substr(br + 1));
                field = field.substr(0, br);
            }
            tree[sec][field][index] = v.value;
        }
        std::ostringstream o;
        o.precision(9);
        o << "{\n  \"format\": \"tee-build\",\n  \"version\": 1,\n  \"name\": \"" << name << "\",\n  \"notes\": \""
          << notes << "\",\n  \"spec\": {\n";
        bool firstSec = true;
        for (const auto& [sec, fields] : tree)
        {
            o << (firstSec ? "" : ",\n") << "    \"" << sec << "\": {";
            firstSec = false;
            bool first = true;
            for (const auto& [field, values] : fields)
            {
                o << (first ? "\n" : ",\n") << "      \"" << field << "\": ";
                first = false;
                if (values.count(-1))
                    o << values.at(-1);
                else
                {
                    const int last = values.rbegin()->first;
                    o << "[";
                    for (int i = 0; i <= last; ++i)
                    {
                        const std::string p = sec + "." + field + "[" + std::to_string(i) + "]";
                        o << (i ? ", " : "") << (values.count(i) ? values.at(i) : defaults[p]);
                    }
                    o << "]";
                }
            }
            o << "\n    }";
        }
        o << "\n  }\n}\n";
        return o.str();
    }

    // c holds a switch: "all", or one of its '+'-joined names
    bool holds(const std::string& c, const std::string& sw)
    {
        if (c == "all")
            return true;
        std::size_t at = 0;
        while (at <= c.size())
        {
            const std::size_t plus = c.find('+', at);
            const std::size_t end = plus == std::string::npos ? c.size() : plus;
            if (c.compare(at, end - at, sw) == 0 && end - at == sw.size())
                return true;
            at = end + 1;
        }
        return false;
    }

    // The lead's ruling (23:15): a step at an upshift's spark cut, within 42, is the engine's own event for
    // ecu.model 1 under the reference's burn (fuel.model 0); with fuel.model 1 the steward's 0cb535ae cures it
    bool shiftCutRuled(const std::string& c, const Failure& f)
    {
        return f.check == "click-shift-cut" && holds(c, "ecu.model") && !holds(c, "fuel.model");
    }
} // namespace combo
