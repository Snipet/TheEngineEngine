// host/include/tee/Validation.h: what a build must measure as, and the run that checks it (card C, section 8).
//
// content/validation/<build>.json (docs/formats.md, "A validation"):
//
//   {"format": "tee-validation", "version": 1, "build": "v8", "description": "...",
//    "targets": [
//      {"name": "Warm idle", "scenario": "idle", "tel": "engine.speed", "measure": "mean", "during": [8, 10],
//       "range": [62.8, 94.2], "unit": "rad/s", "fast": true,
//       "source": "a warm V8's idle, 600 to 900 rpm: what makers specify for their V8s"},
//      {"name": "Peak torque", "dyno": {"from": 150, "to": 650, "rate": 60}, "measure": "maxTorque",
//       "range": [500, 680], "unit": "N m", "source": "..."}]}
//
// A target is measured on a scenario (a name under content/scenarios/, or a path) by a telemetry field (max, min,
// mean, last over `during`) or by the audio (peak, rms in dB, step), or on the dyno (a DynoPlan's fields) by maxTorque,
// maxPower, speedAtMaxTorque, speedAtMaxPower or torqueAt (with "at": a speed). Each says where its range comes from in
// words (a textbook's figure, a rule of thumb, a published specification of the kind of engine it stands for). A
// scenario's target may be "relativeTo" a telemetry field (its last value in the same run): a limiter's hold is a
// fraction of the build's own redline. A target
// the program cannot be measured for yet (a telemetry field it lacks) is "not measurable", which is no failure. Each
// scenario and dyno plan is run once for all the targets that share it.
#pragma once

#include "tee/Dyno.h"
#include "tee/Predict.h"
#include "tee/Warm.h"
#include "tee/Timeline.h"

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace tee
{
    struct ValidationTarget
    {
        std::string name;
        std::string scenario;          // a scenario's name or path (one of scenario and dyno)
        bool dyno = false;
        DynoPlan plan;                 // the dyno's
        bool sweep = false;            // measured on a sweep (runDyno) rather than the steady points (Predict.h)
        std::string tel;               // a scenario's telemetry field, or empty for the audio
        std::string audio;             // peak, rms, step
        std::string measure;           // tel: max, min, mean, last; dyno: maxTorque, maxPower, speedAtMaxTorque, ...
        double from = 0.0, to = -1.0;  // a scenario's window, seconds (to < 0: its end)
        double at = 0.0;               // torqueAt's speed
        std::string relativeTo;        // a tel field: the measure is divided by its last value in the same run
        double low = 0.0, high = 0.0;  // the range
        std::string unit;
        std::string source;
        bool fast = false;             // in ctest's subset
        // speedAtMaxTorque and speedAtMaxPower: read as the peak's place (its first span, peakPlace) unless the file
        // says "place": "point" (the highest point's speed, as before 22 Dec: one row, the lead's ruling of 00:40)
        bool placePoint = false;
    };

    struct Validation
    {
        std::string build;             // a build's name under content/builds/, or a path
        std::string description;
        std::vector<ValidationTarget> targets;

        static bool parse(std::string_view json, std::string_view fileName, Validation& validation, std::string& error);
        static bool loadFile(const std::filesystem::path& file, Validation& validation, std::string& error);
    };

    struct ValidationRow
    {
        const ValidationTarget* target = nullptr;
        std::optional<double> measured;   // empty: not measurable (why says why)
        bool pass = false;
        std::string why;
        std::string how;                  // how it was measured, when that is worth saying
        // A failure of the program's invariant in the run it was measured in (the engine diverged: FLAG_FAULT): the
        // row fails whatever it measured, and tee-validate fails the file.
        std::string invariant;
    };

    // A speed at peak read as its place (the lead's ruling, 22 Dec 00:25, amended 00:40): the peak's first span
    // (peakPlace: the points within kPeakShare of the highest, gaps of up to kPeakBridge points bridged) passes when it
    // reaches into the band [low, high] and its centre lies within the band widened by half the band's own width on
    // each side. A plateau wider than its band does not pass by its width alone: its centre must be near the band.
    bool placePasses(const PeakSpan& span, double low, double high);

    // `row` for a speedAtMaxTorque or speedAtMaxPower target on a curve's points (speeds in rad/s; values in N m or W):
    // measured is the first span's centre, judged by placePasses, and `how` says the span, its centre, the highest
    // point's speed and any other top within the share ("two tops"); with placePoint, the highest point's speed judged
    // against the range, as before. No point: not measurable.
    void readPlace(const ValidationTarget& target, const std::vector<double>& speeds, const std::vector<double>& values,
                   ValidationRow& row);

    // Runs `validation` (only its fast targets when `fastOnly`) on `sim`, its build and scenarios found under
    // `content`. False, with `error`, when the build or a scenario cannot be read.
    // `adjust`, when given, changes the build before anything runs (referenceSettings, for the reference's column).
    // A dyno target is measured on the predicted curve's steady points (Predict.h: warm, the exhaust settled, every 15
    // rad/s over the plan's speeds), unless it asks for steps or a sweep ("sweep": true: runDyno, the program's dyno).
    bool runValidation(const std::shared_ptr<Sim>& sim, const Validation& validation, const std::filesystem::path& content,
                       bool fastOnly, std::vector<ValidationRow>& rows, std::string& error,
                       const std::function<void(Build&)>& adjust = {});

    // Every model switch of the build put at the reference's setting (0): Spec switches named "model" or "custom", and
    // those whose help starts "Off: the reference". How many it changed (0: the build is the reference's already; at
    // that setting the simulator is the reference sample for sample: tests/sim/NullTest.cpp).
    int referenceSettings(Build& build);

    // Every Spec field named "model" (a package's switch from the reference's behaviour to its own) at its range's top:
    // every new model on. engine.custom is left as it is (it wants a geometry). How many it changed.
    int modelsOnSettings(Build& build);

    // Columns of rows side by side (the same targets, run on builds that differ in their settings): target, range,
    // a column each with its measure and pass or MISS, source; then which targets each column misses.
    std::string validationColumns(const std::vector<std::string>& titles,
                                  const std::vector<std::vector<ValidationRow>>& columns);

    // The reference's rows and the simulator's side by side: target, range, reference, simulator, source; then which
    // targets each misses.
    std::string validationComparison(const std::vector<ValidationRow>& reference, const std::vector<ValidationRow>& simulator,
                                     bool same);

    // The rows as a table: target, range, measured, pass, source.
    std::string validationTable(const std::vector<ValidationRow>& rows);
} // namespace tee
