// tests/shell/app/FullRateCurveTest.cpp: a measure of a build is a function of the build, not of its history (the
// lead's ruling of 24 Dec, M's find): the DYNO card's curve (the ribbon's: the frame's predicted curve) is made at the
// full rate whatever QUALITY the application started in, so started on ECONOMY it is the curve started on FULL, to the
// bit; and GARAGE's cards likewise. Over C's tee::FullRateProgram (one full-rate program, shared): a switch FULL to
// ECONOMY compiles nothing while the cards hold their program, and their curves stay as they were; a program compiled
// anew from sim/ is another, and the cards are made again.
#include "CaseName.h"
#include "Engine.h"
#include "GarageLibrary.h"
#include "FrameSources.h"
#include "Offline.h"
#include "Options.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"
#include "app/AppFrame.h"
#include "views/garage/GarageWorkspace.h"
#include "tee/FullRateProgram.h"
#include "tee/SimHost.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <tuple>
#include <vector>

using namespace tee;

namespace
{
    using Clock = std::chrono::steady_clock;

    // The application's own panel over the simulator, the engine first played at `quality` (0 FULL, 1 ECONOMY: as a
    // person's settings start it), the panel made after: the DYNO card first sees that quality's program.
    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        app::Shown shown;
        std::unique_ptr<funkgui::HeadlessHost> host;

        // `folded`: the frame's ribbon folded before the panel's first frame (as a person's settings start it)
        // `window`: the panel made as the application's window makes it (makePanel's window: its hooks, a detached
        // workspace's among them, there for a case to set)
        explicit Rig(int quality, bool folded = false, bool window = false)
        {
            options.engine = "sim";
            options.sim = TEE_SOURCE_SIM_DIR;
            engine = app::loadEngine(options, 48000.0);
            REQUIRE(engine.error.empty());
            REQUIRE(engine.sim != nullptr);
            REQUIRE(engine.sim->waitReady(120.0));
            if (quality != 0)
            {
                engine.sim->requestQuality(quality);
                REQUIRE(engine.sim->waitQuality(300.0));
                REQUIRE(engine.sim->qualityError().empty());
            }
            controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
            shown = app::makePanel(options, engine, *controls, window);
            REQUIRE(shown.problem.empty());
            REQUIRE(shown.dynoPredicted);
            REQUIRE(shown.dynoBusy);
            REQUIRE(shown.dynoCurrent);
            if (folded)
            {
                auto* frame = dynamic_cast<ui::AppFrame*>(shown.panel.get());
                REQUIRE(frame != nullptr);
                frame->foldRibbon(true);
            }
            host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
            host->tick(2);
        }

        void tick()
        {
            engine.frame();
            if (shown.frame)
                shown.frame();
            host->tick(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        double until(const std::function<bool()>& done, double most)
        {
            const auto t0 = Clock::now();
            while (!done())
            {
                if (std::chrono::duration<double>(Clock::now() - t0).count() > most)
                    return -1.0;
                tick();
            }
            return std::chrono::duration<double>(Clock::now() - t0).count();
        }

        // Frames until the bake has nothing to do (its words gone, a second together), by its own progress: false when
        // its words have not moved for 300 s (C's rule)
        bool bakeSettled()
        {
            std::string last = shown.bakeWords();
            auto moved = Clock::now();
            int quiet = 0;
            while (quiet < 60)
            {
                tick();
                const std::string w = shown.bakeWords();
                quiet = w.empty() ? quiet + 1 : 0;
                if (w != last)
                {
                    last = w;
                    moved = Clock::now();
                }
                else if (!w.empty() && std::chrono::duration<double>(Clock::now() - moved).count() > 300.0)
                {
                    UNSCOPED_INFO("the bake's words unmoved for 300 s: \"" << w << "\"");
                    return false;
                }
            }
            return true;
        }

        // The card's whole curve of the build as launched (the refined one, not its coarse first), once the dyno has it
        // and is not working on another
        ui::DynoTrace curve()
        {
            REQUIRE(until([&] { return shown.dynoCurrent() && shown.dynoPredicted().speed.size() > 2 && !shown.dynoBusy(); },
                          600.0)
                    >= 0.0);
            return shown.dynoPredicted();
        }
    };

    bool sameToTheBit(const ui::DynoTrace& a, const ui::DynoTrace& b, std::string& where)
    {
        const auto same = [&](const std::vector<double>& x, const std::vector<double>& y, const char* what) {
            if (x.size() != y.size())
            {
                where = std::string(what) + ": " + std::to_string(x.size()) + " points against " + std::to_string(y.size());
                return false;
            }
            for (std::size_t i = 0; i < x.size(); ++i)
                if (std::memcmp(&x[i], &y[i], sizeof(double)) != 0)
                {
                    where = std::string(what) + " at point " + std::to_string(i) + ": " + std::to_string(x[i]) + " against "
                            + std::to_string(y[i]);
                    return false;
                }
            return true;
        };
        return same(a.speed, b.speed, "speed") && same(a.torque, b.torque, "torque") && same(a.power, b.power, "power");
    }

    // A card's curve by its id, asked anew each time (the library's list is remade as it changes); empty: none yet.
    ui::DynoTrace cardCurve(ui::GarageWorkspace& garage, const std::string& id)
    {
        for (const ui::garage::BuildSummary& b : garage.library().builds())
            if (b.id == id)
                return b.curve;
        return {};
    }

    // GARAGE shown on the rig's frame (its library asks for the full-rate program from then on): the workspace
    ui::GarageWorkspace* showGarage(Rig& rig)
    {
        const std::vector<std::string> ids = rig.shown.workspaces();
        auto* frame = dynamic_cast<ui::AppFrame*>(rig.shown.panel.get());
        REQUIRE(frame != nullptr);
        ui::GarageWorkspace* garage = nullptr;
        for (std::size_t i = 0; i < ids.size(); ++i)
            if (ids[i] == "garage")
            {
                rig.shown.showWorkspace(static_cast<int>(i));
                garage = dynamic_cast<ui::GarageWorkspace*>(&frame->workspace(static_cast<int>(i)));
            }
        REQUIRE(garage != nullptr);
        for (int i = 0; i < 5; ++i)
            rig.tick();
        return garage;
    }
}

TEST_CASE("app (nightly): the DYNO card's curve started on ECONOMY is the one started on FULL, to the bit",
          "[app][fullrate][nightly]")
{
    ui::DynoTrace full, economy;
    {
        Rig rig(0);
        full = rig.curve();
    }
    {
        Rig rig(1);
        economy = rig.curve();
    }
    std::string where;
    INFO("the first difference: " << where);
    CHECK(sameToTheBit(economy, full, where));
    INFO("the first difference: " << where);
    CHECK(where.empty());
}

namespace
{
    // The application's own order, FULL first and ECONOMY after, the cards on the full-rate program across it: the DYNO
    // card's program is the one it was (the FULL program, no rate define) while ECONOMY plays, GARAGE's library holds
    // the same program, and nothing compiles. `whole`: also its curve kept, to the bit, never dropped nor made again
    // (the launch bake settled first: that premise and its seconds)
    void switchKeepsCards(bool whole)
    {
        Rig rig(0);
        // THE PREMISE of the curve's checks (`whole`): the launch build's own bake over (its tables written into the build)
        // before the switch, so that the build is the same across it; a bake landing during the switch changes the build,
        // and the card rightly predicts it again (seen: the knock-limit table written mid-switch, the card's revision
        // moving). The program's checks need no premise: no bake changes which program the cards hold
        REQUIRE(rig.shown.bakeWords);
        if (whole)
            REQUIRE(rig.bakeSettled());
        const ui::DynoTrace before = rig.curve();
        REQUIRE(rig.shown.dynoProgram);
        const std::shared_ptr<Sim> program = rig.shown.dynoProgram();
        REQUIRE(program != nullptr);
        CHECK(program == rig.engine.sim->host().sim());   // at FULL, the playing program itself
        // GARAGE shown: its library takes the same program
        ui::GarageWorkspace* garage = showGarage(rig);
        auto* lib = dynamic_cast<app::GarageLibrary*>(&garage->library());
        REQUIRE(lib != nullptr);
        REQUIRE(rig.until([&] { return lib->program() != nullptr; }, 30.0) >= 0.0);
        CHECK(lib->program() == program);
        const int compiles = FullRateProgram::compilesStarted();
        // the card's curve watched across the switch: never dropped, never made again (VER-S, 31 Dec: the figures and
        // the program alone would not see a curve thrown away and made the same again)
        bool dropped = false;
        REQUIRE(rig.shown.dynoRevision);
        const std::uint64_t revision0 = rig.shown.dynoRevision();
        const auto watch = [&] {
            dropped = dropped || rig.shown.dynoPredicted().empty() || !rig.shown.dynoCurrent();
            return false;
        };
        rig.engine.sim->requestQuality(1);
        REQUIRE(rig.until([&] { watch(); return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
        REQUIRE(rig.until([&] { watch(); return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
        rig.until(watch, 1.0);   // frames on the new program: a card would remake itself now if it did
        if (whole)
        {
            CHECK_FALSE(dropped);
            CHECK(rig.shown.dynoRevision() == revision0);
        }
        const std::shared_ptr<Sim> playing = rig.engine.sim->host().sim();
        REQUIRE(playing != nullptr);
        CHECK(playing->rateDefined());          // ECONOMY plays
        CHECK(playing != program);
        CHECK(rig.shown.dynoProgram() == program);
        CHECK_FALSE(rig.shown.dynoProgram()->rateDefined());
        CHECK(lib->program() == program);
        CHECK(FullRateProgram::of(playing)->program() == program);
        if (whole)
        {
            const ui::DynoTrace after = rig.curve();
            std::string where;
            CHECK(sameToTheBit(after, before, where));
            INFO("the first difference: " << where);
            CHECK(where.empty());
        }
        CHECK(FullRateProgram::compilesStarted() == compiles);
    }
}

// By day (K's rule, some 20 s here): the program's checks, no premise to wait for
TEST_CASE("app: a switch FULL to ECONOMY keeps the cards on the full-rate program and compiles nothing", "[app][fullrate]")
{
    switchKeepsCards(false);
}

// Nightly (K, 31 Dec: the launch bake waited out made it some 24 s here): the curve too, to the bit, never dropped nor
// made again. The same of curves started on ECONOMY, against FULL, across two launches: nightly, below
TEST_CASE("app (nightly): a switch FULL to ECONOMY keeps the DYNO card's curve to the bit and never drops it",
          "[app][fullrate][nightly]")
{
    switchKeepsCards(true);
}

namespace
{
    // GARAGE shown on the rig's frame (its library asks for the full-rate program from then on), and a shipped whole
    // card other than the current build's chosen, its curve waited for: its id. The same card on every rig (the
    // shipped library's first such card by id).
    std::string chooseShipped(Rig& rig, ui::GarageWorkspace*& garage)
    {
        garage = showGarage(rig);
        std::string id;
        for (const ui::garage::BuildSummary& b : garage->library().builds())
            if (!b.current && !b.user && b.part == ui::garage::Part::whole && (id.empty() || b.id < id))
                id = b.id;
        INFO("cards: " << garage->library().builds().size());
        REQUIRE_FALSE(id.empty());
        garage->choose(id);
        REQUIRE(rig.until([&] { return !cardCurve(*garage, id).empty(); }, 600.0) >= 0.0);
        return id;
    }

    // A program compiled anew from a copy of sim/ with a comment added (no value moved), at the playing program's
    // options: another program, as a developer's edit of sim/ played makes.
    std::shared_ptr<Sim> reloaded(const Sim& playing, std::string& errors)
    {
        namespace fs = std::filesystem;
        const fs::path copy = fs::path(TEE_SOURCE_DIR) / "out" / "shell" / ("sim-fullrate-" + test::caseName());   // CaseName.h
        std::error_code ec;
        fs::remove_all(copy, ec);
        fs::create_directories(copy.parent_path(), ec);   // (out/shell/ is not there in a fresh tree)
        fs::copy(fs::path(TEE_SOURCE_SIM_DIR), copy, fs::copy_options::recursive, ec);
        if (ec)
        {
            errors = "copy: " + ec.message();
            return nullptr;
        }
        {
            std::ofstream f(copy / "engine.fm", std::ios::app | std::ios::binary);
            f << "\n// a developer's edit (FullRateCurveTest): no value moved\n";
        }
        return Sim::compile(copy, playing.options(), errors);
    }
}

TEST_CASE("app (nightly): GARAGE's card started on ECONOMY is the one started on FULL, to the bit",
          "[app][fullrate][nightly]")
{
    ui::DynoTrace full, economy;
    std::string fullId, economyId;
    {
        Rig rig(0);
        ui::GarageWorkspace* garage = nullptr;
        fullId = chooseShipped(rig, garage);
        full = cardCurve(*garage, fullId);
    }
    {
        Rig rig(1);
        ui::GarageWorkspace* garage = nullptr;
        economyId = chooseShipped(rig, garage);
        economy = cardCurve(*garage, economyId);
    }
    REQUIRE(economyId == fullId);
    std::string where;
    CHECK(sameToTheBit(economy, full, where));
    INFO(fullId << ": the first difference: " << where);
    CHECK(where.empty());
}

TEST_CASE("app (nightly): a switch FULL to ECONOMY keeps GARAGE's card; a program compiled anew makes it again",
          "[app][fullrate][nightly]")
{
    Rig rig(0);
    ui::GarageWorkspace* garage = nullptr;
    const std::string id = chooseShipped(rig, garage);
    const ui::DynoTrace before = cardCurve(*garage, id);
    const int compiles = FullRateProgram::compilesStarted();
    // the switch: the card's curve never dropped on the way, nor after
    bool dropped = false;
    const auto watch = [&] { dropped = dropped || cardCurve(*garage, id).empty(); };
    rig.engine.sim->requestQuality(1);
    REQUIRE(rig.until([&] { watch(); return rig.engine.sim->qualitySwitching(); }, 30.0) >= 0.0);
    REQUIRE(rig.until([&] { watch(); return !rig.engine.sim->qualitySwitching(); }, 300.0) >= 0.0);
    rig.until([&] { watch(); return false; }, 3.0);
    CHECK_FALSE(dropped);
    std::string where;
    CHECK(sameToTheBit(cardCurve(*garage, id), before, where));
    INFO("after the switch, the first difference: " << where);
    CHECK(where.empty());
    CHECK(FullRateProgram::compilesStarted() == compiles);

    // a program compiled anew (at ECONOMY now) played: another program, so another full-rate one; the card's curve is
    // dropped and made again on it (the same, to the bit: no value moved)
    std::string errors;
    const std::shared_ptr<Sim> next = reloaded(*rig.engine.sim->host().sim(), errors);
    INFO(errors);
    REQUIRE(next != nullptr);
    REQUIRE(rig.engine.sim->host().reload(next, errors));
    REQUIRE(rig.until([&] { return cardCurve(*garage, id).empty(); }, 60.0) >= 0.0);
    CHECK(FullRateProgram::compilesStarted() > compiles);
    REQUIRE(rig.until([&] { return !cardCurve(*garage, id).empty(); }, 600.0) >= 0.0);
    where.clear();
    CHECK(sameToTheBit(cardCurve(*garage, id), before, where));
    INFO("made again, the first difference: " << where);
    CHECK(where.empty());
}

// The first need (the lead's ruling (a), 24 Dec): at ECONOMY, while the card is not wanted (the ribbon folded, neither
// DYNO nor GARAGE shown: the application's rule, asked at each tick) the dyno asks for no full-rate program, so pays no
// compile; wanted, the compile begins and the curve comes. The dyno alone over the engine: the application's bake,
// which compiles the program when it bakes, is not in it.
namespace
{
    struct NeedRig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<app::LateDyno> dyno;
        bool wanted = false;
        int before = 0;

        NeedRig()
        {
            options.engine = "sim";
            options.sim = TEE_SOURCE_SIM_DIR;
            engine = app::loadEngine(options, 48000.0);
            REQUIRE(engine.error.empty());
            REQUIRE(engine.sim != nullptr);
            REQUIRE(engine.sim->waitReady(120.0));
            engine.sim->requestQuality(1);
            REQUIRE(engine.sim->waitQuality(300.0));
            REQUIRE(engine.sim->qualityError().empty());
            before = FullRateProgram::compilesStarted();
            dyno = std::make_unique<app::LateDyno>(*engine.sim);
            dyno->wantWhen([this] { return wanted; });
        }

        void frame()
        {
            engine.frame();
            dyno->tick(1.0f / 60.0f);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

        // a second of frames while the card is not wanted: no compile asked, no curve, nothing being made
        void unwanted()
        {
            for (const auto t0 = Clock::now(); std::chrono::duration<double>(Clock::now() - t0).count() < 1.0;)
                frame();
            CHECK(FullRateProgram::compilesStarted() == before);
            CHECK(dyno->predicted().empty());
            CHECK_FALSE(dyno->busy());
        }
    };
}

// By day (K's rule, some 20 s here): the half the rule saves by. The compile it would begin, lowered as shipped, is
// the nightly case's below
TEST_CASE("app: at ECONOMY the DYNO card asks for no full-rate program while it is not wanted", "[app][fullrate]")
{
    NeedRig rig;
    rig.unwanted();
}

// The whole walk: unwanted, then wanted: the compile begins the next tick, and the curve comes. Waited for by its own
// progress (the compile is lowered: C's rule, 300 s unmoved), the case some 27 s here: nightly
TEST_CASE("app (nightly): at ECONOMY the DYNO card's full-rate program is compiled on first need, not before",
          "[app][fullrate][nightly]")
{
    NeedRig rig;
    rig.unwanted();
    rig.wanted = true;
    rig.dyno->tick(1.0f / 60.0f);
    CHECK(FullRateProgram::compilesStarted() == rig.before + 1);
    CHECK(rig.dyno->busy());
    // by progress: red when neither the curve nor the dyno's state has moved for 300 s
    const auto mark = [&] {
        return std::tuple<bool, bool, std::size_t>(rig.dyno->busy(), rig.dyno->predictedCurrent(),
                                                   rig.dyno->predicted().speed.size());
    };
    auto last = mark();
    auto moved = Clock::now();
    bool stalled = false;
    while (!(rig.dyno->predictedCurrent() && !rig.dyno->busy()))
    {
        rig.frame();
        if (const auto m = mark(); m != last)
        {
            last = m;
            moved = Clock::now();
        }
        else if (std::chrono::duration<double>(Clock::now() - moved).count() > 300.0)
        {
            stalled = true;
            break;
        }
    }
    INFO("the dyno: " << (rig.dyno->busy() ? "busy" : "idle") << ", " << rig.dyno->error());
    REQUIRE_FALSE(stalled);
    CHECK(rig.dyno->predicted().speed.size() > 2);
}

// Every reader of the curve is a need (VER-S, 31 Dec: with the ribbon folded, CAR's top speed and AIR's predicted peak
// stayed "no predicted power yet" for good; the lead's ruling: the five readers are the needs at both qualities). The
// census, made by reading app/ and ui/ for the curve and the figures made from it (b-economy-rebake.md): the ribbon
// (DynoRibbon: its drawing, its peaks, its knock text), DYNO, GARAGE (the current build's card), CAR (its top speed)
// and AIR (its predicted peak); and outside the pages, a wait for the curve (tee-headless's --dyno-wait). With the
// ribbon folded before the first frame, each page shown gets the curve within its time.
namespace
{
    // the rig at `quality`, the ribbon folded, the workspace `id` shown (none: the first, ENGINE, which reads no curve):
    // the seconds to the dyno's curve, or a negative number when it did not come within `most`
    double curveFolded(int quality, const char* id, double most)
    {
        Rig rig(quality, true);
        if (id != nullptr)
        {
            const std::vector<std::string> ids = rig.shown.workspaces();
            bool found = false;
            for (std::size_t i = 0; i < ids.size(); ++i)
                if (ids[i] == id)
                {
                    rig.shown.showWorkspace(static_cast<int>(i));
                    found = true;
                }
            REQUIRE(found);
        }
        return rig.until([&] { return !rig.shown.dynoPredicted().empty(); }, most);
    }
}

// By day, at FULL (nothing to compile: the curve in a second or two), a case a page
TEST_CASE("app: with the ribbon folded CAR shown gets the dyno's curve", "[app][fullrate]")
{
    CHECK(curveFolded(0, "car", 60.0) >= 0.0);
}
TEST_CASE("app: with the ribbon folded AIR shown gets the dyno's curve", "[app][fullrate]")
{
    CHECK(curveFolded(0, "air", 60.0) >= 0.0);
}
TEST_CASE("app: with the ribbon folded DYNO shown gets the dyno's curve", "[app][fullrate]")
{
    CHECK(curveFolded(0, "dyno", 60.0) >= 0.0);
}
TEST_CASE("app: with the ribbon folded GARAGE shown gets the dyno's curve", "[app][fullrate]")
{
    CHECK(curveFolded(0, "garage", 60.0) >= 0.0);
}
// A reader in a window of its own is shown (VER-S, 31 Dec): CAR detached, the main window on its first workspace
// (ENGINE, which reads no curve), the ribbon folded
TEST_CASE("app: with the ribbon folded CAR in a window of its own gets the dyno's curve", "[app][fullrate]")
{
    Rig rig(0, true, true);
    REQUIRE(rig.shown.window != nullptr);
    rig.shown.window->detached = [](const std::string& id) { return id == "car"; };
    CHECK(rig.until([&] { return !rig.shown.dynoPredicted().empty(); }, 60.0) >= 0.0);
}

TEST_CASE("app: with the ribbon folded a wait for the curve gets it whatever is shown", "[app][fullrate]")
{
    Rig rig(0, true);   // the first workspace (ENGINE): reads no curve
    REQUIRE(rig.shown.waitForDyno);
    std::string error;
    const bool got = rig.shown.waitForDyno(60.0, error);
    INFO("the dyno said: " << error);
    CHECK(got);
}

// Nightly, at ECONOMY: each page's curve pays the full-rate compile (lowered as shipped), some 8 s and more a page;
// and with none of them shown, nothing is asked (the first need's by-day case above holds that)
TEST_CASE("app (nightly): with the ribbon folded at ECONOMY each page that reads the curve gets it",
          "[app][fullrate][nightly]")
{
    for (const char* id : { "car", "air", "dyno", "garage" })
    {
        INFO(id << " shown at ECONOMY, the ribbon folded");
        CHECK(curveFolded(1, id, 300.0) >= 0.0);
    }
}
