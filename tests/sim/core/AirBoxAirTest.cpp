// tests/sim/core/AirBoxAirTest.cpp: item 15 stage 2 (from N3's check): the air box's air at the stated pressure
// (sim/intake/airbox.fm, N1's): its neck's inertance and its volume's compliance from the outside's density, so its
// resistance for Q 2.2, rho c sqrt(Le / (A V)) / 2.2, goes as the pressure; configured at it and written while running
// (the superbike: a build whose intake model, and so its box, is on)
#include "Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>

using tee::test::core::Bench;

namespace
{
    double boxWants(Bench& b, double pa)
    {
        const double rho = 1.204 * pa / 101325.0;
        return rho * 343.0 * std::sqrt(b.field("intk.box.le") / (b.field("intk.box.neckArea") * b.field("intk.box.vol"))) / 2.2;
    }
} // namespace

TEST_CASE("item 15: the air box's air is the stated air's, configured at it and written while running", "[core][engine][air]")
{
    constexpr double kThin = 70000.0;
    Bench b("bike-superbike");
    b.write("spec.env.pressure", kThin);
    b.start(0.5);
    const double stopped = b.field("intk.box.res") / boxWants(b, kThin);
    Bench r("bike-superbike");
    r.start(0.5);
    const double sea = r.field("intk.box.res") / boxWants(r, 101325.0);
    r.write("spec.env.pressure", kThin);
    r.play(2.0 * 512.0 / 48000.0);
    const double running = r.field("intk.box.res") / boxWants(r, kThin);
    std::printf("item 15: the air box's resistance over rho c sqrt(Le/(A V))/2.2 at the stated air: configured at 70 kPa %.7f; "
                "at 101325 %.7f; two blocks after 70 kPa was written %.7f\n", stopped, sea, running);
    CHECK(std::abs(stopped - 1.0) < 1.0e-5);
    CHECK(std::abs(sea - 1.0) < 1.0e-5);
    CHECK(std::abs(running - 1.0) < 1.0e-5);
}
