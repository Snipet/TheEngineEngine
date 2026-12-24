// tests/ui/build/ExhaustListenTests.cpp: what a pipe's size, dragged in the inspector beside EXHAUST or AIR, sounds like in a
// running engine (package IE-X; the listening rule of 22 Dec); and that the two stages, and the exhaust's pilot, write nothing
// themselves.
//
//   ui.build.exhaustnightly.listen   nightly: the primaries', the collectors', the main pipe's, the muffler's and the tail's sizes and the
//                                    intake runners', each moved for a second as a row's slider moves it, then written at once
//                                    as a typed number is, the engine idling. The listener is Listen.h, every stage's
//   ui.build.exhauststill            the hand dragged over the whole of each stage changes no field. A stage that gets handles
//                                    fails it, and is due a case that listens to them
//
// KNOWN TO TICK AND NOT HELD HERE, each to be added with its mend (the sharpest corner over the idle's own, dragged and typed;
// docs/handoffs/iex.md has the tables, and the three causes):
//   exhaust.tailLen, 0.40 to 0.70 m: 74 and 76 times on the roadster, 332 and 725 on first.json, 935 and 55 on the V8. A pipe's
//   wall filters come on in one sample where its loss passes half a dB (sim/exhaust/duct.fm, Duct::wall, wallOn);
//   exhaust.resLen, 0.40 to 0.80 m, a packed resonator fitted: 59 to 115 times. The order of that pipe's filtering turns in one
//   sample as its packing deepens (filtFirst: slots.fm, filterFirst).
// THE TAIL'S BORE is held here by the bounds below, and is not silent: on the fourth window's stack (N1's 2 s pipes and
// g-solve-open), typed 45 to 60 mm, over the engine left alone at the old bore, 75 starts in steps of 80: first.json median 2.91,
// worst 3.11, 22 of 75 starts at 3 or over; the twin-turbo V8 median 4.61, worst 5.81, every start over 3; the roadster 1.39, none;
// dragged, every engine under 1.9 (G). What is left is not the open end and not the wall's switch; the junction with the pipe
// before the tail, untested.
// The wall filters' switch also turns by itself as the gas warms: the three-cylinder 1.0 turbo and the kei 660 triple turbo click
// once on a cold start. Not held here either.
// The engines are ones whose idle is smooth enough to show a tick. A rough one is not: v12-65's own sharpest corner is 0.09, and
// the tail's length hides in it.
#include "build/Listen.h"

#include "app/Demo.h"
#include "views/air/AirWorkspace.h"
#include "views/exhaust/ExhaustWorkspace.h"

#include <algorithm>
#include <string>
#include <vector>

namespace
{
    using namespace tee::test;
    using namespace tee::test::build;

    // A row moved: a field (every cylinder's or side's of it), from what is stated at the start to where the hand leaves it.
    struct Row
    {
        const char* name;
        const char* field;                                // up to its "[": all `count` of the engine's
        int count;
        double from, to;
        bool everywhere = false;                          // typed at every moment, not at the engine's first alone
    };

    const Row kRows[] = { { "the primaries' bore out", "exhaust.primD", 16, 0.038, 0.048 },
                          { "the primaries' bore in", "exhaust.primD", 16, 0.038, 0.030 },
                          { "the primaries' length out", "exhaust.primLen", 16, 0.60, 0.85 },
                          { "the collectors' bore out", "exhaust.colD", 8, 0.050, 0.060 },
                          { "the collectors' length out", "exhaust.colLen", 8, 0.30, 0.45 },
                          { "the main pipe's bore out", "exhaust.mainD", 2, 0.050, 0.065, true },
                          { "the main pipe's length in", "exhaust.mainLen", 2, 1.6, 1.1 },
                          { "the muffler's length out", "exhaust.mufLen", 2, 0.40, 0.80, true },
                          { "the tail's bore out", "exhaust.tailD", 2, 0.045, 0.060, true },
                          { "the runners' bore out", "intake.runnerBore", 1, 0.040, 0.050, true },
                          { "the runners' length in", "intake.runnerLength", 1, 0.45, 0.30 } };

    std::string first(const Row& r) { return std::string(r.field) + (r.count > 1 ? "[0]" : ""); }

    void state(tee::ui::BuildDoc& doc, const Row& r, double v)
    {
        for (int k = 0; k < r.count; ++k)
        {
            const int i = doc.find(r.count > 1 ? std::string(r.field) + "[" + std::to_string(k) + "]" : std::string(r.field));
            CHECK_MSG(i >= 0, std::string(r.field) + " is no field of a build");
            doc.set(i, v);
        }
    }

    BUILD_TEST(exhaustListenTest, "build.exhaustnightly.listen")
    {
        // every size stated at the start, in every run alike: the hand moves one of them on
        listen::Stage bare;
        bare.prepare = [](tee::ui::BuildDoc& doc) {
            for (const Row& r : kRows)
                state(doc, r, r.from);
        };
        std::vector<std::string> fields;                  // (a hand keeps a pointer to its field's name)
        for (const Row& r : kRows)
            fields.push_back(first(r));
        std::vector<listen::Hand> hands;
        for (std::size_t i = 0; i < std::size(kRows); ++i)
            for (const int writes : { 60, 1 })
            {
                const Row& r = kRows[i];
                listen::Hand h;
                h.name = std::string(r.name) + (writes == 1 ? ", typed" : ", dragged");
                h.field = fields[i].c_str();
                h.least = 0.99 * (r.to - r.from);
                h.frames = writes;
                h.once = writes != 1 || !r.everywhere;
                h.write = [&r, writes](tee::ui::BuildDoc& doc, int step) { state(doc, r, r.from + (r.to - r.from) * std::min(step + 1, writes) / writes); };
                hands.push_back(h);
            }
        // THE BOUNDS, read on the simulator of sim/ tree 5a71fa80 (23 Dec): every row at 39 moments of a cycle (13 of mine, 26 of the
        // reviewer's between them), the runners' rows at all 75, 80 samples apart. A tick reaches 0.71 of its bound (the V8's main
        // pipe, its bore typed), a thump 0.80. The tail's row since then states a bore of 45 mm at the start of every run, another V8:
        // its runners' bore typed, 0.92 of the thump's bound at 5440 samples before, is 0.72 at the most over all 75 starts (the
        // reviewer's), and the tail's own row 0.70. Nothing is heard in the first 180 samples: a pipe's change takes that long to
        // reach the tail. The rows that go furthest are typed at every moment below, the engine's worst among them.
        // WHAT THE FIRST WRITE'S THUMP CAN HEAR. It is held in times of the idle's own thump, each engine to a bound of its own, for
        // what it reads there with nothing wrong, every row typed at all 75 starts, is 0.41 at the most on the roadster (2160, the
        // muffler's length), 0.43 on first.json (5600, the primaries' bore) and 0.78 on the V8 (3840, the main pipe's bore). A bump
        // at the write itself is refused whatever its size (`silent`). A half sine 2 ms long that comes 300 samples later is
        // red at every row played from 0.0025 high on first.json, 0.005 on the roadster and 0.01 on the V8; not at 0.0025 on the
        // roadster nor at 0.0075 on the V8, whose loudest sample at idle is 0.06: an eighth of that passes there.
        const struct { const char* file; std::vector<int> moments; double begunThump; } engines[] = {
            { "archetypes/twin-cam-roadster-18.json", { 2160, 960, 0 }, 0.5 },
            { "first.json", { 5600, 1920, 960 }, 0.5 },
            { "archetypes/twin-turbo-hot-vee-v8-40.json", { 3840, 960, 3360, 5440 }, 1.0 } };
        for (const auto& e : engines)
        {
            std::vector<listen::Turn> turns;
            for (const int later : e.moments)
                turns.push_back({ e.file, later });
            listen::Bounds bounds{};
            bounds.tick = 3.0;
            bounds.tickOfPeak = 0.03;
            bounds.thump = 1.7;
            bounds.begun = { { 20, 6.0, e.begunThump } };
            bounds.silent = 96;
            bounds.there = true;                          // another pipe is another sound, for good
            listen::play(rig, bare, hands, turns, bounds);
        }
        return 0;
    }

    BUILD_TEST(exhaustStillTest, "build.exhauststill")
    {
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "archetypes/twin-turbo-hot-vee-v8-40.json", tee::BuildPart::Whole, notes, error), error);
        std::vector<double> before;
        for (int i = 0; i < rig.doc->count(); ++i)
            before.push_back(rig.doc->get(i));
        const struct { const char* name; std::unique_ptr<tee::ui::Workspace> (*make)(tee::ui::WorkspaceContext&); } stages[] = {
            { "EXHAUST", tee::ui::makeExhaustWorkspace }, { "EXHAUST's pilot", tee::ui::makeExhaustPilotWorkspace }, { "AIR", tee::ui::makeAirWorkspace } };
        for (const auto& s : stages)
        {
            tee::ui::DemoRig demo;
            tee::ui::WorkspaceContext ctx{ *rig.doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
            const auto stage = s.make(ctx);
            funkgui::HeadlessHost host(*stage, 0, 1.0f);
            host.resize(1100, 700);
            stage->place({ 0.0f, 0.0f, 1100.0f, 700.0f });
            host.tick(3);
            int selected = 0;
            for (float y = 20.0f; y < 700.0f; y += 36.0f)
                for (float x = 20.0f; x < 1100.0f; x += 36.0f)
                {
                    const std::string was = demo.selection.path();
                    host.press(x, y);
                    selected += demo.selection.path() != was ? 1 : 0;
                    host.moveTo(x + 30.0f, y - 20.0f);
                    CHECK_MSG(!rig.doc->gestureOpen(), std::string(s.name) + ": the hand at " + std::to_string(x) + ", " + std::to_string(y) + " opens a gesture");
                    host.release();
                }
            CHECK_MSG(selected > 5, std::string(s.name) + ": the hand selected " + std::to_string(selected) + " parts only");   // (it did reach the stage)
            for (int i = 0; i < rig.doc->count(); ++i)
                CHECK_MSG(rig.doc->get(i) == before[static_cast<std::size_t>(i)],
                          std::string(s.name) + ": a drag wrote " + rig.doc->info(i).path + ". A stage that writes a size into a running engine is listened to: see build.exhaustnightly.listen");
        }
        return 0;
    }
}
