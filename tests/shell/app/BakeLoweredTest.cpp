// tests/shell/app/BakeLoweredTest.cpp: the application's bakes run below its audio and frame (C's
// CalibrationBakeOptions::lowered, the lead's ruling of 30 Dec: the application's policy, not the bake's nature), and a
// bake made where no audio device plays (tee-headless, --no-audio) has nothing of ours to yield to and is not lowered.
// Held to the thread (VER-S, 30 Dec: the flag read at the panel alone stayed green with the flag never passed on): a
// real bake each way, and the bake threads that lowered themselves counted (ThreadPriority.h's backgroundCount).
// Read as soon as the bake's own thread runs (the lead, 1 Jan: 21 s to 11 here): a CalibrationBakeService's one thread,
// its coordinator, lowers itself as it starts (host/src/Bake.cpp, coordinator()'s first lines) and runs every bake of
// that service in its loop, an edit's as the opening's; so waiting for a bake's end, or an edit's bake after it, adds
// nothing to either half. The panel is then dropped while its bake runs: a drop mid-bake, twice a run.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"
#include "tee/Build.h"
#include "tee/ThreadPriority.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;
    constexpr double kBakeStallSeconds = 300.0;   // C's number (c-economy-keys.md): a wait by the bake's progress

    // The panel made with `options`, the mild six opened (a fresh settings and user folder: its opening bake is a real
    // bake, no table cached), and frames until its bake's own thread runs (its words "Baking" or "Checking"), by its
    // progress. The bake threads that asked to be lowered by then; the panel then dropped, its bake mid-way.
    int bakeLoweredThreads(app::Engine& engine, input::Controls& controls, const app::Options& options)
    {
        // No bake cache (VER-S, 1 Jan): a table found in one by its exact key is taken with no word at all ("Checking"
        // is for one from another program), and the premise below would wait 300 s and go red over a folder in which
        // any run had finished the six's opening bake. TEE_CACHE_DIR is what gives the application's panel one
        // (app/Offline.cpp); cleared here before the panel is made
       #ifdef _WIN32
        _putenv("TEE_CACHE_DIR=");
       #else
        unsetenv("TEE_CACHE_DIR");
       #endif
        const int before = backgroundCount(Background::Bake).asked;
        app::Shown shown = app::makePanel(options, engine, controls, false);
        REQUIRE(shown.problem.empty());
        REQUIRE(shown.document != nullptr);
        REQUIRE(shown.bakeWords);
        funkgui::HeadlessHost host(*shown.panel, 0, 1.0f);
        host.resize(1100, 760);
        const auto tick = [&] {
            engine.frame();
            if (shown.frame)
                shown.frame();
            host.tick(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        };
        // frames until `done`, red only when the bake's words have not moved for kBakeStallSeconds
        const auto byProgress = [&](const auto& done) {
            std::string last = shown.bakeWords();
            auto moved = Clock::now();
            while (!done())
            {
                tick();
                const std::string w = shown.bakeWords();
                if (w != last)
                {
                    last = w;
                    moved = Clock::now();
                }
                else if (std::chrono::duration<double>(Clock::now() - moved).count() > kBakeStallSeconds)
                {
                    UNSCOPED_INFO("the bake's words unmoved for " << kBakeStallSeconds << " s: \"" << w << "\"");
                    return false;
                }
            }
            return true;
        };
        std::vector<std::string> warnings;
        std::string error;
        const std::filesystem::path six =
            std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six-mild.json";
        REQUIRE(shown.document->open(six, BuildPart::Whole, warnings, error));
        INFO(error);
        // THE PREMISE: the bake's own thread running, so that a 0 below is a thread that did not lower itself, never
        // one not yet begun
        std::string ran;
        REQUIRE(byProgress([&] {
            const std::string w = shown.bakeWords();
            if (w.rfind("Baking", 0) == 0 || w.rfind("Checking", 0) == 0)
                ran = w;
            return !ran.empty();
        }));
        INFO("the bake's words as its thread ran: " << ran);
        const int lowered = backgroundCount(Background::Bake).asked - before;
        if (shown.panelGoing)
            shown.panelGoing();
        return lowered;   // the panel goes with its bake mid-way (a drop while baking), the host with it
    }
}

TEST_CASE("app: the bake is below the audio where a device plays, and not lowered with none", "[app][bake]")
{
    app::Options options;
    options.engine = "sim";
    options.sim = TEE_SOURCE_SIM_DIR;
    app::Engine engine = app::loadEngine(options, 48000.0);
    REQUIRE(engine.error.empty());
    REQUIRE(engine.sim != nullptr);
    REQUIRE(engine.sim->waitReady(120.0));
    input::Controls controls(*engine.player, *engine.player);

    // tee-headless's panel: no audio device (its options made by the function runOffline makes them with)
    const app::Options offline = app::offlinePanelOptions(options);
    CHECK(offline.noAudio);
    // the application with its device (as Main makes it): its bake's thread lowered itself
    {
        INFO("with a device");
        CHECK(bakeLoweredThreads(engine, controls, options) == 1);
    }
    // no audio device (--no-audio, tee-headless): a real bake, and no bake thread lowered
    {
        INFO("no audio device");
        CHECK(bakeLoweredThreads(engine, controls, offline) == 0);
    }
}
