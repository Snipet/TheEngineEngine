// tests/sim/valvetrain/CamWriteTest.cpp: a cam written far in one step on an idling engine (V, 24 to 30 Dec; the lead's
// rulings of 24 Dec 23:19 and 30 Dec 14:21; docs/handoffs/v-cam-write.md). It asks for more air at once than the idle can
// give in time, and the engine stops, though it idles on that same cam given slowly. sim/valvetrain/lobes.fm holds the
// furthest of the overlap's growth, the intake's closing and the exhaust's opening (either way) to a rate. Without it the
// first case is red: every one of its engines stands still inside a second or two.
#include "Engine.h"

#include <catch2/catch_approx.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using tee::test::lab::Rig;

namespace
{
    constexpr double kBlockSeconds = Rig::kBlock / Rig::kRate;
    constexpr double kCamRate = 0.55;       // lobes.fm's: the CAM dial, a second upwards
    constexpr double kEventRate = 18.0;   // lobes.fm's: the lab, degrees of an event a second

    double rpm(const Rig& r) { return r.tel("engine.speed") * 30.0 / 3.14159265358979; }

    struct Write
    {
        const char* build;
        std::vector<std::pair<std::string, double>> to;
    };

    // The least rpm in the `after` seconds that follow one write, at `at` seconds of an idle. The engine is the one the
    // application opens; each `seed`, written once it runs, is another moment of it (docs/handoffs/heat-seeds.md)
    double leastAfter(const Write& w, double at, double after, int seed = 0)
    {
        Rig r(w.build);
        if (w.to.front().first == "valve.cam")
            r.set("valve.cam", 0.35);
        r.start(at - 1.0);
        if (seed > 0)
            r.write("noise.rs", 1.0 + 1000003.0 * seed);     // lint: moment
        r.play(1.0);
        REQUIRE(rpm(r) > 400.0);
        for (const auto& [path, value] : w.to)
            r.set(path, value);
        double least = 1.0e9;
        r.play(after, [&] { least = std::min(least, rpm(r)); });
        std::printf("[valvetrain] %s, %s written to %g at %.2f s of an idle: least %.0f rpm, then %.0f\n", w.build,
                    w.to.front().first.c_str(), w.to.front().second, at, least, rpm(r));
        return least;
    }
} // namespace

TEST_CASE("a cam written far in one step on an idling engine does not stop it", "[valvetrain][integrated][part-4]")
{
    CHECK(leastAfter({"engines/w16", {{"valve.cam", 0.9}}}, 5.0, 6.0) > 200.0);
    CHECK(leastAfter({"archetypes/small-block-57-carb", {{"valve.inDurSeat", 360.0}}}, 5.0, 6.0) > 200.0);
    CHECK(leastAfter({"archetypes/small-block-57-carb", {{"valve.exCentre", 60.0}}}, 5.0, 6.0) > 200.0);
}

TEST_CASE("a cam whose events are thrown far with little overlap or none added does not stop an idling engine", "[valvetrain][integrated][part-5]")
{
    // both lobes later, with little overlap added (VER's row): the intake closes 22 degrees later, the exhaust opens 38
    CHECK(leastAfter({"archetypes/four-cam-v8-50", {{"valve.inCentre", 150.0}, {"valve.exCentre", 74.0}}}, 5.0, 6.0) > 200.0);
    // a longer intake that opens where it did and closes 60 degrees later: no overlap at all
    CHECK(leastAfter({"archetypes/flat-plane-v8-45", {{"valve.inDurSeat", 346.0}, {"valve.inCentre", 156.0}}}, 5.0, 6.0) > 200.0);
    // both lobes sooner (VER2's): the intake closes 68 degrees sooner, the exhaust opens some 50
    CHECK(leastAfter({"archetypes/four-cam-v8-50", {{"valve.inCentre", 60.0}, {"valve.exCentre", 160.0}}}, 5.0, 6.0) > 200.0);
}

TEST_CASE("the CAM dial: down at once, up at its rate, and a second's drag by hand as its filter alone has it",
          "[valvetrain][integrated][part-5]")
{
    Rig r("default");
    r.set("valve.cam", 0.35);
    r.start(1.5);
    // The seconds from `from` until the dial as heard is half way to `to`, the hand taking `drag` seconds over it
    const auto half = [&](double from, double to, double drag) {
        double t = 0.0, at = -1.0;
        r.play(drag + 2.5, [&] {
            t += kBlockSeconds;
            if (at < 0.0 && std::fabs(r.field("vt.smCam") - from) >= 0.5 * std::fabs(to - from))
                at = t;
            r.set("valve.cam", drag > 0.0 ? from + (to - from) * std::min(t / drag, 1.0) : to);
        });
        REQUIRE(at > 0.0);
        CHECK(std::fabs(r.field("vt.smCam") - to) < 1e-3);
        return at - 0.5 * drag;
    };
    // (the filter alone, 80 ms: a step half way in 55 ms, a steady hand followed 80 ms behind; a block is 11 ms)
    const double drag = half(0.35, 0.9, 1.0), down = half(0.9, 0.35, 0.0), up = half(0.35, 0.9, 0.0);
    std::printf("[valvetrain] the CAM dial half way behind: a second's drag %.0f ms, one write down %.0f, one write up %.0f\n",
                1000.0 * drag, 1000.0 * down, 1000.0 * up);
    CHECK(drag < 0.115);
    CHECK(down < 0.080);
    CHECK(up > 0.5 * 0.55 / kCamRate - 0.02);
    CHECK(up < 0.5 * 0.55 / kCamRate + 0.08);
}

TEST_CASE("the lab's lobes: overlap, the intake's closing and the exhaust's opening come at the rate, all else at once, and so does any at a stand",
          "[valvetrain][integrated][part-5]")
{
    Rig r("archetypes/twin-cam-roadster-18");
    const double dur = r.field("spec.valve.inDurSeat"), centre = r.field("spec.valve.inCentre"), lift = r.field("spec.valve.inLift");
    const double ex = r.field("spec.valve.exDurSeat"), exCentre = r.field("spec.valve.exCentre");
    // standing: at once
    r.play(0.1);
    r.set("valve.inDurSeat", dur + 60.0);
    r.play(0.05);
    CHECK(r.field("vt.lab.lobes.inDurSeat") == float(dur + 60.0));
    r.set("valve.inDurSeat", dur);
    r.start(1.5);
    using Fields = std::vector<std::pair<std::string, double>>;
    // the seconds a write takes to be there, no block of it faster than the rate
    const auto taken = [&](const Fields& to) {
        for (const auto& [path, value] : to)
            r.set("valve." + path, value);
        const auto closing = [&] { return r.field("vt.lab.lobes.inCentre") + 0.5 * r.field("vt.lab.lobes.inDurSeat"); };
        double at = 0.0, was = closing(), most = 0.0;
        for (; at < 6.0; at += kBlockSeconds)
        {
            r.play(kBlockSeconds);
            const double now = closing();
            most = std::max(most, std::fabs(now - was) / kBlockSeconds);
            was = now;
            if (r.field("vt.lab.lobesMoving") == 0.0)
                break;
        }
        for (const auto& [path, value] : to)
            CHECK(r.field("vt.lab.lobes." + path) == float(value));
        CHECK(most < 1.01 * kEventRate);
        r.play(0.5);
        return at + kBlockSeconds;
    };
    const auto waits = [](double degrees) { return Catch::Approx(degrees / kEventRate).margin(2.0 * kBlockSeconds); };
    const double once = 1.5 * kBlockSeconds;
    // the intake 60 degrees longer, 30 at each end, and back: the closing waits either way
    CHECK(taken({{"inDurSeat", dur + 60.0}}) == waits(30.0));
    CHECK(taken({{"inDurSeat", dur}}) == waits(30.0));
    // a lift, a shape; the intake opening later and closing where it did; the exhaust closing sooner and opening where it did
    CHECK(taken({{"inLift", 1.2 * lift}, {"inFat", 0.7}}) < once);
    CHECK(taken({{"inDurSeat", dur - 20.0}, {"inCentre", centre + 10.0}}) < once);
    CHECK(taken({{"exDurSeat", ex - 20.0}, {"exCentre", exCentre + 10.0}}) < once);
    // the overlap alone: the exhaust closing later and opening where it did
    CHECK(taken({{"exDurSeat", ex}, {"exCentre", exCentre}}) == waits(20.0));
    // the exhaust's opening alone, sooner and later, its closing where it was
    CHECK(taken({{"exDurSeat", ex + 20.0}, {"exCentre", exCentre + 10.0}}) == waits(20.0));
    CHECK(taken({{"exDurSeat", ex}, {"exCentre", exCentre}}) == waits(20.0));
    // three at once, 30 of overlap, the closing by 20 and the opening by 10: the furthest of them, not their sum. A lift in
    // the same write comes with the rest
    CHECK(taken({{"inDurSeat", dur + 40.0}, {"inCentre", centre}, {"exCentre", exCentre + 10.0}, {"inLift", lift}}) == waits(30.0));
    CHECK(rpm(r) > 400.0);
}

TEST_CASE("a valve given another kind while the engine turns begins with the events it had", "[valvetrain][integrated][part-5]")
{
    // an idling engine lives on with a cam made a free valve, its angles far from the cam's
    CHECK(leastAfter({"archetypes/small-block-57-carb",
                      {{"valve.inKind", 1.0}, {"valve.freeInOpen", 290.0}, {"valve.freeInClose", 590.0}}}, 5.0, 6.0) > 200.0);
    Rig r("archetypes/twin-cam-roadster-18");
    r.start(1.5);
    // the angles the intake is over 1 mm between, as its table has it (cylinder 0's)
    const auto over1mm = [&] { return std::pair{r.field("vt.lab.showIvo"), r.field("vt.lab.showIn1mm")}; };
    const double before = over1mm().second;
    r.set("valve.freeInOpen", 300.0);
    r.set("valve.freeInClose", 660.0);
    r.play(0.1);
    r.set("valve.inKind", 1.0);
    r.play(0.25);       // (two turns of the cam, and 5 degrees of the way)
    CHECK(r.field("vt.lab.lobesMoving") == 1.0);
    CHECK(over1mm().second == Catch::Approx(before).margin(15.0));
    r.play(6.0);
    CHECK(r.field("vt.lab.lobesMoving") == 0.0);
    CHECK(r.field("vt.lab.lobes.freeInOpen") == 300.0);
    CHECK(r.field("vt.lab.cam[0].durSeat") == 360.0);
    // and back on its cam
    r.set("valve.inKind", 0.0);
    r.play(0.25);
    CHECK(r.field("vt.lab.lobesMoving") == 1.0);
    r.play(6.0);
    CHECK(r.field("vt.lab.lobesMoving") == 0.0);
    CHECK(r.field("vt.lab.cam[0].durSeat") == r.field("spec.valve.inDurSeat"));
    CHECK(over1mm().second == Catch::Approx(before).margin(0.5));
    CHECK(rpm(r) > 400.0);
}

TEST_CASE("the lab taken up again takes the cam it is given, not the one it was left with", "[valvetrain][integrated][part-5]")
{
    // (lab.reset(): a running engine put on the reference's dial, its lobes edited meanwhile, and back on the lab)
    Rig r("archetypes/twin-cam-roadster-18");
    const double dur = r.field("spec.valve.inDurSeat");
    r.start(1.5);
    r.set("valve.model", 0.0);
    r.play(1.0);
    r.set("valve.inDurSeat", dur + 60.0);
    r.play(0.1);
    r.set("valve.model", 1.0);
    r.play(0.3);
    CHECK(r.field("vt.lab.lobes.inDurSeat") == float(dur + 60.0));
    CHECK(r.field("vt.lab.lobesMoving") == 0.0);
}

TEST_CASE("a cam written far in one step, full: every instant of an idle, the engines it killed", "[valvetrain][integrated][nightly]")
{
    // H2's row (docs/handoffs/h2.md, 13b): the dial from 0.35 to 0.9 in one write at 14 instants
    for (const char* build : {"engines/v10-90", "engines/triple-tplane", "engines/v16-45", "engines/w12", "engines/w16"})
        for (int k = 0; k < 14; ++k)
            CHECK(leastAfter({build, {{"valve.cam", 0.9}}}, 5.0 + 0.11 * k, 5.0) > 200.0);
    // the lab's, each lobe thrown to the end of its range
    for (const char* build : {"archetypes/small-block-57-carb", "archetypes/big-block-74-pushrod-v8",
                              "archetypes/twin-cam-roadster-18", "archetypes/air-cooled-flat-six-36"})
        for (const auto& to : std::vector<std::pair<std::string, double>>{
                 {"valve.inDurSeat", 360.0}, {"valve.exDurSeat", 360.0}, {"valve.inCentre", 60.0}, {"valve.exCentre", 60.0}})
            for (int k = 0; k < 3; ++k)
                CHECK(leastAfter({build, {to}}, 5.0, 6.0, k + 1) > 100.0);
    // and those that add little overlap or none
    for (int seed = 1; seed <= 4; ++seed)
    {
        CHECK(leastAfter({"archetypes/four-cam-v8-50", {{"valve.inCentre", 150.0}, {"valve.exCentre", 74.0}}}, 5.0, 7.0, seed) > 200.0);
        CHECK(leastAfter({"archetypes/flat-plane-v8-45", {{"valve.inDurSeat", 346.0}, {"valve.inCentre", 156.0}}}, 5.0, 7.0, seed) > 200.0);
        CHECK(leastAfter({"archetypes/four-cam-v8-50", {{"valve.inCentre", 60.0}, {"valve.exCentre", 160.0}}}, 5.0, 7.0, seed) > 200.0);
        CHECK(leastAfter({"archetypes/straight-six-twin-turbo-30", {{"valve.inCentre", 60.0}, {"valve.exCentre", 160.0}}}, 5.0, 7.0, seed) > 200.0);
        CHECK(leastAfter({"archetypes/four-cam-v8-50",
                          {{"valve.inKind", 1.0}, {"valve.freeInOpen", 325.0}, {"valve.freeInClose", 643.0}}}, 5.0, 7.0, seed) > 200.0);
    }
}

TEST_CASE("lobes on their way when the engine is configured again stand where the build asks", "[valvetrain][integrated][part-5]")
{
    Rig r("default", {{"valve.model", 1.0}});
    r.start(1.5);
    r.set("valve.inDurSeat", 360.0);    // 129 degrees of overlap between them: 7.2 s of the rate
    r.set("valve.exDurSeat", 360.0);
    r.play(0.1);
    CHECK(r.field("vt.lab.lobesMoving") == 1.0);
    const double was = r.field("lay.n");
    r.set("engine.layout", r.field("spec.engine.layout") == 4.0 ? 6.0 : 4.0);     // (another engine, made under the fade)
    r.play(1.0);
    CHECK(r.field("lay.n") != was);
    CHECK(r.field("vt.lab.lobesMoving") == 0.0);
    CHECK(r.field("vt.lab.cam[0].durSeat") == 360.0);
    CHECK(r.field("vt.lab.cam[2].durSeat") == 360.0);
}

TEST_CASE("a build loaded over a running engine: at the rate where nothing is configured, at once where it is",
          "[valvetrain][integrated][part-4]")
{
    // (the lead's ruling, 30 Dec: a load over a running engine is a write across the range like any other)
    Rig r("archetypes/small-block-57-carb");
    r.start(3.0);
    const auto load = [&](const std::string& build, const std::vector<std::pair<std::string, double>>& but) {
        tee::EngineBuild b;
        std::string errors, warnings;
        REQUIRE(tee::loadBuild(r.player(), std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / (build + ".json"), b, errors, warnings));
        for (const auto& [path, value] : but)
            b.values[path] = {value};
        tee::applyBuild(r.player(), b);
    };
    // the same engine with a cam of far more overlap: killed at once, given at the rate it idles on
    load("archetypes/small-block-57-carb", {{"valve.inDurSeat", 360.0}});
    r.play(0.1);
    CHECK(r.field("vt.lab.lobesMoving") == 1.0);
    double least = 1.0e9;
    r.play(4.0, [&] { least = std::min(least, rpm(r)); });
    std::printf("[valvetrain] a cam loaded over the running engine: least %.0f rpm\n", least);
    CHECK(least > 200.0);
    CHECK(r.field("vt.lab.cam[0].durSeat") == 360.0);
    // another engine: configured under the fade, its cam there with it
    load("archetypes/twin-cam-roadster-18", {{"valve.inDurSeat", 360.0}, {"valve.exDurSeat", 360.0}});
    r.play(0.6);
    CHECK(r.field("vt.lab.lobesMoving") == 0.0);
    CHECK(r.field("vt.lab.cam[0].durSeat") == 360.0);
}

namespace
{
    // A throw of the exhaust's centre to 60 on an idling engine, and `path` written to `by` times its value `later` seconds
    // after it, or dragged there over 2 s, a write a block: the lobe travels as if nothing else were written, no block of
    // it faster than the rate and there when the rate says, and the engine lives
    void thrownWith(const char* build, const std::string& path, double by, double later, bool dragged = false)
    {
        INFO(build << ", " << path << " x " << by << (dragged ? " dragged, " : " written, ") << later << " s after the throw");
        Rig r(build);
        r.start(4.0);
        const double from = r.field("spec.valve.exCentre"), was = r.field("spec." + path);
        r.set("valve.exCentre", 60.0);
        double at = r.field("vt.lab.lobes.exCentre"), most = 0.0, there = -1.0, least = 1.0e9, t = 0.0;
        bool written = false;
        if (later == 0.0 && !dragged)
        {
            r.set(path, by * was);
            written = true;
        }
        r.play(from / kEventRate + 2.0, [&] {
            t += kBlockSeconds;
            const double now = r.field("vt.lab.lobes.exCentre");
            most = std::max(most, std::fabs(now - at) / kBlockSeconds);
            at = now;
            if (there < 0.0 && now == 60.0)
                there = t;
            least = std::min(least, rpm(r));
            if (dragged && t >= later && t <= later + 2.1)
                r.set(path, was * (1.0 + (by - 1.0) * std::min((t - later) / 2.0, 1.0)));
            else if (!dragged && !written && t >= later)
            {
                r.set(path, by * was);
                written = true;
            }
        });
        CHECK(most < 1.02 * kEventRate);
        CHECK(there == Catch::Approx((from - 60.0) / kEventRate).margin(3.0 * kBlockSeconds));
        CHECK(least > 150.0);
    }
} // namespace

// VER3's, 30 Dec: the running engine makes its valves again for a bore, a stroke and the CAM dial, by the same call as a
// configure, and the whole throw came in with them: the engine stood still within 1.2 s
TEST_CASE("a bore, a stroke or the CAM dial written while a cam is on its way leaves it on its way", "[valvetrain][integrated][part-5]")
{
    thrownWith("archetypes/small-block-57-carb", "engine.bore", 1.01, 0.0);
    thrownWith("archetypes/small-block-57-carb", "engine.stroke", 1.01, 0.5);
    thrownWith("archetypes/small-block-57-carb", "valve.cam", 2.0, 0.5);
    thrownWith("archetypes/small-block-57-carb", "engine.bore", 1.03, 0.2, true);
}

TEST_CASE("a bore, a stroke or the CAM dial written while a cam is on its way, full", "[valvetrain][integrated][nightly]")
{
    for (const char* build : {"archetypes/small-block-57-carb", "archetypes/four-cam-v8-50", "archetypes/twin-cam-roadster-18"})
        for (const auto& [path, by] : std::vector<std::pair<std::string, double>>{{"engine.bore", 1.01}, {"engine.bore", 1.001}, {"engine.stroke", 1.01}, {"valve.cam", 2.5}})
            for (const double later : {0.0, 0.5})
                thrownWith(build, path, by, later);
    for (const char* build : {"archetypes/small-block-57-carb", "archetypes/four-cam-v8-50", "archetypes/twin-cam-roadster-18"})
        for (const char* path : {"engine.bore", "engine.stroke"})
            thrownWith(build, path, 1.03, 0.2, true);
}

TEST_CASE("a valve given another kind while a cam is on its way goes on from where the cam stands", "[valvetrain][integrated][part-5]")
{
    Rig r("archetypes/small-block-57-carb");
    r.start(4.0);
    r.set("valve.freeInOpen", 290.0);
    r.set("valve.freeInClose", 590.0);
    r.set("valve.inDurSeat", 360.0);
    r.play(1.0);
    CHECK(r.field("vt.lab.lobesMoving") == 1.0);
    // (the lobe's own: what the lab shows pairs cylinder 0's table with the cam built last, two cams while one travels)
    const double over1mm = r.field("vt.lab.lobes.inDur1mm");
    r.set("valve.inKind", 1.0);
    r.play(0.25);
    CHECK(r.field("vt.lab.lobesMoving") == 1.0);
    CHECK(r.field("vt.lab.showIn1mm") == Catch::Approx(over1mm).margin(20.0));
    double least = 1.0e9;
    r.play(6.0, [&] { least = std::min(least, rpm(r)); });
    CHECK(least > 200.0);
    CHECK(r.field("vt.lab.lobesMoving") == 0.0);
    CHECK(r.field("vt.lab.cam[0].durSeat") == 300.0);
}

// VER3's, 30 Dec: a flank of 40 degrees written to 20 let far more through at the same angles, and the engine stopped.
// To 10 the v6 stopped with the flank at the events' own rate (31 Dec), so its degrees count for more
TEST_CASE("a free valve's flank written far in one step travels too, and does not stop an idling engine", "[valvetrain][integrated][part-5]")
{
    constexpr double kFlankRate = kEventRate / 1.5;
    for (const auto& [build, to] : std::vector<std::pair<std::string, double>>{
             {"archetypes/four-cam-v8-50", 20.0}, {"archetypes/straight-six-twin-turbo-30", 20.0}, {"archetypes/v6-35-na", 10.0}})
    {
        INFO(build);
        Rig r(build, {{"valve.inKind", 1.0}, {"valve.exKind", 1.0}});
        r.start(5.0);
        REQUIRE(rpm(r) > 400.0);
        double was = r.field("vt.lab.lobes.freeFlank"), most = 0.0, there = -1.0, least = 1.0e9, t = 0.0;
        const double from = was;
        r.set("valve.freeFlank", to);
        r.play(from / kFlankRate + 4.0, [&] {
            t += kBlockSeconds;
            const double now = r.field("vt.lab.lobes.freeFlank");
            most = std::max(most, std::fabs(now - was) / kBlockSeconds);
            was = now;
            if (there < 0.0 && now == to)
                there = t;
            least = std::min(least, rpm(r));
        });
        std::printf("[valvetrain] %s, the flank %g to %g: there in %.2f s, least %.0f rpm\n", build.c_str(), from, to, there, least);
        CHECK(most < 1.02 * kFlankRate);
        CHECK(there == Catch::Approx((from - to) / kFlankRate).margin(3.0 * kBlockSeconds));
        CHECK(least > 200.0);
    }
}

// What a write costs, counted and not timed: each table is a lobe solved, and one made at every step of a way runs past real
// time (VER3 on a typed bore, S1 on the second stage's fields, 31 Dec: no cylinder reads the stage that rests, so nothing
// held its tables back). Every field a build may write, alone and with a bore, on an engine of one stage and one of two, each
// stage playing. A block here is 512 samples, 64 control ticks
TEST_CASE("whatever field of the valves is written, few tables are made a block, alone or with a bore", "[valvetrain][integrated][part-4]")
{
    for (const auto& [build, speed] : std::vector<std::pair<std::string, double>>{
             {"archetypes/four-cam-v8-50", 1500.0}, {"first", 1500.0}, {"first", 5000.0}})
    {
        Rig r(build);
        r.start(1.0);
        r.ctl().dynoSpeed = float(speed * 3.14159265358979 / 30.0);
        r.ctl().dynoRate = 0.0f;
        r.ctl().mode = 2;
        r.play(1.0);
        REQUIRE(std::fabs(rpm(r) - speed) < 0.1 * speed);
        const double bore = r.field("spec.engine.bore");
        REQUIRE(bore > 0.0);
        double mostAlone = 0.0, mostBore = 0.0, sumMost = 0.0;
        std::string worst;
        int fields = 0;
        for (const auto& f : r.player().specFields())
        {
            // (not the model: the reference's has no tables)
            if (f.path.rfind("valve.", 0) != 0 || !f.hasRange || f.path == "valve.model")
                continue;
            ++fields;
            const double from = r.field("spec." + f.path), step = f.isInt() ? 1.0 : 0.15 * (f.maximum - f.minimum);
            const double to = from + step <= f.maximum ? from + step : from - step;
            for (const bool withBore : {false, true})
            {
                double was = r.field("vt.lab.tablesMade"), most = 0.0, sum = 0.0;
                r.set(f.path, withBore ? from : to);
                if (withBore)
                    r.set("engine.bore", fields % 2 == 0 ? bore : 1.03 * bore);
                r.play(withBore ? 0.2 : 0.1, [&] {
                    const double now = r.field("vt.lab.tablesMade"), made = now >= was ? now - was : now;
                    was = now;
                    most = std::max(most, made);
                    sum += made;
                });
                INFO(build << " at " << speed << ", " << f.path << " to " << to << (withBore ? ", with a bore" : ", alone"));
                CHECK(most <= 20.0);        // (one a tick: 64)
                CHECK(sum <= 100.0);        // (600 in the 0.1 s alone)
                (withBore ? mostBore : mostAlone) = std::max(withBore ? mostBore : mostAlone, most);
                if (sum > sumMost)
                    sumMost = sum, worst = f.path;
            }
        }
        std::printf("[valvetrain] %s at %.0f rpm, %d fields of the valves: %.0f tables in a block at most, %.0f with a bore; %.0f after one write (%s)\n",
                    build.c_str(), speed, fields, mostAlone, mostBore, sumMost, worst.c_str());
        CHECK(fields > 40);
    }
}

TEST_CASE("a free valve's angle written across the cycle's end goes the short way round", "[valvetrain][integrated][part-4]")
{
    // (held on the dyno: no engine runs on these angles)
    struct Angle
    {
        const char* field;
        double first, second;   // the side of the cycle's end it is taken to first, and the other
        bool there, back;       // whether the way to the second, and back, adds overlap or moves one of the two events held
    };
    for (const Angle& a : {Angle{"freeInOpen", 700.0, 20.0, false, true}, Angle{"freeInClose", 700.0, 20.0, true, true},
                           Angle{"freeExOpen", 20.0, 700.0, true, true}, Angle{"freeExClose", 20.0, 700.0, false, true}})
    {
        const std::string path = std::string("valve.") + a.field;
        Rig r("archetypes/four-cam-v8-50", {{"valve.inKind", 1.0}, {"valve.exKind", 1.0}});
        r.start(1.0);
        r.ctl().dynoSpeed = float(1500.0 * 3.14159265358979 / 30.0);
        r.ctl().dynoRate = 0.0f;
        r.ctl().mode = 2;
        r.play(0.5);
        r.set(path, a.first);
        r.play(120.0 / kEventRate);
        REQUIRE(r.field("vt.lab.lobesMoving") == 0.0);
        REQUIRE(rpm(r) > 1000.0);
        const auto cross = [&](double to, bool waits) {
            INFO(path << " to " << to);
            r.set(path, to);
            double t = 0.0, there = -1.0;
            bool wayRound = false;
            r.play(40.0 / kEventRate + 0.5, [&] {
                t += kBlockSeconds;
                const double now = r.field(std::string("vt.lab.lobes.") + a.field);
                wayRound = wayRound || (now > 21.0 && now < 699.0);
                if (there < 0.0 && now == to)
                    there = t;
            });
            CHECK_FALSE(wayRound);
            CHECK(there == Catch::Approx(waits ? 40.0 / kEventRate : kBlockSeconds).margin(3.0 * kBlockSeconds));
        };
        cross(a.second, a.there);
        cross(a.first, a.back);
    }
}
