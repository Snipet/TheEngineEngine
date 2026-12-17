// tests/shell/app/EngineChatTest.cpp: the engine card's case (k) (the owner's ruling, 29 Nov: "allow Claude to start
// and stop the engine"; the lead's addition): the chat's own line holds the keyboard (the owner typed there and the
// line keeps the keys: AppFrame::keysToText), and the assistant's `engine` tool, called as the chat's turns call it
// (the session's tools on a worker: the real chat needs a key and the network), starts the engine all the same: an
// assistant's press of the start key is not the keyboard's. The line keeps the keyboard and its text.
//
// Over the application's own frame (app::makePanel over the simulator) and its own Controls; no audio device here,
// so the frame feeds the engine its blocks by hand, as the device's thread would; the window's order
// (app/WindowEvents.h) tells the controls a field has the keyboard, as in the app.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "WindowEvents.h"

#include "input/Controls.h"
#include "input/Driver.h"
#include "input/Keys.h"
#include "input/SdlInput.h"
#include "player/SimAdapter.h"

#include "app/AppFrame.h"
#include "tee/assistant/Session.h"
#include "tee/assistant/Tools.h"

#include <funkgui/panel/HeadlessHost.h>

#include "../../ui/HostKeys.h"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;

    // The chat's line, as the frame's accessibility gives it: its place and its text.
    const funkgui::A11yItem* chatLine(funkgui::HeadlessHost& host, std::vector<funkgui::A11yItem>& items)
    {
        items = host.accessibility();
        for (const funkgui::A11yItem& it : items)
            if (it.title == "Message to Claude" && !it.bounds.isEmpty())
                return &it;
        return nullptr;
    }
}

TEST_CASE("the engine card (k): the chat's line holds the keyboard and Claude starts the engine all the same",
          "[app][assistant][engine]")
{
    app::Options options;
    options.engine = "sim";
    options.sim = TEE_SOURCE_SIM_DIR;
    app::Engine engine = app::loadEngine(options, 48000.0);
    REQUIRE(engine.error.empty());
    REQUIRE(engine.sim != nullptr);
    REQUIRE(engine.sim->waitReady(120.0));
    auto controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
    app::Shown shown = app::makePanel(options, engine, *controls, false);
    REQUIRE(shown.problem.empty());
    REQUIRE(shown.assistant != nullptr);
    REQUIRE(shown.keysToText);
    auto host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
    auto* frame = dynamic_cast<ui::AppFrame*>(shown.panel.get());
    REQUIRE(frame != nullptr);

    // the window's own order (app/WindowEvents.h): once a frame it tells the controls a field has the keyboard
    input::SdlInput sdl(*controls);
    app::WindowEvents events(app::WindowEvents::Parts{ {}, {}, &sdl, controls.get(), shown.keysToText });

    engine.player->prepare(48000.0, 800);
    std::vector<float> l(800), r(800);
    // one window frame: the order's, the controls (the Driver's clock), the engine's block, the frames, the panel
    const auto tick = [&] {
        events.frame();
        controls->tick(1.0f / 60.0f);
        engine.player->process(l.data(), r.data(), 800);
        engine.frame();
        if (shown.frame)
            shown.frame();
        host->tick(1);
    };
    for (int i = 0; i < 5; ++i)
        tick();
    REQUIRE(controls->engineState() == "stopped");

    // the chat open, its line clicked into and typed in: the line holds the keyboard
    frame->openChat(true);
    for (int i = 0; i < 3; ++i)
        tick();
    std::vector<funkgui::A11yItem> items;
    const funkgui::A11yItem* line = chatLine(*host, items);
    REQUIRE(line != nullptr);
    host->click(line->bounds.centreX(), line->bounds.centreY());
    tick();
    REQUIRE(shown.keysToText());
    {
        const std::string why = tee::test::typeText(*host, "start the engine");
        INFO(why);
        CHECK(why.empty());
    }
    tick();
    line = chatLine(*host, items);
    REQUIRE(line != nullptr);
    REQUIRE(line->value == "start the engine");
    REQUIRE(controls->typing());   // the controls know a field has the keyboard (no key drives the car)

    // the tool, as the chat's turn calls it: on a worker, the frame ticking meanwhile
    assistant::Session* s = shown.assistant;
    auto call = std::async(std::launch::async, [s] {
        return s->tools().call("engine", nlohmann::json{ { "action", "start" } });
    });
    const auto until = Clock::now() + std::chrono::seconds(30);
    while (call.wait_for(std::chrono::seconds(0)) != std::future_status::ready && Clock::now() < until)
    {
        tick();
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    REQUIRE(call.wait_for(std::chrono::seconds(0)) == std::future_status::ready);
    const assistant::Result result = call.get();
    INFO(result.value.dump());
    CHECK_FALSE(result.isError);
    CHECK(controls->engineState() == "running");
    // the line kept the keyboard and its text
    CHECK(shown.keysToText());
    CHECK(controls->typing());
    line = chatLine(*host, items);
    REQUIRE(line != nullptr);
    CHECK(line->value == "start the engine");
    tick();
    CHECK(controls->status().find("Claude started the engine") != std::string::npos);

    // the lead's mend (30 Nov). get_status during a stop's hold says "running" until it has stopped, never "starting":
    // the owner's hold of the start key on the running engine (the session's jobs run one at a time, so a get_status
    // during Claude's own hold waits for it; the Controls' case (l) has that hold's "stopping")
    const auto ticksUntil = [&](auto&& done) {
        const auto by = Clock::now() + std::chrono::seconds(30);
        while (!done() && Clock::now() < by)
        {
            tick();
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        return done();
    };
    const auto called = [&](const char* name, nlohmann::json args) {
        auto f = std::async(std::launch::async, [s, name, args] { return s->tools().call(name, args); });
        REQUIRE(ticksUntil([&] { return f.wait_for(std::chrono::seconds(0)) == std::future_status::ready; }));
        return f.get();
    };
    {
        // the line let go, as the owner's Escape does: the keyboard the driver's again
        const std::string why = tee::test::pressKeys(*host, "escape");
        INFO(why);
        CHECK(why.empty());
    }
    for (int i = 0; i < 30; ++i)   // and Claude's start tap well up
        tick();
    REQUIRE_FALSE(controls->typing());
    REQUIRE(controls->key(input::key::kReturn, true));
    for (int i = 0; i < 10; ++i)
        tick();
    REQUIRE(controls->frame().ignition == 2);
    const assistant::Result held = called("get_status", nlohmann::json::object());
    INFO(held.value.dump());
    CHECK(held.value.value("engine", std::string()) == "running");
    // held past offHold, let go: it stops (the Driver's "hold: stop")
    for (int i = 0; i < static_cast<int>(60.0f * (input::DriverSettings{}.offHold + 0.2f)); ++i)
        tick();
    controls->key(input::key::kReturn, false);
    REQUIRE(ticksUntil([&] { return controls->engineState() == "stopped"; }));
    CHECK(called("get_status", nlohmann::json::object()).value.value("engine", std::string()) == "stopped");

    // Claude's stop, as the chat's turn calls it: the line says it is stopping, then that it stopped
    REQUIRE(called("engine", nlohmann::json{ { "action", "start" } }).value.value("engine", std::string()) == "running");
    for (int i = 0; i < 30; ++i)
        tick();
    auto stop = std::async(std::launch::async, [s] {
        return s->tools().call("engine", nlohmann::json{ { "action", "stop" } });
    });
    REQUIRE(ticksUntil([&] { return controls->engineState() == "stopping"; }));
    CHECK(controls->status().find("Claude is stopping the engine") != std::string::npos);
    REQUIRE(ticksUntil([&] { return stop.wait_for(std::chrono::seconds(0)) == std::future_status::ready; }));
    const assistant::Result stopped = stop.get();
    INFO(stopped.value.dump());
    CHECK_FALSE(stopped.isError);
    CHECK(controls->engineState() == "stopped");
    tick();
    CHECK(controls->status().find("Claude stopped the engine") != std::string::npos);

    // Non-ASCII typed into the chat's line (card FG1; FG5 asked where such text is lost): e acute, the degree sign, a
    // right arrow and a Greek lambda through HeadlessHost::type(), one Key::character a code point as a desktop window
    // delivers typed text, read back whole from the line's accessibility value. In this case and not one of its own:
    // one compile of the simulator a process (docs/plan/01-rules.md, section 3).
    {
        const std::string typed = "\xC3\xA9\xC2\xB0\xE2\x86\x92\xCE\xBB";
        line = chatLine(*host, items);
        REQUIRE(line != nullptr);
        host->click(line->bounds.centreX(), line->bounds.centreY());
        tick();
        line = chatLine(*host, items);
        REQUIRE(line != nullptr);
        const std::string before = line->value;
        const std::string why = tee::test::typeText(*host, typed);
        INFO(why);
        CHECK(why.empty());
        tick();
        line = chatLine(*host, items);
        REQUIRE(line != nullptr);
        CHECK(line->value == before + typed);
    }
}
