// tests/sim/core/BoreCapTest.cpp: a stated valve or intake runner wider than the cylinder's bore is used at the bore
// (the owner's ruling of 21 Dec, "Cap valves and runners at the bore"; docs/handoffs/bore-cap.md). The Spec keeps what
// was stated; the valve head and the runners use the bore; tel.valve.heldAtBore and tel.intake.boreRaised's 4 say so.
// A stated value at or under the bore is used as stated, to the bit. Whole-engine cases: one process, the kept
// player (Engine.h).
#include "Engine.h"

#include <cmath>
#include <cstdio>

using tee::test::core::Bench;

namespace
{
bool near(double a, double b, double rel = 1e-5) { return std::fabs(a - b) <= rel * std::fabs(b); }
} // namespace

TEST_CASE("bore cap: valves and runners wider than the bore are used at the bore, the Spec kept", "[core][engine][borecap]")
{
    // the supersport 600's 67 mm bore (valve.model 1, intake.model 1); its own valves are 27 and 22 mm
    Bench b("bike-supersport-600");
    b.write("spec.valve.dIn", 0.08);
    b.write("spec.valve.dEx", 0.075);
    b.write("spec.valve.rev", b.field("spec.valve.rev") + 1.0);
    b.write("spec.intake.runnerBore", 0.08);
    b.write("spec.intake.rev", b.field("spec.intake.rev") + 1.0);
    b.start(0.5);
    const double bore = b.field("bore");
    REQUIRE(bore > 0.06);
    REQUIRE(bore < 0.07);
    // the Spec keeps what was stated
    CHECK(near(b.field("spec.valve.dIn"), 0.08));
    CHECK(near(b.field("spec.valve.dEx"), 0.075));
    CHECK(near(b.field("spec.intake.runnerBore"), 0.08));
    // what the engine uses is the bore, and it says so
    CHECK(b.field("vt.lab.head.dIn") == b.field("bore"));
    CHECK(b.field("vt.lab.head.dEx") == b.field("bore"));
    CHECK(near(b.field("intk.run[0].area"), 0.785398 * bore * bore));
    CHECK(b.tel("valve.heldAtBore") == 3.0);
    CHECK((static_cast<int>(b.tel("intake.boreRaised")) & 4) == 4);
}

TEST_CASE("bore cap: a valve and a runner under the bore are used as stated, nothing held", "[core][engine][borecap]")
{
    Bench b("bike-supersport-600");
    b.write("spec.intake.runnerBore", 0.05);
    b.write("spec.intake.rev", b.field("spec.intake.rev") + 1.0);
    b.start(0.5);
    CHECK(b.field("vt.lab.head.dIn") == b.field("spec.valve.dIn"));
    CHECK(b.field("vt.lab.head.dEx") == b.field("spec.valve.dEx"));
    CHECK(near(b.field("intk.run[0].area"), 0.785398 * 0.05 * 0.05));
    CHECK(b.tel("valve.heldAtBore") == 0.0);
    CHECK((static_cast<int>(b.tel("intake.boreRaised")) & 4) == 0);
}

TEST_CASE("bore cap: a two-stroke breathes through neither, so neither bit lights on it", "[core][engine][borecap]")
{
    // the mx125's 54 mm bore; its ports, not the valve head or the runners (T's read, 21 Dec)
    Bench b("engines/two-stroke-mx125");
    b.write("spec.valve.model", 1.0);
    b.write("spec.valve.dIn", 0.08);
    b.write("spec.valve.dEx", 0.08);
    b.write("spec.valve.rev", b.field("spec.valve.rev") + 1.0);
    b.write("spec.intake.model", 1.0);
    b.write("spec.intake.runnerBore", 0.08);
    b.write("spec.intake.rev", b.field("spec.intake.rev") + 1.0);
    b.start(0.5);
    REQUIRE(b.field("cycleUse") != 0.0);
    CHECK(b.tel("valve.heldAtBore") == 0.0);
    CHECK((static_cast<int>(b.tel("intake.boreRaised")) & 4) == 0);
}

TEST_CASE("bore cap: a held valve is the valve at the bore in all it sets, its float speed with it", "[core][engine][borecap]")
{
    // (N1's mutation of 21 Dec: the valves' mass from the stated diameter (lab.fm's float) passed the cases above; a
    // stated spring makes the float speed hang on it). The same build stated at 80 mm and stated exactly at its bore.
    double bore = 0.0, held = 0.0, atBore = 0.0;
    {
        Bench b("bike-supersport-600");
        b.write("spec.valve.springRate", 60000.0);
        b.write("spec.valve.dIn", 0.08);
        b.write("spec.valve.dEx", 0.075);
        b.write("spec.valve.rev", b.field("spec.valve.rev") + 1.0);
        b.start(0.5);
        bore = b.field("bore");
        held = b.tel("valve.floatSpeed");
        CHECK(b.tel("valve.heldAtBore") == 3.0);
    }
    {
        Bench b("bike-supersport-600");
        b.write("spec.valve.springRate", 60000.0);
        b.write("spec.valve.dIn", bore);
        b.write("spec.valve.dEx", bore);
        b.write("spec.valve.rev", b.field("spec.valve.rev") + 1.0);
        b.start(0.5);
        REQUIRE(b.field("bore") == bore);
        atBore = b.tel("valve.floatSpeed");
        CHECK(b.tel("valve.heldAtBore") == 0.0);
    }
    std::printf("bore cap: the supersport 600's intake float speed, held at the bore %.4f rad/s, stated at it %.4f\n", held, atBore);
    CHECK(held > 0.0);
    CHECK(held == atBore);
}
