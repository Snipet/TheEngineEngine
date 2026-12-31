// app/FrameSources.h: the shell's share of what the interface's frame (ui/app/AppFrame.h) is given over the simulator.
// The Scope and the dyno are U1's (ui/app/host/HostSources.h: SimScope, ServiceDyno); the build's own services are
// J2's (ui/kit/bind/host/BuildDoc.h: buildServices). Here:
//
//   addShellServices  the simulator's load, the cockpit's mode and clutch, the output's level
//   addFileServices   the build's name, its unsaved flag and the garage's list, load and save over the document on
//                     disk and the library (shell/files/BuildFiles.h)
//   waitForCurve      tee-headless's --dyno-wait: the dyno ticked until its first curve is in (or an error, or time)
//
// UI thread only. Compiled into the executables that have the frame (TEE_HAS_UI_FRAME).
#pragma once

#include "tee/FullRateProgram.h"

#if defined(TEE_HAS_UI_FRAME)

#include "app/Workspace.h"
#include "tee/Dyno.h"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace tee::input
{
    class Controls;
}

namespace tee::player
{
    class SimAdapter;
}

namespace tee::files
{
    class BuildFile;
    class BuildLibrary;
}

namespace tee
{
    class Sim;
}

namespace tee::ui
{
    class ServiceBake;
    class ServiceDyno;
}

namespace tee::app
{
    // `level` is the output's level (0..1) for the top bar; empty: the telemetry's peak.
    void addShellServices(ui::FrameServices& services, player::SimAdapter& player, input::Controls& controls,
                          const std::function<float()>& level = {});

    // In place of the plain ones of ui::buildServices: a build loaded or saved from the frame is the document's file,
    // and its star is the dirty flag's.
    void addFileServices(ui::FrameServices& services, files::BuildFile& file, const files::BuildLibrary& library);

    // The frame's dyno while the engine's machine code is still being made (SimAdapter::ready): U1's ServiceDyno,
    // made once there is a program to run (it needs one when it is made); until then no curve, and a sentence saying
    // why. UI thread.
    class LateDyno final : public ui::DynoSource
    {
    public:
        // `plan`: the runs' (ServiceDyno's), the default in the application; another for a test of what a run does then.
        explicit LateDyno(player::SimAdapter& player, tee::DynoPlan plan = {});
        ~LateDyno() override;
        void tick(float dt) override;
        const ui::DynoTrace& predicted() const override;
        const ui::DynoTrace& before() const override;
        bool busy() const override;
        bool predictedCurrent() const override;
        double progress() const override;
        std::string error() const override;
        std::uint64_t revision() const override;
        int runCount() const override;
        const ui::DynoTrace& run(int i) const override;
        bool startRun(const ui::DynoRequest& r) override;
        bool running() const override;
        void stopRun() override;
        std::string runError() const override { return inner_ ? inner_->runError() : std::string(); }
        // U1's ServiceDyno once made (the bake yields to its predictor); null until the engine's compile is in.
        const ui::ServiceDyno* service() const noexcept { return service_; }
        // Whether its curve is wanted now, asked at each tick (the application's: the frame's ribbon open, or a
        // workspace that reads the curve shown: DYNO, GARAGE, CAR or AIR). While it is not, the full-rate program is not
        // asked for: at ECONOMY a person who folds the ribbon and opens none of those pays no compile and no memory for
        // it (the lead's ruling (a), 24 Dec). None: wanted (a run with no frame).
        void wantWhen(std::function<bool()> wanted) { wanted_ = std::move(wanted); }
        // Its curve wanted now, whatever the rule says: the program is asked at the next tick (a wait for the curve:
        // tee-headless's --dyno-wait, waitForCurve). Once asked it is held, as any asked program is.
        void askNow() noexcept { askNow_ = true; }
        // The program its curves are made on (the full-rate one); null until made. A test's read.
        const std::shared_ptr<Sim>& program() const noexcept { return on_; }

    private:
        player::SimAdapter& player_;
        tee::DynoPlan plan_;
        std::unique_ptr<ui::DynoSource> inner_;
        const ui::ServiceDyno* service_ = nullptr;
        ui::DynoTrace none_;
        std::uint64_t made_ = 0;
        // A measure of a build is a function of the build, not of its history (the lead's ruling of 24 Dec, M's find):
        // the dyno makes its curves on the playing program's FULL-RATE program (C's tee::FullRateProgram: at FULL the
        // program itself; at ECONOMY one compile, shared with the bake and GARAGE), and is made again only when that
        // program changes (a compile of sim/ played anew). A QUALITY change finds the same program: nothing is made
        // again and the card keeps its curve and its runs.
        std::shared_ptr<Sim> playing_;                   // the program last seen playing
        std::shared_ptr<tee::FullRateProgram> full_;     // its full-rate program, asked for once wanted
        std::shared_ptr<Sim> on_;                        // the program inner_ was made on
        std::function<bool()> wanted_;
        bool askNow_ = false;
    };

    // TUNE's spark map (card C's knock-limit bake through U1's ServiceBake): made once there is a program (the engine's
    // compile in), made again when the host plays another (a QUALITY change); ticked once a frame on the UI thread.
    // Until then its state is "waiting to bake". The document (SimAdapter::build) is one object for the whole run.
    class LateBake
    {
    public:
        // `cache`: the bakes' folder (CalibrationBakeOptions::cacheDirectory); empty: none.
        // `dyno`: the ribbon's, whose predictor the bake yields to (between its points while a curve is wanted).
        // `scenarios`: content/validation/scenarios (CalibrationBakeOptions::idleScenarios: the warm idle a reused cam
        // map is checked with); empty: no cam map is reused.
        // `lowered`: the bake below our own audio and frame (CalibrationBakeOptions::lowered, C's): the application's,
        // where an audio device plays; false where there is none (tee-headless, --no-audio): nothing of ours to yield to
        LateBake(player::SimAdapter& player, const LateDyno& dyno, std::filesystem::path cache,
                 std::filesystem::path scenarios, bool lowered = true);
        ~LateBake();
        void tick();
        bool lowered() const noexcept { return lowered_; }   // the bakes it makes below our audio (a test's read)
        std::string state() const;
        // The same as fields (U1, 27 Nov: the bake across edits' words); before a program, resting. A bake begun by a new
        // simulator says so: restartedBy "the simulator" ("restarted: the simulator changed"), while it works; across a
        // QUALITY change the reason shown is carried over unchanged (carried_).
        ui::BakeStatus status() const;
        std::vector<std::vector<bool>> stillKnocking() const;
        // Told of the bake's own writes into the build (ServiceBake::wrote), whichever program's bake made them.
        std::function<void(std::uint64_t before, std::uint64_t after)> wrote;

    private:
        player::SimAdapter& player_;
        const LateDyno& dyno_;
        std::filesystem::path cache_, scenarios_;
        bool lowered_ = true;
        std::shared_ptr<Sim> made_;
        const ui::ServiceDyno* yieldedTo_ = nullptr;
        std::unique_ptr<ui::ServiceBake> inner_;
        // The reason a new program's bake is said to have, until that bake ends (baked, checked or failed), or at once
        // when there is none to make (the lead's rulings of 24 Dec on ECONOMY, the words settled with C and VER-S):
        //   - a program whose tables are keyed otherwise than the last one's (Sim::bakeHash: a compile of sim/ played
        //     anew): "the simulator" ("restarted: the simulator changed"), whatever was said before: a new event;
        //   - a QUALITY change (the tables keyed the same: the rate is left out) while the old bake worked: the reason it
        //     showed, carried across and never changed: QUALITY is a preference, never a bake's cause, and the newest
        //     reason the person read is still true (a changed sim/, an edit over it, then QUALITY: the edit's words stay);
        //     none shown, none carried (an edit's own fresh bake says no reason before or after);
        //   - otherwise none: the first program, or a QUALITY change with nothing to bake.
        // The service's own reason (an edit restarting its bake) is said over it, as before.
        std::string carried_;
    };

    // Ticks `dyno` (this machine's time) until a predicted curve is in, it reports an error, or `seconds` pass. True:
    // a curve is in.
    bool waitForCurve(ui::DynoSource& dyno, double seconds);
}

#endif
