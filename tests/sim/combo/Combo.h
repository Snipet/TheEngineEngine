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

#include <cstdint>
#include <filesystem>
#include <functional>
#include <random>
#include <span>
#include <map>
#include <string>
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
    };
    const char* kindName(Kind k);
    std::vector<Kind> allKinds();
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
        double stepMax = 0.0;       // the largest step over the local level while running
        double dcMax = 0.0;         // the running stretch's mean, as a magnitude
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
        // the lowest (byTimeHigh: the highest) over the copies of the reference's excess at its worst step in [a, b]
        // (absolute seconds); -1 where no copy runs there. Lazy: the copies are played again the first time a case asks
        // (the kept store holds the by-name figures, not the runs), so it reads the same with the store and without it
        std::function<double(double, double)> byTime, byTimeHigh;
        // the script its copies played (the lead's ruling, 29 Nov 00:01: a case is judged only against a reference of
        // its own script; report() checks it against scenarioScript())
        std::string script;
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
    // A reference's bound, played (or read from the kept store under `name`) once a process: its copies at
    // kBoundNudges in a [nightly] case, the 293.15 K copy alone in the default tier; `what` names it in a stall's
    // error and the printed reference line
    const ReferenceBound& referenceBound(const std::string& name, Kind kind, const Archetype* archetype,
                                         const ReferenceCopy& copy, const std::string& what, const std::string& script);
    // The nudges a reference's copies are drawn at: kBoundNudges in a [nightly] case, the 293.15 K copy alone otherwise
    std::vector<double> referenceNudges(bool nightly);
    // A targeted case's reference copy (TargetsTest; the lead's ruling, 29 Nov 02:55: one construction for every
    // reference): the case's own timeline with the switches under test off, `off()`, with ecu.pops 0.3 where the case
    // sends fuel to the pipe (`pops`: card H's ruling, 15:26), its air at 293.15 + dT, its times `times`. Played through
    // ownReference at referenceNudges() and bounded by copyBound(), as every reference is.
    ReferenceCopy baselineCopy(std::function<tee::test::Scenario()> off, const Times& times, bool pops);
    // A reference of a case's OWN script (the lead's ruling, 29 Nov 00:01): `copy` plays that script at a nudge with
    // every switch off; kept in the store under `name` like any reference, its script named `script`
    const ReferenceBound& ownReference(const std::string& name, const Archetype* archetype, const ReferenceCopy& copy,
                                       const std::string& script);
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
