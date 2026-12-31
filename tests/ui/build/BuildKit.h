// tests/ui/build/BuildKit.h: what tee-ui-build-tests' tests share (the real simulator under the frame, in the root's
// build only). A test file tests/ui/build/<Name>Tests.cpp (or tests/ui/BuildTests.cpp) defines tests with
//
//     BUILD_TEST(myIdent, "build.mything") { ... CHECK(...); return 0; }     // int myIdent(Rig& rig)
//
// and CMake reads the names, so a package adds one without editing a CMake file. They run as one CTest test, ui.build
// (sim/ compiled once: the Rig keeps the program and is reset to a fresh Build, BuildDoc and frame before each case;
// each case's name and "ok" or "FAILED" in the log); `tee-ui-build-tests build.mything` runs one alone, and the nightly
// ui.build.reverse runs them all in reverse order, so a case that leans on another's leftovers shows.
#pragma once

#include "Frames.h"
#include "GestureWatch.h"
#include "HostKeys.h"
#include "Picture.h"

#include "app/AppFrame.h"
#include "app/host/PlayedCar.h"
#include "kit/bind/Binding.h"
#include "kit/bind/host/BuildDoc.h"

#include "tee/Build.h"
#include "tee/Sim.h"

#include <funkgui/panel/HeadlessHost.h>

#include <cstdio>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace tee::test::build
{
    int& fails();
    void failAt(const char* file, int line, const std::string& what);

    // Where the cases' files go: out/ui; for the reverse run a folder of its own, empty at its start (BuildTests.cpp's main).
    std::filesystem::path& outDir();

    struct NoTelemetry final : tee::TelemetrySource
    {
        int findValue(std::string_view) const override { return -1; }
        double value(int) const override { return 0.0; }
        float outputPeak() const override { return 0.0f; }
    };

    struct Rig
    {
        std::shared_ptr<tee::Sim> sim;
        std::unique_ptr<tee::Build> build;
        std::unique_ptr<tee::ui::BuildDoc> doc;
        tee::ui::Units units;
        NoTelemetry telemetry;
        std::filesystem::path user = outDir() / "builds";
        std::unique_ptr<tee::ui::AppFrame> frame;
        // No script leaves a gesture open (GestureWatch.h): the runner calls its finish() after each case.
        std::unique_ptr<tee::test::GestureWatch> watch;
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::ui::ServiceCar car{ tee::ui::ServiceCar::Answers::waited };

        // The build's services as the application gives them to its frame: CAR's chart asks this simulator for the car it plays.
        tee::ui::FrameServices servicesOf(tee::Build& of)
        {
            tee::ui::FrameServices s = tee::ui::buildServices(of, TEE_UI_BUILDS_DIR, user, {});
            s.playedCar = [this, &of]() -> const tee::ui::PlayedCar& { return car.of(sim, of); };
            return s;
        }

        // sim/ compiled once for the run (the costly part: about 6.6 CPU-s), then reset() before each case.
        bool open()
        {
            std::string errors;
            sim = tee::Sim::compile(TEE_UI_SIM_DIR, tee::Sim::Options{}, errors);
            if (sim == nullptr)
            {
                std::printf("  sim/ did not compile:\n%s\n", errors.c_str());
                return false;
            }
            reset();
            return true;
        }

        // A fresh Build, BuildDoc, frame and host over the kept program: each case starts as in a process of its own
        // (01-rules.md section 3: a kept rig is reset between cases; `tee-ui-build-tests --reverse` proves the order
        // does not matter).
        void reset()
        {
            host.reset();
            watch.reset();
            frame.reset();
            doc.reset();
            build.reset();
            units = tee::ui::Units{};
            build = std::make_unique<tee::Build>(sim->fields());
            build->name = "Test build";
            doc = std::make_unique<tee::ui::BuildDoc>(*build);
            frame = std::make_unique<tee::ui::AppFrame>(*doc, units, telemetry,
                                                        servicesOf(*build));
            watch = std::make_unique<tee::test::GestureWatch>(
                *frame, *doc, [](const std::string& why) { failAt(__FILE__, __LINE__, why); });
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 2.0f);
            host->tick(10);
        }
    };

    using Test = int (*)(Rig&);
    std::vector<std::pair<std::string, Test>>& tests();
    struct Add
    {
        Add(const char* name, Test t) { tests().emplace_back(name, t); }
    };
}

#define BUILD_CHECK_FAIL(what) ::tee::test::build::failAt(__FILE__, __LINE__, what)
#define CHECK(cond) do { if (!(cond)) BUILD_CHECK_FAIL(#cond); } while (false)
#define CHECK_MSG(cond, msg) do { if (!(cond)) BUILD_CHECK_FAIL(std::string(#cond) + ": " + (msg)); } while (false)
#define BUILD_TEST(ident, name)                                                                                        \
    static int ident(::tee::test::build::Rig& rig);                                                                    \
    static const ::tee::test::build::Add add_##ident(name, ident);                                                     \
    static int ident([[maybe_unused]] ::tee::test::build::Rig& rig)
