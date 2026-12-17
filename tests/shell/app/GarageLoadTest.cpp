// tests/shell/app/GarageLoadTest.cpp: GARAGE's LOAD BUILD over unsaved changes asks first (the owner's report, 29 Nov,
// 4.6: "Loading a build discards unsaved changes with no prompt"), through the application's own frame
// (app::makePanel over the simulator, as tee-headless makes it): the frame's question (AppFrame::ask, LOAD or KEEP, the
// one Claude's load_build asks); KEEP leaves the document exactly as it was, unsaved; LOAD loads the build asked of.
// A part (its engine, its car, its tune) stays one undo step with no question.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"

#include "app/AppFrame.h"
#include "views/garage/GarageView.h"
#include "views/garage/GarageWorkspace.h"
#include "tee/Build.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>
#include <vector>

using namespace tee;

namespace
{
    bool clickOn(funkgui::HeadlessHost& host, const std::string& title)
    {
        for (const funkgui::A11yItem& it : host.accessibility())
            if (it.title == title && it.role == funkgui::A11yRole::button && !it.bounds.isEmpty())
            {
                host.click(it.bounds.centreX(), it.bounds.centreY());
                host.tick(5);
                return true;
            }
        return false;
    }

    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        app::Shown shown;
        std::unique_ptr<funkgui::HeadlessHost> host;
        // GARAGE as the frame shows it: the present workspace, or with `pilot` the pilot (UI-P1: --pilot garage)
        ui::GarageWorkspace* garage = nullptr;
        ui::GarageView* view = nullptr;

        explicit Rig(bool pilot = false)
        {
            if (pilot)
                options.pilots = { "garage" };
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
            host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
            host->tick(2);
            const std::vector<std::string> ids = shown.workspaces();
            for (std::size_t i = 0; i < ids.size(); ++i)
                if (ids[i] == "garage")
                {
                    shown.showWorkspace(static_cast<int>(i));
                    garage = dynamic_cast<ui::GarageWorkspace*>(&frame()->workspace(static_cast<int>(i)));
                    view = ui::garageViewOf(frame()->workspace(static_cast<int>(i)));
                }
            REQUIRE((pilot ? view != nullptr && garage == nullptr : garage != nullptr && view == nullptr));
            tick(5);   // the application's library taken in (GarageWorkspace::step, GarageView::update)
        }

        // The garage's own, whichever it is.
        ui::garage::Library& library() const { return garage != nullptr ? garage->library() : view->library(); }
        void choose(const std::string& id) const { garage != nullptr ? garage->choose(id) : view->choose(id); }
        bool loadAsking() const { return garage != nullptr ? garage->loadAsking() : view->loadAsking(); }

        ui::AppFrame* frame() const { return dynamic_cast<ui::AppFrame*>(shown.panel.get()); }

        void tick(int frames)
        {
            for (int i = 0; i < frames; ++i)
            {
                engine.frame();
                if (shown.frame)
                    shown.frame();
                host->tick(1);
            }
        }

        // A whole build of the library that is not the one open.
        std::string otherWhole() const
        {
            for (const ui::garage::BuildSummary& b : library().builds())
                if (b.part == ui::garage::Part::whole && !b.current)
                    return b.id;
            return {};
        }

        // The document changed and unsaved: the first Spec field moved within its range.
        void makeUnsaved()
        {
            Build& build = shown.document->build();
            for (const FieldInfo& f : build.fields().all())
                if (f.block == "spec" && !f.hidden && f.kind == FieldKind::Number && f.hasRange() && *f.maximum > *f.minimum
                    && f.path.rfind("spec.engine.", 0) == 0)
                {
                    const double now = build.get(f.path);
                    REQUIRE(build.set(f.path, now < (*f.minimum + *f.maximum) / 2.0 ? *f.maximum : *f.minimum));
                    break;
                }
            REQUIRE(shown.document->dirty());
        }
    };
}

namespace
{
    void loadOverUnsavedAsks(bool pilot)
    {
        Rig rig(pilot);
        rig.makeUnsaved();
        const std::string name = rig.shown.document->build().name;
        const std::string file = rig.shown.document->file().string();
        const std::uint64_t hash = rig.shown.document->build().hash();

        const std::string other = rig.otherWhole();
        REQUIRE_FALSE(other.empty());
        rig.choose(other);
        rig.tick(2);

        // asked, nothing loaded yet
        REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
        rig.tick(3);
        REQUIRE(rig.frame()->askOpen());
        CHECK(rig.frame()->askDialog()->question().find("unsaved") != std::string::npos);
        CHECK(rig.shown.document->build().hash() == hash);
        CHECK(rig.shown.document->dirty());

        // KEEP: exactly as it was, still unsaved
        rig.frame()->askDialog()->answer(false);
        rig.tick(3);
        CHECK_FALSE(rig.frame()->askOpen());
        CHECK_FALSE(rig.loadAsking());
        CHECK(rig.shown.document->build().name == name);
        CHECK(rig.shown.document->file().string() == file);
        CHECK(rig.shown.document->build().hash() == hash);
        CHECK(rig.shown.document->dirty());

        // LOAD: the build asked of, clean
        REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
        rig.tick(3);
        REQUIRE(rig.frame()->askOpen());
        rig.frame()->askDialog()->answer(true);
        // the answer read by GARAGE's step alone (the panel's tick, no engine or bake frame): the load is done, and clean.
        // An app frame after it may dirty the build again: the bake re-bakes a shipped build's tables for a program that
        // changed since they were baked (any change under sim/, as host.sim.bakes), and that is the bake's, not the load's.
        rig.host->tick(1);
        CHECK_FALSE(rig.loadAsking());
        CHECK(rig.shown.document->file().string() == other);
        CHECK_FALSE(rig.shown.document->dirty());
    }

    void loadWithNothingUnsaved(bool pilot)
    {
        Rig rig(pilot);
        REQUIRE_FALSE(rig.shown.document->dirty());
        const std::string other = rig.otherWhole();
        REQUIRE_FALSE(other.empty());
        rig.choose(other);
        rig.tick(2);
        REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
        rig.tick(3);
        CHECK_FALSE(rig.frame()->askOpen());
        CHECK(rig.shown.document->file().string() == other);
    }
}

TEST_CASE("GARAGE: LOAD BUILD over unsaved changes asks; KEEP keeps them, LOAD loads", "[app][garage]")
{
    loadOverUnsavedAsks(false);
}

TEST_CASE("GARAGE: LOAD BUILD with nothing unsaved loads at once, no question", "[app][garage]")
{
    loadWithNothingUnsaved(false);
}

// The same two with GARAGE's pilot (UI-P1: the GarageView, `--pilot garage`), in their own ctest entry (shell.app.pilot).
TEST_CASE("GARAGE, the pilot: LOAD BUILD over unsaved changes asks; KEEP keeps them, LOAD loads", "[app][garage][pilot]")
{
    loadOverUnsavedAsks(true);
}

TEST_CASE("GARAGE, the pilot: LOAD BUILD with nothing unsaved loads at once, no question", "[app][garage][pilot]")
{
    loadWithNothingUnsaved(true);
}
