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
    const char* labels[] = {"tour", "pull", "launch", "cold", "X-003", "flip", "dyno", "short-key", "step",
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

TEST_CASE("a targeted case's reference has the copies every reference has: five nudges, its own timeline, pops for a bang",
          "[fast][fast-1][combo]")
{
    // the lead's ruling, 29 Nov 02:55: one construction for every reference. The copies' nudges, then what a targets
    // baseline's copy writes, read from its timeline (nothing is played)
    const std::vector<double> nightly = referenceNudges(true), single = referenceNudges(false);
    REQUIRE(nightly.size() == 5);
    CHECK(nightly == std::vector<double>{0.0, -0.07, -0.03, 0.03, 0.07});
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
            CHECK(at0(s, "env.temperature") == Catch::Approx(293.15 + dT));
            CHECK(at0(s, "ecu.pops") == (pops ? 0.3 : -1.0));
            CHECK(at0(s, "ecu.model") == 0.0);   // the switches under test stay off
            CHECK(got.end == times.end);
            CHECK(got.driveFrom == times.driveFrom);
        }
}
