// tests/sim/ecu/CamRestEcuTest.cpp: the cams' maps near the idle with the pedal up, on the one-line engine (oneline.fm)
// through the model-1 ECU (sim/ecu/ecu1.fm; docs/handoffs/s1-cam-rest.md). On the whole engine: tests/sim/core/CamRestTest.cpp
#include "sim/ecu/FmHarness.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <algorithm>

using tee::test::h::Fm;

namespace
{
Fm engine()
{
    Fm fm = Fm::load("ecu/oneline.fm", "OneLine");
    fm.call<void>("OneLine::setup");
    fm.set("ecu.maps.tune.burnK", 1.0);
    fm.set("ecu.maps.tune.maxLoad", 1.0);
    fm.set("ecu.maps.tune.gears", 6);
    fm.set("ecu.maps.tune.compression", 10.0);
    return fm;
}
}

// An engine falling with its throttle shut fills its manifold, and its cam's map took it for fully loaded. The band, 1.6 to
// 1.2 times the idle asked for, crossed slowly down and up: the cam goes to its rest and back with no step of its own
TEST_CASE("the intake cam rests near the idle with the pedal up, and goes there and back without a step", "[h][ecu][cam]")
{
    Fm fm = engine();
    fm.call<void>("OneLine::camMap");
    fm.call<void>("OneLine::running");
    const auto sweep = [&](double from, double to, double seconds, double pedal) {
        fm.call<void>("OneLine::camSweep", static_cast<float>(from), static_cast<float>(to), static_cast<float>(seconds),
                      static_cast<float>(pedal));
        return fm.get("camLast");
    };
    const double idle = 750.0;
    CHECK(sweep(1.8 * idle, 1.8 * idle, 1.0, 0.0) == Catch::Approx(50.0));      // above the band: the map's
    CHECK(fm.get("ecu.camEx") == Catch::Approx(50.0));
    CHECK(sweep(1.8 * idle, idle, 4.0, 0.0) == Catch::Approx(0.0).margin(1e-4)); // near the idle: at rest
    CHECK(fm.get("ecu.camEx") == Catch::Approx(0.0).margin(1e-4));              // and the exhaust's with it
    const double down = fm.get("camStep");
    CHECK(sweep(idle, 1.8 * idle, 4.0, 0.0) == Catch::Approx(50.0));
    const double up = fm.get("camStep");
    WARN("the most the cam asked for moved in a step of the ECU: " << down << " degrees down, " << up << " up");
    CHECK(down < 0.05);     // (a phaser moves 0.033 in one at 200 degrees a second; a threshold would ask for 50)
    CHECK(up < 0.05);
    CHECK(sweep(idle, idle, 1.0, 0.0) == Catch::Approx(0.0).margin(1e-4));
    CHECK(sweep(idle, idle, 1.0, 0.05) == Catch::Approx(50.0));                 // the pedal down: the map's at once
    // An intake parked too late to keep a charge comes forward as far as closes it at 115 degrees, and no further (V's throws):
    // a degree for a degree from there, no step at any closing; the map's own at the most; with the pedal down the map's
    double was = 0.0;
    for (double shuts = 89.0; shuts <= 180.0; shuts += 1.0)                     // (shipped with a map: 71 to 89)
    {
        fm.set("in.intakeShuts", shuts);
        const double cam = sweep(idle, idle, 0.05, 0.0);
        INFO("parked closing " << shuts);
        CHECK(cam == Catch::Approx(std::clamp(shuts - 115.0, 0.0, 50.0)).margin(1e-3));
        CHECK(cam - was < 1.001);
        CHECK(fm.get("ecu.camEx") == Catch::Approx(0.0).margin(1e-4));          // (the intake's closing moves the intake's)
        was = cam;
    }
    fm.set("in.intakeShuts", 130.0);
    CHECK(sweep(idle, idle, 1.0, 0.05) == Catch::Approx(50.0));
}
