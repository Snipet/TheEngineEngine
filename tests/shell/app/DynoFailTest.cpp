// tests/shell/app/DynoFailTest.cpp: a run that fails, through the source the application gives the frame (LateDyno, which
// stands before ServiceDyno while the engine compiles): the page ends it and says why. build.dyno.fails has the rest, on
// ServiceDyno itself, and passed with LateDyno saying nothing of a failure (VER-E, 24 Dec).
#include "FrameSources.h"
#include "player/SimAdapter.h"
#define TEE_REGISTER_SHARED_SIM   // (the one of this program)
#include "../support/SharedSim.h"

#include "app/AppFrame.h"
#include "kit/bind/host/BuildDoc.h"
#include "views/dyno/Dyno.h"
#include "tee/Dyno.h"

#include <funkgui/panel/HeadlessHost.h>

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <memory>
#include <string>
#include <thread>

using namespace tee;

namespace
{
    struct NoTelemetry final : TelemetrySource
    {
        int findValue(std::string_view) const override { return -1; }
        double value(int) const override { return 0.0; }
        float outputPeak() const override { return 0.0f; }
    };
}

TEST_CASE("app: a dyno run that fails ends in the application's own dyno, and DYNO says why", "[app][dyno]")
{
    std::string errors;
    const std::unique_ptr<player::SimAdapter> sim = test::sharedAdapter(errors);
    INFO(errors);
    REQUIRE(sim != nullptr);
    DynoPlan refused;
    refused.fields = { "not.there" };              // (the host's runner refuses it, with an error and no curve)
    app::LateDyno dyno(*sim, refused);
    CHECK(dyno.runError().empty());                // nothing made yet, nothing failed
    ui::BuildDoc doc(sim->build());
    ui::Units units;
    NoTelemetry telemetry;
    ui::AppFrame frame(doc, units, telemetry, ui::buildServices(sim->build(), {}, {}, {}), &dyno, nullptr, ui::defaultSlots(),
                       1280, 800);
    funkgui::HeadlessHost host(frame, 0, 1.0f);
    frame.show(frame.find("dyno"));
    host.tick(5);
    ui::Workspace& page = frame.workspace(frame.find("dyno"));
    const funkgui::Rect start = ui::dynoControl(page, "start");
    REQUIRE_FALSE(start.isEmpty());
    host.click(start.centreX(), start.centreY());
    REQUIRE(dyno.running());
    for (int i = 0; i < 2000 && dyno.running(); ++i)
    {
        host.tick(1);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    REQUIRE_FALSE(dyno.running());
    host.tick(2);
    CHECK(dyno.runError().find("not.there") != std::string::npos);
    const std::string said = ui::dynoMessage(page);
    INFO(said);
    CHECK(said.rfind("Engine 1 gave no curve: ", 0) == 0);
    CHECK(said.find("not.there") != std::string::npos);
}
