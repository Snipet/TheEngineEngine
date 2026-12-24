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

#include "WindowState.h"

#include "app/AppFrame.h"
#include "views/garage/GarageView.h"
#include "views/garage/GarageWorkspace.h"
#include "tee/Build.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <memory>
#include <thread>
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

        // Frames until nothing is waited on and the build has not changed, both for `quiet` seconds together (`most` at
        // the most): true when settled.
        bool settle(double most = 600.0, double quiet = 3.0)
        {
            using C = std::chrono::steady_clock;
            const auto t0 = C::now();
            auto since = t0;
            std::uint64_t h = shown.document->build().hash();
            while (std::chrono::duration<double>(C::now() - t0).count() < most)
            {
                tick(1);
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
                if (shown.document->build().hash() != h)
                {
                    h = shown.document->build().hash();
                    since = C::now();
                }
                // (anything waited on restarts the stillness, as BakeUndoTest's: a bake that has finished waits a tick to
                // be taken in, with the build still through the whole bake)
                if (!frame()->waitingOn().empty())
                    since = C::now();
                else if (std::chrono::duration<double>(C::now() - since).count() > quiet)
                    return true;
            }
            return false;
        }

        // A whole build file whose knock-limit table is stale for this program (its key not this program's), as a
        // shipped build is after a change under sim/ (its table baked on the program before): the open build written
        // so, and opened as Ctrl+O opens it. The bake re-bakes it on its own.
        std::filesystem::path staleFile;
        void openStale()
        {
            REQUIRE(settle());
            Build& build = shown.document->build();
            REQUIRE(build.fieldOf("ecu.maps.knockLimitKey") >= 0);
            const double key = build.get("ecu.maps.knockLimitKey");
            REQUIRE(build.set("ecu.maps.knockLimitKey", key + 1.0));
            staleFile = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "shell" / "app-bake-stale.json";
            std::filesystem::create_directories(staleFile.parent_path());
            std::string error;
            REQUIRE(shown.document->saveAs(staleFile, BuildPart::Whole, error));
            std::vector<std::string> warnings;
            REQUIRE(shown.document->open(staleFile, BuildPart::Whole, warnings, error));
            REQUIRE_FALSE(shown.document->dirty());
            REQUIRE(build.get("ecu.maps.knockLimitKey") == key + 1.0);
            stale = key + 1.0;
        }
        double stale = 0.0;
        std::string markedSources;   // the fields' sources as the clean mark has them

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

// The question is about the unsaved changes there were, and is GARAGE's own (docs/handoffs/fp-stamps.md, rows 4 and 5).
namespace
{
    // LOAD THIS BUILD pressed over an unsaved change, the question open: the build it is of
    std::string askLoad(Rig& rig)
    {
        rig.makeUnsaved();
        const std::string other = rig.otherWhole();
        REQUIRE_FALSE(other.empty());
        rig.choose(other);
        rig.tick(2);
        REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
        rig.tick(3);
        REQUIRE(rig.frame()->askOpen());
        return other;
    }

    void changedWhileAsked(bool pilot)
    {
        Rig rig(pilot);
        Build& build = rig.shown.document->build();
        const std::string file = rig.shown.document->file().string();
        const std::string other = askLoad(rig);

        // Claude's edit while the question is open: the yes was not about that one
        const double mass = build.get("spec.car.mass") + 11.0;
        REQUIRE(build.set("spec.car.mass", mass));
        rig.tick(2);
        REQUIRE(rig.frame()->askOpen());
        rig.frame()->askDialog()->answer(true);
        rig.tick(3);
        CHECK_FALSE(rig.loadAsking());
        CHECK(rig.shown.document->file().string() == file);
        CHECK(build.get("spec.car.mass") == mass);
        CHECK(rig.shown.document->dirty());
        CHECK((rig.garage != nullptr ? rig.garage->message() : rig.view->message())
              == "This build changed while you were asked: nothing was loaded.");

        // asked again, of the build as it now is; the bake's own write meanwhile is nobody's edit: LOAD loads
        REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
        rig.tick(3);
        REQUIRE(rig.frame()->askOpen());
        const std::uint64_t hash = build.hash();
        REQUIRE(build.setValuesOutside(build.fieldOf("ecu.maps.knockLimitKey"), { 12345.0 }));
        REQUIRE(build.hash() != hash);
        rig.shown.document->absorbBake(hash, build.hash());   // (as ServiceBake's hook tells it)
        // and another card chosen meanwhile: the yes is to the one in the question (VER-S)
        std::string second;
        for (const ui::garage::BuildSummary& b : rig.library().builds())
            if (b.part == ui::garage::Part::whole && !b.current && b.id != other)
                second = b.id;
        REQUIRE_FALSE(second.empty());
        rig.choose(second);
        rig.frame()->askDialog()->answer(true);
        rig.host->tick(1);
        CHECK(rig.shown.document->file().string() == other);
    }

    void answeredAndLeft(bool pilot)
    {
        Rig rig(pilot);
        Build& build = rig.shown.document->build();
        const std::vector<std::string> ids = rig.shown.workspaces();
        const auto at = [&](const char* id) { return static_cast<int>(std::find(ids.begin(), ids.end(), id) - ids.begin()); };

        // answered, and another workspace shown before GARAGE's next frame: loaded there and then
        const std::string other = askLoad(rig);
        rig.frame()->askDialog()->answer(true);
        REQUIRE(rig.shown.document->file().string() != other);
        rig.shown.showWorkspace(at("dyno"));
        CHECK(rig.shown.document->file().string() == other);
        CHECK_FALSE(rig.loadAsking());

        // left with the question open: whatever is answered then loads nothing, not even once GARAGE is back
        rig.shown.showWorkspace(at("garage"));
        rig.tick(3);
        const std::string another = askLoad(rig);
        rig.shown.showWorkspace(at("dyno"));
        rig.tick(1);
        rig.frame()->askDialog()->answer(true);
        rig.tick(2);
        const double mass = build.get("spec.car.mass");
        rig.shown.showWorkspace(at("garage"));
        rig.tick(3);
        CHECK(rig.shown.document->file().string() == other);
        CHECK(rig.shown.document->file().string() != another);
        CHECK(build.get("spec.car.mass") == mass);
        CHECK(rig.shown.document->dirty());
    }
}

namespace
{
    // LOAD taken back: the document's file is the one it had, so a save does not write it over the build loaded (VER-S)
    void takenBack(bool pilot)
    {
        Rig rig(pilot);
        files::BuildFile& doc = *rig.shown.document;
        const std::string file = doc.file().string(), name = doc.build().name;
        const std::string other = askLoad(rig);
        const std::uint64_t mine = doc.build().hash();
        rig.frame()->askDialog()->answer(true);
        rig.host->tick(2);
        REQUIRE(doc.file().string() == other);
        REQUIRE(doc.build().undo());
        CHECK(doc.build().hash() == mine);
        CHECK(doc.file().string() == file);
        CHECK(doc.build().name == name);
        CHECK(doc.dirty());
        rig.tick(3);
        for (const ui::garage::BuildSummary& b : rig.library().builds())
            CHECK_FALSE((b.current && b.id == other));
    }
}

TEST_CASE("GARAGE: LOAD taken back gives the build its own file again", "[app][garage]")
{
    takenBack(false);
}

TEST_CASE("GARAGE, the pilot: LOAD taken back gives the build its own file again", "[app][garage][pilot]")
{
    takenBack(true);
}

TEST_CASE("GARAGE: LOAD over a build that changed while it was asked loads nothing", "[app][garage]")
{
    changedWhileAsked(false);
}

TEST_CASE("GARAGE: LOAD answered as GARAGE is left is done then, never later", "[app][garage]")
{
    answeredAndLeft(false);
}

TEST_CASE("GARAGE, the pilot: LOAD over a build that changed while it was asked loads nothing", "[app][garage][pilot]")
{
    changedWhileAsked(true);
}

TEST_CASE("GARAGE, the pilot: LOAD answered as GARAGE is left is done then, never later", "[app][garage][pilot]")
{
    answeredAndLeft(true);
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


// A build opened while the start's own prediction is still being made (VER-S, 23 Dec): the status line never read
// Settled, and one who waits on it (get_status) waited for good. A diesel: it has no baked table, so no bake's second
// request hides it. Fails with the frame's old reading of busy(), and with ServiceDyno or LateDyno not saying what its
// curve is of.
TEST_CASE("a build opened while the first prediction is being made: settled once its own is in", "[app][garage][settled]")
{
    Rig rig;
    REQUIRE(rig.frame()->waitingOn() != "");
    // The start's own prediction under way: the frame says so, or the start's bake over it.
    rig.tick(20);
    std::vector<std::string> warnings;
    std::string error;
    const auto file = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "diesel-20-common-rail.json";
    REQUIRE(rig.shown.document->open(file, BuildPart::Whole, warnings, error));
    rig.tick(1);
    REQUIRE(rig.frame()->waitingOn() == "the dyno's prediction");
    REQUIRE(rig.settle(240.0, 0.5));

    // an edit no frame has seen yet: the curve is not of it, and nothing is busy
    Build& build = rig.shown.document->build();
    REQUIRE(build.set("spec.car.mass", build.get("spec.car.mass") * 1.01));
    CHECK(rig.frame()->waitingOn() == "the dyno's prediction of the last change");
}


// A build dirty only from the bake is clean (the lead's ruling, 30 Nov): at the bake's own write, a document with
// nothing unsaved moves its clean mark with it (files::BuildFile::absorbBake, from ServiceBake::wrote). Each case below
// with the rule taken out (Offline.cpp's wiring removed) is said in docs/handoffs/b-bake-clean.md.
TEST_CASE("GARAGE: a build whose tables the bake re-baked reads clean; LOAD asks nothing; a close keeps nothing",
          "[app][garage][bake]")
{
    Rig rig;
    rig.openStale();
    REQUIRE(rig.settle(900.0));
    Build& build = rig.shown.document->build();
    CHECK(build.get("ecu.maps.knockLimitKey") != rig.stale);   // re-baked: the bake wrote its table
    CHECK_FALSE(rig.shown.document->dirty());                  // and the owner did nothing: clean, no star
    CHECK(rig.shown.document->title().find('*') == std::string::npos);
    CHECK_FALSE(rig.library().unsaved());                       // GARAGE's card: not "* UNSAVED"
    for (const ui::garage::BuildSummary& b : rig.library().builds())
        if (b.current)   // nor "of the unsaved edits" (the assistant's load_build asks on the same document's dirty())
            CHECK(ui::garage::curveSource(b, rig.library().unsaved()).find("unsaved") == std::string::npos);

    // and the window closed now keeps nothing (the lead, 21 Dec: after an update every saved build is re-baked on open):
    // no "Unsaved changes", the document still the person's own file (what app/Main.cpp then remembers as lastBuild).
    // The close as app/Main.cpp makes it: CloseGuard with app::keepUnsaved, here into a folder of the test's own.
    {
        const std::filesystem::path out = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "shell" / "bake-close";
        std::error_code ec;
        std::filesystem::remove_all(out, ec);
        const files::BuildLibrary library(std::filesystem::path(), out / "builds");
        std::filesystem::path keptIn;
        int keeps = 0;
        const auto keep = [&](std::string& why) {
            if (!rig.shown.document->dirty())   // app/Main.cpp's keepUnsaved: nothing to keep when clean
                return true;
            ++keeps;
            return app::keepUnsaved(*rig.shown.document, library, why, keptIn);
        };
        app::CloseGuard guard([&rig] { return rig.shown.document->dirty(); }, keep, rig.shown.ask);
        CHECK(guard.requested(true));                                         // it closes at once
        CHECK(keeps == 0);                                                    // nothing kept
        CHECK_FALSE(std::filesystem::exists(out / "builds" / "Unsaved changes.json"));
        CHECK(rig.shown.document->file() == rig.staleFile);                  // the person's own file
        CHECK_FALSE(rig.frame()->askOpen());
    }
    const std::string other = rig.otherWhole();
    REQUIRE_FALSE(other.empty());
    rig.garage->choose(other);
    rig.tick(2);
    REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
    rig.tick(3);
    CHECK_FALSE(rig.frame()->askOpen());                        // nothing to ask about
    CHECK(rig.shown.document->file().string() == other);
}

TEST_CASE("GARAGE: the owner's unsaved edit and the bake's tables: dirty, asked; a save writes the tables",
          "[app][garage][bake]")
{
    Rig rig;
    rig.openStale();
    rig.makeUnsaved();                                          // before the bake writes
    REQUIRE(rig.settle(900.0));
    Build& build = rig.shown.document->build();
    const double baked = build.get("ecu.maps.knockLimitKey");
    CHECK(baked != rig.stale);
    CHECK(rig.shown.document->dirty());                         // the owner's edit: still unsaved
    const std::string other = rig.otherWhole();
    REQUIRE_FALSE(other.empty());
    rig.garage->choose(other);
    rig.tick(2);
    REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
    rig.tick(3);
    REQUIRE(rig.frame()->askOpen());                            // asked
    rig.frame()->askDialog()->answer(false);
    rig.tick(3);
    // (3) a save writes the baked tables with the edit: the file read back has the bake's key
    std::string error;
    REQUIRE(rig.shown.document->save(error));
    CHECK_FALSE(rig.shown.document->dirty());
    Build back(build.fields());
    std::vector<std::string> warnings;
    REQUIRE(back.loadFile(rig.staleFile, BuildPart::Whole, warnings, error));
    CHECK(back.get("ecu.maps.knockLimitKey") == baked);
    CHECK(back.hash() == build.hash());
}

// (the soak tier's: each of these waits out a real bake, some 17 s; the by-day three hold the rule and its two limits)
TEST_CASE("GARAGE: an edit taken back before the bake writes: clean after it", "[app][garage][bake][nightly]")
{
    Rig rig;
    rig.openStale();
    rig.makeUnsaved();
    REQUIRE(rig.shown.document->build().undo());               // (2) back to clean by the owner's own undo
    REQUIRE_FALSE(rig.shown.document->dirty());
    REQUIRE(rig.settle(900.0));
    CHECK(rig.shown.document->build().get("ecu.maps.knockLimitKey") != rig.stale);
    CHECK_FALSE(rig.shown.document->dirty());
}

// The clean mark carries the fields' sources too (c-sources-shell-mark): a source changed alone is unsaved, and the
// bake's write after it does not make it clean (absorbBake asks the sources unchanged since the mark).
TEST_CASE("GARAGE: a field's source changed alone, then the bake's write: still unsaved", "[app][garage][bake]")
{
    Rig rig;
    rig.openStale();
    Build& build = rig.shown.document->build();
    const std::uint64_t hash = build.hash();
    rig.markedSources = build.sourcesText();
    REQUIRE(build.setSource("engine.bore", { "the owner's measure", "published" }));
    REQUIRE(build.hash() == hash);                              // a note: no value moved
    REQUIRE(rig.shown.document->dirty());                      // unsaved by the source alone
    REQUIRE(rig.settle(900.0));
    CHECK(build.get("ecu.maps.knockLimitKey") != rig.stale);   // the bake wrote
    CHECK(rig.shown.document->dirty());                        // and the source is still the owner's unsaved change
    // the source taken back: still unsaved. The bake wrote while the build was unsaved, so its tables are not the
    // file's: they ride with the owner's next save, as with any edit of the owner's (absorbBake asks nothing unsaved
    // just before the write: the hash, the name, the notes AND the sources as marked)
    REQUIRE(build.removeSource("engine.bore"));
    CHECK(build.sourcesText() == rig.markedSources);
    CHECK(rig.shown.document->dirty());
}
