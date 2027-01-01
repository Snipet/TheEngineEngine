// tests/shell/app/FaultStopTest.cpp: an engine its own faults stopped (SimHost's restart policy,
// docs/handoffs/c-restart-policy.md), through the application's own panel, driver and assistant: the stop is on the
// screen, whole; START starts the engine again, held or tapped; the assistant is told why it stopped
// (docs/handoffs/fp-stop.md). The simulator is sim/ with one line added: FLAG_FAULT told in every block the engine runs
// while spec.engine.idleTrim is over 700, so the document says whether a start faults.
#include "CaseName.h"
#include "Engine.h"
#include "Offline.h"
#include "Options.h"

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"
#include "tee/Build.h"
#include "tee/SimHost.h"
#include "tee/assistant/Session.h"
#include "tee/assistant/Tools.h"

#include "app/AppFrame.h"

#include <funkgui/panel/HeadlessHost.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <future>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace tee;
namespace fs = std::filesystem;

namespace
{
    // `noStart`: over the bound the program fails a bounds check in place of the flag, and so does every fresh one's init
    fs::path faultySim(bool noStart)
    {
        const fs::path out = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / "fault-stop-sim" / test::caseName();
        std::error_code ec;
        fs::remove_all(out, ec);
        fs::create_directories(out.parent_path());
        fs::copy(TEE_SOURCE_SIM_DIR, out, fs::copy_options::recursive);
        std::ifstream in(out / "engine.fm", std::ios::binary);
        std::string text{ std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
        in.close();
        const std::string last = "        writeTelemetry(peak);\n";
        const std::size_t at = text.rfind(last);
        REQUIRE(at != std::string::npos);
        const std::string outside = "            modelUse[(int)spec.engine.idleTrim] = 0;\n";
        text.insert(at + last.size(), "        if (ecu.state == 2 && spec.engine.idleTrim > 700.0f)\n"
                                          + (noStart ? outside : "            tel.engine.flags = tel.engine.flags | FLAG_FAULT;\n"));
        if (noStart)
        {
            const std::string init = "    void init(float hostRate)\n    {\n";
            const std::size_t body = text.find(init);
            REQUIRE(body != std::string::npos);
            text.insert(body + init.size(), "        if (spec.engine.idleTrim > 700.0f)\n" + outside);
        }
        std::ofstream(out / "engine.fm", std::ios::binary) << text;
        return out;
    }

    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        app::Shown shown;
        std::unique_ptr<funkgui::HeadlessHost> host;
        std::vector<float> l = std::vector<float>(800), r = std::vector<float>(800);

        explicit Rig(bool noStart = false)
        {
            options.engine = "sim";
            options.sim = faultySim(noStart).string();
            options.checks = noStart;
            engine = app::loadEngine(options, 48000.0);
            INFO(engine.error);
            REQUIRE(engine.sim != nullptr);
            REQUIRE(engine.sim->waitReady(120.0));
            engine.sim->prepare(48000.0, 800);
            controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
            shown = app::makePanel(options, engine, *controls, false);
            REQUIRE(shown.problem.empty());
            host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
            host->resize(ui::AppFrame::kMinW, ui::AppFrame::kMinH);
            run(0.2);
        }

        SimHost& sim() const { return engine.sim->host(); }
        Build& build() const { return shown.document->build(); }

        // A sixtieth of a second of the application, as its window's loop has it, and of its sound
        void frame()
        {
            engine.frame();
            shown.frame();
            controls->tick(1.0f / 60.0f);
            engine.sim->process(l.data(), r.data(), 800);
            sim().service();
            host->tick(1);
        }
        void run(double seconds)
        {
            for (int i = 0; i < static_cast<int>(seconds * 60.0); ++i)
                frame();
        }
        template <class Done>
        bool runUntil(double seconds, Done done)
        {
            for (int i = 0; i < static_cast<int>(seconds * 60.0) && !done(); ++i)
                frame();
            return done();
        }

        funkgui::Rect startButton() const
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.title == "Start" && it.role == funkgui::A11yRole::button)
                    return it.bounds;
            FAIL("no START");
            return {};
        }
        void holdStart(double seconds)
        {
            const funkgui::Rect b = startButton();
            host->moveTo(b.centreX(), b.centreY());
            host->press(b.centreX(), b.centreY());
            run(seconds);
            host->release();
            run(0.1);
        }

        // The stop's words on the screen, whole: in one line or two, each within its room, one right under the other
        std::string said() const
        {
            const auto shownAt = [this](const std::string& words, const funkgui::Rect* over) {
                for (const funkgui::A11yItem& it : host->accessibility())
                    if (it.title == words && it.bounds.h > 0.0f && it.bounds.y < 48.0f
                        && funkgui::text::width(funkgui::FontService::get().atlas(), words.c_str(), ui::kWidgetSmall) <= it.bounds.w
                        && (over == nullptr || (it.bounds.x == over->x && it.bounds.y >= over->bottom())))
                        return it.bounds;
                return funkgui::Rect{};
            };
            std::vector<std::string> forms = app::stopForms(sim().stopReason());
            for (const std::string& form : forms)
            {
                if (!shownAt(form, nullptr).isEmpty())
                    return form;
                for (std::size_t at = form.find(' '); at != std::string::npos; at = form.find(' ', at + 1))
                    if (const funkgui::Rect first = shownAt(form.substr(0, at), nullptr); !first.isEmpty())
                        if (!shownAt(form.substr(at + 1), &first).isEmpty())
                            return form;
            }
            return {};
        }

        // any of the stop's words, whatever the host says now
        bool saysStopped() const
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.bounds.h > 0.0f && it.bounds.y < 48.0f && it.title.find("press start") != std::string::npos)
                    return true;
            return false;
        }

        assistant::Result call(const std::string& tool, const nlohmann::json& args)
        {
            assistant::Session* s = shown.assistant;
            auto f = std::async(std::launch::async, [s, tool, args] { return s->tools().call(tool, args); });
            while (f.wait_for(std::chrono::milliseconds(1)) != std::future_status::ready)
                frame();
            return f.get();
        }
        // The same with no audio running: the window's frames, and no block of sound (a device lost or being changed)
        assistant::Result callSilent(const std::string& tool, const nlohmann::json& args)
        {
            assistant::Session* s = shown.assistant;
            auto f = std::async(std::launch::async, [s, tool, args] { return s->tools().call(tool, args); });
            while (f.wait_for(std::chrono::milliseconds(1)) != std::future_status::ready)
            {
                engine.frame();
                shown.frame();
                controls->tick(1.0f / 60.0f);
                host->tick(1);
            }
            return f.get();
        }
    };

    constexpr const char* kReason = "stopped: the engine faulted 3 times in a row (the simulator put a diverged engine at rest "
                                    "(FLAG_FAULT)): press start";
}

TEST_CASE("app: the words of an engine its faults stopped, in the room there is, always end with what to do", "[shell][app]")
{
    const std::vector<std::string> forms = app::stopForms(kReason);
    REQUIRE(forms.size() == 3);
    CHECK(forms[0] == kReason);
    CHECK(forms[1] == "stopped: the engine faulted 3 times in a row: press start");
    CHECK(forms[2] == "the engine stopped: press start");
    CHECK(app::stopForms("").empty());
}

// Only a build with checks (--checks) can have it: no instance to run, and neither START, an edit nor another build makes
// one, so "press start" would be false. The frame said nothing at its smallest window (24 Dec).
TEST_CASE("app: an engine with no instance to run is said to be stopped, and not to press start", "[shell][app]")
{
    Rig rig(true);
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, [&] { return rig.controls->engineState() == "running"; }));
    CHECK(rig.engine.stopped().empty());
    REQUIRE(rig.build().set("engine.idleTrim", 750.0));
    REQUIRE(rig.runUntil(8.0, [&] { return !rig.engine.stopped().empty(); }));
    rig.run(0.2);
    const std::string why = rig.engine.stopped();
    INFO(why);
    CHECK_FALSE(rig.sim().faultStopped());
    const std::vector<std::string> forms = app::stopForms(why);
    REQUIRE(forms.size() == 3);
    CHECK(forms[0].find("; a fresh instance failed too: ") != std::string::npos);
    CHECK(forms[0].find('\n') == std::string::npos);
    CHECK(forms[1] == "Engine::process failed a bounds check: restart the application");
    CHECK(forms[2] == "the engine stopped: restart the application");
    for (const std::string& form : forms)
    {
        CHECK(form.ends_with(": restart the application"));
        CHECK(form.find("press start") == std::string::npos);
    }
    CHECK(rig.said() == forms[1]);

    // the words are true: the cause put right, and START, run nothing
    REQUIRE(rig.build().set("engine.idleTrim", 0.0));
    rig.holdStart(1.0);
    rig.run(3.0);
    CHECK(rig.said() == forms[1]);
    double loudest = 0.0;
    for (int i = 0; i < 30; ++i)
    {
        rig.frame();
        for (const float v : rig.l)
            loudest = std::max(loudest, std::fabs(static_cast<double>(v)));
    }
    CHECK(loudest == 0.0);
}

TEST_CASE("app: an engine its faults stopped: said on the screen, started by START, and the assistant is told", "[shell][app]")
{
    Rig rig;
    const auto stopped = [&] { return rig.sim().faultStopped(); };
    const auto trim = [&](double v) { REQUIRE(rig.build().set("engine.idleTrim", v)); };
    trim(750.0);
    CHECK(rig.said().empty());

    // started, and faulting: stopped at the third, and said
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, stopped));
    rig.run(0.2);
    CHECK(rig.sim().stopReason() == kReason);
    CHECK(rig.engine.stopped() == kReason);
    CHECK(rig.said() == "stopped: the engine faulted 3 times in a row: press start");
    CHECK(rig.controls->engineState() == "stopped");
    CHECK(rig.controls->engineRpm() == 0.0);

    // nobody touches it, but for what a bake writes: it stays stopped, and nothing starts it
    const std::uint32_t restarts = rig.engine.sim->hostStats().restarts;
    const int key = rig.build().fieldOf("ecu.maps.knockLimitKey");
    for (int i = 0; i < 4; ++i)
    {
        rig.run(2.0);
        REQUIRE(rig.build().setValuesOutside(key, { 1000.0 + i }));
    }
    CHECK(stopped());
    CHECK(rig.engine.sim->hostStats().restarts == restarts);
    CHECK(rig.said().ends_with("press start"));

    // the assistant: what stopped it, a stop asked of it, and a start that ends as the last did
    assistant::Result r = rig.call("get_status", nlohmann::json::object());
    INFO(r.value.dump());
    REQUIRE_FALSE(r.isError);
    CHECK(r.value["engine"] == "stopped");
    CHECK(r.value["stoppedByFaults"] == kReason);
    CHECK(r.value.contains("gaugesNote"));
    CHECK(r.value["gauges"]["engine.speed"]["value"] == 0.0);
    r = rig.call("engine", { { "action", "stop" } });
    INFO(r.value.dump());
    CHECK_FALSE(r.isError);
    CHECK(r.value["pressed"] == false);
    CHECK(r.value["stoppedByFaults"] == kReason);
    r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK(r.isError);
    CHECK(r.value["error"].get<std::string>().find("its faults stopped it again") != std::string::npos);
    CHECK(r.value["stoppedByFaults"] == kReason);
    rig.run(4.0);
    REQUIRE(stopped());

    // the cause put right: START held past the time that switches a running engine off still starts this one
    trim(0.0);
    rig.run(0.5);
    CHECK(stopped());
    CHECK(rig.saysStopped());
    const funkgui::Rect start = rig.startButton();   // (its words go with the stop, not a moment later: VER-E)
    rig.host->moveTo(start.centreX(), start.centreY());
    rig.host->press(start.centreX(), start.centreY());
    REQUIRE(rig.runUntil(2.0, [&] { return !stopped(); }));
    rig.run(3.0 / 60.0);
    CHECK_FALSE(rig.saysStopped());
    rig.run(2.0);
    rig.host->release();
    REQUIRE(rig.runUntil(6.0, [&] { return rig.controls->engineState() == "running"; }));
    rig.run(2.0);
    CHECK(rig.controls->engineState() == "running");
    CHECK(rig.controls->engineRpm() > 300.0);
    CHECK(rig.said().empty());
    CHECK(rig.engine.stopped().empty());
    r = rig.call("get_status", nlohmann::json::object());
    CHECK(r.value["engine"] == "running");
    CHECK_FALSE(r.value.contains("stoppedByFaults"));

    // stopped once more and put right: the assistant's start runs it, and says what had stopped it
    trim(750.0);
    REQUIRE(rig.runUntil(8.0, stopped));
    trim(0.0);
    rig.run(1.0);
    r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    REQUIRE_FALSE(r.isError);
    CHECK(r.value["engine"] == "running");
    CHECK(r.value["wasStoppedByFaults"] == kReason);
}

TEST_CASE("app: a start of the assistant's that its faults stopped again is not made again on the same build", "[shell][app]")
{
    Rig rig;
    const auto stopped = [&] { return rig.sim().faultStopped(); };
    const auto trim = [&](double v) { REQUIRE(rig.build().set("engine.idleTrim", v)); };
    const auto restarts = [&] { return rig.engine.sim->hostStats().restarts; };
    trim(750.0);

    // the owner's START: stopped by its faults
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, stopped));
    rig.run(0.2);

    // (ii) the first start of the assistant's after the stop is made, once, and it says what had stopped it
    std::uint32_t before = restarts();
    assistant::Result r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK(r.isError);
    CHECK(r.value["pressed"] == true);
    CHECK(r.value["error"].get<std::string>().find("its faults stopped it again") != std::string::npos);
    CHECK(r.value["stoppedByFaults"] == kReason);
    CHECK(restarts() > before);
    rig.run(4.0);
    REQUIRE(stopped());

    // the second is refused: nothing pressed, nothing restarted, and the words say why and what would lift it
    before = restarts();
    r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK(r.isError);
    CHECK(r.value["pressed"] == false);
    CHECK(r.value["refused"] == true);
    CHECK(r.value["stoppedByFaults"] == kReason);
    const std::string why = r.value["error"].get<std::string>();
    CHECK(why.find("has not changed") != std::string::npos);
    CHECK(why.find("the owner's own press of START") != std::string::npos);
    rig.run(4.0);
    CHECK(stopped());
    CHECK(restarts() == before);
    // a stop asked of it is still answered, and lifts nothing
    r = rig.call("engine", { { "action", "stop" } });
    CHECK_FALSE(r.isError);
    CHECK(r.value["pressed"] == false);

    // (i) a value set and set back is the same build: still refused
    trim(760.0);
    rig.run(0.2);
    trim(750.0);
    rig.run(0.2);
    r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK(r.value["refused"] == true);
    CHECK(restarts() == before);

    // a real change to the build: the start is pressed, and runs
    trim(0.0);
    rig.run(0.5);
    REQUIRE(stopped());
    r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    REQUIRE_FALSE(r.isError);
    CHECK(r.value["pressed"] == true);
    CHECK(r.value["engine"] == "running");
    CHECK(r.value["wasStoppedByFaults"] == kReason);
}

TEST_CASE("app: the owner's own START lifts the assistant's refusal; asking does not", "[shell][app]")
{
    Rig rig;
    const auto stopped = [&] { return rig.sim().faultStopped(); };
    REQUIRE(rig.build().set("engine.idleTrim", 750.0));
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, stopped));
    rig.run(0.2);

    // the assistant's start, stopped again by its faults: the next is refused
    assistant::Result r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK(r.isError);
    CHECK(r.value["pressed"] == true);
    rig.run(4.0);
    REQUIRE(stopped());
    r = rig.call("engine", { { "action", "start" } });
    CHECK(r.value["refused"] == true);

    // the owner presses START on the same build: it faults and stops again, and the assistant's next start is made
    const std::uint32_t owners = rig.engine.sim->hostStats().restarts;
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, [&] { return stopped() && rig.engine.sim->hostStats().restarts > owners; }));
    rig.run(0.2);
    const std::uint32_t before = rig.engine.sim->hostStats().restarts;
    r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK(r.isError);
    CHECK_FALSE(r.value.contains("refused"));
    CHECK(r.value["pressed"] == true);
    CHECK(rig.engine.sim->hostStats().restarts > before);
}

TEST_CASE("app: with no audio after the assistant's start, the old stop is not said to be a new one", "[shell][app]")
{
    Rig rig;
    const auto stopped = [&] { return rig.sim().faultStopped(); };
    REQUIRE(rig.build().set("engine.idleTrim", 750.0));
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, stopped));
    rig.run(0.2);

    // pressed, and no block runs: nothing started and nothing faulted; the call runs to its limit and says so
    assistant::Result r = rig.callSilent("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK(r.isError);
    CHECK(r.value["error"].get<std::string>().find("did not start within") != std::string::npos);
    CHECK(r.value["wasStoppedByFaults"] == kReason);
    rig.run(1.0);

    // and the next start is not refused: the bound stands only on a stop that was seen to be new
    r = rig.call("engine", { { "action", "start" } });
    INFO(r.value.dump());
    CHECK_FALSE(r.value.contains("refused"));
    CHECK(r.value["pressed"] == true);
}

TEST_CASE("app: the owner takes the key from the assistant's start over a faults' stop, and the assistant is told why it had stopped", "[shell][app]")
{
    Rig rig;
    const auto stopped = [&] { return rig.sim().faultStopped(); };
    REQUIRE(rig.build().set("engine.idleTrim", 750.0));
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, stopped));
    rig.run(0.2);

    // the assistant's start, and the owner's own press of START while Claude's is down: Claude's is let go
    assistant::Session* s = rig.shown.assistant;
    auto f = std::async(std::launch::async, [s] { return s->tools().call("engine", { { "action", "start" } }); });
    // (only once Claude's press is down, the first of this Controls': on a loaded machine the call's job may come late, FP)
    for (int i = 0; i < 600 && rig.controls->pressOutcome(1) != "pressing"
                    && f.wait_for(std::chrono::milliseconds(1)) != std::future_status::ready; ++i)
        rig.frame();
    REQUIRE(rig.controls->pressOutcome(1) == "pressing");
    const funkgui::Rect b = rig.startButton();
    rig.host->moveTo(b.centreX(), b.centreY());
    rig.host->press(b.centreX(), b.centreY());
    while (f.wait_for(std::chrono::milliseconds(1)) != std::future_status::ready)
        rig.frame();
    rig.host->release();
    rig.run(0.1);
    const assistant::Result r = f.get();
    INFO(r.value.dump());
    REQUIRE_FALSE(r.isError);
    CHECK(r.value["taken"] == true);
    CHECK(r.value["pressed"] == true);
    CHECK(r.value["wasStoppedByFaults"] == kReason);
}

// A copy of the host's counts read at the press that is not to be had (the audio thread writing just then) or a block
// behind the stop (the flag is set within the block, the copy at its end): nothing is pressed until one with the stop in
// it is read, so the old stop's faults are never taken for new ones (VER-S's and FP's, 24 Dec)
TEST_CASE("app: the assistant's start over a faults' stop waits for a true read of the host's counts", "[shell][app]")
{
    for (const bool behind : { false, true })
    {
        INFO((behind ? "a copy a block behind" : "a read that fails"));
        Rig rig;
        const auto stopped = [&] { return rig.sim().faultStopped(); };
        REQUIRE(rig.build().set("engine.idleTrim", 750.0));
        rig.holdStart(0.2);
        REQUIRE(rig.runUntil(8.0, stopped));
        rig.run(0.2);

        auto left = std::make_shared<std::atomic<int>>(5);
        rig.shown.assistant->tools().setHostRead([left, behind](SimHost& h, TelemetryFrame& t) {
            if (left->load() <= 0)
                return h.telemetry(t);
            --*left;
            if (!behind)
                return false;
            if (!h.telemetry(t))
                return false;
            t.host.faultStopped = 0;   // the stop's own block not yet in the copy
            --t.host.engineFaults;
            return true;
        });
        // the fault put right, then the call: no audio while the reads are untrue and for 30 frames after (where a
        // press made on an untrue read would take the old stop for a new one: "its faults stopped it again"), then
        // the audio again: the press made on a true read starts the engine, and nothing was armed
        REQUIRE(rig.build().set("engine.idleTrim", 0.0));
        assistant::Session* s = rig.shown.assistant;
        auto f = std::async(std::launch::async, [s] { return s->tools().call("engine", { { "action", "start" } }); });
        int after = 0;
        while (f.wait_for(std::chrono::milliseconds(1)) != std::future_status::ready)
        {
            if (left->load() > 0 || after < 30)
            {
                after += left->load() <= 0 ? 1 : 0;
                rig.engine.frame();
                rig.shown.frame();
                rig.controls->tick(1.0f / 60.0f);
                rig.host->tick(1);
            }
            else
                rig.frame();
        }
        const assistant::Result r = f.get();
        INFO(r.value.dump());
        CHECK(left->load() <= 0);
        REQUIRE_FALSE(r.isError);
        CHECK(r.value["engine"] == "running");
        CHECK(r.value["pressed"] == true);
        CHECK(r.value["wasStoppedByFaults"] == kReason);
    }
}

// The host's counts never to be had over a faults' stop (every read fails): the call ends at its limit with words that
// say so, nothing pressed, for a start and for a stop (VER-S, 24 Dec). It asserts nothing of the clock: the answer and
// that nothing was pressed, however long the machine takes over the 10 s. Nightly: it waits 20 s of real time, and the
// default tier's "waits for a true read" holds the wait itself
TEST_CASE("app: over a faults' stop, a host that cannot be read is said so and nothing is pressed", "[shell][app][nightly]")
{
    Rig rig;
    const auto stopped = [&] { return rig.sim().faultStopped(); };
    REQUIRE(rig.build().set("engine.idleTrim", 750.0));
    rig.holdStart(0.2);
    REQUIRE(rig.runUntil(8.0, stopped));
    rig.run(0.2);
    rig.shown.assistant->tools().setHostRead([](SimHost&, TelemetryFrame&) { return false; });
    const std::uint32_t before = rig.engine.sim->hostStats().restarts;
    for (const char* action : { "start", "stop" })
    {
        INFO(action);
        const assistant::Result r = rig.call("engine", { { "action", action } });
        INFO(r.value.dump());
        CHECK(r.isError);
        CHECK(r.value["error"] == "the engine's state could not be read; nothing was pressed");
        CHECK(r.value["pressed"] == false);
        CHECK(r.value["stoppedByFaults"] == kReason);
        rig.run(0.5);
        CHECK(stopped());
        CHECK(rig.engine.sim->hostStats().restarts == before);
    }
    rig.shown.assistant->tools().setHostRead(nullptr);
}
