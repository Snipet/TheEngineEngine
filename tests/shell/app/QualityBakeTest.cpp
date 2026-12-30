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

TEST_CASE("app: a bake begun by a change of QUALITY says so while it works; a later edit's bake names its own field",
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

    // (2) a change of QUALITY: a new program; while its bake works its words name QUALITY as the reason, and the window
    // and the assistant say it. (The new service is made on the first frame after the switch: the words wait for it,
    // then for the bake to end.) ECONOMY at 1100 wide, the smallest: on a line of its own; FULL again at 1400: on the
    // bake's own line.
    const auto switchTo = [&](int quality, int width, int wantWhere) {
        INFO("quality " << quality << " at " << width << " wide");
        rig.host->resize(width, 760);
        rig.host->tick(2);
        rig.engine.sim->requestQuality(quality);
        REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
        REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
        std::string first;
        bool working = false, said = false, baked = false, rested = false, assistantTold = true, shownThere = false,
             shownElsewhere = false, speaksOfEdits = false;
        std::string notTold, editWords;
        const auto watch = [&](const std::string& w) {
            if (w.empty())
                return;
            working = true;
            if (first.empty())
                first = w;
            said = said || has(w, kQuality);
            if (has(w, kQuality))
            {
                // the assistant is told it in every phase (FP's waitingOn, fp-rest-words: "the rest before the bake
                // begins (restarted: QUALITY changed)", "the bake (baking ..., restarted: QUALITY changed)", "the bake's
                // tables being taken in (restarted: QUALITY changed)"); and no phase speaks of edits nobody made
                const std::string told = rig.frame()->waitingOn();
                const bool doing = w.rfind("Baking", 0) == 0 || w.rfind("Checking", 0) == 0;
                (doing ? baked : rested) = true;
                if (!has(told, kQuality))
                {
                    assistantTold = false;
                    notTold = told;
                }
                if (has(w, "edit") || has(told, "edit"))
                {
                    speaksOfEdits = true;
                    editWords = w + " | " + told;
                }
                const int where = reasonShown(*rig.host);
                shownThere = shownThere || where == wantWhere;
                shownElsewhere = shownElsewhere || (where != 0 && where != wantWhere);
            }
        };
        REQUIRE(rig.until([&] { return !rig.shown.bakeWords().empty(); }, 60.0, watch) >= 0.0);
        REQUIRE(rig.settled(600.0, watch));
        INFO("the first words of the bake: " << first);
        INFO("waitingOn without it: " << notTold);
        INFO("words of edits: " << editWords);
        CHECK(working);
        CHECK(said);
        CHECK(baked);
        CHECK(rested);
        CHECK(assistantTold);
        CHECK_FALSE(speaksOfEdits);
        CHECK(shownThere);
        CHECK_FALSE(shownElsewhere);
    };
    switchTo(1, 1100, 2);
    switchTo(0, 1400, 1);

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
