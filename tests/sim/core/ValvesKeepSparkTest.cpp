// tests/sim/core/ValvesKeepSparkTest.cpp: a dial that re-makes the valves in the running engine keeps each cylinder's spark
// and burn as Combustion set them (card N1, 22 Dec; the lead's ruling of 13:37). Valvetrain::events() puts every
// cylinder's sparkAt and burnDur back to the reference's 20 degrees before the top and 50 degrees of burn; called mid-cycle
// in a running engine (the cam dial, the bore over the stroke, a custom engine's shape in place), the cylinder whose spark
// Combustion had already set for its cycle fired late or not at all: a one-cycle dip at each call while a dial moved (the
// roadster's bench at 2500 rpm and a third of throttle, the cam dial dragged at 4 writes a second: -5.2 % against its
// null's -1.7 %; with the spark kept, -1.6 %). Combustion's own spark carries the roughness's noise, so the reference's
// pair exactly, 20 and 50, is the reset's mark: while the cam dial is dragged at 20 writes a second, no cylinder may hold it
#include "Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <string>

using tee::test::core::Bench;

TEST_CASE("valves: the cam dial dragged on a running engine never puts a cylinder's spark back to the reference's",
          "[core][valves]")
{
    Bench b("archetypes/twin-cam-roadster-18");
    b.start(1.5);
    b.play(1.0);
    const int n = int(b.field("lay.n"));
    const double cyc = b.field("lay.cyc");
    std::string error;
    int marked = 0, read = 0;
    for (int i = 1; i <= 40; ++i)
    {
        REQUIRE(b.player().setSpec("valve.cam", 0.35 + 0.3 * i / 40.0, error));
        b.play(0.05, [&] {
            for (int c = 0; c < n; ++c)
            {
                const std::string at = "cyl[" + std::to_string(c) + "].";
                ++read;
                if (b.field(at + "sparkAt") == float(cyc - 20.0) && b.field(at + "burnDur") == 50.0)
                    ++marked;
            }
        });
    }
    INFO("cylinders read " << read << ", at the reference's spark and burn " << marked);
    CHECK(read > 0);
    CHECK(marked == 0);
    CHECK(b.tel("engine.state") == 2.0);
}
