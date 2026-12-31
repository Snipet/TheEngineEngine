// ClutchHoldTest.cpp: a dry clutch holds the engine it is fitted to. Its capacity was 1.35 times the engine's own
// estimate of its peak, a four-stroke's torque from its displacement; a rotary and a two-stroke make about twice that,
// so their clutch slipped for good at full pedal (card D's sweep, 25 Dec: rotary-twin-13 slipping 266 rad/s in fifth
// at 7,925 rpm). Now 1.35 times the larger of the estimate and the most of the engine's means over a whole cycle,
// fading over a minute, put back when the engine is remade (vehicle.fm, dryCap(); the lead's law (ii), 30 Dec). The
// cases, each red on its own break of the law (a one-line change in a copy of sim/), in one ctest entry with one kept
// player (vehicle.clutch; docs/plan/01-rules.md section 3); the rotary's and the triple's cases and the further
// engines in vehicle.clutch.nightly (each break is still red by day):
//   the rotary flat out locks in top; then eased off and floored, it stays locked: one run;
//   the pulse: a clutch sized on the mean slips a little at each firing where the crank's inertia does not carry the
//   pulse: the small turbo triple most (three-cylinder-10-turbo in sixth), held between its law's and the estimate's.
//   The cure is what a real car has between the engine and the friction face (the disc's sprung hub, a dual-mass
//   flywheel): a card of its own, not a larger factor here;
//   the cycle's angle the engine gives the car (four-stroke, two-stroke, rotary);
//   the launch helper (Vehicle::launch) on the same capacity: on a light car on drag slicks its clutch passes more than
//   1.35 times the estimate;
//   another engine loaded in place, and the engine made smaller in place: the torque seen is the engine's own.
// Card D, the vehicle's owner.
#include "sim/core/Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>

namespace
{
    using tee::test::core::Bench;
}

// (By night, vehicle.clutch.nightly: some 22 s here, some 25 on the slowest runner class, K and the lead, 30 Dec;
// by day the estimate alone is red on the helper's case and on engine.launch's closing.)
TEST_CASE("clutch: the rotary flat out locks in top; eased off and floored, it stays locked", "[vehicle][clutch][nightly]")
{
    // rotary-twin-13 up the paddles flat out (fifth at some 23 s), then:
    //   5 to 8 s after the last upshift, the clutch's slip under 1 rad/s (on the estimate alone some 400, slipping for
    //   good: it never locks, so 3 s of reading tell it);
    //   from 8 s, 18 s at 15 % pedal: the torque seen fades (by exp(-18/60), 0.74) under 1/1.35 of what the engine makes
    //   floored, so that the floor's own cycle means, not the memory, must hold it (12 s is the least that makes it so,
    //   from 262 N m faded against the floor's 290; 18 s leaves a tenth, checked below), then floored: the slip 2 to 5 s
    //   after the floor under 1 (on the estimate alone some 430).
    const char* build = "archetypes/rotary-twin-13";
    Bench b(build);
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.ctl().lever = 0;
    b.start(1.0);
    const double red = b.tel("engine.redline");
    const double dt = 512.0 / 48000.0;
    const int gears = int(b.field("car.m1.box.n") + 0.5);
    double t = 0.0, lastShift = 0.0, topAt = -1.0, floorAt = -1.0, held = 0.0, after = 0.0, seenFloor = -1.0, kmh = 0.0;
    int top = 0, nHeld = 0, nAfter = 0;
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 1.0f;
    std::vector<float> l(512), r(512);
    while (t < 90.0)
    {
        b.player().process(l.data(), r.data(), 512);
        t += dt;
        const int g = int(b.tel("car.gear") + 0.5);
        if (g > top)
        {
            top = g;
            topAt = t;
        }
        if (b.tel("engine.speed") > 0.95 * red && t - lastShift > 0.6 && top < gears)
        {
            b.ctl().shiftUp += 1;
            lastShift = t;
        }
        const double since = top >= gears ? t - topAt : -1.0;
        const double s = std::fabs(b.tel("car.clutchSlip"));
        if (since >= 5.0 && since <= 8.0)
        {
            held += s;
            ++nHeld;
            kmh = b.tel("car.speed") * 3.6;
        }
        if (since > 8.0 && since < 26.0)
            b.ctl().throttle = 0.15f;
        else
            b.ctl().throttle = 1.0f;
        if (since >= 26.0 && floorAt < 0.0)
        {
            floorAt = t;
            seenFloor = b.field("car.m1.tqSeen");
        }
        if (floorAt > 0.0 && t - floorAt >= 2.0)
        {
            after += s;
            ++nAfter;
        }
        if (floorAt > 0.0 && t - floorAt >= 5.0)
            break;
    }
    const double seenAfter = b.field("car.m1.tqSeen");
    std::printf("clutch: %s flat out: top gear %d at %.1f s; the clutch's slip 5 to 8 s on %.3f rad/s at %.1f km/h\n", build, top, topAt,
                nHeld ? held / nHeld : -1.0, kmh);
    std::printf("clutch: %s eased off 18 s then floored: the torque seen %.0f N m at the floor (1.35 x it %.0f), %.0f 5 s on; the slip 2 to 5 s after the floor %.3f rad/s\n",
                build, seenFloor, 1.35 * seenFloor, seenAfter, nAfter ? after / nAfter : -1.0);
    REQUIRE(top == gears);
    REQUIRE(nHeld > 0);
    REQUIRE(nAfter > 0);
    CHECK(held / nHeld < 1.0);
    CHECK(1.35 * seenFloor < seenAfter);    // (the memory faded under what the floor makes: the floor's own means held it)
    CHECK(after / nAfter < 1.0);
}

// (By night, vehicle.clutch.nightly: some 24 s here, some 27 on the slowest runner class, at section 3's 30 s: K and
// the lead, 30 Dec; by day the cycle's angle is held by the next case.)
TEST_CASE("clutch: on the cycle's mean the turbo triple's clutch slips at each firing less than on the estimate alone", "[vehicle][clutch][nightly]")
{
    // flat out up the paddles to sixth, 3 s on, then 2 s read every 16 samples: the clutch's slip, its mean and each
    // engine cycle's most, on the default engine (0.807 and 2.255, 30 Dec). Over six other engines each (noise.rs =
    // 1 + 1000003 k before the first block, heat-seeds.md's kind 3, 30 Dec): with the law 0.804 to 0.856 rad/s and
    // 2.235 to 2.358; on the estimate alone (the base's capacity) 1.272 to 1.354 and 3.125 to 3.243. The bounds stand
    // midway (1.06 and 2.74), so that a capacity giving back half of what the mean gained is red. (The cure to nothing is
    // the hub's compliance: a card of its own.) The cycles counted: some 5,210 rpm over 2 s is 86 four-stroke cycles.
    Bench b("archetypes/three-cylinder-10-turbo");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.ctl().lever = 0;
    b.start(1.0);
    const double red = b.tel("engine.redline");
    const int gears = int(b.field("car.m1.box.n") + 0.5);
    const double dt = 512.0 / 48000.0;
    double t = 0.0, lastShift = 0.0, topAt = -1.0;
    int top = 0;
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 1.0f;
    std::vector<float> l(512), r(512);
    while (t < 120.0 && !(top >= gears && t - topAt >= 3.0))
    {
        b.player().process(l.data(), r.data(), 512);
        t += dt;
        const int g = int(b.tel("car.gear") + 0.5);
        if (g > top)
        {
            top = g;
            topAt = t;
        }
        if (b.tel("engine.speed") > 0.95 * red && t - lastShift > 0.6 && top < gears)
        {
            b.ctl().shiftUp += 1;
            lastShift = t;
        }
    }
    REQUIRE(top == gears);
    const double cyc = b.field("car.m1.cycRad");
    double ang = 0.0, sum = 0.0, most = 0.0, mostSum = 0.0;
    int cycles = 0;
    const int steps = int(2.0 * 48000.0 / 16.0);
    for (int i = 0; i < steps; ++i)
    {
        b.player().process(l.data(), r.data(), 16);
        ang += std::fabs(b.field("crank.omega")) * 16.0 / 48000.0;
        const double s = std::fabs(b.field("car.m1.slipC"));
        sum += s;
        most = std::fmax(most, s);
        if (ang >= (cycles + 1) * cyc)
        {
            mostSum += most;
            most = 0.0;
            ++cycles;
        }
    }
    const double mean = sum / steps, perCycle = cycles ? mostSum / cycles : -1.0;
    std::printf("clutch: three-cylinder-10-turbo in %d: slip mean %.3f rad/s, each cycle's most %.3f over %d cycles\n", top, mean,
                perCycle, cycles);
    CHECK(cycles >= 80);
    CHECK(cycles <= 92);
    CHECK(mean < 1.06);
    CHECK(perCycle < 2.74);
}

TEST_CASE("clutch: the engine gives the car its cycle's angle: a four-stroke's 720 degrees, a two-stroke's 360, a rotary's 1080", "[vehicle][clutch]")
{
    struct Row
    {
        const char* build;
        double deg;
    };
    // (each driving the vehicle model, car.model 1: the two-stroke a true one, engines/two-stroke-triple's cycle
    // "Two-stroke"; the two-stroke rotary is refused its two-stroke cycle and runs as a rotary, X-025)
    for (const Row& r : {Row{"archetypes/v6-35-na", 720.0}, Row{"engines/two-stroke-triple", 360.0}, Row{"archetypes/rotary-twin-13", 1080.0}})
    {
        DYNAMIC_SECTION(r.build)
        {
            Bench b(r.build, {{"car.model", 1.0}});
            b.ctl().mode = tee::EnginePlayer::kModeDrive;
            b.start(0.5);
            const double deg = b.field("car.m1.cycRad") * 57.29577951;
            std::printf("clutch: %s: the car's cycle %.1f degrees\n", r.build, deg);
            CHECK(std::fabs(deg - r.deg) < 0.01);
        }
    }
}

namespace
{
    // The twin-cam roadster (its estimate 141 N m, its cycle's mean some 174) on drag slicks, the ECU's traction control
    // on, a standing start on the paddles floored from 0.5 s, seed k (noise.rs = 1 + 1000003 k before the first block):
    // the most the launch helper lets its clutch pass (capA) while it launches
    void helperLaunch(int k)
    {
        Bench b("archetypes/twin-cam-roadster-18", {{"ecu.model", 1.0}, {"ecu.traction.on", 1.0}, {"car.tyre", 6.0}, {"env.temperature", 300.0}});
        if (k > 0)
            b.write("noise.rs", 1.0 + 1000003.0 * k);     // (k 0: the default engine, no seed)
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        const double est = b.field("car.m1.peakTq");
        b.ctl().shiftUp += 1;
        double t = 0.0, most = 0.0;
        int launching = 0;
        b.play(3.0, [&] {
            t += 512.0 / 48000.0;
            b.ctl().throttle = t > 0.5 ? 1.0f : 0.0f;
            if (b.field("car.m1.launching") > 0.5)
            {
                ++launching;
                most = std::fmax(most, b.field("car.m1.capA"));
            }
        });
        std::printf("clutch: the roadster's launch on drag slicks, seed %d: the helper's clutch at most %.1f N m, 1.35 x the estimate %.1f (%d blocks launching)\n",
                    k, most, 1.35 * est, launching);
        INFO("seed " << k);
        REQUIRE(launching > 50);
        CHECK(most > 1.027 * 1.35 * est);
    }
}

// The helper's law shows on few builds: on the rotary, the triples, the hot hatch and the two-stage cam the tyres' target
// binds the launch's clutch first, and the helper on the estimate changed no digit. It shows on the roadster on drag
// slicks: 199.3 to 200.2 N m over twelve other engines (six mine, six VER2's, 30 Dec) and 199.1 on the default engine,
// against 189.7 on all six with the helper
// on 1.35 times the estimate alone (the break, `most = clutchCap`). The bound stands midway, 1.027 times 1.35 times the
// estimate. What it tells apart is that: the helper off the estimate alone. It does not tell the base's helper from
// this one: on the base tree the helper sized on the larger of 1.35 times the estimate and the most of 16-sample means
// (a larger clutch still), and it passes the same 199.1 and 199.7 here, the tyres' target binding both. Its margin is
// some five times the twelve's whole spread, so no draw is a coin; by day the default engine and one other, the other
// four by night.
TEST_CASE("clutch: the launch helper sizes its clutch on the same law: on drag slicks the roadster's passes more than 1.35 times the estimate", "[vehicle][clutch]")
{
    for (int k = 0; k < 2; ++k)
        helperLaunch(k);
}

TEST_CASE("clutch: the launch helper on the roadster, its further seeds", "[vehicle][clutch][nightly]")
{
    for (int k = 2; k < 6; ++k)
        helperLaunch(k);
}

TEST_CASE("clutch: another engine loaded in place while driving: its clutch is its own within a second, not the last engine's", "[vehicle][clutch]")
{
    // rotary-twin-13 flat out in first for 3 s (the torque seen some 300 N m, its estimate 156), then the kei three loaded
    // in place, the car driving on (its own estimate 76 N m, its cycle's mean some 60 to 85): 1 s on, the capacity is the
    // kei's own (1.35 times the larger of its estimate and the torque it has shown), not the rotary's (363 N m it read,
    // VER2's find, 201 after 35 s): the torque seen is put back when the engine is remade (Engine::configure). (The kei
    // so loaded is not the fresh-open kei: its cylinders' biases are drawn again at that configure from wherever the
    // stream stands, heat-seeds.md. That is no matter to this claim, which is about the clutch's memory.)
    Bench b("archetypes/rotary-twin-13");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.ctl().lever = 0;
    b.start(1.0);
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 1.0f;
    b.play(3.0);
    const double seen0 = b.field("car.m1.tqSeen");
    tee::EngineBuild kei;
    std::string errors, warnings;
    REQUIRE(tee::loadBuild(b.player(), std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "kei-660-triple-turbo.json", kei,
                           errors, warnings));
    tee::applyBuild(b.player(), kei);
    b.play(1.0);
    const double est = b.field("car.m1.peakTq"), seen = b.field("car.m1.tqSeen");
    const double cap = 1.35 * std::fmax(est, seen);
    std::printf("clutch: the rotary (torque seen %.0f N m) then the kei loaded in place: 1 s on its estimate %.0f, the torque seen %.0f, the capacity %.0f\n",
                seen0, est, seen, cap);
    REQUIRE(seen0 > 250.0);
    REQUIRE(est < 90.0);
    CHECK(cap < 1.35 * 1.5 * est);
}

TEST_CASE("clutch: an engine made smaller in place takes the torque seen down with its estimate", "[vehicle][clutch]")
{
    // rotary-twin-13 flat out in first for 3 s (the torque seen well over its estimate), then its size dial halved in
    // place: the engine is remade at the fade once the dial rests, the torque seen put back and refilled by the smaller
    // engine's cycles: 3 s on it has come down with the estimate (it would fade 5 % in 3 s alone)
    Bench b("archetypes/rotary-twin-13");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.ctl().lever = 0;
    b.start(1.0);
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 1.0f;
    b.play(3.0);
    const double est0 = b.field("car.m1.peakTq"), seen0 = b.field("car.m1.tqSeen");
    b.write("set.size", 0.5 * b.field("set.size"));     // (the size dial, litres: the engine remade at the fade once it rests)
    b.play(3.0);
    const double est1 = b.field("car.m1.peakTq"), seen1 = b.field("car.m1.tqSeen");
    std::printf("clutch: the rotary halved in place: the estimate %.0f to %.0f N m, the torque seen %.0f to %.0f\n", est0, est1, seen0, seen1);
    REQUIRE(est1 < 0.6 * est0);
    CHECK(seen1 / seen0 < 0.7);
    CHECK(seen1 >= 1.0 * est1);
}

TEST_CASE("clutch: a build's stated capacity is the capacity, whatever its engine is seen to make", "[vehicle][clutch]")
{
    // the NA rotary ships with car.clutchTorque 350 N m (its estimate 100, its cycle's mean some 240 flat out). Flat out in
    // first for 3 s, the clutch locked: its capacity is the 350 stated, not 1.35 times what the engine has shown (some
    // 320): a hand-set clutch is left as it is (VER-E's break, the field ignored: no case failed on it)
    Bench b("archetypes/rotary-twin-na-side-port");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.ctl().lever = 0;
    b.start(1.0);
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 1.0f;
    b.play(3.0);
    const double stated = b.field("spec.car.clutchTorque"), seen = b.field("car.m1.tqSeen"), est = b.field("car.m1.peakTq");
    const double cap = b.field("car.m1.capA");
    std::printf("clutch: the NA rotary's stated clutch %.0f N m; the torque seen %.0f, the estimate %.0f; its capacity in first %.1f (slip %.2f rad/s)\n",
                stated, seen, est, cap, b.tel("car.clutchSlip"));
    REQUIRE(stated == 350.0);
    REQUIRE(int(b.tel("car.gear") + 0.5) == 1);
    REQUIRE(std::fabs(b.tel("car.clutchSlip")) < 1.0);     // (locked: the engagement and the robot both whole)
    CHECK(std::fabs(cap - stated) < 1.0);
}
