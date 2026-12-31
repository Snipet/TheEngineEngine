// tests/sim/core/RedlineAtRestTest.cpp: a stopped engine's redline and idle are what its limiter and dials say (Ecu::limits). They were
// asked for when it was configured and as it turned: a limiter moved on a stopped engine, or a tune opened over it, configures
// nothing, and the dash showed the last redline until the key turned (HEAT, IE-C: 29 of 31 tunes over the first build)
#include "Engine.h"

#include <catch2/catch_approx.hpp>

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using tee::EnginePlayer;
using tee::test::core::Bench;

TEST_CASE("a stopped engine shows the redline and the idle it will run by", "[core][engine][ecu]")
{
    constexpr double kRpm = 3.14159265358979 / 30.0;
    struct Move
    {
        const char* build;
        const char* field;
        double to;
        double redline;     // rpm (0: whatever it runs by)
        const char* told;
    };
    const std::vector<Move> moves = {
        {"first", "ecu.limiter.speed", 9000.0 * kRpm, 9000.0, "engine.redline"},
        {"default", "engine.redlineTrim", 700.0, 0.0, "engine.redline"},            // (the reference's ECU: its dial)
        {"truck-15l-six", "ecu.ratedSpeed", 180.0, 0.0, "engine.redline"},          // (a diesel's governor caps it)
        {"default", "engine.idleTrim", 150.0, 0.0, "engine.idle"},
    };
    for (const Move& m : moves)
    {
        INFO(m.build << ": " << m.field << " put to " << m.to);
        Bench b(m.build);
        std::string error;
        b.play(0.05);
        const double was = b.tel(m.told) / kRpm;
        REQUIRE(b.player().setSpec(m.field, m.to, error));
        b.play(0.05);
        const double stopped = b.tel(m.told) / kRpm;
        const double state = b.tel("engine.state");
        const double dash = b.field("showRed");             // (what an adapter that knows no telemetry reads)
        b.start(0.0);
        const double runs = b.tel(m.told) / kRpm;
        std::printf("%s, %s: %.0f rpm before, %.0f stopped, %.0f as it runs\n", m.build, m.field, was, stopped, runs);
        CHECK(state == 0.0);
        CHECK(std::abs(stopped - was) > 50.0);
        if (std::string(m.told) == "engine.redline")
            CHECK(dash == Catch::Approx(stopped).margin(1.0));
        CHECK(stopped == Catch::Approx(runs).margin(5.0));     // (the oil warming moves the idle some 3 rpm)
        if (m.redline > 0.0)
            CHECK(stopped == Catch::Approx(m.redline).margin(1.0));
    }
}

// Under ecu.model 1 the idle is its own idle control's: a warm one of the Spec's, or a cam's bump and a cold engine's fast idle by
// the coolant. Stopped, the layout's stood there before the first start, and (the first form of this, VER3) after every stop: 36 of
// 305 builds, and the crank of one with no starter motor, which the key sets at that speed
TEST_CASE("a stopped engine under the Maps ECU shows its own idle, before it has run and after", "[core][engine][ecu]")
{
    constexpr double kRpm = 3.14159265358979 / 30.0;
    for (const char* build : {"parts/tunes/flat-plane-v8-45", "archetypes/economy-four-15", "parts/tunes/diesel-20-common-rail"})
    {
        INFO(build);
        Bench b(build);
        b.play(0.05);
        const double before = b.tel("engine.idle") / kRpm;
        b.start(0.0);
        const double started = b.tel("engine.idle") / kRpm;
        b.play(2.0);
        const double ran = b.tel("engine.idle") / kRpm;
        b.ctl().ignition = EnginePlayer::kIgnitionOff;
        b.play(4.0);
        const double after = b.tel("engine.idle") / kRpm;
        std::printf("%s: idle %.0f rpm before the start, %.0f as it starts, %.0f as it runs, %.0f after the stop\n", build, before, started, ran, after);
        CHECK(b.tel("engine.state") == 0.0);
        CHECK(before == Catch::Approx(started).margin(5.0));
        CHECK(after == Catch::Approx(ran).margin(5.0));
    }
}
