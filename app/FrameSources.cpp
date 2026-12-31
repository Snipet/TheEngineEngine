// app/FrameSources.cpp: FrameSources.h.
#include "FrameSources.h"

#if defined(TEE_HAS_UI_FRAME)

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"

#include "app/host/HostSources.h"
#include "kit/bind/host/BuildDoc.h"
#include "tee/SimHost.h"
#include "tee/Telemetry.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <thread>

namespace tee::app
{
    LateDyno::LateDyno(player::SimAdapter& player, tee::DynoPlan plan) : player_(player), plan_(std::move(plan)) {}
    LateDyno::~LateDyno() = default;

    void LateDyno::tick(float dt)
    {
        if (player_.ready())
            if (std::shared_ptr<Sim> now = player_.host().sim(); now != nullptr)
            {
                // the full-rate program of what plays, once the curve is wanted; asked anew when another plays, before
                // the last is let go (a QUALITY change then finds the same object: FullRateProgram.h)
                const bool wanted = askNow_ || !wanted_ || wanted_();
                askNow_ = false;   // (asked once, a program playing: held from now on, or already held)
                if (wanted && (now != playing_ || !full_))
                {
                    full_ = tee::FullRateProgram::of(now);
                    playing_ = std::move(now);
                }
                if (full_ && full_->ready())
                    if (std::shared_ptr<Sim> program = full_->program(); program != nullptr && program != on_)
                    {
                        auto made = std::make_unique<ui::ServiceDyno>(program, player_.build(), plan_);
                        service_ = made.get();
                        inner_ = std::move(made);    // (a run of the old program, if any, goes with it)
                        on_ = std::move(program);
                        made_ += 1000;               // a revision past the ones said before
                    }
            }
        if (inner_)
            inner_->tick(dt);
    }

    const ui::DynoTrace& LateDyno::predicted() const { return inner_ ? inner_->predicted() : none_; }
    const ui::DynoTrace& LateDyno::before() const { return inner_ ? inner_->before() : none_; }
    bool LateDyno::busy() const
    {
        if (full_ && !full_->ready())
            return true;   // the full-rate program being compiled (ECONOMY): a curve is coming
        return inner_ ? inner_->busy() : !player_.ready() && player_.compileError().empty();
    }
    bool LateDyno::predictedCurrent() const { return inner_ && inner_->predictedCurrent(); }
    double LateDyno::progress() const { return inner_ ? inner_->progress() : 0.0; }
    std::string LateDyno::error() const
    {
        if (full_ && !full_->ready() && !inner_)
            return "Preparing the curve: the engine at its full rate, a few seconds";
        if (full_ && full_->ready() && full_->program() == nullptr)
            return full_->error();
        if (inner_)
            return inner_->error();
        // the engine ready, the curve not asked for yet: nothing shown reads it (VER-S, 31 Dec: it said "being
        // compiled"). FP's words to settle, as the preparing's above
        if (player_.ready() && !full_)
            return "No curve yet: it is made once the ribbon, DYNO, GARAGE, CAR or AIR is open";
        return player_.compileError().empty() ? std::string("the engine is being compiled") : player_.compileError();
    }
    std::uint64_t LateDyno::revision() const { return inner_ ? made_ + inner_->revision() : 1; }
    int LateDyno::runCount() const { return inner_ ? inner_->runCount() : 0; }
    const ui::DynoTrace& LateDyno::run(int i) const { return inner_ ? inner_->run(i) : none_; }
    bool LateDyno::startRun(const ui::DynoRequest& r) { return inner_ && inner_->startRun(r); }
    bool LateDyno::running() const { return inner_ && inner_->running(); }
    void LateDyno::stopRun()
    {
        if (inner_)
            inner_->stopRun();
    }

    LateBake::LateBake(player::SimAdapter& player, const LateDyno& dyno, std::filesystem::path cache,
                       std::filesystem::path scenarios, bool lowered)
        : player_(player), dyno_(dyno), cache_(std::move(cache)), scenarios_(std::move(scenarios)), lowered_(lowered)
    {
    }
    LateBake::~LateBake()
    {
        inner_.reset();         // before the program it bakes with
    }

    void LateBake::tick()
    {
        if (player_.ready() && !player_.qualitySwitching())
            if (std::shared_ptr<Sim> now = player_.host().sim(); now != nullptr && now != made_)
            {
                // what the old service's bake was saying, before it goes: a QUALITY change carries it across
                const ui::BakeStatus was = inner_ ? status() : ui::BakeStatus{};
                inner_.reset();
                tee::CalibrationBakeOptions options;
                options.cacheDirectory = cache_;
                options.idleScenarios = scenarios_;     // C's verified reuse: a cached cam map checked on a warm idle
                options.lowered = lowered_;
                inner_ = std::make_unique<ui::ServiceBake>(now, player_.build(), options);
                // the reason the new service's bake is said to have (FrameSources.h, carried_):
                //  - a program whose tables are keyed otherwise than the last one's (a compile of sim/ played anew,
                //    Sim::bakeHash): the simulator's, whatever was said before: a new event;
                //  - a program keyed the same (a QUALITY change: the rate is left out of the keys) while the old bake
                //    worked: the reason the old one showed, carried across and never changed (the lead, 24 Dec: QUALITY
                //    is a preference, never a bake's cause; VER-S's path: a changed sim/, an edit, then QUALITY keeps the
                //    edit's words and does not go back to the simulator's); none shown, none carried (an edit's own bake);
                //  - anything else (the first program; a QUALITY change with nothing to bake): none
                if (made_ != nullptr && now->bakeHash() != made_->bakeHash())
                    carried_ = "the simulator";
                else if (made_ != nullptr && was.working())
                    carried_ = was.restartedBy;
                else
                    carried_.clear();
                inner_->wrote = [this](std::uint64_t before, std::uint64_t after) {
                    if (wrote)
                        wrote(before, after);
                };
                made_ = std::move(now);
                yieldedTo_ = nullptr;
            }
        // the bake waits between its points while the ribbon's curve is wanted: told again whenever either is made
        // (it keeps the predictor's shared busy flag, so either may go first)
        if (inner_ && dyno_.service() != nullptr && dyno_.service() != yieldedTo_)
        {
            inner_->yieldTo(*dyno_.service());
            yieldedTo_ = dyno_.service();
        }
        if (inner_)
            inner_->tick();
        if (!carried_.empty() && inner_)
        {
            const ui::BakeStatus::Phase p = inner_->status().phase;
            if (p == ui::BakeStatus::Phase::baked || p == ui::BakeStatus::Phase::checked || p == ui::BakeStatus::Phase::failed)
                carried_.clear();   // the bake it named is done (or there was none): a later one says its own
        }
    }

    std::vector<std::vector<bool>> LateBake::stillKnocking() const
    {
        return inner_ ? inner_->stillKnocking() : std::vector<std::vector<bool>>();
    }

    ui::BakeStatus LateBake::status() const
    {
        if (!inner_)
            return ui::bakeStatusOf(std::string("waiting to bake"));
        ui::BakeStatus b = inner_->status();
        if (!carried_.empty() && b.working() && b.restartedBy.empty())
            b.restartedBy = carried_;
        return b;
    }

    std::string LateBake::state() const
    {
        return inner_ ? inner_->state() : std::string("waiting to bake");
    }

    bool waitForCurve(ui::DynoSource& dyno, double seconds)
    {
        const auto start = std::chrono::steady_clock::now();
        float dt = 0.5f;            // the first tick lets the quiet time after the last edit pass at once
        while (dyno.predicted().empty())
        {
            dyno.tick(dt);
            dt = 0.02f;
            if (!dyno.error().empty() && !dyno.busy())   // (a dyno that cannot run says so at once)
                return false;
            if (std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count() > seconds)
                return false;
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        return true;
    }

    // ---- the services ---------------------------------------------------------------------------------------------
    namespace
    {
        // The frame's modes (0 bench, 1 dyno, 2 drive) and the simulator's (MODE_BENCH 0, MODE_DRIVE 1,
        // MODE_DYNO_ENGINE 2).
        int toSim(int frameMode) { return frameMode == 1 ? 2 : frameMode == 2 ? 1 : 0; }
        int toFrame(int simMode) { return simMode == 2 ? 1 : simMode == 1 ? 2 : 0; }
    }

    void addShellServices(ui::FrameServices& s, player::SimAdapter& player, input::Controls& controls,
                          const std::function<float()>& level)
    {
        s.simLoad = [&player] { return static_cast<float>(player.load()); };
        s.simLoadPeak = [&player] { return static_cast<float>(player.hostStats().loadPeak); };   // (0 until ready)
        // the host's verdict on the load (1 fits, 0 tight, -1 over: "fits" while nothing plays yet, its stats all 0) and
        // the callbacks that came late since load (dropouts)
        s.loadFits = [&player] { return player.ready() ? static_cast<int>(player.hostStats().fits) : 1; };
        s.dropouts = [&player] { return static_cast<long>(player.hostStats().lateCallbacks); };
        // START is disabled while the engine's machine code is being made (SimAdapter::ready)
        s.engineReady = [&player] { return player.ready(); };
        s.quality = [&player] { return player.quality(); };
        s.setQuality = [&player](int q) { player.requestQuality(q); };
        // TUNE's BAKE: ctl.bakeMaps pressed once, where the host's Controls carry it (card C's SimControls does not
        // yet: then none, and TUNE says so)
        if (player.hasControl("bakeMaps"))
            s.bakeMaps = [&player] { player.pressCounter("bakeMaps"); };
        s.mode = [&controls] { return toFrame(controls.driver().settings().mode); };
        s.setMode = [&controls](int m) { controls.driver().setMode(toSim(m)); };
        s.clutch = [&controls](float v) { controls.driver().setClutchStrip(v, v >= 0.0f); };
        if (level)
            s.outputLevel = level;
    }

    void addFileServices(ui::FrameServices& s, files::BuildFile& file, const files::BuildLibrary& library)
    {
        s.buildName = [&file] {
            const std::string t = file.title();
            return t.size() > 2 && t.compare(t.size() - 2, 2, " *") == 0 ? t.substr(0, t.size() - 2) : t;
        };
        s.unsaved = [&file] { return file.dirty(); };
        s.builds = [&library] {
            std::vector<std::string> names;
            for (const files::BuildSummary& b : library.list())
                names.push_back(b.name);
            return names;
        };
        s.load = [&file, &library](const std::string& name, std::string& error) {
            std::vector<std::string> warnings;
            return library.load(file, name, warnings, error);
        };
        s.save = [&file, &library](const std::string& name, std::string& error) { return library.save(file, name, error); };
    }
}

#endif
