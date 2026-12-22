// tests/ui/build/CylinderCountTests.cpp: SCOPE, TUNE and the engine brake's lamp count the cylinders of the engine that
// runs, on the real Spec (whose engine.cylinders is a custom engine's alone, and 8 in every other build).
//
//   ui.build.cylinders.scope   SCOPE's cylinders, firing frequency and knock figures
//   ui.build.cylinders.tune    a knock bar for each cylinder (a rotary's face), and no more
//   ui.build.cylinders.brake   the engine brake's lamp at the cylinders the simulator brakes on at Low, Medium and High
#include "build/BuildKit.h"

#include "app/Cockpit.h"
#include "app/Demo.h"
#include "views/scope/ScopeWorkspace.h"
#include "views/tune/Tune.h"

#include <funkgui/canvas/Fingerprint.h>

#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace
{
    using tee::test::build::Rig;

    // A page over the rig's real document, its telemetry held where a case sets it.
    struct Page
    {
        tee::ui::DemoEngine engine;
        tee::ui::Selection selection;
        tee::AppServices app;
        tee::ui::WorkspaceContext ctx;
        explicit Page(Rig& rig) : engine(rig.doc.get(), false), ctx{ *rig.doc, engine, engine, engine, rig.units, selection, app }
        {
            engine.setTime(4.6);
            engine.hold(true);
            engine.set("engine.state", 2.0);   // running
        }
    };

    bool load(Rig& rig, const std::string& file)
    {
        std::vector<std::string> warnings;
        std::string error;
        const bool ok = rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, warnings, error);
        CHECK_MSG(ok, file + ": " + error);
        return ok;
    }

    // Listed engines whose files do not state a count, a listed eight, and custom engines; each one's cylinders
    // (rotors) as the simulator runs it (lay.n; a rotary's ports), and its firings a turn (tel.engine.firing over the speed).
    struct Engine
    {
        const char* file;
        int cylinders;
        double firings;   // a turn
        int chambers;     // as the simulator numbers them, knock by knock (tel.engine.cylinders): a rotary's faces
    };
    constexpr Engine kEngines[] = {
        { "v10.json", 10, 5.0, 10 },          { "diesel-marine-v12.json", 12, 6.0, 12 }, { "truck-15l-six.json", 6, 3.0, 6 },
        { "boost/turbo-four.json", 4, 2.0, 4 }, { "v8.json", 8, 4.0, 8 },              { "engines/v16-45.json", 16, 8.0, 16 },
        { "engines/bike-triple.json", 3, 1.5, 3 }, { "archetypes/rotary-twin-13.json", 2, 2.0, 6 },
        { "engines/rotary-3.json", 3, 3.0, 9 },  { "engines/two-stroke-triple.json", 3, 3.0, 3 },
    };

    BUILD_TEST(testCountScope, "build.cylinders.scope")
    {
        for (const Engine& e : kEngines)
        {
            if (!load(rig, e.file))
                continue;
            Page page(rig);
            const double turns = 50.0;   // a second: 3000 rpm
            page.engine.set("engine.speed", turns * 2.0 * 3.14159265358979);
            tee::ui::ScopeWorkspace ws(page.ctx);
            funkgui::HeadlessHost host(ws, 0, 1.0f);
            host.resize(900, 700);
            host.tick(4);
            CHECK_MSG(ws.facts().cylinders == e.cylinders, std::string(e.file) + ": " + std::to_string(ws.facts().cylinders) + " cylinders");
            CHECK_MSG(static_cast<int>(ws.facts().knockRetard.size()) == e.chambers, std::string(e.file) + ": " + std::to_string(ws.facts().knockRetard.size()) + " knock figures");
            CHECK_MSG(std::fabs(ws.facts().firingHz - e.firings * turns) < 0.5, std::string(e.file) + ": " + std::to_string(ws.facts().firingHz) + " Hz");
        }
        return 0;
    }

    BUILD_TEST(testCountTune, "build.cylinders.tune")
    {
        // what the page draws with one cylinder knocking (k from 0; -1: none)
        const auto drawn = [&](int k) {
            Page page(rig);
            for (int c = 0; c < 16; ++c)
                page.engine.set("ecu.knockByCylinder[" + std::to_string(c) + "]", c == k ? 3.0 : 0.0);
            const std::unique_ptr<tee::ui::Workspace> ws = tee::ui::makeTuneWorkspace(page.ctx);
            funkgui::HeadlessHost host(*ws, 0, 1.0f);
            host.resize(900, 700);
            ws->place({ 0.0f, 0.0f, 900.0f, 700.0f });
            host.tick(60);
            funkgui::FingerprintOptions all;
            all.excludeLive = false;
            return funkgui::fingerprint(TEE_DRAW(host), all).geometry;
        };
        for (const Engine& e : kEngines)
        {
            if (!load(rig, e.file))
                continue;
            const std::uint64_t quiet = drawn(-1);
            CHECK_MSG(drawn(e.chambers - 1) != quiet, std::string(e.file) + ": no bar for its last chamber");
            if (e.chambers < 16)
                CHECK_MSG(drawn(e.chambers) == quiet, std::string(e.file) + ": a bar past its last chamber");
        }
        return 0;
    }

    BUILD_TEST(testCountBrake, "build.cylinders.brake")
    {
        // braking cylinders at the switch's Low, Medium and High, read from the running simulator (tel.ecu.brakeCylinders)
        struct Truck
        {
            const char* file;
            double braking[3];
        };
        for (const Truck& t : { Truck{ "truck-15l-six.json", { 2, 4, 6 } }, { "diesel-v8-truck.json", { 3, 5, 8 } }, { "diesel-marine-v12.json", { 4, 8, 12 } },
                                Truck{ "archetypes/rotary-twin-13.json", { 2, 4, 6 } } })   // (by the rule, sim/combustion/heavy.fm: of its six faces)
        {
            if (!load(rig, t.file))
                continue;
            rig.doc->set(rig.doc->find("ecu.engineBrake"), 1.0);   // (the trucks have it; the rotary has none of its own)
            Page page(rig);
            for (int i = 0; i < 3; ++i)
            {
                page.engine.set("ecu.brakeCylinders", t.braking[i]);
                const std::string word = tee::ui::engineBrakeStageWord(tee::ui::engineBrakeState(page.ctx).stage);
                CHECK_MSG(word == tee::ui::engineBrakeStageWord(i + 1), std::string(t.file) + " braking on " + std::to_string(static_cast<int>(t.braking[i])) + ": " + word);
            }
        }
        return 0;
    }
}
