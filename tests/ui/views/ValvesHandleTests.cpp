// tests/ui/views/ValvesHandleTests.cpp: what a hand on VALVES' cam editor does (package IE-C; docs/plan/
// interactive-editing.md sections 3 and 4). Written against the handles VALVES draws itself, before the shared handle
// (ui/kit/handles/) is put under them: every case runs on each stage of stages(), so the same lines hold both.
//
//   valves.handles.moves    each of the six handles (a ring at each peak, a mark at each seat event), on stage A, on
//                           stage B and on free valves: which fields move, by how much, no other; written at every
//                           step of the hand, not at its release; one step of undo, which puts every value back
//   valves.handles.scale    the lift's scale stands still while a hand is on a handle, and refits after
//   valves.handles.reach    the nearest handle takes the press, and only within its reach
//   valves.handles.press    a press that does not move, on a handle's middle or off it, changes nothing and leaves no step;
//                           nor does a press whose hand shakes by less than 3 px; from 3 px it is a drag, which moves by
//                           the hand's travel from the press, with no jump
//   valves.handles.release  what is written last is where the hand let go, whether or not a move said so
//   valves.handles.axis     what the hand does not move is written to the bit as it was; back where it was taken, all of it
//   valves.handles.corners  the ends of the cycle and of a lobe: stopped, carried over, or grown again
//   valves.handles.closed   a drag the window takes away ends there, one step, and holds no later edit
//   valves.handles.ports    a two-stroke's four port marks: the same press, the same travel
//   valves.handles.range    a seat mark pulled past either end of its range and back: both durations as they were
//   valves.handles.stage    the engine changes stage under the hand: the drag stays in the fields it was taken on
//   valves.handles.pedals   in the frame: the driver's keys stay the driver's during and after a pointer drag
//
//
// The pilot's alone (`--pilot valves`: the shared handle), valves.edit.*:
//   .press     a press without a move changes nothing and types the value
//   .typed     every handle's number typed in place, one step of undo each; out of range refused with the range
//   .shift     a drag lands on whole degrees and tenths of a millimetre, with Shift on tenths of those
//   .escape    a drag taken back: every value, no step, redo kept, the rest of the press does nothing
//   .wheel     a turn of the wheel over a ring steps it, the lift's scale still until it rests
//   .keys      Tab through the six, the arrows, Enter and digits, with no pointer; in the frame they hold the driver's
//              keys until Escape
//   .limits    a seat mark stops at its range and says why, its ramps kept; the piston's room said under 1 mm and passed
//   .stage     the engine changes stage under the hand: the drag stays in the fields it took, and its words with it
//   .band      the ramps a lobe can have: a seat mark stops there; amber for a lobe made otherwise, and for float
//   .band.more  the band on stage B's own lobe, after a new fatness; stage B's amber; the draw key; two doubts at once
//   .ghost.was  the lobe as it was lies where it was, for every handle; Delete on a free valve's peak
//   .short     a free valve run longer than asked, for its flanks: amber on the page and at its handles
//   .undo      an undo right after a step undoes that step
//   .card      a press on a handle opens no card of the frame's over the drawing
//   .ghost     the lobe as it was, drawn while it moves and gone after
//   .a11y      a slider each, with name, value, range; set through the accessibility call
//   .rest      at rest the stage asks for no frame
//   .look      the pictures (goldens valves.edit.*): at rest on either stage of the cams, and held; no text over text
//
// A drag may land on round steps (the shared handle's do; the first ones wrote whatever the pixel gave), so an amount is
// held to half a step: half a degree, 0.05 mm of lift.
#include "ViewKit.h"

#include "app/ViewWorkspace.h"
#include "kit/handles/Handles.h"
#include "kit/inspect/PartCard.h"
#include "views/engine/EngineModel.h"
#include "views/valves/ValvesDemo.h"
#include "views/valves/ValvesModel.h"
#include "views/valves/ValvesWorkspace.h"

#include <map>

namespace tee::test::u2
{
    void makeTwoStroke(tee::ui::MemoryDoc& doc, int cylinders);
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels);
}

namespace
{
    using namespace tee::test::views;
    namespace vv = tee::ui::valves;

    struct Stage
    {
        const char* name;
        tee::ui::WorkspaceFactory make;
        float within, beyond;   // px from a mark's middle where a press still takes it, and where it no longer does
    };
    const std::vector<Stage>& stages()
    {
        static const std::vector<Stage> all = { { "today's", tee::ui::makeValvesWorkspace, 10.0f, 12.0f },
                                                { "the pilot's", tee::ui::makeValvesPilotWorkspace, 14.0f, 19.0f } };
        return all;
    }

    constexpr double kHalfDegree = 0.5 + 0.01, kHalfLift = 0.00005 + 0.000005;   // half a step, and the pixel's rounding
    enum Which : int { inPeak, inOpen, inClose, exPeak, exOpen, exClose };
    enum class Kind { stageA, stageB, freeValves, freeStageB };   // freeStageB: free valves, and stage B engaged: the same valves

    // The demo's build with the valvetrain lab's fields, alone on a stage of its own; time stands still.
    struct Rig
    {
        tee::ui::MemoryDoc doc;
        tee::ui::Units units;
        tee::ui::DemoEngine engine;
        tee::ui::Selection selection;
        tee::AppServices app{ [](const tee::PanelControls&) {}, [] { return tee::ControlsFrame{}; },
                              [] { return std::string("valves handles"); } };
        tee::ui::WorkspaceContext ctx{ doc, engine, engine, engine, units, selection, app };
        std::unique_ptr<tee::ui::Workspace> ws;
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script leaves a gesture open (GestureWatch.h)
        std::unique_ptr<funkgui::HeadlessHost> host;
        int steps0 = 0;
        tee::test::GestureWatch::End end;

        static std::vector<tee::ui::FieldInfo> fields()
        {
            std::vector<tee::ui::FieldInfo> f = tee::ui::demoFields(false);
            for (tee::ui::FieldInfo& i : tee::ui::valvesDemoFields())
                f.push_back(std::move(i));
            return f;
        }
        explicit Rig(tee::ui::WorkspaceFactory make, Kind kind = Kind::stageA) : doc(fields()), engine(&doc, true)
        {
            engine.setTime(4.6);
            engine.set("valve.stage", kind == Kind::stageB || kind == Kind::freeStageB ? 1.0 : 0.0);
            if (kind == Kind::freeValves || kind == Kind::freeStageB)
            {
                set("valve.inKind", 1.0);
                set("valve.exKind", 1.0);
            }
            ws = make(ctx);
            watch = std::make_unique<tee::test::GestureWatch>(*ws, doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 1.0f);
            end.of(*watch);
            host->resize(1100, 700);
            ws->place({ 0.0f, 0.0f, 1100.0f, 700.0f });
            host->tick(30);
            steps0 = doc.steps();
        }
        void set(const char* path, double v) { doc.set(doc.find(path), v); }
        double get(const std::string& path) const { return doc.get(doc.find(path)); }
        funkgui::Point at(int h) const { return tee::ui::valvesHandle(*ws, h); }
        std::vector<double> values() const
        {
            std::vector<double> v;
            for (int i = 0; i < doc.count(); ++i)
                v.push_back(doc.get(i));
            return v;
        }
    };

    // Each handle, dragged along both axes in five moves: the change wanted of each field that may move.
    void dragEach(const Stage& stage, Kind kind, float dx, float dy)
    {
        for (int h = inPeak; h <= exClose; ++h)
        {
            Rig rig(stage.make, kind);
            const std::string where = std::string(stage.name) + (kind == Kind::stageA ? ", stage A" : kind == Kind::stageB ? ", stage B" : kind == Kind::freeValves ? ", free" : ", free with stage B")
                                    + ", handle " + std::to_string(h) + (dy > 0.0f ? ", down" : ", up");
            const bool intake = h < exPeak, freeValve = kind == Kind::freeValves || kind == Kind::freeStageB;
            const std::string cam = intake ? "valve.in" : "valve.ex", b = kind == Kind::stageB ? "B" : "";
            const std::string freeOpen = intake ? "valve.freeInOpen" : "valve.freeExOpen", freeClose = intake ? "valve.freeInClose" : "valve.freeExClose";
            // the scales, from where the marks stand: the seat marks are the duration apart, the peak its lift above them
            const funkgui::Point open = rig.at(intake ? inOpen : exOpen), close = rig.at(intake ? inClose : exClose), peak = rig.at(intake ? inPeak : exPeak);
            CHECK_MSG(open.x > 0.0f && close.x > open.x && peak.y < open.y, where);
            const double dur = freeValve ? rig.get(freeClose) - rig.get(freeOpen) : rig.get(cam + "DurSeat" + b);
            const double perPx = dur / static_cast<double>(close.x - open.x);
            const double liftPerPx = rig.get(cam + "Lift" + b) / static_cast<double>(open.y - peak.y);

            const double turn = dx * perPx, up = -dy * liftPerPx;
            std::map<std::string, std::pair<double, double>> want;   // the field's path: by how much, within how much
            const int k = h % 3;
            if (freeValve)
            {
                if (k != 2)
                    want[freeOpen] = { turn, kHalfDegree };
                if (k != 1)
                    want[freeClose] = { turn, kHalfDegree };
            }
            else if (k == 0)
                want[cam + "Centre" + b] = { intake ? turn : -turn, kHalfDegree };   // the exhaust's is counted before the top
            else
                want[cam + "DurSeat" + b] = want[cam + "Dur1mm" + b] = { k == 1 ? -2.0 * turn : 2.0 * turn, kHalfDegree };
            if (k == 0)
                want[cam + "Lift" + b] = { up, kHalfLift };

            const std::vector<double> before = rig.values();
            const funkgui::Point from = rig.at(h);
            rig.host->press(from.x, from.y);
            for (int n = 1; n <= 5; ++n)
            {
                // heard as the hand moves: the build is written at each move, inside the one gesture
                const std::uint64_t r = rig.doc.revision();
                rig.host->moveTo(from.x + dx * static_cast<float>(n) / 5.0f, from.y + dy * static_cast<float>(n) / 5.0f);
                CHECK_MSG(rig.doc.revision() != r, where + ": move " + std::to_string(n) + " wrote nothing");
                CHECK_MSG(rig.doc.depth() > 0 && rig.doc.steps() == rig.steps0, where);
                rig.host->tick(2);
            }
            CHECK_MSG(rig.selection.path() == (intake ? "valve.intake" : "valve.exhaust"), where);
            const std::vector<double> held = rig.values();
            rig.host->release();
            CHECK_MSG(rig.values() == held, where + ": the release moved a value");
            CHECK_MSG(rig.doc.steps() == rig.steps0 + 1 && rig.doc.depth() == 0, where + ": not one step of undo");
            for (int i = 0; i < rig.doc.count(); ++i)
            {
                const std::string& path = rig.doc.info(i).path;
                const double by = held[static_cast<std::size_t>(i)] - before[static_cast<std::size_t>(i)];
                const auto w = want.find(path);
                if (w == want.end())
                    CHECK_MSG(by == 0.0, where + ": moved " + path + " by " + std::to_string(by));
                else
                    CHECK_MSG(std::fabs(by - w->second.first) <= w->second.second,
                              where + ": " + path + " by " + std::to_string(by) + ", wanted " + std::to_string(w->second.first));
            }
            if (!freeValve && k != 0)   // the ramps kept, exactly
                CHECK_NEAR(rig.get(cam + "DurSeat" + b) - rig.get(cam + "Dur1mm" + b),
                           before[static_cast<std::size_t>(rig.doc.find(cam + "DurSeat" + b))] - before[static_cast<std::size_t>(rig.doc.find(cam + "Dur1mm" + b))], 1e-9);
            rig.doc.undo();
            CHECK_MSG(rig.values() == before, where + ": undo does not put every value back");
        }
    }

    VIEW_TEST(testValvesHandlesMove, "valves.handles.moves")
    {
        for (const Stage& s : stages())
            for (const Kind k : { Kind::stageA, Kind::stageB, Kind::freeValves, Kind::freeStageB })
            {
                dragEach(s, k, 15.0f, -30.0f);
                dragEach(s, k, -15.0f, 30.0f);   // and the other way: earlier, and less lift
            }
        return 0;
    }

    VIEW_TEST(testValvesHandlesScale, "valves.handles.scale")
    {
        for (const Stage& s : stages())
        {
            // stage A's intake is lifted past every other lobe: the exhaust's ring, which no value moves, tells the scale
            Rig rig(s.make);
            const funkgui::Point from = rig.at(inPeak), other = rig.at(exPeak);
            rig.host->press(from.x, from.y);
            rig.host->moveTo(from.x, from.y - 90.0f, 6);
            rig.host->tick(5);
            CHECK_MSG(rig.get("valve.inLift") > rig.get("valve.inLiftB"), s.name);
            CHECK_MSG(rig.at(exPeak).y == other.y, s.name);
            rig.host->release();
            rig.host->tick(5);
            CHECK_MSG(rig.at(exPeak).y > other.y + 1.0f, s.name);   // the axis reaches higher: the same lift stands lower
        }
        return 0;
    }

    VIEW_TEST(testValvesHandlesReach, "valves.handles.reach")
    {
        for (const Stage& s : stages())
        {
            const auto moved = [&](float ox, float oy, int h) {
                Rig rig(s.make);
                const funkgui::Point p = rig.at(h);
                rig.host->press(p.x + ox, p.y + oy);
                rig.host->moveTo(p.x + ox + 12.0f, p.y + oy, 3);
                rig.host->release();
                return rig.doc.steps() != rig.steps0;
            };
            // above it and to either side: taken just inside its reach, not just outside
            for (const int h : { inPeak, inClose })
                for (const auto [x, y] : { std::pair{ 0.0f, -1.0f }, { 1.0f, 0.0f }, { -1.0f, 0.0f } })
                {
                    const std::string where = std::string(s.name) + ", handle " + std::to_string(h) + ", towards " + std::to_string(x) + " " + std::to_string(y);
                    CHECK_MSG(moved(s.within * x, s.within * y, h), where);
                    // (over a ring of the pilot's stands its number, which is taken too)
                    if (y == 0.0f || h != inPeak || s.make != tee::ui::makeValvesPilotWorkspace)
                        CHECK_MSG(!moved(s.beyond * x, s.beyond * y, h), where);
                }
            // the exhaust's closing brought to 8 px after the intake's opening: a press between them is the nearer's
            for (const bool nearIntake : { true, false })
            {
                Rig rig(s.make);
                const double perPx = rig.get("valve.inDurSeat") / static_cast<double>(rig.at(inClose).x - rig.at(inOpen).x);
                const double opens = 360.0 + rig.get("valve.inCentre") - 0.5 * rig.get("valve.inDurSeat");
                rig.set("valve.exDurSeat", 2.0 * (opens + 8.0 * perPx - 360.0 + rig.get("valve.exCentre")));
                rig.host->tick(2);
                const funkgui::Point in = rig.at(inOpen), ex = rig.at(exClose);
                CHECK_NEAR(ex.x - in.x, 8.0, 0.1);
                rig.host->press(nearIntake ? in.x + 2.0f : ex.x - 2.0f, in.y);
                rig.host->moveTo(in.x + 20.0f, in.y, 3);
                rig.host->release();
                CHECK_MSG(rig.selection.path() == (nearIntake ? "valve.intake" : "valve.exhaust"), s.name);
            }
        }
        return 0;
    }

    VIEW_TEST(testValvesHandlesPress, "valves.handles.press")
    {
        for (const Stage& s : stages())
            for (int h = inPeak; h <= exClose; ++h)
                for (const float off : { 0.0f, 7.0f })
                {
                    const std::string where = std::string(s.name) + ", handle " + std::to_string(h) + ", " + std::to_string(off) + " px off";
                    Rig rig(s.make);
                    const std::vector<double> before = rig.values();
                    const funkgui::Point p = rig.at(h);
                    rig.host->click(p.x + off, p.y - off);
                    CHECK_MSG(rig.values() == before, where + ": a press changed the build");
                    CHECK_MSG(rig.doc.steps() == rig.steps0 && rig.doc.depth() == 0, where + ": a press left a step of undo");
                    // the same place, dragged: the mark goes as far as the hand, not to it
                    Rig drag(s.make);
                    drag.host->drag(p.x + off, p.y - off, p.x + off + 10.0f, p.y - off, 5);
                    drag.host->tick(3);
                    CHECK_MSG(std::fabs(drag.at(h).x - p.x - 10.0f) < 0.6f, where + ": the mark went " + std::to_string(drag.at(h).x - p.x) + " px for the hand's 10");
                }
        for (const Stage& s : stages())
            for (int h = inPeak; h <= exClose; ++h)
            {
                const std::string where = std::string(s.name) + ", handle " + std::to_string(h);
                // a hand that shakes: 1 px about, then just under 3, never a drag
                Rig rig(s.make);
                const std::vector<double> before = rig.values();
                const funkgui::Point p = rig.at(h);
                rig.host->press(p.x, p.y);
                rig.host->moveTo(p.x + 1.0f, p.y);
                rig.host->moveTo(p.x, p.y - 1.0f);
                rig.host->moveTo(p.x - 2.9f, p.y);
                CHECK_MSG(rig.values() == before, where + ": a shake under 3 px wrote");
                rig.host->release();
                CHECK_MSG(rig.values() == before && rig.doc.steps() == rig.steps0 && rig.doc.depth() == 0, where + ": a shake under 3 px left a step");
                // 3 px: a drag, all of them counted; then back within them it is still a drag
                rig.host->press(p.x, p.y);
                rig.host->moveTo(p.x + 3.0f, p.y);
                CHECK_MSG(std::fabs(rig.at(h).x - p.x - 3.0f) < 0.6f, where + ": the mark went " + std::to_string(rig.at(h).x - p.x) + " px for the hand's 3");
                rig.host->moveTo(p.x + 1.0f, p.y);
                CHECK_MSG(std::fabs(rig.at(h).x - p.x - 1.0f) < 0.6f, where + ": 1 px, in a drag, is " + std::to_string(rig.at(h).x - p.x));
                rig.host->moveTo(p.x + 3.0f, p.y);
                rig.host->release();
                CHECK_MSG(rig.doc.steps() == rig.steps0 + 1, where);
                // and after a drag a press is a press again
                rig.host->tick(3);
                const std::vector<double> dragged = rig.values();
                const funkgui::Point q = rig.at(h);
                rig.host->press(q.x + 7.0f, q.y - 7.0f);   // (the hand shaking as it does)
                rig.host->moveTo(q.x + 9.0f, q.y - 6.0f);
                rig.host->release();
                CHECK_MSG(rig.values() == dragged && rig.doc.steps() == rig.steps0 + 1, where + ": a press after a drag wrote");
            }
        return 0;
    }

    // What the hand does not move is written as it was, to the bit: the build then counts it unchanged, and keeps its noted
    // source (tee::Build::change). A peak across is the centreline alone, up and down the lift alone; and back where it was
    // taken, every value is what it was.
    VIEW_TEST(testValvesHandlesAxis, "valves.handles.axis")
    {
        for (const Stage& s : stages())
            for (const Kind k : { Kind::stageA, Kind::stageB, Kind::freeValves })
                for (const int h : { inPeak, exPeak })
                    for (const bool across : { true, false })
                    {
                        const std::string where = std::string(s.name) + ", handle " + std::to_string(h) + (across ? ", across" : ", up")
                                                + (k == Kind::stageA ? ", A" : k == Kind::stageB ? ", B" : ", free");
                        Rig rig(s.make, k);
                        // figures no pixel falls on
                        for (const char* c : { "valve.inCentre", "valve.exCentre", "valve.inCentreB", "valve.exCentreB" })
                            rig.set(c, rig.get(c) + 0.3);
                        for (const char* c : { "valve.inLift", "valve.exLift", "valve.inLiftB", "valve.exLiftB" })
                            rig.set(c, rig.get(c) + 0.000013);
                        rig.host->tick(3);
                        const std::vector<double> before = rig.values();
                        const funkgui::Point p = rig.at(h);
                        rig.host->press(p.x + 4.0f, p.y + 3.0f);
                        rig.host->moveTo(p.x + 4.0f + (across ? 21.0f : 0.0f), p.y + 3.0f - (across ? 0.0f : 21.0f), 3);
                        int moved = 0;
                        for (int i = 0; i < rig.doc.count(); ++i)
                            if (rig.doc.get(i) != before[static_cast<std::size_t>(i)])
                            {
                                ++moved;
                                CHECK_MSG((rig.doc.info(i).path.find("Lift") == std::string::npos) == across, where + ": wrote " + rig.doc.info(i).path);
                            }
                        CHECK_MSG(moved == (across && k == Kind::freeValves ? 2 : 1), where + ": " + std::to_string(moved) + " fields");
                        rig.host->moveTo(p.x + 4.0f, p.y + 3.0f, 3);
                        CHECK_MSG(rig.values() == before, where + ": not given back");
                        rig.host->release();
                        CHECK_MSG(rig.values() == before && rig.doc.depth() == 0, where);
                    }
        return 0;
    }

    // The ends of the cycle and of a lobe, where a drag has somewhere odd to go.
    VIEW_TEST(testValvesHandlesCorners, "valves.handles.corners")
    {
        const auto cycleApart = [](double a, double b) { return std::fabs(std::remainder(a - b, 720.0)); };
        for (const Stage& s : stages())
        {
            // a free valve's closing pulled far off the plot's end stops at the end, and does not come in again at the start
            {
                Rig rig(s.make, Kind::freeValves);
                const funkgui::Point p = rig.at(inClose);
                rig.host->press(p.x, p.y);
                rig.host->moveTo(p.x + 420.0f, p.y, 20);
                CHECK_MSG(cycleApart(rig.get("valve.freeInClose"), 720.0) < 1e-3, std::string(s.name) + ": closes at " + std::to_string(rig.get("valve.freeInClose")));
                CHECK_MSG(rig.get("valve.freeInOpen") == 350.0, s.name);
                rig.host->release();
            }
            // an event moved over the cycle's end goes on at its start: its length is kept
            {
                Rig rig(s.make, Kind::freeValves);
                rig.set("valve.freeInOpen", 460.0);
                rig.set("valve.freeInClose", 700.0);
                rig.host->tick(3);
                const funkgui::Point p = rig.at(inPeak);
                rig.host->drag(p.x, p.y, p.x + 40.0f, p.y, 5);
                const double open = rig.get("valve.freeInOpen"), close = rig.get("valve.freeInClose");
                CHECK_MSG(open > 490.0 && close > 10.0 && close < 40.0, std::string(s.name) + ": " + std::to_string(open) + " to " + std::to_string(close));
                CHECK_MSG(std::fabs(close + 720.0 - open - 240.0) < 1e-6, s.name);
            }
            // stated to close at 720 itself: a drag straight up leaves the 720
            {
                Rig rig(s.make, Kind::freeValves);
                rig.set("valve.freeInOpen", 480.0);
                rig.set("valve.freeInClose", 720.0);
                rig.host->tick(3);
                const funkgui::Point p = rig.at(inPeak);
                rig.host->drag(p.x, p.y, p.x, p.y - 20.0f, 4);
                CHECK_MSG(rig.get("valve.freeInClose") == 720.0 && rig.get("valve.freeInOpen") == 480.0, std::string(s.name) + ": " + std::to_string(rig.get("valve.freeInClose")));
                CHECK_MSG(rig.get("valve.inLift") > 0.0124 + 0.0001, s.name);
            }
            // a cam's closing mark pushed in: the shortest duration; on past the lobe's middle the marks have crossed, and the
            // duration grows again with the hand
            {
                Rig rig(s.make);
                const funkgui::Point p = rig.at(inClose);
                const double perPx = 268.0 / static_cast<double>(p.x - rig.at(inOpen).x);
                rig.host->press(p.x, p.y);
                rig.host->moveTo(p.x - static_cast<float>(134.0 / perPx), p.y, 10);   // on the middle
                // (the pilot stops where the gentlest ramps this lobe can have do: valves.edit.band)
                const double least = s.make == tee::ui::makeValvesPilotWorkspace ? 145.0 : 140.0;
                CHECK_MSG(rig.get("valve.inDurSeat") == least, s.name);
                rig.host->moveTo(p.x - static_cast<float>(230.0 / perPx), p.y, 10);   // 96 degrees past it
                // (the shared handle's stops hold it at the shortest, wherever the hand goes)
                const double there = s.make == tee::ui::makeValvesPilotWorkspace ? 145.0 : 192.0;
                CHECK_MSG(std::fabs(rig.get("valve.inDurSeat") - there) <= kHalfDegree, std::string(s.name) + ": " + std::to_string(rig.get("valve.inDurSeat")));
                rig.host->release();
            }
        }
        return 0;
    }

    // The window takes the pointer away in a drag (Panel::closeGestures): the gesture ends there with what was done, and the
    // next edit is a step of its own.
    VIEW_TEST(testValvesHandlesClosed, "valves.handles.closed")
    {
        for (const Stage& s : stages())
        {
            Rig rig(s.make);
            const funkgui::Point p = rig.at(inPeak);
            rig.host->press(p.x, p.y);
            rig.host->moveTo(p.x + 20.0f, p.y, 4);
            const std::vector<double> then = rig.values();
            rig.ws->closeGestures();
            CHECK_MSG(rig.doc.depth() == 0 && rig.doc.steps() == rig.steps0 + 1 && rig.values() == then, s.name);
            rig.set("valve.inFat", 0.7);
            CHECK_MSG(rig.doc.steps() == rig.steps0 + 2, std::string(s.name) + ": the next edit joined the drag's step");
            rig.host->moveTo(p.x + 45.0f, p.y, 4);   // the button still down, then let go at last: nothing more
            rig.host->release();
            CHECK_MSG(rig.get("valve.inCentre") == then[static_cast<std::size_t>(rig.doc.find("valve.inCentre"))] && rig.doc.steps() == rig.steps0 + 2, s.name);
        }
        return 0;
    }

    // A two-stroke's port marks share the press and the travel: the exhaust's opening and closing, the transfers'.
    VIEW_TEST(testValvesHandlesPorts, "valves.handles.ports")
    {
        for (const Stage& s : stages())
            for (int port = 0; port < 4; ++port)
                for (const float off : { 0.0f, 6.0f })
                {
                    const std::string where = std::string(s.name) + ", port mark " + std::to_string(port) + ", " + std::to_string(off) + " px off";
                    tee::ui::DemoRig demo;
                    tee::test::u2::makeTwoStroke(demo.doc, 1);
                    auto ws = s.make(demo.ctx);
                    tee::test::GestureWatch watch(*ws, demo.doc, TEE_GESTURE_FAIL);
                    funkgui::HeadlessHost host(watch, 0, 1.0f);
                    tee::test::GestureWatch::End end;
                    end.of(watch);
                    host.resize(1128, 874);
                    ws->place({ 0, 0, 1128, 874 });
                    host.tick(10);
                    const auto at = [&] { return tee::ui::valvesHandle(*ws, 100 + port); };
                    const int f = demo.doc.find(port < 2 ? "engine.tsExhaustDur" : "engine.tsTransferDur"), steps = demo.doc.steps();
                    const double was = demo.doc.get(f);
                    const funkgui::Point p = at();
                    CHECK_MSG(p.x > 0.0f, where);
                    host.click(p.x + off, p.y - 3.0f);
                    CHECK_MSG(demo.doc.get(f) == was && demo.doc.steps() == steps && demo.doc.depth() == 0, where + ": a press wrote");
                    const float out = port % 2 == 0 ? 10.0f : -10.0f;   // towards the bottom: a shorter duration
                    host.press(p.x + off, p.y - 3.0f);
                    host.moveTo(p.x + off + out, p.y - 3.0f, 5);
                    CHECK_MSG(std::fabs(at().x - p.x - out) < 0.1f, where + ": the mark went " + std::to_string(at().x - p.x) + " px for the hand's " + std::to_string(out));
                    CHECK_MSG(demo.doc.get(f) < was - 1.0, where);
                    host.moveTo(p.x + off, p.y - 3.0f, 5);
                    host.release();
                    CHECK_MSG(demo.doc.get(f) == was && demo.doc.depth() == 0, where + ": not given back");
                }
        return 0;
    }

    // A window may give the release at a place no move reported: that place is the one written, in the same step.
    VIEW_TEST(testValvesHandlesRelease, "valves.handles.release")
    {
        for (const Stage& s : stages())
            for (int h = inPeak; h <= exClose; ++h)
                for (const bool moved : { true, false })   // after a move; and with none at all, the release far from the press
                {
                    const std::string where = std::string(s.name) + ", handle " + std::to_string(h) + (moved ? "" : ", no move");
                    Rig rig(s.make);
                    const funkgui::Point p = rig.at(h);
                    funkgui::PointerEvent e;
                    e.x = p.x;
                    e.y = p.y;
                    rig.ws->pointerMove(e);
                    rig.ws->pointerDown(e);
                    if (moved)
                    {
                        e.x = p.x + 8.0f;
                        rig.ws->pointerDrag(e);
                    }
                    e.x = p.x + 20.0f;
                    rig.ws->pointerUp(e);
                    CHECK_MSG(std::fabs(rig.at(h).x - p.x - 20.0f) < 0.6f, where + ": let go at 20 px, the mark at " + std::to_string(rig.at(h).x - p.x));
                    CHECK_MSG(rig.doc.steps() == rig.steps0 + 1 && rig.doc.depth() == 0, where);
                }
        return 0;
    }

    VIEW_TEST(testValvesHandlesRange, "valves.handles.range")
    {
        for (const Stage& s : stages())
            for (const int h : { inOpen, inClose, exOpen, exClose })
                for (const float out : { 200.0f, -140.0f })   // past the longest duration, and past the shortest
                    for (const double ramps : { 24.0, 8.0, 60.0 })   // the demo's; and where the 1 mm duration ends first
                    {
                        const std::string cam = h < exPeak ? "valve.in" : "valve.ex";
                        Rig rig(s.make);
                        const std::string where = std::string(s.name) + ", handle " + std::to_string(h) + ", " + std::to_string(out) + " px, ramps of " + std::to_string(ramps);
                        const double seat = rig.get(cam + "DurSeat"), ramp = ramps;
                        rig.set((cam + "Dur1mm").c_str(), seat - ramps);
                        rig.host->tick(2);
                        const funkgui::Point p = rig.at(h);
                        rig.host->press(p.x, p.y);
                        rig.host->moveTo(p.x + (h % 3 == 1 ? -out : out), p.y, 20);
                        if (ramps == 24.0)
                        {
                            // the shortest the field takes; on the pilot the shortest whose ramps the lobe can have
                            const double least = s.make == tee::ui::makeValvesPilotWorkspace ? std::ceil(ramp / (1.0 - vv::rampBand(rig.get(cam + "Lift"), 0.5).least)) : 140.0;
                            CHECK_MSG(std::fabs(rig.get(cam + "DurSeat") - (out > 0.0f ? 360.0 : least)) < 1e-9, where + ": " + std::to_string(rig.get(cam + "DurSeat")));
                            CHECK_MSG(std::fabs(rig.get(cam + "DurSeat") - rig.get(cam + "Dur1mm") - ramp) < 1e-9, where + ": the ramps squeezed at the end");
                        }
                        rig.host->moveTo(p.x, p.y, 20);
                        rig.host->release();
                        CHECK_MSG(rig.get(cam + "DurSeat") == seat && rig.get(cam + "Dur1mm") == seat - ramps, where + ": not given back");
                        CHECK_MSG(std::fabs(rig.get(cam + "DurSeat") - rig.get(cam + "Dur1mm") - ramp) < 1e-9, where + ": the ramps not given back");
                    }
        return 0;
    }

    VIEW_TEST(testValvesHandlesStage, "valves.handles.stage")
    {
        for (const Stage& s : stages())
            for (const bool fromB : { false, true })
                for (int h = inPeak; h <= exClose; ++h)
                {
                    const std::string where = std::string(s.name) + (fromB ? ", B to A" : ", A to B") + ", handle " + std::to_string(h);
                    Rig rig(s.make, fromB ? Kind::stageB : Kind::stageA);
                    const std::vector<double> before = rig.values();
                    const funkgui::Point p = rig.at(h);
                    rig.host->press(p.x, p.y);
                    rig.host->moveTo(p.x + 6.0f, p.y, 2);
                    rig.engine.set("valve.stage", fromB ? 0.0 : 1.0);
                    rig.ctx.live.reset();
                    rig.host->tick(3);
                    const std::vector<double> then = rig.values();
                    rig.host->moveTo(p.x + 20.0f, p.y, 4);
                    rig.host->release();
                    CHECK_MSG(rig.values() != then, where + ": the drag went dead");
                    for (int i = 0; i < rig.doc.count(); ++i)
                        if (rig.values()[static_cast<std::size_t>(i)] != before[static_cast<std::size_t>(i)])
                            CHECK_MSG((rig.doc.info(i).path.back() == 'B') == fromB, where + ": the drag moved " + rig.doc.info(i).path);
                    CHECK_MSG(rig.doc.steps() == rig.steps0 + 1, where);
                }
        return 0;
    }

    // The arrows are the driver's pedals (app/, the shell's): the frame gives the shell the keys it does not take itself.
    VIEW_TEST(testValvesHandlesPedals, "valves.handles.pedals")
    {
        for (const Stage& s : stages())
        {
            tee::ui::DemoRig demo;
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
            for (tee::ui::WorkspaceSlot& slot : slots)
                if (slot.id == std::string("valves"))
                    slot.make = s.make;
            tee::ui::FrameServices services;
            services.app = demo.app;
            tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine, std::move(slots), 1100, 700);
            tee::test::GestureWatch watch(frame, demo.doc, TEE_GESTURE_FAIL);
            funkgui::HeadlessHost host(watch, 0, 1.0f);
            tee::test::GestureWatch::End end;
            end.of(watch);
            frame.show(frame.find("valves"));
            host.tick(10);
            const auto drivers = [&](const char* when) {
                for (const funkgui::Key k : { funkgui::Key::up, funkgui::Key::down, funkgui::Key::left, funkgui::Key::right })
                {
                    funkgui::KeyEvent e;
                    e.key = k;
                    CHECK_MSG(!frame.key(e), std::string(s.name) + ": an arrow taken " + when);
                }
                CHECK_MSG(!frame.keysToText(), std::string(s.name) + ": the keys taken " + when);
            };
            drivers("at rest");
            const funkgui::Point p = tee::ui::valvesHandle(frame.workspace(frame.find("valves")), inClose);
            const double was = demo.doc.get(demo.doc.find("valve.inDurSeat"));
            host.press(p.x, p.y);
            host.moveTo(p.x + 12.0f, p.y, 3);
            drivers("in a drag");
            host.release();
            CHECK_MSG(demo.doc.get(demo.doc.find("valve.inDurSeat")) > was + 5.0, s.name);
            drivers("after a drag");
        }
        return 0;
    }
}

// ---- the pilot's stage: the shared handle ---------------------------------------------------------------------------
namespace
{
    constexpr funkgui::Mods kShift{ .shift = true };

    // The pilot alone on a stage, and its handles by the names they carry.
    struct EditRig : Rig
    {
        tee::ui::HandleSet& set_;
        explicit EditRig(Kind kind = Kind::stageA) : Rig(tee::ui::makeValvesPilotWorkspace, kind), set_(*tee::ui::valvesHandles(*ws)) {}

        // The shown handle whose grip stands on mark h (Which).
        int grip(int h) const
        {
            const funkgui::Point p = at(h);
            for (int i = 0; i < set_.count(); ++i)
                if (const funkgui::Rect r = set_.gripRect(i); !r.isEmpty() && std::fabs(r.centreX() - p.x) < 1.0f && std::fabs(r.centreY() - p.y) < 6.0f)
                    return i;
            return -1;
        }
        void type(int h, const char* text)
        {
            const funkgui::Point p = at(h);
            host->click(p.x, p.y);
            CHECK(set_.typing());
            TYPE_TEXT(*host, text);
            PRESS_KEYS(*host, "return");
            host->tick(2);
        }
        int made() const { return doc.steps() - steps0; }
        bool takesKeys() const { return ws->focus() >= 0 && ws->item(ws->focus()).takesAllKeys(); }
    };

    VIEW_TEST(testValvesEditPress, "valves.edit.press")
    {
        for (int h = inPeak; h <= exClose; ++h)
            for (const float off : { 0.0f, 7.0f })
            {
                EditRig rig;
                const std::vector<double> before = rig.values();
                const funkgui::Point p = rig.at(h);
                rig.host->click(p.x + off, p.y - off);
                CHECK_MSG(rig.values() == before && rig.made() == 0 && rig.doc.depth() == 0, "a press changed the build, handle " + std::to_string(h));
                CHECK_MSG(rig.set_.typing() && rig.takesKeys(), "handle " + std::to_string(h));
                PRESS_KEYS(*rig.host, "escape");
                CHECK(!rig.set_.typing() && rig.values() == before && rig.made() == 0);
            }
        return 0;
    }

    VIEW_TEST(testValvesEditTyped, "valves.edit.typed")
    {
        struct Case
        {
            int h;
            const char* text;
            const char* path;
            double want;
        };
        for (const Case& c : { Case{ inPeak, "110", "valve.inCentre", 110.0 }, Case{ exPeak, "114.5 deg", "valve.exCentre", 114.5 },
                               Case{ inOpen, "270", "valve.inDurSeat", 270.0 }, Case{ inClose, "260", "valve.inDurSeat", 260.0 },
                               Case{ exOpen, "280", "valve.exDurSeat", 280.0 }, Case{ exClose, "271", "valve.exDurSeat", 271.0 } })
        {
            EditRig rig;
            const double ramp = rig.get("valve.inDurSeat") - rig.get("valve.inDur1mm");
            rig.type(c.h, c.text);
            CHECK_NEAR(rig.get(c.path), c.want, 1e-9);
            CHECK_MSG(rig.made() == 1, c.path);
            CHECK_NEAR(rig.get("valve.inDurSeat") - rig.get("valve.inDur1mm"), ramp, 1e-9);
        }
        // both of a peak's in one step, as a cam card gives them; the lift alone after Tab
        {
            EditRig rig;
            rig.type(inPeak, "110 x 12.8");
            CHECK_NEAR(rig.get("valve.inCentre"), 110.0, 1e-9);
            CHECK_NEAR(rig.get("valve.inLift"), 0.0128, 1e-12);
            CHECK(rig.made() == 1);
        }
        // out of range: refused with the range, nothing written, the typing still open
        {
            EditRig rig;
            const std::vector<double> before = rig.values();
            rig.type(inPeak, "200");
            CHECK(rig.values() == before && rig.made() == 0);
            CHECK_MSG(rig.set_.typing() && rig.set_.said().find("160") != std::string::npos, rig.set_.said());
        }
        // a free valve's own ends
        {
            EditRig rig(Kind::freeValves);
            rig.type(inClose, "600");
            CHECK_NEAR(rig.get("valve.freeInClose"), 600.0, 1e-9);
            CHECK_NEAR(rig.get("valve.freeInOpen"), 350.0, 1e-9);
        }
        return 0;
    }

    VIEW_TEST(testValvesEditShift, "valves.edit.shift")
    {
        const auto onStep = [](double v, double step) { return std::fabs(v / step - std::round(v / step)) < 1e-6; };
        EditRig rig;
        const funkgui::Point p = rig.at(inPeak);
        const double liftPerPx = rig.get("valve.inLift") / static_cast<double>(rig.at(inOpen).y - p.y), lift0 = rig.get("valve.inLift");
        rig.host->drag(p.x, p.y, p.x + 17.0f, p.y - 13.0f, 7);
        CHECK_NEAR(rig.get("valve.inLift") - lift0, 13.0 * liftPerPx, kHalfLift);   // the nearest tenth of a millimetre
        CHECK_MSG(onStep(rig.get("valve.inCentre"), 1.0) && onStep(rig.get("valve.inLift"), 0.0001),
                  std::to_string(rig.get("valve.inCentre")) + " " + std::to_string(rig.get("valve.inLift") * 1e3));
        const double c = rig.get("valve.inCentre"), l = rig.get("valve.inLift");
        rig.host->tick(3);
        const funkgui::Point q = rig.at(inPeak);
        const double perPx = rig.get("valve.inDurSeat") / static_cast<double>(rig.at(inClose).x - rig.at(inOpen).x);
        rig.host->drag(q.x, q.y, q.x + 17.0f, q.y - 13.0f, 7, kShift);
        CHECK_NEAR(rig.get("valve.inLift") - l, 1.3 * liftPerPx, 0.0000055);        // the nearest hundredth
        CHECK_NEAR(rig.get("valve.inCentre") - c, 1.7 * perPx, 0.06);   // a tenth of the travel, on a tenth of a degree
        CHECK_MSG(onStep(rig.get("valve.inCentre"), 0.1) && onStep(rig.get("valve.inLift"), 0.00001), std::to_string(rig.get("valve.inLift") * 1e3));
        CHECK(rig.get("valve.inLift") > l && rig.get("valve.inLift") < l + 0.0005);
        CHECK(rig.made() == 2);
        return 0;
    }

    VIEW_TEST(testValvesEditEscape, "valves.edit.escape")
    {
        for (int h = inPeak; h <= exClose; ++h)
        {
            EditRig rig;
            rig.set("valve.inFat", 0.7);
            rig.doc.undo();   // something to redo, before the drag
            const std::vector<double> before = rig.values();
            const int steps = rig.doc.steps();
            const std::string at = "handle " + std::to_string(h);
            const funkgui::Point p = rig.at(h);
            rig.host->press(p.x, p.y);
            rig.host->moveTo(p.x + 18.0f, p.y - 12.0f, 4);
            CHECK_MSG(rig.values() != before, at);
            PRESS_KEYS(*rig.host, "escape");
            CHECK_MSG(rig.values() == before, at);
            rig.host->moveTo(p.x + 40.0f, p.y - 12.0f, 4);
            rig.host->release();
            CHECK_MSG(rig.values() == before && rig.doc.steps() == steps && rig.doc.depth() == 0, at + ": the rest of the press");
            CHECK_MSG(rig.doc.canRedo(), at + ": the redo is lost");
            rig.host->drag(p.x, p.y, p.x + 18.0f, p.y, 4);   // the next press is a drag again
            CHECK_MSG(rig.doc.steps() == steps + 1, at);
        }
        // in the frame, where a press on a part opens the frame's card and Escape closes it: in a drag it is the drag's first
        tee::ui::DemoRig demo;
        tee::ui::FrameServices services;
        services.app = demo.app;
        std::string why;
        tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine,
                                tee::ui::slotsWithPilots({ "valves" }, why), 1100, 700);
        CHECK_MSG(why.empty(), why);
        tee::test::GestureWatch watch(frame, demo.doc, TEE_GESTURE_FAIL);
        funkgui::HeadlessHost host(watch, 0, 1.0f);
        tee::test::GestureWatch::End end;
        end.of(watch);
        frame.show(frame.find("valves"));
        host.tick(10);
        tee::ui::HandleSet* set = tee::ui::valvesHandles(frame.workspace(frame.find("valves")));
        CHECK(set != nullptr);   // `--pilot valves` gives the stage with the handles
        if (set == nullptr)
            return 0;
        const int f = demo.doc.find("valve.inCentre");
        const double was = demo.doc.get(f);
        const funkgui::Point p = tee::ui::valvesHandle(frame.workspace(frame.find("valves")), inPeak);
        host.press(p.x, p.y);
        host.moveTo(p.x + 18.0f, p.y, 4);
        host.tick(5);
        CHECK(demo.doc.get(f) > was + 5.0 && set->held() >= 0);
        PRESS_KEYS(host, "escape");
        CHECK(demo.doc.get(f) == was);
        host.release();
        CHECK(demo.doc.get(f) == was && demo.doc.steps() == 0);
        return 0;
    }

    // The wheel over a ring: a burst, through which the lift's scale stands still as it does in a drag.
    VIEW_TEST(testValvesEditWheel, "valves.edit.wheel")
    {
        EditRig rig;
        const std::vector<double> before = rig.values();
        const funkgui::Point p = rig.at(inPeak), other = rig.at(exPeak);
        for (int n = 0; n < 4; ++n)
        {
            rig.set("valve.inLiftB", 0.0140 + 0.0005 * n);   // (stage B's lift sets the scale: moved here to show it kept)
            rig.host->wheel(p.x, p.y, 1.0f);
            rig.host->tick(4);
            CHECK(rig.at(exPeak).y == other.y);
        }
        CHECK(rig.values() != before);
        rig.host->tick(60);
        CHECK(rig.at(exPeak).y != other.y);
        return 0;
    }

    // The keyboard alone: no pointer event is ever sent.
    VIEW_TEST(testValvesEditKeys, "valves.edit.keys")
    {
        EditRig rig;
        std::vector<int> seen;
        for (int n = 0; n < 6; ++n)
        {
            PRESS_KEYS(*rig.host, "tab");
            CHECK_MSG(rig.set_.focused() == rig.grip(n), "Tab " + std::to_string(n) + " is not at its mark");
            seen.push_back(rig.set_.focused());
        }
        PRESS_KEYS(*rig.host, "shift+tab,shift+tab,shift+tab,shift+tab,shift+tab");
        CHECK(rig.set_.focused() == seen.front());
        CHECK(rig.selection.path() == "valve.intake");
        PRESS_KEYS(*rig.host, "right,right,left,right");
        CHECK_NEAR(rig.get("valve.inCentre"), 110.0, 1e-9);
        PRESS_KEYS(*rig.host, "up,up");
        CHECK_NEAR(rig.get("valve.inLift"), 0.0126, 1e-12);
        PRESS_KEYS(*rig.host, "shift+right,shift+down");
        CHECK_NEAR(rig.get("valve.inCentre"), 110.1, 1e-9);
        CHECK_NEAR(rig.get("valve.inLift"), 0.01259, 1e-12);
        rig.host->tick(60);
        PRESS_KEYS(*rig.host, "delete");                  // the build's own default again
        CHECK_NEAR(rig.get("valve.inCentre"), 108.0, 1e-9);
        // the closing mark, by Enter, then by a digit
        PRESS_KEYS(*rig.host, "tab,tab,return");
        CHECK(rig.set_.typing());
        TYPE_TEXT(*rig.host, "272");
        PRESS_KEYS(*rig.host, "return");
        CHECK_NEAR(rig.get("valve.inDurSeat"), 272.0, 1e-9);
        CHECK_NEAR(rig.get("valve.inDur1mm"), 248.0, 1e-9);
        TYPE_TEXT(*rig.host, "264");
        CHECK(rig.set_.typing());
        PRESS_KEYS(*rig.host, "return,delete");           // and both durations' defaults
        CHECK_NEAR(rig.get("valve.inDurSeat"), 268.0, 1e-9);
        CHECK_NEAR(rig.get("valve.inDur1mm"), 244.0, 1e-9);
        CHECK(rig.takesKeys());
        // a press elsewhere on the stage lets go of the keys, and of nothing else
        const std::vector<double> then = rig.values();
        rig.host->click(rig.ws->stage().right() - 60.0f, rig.ws->stage().y + 60.0f);
        CHECK(!rig.takesKeys() && rig.ws->focus() < 0 && rig.values() == then);
        CHECK(rig.selection.path() == "valve.timing");

        // in the frame: a handle reached by Tab holds the arrows, Escape gives them back to the driver
        tee::ui::DemoRig demo;
        std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
        for (tee::ui::WorkspaceSlot& slot : slots)
            if (slot.id == std::string("valves"))
                slot.make = tee::ui::makeValvesPilotWorkspace;
        tee::ui::FrameServices services;
        services.app = demo.app;
        tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine, std::move(slots), 1100, 700);
        tee::test::GestureWatch watch(frame, demo.doc, TEE_GESTURE_FAIL);
        funkgui::HeadlessHost host(watch, 0, 1.0f);
        tee::test::GestureWatch::End end;
        end.of(watch);
        frame.show(frame.find("valves"));
        host.tick(10);
        tee::ui::HandleSet& set = *tee::ui::valvesHandles(frame.workspace(frame.find("valves")));
        const funkgui::Rect small = frame.workspace(frame.find("valves")).stage();
        // no pointer at all: F6 gives the keys to the stage, and the first Tab is the intake's peak, before the buttons
        CHECK(small.w < 700.0f);
        funkgui::KeyEvent f6;
        f6.key = funkgui::Key::f6;
        CHECK(frame.key(f6));
        PRESS_KEYS(host, "tab");
        host.tick(1);   // (the set tells the stage which handle it is a frame later: a press of the pointer comes this way too)
        CHECK_MSG(set.focused() == 0 && frame.selection().path() == "valve.intake", std::to_string(set.focused()));
        CHECK_MSG(set.focused() >= 0 && frame.keysToText(), "Tab never reaches a handle in the frame");
        funkgui::KeyEvent up;
        up.key = funkgui::Key::up;
        CHECK(frame.key(up));
        PRESS_KEYS(host, "escape");
        CHECK(!frame.keysToText() && !frame.key(up));
        // past the last handle come the stage's buttons, and before them the handles again
        tee::ui::Workspace& ws = frame.workspace(frame.find("valves"));
        CHECK(frame.key(f6));
        CHECK(frame.key(f6));
        PRESS_KEYS(host, "tab,tab,tab,tab,tab,tab");
        CHECK(set.takesAllKeys() && &ws.item(ws.focus()) == &set);
        PRESS_KEYS(host, "tab");
        CHECK(ws.focus() == 0 && !set.takesAllKeys());   // BENCH
        funkgui::KeyEvent back;
        back.key = funkgui::Key::tab;
        back.mods.shift = true;
        CHECK(frame.key(back) && set.takesAllKeys());    // from the button back to the last handle, and on through them
        CHECK_MSG(set.focused() == 5 && frame.selection().path() == "valve.exhaust", std::to_string(set.focused()));
        CHECK(frame.key(back) && set.takesAllKeys());
        CHECK_MSG(set.focused() == 4, std::to_string(set.focused()));
        return 0;
    }

    VIEW_TEST(testValvesEditLimits, "valves.edit.limits")
    {
        // the seat mark pulled past both ends and back: it stops, says why, and the ramps are what they were
        for (const float dx : { 260.0f, -150.0f })
        {
            EditRig rig;
            const funkgui::Point p = rig.at(inClose);
            rig.host->press(p.x, p.y);
            rig.host->moveTo(p.x + dx, p.y, 20);
            CHECK_NEAR(rig.get("valve.inDurSeat"), dx > 0.0f ? 360.0 : 145.0, 1e-9);
            CHECK_NEAR(rig.get("valve.inDurSeat") - rig.get("valve.inDur1mm"), 24.0, 1e-9);
            CHECK_MSG(rig.set_.said().find(dx > 0.0f ? "360" : "gentlest ramps this lobe can have: 145") != std::string::npos, rig.set_.said());
            rig.host->moveTo(p.x, p.y, 20);
            rig.host->release();
            CHECK_NEAR(rig.get("valve.inDurSeat"), 268.0, 1e-9);
            CHECK_NEAR(rig.get("valve.inDur1mm"), 244.0, 1e-9);
        }
        // steep ramps: the 1 mm duration comes to its own end first, and that is the reason said
        {
            EditRig rig;
            rig.set("valve.inFat", 1.0);        // (a lobe so full can have ramps this steep: valves.edit.band)
            rig.set("valve.inDur1mm", 258.0);   // 10 under the seat's
            rig.host->tick(2);
            const funkgui::Point p = rig.at(inClose);
            rig.host->press(p.x, p.y);
            rig.host->moveTo(p.x + 260.0f, p.y, 20);
            CHECK_NEAR(rig.get("valve.inDurSeat"), 350.0, 1e-9);
            CHECK_NEAR(rig.get("valve.inDur1mm"), 340.0, 1e-9);
            CHECK_MSG(rig.set_.said().find("1 mm duration") != std::string::npos, rig.set_.said());
            rig.host->release();
        }
        // the piston's room: amber words under 1 mm, and the hand goes on
        {
            EditRig rig;
            const auto words = [&] { rig.host->tick(1); return rig.set_.doubted(rig.grip(inPeak)); };
            rig.set("valve.inCentre", 130.0);
            rig.host->tick(2);
            CHECK_MSG(words().empty(), words());
            const funkgui::Point q = rig.at(inPeak);
            rig.host->press(q.x, q.y);
            rig.host->moveTo(q.x - 50.0f, q.y - 60.0f, 30);
            CHECK_MSG(words().find("piston") != std::string::npos, words());
            const double c = rig.get("valve.inCentre");
            rig.host->moveTo(q.x - 54.0f, q.y - 60.0f, 4);
            CHECK(rig.get("valve.inCentre") < c);
            rig.host->release();
            CHECK(rig.made() == 2);   // the centreline set above, and the drag
        }
        return 0;
    }

    // cam.fm's law in the interface, and the band of ramps it can make (docs/handoffs/s1-seat-duration.md, section 4: each
    // figure measured there from the simulator's own lift).
    VIEW_TEST(testValvesBand, "valves.band")
    {
        struct Made
        {
            double seat, asked, lift, fat, made;
            bool reached;
        };
        for (const Made& m : { Made{ 240, 204, 8.6, 0.5, 204.00, true }, { 253, 204, 8.6, 0.5, 204.00, true }, { 254, 204, 8.6, 0.5, 204.58, false },
                               { 264, 204, 8.6, 0.5, 212.64, false }, { 264, 224.4, 8.6, 0.5, 224.40, true }, { 300, 204, 8.6, 0.5, 241.64, false },
                               { 222, 204, 8.6, 0.5, 204.00, true }, { 216, 204, 8.6, 0.5, 200.38, false }, { 240, 222.5, 8.6, 0.5, 222.50, true },
                               { 240, 225, 8.6, 0.5, 222.65, false }, { 275.9, 239.1, 11.7, 0.5, 239.10, true }, { 303.5, 239.1, 11.7, 0.5, 251.83, false },
                               { 260, 220, 12, 0.5, 220.00, true }, { 240, 190, 10, 0, 192.83, false }, { 240, 210, 10, 0, 210.00, true },
                               { 240, 230, 10, 1, 230.00, true } })
        {
            vv::Lobe l;
            l.durSeat = m.seat;
            l.dur1mm = m.asked;
            l.lift = m.lift * 1e-3;
            l.fat = m.fat;
            l.centre = 470.0;
            l.build();
            const std::string which = std::to_string(m.seat) + " / " + std::to_string(m.asked);
            CHECK_MSG(std::fabs(l.made1mm - m.made) < 0.02, which + " makes " + std::to_string(l.made1mm));
            // the figure is the curve's own, read off it
            double open = 0.0;
            for (double a = 0.0; a < 720.0; a += 0.02)
                open += l.liftAt(a) >= 0.001 ? 0.02 : 0.0;
            CHECK_MSG(std::fabs(open - l.made1mm) < 0.1, which + " measures " + std::to_string(open));
            // (254 over 204 makes 204.6, 0.0023 of its seat off: past the tolerance the simulator's flag has)
            CHECK_MSG(l.remade() == !m.reached, which);
        }
        struct Edge
        {
            double lift, fat, least, most;
        };
        for (const Edge& e : { Edge{ 7, 0, 0.771, 0.858 }, { 7, 0.5, 0.785, 0.916 }, { 7, 1, 0.807, 0.991 }, { 8.6, 0, 0.790, 0.875 },
                               { 8.6, 0.5, 0.804, 0.930 }, { 8.6, 1, 0.826, 0.993 }, { 10, 0, 0.802, 0.886 }, { 10, 0.5, 0.816, 0.938 },
                               { 10, 1, 0.839, 0.994 }, { 12, 0, 0.816, 0.898 }, { 12, 0.5, 0.830, 0.948 }, { 12, 1, 0.853, 0.995 },
                               { 14, 0, 0.826, 0.907 }, { 14, 0.5, 0.841, 0.954 }, { 14, 1, 0.863, 0.996 } })
        {
            const vv::RampBand b = vv::rampBand(e.lift * 1e-3, e.fat);
            const std::string which = std::to_string(e.lift) + " mm, " + std::to_string(e.fat) + ": " + std::to_string(b.least) + " to " + std::to_string(b.most);
            CHECK_MSG(std::fabs(b.most - e.most) < 0.0012, which);
            CHECK_MSG(b.least - e.least > 0.0005 && b.least - e.least < 0.003, which);    // (inside by the flag's 0.002; the table is to a thousandth)
            // at the least the ramp is the solver's softest
            vv::Lobe l;
            l.durSeat = 240.0;
            l.dur1mm = 240.0 * b.least;
            l.lift = e.lift * 1e-3;
            l.fat = e.fat;
            l.centre = 470.0;
            l.build();
            CHECK_MSG(std::fabs(l.k - std::exp(-3.0)) < 1e-3 && !l.remade(), which + ", k " + std::to_string(l.k));
            // and what is made there is what was asked, not a cam the flag's tolerance lets by
            CHECK_MSG(std::fabs(l.made1mm - l.dur1mm) < 0.01, which + ": asked " + std::to_string(l.dur1mm) + ", made " + std::to_string(l.made1mm));
        }
        return 0;
    }

    // The seat marks stop where the lobe's ramps do, and say so; a cam outside the band is given back; the page says in amber
    // what runs in place of what was asked, and a valve that floats under the redline.
    VIEW_TEST(testValvesEditBand, "valves.edit.band")
    {
        const auto roadster = [](EditRig& rig, double seat, double oneMm) {
            rig.set("valve.inLift", 0.0086);
            rig.set("valve.inDurSeat", seat);
            rig.set("valve.inDur1mm", oneMm);
            rig.host->tick(3);
        };
        const auto asMade = [](EditRig& rig) {
            for (const std::string& w : tee::ui::valvesWarnings(*rig.ws))
                if (w.find("INTAKE A RUNS") != std::string::npos)
                    return false;
            return true;
        };
        // dragged in with 36 degrees of ramps, and out with 18: each stops inside the band, by a degree at most
        for (const bool in : { true, false })
        {
            EditRig rig;
            roadster(rig, 240.0, in ? 204.0 : 222.0);
            const double r = in ? 36.0 : 18.0;
            const vv::RampBand band = vv::rampBand(0.0086, 0.5);
            const funkgui::Point p = rig.at(inClose);
            rig.host->press(p.x, p.y);
            rig.host->moveTo(p.x + (in ? -120.0f : 120.0f), p.y, 15);
            const double seat = rig.get("valve.inDurSeat"), edge = in ? r / (1.0 - band.least) : r / (1.0 - band.most);
            CHECK_MSG(in ? seat >= edge && seat < edge + 1.0 : seat <= edge && seat > edge - 1.0, std::to_string(seat) + " against " + std::to_string(edge));
            CHECK_NEAR(seat - rig.get("valve.inDur1mm"), r, 1e-9);
            CHECK_MSG(asMade(rig), "stopped at a lobe that is not made as asked");
            CHECK_MSG(rig.set_.said().find(in ? "gentlest ramps this lobe can have" : "steepest ramps this lobe can have") != std::string::npos, rig.set_.said());
            rig.host->release();
        }
        // typed past it: refused in the same words
        {
            EditRig rig;
            roadster(rig, 240.0, 204.0);
            const std::vector<double> before = rig.values();
            rig.type(inClose, "170");
            CHECK_MSG(rig.values() == before && rig.set_.said().find("gentlest ramps") != std::string::npos, rig.set_.said());
        }
        // from a file, outside the band: said on the page and at the handle, not carried further, moved in and given back
        {
            EditRig rig;
            roadster(rig, 264.0, 204.0);
            const std::vector<std::string> w = tee::ui::valvesWarnings(*rig.ws);
            CHECK_MSG(w.size() == 1 && w[0] == "INTAKE A RUNS 213 DEG AT 1 MM, NOT 204", w.empty() ? std::string("nothing said") : w[0]);
            CHECK_MSG(rig.set_.doubted(rig.grip(inPeak)).find("runs 213 deg at 1 mm, not 204") != std::string::npos, rig.set_.doubted(rig.grip(inPeak)));
            CHECK_MSG(rig.set_.doubted(rig.grip(exPeak)).empty(), rig.set_.doubted(rig.grip(exPeak)));
            const funkgui::Point p = rig.at(inClose);
            rig.host->press(p.x, p.y);
            rig.host->moveTo(p.x - 40.0f, p.y, 8);
            CHECK_MSG(rig.get("valve.inDurSeat") == 264.0, std::to_string(rig.get("valve.inDurSeat")));   // shorter: gentler still
            CHECK_MSG(rig.set_.said().find("already past the gentlest") != std::string::npos, rig.set_.said());
            rig.host->moveTo(p.x + 50.0f, p.y, 8);
            CHECK(rig.get("valve.inDurSeat") > 307.0 && asMade(rig));                                     // 60 is a fifth of 308
            rig.host->moveTo(p.x, p.y, 8);
            CHECK(rig.get("valve.inDurSeat") == 264.0 && rig.get("valve.inDur1mm") == 204.0);
            rig.host->release();
        }
        // the lift carries a sound cam out of the band: never stopped, and said
        {
            EditRig rig;
            roadster(rig, 240.0, 194.0);
            CHECK(asMade(rig));
            rig.set("valve.inLift", 0.0124);
            rig.host->tick(3);
            CHECK(!asMade(rig));
        }
        // the float speeds against the redline, each valve's; none without a reading
        {
            EditRig rig;
            const auto say = [&](const char* name, double rpm) {
                rig.engine.set(name, rpm * vv::kPi / 30.0);
                rig.ctx.live.reset();
                rig.host->tick(2);
                return tee::ui::valvesWarnings(*rig.ws);
            };
            CHECK(say("engine.redline", 7000.0).empty());                      // the demo's floats at 7200
            std::vector<std::string> w = say("valve.floatSpeed", 5350.0);
            CHECK_MSG(w.size() == 1 && w[0].find("INTAKE VALVES FLOAT FROM 5350") == 0, w.empty() ? std::string("nothing said") : w[0]);
            w = say("valve.floatSpeedEx", 4290.0);
            CHECK(w.size() == 2 && w[1].find("EXHAUST VALVES FLOAT FROM 4290") == 0);
            CHECK(say("engine.redline", 4000.0).empty());
        }
        // all of it at once, at both sizes: no text over text, the rest counted
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
        {
            StageRig at(tee::ui::makeValvesPilotWorkspace, size, 1.0f);
            at.demo.doc.set(at.demo.doc.find("valve.inDur1mm"), 200.0);
            at.demo.doc.set(at.demo.doc.find("valve.exDur1mm"), 200.0);
            at.demo.engine.set("engine.redline", 7000.0 * vv::kPi / 30.0);
            at.demo.engine.set("valve.floatSpeed", 5350.0 * vv::kPi / 30.0);
            at.demo.ctx.live.reset();
            at.host->tick(5);
            CHECK(tee::ui::valvesWarnings(*at.ws).size() == 3);
            const std::string why = tee::test::u2::textFaults(TEE_DRAW(*at.host), at.ws->stage(), tee::ui::valvesPanels(*at.ws));
            CHECK_MSG(why.empty(), why);
            golden(size == FrameSize::smallest ? "valves.edit.small.amber" : "valves.edit.large.amber", *at.host);
        }
        // today's stage says none of it
        {
            Rig rig(tee::ui::makeValvesWorkspace);
            rig.set("valve.inDur1mm", 200.0);
            CHECK(tee::ui::valvesWarnings(*rig.ws).empty());
        }
        return 0;
    }

    // A free valve shorter than its two flanks and a degree: run longer, about the same middle (cam.fm, CamShape::build), and said.
    VIEW_TEST(testValvesEditShort, "valves.edit.short")
    {
        EditRig rig(Kind::freeValves);
        const auto said = [&] {
            rig.host->tick(3);
            std::string all;
            for (const std::string& w : tee::ui::valvesWarnings(*rig.ws))
                if (w.find("FREE") == 0)
                    all += w + "|";
            return all;
        };
        CHECK_MSG(said().empty(), said());
        rig.set("valve.freeInOpen", 400.0);
        rig.set("valve.freeInClose", 481.0);   // two flanks of 40 and a degree: as asked
        CHECK_MSG(said().empty() && rig.set_.doubted(12).find("flanks") == std::string::npos, said());
        rig.set("valve.freeInClose", 480.0);   // one degree short of that is said
        CHECK_MSG(said() == "FREE INTAKE RUNS 81 DEG, NOT 80: ITS FLANKS NEED 40 EACH|", said());
        rig.set("valve.freeInClose", 460.0);
        CHECK_MSG(said() == "FREE INTAKE RUNS 81 DEG, NOT 60: ITS FLANKS NEED 40 EACH|", said());
        CHECK_MSG(rig.set_.doubted(12).find("runs 81 deg, not 60: its flanks need 40 each") != std::string::npos, rig.set_.doubted(12));
        CHECK_MSG(rig.set_.doubted(15).empty(), rig.set_.doubted(15));
        rig.set("valve.freeExOpen", 200.0);
        rig.set("valve.freeExClose", 230.0);
        CHECK_MSG(said().find("FREE EXHAUST RUNS 81 DEG, NOT 30") != std::string::npos, said());
        const std::string faults = tee::test::u2::textFaults(TEE_DRAW(*rig.host), rig.ws->stage(), tee::ui::valvesPanels(*rig.ws));
        CHECK_MSG(faults.empty(), faults);
        return 0;
    }

    VIEW_TEST(testValvesEditStage, "valves.edit.stage")
    {
        EditRig rig;
        const funkgui::Point p = rig.at(inPeak);
        const int g = rig.grip(inPeak);
        rig.host->press(p.x, p.y);
        rig.host->moveTo(p.x + 6.0f, p.y, 2);
        rig.engine.set("valve.stage", 1.0);
        rig.engine.set("valve.overlap", 5.0);   // the simulator's own, of the stage it runs
        rig.ctx.live.reset();
        rig.host->tick(3);
        CHECK(rig.set_.held() == g && !rig.set_.gripRect(g).isEmpty());
        rig.host->moveTo(p.x + 24.0f, p.y, 4);
        rig.host->tick(1);
        // its words are of the lobe in the hand, stage A's: 268 and 274 degrees, on the centreline now and on 116
        {
            const double centre = rig.get("valve.inCentre"), ivo = 0.5 * 268.0 - centre, evc = 0.5 * 274.0 - 116.0;
            char want[96];
            std::snprintf(want, sizeof want, "Overlap %.0f deg, Lobe separation %.1f deg", std::max(0.0, ivo + evc + rig.engine.value(rig.engine.findValue("valve.inPhase"))),
                          0.5 * (centre + 116.0));
            CHECK_MSG(tee::ui::valvesFollowWords(*rig.ws, g) == want, tee::ui::valvesFollowWords(*rig.ws, g) + ", wanted " + want);
        }
        rig.host->release();
        CHECK(rig.get("valve.inCentre") > 125.0);
        CHECK_NEAR(rig.get("valve.inCentreB"), 106.0, 1e-9);
        CHECK_NEAR(rig.get("valve.inLiftB"), 0.0138, 1e-12);
        CHECK(rig.made() == 1);
        rig.host->tick(3);
        CHECK(rig.grip(inPeak) != g && rig.grip(inPeak) >= 0);   // let go: stage B's marks stand now
        // the amber too: stage A's intake into the piston, then B in with room to spare
        {
            EditRig near;
            near.set("valve.inCentreB", 150.0);
            near.set("valve.inCentre", 90.0);
            near.host->tick(2);
            const funkgui::Point q = near.at(inPeak);
            const int a = near.grip(inPeak);
            near.host->press(q.x, q.y);
            near.host->moveTo(q.x, q.y - 40.0f, 4);
            near.host->tick(1);
            CHECK_MSG(near.set_.doubted(a).find("piston") != std::string::npos, near.set_.doubted(a));
            near.engine.set("valve.stage", 1.0);
            near.ctx.live.reset();
            near.host->tick(2);
            CHECK_MSG(near.set_.held() == a && near.set_.doubted(a).find("piston") != std::string::npos, "the words went over to stage B");
            near.host->release();
            near.host->tick(2);
            CHECK_MSG(near.set_.doubted(near.grip(inPeak)).empty(), near.set_.doubted(near.grip(inPeak)));
        }
        return 0;
    }

    // An undo right after a step by the arrows or the wheel, before its burst has rested: that step is the one undone, whole.
    VIEW_TEST(testValvesEditUndo, "valves.edit.undo")
    {
        tee::ui::DemoRig demo;
        std::string why;
        tee::ui::FrameServices services;
        services.app = demo.app;
        services.undo = [&] { demo.doc.undo(); };
        services.redo = [&] { demo.doc.redo(); };
        tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine,
                                tee::ui::slotsWithPilots({ "valves" }, why), 1100, 700);
        CHECK_MSG(why.empty(), why);
        tee::test::GestureWatch watch(frame, demo.doc, TEE_GESTURE_FAIL);
        funkgui::HeadlessHost host(watch, 0, 1.0f);
        tee::test::GestureWatch::End end;
        end.of(watch);
        frame.show(frame.find("valves"));
        host.tick(10);
        const int f = demo.doc.find("valve.inCentre");
        const double was = demo.doc.get(f);
        funkgui::KeyEvent f6;
        f6.key = funkgui::Key::f6;
        CHECK(frame.key(f6));
        PRESS_KEYS(host, "tab,right,right,right");
        CHECK_NEAR(demo.doc.get(f), was + 3.0, 1e-9);
        PRESS_KEYS(host, "cmd+z");
        CHECK(demo.doc.get(f) == was && demo.doc.depth() == 0);
        const funkgui::Point p = tee::ui::valvesHandle(frame.workspace(frame.find("valves")), inPeak);
        const int lift = demo.doc.find("valve.inLift");
        host.wheel(p.x, p.y, 1.0f);
        CHECK(demo.doc.get(f) != was || demo.doc.get(lift) != 0.0124);
        PRESS_KEYS(host, "cmd+z");
        CHECK(demo.doc.get(f) == was && demo.doc.get(lift) == 0.0124 && demo.doc.steps() == 0 && demo.doc.depth() == 0);
        return 0;
    }

    // The frame's card of a part's fields: none over the drawing at a handle's press, though the part is selected; a press on
    // the lobe beside the handle opens it as today.
    VIEW_TEST(testValvesEditCard, "valves.edit.card")
    {
        tee::ui::DemoRig demo;
        std::string why;
        tee::ui::FrameServices services;
        services.app = demo.app;
        tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine,
                                tee::ui::slotsWithPilots({ "valves" }, why), 1100, 700);
        CHECK_MSG(why.empty(), why);
        tee::test::GestureWatch watch(frame, demo.doc, TEE_GESTURE_FAIL);
        funkgui::HeadlessHost host(watch, 0, 1.0f);
        tee::test::GestureWatch::End end;
        end.of(watch);
        frame.show(frame.find("valves"));
        host.tick(10);
        const tee::ui::Workspace& ws = frame.workspace(frame.find("valves"));
        const funkgui::Point peak = tee::ui::valvesHandle(ws, inPeak);
        host.press(peak.x, peak.y);
        host.moveTo(peak.x + 12.0f, peak.y, 3);
        host.tick(5);
        CHECK(!frame.partCard().isOpen() && frame.selection().path() == "valve.intake");
        host.release();
        host.click(peak.x, peak.y + 60.0f);
        host.tick(5);
        CHECK(frame.partCard().isOpen());
        const funkgui::Point clear = tee::ui::valvesHandle(ws, inPeak);   // (one the open card does not lie over)
        CHECK(!frame.partCardItem().bounds().contains(clear));
        host.click(clear.x, clear.y);
        host.tick(5);
        CHECK(!frame.partCard().isOpen() && frame.selection().path() == "valve.intake");
        return 0;
    }

    VIEW_TEST(testValvesEditGhost, "valves.edit.ghost")
    {
        EditRig rig;
        const auto segments = [&] {
            const funkgui::PrimList& l = TEE_DRAW(*rig.host);
            return funkgui::fingerprint(l).segments;
        };
        // the same values with and without a hand on them: what differs is what the hand draws
        const funkgui::Point p = rig.at(inPeak);
        rig.host->press(p.x, p.y);
        rig.host->moveTo(p.x + 40.0f, p.y, 6);
        rig.host->tick(20);
        CHECK_NEAR(rig.set_.before(rig.set_.held()), 108.0, 1e-9);
        const int held = segments();
        rig.host->release();
        rig.host->tick(60);
        const int after = segments();
        CHECK_MSG(held > after + 100, "no ghost of the lobe: " + std::to_string(held) + " segments held, " + std::to_string(after) + " after");
        return 0;
    }

    VIEW_TEST(testValvesEditA11y, "valves.edit.a11y")
    {
        EditRig rig;
        CHECK_MSG(unnamedControls(*rig.host).empty(), unnamedControls(*rig.host));
        int sliders = 0;
        uint32_t centre = 0;
        for (const funkgui::A11yItem& it : rig.host->accessibility())
            if (it.role == funkgui::A11yRole::slider)
            {
                ++sliders;
                CHECK_MSG(!it.value.empty() && it.hi > it.lo, it.title);
                if (centre == 0 && it.title.find("Intake cam") != std::string::npos)
                {
                    centre = it.id;
                    CHECK_MSG(it.value.find("108") != std::string::npos, it.value);
                }
            }
        CHECK_MSG(sliders == 8, std::to_string(sliders) + " sliders");   // two for each peak, one for each seat mark
        CHECK(centre != 0);
        rig.ws->a11yAction(centre, funkgui::A11yAction::increment, 0.0);
        rig.host->tick(60);
        CHECK_NEAR(rig.get("valve.inCentre"), 109.0, 1e-9);
        CHECK(rig.made() == 1);
        return 0;
    }

    VIEW_TEST(testValvesEditRest, "valves.edit.rest")
    {
        EditRig rig;
        rig.host->tick(60);
        CHECK(!rig.ws->moving());
        const std::uint64_t k = rig.ws->drawKey();
        rig.host->tick(30);
        CHECK(rig.ws->drawKey() == k);
        // the pointer on a mark: something to draw, and the inspector's part lit
        const funkgui::Point p = rig.at(exClose);
        rig.host->move(p.x, p.y);
        CHECK(rig.ws->drawKey() != k);
        CHECK_MSG(rig.selection.hovered() == "valve.exhaust", rig.selection.hovered());
        // and a figure typed, which is in no value yet
        rig.host->click(p.x, p.y);
        const std::uint64_t typing = rig.ws->drawKey();
        TYPE_TEXT(*rig.host, "2");
        CHECK(rig.ws->drawKey() != typing);
        return 0;
    }

    // The pictures, at the frame's two stages: at rest, no text over other text or out of its panel; and with a hand on the
    // intake's peak, its words out.
    VIEW_TEST(testValvesEditStagePictures, "valves.edit.look")
    {
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
        {
            const std::string tag = size == FrameSize::smallest ? "small" : "large";
            StageRig at(tee::ui::makeValvesPilotWorkspace, size, 1.0f);
            for (const double stage : { 0.0, 1.0 })
            {
                at.demo.engine.set("valve.stage", stage);
                at.demo.ctx.live.reset();
                at.host->tick(5);
                const std::string why = tee::test::u2::textFaults(TEE_DRAW(*at.host), at.ws->stage(), tee::ui::valvesPanels(*at.ws));
                CHECK_MSG(why.empty(), tag + (stage > 0.5 ? ", stage B: " : ", stage A: ") + why);
                golden("valves.edit." + tag + (stage > 0.5 ? ".b" : ""), *at.host);
            }
            const funkgui::Point p = tee::ui::valvesHandle(*at.ws, inPeak);
            at.host->press(p.x, p.y);
            at.host->moveTo(p.x - 24.0f, p.y - 14.0f, 6);
            at.host->tick(30);
            golden("valves.edit." + tag + ".held", *at.host);
            at.host->release();
        }
        return 0;
    }

    // The band where the reviewer's breaks got through (docs/handoffs/ver-g.md, section 2; its four lines on the pilot after).
    VIEW_TEST(testValvesEditBandMore, "valves.edit.band.more")
    {
        const auto stopFor = [](double ramp, double lift, double fat) { return std::ceil(ramp / (1.0 - vv::rampBand(lift, fat).least)); };
        const auto pulledIn = [](EditRig& rig, int h, const char* seat) {
            const funkgui::Point p = rig.at(h);
            rig.host->press(p.x, p.y);
            rig.host->moveTo(p.x + (h == inClose ? -150.0f : 150.0f), p.y, 12);
            const double at = rig.get(seat);
            const std::string said = rig.set_.said();
            rig.host->moveTo(p.x, p.y, 6);
            rig.host->release();
            return std::pair(at, said);
        };
        // stage B's marks stop where stage B's lobe does, on a build whose two stages differ
        for (const bool intake : { true, false })
        {
            EditRig rig(Kind::stageB);
            const std::string cam = intake ? "valve.in" : "valve.ex";
            rig.set((cam + "Lift").c_str(), 0.0160);
            rig.set((cam + "LiftB").c_str(), 0.0060);
            rig.set((cam + "DurSeatB").c_str(), 260.0);
            rig.set((cam + "Dur1mmB").c_str(), 210.0);
            rig.host->tick(3);
            const double fat = rig.get(cam + "Fat"), want = stopFor(50.0, 0.0060, fat);
            CHECK_MSG(std::fabs(want - stopFor(50.0, 0.0160, fat)) >= 5.0, "the two stages' lobes stop alike: the case shows nothing");
            const auto [at, said] = pulledIn(rig, intake ? inClose : exOpen, (cam + "DurSeatB").c_str());
            CHECK_MSG(at == want, cam + ": " + std::to_string(at) + ", wanted " + std::to_string(want));
            // both figures of the sentence
            CHECK_MSG(said.find(std::to_string(static_cast<int>(want)) + " deg at the seat for " + std::to_string(static_cast<int>(want) - 50) + " deg at 1 mm") != std::string::npos, said);
        }
        // a new fatness has its own band, at once
        {
            EditRig rig;
            rig.set("valve.inLift", 0.0086);
            rig.set("valve.inDurSeat", 320.0);
            rig.set("valve.inDur1mm", 270.0);
            for (const double fat : { 0.5, 0.0, 1.0 })
            {
                rig.set("valve.inFat", fat);
                rig.host->tick(3);
                const double at = pulledIn(rig, inClose, "valve.inDurSeat").first;
                CHECK_MSG(at == stopFor(50.0, 0.0086, fat), "fatness " + std::to_string(fat) + ": " + std::to_string(at) + ", wanted " + std::to_string(stopFor(50.0, 0.0086, fat)));
            }
            CHECK(stopFor(50.0, 0.0086, 0.0) != stopFor(50.0, 0.0086, 1.0));
        }
        // stage B's lobes made otherwise are said, each by its name, though stage A runs
        {
            EditRig rig;
            rig.set("valve.inDur1mmB", 200.0);
            rig.set("valve.exDur1mmB", 200.0);
            rig.host->tick(3);
            const std::vector<std::string> w = tee::ui::valvesWarnings(*rig.ws);
            CHECK_MSG(w.size() == 2 && w[0].find("INTAKE B RUNS ") == 0 && w[1].find("EXHAUST B RUNS ") == 0, w.empty() ? std::string("nothing said") : w[0]);
        }
        // just under the redline is under it; and a reading that moves is drawn
        {
            EditRig rig;
            const auto say = [&](const char* name, double rpm) {
                rig.engine.set(name, rpm * vv::kPi / 30.0);
                rig.ctx.live.reset();
                rig.host->tick(2);
                return tee::ui::valvesWarnings(*rig.ws).size();
            };
            say("engine.redline", 7000.0);
            CHECK(say("valve.floatSpeed", 6990.0) == 1 && say("valve.floatSpeed", 7010.0) == 0);
            std::uint64_t key = rig.ws->drawKey();
            for (const char* name : { "engine.redline", "valve.floatSpeedEx" })
            {
                say(name, 6000.0);
                CHECK_MSG(rig.ws->drawKey() != key, std::string(name) + " moves and nothing is drawn again");
                key = rig.ws->drawKey();
            }
        }
        // both doubts at once: the piston, and the lobe made otherwise
        {
            EditRig rig;
            rig.set("valve.inDur1mm", 200.0);
            rig.set("valve.inCentre", 80.0);
            rig.set("valve.inLift", 0.0180);
            rig.host->tick(3);
            const std::string d = rig.set_.doubted(rig.grip(inPeak));
            CHECK_MSG(d.find("piston") != std::string::npos && d.find("; runs ") != std::string::npos, d);
        }
        return 0;
    }

    // Delete on a free valve's peak; and the lobe as it was, drawn where it was: every piece of it over the one drawn before
    // the hand took it.
    VIEW_TEST(testValvesEditGhostWas, "valves.edit.ghost.was")
    {
        for (const bool intake : { true, false })
        {
            EditRig rig(Kind::freeValves);
            const char *open = intake ? "valve.freeInOpen" : "valve.freeExOpen", *close = intake ? "valve.freeInClose" : "valve.freeExClose";
            const double o = rig.get(open), c = rig.get(close);
            rig.set(open, o + 31.0);
            rig.set(close, c + 31.0);
            rig.host->tick(3);
            PRESS_KEYS(*rig.host, intake ? "tab,delete" : "tab,tab,tab,tab,delete");
            CHECK_MSG(rig.get(open) == o && rig.get(close) == c, std::to_string(rig.get(open)) + " to " + std::to_string(rig.get(close)));
        }
        const tee::ui::look::Palette p = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0));
        const auto packed = [](funkgui::Col c) {
            return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
        };
        for (const Kind kind : { Kind::stageA, Kind::freeValves })
            for (int h = inPeak; h <= exClose; ++h)
            {
                EditRig rig(kind);
                rig.engine.set("valve.inPhase", 0.0);
                rig.engine.set("valve.exPhase", 0.0);
                rig.ctx.live.reset();
                rig.host->tick(3);
                const auto pieces = [&](funkgui::Col ink) {
                    std::vector<funkgui::Point> at;
                    for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                        if (static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::segment) && g.c0 == packed(ink))
                            at.push_back({ 0.5f * (g.x0 + g.x1), 0.5f * (g.y0 + g.y1) });
                    return at;
                };
                const std::string where = std::string(kind == Kind::stageA ? "a cam" : "free") + ", handle " + std::to_string(h);
                const bool intake = h < exPeak;
                const std::vector<funkgui::Point> lobe = pieces(intake ? p.cold : p.hot);
                const funkgui::Point from = rig.at(h);
                rig.host->press(from.x, from.y);
                rig.host->moveTo(from.x + 24.0f, from.y - (h % 3 == 0 ? 12.0f : 0.0f), 6);
                rig.host->tick(3);
                const std::vector<funkgui::Point> was = pieces(p.over(intake ? p.cold : p.hot, 0.6f));
                int off = 0;
                for (const funkgui::Point& q : was)
                    off += std::none_of(lobe.begin(), lobe.end(), [&](const funkgui::Point& l) { return std::fabs(l.x - q.x) < 0.3f && std::fabs(l.y - q.y) < 0.3f; });
                CHECK_MSG(was.size() > 100 && off == 0, where + ": " + std::to_string(off) + " of " + std::to_string(was.size()) + " pieces lie off the lobe that was");
                rig.host->release();
            }
        return 0;
    }
}
