// tests/sim/vehicle/EngineTest.cpp: the vehicle model (car.model 1) driven by the whole engine (sim/engine.fm) through
// card C's tee::test::Scenario: card I's integrated tests. (car.model 0 is the reference to the bit: the null test,
// tests/sim/NullTest.cpp, runs with it.)
//
// The fast tier's budget (01-rules.md §3; moved by the build steward at the lead's leave, no assertion or bound changed):
// the quarter mile's quick form runs the light front-drive four alone, its full form every archetype [nightly].
#include "sim/core/Engine.h"
#include "tee/test/Scenario.h"

#include <initializer_list>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <map>
#include <vector>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>

namespace
{
    std::string slurp(const std::filesystem::path& p)
    {
        std::ifstream in(p, std::ios::binary);
        std::ostringstream s;
        s << in.rdbuf();
        return s.str();
    }

    // A car build's fields written into a Scenario's Spec at time 0 (content/builds/cars/<name>.json)
    tee::test::Scenario& withCar(tee::test::Scenario& s, const std::string& name)
    {
        const auto doc = nlohmann::json::parse(
            slurp(std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "cars" / (name + ".json")));
        s.at(0.0);
        for (const auto& [key, value] : doc["spec"]["car"].items())
        {
            if (value.is_string())
                s.spec("car." + key, value.get<std::string>());
            else if (value.is_boolean())
                s.spec("car." + key, value.get<bool>() ? 1.0 : 0.0);
            else
                s.spec("car." + key, value.get<double>());
        }
        return s;
    }

    // Started, in drive mode, in neutral: the engine idling by 2.5 s
    tee::test::Scenario started(const std::string& build)
    {
        tee::test::Scenario s(build);
        s.at(0.0).mode(1).lever(0).clutch(0.0).brake(0.0).throttle(0.0).ignition(tee::On);
        s.at(0.25).ignition(tee::Start).until(2.0).ignition(tee::On);
        return s;
    }

    int bits(double flags) { return static_cast<int>(flags); }

    // The force budget of one rear wheel over [from, to] s, by tyre.fm's own law for the Street compound (VEH_COMPOUND's
    // row: mu 1.00, load sensitivity 0.10 per 4,000 N, never below half; its window 325 +- 40 K, 0.06 lost 40 K under
    // it and 0.20 lost 60 K over it; S(1) of its Magic Formula, B 21.5, C 1.65, E 0.8, is 0.748) and the coupe's tyre
    // radius (0.34 m, content/builds/cars/rwd-v8-coupe.json): the drive the axle puts through it, the most the tyre
    // takes at its peak, and what it takes sliding
    struct Budget
    {
        double drive = 0.0, peak = 0.0, sliding = 0.0, load = 0.0, tread = 0.0;
    };
    // The same law from a wheel's means (a Bench's reads)
    Budget streetBudget(double load, double tread, double torque)
    {
        Budget b;
        b.load = load;
        b.tread = tread;
        b.drive = torque / 0.34;
        const double ls = std::max(1.0 - 0.10 * (b.load - 4000.0) / 4000.0, 0.5);
        const double cold = std::min(std::max((285.0 - b.tread) / 40.0, 0.0), 1.0) * 0.06;
        const double hot = std::min(std::max((b.tread - 365.0) / 60.0, 0.0), 1.0) * 0.20;
        b.peak = b.load * 1.00 * (1.0 - cold - hot) * ls;
        b.sliding = 0.7483 * b.peak;
        return b;
    }
    Budget rearBudget(const tee::test::Run& r, int wheel, double from, double to)
    {
        const std::string i = "[" + std::to_string(wheel) + "]";
        Budget b;
        b.load = r.tel("car.wheelLoad" + i).during(from, to).mean();
        b.tread = r.tel("car.wheelTemp" + i).during(from, to).mean();
        b.drive = r.tel("car.wheelTorque" + i).during(from, to).mean() / 0.34;
        const double ls = std::max(1.0 - 0.10 * (b.load - 4000.0) / 4000.0, 0.5);
        const double cold = std::min(std::max((285.0 - b.tread) / 40.0, 0.0), 1.0) * 0.06;
        const double hot = std::min(std::max((b.tread - 365.0) / 60.0, 0.0), 1.0) * 0.20;
        b.peak = b.load * 1.00 * (1.0 - cold - hot) * ls;
        b.sliding = 0.7483 * b.peak;
        return b;
    }

    // The coupe's launch on the paddles, street tyres in 300 K air, flat out from 2.8 s, up at 5.5 and 7.5 s
    tee::test::Scenario launch()
    {
        tee::test::Scenario s = started("v8");
        withCar(s, "rwd-v8-coupe");
        s.at(0.0).spec("car.tyre", "Street");
        s.at(0.0).spec("env.temperature", 300.0);     // (the v8 build stands at -40 C: the launch is in 300 K air)
        s.at(2.5).shiftUp();
        return s;
    }

    // The seconds a driven tyre is past 1.5 times its peak slip (car.flags bit 1) over (from, to)
    double spinning(const tee::test::Run& r, double from, double to)
    {
        const auto flags = r.tel("car.flags");
        const auto& t = flags.times();
        const auto& f = flags.values();
        double out = 0.0;
        for (std::size_t i = 1; i < t.size(); ++i)
            if (t[i] > from && t[i] < to && (bits(f[i]) & 1) != 0)
                out += t[i] - t[i - 1];
        return out;
    }
} // namespace

// (Restated 30 Dec, the lead's rulings (a) and (ii), and on a Bench over six seeds. This case once wanted the spin gone in
// third. On the base tree, the clutch at 1.35 times the estimate, it hooks up: third's closing takes some 0.8 s and the
// clutch then holds. On a clutch sized on the pulse (the most of 16-sample means) the spin of first and second carries
// on through third (1.45 to 1.51 s of its last 1.5): that was the clutch's size, not the tyre's. The clutch is now sized
// on the engine's mean torque over a cycle (vehicle.fm, dryCap()), as a real dry clutch is: it hooks up, as on the
// base. So the spin in third's hold tells the pulse's clutch from this one; third's closing is the base's (a closing is
// on the estimate's capacity, as before the torque seen: the closing's cases in ClutchHoldTest.cpp), and
// ClutchHoldTest.cpp holds the rest of the law. The case after this one holds a third gear taken
// without a spin.)
namespace
{
    // the reference's V8 (its 6.2 L) in the rear-drive coupe on street tyres (content/builds/cars/rwd-v8-coupe.json, its
    // tyres Street), 300 K air, the paddles' robotised clutch: started, into first at 2.5 s, floored from 2.8 s, up at
    // 5.5 and 7.5 s; k 0 the default engine (no seed: the application's, fresh-open, as the Bench makes it: reset(rate)
    // then applyBuild), k > 0 another engine off the line (noise.rs = 1 + 1000003 k before the first block: kind 3 of
    // docs/handoffs/heat-seeds.md). What
    // it holds, on each: a spin in first; third's closing synchronised at the base's pace, after 8.18 s and by 8.43 (a
    // closing on the estimate's capacity: 8.299 to 8.331 s on the six engines, as on the estimate alone; with the torque
    // seen through the closing, v2, 8.000 to 8.064, the line midway; the pulse's 7.733; 8.43 a tenth past the base's
    // latest; card D, the closing, 31 Dec); then no spin and the clutch holding over 8.5 to 10 s (the pulse's clutch
    // spins 1.45 to 1.51 s there, 1.51 on the default engine).
    // The force budget per rear wheel is printed, not held: its margin is chance (sliding less drive -14 to +73 N on
    // some 3,200 over the six seeds).
    void launchSeeds(int from, int to)
    {
        const std::map<std::string, double> car = {{"car.model", 1}, {"car.mass", 1700}, {"car.drive", 1}, {"car.wheelbase", 2.72},
            {"car.cgHeight", 0.53}, {"car.frontWeight", 0.54}, {"car.track", 1.6}, {"car.cdA", 0.77}, {"car.clA", 0}, {"car.aeroBalance", 0.45},
            {"car.tyre", 1}, {"car.tyreRadius", 0.34}, {"car.wheelInertia", 1.4}, {"car.brakeDecel", 1.2}, {"car.brakeBias", 0.62},
            {"car.abs", 1}, {"car.gearbox", 0}, {"car.gears", 6}, {"car.autoGearing", 1}, {"car.rearPreload", 80}, {"car.rearKTorque", 0.25},
            {"env.temperature", 300.0}};
        for (int k = from; k < to; ++k)
        {
            tee::test::core::Bench b("v8", car);
            if (k > 0)
                b.write("noise.rs", 1.0 + 1000003.0 * k);     // (k 0: the default engine, no seed)
            const double dt = 512.0 / 48000.0;
            double t = 0.0, first = 0.0, hold = 0.0, into = 0.0, slip = 0.0, synced = -1.0, n = 0.0;
            double load[2] = {0, 0}, tread[2] = {0, 0}, tq[2] = {0, 0};
            bool up1 = false, up2 = false, up3 = false;
            b.ctl().mode = tee::EnginePlayer::kModeDrive;
            b.ctl().lever = 0;
            b.ctl().throttle = 0.0f;
            b.play(10.0, [&] {
                t += dt;
                b.ctl().ignition = t >= 0.25 && t < 2.0 ? tee::EnginePlayer::kIgnitionStart : tee::EnginePlayer::kIgnitionOn;
                if (!up1 && t >= 2.5) { b.ctl().shiftUp += 1; up1 = true; }
                if (!up2 && t >= 5.5) { b.ctl().shiftUp += 1; up2 = true; }
                if (!up3 && t >= 7.5) { b.ctl().shiftUp += 1; up3 = true; }
                b.ctl().throttle = t < 2.8 ? 0.0f : float(std::fmin((t - 2.8) / 0.1, 1.0));
                const bool spin = (bits(b.tel("car.flags")) & 1) != 0;
                const double s = std::fabs(b.tel("car.clutchSlip"));
                if (spin && t > 3.0 && t < 5.4)
                    first += dt;
                if (spin && t > 7.5 && t < 8.5)
                    into += dt;
                if (synced < 0.0 && t > 7.6 && s < 5.0)
                    synced = t;
                if (t >= 8.5)
                {
                    if (spin)
                        hold += dt;
                    slip += s;
                    for (int w = 0; w < 2; ++w)
                    {
                        const std::string i = "[" + std::to_string(w + 2) + "]";
                        load[w] += b.field("car.m1.tyre" + i + ".fz");
                        tread[w] += b.field("car.m1.tyre" + i + ".temp");
                        tq[w] += b.field("car.m1.tDrive" + i);
                    }
                    n += 1.0;
                }
            });
            std::printf("launch, seed %d: spinning %.2f s of first's 2.4; third synchronised at %.3f s, %.2f s spinning through its closing; over 8.5 to 10 s %.2f s spinning, the clutch's slip %.3f rad/s\n",
                        k, first, synced, into, hold, slip / n);
            for (int w = 0; w < 2; ++w)
            {
                const Budget bu = streetBudget(load[w] / n, tread[w] / n, tq[w] / n);
                std::printf("launch, seed %d: third's budget, wheel %d (printed, not held): load %.0f N, tread %.1f K; drive %.0f N against sliding %.0f and peak %.0f\n",
                            k, w + 2, bu.load, bu.tread, bu.drive, bu.sliding, bu.peak);
            }
            INFO("seed " << k);
            CHECK(first > 0.3);
            CHECK(int(b.tel("car.gear") + 0.5) == 3);
            CHECK(synced > 8.18);
            CHECK(synced < 8.43);
            CHECK(hold == 0.0);
            CHECK(slip / n < 0.5);
            CHECK(b.tel("car.speed") > 20.0);
        }
    }
}

// Two by day, the default engine and one other: the closing's margins (8.18 and 8.43 s against 8.299 to 8.331 over the
// six engines) are three to four times their whole spread (0.032 s), and the spin and the slip
// in third's hold read 0.00 and 0.000 on all: no draw is a coin; the other four engines by night. (Tagged [clutch]: a Bench's case, it runs in
// vehicle.clutch with the clutch's cases on their one kept player, not in vehicle.engine beside the Scenarios.)
TEST_CASE("engine.launch: a strong rear-drive car on street tyres spins them in first and hooks up in third, on two seeds",
          "[vehicle][clutch]")
{
    launchSeeds(0, 2);
}

TEST_CASE("engine.launch: the coupe's launch, its further seeds", "[vehicle][clutch][nightly]")
{
    launchSeeds(2, 6);
}

TEST_CASE("engine.launch: into third without a spin, the coupe holds at full pedal", "[vehicle][engine]")
{
    // first and second at 0.15 pedal (no spin: at 0.35 it spun 3.85 s, at 0.2 it chirped 0.07 s), up into third at
    // 7.5 s, floored from 8 s:
    // the drive under the peak, so a
    // tyre that is not spinning keeps its grip
    tee::test::Scenario s = launch();
    s.at(2.8).throttle(0.15).ramp(0.1);
    s.at(5.5).shiftUp();
    s.at(7.5).shiftUp();
    s.at(8.0).throttle(1.0).ramp(0.1);
    const tee::test::Run r = s.run(10.0);
    REQUIRE(r.ok());
    // (the setting: no spin carried into third: a chirp under 0.1 s at most over 3 to 8 s (0.04 at 0.15 pedal), and none
    // over third's entry and the floor, 7.5 to 8.5 s)
    const double before = spinning(r, 3.0, 8.0), entry = spinning(r, 7.5, 8.5), held = spinning(r, 8.5, 10.0);
    for (int w : {2, 3})
    {
        const Budget b = rearBudget(r, w, 8.5, 10.0);
        std::printf("launch: into third without a spin, wheel %d: drive %.0f N against sliding %.0f and peak %.0f (tread %.1f K)\n",
                    w, b.drive, b.sliding, b.peak, b.tread);
        CHECK(b.drive < b.peak);
    }
    std::printf("launch: into third without a spin: %.2f s spinning over 3 to 8 s, %.2f s of 8.5 to 10 s floored in third\n", before, held);
    REQUIRE(r.tel("car.gear").last() == 3.0);
    REQUIRE(before < 0.1);
    REQUIRE(entry == 0.0);
    CHECK(held == 0.0);
}

TEST_CASE("engine.shift: a dog box's upshift cuts the ignition through the ECU; a downshift blips the engine up",
          "[vehicle][engine]")
{
    tee::test::Scenario s = started("v8");
    withCar(s, "rwd-v8-coupe");
    s.at(0.0).spec("car.gearbox", "Sequential");
    s.at(2.5).shiftUp();
    s.at(2.8).throttle(0.6).ramp(0.2);
    s.at(5.0).shiftUp();
    s.at(7.0).throttle(0.0).ramp(0.05);
    s.at(7.3).shiftDown();
    const tee::test::Run r = s.run(8.5);
    REQUIRE(r.ok());
    const auto cut = r.tel("car.flags").during(4.95, 5.2);
    const auto fuel = r.tel("engine.flags").during(4.95, 5.2);
    std::printf("shift: car flags up to %d, engine flags up to %d during the upshift; engine %.0f rad/s before the "
                "downshift, %.0f during it\n",
                bits(cut.max()), bits(fuel.max()), r.tel("engine.speed").during(7.1, 7.3).min(),
                r.tel("engine.speed").during(7.3, 7.5).max());
    CHECK((bits(cut.max()) & 32) != 0);           // the cut asked for
    CHECK((bits(fuel.max()) & 2) != 0);           // and the ECU's fuel cut on
    CHECK(r.tel("car.gear").during(5.3, 7.0).min() == 2.0);
    CHECK((bits(r.tel("engine.flags").during(5.3, 6.9).max()) & 2) == 0);   // released
    CHECK(r.tel("engine.speed").during(7.3, 7.5).max() > 1.1 * r.tel("engine.speed").during(7.1, 7.3).min());
    CHECK(r.tel("car.gear").last() == 1.0);
}

TEST_CASE("engine.coastdown: in neutral the car slows as its drag and rolling say", "[vehicle][engine]")
{
    tee::test::Scenario s = started("v8");
    withCar(s, "light-fwd-four");
    s.at(0.0).spec("car.gearbox", "Automatic");
    s.at(0.0).spec("env.temperature", 300.0);     // (the v8 build stands at -40 C: the coast-down is in 300 K air)
    s.at(2.5).lever(1);
    s.at(2.8).throttle(1.0).ramp(0.1);
    s.at(12.0).throttle(0.0).lever(0);
    const tee::test::Run r = s.run(22.0);
    REQUIRE(r.ok());
    const auto v = r.tel("car.speed");
    const double v0 = v.at(13.0), v1 = v.at(21.0);
    // the hatch: 1150 kg, CdA 0.63, street tyres (0.010, rising with v^2 / 19600), wheels of 0.9 kg m^2 at 0.31 m
    // the air's density from spec.env (101325 Pa, 300 K): 1.177 kg/m^3
    const double rho = 101325.0 / (287.05 * 300.0);
    const double m = 1150.0, c = 0.010 * m * 9.81, k = 0.5 * rho * 0.63 + c * 0.00005102;
    const double mEff = m + 4.0 * 0.9 / (0.31 * 0.31);
    const double rr = std::sqrt(c / k);
    const double analytic = rr * std::tan(std::atan(v0 / rr) - std::sqrt(k * c) * 8.0 / mEff);
    std::printf("coast-down in the engine: %.3f m/s to %.3f in 8 s (analytic %.3f)\n", v0, v1, analytic);
    CHECK(v0 > 25.0);
    CHECK(v1 == Catch::Approx(analytic).epsilon(0.01));
}

TEST_CASE("engine.stall: a clutch dumped at idle in a tall gear stalls the engine, as the reference does",
          "[vehicle][engine]")
{
    tee::test::Scenario s = started("v8");
    withCar(s, "rwd-v8-coupe");
    s.at(2.5).clutch(1.0);
    s.at(3.0).lever(4);
    s.at(3.5).clutch(0.0);
    const tee::test::Run r = s.run(6.0);
    REQUIRE(r.ok());
    std::printf("stall: engine state %g, speed %.1f rad/s, gear %g\n", r.tel("engine.state").last(),
                r.tel("engine.speed").last(), r.tel("car.gear").last());
    CHECK(r.tel("engine.state").during(2.4, 3.4).min() == 2.0);
    CHECK(r.tel("engine.state").last() != 2.0);
    CHECK(r.tel("engine.speed").last() < 10.0);
}

namespace
{
    // the body of "engine.quartermile:...": every case of `cases` (the quick form takes the first, the full form all)
    void caseOf_engine_quartermile_(std::initializer_list<const char*> cases)
{
    // Each archetype at its own mass with an engine of its kind (the reference's layouts), on drag radials (tyres that hook), through an automatic
    // (the rule of thumb's cars shift themselves): a burnout on the line lock to warm them, staged at 6 s, the green at
    // 8.5 s, the brakes off and the pedal brought down over 0.6 s (a driver who keeps them hooked). The rule of thumb
    // (ET = 5.825 (lb/hp)^(1/3) s, trap = 234 (hp/lb)^(1/3) mph) takes the engine's power: here the 90th percentile of
    // what the wheels saw from the green to the finish, over the gears' 0.97 (a peak would take the shafts' swing).
    for (const std::string car : cases)
    {
        tee::test::Scenario s = started("default");
        withCar(s, car);
        // each with the engine its kind has: a 1.6 L four, a 5.7 L V8, a 3 L six with a turbo
        if (car == "light-fwd-four")
            s.at(0.0).spec("engine.layout", "Inline 4").spec("engine.displacement", 0.0016);
        else if (car == "rwd-v8-coupe")
            s.at(0.0).spec("engine.layout", "V8 crossplane").spec("engine.displacement", 0.0057);
        else
            s.at(0.0).spec("engine.layout", "Inline 6").spec("engine.displacement", 0.003).spec("boost.kind", "Turbo")
                .spec("boost.level", 0.6);
        s.at(0.0).spec("car.tyre", "Drag radial").spec("car.gearbox", "Automatic").spec("car.abs", 0.0);
        s.at(2.3).lever(1).buttons(1);
        s.at(2.5).throttle(1.0);
        s.at(5.0).throttle(0.0).buttons(0).brake(1.0);
        s.at(6.0).strip();
        s.at(8.5).brake(0.0).throttle(0.15);
        s.at(8.5).throttle(1.0).ramp(0.6);
        const tee::test::Run r = s.run(28.0);
        REQUIRE(r.ok());
        const auto doc = nlohmann::json::parse(
            slurp(std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "cars" / (car + ".json")));
        const double kg = doc["spec"]["car"]["mass"].get<double>();
        const double t = r.tel("car.t1320").last(), v = r.tel("car.v1320").last() / 0.44704;
        std::vector<double> p = r.tel("car.wheelPower").during(8.5, 8.5 + t).values();
        REQUIRE(!p.empty());
        std::sort(p.begin(), p.end());
        const double watts = p[static_cast<std::size_t>(0.9 * static_cast<double>(p.size() - 1))] / 0.97;
        const double lb = kg * 2.20462, hp = watts / 745.7;
        const double et = 5.825 * std::cbrt(lb / hp), mph = 234.0 * std::cbrt(hp / lb);
        std::printf("quarter mile, %s (%.0f kg, %.0f kW): rt %.3f, 60 ft %.3f, ET %.3f s (rule %.3f), trap %.1f mph (rule "
                    "%.1f)\n",
                    car.c_str(), kg, watts / 1000.0, r.tel("car.tReaction").last(), r.tel("car.t60").last(), t, et, v, mph);
        CHECK(r.tel("car.stripState").last() == 5.0);
        CHECK(t == Catch::Approx(et).epsilon(0.08));
        CHECK(v == Catch::Approx(mph).epsilon(0.08));
    }
}
} // namespace

// The quick form, in every run (01-rules.md §3, the build steward at the lead's leave): the light front-drive four alone.
TEST_CASE("engine.quartermile: each archetype's quarter mile within 8 % of what weight and power predict (quick: the light front-drive four alone)", "[vehicle][engine]")
{
    caseOf_engine_quartermile_({"light-fwd-four"});
}

// The full form, nightly: every case.
TEST_CASE("engine.quartermile: each archetype's quarter mile within 8 % of what weight and power predict", "[vehicle][engine][nightly]")
{
    caseOf_engine_quartermile_({"light-fwd-four", "rwd-v8-coupe", "awd-turbo-six"});
}
