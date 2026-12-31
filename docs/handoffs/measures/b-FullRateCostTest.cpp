// tests/shell/app/FullRateCostTest.cpp: the owner's price of the full-rate cards, measured as the lead ruled (30 Dec):
// the ribbon's time to a curve at ECONOMY, and the audio's late blocks over that time against a control. Hidden (run
// by name, a measurement for the page, not a check). One run per process, set by the environment:
//   TEE_COST_BUILD   first | v12 (content/builds/first.json, archetypes/v12-65.json), opened before the first frame
//   TEE_COST_MODE    card (the panel's ribbon open: its curve waited for) | control (the engine and the audio alone,
//                    for TEE_COST_SECONDS)
// Cores by `taskset`. The audio: the player's process() from a thread of its own, paced to real time (256 frames at
// 48 kHz); a block is late when its work outlasts its buffer (SimHost's lateCallbacks), and a wake is late when the
// thread woke a whole block past its time. The frames: 60 a second, as the application's loop. Processor time:
// the process's (getrusage; GetProcessTimes on Windows). Measured on Linux, 30 Dec (b-economy-rebake.md).
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"
#include "app/AppFrame.h"
#include "tee/Build.h"
#if __has_include("tee/FullRateProgram.h")
 #include "tee/FullRateProgram.h"
 #define TEE_COST_HAS_FULL_RATE 1
#endif
#include "tee/Sim.h"
#include "tee/SimHost.h"
#include "tee/Telemetry.h"

#include <funkgui/a11y/A11yItem.h>
#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <set>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
 #define WIN32_LEAN_AND_MEAN
 #include <windows.h>
#else
 #include <sys/resource.h>
#endif

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;

    std::string env(const char* name, const char* otherwise)
    {
        const char* v = std::getenv(name);
        return v != nullptr && *v != '\0' ? std::string(v) : std::string(otherwise);
    }

    // The whole process's processor time, user and system: every thread's (the compile and the predictor run on
    // threads of their own, so tee::threadCpuSeconds, the calling thread's, is not this measure)
    double cpuSeconds()
    {
#if defined(_WIN32)
        FILETIME created, exited, kernel, user;
        if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user))
            return 0.0;
        const auto ticks = [](const FILETIME& f) {
            return static_cast<double>((static_cast<unsigned long long>(f.dwHighDateTime) << 32) | f.dwLowDateTime);
        };
        return (ticks(kernel) + ticks(user)) * 1e-7;   // 100 ns units
#else
        rusage u{};
        getrusage(RUSAGE_SELF, &u);
        return static_cast<double>(u.ru_utime.tv_sec + u.ru_stime.tv_sec)
               + 1e-6 * static_cast<double>(u.ru_utime.tv_usec + u.ru_stime.tv_usec);
#endif
    }

    // The process's resident memory, MB (Linux: /proc/self/status VmRSS; 0 elsewhere: this measurement ran on Linux)
    double residentMB()
    {
        std::ifstream f("/proc/self/status");
        std::string line;
        while (std::getline(f, line))
            if (line.rfind("VmRSS:", 0) == 0)
                return std::atof(line.c_str() + 6) / 1024.0;
        return 0.0;
    }

    // What a person reads about the curve now: the frame's visible text (its accessibility) that names the curve, the
    // prediction, the dyno or a preparing
    std::set<std::string> curveWords(const funkgui::HeadlessHost& host)
    {
        std::set<std::string> out;
        for (const funkgui::A11yItem& it : host.accessibility())
        {
            if (!it.visible)
                continue;
            for (const std::string* t : { &it.title, &it.value, &it.description })
            {
                std::string low = *t;
                std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) { return std::tolower(c); });
                if (low.find("prepar") != std::string::npos || low.find("predict") != std::string::npos
                    || low.find("curve") != std::string::npos || low.find("full rate") != std::string::npos)
                    out.insert(*t);
            }
        }
        return out;
    }

    std::uint32_t lateBlocks(player::SimAdapter& sim)
    {
        TelemetryFrame t;
        return sim.ready() && sim.host().telemetry(t) ? t.host.lateCallbacks : 0u;
    }

    // The player's audio, paced: 256 frames each 256/48000 s
    struct Audio
    {
        app::Engine& engine;
        std::atomic<bool> stop{ false };
        std::atomic<long> blocks{ 0 }, lateWakes{ 0 };
        std::thread thread;

        explicit Audio(app::Engine& e) : engine(e)
        {
            engine.player->prepare(48000.0, 256);
            thread = std::thread([this] {
                std::vector<float> l(256), r(256);
                const auto block = std::chrono::nanoseconds(256LL * 1000000000LL / 48000LL);
                auto next = Clock::now() + block;
                while (!stop.load())
                {
                    engine.player->process(l.data(), r.data(), 256);
                    ++blocks;
                    std::this_thread::sleep_until(next);
                    if (Clock::now() - next > block)
                    {
                        ++lateWakes;
                        next = Clock::now();   // no catching up: a device would have run dry
                    }
                    next += block;
                }
            });
        }
        ~Audio()
        {
            stop = true;
            thread.join();
        }
    };
}

TEST_CASE("app: the price of the full-rate cards: the ribbon's time to a curve at ECONOMY, and the audio's late blocks",
          "[.cost][fullrate-cost]")
{
    const std::string which = env("TEE_COST_BUILD", "first");
    const std::string mode = env("TEE_COST_MODE", "card");
    const double controlSeconds = std::atof(env("TEE_COST_SECONDS", "10").c_str());
    const std::filesystem::path builds = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds";
    const std::filesystem::path file = which == "v12"      ? builds / "archetypes" / "v12-65.json"
                                       : which == "marine" ? builds / "diesel-marine-v12.json"
                                                           : builds / "first.json";

    app::Options options;
    options.engine = "sim";
    options.sim = TEE_SOURCE_SIM_DIR;
    app::Engine engine = app::loadEngine(options, 48000.0);
    REQUIRE(engine.error.empty());
    REQUIRE(engine.sim != nullptr);
    const auto frameEvery = std::chrono::microseconds(16667);
    if (mode == "launch")
    {
        // the application's own order (Main.cpp): the engine loaded (its compile in the background), ECONOMY asked at
        // once (made once the engine is ready), the panel made, frames from then on. Measured from the first frame to
        // the ribbon's curve of the launch build at ECONOMY, with the full-rate compiles counted
#if defined(TEE_COST_HAS_FULL_RATE)
        const int compiles0 = FullRateProgram::compilesStarted();
#else
        const int compiles0 = 0;   // (before the round: no full-rate program, no compile of one)
#endif
        engine.sim->requestQuality(1);
        Audio audio(engine);
        auto controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
        app::Shown shown = app::makePanel(options, engine, *controls, false);
        REQUIRE(shown.problem.empty());
        REQUIRE(shown.dynoCurrent);
        auto host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
        const double cpu0 = cpuSeconds();
        const auto t0 = Clock::now();
        auto next = t0;
        double economyAt = -1.0;
        bool got = false;
        while (std::chrono::duration<double>(Clock::now() - t0).count() < 600.0)
        {
            engine.frame();
            if (shown.frame)
                shown.frame();
            host->tick(1);
            // ECONOMY playing: the host's program is the one with a rate define (C's twin); before the round (no
            // rateDefined), the switch seen and over
#if defined(TEE_COST_HAS_FULL_RATE)
            const std::shared_ptr<Sim> playing = engine.sim->ready() ? engine.sim->host().sim() : nullptr;
            const bool economy = playing != nullptr && playing->rateDefined() && !engine.sim->qualitySwitching();
#else
            static bool sawSwitch = false;
            sawSwitch = sawSwitch || engine.sim->qualitySwitching();
            const bool economy = engine.sim->ready() && sawSwitch && !engine.sim->qualitySwitching();
#endif
            if (economy && economyAt < 0.0)
                economyAt = std::chrono::duration<double>(Clock::now() - t0).count();
            if (economy && shown.dynoCurrent() && !shown.dynoBusy() && shown.dynoPredicted().speed.size() > 2)
            {
                got = true;
                break;
            }
            next += frameEvery;
            std::this_thread::sleep_until(next);
        }
        std::printf("cost: mode=launch cores=%u seconds=%.2f economyAt=%.2f cpu=%.2f blocks=%ld late=%u lateWakes=%ld "
                    "fullRateCompiles=%d bake=\"%s\"\n",
                    std::thread::hardware_concurrency(), std::chrono::duration<double>(Clock::now() - t0).count(),
                    economyAt, cpuSeconds() - cpu0, audio.blocks.load(), lateBlocks(*engine.sim),
                    audio.lateWakes.load(),
#if defined(TEE_COST_HAS_FULL_RATE)
                    FullRateProgram::compilesStarted() - compiles0,
#else
                    0 - compiles0,
#endif
                    shown.bakeWords ? shown.bakeWords().c_str() : "");
        CHECK(got);
        return;
    }
    REQUIRE(engine.sim->waitReady(120.0));
    engine.sim->requestQuality(1);
    REQUIRE(engine.sim->waitQuality(300.0));
    REQUIRE(engine.sim->qualityError().empty());
    Audio audio(engine);

    if (mode == "edit")
    {
        // at ECONOMY, the panel made and the build opened, all settled (the card's curve in, no bake working); then an
        // edit that asks a bake (compression, a field every bake's key reads): the seconds until the page shows the
        // new curve (its coarse first, then the whole) and until the bake's tables are in (its words gone)
        auto controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
        app::Shown shown = app::makePanel(options, engine, *controls, false);
        REQUIRE(shown.problem.empty());
        REQUIRE(shown.document != nullptr);
        REQUIRE(shown.dynoCurrent);
        std::vector<std::string> warnings;
        std::string error;
        REQUIRE(shown.document->open(file, BuildPart::Whole, warnings, error));
        auto host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
        const auto frame = [&] {
            engine.frame();
            if (shown.frame)
                shown.frame();
            host->tick(1);
        };
        auto next = Clock::now();
        const auto pace = [&] {
            next += frameEvery;
            std::this_thread::sleep_until(next);
        };
        const auto settledNow = [&] {
            return shown.dynoCurrent() && !shown.dynoBusy() && shown.dynoPredicted().speed.size() > 2
                   && (!shown.bakeWords || shown.bakeWords().empty());
        };
        int still = 0;   // a second of settled frames
        for (const auto t0 = Clock::now(); still < 60 && std::chrono::duration<double>(Clock::now() - t0).count() < 900.0;)
        {
            frame();
            still = settledNow() ? still + 1 : 0;
            pace();
        }
        REQUIRE(still >= 60);
        const ui::DynoTrace old = shown.dynoPredicted();
        Build& b = shown.document->build();
        const std::uint32_t late0 = lateBlocks(*engine.sim);
        const double cpu0 = cpuSeconds();
        REQUIRE(b.set("spec.engine.compression", b.get("spec.engine.compression") + 0.5));
        const auto t0 = Clock::now();
        next = t0;
        double coarse = -1.0, whole = -1.0, tables = -1.0;
        bool baking = false;
        while (std::chrono::duration<double>(Clock::now() - t0).count() < 900.0)
        {
            frame();
            const double now = std::chrono::duration<double>(Clock::now() - t0).count();
            const ui::DynoTrace& d = shown.dynoPredicted();
            const bool moved = !d.empty() && (d.speed != old.speed || d.power != old.power || d.torque != old.torque);
            if (moved && coarse < 0.0)
                coarse = now;
            if (moved && whole < 0.0 && shown.dynoCurrent() && !shown.dynoBusy())
                whole = now;
            const std::string w = shown.bakeWords ? shown.bakeWords() : std::string();
            baking = baking || !w.empty();
            if (baking && w.empty() && tables < 0.0)
                tables = now;
            if (whole >= 0.0 && tables >= 0.0)
                break;
            pace();
        }
        std::printf("cost: build=%s mode=edit cores=%u coarse=%.2f whole=%.2f tables=%.2f cpu=%.2f late=%u\n",
                    which.c_str(), std::thread::hardware_concurrency(), coarse, whole, tables, cpuSeconds() - cpu0,
                    lateBlocks(*engine.sim) - late0);
        CHECK(whole >= 0.0);
        CHECK(tables >= 0.0);
        return;
    }
    if (mode == "control")
    {
        // the engine as launched, played, with no panel: nothing asked of the machine but the audio and the frames
        const std::uint32_t late0 = lateBlocks(*engine.sim);
        const long blocks0 = audio.blocks.load(), wakes0 = audio.lateWakes.load();
        const double cpu0 = cpuSeconds();
        const auto t0 = Clock::now();
        auto next = t0;
        while (std::chrono::duration<double>(Clock::now() - t0).count() < controlSeconds)
        {
            engine.frame();
            next += frameEvery;
            std::this_thread::sleep_until(next);
        }
        std::printf("cost: build=%s mode=control cores=%u seconds=%.2f cpu=%.2f blocks=%ld late=%u lateWakes=%ld\n",
                    which.c_str(), std::thread::hardware_concurrency(),
                    std::chrono::duration<double>(Clock::now() - t0).count(), cpuSeconds() - cpu0,
                    audio.blocks.load() - blocks0, lateBlocks(*engine.sim) - late0, audio.lateWakes.load() - wakes0);
        return;
    }

    auto controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
    app::Shown shown = app::makePanel(options, engine, *controls, false);
    REQUIRE(shown.problem.empty());
    REQUIRE(shown.document != nullptr);
    REQUIRE(shown.dynoBusy);
    REQUIRE(shown.dynoCurrent);
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(shown.document->open(file, BuildPart::Whole, warnings, error));
    INFO(error);
    auto host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
    const std::uint32_t late0 = lateBlocks(*engine.sim);
    const long blocks0 = audio.blocks.load(), wakes0 = audio.lateWakes.load();
    const double cpu0 = cpuSeconds();
    const auto t0 = Clock::now();
    auto next = t0;
    std::string bakeSeen;
    bool got = false;
    std::set<std::string> seenWords;   // every curve word seen during the wait
    double nextLook = 0.0;
    bool emptyCard = true, emptyThroughout = true;
    double firstCurveAt = -1.0, preparingUntil = -1.0;
    while (std::chrono::duration<double>(Clock::now() - t0).count() < 600.0)
    {
        engine.frame();
        if (shown.frame)
            shown.frame();
        host->tick(1);
        if (const std::string w = shown.bakeWords ? shown.bakeWords() : std::string(); !w.empty() && bakeSeen.empty())
            bakeSeen = w;
        if (shown.dynoCurrent() && !shown.dynoBusy() && shown.dynoPredicted().speed.size() > 2)
        {
            got = true;
            break;
        }
        emptyCard = shown.dynoPredicted().empty();
        emptyThroughout = emptyThroughout && emptyCard;
        if (!emptyCard && firstCurveAt < 0.0)
            firstCurveAt = std::chrono::duration<double>(Clock::now() - t0).count();
        if (const double now = std::chrono::duration<double>(Clock::now() - t0).count(); now >= nextLook)
        {
            nextLook = now + 1.0;
            for (const std::string& w : curveWords(*host))
            {
                seenWords.insert(w);
                if (w.rfind("Preparing", 0) == 0)
                    preparingUntil = now;
            }
        }
        next += frameEvery;
        std::this_thread::sleep_until(next);
    }
    const double took = std::chrono::duration<double>(Clock::now() - t0).count();
    std::printf("cost: build=%s mode=card cores=%u seconds=%.2f cpu=%.2f blocks=%ld late=%u lateWakes=%ld bake=\"%s\"\n",
                which.c_str(), std::thread::hardware_concurrency(), took, cpuSeconds() - cpu0, audio.blocks.load() - blocks0,
                lateBlocks(*engine.sim) - late0, audio.lateWakes.load() - wakes0, bakeSeen.c_str());
    for (const std::string& w : seenWords)
        std::printf("cost: seen while waiting: \"%s\"\n", w.c_str());
    std::printf("cost: the card's curve during the wait: %s; the first curve (coarse or whole) at %.2f s; \"Preparing\" "
                "last seen at %.2f s; resident %.1f MB with the curve\n",
                emptyThroughout ? "empty throughout" : "a curve shown for some of it", firstCurveAt, preparingUntil,
                residentMB());
    CHECK(got);
}
