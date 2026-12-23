// tests/ui/build/DynoFailTests.cpp: a dyno run that fails ends (FP, 23 Dec: docs/handoffs/fp-stamps.md, "Found beside
// it"). The runner's error was read by nobody: DYNO said RUN IN PROGRESS and started no other until Stop was pressed.
#include "BuildKit.h"

#include "app/host/HostSources.h"
#include "views/dyno/Dyno.h"

#include <chrono>
#include <thread>

namespace
{
    BUILD_TEST(dynoFailTest, "build.dyno.fails")
    {
        // a run asked for a value the program has not: the host's runner refuses it, as it does an engine that trips
        // the host's guard, with an error and no curve
        tee::DynoPlan refused;
        refused.fields = { "not.there" };
        tee::ui::ServiceDyno dyno(rig.sim, *rig.build, refused);
        tee::ui::FrameServices services = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
        tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services, &dyno, nullptr, tee::ui::defaultSlots(), 1280, 800);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        const int d = frame.find("dyno");
        CHECK(d >= 0);
        if (d < 0)
            return 0;
        frame.show(d);
        host.tick(5);
        tee::ui::Workspace& page = frame.workspace(d);
        // twice: a failed run leaves the page ready for the next, which says its own
        for (int k = 0; k < 2; ++k)
        {
            const funkgui::Rect start = tee::ui::dynoControl(page, "start");
            host.click(start.centreX(), start.centreY());
            CHECK_MSG(dyno.running(), "run " + std::to_string(k + 1) + " did not start");
            CHECK(dyno.runError().empty());
            for (int i = 0; i < 2000 && dyno.running(); ++i)
            {
                host.tick(1);
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            CHECK_MSG(!dyno.running(), "run " + std::to_string(k + 1) + ", which failed, is still running");
            CHECK_MSG(dyno.runError().find("not.there") != std::string::npos, dyno.runError());
            host.tick(2);
            CHECK(dyno.runCount() == 0);
            const std::string said = tee::ui::dynoMessage(page);
            CHECK_MSG(said.rfind("Engine 1 gave no curve: ", 0) == 0 && said.find("not.there") != std::string::npos, said);
            if (dyno.running())
                return 0;
        }
        // stopped by hand: nothing failed
        const funkgui::Rect start = tee::ui::dynoControl(page, "start");
        host.click(start.centreX(), start.centreY());
        dyno.stopRun();
        host.tick(2);
        CHECK(!dyno.running() && dyno.runError().empty());
        return 0;
    }
}
