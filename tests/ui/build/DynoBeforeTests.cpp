// tests/ui/build/DynoBeforeTests.cpp: the application's dyno (ServiceDyno) over the real simulator: the curve shown as
// "before" is the one from when a drag began (IE-1; ui/app/BeforeCurve.h, whose rule before.rule has in full).
#include "BuildKit.h"

#include "app/host/HostSources.h"

#include <chrono>
#include <thread>

namespace
{
    // The compression dragged, a pause long enough for its curve in the middle; let go; dragged again and taken back.
    BUILD_TEST(dynoBeforeTest, "build.dyno.before")
    {
        tee::PredictOptions few;   // three speeds are enough to tell the curves apart
        few.coarse = 2;
        few.points = 3;
        few.from = 250.0;
        few.to = 400.0;
        tee::ui::ServiceDyno dyno(rig.sim, *rig.build, {}, few);
        tee::ui::FieldDoc& doc = *rig.doc;
        const int comp = doc.find("engine.compression");
        CHECK(comp >= 0);
        const auto settled = [&] {   // the refined curve of the build as it now is, up to a minute
            for (int i = 0; i < 6000 && dyno.error().empty(); ++i)
            {
                dyno.tick(0.01f);
                if (dyno.refined() && dyno.predictedFor() == rig.build->hash())
                    return true;
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            return false;
        };
        const auto now = [&] { return dyno.predicted().torque; };
        const auto before = [&] { return dyno.before().torque; };
        CHECK_MSG(settled(), dyno.error());
        const std::vector<double> start = now();
        const double comp0 = doc.get(comp);
        CHECK(start.size() >= 2 && before().empty());

        doc.beginGesture();
        doc.set(comp, comp0 - 1.0);
        CHECK_MSG(settled(), dyno.error());
        const std::vector<double> paused = now();
        CHECK(paused != start && before() == start);
        doc.set(comp, comp0 - 2.0);
        CHECK_MSG(settled(), dyno.error());
        CHECK_MSG(before() == start, "a pause in the drag became the curve before it");
        doc.set(comp, comp0 - 2.5);
        doc.endGesture();
        CHECK_MSG(settled(), dyno.error());
        CHECK_MSG(before() == start, "after the release, not the curve from when the drag began");
        const std::vector<double> end = now();

        doc.beginGesture();
        doc.set(comp, comp0);
        CHECK_MSG(settled(), dyno.error());
        CHECK(before() == end);
        doc.abandonGesture();
        doc.endGesture();
        CHECK_MSG(settled(), dyno.error());
        CHECK_MSG(now() == end && before() == start, "taken back, the two curves are not the ones there were");
        return 0;
    }
}
