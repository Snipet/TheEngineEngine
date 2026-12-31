// tests/sim/combo/Combo.h: package X's harness: the whole program under test. Every package tests itself alone, with
// the others at their defaults; this drives them together.
//
// - The model switches are found in the program's own Schema (every `spec.<section>.model` with a range above 0, and
//   `spec.engine.custom`), so a package's switch is covered the moment it lands, with no edit here.
// - Builds are the archetypes of content/builds/combo/ (every switch at 0 there; a test switches them on).
// - Scenarios are made here in C++ (tour, pull, launch, cold), and the same ones are written as files under
//   content/scenarios/combo/ for tee-render (tee-fuzz --write-scenarios).
// - Each run is judged by `judge` (the measures every combination must pass) into a list of failures, each a short
//   name and its numbers; a failure that is in the known list (Known.h) is reported and does not fail the test.
//
// Nothing here owns a tee::Program in a static (01-rules.md section 4): the Sims are tee::test's never-destroyed cache.
#pragma once

#include "tee/test/Scenario.h"

#include <chrono>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <random>
#include <span>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace combo
{
    // A model switch: a Spec path (without "spec.") and the value that turns the package on.
    struct Switch
    {
        std::string path;
        int on = 1;
    };

    // The switches the program has now, in the Schema's order.
    const std::vector<Switch>& switches();

    // A set of switches on, as a bit mask over switches(); its name ("none", "car.model+boost.model", "all").
    std::string comboName(std::uint32_t mask);
    std::vector<std::uint32_t> subsetsOfSize(int k);

    // The archetypes (content/builds/combo/<name>.json).
    struct Archetype
    {
        const char* name;       // file stem
        double idleLow, idleHigh;   // a plausible idle, rad/s
        bool diesel;
    };
    const std::vector<Archetype>& archetypes();
    const Archetype* archetype(const std::string& name);
    std::string buildPath(const std::string& name);   // content/builds/combo/<name>.json

    // The scenarios, each with the times the judge reads.
    struct Times
    {
        double start = 0.25;     // the key to start
        double started = 2.0;    // the key back to on; it must be running by then
        double idleFrom = 3.0, idleTo = 5.0;   // a stretch of idle (-1: none)
        double revFrom = -1, revTo = -1;       // full throttle in neutral: it must near its redline
        double driveFrom = -1, driveTo = -1;   // in gear: the car must move
        double off = -1;                       // the key off: it must stop within 3 s
        double end = 0;
        std::vector<double> flips;             // a switch thrown while running: judge's "flip" windows (part B)
    };
    enum class Kind
    {
        Tour,     // start, idle, free revs to the limiter, a lift, idle, off
        Pull,     // start, pull away on the paddles, up through three gears at full throttle, a lift, brake, off
        Launch,   // start, first, the pedal held at 4000 rpm on the brake, released: a launch
        Cold,     // a start at -20 C, idle, off
        Warm,     // held warm from the start (Warm.h's warmEngine(), Scenario::warm): a start, a warm idle, off
    };
    const char* kindName(Kind k);
    std::vector<Kind> allKinds();
    // allKinds() and the warm idle: the kinds with a scenario file under content/scenarios/combo. The warm idle is not
    // in allKinds(): it is played where a case asks for it (its row and its reference both held warm), not in every loop.
    std::vector<Kind> savedKinds();
    // The scenario on a build with a set of switches on from the start. `times` gets its times.
    // shiftPhase: seconds added to every upshift after the pull-away (a shift cut's phase among the firings)
    tee::test::Scenario scenario(Kind kind, const std::string& build, std::uint32_t mask, Times& times,
                                 double shiftPhase = 0.0);
    // The scenario a build's reference plays (its switches as the caller sets them): the same timeline but never the
    // lever. A reference's own car (car.model 0) reads no `gearbox`: it is the manual the presses drive with the lever in
    // N, and lever 1 is its first, dropped in with no clutch: it stalls (the lead's ruling, 27 Nov 12:07).
    tee::test::Scenario referenceScenario(Kind kind, const std::string& build, Times& times);
    // A played reference that stopped running while driven (engine.state under 1.5 between driveFrom and driveTo, the
    // judge's own "stall") throws, naming `what`: a stalled reference's excess is no bound (the automatics' wide bounds
    // were a stalled engine's). Every reference play calls it, before its figures are used or kept.
    void requireReferenceRuns(const tee::test::Run& run, const Times& times, const std::string& what);
    // Its timeline as a tee-scenario file (for the tools and the listening pack).
    // How a scenario drives a build's box: by the shift presses (the lever in N: a manual, a sequential, a dual clutch,
    // and every reference), by the lever in D (an automatic, a CVT), or as a truck's pull-away in one gear (the
    // eighteen-speed: the clutch, the L slot, the clutch let up; the pull only)
    enum class Driver
    {
        Presses,
        Lever,
        Truck
    };
    Driver driverFor(const std::string& buildFile);
    // the truck's clutch let up over this many seconds (picked by measurement: 17 nudges, no stall)
    inline constexpr double kTruckClutchRamp = 1.0;
    double truckClutchRamp();
    // the slot it pulls away in (ctl.lever: 5 is L, gear 1; roadranger.fm)
    inline constexpr int kTruckSlot = 5;
    int truckSlot();
    std::string scenarioJson(Kind kind, std::uint32_t mask, Driver driver = Driver::Presses);
    // the build file's box is an automatic or a CVT: the scenarios put its lever in D to drive (see steps)
    bool leverDrives(const std::string& buildFile);
    // Where those files are: content/scenarios/combo/ (tee-render takes them by path, not by name).
    std::filesystem::path scenarioDirectory();

    // What a run is judged against. Every bound is stated where it is set (Combo.cpp, judge).
    struct Failure
    {
        std::string check;   // "finite", "peak", "dc", "click", "start", "idle", "revs", "moves", "stop", "tel", "guard"
        std::string detail;
        std::string event = {};   // a click's event window ("start", "flip", "shift 3-2", "limiter", "cut", "lift", "the rest")
    };
    struct Verdict
    {
        std::vector<Failure> failures;
        // Each event window's worst step and its excess (-1: no period) and time, judged or not (part B; for spreads)
        struct Window
        {
            std::string event;
            double excess = -1.0, step = 0.0, at = 0.0;
            // the bound it was judged against (copyBound() of the reference's copies; -1: none given) and how it was
            // drawn (X-068, windowBound()): "event" (the reference's own windows at the event of the same name), "time"
            // (the reference's worst step over this window's span, for an event the script makes), "any event" (the
            // reference's worst window over any of its events, for an event the run makes), "whole run" (a reference
            // with no events), "" (no per-event reference given: the whole-run bound as the caller passed it, or none;
            // or no firing period, so the step decides). raised: the reference's highest copy set the bound, not twice
            // its lowest
            double bound = -1.0;
            std::string basis;
            bool raised = false;
        };
        std::vector<Window> windows;
        // Over the copies (judgeCopies; X, 23 Dec): each event's excess, the median over the copies that measured it,
        // and how many copies were taken (1: the nominal draw alone, the map empty)
        std::map<std::string, double> medianExcess;
        std::map<std::string, double> watchPooled;   // a watch's event over its red ceiling at 40: the median of the 80 pooled (in excess)
        std::map<std::string, std::vector<double>> copiesExcess;   // each event's figure in each copy, dT 0 first
        int copiesTaken = 1;
        // Rows the third stage could not decide at 40 copies (the median's interval holds the bound): NEAR, said and
        // not red; report() prints each and fails the census for one with no filed record (the lead's ruling, 22:57)
        struct Near
        {
            std::string event;
            double median = 0.0, low = 0.0, high = 0.0;   // of the bound: the median over the copies and its interval
            int copies = 0;
            std::string note;   // a red the steady reference did not confirm (x-known-ceiling): its figures
        };
        std::vector<Near> nearRows;
        // The list mode's figures (TEE_COMBO_LIST, x-known-ceiling): each candidate event's median over kListCopies
        // copies, in excess and of its bound drawn from kSteadyFamilies x the reference's copies, with that bound's width
        struct Listed
        {
            std::string event;
            double low40 = 0.0, median40 = 0.0, high40 = 0.0;   // the 14th, median and 27th of the first 40 copies' excess
            double medianAll = 0.0;                             // the median of all its copies' excess
            double ratio40 = 0.0, ratioAll = 0.0;               // those medians of the steady bound
            double bound = 0.0, width = 0.02;                   // the steady bound at the event; the event's width
            int copies = 0, referenceCopies = 0;
            std::string basis = "event";   // how its bound was drawn: "event", "any event", "time", "whole run"
        };
        std::vector<Listed> listRows;
        // Each held row tonight (x-known-ceiling): its 14th, median and 27th of 40 in excess, against the listed 27th;
        // its word ("held", "red", "red, not confirmed", "back under 0.90 of its bound") and the figures that made it
        struct HeldRead
        {
            std::string id, event;
            double low = 0.0, median = 0.0, high = 0.0, listedHigh = 0.0, ofBound = -1.0;
            int copies = 0;
            std::string word;
        };
        std::vector<HeldRead> heldRows;
        // the second line (kCopyKind 2): each third-stage event's figure on kOffLineEngines engines off the line (seeded
        // at load), of its bound: printed, never red
        std::map<std::string, std::vector<double>> offLine;
        // A row with a "bimodal" record (the lead's ruling, 24 Dec 13:36): each recorded event's count of copies over
        // its bound, of how many (15, whatever the nominal draw); and the gap test's warnings on the first five copies of
        // every other event (two under 0.6 of their median and two over it), each with the five ratios
        std::map<std::string, std::pair<int, int>> shareOver;
        std::vector<std::string> bimodalWarn;
        // Each event's count of windows in this run against its reference's (the median over its copies), where the
        // reference kept them (a [nightly] case): the count check's figures (X, 23 Dec; the lead's ruling of 23:59)
        std::map<std::string, std::pair<int, int>> windowCount;
        double stepMax = 0.0;       // the largest step over the local level while running
        double dcMax = 0.0;         // the running stretch's mean, as a magnitude
        // the host's count of blocks with a sample beyond full scale, clamped by its guard (HostStats::clippedBlocks):
        // the audio the judge reads never passes 1.0, so a peak over full scale is seen only here (31 Dec)
        unsigned clippedBlocks = 0;
        double idle = 0.0;          // rad/s, mean over the idle stretch
        double revMax = 0.0;        // rad/s
        // The step's excess over its neighbouring firing periods: the worst step's own measure in one firing period
        // about it, over the median of the same measure in the periods t +- kT, k = 1 to 4. A pulse train at the
        // firing rate reads about 1; a click its neighbours lack reads well above. -1 where the engine does not fire
        // (no period). It decides a click where defined and the caller gives the reference's (judge; the lead's
        // ruling, 25 Nov 17:24). Its proof that it bites: X-015 on 62a6a7fd's tree reads 7.33 against 3.19 on the
        // pull and 4.07 against 3.64 on the tour (its weakest proof, a margin of 12 %); X-014 7.77 against 4.60.
        double stepExcess = -1.0;
        double stepAt = 0.0;        // seconds: where the worst step is
        double firingPeriod = 0.0;  // seconds, at stepAt
        double excessBound = -1.0;  // the reference's whole-run bound (-1: none given)
        std::string referenceScript;   // the script the per-event reference played ("": none given; kReferenceItself:
                                       // the reference's own row, judged on its own step and excess)
        double costR = 0.0;         // wall time a simulated second over the reference's (costOfR)
        double coreShare = 0.0;     // wall seconds a simulated second (a core's share at the run's rate)
    };
    // refStep: the reference's largest step on the same build and scenario (referenceStep), for the click bound.
    // refExcess: the reference's own excess over its firing periods (referenceExcess); where it is given (>= 0) and
    // the run fires, the excess decides a click (the lead's ruling, 25 Nov), else the step does.
    Verdict judge(const tee::test::Run& run, const Times& times, const Archetype* archetype, bool expectRunning,
                  double refStep, double refExcess = -1.0);

    // The reference's bound for a case, LIKE FOR LIKE (X-068: the lead's rulings of 28 Nov 19:15 and 29 Nov 00:01 and
    // 00:39; windowBound() below). The reference plays the case's OWN script (scenarioScript()). Each reference copy is
    // judged into windows by the same judge() (kBoundNudges in a [nightly] case; the 293.15 K copy alone in the default
    // tier). A case's window at event E is judged against copyBound(lowest, highest) of the reference copies' worst
    // window:
    //   - at the event of the same NAME;
    //   - else, for an event the script makes (start, lift, flip), by TIME over the case window's own span;
    //   - else over ANY of the reference's events;
    //   - else (a reference with no events) over its whole run.
    // Each window records which (Verdict::Window::basis) and whether the highest copy raised the bound.
    struct ReferenceBound
    {
        double step = 0.0;                      // the reference's largest step at 293.15 K (the click bound's)
        double whole = -1.0;                    // the lowest whole-run excess over the copies
        double wholeHigh = -1.0;                // the highest whole-run excess over the copies
        std::map<std::string, double> byName;   // event -> the lowest over the copies of each copy's worst window
        std::map<std::string, double> byNameHigh;   // event -> the highest of the same
        // in a [nightly] case: every window's figure at an event, pooled over the copies and sorted, and each copy's
        // count of them (the expected worst of N; X, 23 Dec)
        std::map<std::string, std::vector<double>> perWindow;
        std::map<std::string, std::vector<int>> windowCounts;
        // the lowest (byTimeHigh: the highest) over the copies of the reference's excess at its worst step in [a, b]
        // (absolute seconds); -1 where no copy runs there. Lazy: the copies are played again the first time a case asks
        // (the kept store holds the by-name figures, not the runs), so it reads the same with the store and without it
        std::function<double(double, double)> byTime, byTimeHigh;
        // the script its copies played (the lead's ruling, 29 Nov 00:01: a case is judged only against a reference of
        // its own script; report() checks it against scenarioScript())
        std::string script;
        // the copies it was drawn from, and the same reference drawn again at kSteadyFamilies x those copies, the bound's
        // own scatter halved (x-known-ceiling: a red is confirmed against it before it counts). Lazy and kept as any
        // reference is; empty in the default tier and for a reference made by hand without one
        int copiesDrawn = 0;
        int byTimeCopies = 0;   // how many copies its by-time bound is played from (a nightly reference's first ones)
        std::function<const ReferenceBound&()> steady;
    };
    // A window's bound from its reference copies (the lead's ruling, 29 Nov 00:39): twice the lowest, raised to the
    // highest copy where that is higher, so the reference passes its own bound by construction; -1 where none
    double copyBound(double lowest, double highest);
    // An event the SCRIPT makes at its own time (the start, a lift, a flip): where the reference lacks its name it is
    // read by time; any other (a limiter, a cut, a shift the reference did not make) is made by the RUN, and read
    // against the reference's worst window over any of its events
    bool scriptMade(const std::string& event);
    struct WindowBound
    {
        double bound = -1.0;
        std::string basis;   // "event", "time", "any event", "whole run"
        bool raised = false; // the reference's highest copy, not twice its lowest, set the bound
    };
    // The bound of a case's window at `event` over [from, to]: by name; else by time for a script's event; else the
    // reference's worst event window ("any event"); else (a reference with no events) its whole run
    WindowBound windowBound(const ReferenceBound& reference, const std::string& event, double from, double to);
    // A verdict's referenceScript for the reference's own row (every switch off, judged against its own run): it fits
    // any label the table names, since it is the reference of that label's script
    inline constexpr const char* kReferenceItself = "the reference itself";
    // The script each scenario label's reference must play ("none": judged by no per-event reference); nullptr: a
    // label no table entry names (report() fails it: a new scenario cannot borrow a reference silently)
    const char* scenarioScript(const std::string& scenarioLabel);
    // A row of this label may be judged against a reference of this script ("" : no per-event reference given)
    bool referenceFits(const std::string& scenarioLabel, const std::string& script);
    Verdict judge(const tee::test::Run& run, const Times& times, const Archetype* archetype, bool expectRunning,
                  const ReferenceBound& reference);
    // One copy of a reference at a nudge (K from 293.15): its scenario, its Times filled
    using ReferenceCopy = std::function<tee::test::Scenario(double dT, Times& times)>;
    // The nightly's judgement over copies (X; the lead's ruling of 23 Dec: no change that moves an exhaust.model build's
    // trajectory enters a window until the nightly combinations are judged over more than one draw). Written before any
    // run of it:
    //   - DRAWN: the switched run at the reference's own five nudges (kBoundNudges: dT 0, -0.07, -0.03, +0.03, +0.07 K
    //     about the scenario's air), the same five that make its bound. The reference and its bound are unchanged.
    //   - TWO STAGES: the dT 0 copy is played and judged as before. In the default tier, or where no copy could change
    //     the verdict (no click or dc failure, every judged window's excess at or under 0.80 of its bound and the
    //     running mean at or under 0.0035), that verdict stands: one draw, as before.
    //   - Otherwise the other four are played and judged the same way, and the verdict is the MEDIAN's: a click at an
    //     event window (check "click" or "click-shift-cut", by the window's name) stands only where three or more of
    //     the five copies fail it, which is the median of the five over its bound; a dc failure stands only where
    //     three or more fail it (their median running mean over 0.005). Every other failure (finite, guard, peak,
    //     start, idle, run, tel-finite, ...) is the dT 0 copy's, as before: a fault is not voted away.
    //   - A failure that stands says "k of 5 copies"; one that is voted down is printed as such, never silently.
    //   - Why 0.80: the nightly's time (measured: 0.70 takes copies on 54 % of rows, Test about 249 min of the 5 h job;
    //     0.80 on 25 %, about 179 min; docs/handoffs/x-combo-copies.md). The turbo six's pull row over nine copies (N1,
    //     23 Dec) read 1.52 to 2.76, median 1.81: its lowest is 0.84 of its median, so a row whose median is at its
    //     bound draws over 0.80 of it even at its lowest copy; the mild six's cut over copies read 0.97 to 1.12 of its
    //     median.
    //   - Every row is judged against every switch off: a switch's own reference would hold its own fault (a planted
    //     click at the 2-3 upshift with exhaust.model on read 6.75 in exhaust.model's reference, and passed). A
    //     switch's measured excess is a Known.h finding with its owner.
    // make(dT, times): the switched run's scenario at the nudge dT (K, added to the scenario's own air)
    // force: take the copies whatever the nominal draw reads (a row with a filed record); bimodal: the events a "bimodal"
    // record names for this row, judged by the share of 15 copies over the bound and not by the median's interval
    // A held row-event (Held.h, x-known-ceiling: the held list, below)
    struct HeldRow
    {
        const char* id;     // "H-1"
        const char* card;   // its card (Cards.h): "turbo-six-mild / pull"
        const char* combo;
        const char* build;
        const char* scenario;
        const char* event;
        double low, median, high;   // the listed night's 14th, median and 27th of its first 40 copies' excess
        double ratio;               // that night's median of kListBy copies, of its steady bound
        int copies;                 // the list night's copies (kListCopies)
    };
    // `held`: the row's held rows (Held.h, x-known-ceiling): each taken to kHeldCopies copies and judged by its own
    // listed interval; in the list mode always listed
    // `forty`: the events a filed record judged over copies names for the row (filedEventsFor): the row then always plays
    // its 40 copies, never stopping at 5 or 15, so a record's figures (medians of 40) only ever meet a median of 40
    // (VER-S, 31 Dec 15:09: at +0.096 s X-097's row stopped at 15 would be ROSE on a median of 15)
    Verdict judgeCopies(const ReferenceCopy& make, const Archetype* archetype, bool expectRunning,
                        const ReferenceBound& reference, bool force = false,
                        const std::vector<std::string>& bimodal = {}, const std::vector<HeldRow>& held = {},
                        const std::vector<std::pair<std::string, double>>& forty = {});
    // The events a filed record judged over 40 copies or more names for a row (its row plays to 40: judgeCopies)
    // with each its red ceiling if the record is a watch (0 otherwise): a watch's event over its ceiling at 40 is confirmed
    // by kConfirmCopies fresh draws pooled to 80 (Verdict::watchPooled)
    std::vector<std::pair<std::string, double>> filedEventsFor(const std::string& comboName, const std::string& build,
                                                               const std::string& scenario);
    // The events a "bimodal" record names for a row
    std::vector<std::string> bimodalEventsFor(const std::string& comboName, const std::string& build,
                                              const std::string& scenario);
    // A bimodal record's row is red, unless the record holds it, at kBimodalRed or more of its 15 copies over the bound
    // (a click on a quarter of draws is a click), and its record stale at kBimodalStale or fewer
    inline constexpr int kBimodalRed = 4;
    inline constexpr int kBimodalStale = 1;
    // ---- x-known-ceiling (the lead's rulings, 31 Dec 08:54, 08:56, 08:59, 09:21): a row over its bound is a finding ----
    // The held list (Held.h, made by make-held.py from a list-mode night, never typed): each event whose median over the
    // list night's kListBy copies stood at kListFrom of its steady bound or over, held by name with its listed night's
    // 14th, median and 27th of its first 40 copies, in excess, under a card by its cause (Cards.h: one card a build and
    // scenario). A held event takes kHeldCopies copies every night and is red only when tonight's 14th of 40 is over the
    // listed 27th: held by its own interval, no ceiling (the interval is the growth's watch too; it moves only by the
    // lead's word, as a refreshed list's reviewed difference). Under kHeldBackUnder of its bound it says so. Every red,
    // held or not, is confirmed before it counts: kConfirmCopies fresh draws pooled with the night's 40 to 80, the 31st
    // of 80 read against the reference drawn at kSteadyFamilies x its copies (a held one against its listed 27th);
    // unconfirmed it is NEAR, with both readings.
    inline constexpr double kListFrom = 0.97;
    inline constexpr int kListBy = 80;   // the list night's median of 80 (0.9 to 1.3 % a change of `sim` at 0.02; of 40: 1.8 to 3.2)
    inline constexpr double kHeldBackUnder = 0.90;
    inline constexpr int kHeldCopies = 40;
    inline constexpr int kConfirmCopies = 40;
    inline constexpr int kSteadyFamilies = 4;
    inline constexpr int kListCopies = 80;
    // the list mode's candidates: every row takes 5 copies, and an event any of whose 5 is over this of its bound goes
    // to kListCopies (a row truly at 0.97 or over is left off 0.0007 % of the time, at worst 0.016 %; by copy 0 alone at
    // 0.70: 5.3 %, at worst 27.5 %: X's measure of 31 Dec on v4's night)
    inline constexpr double kListCandidate = 0.60;
    // the list mode's stops (the lead's ruling, 31 Dec 10:15: a cut is judged by the night's line): a candidate goes on
    // from 15 copies where their median is over kListStop15, from 40 where theirs is over kListStop40. With both the
    // night's chance of a red stays 0.9 to 1.5 % at width 0.02 (X's model); the candidates' runs fall to a third
    inline constexpr double kListStop15 = 0.60;
    inline constexpr double kListStop40 = 0.85;
    bool listMode();   // TEE_COMBO_LIST=1: a list-mode night (make-held.py reads its LIST lines)
    void setListMode(bool on);   // (a case's)
    // The held list's rows for a row
    std::vector<HeldRow> heldFor(const std::string& comboName, const std::string& build, const std::string& scenario);
    // The cards the held list names (Cards.h): a card's cause and its owner; nullptr where none is written
    struct Card
    {
        const char* id;      // "turbo-six-mild / pull": a build and a scenario
        const char* cause;   // what makes its rows stand over their bound, or how it is to be found
        const char* owner;
    };
    const Card* cardFor(const char* id);
    // What is wrong with a held list (empty: nothing): a row held twice, a card with no cause or owner in Cards.h, an
    // interval not low <= median <= high, a ratio under kListFrom, fewer than kListCopies copies. The second form reads
    // Held.h's own
    std::vector<std::string> heldListFaults(std::span<const HeldRow> held);
    // An event's bound in the steady reference over its bound in the night's (x-known-ceiling): by name where both name
    // it ("event"); else by the worst event's ("any event", or a name either lacks); else by the whole run's ("time",
    // "whole run": the by-time bound is the copies' runs played again, so it is read through the whole run's, an
    // approximation said where it is used). -1 where neither has one (VER-S, 31 Dec 11:12: such events were not listed)
    double steadyBoundFactor(const ReferenceBound& night, const ReferenceBound& steady, const std::string& event,
                             const std::string& basis);
    std::vector<std::string> heldListFaults();
    // The seed family a copy is drawn in (0: the night's own): a steady reference draws its extra copies at the same
    // temperatures in families 1 to kSteadyFamilies - 1, and the list mode its copies past 40 in family 1, so neither
    // leaves the span of +-0.2 K (over +-0.4 K the large diesel's pull cut fell 1.31 to 1.11)
    struct SeedFamilyScope
    {
        int was;
        explicit SeedFamilyScope(int family);
        ~SeedFamilyScope();
    };
    // A reference's bound, played (or read from the kept store under `name`) once a process: its copies at
    // kBoundNudges in a [nightly] case, the 293.15 K copy alone in the default tier; `what` names it in a stall's
    // error and the printed reference line
    const ReferenceBound& referenceBound(const std::string& name, Kind kind, const Archetype* archetype,
                                         const ReferenceCopy& copy, const std::string& what, const std::string& script);
    // The nudges a reference's copies are drawn at: kBoundNudges in a [nightly] case, the 293.15 K copy alone otherwise
    std::vector<double> referenceNudges(bool nightly);
    // A copy's own draw (the lead's ruling, 30 Dec, on HEAT's finding: nudged runs share one random stream). A copy is
    // still named by its dT, but it is played at the scenario's own temperature on a stream of its own: copy k =
    // lround(dT / kNudgeStep) writes noise.rs = 1 + 1000003 (k + 1000) before its first block (Scenario::seed), and
    // copy 0 (dT 0, the default tier's single draw) is the program's own stream. A row's copy k and its reference's copy
    // k share a seed (HEAT's point 3: A against B on one draw).
    unsigned copySeed(double dT);
    // THE TIMING NUDGE (x-timing-nudge.md, the lead's word of 31 Dec 14:56): a copy's upshifts after the pull-away moved
    // by its own offset, so a row's copies pool over shift timings as well as over draws (a pull row's verdict hung on
    // where one timing fell: 9 of 28 NEAR row-events, probes/x-phase-near). A function of the copy alone (k = lround(dT /
    // kNudgeStep) and the seed family), so a row's copy k and its reference's copy k move alike, and the night stays
    // the same on every machine. Copy 0 (dT 0, family 0: the default tier's single draw) is never moved. The night's
    // copies 1 to 4 (kBoundNudges) stand at -A, +A, -A/2, +A/2; every other copy at A (2 frac(m g) - 1), g the golden
    // ratio's fraction and m = k + 1000 x family. kShiftNudge 0 turns it off.
    inline constexpr double kShiftNudge = 0.15;   // s: the span (x-timing-nudge.md, "The span")
    double shiftNudgeFor(double dT);
    // The offset the nudge's scope now gives every upshift after the pull-away (0 outside a scope): what a copy's
    // make(dT, ...) is built under (NudgeTest holds that each place a copy is played sets it)
    double shiftNudgeNow();
    // Every scenario built inside the scope (scenario(), referenceScenario()) has its upshifts after the pull-away
    // moved by shiftNudgeFor(dT) beside the caller's own shiftPhase: set around each copy's make(dT, ...)
    struct ShiftNudgeScope
    {
        double was;
        explicit ShiftNudgeScope(double dT);
        ~ShiftNudgeScope();
    };
    // The third stage's interval of a sorted set of an event's figures, by the count the row has: the 14th and 27th of
    // 40, else the 4th and 12th of 15 ({-1, -1} under 15). Read by the count, never by the stage the event is in: an
    // earlier event may have taken the row to 40 (VER-S, 30 Dec 23:56).
    std::pair<double, double> copyInterval(const std::vector<double>& sorted);
    // The third stage's word on one event from its sorted figures (of its bound) and its width, by the count it has:
    // red when the interval clears 1 + width; under when it is wholly under 1; else undecided (NEAR at 40)
    enum class Stage { Under, Undecided, Red };
    Stage stageOf(const std::vector<double>& sorted, double width);
    // The copies are draws: false when every copy's windows read as copy 0's to the bit (a seed lost: VER-S, 30 Dec)
    bool copiesAreDraws(const std::vector<Verdict>& copies);
    // A fault in any copy but the first (not finite, a peak over full scale, the guard, telemetry not finite): each
    // named with its copy's place (VER-S, 30 Dec: they were silent; a fault is never chance)
    // peaks false: a peak over full scale is not a fault (an engine off the line: its loudness is a figure)
    std::vector<Failure> faultsInCopies(const std::vector<Verdict>& copies, bool peaks = true);
    // A clipped block on an engine of the line is a fault, named with its count (the lead's ruling, 31 Dec 01:36): adds a
    // "clip" failure to v once when v.clippedBlocks > 0. Called by judge() and again by judgeCopies on every copy as
    // judged; off the line a clip is that engine's loudness, a figure (faultsInCopies' peaks false)
    void clipFault(Verdict& v);
    // A bimodal record's share at an event: {copies over its bound, copies with the event}, of the FIRST 15 copies only
    // (kBimodalRed and kBimodalStale are counts of 15), whatever another event of the row took it to (VER-S, 30 Dec)
    std::pair<int, int> bimodalShare(const std::vector<Verdict>& copies, const std::string& event);
    // For the fast cases only: called on each copy's verdict as judgeCopies judges it (its place, from 0), so a case can
    // put a fault into one copy; empty in every run of the judge itself
    void setCopyHook(std::function<void(std::size_t, Verdict&)> hook);
    // Which kind a copy is (the lead's ruling, 30 Dec 17:24): 2, the played engine at another moment (copySeed written
    // after the first block: LoadOptions::afterFirst, C's, so the cylinders' biases are the default's); 3, another
    // engine off the line (copySeed written at load: the first block's configure() draws the biases from it,
    // engine.fm:2910, :684). The verdict is read on kind 2; kind 3 is a second line (judgeCopies), printed, never red.
    // A spec changed while running (a flip, a stepped choice, a cut's rebuild) configures the engine again, and that
    // redraws the biases from the copy's own stream: after the change a kind-2 copy is another engine, as the
    // application's is for a person who changes it at another moment (the lead's ruling, 30 Dec 19:06). Each such row
    // prints "redraw" (Report.cpp). OWED: when the biases become a function of the build alone (HEAT's form A), those
    // rows' intervals narrow; run the flip entries again then and look at their bounds.
    inline constexpr int kCopyKind = 2;
    inline unsigned afterSeed(double dT) { return kCopyKind == 2 ? copySeed(dT) : 0u; }
    inline unsigned loadSeed(double dT) { return kCopyKind == 3 ? copySeed(dT) : 0u; }
    // the second line's engines off the line: k = 1..kOffLineEngines, at load, the moment the program's own
    inline constexpr int kOffLineEngines = 5;
    // A targeted case's reference copy (TargetsTest; the lead's ruling, 29 Nov 02:55: one construction for every
    // reference): the case's own timeline with the switches under test off, `off()`, with ecu.pops 0.3 where the case
    // sends fuel to the pipe (`pops`: card H's ruling, 15:26), its air at 293.15 + dT, its times `times`. Played through
    // ownReference at referenceNudges() and bounded by copyBound(), as every reference is.
    ReferenceCopy baselineCopy(std::function<tee::test::Scenario()> off, const Times& times, bool pops);
    // A reference of a case's OWN script (the lead's ruling, 29 Nov 00:01): `copy` plays that script at a nudge with
    // every switch off; kept in the store under `name` like any reference, its script named `script`
    // nightCopies, byTimeCopies: the night's copies and how many of them its by-time bound is played from (0: as every
    // other reference, kOtherReferenceCopies and kByTimeCopies)
    const ReferenceBound& ownReference(const std::string& name, const Archetype* archetype, const ReferenceCopy& copy,
                                       const std::string& script, int nightCopies = 0, std::size_t byTimeCopies = 0);
    // Every switch off on a scenario at its time cursor (a reference's)
    void everySwitchOff(tee::test::Scenario& scenario);
    // The generator's (an archetype of content/builds/combo, every switch off as built)
    const ReferenceBound& referenceBound(const std::string& build, Kind kind);
    // The reference's (every switch off) largest step while running, on a build through a scenario: measured once a
    // process and kept.
    double referenceStep(const std::string& build, Kind kind);
    // The reference's own excess (Verdict::stepExcess) on a build through a scenario, measured once a process. In a
    // [nightly] case: the LOWEST over the reference's copies at kBoundNudges (the lead's ruling, 26 Nov 08:07; the
    // default tier keeps the single draw at 293.15 K as its tripwire). The lowest, not the median or the highest: the
    // references' highs are what spread across copies (the flat six's 1.41 to 3.90 over 17), and a bound drawn high is
    // a loose bound; the 293.15 K copy is among them, so the nightly's bound is never above the default tier's.
    double referenceExcess(const std::string& build, Kind kind);
    // The air temperatures' offsets (K, from 293.15) of the nightly bound's reference copies: fixed, so the bound is one
    // number on a given tree and anyone can recompute it (tests/sim/combo/spread.sh with SPREAD_DT set to these)
    inline constexpr double kBoundNudges[5] = {0.0, -0.07, -0.03, 0.03, 0.07};
    // The nightly's references (X, 23 Dec; docs/handoffs/x-combo-copies.md): kReferenceCopies copies kNudgeStep apart about
    // the scenario's air, the bound kMedianFactor x their median (its level today's: 2 x median read 1.14 of
    // max(2 x lowest, highest) of five); by time, the median of the first kByTimeCopies (whole runs held in memory)
    inline constexpr int kReferenceCopies = 80;   // the 12 combination references (an archetype, tour or pull)
    inline constexpr int kOtherReferenceCopies = 20;   // every other: 2 x median moves 3.1 % / 9.9 % at the 95th: looser
    inline constexpr double kNudgeStep = 0.005;
    // THE BLIND BAND (VER-S, 30 Dec, measured on the v8's pull row with a 2 ms click planted in every copy, as a share of
    // full scale): at idle it passes at 0.2 and is RED at 0.3; at full pedal it passes at 0.4 and is RED at 0.5 to 0.6.
    // VER-S's judgement, not listened: at full pedal a missed click lies 5 to 13 dB under the engine in every band; at
    // idle one between 0.2 and 0.3 stands 1 to 5 dB over the engine at 500 to 2000 Hz and may be heard. One build, one
    // row. Whether idle's bound can be drawn tighter without false reds is not known: it wants every healthy row's
    // per-event figure (the night keeps only the rows that took copies), a card (docs/handoffs/x-combo-copies.md).
    inline constexpr double kMedianFactor = 1.76;
    inline constexpr std::size_t kByTimeCopies = 9;
    // The flip timeline's references (x-known-ceiling v3, the lead's ruling, 31 Dec 12:53): drawn at this many copies
    // and their by-time bound (a flip is judged by time) played from all of them. Measured on the window's sim: the
    // by-time bound's 95th spread 8.0 to 11.5 % at 9 copies, 3.9 to 5.2 % at 40, 3.1 to 3.8 % at 80; a process holding
    // 40 peaks at 782 MB, 80 at 1.35 GB (four at once on a 7 GB Mac: 3.1 and 5.4 GB). The whole run's factor gave no help
    inline constexpr int kFlipByTimeCopies = 40;
    // The third stage (the lead's ruling, 23 Dec 22:57): a median of five at or under kNearLow of an event's bound passes;
    // over it the row takes copies to 15, then 40, and only the median's interval makes it red
    inline constexpr double kNearLow = 0.85;
    // THE GATE: a row takes its copies when its unmoved copy 0's worst event is over kCopyGate of its bound (or it has a
    // click, a dc fault, or a record). On the phase probe's 17 row-events at their bound (+-0.15 s, 425 plays):
    //   0.80: 4.5 % of plays miss their copies (one night in 22)
    //   0.75: 1.6 % (one in 60), at 203 more rows of 5 copies a night (812 runs, some 2.3 core-hours: the window night)
    //   0.70: none of 425, at 553 more rows (2212 runs, some 6 core-hours), only with the night in three parts
    // THE VALUE IS SET AT THE PUSH by K's reckoning of the night's parts (each under 233 min: the lead, 31 Dec 19:29);
    // the file keeps 0.80 until then
    inline constexpr double kCopyGate = 0.80;
    // The lowest of `excess` over a reference's copies (-1 where none had a period): the nightly bound's make-up
    double lowestExcess(const std::vector<double>& excess);
    // Whether the running Catch case is tagged [nightly] (ComboTest.cpp's listener sets it at each case's start; false in
    // a tool, tee-fuzz, that plays without Catch)
    bool nightlyCase();
    void setNightlyCase(bool nightly);
    // An event window of a run (judge's per-event click, part B): a name ("start", "flip", "shift 2-3", "limiter",
    // "cut", "lift", "the rest") and its span
    struct Event
    {
        std::string name;
        double from = 0.0, to = 0.0;
    };
    // The events of a run inside [from, to], in their order of precedence (a sample in two is the first's)
    std::vector<Event> events(const tee::test::Run& run, const Times& tm, double from, double to);
    // The excess of the step at `at` on one channel over its neighbouring firing periods inside [from, to]
    double excessAt(const tee::test::Run& run, bool left, double at, double from, double to, double* period = nullptr);
    // The step over its local level at every sample of x (largestStepTime's measure)
    std::vector<float> stepProfile(std::span<const float> x, double rate);
    // The excess of the worst step of [from, to] over its neighbouring firing periods (Verdict::stepExcess)
    double stepExcess(const tee::test::Run& run, double from, double to, double* at = nullptr, double* period = nullptr);
    // The reference sets kept across one job's processes (Combo.cpp): a set's file name from everything that decides it
    // (empty: nothing kept); a kept set read back (false: a miss, the set is played); one written; a tree's hash
    std::string referenceKey(const std::string& build, Kind kind, bool copies);
    // The kept store's file (format 2, X-068): the step, then per copy its whole-run excess and its worst window per
    // event name. A file of format 1, or any mismatch, is a miss (false) and the set is played.
    bool readKeptReference(const std::string& key, double& step, std::vector<double>& excess,
                           std::vector<std::map<std::string, double>>& events);
    void keepReference(const std::string& key, double step, const std::vector<double>& excess,
                       const std::vector<std::map<std::string, double>>& events);
    std::uint64_t referenceTreeHash(const std::filesystem::path& dir);
    std::filesystem::path referenceDirectory();   // where the sets are kept (empty: none)
    // The lock one process holds while it draws a set the others wait for (card 5, the lead's ruling of 31 Dec 07:44).
    // The lock is a file made exclusively, holding its maker's pid and this machine's boot; its holder touches it after
    // each copy it draws. Held: this process made it. Kept: another kept the set while this one waited (keptNow, asked
    // before each wait). Unkept: no lock can be made there (an unwritable folder, or none): the set is drawn and not
    // kept, with one ::warning:: a process, never a wait. A waiter clears a lock at once when its holder is gone, and
    // one untouched for `stale` (a holder that cannot be told, or a pid used again) as a dead process's.
    enum class ReferenceLock
    {
        Held,
        Kept,
        Unkept
    };
    ReferenceLock takeReferenceLock(const std::filesystem::path& lock, const std::function<bool()>& keptNow,
                                    std::chrono::seconds stale = std::chrono::minutes(15),
                                    std::chrono::milliseconds poll = std::chrono::milliseconds(2000));
    // the process a lock names is gone: another machine's or boot's, or no such pid here (false: it lives, or the
    // lock names none it can tell, as one being written, or on Windows)
    bool referenceLockHolderGone(const std::filesystem::path& lock);
    void touchReferenceLock(const std::filesystem::path& lock);   // the holder's mark that it still draws
    // The bang rule's baseline (cuts that send fuel to the pipe, the new ECU's): the largest step of three reference
    // copies with ecu.pops at 0.3, 0.01 K apart in the air (one run of a chaotic engine is no bound: 11.9 to 20.5 measured).
    double referenceStepWithPops(const std::string& build, Kind kind);
    // Where tee::measure::largestStep finds its step: seconds from the span's start.
    double largestStepTime(std::span<const float> x, double rate);

    // Telemetry: every column finite; where the field declares a range, within it; by its quantity, within physical
    // bounds (combo.cpp: telBounds). The failures' names list the fields.
    void judgeTelemetry(const tee::test::Run& run, Verdict& v);

    // The reference's cost on this machine: the default build through the same host, wall seconds a simulated
    // second, measured once a process (the median of three short runs).
    double costOfR();
    // R if this process has measured it already, else 0 (no runs)
    double costOfRIfMeasured();

    // The known failures: reported, not failed (Known.h holds the list).
    // A switch's measured excess at one row's event, filed with its figures from copies (the lead's ruling, 23 Dec 16:12;
    // the form of IE-C's filed rows in Listen.h). Of one of two kinds: "fault" (judged: its page) or "sound", the
    // model's own sharp event (judged: who judged it so, and on what measure). Held while the row's median over its five
    // copies is at or under the ceiling; RED when it rises over it; STALE, SAID (not red: the lead's ruling, 31 Dec
    // 14:44) when that median falls under the record's floor and under the all-off bound, so a record is taken out when
    // its mend lands and cannot outlive it. Its row always plays 40 copies (filedEventsFor). (Not
    // "under 0.90 of the bound": the mild six's cut, median 2.43 over 40 copies against about 2.7, has a median of five
    // under 0.90 of it on about half the nights; the floor and the ceiling are each passed on 0.5 % of nights.) A row with a
    // record always takes its copies. Filed.h holds them; a record is not filed without copies.
    struct Filed
    {
        const char* id;         // "X-092"
        const char* date;       // filed
        const char* owner;      // who mends it, or who keeps it
        const char* kind;       // "fault", "sound", or "near" (near its bound, not yet judged: its owner asked)
        const char* judged;     // a fault: its page; a sound: who judged it so, on what measure
        const char* combo;      // a comboName, exact, or "+a+b": every combination with a and b on (a family)
        const char* build;      // an archetype, exact
        const char* scenario;   // a kindName, exact
        const char* event;      // the event window, exact
        double median;          // its excess at the event, the median over `copies` copies at filing
        double ceiling;         // over it the record has risen: the 99.5th percentile of a median of five over those copies
        double floor;           // under it (and under the all-off bound) the record is stale: their 0.5th percentile
        int copies;             // the copies its figures were drawn from
        const char* what;       // one sentence
        // "click" (the event's worst window, held by median, ceiling and floor), "bimodal" (a row of two humps: held while
        // kBimodalRed or more of its 15 copies are over the bound, stale at kBimodalStale or fewer) or "count" (the event's count of windows
        // over kCountFactor of its reference's, or at or under a quarter of it: held while so, red as stale once it comes
        // back between; median, ceiling and floor unused)
        const char* check = "click";
        // "watch" (the lead's rulings, 31 Dec 16:09 and 18:48): a note and a watch, not a gate. It holds no click: a row its
        // copies judge red is red by its own judging. Its ceiling is a RED ceiling, set no looser than the round's record
        // and with under 1 in 100 false reds for a change that moved nothing: a row its copies pass is RED when its median
        // over 40 is over it AND the 80 pooled with kConfirmCopies fresh draws are too. Else said every night.
    };

    // The count check (the lead's ruling, 24 Dec 23:59 and 09:28): an event's count of windows on the nominal copy over
    // kCountFactor x its reference's median count and at least kCountMore more is red unless a "count" record holds it;
    // from kCountWarn x a warning; a count at or under a quarter of a reference's of at least 4 a warning (a fact about the
    // drive, named once to who can say why). The factor is the data's, not a taste: drawn from the gap of the count list
    // of proof (i)'s night (24 Dec, c4103419, sim 108c8099): 12318 row-events, 10416 of them at 1 x; the ratios run to
    // 3.0 x, none between 3.0 x and 5.0 x, a second gap from 5.8 x to 13.4 x; 4 row-events from 2.5 x to 4 x; 45 over
    // the factor, every one a limiter with car.model on (X-094)
    inline constexpr double kCountFactor = 4.0;
    inline constexpr int kCountMore = 8;
    inline constexpr double kCountWarn = 2.5;
    // The filed record of a row's event (nullptr: none); whether a row has any
    const Filed* filedFor(const std::string& comboName, const std::string& build, const std::string& scenario,
                          const std::string& event, const char* check = "click");
    bool anyFiled(const std::string& comboName, const std::string& build, const std::string& scenario);

    struct Known
    {
        const char* id;        // "X-001"
        const char* date;      // found
        const char* owner;     // the package
        const char* combo;     // a comboName, "*", or "+a+b": every combination with a and b on
        const char* build;     // an archetype, or "*"
        const char* scenario;  // a kindName or a test's name, or "*"
        const char* check;     // a Failure's check, or "*"
        const char* what;      // one sentence
        // the event window a click falls in (part B; the lead's ruling, 26 Nov 11:11), exact, or nullptr: any (every
        // row written before the field: its coverage unchanged)
        const char* event = nullptr;
    };
    // The Known.h records that apply to a row (its combination, build and scenario match), whatever their check and
    // event; and whether one of them holds a failure of that row (its check and event match)
    std::vector<const Known*> knownRecords(const std::string& comboName, const std::string& build, const std::string& scenario);
    bool knownHolds(const Known& record, const Failure& failure);
    // The silent records (the lead's ruling, 28 Nov 21:26): per record and played row, one that holds none of the row's
    // failures. Counted by report() over a case (reset at each case's start), printed at a nightly case's end as
    // "known records silent: N of M played"; never a failure (docs/testing.md)
    void resetSilentKnown();
    int silentKnown();
    int playedKnown();
    void countKnown(int played, int silent);
    const Known* known(const std::string& comboName, const std::string& build, const std::string& scenario,
                       const std::string& check, const std::string& event = std::string());

    // The lead's ruling (23:15): judge's "click-shift-cut" (a step within 42 at an upshift's cut) is the engine's own
    // event for a combination with ecu.model on and fuel.model off; report() accepts it there and nowhere else.
    bool holds(const std::string& comboName, const std::string& sw);   // "all", or one of its '+'-joined names
    bool shiftCutRuled(const std::string& comboName, const Failure& f);

    // Reports a verdict through Catch: each failure that is not known fails the test (FAIL_CHECK), a known one is a
    // WARN naming its finding. Returns how many failures were known.
    int report(const Verdict& v, const std::string& comboName, const std::string& build, const std::string& scenario);
    // What a filed record does for a row at one event (report() acts on it; the lead's ruling, 31 Dec 16:09):
    //   - Holds: the row's click is held (its median over copies at or under the ceiling; and always in a tier
    //     without copies).
    //   - Rose: the row's click with a median over the ceiling: red.
    //   - Watch: the record's ceiling is UNDER the row's bound (X-097 under the timing nudge: 2.203 under 2.302), so it
    //     is a note and a watch, not a gate. It holds nothing: a row its copies judge red is red by its own judging,
    //     and said. A ceiling under the bound is never compared.
    //   - Said: the row does not fail at the event; the record's line is printed every night: its median, how many of
    //     its copies are over the bound, and the unmoved copy 0.
    //   - Stale: the row does not fail at the event and its median is under the floor and the bound: said, not red.
    enum class FiledWord
    {
        None,
        Holds,
        Rose,
        Watch,
        Said,
        Stale,
    };
    FiledWord filedWord(const Verdict& v, const std::string& comboName, const std::string& build, const std::string& scenario,
                        const std::string& event, bool rowFails);
    // The lines a row's filed records say on a night (report() prints them): for each filed event the row does not fail
    // by a click, NEAR or not, its median, its copies over the bound and copy 0, held and said, or stale and said
    // (VER-S, 31 Dec 18:48: X-097's row is NEAR, and its watch line was not printed on the night it was made for)
    std::vector<std::string> filedSaid(const Verdict& v, const std::string& comboName, const std::string& build,
                                       const std::string& scenario);
    // the same lines, each with its word (report() fails the night on a Rose by the word, never by the line's text:
    // VER-S, 31 Dec 20:57)
    struct FiledLine
    {
        FiledWord word;
        std::string line;
    };
    std::vector<FiledLine> filedLines(const Verdict& v, const std::string& comboName, const std::string& build,
                                      const std::string& scenario);

    // ---- fuzzing (FuzzTest.cpp, tools/tee-fuzz) ----

    // A Spec value set by path (under spec), as a scenario's event writes it.
    struct Value
    {
        std::string path;
        double value = 0.0;
    };
    // Every Spec field a fuzzer may set: numbers, switches and choices with a declared range, not hidden, not
    // tables; arrays element by element (path "name[i]").
    struct Field
    {
        std::string path;
        double lo = 0.0, hi = 0.0, def = 0.0;
        bool integer = false;
        bool log = false;
        int choices = 0;       // a choice's options (0: a number); a switch counts as 2
    };
    const std::vector<Field>& fuzzFields();
    // Random values for every field (corners: each at its minimum or its maximum), from a seed.
    std::vector<Value> randomSpec(std::uint64_t seed, bool corners);
    // A run of random driving on a Spec: start, then `seconds` of random pedals, levers and shifts from the seed.
    tee::test::Scenario fuzzScenario(const std::vector<Value>& spec, std::uint64_t seed, double seconds, Times& times);
    // A fuzz run's own judge: finite, no guard, no blast, not silent while it says it runs, not far over budget.
    Verdict judgeFuzz(const tee::test::Run& run, const Times& times);
    // A fuzz row's cost between 4 R and its bound of 8 R: a warning with the row's name and R, never a failure
    void costWarning(const Verdict& v, const std::string& name);
    // A build file holding these values (for a finding's reproduction).
    std::string buildJson(const std::vector<Value>& spec, const std::string& name, const std::string& notes);
} // namespace combo
