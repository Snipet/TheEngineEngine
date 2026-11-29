// The silent records' tally (the lead's ruling, 28 Nov 21:26; pinned at the lead's ask, 21:59): report() counts, per
// record of Known.h that applies to a row, whether one of the row's failures is held by it. Played on made verdicts, so it
// plays nothing: a row that has a record, with no failures (every record silent), then with one failure its record holds
// (exactly one fewer). It fails if report() counts every record as held, or none.

#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <string>

using namespace combo;

TEST_CASE("the silent Known.h records are counted: none held with no failure, one fewer with a failure its record holds",
          "[fast][fast-1][combo]")
{
    // a row with several records of its own (X-055, the flat-plane V8 as built on the pull: its limiter and its 1-2), so a
    // failure one record holds leaves the others silent
    const std::string c = "as built", build = "flat-plane-v8-39-twin-turbo", scenario = "pull";
    const auto records = knownRecords(c, build, scenario);
    REQUIRE(records.size() >= 2);
    const Known* limiter = nullptr;
    int limiterRecords = 0;
    for (const Known* k : records)
        if (k->event != nullptr && std::string(k->event) == "limiter" && std::string(k->check) == "click")
        {
            limiter = k;
            ++limiterRecords;
        }
    REQUIRE(limiter != nullptr);
    REQUIRE(limiterRecords == 1);
    // known() and the tally read the same records
    CHECK(known(c, build, scenario, "click", "limiter") == limiter);

    // no failures: every record that applies is silent
    resetSilentKnown();
    {
        Verdict none;
        none.referenceScript = scenarioScript(scenario);   // a made verdict names its script (report() checks it)
        report(none, c, build, scenario);
    }
    const int played = playedKnown(), silentNone = silentKnown();
    CHECK(played == static_cast<int>(records.size()));
    CHECK(played > 0);
    CHECK(silentNone == played);

    // one failure the limiter's record holds (and no other record of the row): exactly one fewer silent
    resetSilentKnown();
    {
        Verdict one;
        one.referenceScript = scenarioScript(scenario);
        one.failures.push_back({"click", "limiter: a made failure for the tally's pin, at 9.000 s", "limiter"});
        report(one, c, build, scenario);
    }
    CHECK(playedKnown() == played);
    CHECK(silentKnown() == played - 1);
    resetSilentKnown();
}
