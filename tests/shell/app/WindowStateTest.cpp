// tests/shell/app/WindowStateTest.cpp: the window's state over the build (app/WindowState.h, FG2 step c), through the
// application's own panel (app::makePanel over the simulator, as tee-headless makes it) on a HeadlessHost:
// - the title names the build and marks unsaved changes;
// - a close over unsaved changes is refused and asks through the frame's own dialog (Shown::ask: AppFrame::ask):
//   CLOSE answers close, CANCEL keeps the window, a second close while it is open asks nothing more; a clean build, a
//   window nobody sees and a frame gone close at once;
// - files dropped on the window (WindowCommands::openDropped, where the application is built): the first build file
//   opens as File, Open opens one; anything else is said and not opened.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "WindowState.h"
#if defined(TEE_TEST_WINDOW_COMMANDS)
 #include "WindowCommands.h"
#endif

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"

#include "app/AppFrame.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <filesystem>
#include <future>
#include <string>
#include <thread>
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
            REQUIRE(shown.ask);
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

TEST_CASE("app: a close over unsaved changes asks through the frame's dialog: Close closes, Cancel keeps",
          "[shell][app][window-state]")
{
    Rig rig;
    ui::AppFrame* f = rig.frame();
    REQUIRE(f != nullptr);
    app::CloseGuard guard([&rig] { return rig.shown.document->dirty(); }, rig.shown.ask);

    // clean: it closes at once, nothing asked
    rig.shown.document->markClean();
    CHECK(guard.requested(true));
    CHECK_FALSE(f->askOpen());

    // unsaved, a window nobody can see (minimised, hidden) or a machine's run: it closes as before, nothing asked
    rig.dirty();
    CHECK(guard.requested(false));
    CHECK_FALSE(f->askOpen());

    // unsaved, a person's window: refused, and the frame asks
    CHECK_FALSE(guard.requested(true));
    REQUIRE(rig.tickUntil([f] { return f->askOpen(); }));
    CHECK(f->askDialog()->question() == app::CloseGuard::kQuestion);
    CHECK(guard.asking());
    CHECK_FALSE(guard.closeAnswered());
    CHECK_FALSE(guard.requested(true));          // asked again while it is open: refused, not asked twice
    // CANCEL: the window stays, the changes with it
    REQUIRE(clickOn(*rig.host, "Cancel"));
    REQUIRE(rig.tickUntil([&] { return !guard.asking(); }));
    CHECK_FALSE(guard.closeAnswered());
    CHECK_FALSE(f->askOpen());
    CHECK(rig.shown.document->dirty());

    // asked again, CLOSE: answered close, once
    CHECK_FALSE(guard.requested(true));
    REQUIRE(rig.tickUntil([f] { return f->askOpen(); }));
    REQUIRE(clickOn(*rig.host, "Close"));
    REQUIRE(rig.tickUntil([&] { return !guard.asking(); }));
    CHECK(guard.closeAnswered());
    CHECK_FALSE(guard.closeAnswered());
    CHECK(rig.shown.document->dirty());          // (kept as "Unsaved changes" by app/Main.cpp after the window)
}

TEST_CASE("app: a close with no dialog to ask closes at once", "[shell][app][window-state]")
{
    bool unsaved = true;
    app::CloseGuard none([&unsaved] { return unsaved; }, {});
    CHECK(none.requested(true));
    // a frame gone: Shown::ask answers no at once, and the close is not held by a question nobody sees
    app::CloseGuard gone([&unsaved] { return unsaved; }, [](std::string, std::string, std::string) {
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
          "[shell][app][window-state]")
{
    Rig rig;
    files::BuildFile& doc = *rig.shown.document;
    std::vector<std::string> said;
    app::WindowCommands::Context ctx;
    ctx.document = &doc;
    ctx.library = rig.shown.library;
    ctx.say = [&said](const std::string& line) { said.push_back(line); };
    app::WindowCommands commands(std::move(ctx));

    const fs::path build = fs::path(TEE_SOURCE_DIR) / "content" / "builds" / "first.json";
    REQUIRE(fs::exists(build));
    commands.openDropped({ (fs::path(TEE_SOURCE_DIR) / "README.md").string(), build.string() });
    CHECK(doc.file() == build);
    CHECK_FALSE(doc.dirty());
    REQUIRE_FALSE(said.empty());
    CHECK(said.back().rfind("file: opened ", 0) == 0);

    said.clear();
    commands.openDropped({ (fs::path(TEE_SOURCE_DIR) / "README.md").string() });
    CHECK(doc.file() == build);
    REQUIRE(said.size() == 1);
    CHECK(said.front().find("is not a build") != std::string::npos);
}
#endif
