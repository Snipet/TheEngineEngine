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
//   another engine loaded in place, and the engine made smaller in place: the torque seen is the engine's own;
//   the closing (at the foot): through a closing the clutch is on the estimate's capacity, so a floored upshift is the
//   base's; a closing not synchronised by 0.8 s is brought up (the rotary's); at the lock the capacity is ramped; a
//   pull-away after a stop, and each closing of a quick chain of shifts, begins on the estimate.
// Card D, the vehicle's owner.
#include "sim/core/Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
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
// by day the estimate alone is red on the helper's case and on the six's top gear in the closing's case.)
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
// four by night. The helper sizes on the full capacity (fullCap()), not the closing's: so this case tells the helper
// from the estimate alone by itself, the guard taken out or not (on the refile it passed only because the guard came
// in, VER-E's read).
TEST_CASE("clutch: the launch helper sizes its clutch on the same law: on drag slicks the roadster's passes more than 1.35 times the estimate", "[vehicle][clutch][nightly]")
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

// The closing (vehicle.fm, dryCap(); card D, the lead's ruling, 31 Dec 06:28). The capacity over the estimate is to hold
// the engine once the clutch is shut: through a closing the clutch is on the estimate's capacity, as it was before the
// torque seen, so a floored upshift closes at the old pace (with the torque seen through it, v2, the flat-plane V8's 2-3
// closed in 0.184 s for 0.372, at 684 N m for 464). Held here against a twin: the same build, the same script, played
// to the same sample until an upshift is pressed; there the twin's own stated capacity is written (the vehicle's
// spec.clutchTorque, set to its clutchCap, the estimate's, which dryCap() then returns: the law without the torque seen,
// to the bit), and the two must be the same, sample for sample, until the closing is shut (the shift over, the clutch whole,
// the slip under 3 rad/s), or for 0.8 s where it is not shut by then (the guard, below). Red on the torque seen through a
// closing (v2: the twin closes slower).
namespace
{
    constexpr double kStep = 16.0 / 48000.0;

    struct Shut
    {
        long press = -1;    // the step of the upshift's press
        long shut = -1;     // the step its closing was shut
        double rise = 0.0;  // the clutch's steepest rise, N m per ms, from the press to 0.3 s after the shut
        double most = 0.0;  // the clutch's most, N m, over the same
    };

    struct Pull
    {
        std::vector<double> w;      // the crank's speed, each step
        std::vector<Shut> ups;      // the upshifts: 1-2, 2-3, 3-4
    };

    // Started, into first and floored, up at 95 % of the redline (0.6 s apart at least, and the last one shut, or 3 s)
    // to fourth, 3.5 s on. With
    // `flip` >= 0 the twin: once that upshift's closing has begun (0: the 1-2; the step after its press at which the
    // shift is under way, the robot or the pedal's engagement under whole: the law's own opening) its stated capacity
    // is written, and it stops
    // `until` steps in (0: played out)
    Pull floored(const std::string& build, int flip = -1, long until = 0)
    {
        Bench b(build);
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        const double red = b.tel("engine.redline");
        b.ctl().shiftUp += 1;
        b.ctl().throttle = 1.0f;
        std::vector<float> l(16), r(16);
        Pull p;
        double tcPrev = 0.0, lastUp = -1.0, after = -1.0;
        bool pending = false;
        long n = 0;
        while (n < long(40.0 / kStep))
        {
            b.player().process(l.data(), r.data(), 16);
            const double t = double(n) * kStep;
            p.w.push_back(b.field("crank.omega"));
            const bool opening = b.field("car.m1.box.shifting") > 0.5 || b.field("car.m1.box.robot") < 0.999 || b.field("car.m1.engage") < 0.999;
            if (pending && opening)
            {
                b.write("car.m1.spec.clutchTorque", b.field("car.m1.clutchCap"));    // (the closing begun: from the next step the twin is on the estimate)
                pending = false;
            }
            const double tc = std::fabs(b.field("car.m1.tClutch"));
            if (!p.ups.empty())
            {
                Shut& u = p.ups.back();
                if (u.shut < 0 && n > u.press + 1 && !opening && std::fabs(b.field("car.m1.slipC")) < 3.0)
                    u.shut = n;
                if (u.shut < 0 || double(n - u.shut) * kStep < 0.3)
                {
                    u.rise = std::fmax(u.rise, (tc - tcPrev) / (kStep * 1000.0));
                    u.most = std::fmax(u.most, tc);
                }
            }
            if (flip >= 0 && !pending && int(p.ups.size()) > flip)
                REQUIRE(b.field("car.m1.spec.clutchTorque") == b.field("car.m1.clutchCap"));    // (the twin's stated capacity stays, and is the estimate's)
            tcPrev = tc;
            ++n;
            if (until > 0 && n >= until)
                break;
            const bool ready = p.ups.empty() || p.ups.back().shut >= 0 || t - lastUp > 3.0;     // (the last one shut)
            if (p.ups.size() < 3 && ready && b.tel("engine.speed") > 0.95 * red && t - lastUp > 0.6)
            {
                pending = int(p.ups.size()) == flip;
                b.ctl().shiftUp += 1;
                lastUp = t;
                p.ups.push_back({});
                p.ups.back().press = n;
            }
            if (p.ups.size() == 3)
            {
                if (after < 0.0)
                    after = t;
                if (t - after > 3.5)
                    break;
            }
        }
        return p;
    }

    // Floored in top gear from 1,500 rpm (up through the gears at 0.45 pedal past 2,600 rpm, then held near 1,500 for
    // 5 s): the most slip, rad/s, until 92 % of the redline or 30 s. `twin`: the stated capacity written at the floor
    double topSlip(const std::string& build, bool twin)
    {
        Bench b(build);
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        const double red = b.tel("engine.redline") * 30.0 / 3.14159265;
        const int gears = int(b.field("car.m1.box.n") + 0.5);
        const double dt = 512.0 / 48000.0;
        double t = 0.0, lastShift = 0.0, settle = -1.0, floorAt = -1.0, most = 0.0;
        b.ctl().shiftUp += 1;
        std::vector<float> l(512), r(512);
        while (t < 120.0)
        {
            b.player().process(l.data(), r.data(), 512);
            t += dt;
            const double rpm = b.tel("engine.speed") * 30.0 / 3.14159265;
            if (floorAt < 0.0)
            {
                if (int(b.tel("car.gear") + 0.5) < gears)
                {
                    b.ctl().throttle = 0.45f;
                    if (rpm > 2600.0 && t - lastShift > 1.0)
                    {
                        b.ctl().shiftUp += 1;
                        lastShift = t;
                    }
                    continue;
                }
                if (settle < 0.0)
                    settle = t;
                b.ctl().throttle = float(std::fmin(std::fmax(0.25 + (1500.0 - rpm) / 400.0, 0.0), 1.0));
                b.ctl().brake = rpm > 1650.0 ? 0.3f : 0.0f;
                if ((t - settle > 5.0 && std::fabs(rpm - 1500.0) < 150.0) || t - settle > 30.0)
                {
                    floorAt = t;
                    b.ctl().brake = 0.0f;
                    if (twin)
                        b.write("car.m1.spec.clutchTorque", b.field("car.m1.clutchCap"));
                }
                continue;
            }
            b.ctl().throttle = 1.0f;
            most = std::fmax(most, std::fabs(b.tel("car.clutchSlip")));
            if (rpm > 0.92 * red || t - floorAt > 30.0)
                break;
        }
        REQUIRE(floorAt > 0.0);
        return most;
    }

    void closingAsBefore(const std::string& build)
    {
        const Pull law = floored(build);
        REQUIRE(law.ups.size() == 3);
        const char* names[3] = {"1-2", "2-3", "3-4"};
        for (int k = 0; k < 3; ++k)
        {
            const Shut& u = law.ups[std::size_t(k)];
            INFO(build << ", the " << names[k]);
            REQUIRE(u.shut > u.press);
            const Pull twin = floored(build, k, u.shut + 1);
            REQUIRE(long(twin.w.size()) == u.shut + 1);
            const long end = std::min(u.shut, u.press + long(0.79 / kStep));     // (shut, or the guard's 0.8 s)
            long apart = -1;
            for (long i = 0; i <= end && apart < 0; ++i)
                if (twin.w[std::size_t(i)] != law.w[std::size_t(i)])
                    apart = i;
            std::printf("clutch: %s, the floored %s: closing %.3f s; the clutch's most %.0f N m, its steepest rise %.1f N m per ms; the twin on the estimate %s\n",
                        build.c_str(), names[k], double(u.shut - u.press) * kStep, u.most, u.rise,
                        apart < 0 ? (end < u.shut ? "the same to the sample for the guard's 0.8 s (0.79)" : "the same to the sample until shut") : ("apart from " + std::to_string(double(apart - u.press) * kStep) + " s after the press").c_str());
            CHECK(apart < 0);
            CHECK(u.rise < 250.0);     // (the capacity brought up at the lock over 0.25 s: stepped, 669 N m per ms)
        }
        const double slip = topSlip(build, false), slipTwin = topSlip(build, true);
        std::printf("clutch: %s floored in top from 1,500 rpm: the most slip %.1f rad/s; on the estimate %.1f\n", build.c_str(), slip, slipTwin);
        CHECK(slip < 5.0);
        CHECK(slipTwin > 5.0);     // (the case tells: on the estimate this build slips in top)
    }
}

TEST_CASE("clutch: a closing is on the estimate's capacity: the six's floored 1-2, 2-3 and 3-4 are as before until shut, and it holds in top", "[vehicle][clutch][nightly]")
{
    closingAsBefore("archetypes/straight-six-twin-turbo-30");
}

TEST_CASE("clutch: a closing is on the estimate's capacity: the flat-plane V8 and the V12, by night", "[vehicle][clutch][nightly]")
{
    closingAsBefore("archetypes/flat-plane-v8-45");
    closingAsBefore("archetypes/v12-65");
}

// The guard: a closing not synchronised by 0.8 s is brought up to the full capacity over 0.5 s, or an engine past its
// estimate never locks (the rotary's clutch slipped for good on the estimate: 307 N m against its 210). On the rotary
// every floored upshift is shut within 2.0 s, and one at least passes 0.8 s (red with the guard out: never shut).
TEST_CASE("clutch: a closing not synchronised by 0.8 s is brought up: the rotary's floored upshifts are shut", "[vehicle][clutch][nightly]")
{
    const Pull p = floored("archetypes/rotary-twin-13");
    REQUIRE(p.ups.size() == 3);
    double longest = 0.0;
    for (const Shut& u : p.ups)
    {
        const double secs = u.shut > u.press ? double(u.shut - u.press) * kStep : -1.0;
        std::printf("clutch: the rotary's floored upshift: shut after %.3f s; the clutch's most %.0f N m, its steepest rise %.1f N m per ms\n", secs, u.most, u.rise);
        CHECK(secs > 0.0);
        CHECK(secs < 2.0);
        longest = std::fmax(longest, secs);
    }
    CHECK(longest > 0.8);
}

// A pull-away after a stop is a closing like any other: on the estimate's capacity, however long the car stood in first
// with the clutch open, or in neutral (the closing's seconds count only while the clutch is fully applied and slipping,
// and in neutral nothing is closing). The six floored in first for 2 s (the torque seen over the estimate), braked to a
// stop, 1.5 s standing in first (or put in neutral and back), then floored: until the clutch is fully applied its
// capacity is the estimate's, 1.35 times the estimate, to 0.5 N m (red on counting the stand: the trial's 566 for 553)
namespace
{
    void pullAway(bool viaNeutral)
    {
        Bench b("archetypes/straight-six-twin-turbo-30");
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        b.ctl().shiftUp += 1;
        std::vector<float> l(16), r(16);
        double stopAt = -1.0, goAt = -1.0, most = 0.0, seen = 0.0;
        long reads = 0;
        bool down = false, up = false;
        for (long n = 0; n < long(20.0 / kStep); ++n)
        {
            const double t = double(n) * kStep;
            if (t < 2.0)
                b.ctl().throttle = 1.0f;
            else if (stopAt < 0.0)
            {
                b.ctl().throttle = 0.0f;
                b.ctl().brake = 1.0f;
                if (t > 2.5 && b.tel("car.speed") < 0.1)
                    stopAt = t;
            }
            else if (t < stopAt + 1.5)
            {
                b.ctl().brake = 0.0f;
                if (viaNeutral && !down) { b.ctl().shiftDown += 1; down = true; }
                if (viaNeutral && !up && t > stopAt + 1.0) { b.ctl().shiftUp += 1; up = true; }
            }
            else
            {
                if (goAt < 0.0)
                    goAt = t;
                b.ctl().throttle = 1.0f;
            }
            b.player().process(l.data(), r.data(), 16);
            if (viaNeutral && down && !up)
                seen = std::fmax(seen, double(b.field("car.m1.box.gear") == 0.0));
            const double robot = b.field("car.m1.box.robot");
            if (goAt > 0.0)
            {
                if (robot >= 0.999)
                    break;
                if (robot > 0.05)
                {
                    most = std::fmax(most, std::fabs(b.field("car.m1.capA") / robot - b.field("car.m1.clutchCap")));
                    ++reads;
                }
            }
        }
        const double over = b.field("car.m1.tqSeen") / b.field("car.m1.peakTq");
        std::printf("clutch: the six's pull-away after a stop%s: %ld reads before the clutch is applied, its capacity off the estimate's by %.2f N m at the most (the torque seen %.2f times the estimate)\n",
                    viaNeutral ? ", by neutral" : ", standing in first", reads, most, over);
        if (viaNeutral)
            REQUIRE(seen == 1.0);
        REQUIRE(over > 1.0);     // (so the full capacity is over the estimate's: the case tells)
        REQUIRE(reads > 100);
        CHECK(most < 0.5);
    }
}

TEST_CASE("clutch: a pull-away after a stop is on the estimate's capacity, standing in first or by neutral", "[vehicle][clutch][nightly]")
{
    pullAway(false);
    pullAway(true);
}

// A shift begins its closing afresh: the guard's seconds are not carried into the next gear when it is asked before the
// last closing is shut (VER-E's medium on 4f703d30: the rotary pressed every 0.8 to 1.4 s began a closing at up to 1.93
// times the estimate, v2's closing again; the two-stage at 1.38). Floored from first, up at 0.8, 1.0, 1.2 and 1.4 s
// apart (the last one held): over the first 0.3 s of each upshift, while the clutch passes anything, its capacity is
// the estimate's, to 0.5 N m. A chain of quick shifts on an engine past its estimate slips through it, as before v2; the
// last gear, held, locks once the guard has brought it up
namespace
{
    void quickChain(const std::string& build, int ups)
    {
        Bench b(build);
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        b.ctl().shiftUp += 1;
        b.ctl().throttle = 1.0f;
        std::vector<float> l(16), r(16);
        const double gaps[4] = {0.8, 1.0, 1.2, 1.4};
        double next = 1.5, press = -1.0, most = 0.0, shut = -1.0;
        int done = 0;
        long reads = 0;
        for (long n = 0; n < long(20.0 / kStep); ++n)
        {
            const double t = double(n) * kStep;
            b.player().process(l.data(), r.data(), 16);
            const double robot = b.field("car.m1.box.robot") * b.field("car.m1.engage");
            if (press >= 0.0 && t - press < 0.3 && robot > 0.05)
            {
                most = std::fmax(most, std::fabs(b.field("car.m1.capA") / robot - b.field("car.m1.clutchCap")));
                ++reads;
            }
            if (done == ups && shut < 0.0 && t - press > 0.3 && robot >= 0.999 && std::fabs(b.field("car.m1.slipC")) < 3.0)
                shut = t - press;
            if (done < ups && t >= next)
            {
                b.ctl().shiftUp += 1;
                press = t;
                next = t + gaps[done % 4];
                ++done;
            }
            if (done == ups && (shut >= 0.0 || t - press > 6.0))
                break;
        }
        std::printf("clutch: %s up every 0.8 to 1.4 s, %d upshifts: the closings' capacity off the estimate's by %.2f N m at the most over %ld reads; the last gear, held, shut after %.2f s\n",
                    build.c_str(), ups, most, reads, shut);
        REQUIRE(int(b.tel("car.gear") + 0.5) == ups + 1);
        REQUIRE(reads > 100);
        CHECK(most < 0.5);
        CHECK(shut > 0.0);
        CHECK(shut < 3.0);
    }
}

TEST_CASE("clutch: a shift begins its closing afresh: the rotary and the two-stage up every 0.8 to 1.4 s, each closing on the estimate", "[vehicle][clutch][nightly]")
{
    quickChain("archetypes/rotary-twin-13", 4);
    quickChain("archetypes/two-stage-cam-20", 4);
}

// The launch helper sizes on the full capacity, not the closing's (VER-E's medium on the refile, 32d32ae3: a launch is
// one long closing, and with each shift starting the guard again the helper's clutch on the estimate never shut: the
// rotary on drag slicks, traction control on, hung at its limiter from second to fifth, 0 to 100 km/h in 13.99 s for
// 7.58 before v2). The rotary on drag slicks, the ECU's traction control on, floored on the paddles from 0.5 s, up at
// 95 % of the redline: 0 to 100 km/h under a tenth over the time before v2 (7.44 s by this case's own procedure on the
// sim without v2, c28f1300; 6.85 on v2 and on this law, the helper on the same capacity; 14.13 on the refile: red). The
// quicker side is not held: the helper is v2's, as it was landed.
namespace
{
    double slicksLaunch100(const std::string& build)
    {
        Bench b(build, {{"ecu.model", 1.0}, {"ecu.traction.on", 1.0}, {"car.tyre", 6.0}, {"env.temperature", 300.0}});
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        const double red = b.tel("engine.redline");
        b.ctl().shiftUp += 1;
        double t = 0.0, lastUp = 0.0, t100 = -1.0;
        b.play(12.0, [&] {
            t += 512.0 / 48000.0;
            b.ctl().throttle = t > 0.5 ? 1.0f : 0.0f;
            if (t > 0.5 && b.tel("engine.speed") > 0.95 * red && t - lastUp > 0.6)
            {
                b.ctl().shiftUp += 1;
                lastUp = t;
            }
            if (t100 < 0.0 && b.tel("car.speed") * 3.6 >= 100.0)
                t100 = t - 0.5;
        });
        return t100;
    }
}

TEST_CASE("clutch: the launch helper on the full capacity: the rotary on drag slicks, traction control on, to 100 km/h as before v2", "[vehicle][clutch][nightly]")
{
    const double t = slicksLaunch100("archetypes/rotary-twin-13");
    std::printf("clutch: the rotary on drag slicks with the helper: 0 to 100 km/h in %.2f s (7.44 before v2)\n", t);
    REQUIRE(t > 0.0);     // (100 km/h within 11.5 s)
    CHECK(t < 1.1 * 7.44);
}

// The closing's own times and its edges (VER-E's LOWs on d-clutch-closing: no case failed when the pedal was not an
// opening, when the capacity fell at the lock, when the guard's or the ramp's times were changed, or when a lever's
// gear change did not put the guard's seconds to nought). Each reads the clutch's capacity as the law has it, capA over
// the engagement and the robot ("eff"), against the estimate's (clutchCap) and the full (1.35 times the larger of the
// estimate and the torque seen): its fraction of the way up, 0 on the estimate, 1 on the full.
namespace
{
    struct Step
    {
        double t, eff, est, full, slip;
        bool applied, carrying;
        int gear;
    };

    // Plays a script (called before each 16-sample step with the time) and records every step
    template <typename F>
    std::vector<Step> traced(Bench& b, double seconds, F script)
    {
        std::vector<float> l(16), r(16);
        std::vector<Step> out;
        for (long n = 0; n < long(seconds / kStep); ++n)
        {
            const double t = double(n) * kStep;
            script(t);
            b.player().process(l.data(), r.data(), 16);
            const double c = b.field("car.m1.box.robot") * b.field("car.m1.engage");
            Step s;
            s.t = t;
            s.carrying = c > 0.05;
            s.eff = s.carrying ? b.field("car.m1.capA") / c : 0.0;
            s.est = b.field("car.m1.clutchCap");
            s.full = 1.35 * std::fmax(b.field("car.m1.peakTq"), b.field("car.m1.tqSeen"));
            s.slip = b.field("car.m1.slipC");
            s.applied = b.field("car.m1.box.shifting") < 0.5 && c >= 0.999;
            s.gear = int(b.field("car.m1.box.gear") + 0.5);
            out.push_back(s);
        }
        return out;
    }

    double fraction(const Step& s) { return s.full - s.est > 1.0 ? (s.eff - s.est) / (s.full - s.est) : 0.0; }
}

// The pedal is an opening, and a lever's gear change puts the guard's seconds to nought. The rotary as a manual worked
// by the pedal and the lever: away in first, floored; near the redline a quick 1-2 by the pedal (down 0.1 s, the lever
// to 2, up over 0.1 s), so that second's closing is applied and slipping under an engine past its estimate, as a
// paddle shift's is; 0.75 s after second is applied, still slipping (the guard some 0.3 of the way up), the pedal goes
// down, the lever into third, and the pedal comes up over 0.3 s. While it is coming up in third (the clutch carrying,
// not yet applied) its capacity is the estimate's, to 0.5 N m. Red with the pedal not an opening, or without the
// lever's half of the condition (the guard's seconds carried into third)
TEST_CASE("clutch: by the pedal and the lever, a closing is on the estimate, and a gear change starts the guard afresh", "[vehicle][clutch]")
{
    Bench b("archetypes/rotary-twin-13");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.ctl().lever = 0;
    b.start(1.0);
    const double red = b.tel("engine.redline");
    double up2 = -1.0, applied2 = -1.0, up3 = -1.0, guardFrac = 0.0, slipAt3 = 0.0, most = 0.0, seen = 0.0;
    long reads = 0;
    std::vector<float> l(16), r(16);
    for (long n = 0; n < long(12.0 / kStep); ++n)
    {
        const double t = double(n) * kStep;
        b.ctl().throttle = t > 0.5 ? 1.0f : 0.0f;
        if (up2 < 0.0)
        {
            b.ctl().lever = 1;
            b.ctl().clutch = t < 0.3 ? 1.0f : float(std::fmax(1.0 - (t - 0.3) / 0.6, 0.0));
            if (t > 1.0 && b.tel("engine.speed") > 0.9 * red)
                up2 = t;
        }
        else if (up3 < 0.0)
        {
            const double u = t - up2;
            b.ctl().clutch = u < 0.1 ? 1.0f : float(std::fmax(1.0 - (u - 0.1) / 0.1, 0.0));
            b.ctl().lever = u > 0.05 ? 2 : 1;
            if (applied2 > 0.0 && t > applied2 + 0.75)
            {
                up3 = t;
                slipAt3 = std::fabs(b.field("car.m1.slipC"));
            }
        }
        else
        {
            const double u = t - up3;
            b.ctl().clutch = u < 0.2 ? 1.0f : float(std::fmax(1.0 - (u - 0.2) / 0.3, 0.0));
            b.ctl().lever = u > 0.1 ? 3 : 2;
        }
        b.player().process(l.data(), r.data(), 16);
        const double c = b.field("car.m1.box.robot") * b.field("car.m1.engage");
        const bool applied = b.field("car.m1.box.shifting") < 0.5 && c >= 0.999;
        const int g = int(b.field("car.m1.box.gear") + 0.5);
        const double est = b.field("car.m1.clutchCap"), full = 1.35 * std::fmax(b.field("car.m1.peakTq"), b.field("car.m1.tqSeen"));
        if (up2 > 0.0 && up3 < 0.0 && applied2 < 0.0 && applied && g == 2)
            applied2 = t;
        if (applied2 > 0.0 && up3 < 0.0 && applied && c > 0.05)
            guardFrac = std::fmax(guardFrac, (b.field("car.m1.capA") / c - est) / std::fmax(full - est, 1.0));
        if (up3 > 0.0 && t - up3 > 0.2 && !applied && c > 0.05 && g == 3)
        {
            most = std::fmax(most, std::fabs(b.field("car.m1.capA") / c - est));
            seen = std::fmax(seen, full - est);
            ++reads;
        }
        if (up3 > 0.0 && t - up3 > 0.6)
            break;
    }
    std::printf("clutch: the rotary by the pedal and the lever: second applied %.3f s after its pedal went down, the guard %.2f of the way up and second still slipping %.1f rad/s when the pedal went down again; third's closing, %ld reads: off the estimate by %.2f N m at the most (the full %.0f N m over it)\n",
                applied2 - up2, guardFrac, slipAt3, reads, most, seen);
    REQUIRE(applied2 > 0.0);
    REQUIRE(guardFrac > 0.15);     // (the guard's seconds were there to be carried:
    REQUIRE(slipAt3 > 3.0);        // second's closing not yet shut)
    REQUIRE(seen > 20.0);
    REQUIRE(reads > 50);
    CHECK(most < 0.5);
}

// The guard's times and the lock's: the rotary's floored 1-2 on the paddles (applied and slipping on the estimate): its
// capacity on the estimate until 0.6 s after the clutch is applied (under 0.02 of the way up at 0.55 s), half way at
// 0.85 s (0.35 to 0.65), and never falling at the lock (no step down over 2 N m while applied). Then the six's floored
// 1-2, shut within the guard: 0.125 s after the shut the ramp is half way (0.35 to 0.65), and it is up by 0.30 s (over
// 0.98). Red on the guard at 0.8 s, on the guard's rise over 0.25 s, on the ramp over 0.1 s, and on the first filing's
// fall at the lock (the ramp started again from the estimate)
TEST_CASE("clutch: the guard's and the lock's times: up from 0.6 s applied over 0.5 s, then over 0.25 s from the shut, never falling", "[vehicle][clutch][nightly]")
{
    {
        Bench b("archetypes/rotary-twin-13");
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        const double red = b.tel("engine.redline");
        double press = -1.0;
        b.ctl().shiftUp += 1;
        b.ctl().throttle = 1.0f;
        const std::vector<Step> s = traced(b, 12.0, [&](double t) {
            if (press < 0.0 && t > 1.0 && b.tel("engine.speed") > 0.95 * red)
            {
                b.ctl().shiftUp += 1;
                press = t;
            }
        });
        REQUIRE(press > 0.0);
        double appliedAt = -1.0, at55 = -1.0, at85 = -1.0, fall = 0.0, shut = -1.0;
        for (std::size_t i = 1; i < s.size(); ++i)
        {
            if (s[i].t < press + 0.02)
                continue;
            if (appliedAt < 0.0 && s[i].applied)
                appliedAt = s[i].t;
            if (appliedAt < 0.0)
                continue;
            if (shut < 0.0 && s[i].applied && std::fabs(s[i].slip) < 3.0)
                shut = s[i].t;
            const double u = s[i].t - appliedAt;
            if (at55 < 0.0 && u >= 0.55)
                at55 = fraction(s[i]);
            if (at85 < 0.0 && u >= 0.85)
                at85 = fraction(s[i]);
            if (s[i].applied && s[i - 1].applied && (shut < 0.0 || s[i].t < shut + 0.4))
                fall = std::fmax(fall, s[i - 1].eff - s[i].eff);
            if (shut > 0.0 && s[i].t > shut + 0.4)
                break;
        }
        std::printf("clutch: the rotary's floored 1-2: applied %.3f s after the press, shut %.3f s after; of the way up 0.55 s applied %.3f, 0.85 s %.3f; its largest step down while applied %.2f N m\n",
                    appliedAt - press, shut - press, at55, at85, fall);
        REQUIRE(appliedAt > 0.0);
        REQUIRE(shut > appliedAt + 0.9);    // (a guarded closing: the case reads the guard)
        CHECK(at55 < 0.02);
        CHECK(at85 > 0.35);
        CHECK(at85 < 0.65);
        CHECK(fall < 2.0);
    }
    {
        Bench b("archetypes/straight-six-twin-turbo-30");
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().lever = 0;
        b.start(1.0);
        const double red = b.tel("engine.redline");
        double press = -1.0;
        b.ctl().shiftUp += 1;
        b.ctl().throttle = 1.0f;
        const std::vector<Step> s = traced(b, 6.0, [&](double t) {
            if (press < 0.0 && t > 1.0 && b.tel("engine.speed") > 0.95 * red)
            {
                b.ctl().shiftUp += 1;
                press = t;
            }
        });
        REQUIRE(press > 0.0);
        double shut = -1.0, at125 = -1.0, at30 = -1.0, gap = 0.0;
        for (const Step& x : s)
        {
            if (x.t < press + 0.02)
                continue;
            if (shut < 0.0 && x.applied && std::fabs(x.slip) < 3.0)
                shut = x.t;
            if (shut < 0.0)
                continue;
            gap = std::fmax(gap, x.full - x.est);
            if (at125 < 0.0 && x.t - shut >= 0.125)
                at125 = fraction(x);
            if (at30 < 0.0 && x.t - shut >= 0.30)
                at30 = fraction(x);
        }
        std::printf("clutch: the six's floored 1-2: shut %.3f s after the press; of the way up 0.125 s after the shut %.3f, 0.30 s %.3f (the full %.0f N m over the estimate)\n",
                    shut - press, at125, at30, gap);
        REQUIRE(shut > 0.0);
        REQUIRE(shut - press < 0.6);        // (shut within the guard: the case reads the ramp alone)
        REQUIRE(gap > 20.0);
        CHECK(at125 > 0.35);
        CHECK(at125 < 0.65);
        CHECK(at30 > 0.98);
    }
}

// ---- The closing's laws by day, each in a few seconds of driving (the long cases above are the night's: the day's entry
// is under 90 s on every platform, docs/plan/01-rules.md section 3; K's read of 31 Dec: 150 s on Linux with all of them)

// The six's floored 1-2, shut within the guard: until shut the clutch is on the estimate's capacity, to 0.5 N m (red on
// the torque seen through a closing); then brought up to the full over 0.25 s (half way at 0.125 s, up by 0.30)
TEST_CASE("clutch: by day, the six's floored 1-2 is on the estimate until shut, then brought up over 0.25 s", "[vehicle][clutch]")
{
    Bench b("archetypes/straight-six-twin-turbo-30");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.0);
    const double red = b.tel("engine.redline");
    double press = -1.0, off = 0.0;
    bool open = true;
    long reads = 0;
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 1.0f;
    const std::vector<Step> s = traced(b, 2.5, [&](double t) {
        // (the box's two clutches together, over how far they are applied: through the shift one hands over to the other)
        const double c = b.field("car.m1.box.robot") * b.field("car.m1.engage");
        const bool applied = b.field("car.m1.box.shifting") < 0.5 && c >= 0.999;
        if (press > 0.0 && t > press + 0.02 && open)
        {
            open = !(applied && std::fabs(b.field("car.m1.slipC")) < 3.0);
            if (open && c > 0.05)
            {
                off = std::fmax(off, std::fabs((b.field("car.m1.capA") + b.field("car.m1.capB")) / c - b.field("car.m1.clutchCap")));
                ++reads;
            }
        }
        if (press < 0.0 && t > 1.0 && b.tel("engine.speed") > 0.95 * red)
        {
            b.ctl().shiftUp += 1;
            press = t;
        }
    });
    REQUIRE(press > 0.0);
    double shut = -1.0, at125 = -1.0, at30 = -1.0, gap = 0.0;
    for (const Step& x : s)
    {
        if (x.t < press + 0.02)
            continue;
        gap = std::fmax(gap, x.full - x.est);
        if (shut < 0.0 && x.applied && std::fabs(x.slip) < 3.0)
            shut = x.t;
        if (shut > 0.0 && at125 < 0.0 && x.t - shut >= 0.125)
            at125 = fraction(x);
        if (shut > 0.0 && at30 < 0.0 && x.t - shut >= 0.30)
            at30 = fraction(x);
    }
    std::printf("clutch: by day, the six's 1-2: off the estimate by %.2f N m at the most over %ld reads to the shut at %.3f s (pressed at %.2f; the full %.0f over it); of the way up 0.125 s later %.3f, 0.30 s %.3f\n",
                off, reads, shut - press, press, gap, at125, at30);
    REQUIRE(shut > 0.0);
    REQUIRE(reads > 100);
    REQUIRE(gap > 20.0);
    CHECK(off < 0.5);
    CHECK(at125 > 0.35);
    CHECK(at125 < 0.65);
    CHECK(at30 > 0.98);
}

// The rotary, past its estimate: its floored 1-2 slips on the estimate until 0.6 s applied, then the guard brings it up
// (half way at 0.85 s); 2-3 pressed 0.95 s applied, second not yet shut, begins on the estimate again (red on the guard's
// seconds carried over); held in third it is shut, and the capacity does not fall at the lock
TEST_CASE("clutch: by day, the rotary's guard comes in at 0.6 s, a gear change starts it afresh, and the lock does not drop it", "[vehicle][clutch]")
{
    Bench b("archetypes/rotary-twin-13");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.0);
    const double red = b.tel("engine.redline");
    double press = -1.0, applied = -1.0, again = -1.0, slipThen = 0.0;
    b.ctl().shiftUp += 1;
    b.ctl().throttle = 1.0f;
    const std::vector<Step> s = traced(b, 6.9, [&](double t) {
        if (press < 0.0 && t > 1.0 && b.tel("engine.speed") > 0.95 * red)
        {
            b.ctl().shiftUp += 1;
            press = t;
        }
        if (press > 0.0 && applied < 0.0 && t > press + 0.02 && b.field("car.m1.box.shifting") < 0.5 && b.field("car.m1.box.robot") * b.field("car.m1.engage") >= 0.999)
            applied = t;
        if (applied > 0.0 && again < 0.0 && t > applied + 0.95)
        {
            b.ctl().shiftUp += 1;
            again = t;
            slipThen = std::fabs(b.field("car.m1.slipC"));
        }
    });
    REQUIRE(again > 0.0);
    REQUIRE(slipThen > 3.0);        // (second not yet shut: the guard's seconds were there to be carried)
    double at55 = -1.0, at85 = -1.0, off = 0.0, shut = -1.0, fall = 0.0;
    long reads = 0;
    for (std::size_t i = 1; i < s.size(); ++i)
    {
        const Step& x = s[i];
        if (at55 < 0.0 && x.t >= applied + 0.55)
            at55 = fraction(x);
        if (at85 < 0.0 && x.t >= applied + 0.85)
            at85 = fraction(x);
        if (x.t < again + 0.06)
            continue;
        if (x.t < again + 0.3 && x.carrying)
        {
            off = std::fmax(off, std::fabs(x.eff - x.est));
            ++reads;
        }
        if (shut < 0.0 && x.t > again + 0.3 && x.applied && std::fabs(x.slip) < 3.0)
            shut = x.t;
        if (x.applied && s[i - 1].applied && (shut < 0.0 || x.t < shut + 0.1))
            fall = std::fmax(fall, s[i - 1].eff - x.eff);
    }
    std::printf("clutch: by day, the rotary: of the way up 0.55 s applied %.3f, 0.85 s %.3f; 2-3 pressed still slipping %.0f rad/s: off the estimate by %.2f N m at the most over %ld reads; shut %.2f s after (pressed at %.2f), its largest step down %.2f N m\n",
                at55, at85, slipThen, off, reads, shut - again, again, fall);
    REQUIRE(reads > 100);
    CHECK(at55 < 0.02);
    CHECK(at85 > 0.35);
    CHECK(at85 < 0.65);
    CHECK(off < 0.5);
    CHECK(shut > again + 0.9);      // (a guarded closing: the case reads the fall at its lock)
    CHECK(fall < 2.0);
}

// The six standing in first with the clutch open, 1.2 s, then floored; its torque seen written to 1.3 times the
// estimate, as if it had been driven: until the clutch is whole its capacity is the estimate's (red on the stand
// counted in the closing's seconds)
TEST_CASE("clutch: by day, a stand in first does not count: the six pulls away on the estimate", "[vehicle][clutch]")
{
    Bench b("archetypes/straight-six-twin-turbo-30");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.0);
    b.ctl().shiftUp += 1;
    const std::vector<Step> s = traced(b, 2.2, [&](double t) {
        b.write("car.m1.tqSeen", 1.3 * b.field("car.m1.peakTq"));
        b.ctl().throttle = t > 1.2 ? 1.0f : 0.0f;
    });
    double off = 0.0, gap = 0.0;
    long reads = 0;
    for (const Step& x : s)
    {
        if (x.t < 1.2)
            continue;
        if (x.applied)
            break;
        if (x.carrying)
        {
            off = std::fmax(off, std::fabs(x.eff - x.est));
            gap = std::fmax(gap, x.full - x.est);
            ++reads;
        }
    }
    std::printf("clutch: by day, the six from a stand in first: off the estimate by %.2f N m at the most over %ld reads (the full %.0f over it)\n", off, reads, gap);
    REQUIRE(reads > 100);
    REQUIRE(gap > 20.0);
    CHECK(off < 0.5);
}

// The rotary on drag slicks with the helper: in second, still launching, its clutch passes more than the estimate's 210 N m
// (red with the helper on the closing's capacity: it holds at 210, never shuts, and hangs at the limiter up the gears)
TEST_CASE("clutch: by day, the launch helper is on the full capacity: the rotary on drag slicks, in second", "[vehicle][clutch]")
{
    Bench b("archetypes/rotary-twin-13", {{"ecu.model", 1.0}, {"ecu.traction.on", 1.0}, {"car.tyre", 6.0}, {"env.temperature", 300.0}});
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.0);
    const double red = b.tel("engine.redline");
    b.ctl().shiftUp += 1;
    double t = 0.0, lastUp = 0.0, most = 0.0;
    int launching = 0;
    b.play(3.7, [&] {
        t += 512.0 / 48000.0;
        b.ctl().throttle = t > 0.5 ? 1.0f : 0.0f;
        if (t > 0.5 && b.tel("engine.speed") > 0.95 * red && t - lastUp > 0.6)
        {
            b.ctl().shiftUp += 1;
            lastUp = t;
        }
        if (b.tel("car.gear") > 1.5 && b.field("car.m1.launching") > 0.5)
        {
            ++launching;
            most = std::fmax(most, b.field("car.m1.capA"));
        }
    });
    const double est = b.field("car.m1.clutchCap");
    std::printf("clutch: by day, the rotary on drag slicks, launching in second: the helper's clutch at most %.0f N m, the estimate's %.0f (%d blocks)\n", most, est, launching);
    REQUIRE(launching > 30);
    CHECK(most > 1.2 * est);
}
