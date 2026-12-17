// tests/shell/app/WindowPostTest.cpp: the assistant's wake (app/AssistantWake.h) over a real funkgui::desktop::App, as
// app/Main.cpp serves it (its SDL event taken in AppOptions::rawEvent, the drain run there), in a window on a desktop
// (scripts/xvfb-run.sh: Xvfb, Mesa's software Vulkan). Built only with the application (TEE_BUILD_APP), as a program
// of its own (tee-shell-window-tests: CI's application step builds it by name), and run as shell.window.post.
//
// - A post from a worker reaches a resting window at once: the drain runs in the turn the post wakes, not at the
//   window's idle cadence (12 frames a second: 83 ms between turns with nothing else to wake it).
// - The order of a turn: the drain comes before beforeTick and the Panel's tick of the same turn.
// - Posts draw nothing: a resting window's frames over a second of posts are those of a second with none, and a
//   minimised window ticks nothing while posts drain (app/Main.cpp's frame's work rides on the Panel's tick:
//   app/TickHook.h, findings D-3 and D-8; this test's own beforeTick keeps the same rule by a gate).
//   (App::post would not keep the first of these: FunkGui's wake nudges every window to full rate, one frame a post,
//   finding D-5 of docs/handoffs/funkgui-0.29-findings.md; so the wake stays our own event.)
#include "AssistantWake.h"

#include <funkgui/desktop/App.h>
#include <funkgui/panel/Panel.h>

#include <SDL3/SDL.h>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <functional>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;

    // A Panel at rest: nothing to draw, never full rate; its ticks counted and recorded in `order`.
    class Resting final : public funkgui::Panel
    {
    public:
        std::vector<char>* order = nullptr;
        int ticks = 0;

        void attach(funkgui::HostServices&) override {}
        int width() const override { return 320; }
        int height() const override { return 200; }
        void tick(float) override
        {
            ++ticks;
            if (order != nullptr)
                order->push_back('t');
        }
        void draw(funkgui::Canvas&, const funkgui::Theme&) override {}
        bool wantsFullRate() const override { return false; }
        bool needsDraw() const override { return false; }
        void accessibility(std::vector<funkgui::A11yItem>&) const override {}
        uint32_t a11yRevision() const override { return 0; }
        void a11yAction(uint32_t, funkgui::A11yAction, double) override {}
        void closeGestures() override {}
    };

    double ms(Clock::duration d) { return std::chrono::duration<double, std::milli>(d).count(); }

    // The wake as app/Main.cpp serves it: its event taken first in rawEvent, the drain run there; jobs left: again().
    struct Served
    {
        std::unique_ptr<app::AssistantWake> wake;
        std::function<bool()> drain;    // true: jobs left waiting

        void into(funkgui::desktop::AppOptions& options)
        {
            options.rawEvent = [this](const SDL_Event& e) {
                if (!wake || !wake->take(e))
                    return false;
                if (drain && drain())
                    wake->again();
                return true;
            };
        }
        // once SDL runs (the App's first open)
        void make()
        {
            wake = std::make_unique<app::AssistantWake>();
            REQUIRE(wake->usable());
        }
    };

    // Turns of the loop for `seconds` (or until `done`), real time.
    template <class Done>
    void pumpFor(funkgui::desktop::App& app, double seconds, Done done)
    {
        const auto until = Clock::now() + std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(seconds));
        while (Clock::now() < until && !done() && app.pump())
        {
        }
    }

    bool minimised(funkgui::desktop::Window& w)
    {
        return (SDL_GetWindowFlags(w.sdlWindow()) & SDL_WINDOW_MINIMIZED) != 0;
    }
}

TEST_CASE("the wake over App: a worker's post reaches a resting window at once", "[window][assistant]")
{
    Resting panel;
    Served served;
    funkgui::desktop::AppOptions options;
    options.prefsFile = false;
    served.into(options);
    funkgui::desktop::App app(options);
    funkgui::desktop::Window* window = app.open(panel, { .title = "post", .width = 320, .height = 200 });
    REQUIRE(window != nullptr);
    served.make();
    pumpFor(app, 5.0, [&] { return panel.ticks >= 3; });
    REQUIRE(panel.ticks >= 3);
    pumpFor(app, 0.5, [] { return false; });   // at rest: the idle cadence from here

    constexpr int kPosts = 20;
    std::atomic<int> drains{ 0 };
    std::atomic<Clock::rep> postedAt{ 0 };
    std::vector<double> latency;
    served.drain = [&] {
        latency.push_back(ms(Clock::now() - Clock::time_point(Clock::duration(postedAt.load()))));
        drains.fetch_add(1);
        return false;
    };
    const std::function<void()> post = served.wake->wake();
    std::thread worker([&] {
        std::mt19937 random(7);
        std::uniform_int_distribution<int> gap(20, 140);   // posts at every phase of the 83 ms idle cadence
        for (int i = 0; i < kPosts; ++i)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(gap(random)));
            postedAt.store(Clock::now().time_since_epoch().count());
            post();
            const auto until = Clock::now() + std::chrono::seconds(5);
            while (drains.load() <= i && Clock::now() < until)
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    });
    pumpFor(app, 30.0, [&] { return drains.load() >= kPosts; });
    worker.join();
    REQUIRE(drains.load() == kPosts);

    std::vector<double> sorted = latency;
    std::sort(sorted.begin(), sorted.end());
    const double median = sorted[sorted.size() / 2], worst = sorted.back();
    std::printf("wake over App: %d posts at rest, latency median %.2f ms, worst %.2f ms (the idle cadence: 83 ms)\n",
                kPosts, median, worst);
    // At the idle cadence alone a post would wait half a period on average (about 42 ms) and up to 83 ms.
    CHECK(median < 20.0);
    window->close();
}

TEST_CASE("the wake over App: a post's drain runs before the turn's tick", "[window][assistant]")
{
    std::vector<char> order;
    Resting panel;
    panel.order = &order;
    funkgui::desktop::AppOptions options;
    options.prefsFile = false;
    options.vsync = false;
    options.fixedDt = 1.0f / 60.0f;    // every turn ticks and draws
    options.beforeTick = [&order] { order.push_back('b'); };
    Served served;
    served.into(options);
    served.drain = [&order] {
        order.push_back('d');
        return false;
    };
    funkgui::desktop::App app(options);
    funkgui::desktop::Window* window = app.open(panel, { .title = "order", .width = 320, .height = 200 });
    REQUIRE(window != nullptr);
    served.make();
    for (int i = 0; i < 3; ++i)
        REQUIRE(app.pump());
    order.clear();
    served.wake->wake()();
    REQUIRE(app.pump());
    CHECK(std::string(order.begin(), order.end()) == "dbt");
    window->close();
}

TEST_CASE("the wake over App: posts draw nothing, and a minimised window ticks nothing while they drain",
          "[window][assistant]")
{
    Resting panel;
    funkgui::desktop::AppOptions options;
    options.prefsFile = false;
    funkgui::desktop::Window* window = nullptr;
    int beforeTicks = 0;
    // the rule app/Main.cpp keeps by riding on the Panel's tick (findings D-3, D-8), here by a gate on beforeTick
    options.beforeTick = [&] {
        if (window != nullptr && minimised(*window))
            return;
        ++beforeTicks;
    };
    int drains = 0;
    Served served;
    served.into(options);
    served.drain = [&drains] {
        ++drains;
        return false;
    };
    funkgui::desktop::App app(options);
    window = app.open(panel, { .title = "rest", .width = 320, .height = 200 });
    REQUIRE(window != nullptr);
    served.make();
    pumpFor(app, 5.0, [&] { return panel.ticks >= 3; });
    pumpFor(app, 0.5, [] { return false; });

    const std::function<void()> post = served.wake->wake();
    // A second at rest with nothing posted, then a second with a post every 25 ms (from a worker): the frames alike.
    const auto framesIn = [&](bool posting) {
        const uint32_t before = window->diagnostics().ticks;
        std::atomic<bool> stop{ false };
        std::thread worker([&] {
            while (posting && !stop.load())
            {
                post();
                std::this_thread::sleep_for(std::chrono::milliseconds(25));
            }
        });
        pumpFor(app, 1.0, [] { return false; });
        stop.store(true);
        worker.join();
        return window->diagnostics().ticks - before;
    };
    const uint32_t quiet = framesIn(false);
    const int drainsBefore = drains;
    const uint32_t posting = framesIn(true);
    std::printf("wake over App: frames in a second at rest %u, with a post every 25 ms %u (%d drains)\n", quiet, posting,
                drains - drainsBefore);
    CHECK(drains - drainsBefore >= 20);
    CHECK(posting <= quiet + 3);       // the cadence's, not one frame a post

    // Minimised: posts drain, and nothing ticks (neither the Panel nor beforeTick's work)
    window->minimise();
    pumpFor(app, 3.0, [&] { return minimised(*window); });
    if (!minimised(*window))
    {
        WARN("the window manager did not minimise the window: the minimised half was not run");
        return;
    }
    pumpFor(app, 0.3, [] { return false; });
    const int ticksAt = panel.ticks, beforeAt = beforeTicks, drainsAt = drains;
    std::atomic<bool> stop{ false };
    std::thread worker([&] {
        while (!stop.load())
        {
            post();
            std::this_thread::sleep_for(std::chrono::milliseconds(25));
        }
    });
    pumpFor(app, 1.0, [] { return false; });
    stop.store(true);
    worker.join();
    std::printf("wake over App, minimised: %d drains, %d ticks, %d beforeTick runs\n", drains - drainsAt,
                panel.ticks - ticksAt, beforeTicks - beforeAt);
    CHECK(drains - drainsAt >= 20);
    CHECK(panel.ticks == ticksAt);
    CHECK(beforeTicks == beforeAt);
    window->close();
}
