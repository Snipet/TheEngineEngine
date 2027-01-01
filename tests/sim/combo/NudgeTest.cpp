// tests/sim/combo/NudgeTest.cpp: the timing nudge (docs/handoffs/x-timing-nudge.md; the lead's word of 31 Dec 14:56). A
// copy's upshifts after the pull-away are moved by its own offset (shiftNudgeFor), so a row's copies pool over shift
// timings as well as over draws: copy 0 is never moved, the night's copies 1 to 4 stand at -A, +A, -A/2, +A/2, and every
// other copy at a golden-ratio step over [-A, +A]; a row's copy k and its reference's copy k move alike.
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <vector>

using namespace combo;

namespace
{
    bool sameRun(const tee::test::Run& a, const tee::test::Run& b)
    {
        const auto x = a.left().samples(), y = b.left().samples();
        if (x.size() != y.size())
            return false;
        for (std::size_t i = 0; i < x.size(); ++i)
            if (x[i] != y[i])
                return false;
        return true;
    }
    // the widest stretch of [-A, +A] no offset of the set lies within, halved: the farthest a timing is from a copy
    double widestGap(std::vector<double> x)
    {
        x.push_back(-kShiftNudge);
        x.push_back(kShiftNudge);
        std::sort(x.begin(), x.end());
        double g = 0.0;
        for (std::size_t i = 1; i < x.size(); ++i)
            g = std::max(g, x[i] - x[i - 1]);
        return g / 2.0;
    }
} // namespace

TEST_CASE("a copy's shift timing is its own: copy 0 unmoved, the first five spread, all within the span", "[fast][fast-1][combo]")
{
    REQUIRE(kShiftNudge == 0.15);
    CHECK(shiftNudgeFor(0.0) == 0.0);
    CHECK(shiftNudgeFor(-0.07) == -kShiftNudge);
    CHECK(shiftNudgeFor(-0.03) == kShiftNudge);
    CHECK(shiftNudgeFor(0.03) == -0.5 * kShiftNudge);
    CHECK(shiftNudgeFor(0.07) == 0.5 * kShiftNudge);
    // the night's 40: kBoundNudges, then playTo's 35 temperatures (+-0.005, +-0.015, ...)
    std::vector<double> row;
    for (double dT : kBoundNudges)
        row.push_back(shiftNudgeFor(dT));
    for (std::size_t jj = 0; jj < 35; ++jj)
        row.push_back(shiftNudgeFor((jj % 2 == 0 ? 1.0 : -1.0) * (0.005 + 0.01 * static_cast<double>(jj / 2))));
    for (double p : row)
    {
        CHECK(p >= -kShiftNudge);
        CHECK(p <= kShiftNudge);
    }
    CHECK(widestGap({row.begin(), row.begin() + 5}) <= 0.25 * kShiftNudge + 1e-12);
    CHECK(widestGap({row.begin(), row.begin() + 15}) <= 0.15 * kShiftNudge);
    CHECK(widestGap(row) <= 0.06 * kShiftNudge);
    // a combination reference's 81 copies (k = -40 to 40) cover the span as evenly
    std::vector<double> ref;
    for (int k = -40; k <= 40; ++k)
        ref.push_back(shiftNudgeFor(k * kNudgeStep));
    CHECK(widestGap(ref) <= 0.05 * kShiftNudge);
    // the same copy in another seed family is at another timing; a function of the copy alone
    double fam1 = 0.0;
    {
        const SeedFamilyScope f(1);
        fam1 = shiftNudgeFor(0.005);
    }
    CHECK(fam1 != shiftNudgeFor(0.005));
    CHECK(shiftNudgeFor(0.005) == shiftNudgeFor(0.005));
}

TEST_CASE("a copy built in the nudge's scope plays its upshifts at its own timing, and only there", "[fast][fast-1][combo]")
{
    // the mild six through its pull to 7 s: the first upshift after the pull-away is at 6.5 s, so copy k = -14 (-A) moves
    // it to 6.35 s; the same as the caller's own shiftPhase of -A, and not the unmoved run
    const auto play = [](double dT, double phase) {
        const ShiftNudgeScope nudge(dT);
        Times tm;
        return scenario(Kind::Pull, "turbo-six-mild", 0u, tm, phase).run(7.0);
    };
    const tee::test::Run nudged = play(-0.07, 0.0), byHand = play(0.0, -kShiftNudge), plain = play(0.0, 0.0);
    REQUIRE(plain.ok());
    CHECK(sameRun(nudged, byHand));
    CHECK_FALSE(sameRun(nudged, plain));
    // out of the scope, nothing moves
    Times tm;
    CHECK(sameRun(scenario(Kind::Pull, "turbo-six-mild", 0u, tm).run(7.0), plain));
}
