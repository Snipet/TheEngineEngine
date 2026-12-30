// tests/shell/app/GarageLoadTest.cpp: GARAGE's LOAD BUILD over unsaved changes asks first (the owner's report, 29 Nov,
// 4.6: "Loading a build discards unsaved changes with no prompt"), through the application's own frame
// (app::makePanel over the simulator, as tee-headless makes it): the frame's question (AppFrame::ask, LOAD or KEEP, the
// one Claude's load_build asks); KEEP leaves the document exactly as it was, unsaved; LOAD loads the build asked of.
// A part (its engine, its car, its tune) stays one undo step with no question.
#include "CaseName.h"
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "Script.h"

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"

#include "Launch.h"
#include "WindowCommands.h"
#include "WindowState.h"

#include "../../ui/Frames.h"

#include "app/AppFrame.h"
#include "kit/bind/host/BuildDoc.h"
#include "kit/bind/host/LoadWords.h"
#include "views/garage/GarageView.h"
#include "views/garage/GarageWorkspace.h"
#include "tee/Build.h"
#include "tee/assistant/Session.h"
#include "tee/assistant/Tools.h"

#include <funkgui/panel/HeadlessHost.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <future>
#include <memory>
#include <thread>
#include <string>
#include <vector>

// (tests/ui/Frames.h: each test program has its own)
void tee::test::frameFailed(const char* file, int line, const std::string& what)
{
    FAIL_CHECK(file << ":" << line << ": " << what);
}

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
            staleFile = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "shell" / "app-bake-stale" / (test::caseName() + ".json");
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

// What a load changed of its file (docs/handoffs/fp-load-warnings.md): said by every way of loading alike, in the status
// line's place and in GARAGE under WHEN IT WAS LOADED; and a save over such a file asks once.
namespace
{
    constexpr const char* kSaid = "1 value was out of its range and was cut: Idle trim 1500 to 800 rpm";
    constexpr const char* kLine = "Idle trim: 1500 in the file, out of its range; cut to 800 rpm";
    constexpr const char* kKept = "nosuch.thing: this version does not know it; kept, and written back when you save";
    constexpr const char* kAsks = "The file has Idle trim 1500; this build has 800. Save over it?";

    std::string fileText(const std::filesystem::path& file)
    {
        std::ifstream in(file, std::ios::binary);
        return { std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
    }
    bool has1500(const std::filesystem::path& file) { return fileText(file).find("\"idleTrim\": 1500") != std::string::npos; }

    // A build of the person's own whose idle trim (-400 to 800) is 1500 in the file, and a field nobody knows
    std::filesystem::path writeOver(const Fields& fields)
    {
        namespace fs = std::filesystem;
        Build b(fields);
        std::vector<std::string> warnings;
        std::string error;
        REQUIRE(b.loadFile(fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "economy-four-15.json",
                           BuildPart::Whole, warnings, error));
        b.name = "Over";
        std::string text = b.save();
        const auto at = text.find("\"idleTrim\": ");
        REQUIRE(at != std::string::npos);
        text.replace(at, text.find_first_of(",\n", at) - at, "\"idleTrim\": 1500");
        const auto spec = text.find("\"spec\": {");
        REQUIRE(spec != std::string::npos);
        text.insert(spec + 9, "\n    \"nosuch\": {\"thing\": 3},");
        const fs::path file = Presets::userDirectory() / "Over.json";
        fs::create_directories(file.parent_path());
        std::ofstream(file, std::ios::binary) << text;
        return file;
    }

    // Everything a screen reader is given that begins so, whole
    std::vector<std::string> read(Rig& rig, const std::string& begins)
    {
        std::vector<std::string> out;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            for (const std::string* t : { &it.title, &it.value })
                if (t->rfind(begins, 0) == 0 && (out.empty() || out.back() != *t))
                    out.push_back(*t);
        return out;
    }
    bool reads(Rig& rig, const std::string& all)
    {
        const std::vector<std::string> r = read(rig, all);
        return std::find(r.begin(), r.end(), all) != r.end();
    }

    // The status line's sentence, whole: in one line, or in two with nothing of it cut
    bool statusSays(Rig& rig)
    {
        const std::string all = kSaid;
        for (const std::string& first : read(rig, "1 value"))
            if (first == all || (all.rfind(first + " ", 0) == 0 && reads(rig, all.substr(first.size() + 1))))
                return true;
        return false;
    }

    std::string message(const Rig& rig) { return rig.garage != nullptr ? rig.garage->message() : rig.view->message(); }

    void chooseFile(Rig& rig, const std::filesystem::path& file)
    {
        rig.library().tick(10.0f);   // (the folder looked at again now, not in some seconds)
        std::string id;
        for (const ui::garage::BuildSummary& b : rig.library().builds())
            if (std::filesystem::path(b.id).filename() == file.filename())
                id = b.id;
        REQUIRE_FALSE(id.empty());
        rig.choose(id);
        rig.tick(2);
    }

    void saidEachWay(bool pilot)
    {
        Rig rig(pilot);
        files::BuildFile& doc = *rig.shown.document;
        const std::filesystem::path file = writeOver(doc.build().fields());
        std::vector<std::string> said;
        app::WindowCommands::Context ctx;
        ctx.document = &doc;
        ctx.library = rig.shown.library;
        ctx.say = [&said](const std::string& l) { said.push_back(l); };
        app::WindowCommands commands(std::move(ctx));
        commands.attach(rig.host.get());
        if (rig.shown.loadSaid)
            rig.shown.loadSaid();

        const auto check = [&](const char* way, bool part = false) {
            rig.tick(3);
            INFO((pilot ? "the pilot, " : "the workspace, ") << way);
            CHECK(doc.build().get("engine.idleTrim") == 800.0);
            CHECK(statusSays(rig));
            CHECK(rig.shown.loadSaid() == kSaid);      // the window's status bar and console: once a load
            CHECK(rig.shown.loadSaid().empty());
            const bool untitled = doc.file().empty() || doc.file().parent_path() != file.parent_path();
            std::string current, other;
            for (const ui::garage::BuildSummary& b : rig.library().builds())
                (b.current ? current : other) = b.id;
            CHECK(current.empty() == untitled);
            rig.choose(other);                         // whichever card is chosen, the open build's list stands
            rig.tick(2);
            CHECK(reads(rig, "WHEN THE OPEN BUILD WAS LOADED"));
            CHECK(reads(rig, kLine));
            if (!untitled)
                rig.choose(current);
            rig.tick(2);
            const std::vector<std::string> found = rig.library().loadNotes();
            CHECK(std::find(found.begin(), found.end(), kLine) != found.end());
            CHECK(reads(rig, untitled ? "WHEN THE OPEN BUILD WAS LOADED" : "WHEN IT WAS LOADED"));
            CHECK(reads(rig, kLine));
            if (!part)
            {
                CHECK(reads(rig, kKept));
                CHECK_FALSE(doc.dirty());
            }
            // a new build in its place: nothing of it is said any more
            commands.newBuild();
            if (rig.host->pendingMenu() != nullptr)
                REQUIRE(rig.host->chooseMenuItem("Discard them and start a new build"));
            rig.tick(2);
            CHECK(read(rig, "1 value").empty());
            CHECK(read(rig, "WHEN ").empty());
            CHECK(rig.library().loadNotes().empty());
        };
        commands.newBuild();
        rig.tick(2);
        chooseFile(rig, file);
        REQUIRE(clickOn(*rig.host, "LOAD THIS BUILD"));
        rig.tick(2);
        CHECK(reads(rig, "Loaded Over"));              // GARAGE's own word too is given to a screen reader
        check("GARAGE's LOAD");
        chooseFile(rig, file);
        REQUIRE(clickOn(*rig.host, "ITS TUNE"));       // (its tune has no such value: nothing to say)
        rig.tick(3);
        CHECK(read(rig, "1 value").empty());
        CHECK(rig.library().loadNotes().empty());
        REQUIRE(clickOn(*rig.host, "ITS ENGINE"));
        check("GARAGE's ITS ENGINE", true);

        commands.open();
        REQUIRE(rig.host->returnFiles({ file.string() }));
        check("File, Open");
        commands.openDropped({ file.string() });
        check("dropped");
        const std::filesystem::path elsewhere = file.parent_path().parent_path() / "Over, elsewhere.json";
        std::filesystem::copy_file(file, elsewhere, std::filesystem::copy_options::overwrite_existing);
        commands.openDropped({ elsewhere.string() });
        check("dropped, from outside the builds' folders");
        commands.fileMenu();
        REQUIRE(rig.host->chooseMenuItem("Over"));
        check("the File menu's Builds");
        app::ScriptEvent script;
        script.name = file.string();
        REQUIRE(app::openInScript(&doc, script) == 0);   // as Main opens a launch's build: the document's own open()
        check("a script's open");
        std::string error;
        std::vector<std::string> warnings;
        REQUIRE(doc.open(file, BuildPart::Whole, warnings, error));
        REQUIRE(rig.library().revert(error));
        check("REVERT");
        {
            assistant::Session* s = rig.shown.assistant;
            auto call = std::async(std::launch::async, [s] { return s->tools().call("load_build", { { "name", "Over" } }); });
            while (call.wait_for(std::chrono::milliseconds(2)) != std::future_status::ready)
                rig.tick(1);
            const assistant::Result r = call.get();
            INFO(r.value.dump());
            REQUIRE_FALSE(r.isError);
            REQUIRE(r.value.contains("changedFromTheFile"));
            REQUIRE(r.value["changedFromTheFile"].size() == 1);
            const nlohmann::json one = r.value["changedFromTheFile"][0];
            CHECK(one["path"] == "engine.idleTrim");
            CHECK(one["file"] == 1500.0);
            CHECK(one["build"] == 800.0);
            CHECK(one["unit"] == "rpm");
            check("the assistant's");
        }
    }

    // SAVE over such a file: asked once a document; no keeps the file and the question, yes writes it and ends it; another
    // name never asks; a value the person has set since is theirs.
    void saveAsks(bool pilot)
    {
        Rig rig(pilot);
        files::BuildFile& doc = *rig.shown.document;
        const Fields& fields = doc.build().fields();
        const std::filesystem::path file = writeOver(fields);
        const auto load = [&] {
            std::vector<std::string> warnings;
            std::string error;
            REQUIRE(doc.open(writeOver(fields), BuildPart::Whole, warnings, error));
            rig.tick(2);
            chooseFile(rig, file);
        };
        const auto save = [&] {
            REQUIRE(clickOn(*rig.host, "SAVE"));
            rig.tick(2);
        };
        const auto answer = [&](bool yes) {
            REQUIRE(rig.frame()->askOpen());
            CHECK(rig.frame()->askDialog()->question() == kAsks);
            rig.frame()->askDialog()->answer(yes);
            rig.tick(3);
        };
        load();
        CHECK_FALSE(doc.dirty());
        save();
        answer(false);
        CHECK(has1500(file));
        CHECK(message(rig) == "Kept the file as it was: nothing was saved.");
        save();
        answer(true);
        CHECK_FALSE(has1500(file));
        CHECK(fileText(file).find("\"thing\": 3") != std::string::npos);
        save();
        CHECK_FALSE(rig.frame()->askOpen());
        CHECK(message(rig) == "Saved Over");

        // changed while it was asked: the yes was not to that build
        load();
        save();
        REQUIRE(doc.build().set("spec.car.mass", doc.build().get("spec.car.mass") + 9.0));
        answer(true);
        CHECK(has1500(file));
        CHECK(message(rig) == "This build changed while you were asked: nothing was saved.");
        // the person's own value there now: nothing to ask
        REQUIRE(doc.build().set("engine.idleTrim", 700.0));
        rig.tick(2);
        CHECK_FALSE(reads(rig, kLine));
        save();
        CHECK_FALSE(rig.frame()->askOpen());
        CHECK_FALSE(has1500(file));

        // SAVE AS: as the build's own name it is that file, and asked of; as another, never
        load();
        const auto saveAs = [&](const std::string& name) {
            bool typed = false;
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (!typed && it.title == "Save as" && !it.bounds.isEmpty())
                {
                    rig.host->click(it.bounds.centreX(), it.bounds.centreY());
                    typed = true;
                }
            REQUIRE(typed);
            rig.tick(2);
            rig.host->type(name.c_str());
            rig.host->keys("return");
            rig.tick(3);
        };
        saveAs("Over");
        answer(false);
        CHECK(has1500(file));
        saveAs("Elsewhere");
        CHECK_FALSE(rig.frame()->askOpen());
        CHECK(doc.file().filename() == "Elsewhere.json");
        CHECK(has1500(file));
        chooseFile(rig, doc.file());
        save();
        CHECK_FALSE(rig.frame()->askOpen());
        std::error_code ec;
        std::filesystem::remove(doc.file(), ec);
        std::filesystem::remove(file, ec);
    }
}

TEST_CASE("GARAGE: a value the load cut is said the same by every way of loading", "[app][garage][load-notes]")
{
    saidEachWay(false);
}

TEST_CASE("GARAGE, the pilot: a value the load cut is said the same by every way of loading", "[app][garage][pilot][load-notes]")
{
    saidEachWay(true);
}

TEST_CASE("GARAGE: SAVE over a file whose value the load cut asks once", "[app][garage][load-notes]")
{
    saveAsks(false);
}

TEST_CASE("GARAGE, the pilot: SAVE over a file whose value the load cut asks once", "[app][garage][pilot][load-notes]")
{
    saveAsks(true);
}

// At the smallest window what a load says is whole, and with several values it ends with where the rest is (the lead, 24
// Dec: it was cut at a word before "see GARAGE").
TEST_CASE("the status line at the smallest window: three values cut, the sentence whole to its \"see GARAGE\"",
          "[app][garage][load-notes]")
{
    Rig rig;
    rig.host->resize(ui::AppFrame::kMinW, ui::AppFrame::kMinH);
    Build& b = rig.shown.document->build();
    const ui::BuildDoc doc(b);
    const ui::Units units;
    // the two lines as the screen has them, joined
    const auto status = [&] {
        rig.host->tick(1);
        // the words there within their own room; a second line right under the first (GARAGE alone is on the rail as well)
        const auto onScreen = [&rig](const std::string& words, const funkgui::Rect* over = nullptr) {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == words && it.bounds.h > 0.0f && it.bounds.y < 48.0f
                    && funkgui::text::width(funkgui::FontService::get().atlas(), words.c_str(), ui::kWidgetSmall) <= it.bounds.w
                    && (over == nullptr || (it.bounds.x == over->x && it.bounds.y >= over->bottom())))
                    return it.bounds;
            return funkgui::Rect{};
        };
        for (const std::string& form : ui::loadSentences(b, doc, units))
        {
            if (!onScreen(form).isEmpty())
                return form;
            for (std::size_t at = form.find(' '); at != std::string::npos; at = form.find(' ', at + 1))
                if (const funkgui::Rect first = onScreen(form.substr(0, at)); !first.isEmpty())
                    if (!onScreen(form.substr(at + 1), &first).isEmpty())
                        return form;
        }
        return std::string("not whole on the screen");
    };
    const auto load = [&](const std::string& spec) {
        std::vector<std::string> warnings;
        std::string error;
        REQUIRE(b.load(R"({"format": "tee-build", "version": 1, "spec": )" + spec + "}", BuildPart::Whole, warnings, error));
    };
    load(R"({"engine": {"idleTrim": 1500}, "car": {"mass": 1, "wheelbase": 900}})");
    REQUIRE(b.loadNotes().size() == 3);
    CHECK(status() == "3 values were cut: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE");

    // a sentence in the place of one that stands is laid out anew: one line's place does not hold two (VER-E, 24 Dec)
    for (const int width : { 1260, 1310, 1600 })
    {
        rig.host->resize(width, ui::AppFrame::kMinH);
        INFO(width);
        load(R"({"engine": {"idleTrim": 100}})");   // (nothing to say, so that the next is laid out as the first is)
        rig.host->tick(2);
        CHECK(read(rig, "1 value").empty());
        load(R"({"engine": {"idleTrim": 1500}})");
        rig.host->tick(5);
        CHECK(status().rfind("1 value was ", 0) == 0);
        load(R"({"engine": {"idleTrim": 1500}, "car": {"mass": 1, "wheelbase": 900}})");
        CHECK(status() == "3 values were cut: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE");
        REQUIRE(b.set("engine.idleTrim", 700.0));   // (its line goes, and the sentence is another)
        CHECK(status().ends_with(", and 1 more: see GARAGE"));
        REQUIRE(b.undo());
        CHECK(status() == "3 values were cut: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE");
    }
    rig.host->resize(ui::AppFrame::kMinW, ui::AppFrame::kMinH);

    // every number a build has, one alone and as the first of three: always a whole form
    int fields = 0, numbers = 0, alone = 0;
    std::string longest;
    for (const FieldInfo& info : b.fields().all())
    {
        if (info.block != "spec" || info.hidden || info.kind != FieldKind::Number || !info.hasRange())
            continue;
        const std::size_t dot = info.path.find('.', 5);
        const std::string section = info.path.substr(5, dot - 5), name = info.path.substr(dot + 1);
        if (dot == std::string::npos || name.find('.') != std::string::npos || section == "car")
            continue;
        const std::string value = std::to_string(*info.maximum * 3.0 + 1.0);
        load("{\"" + section + "\": {\"" + name + "\": " + value + "}, \"car\": {\"mass\": 1, \"wheelbase\": 900}}");
        std::string s = status();
        INFO(s);
        CHECK(s.ends_with("see GARAGE"));
        ++fields;
        numbers += s.find(" more: ") != std::string::npos ? 1 : 0;
        load("{\"" + section + "\": {\"" + name + "\": " + value + "}}");
        s = status();
        CHECK(s.rfind("1 value ", 0) == 0);
        alone += s.find(" to ") != std::string::npos ? 1 : 0;
    }
    CHECK(fields > 50);
    CHECK(numbers * 10 >= fields * 9);   // (the rest: the count, and see GARAGE)
    std::printf("load words at 1100: of %d numbers, the first of three with its numbers %d, alone with its numbers %d\n", fields,
                numbers, alone);
}

// VER-E's, 24 Dec: what was found is scrolled by the wheel, and another load's list begins at its top; it stands with no
// card chosen; and SAVE's question goes as LOAD's does when GARAGE is left.
namespace
{
    void foundFromItsTop(bool pilot)
    {
        Rig rig(pilot);
        Build& b = rig.shown.document->build();
        const auto load = [&](double trim) {   // more than there is room for
            std::string spec = R"({"engine": {"idleTrim": )" + std::to_string(trim) + "}";
            for (int i = 0; i < 40; ++i)
                spec += ", \"nosuch" + std::to_string(i) + "\": {\"thing\": 1}";
            std::vector<std::string> warnings;
            std::string error;
            REQUIRE(b.load(R"({"format": "tee-build", "version": 1, "spec": )" + spec + "}}", BuildPart::Whole, warnings, error));
            rig.tick(3);
        };
        load(1500.0);
        rig.choose("");                              // (a build with no file has no card, and none is chosen)
        rig.tick(2);
        CHECK(reads(rig, "WHEN THE OPEN BUILD WAS LOADED"));
        CHECK(reads(rig, kLine));
        const auto at = [&] {
            return pilot ? rig.view->scrollOffset(ui::garage_ids::kLoadNotes).y : rig.garage->foundScroll();
        };
        funkgui::Rect list;
        if (pilot)
        {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == kLine)
                    list = it.bounds;
        }
        else
        {
            TEE_DRAW(*rig.host);                       // (its place is known once drawn)
            list = rig.garage->foundRect();
        }
        REQUIRE_FALSE(list.isEmpty());
        CHECK(at() == 0.0f);
        rig.host->wheel(list.centreX(), list.centreY(), -4.0f);
        rig.tick(3);
        CHECK(at() > 20.0f);
        load(1600.0);
        CHECK(at() == 0.0f);
    }

    void saveAnsweredAndLeft(bool pilot)
    {
        Rig rig(pilot);
        files::BuildFile& doc = *rig.shown.document;
        const std::vector<std::string> ids = rig.shown.workspaces();
        const auto show = [&](const char* id) {
            rig.shown.showWorkspace(static_cast<int>(std::find(ids.begin(), ids.end(), id) - ids.begin()));
        };
        const std::filesystem::path file = writeOver(doc.build().fields());
        const auto ask = [&] {
            std::vector<std::string> warnings;
            std::string error;
            REQUIRE(doc.open(writeOver(doc.build().fields()), BuildPart::Whole, warnings, error));
            rig.tick(2);
            chooseFile(rig, file);
            REQUIRE(clickOn(*rig.host, "SAVE"));
            rig.tick(2);
            REQUIRE(rig.frame()->askOpen());
        };
        // answered, and another workspace shown before GARAGE's next frame: saved there and then
        ask();
        rig.frame()->askDialog()->answer(true);
        REQUIRE(has1500(file));
        show("dyno");
        CHECK_FALSE(has1500(file));
        // left with the question open: whatever is answered then writes nothing, not even once GARAGE is back
        show("garage");
        rig.tick(3);
        ask();
        show("dyno");
        rig.tick(1);
        rig.frame()->askDialog()->answer(true);
        rig.tick(2);
        show("garage");
        rig.tick(3);
        CHECK(has1500(file));
        std::error_code ec;
        std::filesystem::remove(file, ec);
    }
}

TEST_CASE("GARAGE: what was found at a load is scrolled, and another's begins at its top", "[app][garage][load-notes]")
{
    foundFromItsTop(false);
}

TEST_CASE("GARAGE, the pilot: what was found at a load is scrolled, and another's begins at its top",
          "[app][garage][pilot][load-notes]")
{
    foundFromItsTop(true);
}

TEST_CASE("GARAGE: SAVE answered as GARAGE is left is done then, never later", "[app][garage][load-notes]")
{
    saveAnsweredAndLeft(false);
}

TEST_CASE("GARAGE, the pilot: SAVE answered as GARAGE is left is done then, never later", "[app][garage][pilot][load-notes]")
{
    saveAnsweredAndLeft(true);
}
