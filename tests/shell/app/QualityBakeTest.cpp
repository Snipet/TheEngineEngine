// tests/shell/app/QualityBakeTest.cpp: a bake begun by a change of QUALITY says so (the lead's 06:30 ruling on ECONOMY,
// (2)(b); docs/handoffs/b-economy-rebake.md). The application's own panel (app::makePanel), its LateBake, the real
// service: a build whose bake is the spark map alone (the mild six, seconds), opened; its bake at launch names no
// QUALITY; ECONOMY asked: while that bake works the words say "restarted: QUALITY changed", and the window says it
// where a person reads it: at 1100 wide on the line under the bake (FP's fp-reason-line: no room beside the count), at
// 1400 on the bake's own line, and in what the assistant is given (AppFrame::waitingOn); once it ends, an edit's bake
// names its own field, not QUALITY.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"
#include "app/AppFrame.h"
#include "tee/Build.h"
#include "tee/SimHost.h"

#include <funkgui/a11y/A11yItem.h>
#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;

    constexpr const char* kQuality = "restarted: QUALITY changed";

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
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        // Frames until `done`, `most` seconds at most; `each` sees every frame's words (the bake's, as the status
        // line says them). The seconds it took, or a negative number when it did not come.
        double until(const std::function<bool()>& done, double most, const std::function<void(const std::string&)>& each = {})
        {
            const auto t0 = Clock::now();
            for (;;)
            {
                if (each)
                    each(shown.bakeWords());
                if (done())
                    return std::chrono::duration<double>(Clock::now() - t0).count();
                if (std::chrono::duration<double>(Clock::now() - t0).count() > most)
                    return -1.0;
                tick();
            }
        }

        bool settled(double most, const std::function<void(const std::string&)>& each = {})
        {
            // the bake neither resting, baking, checking nor taking in (settled() also waits on the dyno: not asked)
            return until([&] { return shown.bakeWords().empty() && !engine.sim->qualitySwitching(); }, most, each) >= 0.0;
        }
    };

    bool has(const std::string& words, const char* what) { return words.find(what) != std::string::npos; }

    // Where the window shows the reason now: 0 nowhere; 1 on the bake's own line (after its count); 2 on a line of its
    // own (the line under the bake). Read as a person's reader reads it: the frame's visible text (its accessibility).
    int reasonShown(const funkgui::HeadlessHost& host)
    {
        int where = 0;
        for (const funkgui::A11yItem& it : host.accessibility())
        {
            if (!it.visible || !has(it.value, "estarted: QUALITY changed"))
                continue;
            if (it.value.rfind("Restarted: QUALITY changed", 0) == 0)
                where = std::max(where, 2);
            else if (it.value.rfind("Bak", 0) == 0)
                where = std::max(where, 1);
        }
        return where;
    }
}

TEST_CASE("app: a change of QUALITY starts no bake; a later edit's bake names its own field",
          "[app][bake][quality]")
{
    Rig rig;
    REQUIRE(rig.frame() != nullptr);
    REQUIRE(rig.shown.bakeWords);
    std::vector<std::string> warnings;
    std::string error;
    const std::filesystem::path six = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six-mild.json";
    REQUIRE(rig.shown.document->open(six, BuildPart::Whole, warnings, error));
    INFO(error);

    // (1) its bake at launch (the spark map alone: seconds): no QUALITY in its words
    bool sawQuality = false;
    REQUIRE(rig.settled(120.0, [&](const std::string& w) {
        sawQuality = sawQuality || has(w, "QUALITY");
    }));
    CHECK_FALSE(sawQuality);

    // (2) a change of QUALITY starts no bake and sets nothing aside: the tables' keys do not hold the engine's rate
    // (C's c-economy-keys, the lead's ruling of 24 Dec; B's patch over it makes this case its own three). For ten
    // seconds of frames after each switch, no bake words and no reason shown; and nothing set aside, words or none
    // (B's: the build's knock Auto and its hash as they were before the request; on the keys holding the rate both moved)
    const auto switchTo = [&](int quality, int width) {
        INFO("quality " << quality << " at " << width << " wide");
        const Build& shownBuild = rig.shown.document->build();
        const double autoBefore = shownBuild.get("ecu.maps.knockLimitAuto");
        const auto hashBefore = shownBuild.hash();
        rig.host->resize(width, 760);
        rig.host->tick(2);
        rig.engine.sim->requestQuality(quality);
        REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
        REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
        std::string seen;
        int shown = 0;
        rig.until([] { return false; }, 10.0, [&](const std::string& w) {
            if (!w.empty() && seen.empty())
                seen = w;
            shown = std::max(shown, reasonShown(*rig.host));
        });
        INFO("words after the switch: " << seen);
        CHECK(seen.empty());
        CHECK_FALSE(has(seen, kQuality));
        CHECK(shown == 0);
        CHECK(rig.shown.document->build().get("ecu.maps.knockLimitAuto") == autoBefore);
        CHECK(rig.shown.document->build().hash() == hashBefore);
    };
    switchTo(1, 1100);
    switchTo(0, 1400);

    // (3) after it, an edit's bake never names QUALITY
    Build& b = rig.shown.document->build();
    const double was = b.get("spec.engine.compression");
    REQUIRE(b.set("spec.engine.compression", was + 0.5));
    bool sawEdit = false, sawQualityAfter = false;
    const auto after = [&](const std::string& w) {
        sawEdit = sawEdit || !w.empty();
        sawQualityAfter = sawQualityAfter || has(w, "QUALITY");
    };
    REQUIRE(rig.until([&] { return !rig.shown.bakeWords().empty(); }, 60.0, after) >= 0.0);
    REQUIRE(rig.settled(600.0, after));
    CHECK(sawEdit);
    CHECK_FALSE(sawQualityAfter);
}
