// ui/app/host/HostSources.h: the frame's DynoSource and ScopeSource over card C's host (built only where the host
// library is: target tee_ui_build, the root's build). The shell makes them beside the frame (docs/handoffs/u1-frame.md):
//
//     tee::ui::ServiceDyno dyno(simAdapter.host().sim(), simAdapter.build());
//     tee::ui::SimScope scope(simAdapter.host());
//     auto frame = tee::ui::makeAppFrame(doc, units, player, services, &dyno, &scope);
//
// ServiceDyno: the predicted curve from card C's tee::PredictService (steady points, warm engine, several workers;
// coarse first, then filled in, then refined; a build seen before at once from its cache), asked kQuiet after the build
// last changed; predicted() is the newest curve for the build as it stands (coarse, partial or refined), before() the
// last refined curve of the build before the edit, for a drag from before it began (the ghost: ui/app/BeforeCurve.h). The runs a person starts on the DYNO workspace go to
// tee::DynoService (a real sweep, watched as it draws). SimScope: SimHost::scope() read by name ("pressure", "volume",
// ..., the fields of sim/spec/scope.fm), the per-degree arrays cut to `degrees`, the pipe's to `pipePoints`;
// generation() itself asks the host for a newer copy, so a reader that waits for it to move gets one. UI thread.
#pragma once

#include "app/BakeStatus.h"
#include "app/BeforeCurve.h"
#include "app/Workspace.h"

#include "tee/Bake.h"
#include "tee/Build.h"
#include "tee/Dyno.h"
#include "tee/Predict.h"
#include "tee/SimHost.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace tee::ui
{
    class ServiceDyno final : public DynoSource
    {
    public:
        // `plan`: the runs' (DynoRequest fills from, to, rate, pedal, steps); `predict`: the predicted curve's.
        ServiceDyno(std::shared_ptr<tee::Sim> sim, const tee::Build& build, tee::DynoPlan plan = {},
                    tee::PredictOptions predict = {});

        void tick(float dt) override;
        const DynoTrace& predicted() const override { return predicted_; }
        const DynoTrace& before() const override { return before_.before(); }
        bool busy() const override { return quiet_ > 0.0 || predict_.busy(); }
        // (the whole curve, not its coarse one: the predictor can be done, and no longer busy, with its last not yet taken)
        bool predictedCurrent() const override { return refined_ && predictedFor_ == build_.hash(); }
        double progress() const override { return predict_.busy() ? predict_.progress() : 0.0; }
        std::string error() const override { return predict_.error(); }
        std::uint64_t revision() const override { return revision_; }
        int runCount() const override { return static_cast<int>(runs_.size()); }
        const DynoTrace& run(int i) const override { return runs_[static_cast<std::size_t>(i)]; }
        bool startRun(const DynoRequest& r) override;
        bool running() const override { return running_; }
        void stopRun() override;
        std::string runError() const override { return runError_; }
        bool refined() const noexcept { return refined_; }   // predicted() is the refined curve
        // The build's hash predicted() is of (0: none yet): GARAGE's card shows this curve for the current build while
        // the document's hash is this one (the one source for a build's power, the owner's 5.1).
        std::uint64_t predictedFor() const noexcept { return predictedFor_; }
        const tee::PredictService& predictor() const noexcept { return predict_; }   // for ServiceBake::yieldTo
        std::uint64_t requests() const override { return requests_; }

        static DynoTrace traceOf(const tee::DynoCurve& c, std::string name);
        // `fields`: the names of PredictOptions::fields, in order (each point's PredictPoint::fields), carried as the
        // trace's fields and values (the cursor's card, the band under the plot); none: none carried.
        static DynoTrace traceOf(const tee::PredictCurve& c, std::string name, const std::vector<std::string>& fields = {});
        static constexpr double kQuiet = 0.25;   // seconds after the last edit before a curve is asked for

    private:
        const tee::Build& build_;
        tee::DynoPlan plan_;
        std::shared_ptr<tee::Sim> sim_;
        tee::PredictService predict_;
        std::unique_ptr<tee::DynoService> runner_;
        DynoTrace predicted_;
        BeforeCurve before_;
        std::vector<DynoTrace> runs_;
        std::string runName_, runSource_, runError_;
        bool runStepped_ = false;   // the run under way is stepped (its walls said), else a sweep (-1)
        std::uint64_t seen_ = 0, revision_ = 1, request_ = 0, predictRevision_ = 0;
        std::uint64_t requestedHash_ = 0, predictedFor_ = 0;   // the build's hash at the request; predicted()'s
        double quiet_ = 0.0;
        std::uint64_t requests_ = 0;
        bool running_ = false, first_ = true, refined_ = false;
    };

    class SimScope final : public ScopeSource
    {
    public:
        explicit SimScope(tee::SimHost& host);
        int find(std::string_view name) const override;
        int read(int handle, float* out, int max) override;
        // Asks the host for its newest copy (keeping it copying while someone looks) and moves when one is newer.
        std::uint64_t generation() const override;

    private:
        void poll() const;
        double scalar(std::string_view name) const;
        tee::SimHost& host_;
        std::vector<const tee::FieldInfo*> fields_;
        mutable tee::ScopeFrame frame_;
        mutable bool have_ = false;
        mutable std::uint64_t lastBlock_ = 0, generation_ = 0;
    };

    // The calibration baked in the background (card C's CalibrationBakeService, 879c59f2: the intake cam, then the
    // knock limit; TUNE's "spark map" line): tick() on the UI thread once a frame. After each change of the build (its
    // hash: an edit, an undo, a load) it considers the build: a stale table is set aside at once (knockLimitAuto and/or
    // camInAuto on, a Build write each) and a bake asked, debounced; what finished is applied while still the build's
    // (the cam, then the spark, an undo step each). state(): "no table", "waiting to bake", "baking", "baked, to apply",
    // "baked", "bake failed" (error() says why); while baking, "baking spark map", "baking cam", "baking spark map
    // again" (stage()). The shell makes one beside ServiceDyno and fills FrameServices::sparkMap from it.
    // The host's bake state as the interface's phase (ServiceBake::status()). Ready, a bake done whose tables tick() has not
    // yet written, is `applying`: working, not settled (C, 10 Dec: read as baked it let Settled come a tick early).
    // Current is baked, or checked when the tables taken were a cached bake checked on this program.
    BakeStatus::Phase bakePhaseOf(tee::KnockBakeState state, bool lastWasChecked) noexcept;

    class ServiceBake
    {
    public:
        ServiceBake(std::shared_ptr<tee::Sim> sim, tee::Build& build, tee::CalibrationBakeOptions options = {});
        void tick();
        // While `dyno`'s predictor is busy, the bake waits between its points (the ribbon's curve first). Safe in either
        // order of destruction: the service keeps the predictor's shared busy flag, not the predictor (card C's).
        void yieldTo(const ServiceDyno& dyno) { bakes_.yieldTo(dyno.predictor()); }
        void stopYielding() { bakes_.stopYielding(); }
        // The service's words; while baking or checking, its stage and its count ("baking cam 23 of 42", "checking spark
        // map 3 of 9"); done, "baked" or "calibration checked" (a cached bake checked on this program).
        std::string state() const;
        // The same as fields, for the words (app/BakeStatus.h; card C's tee::BakeStatus mapped: the stale tables in play,
        // the rest, a restart's field by its label, the stages kept). FrameServices::bakeStatus serves it.
        BakeStatus status() const;
        // The build's knock-limit table, while it is the one last applied here: its cells still knocking after the
        // corrections, [speed][load] on its grid (empty: none, or a table this service did not make, whose cells it does
        // not know); and how many.
        std::vector<std::vector<bool>> stillKnocking() const;
        int stillKnockingCells() const;
        std::string error() const;
        std::uint64_t revision() const noexcept { return bakes_.revision() + applied_; }   // moves with each point too
        // Told of each of the bake's own writes into the build (its tables applied; a stale table set aside as it is
        // considered): the build's hash before it and after it (the document keeps a build dirty only from the bake
        // clean: files::BuildFile::absorbBake). UI thread.
        std::function<void(std::uint64_t before, std::uint64_t after)> wrote;

    private:
        // The service's "last" (its cells, whether it was checked) is of the tables it applied last, whatever build the
        // document has held since: said only while the build has those very tables.
        std::vector<std::vector<double>> tables() const;
        bool checked() const { return bakes_.lastWasChecked() && !appliedTables_.empty() && tables() == appliedTables_; }

        std::shared_ptr<tee::Sim> sim_;
        tee::Build& build_;
        tee::CalibrationBakeService bakes_;
        std::vector<std::vector<double>> appliedTables_;   // tables() as the last apply left them
        std::uint64_t seen_ = 0, applied_ = 0;
        bool first_ = true;
        std::string applyError_;
    };
}
