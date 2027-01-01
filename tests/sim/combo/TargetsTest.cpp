// tests/sim/combo/TargetsTest.cpp: package X's targeted combinations, where two packages meet on purpose (the lead's
// list, 14:50): the turbo with either ECU, anti-lag and nitrous switched while running; the ECU with the vehicle
// (launch control, a dog box's cut and blip, traction control on a wet road, every limiter kind against a wheel that
// spins up); full load on the engine dyno (MODE_DYNO_ENGINE: tel.engine.torque is brake torque); the idle mapped
// against its set speed, the cam and the air (a measurement, run by hand: "[idle-map]").
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace combo;

namespace
{
    constexpr double kRpm = 3.14159265358979 / 30.0;   // rad/s a rpm

    tee::test::Scenario started(const std::string& build, double air = 293.15)
    {
        tee::test::Scenario s(buildPath(build));
        s.at(0.0).spec("env.temperature", air).control("mode", 1).lever(0).clutch(0).throttle(0).ignition(tee::On);
        s.at(0.25).ignition(tee::Start);
        s.at(2.0).ignition(tee::On);
        return s;
    }

    Times runningTimes(double end)
    {
        Times t;
        t.idleFrom = 2.5;
        t.idleTo = 3.0;
        t.end = end;
        return t;
    }

    // A targeted case's reference: its own timeline with the switches under test off (`make(false)`), five copies at the
    // standard nudges, bounded in the max form per event, by time and for any event, as every reference is (the lead's
    // ruling, 29 Nov 02:55: one construction for every reference; combo::baselineCopy). It replaced one run, and for a
    // bang the largest of three copies 0.01 K apart halved, which its own script nudged by 0.15 K went over in 9 and 10
    // of 17 (the steward, 02:54).
    template <class Make>
    const ReferenceBound& baseline(Make make, const Times& tm, const std::string& script)
    {
        return ownReference("the targets' baseline: " + script, archetype("v8"),
                            baselineCopy([make] { return make(false); }, tm, false), script);
    }

    // For a cut that sends fuel to the pipe (a spark cut, a dog box's shift cut, traction control's cut on the new ECU):
    // the same, with the reference's pops at their default, 0.3 (the lead's ruling with card H, 15:26)
    template <class Make>
    const ReferenceBound& bangBaseline(Make make, const Times& tm, const std::string& script)
    {
        return ownReference("the targets' baseline with pops 0.3: " + script, archetype("v8"),
                            baselineCopy([make] { return make(false); }, tm, true), script);
    }

    // the share of [from, to] for which a telemetry bit is set
    double bitShare(const tee::test::Run& r, const char* field, int bit, double from, double to)
    {
        const auto s = r.tel(field).during(from, to);
        double on = 0.0, all = 0.0;
        for (std::size_t i = 1; i < s.size(); ++i)
        {
            const double dt = s.times()[i] - s.times()[i - 1];
            all += dt;
            if ((static_cast<int>(s.values()[i]) & bit) != 0)
                on += dt;
        }
        return all > 0.0 ? on / all : 0.0;
    }
} // namespace

TEST_CASE("targets: the new turbo with either ECU makes boost; anti-lag and nitrous switched while it pulls",
          "[nightly][targets]")
{
    for (int ecu : {0, 1})
    {
        INFO("ecu.model " << ecu);
        // the timeline: the turbo and its extras switched (the case), or the same controls with every switch off and no
        // extra written (its own reference: the lead's ruling, 29 Nov 00:01)
        const auto timeline = [](bool extras, int withEcu, double dT, Times& t0) {
            t0 = runningTimes(13.0);
            t0.driveFrom = 3.3;
            t0.driveTo = 11.0;
            tee::test::Scenario s = started("turbo-six");
            s.at(0.0).spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT));
            if (extras)
                s.spec("boost.model", 1).spec("ecu.model", withEcu).spec("ecu.nitrous.on", 1).spec("boost.nitrousShot", 50000);
            else
                everySwitchOff(s);
            s.at(3.0).shiftUp();
            s.at(3.3).throttle(1.0).ramp(0.2);
            s.at(5.5).shiftUp();
            if (extras)
                s.at(6.0).spec("ecu.antiLag.on", 1).spec("boost.antiLag", 1);
            s.at(7.0).buttons(4);   // BTN_NITROUS, in second
            s.at(8.0).shiftUp();
            if (extras)
                s.at(8.5).spec("ecu.antiLag.on", 0).spec("boost.antiLag", 0);
            s.at(9.0).buttons(0);
            s.at(10.0).throttle(0.0).ramp(0.05);   // a lift with the turbo up: the blow-off
            s.at(10.6).throttle(1.0).ramp(0.1);
            s.at(11.0).throttle(0.0).ramp(0.05);
            return s;
        };
        Times tm;
        const tee::test::Run r = timeline(true, ecu, 0.0, tm).run(tm.end);
        const ReferenceBound& ref = ownReference("the boost-extras timeline, every switch off: turbo-six", archetype("turbo-six"),
                                                 [timeline](double dT, Times& t0) { return timeline(false, 0, dT, t0); },
                                                 "boost-extras");
        Verdict v = judge(r, tm, archetype("turbo-six"), true, ref);
        const double boost = r.tel("boost.pressure").during(4.0, 10.0).max();
        std::printf("targets: turbo six, boost.model 1, ecu.model %d: boost up to %.0f kPa over the air\n", ecu,
                    boost / 1000.0);
        if (!(boost > 20000.0))
            v.failures.push_back({"boost", "the turbo made only " + std::to_string(boost) + " Pa at full throttle"});
        report(v, ecu ? "boost.model+ecu.model" : "boost.model", "turbo-six", "boost-extras");
    }
}

TEST_CASE("targets: launch control holds its speed on the new ECU and the new vehicle", "[nightly][targets]")
{
    // a manual: the driver holds the clutch down and the brake, presses the launch button and floors it; at 6 s lets
    // the brake go and the clutch up over 0.3 s
    Times tm = runningTimes(10.0);
    tm.driveFrom = 6.0;
    tm.driveTo = 9.0;
    auto make = [](bool on) {
        tee::test::Scenario s = started("v8");
        s.at(0.0).spec("ecu.model", on ? 1 : 0).spec("car.model", on ? 1 : 0).spec("ecu.launch.on", 1);
        s.at(3.0).brake(1.0).clutch(1.0);
        s.at(3.1).shiftUp();
        s.at(3.2).buttons(2);   // BTN_LAUNCH held
        s.at(3.5).throttle(1.0).ramp(0.2);
        s.at(6.0).brake(0.0).buttons(0);
        s.at(6.0).clutch(0.0).ramp(0.3);
        s.at(8.0).clutch(1.0).shiftUp();
        s.at(8.2).clutch(0.0).ramp(0.2);
        return s;
    };
    const tee::test::Run r = make(true).run(tm.end);
    const ReferenceBound ref = baseline(make, tm, "launch-control");
    Verdict v = judge(r, tm, archetype("v8"), true, ref);
    const double held = r.tel("engine.speed").during(4.5, 5.9).mean();
    const double target = 418.879;   // ecu.launch.speed's default, 4000 rpm
    std::printf("targets: launch control held %.0f rpm (set %.0f)\n", held / kRpm, target / kRpm);
    if (std::fabs(held - target) > 0.15 * target)
        v.failures.push_back({"launch", "held " + std::to_string(held / kRpm) + " rpm against 4000 set"});
    report(v, "ecu.model+car.model", "v8", "launch-control");
}

TEST_CASE("targets: a dog box's upshifts cut and its downshifts blip on the new ECU", "[nightly][targets]")
{
    Times tm = runningTimes(12.0);
    tm.driveFrom = 3.3;
    tm.driveTo = 9.0;
    // the upshifts at 5.0 and 6.5 s, and five more phases 1 ms apart: the cut's bang depends on where it ends among
    // the firings, so the case is judged on the worst of six (the steward's ask; one draw read 32.7 against the 42
    // ruled at a shift cut); the cut and the blip are read on the first
    auto makeAt = [](double phase) {
        return [phase](bool on) {
            tee::test::Scenario s = started("v8");
            s.at(0.0).spec("ecu.model", on ? 1 : 0).spec("car.model", on ? 1 : 0).spec("car.gearbox", "Sequential");
            s.at(3.0).shiftUp();
            s.at(3.3).throttle(1.0).ramp(0.2);
            s.at(5.0 + phase).shiftUp();
            s.at(6.5 + phase).shiftUp();
            s.at(8.5).throttle(0.0).ramp(0.05);
            s.at(9.0).shiftDown();
            s.at(10.0).shiftDown();
            return s;
        };
    };
    const ReferenceBound ref = bangBaseline(makeAt(0.0), tm, "dog-box");
    const tee::test::Run r = makeAt(0.0)(true).run(tm.end);
    Verdict v = judge(r, tm, archetype("v8"), true, ref);
    std::printf("targets: dog box, the upshifts 0 ms later: largest step %.1f\n", v.stepMax);
    for (int k = 1; k < 6; ++k)
    {
        const Verdict one = judge(makeAt(0.001 * k)(true).run(tm.end), tm, archetype("v8"), true, ref);
        std::printf("targets: dog box, the upshifts %d ms later: largest step %.1f\n", k, one.stepMax);
        if (one.stepMax > v.stepMax)
            v = one;
    }
    const double cut = bitShare(r, "car.flags", 32, 4.9, 5.3) + bitShare(r, "car.flags", 32, 6.4, 6.8);
    const double blip = r.tel("engine.speed").during(9.0, 9.4).max() - r.tel("engine.speed").during(8.8, 9.0).min();
    std::printf("targets: dog box: the cut asked %.0f %% of the upshifts' windows; the downshift blipped %.0f rpm\n",
                50.0 * cut, blip / kRpm);
    if (!(cut > 0.0))
        v.failures.push_back({"cut", "no cut asked on a dog box's upshift"});
    if (!(blip > 200.0 * kRpm))
        v.failures.push_back({"blip", "the downshift blipped only " + std::to_string(blip / kRpm) + " rpm"});
    report(v, "ecu.model+car.model", "v8", "dog-box");
}

TEST_CASE("targets: traction control on a wet road holds the driven wheels' slip near its target", "[nightly][targets]")
{
    double slip[2] = {0.0, 0.0};
    for (int tc : {0, 1})
    {
        Times tm = runningTimes(9.0);
        tm.driveFrom = 3.3;
        tm.driveTo = 8.0;
        auto make = [tc](bool on) {
            tee::test::Scenario s = started("v8");
            s.at(0.0).spec("ecu.model", on ? 1 : 0).spec("car.model", on ? 1 : 0).spec("env.surface", 2);
            s.at(0.0).spec("ecu.traction.on", tc);
            s.at(3.0).shiftUp();
            s.at(3.3).throttle(1.0).ramp(0.1);
            s.at(6.0).shiftUp();
            return s;
        };
        const tee::test::Run r = make(true).run(tm.end);
        // traction control cuts the spark (fuel to the pipe): the bang's bound
        const std::string label = tc ? "wet-traction-on" : "wet-traction-off";
        const ReferenceBound ref = tc ? bangBaseline(make, tm, label) : baseline(make, tm, label);
        Verdict v = judge(r, tm, archetype("v8"), true, ref);
        // the rear wheels' slip ratio (the coupe drives the rear: wheels 2 and 3), its mean over the pull in first
        const auto l = r.tel("car.wheelSlip[2]").during(3.6, 5.9), rr = r.tel("car.wheelSlip[3]").during(3.6, 5.9);
        slip[tc] = 0.5 * (l.mean() + rr.mean());
        report(v, "ecu.model+car.model", "v8", tc ? "wet-traction-on" : "wet-traction-off");
    }
    std::printf("targets: on a wet road in first the rear wheels slip %.3f without traction control, %.3f with "
                "(target ecu.traction.slip 0.10)\n", slip[0], slip[1]);
    // X-011 from a standstill: fixed by I (c0f95c2: the car's own clutch limited to what the tyres carry at the target)
    CHECK(slip[1] < 0.5 * slip[0]);
    CHECK(slip[1] < 0.2);
}

TEST_CASE("targets: traction control on a wet road from rolling: more speed and the slip near its target",
          "[nightly][targets]")
{
    // pulled away gently in first, second at 4 s, then floored at 6 s on a wet road: H's fix (0e7257f, 7648df9)
    double slip[2] = {0.0, 0.0}, speed[2] = {0.0, 0.0};
    for (int tc : {0, 1})
    {
        Times tm = runningTimes(10.0);
        tm.driveFrom = 3.3;
        tm.driveTo = 9.5;
        // the upshift to second at 4.5 s and five more phases 1 ms apart (a firing interval at 2500 rpm on the V8 is
        // 6 ms): the shift cut's bang depends on where its end falls among the firings (D's measure: 15 to 29 times
        // the local level by its phase), so the case is judged on the worst of the six, not one draw (the lead's and
        // the steward's ask). The bound for it at the cut: 42 (the lead's ruling, combo::shiftCutRuled).
        auto makeAt = [tc](double shift) {
            return [tc, shift](bool on) {
                tee::test::Scenario s = started("v8");
                s.at(0.0).spec("ecu.model", on ? 1 : 0).spec("car.model", on ? 1 : 0).spec("env.surface", 2);
                s.at(0.0).spec("ecu.traction.on", tc);
                s.at(3.0).shiftUp();
                s.at(3.2).throttle(0.25).ramp(0.3);
                s.at(shift).shiftUp();
                s.at(5.0).throttle(0.2);
                s.at(6.0).throttle(1.0).ramp(0.1);
                return s;
            };
        };
        // the new ECU cuts on a shift and traction control cuts the spark: both bang (the bang's bound, from the
        // first phase's reference copies)
        const ReferenceBound ref = bangBaseline(makeAt(4.5), tm, tc ? "wet-rolling-traction-on" : "wet-rolling-traction-off");
        Verdict v;
        double worstAt = 4.5;
        for (int k = 0; k < 6; ++k)
        {
            const double shift = 4.5 + 0.001 * k;
            const tee::test::Run r = makeAt(shift)(true).run(tm.end);
            Verdict one = judge(r, tm, archetype("v8"), true, ref);
            std::printf("targets: wet rolling, traction %s, the upshift at %.3f s: largest step %.1f\n",
                        tc ? "on" : "off", shift, one.stepMax);
            if (k == 0)
            {
                const auto l = r.tel("car.wheelSlip[2]").during(6.5, 9.5), rr = r.tel("car.wheelSlip[3]").during(6.5, 9.5);
                slip[tc] = 0.5 * (l.mean() + rr.mean());
                speed[tc] = r.tel("car.speed").at(9.5);
            }
            if (k == 0 || one.stepMax > v.stepMax)
            {
                v = one;
                worstAt = shift;
            }
        }
        std::printf("targets: wet rolling, traction %s: the worst of six phases %.1f (the upshift at %.3f s)\n",
                    tc ? "on" : "off", v.stepMax, worstAt);
        report(v, "ecu.model+car.model", "v8", tc ? "wet-rolling-traction-on" : "wet-rolling-traction-off");
    }
    std::printf("targets: on a wet road from rolling, floored in second: slip %.3f without traction control, %.3f with "
                "(target 0.10); speed at 9.5 s %.1f against %.1f m/s\n",
                slip[0], slip[1], speed[1], speed[0]);
    CHECK(slip[1] < 0.2);
    CHECK(slip[1] < slip[0]);
    CHECK(speed[1] >= speed[0]);
}

namespace
{
    void limiterCase(int kind)
    {
        Times tm = runningTimes(8.0);
        tm.driveFrom = 3.3;
        tm.driveTo = 7.5;
        auto make = [kind](bool on) {
            tee::test::Scenario s = started("v8");
            s.at(0.0).spec("ecu.model", on ? 1 : 0).spec("car.model", on ? 1 : 0).spec("env.surface", 2);
            s.at(0.0).spec("ecu.limiter.kind", kind);
            s.at(3.0).shiftUp();
            s.at(3.3).throttle(1.0).ramp(0.05);
            return s;
        };
        const tee::test::Run r = make(true).run(tm.end);
        // a spark cut (kind 1) bangs: the bang's bound; the others cut fuel: twice the reference without pops
        const std::string label = "limiter-" + std::to_string(kind);
        const ReferenceBound ref = kind == 1 ? bangBaseline(make, tm, label) : baseline(make, tm, label);
        Verdict v = judge(r, tm, archetype("v8"), true, ref);
        const double top = r.tel("engine.speed").during(3.3, 7.5).max();
        const double red = r.tel("engine.redline").last();
        std::printf("targets: limiter kind %d: the wheel spun the engine up to %.0f rpm (redline %.0f)\n", kind,
                    top / kRpm, red / kRpm);
        if (top > 1.08 * red)
            v.failures.push_back({"limiter", "kind " + std::to_string(kind) + " let it reach " +
                                                 std::to_string(top / kRpm) + " rpm, 8 % past the redline"});
        report(v, "ecu.model+car.model", "v8", "limiter-" + std::to_string(kind));
    }
} // namespace

TEST_CASE("targets: the fuel-cut and spark-cut limiters against a wheel that spins up in first on a wet road",
          "[nightly][targets]")
{
    limiterCase(0);
    limiterCase(1);
}

TEST_CASE("targets: the soft and throttle limiters against a wheel that spins up in first on a wet road",
          "[nightly][targets]")
{
    limiterCase(2);
    limiterCase(3);
}

namespace
{
    void dynoCase(const Archetype& a)
    {
        const double dynoRpm = a.diesel ? 1500.0 : 3000.0;   // the diesel governs near 2600
        double torque[2] = {0.0, 0.0};
        // the dyno's script, every switch on (all) or off: off is also its own reference (the lead's ruling, 29 Nov 00:01)
        const std::string name = a.name;
        const auto script = [name, dynoRpm](bool on, double dT, Times& t0) {
            t0 = Times{};
            t0.idleFrom = -1.0;
            t0.end = 9.0;
            tee::test::Scenario s(buildPath(name));
            s.at(0.0).spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT)).control("mode", 1).lever(0).ignition(tee::On);
            if (on)
                for (const Switch& w : switches())
                    s.spec(w.path, w.on);
            else
                everySwitchOff(s);
            s.at(0.25).ignition(tee::Start);
            s.at(2.0).ignition(tee::On);
            s.at(3.0).mode(2).dyno(dynoRpm * kRpm);   // MODE_DYNO_ENGINE holding it
            s.at(3.5).throttle(1.0).ramp(0.3);
            return s;
        };
        const ReferenceBound& ref = ownReference("the dyno's script, every switch off: " + name, &a,
                                                 [script](double dT, Times& t0) { return script(false, dT, t0); }, "dyno");
        for (int all : {0, 1})
        {
            Times tm;
            const tee::test::Run r = script(all != 0, 0.0, tm).run(tm.end);
            Verdict v = judge(r, tm, &a, false, ref);
            torque[all] = r.tel("engine.torque").during(6.0, 9.0).mean();
            const double held = r.tel("engine.speed").during(6.0, 9.0).mean();
            if (!(torque[all] > 0.0))
                v.failures.push_back({"torque", "brake torque " + std::to_string(torque[all]) + " N m at full throttle"});
            if (std::fabs(held - dynoRpm * kRpm) > 100.0 * kRpm)
                v.failures.push_back({"dyno", "the dyno held " + std::to_string(held / kRpm) + " rpm"});
            report(v, all ? "all" : "none", a.name, "dyno");
        }
        std::printf("targets: %s on the dyno at %.0f rpm, full throttle: %.0f N m with every switch off, %.0f N m on\n",
                    a.name, dynoRpm, torque[0], torque[1]);
    }
} // namespace

TEST_CASE("targets: full throttle on the engine dyno makes torque: the V8 and the turbo V8", "[nightly][targets]")
{
    dynoCase(*archetype("v8"));
    dynoCase(*archetype("turbo-v8-dual"));
}

TEST_CASE("targets: full throttle on the engine dyno makes torque with every switch on: every archetype",
          "[nightly][targets]")
{
    for (const Archetype& a : archetypes())
        dynoCase(a);
}

TEST_CASE("measure: the idle against its set speed, the cam and the air, under both ECUs", "[.][measure][idle-map]")
{
    std::printf("idle map (V8, neutral, 6 to 10 s after the key): ecu, set rpm, cam, air C: mean, min, max rpm\n");
    for (int ecu : {0, 1})
        for (double set : {0.0, 600.0, 800.0, 1000.0})
            for (double cam : {0.3, 1.0})
                for (double air : {253.15, 293.15})
                {
                    tee::test::Scenario s = started("v8", air);
                    s.at(0.0).spec("ecu.model", ecu).spec("ecu.idle.speed", set * kRpm).spec("valve.cam", cam);
                    const tee::test::Run r = s.run(10.0);
                    const auto w = r.tel("engine.speed").during(6.0, 10.0);
                    const bool stalled = r.tel("engine.state").during(2.0, 10.0).min() != 2.0;
                    std::printf("idle map | ecu %d | set %4.0f | cam %.1f | air %+4.0f C | mean %5.0f | min %5.0f | max "
                                "%5.0f | %s\n",
                                ecu, set, cam, air - 273.15, w.mean() / kRpm, w.min() / kRpm, w.max() / kRpm,
                                stalled ? "STALLED" : "runs");
                    std::fflush(stdout);
                }
}

TEST_CASE("fixed X-001: the custom engine over the default build, its geometry at the Spec's defaults, starts and runs",
          "[nightly][fixed]")
{
    // found 2026-11-24 (every pin at 0: the eight compressed together and the starter stalled); fixed by D in 3d4b400:
    // such a geometry is refused and the layout dial's firing runs, tel.engine.layoutRefused 1
    // its script on the default build, the custom engine on (the case) or every switch off (its own reference: the
    // lead's ruling, 29 Nov 00:01; it was judged against the V8's tour, another build and script)
    const auto script = [](bool custom, double dT, Times& t0) {
        t0 = Times{};
        tee::test::Scenario s = tee::test::Scenario();
        s.at(0.0);
        if (custom)
            s.spec("engine.custom", 1);
        else
            everySwitchOff(s);
        s.at(0.0).spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT)).control("mode", 1).lever(0).clutch(0).ignition(tee::On);
        s.at(t0.start).ignition(tee::Start);
        s.at(t0.started).ignition(tee::On);
        s.at(5.0).throttle(1.0).ramp(0.15);
        s.at(8.5).throttle(0.0).ramp(0.05);
        t0.revFrom = 6.0;
        t0.revTo = 8.5;
        t0.end = 10.0;
        return s;
    };
    Times tm;
    const tee::test::Run r = script(true, 0.0, tm).run(tm.end);
    const Verdict v = judge(r, tm, archetype("v8"), true,
                            ownReference("X-001's script on the default build, every switch off", archetype("v8"),
                                         [script](double dT, Times& t0) { return script(false, dT, t0); }, "X-001"));
    report(v, "engine.custom", "defaults", "X-001");
    CHECK(r.tel("engine.layoutRefused").last() == 1.0);
}

TEST_CASE("fixed X-003: the new combustion and ECU together start the V8 at -20 C", "[nightly][fixed]")
{
    // found 2026-11-24 (no start in 10 s at 253 K with fuel.model and ecu.model on); fixed by H in b09a0a6
    std::uint32_t mask = 0;
    const auto& sw = switches();
    for (std::size_t i = 0; i < sw.size(); ++i)
        if (sw[i].path == "fuel.model" || sw[i].path == "ecu.model")
            mask |= 1u << i;
    REQUIRE(mask != 0);
    for (const char* b : {"v8"})
    {
        Times tm;
        const tee::test::Run r = scenario(Kind::Cold, b, mask, tm).run(tm.end);
        const Verdict v = judge(r, tm, archetype(b), true, referenceBound(b, Kind::Cold));
        report(v, comboName(mask), b, "X-003");
    }
}

TEST_CASE("fixed X-007: the reduced Spec (an 18 kg piston on a single with the automatic) runs", "[fast][fast-2][combo][fixed]")
{
    // found 2026-11-24 (the crank ran away; then Engine::process never returned, or SIGSEGV); D's ae5c99b made the
    // audio thread safe (no state-counted loop, a diverged engine put at rest with FLAG_FAULT), I's f9e26f1 removed the
    // cause (Car::step with the crank's real inertia; the converter's torque capped)
    const auto file = tee::test::contentDirectory() / "builds" / "combo" / "findings" / "x007-heavy-piston.json";
    Times tm;
    tee::test::Scenario s = scenario(Kind::Tour, file.string(), 0u, tm);
    const tee::test::Run r = s.run(tm.end);
    // its own reference: the reduced build through the tour, every switch off (the lead's ruling, 29 Nov 00:01; it was
    // judged against the V8's tour, another build)
    const std::string f = file.string();
    const Verdict v = judge(r, tm, nullptr, false,
                            ownReference("the tour on x007-heavy-piston, every switch off", nullptr,
                                         [f](double dT, Times& t0) {
                                             tee::test::Scenario sc = referenceScenario(Kind::Tour, f, t0);
                                             sc.at(0.0);
                                             everySwitchOff(sc);
                                             if (dT != 0.0)
                                                 sc.spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT));
                                             return sc;
                                         },
                                         "X-007"));
    report(v, "as reduced", "x007-heavy-piston", "X-007");
    CHECK(r.tel("engine.state").during(3.0, 10.5).min() == 2.0);   // it runs throughout
}

namespace
{
    // A start with the key held one second and let go (the ECU's cranking-to-running rule: N1 found a diesel switched
    // off at 540 rpm by a petrol figure, 1792025): it must be running at 3 s and idle on.
    void shortKeyCase(const char* build, bool all)
    {
        // the short key's script, every switch on (all) or off: off is also its own reference (the lead's ruling, 29 Nov
        // 00:01; it was judged against the tour)
        const std::string name = build;
        const auto script = [name](bool on, double dT, Times& t0) {
            t0 = Times{};
            t0.start = 0.25;
            t0.started = 1.25;
            t0.idleFrom = 4.0;
            t0.idleTo = 6.0;
            t0.end = 6.0;
            tee::test::Scenario s(buildPath(name));
            s.at(0.0).spec("env.temperature", 293.15).seedAfterFirst(afterSeed(dT)).seed(loadSeed(dT)).control("mode", 1).lever(0).clutch(0).throttle(0).ignition(tee::On);
            if (on)
                for (const Switch& w : switches())
                    s.spec(w.path, w.on);
            else
                everySwitchOff(s);
            s.at(t0.start).ignition(tee::Start);
            s.at(t0.started).ignition(tee::On);
            return s;
        };
        Times tm;
        const tee::test::Run r = script(all, 0.0, tm).run(tm.end);
        Verdict v = judge(r, tm, archetype(build), false,
                          ownReference("the short key's script, every switch off: " + name, archetype(build),
                                       [script](double dT, Times& t0) { return script(false, dT, t0); }, "short-key"));
        if (r.tel("engine.state").during(3.0, 6.0).min() != 2.0)
            v.failures.push_back({"start", "a one-second key: not running from 3 s on"});
        report(v, all ? "all" : "none", build, "short-key");
    }
} // namespace

TEST_CASE("targets: a one-second key starts the V8 with nothing and everything on", "[fast][fast-2][combo][targets]")
{
    for (const char* b : {"v8"})
        for (bool all : {false, true})
            shortKeyCase(b, all);
}

TEST_CASE("targets: a one-second key starts every archetype with nothing and everything on", "[nightly][targets]")
{
    for (const Archetype& a : archetypes())
        for (bool all : {false, true})
            shortKeyCase(a.name, all);
}

TEST_CASE("the switches reach the same decisions on the default block as on a block one cc larger",
          "[nightly][decisions]")
{
    // D's f89d40c: a switch written while stopped on the default V8's own layout and size (no configure follows) left
    // the physical cylinder and the builder's exhaust as the defaults made them. The same switches, written as events
    // before the start, on the default block and on one 1 cc larger (which configures), must give the same engine:
    // brake torque on the engine dyno at full throttle within 1 %, and the same idle within 1 %. (Measured 19:30: 766.3
    // against 767.4 N m. Run against the tree before f89d40c this X reproduction did not tell the two apart either:
    // the condition that shows the old hole is asked of D.)
    double torque[2] = {0.0, 0.0}, idle[2] = {0.0, 0.0};
    for (int k = 0; k < 2; ++k)
    {
        tee::test::Scenario s;
        s.at(0.0).spec("boost.kind", "Turbo").spec("boost.level", 0.6);
        if (k == 1)
            s.spec("engine.displacement", 0.00576 + 1e-6);
        s.at(0.0).spec("env.temperature", 293.15).spec("fuel.model", 1).spec("boost.model", 1).spec("ecu.model", 1);
        s.at(0.0).control("mode", 1).lever(0).clutch(0).throttle(0).ignition(tee::On);
        s.at(0.25).ignition(tee::Start);
        s.at(2.0).ignition(tee::On);
        s.at(4.0).mode(2).dyno(314.16);
        s.at(4.5).throttle(1.0).ramp(0.3);
        const tee::test::Run r = s.run(8.0);
        REQUIRE(r.ok());
        idle[k] = r.tel("engine.speed").during(2.5, 4.0).mean();
        torque[k] = r.tel("engine.torque").during(6.0, 8.0).mean();
    }
    std::printf("decisions: idle %.1f / %.1f rad/s, dyno torque %.1f / %.1f N m (default block / 1 cc larger)\n", idle[0],
                idle[1], torque[0], torque[1]);
    CHECK(std::fabs(torque[0] - torque[1]) < 0.01 * std::fabs(torque[1]));
    CHECK(std::fabs(idle[0] - idle[1]) < 0.01 * idle[1]);
}
