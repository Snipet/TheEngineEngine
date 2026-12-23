// tests/ui/build/ValvesListenTests.cpp: what a drag on VALVES sounds like in a running engine (package IE-C). The listener, its
// meters and its moments are Listen.h's.
//
//   ui.build.valvesnightly.listen   nightly: a lobe's top, the seat marks and the valves' rims taken by hand on the pilot's
//                                   stage, the engine idling: heard, and no click, tick or thump that the same engine left
//                                   alone has not
//
// By hand: tee-ui-build-tests build.valvesnightly.listen
#include "build/Listen.h"

#include "kit/handles/Handles.h"
#include "views/valves/ValvesWorkspace.h"

namespace
{
    using namespace tee::test;
    using listen::Hand;

    constexpr int kInRim = 18, kExRim = 19;            // in the stage's set: after the cams' three times six

    Hand drag(const char* name, int handle, float dx, float dy, const char* field, double least, bool once)
    {
        Hand h{ name, field, least, {}, {}, 60, 0.0, once };
        h.grip = [handle](const tee::ui::Workspace& stage) {
            const funkgui::Rect g = tee::ui::valvesHandles(stage)->gripRect(handle);
            return funkgui::Point{ g.centreX(), g.centreY() };
        };
        h.way = [dx, dy](const tee::ui::Workspace&) { return funkgui::Point{ dx, dy }; };
        return h;
    }

    // Fails under: a hand the engine does not hear; a lasting step of 0.0005 at the first write; the sound's stores emptied when a valve's size changes; a bump of 2 ms or a
    // single sample added at each write; one bump of 2 ms, 0.001 at the first write or 0.01 where the first new table sounds; a
    // bore written beside the drag before the pipes' glide (N1's n1-pipes-glide). Not under one bump of 0.006 a third of a second
    // on, where the two engines have parted (one of 0.02 fails), nor a cylinder taking a valve's new table while the valve is
    // open: at idle, some 1000 rpm, that makes no tick.
    BUILD_TEST(valvesListenTest, "build.valvesnightly.listen")
    {
        const std::vector<Hand> hands = { drag("the intake lobe's top, down and earlier", 0, -20.0f, 26.0f, "valve.inLift", -0.0005, true),
                                          drag("the intake's seat mark in, to its stop", 2, -90.0f, 0.0f, "valve.inDurSeat", -20.0, true),
                                          drag("the exhaust's seat mark out", 4, -18.0f, 0.0f, "valve.exDurSeat", 10.0, false),
                                          drag("the intakes' rim in", kInRim, -20.0f, 0.0f, "valve.dIn", -0.004, false),
                                          drag("the intakes' rim out", kInRim, 12.0f, 0.0f, "valve.dIn", 0.001, true),
                                          drag("the exhausts' rim in", kExRim, 14.0f, 0.0f, "valve.dEx", -0.003, true) };
        const char *roadster = "archetypes/twin-cam-roadster-18.json", *first = "first.json";
        // (the first moment, and of a whole cycle the two worst of each)
        const std::vector<listen::Turn> turns = { { roadster, 0 }, { roadster, 3680 }, { roadster, 5120 }, { first, 0 }, { first, 800 }, { first, 5120 } };
        listen::Bounds bounds{};
        // A tick: three times the idle's own, or, in an idle as smooth as first.json's (0.00014), a fiftieth of its loudest sample, 0.0008
        // there (the reviewer's figure: less than that is barely heard, if at all).
        bounds.tick = 3.0;
        bounds.tickOfPeak = 0.02;
        bounds.thump = 1.7;            // (a bump 2 ms long of a third of the idle's loudest, at each write, reads 1.9)
        // Next to nothing of a valve is in the sound for 10 ms, wherever in the cycle the hand goes down (0.02 of the idle's own tick at
        // the most of 75 moments over a cycle). By 50 ms the first cylinders have its new table (each takes it when its valves are
        // shut), and the drags read up to 1.11 and 0.77.
        bounds.begun = { { 10, 0.3, 0.1 }, { 50, 1.5, 1.0 } };
        bounds.silent = 96;            // (of 75 moments over a cycle a write is heard after 208 samples at the soonest: it has to travel to the tail)
        listen::play(rig, { tee::ui::makeValvesPilotWorkspace }, hands, turns, bounds);
        return 0;
    }
}
