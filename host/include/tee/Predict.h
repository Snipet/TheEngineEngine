// host/include/tee/Predict.h: the predicted full-load torque and power curve of a build, made in the background a moment
// after each edit (the dyno ribbon of docs/plan/ui-design.md, section 2: the application's signature).
//
// What it does, and why it is fast enough. A ramp sweep of the real engine runs at a few times real time on one core
// (the V8 at 2 to 4 times), far too slow for "a moment after each edit". This makes steady points instead: the crank is
// held at each of a dozen or so speeds, the engine at full throttle settles for a few of its cycles (two turns of the
// crank, whatever the engine), and the torque is the mean over whole cycles once two cycles in a row agree. The speeds
// are shared out to several worker threads, each with an instance of its own (never the audio thread: the engine the
// person hears keeps playing), coarse speeds first (the ribbon draws those at once), the rest after. A newer request
// cancels the one running at its next block; curves are kept by the build's hash, so an undo answers at once.
//
// The brake. The host's, where it can: after every 32 samples the crank's speed (crank.omega) is put back where it is
// held, and the torque is the inertia (mech.jBase, the flywheel and bench-load dials, as Mechanics::inertia has it)
// times the speed the engine gained over the time: exactly what the bench's step did with that torque, the speed held
// exactly, nothing to settle after a change of speed. The program's own dyno otherwise (tel.engine.torque, ctl.mode
// MODE_DYNO_ENGINE: core/dyno.fm's absorber, its torque dyno.tqAbs averaged over whole cycles): a custom engine
// (engine.custom on) steps its crank with an inertia that varies round the turn, which the host does not model. The
// program's absorber is a 6 Hz speed loop: after a change of speed it needs some 5 to 10 cycles more to settle, and
// near the redline its overshoot meets the limiter. The curve says which brake made it (PredictCurve::brake).
//
// The engine is warm and held so (the coolant at its thermostat, the oil and the chamber's walls as a warm engine's:
// heat.*, when the program has them, put back each cycle as a dyno cell's conditioning holds them): a dyno's curve is
// a warm engine's; the simulator would take minutes to warm, and at full load for minutes it overheats.
//
//   tee::PredictService predict(sim);                    // once; its threads wait
//   predict.request(build);                              // a moment after each edit: the newest wins
//   tee::PredictCurve curve;
//   if (predict.take(curve)) ribbon.show(curve);         // each frame: coarse first (curve.refined false), then refined
#pragma once

#include "tee/Build.h"
#include "tee/Sim.h"

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <list>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace tee
{
    struct PredictOptions
    {
        int threads = 0;              // workers; 0: the machine's cores less one (for the audio and the UI), 1 to 6
        // The speeds' shares, each run in turn on an instance of its own (the k-th, (k + shares)-th, ... of the order),
        // a worker running whole shares: fixed, so a point's history and so the curve are the same whatever the
        // machine's cores (the workers only decide how many shares run at once). 3: a share's instance starts and warms
        // (some 0.2 s), so more shares cost more on fewer cores (the V8's refined curve on 3 workers: 1.29 s with 3,
        // 1.81 with 4, 1.45 with 6), and a machine with more cores runs no more than 3 at once
        int shares = 3;
        int coarse = 6;               // speeds in the first curve
        int points = 16;              // speeds in the refined curve (the coarse ones among them)
        double from = 0.0;            // rad/s; 0: 1000 rpm, or the idle's speed when that is higher
        double to = 0.0;              // rad/s; 0: redlineMarginRpm under the redline (tel.engine.redline)
        // The top speed's margin under the redline when `to` is 0: 300 rpm, so the top point is clear of the limiter
        // (at 100 it sat on it on the economy four, v6-35-na and flat-plane-v8-45, drawing -36, -81, -155 N m)
        double redlineMarginRpm = 300.0;
        // One more point at the redline less this when the speeds are the program's own (to 0): after the grid, measured
        // last, and kept only when the limiter did not act in it (PredictPoint::limited) and it is valid. A peak inside
        // the margin above is then on the curve (P's fit runs, 10 Dec: the turbo four's last point 6500 rpm, 190.8 kW,
        // under its dyno's 199 kW at 6663: the peak read 4 % low, "at the curve's last point"). On a boosted build it
        // is not called settled before boostHuntSeconds, so a hunting boost there is seen and said (VER, 17 Dec: it
        // settled in 29 cycles and, held longer, swung 254 to 304 N m). 0: none (the bakes: their grids are their own).
        // Whether the limiter acts there depends on how the point is reached, not on its speed alone: a big step up in
        // the set speed overshoots into the cut and the limiter's hysteresis holds it (VER, 21 Dec: the economy four's
        // top point is dropped from a grid ending at 6133 rpm, though its 6500 measures 133.9 N m reached from 6300).
        // The stepped dyno reaches a step near the cut the same way, from close below (Dyno.h, DynoPlan::steps).
        double topPointRpm = 100.0;
        std::vector<double> speeds;   // rad/s, ascending: these speeds instead of from, to and points (a bake's own)
        double pedal = 1.0;           // the throttle, 0 to 1
        double tolerance = 0.01;      // two cycles in a row within this share of each other: settled
        std::vector<std::string> fields;   // telemetry read at each point's end ("boost.pressure", "car.wheelSlip[2]")
        int minCycles = 3;            // cycles run at each speed at least (the first is never counted) ...
        int maxCycles = 14;           // ... and at most: a point that has not settled then says so
        // Which brake: "auto" (the host's where it knows the crank's inertia: the reference's crank, engine.custom off;
        // else the program's dyno), "host" or "program" (above).
        std::string brake = "auto";
        // The engine's own rate inside, for the curve only: 0, the program's (96 kHz); 48000 halves the work (the
        // performance session: the V8's and the default build's torque within 1.2 % at worst, 0.1 to 0.3 % typical,
        // only the top octave lost). It needs the program to take TEE_ENGINE_RATE_48000 (a define the service compiles
        // a second Sim with, once; FMinus reads macros only in #ifdef); a program that does not, or a build with boost.model 1 (its machine is built for
        // 96 kHz until it takes the rate), runs at the program's own rate. PredictCurve::innerRate says which.
        double innerRate = 0.0;
        double sampleRate = 96000.0;  // the instances' host rate: the simulator's own, so nothing is resampled
        int block = 32;               // samples a process call (the held brake's step)
        double startSeconds = 0.12;   // the key held at the first speed before full throttle
        bool warm = true;             // start warm (above)
        bool settleExhaust = true;    // bring the exhaust's slow temperatures to where they head (below)
        double holdSeconds = 0.0;     // engine time each point is held at least (a reference's: a minute)
        // Engine time each point runs at least, whatever its torque says. 0: with the intake's and the intercooler's
        // settles none is needed (before them the V12 read some 3 % high near its runners' resonance within a second of
        // a change of speed, and this was 1 s). (b225dea9 put 1 s back for a program between two pushes on which the
        // economy four read 126 against 131 N m; on the next it read 131.2 against 130.9 with none.)
        double minHoldSeconds = 0.0;
        double warmupSeconds = 0.0;   // engine time a fresh instance runs at full throttle mid-range before its first point
        // A knock-limited point (knock control's retard at knockLimit degrees or more in it): the retard is a sawtooth
        // (a step a knock, given back at some 2 degrees a second, ecu/knockctl.fm), and so is the torque, so no two
        // cycles agree. Such a point is the mean over the last two windows of knockWindowSeconds each, settled once the
        // two windows' means agree within the tolerance; it is held knockMostSeconds at most.
        double knockLimit = 0.5;
        double knockWindowSeconds = 1.0;
        double knockMostSeconds = 8.0;
        // A turbo's boost still moving after this much engine time at a point hunts (its gate's loop a limit cycle):
        // the point is then the mean over windows as a knock-limited one, the two windows' boosts agreeing too
        // (PredictPoint::boostHunting). The turbo four at 6700 rpm: its last-two-cycles torque never settled in 10 s.
        double boostHuntSeconds = 1.5;
        std::size_t cacheSize = 64;   // curves kept by key
        // Called on a worker's thread after each point (so: thread-safe), before the next: a bake counts its progress
        // by it and waits there while the ribbon's curve is wanted (CalibrationBakeService::yieldTo). Not in the key.
        std::function<void()> onPoint;
    };

    struct PredictPoint
    {
        double speed = 0.0;           // rad/s, where it was held
        // N m. A settled point: the mean of its settled cycles (Predict.cpp: settledMean); a knock-limited or boost-hunting
        // one: the mean over its last two windows; one that did not settle: the mean of its last windows' worth
        double torque = 0.0;
        double torqueSe = 0.0;        // N m, its standard error (a window's point: half its two windows' difference)
        int settledCycles = 0;        // the cycles in that mean (0: not settled)
        double power = 0.0;           // W
        int cycles = 0;               // cycles run there
        bool settled = false;         // it stopped by its rule (two cycles agreed, no trend over six; or its windows agreed)
        // False when the simulator found its engine diverged during the point (FLAG_FAULT: put at rest afresh): its
        // torque and power are NaN, not to be plotted, and the curve counts it (PredictCurve::faults).
        bool valid = true;
        std::vector<double> fields;   // PredictOptions::fields' values at the point's end, in order
        double knockRetard = 0.0;     // degrees, knock control's retard at the point's end (mean over retarded cylinders)
        // Knock control's retard reached PredictOptions::knockLimit in the point: its torque is the mean over whole
        // windows of the retard's sawtooth (above), whose least and most retard over them are these
        bool knockLimited = false;
        double retardMin = 0.0, retardMax = 0.0;
        // A knock-limited or boost-hunting point's size beside its mean: its counted cycles' least and most torque over
        // the two windows (N m), and the boost's swing over them (Pa, the most less the least; 0 without boost). 0 on a
        // point that settled by its cycles.
        double torqueMin = 0.0, torqueMax = 0.0, boostSpread = 0.0;
        double retardMean = 0.0;      // the mean retard over those windows (else the retard at the point's end)
        bool boostHunting = false;    // its boost hunted: the mean over windows (PredictOptions::boostHuntSeconds)
        // The rev limiter (tel.engine.flags' FLAG_LIMITER; a diesel's governor) acted in a counted cycle: the torque is
        // the cut's, no measure of the engine. Still valid (valid is a fault's), but a bake treats it as missing.
        bool limited = false;
        // A part with hysteresis held a state an upward sweep would not hold here, and letting the speed down to half
        // the point's did not release it (Predict.cpp: approach): the point reads the way the rig came. Never expected
        bool approachForced = false;
        std::vector<double> history;  // each cycle's mean torque there, in order (the first after a change of speed)
    };

    struct PredictCurve
    {
        std::uint64_t key = 0;        // the build's hash with the options'
        std::uint64_t request = 0;    // the request it answers (PredictService::request's number)
        std::vector<PredictPoint> points;   // by speed
        bool refined = false;         // every speed is in (else: the coarse ones, and what is done of the rest)
        bool cached = false;          // answered from the cache
        std::string brake;            // "program": the simulator's dyno mode; "host": the crank held by the host
        double wallSeconds = 0.0;     // from the request to this curve
        double simulatedSeconds = 0.0;   // engine time run for it, over all workers
        double innerRate = 0.0;       // the engine's own rate it ran at (Engine::rate), 0 when the program has none
        int faults = 0;               // points the simulator's FLAG_FAULT made invalid: a failure of its invariant

        bool empty() const noexcept { return points.empty(); }
    };

    // Where a curve's peak is: the one place that decides it, for every reader (the lead's ruling, 22 Dec, on P's
    // p-peak-place-measure.md and C's c-peak-place-predictor.md, amended twice on P's measures). A point is measured to
    // its settle tolerance (and, near a top, sometimes a few per cent off where it was still moving), so on a top
    // flatter than that the highest point is the grid's choice: the six's place of peak power moved 7081 / 7840 / 7241
    // rpm with the grid shifted 8 rpm. So the peak is said by its spans: the points within `share` of its value, each
    // span contiguous but for gaps of up to `bridge` points under the share (one rough point, N1's 7388 some 4 % under
    // both neighbours, does not split a flat top: contiguous alone left 6 of P's 68 rows unstable, bridging two 4),
    // and a separate hump past such a gap a span of its own (three shipped torque curves have two humps within 2 %: on
    // the hot hatch the highest point is in the upper on two grids, the lower on the third). The highest point's span
    // first; the others by their own highest, the higher first.
    enum class PeakOf
    {
        torque,
        power,
    };

    struct PeakSpan
    {
        double from = 0.0;      // rad/s: its first point within the share
        double to = 0.0;        // ... and its last (from == to: one point)
        double centre = 0.0;    // rad/s: (from + to) / 2
        double value = 0.0;     // its highest point's: N m, or W
        double speed = 0.0;     // rad/s, that point's
        int points = 0;         // its points within the share (a bridged gap's are not counted)
        bool openBelow = false; // it reaches the curve's first point read: the plateau may go on below it
        bool openAbove = false; // ... its last: the plateau cut by the curve's end
    };

    struct PeakPlace
    {
        bool found = false;     // false: no point to read (none valid and clear of the limiter)
        double value = 0.0;     // the highest point's: N m, or W
        double speed = 0.0;     // rad/s, the highest point's (the first of equals): what the readers print today
        std::vector<PeakSpan> spans;   // every span within the share, the highest point's first (spans[0])
    };

    // The share's default: twice the settle tolerance (PredictOptions::tolerance, 0.01), P's M3 at 2 %. The bridge's:
    // gaps of up to two points under the share inside one span.
    constexpr double kPeakShare = 0.02;
    constexpr int kPeakBridge = 2;

    // On a predicted curve: its valid points clear of the limiter (PredictPoint::valid, !limited), by speed.
    PeakPlace peakPlace(const PredictCurve& curve, PeakOf quantity, double share = kPeakShare, int bridge = kPeakBridge);
    // On any curve, `values` at `speeds` (rad/s), in rising speed: a stepped dyno's points, the DYNO's trace. A value
    // that is not finite is no point.
    PeakPlace peakPlace(const std::vector<double>& speeds, const std::vector<double>& values, double share = kPeakShare,
                        int bridge = kPeakBridge);

    // The Sim `sim` compiled again with the engine's own rate at `rate` (the define TEE_ENGINE_RATE_<rate>, e.g. TEE_ENGINE_RATE_48000): nullptr, with
    // `error`, when it does not compile or does not take the define (its Engine::rate is not `rate`).
    std::shared_ptr<Sim> simAtInnerRate(const std::shared_ptr<Sim>& sim, double rate, std::string& error);

    // One curve, made now on this thread with `threads` workers (0 as PredictOptions says): what the service does, for
    // tools and tests. False with `error` when the program cannot be braked or played. `cancel` stops it early: false,
    // `error` "cancelled", when it stopped before every point was in (a curve is whole or there is none).
    // `inner`: the Sim at options.innerRate (simAtInnerRate), or nullptr (the program's own rate).
    bool predictCurve(const std::shared_ptr<Sim>& sim, const Build& build, const PredictOptions& options,
                      PredictCurve& curve, std::string& error, const std::atomic<bool>* cancel = nullptr,
                      const std::shared_ptr<Sim>& inner = nullptr);

    // The slow reference the steady points are measured against: one instance, the crank swept from the first speed
    // of `options` to the last at `rate` (rad/s^2) with the same brake, the torque at each of the curve's speeds the mean
    // over the two cycles about it. Slow by design: at 20 rad/s^2 a V8's curve is some 25 s of engine time.
    bool predictRamp(const std::shared_ptr<Sim>& sim, const Build& build, const PredictOptions& options, double rate,
                     PredictCurve& curve, std::string& error);

    class PredictService
    {
    public:
        explicit PredictService(std::shared_ptr<Sim> sim, PredictOptions options = {});
        ~PredictService();
        PredictService(const PredictService&) = delete;
        PredictService& operator=(const PredictService&) = delete;

        // ---- the UI thread ---------------------------------------------------------------------------------------
        // A curve for this build: the one running (if any) is cancelled at its next block and this one starts. Its
        // number, which the curves that answer it carry. From the cache when the build was seen: then take() has it at
        // once, refined.
        std::uint64_t request(const Build& build);
        // Stops what runs; nothing more is taken for it.
        void cancel();
        // The newest curve for the newest request since the last call: the coarse one, then each time more speeds are
        // in, then the refined one. False when there is nothing new.
        bool take(PredictCurve& out);
        bool busy() const noexcept { return busy_->load(); }
        // The busy flag, shared: what another service watches (CalibrationBakeService::yieldTo), valid however long it
        // is kept, false once this service is gone
        std::shared_ptr<const std::atomic<bool>> busyFlag() const noexcept { return busy_; }
        double progress() const noexcept { return progress_.load(); }   // 0 to 1 of the speeds of the one running
        std::string error() const;    // why the newest request has no curve ("" : none)
        // Moves when a curve, the error or busy changes.
        std::uint64_t revision() const noexcept { return revision_.load(); }
        // The curves made for the newest request so far, coarse and partial ones with the refined: take() gives only
        // the newest of them, so a fast machine may hand out the refined one first; this counts them all.
        int curvesMade() const noexcept { return made_.load(); }

        int threads() const noexcept { return threads_; }
        const PredictOptions& options() const noexcept { return options_; }

    private:
        void coordinator();

        std::shared_ptr<Sim> sim_;
        std::shared_ptr<Sim> inner_;   // at options_.innerRate, compiled on the coordinator's first request
        bool innerTried_ = false;
        PredictOptions options_;
        int threads_ = 1;
        std::thread thread_;
        mutable std::mutex mutex_;
        std::condition_variable wake_;
        bool stop_ = false;
        bool waiting_ = false;
        std::string json_;
        std::uint64_t key_ = 0;
        std::uint64_t number_ = 0;
        std::atomic<bool> cancel_{false};
        std::shared_ptr<std::atomic<bool>> busy_ = std::make_shared<std::atomic<bool>>(false);
        std::atomic<double> progress_{0.0};
        std::atomic<std::uint64_t> revision_{0};
        std::atomic<int> made_{0};
        std::list<PredictCurve> cache_;   // newest first
        bool ready_ = false;
        PredictCurve done_;
        std::string error_;
    };

    // The key of a build's curve under these options (what the cache holds it by).
    std::uint64_t predictKey(const Build& build, const PredictOptions& options);
} // namespace tee
