// tests/shell/app/BakeUndoTest.cpp: the owner's Undo past a bake (B's measurement, 30 Nov, for C's host window): the
// bake's own writes into the build (its tables applied; a stale table set aside) are not the owner's to undo, so an
// Undo after an edit and its bake takes back the EDIT, the redo keeps it, and the assistant's card keeps its Undo
// (undoStep unmoved by an apply). Today each Undo takes back the bake's write instead, the bake writes it again a few
// seconds later as a fresh step and the redo is gone: the edit is never undone. Over the application's own frame
// (app::makePanel over the simulator), its engine and panel frames ticked, the bake on its own clock.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"

#include "files/BuildFiles.h"
#include "input/Controls.h"
#include "player/SimAdapter.h"

#include "app/AppFrame.h"
#include "views/garage/GarageView.h"
#include "tee/Build.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <memory>
#include <string>
#include <thread>

using namespace tee;

namespace
{
    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        app::Shown shown;
        std::unique_ptr<funkgui::HeadlessHost> host;

        // `pilot`: GARAGE's pilot in its slot (UI-P1: --pilot garage), the rest of the application as it is
        explicit Rig(bool pilot = false)
        {
            if (pilot)
                options.pilots = { "garage" };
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
            const int g = frame()->find("garage");
            REQUIRE(g >= 0);
            REQUIRE((ui::garageViewOf(frame()->workspace(g)) != nullptr) == pilot);
        }

        ui::AppFrame* frame() const { return dynamic_cast<ui::AppFrame*>(shown.panel.get()); }
        Build& build() { return shown.document->build(); }

        void tick()
        {
            engine.frame();
            if (shown.frame)
                shown.frame();
            host->tick(1);
        }

        // Frames until nothing waits (the frame's waitingOn: the bake among it) and the build has been still 3 s, at
        // most `most` seconds: true when settled.
        bool settle(double most = 900.0)
        {
            using C = std::chrono::steady_clock;
            const auto t0 = C::now();
            auto since = t0;
            std::uint64_t h = build().hash();
            while (std::chrono::duration<double>(C::now() - t0).count() < most)
            {
                tick();
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
                if (build().hash() != h)
                {
                    h = build().hash();
                    since = C::now();
                }
                // (anything waited on restarts the stillness: a bake that has finished waits a tick to be taken in, and
                // reads "baked" there while the hash has been still through the whole bake; C's run, 10 Dec, settled
                // in that tick 2 runs in 5)
                if (!frame()->waitingOn().empty())
                    since = C::now();
                else if (std::chrono::duration<double>(C::now() - since).count() > 3.0)
                    return true;
            }
            return false;
        }
    };

    constexpr const char* kField = "spec.engine.compression";   // a field every bake's key reads
    constexpr const char* kKey = "ecu.maps.knockLimitKey";       // the knock-limit bake's footprint in the build
}

namespace
{
    void case0(bool pilot)
    {
        Rig rig(pilot);
        REQUIRE(rig.settle());
        Build& b = rig.build();
        const double was = b.get(kField);
        const double keyWas = b.get(kKey);

        // the owner's edit, and the bake for it
        REQUIRE(b.set(kField, was + 0.5));
        const std::uint64_t editStep = b.undoStep();
        REQUIRE(editStep != 0);
        REQUIRE(rig.settle());
        const double keyEdited = b.get(kKey);
        REQUIRE(keyEdited != keyWas);                         // the bake wrote its tables for the edit
        CHECK(b.undoStep() == editStep);                      // an apply moves no step: the card keeps its Undo
        CHECK(b.get(kField) == was + 0.5);

        // Undo once: the edit goes, the redo holds it
        REQUIRE(b.undo());
        CHECK(b.get(kField) == was);
        CHECK(b.canRedo());
        REQUIRE(rig.settle());                                // the bake writes again, for the build as it now is
        CHECK(b.get(kField) == was);                          // still undone
        CHECK(b.canRedo());                                   // the bake's write kept the redo
        CHECK(b.get(kKey) == keyWas);
        // (clean here is B's bake-clean rule, b-bake-clean.patch, which lands after this: its own case checks it)

        // Redo: the edit is back, and its bake
        REQUIRE(b.redo());
        CHECK(b.get(kField) == was + 0.5);
        REQUIRE(rig.settle());
        CHECK(b.get(kField) == was + 0.5);
        CHECK(b.get(kKey) == keyEdited);
        CHECK(b.undoStep() == editStep);

        // after that apply, Undo still takes back the edit
        REQUIRE(b.undo());
        CHECK(b.get(kField) == was);
        REQUIRE(rig.settle());
        CHECK(b.get(kField) == was);

        // and no trap below it: pressing on ends (each press the owner's or the open's step, never a bake's)
        int presses = 0;
        while (b.undo() && presses < 10)
        {
            ++presses;
            REQUIRE(rig.settle());
        }
        CHECK(presses < 10);
        CHECK_FALSE(b.canUndo());
    }
}

// Quick (the lead, 18 Dec: the whole walk took 36 s, over a default case's 30 s): one edit, its bake, one Undo. A bake's
// write taken for an undo step fails here as in the whole walk (the bake's step moves undoStep, and the Undo takes back
// the tables, not the edit). The whole walk (the bake again after the Undo, the Redo, no trap below) is nightly.
TEST_CASE("GARAGE: the owner's Undo past a bake takes back the edit (one edit, its bake, one Undo)", "[app][garage][bake][undo]")
{
    Rig rig;
    REQUIRE(rig.settle());
    Build& b = rig.build();
    const double was = b.get(kField);
    const double keyWas = b.get(kKey);
    REQUIRE(b.set(kField, was + 0.5));
    const std::uint64_t editStep = b.undoStep();
    REQUIRE(editStep != 0);
    REQUIRE(rig.settle());
    REQUIRE(b.get(kKey) != keyWas);                       // the bake wrote its tables for the edit
    CHECK(b.undoStep() == editStep);                      // an apply moves no step: the card keeps its Undo
    REQUIRE(b.undo());
    CHECK(b.get(kField) == was);                          // the edit goes
    CHECK(b.canRedo());                                   // the redo holds it
}

TEST_CASE("GARAGE: the owner's Undo past a bake: the edit, not the bake's tables", "[app][garage][bake][undo][nightly]")
{
    case0(false);
}

TEST_CASE("the pilot (GARAGE as a View): GARAGE: the owner's Undo past a bake: the edit, not the bake's tables", "[app][garage][bake][undo][pilot][nightly]")
{
    case0(true);
}
