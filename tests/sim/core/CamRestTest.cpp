// CamRestTest.cpp: the intake cam near the idle with the pedal up (sim/ecu/ecu1.fm). An engine falling with its throttle
// shut fills its manifold; read by that alone its cam's map took it for fully loaded, sent the cam to the full load's
// advance, and the spent gas of the overlap stopped it (docs/handoffs/s1-cam-rest.md).
#include "Engine.h"
#include "tee/Warm.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <string>

using tee::test::core::Bench;

namespace
{
constexpr double kBlockS = double(Bench::kBlock) / Bench::kRate;
constexpr const char* kV12 = "archetypes/v12-65";     // its map at 1000 rpm: 0 up to a load of 0.75, 50 degrees from 0.95

void warmed(Bench& b)
{
    std::string error;
    REQUIRE(b.player().setSpec("env.temperature", 288.15, error));
    for (const tee::HeldValue& h : tee::warmEngine())
        b.player().instance().write(b.player().schema(), h.path, h.value, error);
}

// Driven in first to `kmh` and braked to a stand, the pedal up
void braked(double kmh)
{
    INFO("braked from " << kmh << " km/h");
    Bench b(kV12);
    warmed(b);
    b.start(1.5);
    b.ctl().mode = 1;
    b.play(2.0);
    b.ctl().shiftUp += 1;
    b.play(0.5);
    b.ctl().throttle = 0.5f;
    for (int i = 0; i < 2000 && b.tel("car.speed") < kmh / 3.6; ++i)
        b.play(kBlockS);
    REQUIRE(b.tel("car.speed") >= kmh / 3.6);
    b.ctl().throttle = 0.0f;
    b.ctl().brake = 0.5f;
    double least = 1.0e9, most = 0.0;
    b.play(10.0, [&] {
        const double rpm = b.field("ecu.rpmAvg");
        least = std::min(least, rpm);
        if (rpm < 1.2 * 900.0)
            most = std::max(most, b.field("vt.lab.phIn.phase"));
    });
    std::printf("the V12 braked from %.0f km/h: %.0f rpm at the least, its intake cam at most %.1f degrees near the idle\n", kmh, least, most);
    CHECK(b.tel("engine.state") == 2.0);
    CHECK(b.field("ecu.rpmAvg") > 800.0);
    CHECK(most < 1.0);
}
}

TEST_CASE("the V12 braked to a stand keeps its intake cam at rest and goes on idling", "[core][engine][ecu]")
{
    braked(50.0);
}

TEST_CASE("the V12 braked to a stand from 45 to 60 km/h keeps its intake cam at rest and goes on idling", "[core][engine][ecu][nightly]")
{
    for (const double kmh : {45.0, 55.0, 60.0})
        braked(kmh);
}

namespace
{
// On an intake of `to` degrees at the seat, the pedal up: started on it (`from` the same), or dragged to it at the idle over a
// second (60 writes). One of 360 on the hot vee closes 130 degrees after bottom dead centre: at rest it did not start, and
// it needs its cam forward (V, 30 Dec); the V12, which closes at 126, started there by luck with its map's 50 degrees; and
// the V6 died where a cam at rest was let go to its map all at once, the phaser too slow for it (S1)
void lateIntake(const std::string& build, double from, double to, double forward)
{
    INFO(build << ", an intake of " << from << " to " << to);
    Bench b(build, {{"valve.inDurSeat", from}});
    warmed(b);
    b.start(4.0);
    std::string error;
    double least = 1.0e9;
    const auto each = [&] { least = std::min(least, b.field("ecu.rpmAvg")); };
    for (int i = 1; from != to && i <= 60; ++i)
    {
        REQUIRE(b.player().setSpec("valve.inDurSeat", from + (to - from) * i / 60.0, error));
        b.play(1.0 / 60.0, each);
    }
    b.play(8.0, each);
    const double cam = b.field("vt.lab.phIn.phase");
    std::printf("%s, an intake of %.0f to %.0f degrees: %.0f rpm at the least, its cam %.1f degrees forward\n", build.c_str(), from, to,
                least, cam);
    CHECK(b.tel("engine.state") == 2.0);
    CHECK(b.field("ecu.rpmAvg") > 0.8 * b.field("ecu.idleRpm"));
    CHECK(least > 60.0);
    CHECK(cam < forward + 0.5);
}
}

TEST_CASE("an intake that closes too late at rest comes forward as far as it needs: the hot vee starts and idles", "[core][engine][ecu]")
{
    lateIntake("archetypes/twin-turbo-hot-vee-v8-40", 360.0, 360.0, 15.0);
}

TEST_CASE("late intakes started on and dragged to at the idle: the engines idle on", "[core][engine][ecu][nightly]")
{
    lateIntake("archetypes/v12-65", 355.0, 355.0, 8.5);
    lateIntake("archetypes/v12-65", 300.0, 360.0, 11.0);
    lateIntake("archetypes/twin-turbo-hot-vee-v8-40", 330.0, 360.0, 15.0);
    lateIntake("archetypes/v6-35-na", 330.0, 360.0, 15.0);
}

TEST_CASE("a pull from near the idle has the full load's intake cam", "[core][engine][ecu]")
{
    Bench b(kV12);
    warmed(b);
    b.start(2.0);
    CHECK(b.field("vt.lab.phIn.phase") < 1.0);
    b.ctl().mode = 2;
    b.ctl().dynoSpeed = float(1000.0 * 3.14159265358979 / 30.0);
    b.ctl().throttle = 1.0f;
    b.play(2.0);
    CHECK(b.field("vt.lab.phIn.phase") > 45.0);
}
