// tests/sim/combo/HeldTest.cpp: x-known-ceiling (the lead's rulings, 31 Dec 08:56 and 08:59). A row whose median stands
// at 0.97 of its bound or over is a finding held by name (Held.h, made by make-held.py from a list-mode night), red only
// when a night's 14th of 40 is over its listed 27th; every red is confirmed by kConfirmCopies fresh draws pooled to 80
// (against its reference drawn at kSteadyFamilies x its copies, or a held row's listed 27th) before it counts; the list
// mode takes every candidate to kListCopies copies in seed families, never past +-0.2 K. The figures are set on each
// copy's verdict as it is judged (setCopyHook: a fresh draw is copy 100 and on), against references made by hand.
#include "Combo.h"

#include <catch2/catch_test_macros.hpp>

#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace combo;

namespace
{
    struct NightlyFor
    {
        bool was = nightlyCase();
        NightlyFor() { setNightlyCase(true); }
        ~NightlyFor() { setNightlyCase(was); }
    };
    struct ListModeFor
    {
        bool was = listMode();
        ListModeFor() { setListMode(true); }
        ~ListModeFor() { setListMode(was); }
    };
    // FAKE COPIES (v5: the lead's ruling, 31 Dec 20:23: the day's cases of the judge's laws in seconds, the same laws over
    // real runs by night): in their scope the short tour is a build that does not load (a run of no samples, some ms)
    // and every copy's verdict is made by hand: the short tour's one window, "start", against the hand-made bound 0.02,
    // with its click, as a real short tour gives it against tinyBounds; the hook then sets its figure. The judge's own
    // wiring (its stages, the confirming draws, the second line, the held rows, the gap test) runs as it does by night
    bool gFakeCopies = false;
    struct FakeCopies
    {
        bool was = gFakeCopies;
        FakeCopies() { gFakeCopies = true; }
        ~FakeCopies() { gFakeCopies = was; }
    };
    struct RealCopies   // (inside a FakeCopies scope: a reference is drawn from real runs: ownReference requires them)
    {
        bool was = gFakeCopies;
        RealCopies() { gFakeCopies = false; }
        ~RealCopies() { gFakeCopies = was; }
    };
    void fakeVerdict(Verdict& c)
    {
        if (!gFakeCopies)
            return;
        Verdict::Window w;
        w.event = "start";
        w.bound = 0.02;
        w.excess = 0.02;
        w.at = 1.0;
        w.basis = "event";
        c.windows = {w};
        c.failures = {{"click", "a click (a fake copy)", "start"}};
        c.dcMax = 0.0;
    }
    // every copy hook of this file: a fake copy's verdict made first (in a FakeCopies scope), then the case's figures
    void hook(std::function<void(std::size_t, Verdict&)> f)
    {
        setCopyHook([f](std::size_t i, Verdict& c) {
            fakeVerdict(c);
            f(i, c);
        });
    }
    // a bound of 0.02 at every event the short tour makes (every window over it: the hook sets the figures)
    ReferenceBound tinyBounds()
    {
        ReferenceBound rb;
        rb.step = 1.0;
        rb.whole = rb.wholeHigh = 0.01;
        for (const char* e : {"start", "start"})
            rb.byName[e] = rb.byNameHigh[e] = 0.01;
        rb.script = "tour";
        rb.copiesDrawn = 80;
        return rb;
    }
    // the same with a steady reference whose bound at "start" is `factor` x the night's
    ReferenceBound withSteady(double factor)
    {
        ReferenceBound rb = tinyBounds();
        rb.steady = [factor]() -> const ReferenceBound& {
            static std::map<double, ReferenceBound> made;
            ReferenceBound& s = made[factor];
            s = tinyBounds();
            s.byName["start"] = s.byNameHigh["start"] = 0.01 * factor;
            s.copiesDrawn = 317;
            return s;
        };
        return rb;
    }
    // the tour cut to 4 s (the start and its idle)
    tee::test::Scenario shortTour(double dT, Times& t)
    {
        tee::test::Scenario sc = scenario(Kind::Tour, gFakeCopies ? "no-such-build" : "v8", 0u, t);   // (a fake copy: a build that does not load)
        sc.seedAfterFirst(afterSeed(dT));
        t.end = 4.0;
        t.idleTo = 3.8;
        t.revFrom = t.revTo = -1.0;
        t.off = -1.0;
        return sc;
    }
    // "start" (the short tour's one event) at `ratio` of its bound in every copy and `freshRatio` in every fresh draw
    // (copy 100 and on), a step of 1e-5 a copy so the copies are draws (copiesAreDraws); every other window at 0.5
    void startAt(double ratio, double freshRatio = -1.0)
    {
        hook([ratio, freshRatio](std::size_t i, Verdict& c) {
            const double at = i >= 100 && freshRatio > 0.0 ? freshRatio : ratio;
            for (Verdict::Window& w : c.windows)
                if (w.bound > 0.0)
                    w.excess = w.bound * (w.event == "start" ? at + 1e-5 * static_cast<double>(i % 100) : 0.5);
        });
    }
    // a held row at the short tour's start: its listed 14th, median and 27th of 40 in excess (the bound is 0.02)
    HeldRow heldStart()
    {
        return {"H-test", "v8 / tour", "", "v8", "tour", "start", 0.0190, 0.0196, 0.0200, 0.98, 80};
    }
    bool redAt(const Verdict& v, const std::string& event, const std::string& text)
    {
        for (const Failure& f : v.failures)
            if (f.event == event && f.detail.find(text) != std::string::npos)
                return true;
        return false;
    }
} // namespace

TEST_CASE("a copy's seed family is another draw at the same temperature, under 2^31; the night's own seeds are unchanged",
          "[fast][fast-1][combo]")
{
    CHECK(copySeed(0.0) == 0u);
    CHECK(copySeed(kNudgeStep) == 1u + 1000003u * 1001u);   // the night's own (v4's), unchanged
    std::set<unsigned> seen;
    for (int fam = 0; fam < kSteadyFamilies; ++fam)
    {
        const SeedFamilyScope family(fam);
        for (int k = -40; k <= 40; ++k)
        {
            if (fam == 0 && k == 0)
                continue;
            const unsigned s = copySeed(k * kNudgeStep);
            CHECK(s > 0u);
            CHECK(s < 2147483648u);   // noise.rs's seed is an int (the control's lesson of 31 Dec)
            CHECK(seen.insert(s).second);
        }
    }
    CHECK(copySeed(kNudgeStep) == 1u + 1000003u * 1001u);   // the scope gives the family back
}

TEST_CASE("the held list: every row's card has a cause and an owner, its interval in order, at 0.97 or over, none twice",
          "[fast][fast-1][combo]")
{
    CHECK(heldListFaults().empty());   // Held.h as made
    const HeldRow good{"H-1", "turbo-six-mild / pull", "boost.model", "turbo-six-mild", "pull", "shift 3-2", 2.8, 3.0, 3.2,
                       1.02, 80};
    HeldRow noCard = good, disorder = good, under = good, few = good;
    noCard.card = "no such card";
    disorder.low = 3.1;
    under.ratio = 0.95;
    few.copies = 40;
    const auto faults = [](std::vector<HeldRow> held) { return heldListFaults(std::span<const HeldRow>(held)); };
    // (no card in Cards.h as made: so the good row's card is missing too, and that is its one fault)
    const std::size_t base = cardFor("turbo-six-mild / pull") != nullptr ? 0u : 1u;
    CHECK(faults({good}).size() == base);
    CHECK(faults({noCard}).size() == 1u);
    CHECK(faults({disorder}).size() == base + 1u);
    CHECK(faults({under}).size() == base + 1u);
    CHECK(faults({few}).size() == base + 1u);
    CHECK(faults({good, good}).size() == 2u * base + 1u);
}

// (fast-2 and fast-3: each of these three plays 160 to 320 runs of the short tour, 140 to 270 s on a shared 4-core
// machine, and fast-1 has a ctest limit of 900 s: VER-S, 31 Dec 11:57)
namespace
{
    // a red is confirmed by 40 fresh draws pooled to 80 against its steady reference: unconfirmed it is NEAR: by day over fake copies, by night over real runs
    void case0()
    {
        const NightlyFor nightly;
        const auto play = [](const ReferenceBound& ref) {
            return judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, ref, true);
        };
        // every draw at 1.10, fresh ones too, the steady bound the night's: red, confirmed
        startAt(1.10);
        const Verdict red = play(withSteady(1.0));
        // the steady bound 1.2 x the night's: the 80 read 0.917 of it: NEAR
        const Verdict steadier = play(withSteady(1.2));
        // the row's 40 at 1.10 and its fresh 40 at 0.90: the 31st of the 80 pooled is 0.90: NEAR (the night's 40 were lucky)
        startAt(1.10, 0.90);
        const Verdict lucky = play(withSteady(1.0));
        // no steady reference (made by hand without one): red, and said
        startAt(1.10);
        const Verdict bare = play(tinyBounds());
        setCopyHook(nullptr);
        CHECK(redAt(red, "start", "confirmed: the 80 pooled with 40 fresh draws, against its steady reference (317 copies, by its own bound)"));
        const auto nearNoted = [](const Verdict& v) {
            for (const Verdict::Near& nr : v.nearRows)
                if (nr.event == "start" && nr.note.find("not confirmed: the 80 pooled with 40 fresh draws") != std::string::npos)
                    return true;
            return false;
        };
        CHECK_FALSE(redAt(steadier, "start", ""));
        CHECK(nearNoted(steadier));
        CHECK_FALSE(redAt(lucky, "start", ""));
        CHECK(nearNoted(lucky));
        CHECK(redAt(bare, "start", "no steady reference to confirm it"));
    }
} // namespace
TEST_CASE("a red is confirmed by 40 fresh draws pooled to 80 against its steady reference: unconfirmed it is NEAR", "[fast][fast-2][combo]")
{
    const FakeCopies fake;
    case0();
}
TEST_CASE("a red is confirmed by 40 fresh draws pooled to 80 against its steady reference: unconfirmed it is NEAR, over real runs", "[nightly][combo]")
{
    case0();
}

// A held row by its own interval (the lead's ruling, 08:56 (C)): red only when tonight's 14th of 40 is over its listed
// 27th, and that confirmed by the 31st of the 80 pooled with fresh draws; under it, held; under 0.90 of its bound, said
namespace
{
    // a held row is judged by its own listed interval: red when its 14th of 40 grows over the listed 27th, confirmed: by day over fake copies, by night over real runs
    void case1()
    {
        const NightlyFor nightly;
        const auto play = [] {
            return judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, withSteady(1.0), true,
                               {}, {heldStart()});
        };
        const auto word = [](const Verdict& v) { return v.heldRows.empty() ? std::string("(none)") : v.heldRows.front().word; };
        startAt(1.10);   // excess 0.022 over the listed 27th 0.0200, fresh too: red
        const Verdict grew = play();
        startAt(1.10, 0.90);   // fresh at 0.018: the 31st of 80 is 0.018: not confirmed, NEAR
        const Verdict lucky = play();
        startAt(0.97);   // 0.0194: under the listed 27th, though over 0.90 of the bound: held
        const Verdict held = play();
        startAt(0.85);   // 0.017: under 0.90 of its bound: back under, said
        const Verdict under = play();
        setCopyHook(nullptr);
        CHECK(word(grew) == "red");
        CHECK(redAt(grew, "start", "held H-test: its 14th of 40 0.022 over the listed night's 27th 0.020"));
        CHECK(word(lucky) == "red, not confirmed");
        CHECK_FALSE(redAt(lucky, "start", ""));
        CHECK(word(held) == "held");
        CHECK_FALSE(redAt(held, "start", ""));   // over its bound by v4's stage, held by name: not red
        CHECK(word(under) == "back under 0.90 of its bound");
        CHECK(grew.copiesTaken >= kHeldCopies);
    }
} // namespace
TEST_CASE("a held row is judged by its own listed interval: red when its 14th of 40 grows over the listed 27th, confirmed", "[fast][fast-3][combo]")
{
    const FakeCopies fake;
    case1();
}
TEST_CASE("a held row is judged by its own listed interval: red when its 14th of 40 grows over the listed 27th, confirmed, over real runs", "[nightly][combo]")
{
    case1();
}

TEST_CASE("the list mode takes a candidate to 80 copies in two seed families and lists it against its steady reference",
          "[nightly][combo]")   // 80 copies of a 4 s tour: the night (its parts by day: the seeds' case)
{
    const NightlyFor nightly;
    const ListModeFor list;
    // "start" set; each copy's own largest step (its dc level, its step: figures the hook leaves alone) kept, to show
    // whether the copies past the 40th are draws
    static std::vector<double> steps;
    steps.clear();
    hook([](std::size_t i, Verdict& c) {
        if (steps.size() <= i)
            steps.resize(i + 1, -1.0);
        steps[i] = c.stepMax + 1e3 * c.dcMax;
        for (Verdict::Window& w : c.windows)
            if (w.bound > 0.0)
                w.excess = w.bound * (w.event == "start" ? 1.10 + 1e-5 * static_cast<double>(i) : 0.5);
    });
    const Verdict v = judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true,
                                  withSteady(1.1), true);
    setCopyHook(nullptr);
    const Verdict::Listed* rest = nullptr;   // (the start's line)
    for (const Verdict::Listed& l : v.listRows)
        if (l.event == "start")
            rest = &l;
    REQUIRE(rest != nullptr);
    CHECK(rest->copies == kListCopies);
    CHECK(rest->referenceCopies == 317);
    CHECK(rest->ratio40 > 0.99);   // 1.10 of the night's bound, 1.00 of the steady one
    CHECK(rest->ratio40 < 1.01);
    CHECK(rest->ratioAll > 0.99);
    CHECK(rest->ratioAll < 1.01);
    CHECK(rest->low40 <= rest->median40);
    CHECK(rest->median40 <= rest->high40);
    // the copies past the 40th are other draws at the same temperatures (family 1), not the first 40 again: copy 5 + j
    // and copy 40 + j share a temperature (playTo's j and j + 35), and their own figures differ
    CHECK(v.copiesTaken == kListCopies);
    // (a red's fresh draws are copies 100 and on: the first 80 are the row's own)
    REQUIRE(steps.size() >= static_cast<std::size_t>(kListCopies));
    for (std::size_t i = 0; i < static_cast<std::size_t>(kListCopies); ++i)
        REQUIRE(steps[i] >= 0.0);
    int same = 0;
    for (std::size_t j = 0; j < 35; ++j)
        same += steps[5 + j] == steps[40 + j] ? 1 : 0;
    CHECK(same < 5);
}

// VER-S's two faults of 31 Dec 11:12, both of the kind that hides. (1) A held row's red is a check of its own, "held",
// which no older record holds: as a "click" X-043 (intake+exhaust+car / turbo-six / tour, click, any event) took a held
// row grown to three times its interval as known. (2) A fault in a confirming draw is red, as a fault in any copy is.
namespace
{
    // a held row's red is its own check, held by no older record; a fault in a confirming draw is red: by day over fake copies, by night over real runs
    void case2()
    {
        // (1) the record holds a click at any event of its row, and never a held row's red
        CHECK(known("intake.model+exhaust.model+car.model", "turbo-six", "tour", "click", "start") != nullptr);
        CHECK(known("intake.model+exhaust.model+car.model", "turbo-six", "tour", "held", "start") == nullptr);
        // and no record of any check, "*" among them
        const Known any{"X-any", "2026-12-31", "a case's", "*", "*", "*", "*", "every check"};
        CHECK(knownHolds(any, {"click", "", "start"}));
        CHECK_FALSE(knownHolds(any, {"held", "", "start"}));
        const NightlyFor nightly;
        startAt(1.10);
        const Verdict grew = judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true,
                                         withSteady(1.0), true, {}, {heldStart()});
        bool heldCheck = false;
        for (const Failure& f : grew.failures)
            heldCheck = heldCheck || (f.check == "held" && f.event == "start");
        CHECK(heldCheck);
        // (2) a confirming draw (copy 102: the third fresh one) that is not finite
        hook([](std::size_t i, Verdict& c) {
            for (Verdict::Window& w : c.windows)
                if (w.bound > 0.0)
                    w.excess = w.bound * (w.event == "start" ? 1.10 + 1e-5 * static_cast<double>(i % 100) : 0.5);
            if (i == 102)
                c.failures.push_back({"finite", "a sample is not finite"});
        });
        const Verdict faulty = judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true,
                                           withSteady(1.0), true);
        setCopyHook(nullptr);
        bool named = false;
        for (const Failure& f : faulty.failures)
            named = named || (f.check == "finite" && f.detail.find("a confirming draw") != std::string::npos);
        CHECK(named);
    }
} // namespace
TEST_CASE("a held row's red is its own check, held by no older record; a fault in a confirming draw is red", "[fast][fast-3][combo]")
{
    const FakeCopies fake;
    case2();
}
TEST_CASE("a held row's red is its own check, held by no older record; a fault in a confirming draw is red, over real runs", "[nightly][combo]")
{
    case2();
}

// VER-S's (3) of 31 Dec 11:12: an event the steady reference does not name (judged by time, or by any event) was
// neither listed nor confirmed. Its factor is drawn by its basis: by name; else the worst event's; else the whole run's
TEST_CASE("the steady reference's factor is drawn by the event's basis: its own, any event's, the whole run's",
          "[fast][fast-1][combo]")
{
    ReferenceBound night, steady;
    night.byName = night.byNameHigh = {{"cut", 1.0}, {"limiter", 2.0}};
    steady.byName = steady.byNameHigh = {{"cut", 1.1}, {"limiter", 2.4}};
    night.whole = night.wholeHigh = 1.5;
    steady.whole = steady.wholeHigh = 1.8;
    CHECK(steadyBoundFactor(night, steady, "cut", "event") > 1.0999);   // its own: 2.2 / 2.0
    CHECK(steadyBoundFactor(night, steady, "cut", "event") < 1.1001);
    CHECK(steadyBoundFactor(night, steady, "flip", "any event") > 1.1999);   // the worst event's: 4.8 / 4.0
    CHECK(steadyBoundFactor(night, steady, "flip", "any event") < 1.2001);
    CHECK(steadyBoundFactor(night, steady, "lift", "event") > 1.1999);   // named by neither: the worst event's
    CHECK(steadyBoundFactor(night, steady, "flip", "time") > 1.1999);    // by time: the whole run's, 3.6 / 3.0
    CHECK(steadyBoundFactor(night, steady, "flip", "time") < 1.2001);
    ReferenceBound none;
    CHECK(steadyBoundFactor(none, steady, "cut", "event") < 0.0);
}

// VER-S, 31 Dec 18:48: a filed record's row plays its 40 before the gap test, which is a test of FIVE copies: read on
// all 40 it warned "bimodal" on every filed row every night. Five quiet first copies and 35 split ones: no warning
namespace
{
    // the gap test reads the first five copies, also on a row that has its 40 at once: by day over fake copies, by night over real runs
    void case3()
    {
        const NightlyFor nightly;
        hook([](std::size_t i, Verdict& c) {
            const double at = i < 5 ? 0.9 + 1e-5 * static_cast<double>(i) : (i % 2 == 0 ? 0.3 : 1.5) + 1e-5 * static_cast<double>(i);
            for (Verdict::Window& w : c.windows)
                if (w.bound > 0.0)
                    w.excess = w.bound * (w.event == "start" ? at : 0.5);
        });
        const Verdict v = judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, tinyBounds(),
                                      true, {}, {}, {{"start", 0.0}});
        setCopyHook(nullptr);
        CHECK(v.copiesTaken == 40);
        CHECK(v.bimodalWarn.empty());
    }
} // namespace
TEST_CASE("the gap test reads the first five copies, also on a row that has its 40 at once", "[fast][fast-2][combo]")
{
    const FakeCopies fake;
    case3();
}
TEST_CASE("the gap test reads the first five copies, also on a row that has its 40 at once, over real runs", "[nightly][combo]")
{
    case3();
}

// VER-S, 31 Dec 18:48: nothing guarded the nudge in the judge (all five scopes out, every day group green). Each place
// a copy is played builds it under its own offset: the night's copies 1 to 4 and playTo, the confirming draws, the
// reference's copies and its by-time ones; copy 0 alone at none
namespace
{
    // every copy the judge plays is built under its own shift offset: by day over fake copies, by night over real runs
    void case4()
    {
        const NightlyFor nightly;
        std::vector<std::pair<double, double>> got;   // the scope's offset at make(), and shiftNudgeFor(dT) there
        const auto make = [&](double dT, Times& t) {
            got.emplace_back(shiftNudgeNow(), shiftNudgeFor(dT));
            return shortTour(dT, t);
        };
        const auto allTheirOwn = [&](std::size_t from) {
            int moved = 0;
            for (std::size_t i = from; i < got.size(); ++i)
            {
                CHECK(got[i].first == got[i].second);
                moved += got[i].first != 0.0 ? 1 : 0;
            }
            return moved;
        };
        // the night's 40 (a filed event's row), red at 1.10: its 40 confirming draws and the second line's 5 engines off
        // the line
        startAt(1.10);
        (void)judgeCopies(make, archetype("v8"), true, withSteady(1.0), true, {}, {}, {{"start", 0.0}});
        setCopyHook(nullptr);
        CHECK(got.size() == 85);
        CHECK(got[0].first == 0.0);   // copy 0 unmoved
        CHECK(allTheirOwn(0) >= 75);   // (the copies whose own offset is 0: copy 0, and some of the second line)
        // a reference's copies and its by-time ones (a name of this run's own, so no kept set is read for it)
        got.clear();
        const RealCopies real;   // (a reference is drawn from real runs: ownReference requires them)
        const std::string name = "x: the nudge's guard " + std::to_string(std::random_device{}());
        const ReferenceBound& ref = ownReference(name, archetype("v8"), make, "tour", 5, 3);
        const std::size_t drawn = got.size();
        CHECK(drawn == 5);
        (void)ref.byTime(0.5, 3.5);
        CHECK(got.size() == drawn + 3);
        CHECK(allTheirOwn(0) >= 6);
    }
} // namespace
TEST_CASE("every copy the judge plays is built under its own shift offset", "[fast][fast-2][combo]")
{
    const FakeCopies fake;
    case4();
}
TEST_CASE("every copy the judge plays is built under its own shift offset, over real runs", "[nightly][combo]")
{
    case4();
}

// A watch's red ceiling (the lead, 31 Dec 18:48): over it at 40, the row draws 40 fresh copies and keeps the 80 pooled
// for report() to read; under it, none are drawn
namespace
{
    // a watch's event over its red ceiling at 40 draws its confirming copies, and only then: by day over fake copies, by night over real runs
    void case5()
    {
        const NightlyFor nightly;
        const auto play = [](double ceiling) {
            return judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, tinyBounds(), true, {},
                               {}, {{"start", ceiling}});
        };
        // every draw at 1.10 of the bound 0.02 (a median of 0.022 in excess), fresh ones too: over 0.021, confirmed
        startAt(1.10);
        const Verdict over = play(0.021);
        // fresh draws at 0.90: the 80 pooled about 0.020, under 0.021
        startAt(1.10, 0.90);
        const Verdict notConfirmed = play(0.021);
        // under its ceiling at 40: no fresh draw
        startAt(1.10);
        const Verdict under = play(0.03);
        setCopyHook(nullptr);
        REQUIRE(over.watchPooled.count("start") == 1);
        CHECK(over.watchPooled.at("start") > 0.021);
        REQUIRE(notConfirmed.watchPooled.count("start") == 1);
        CHECK(notConfirmed.watchPooled.at("start") < 0.021);
        CHECK(under.watchPooled.empty());
    }
} // namespace
TEST_CASE("a watch's event over its red ceiling at 40 draws its confirming copies, and only then", "[fast][fast-2][combo]")
{
    const FakeCopies fake;
    case5();
}
TEST_CASE("a watch's event over its red ceiling at 40 draws its confirming copies, and only then, over real runs", "[nightly][combo]")
{
    case5();
}

// The gate (kCopyGate, one number in one place; its value set at the push by K's reckoning: the lead, 31 Dec 19:29):
// copy 0's worst event just over it takes the row's copies; just under it, the row is its one draw
TEST_CASE("a row takes its copies when copy 0 is over kCopyGate of a bound, and only then", "[fast][fast-2][combo]")
{
    const NightlyFor nightly;
    REQUIRE(kCopyGate >= 0.70);
    REQUIRE(kCopyGate <= 0.80);
    // bounds of 10 at every event: no real window comes near them (no click of its own), so the hook's figures decide
    ReferenceBound wide = tinyBounds();
    wide.whole = wide.wholeHigh = 10.0;
    wide.byName["start"] = wide.byNameHigh["start"] = 10.0;
    wide.step = 1e9;
    const auto play = [&wide] {
        return judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, wide, false);
    };
    startAt(kCopyGate + 0.02);
    const Verdict over = play();
    startAt(kCopyGate - 0.01);
    const Verdict under = play();
    setCopyHook(nullptr);
    CHECK(over.copiesTaken >= 5);
    CHECK(under.copiesTaken == 1);
}

// The forty rule by day (v5): a filed record's row plays its 40 at once; the same row without one stops at five (its
// night form, over real runs, is BoundRulesTest's)
TEST_CASE("a filed record's row plays its 40 copies at once, over fake copies", "[fast][fast-2][combo]")
{
    const NightlyFor nightly;
    const FakeCopies fake;
    startAt(0.5);   // a click at copy 0, its median of five 0.5 of the bound: the first stage stops it
    const auto play = [](const std::vector<std::pair<std::string, double>>& forty) {
        return judgeCopies([](double dT, Times& t) { return shortTour(dT, t); }, archetype("v8"), true, tinyBounds(), false, {},
                           {}, forty);
    };
    const Verdict five = play({}), forty = play({{"start", 0.0}});
    setCopyHook(nullptr);
    CHECK(five.copiesTaken == 5);
    CHECK(forty.copiesTaken == 40);
}
