// tests/shell/app/BakeLoweredTest.cpp: the application's bakes run below its audio and frame (C's
// CalibrationBakeOptions::lowered, the lead's ruling of 30 Dec: the application's policy, not the bake's nature), and a
// bake made where no audio device plays (tee-headless, --no-audio) has nothing of ours to yield to and is not lowered.
// Held to the thread (VER-S, 30 Dec: the flag read at the panel alone stayed green with the flag never passed on): a
// real bake each way, and the bake threads that lowered themselves counted (ThreadPriority.h's backgroundCount).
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

    // The panel made with `options`, the mild six opened and edited (`by` on its compression: a key of its own, so no
    // cached table stands in for the bake), and its bake waited for to its end by its progress. The bake threads that
    // asked to be lowered meanwhile.
    int bakeLoweredThreads(app::Engine& engine, input::Controls& controls, const app::Options& options, double by)
    {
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
        REQUIRE(byProgress([&] { return shown.bakeWords().empty(); }));
        Build& b = shown.document->build();
        REQUIRE(b.set("spec.engine.compression", b.get("spec.engine.compression") + by));
        bool baked = false;
        REQUIRE(byProgress([&] {
            const std::string w = shown.bakeWords();
            baked = baked || w.rfind("Baking", 0) == 0;
            return baked && w.empty();
        }));
        if (shown.panelGoing)
            shown.panelGoing();
        return backgroundCount(Background::Bake).asked - before;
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
        CHECK(bakeLoweredThreads(engine, controls, options, 0.3) == 1);
    }
    // no audio device (--no-audio, tee-headless): a real bake, and no bake thread lowered
    {
        INFO("no audio device");
        CHECK(bakeLoweredThreads(engine, controls, offline, 0.6) == 0);
    }
}
