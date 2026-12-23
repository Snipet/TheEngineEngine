// tests/ui/build/EngineListenTests.cpp: what a size written into a running engine sounds like (package IE-3; the lead's rule of
// 22 Dec 20:46, after a bore's change clicked near full scale for three samples). The listener, its meters and its moments are
// Listen.h's.
//
//   ui.build.enginenightly.listen   nightly: the bore, the stroke, the rod and the compression taken by hand on the pilot's
//                                   drawing, and the bore written at once as a typed number is, the engine idling: heard,
//                                   and no click, tick or thump that the same engine left alone has not
//
// Inside CTest's ui.build.enginenightly. By hand: tee-ui-build-tests build.enginenightly.listen
#include "build/Listen.h"

#include "kit/handles/Handles.h"
#include "views/engine/EngineWorkspace.h"

namespace
{
    using namespace tee::test;
    using listen::Hand;

    // Which handle, and how far: `px` in the direction of the handle's own axis, or, at 0, so far on the drawing as `by` is.
    Hand drag(const char* name, int handle, const char* field, double by, float px, double least, bool once)
    {
        const bool across = handle == 0;               // the bore's wall goes to the right, the others down
        Hand h{ name, field, least, {}, {}, 30, 0.0, once };
        h.grip = [handle](const tee::ui::Workspace& stage) {
            const funkgui::Rect g = tee::ui::engineHandles(stage)->gripRect(handle);
            return funkgui::Point{ g.centreX(), g.centreY() };
        };
        h.way = [across, by, px](const tee::ui::Workspace& stage) {
            // (the bore's two walls share its change)
            const float way = px != 0.0f ? px : static_cast<float>(by * tee::ui::engineSection(stage).scale * (across ? 0.5 : 1.0));
            return across ? funkgui::Point{ way, 0.0f } : funkgui::Point{ 0.0f, way };
        };
        return h;
    }

    // Fails under: a part of the engine's size set in one step while it runs (the exhaust's pipes, on 22 Dec: 0.62 for three
    // samples over an idle of 0.03, half a second after a bore was written); a size that stops the engine or shakes its idle;
    // a hand the engine does not hear; a lasting step of 0.0005 at the first write; one bump of 2 ms and 0.001 at the first write alone; a bump of 2 ms, or one sample of 0.007, or a click in
    // the right ear alone, at each write. Not under a smaller sample at each write (see the bound of a tick), nor under one bump of
    // 0.006 at a later write of a drag (one of 0.02 fails).
    BUILD_TEST(engineListenTest, "build.enginenightly.listen")
    {
        Hand typed{ "the bore written at once", "engine.bore", 0.0094, {}, {}, 30, 0.0095, false };
        const std::vector<Hand> hands = { drag("the bore dragged", 0, "engine.bore", 0.0095, 0.0f, 0.0080, false),
                                          typed,
                                          drag("the stroke dragged", 1, "engine.stroke", 0.0100, 0.0f, 0.0085, false),
                                          drag("the rod dragged", 2, "engine.rodLength", 0.0300, 0.0f, 0.0255, true),
                                          drag("the compression dragged", 3, "engine.compression", 0.0, 9.0f, 0.6, true) };
        const char *roadster = "archetypes/twin-cam-roadster-18.json", *first = "first.json";
        // (of seventeen moments, 0 to 130 ms on, the first and the two worst; there, the bore and the stroke)
        const std::vector<listen::Turn> turns = { { roadster, 0 }, { roadster, 1040 }, { roadster, 5040 }, { first, 0 }, { first, 1040 }, { first, 5040 } };
        listen::Bounds bounds{};
        // A tick is a corner out of proportion to the sound it is in, which is what an ear picks out. THE BOUND IS TO COME DOWN
        // to VALVES' the day the pipes go smoothly (ie3-listen-bound): what their glide leaves, half a second after a bore, is
        // 0.0061 on the roadster and 0.0056 on first.json at the worst of seventeen moments of the beat, 0.195 and 0.146 of the
        // idle's loudest sample. So 0.3 of it: once and a half the worst. (A bound of 0.1 stood on one moment, where first.json's
        // is 0.0028, and nine moments of twelve failed it with nothing wrong: VER-G's find.) The click it is for is 0.053 to 0.81.
        bounds.tick = 0.0;
        bounds.tickOfPeak = 0.3;
        // (a bump 2 ms long, as loud as the idle, reads 4.6 and 6.5 times the idle's own)
        bounds.thump = 1.7;
        // Of 56 moments over a cycle nothing has reached the sound in the first 10 ms at any (0.10 of the idle's own tick at
        // the most, 0.00 of its thump); by 50 ms a cylinder has fired with the new size (1.21 and 0.82). So one window that is
        // tight and one with room. (The whole sound's thump hears one bump of 0.02 and not one of 0.006.)
        bounds.begun = { { 10, 0.3, 0.1 }, { 50, 1.8, 1.25 } };
        bounds.silent = 96;            // (of 75 moments over a cycle a write is heard after 191 samples at the soonest: it has to travel to the tail)
        listen::play(rig, { tee::ui::makeEnginePilotWorkspace }, hands, turns, bounds);
        return 0;
    }
}
