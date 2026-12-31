// tests/ui/build/BakeTablesTests.cpp: what the bake says of the tables it made is said of those tables only
// (docs/handoffs/fp-stamps.md, rows 1 and 2; FP, 23 Dec). The service keeps the last bake it applied, whatever build is
// opened after it: TUNE said "N still knock", with its rings, and the status line "calibration checked", of a build
// opened with its own shipped tables. No bake is made here: its result waits in a cache of the case's own.
#include "BuildKit.h"

#include "app/host/HostSources.h"
#include "views/tune/Tune.h"

#include <chrono>
#include <fstream>
#include <limits>
#include <thread>

namespace
{
    namespace fs = std::filesystem;

    bool open(tee::Build& build, const char* name)
    {
        std::vector<std::string> warnings;
        std::string error;
        return build.loadFile(fs::path(TEE_UI_BUILDS_DIR) / "archetypes" / (std::string(name) + ".json"),
                              tee::BuildPart::Whole, warnings, error);
    }

    // The cam's and the spark's keys the build's own: nothing to bake. A shipped build's are so, but after a change under
    // sim/ only once that window's bake is in, and that is host.sim.bakes' to say, not a case's here.
    void current(tee::Build& b, const tee::Sim& sim)
    {
        b.set("ecu.maps.knockLimitAuto", 0.0);
        b.set("ecu.maps.camInKey", static_cast<double>(tee::intakeCamKey(b, sim)));
        b.set("ecu.maps.knockLimitKey", static_cast<double>(tee::knockLimitKey(b, sim)));
    }

    // The bake's cache with one spark table in it for `build` (its own values), every one of its first 3 x 2 cells still
    // knocking: under `key`, or (key 1: no program's) as one baked for these fields under another program, to check.
    fs::path cacheWith(const tee::Build& build, std::int64_t key, std::int64_t fieldsKey, const char* folder)
    {
        const fs::path dir = fs::path(TEE_UI_OUT_DIR) / "bake-tables" / folder;
        std::error_code ec;
        fs::remove_all(dir, ec);
        fs::create_directories(dir);
        std::ofstream out(dir / ("spark-" + std::to_string(key) + ".json"), std::ios::binary);
        out.precision(std::numeric_limits<double>::max_digits10);
        out << R"({"format":"tee-bake-cache","key":)" << key << R"(,"fields":[["ecu.maps.knockLimit",[)";
        const std::vector<double>& table = build.values(build.fieldOf("ecu.maps.knockLimit"));
        for (std::size_t i = 0; i < table.size(); ++i)
            out << (i > 0 ? "," : "") << table[i];
        out << R"(]],["ecu.maps.knockLimitAuto",[0]],["ecu.maps.knockLimitKey",[)" << key
            << R"(]]],"stillKnocking":[[true,true],[true,true],[true,true]],"fieldsKey":)" << fieldsKey
            << R"(,"check":{"speeds":[300],"torque":[300],"retard":[0],"valid":[true]}})";
        return dir;
    }

    BUILD_TEST(bakeCellsTest, "build.bake.cells")
    {
        // a build with no cam map and its compression moved: its spark table is the cache's
        CHECK(open(*rig.build, "small-block-57-carb"));
        CHECK(rig.build->set("engine.compression", rig.build->get("engine.compression") - 0.5));
        tee::Build aside = *rig.build;
        aside.set("ecu.maps.knockLimitAuto", 1.0);
        tee::CalibrationBakeOptions options;
        options.debounceSeconds = 0.0;
        options.cacheDirectory = cacheWith(*rig.build, tee::knockLimitKey(aside, *rig.sim), tee::knockLimitFieldsKey(aside), "cells");
        tee::ui::ServiceBake bake(rig.sim, *rig.build, options);
        tee::ui::FrameServices services = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
        services.sparkMap = [&bake] { return bake.state(); };
        services.bakeStatus = [&bake] { return bake.status(); };
        services.stillKnocking = [&bake] { return bake.stillKnocking(); };
        tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services, nullptr, nullptr, tee::ui::defaultSlots(), 1280, 800);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        frame.show(frame.find("tune"));
        tee::ui::Workspace& tune = frame.workspace(frame.find("tune"));
        tee::ui::tuneChoose(tune, 7);   // the knock limit's map
        const auto says = [&] {         // "6 still knock" of TUNE's words over the map
            const std::string words = tee::ui::tuneBakeWords(tune);
            const auto at = words.find(" still knock");
            return at == std::string::npos ? std::string() : words.substr(words.rfind("; ", at) + 2);
        };
        const auto until = [&](const std::string& state) {
            for (int i = 0; i < 6000 && bake.state() != state; ++i)
            {
                bake.tick();
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
            host.tick(3);
            return bake.state() == state;
        };
        CHECK_MSG(until("baked"), bake.state() + " " + bake.error());
        CHECK(bake.stillKnockingCells() == 6);
        CHECK_MSG(says() == "6 still knock", "TUNE over the build baked: '" + says() + "'");

        // another build opened, its shipped table current: nothing is baked, and nothing is said of it
        const tee::Build baked = *rig.build;
        CHECK(open(*rig.build, "big-block-74-pushrod-v8"));
        current(*rig.build, *rig.sim);
        bake.tick();
        host.tick(3);
        CHECK(bake.state() == "baked");
        CHECK_MSG(bake.stillKnockingCells() == 0 && bake.stillKnocking().empty(), "another build's cells");
        CHECK_MSG(says().empty(), "TUNE over a build nothing was baked for: '" + says() + "'");

        // the first again, with the table made for it: its cells are its own
        std::vector<std::string> warnings;
        std::string error;
        CHECK(rig.build->load(baked.save(), tee::BuildPart::Whole, warnings, error));
        bake.tick();
        host.tick(3);
        CHECK(bake.stillKnockingCells() == 6 && says() == "6 still knock");
        // saved, and the application started again on the file: a service that has baked nothing, and the same cells
        const fs::path file = fs::path(TEE_UI_OUT_DIR) / "bake-tables" / "saved.json";
        CHECK_MSG(rig.build->saveFile(file, tee::BuildPart::Whole, error), error);
        {
            tee::Build again(rig.sim->fields());
            CHECK_MSG(again.loadFile(file, tee::BuildPart::Whole, warnings, error), error);
            tee::ui::ServiceBake started(rig.sim, again, options);
            started.tick();
            CHECK(started.state() == "baked");
            CHECK_MSG(started.stillKnockingCells() == 6, "after a restart: " + std::to_string(started.stillKnockingCells()));
        }
        // more tables than are kept (the last thirty-two), one after another as bakes make them: TUNE reads the open build's
        {
            const int key = rig.build->fieldOf("ecu.maps.knockLimitKey");
            for (int k = 1; k <= 40; ++k)
            {
                CHECK(rig.build->setValuesOutside(key, { static_cast<double>(k) }));
                rig.build->rememberKnocking({ { true, k % 2 == 0 } });
                host.tick(1);
                CHECK_MSG(says() == (k % 2 == 0 ? "2 still knock" : "1 still knock"),
                          "after " + std::to_string(k) + " tables: '" + says() + "'");
            }
            CHECK(rig.build->load(baked.save(), tee::BuildPart::Whole, warnings, error));   // (its file has its own)
            host.tick(1);
            CHECK(bake.stillKnockingCells() == 6 && says() == "6 still knock");
        }
        // its table set by hand: not the table the bake measured
        std::vector<double> table = rig.build->values(rig.build->fieldOf("ecu.maps.knockLimit"));
        table.back() += 1.0;
        CHECK(rig.build->setValues(rig.build->fieldOf("ecu.maps.knockLimit"), table));
        CHECK(bake.stillKnockingCells() == 0);
        return 0;
    }

    BUILD_TEST(bakeCheckedTest, "build.bake.checked")
    {
        CHECK(open(*rig.build, "small-block-57-carb"));
        CHECK(rig.build->set("engine.compression", rig.build->get("engine.compression") - 0.5));
        tee::Build aside = *rig.build;
        aside.set("ecu.maps.knockLimitAuto", 1.0);
        tee::CalibrationBakeOptions options;
        options.debounceSeconds = 0.0;
        options.checkTorque = options.checkRetard = 1.0e6;   // any reading agrees: the check is not what is tried here
        options.cacheDirectory = cacheWith(*rig.build, 1, tee::knockLimitFieldsKey(aside), "checked");
        tee::ui::ServiceBake bake(rig.sim, *rig.build, options);
        for (int i = 0; i < 12000 && bake.state() != "calibration checked" && bake.state() != "bake failed"; ++i)
        {
            bake.tick();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        CHECK_MSG(bake.state() == "calibration checked", bake.state() + " " + bake.error());
        CHECK(bake.status().phase == tee::ui::BakeStatus::Phase::checked);
        const tee::Build baked = *rig.build;
        CHECK(open(*rig.build, "big-block-74-pushrod-v8"));
        current(*rig.build, *rig.sim);
        bake.tick();
        CHECK_MSG(bake.state() == "baked", "of a build nobody checked: " + bake.state());
        CHECK(bake.status().phase == tee::ui::BakeStatus::Phase::baked);
        std::vector<std::string> warnings;
        std::string error;
        CHECK(rig.build->load(baked.save(), tee::BuildPart::Whole, warnings, error));
        bake.tick();
        CHECK(bake.state() == "calibration checked");
        return 0;
    }

    // A bake asked at QUALITY Economy, NIGHTLY (two compiles): while the full-rate engine it measures on is made, the status
    // is "preparing" and working, then the first stage; never at the full rate.
    BUILD_TEST(bakePreparingTest, "build.bake.preparing.pictures")
    {
        tee::Sim::Options at48;
        at48.defines[std::string(tee::kEngineRateDefine) + "48000"] = "1";
        std::string errors;
        const auto economy = tee::Sim::compile(TEE_UI_SIM_DIR, at48, errors);
        CHECK_MSG(economy != nullptr, errors);
        if (economy == nullptr)
            return 1;
        for (const auto& sim : { economy, rig.sim })
        {
            tee::Build b(sim->fields());
            CHECK(open(b, "economy-four-15"));
            CHECK(b.set("engine.compression", b.get("engine.compression") + 0.1));
            tee::CalibrationBakeOptions options;
            options.debounceSeconds = 0.05;
            tee::ui::ServiceBake bake(sim, b, options);
            bool preparing = false;
            tee::ui::BakeStatus s;
            for (int i = 0; i < 6000 && s.stage.empty() && s.phase != tee::ui::BakeStatus::Phase::failed; ++i)
            {
                bake.tick();
                s = bake.status();
                if (s.phase == tee::ui::BakeStatus::Phase::preparing)
                {
                    preparing = true;
                    CHECK(s.working() && tee::ui::bakeLine(s) == "Preparing to bake");
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            CHECK_MSG(preparing == (sim == economy), sim == economy ? "Economy: never said" : "said at the full rate");
            CHECK_MSG(s.phase == tee::ui::BakeStatus::Phase::baking && !s.stage.empty(), tee::ui::bakeLine(s));
        }
        return 0;
    }
}
