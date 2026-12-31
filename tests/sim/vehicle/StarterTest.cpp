// StarterTest.cpp: a gear asked before START. The starter's switch asks the clutch pedal in gear (ecu.fm; the
// reference's, "as a car's clutch switch has it"). A box that works its own clutch has it open at a stand and no pedal to
// ask: it starts in gear. A manual by the lever, an eighteen-speed and an automatic in drive keep the switch, and the
// telemetry says it holds the starter off (car.starterHeld); with the pedal down, or in neutral, they start.
// M3's finding (31 Dec: none of eight builds started), the lead's ruling, card D.
#include "sim/core/Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <string>

namespace
{
    using tee::test::core::Bench;

    struct Try
    {
        bool runs = false;      // by itself, 2 s after the key is let go
        bool held = false;      // the telemetry said the starter is held off
        double rpmMost = 0.0;   // while the key was held
        int gear = 0;
        double rpm = 0.0;
    };

    // A gear asked at rest with the engine off (by the paddles, or the lever), a second on the key held 2 s, then 2 s
    Try start(const char* build, bool byLever, float pedal, int lever = 1)
    {
        Bench b(build, {}, true);
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.ctl().clutch = pedal;
        b.play(0.2);
        if (byLever)
            b.ctl().lever = lever;
        else
            b.ctl().shiftUp += 1;
        b.play(0.5);
        Try t;
        b.ctl().ignition = tee::EnginePlayer::kIgnitionStart;
        std::string trace;
        int n = 0;
        b.play(2.0, [&] {
            const double rpm = b.tel("engine.speed") * 9.5493;
            t.rpmMost = std::fmax(t.rpmMost, rpm);
            t.held = t.held || b.tel("car.starterHeld") > 0.5;
            if (n++ % 24 == 0)
                trace += " " + std::to_string(int(b.tel("car.gear"))) + ":" + std::to_string(int(rpm));
        });
        b.ctl().ignition = tee::EnginePlayer::kIgnitionOn;
        b.play(2.0);
        t.gear = int(std::lround(b.tel("car.gear")));
        t.rpm = b.tel("engine.speed") * 9.5493;
        t.runs = t.rpm > 300.0;
        std::printf("starter: %-44s %s, pedal %.0f: %s, gear %d, %.0f rpm; held off %d; most cranking %.0f; gear:rpm each 0.26 s%s\n", build,
                    byLever ? "lever  " : "paddles", double(pedal), t.runs ? "runs" : "dead", t.gear, t.rpm, int(t.held), t.rpmMost, trace.c_str());
        return t;
    }
}

TEST_CASE("starter: a box that works its own clutch starts with a gear in", "[vehicle][clutch][starter]")
{
    for (const char* build : {"first", "archetypes/inline-five-turbo-rally", "cars/rwd-v8-coupe"})
    {
        INFO(build);
        const Try t = start(build, false, 0.0f);
        CHECK(t.runs);
        CHECK(t.gear == 1);
        CHECK_FALSE(t.held);
    }
}

// (a motorcycle does not see a press made before it has first run; it is switched off in gear and started again)
TEST_CASE("starter: a motorcycle switched off in gear starts again", "[vehicle][clutch][starter]")
{
    Bench b("bike-superbike");
    b.ctl().mode = tee::EnginePlayer::kModeDrive;
    b.start(1.0);
    b.ctl().shiftUp += 1;
    b.play(0.3);
    REQUIRE(std::lround(b.tel("car.gear")) == 1);
    b.ctl().ignition = tee::EnginePlayer::kIgnitionOff;
    b.play(3.0);
    REQUIRE(b.tel("engine.speed") < 1.0);
    b.start(1.5);
    std::printf("starter: the superbike, off in gear and started again: gear %.0f, %.0f rpm\n", b.tel("car.gear"), b.tel("engine.speed") * 9.5493);
    CHECK(std::lround(b.tel("car.gear")) == 1);
    CHECK(b.tel("engine.speed") * 9.5493 > 600.0);
}

TEST_CASE("starter: the driver's own clutch keeps the switch, and the telemetry says so", "[vehicle][clutch][starter]")
{
    for (const char* build : {"cars/rwd-v8-coupe", "truck-15l-six"})
    {
        INFO(build);
        const Try up = start(build, true, 0.0f);
        CHECK_FALSE(up.runs);
        CHECK(up.held);
        const Try down = start(build, true, 1.0f);
        CHECK(down.runs);
        CHECK_FALSE(down.held);
    }
}

TEST_CASE("starter: an automatic starts in neutral, not in drive", "[vehicle][clutch][starter]")
{
    const Try drive = start("archetypes/pickup-diesel-67-inline-six", true, 0.0f);
    CHECK_FALSE(drive.runs);
    CHECK(drive.held);
    const Try neutral = start("archetypes/pickup-diesel-67-inline-six", true, 0.0f, 0);
    CHECK(neutral.runs);
    CHECK_FALSE(neutral.held);
}
