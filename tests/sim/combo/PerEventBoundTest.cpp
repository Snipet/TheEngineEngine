// The judge is per event (X-068, the lead's ruling, 28 Nov 19:15): a window at a named event is judged against the
// reference's own worst window at the event of that name (twice it; the default tier's reference is one copy, so the max
// form of 29 Nov 00:39 is twice it too), and a window whose name the reference lacks and the RUN makes (here the 3-2, a
// shift the reference does not make) against the reference's worst window over any of its events (the ruling of 29 Nov
// 00:39). This case holds that in the default tier: with the judge forced back to the whole-run bound, it fails (the
// lead's edit of 28 Nov 21:23, shown red; the commit says so). The figures are asserted against the reference's own
// windows, played and judged here, not against constants.

#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <map>
#include <string>

using namespace combo;

TEST_CASE("the judge is per event: a named event against the reference's own worst there, a name the run makes against its worst",
          "[fast][fast-3][combo]")
{
    // the turbo six's pull with boost and voices: its windows include the 3-2 downshift, an event the turbo six's
    // reference (the generator's build, every switch off) does not have on its pull; and its named events' bounds differ
    // from the whole run's
    const std::string build = "turbo-six";
    const Kind kind = Kind::Pull;
    std::uint32_t mask = 0;
    for (std::size_t k = 0; k < switches().size(); ++k)
        if (switches()[k].path == "boost.model" || switches()[k].path == "voices.model")
            mask |= 1u << k;

    // the reference's own windows, played here at 293.15 K (the default tier's reference is that one copy)
    std::map<std::string, double> worst;
    {
        Times t0;
        const tee::test::Run r0 = referenceScenario(kind, build, t0).run(t0.end);
        const double from = t0.started + 0.5, to = t0.off > 0.0 ? t0.off : t0.end;
        const double step = std::max(r0.left().during(from, to).largestStep(), r0.right().during(from, to).largestStep());
        for (const auto& w : judge(r0, t0, archetype(build), true, step, -1.0).windows)
            if (w.excess >= 0.0 && (!worst.count(w.event) || w.excess > worst[w.event]))
                worst[w.event] = w.excess;
    }
    REQUIRE_FALSE(worst.empty());
    REQUIRE(worst.count("shift 3-2") == 0);   // the reference has no 3-2 on this pull

    const ReferenceBound& ref = referenceBound(build, kind);
    CHECK(ref.byName == worst);   // the bound's per-name figures are the reference's own, to the bit

    Times tm;
    const tee::test::Run r = scenario(kind, build, mask, tm).run(tm.end);
    const Verdict v = judge(r, tm, archetype(build), true, ref);
    double worstAny = 0.0;
    for (const auto& [e, x] : worst)
        worstAny = std::max(worstAny, x);
    int byEvent = 0, byAny = 0, differ = 0;
    for (const auto& w : v.windows)
    {
        if (w.excess < 0.0)
            continue;   // no firing period: the step decides there
        INFO(w.event << " at " << w.at << " s: excess " << w.excess << ", bound " << w.bound << " by " << w.basis);
        if (const auto it = worst.find(w.event); it != worst.end())
        {
            CHECK(w.basis == "event");
            CHECK(w.bound == 2.0 * it->second);
            ++byEvent;
            if (w.bound != v.excessBound)
                ++differ;
        }
        else
        {
            CHECK_FALSE(scriptMade(w.event));   // the 3-2: the run's, not the script's
            CHECK(w.basis == "any event");
            CHECK(w.bound == 2.0 * worstAny);
            ++byAny;
        }
    }
    CHECK(byEvent >= 3);
    CHECK(byAny >= 1);     // the 3-2
    CHECK(differ >= 1);    // the per-event bound is not the whole run's somewhere: the case can tell them apart
}
