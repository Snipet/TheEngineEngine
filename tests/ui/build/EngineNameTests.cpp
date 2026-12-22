// tests/ui/build/EngineNameTests.cpp: which engine a build runs (ui/views/engine/EngineName.h).
//
//   ui.build.engine.named        shipped builds of every kind beside the running simulator: its cylinders or rotors, its
//                                chambers, its firings a turn, its litres, its name
//   ui.build.engine.named.every  every shipped build beside ENGINE's own reading of its document (EngineModel.h), which it
//                                works out by itself so as to need no document: no two may part; and the list's names
#include "build/BuildKit.h"

#include "views/engine/EngineModel.h"
#include "views/engine/EngineOf.h"

#include "tee/EnginePlayer.h"

#include <cmath>
#include <string>
#include <vector>

namespace
{
    using tee::test::build::Rig;
    namespace en = tee::ui::engine;

    bool load(Rig& rig, const std::string& file)
    {
        std::vector<std::string> warnings;
        std::string error;
        const bool ok = rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / file, tee::BuildPart::Whole, warnings, error);
        CHECK_MSG(ok, file + ": " + error);
        return ok;
    }

    BUILD_TEST(testEngineNamed, "build.engine.named")
    {
        std::string error;
        const std::unique_ptr<tee::EnginePlayer> player = tee::EnginePlayer::create(rig.sim, 48000.0, error);
        CHECK_MSG(player != nullptr, error);
        if (!player)
            return 0;
        const auto read = [&](const char* path) {
            double v = std::nan("");
            CHECK_MSG(player->read(path, v, error), std::string(path) + ": " + error);
            return v;
        };
        const struct
        {
            const char* file;
            const char* name;
            double litres;
        } cases[] = {
            { "v10.json", "V10", 6.21 },
            { "diesel-marine-v12.json", "V12", 26.93 },
            { "engines/v16-45.json", "V16", 5.76 },
            { "engines/w12.json", "W12", 5.76 },
            { "engines/rotary-3.json", "3 rotors", 8.64 },
            { "archetypes/rotary-twin-13.json", "Rotary", 1.308 },
            { "bike-supersport-600.json", "Inline 4", 0.5994 },        // listed as a Crossplane I4, and fires evenly
            { "engines/bike-triple.json", "Inline 3", 0.7655 },
            { "bike-cruiser.json", "V-twin 45", 0.0 },
            { "engines/two-stroke-triple.json", "Inline 3", 0.4988 },
            { "engines/two-stroke-road-twin.json", "Parallel twin", 0.2473 },   // on the Twin 270's place, and fires each 180
            { "engines/twin-180.json", "Parallel twin", 5.76 },
            { "engines/bike-boxer-twin.json", "Flat twin", 1.2542 },
            { "engines/bike-vtwin-90.json", "V-twin", 1.0996 },
            { "engines/vr6.json", "VR6", 5.76 },
            { "engines/inline-8.json", "Inline 8", 5.76 },
            { "combo/findings/x007-heavy-piston.json", "Single", 0.1675 },   // a geometry the simulator refuses: the dial's runs
        };
        for (const auto& c : cases)
        {
            if (!load(rig, c.file))
                continue;
            tee::EngineBuild b;
            std::string warnings;
            CHECK_MSG(tee::parseBuild(*player, rig.build->save(), "doc", b, error, warnings, false), error);
            player->reset();
            tee::applyBuild(*player, b);
            std::vector<float> l(256), r(256);
            for (int i = 0; i < 40; ++i)
                player->process(l.data(), r.data(), 256);
            const tee::EngineNamed e = en::engineOf(*rig.doc);
            const std::string at = std::string(c.file) + ": ";
            CHECK_MSG(e.name == c.name, at + e.name);
            CHECK_MSG(c.litres == 0.0 || std::fabs(e.litres * 1000.0 / c.litres - 1.0) < 0.002, at + std::to_string(e.litres * 1000.0) + " L");
            const double n = read("lay.n"), rotary = read("lay.rotary"), cycle = read("lay.cyc");
            CHECK_MSG(e.count == (rotary > 0.5 ? n / 3.0 : n) && e.rotary == (rotary > 0.5), at + std::to_string(e.count) + ", the simulator's " + std::to_string(n));
            CHECK_MSG(e.chambers == static_cast<int>(n), at + std::to_string(e.chambers) + " chambers");
            CHECK_MSG(std::fabs(e.firingsPerTurn - n * 360.0 / cycle) < 1e-6, at + std::to_string(e.firingsPerTurn) + " a turn, cycle " + std::to_string(cycle));
        }
        // a two-stroke is named by its own cylinders
        if (load(rig, "engines/two-stroke-triple.json"))
        {
            rig.doc->set(rig.doc->find("engine.tsCylinders"), 2.0);
            CHECK_MSG(en::engineOf(*rig.doc).name == "Parallel twin", en::engineOf(*rig.doc).name);
        }
        // the banks as they stand, however numbered: a 90-degree V4 on banks 0 and 2 is no in-line four, and an in-line
        // four stood on bank 1 is one
        if (load(rig, "engines/bike-i4-600.json"))
        {
            const auto set = [&](const std::string& path, double v) { rig.doc->set(rig.doc->find(path), v); };
            for (int c = 0; c < 4; ++c)
                set("engine.bank[" + std::to_string(c) + "]", 1.0);
            CHECK_MSG(en::engineOf(*rig.doc).name == "Inline 4", en::engineOf(*rig.doc).name);
            set("engine.bankAngle[0]", -45.0);
            set("engine.bankAngle[2]", 45.0);
            const double pin[4] = { 0, 270, 0, 270 }, turn[4] = { 0, 1, 1, 0 };   // even, each 180, the banks by turns
            for (int c = 0; c < 4; ++c)
            {
                const std::string i = "[" + std::to_string(c) + "]";
                set("engine.bank" + i, c % 2 == 0 ? 0.0 : 2.0);
                set("engine.pin" + i, pin[c]);
                set("engine.fireRev" + i, turn[c]);
            }
            const en::Layout own = en::layoutOf(*rig.doc, false);
            CHECK_MSG(own.ok && own.even(), own.intervalText() + " in " + own.orderText());
            CHECK_MSG(en::engineOf(*rig.doc).name == "V4", en::engineOf(*rig.doc).name);
            // and one that fires as the listed Flat 4 does (each bank twice running), at 90 degrees: a V all the same
            const double pins[4] = { 0, 90, 180, 270 }, turns[4] = { 0, 1, 1, 0 };
            for (int c = 0; c < 4; ++c)
            {
                set("engine.pin[" + std::to_string(c) + "]", pins[c]);
                set("engine.fireRev[" + std::to_string(c) + "]", turns[c]);
            }
            const en::Layout pairs = en::layoutOf(*rig.doc, false);
            CHECK_MSG(pairs.ok && pairs.even() && pairs.orderText() == "1-3-2-4", pairs.intervalText() + " in " + pairs.orderText());
            CHECK_MSG(en::engineOf(*rig.doc).name == "V4", en::engineOf(*rig.doc).name);
        }
        return 0;
    }

    BUILD_TEST(testEngineNamedEvery, "build.engine.named.every")
    {
        const int layout = rig.doc->find("engine.layout");
        const std::vector<std::string>& choices = rig.doc->info(layout).choices;
        CHECK(choices.size() == static_cast<std::size_t>(tee::engine_name::kListed));
        for (int k = 0; k < static_cast<int>(choices.size()); ++k)
            CHECK_MSG(choices[static_cast<std::size_t>(k)] == tee::engine_name::listed(k).name, choices[static_cast<std::size_t>(k)]);
        int builds = 0;
        for (const auto& entry : std::filesystem::recursive_directory_iterator(TEE_UI_BUILDS_DIR))
        {
            std::vector<std::string> warnings;
            std::string error;
            if (entry.path().extension() != ".json" || !rig.build->loadFile(entry.path(), tee::BuildPart::Whole, warnings, error))
                continue;
            ++builds;
            const std::string at = entry.path().filename().string() + ": ";
            const tee::EngineNamed e = en::engineOf(*rig.doc);
            const en::EngineSize size = en::sizeOf(*rig.doc);
            const bool two = en::twoStrokeRuns(*rig.doc);
            en::Layout runs = en::layoutOf(*rig.doc);
            if (!two && runs.custom && !runs.ok)
                runs = en::dialLayoutOf(*rig.doc);
            CHECK_MSG(e.count == size.count, at + std::to_string(e.count) + " of " + std::to_string(size.count));
            CHECK_MSG(std::fabs(e.litres / size.total - 1.0) < 1e-9, at + std::to_string(e.litres * 1000.0) + " L");
            CHECK_MSG(e.chambers == runs.n, at + std::to_string(e.chambers) + " chambers");
            CHECK_MSG(std::fabs(e.firingsPerTurn - runs.n * 360.0 / runs.cyc) < 1e-9, at + std::to_string(e.firingsPerTurn) + " a turn");
            CHECK_MSG(e.twoStroke == two && e.rotary == (runs.rotors > 0) && e.custom == (runs.custom || (two && en::layoutOf(*rig.doc, false).ok)), at + "its kind");
            CHECK_MSG(!e.name.empty() && (e.custom || e.name == runs.name), at + e.name);
        }
        CHECK_MSG(builds > 250, std::to_string(builds) + " builds");
        return 0;
    }
}
