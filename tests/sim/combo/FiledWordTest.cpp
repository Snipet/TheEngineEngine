// tests/sim/combo/FiledWordTest.cpp: what a filed record does for a row (filedWord; the lead's rulings, 31 Dec 16:09 and
// 18:48). A "watch" (X-097 under the timing nudge) is a note and a watch, not a gate: it never holds a click, so a row
// its copies judge red is red by its own judging; on a row that passes it is said every night, and it is RED when its
// median over 40 grows over its red ceiling (2.438, set by the law) and the 80 pooled with fresh draws are over it too. A click's
// record holds and rises as before. Verdicts made by hand, as the judge leaves them.
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <string>
#include <vector>

using namespace combo;

namespace
{
    // X-097's row as the judge leaves it over 40 copies: the lift's worst window against `bound`, the median over the
    // copies `median` (in excess), and the copies' figures with copy 0 first
    Verdict row(double bound, double median, double copy0)
    {
        Verdict v;
        v.copiesTaken = 40;
        Verdict::Window w;
        w.event = "lift";
        w.bound = bound;
        w.excess = copy0;
        v.windows.push_back(w);
        v.medianExcess["lift"] = median;
        std::vector<double> xs{copy0};
        for (int i = 1; i < 40; ++i)
            xs.push_back(median * (0.7 + 0.6 * i / 39.0));
        v.copiesExcess["lift"] = xs;
        return v;
    }
    const std::string kRow = "boost.model+fuel.model+car.model";
} // namespace

TEST_CASE("a record whose ceiling is under the row's bound is a watch: silent on a green row's verdict, said", "[fast][fast-1][combo]")
{
    const Filed* r = filedFor(kRow, "turbo-six-mild", "pull", "lift");
    REQUIRE(r != nullptr);
    REQUIRE(std::string(r->id) == "X-097");
    REQUIRE(std::string(r->check) == "watch");
    REQUIRE(r->ceiling == 2.438);   // its red ceiling: 1.24 x its median over 200 (1.966), set by the law, over the nudged bound 2.302
    // green by its copies (the measured night: median 2.030, copy 0 at 4.43): the record says, and holds nothing
    const Verdict green = row(2.302, 2.030, 4.43);
    CHECK(filedWord(green, kRow, "turbo-six-mild", "pull", "lift", false) == FiledWord::Said);
    // a median over the bound but under the red ceiling on a row that passes: said
    const Verdict higher = row(2.302, 2.25, 4.43);
    CHECK(filedWord(higher, kRow, "turbo-six-mild", "pull", "lift", false) == FiledWord::Said);
    // over the red ceiling at 40 (the lead, 18:48: a watch that cannot go red is a note): RED when the 80 pooled with
    // fresh draws are over it too; said when they are not, or when none were drawn
    Verdict grownGreen = row(2.302, 2.6, 4.43);
    CHECK(filedWord(grownGreen, kRow, "turbo-six-mild", "pull", "lift", false) == FiledWord::Said);
    grownGreen.watchPooled["lift"] = 2.55;
    CHECK(filedWord(grownGreen, kRow, "turbo-six-mild", "pull", "lift", false) == FiledWord::Rose);
    const std::vector<std::string> rose = filedSaid(grownGreen, kRow, "turbo-six-mild", "pull");
    REQUIRE(rose.size() == 1);
    CHECK(rose[0].find("filed X-097 ROSE (a watch's red ceiling)") == 0);
    // report() fails the night by the line's word, never by its text (VER-S, 20:57)
    const std::vector<FiledLine> lines = filedLines(grownGreen, kRow, "turbo-six-mild", "pull");
    REQUIRE(lines.size() == 1);
    CHECK(lines[0].word == FiledWord::Rose);
    grownGreen.watchPooled["lift"] = 2.3;
    CHECK(filedWord(grownGreen, kRow, "turbo-six-mild", "pull", "lift", false) == FiledWord::Said);
    CHECK(filedSaid(grownGreen, kRow, "turbo-six-mild", "pull")[0].find("not by the 80 pooled") != std::string::npos);
    // under the floor (1.19) and the bound: stale, said
    const Verdict cured = row(2.302, 0.9, 1.0);
    CHECK(filedWord(cured, kRow, "turbo-six-mild", "pull", "lift", false) == FiledWord::Stale);
}

TEST_CASE("a watch never holds a red: the click grown at the unmoved copy is red by the row's own judging", "[fast][fast-1][combo]")
{
    // the click grown: copy 0 at 6.0, the row red by its copies (median 2.6 over the bound 2.302): a watch holds
    // nothing, at any median, so the red is the row's own; and the tier without copies still holds it (no copies, no
    // judging of a rise)
    const Verdict grown = row(2.302, 2.6, 6.0);
    CHECK(filedWord(grown, kRow, "turbo-six-mild", "pull", "lift", true) == FiledWord::Watch);
    const Verdict lowRed = row(2.302, 2.1, 6.0);   // (a median under the ceiling: still not held)
    CHECK(filedWord(lowRed, kRow, "turbo-six-mild", "pull", "lift", true) == FiledWord::Watch);
    Verdict single = row(2.302, 2.6, 6.0);
    single.copiesTaken = 1;
    CHECK(filedWord(single, kRow, "turbo-six-mild", "pull", "lift", true) == FiledWord::Holds);
    // a record whose ceiling is over the bound is a gate as before (X-092: ceiling 3.33 over a cut's bound of about 2.7)
    const std::string x092 = "boost.model+exhaust.model+voices.model";
    REQUIRE(filedFor(x092, "turbo-six-mild", "tour", "cut") != nullptr);
    Verdict cut = row(2.72, 2.68, 3.5);
    cut.windows[0].event = "cut";
    cut.medianExcess = {{"cut", 2.68}};
    cut.copiesExcess = {{"cut", cut.copiesExcess["lift"]}};
    CHECK(filedWord(cut, x092, "turbo-six-mild", "tour", "cut", true) == FiledWord::Holds);
    cut.medianExcess["cut"] = 3.5;
    CHECK(filedWord(cut, x092, "turbo-six-mild", "tour", "cut", true) == FiledWord::Rose);
    // no record: none
    CHECK(filedWord(grown, "boost.model+fuel.model", "turbo-six-mild", "pull", "lift", true) == FiledWord::None);
}

// VER-S, 31 Dec 18:48: X-097's row is NEAR (its median 0.882 of the bound over 40), and the watch line was not printed
// on the night it was made for: a NEAR event is said with its copies over the bound and copy 0 like any other
TEST_CASE("a watch is said on its row's NEAR night too: its copies over the bound and copy 0", "[fast][fast-1][combo]")
{
    Verdict nearNight = row(2.302, 2.030, 4.43);
    Verdict::Near nr;
    nr.event = "lift";
    nr.median = 0.882;
    nr.copies = 40;
    nearNight.nearRows.push_back(nr);
    const std::vector<std::string> said = filedSaid(nearNight, kRow, "turbo-six-mild", "pull");
    REQUIRE(said.size() == 1);
    CHECK(said[0].find("filed X-097:") == 0);
    CHECK(said[0].find("NEAR,") != std::string::npos);
    CHECK(said[0].find("over its bound 2.302 in") != std::string::npos);
    CHECK(said[0].find("copy 0 at 4.430") != std::string::npos);
    CHECK(said[0].find("held, said") != std::string::npos);
    // a row that fails at the event by a click says nothing here (report() names it beside the red)
    Verdict red = row(2.302, 2.6, 6.0);
    red.failures.push_back({"click", "a click", "lift"});
    CHECK(filedSaid(red, kRow, "turbo-six-mild", "pull").empty());
}
