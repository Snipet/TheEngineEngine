// tests/sim/core/IntakeZeroTest.cpp: an intake field whose 0 means "derived", stated on a running engine and set back
// to 0, takes the derived value again (N1, 24 Dec: the throttle's area and the plenum's volume kept the last stated
// value until a configure, a state a fresh start does not have; the lead's ruling of 08:59). None of the derived
// fields bangs on leaving 0 or taking it again: the loudest sample 0.84 to 1.05 of the idle's on first, the economy
// four, the big block and the straight six (docs/handoffs/n1-pipes-ramp.md)
#include "Engine.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <string>
#include <vector>

using tee::test::core::Bench;

TEST_CASE("an intake size set back to 0 on a running engine is the derived one again, as a fresh start has it",
          "[core][engine][intake]")
{
    for (const char* build : {"first", "archetypes/economy-four-15"})
    {
        double throttle0 = 0.0, plenum0 = 0.0, bypass0 = 0.0;
        {
            Bench fresh(build, {}, true);
            fresh.start(1.5);
            throttle0 = fresh.field("intk.aThrottle");
            plenum0 = fresh.field("intk.vPlenum");
            bypass0 = fresh.field("intk.aBypass");
        }
        Bench b(build, {}, true);
        b.start(1.5);
        REQUIRE(b.field("intk.aThrottle") == throttle0);
        REQUIRE(b.field("intk.vPlenum") == plenum0);
        std::string error;
        // (the plenum's pressure across the volume's write, one control step of 16 samples: its gas follows the new volume)
        std::vector<float> l(16), r(16);
        const auto step16 = [&] { b.player().process(l.data(), r.data(), 16); };
        step16();
        const double pBefore = b.field("intk.pPlenum");
        step16();
        const double pNatural = b.field("intk.pPlenum");
        REQUIRE(b.player().setSpec("intake.throttleArea", 1.5 * throttle0, error));
        REQUIRE(b.player().setSpec("intake.plenumVolume", 1.5 * plenum0, error));
        step16();
        const double pAfter = b.field("intk.pPlenum");
        // (measured 24 Dec: one untouched step 1.00009 on first and 1.00409 on the economy four, across the write 0.99980 and
        // 1.00456; with the gas kept as the volume moves, VER-F's break, 0.686 and 0.687. The bound, within 3 %, is six times
        // the untouched step's and a tenth of the break's)
        INFO(build << ": the plenum's pressure one step untouched " << pNatural / pBefore << ", across the volume's write "
                   << pAfter / pNatural);
        REQUIRE(b.field("intk.vPlenum") == float(1.5 * plenum0));
        CHECK(std::fabs(pAfter / pNatural - 1.0) < 0.03);
        b.play(0.5);
        // (taken: the stated sizes are in use, and the idle valve's area follows the stated throttle's)
        REQUIRE(b.field("intk.aThrottle") == float(1.5 * throttle0));
        REQUIRE(b.field("intk.vPlenum") == float(1.5 * plenum0));
        CHECK(b.field("intk.aBypass") == float(0.045f * float(b.field("intk.aThrottle"))));
        REQUIRE(b.player().setSpec("intake.throttleArea", 0.0, error));
        REQUIRE(b.player().setSpec("intake.plenumVolume", 0.0, error));
        b.play(0.5);
        INFO(build);
        CHECK(b.field("intk.aThrottle") == throttle0);
        CHECK(b.field("intk.vPlenum") == plenum0);
        CHECK(b.field("intk.aBypass") == bypass0);
    }
}
