// tests/shell/app/QualityBakeTest.cpp: what a bake begun by a new program says (the lead's ruling of 24 Dec on ECONOMY,
// (2)(b), its words settled with C; docs/handoffs/b-economy-rebake.md), over c-economy-keys (a table's keys do not
// hold the engine's rate). The application's own panel (app::makePanel), its LateBake, the real service, the mild six
// (its bake the spark map alone: seconds):
//   (i)   a change of QUALITY bakes nothing: no words, the tables neither set aside nor written;
//   (ii)  an edit at ECONOMY (its bake prepares the full-rate program first: C's `preparing`, FP's words) never names
//         the simulator;
//   (iii) a program compiled anew from a changed sim/ (as a developer's reload plays it): its bake says "restarted: the
//         simulator changed", at 1100 wide on the line under the bake, and in what the assistant is given (waitingOn)
//         in every phase; and once it ends an edit's bake names no simulator.
#include "CaseName.h"
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"
#include "app/AppFrame.h"
#include "tee/Build.h"
#include "tee/Sim.h"
#include "tee/SimHost.h"

#include <funkgui/a11y/A11yItem.h>
#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <utility>
#include <vector>

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;
    // C's number (c-economy-keys.md, EngineTest.cpp's kBakeStallSeconds), stated before any run against it: 300 s, the
    // longest still span measured (an Economy compile and the first point together, 188.6 s, lowered beside 2 x nproc
    // busy threads) and three fifths again
    constexpr double kBakeStallSeconds = 300.0;

    constexpr const char* kSimulator = "restarted: the simulator changed";

    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        app::Shown shown;
        std::unique_ptr<funkgui::HeadlessHost> host;

        // `folded`: the frame's ribbon folded before its first frame, DYNO and GARAGE not shown: the DYNO card asks for
        // no full-rate program, so a bake at ECONOMY prepares its own ("Preparing to bake")
        explicit Rig(bool folded = false)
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
            if (folded)
            {
                REQUIRE(frame() != nullptr);
                frame()->foldRibbon(true);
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

        // Frames until `done`, BY THE BAKE's OWN PROGRESS (C's rule, the lead's ruling of 30 Dec, c-economy-keys.md): the
        // application's bakes run lowered, so a busy machine (the tier itself) may take its time; red only when nothing
        // the bake shows has moved for kBakeStallSeconds. What it shows is its words, which carry its state, its points
        // done and asked ("0 of 72") and its "Preparing": a change of any is a change of the words. ctest's TIMEOUT is
        // the outer wall. `each` sees every frame's words.
        bool byProgress(const std::function<bool()>& done, const std::function<void(const std::string&)>& each = {})
        {
            std::string last = shown.bakeWords();
            auto moved = Clock::now();
            for (;;)
            {
                const std::string w = shown.bakeWords();
                if (each)
                    each(w);
                if (done())
                    return true;
                const auto now = Clock::now();
                if (w != last)
                {
                    last = w;
                    moved = now;
                }
                else if (std::chrono::duration<double>(now - moved).count() > kBakeStallSeconds)
                    return false;   // unmoved for the stated span: a stall, not a slow machine
                tick();
            }
        }

        bool settled(const std::function<void(const std::string&)>& each = {})
        {
            // the bake neither resting, baking, checking nor taking in (settled() also waits on the dyno: not asked)
            return byProgress([&] { return shown.bakeWords().empty() && !engine.sim->qualitySwitching(); }, each);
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
            if (!it.visible || !has(it.value, "estarted: the simulator changed"))
                continue;
            if (it.value.rfind("Restarted: the simulator changed", 0) == 0)
                where = std::max(where, 2);
            else if (it.value.rfind("Bak", 0) == 0)
                where = std::max(where, 1);
        }
        return where;
    }

    // A copy of sim/ with one comment line added to engine.fm: the same engine, another program's sources (its keys
    // move, so a bake is due), compiled as the playing one is (its options: the quality's rate define with them).
    std::shared_ptr<Sim> changedProgram(const Sim& playing, std::string& errors, int edition = 1)
    {
        namespace fs = std::filesystem;
        // (a folder of the case's own name: ctest runs the entries side by side; FP's CaseName.h)
        const fs::path copy =
            fs::path(TEE_SOURCE_DIR) / "out" / "shell" / ("sim-changed-" + test::caseName() + "-" + std::to_string(edition));
        std::error_code ec;
        fs::remove_all(copy, ec);
        fs::create_directories(copy.parent_path(), ec);   // (out/shell/ is not there in a fresh tree: C, 30 Dec)
        fs::copy(fs::path(TEE_SOURCE_SIM_DIR), copy, fs::copy_options::recursive, ec);
        if (ec)
        {
            errors = "copy: " + ec.message();
            return nullptr;
        }
        {
            std::ofstream f(copy / "engine.fm", std::ios::app | std::ios::binary);
            f << "\n// a developer's edit (QualityBakeTest, " << edition << "): no value moved\n";
        }
        return Sim::compile(copy, playing.options(), errors);
    }
}

// Each case its own Rig, the mild six opened and its launch bake over (some 9 s). (i) and (ii) are cases of their own,
// and the quiet watch two seconds, to keep each nearer the default run's time (K, 30 Dec: docs/plan/01-rules.md
// section 3). The roadster's, which needs a bake that outlasts the QUALITY's compile, is nightly (below).
TEST_CASE("app: a QUALITY change bakes nothing", "[app][bake][quality]")
{
    Rig rig;
    REQUIRE(rig.frame() != nullptr);
    REQUIRE(rig.shown.bakeWords);
    std::vector<std::string> warnings;
    std::string error;
    const std::filesystem::path six = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six-mild.json";
    REQUIRE(rig.shown.document->open(six, BuildPart::Whole, warnings, error));
    INFO(error);
    Build& b = rig.shown.document->build();
    rig.host->resize(1100, 760);
    rig.host->tick(2);
    // its bake at launch (the spark map alone: seconds): no simulator in its words
    bool sawSimulator = false, sawEdit = false;
    const auto noSimulator = [&](const std::string& w) { sawSimulator = sawSimulator || has(w, "simulator"); };
    const auto edit = [&](const std::string& w) {
        sawEdit = sawEdit || !w.empty();
        noSimulator(w);
        if (!w.empty())
            noSimulator(rig.frame()->waitingOn());
    };
    REQUIRE(rig.settled(noSimulator));
    CHECK_FALSE(sawSimulator);
    const double was = b.get("spec.engine.compression");
    (void) edit;
    (void) was;

    // (i) ECONOMY: a new program, its tables current by their keys: no bake, no words, nothing set aside or written
    const std::uint64_t hashBefore = b.hash();
    const double autoBefore = b.get("ecu.maps.knockLimitAuto");
    rig.engine.sim->requestQuality(1);
    REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
    REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
    std::string anyWords;
    const auto watchQuiet = [&](const std::string& w) {
        if (!w.empty() && anyWords.empty())
            anyWords = w;
    };
    // two seconds of frames on the new program: a bake it asked for would say so on its first (its "Bakes in a
    // moment"); two, not five, keep the case under the default run's time (K, 30 Dec: docs/plan/01-rules.md section 3)
    rig.until([] { return false; }, 2.0, watchQuiet);
    INFO("the words after the QUALITY change: " << anyWords);
    CHECK(anyWords.empty());
    CHECK(b.hash() == hashBefore);
    CHECK(b.get("ecu.maps.knockLimitAuto") == autoBefore);
}

// Nightly (K, 30 Dec: some 30 s here and 44 on CI's runner, most of it the edit's bake preparing its own full-rate
// compile, lowered as shipped). While it is nightly no by-day case says an edit at ECONOMY never names the simulator:
// the night is its only guard. It comes back by day with the full-rate cards (b), where the bake prepares nothing, if
// (b)'s own measure puts it at some 20 s or less here.
TEST_CASE("app (nightly): an edit at ECONOMY never names the simulator", "[app][bake][quality][nightly]")
{
    Rig rig;
    REQUIRE(rig.frame() != nullptr);
    REQUIRE(rig.shown.bakeWords);
    std::vector<std::string> warnings;
    std::string error;
    const std::filesystem::path six = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six-mild.json";
    REQUIRE(rig.shown.document->open(six, BuildPart::Whole, warnings, error));
    INFO(error);
    Build& b = rig.shown.document->build();
    rig.host->resize(1100, 760);
    rig.host->tick(2);
    // its bake at launch (the spark map alone: seconds): no simulator in its words
    bool sawSimulator = false, sawEdit = false;
    const auto noSimulator = [&](const std::string& w) { sawSimulator = sawSimulator || has(w, "simulator"); };
    const auto edit = [&](const std::string& w) {
        sawEdit = sawEdit || !w.empty();
        noSimulator(w);
        if (!w.empty())
            noSimulator(rig.frame()->waitingOn());
    };
    REQUIRE(rig.settled(noSimulator));
    CHECK_FALSE(sawSimulator);
    const double was = b.get("spec.engine.compression");
    (void) edit;
    (void) was;

    // at ECONOMY first (its tables current by their keys: nothing baked)
    rig.engine.sim->requestQuality(1);
    REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
    REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
    REQUIRE(rig.settled());

    // (ii) an edit at ECONOMY: its bake never names the simulator. The ribbon open, the DYNO card holds the full-rate
    // program (taken at FULL: C's twin), so the bake finds it ready and says no "Preparing to bake" (the lead, 30 Dec;
    // the tables it makes are the folded road's, to the bit: the nightly case below)
    sawSimulator = false;
    bool sawPreparing = false;
    const auto editOpen = [&](const std::string& w) {
        edit(w);
        sawPreparing = sawPreparing || w.rfind("Preparing", 0) == 0;
    };
    REQUIRE(b.set("spec.engine.compression", was + 0.5));
    REQUIRE(rig.byProgress([&] { return !rig.shown.bakeWords().empty(); }, editOpen));
    REQUIRE(rig.settled(editOpen));
    CHECK(sawEdit);
    CHECK_FALSE(sawSimulator);
    CHECK_FALSE(sawPreparing);
}

TEST_CASE("app: a program compiled anew from a changed sim/ says the simulator changed in every phase", "[app][bake][quality]")
{
    Rig rig;
    REQUIRE(rig.frame() != nullptr);
    REQUIRE(rig.shown.bakeWords);
    std::vector<std::string> warnings;
    std::string error;
    const std::filesystem::path six = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six-mild.json";
    REQUIRE(rig.shown.document->open(six, BuildPart::Whole, warnings, error));
    INFO(error);
    Build& b = rig.shown.document->build();
    rig.host->resize(1100, 760);
    rig.host->tick(2);
    // its bake at launch (the spark map alone: seconds): no simulator in its words
    bool sawSimulator = false, sawEdit = false;
    const auto noSimulator = [&](const std::string& w) { sawSimulator = sawSimulator || has(w, "simulator"); };
    const auto edit = [&](const std::string& w) {
        sawEdit = sawEdit || !w.empty();
        noSimulator(w);
        if (!w.empty())
            noSimulator(rig.frame()->waitingOn());
    };
    REQUIRE(rig.settled(noSimulator));
    CHECK_FALSE(sawSimulator);
    const double was = b.get("spec.engine.compression");
    (void) edit;
    (void) was;

    // (iii) a program compiled anew from a changed sim/, played as a developer's reload plays it: its bake names the
    // simulator, on the line under the bake at 1100 wide, and to the assistant in every phase
    std::string errors;
    const std::shared_ptr<Sim> next = changedProgram(*rig.engine.sim->host().sim(), errors);
    INFO(errors);
    REQUIRE(next != nullptr);
    REQUIRE(rig.engine.sim->host().reload(next, errors));
    bool working = false, said = false, baked = false, rested = false, assistantTold = true, shownThere = false,
         shownElsewhere = false;
    std::string first, notTold;
    const auto watch = [&](const std::string& w) {
        if (w.empty())
            return;
        working = true;
        if (first.empty())
            first = w;
        if (!has(w, kSimulator))
            return;
        said = true;
        const std::string told = rig.frame()->waitingOn();
        ((w.rfind("Baking", 0) == 0 || w.rfind("Checking", 0) == 0) ? baked : rested) = true;
        if (!has(told, kSimulator))
        {
            assistantTold = false;
            notTold = told;
        }
        const int where = reasonShown(*rig.host);
        shownThere = shownThere || where == 2;
        shownElsewhere = shownElsewhere || where == 1;
    };
    REQUIRE(rig.byProgress([&] { return !rig.shown.bakeWords().empty(); }, watch));
    REQUIRE(rig.settled(watch));
    INFO("the first words of the new program's bake: " << first);
    INFO("waitingOn without it: " << notTold);
    CHECK(working);
    CHECK(said);
    CHECK(baked);
    CHECK(rested);
    CHECK(assistantTold);
    CHECK(shownThere);
    CHECK_FALSE(shownElsewhere);

    // and once it has ended, an edit's bake names no simulator
    sawSimulator = false;
    sawEdit = false;
    REQUIRE(b.set("spec.engine.compression", was + 0.5));   // a change of a field every bake's key reads
    REQUIRE(rig.byProgress([&] { return !rig.shown.bakeWords().empty(); }, edit));
    REQUIRE(rig.settled(edit));
    CHECK(sawEdit);
    CHECK_FALSE(sawSimulator);
}

// Nightly, with no by-day form (the lead, 30 Dec: some 26 s here and 38 on CI's runner, a launch, two QUALITY switches
// and the bake between; the rule of 30 s a case on CI stands for every case). (iii) holds the reason by day; a kept
// engine a process for the application's cases would bring this one back by day (the card on b-economy-rebake.md).
TEST_CASE("app (nightly): an edit's bake that a QUALITY change interrupts never names the simulator",
          "[app][bake][quality][nightly]")
{
    // the ribbon folded: the DYNO card holds no full-rate program, so the edit's bake below prepares one, and the switch
    // comes while it does (with the card's program held, the mild six's spark map is baked before the switch ends)
    Rig rig(true);
    REQUIRE(rig.frame() != nullptr);
    REQUIRE(rig.shown.bakeWords);
    std::vector<std::string> warnings;
    std::string error;
    const std::filesystem::path six = std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six-mild.json";
    REQUIRE(rig.shown.document->open(six, BuildPart::Whole, warnings, error));
    INFO(error);
    Build& b = rig.shown.document->build();
    rig.host->resize(1100, 760);
    rig.host->tick(2);
    // its bake at launch (the spark map alone: seconds): no simulator in its words
    bool sawSimulator = false, sawEdit = false;
    const auto noSimulator = [&](const std::string& w) { sawSimulator = sawSimulator || has(w, "simulator"); };
    const auto edit = [&](const std::string& w) {
        sawEdit = sawEdit || !w.empty();
        noSimulator(w);
        if (!w.empty())
            noSimulator(rig.frame()->waitingOn());
    };
    REQUIRE(rig.settled(noSimulator));
    CHECK_FALSE(sawSimulator);
    const double was = b.get("spec.engine.compression");
    (void) edit;
    (void) was;

    // (iv) an edit's bake that a QUALITY change interrupts: the new program has the edit's bake to do, and it never says
    // the simulator (VER-S, 24 Dec: the mark set for every new program said it, from the rest on). VER-S's form (30 Dec),
    // which meets it on the mild six by day: at ECONOMY, settled and quiet; the edit, whose bake first prepares the
    // full-rate program ("Preparing to bake"); FULL asked while it prepares.
    rig.engine.sim->requestQuality(1);
    REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
    REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
    REQUIRE(rig.settled());
    rig.until([] { return false; }, 1.0);   // frames between the first switch and the edit: the mark, if any, is the
                                            // second switch's alone
    sawSimulator = false;
    sawEdit = false;
    REQUIRE(b.set("spec.engine.compression", was + 0.3));
    REQUIRE(rig.byProgress([&] { return rig.shown.bakeWords().rfind("Preparing", 0) == 0; }, edit));
    rig.engine.sim->requestQuality(0);
    REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0, edit) >= 0.0);
    // THE HOLD, by the case's own hand (the lead, 31 Dec: IE-1 saw the premise missed 11 of 12 times, the mild six's
    // bake over before the switch's compile): an edit at once and every half second until the switch has ended. Each
    // starts the old service's bake again and its debounce is 1.5 s at least, so that bake is still under way when the
    // switch ends, whatever the machine, and the new program has the last edit's bake to do
    int edits = 0;
    auto lastEdit = Clock::now() - std::chrono::seconds(1);
    REQUIRE(rig.until(
                [&] {
                    if (!rig.engine.sim->qualitySwitching())
                        return true;
                    if (Clock::now() - lastEdit >= std::chrono::milliseconds(500))
                    {
                        REQUIRE(b.set("spec.engine.compression", was + (++edits % 2 == 1 ? 0.4 : 0.3)));
                        lastEdit = Clock::now();
                    }
                    return false;
                },
                300.0, edit) >= 0.0);
    INFO("edits made while the switch ran: " << edits);
    REQUIRE(edits >= 1);
    // THE PREMISE: the edit's bake still under way when the switch ends (the old service's words, before the new one is
    // made). Without it the new program has nothing to bake and the step proves nothing: it says so, not that the rule held
    INFO("the words as the switch ended: " << rig.shown.bakeWords());
    REQUIRE_FALSE(rig.shown.bakeWords().empty());
    // the new program's first words are where the fault was: they and three seconds more
    rig.tick();
    REQUIRE(rig.byProgress([&] { return !rig.shown.bakeWords().empty(); }, edit));
    rig.until([] { return false; }, 3.0, edit);
    CHECK(sawEdit);
    CHECK_FALSE(sawSimulator);
}

// (v) and (vi) on a build whose bake outlasts the QUALITY's compile (the twin-cam roadster: spark map and cam, a minute
// and more; VER-S's), so that the switch comes while a bake is under way. A case of its own: the first is some 80 s and
// a shard cannot split a case (VER-S, 24 Dec). Nightly (K, 24 Dec: 67 to 83 s here is some 100 to 125 s on CI's Linux
// runner, over the 90 s any default entry may take, even alone in a shard). The rule held: a QUALITY change carries the reason across and never
// changes it; a really changed simulator says so whatever was said before.
TEST_CASE("app (nightly): across a QUALITY change mid-bake the reason is carried unchanged: an edit's and the simulator's",
          "[app][bake][quality][nightly]")
{
    // the ribbon folded, as (iv): the new program's bake prepares its own full-rate program, the word this case reads
    Rig rig(true);
    REQUIRE(rig.frame() != nullptr);
    REQUIRE(rig.shown.bakeWords);
    std::vector<std::string> warnings;
    std::string error;
    const std::filesystem::path roadster =
        std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "twin-cam-roadster-18.json";
    REQUIRE(rig.shown.document->open(roadster, BuildPart::Whole, warnings, error));
    INFO(error);
    REQUIRE(rig.settled());
    Build& b = rig.shown.document->build();
    rig.host->resize(1100, 760);
    rig.host->tick(2);
    const double was = b.get("spec.engine.compression");
    // the words of the new program's own bake alone: a bake at ECONOMY prepares the full-rate program first ("Preparing
    // to bake"), which a bake at FULL never says, so a frame of the old service's words cannot pass for it
    // `hold`: the case's own hand keeps the old bake under way until the switch has ended (as (iv)'s: an edit at once
    // and every half second, each starting that bake again, its debounce 1.5 s at least); for (vi) alone, whose own
    // edit's reason is what it checks. (v) cannot take it: an edit would replace the simulator's reason it checks
    const auto switchToEconomyReading = [&](std::string& preparing, bool hold) {
        bool prepared = false;
        const auto across = [&](const std::string& w) {
            if (w.rfind("Preparing", 0) != 0)
                return;
            prepared = true;
            if (preparing.empty() || has(w, "restarted"))
                preparing = w;
        };
        rig.engine.sim->requestQuality(1);
        REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0, across) >= 0.0);
        int edits = 0;
        auto lastEdit = Clock::now() - std::chrono::seconds(1);
        REQUIRE(rig.until(
                    [&] {
                        if (!rig.engine.sim->qualitySwitching())
                            return true;
                        if (hold && Clock::now() - lastEdit >= std::chrono::milliseconds(500))
                        {
                            REQUIRE(b.set("spec.engine.compression", was + (++edits % 2 == 1 ? 0.4 : 0.3)));
                            lastEdit = Clock::now();
                        }
                        return false;
                    },
                    300.0, across) >= 0.0);
        INFO("edits made while the switch ran: " << edits);
        REQUIRE((!hold || edits >= 1));
        // THE PREMISE: the old bake still under way when the switch ends (the old service's words, before the new one is
        // made). A machine whose compile outlasts the bake leaves the new program nothing to bake: the step then says
        // its premise failed, not that the rule held (K, 30 Dec: red once at the wait below, no "Preparing" in 60 s).
        // Held, (vi), it is met by construction. Unheld, (v), it holds BY MARGIN ONLY: the roadster's bake, a minute
        // and more, against a switch of some 6 s. If (v) ever says FAILED here, look first at the switch's length and
        // the bake's words as it ended (the INFO above and below): a switch that outlasted the bake (a slow compile, a
        // loaded runner) is this premise missed, not the rule broken; the rule's own check is the CHECK after it
        INFO("the words as the switch ended: " << rig.shown.bakeWords());
        REQUIRE_FALSE(rig.shown.bakeWords().empty());
        // the new program's first words are what the rule is about: its preparing, then two seconds more; no step
        // needs the bake's end (the roadster's is a minute and more)
        REQUIRE(rig.byProgress([&] { return prepared; }, across));
        rig.until([] { return false; }, 2.0, across);
        CHECK(prepared);
    };
    const auto backToFull = [&] {
        rig.engine.sim->requestQuality(0);
        REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
        REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
        rig.tick();   // the new service made: the next step starts on it
    };

    // (v) a changed sim/, its bake under way (the words name the simulator), then QUALITY: the reason is carried to the
    // new program
    {
        std::string errors;
        const std::shared_ptr<Sim> next = changedProgram(*rig.engine.sim->host().sim(), errors, 2);
        INFO(errors);
        REQUIRE(next != nullptr);
        REQUIRE(rig.engine.sim->host().reload(next, errors));
        REQUIRE(rig.byProgress([&] { return has(rig.shown.bakeWords(), kSimulator); }));
        std::string preparing;
        switchToEconomyReading(preparing, false);   // by margin (above)
        INFO("the new program's preparing words: " << preparing);
        CHECK(has(preparing, kSimulator));
    }
    backToFull();

    // (vi) the reason that wins when two are true: a changed sim/ whose bake has not ended, an edit restarting it
    // ("restarted: compression changed"), then QUALITY: the edit's words stay; they never go back to the simulator's
    // (the lead, 24 Dec, on VER-S's path: a reason that goes backwards reads as a second event)
    {
        std::string errors;
        const std::shared_ptr<Sim> next = changedProgram(*rig.engine.sim->host().sim(), errors, 3);
        INFO(errors);
        REQUIRE(next != nullptr);
        REQUIRE(rig.engine.sim->host().reload(next, errors));
        // the simulator's bake under way (an edit restarts a bake it was asked: Bake.cpp names the field then), then the
        // edit over it
        REQUIRE(rig.byProgress([&] {
            const std::string w = rig.shown.bakeWords();
            return w.rfind("Baking", 0) == 0 && has(w, kSimulator);
        }));
        rig.until([] { return false; }, 3.0);
        REQUIRE(b.set("spec.engine.compression", was + 0.3));   // a change of a field every bake's key reads
        std::vector<std::string> seen;
        const auto note = [&](const std::string& w) {
            if (seen.empty() || seen.back() != w)
                seen.push_back(w);
        };
        const bool restarted = rig.byProgress([&] { return has(rig.shown.bakeWords(), "restarted: compression changed"); }, note);
        for (const std::string& w : seen)
            UNSCOPED_INFO("after the edit: " << w);
        REQUIRE(restarted);
        std::string preparing;
        switchToEconomyReading(preparing, true);    // held by the case's own hand (above)
        INFO("the new program's preparing words: " << preparing);
        CHECK(has(preparing, "restarted: compression changed"));
        CHECK_FALSE(has(preparing, "simulator"));
    }
}

namespace
{
    // The mild six at ECONOMY, an edit, and its bake to the end, on a rig whose ribbon is `folded` or open: the build's
    // tables after it (every value of spec.ecu.maps, by path), and whether the bake said "Preparing to bake"
    std::vector<std::pair<std::string, double>> editsTables(bool folded, bool& sawPreparing)
    {
        Rig rig(folded);
        REQUIRE(rig.frame() != nullptr);
        std::vector<std::string> warnings;
        std::string error;
        const std::filesystem::path six =
            std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "combo" / "turbo-six-mild.json";
        REQUIRE(rig.shown.document->open(six, BuildPart::Whole, warnings, error));
        INFO(error);
        Build& b = rig.shown.document->build();
        REQUIRE(rig.settled());
        rig.engine.sim->requestQuality(1);
        REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
        REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
        REQUIRE(rig.settled());
        sawPreparing = false;
        const auto watch = [&](const std::string& w) { sawPreparing = sawPreparing || w.rfind("Preparing", 0) == 0; };
        REQUIRE(b.set("spec.engine.compression", b.get("spec.engine.compression") + 0.5));
        REQUIRE(rig.byProgress([&] { return !rig.shown.bakeWords().empty(); }, watch));
        REQUIRE(rig.settled(watch));
        // every value of every ECU map, whole (a table's cells, axes and key; paths from the main module: spec.ecu.maps.)
        std::vector<std::pair<std::string, double>> tables;
        const std::vector<FieldInfo>& all = b.fields().all();
        for (std::size_t i = 0; i < all.size(); ++i)
            if (all[i].path.rfind("spec.ecu.maps.", 0) == 0)
                for (const double v : b.values(static_cast<int>(i)))
                    tables.emplace_back(all[i].path, v);
        return tables;
    }
}

// The new truth of the card's full-rate program (the lead, 30 Dec): with the ribbon open at ECONOMY the bake finds its
// program ready and says no "Preparing"; folded, it prepares one. The tables are the same either road, to the bit (one
// program, by either road). Two applications and two bakes: nightly; (ii) above holds the words by day.
TEST_CASE("app (nightly): at ECONOMY an edit's bake with the ribbon open makes the folded road's tables, to the bit",
          "[app][bake][quality][nightly]")
{
    bool openPrepared = true, foldedPrepared = false;
    const auto open = editsTables(false, openPrepared);
    const auto folded = editsTables(true, foldedPrepared);
    CHECK_FALSE(openPrepared);
    CHECK(foldedPrepared);   // the other road taken: the premise
    REQUIRE(open.size() == folded.size());
    REQUIRE_FALSE(open.empty());
    std::size_t differ = 0;
    std::string first;
    for (std::size_t i = 0; i < open.size(); ++i)
    {
        REQUIRE(open[i].first == folded[i].first);
        if (std::memcmp(&open[i].second, &folded[i].second, sizeof(double)) != 0)
        {
            if (differ++ == 0)
                first = open[i].first + ": " + std::to_string(open[i].second) + " against " + std::to_string(folded[i].second);
        }
    }
    INFO(differ << " of " << open.size() << " differ; the first: " << first);
    CHECK(differ == 0);
}

// The ribbon open, where most people will change QUALITY during a bake (VER-S, 30 Dec): the bake at ECONOMY prepares
// nothing, so "Preparing" cannot tell the new service from the old. The words are read only once the switch is over
// and two frames have passed (LateBake makes the new service on its first tick after the switch). The roadster, whose
// bake outlasts the switch: an edit, "Baking", QUALITY; the new program's words never name the simulator.
TEST_CASE("app (nightly): with the ribbon open an edit's bake across a QUALITY change never names the simulator",
          "[app][bake][quality][nightly]")
{
    Rig rig;
    REQUIRE(rig.frame() != nullptr);
    REQUIRE(rig.shown.bakeWords);
    std::vector<std::string> warnings;
    std::string error;
    const std::filesystem::path roadster =
        std::filesystem::path(TEE_SOURCE_DIR) / "content" / "builds" / "archetypes" / "twin-cam-roadster-18.json";
    REQUIRE(rig.shown.document->open(roadster, BuildPart::Whole, warnings, error));
    INFO(error);
    REQUIRE(rig.settled());
    Build& b = rig.shown.document->build();
    rig.host->resize(1100, 760);
    rig.host->tick(2);
    // at ECONOMY, settled: the card's program is the full-rate one, held
    rig.engine.sim->requestQuality(1);
    REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
    REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
    REQUIRE(rig.settled());
    // the edit, its bake under way, then FULL
    REQUIRE(b.set("spec.engine.compression", b.get("spec.engine.compression") + 0.3));
    REQUIRE(rig.byProgress([&] { return rig.shown.bakeWords().rfind("Baking", 0) == 0; }));
    rig.engine.sim->requestQuality(0);
    REQUIRE(rig.until([&] { return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
    REQUIRE(rig.until([&] { return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
    // THE PREMISE: the bake still under way as the switch ended
    INFO("the words as the switch ended: " << rig.shown.bakeWords());
    REQUIRE_FALSE(rig.shown.bakeWords().empty());
    rig.tick();
    rig.tick();   // the new service made, and ticked once
    bool sawSimulator = false, sawWords = false;
    std::string first;
    const auto watch = [&](const std::string& w) {
        if (w.empty())
            return;
        sawWords = true;
        if (first.empty())
            first = w;
        sawSimulator = sawSimulator || has(w, "simulator") || has(rig.frame()->waitingOn(), "simulator");
    };
    rig.until([] { return false; }, 5.0, watch);
    INFO("the new program's first words: " << first);
    CHECK(sawWords);
    CHECK_FALSE(sawSimulator);
}
