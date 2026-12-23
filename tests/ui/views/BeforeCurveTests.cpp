// tests/ui/views/BeforeCurveTests.cpp: the predicted curve shown as "before" (IE-1; ui/app/BeforeCurve.h): for a drag,
// the one from when it began, whatever pauses it had. The rule alone, then through the frame's demo dyno with a
// MemoryDoc; build.dyno.before (tests/ui/build/DynoBeforeTests.cpp) has the application's own dyno.
#include "ViewKit.h"

#include "app/BeforeCurve.h"

namespace
{
    using namespace tee::test::views;

    tee::ui::DynoTrace curve(double torque)
    {
        tee::ui::DynoTrace t;
        t.speed = { 100.0, 200.0 };
        t.torque = { torque, torque };
        t.power = { 100.0 * torque, 200.0 * torque };
        return t;
    }
    double torqueOf(const tee::ui::DynoTrace& t) { return t.empty() ? 0.0 : t.torque[0]; }

    // The rule: builds are numbered, a build's curve has ten times its number for torque.
    VIEW_TEST(testBeforeRule, "before.rule")
    {
        tee::ui::BeforeCurve b;
        const auto torque = [&] { return torqueOf(b.before()); };
        const auto predict = [&](std::uint64_t build) {   // asked for and answered: coarse, then refined
            b.asked(build);
            b.arrived(curve(10.0 * static_cast<double>(build) + 1.0), false);
            b.arrived(curve(10.0 * static_cast<double>(build)), true);
        };
        b.watch(1, false);
        predict(1);
        CHECK(b.before().empty());                       // the first build: nothing before it
        // Edits outside a gesture: the refined curve of the build before each.
        b.watch(2, false);
        predict(2);
        CHECK(torque() == 10.0 && b.before().name == "before");
        b.watch(3, false);
        predict(3);
        CHECK(torque() == 20.0);

        // A drag with two pauses, each answered: "before" is build 3's from first to last, and after the release.
        b.watch(3, true);
        b.watch(4, true);
        predict(4);
        CHECK(torque() == 30.0);
        b.watch(5, true);
        predict(5);
        CHECK_MSG(torque() == 30.0, "a second pause moved the curve before the drag");
        b.watch(6, false);                               // the last move and the release within one frame
        predict(6);
        CHECK_MSG(torque() == 30.0, "the release moved the curve before the drag");
        // The next edit's "before" is where the drag ended, never a pause.
        b.watch(7, false);
        predict(7);
        CHECK(torque() == 60.0);

        // A drag let go just where it had paused: no new curve is asked for, and the pause is the build at rest.
        b.watch(8, true);
        predict(8);
        CHECK(torque() == 70.0);
        b.watch(8, false);
        CHECK(torque() == 70.0);
        b.watch(9, false);
        predict(9);
        CHECK_MSG(torque() == 80.0, "a drag let go at its pause is not the curve before the next edit");

        // A drag taken back after a pause (Escape): the "before" there was when it began, not the curve on itself.
        b.watch(10, true);
        predict(10);
        CHECK(torque() == 90.0);
        b.watch(9, true);
        predict(9);
        CHECK_MSG(torque() == 80.0, "after Escape, not the curve there was before the drag");
        b.watch(9, false);
        b.watch(11, false);
        predict(11);
        CHECK(torque() == 90.0);

        // The curve of the build at rest arrives when the hand has already moved: it is still the one before the drag.
        b.watch(12, false);
        b.asked(12);
        b.watch(13, true);
        b.arrived(curve(120.0), true);
        predict(13);
        CHECK_MSG(torque() == 120.0, "the resting build's curve, in during the drag, was not taken");
        return 0;
    }

    // Through the demo's dyno and a MemoryDoc, ticked as the frame ticks them: a drag of the compression with a pause of
    // a second in it, and Escape's taking back.
    VIEW_TEST(testBeforeDrag, "before.drag")
    {
        tee::ui::DemoRig rig;
        tee::ui::FieldDoc& doc = rig.doc;
        const int comp = doc.find("engine.compression");
        CHECK(comp >= 0);
        const auto run = [&](double seconds) {
            for (int i = 0; i < static_cast<int>(seconds * 60.0); ++i)
                rig.engine.tick(1.0f / 60.0f);
        };
        const auto peak = [&] { return rig.engine.predicted().peakTorque().value; };
        run(1.0);
        const double start = peak(), comp0 = doc.get(comp);
        const std::uint64_t asked = rig.engine.requests();
        doc.beginGesture();
        doc.set(comp, comp0 + 1.0);
        run(1.0);
        const double paused = peak();
        CHECK(paused != start && rig.engine.requests() == asked + 1);
        CHECK(rig.engine.before().peakTorque().value == start);
        doc.set(comp, comp0 + 2.0);
        run(1.0);
        CHECK(peak() != paused);
        CHECK_MSG(rig.engine.before().peakTorque().value == start, "a pause in the drag became the curve before it");
        doc.endGesture();
        run(1.0);
        CHECK(rig.engine.before().peakTorque().value == start && rig.engine.requests() == asked + 2);
        const double end = peak();
        doc.beginGesture();
        doc.set(comp, comp0 + 1.0);
        run(1.0);
        CHECK(rig.engine.before().peakTorque().value == end);
        doc.abandonGesture();
        doc.endGesture();
        run(1.0);
        CHECK(peak() == end);
        doc.set(comp, comp0);
        run(1.0);
        CHECK(rig.engine.before().peakTorque().value == end);
        return 0;
    }
}
