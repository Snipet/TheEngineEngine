// tests/ui/build/DynoOneRunTests.cpp: the dyno makes one run at a time (docs/handoffs/fp-stamps.md; FP, 24 Dec). DYNO's page
// asks for none over another; a source asked for one all the same gave the first run's curve the second's name.
#include "BuildKit.h"

#include "app/host/HostSources.h"

#include <chrono>
#include <cmath>
#include <thread>

namespace
{
    BUILD_TEST(dynoOneRunTest, "build.dyno.one")
    {
        tee::PredictOptions few;
        few.coarse = few.points = 2;
        tee::ui::ServiceDyno dyno(rig.sim, *rig.build, {}, few);
        tee::ui::DynoRequest slow, quick;
        quick.steps = { 300.0 };
        quick.dwell = 0.2;
        quick.settleExhaust = false;
        quick.name = "300";
        slow = quick;
        slow.steps = { 400.0 };
        slow.name = "400";
        const auto landed = [&] {
            for (int i = 0; i < 6000 && dyno.running(); ++i)
            {
                dyno.tick(0.01f);
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            return !dyno.running();
        };
        CHECK(dyno.startRun(quick) && landed() && dyno.runCount() == 1);
        CHECK(dyno.startRun(slow));
        // the first again, at hand in the cache, over the one being made: not taken
        quick.name = "300 again";
        CHECK_MSG(!dyno.startRun(quick), "a run started over another");
        CHECK(landed() && dyno.runCount() == 2);
        CHECK(dyno.startRun(quick) && dyno.runCount() == 3);
        const double at[] = { 300.0, 400.0, 300.0 };
        const char* const names[] = { "300", "400", "300 again" };
        for (int i = 0; i < 3 && i < dyno.runCount(); ++i)
            CHECK_MSG(dyno.run(i).name == names[i] && !dyno.run(i).empty() && std::fabs(dyno.run(i).speed.front() - at[i]) < 20.0,
                      "run " + std::to_string(i) + " is \"" + dyno.run(i).name + "\"");
        return 0;
    }
}
