// NeutralTest.cpp: a manual's paddle into neutral leaves the engine running. A shift into neutral ran the paddle
// shift's timeline (the clutch open by 35 ms, closed again from 60 to 210 ms) while the drive still ran through the
// gear it left, so on a standing car the clutch closed into first, pulled the car and stalled the engine (HEAT's long
// census, 24 Dec: 10 of 16 manuals standing, 11 of 30 cars after a stop; X-056 on the sequential, 27 Nov). Every
// manual archetype, three ways a person does it:
//   standing: started, first, five seconds, neutral: the engine runs on and the car does not move;
//   after a stop: away in first, off the pedal, braked at 0.3 to a stand, neutral: the same;
//   at speed: away in first, off the pedal, neutral while rolling: the engine runs on, falls to its idle, and the car
//   coasts (no engine braking through a gear that is out).
// Card D, the vehicle's owner.
#include "tee/test/Scenario.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <string>
#include <vector>

namespace
{
    const std::vector<std::string> kManuals = {
        "air-cooled-flat-six-36", "big-bore-70-pushrod-v8", "boxer-four-turbo-unequal", "diesel-20-common-rail",
        "four-cam-v8-50", "hot-hatch-16-16v", "kei-660-triple-turbo", "rotary-twin-13", "rotary-twin-na-side-port",
        "small-block-57-carb", "straight-six-32-high-rev", "supercharged-v8-62", "three-cylinder-10-turbo",
        "twin-cam-roadster-18", "two-stage-cam-20", "vr6-28"};

    constexpr double kRpm = 30.0 / 3.14159265358979323846;

    tee::test::Scenario started(const std::string& build)
    {
        tee::test::Scenario s("archetypes/" + build);
        s.block(16);
        s.at(0.0).mode(1).lever(0).clutch(0.0).brake(0.0).throttle(0.0).ignition(tee::On);
        s.at(0.25).ignition(tee::Start).until(2.0).ignition(tee::On);
        s.at(6.0).shiftUp();   // first, on the paddle
        return s;
    }
}

// Standing, the fast line: the three manuals whose engine stopped dead (0 rpm) at the press on the tree before the mend
TEST_CASE("neutral: standing, a manual's paddle into neutral leaves the engine running (the three that died)", "[vehicle][neutral]")
{
    for (const char* b : {"boxer-four-turbo-unequal", "rotary-twin-na-side-port", "supercharged-v8-62"})
    {
        DYNAMIC_SECTION(b)
        {
            auto s = started(b);
            s.at(11.0).shiftDown();
            const tee::test::Run r = s.run(14.0);
            INFO(b << ": " << r.error());
            REQUIRE(r.ok());
            const double low = r.tel("engine.speed").during(11.0, 14.0).min() * kRpm;
            const double moved = r.tel("car.speed").during(11.0, 14.0).max();
            INFO(b << " standing: the engine's lowest " << low << " rpm after the press; the car's top " << moved << " m/s");
            CHECK(low > 300.0);
            CHECK(moved < 0.3);
        }
    }
}

// Standing, out of reverse: down into reverse at a stand, then up into neutral (the mend takes any gear out at once,
// reverse too: before it, the boxer four stopped dead and rolled 0.88 m/s, the hot hatch fell to 594 rpm and the V8 to
// 384; VER, 24 Dec)
TEST_CASE("neutral: standing, a manual's paddle out of reverse into neutral leaves the engine running", "[vehicle][neutral]")
{
    for (const char* b : {"boxer-four-turbo-unequal", "hot-hatch-16-16v", "supercharged-v8-62"})
    {
        DYNAMIC_SECTION(b)
        {
            tee::test::Scenario s("archetypes/" + std::string(b));
            s.block(16);
            s.at(0.0).mode(1).lever(0).clutch(0.0).brake(0.0).throttle(0.0).ignition(tee::On);
            s.at(0.25).ignition(tee::Start).until(2.0).ignition(tee::On);
            s.at(6.0).shiftDown();   // reverse, on the paddle, at a stand
            s.at(11.0).shiftUp();    // and back up into neutral
            const tee::test::Run r = s.run(14.0);
            INFO(b << ": " << r.error());
            REQUIRE(r.ok());
            REQUIRE(r.tel("car.gear").at(10.9) == -1.0);
            const double low = r.tel("engine.speed").during(11.0, 14.0).min() * kRpm;
            const double moved = std::fabs(r.tel("car.speed").during(11.0, 14.0).min());
            const double moved2 = std::fabs(r.tel("car.speed").during(11.0, 14.0).max());
            INFO(b << " out of reverse: the engine's lowest " << low << " rpm after the press; the car's top " << std::fmax(moved, moved2) << " m/s");
            CHECK(low > 300.0);
            CHECK(std::fmax(moved, moved2) < 0.3);
            CHECK(r.tel("car.gear").last() == 0.0);
        }
    }
}

// Every manual, every way (some 9 minutes on 4 cores, so nightly)
TEST_CASE("neutral: a manual's paddle into neutral, standing, after a stop and at speed, leaves the engine running", "[vehicle][neutral][nightly]")
{
    for (const auto& b : kManuals)
    {
        DYNAMIC_SECTION(b)
        {
            {
                // standing: five seconds in first, then neutral
                auto s = started(b);
                s.at(11.0).shiftDown();
                const tee::test::Run r = s.run(14.0);
                INFO(b << " standing: " << r.error());
                REQUIRE(r.ok());
                const double low = r.tel("engine.speed").during(11.0, 14.0).min() * kRpm;
                const double moved = r.tel("car.speed").during(11.0, 14.0).max();
                INFO(b << " standing: the engine's lowest " << low << " rpm after the press; the car's top " << moved << " m/s");
                CHECK(low > 300.0);
                CHECK(moved < 0.3);
                CHECK(r.tel("car.gear").last() == 0.0);
            }
            {
                // after a stop: away at 0.3 pedal, off it at 9 s, braked at 0.3 from 9.5 s (standing by some 14 to 15 s,
                // traced), neutral at 16 s
                auto s = started(b);
                s.at(6.5).throttle(0.3).ramp(0.3);
                s.at(9.0).throttle(0.0).ramp(0.1);
                s.at(9.5).brake(0.3).ramp(0.2);
                s.at(16.0).shiftDown();
                const tee::test::Run r = s.run(19.0);
                INFO(b << " after a stop: " << r.error());
                REQUIRE(r.ok());
                const double stood = r.tel("car.speed").at(15.9);
                const double low = r.tel("engine.speed").during(16.0, 19.0).min() * kRpm;
                INFO(b << " after a stop: the car at the press " << stood << " m/s; the engine's lowest " << low << " rpm after it");
                CHECK(stood < 0.3);
                CHECK(low > 300.0);
            }
            {
                // at speed: away at 0.3 pedal, off it at 9 s, neutral at 9.2 s while rolling
                auto s = started(b);
                s.at(6.5).throttle(0.3).ramp(0.3);
                s.at(9.0).throttle(0.0).ramp(0.1);
                s.at(9.2).shiftDown();
                const tee::test::Run r = s.run(12.0);
                INFO(b << " at speed: " << r.error());
                REQUIRE(r.ok());
                const double v0 = r.tel("car.speed").at(9.3), v1 = r.tel("car.speed").at(11.3);
                const double low = r.tel("engine.speed").during(9.2, 12.0).min() * kRpm;
                const double end = r.tel("engine.speed").during(11.5, 12.0).mean() * kRpm;
                INFO(b << " at speed: " << v0 << " m/s at the press, " << v1 << " two seconds on; the engine's lowest " << low
                       << " rpm, " << end << " at the end");
                CHECK(v0 > 1.0);
                CHECK(r.tel("car.gear").last() == 0.0);
                CHECK(low > 300.0);
                CHECK((v0 - v1) / 2.0 < 0.5);   // coasting: drag and rolling only, well under 0.05 g
                CHECK(end < 2500.0);            // the engine, out of gear and off the pedal, back towards its idle
            }
        }
    }
}
