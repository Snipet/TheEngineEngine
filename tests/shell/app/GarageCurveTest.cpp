// tests/shell/app/GarageCurveTest.cpp: one source for a build's power (the owner's report 5.1; the lead's ruling, 10 Dec):
// GARAGE's card shows the predictor's curve (the default PredictOptions: to the redline less 300, steady, warm), not a
// sweep cut at 6,207 rpm. The current build's card is DYNO's predicted curve itself, and says so ("predicted, to N rpm",
// "of the unsaved edits" while unsaved); another build's is the same predictor on its file, the chosen card's first;
// a QUALITY change keeps them (the cards are of the full-rate program, the same across it); a peak at a curve still
// rising at its end is marked. Over the application's own frame (app::makePanel over the simulator), its engine and
// panel frames ticked.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "GarageLibrary.h"

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"

#include "app/AppFrame.h"
#include "views/garage/GarageWorkspace.h"
#include "tee/Build.h"
#include "tee/Dyno.h"
#include "tee/Predict.h"
#include "tee/SimHost.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <cstdio>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;

    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        app::Shown shown;
        std::unique_ptr<funkgui::HeadlessHost> host;
        ui::GarageWorkspace* garage = nullptr;

        Rig()
        {
            options.engine = "sim";
            options.sim = TEE_SOURCE_SIM_DIR;
            engine = app::loadEngine(options, 48000.0);
            REQUIRE(engine.error.empty());
            REQUIRE(engine.sim != nullptr);
            REQUIRE(engine.sim->waitReady(120.0));
            controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
            shown = app::makePanel(options, engine, *controls, false);
            REQUIRE(shown.problem.empty());
            REQUIRE(shown.document != nullptr);
            REQUIRE(shown.dynoPredicted);
            host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
            host->tick(2);
            const std::vector<std::string> ids = shown.workspaces();
            for (std::size_t i = 0; i < ids.size(); ++i)
                if (ids[i] == "garage")
                {
                    shown.showWorkspace(static_cast<int>(i));
                    garage = dynamic_cast<ui::GarageWorkspace*>(&frame()->workspace(static_cast<int>(i)));
                }
            REQUIRE(garage != nullptr);
            for (int i = 0; i < 5; ++i)
                tick();   // the application's library taken in (GarageWorkspace::step)
        }

        ui::AppFrame* frame() const { return dynamic_cast<ui::AppFrame*>(shown.panel.get()); }

        void tick()
        {
            engine.frame();
            if (shown.frame)
                shown.frame();
            host->tick(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        // Frames until `done`, `most` seconds at most: the seconds it took, or a negative number when it did not come.
        double until(const std::function<bool()>& done, double most)
        {
            const auto t0 = Clock::now();
            while (!done())
            {
                if (std::chrono::duration<double>(Clock::now() - t0).count() > most)
                    return -1.0;
                tick();
            }
            return std::chrono::duration<double>(Clock::now() - t0).count();
        }

        // The card by its id, asked anew each time (the library's list is remade as it changes).
        const ui::garage::BuildSummary* card(const std::string& id) const
        {
            for (const ui::garage::BuildSummary& b : garage->library().builds())
                if (b.id == id)
                    return &b;
            return nullptr;
        }
        const ui::garage::BuildSummary* current() const
        {
            for (const ui::garage::BuildSummary& b : garage->library().builds())
                if (b.current)
                    return &b;
            return nullptr;
        }
        // The current build's card shows DYNO's predicted curve as it stands now
        bool currentIsDynos() const
        {
            const ui::garage::BuildSummary* b = current();
            const ui::DynoTrace& d = shown.dynoPredicted();
            return b != nullptr && !d.empty() && !b->curve.empty() && b->curve.speed == d.speed && b->curve.power == d.power
                   && b->curve.torque == d.torque;
        }
    };

    constexpr double kOldCeiling = 650.0;   // rad/s: the sweep's fixed top (DynoPlan{}), 6,207 rpm
}

TEST_CASE("GARAGE's card of the current build is DYNO's predicted curve, and says what it is of",
          "[app][garage][power]")
{
    Rig rig;
    // a shipped whole build opened, as GARAGE's LOAD opens it: the current build
    std::string first;
    for (const ui::garage::BuildSummary& b : rig.garage->library().builds())
        if (b.part == ui::garage::Part::whole && !b.user && b.id.find("first.json") != std::string::npos)
            first = b.id;
    REQUIRE_FALSE(first.empty());
    std::string why;
    REQUIRE(rig.garage->library().load(first, ui::garage::Part::whole, why));
    REQUIRE(rig.until([&] { return rig.currentIsDynos(); }, 300.0) >= 0.0);
    const ui::garage::BuildSummary* b = rig.current();
    REQUIRE(b != nullptr);
    const ui::DynoTrace& d = rig.shown.dynoPredicted();
    CHECK(b->curve.peakPower().value == d.peakPower().value);
    CHECK(b->curve.peakPower().speed == d.peakPower().speed);
    CHECK(b->curve.peakTorque().value == d.peakTorque().value);
    const std::string source = ui::garage::curveSource(*b, rig.garage->library().unsaved());
    INFO(source);
    CHECK(source.rfind("predicted, to ", 0) == 0);
    CHECK(source.find("unsaved") == std::string::npos);

    // the owner's edit, unsaved: the card follows DYNO's curve of the edited build, and says it is of the unsaved edits
    Build& build = rig.shown.document->build();
    for (const FieldInfo& f : build.fields().all())
        if (f.path == "spec.engine.compression")
        {
            REQUIRE(build.set(f.path, build.get(f.path) + 0.5));
            break;
        }
    REQUIRE(rig.shown.document->dirty());
    const std::uint64_t edited = build.hash();
    REQUIRE(rig.until([&] { return rig.currentIsDynos() && build.hash() == edited; }, 300.0) >= 0.0);
    const std::string unsaved = ui::garage::curveSource(*rig.current(), rig.garage->library().unsaved());
    INFO(unsaved);
    CHECK(unsaved.rfind("predicted, to ", 0) == 0);
    CHECK(unsaved.find("of the unsaved edits") != std::string::npos);
}

namespace
{
    // The 9,000 rpm build's card (two-stage-cam-20, its limiter 942.5 rad/s) chosen, and its predicted curve waited
    // for: its id.
    std::string chooseNineThousand(Rig& rig)
    {
        std::string id;
        for (const ui::garage::BuildSummary& b : rig.garage->library().builds())
            if (!b.current && b.part == ui::garage::Part::whole && b.id.find("two-stage-cam-20") != std::string::npos)
                id = b.id;
        REQUIRE_FALSE(id.empty());
        rig.garage->choose(id);   // its curve first (Library::prefer)
        const double took = rig.until([&] { const auto* b = rig.card(id); return b != nullptr && !b->curve.empty(); }, 300.0);
        REQUIRE(took >= 0.0);
        std::printf("the chosen card's predicted curve: %.1f s\n", took);
        return id;
    }
}

// The cards' curves are predicted as DYNO's predicted curve is, to the redline (the default tier's guard: no curve is
// made; the old sweep's 650 rad/s top put back fails it at once). The 9,000 rpm build's own curve, below, is the soak
// tier's: on a slow runner it took 29.6 s (VER, 21 Dec), at the default tier's 30.
TEST_CASE("GARAGE's cards are predicted to the redline, as DYNO's predicted curve is", "[app][garage][power]")
{
    const PredictOptions o = app::GarageLibrary::curveOptions();
    const PredictOptions dyno;   // DYNO's predicted curve: the defaults
    CHECK(o.to == dyno.to);      // 0: the redline less its margin, not a fixed top
    CHECK(o.to == 0.0);
    CHECK(o.from == dyno.from);
    CHECK(o.redlineMarginRpm == dyno.redlineMarginRpm);
    CHECK(o.speeds.empty());
    CHECK(o.points == dyno.points);
    CHECK(o.coarse == dyno.coarse);
    CHECK(o.pedal == dyno.pedal);
    CHECK(o.warm == dyno.warm);
    CHECK(o.settleExhaust == dyno.settleExhaust);
    CHECK(o.threads == 1);
}

TEST_CASE("GARAGE's card of a 9,000 rpm build runs past 6,207 rpm", "[app][garage][power][nightly]")
{
    Rig rig;
    const std::string id = chooseNineThousand(rig);
    const ui::garage::BuildSummary* b = rig.card(id);
    REQUIRE(b != nullptr);
    CHECK(b->curve.speed.back() > kOldCeiling);              // the redline's, not the old sweep's 6,207 rpm
    CHECK(b->curve.peakPower().speed > kOldCeiling);         // its power peaks where the engine makes it
    CHECK(ui::garage::curveSource(*b, false).rfind("predicted, to ", 0) == 0);
}

// (the lead, 18 Dec: the QUALITY half is the soak tier's) A measure of a build is a function of the build, not of its
// history (the lead's ruling of 24 Dec, M's find): the cards are made on the playing program's full-rate program, and a
// QUALITY change plays another program with the same full-rate one. So QUALITY to economy keeps the 9,000 rpm card's
// curve, never dropped on the way, and asks for it no more (FullRateCurveTest: the same of an ordinary card by day,
// and a program compiled anew from sim/ making the cards again).
TEST_CASE("GARAGE's card: a QUALITY change keeps the curves and asks the chosen card's no more", "[app][garage][power][nightly]")
{
    Rig rig;
    const std::string id = chooseNineThousand(rig);
    auto* lib = dynamic_cast<app::GarageLibrary*>(&rig.garage->library());
    REQUIRE(lib != nullptr);
    REQUIRE(rig.engine.sim != nullptr);
    const ui::DynoTrace before = rig.card(id)->curve;
    rig.engine.sim->requestQuality(1);
    // the switch: its compile, then the new program played (the card's curve watched on the way, and after)
    bool dropped = false, switching = false;
    const auto watch = [&] {
        const auto* b = rig.card(id);
        dropped = dropped || b == nullptr || b->curve.empty();
        switching = switching || rig.engine.sim->qualitySwitching();
    };
    REQUIRE(rig.until([&] { watch(); return switching && !rig.engine.sim->qualitySwitching(); }, 600.0) >= 0.0);
    const std::uint64_t asked = lib->curvesAsked();
    rig.until([&] { watch(); return false; }, 5.0);
    CHECK_FALSE(dropped);
    const auto* b = rig.card(id);
    REQUIRE(b != nullptr);
    CHECK(b->curve.speed == before.speed);
    CHECK(b->curve.torque == before.torque);
    CHECK(b->curve.power == before.power);
    // (other cards' curves may still be coming: none of them is the chosen card's again)
    CHECK_FALSE((lib->curvesAsked() > asked && lib->lastAsked() == id));
}

// The cost bounded (the lead, 22:15): the library makes curves only while GARAGE is shown; on another workspace it asks
// for none, and back on GARAGE it asks again, the chosen card's first. Quick (the lead, 17 Dec): no curve is waited for.
// A card chosen on DYNO gives up the curve in flight (Library::prefer), so nothing but the rule holds a library back
// from asking for it on the next frame.
TEST_CASE("GARAGE's cards are made only while GARAGE is shown, the chosen card's first", "[app][garage][power]")
{
    Rig rig;
    auto* lib = dynamic_cast<app::GarageLibrary*>(&rig.garage->library());
    REQUIRE(lib != nullptr);
    // GARAGE shown: it asks (once DYNO's own prediction of the current build is made)
    REQUIRE(rig.until([&] { return lib->curvesAsked() > 0; }, 120.0) >= 0.0);
    // and the cards' predictor was made with DYNO's predicted curve's options, to the redline (the wiring by day, at no
    // cost: VER's mutation, the service given other options, failed only the nightly 9,000 rpm case before)
    {
        const PredictOptions* made = lib->cardOptions();
        REQUIRE(made != nullptr);
        const PredictOptions dyno;
        CHECK(made->to == dyno.to);
        CHECK(made->from == dyno.from);
        CHECK(made->redlineMarginRpm == dyno.redlineMarginRpm);
        CHECK(made->speeds.empty());
        CHECK(made->points == dyno.points);
        CHECK(made->pedal == dyno.pedal);
        CHECK(made->warm == dyno.warm);
    }
    const std::vector<std::string> ids = rig.shown.workspaces();
    int garageAt = -1, dynoAt = -1;
    for (std::size_t i = 0; i < ids.size(); ++i)
    {
        if (ids[i] == "garage")
            garageAt = static_cast<int>(i);
        if (ids[i] == "dyno")
            dynoAt = static_cast<int>(i);
    }
    REQUIRE(garageAt >= 0);
    REQUIRE(dynoAt >= 0);
    // two shipped whole cards with no curve and not the one in flight: the 9,000 rpm build, and another
    std::string id, other;
    for (const ui::garage::BuildSummary& b : rig.garage->library().builds())
        if (!b.current && !b.user && b.part == ui::garage::Part::whole && b.curve.empty() && b.id != lib->lastAsked())
        {
            if (b.id.find("two-stage-cam-20") != std::string::npos)
                id = b.id;
            else if (other.empty())
                other = b.id;
        }
    REQUIRE_FALSE(id.empty());
    REQUIRE_FALSE(other.empty());
    // another workspace, and a card chosen there: the curve in flight is given up, and no other is asked
    rig.shown.showWorkspace(dynoAt);
    for (int i = 0; i < 4; ++i)   // past the library's grace (two frames after GARAGE last said it wants curves)
        rig.tick();
    rig.garage->choose(other);
    CHECK_FALSE(lib->makingCurves());
    const std::uint64_t asked = lib->curvesAsked();
    for (int i = 0; i < 120; ++i)   // a library free to ask would ask on the first frame
        rig.tick();
    CHECK(lib->curvesAsked() == asked);
    CHECK_FALSE(lib->makingCurves());
    // the 9,000 rpm card chosen, then GARAGE again: its curve is the first asked on the way back
    rig.garage->choose(id);
    rig.shown.showWorkspace(garageAt);
    REQUIRE(rig.until([&] { return lib->curvesAsked() > asked; }, 60.0) >= 0.0);
    CHECK(lib->curvesAsked() == asked + 1);
    CHECK(lib->lastAsked() == id);
}

TEST_CASE("GARAGE's card: a peak at the end of a curve still rising there is at the top of the range", "[app][garage][power]")
{
    ui::DynoTrace t;
    t.speed = { 200.0, 300.0, 400.0, 500.0 };
    t.torque = { 100.0, 110.0, 115.0, 112.0 };
    t.power = { 20000.0, 33000.0, 46000.0, 56000.0 };   // still rising at its end
    CHECK(ui::garage::peakAtTop(t));
    t.power = { 20000.0, 33000.0, 46000.0, 45000.0 };   // turned over before its end
    CHECK_FALSE(ui::garage::peakAtTop(t));
    t.power = { 20000.0, 33000.0, 46000.0, 46000.0 };   // flat at its end: not rising
    CHECK_FALSE(ui::garage::peakAtTop(t));
    t.power = { 20000.0, 46000.0, 33000.0, 30000.0 };   // a peak well inside
    CHECK_FALSE(ui::garage::peakAtTop(t));
}

// The cost (hidden: run by name, a measurement for the page, not a check): one card's curve today (a sweep, DynoPlan{})
// against the predictor's on one thread (PredictOptions, threads 1), on the same build and program.
TEST_CASE("GARAGE's card: the cost of a card's curve, the old sweep against the predictor", "[.cost]")
{
    app::Options options;
    options.engine = "sim";
    options.sim = TEE_SOURCE_SIM_DIR;
    app::Engine engine = app::loadEngine(options, 48000.0);
    REQUIRE(engine.sim != nullptr);
    REQUIRE(engine.sim->waitReady(120.0));
    const std::shared_ptr<Sim> sim = engine.sim->host().sim();
    REQUIRE(sim != nullptr);
    for (const char* file : { "content/builds/first.json", "content/builds/archetypes/two-stage-cam-20.json" })
    {
        Build build(sim->fields());
        std::vector<std::string> warnings;
        std::string error;
        REQUIRE(build.loadFile(std::string(TEE_SOURCE_DIR) + "/" + file, BuildPart::Whole, warnings, error));
        auto t0 = Clock::now();
        DynoCurve sweep;
        REQUIRE(runDyno(sim, build, DynoPlan{}, sweep, error));
        const double tSweep = std::chrono::duration<double>(Clock::now() - t0).count();
        t0 = Clock::now();
        PredictOptions o;
        o.threads = 1;
        PredictCurve predicted;
        REQUIRE(predictCurve(sim, build, o, predicted, error));
        const double tPredict = std::chrono::duration<double>(Clock::now() - t0).count();
        std::printf("COST %s: sweep (DynoPlan{}) %.1f s, %zu points to %.0f rpm; predictor (1 thread) %.1f s, %zu points to %.0f rpm\n",
                    file, tSweep, sweep.points.size(), sweep.points.empty() ? 0.0 : sweep.points.back().speed * 9.5493,
                    tPredict, predicted.points.size(), predicted.points.empty() ? 0.0 : predicted.points.back().speed * 9.5493);
    }
}
