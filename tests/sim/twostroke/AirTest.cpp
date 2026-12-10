// tests/sim/twostroke/AirTest.cpp: item 15 stage 2 on the two-stroke: the stated air's pressure (spec.env.pressure) in
// the column by the port (cylinder2.fm's lastCap) and in the chamber's gas (each section's impedance, through card G's
// Duct::pAmb), configured at it and written while running.
#include "Bench.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <string>

using tee::test::twostroke::Bench;

namespace
{
    constexpr double kThin = 70000.0;

    void write(Bench& b, const std::string& path, double value)
    {
        std::string error;
        const bool ok = b.player().instance().write(b.player().schema(), path, value, error);
        INFO(error);
        REQUIRE(ok);
    }

    // Each of cylinder 1's chamber's sections in use: its impedance against the linear wave's gamma p / (c a) at pa
    int sectionsOff(Bench& b, double pa)
    {
        const int n = int(b.field("two.ch[0].n"));
        const double c = b.field("two.ch[0].c");
        int off = 0;
        for (int i = 0; i < n; ++i)
        {
            const std::string s = "two.ch[0].seg[" + std::to_string(i) + "].";
            const double want = 1.4 * pa / (c * b.field(s + "area"));
            if (std::abs(b.field(s + "z") / want - 1.0) > 1.0e-5)
                off += 1;
        }
        return off;
    }
} // namespace

TEST_CASE("item 15: a two-stroke's column by the port is a volume of the stated air", "[twostroke][engine][air]")
{
    Bench b("two-stroke-mx125");
    if (!b.hooked())
        SKIP("sim/engine.fm has no two-stroke hook yet (card D)");
    write(b, "spec.env.pressure", kThin);
    b.start(0.5);
    const double want = 0.1 * b.field("two.vd") * 1.18 * kThin / 101325.0;
    std::printf("item 15 at %.0f Pa: the column's cap %.4g mg against %.4g mg (a tenth of the swept volume at the stated air)\n",
                kThin, b.field("two.cy[0].lastCap") * 1e6, want * 1e6);
    CHECK(std::abs(b.field("two.cy[0].lastCap") / want - 1.0) < 1.0e-5);
}

TEST_CASE("item 15: a two-stroke's chamber holds the stated air, configured at it and written while running", "[twostroke][engine][air]")
{
    Bench b("two-stroke-mx125");
    if (!b.hooked())
        SKIP("sim/engine.fm has no two-stroke hook yet (card D)");
    write(b, "spec.env.pressure", kThin);
    b.start(0.5);
    const int n = int(b.field("two.ch[0].n"));
    const int offStopped = sectionsOff(b, kThin);
    // running at 101325, then the pressure written: the pipes retuned within two blocks, with no configure (the pipes' gas
    // held at 700 K, so that nothing but the pressure retunes them)
    Bench r("two-stroke-mx125");
    write(r, "two.tFixed", 700.0);
    r.start(0.5);
    const int offBefore = sectionsOff(r, 101325.0);
    write(r, "spec.env.pressure", kThin);
    r.play(2.0 * Bench::kBlock / Bench::kRate);
    const int offRunning = sectionsOff(r, kThin);
    std::printf("item 15 at %.0f Pa: of %d sections, %d off the stated air configured at it; running, %d off at 101325, %d two "
                "blocks after %.0f Pa was written\n", kThin, n, offStopped, offBefore, offRunning, kThin);
    CHECK(n > 0);
    CHECK(offStopped == 0);
    CHECK(offBefore == 0);
    CHECK(offRunning == 0);
}

// N3's check: the carburettors' volume flow (what the intake's sound and air box read, intk.qThr) is the mass they draw
// at the stated air's density, not sea level's
TEST_CASE("item 15: a two-stroke's carburettors draw a volume at the stated air", "[twostroke][engine][air]")
{
    Bench b("two-stroke-mx125");
    if (!b.hooked())
        SKIP("sim/engine.fm has no two-stroke hook yet (card D)");
    write(b, "spec.env.pressure", kThin);
    b.start(0.5);
    b.ctl().throttle = 0.5f;
    b.play(0.3);
    const double m = b.field("two.mIn"), q = b.field("intk.qThr");
    const double want = m / (1.18 * kThin / 101325.0);
    std::printf("item 15 at %.0f Pa: the carburettors draw %.4g g/s, %.5g l/s against %.5g l/s at the stated air\n", kThin, m * 1e3,
                q * 1e3, want * 1e3);
    REQUIRE(m > 1.0e-6);
    CHECK(std::abs(q / want - 1.0) < 1.0e-5);
}
