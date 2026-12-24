// tests/shell/app/WindowStateTest.cpp: the window's state over the build (app/WindowState.h, FG2 step c), through the
// application's own panel (app::makePanel over the simulator, as tee-headless makes it) on a HeadlessHost:
// - the title names the build and marks unsaved changes;
// - a close keeps unsaved changes at the request and closes; only a keep that fails is refused and asks through the
//   frame's own dialog (Shown::ask: AppFrame::ask): CLOSE ANYWAY closes, CANCEL keeps the window, a second close while it
//   is open closes; a clean build, a window nobody sees and a frame gone close at once;
// - files dropped on the window (WindowCommands::openDropped): the first build file
//   opens as File, Open opens one; anything else is said and not opened.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "WindowState.h"
#if defined(TEE_TEST_WINDOW_COMMANDS)
 #include "Script.h"
 #include "WindowCommands.h"
 #include "audio/AudioDevice.h"
 #include "audio/Recorder.h"
 #include <SDL3/SDL.h>
#endif

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"
#include "settings/Settings.h"

#include "app/AppFrame.h"
#include "kit/gui/GuiPanel.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <future>
#include <string>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

using namespace tee;
namespace fs = std::filesystem;

namespace
{
    using Clock = std::chrono::steady_clock;

    bool clickOn(funkgui::HeadlessHost& host, const std::string& title)
    {
        for (const funkgui::A11yItem& it : host.accessibility())
            if (it.title == title && it.role == funkgui::A11yRole::button && !it.bounds.isEmpty())
            {
                host.click(it.bounds.centreX(), it.bounds.centreY());
                host.tick(20);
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

        explicit Rig(bool window = false, const char* engineName = "sim")
        {
            options.engine = engineName;
            options.sim = TEE_SOURCE_SIM_DIR;
            engine = app::loadEngine(options, 48000.0);
            REQUIRE(engine.error.empty());
            if (engine.sim != nullptr)
                REQUIRE(engine.sim->waitReady(120.0));
            controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
            shown = app::makePanel(options, engine, *controls, window);
            REQUIRE(shown.problem.empty());
            if (engine.sim != nullptr)
            {
                REQUIRE(shown.document != nullptr);
                REQUIRE(shown.ask);
            }
            host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
            host->tick(2);
        }

        ui::AppFrame* frame() const { return dynamic_cast<ui::AppFrame*>(shown.panel.get()); }

        void tick()
        {
            engine.frame();
            if (shown.frame)
                shown.frame();
            host->tick(1);
        }

        // A frame without the application's own work (Shown::frame: the bake, the assistant). The bake is first told of
        // the build there, so in a rig ticked by this alone it never starts, however long the case is held up.
        void tickPanel()
        {
            engine.frame();
            host->tick(1);
        }

        template <class Done>
        bool tickUntil(Done done)
        {
            const auto until = Clock::now() + std::chrono::seconds(30);
            while (!done() && Clock::now() < until)
            {
                tick();
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
            return done();
        }

        void dirty()
        {
            tee::Build& b = shown.document->build();
            REQUIRE(b.set("engine.compression", b.get("engine.compression") + 0.5));
            REQUIRE(shown.document->dirty());
        }

        std::string title() const { return app::windowTitle(true, shown.document->title()); }
    };
}

TEST_CASE("app: the window's title names the build and marks unsaved changes", "[shell][app][window-state]")
{
    CHECK(app::windowTitle(false, "anything") == "TheEngineEngine");
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    doc.build().name = "V8 sport";
    doc.markClean();
    CHECK(rig.title() == "V8 sport - TheEngineEngine");
    rig.dirty();
    CHECK(rig.title() == "V8 sport * - TheEngineEngine");
    doc.makeNew();
    CHECK(rig.title().rfind(" - TheEngineEngine") != std::string::npos);
    CHECK(rig.title().find('*') == std::string::npos);
}

// The lead's ruling (17 Dec): no question on an ordinary close; the unsaved changes are kept at the request, and only
// a keep that fails asks, in the frame's own dialog.
TEST_CASE("app: a close keeps unsaved changes at once; only a keep that fails asks: Cancel keeps, Close anyway closes",
          "[shell][app][window-state]")
{
    Rig rig;
    ui::AppFrame* f = rig.frame();
    REQUIRE(f != nullptr);
    files::BuildFile& doc = *rig.shown.document;
    const fs::path out = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "window-state";
    std::error_code ec;
    fs::remove_all(out, ec);
    fs::create_directories(out, ec);

    // the keep app/Main.cpp makes, into a library of the test's own
    std::unique_ptr<files::BuildLibrary> library;
    fs::path keptIn;
    int keeps = 0;
    const auto keep = [&](std::string& why) {
        ++keeps;
        return app::keepUnsaved(doc, *library, why, keptIn);
    };
    app::CloseGuard guard([&doc] { return doc.dirty(); }, keep, rig.shown.ask);

    // clean: it closes at once, nothing kept, nothing asked
    library = std::make_unique<files::BuildLibrary>(fs::path(), out / "builds");
    doc.markClean();
    CHECK(guard.requested(true));
    CHECK(keeps == 0);
    CHECK_FALSE(f->askOpen());

    // unsaved, the keep succeeds: it closes at once, the kept file is there, nothing asked
    rig.dirty();
    const std::string name = doc.build().name;
    CHECK(guard.requested(true));
    CHECK(keeps == 1);
    CHECK(keptIn == out / "builds" / "Unsaved changes.json");
    CHECK(fs::exists(keptIn));
    CHECK(doc.file() == keptIn);
    CHECK(doc.build().name == name);
    CHECK_FALSE(f->askOpen());

    // unsaved, the keep fails (the user's folder lies under a plain file: it cannot be made, root or not)
    {
        std::ofstream(out / "a-file") << "not a folder";
    }
    library = std::make_unique<files::BuildLibrary>(fs::path(), out / "a-file" / "builds");
    rig.dirty();
    // a window nobody can see, or a machine's run: it closes all the same (the end of the run says it was lost)
    CHECK(guard.requested(false));
    CHECK_FALSE(guard.lastWhy().empty());
    CHECK_FALSE(f->askOpen());
    // a person's window: refused, and the frame says why
    CHECK_FALSE(guard.requested(true));
    REQUIRE(rig.tickUntil([f] { return f->askOpen(); }));
    const std::string question = f->askDialog()->question();
    INFO(question);
    CHECK(question.rfind(app::CloseGuard::kQuestion, 0) == 0);
    CHECK(question.size() > std::string(app::CloseGuard::kQuestion).size());
    CHECK(guard.asking());
    // CANCEL: the window stays, the document with its changes
    REQUIRE(clickOn(*rig.host, "Cancel"));
    REQUIRE(rig.tickUntil([&] { return !guard.asking(); }));
    CHECK_FALSE(guard.closeAnswered());
    CHECK_FALSE(f->askOpen());
    CHECK(doc.dirty());

    // asked again, CLOSE ANYWAY: answered close, once
    CHECK_FALSE(guard.requested(true));
    REQUIRE(rig.tickUntil([f] { return f->askOpen(); }));
    REQUIRE(clickOn(*rig.host, "Close anyway"));
    REQUIRE(rig.tickUntil([&] { return !guard.asking(); }));
    CHECK(guard.closeAnswered());
    CHECK_FALSE(guard.closeAnswered());

    // a second close while the question is open closes
    CHECK_FALSE(guard.requested(true));
    REQUIRE(rig.tickUntil([f] { return f->askOpen(); }));
    CHECK(guard.requested(true));
}

// REV's finding 16: the keep fails while the frame's dialog is taken by another question (the assistant's) or the key
// dialog: AppFrame::ask would queue the close's question behind it, unseen, and the close button would seem dead. Now
// the close asks nothing and closes, and says why; the other question stays as it was, nothing queued behind it.
TEST_CASE("app: a close while the frame's dialog is taken asks nothing and closes", "[shell][app][window-state]")
{
    Rig rig;
    ui::AppFrame* f = rig.frame();
    REQUIRE(f != nullptr);
    REQUIRE(rig.shown.askBusy);
    const auto fails = [](std::string& why) {
        why = "no folder";
        return false;
    };
    app::CloseGuard guard([&rig] { return rig.shown.document->dirty(); }, fails, rig.shown.ask, rig.shown.askBusy);
    rig.dirty();
    // the assistant's question open
    std::future<bool> other = rig.shown.ask("Claude asks something else", "Fine", "Later");
    REQUIRE(rig.tickUntil([f] { return f->askOpen(); }));
    const std::string otherQuestion = f->askDialog()->question();
    CHECK(rig.shown.askBusy());
    CHECK(guard.requested(true));                    // closes: asking now would wait unseen
    CHECK_FALSE(guard.asking());
    CHECK_FALSE(guard.skipped().empty());
    CHECK(guard.lastWhy() == "no folder");
    for (int i = 0; i < 5; ++i)
        rig.tick();
    CHECK(f->askDialog()->question() == otherQuestion);   // the other question unchanged, nothing queued behind it
    REQUIRE(clickOn(*rig.host, "Later"));
    REQUIRE(rig.tickUntil([f] { return !f->askOpen(); }));
    for (int i = 0; i < 5; ++i)
        rig.tick();
    CHECK_FALSE(f->askOpen());                       // no close question surfaced after it
    // the dialog free again: the close asks, as 's case above has it
    CHECK_FALSE(rig.shown.askBusy());
    CHECK_FALSE(guard.requested(true));
    REQUIRE(rig.tickUntil([f] { return f->askOpen(); }));
    CHECK(f->askDialog()->question().rfind(app::CloseGuard::kQuestion, 0) == 0);
    CHECK(guard.skipped().empty());
}

TEST_CASE("app: a close with no dialog to ask closes at once", "[shell][app][window-state]")
{
    bool unsaved = true;
    const auto fails = [](std::string& why) {
        why = "no folder";
        return false;
    };
    app::CloseGuard none([&unsaved] { return unsaved; }, fails, {});
    CHECK(none.requested(true));
    // a frame gone: Shown::ask answers no at once, and the close is not held by a question nobody sees
    app::CloseGuard gone([&unsaved] { return unsaved; }, fails, [](std::string, std::string, std::string) {
        std::promise<bool> no;
        no.set_value(false);
        return no.get_future();
    });
    CHECK(gone.requested(true));
    CHECK_FALSE(gone.asking());
    CHECK_FALSE(gone.closeAnswered());
}

#if defined(TEE_TEST_WINDOW_COMMANDS)
TEST_CASE("app: a build file dropped on the window opens as File, Open opens one; another file is said",
          "[shell][app][window-commands]")
{
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.document = &doc;
    ctx.library = rig.shown.library;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    app::WindowCommands commands(std::move(ctx));
    commands.attach(rig.host.get());    // the menus are the host's (HeadlessHost answers them)

    const fs::path build = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "first.json";
    const fs::path other = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "economy-four-15.json";
    const std::string readme = (fs::path(TEE_SOURCE_DIR) / "README.md").string();
    REQUIRE(fs::exists(build));
    REQUIRE(fs::exists(other));

    // one drop of two files, as SDL delivers them (a file an event, then the completion): the build opens, the other
    // file is named as not opened (REV's finding 5: before, each file was a drop of its own)
    doc.markClean();
    commands.dropFile(readme);
    commands.dropFile(build.string());
    CHECK(doc.file() != build);         // nothing until the drop is complete
    commands.dropComplete();
    CHECK(doc.file() == build);
    CHECK_FALSE(doc.dirty());
    REQUIRE(said.size() >= 2);
    CHECK(said[said.size() - 2].rfind("file: opened ", 0) == 0);
    CHECK(said.back() == "file: one build opens at a time: not opened: README.md");
    // two builds in one drop: the first opens, the second is named
    said.clear();
    commands.openDropped({ other.string(), build.string() });
    CHECK(doc.file() == other);
    CHECK(said.back() == "file: one build opens at a time: not opened: first.json");

    // no build in it: said, nothing opens
    said.clear();
    commands.openDropped({ readme });
    CHECK(doc.file() == other);
    REQUIRE(said.size() == 1);
    CHECK(said.front().find("is not a build") != std::string::npos);

    // over unsaved changes: New's question first (REV's finding 5: before, the drop replaced them, no question)
    tee::Build& b = doc.build();
    REQUIRE(b.set("engine.compression", b.get("engine.compression") + 0.5));
    b.notes = "my notes, typed for an hour";
    REQUIRE(doc.dirty());
    const std::uint64_t dirtyHash = b.hash();
    commands.openDropped({ build.string() });
    REQUIRE(rig.host->pendingMenu() != nullptr);
    CHECK(doc.file() == other);
    CHECK(b.hash() == dirtyHash);
    // dismissed: nothing opens, the changes stay
    CHECK(rig.host->cancelMenu());
    CHECK(doc.file() == other);
    CHECK(doc.dirty());
    CHECK(doc.build().notes == "my notes, typed for an hour");   // REV: notes are outside undo; kept by the question
    CHECK(said.back() == "file: first.json not opened (the changes kept)");
    // asked again, DISCARD: the dropped build opens
    commands.openDropped({ build.string() });
    REQUIRE(rig.host->pendingMenu() != nullptr);
    CHECK(rig.host->chooseMenuItem("Discard them and open first.json"));
    CHECK(doc.file() == build);
    CHECK_FALSE(doc.dirty());

    // refused while the window's close question is open: nothing opens, and that is said
    said.clear();
    commands.dropFile(other.string());
    commands.dropComplete("the window's close question is open");
    CHECK(doc.file() == build);
    REQUIRE(said.size() == 1);
    CHECK(said.front() == "file: economy-four-15.json not opened: the window's close question is open");
}

// Save over a file whose value the load cut asks once (docs/handoffs/fp-load-warnings.md): the file has the person's
// 1500, this build 800. A save under another name is not that file, and is never asked of.
TEST_CASE("app: Save over a file whose value the load cut asks first", "[shell][app][window-commands]")
{
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    Build& b = doc.build();
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.document = &doc;
    ctx.library = rig.shown.library;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    ctx.cutWords = rig.shown.cutWords;
    app::WindowCommands commands(std::move(ctx));
    commands.attach(rig.host.get());
    const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "save-cut";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);
    const fs::path file = dir / "over.json", other = dir / "other.json";
    std::string over;
    {
        Build c(b.fields());
        REQUIRE(c.set("engine.idleTrim", 700.0));
        over = c.save();
        const std::string had = "\"idleTrim\": 700.0";
        const std::size_t at = over.find(had);
        REQUIRE(at != std::string::npos);
        over.replace(at, had.size(), "\"idleTrim\": 1500.0");
    }
    const auto has1500 = [](const fs::path& f) {
        std::ifstream in(f, std::ios::binary);
        const std::string text{ std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
        return text.find("\"idleTrim\": 1500") != std::string::npos;
    };
    const auto open = [&] {
        std::ofstream(file, std::ios::binary) << over;
        commands.openDropped({ file.string() });
        if (rig.host->pendingMenu() != nullptr)
            REQUIRE(rig.host->chooseMenuItem("Discard them and open over.json"));
        REQUIRE(doc.file() == file);
        REQUIRE(b.get("engine.idleTrim") == 800.0);
    };
    const auto asked = [&] {
        const auto* menu = rig.host->pendingMenu();
        REQUIRE(menu != nullptr);
        CHECK(menu->items.front().label == "The file has Idle trim 1500; this build has 800. Save over it?");
    };
    open();
    CHECK_FALSE(doc.dirty());
    commands.save();
    asked();
    REQUIRE(rig.host->cancelMenu());
    CHECK(has1500(file));
    CHECK(said.back() == "file: not saved (the file is as it was)");
    // changed while it was asked
    commands.save();
    asked();
    REQUIRE(b.set("spec.car.mass", b.get("spec.car.mass") + 7.0));
    REQUIRE(rig.host->chooseMenuItem("Save over it"));
    CHECK(has1500(file));
    CHECK(said.back() == "file: the build changed while you were asked: nothing was saved");
    // yes: written, and not asked again
    commands.save();
    asked();
    REQUIRE(rig.host->chooseMenuItem("Save over it"));
    CHECK_FALSE(has1500(file));
    CHECK_FALSE(doc.dirty());
    commands.save();
    CHECK(rig.host->pendingMenu() == nullptr);

    // Save as: another name is not asked of; the file's own name, chosen, is
    open();
    commands.saveAs();
    REQUIRE(rig.host->returnFiles({ file.string() }));
    asked();
    REQUIRE(rig.host->chooseMenuItem("Save as another file..."));
    REQUIRE(rig.host->returnFiles({ other.string() }));
    CHECK(rig.host->pendingMenu() == nullptr);
    CHECK(doc.file() == other);
    CHECK(has1500(file));
    CHECK_FALSE(has1500(other));
    commands.save();
    CHECK(rig.host->pendingMenu() == nullptr);

    // the person's own value there since: theirs, and saved
    open();
    REQUIRE(b.set("engine.idleTrim", 650.0));
    commands.save();
    CHECK(rig.host->pendingMenu() == nullptr);
    CHECK_FALSE(has1500(file));
}

// The menu over unsaved changes stays open while the build can still be changed (Claude's edits): "discard them" is said of
// the changes there were (docs/handoffs/fp-stamps.md, row 6). A change made since is kept, and that is said.
TEST_CASE("app: New and a dropped build do not discard a change made after they asked", "[shell][app][window-commands]")
{
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.document = &doc;
    ctx.library = rig.shown.library;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    app::WindowCommands commands(std::move(ctx));
    commands.attach(rig.host.get());
    Build& b = doc.build();
    const fs::path dropped = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "economy-four-15.json";
    const auto heavier = [&b] { return b.set("spec.car.mass", b.get("spec.car.mass") + 7.0); };
    const char* kKept = "file: the build changed while you were asked: nothing was discarded";
    REQUIRE(heavier());
    REQUIRE(doc.dirty());

    commands.newBuild();
    REQUIRE(rig.host->pendingMenu() != nullptr);
    REQUIRE(heavier());
    std::uint64_t now = b.hash();
    REQUIRE(rig.host->chooseMenuItem("Discard them and start a new build"));
    CHECK(b.hash() == now);
    REQUIRE_FALSE(said.empty());
    CHECK(said.back() == kKept);

    commands.openDropped({ dropped.string() });
    REQUIRE(rig.host->pendingMenu() != nullptr);
    REQUIRE(heavier());
    now = b.hash();
    REQUIRE(rig.host->chooseMenuItem("Discard them and open economy-four-15.json"));
    CHECK(b.hash() == now);
    CHECK(doc.file() != dropped);
    CHECK(said.back() == kKept);

    // the bake's write while it is open is nobody's edit (told as ServiceBake's hook tells it), and a burst of the wheel
    // still open at the question gets its step after it with nothing changed (VER-E): discarded as asked, by both
    auto* frame = dynamic_cast<ui::AppFrame*>(rig.shown.panel.get());
    REQUIRE(frame != nullptr);
    const auto wheeled = [&] {   // a value turned in the application's own panel, its burst still open
        frame->show(frame->find("engine"));
        rig.host->tick(20);
        if (frame->openInspectorValue("engine.compression") != ui::AppFrame::Opened::typing)
            return false;
        rig.host->keys("escape");
        rig.host->tick(40);
        const std::uint64_t was = b.hash();
        const funkgui::Rect v = frame->inspectorValueRect("engine.compression");
        rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
        rig.host->tick(2);
        return b.gestureOpen() && b.hash() != was;
    };
    const auto rests = [&] {
        rig.host->tick(60);
        return !b.gestureOpen();
    };
    const auto bakes = [&](double key) {
        const std::uint64_t before = b.hash();
        REQUIRE(b.setValuesOutside(b.fieldOf("ecu.maps.knockLimitKey"), { key }));
        doc.absorbBake(before, b.hash());
    };
    REQUIRE(wheeled());
    commands.openDropped({ dropped.string() });
    const std::uint64_t step = b.undoStep();
    REQUIRE(rests());
    REQUIRE(b.undoStep() != step);
    bakes(12345.0);
    REQUIRE(rig.host->chooseMenuItem("Discard them and open economy-four-15.json"));
    CHECK(doc.file() == dropped);
    REQUIRE(wheeled());
    commands.newBuild();
    REQUIRE(rests());
    bakes(12346.0);
    REQUIRE(rig.host->chooseMenuItem("Discard them and start a new build"));
    CHECK(doc.file().empty());
    CHECK_FALSE(doc.dirty());
}

// Files dropped whose names are outside the ANSI code page (the lead's rehearsal of the trial merge, 21 Dec): SDL
// hands the names as UTF-8, and openDropped made them paths and back by std::filesystem::path(std::string) and
// .string(), which read the ANSI code page where it is in effect. There a byte the page does not define ("\xC3\x81" is
// "Á", and 0x81 is not defined in 1252), or a character it cannot map (a Greek letter), THROWS. Now files::pathOf and
// files::utf8: one rule at every crossing, whatever the code page. WHAT THIS CASE SHOWS: the names said exactly. NO
// RUNNER SHOWS THE THROW HERE: on Linux and macOS a path's narrow string is UTF-8, and on Windows this program carries
// app/windows/utf8.manifest (activeCodePage UTF-8, Windows 10 1903 and later), as the application does. The rule
// matters where the manifest is not in effect (Windows before 1903, a program without it). So this case is a GUARD,
// not a proof: it keeps the names said exactly. What fails before on any platform is the helpers' rule, which
// tests/shell/BuildFilesTest.cpp proves ("names that are not text: no path, no build, nothing thrown").
TEST_CASE("app: files dropped with names outside the ANSI code page: the build opens, each name said as it is",
          "[shell][app][window-commands]")
{
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.document = &doc;
    ctx.library = rig.shown.library;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    // (the recordings' folder stays a path all the way to the recorder: RecorderTest.cpp has the case)
    STATIC_CHECK(std::is_same_v<decltype(ctx.recordFolder), fs::path>);
    app::WindowCommands commands(std::move(ctx));
    commands.attach(rig.host.get());

    const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "drop-utf8";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir, ec);
    const std::string buildName = "\xC3\x81 \xCE\x94\xCE\xAD\xCE\xBB\xCF\x84\xCE\xB1.json";   // "Á Δέλτα.json"
    const std::string textName = "\xC3\x81nother.txt";                                            // "Ánother.txt"
    const fs::path build = dir / files::pathOf(buildName), text = dir / files::pathOf(textName);
    fs::copy_file(fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "first.json", build, ec);
    REQUIRE_FALSE(ec);
    std::ofstream(text) << "not a build";
    const std::string buildText = files::utf8(build), textText = files::utf8(text);   // as SDL hands them: UTF-8

    // one drop of the two: the build opens, the other named as it is
    doc.markClean();
    commands.openDropped({ textText, buildText });
    CHECK(doc.file() == build);
    REQUIRE_FALSE(said.empty());
    CHECK(said.back() == "file: one build opens at a time: not opened: " + textName);

    // over unsaved changes: the question names the build as it is; dismissed, that is said with the name
    tee::Build& b = doc.build();
    REQUIRE(b.set("engine.compression", b.get("engine.compression") + 0.5));
    REQUIRE(doc.dirty());
    commands.openDropped({ buildText });
    REQUIRE(rig.host->pendingMenu() != nullptr);
    CHECK(rig.host->cancelMenu());
    CHECK(said.back() == "file: " + buildName + " not opened (the changes kept)");
    commands.openDropped({ buildText });
    REQUIRE(rig.host->pendingMenu() != nullptr);
    CHECK(rig.host->chooseMenuItem("Discard them and open " + buildName));
    CHECK(doc.file() == build);
    CHECK_FALSE(doc.dirty());

    // refused while the close question is open: said with the name as it is
    said.clear();
    commands.openDropped({ textText }, "the window's close question is open");
    REQUIRE(said.size() == 1);
    CHECK(said.front() == "file: " + textName + " not opened: the window's close question is open");
}

// The system's chooser stays open while the build can still be changed, or another loaded, by Claude: what is written under
// the name given is the build the chooser was opened for (docs/handoffs/fp-stamps.md, row 7).
TEST_CASE("app: Save as writes the build it was asked for, whatever is open when the name is given",
          "[shell][app][window-commands]")
{
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    Build& b = doc.build();
    settings::Settings settings;
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.document = &doc;
    ctx.library = rig.shown.library;
    ctx.settings = &settings;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    app::WindowCommands commands(std::move(ctx));
    commands.attach(rig.host.get());
    const fs::path archetypes = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes";
    const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "save-as-taken";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);
    std::vector<std::string> warnings;
    std::string error;
    const auto open = [&](const char* name) { return doc.open(archetypes / name, BuildPart::Whole, warnings, error); };
    const auto inFile = [&](const fs::path& file, BuildPart part = BuildPart::Whole) {
        Build read(b.fields());
        REQUIRE(read.loadFile(file, part, warnings, error));
        return read;
    };
    const auto name = [&](const char* file) {
        REQUIRE(rig.host->pendingFiles() != nullptr);
        REQUIRE(rig.host->returnFiles({ (dir / file).string() }));
        REQUIRE_FALSE(said.empty());
    };

    // nothing changed but by the bake (told as ServiceBake's hook tells it), and a wheel's burst that rested meanwhile and
    // so got its step after the chooser opened: the document is that file, clean, its new table in it
    REQUIRE(open("economy-four-15.json"));
    b.beginGesture();
    REQUIRE(b.set("spec.car.mass", b.get("spec.car.mass") + 3.0));
    commands.saveAs();
    b.endGesture();
    {
        const std::uint64_t before = b.hash();
        REQUIRE(b.setValuesOutside(b.fieldOf("ecu.maps.knockLimitKey"), { 12345.0 }));
        doc.absorbBake(before, b.hash());
    }
    name("same.json");
    CHECK(said.back() == "file: saved " + files::utf8(dir / "same.json"));
    CHECK(doc.file() == dir / "same.json");
    CHECK_FALSE(doc.dirty());
    CHECK(inFile(dir / "same.json").hash() == b.hash());
    CHECK(settings.lastBuild == files::utf8(dir / "same.json"));

    // edited meanwhile: the file has it as it was, the document is that file with the edit unsaved
    const std::uint64_t asked = b.hash();
    const double mass = b.get("spec.car.mass");
    commands.saveAs();
    REQUIRE(b.set("spec.car.mass", mass + 11.0));
    name("earlier.json");
    CHECK(inFile(dir / "earlier.json").hash() == asked);
    CHECK(doc.file() == dir / "earlier.json");
    CHECK(doc.dirty());
    CHECK(b.get("spec.car.mass") == mass + 11.0);
    CHECK(said.back().find("what changed since is unsaved") != std::string::npos);
    REQUIRE(b.undo());
    CHECK_FALSE(doc.dirty());          // back to what the file has

    // another build loaded meanwhile: the file has the one asked for, the other keeps its own file and is clean
    commands.saveAs();
    REQUIRE(open("vr6-28.json"));
    const std::uint64_t other = b.hash();
    name("asked.json");
    CHECK(inFile(dir / "asked.json").hash() == asked);
    CHECK(b.hash() == other);
    CHECK(doc.file() == archetypes / "vr6-28.json");
    CHECK_FALSE(doc.dirty());
    CHECK(settings.lastBuild == files::utf8(dir / "earlier.json"));
    CHECK(said.back().find("another is open now") != std::string::npos);

    // an untitled build, and a new one made meanwhile (neither has a file to tell them by): the new one stays untitled
    doc.makeNew();
    REQUIRE(b.set("spec.car.mass", mass + 22.0));
    commands.saveAs();
    doc.makeNew();
    name("untitled.json");
    CHECK(inFile(dir / "untitled.json").get("spec.car.mass") == mass + 22.0);
    CHECK(doc.file().empty());

    // a part's chooser the same: the car asked for, not the next build's
    REQUIRE(open("economy-four-15.json"));
    REQUIRE(b.set("spec.car.mass", mass + 33.0));
    commands.fileMenu();
    REQUIRE(rig.host->chooseMenuItem(412));               // Save a part, the car
    REQUIRE(rig.host->log.lastFiles.mode == funkgui::FileRequest::Mode::save);
    REQUIRE(open("vr6-28.json"));
    name("car.json");
    CHECK(inFile(dir / "car.json", BuildPart::Car).get("spec.car.mass") == mass + 33.0);
    CHECK(doc.file() == archetypes / "vr6-28.json");
}

// A document and its file are one thing (the lead, 24 Dec, on VER-S's finding): a build changed, another opened, Undo, and
// Save wrote the first over the second's file, with no question on the way.
TEST_CASE("app: Undo across an Open brings the build's own file back, and Open asks over unsaved changes",
          "[shell][app][window-commands]")
{
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    Build& b = doc.build();
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.document = &doc;
    ctx.library = rig.shown.library;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    app::WindowCommands commands(std::move(ctx));
    commands.attach(rig.host.get());
    const fs::path archetypes = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes";
    const fs::path dir = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "document-file";
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);
    const fs::path a = dir / "a.json", other = dir / "b.json";
    fs::copy_file(archetypes / "economy-four-15.json", a);
    fs::copy_file(archetypes / "vr6-28.json", other);
    const auto bytes = [](const fs::path& f) {
        std::ifstream in(f, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(in), {});
    };
    const std::string otherBytes = bytes(other);
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(doc.open(a, BuildPart::Whole, warnings, error));
    const auto heavier = [&b] { return b.set("spec.car.mass", b.get("spec.car.mass") + 7.0); };
    const auto choose = [&](const fs::path& f) {
        commands.open();
        return rig.host->returnFiles({ f.string() });
    };

    // File, Open over an unsaved change: asked, kept when dismissed, opened when discarded
    REQUIRE(heavier());
    const std::uint64_t mine = b.hash();
    REQUIRE(choose(other));
    REQUIRE(rig.host->pendingMenu() != nullptr);
    CHECK(b.hash() == mine);
    REQUIRE(rig.host->cancelMenu());
    CHECK(b.hash() == mine);
    CHECK(said.back() == "file: b.json not opened (the changes kept)");
    REQUIRE(choose(other));
    REQUIRE(rig.host->chooseMenuItem("Discard them and open b.json"));
    CHECK(doc.file() == other);
    CHECK_FALSE(doc.dirty());

    // taken back: the build with its file, its name and its unsaved change; Save writes there and nowhere else
    REQUIRE(b.undo());
    CHECK(b.hash() == mine);
    CHECK(doc.file() == a);
    CHECK(doc.dirty());
    commands.save();
    CHECK(said.back() == "file: saved " + files::utf8(a));
    CHECK_FALSE(doc.dirty());
    CHECK(bytes(other) == otherBytes);
    // and forth again: the other, saved as it was; nothing unsaved, so nothing is asked
    REQUIRE(b.redo());
    CHECK(doc.file() == other);
    CHECK_FALSE(doc.dirty());
    REQUIRE(choose(a));
    CHECK(rig.host->pendingMenu() == nullptr);
    CHECK(doc.file() == a);
    CHECK(b.hash() == mine);

    // a build that never had a file: Save asks for a name, and the one opened over it is left alone
    doc.makeNew();
    REQUIRE(heavier());
    REQUIRE(choose(other));
    REQUIRE(rig.host->chooseMenuItem("Discard them and open b.json"));
    REQUIRE(b.undo());
    CHECK(doc.file().empty());
    CHECK(doc.dirty());
    commands.save();
    REQUIRE(rig.host->pendingFiles() != nullptr);
    CHECK(rig.host->cancelFiles());
    CHECK(bytes(other) == otherBytes);

    // the menu's recent files and builds ask as well
    commands.fileMenu();
    REQUIRE(rig.host->chooseMenuItem("b.json"));
    REQUIRE(rig.host->pendingMenu() != nullptr);
    CHECK(rig.host->pendingMenu()->items.front().label == "The build has unsaved changes");
    REQUIRE(rig.host->cancelMenu());
    commands.fileMenu();
    REQUIRE(rig.host->chooseMenuItem("v8  (shipped)"));
    REQUIRE(rig.host->pendingMenu() != nullptr);
    REQUIRE(rig.host->cancelMenu());
    CHECK(doc.file().empty());

    // Save as for one build, the name given that of the file opened meanwhile: the file is the first's now, so the open
    // build has no file and is unsaved, and Save asks for its name
    REQUIRE(doc.open(a, BuildPart::Whole, warnings, error));
    const std::uint64_t first = b.hash();
    commands.saveAs();
    REQUIRE(doc.open(other, BuildPart::Whole, warnings, error));
    const std::uint64_t second = b.hash();
    REQUIRE(rig.host->returnFiles({ other.string() }));
    Build read(b.fields());
    REQUIRE(read.loadFile(other, BuildPart::Whole, warnings, error));
    CHECK(read.hash() == first);
    CHECK(b.hash() == second);
    CHECK(doc.file().empty());
    CHECK(doc.dirty());
    REQUIRE(b.undo());                  // the first again: that file is its, and it is saved
    CHECK(doc.file() == other);
    CHECK_FALSE(doc.dirty());
}

// A script's `drop` line is one drop, whatever it names: SDL's three kinds of event in its order, every file among them,
// and two lines are two drops (app/Main.cpp pushes them; shell.window.open reads the whole route in a window).
TEST_CASE("app: a script's drop line is one drop of all its files, as SDL delivers one", "[shell][app][window-commands]")
{
    app::Script s;
    std::string why;
    REQUIRE(app::parseScript("0.5 drop a.txt b.txt c.txt\n0.5 drop app d.txt\n", s, why));
    REQUIRE(s.events.size() == 2);
    std::vector<std::vector<std::string>> drops;
    std::vector<std::string> now;
    for (const app::ScriptEvent& line : s.events)
    {
        const std::uint32_t window = line.a != 0.0 ? 0u : 7u;
        const std::vector<SDL_Event> events = app::dropEvents(line.files, window);
        REQUIRE(events.size() == line.files.size() + 2);
        CHECK(events.front().type == SDL_EVENT_DROP_BEGIN);
        for (const SDL_Event& e : events)
        {
            CHECK(e.drop.windowID == window);
            if (e.type == SDL_EVENT_DROP_FILE)
                now.emplace_back(e.drop.data);
            else if (e.type == SDL_EVENT_DROP_COMPLETE)
                drops.push_back(std::exchange(now, {}));
        }
    }
    CHECK(drops == std::vector<std::vector<std::string>>{ { "a.txt", "b.txt", "c.txt" }, { "d.txt" } });
}

// The audio menu's Record, chosen as a person does (SDL's dummy driver plays): a file of the take appears in the folder
// the commands were given, made if it is not there, its name said as it is; chosen again, it stops, and the file is whole.
TEST_CASE("app: the audio menu records into the folder it was given, and says the file", "[shell][app][window-commands]")
{
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    const fs::path under = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "menu-record";
    std::error_code ec;
    fs::remove_all(under, ec);
    const fs::path folder = under / files::pathOf("\xCE\x94\xCE\xAD\xCE\xBB\xCF\x84\xCE\xB1") / "recordings";   // "Δέλτα"

    Rig rig(false, "tone");
    audio::Recorder recorder;
    audio::RecordingSource tap(*rig.engine.player, recorder);
    audio::Device device(tap);
    std::string why;
    REQUIRE(device.open({}, why));
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.device = &device;
    ctx.recorder = &recorder;
    ctx.recordFolder = folder;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    app::WindowCommands commands(std::move(ctx));
    commands.attach(rig.host.get());

    commands.audioMenu();
    REQUIRE(rig.host->chooseMenuItem("Record the output to a file"));
    REQUIRE(recorder.recording());
    const auto until = Clock::now() + std::chrono::seconds(10);
    while (recorder.written() == 0 && Clock::now() < until)
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    commands.audioMenu();
    REQUIRE(rig.host->chooseMenuItem("Stop recording"));
    CHECK_FALSE(recorder.recording());
    CHECK(recorder.written() > 0);

    std::vector<fs::path> made;
    for (const auto& e : fs::directory_iterator(folder))
        made.push_back(e.path());
    REQUIRE(made.size() == 1);
    CHECK(made.front().extension() == ".wav");
    CHECK(fs::file_size(made.front()) == 58 + recorder.written() * 8);
    REQUIRE(said.size() == 2);
    CHECK(said.front() == "record: writing " + files::utf8(made.front()));
    CHECK(said.back() == "record: stopped, " + std::to_string(recorder.written()) + " frames");
    device.close();
}
#endif

// An App window delivers F1..F12 and Insert to the frame as keys (DesktopHost did not). The lead's ruling (17 Dec):
// accepted, and those the frame does not bind must be inert, proved here: each pressed and released on the frame as the
// window delivers it (Panel::key, then keyUp; HeadlessHost's keys() has no names for them), and nothing changes: not
// consumed, no field written, no focus moved, no menu, chooser, copy or announcement, the accessible tree the same.
// F1 (help) and F11 (full screen) are bound since FG4 (7d0317b and the kit's F1): theirs to test, not inert. So is F6
// (the keyboard between the inspector and the stage, the lead's ruling of 22 Dec): frame.f6 tests it, and that it writes
// nothing.
// The frame says two things by the real clock, whatever is pressed (VER-G, 22 Dec: "Bakes once your edits rest" became
// "Baking the spark map 0 of 48" between two keys under load): the bake's progress, so no bake here (Rig::tickPanel); and
// the ribbon's predicted curve, worked out beside the frame, so its value alone is not compared. Neither can hide a key:
// what moves the bake or the curve is a field written, and the document is compared.
TEST_CASE("app: F2..F5, F7..F10, F12 and Insert reaching the frame from an App window are inert", "[shell][app][window-state]")
{
    Rig rig;
    for (int i = 0; i < 10; ++i)
        rig.tickPanel();
    int curves = 0;
    const auto snapshot = [&rig, &curves] {
        std::string s;
        curves = 0;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
        {
            const bool curve = it.title == "Predicted torque and power";
            curves += curve ? 1 : 0;
            s += std::to_string(it.id) + "|" + it.title + "|" + (curve ? std::string("(by the clock)") : it.value) + "|"
                 + std::to_string(it.checked) + "\n";
        }
        return s;
    };
    const auto logLine = [&rig] {
        const auto& l = rig.host->log;
        return std::to_string(l.menuRequests) + "," + std::to_string(l.fileRequests) + "," + std::to_string(l.copies)
               + "," + std::to_string(l.a11yFocusCalls) + "," + std::to_string(l.announcements.size());
    };
    const std::uint64_t hash = rig.shown.document->build().hash();
    const bool dirty = rig.shown.document->dirty();
    const std::string tree = snapshot(), log = logLine();
    REQUIRE(curves == 1);       // the one value left out, by its name
    const std::pair<funkgui::Key, const char*> keys[] = {
        { funkgui::Key::f2, "F2" }, { funkgui::Key::f3, "F3" }, { funkgui::Key::f4, "F4" }, { funkgui::Key::f5, "F5" },
        { funkgui::Key::f7, "F7" }, { funkgui::Key::f8, "F8" }, { funkgui::Key::f9, "F9" },
        { funkgui::Key::f10, "F10" }, { funkgui::Key::f12, "F12" }, { funkgui::Key::insert, "Insert" } };
    for (const auto& [key, name] : keys)
    {
        INFO(name);
        funkgui::KeyEvent e;
        e.key = key;
        CHECK_FALSE(rig.shown.panel->key(e));
        rig.tickPanel();
        rig.shown.panel->keyUp(e);
        rig.tickPanel();
        CHECK(rig.shown.document->build().hash() == hash);
        CHECK(rig.shown.document->dirty() == dirty);
        CHECK_FALSE(rig.frame()->keysToText());
        CHECK(logLine() == log);
        CHECK(snapshot() == tree);
    }
}

// A window sends key releases (FunkGui 0.29.0's App: Panel::keyUp), so the application's window turns FG4's option on:
// the frame (and its field pages) and the reference's panel; headless (no releases) keeps the kit's timer.
TEST_CASE("app: the window's panels take key releases; a headless one keeps the timer", "[shell][app][window-state]")
{
    {
        Rig window(true);
        REQUIRE(window.frame() != nullptr);
        CHECK(window.frame()->keyReleases());
    }
    {
        Rig headless(false);
        CHECK_FALSE(headless.frame()->keyReleases());
    }
    {
        Rig reference(true, "ref");
        auto* gui = dynamic_cast<ui::GuiPanel*>(reference.shown.panel.get());
        REQUIRE(gui != nullptr);
        CHECK(gui->keyReleases());
    }
}
