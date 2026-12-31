// The judge's bound rules (the lead's rulings, 29 Nov 00:01 and 00:39), held in the default tier on made figures:
// nothing is played. Each fails under the one-line edit that undoes it (the commit gives file:line for each).
//   - the form: max(twice the lowest of the reference's copies, their highest);
//   - the fallback by the kind of event: by name; by time for an event the script makes; the reference's worst
//     event window for one the run makes; the whole run only for a reference with no events;
//   - every scenario a case reports names the script its reference must play, and a reference of another script does
//     not fit;
//   - a record that names a shift event holds a click there under either click name;
//   - a targeted case's reference has every reference's copies: five nudges, its own timeline, pops for a bang (the
//     lead's ruling, 29 Nov 02:55).

#include "Combo.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <set>
#include <string>
#include <vector>

using namespace combo;

TEST_CASE("the bound's form: twice the lowest copy, raised to the highest copy, so the reference passes its own bound",
          "[fast][fast-1][combo]")
{
    // a made set of five copies, one of them over twice the lowest
    const std::vector<double> copies{1.00, 1.20, 2.50, 1.10, 1.30};
    const double lowest = *std::min_element(copies.begin(), copies.end());
    const double highest = *std::max_element(copies.begin(), copies.end());
    REQUIRE(highest > 2.0 * lowest);
    const double b = copyBound(lowest, highest);
    CHECK(b == 2.50);
    for (double x : copies)
        CHECK(x <= b);   // every copy of the reference passes its own bound
    // where no copy is over twice the lowest, it is twice the lowest, as before
    CHECK(copyBound(1.0, 1.8) == 2.0);
    CHECK(copyBound(-1.0, 3.0) == -1.0);   // no period in any copy: no bound
}

TEST_CASE("the fallback by the kind of event: by name, by time for the script's, the worst event for the run's",
          "[fast][fast-1][combo]")
{
    ReferenceBound rb;
    rb.whole = 1.2;
    rb.wholeHigh = 1.4;
    rb.byName = {{"shift 1-2", 1.0}, {"the rest", 1.5}};
    rb.byNameHigh = {{"shift 1-2", 2.5}, {"the rest", 1.6}};
    rb.byTime = [](double, double) { return 0.8; };
    rb.byTimeHigh = [](double, double) { return 1.7; };

    // the reference has the name: by name, in the max form (twice 1.0, raised to 2.5)
    const WindowBound named = windowBound(rb, "shift 1-2", 3.0, 3.6);
    CHECK(named.basis == "event");
    CHECK(named.bound == 2.5);
    // a name the reference lacks, made by the SCRIPT at its own time: by time, in the max form (twice 0.8, raised to 1.7)
    for (const char* e : {"lift", "flip", "start"})
    {
        INFO(e);
        CHECK(scriptMade(e));
        const WindowBound w = windowBound(rb, e, 5.0, 5.3);
        CHECK(w.basis == "time");
        CHECK(w.bound == 1.7);
    }
    // a name the reference lacks, made by the RUN: the reference's worst event window (the rest's, max(3.0, 1.6) = 3.0,
    // over the 1-2's 2.5), not the same span and not the whole run
    for (const char* e : {"limiter", "cut", "shift 2-0", "shift 3-2"})
    {
        INFO(e);
        CHECK_FALSE(scriptMade(e));
        const WindowBound w = windowBound(rb, e, 6.0, 6.3);
        CHECK(w.basis == "any event");
        CHECK(w.bound == 3.0);
    }
    // a reference with no events at all: its whole run, in the max form (twice 1.2 over 1.4)
    ReferenceBound none;
    none.whole = 1.2;
    none.wholeHigh = 1.4;
    const WindowBound whole = windowBound(none, "limiter", 6.0, 6.3);
    CHECK(whole.basis == "whole run");
    CHECK(whole.bound == 2.4);
}

TEST_CASE("every scenario a case reports names its reference's script, and a borrowed one does not fit",
          "[fast][fast-1][combo]")
{
    // every label the cases report (Report.cpp fails a row whose label is not in the table, in every tier)
    const char* labels[] = {"tour", "pull", "launch", "cold", "warm", "X-003", "flip", "dyno", "short-key", "step",
                            "boost-extras", "X-001", "X-007", "launch-control", "dog-box", "wet-traction-on",
                            "wet-traction-off", "wet-rolling-traction-on", "wet-rolling-traction-off", "limiter-0",
                            "limiter-1", "limiter-2", "limiter-3", "random", "corners", "soak", "load", "keyfields",
                            "idle"};
    for (const char* l : labels)
    {
        INFO(l);
        CHECK(scenarioScript(l) != nullptr);
    }
    CHECK(scenarioScript("a scenario nobody named") == nullptr);
    CHECK_FALSE(referenceFits("a scenario nobody named", ""));
    // a scenario of its own timeline fits its own reference and not the one it borrowed before 29 Nov
    CHECK(referenceFits("flip", "flip"));
    CHECK_FALSE(referenceFits("flip", "pull"));
    CHECK(referenceFits("dyno", "dyno"));
    CHECK_FALSE(referenceFits("dyno", "tour"));
    CHECK_FALSE(referenceFits("X-001", "tour"));
    CHECK_FALSE(referenceFits("short-key", "tour"));
    CHECK(referenceFits("pull", "pull"));
    CHECK_FALSE(referenceFits("pull", "tour"));
    CHECK(referenceFits("random", ""));   // no per-event reference given, as the table says
    // strict (the lead, 29 Nov 02:24): a real label with no reference does not fit, so a new case under it cannot
    // pass with "excess n/a" unseen; the reference's own row says it is the reference, and fits its label
    CHECK_FALSE(referenceFits("pull", ""));
    CHECK_FALSE(referenceFits("flip", ""));
    CHECK_FALSE(referenceFits("dog-box", ""));
    CHECK(referenceFits("pull", kReferenceItself));
    CHECK(referenceFits("tour", kReferenceItself));
    CHECK_FALSE(referenceFits("a scenario nobody named", kReferenceItself));
}

TEST_CASE("a record that names a shift event holds a click there under either click name",
          "[fast][fast-1][combo]")
{
    const Known atShift{"X-999", "2026-11-29", "a made record", "a+b", "v8", "pull", "click", "made", "shift 2-3"};
    const Known atShiftCut{"X-999", "2026-11-29", "a made record", "a+b", "v8", "pull", "click-shift-cut", "made", "shift 2-3"};
    const Known atLimiter{"X-999", "2026-11-29", "a made record", "a+b", "v8", "pull", "click", "made", "limiter"};
    const Known anyEvent{"X-999", "2026-11-29", "a made record", "a+b", "v8", "pull", "click", "made", nullptr};
    const Failure click{"click", "made", "shift 2-3"};
    const Failure cut{"click-shift-cut", "made", "shift 2-3"};
    CHECK(knownHolds(atShift, click));
    CHECK(knownHolds(atShift, cut));        // the other name of the same finding
    CHECK(knownHolds(atShiftCut, click));
    CHECK(knownHolds(atShiftCut, cut));
    // not beyond a shift event, nor for a record that names no event, nor another check
    CHECK_FALSE(knownHolds(atLimiter, Failure{"click-shift-cut", "made", "limiter"}));
    CHECK_FALSE(knownHolds(anyEvent, cut));
    CHECK_FALSE(knownHolds(atShift, Failure{"dc", "made", "shift 2-3"}));
    CHECK_FALSE(knownHolds(atShift, Failure{"click", "made", "shift 3-2"}));
}

TEST_CASE("a targeted case's reference has the copies every reference has: its nudges, its own timeline, pops for a bang",
          "[fast][fast-1][combo]")
{
    // the lead's ruling, 29 Nov 02:55: one construction for every reference. The copies' nudges, then what a targets
    // baseline's copy writes, read from its timeline (nothing is played)
    const std::vector<double> nightly = referenceNudges(true), single = referenceNudges(false);
    // (X, 23 Dec: 80 copies 0.005 K apart, 0 first, their span +-0.2 K)
    // (a reference outside the 12 combination ones: kOtherReferenceCopies, 0.005 K apart, 0 first)
    REQUIRE(nightly.size() == static_cast<std::size_t>(kOtherReferenceCopies));
    CHECK(nightly[0] == 0.0);
    CHECK(nightly[1] == -kNudgeStep);
    CHECK(nightly[2] == kNudgeStep);
    CHECK(std::abs(nightly.back()) == Catch::Approx(0.05));
    CHECK(single == std::vector<double>{0.0});
    Times times;
    times.end = 9.0;
    times.driveFrom = 3.3;
    const auto off = [] {
        tee::test::Scenario s;
        s.at(0.0).spec("ecu.model", 0).spec("env.temperature", 293.15);
        s.at(3.0).shiftUp();
        return s;
    };
    // the value a timeline leaves at time 0 for a Spec field (the last write wins), -1: none
    const auto at0 = [](const tee::test::Scenario& s, const std::string& field) {
        double v = -1.0;
        for (const tee::TimelineEvent& e : s.timeline().events)
            if (e.time == 0.0 && e.kind == tee::TimelineEvent::Kind::Spec && e.name == field)
                v = e.value;
        return v;
    };
    for (const bool pops : {false, true})
        for (const double dT : nightly)
        {
            INFO("pops " << pops << ", dT " << dT);
            Times got;
            const tee::test::Scenario s = baselineCopy(off, times, pops)(dT, got);
            CHECK(at0(s, "env.temperature") == Catch::Approx(293.15));   // a copy is a seed, not a nudge (30 Dec)
            CHECK(at0(s, "ecu.pops") == (pops ? 0.3 : -1.0));
            CHECK(at0(s, "ecu.model") == 0.0);   // the switches under test stay off
            CHECK(got.end == times.end);
            CHECK(got.driveFrom == times.driveFrom);
        }
    // each copy its own stream, copy 0 the program's own; and a row's copy k and its reference's copy k one seed
    std::set<unsigned> seeds;
    for (const double dT : nightly)
        seeds.insert(copySeed(dT));
    CHECK(copySeed(0.0) == 0u);
    CHECK(seeds.size() == nightly.size());
    CHECK(copySeed(0.03) == copySeed(6 * kNudgeStep));
    CHECK(copySeed(-0.2) != 0u);
}

// A copy is the played engine at another moment (kCopyKind 2, the lead's ruling, 30 Dec 17:24): copy 0 played twice is
// the same to the sample; a copy seeded after the first block is not (its draws differ), and nor is an engine off the
// line (its seed at load)
TEST_CASE("the judge's copies are draws of their own", "[fast][fast-1][combo]")
{
    const auto play = [](unsigned after, unsigned load) {
        Times tm;
        tee::test::Scenario sc = scenario(Kind::Tour, "v8", 0u, tm);
        sc.seedAfterFirst(after).seed(load);
        return sc.run(4.0);
    };
    const auto same = [](const tee::test::Run& a, const tee::test::Run& b) {
        const auto x = a.left().samples(), y = b.left().samples();
        if (x.size() != y.size())
            return false;
        for (std::size_t i = 0; i < x.size(); ++i)
            if (x[i] != y[i])
                return false;
        return true;
    };
    const tee::test::Run a = play(0u, 0u), b = play(0u, 0u), c = play(copySeed(kNudgeStep), 0u),
                         d = play(0u, copySeed(kNudgeStep));
    REQUIRE(a.ok());
    CHECK(same(a, b));
    CHECK_FALSE(same(a, c));
    CHECK_FALSE(same(a, d));
    CHECK(kCopyKind == 2);
    CHECK(afterSeed(kNudgeStep) == copySeed(kNudgeStep));
    CHECK(loadSeed(kNudgeStep) == 0u);
}

// The third stage is read by the count the row has (VER-S, 30 Dec 23:56): an event read after an EARLIER event took the
// row to 40 copies is judged at the 14th and 27th of 40; read at the 4th and 12th (the stage meant for 15) the same
// figures said "under" for a median of 1.10 (this case is red without the mend)
TEST_CASE("the third stage's interval is read by the row's count of copies", "[fast][fast-1][combo]")
{
    // twelve low copies and 28 over the bound: the median about 1.10; the old read (the 4th and 12th) is 0.83 to 0.91,
    // "under"; by the count (the 14th and 27th) it is 1.035 to 1.100, red
    std::vector<double> forty, fifteen;
    for (int i = 0; i < 12; ++i)
        forty.push_back(0.80 + 0.01 * i);
    for (int j = 0; j < 28; ++j)
        forty.push_back(1.03 + 0.005 * j);
    for (int i = 0; i < 15; ++i)
        fifteen.push_back(0.90 + 0.02 * i);
    CHECK(forty[11] < 1.0);   // the old read's "hi": under 1, so the old code said under and stopped
    CHECK(copyInterval(forty) == std::pair<double, double>{forty[13], forty[26]});
    CHECK(copyInterval(fifteen) == std::pair<double, double>{fifteen[3], fifteen[11]});
    CHECK(stageOf(forty, 0.02) == Stage::Red);          // 1.035 over 1.02: red
    CHECK(stageOf(forty, 0.065) == Stage::Undecided);   // 1.035 under 1.065: NEAR at 40
    std::vector<double> low(40);
    for (int i = 0; i < 40; ++i)
        low[static_cast<std::size_t>(i)] = 0.50 + 0.005 * i;
    CHECK(stageOf(low, 0.02) == Stage::Under);
    CHECK(stageOf(std::vector<double>(5, 2.0), 0.02) == Stage::Undecided);   // under 15: no word
}

// The copies are draws, and a fault in any of them is red (VER-S, 30 Dec 23:56: both were silent)
TEST_CASE("copies all copy 0 fail, and a fault in any copy is named", "[fast][fast-1][combo]")
{
    Verdict a, b;
    a.windows.push_back({});
    a.windows.back().event = "cut";
    a.windows.back().excess = 1.20;
    b = a;
    CHECK_FALSE(copiesAreDraws({a, a, a, a, a}));
    b.windows.back().excess = 0.50;
    CHECK(copiesAreDraws({a, a, b, a, a}));
    Verdict nan = a;
    nan.failures.push_back({"finite", "a sample is not finite"});
    Verdict click = a;
    click.failures.push_back({"click", "a step", "cut"});
    CHECK(faultsInCopies({a, a, nan, click}).size() == 1);
    CHECK(faultsInCopies({nan, a}).empty());   // copy 0's own faults are the row's already
    CHECK(faultsInCopies({a, a, nan}).front().detail.find("copy 3 of 3") != std::string::npos);
    Verdict loud = a;
    loud.failures.push_back({"peak", "peak 1.4 over full scale"});
    CHECK(faultsInCopies({a, loud}).size() == 1);
    CHECK(faultsInCopies({a, loud}, false).empty());   // an engine off the line: its peak is a figure
    CHECK(faultsInCopies({a, nan}, false).size() == 1);
}

// A bimodal record's "4 or more of 15" is read on the first 15 copies (VER-S, 30 Dec 23:56): a row another event took to
// 40 is not read on 40 (this case is red with the loop's bound of 15 taken out)
TEST_CASE("a bimodal record's share is of the first 15 copies", "[fast][fast-1][combo]")
{
    Verdict under, over;
    under.windows.push_back({});
    under.windows.back().event = "cut";
    under.windows.back().excess = 0.5;
    under.windows.back().bound = 1.0;
    over = under;
    over.windows.back().excess = 1.5;
    std::vector<Verdict> copies;
    for (int i = 0; i < 15; ++i)
        copies.push_back(i < 3 ? over : under);   // 3 of the first 15 over: under kBimodalRed
    for (int i = 15; i < 40; ++i)
        copies.push_back(over);                   // the 25 after them all over: 28 of 40
    CHECK(bimodalShare(copies, "cut") == std::pair<int, int>{3, 15});
    CHECK(bimodalShare(copies, "cut").first < kBimodalRed);
    CHECK(bimodalShare(copies, "lift") == std::pair<int, int>{0, 0});
}

// The three rules held THROUGH judgeCopies, not only in their functions (VER-S, 31 Dec 01:01: with all three taken out of
// the judge itself every day case stayed green). A reference made by hand, the row forced into its copies.
namespace
{
    struct NightlyFor
    {
        bool was = nightlyCase();
        NightlyFor() { setNightlyCase(true); }
        ~NightlyFor() { setNightlyCase(was); }
    };
    ReferenceBound tinyBounds()
    {
        ReferenceBound rb;
        rb.step = 1.0;
        rb.whole = rb.wholeHigh = 0.01;
        for (const char* e : {"start", "the rest", "limiter", "cut", "lift"})
            rb.byName[e] = rb.byNameHigh[e] = 0.01;   // a bound of 0.02: every window over it
        rb.script = "tour";
        return rb;
    }
    ReferenceBound noBounds()
    {
        ReferenceBound rb;
        rb.step = 1e9;
        rb.script = "tour";
        return rb;
    }
    // the tour cut to 4 s (the start and its idle): a day case's copies within section 3's 30 s on the slowest runners
    tee::test::Scenario shortTour(double dT, Times& t, bool seeded = true)
    {
        tee::test::Scenario sc = scenario(Kind::Tour, "v8", 0u, t);
        if (seeded)
            sc.seedAfterFirst(afterSeed(dT));
        t.end = 4.0;
        t.idleTo = 3.8;
        t.revFrom = t.revTo = -1.0;
        t.off = -1.0;
        return sc;
    }
    bool hasFailure(const Verdict& v, const std::string& check, const std::string& text)
    {
        for (const Failure& f : v.failures)
            if (f.check == check && f.detail.find(text) != std::string::npos)
                return true;
        return false;
    }
} // namespace

TEST_CASE("the judge fails copies that are all copy 0", "[fast][fast-1][combo]")
{
    const NightlyFor nightly;
    const Verdict v = judgeCopies([](double dT, Times& t) { return shortTour(dT, t, false); },   // no seed
                                  archetype("v8"), true, noBounds(), true);
    CHECK(hasFailure(v, "copies", "not draws"));
}

TEST_CASE("the judge names a fault in a copy but the first", "[fast][fast-1][combo]")
{
    // no spec makes the simulator fault (its fields are clamped: a level of 1000 dB plays 0.86 of full scale), so the
    // fault is put into copy 3's verdict as it is judged (setCopyHook), and the case holds judgeCopies' wiring
    const NightlyFor nightly;
    setCopyHook([](std::size_t i, Verdict& c) {
        if (i == 2)
            c.failures.push_back({"guard", "a fault put in by the case"});
    });
    const Verdict v = judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, noBounds(), true);
    bool named = false;
    for (const Failure& f : v.failures)
        named = named || f.detail.find("[in copy 3 of") != std::string::npos;
    setCopyHook(nullptr);
    CHECK(named);
}

// A filed record's row plays its 40 copies at once (VER-S, 31 Dec 15:09): its record's figures are medians of 40, and
// a row stopped at 15 met them with a median of 15 (X-097 at +0.096 s: ROSE on 3.508 over 3.382). Without the record
// the same quiet row stops at its five
TEST_CASE("a filed record's row always plays 40 copies; the same row without one stops at five", "[nightly][combo]")
{
    const NightlyFor nightly;
    const auto play = [](const std::vector<std::pair<std::string, double>>& forty) {
        return judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, noBounds(), true, {},
                           {}, forty);
    };
    CHECK(play({}).copiesTaken == 5);
    CHECK(play({{"start", 0.0}}).copiesTaken == 40);
    // and the night's rows name their records' events (X-097's row: boost.model+fuel.model+car.model / turbo-six-mild)
    CHECK(filedEventsFor("boost.model+fuel.model+car.model", "turbo-six-mild", "pull") ==
          std::vector<std::pair<std::string, double>>{{"lift", 2.438}});   // a watch: its red ceiling
    CHECK(filedEventsFor("boost.model+fuel.model", "turbo-six-mild", "pull").empty());
}

TEST_CASE("the judge takes an event over its bound through its third stage to red", "[nightly][combo]")   // 15 copies: the night (its rule by day: stageOf's case)
{
    const NightlyFor nightly;
    const Verdict v = judgeCopies(
        [](double dT, Times& t) {
            tee::test::Scenario sc = scenario(Kind::Tour, "v8", 0u, t);
            sc.seedAfterFirst(afterSeed(dT));
            return sc;
        },
        archetype("v8"), true, tinyBounds(), true);
    bool red = false;
    for (const Failure& f : v.failures)
        red = red || f.detail.find("over its bound over 15 copies") != std::string::npos ||
              f.detail.find("over its bound over 40 copies") != std::string::npos;
    CHECK(red);
    CHECK(v.copiesTaken >= 15);
}

// VER-S's fault through the whole judge (31 Dec 01:01): "start" straddles its bound, so the row goes to 40 copies; "the
// rest", read after it, has its first 12 copies at 0.8 of its bound and the other 28 at 1.1: by the count it has (the
// 14th and 27th of 40) it is red; read at the places for 15 (the 4th and 12th) it said "under". The figures are set on
// each copy's verdict as it is judged (setCopyHook). Red with the read by count taken out of judgeCopies.
TEST_CASE("the judge reads an event after the copies have grown by the count they have", "[nightly][combo]")   // 40 copies: the night (by day: stageOf's case)
{
    const NightlyFor nightly;
    setCopyHook([](std::size_t i, Verdict& c) {
        for (Verdict::Window& w : c.windows)
        {
            if (w.bound <= 0.0)
                continue;
            if (w.event == "start")
                w.excess = w.bound * (i % 2 == 0 ? 0.97 : 1.03);   // straddles 1 at 15 and at 40: NEAR
            else if (w.event == "the rest")
                w.excess = w.bound * (i < 12 ? 0.80 : 1.10);
        }
    });
    const Verdict v = judgeCopies(
        [](double dT, Times& t) {
            tee::test::Scenario sc = scenario(Kind::Tour, "v8", 0u, t);
            sc.seedAfterFirst(afterSeed(dT));
            return sc;
        },
        archetype("v8"), true, tinyBounds(), true);
    setCopyHook(nullptr);
    bool restRed = false, startNear = false;
    for (const Failure& f : v.failures)
        restRed = restRed || (f.event == "the rest" && f.detail.find("over its bound over 40 copies") != std::string::npos);
    for (const Verdict::Near& nr : v.nearRows)
        startNear = startNear || nr.event == "start";
    CHECK(v.copiesTaken == 40);
    CHECK(startNear);
    CHECK(restRed);
}

// A clipped block on an engine of the line is a fault (the lead's ruling, 31 Dec 01:36): the host's guard clamps a sample
// beyond full scale to 1.0, so the audio never shows it; the judge reads the host's count
TEST_CASE("a clipped block is a fault on an engine of the line and a figure off it", "[fast][fast-1][combo]")
{
    Verdict v;
    v.clippedBlocks = 3;
    clipFault(v);
    clipFault(v);   // once
    REQUIRE(v.failures.size() == 1);
    CHECK(v.failures.front().check == "clip");
    CHECK(v.failures.front().detail.find("3 blocks") != std::string::npos);
    Verdict quiet;
    clipFault(quiet);
    CHECK(quiet.failures.empty());
    CHECK(faultsInCopies({quiet, v}).size() == 1);
    CHECK(faultsInCopies({quiet, v}, false).empty());   // off the line: its loudness, a figure
}

TEST_CASE("the judge reads a clipped block in copy 0 and in copy 3", "[fast][fast-1][combo]")
{
    const NightlyFor nightly;
    setCopyHook([](std::size_t i, Verdict& c) {
        if (i == 0 || i == 2)
            c.clippedBlocks = 2;   // as the host would count them
    });
    const Verdict v = judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, noBounds(), true);
    setCopyHook(nullptr);
    bool row = false, copy3 = false;
    for (const Failure& f : v.failures)
    {
        row = row || (f.check == "clip" && f.detail.find("[in copy") == std::string::npos);
        copy3 = copy3 || (f.check == "clip" && f.detail.find("[in copy 3 of") != std::string::npos);
    }
    CHECK(row);
    CHECK(copy3);
}
