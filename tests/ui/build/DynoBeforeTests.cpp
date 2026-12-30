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

    // The predictor done and its last curve not yet taken (VER-S, 23 Dec: 22 of 62 Settled came so): nothing is busy,
    // the coarse curve is of this build, and the curve is not the build's yet. Fails with predictedCurrent() asking the
    // build's hash alone.
    BUILD_TEST(dynoCurrentTest, "build.dyno.current")
    {
        tee::PredictOptions few;
        few.coarse = 2;
        few.points = 8;       // six more speeds after the coarse curve: time to see it and stop
        few.threads = 1;
        few.from = 250.0;
        few.to = 400.0;
        tee::ui::ServiceDyno dyno(rig.sim, *rig.build, {}, few);
        const auto wait = [](const auto& done) {
            for (int i = 0; i < 60000 && !done(); ++i)
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            return done();
        };
        CHECK(!dyno.predictedCurrent());                     // none yet
        CHECK_MSG(wait([&] { dyno.tick(0.01f); return dyno.predictedFor() == rig.build->hash(); }), dyno.error());
        CHECK_MSG(!dyno.refined(), "the coarse curve was not seen by itself");
        CHECK(dyno.busy() && !dyno.predictedCurrent());
        CHECK(wait([&] { return !dyno.predictor().busy(); }));   // no tick meanwhile
        CHECK_MSG(!dyno.busy() && !dyno.predictedCurrent(), "current with the coarse curve in and the whole one waiting");
        dyno.tick(0.01f);
        CHECK(dyno.refined() && dyno.predictedCurrent());
        // an edit: not current at once, before any tick
        const int comp = rig.doc->find("engine.compression");
        rig.doc->set(comp, rig.doc->get(comp) - 1.0);
        CHECK(!dyno.busy() && !dyno.predictedCurrent());
        return 0;
    }
}
