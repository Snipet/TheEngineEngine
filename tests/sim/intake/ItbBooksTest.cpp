// tests/sim/intake/ItbBooksTest.cpp: the ITB runners' books (card N1, 21 Dec; docs/handoffs/n1-itb-books.md). A valve
// gives its runner g q, the pipe's stiffening, while the cylinder books q; the difference, gk q^2, is never negative, so
// a flow that goes back and forth with no net gives the runner volume no cylinder gave. One runner, its plates or its
// throttle shut and no bypass, a valve exchanging a zero-mean flow with it (no cylinder: the flow made in itbbooks.fm),
// so the two paths are pinned to the same books:
// - with ITBs, Intake::given gives the excess's mean back where it was given: the runner's mean pressure ends within 2 %
//   of the air its plate draws from (before the mend it held 9 % over it, 110.6 kPa, the phantom air against the shut
//   plate's leak; what is left is the shut plate's own orifice, whose flow goes as the root of its difference, rectifying
//   the ripple, 1.3 % under);
// - with a plenum, the plenum gives up what the runner was given (mStiff): over the run, within 2 % of the excess.
#include "sim/ecu/FmHarness.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>

using tee::test::h::Fm;

TEST_CASE("ITB books: a shut runner's valve exchanging a zero-mean flow leaves it no air, with ITBs as with a plenum",
          "[intake][itb][books]")
{
    Fm fm = Fm::load("intake/itbbooks.fm", "ItbBooks");
    // 0.01 m^3/s each way at 50 Hz (a cylinder's back and forth against its shut plate at 3000 rpm), 80 periods
    fm.call<void>("ItbBooks::run", 1, 0.01f, 50.0f, 48000.0f, 80);
    {
        const double p0 = fm.get("pMid"), p1 = fm.get("pEnd");   // (the plates draw from the outside, 101325 Pa)
        INFO("ITBs: the runner's mean " << p0 << " Pa at the middle, " << p1 << " at the end; the valve's excess " << fm.get("excess") * 1e6
                                        << " mg");
        CHECK(fm.get("excess") > 0.0);
        CHECK(std::fabs(p1 - 101325.0) < 0.02 * 101325.0);
    }
    fm.call<void>("ItbBooks::run", 0, 0.01f, 50.0f, 48000.0f, 80);
    {
        const double ex = fm.get("excess"), gv = fm.get("given");
        INFO("plenum: the valve's excess " << ex * 1e6 << " mg, the plenum gave up " << gv * 1e6 << " mg");
        CHECK(ex > 0.0);
        CHECK(std::fabs(gv - ex) < 0.02 * ex);
    }
}
