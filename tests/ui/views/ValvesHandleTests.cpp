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
// A drag may land on round steps (the shared handle's do; the first ones wrote whatever the pixel gave), so an amount is
// held to half a step: half a degree, 0.05 mm of lift.
#include "ViewKit.h"

#include "views/engine/EngineModel.h"
#include "views/valves/ValvesDemo.h"
#include "views/valves/ValvesModel.h"
#include "views/valves/ValvesWorkspace.h"

#include <map>

namespace tee::test::u2
{
    void makeTwoStroke(tee::ui::MemoryDoc& doc, int cylinders);
}

namespace
{
    using namespace tee::test::views;
    namespace vv = tee::ui::valves;

    struct Stage
    {
        const char* name;
        tee::ui::WorkspaceFactory make;
    };
    const std::vector<Stage>& stages()
    {
        static const std::vector<Stage> all = { { "today's", tee::ui::makeValvesWorkspace } };
        return all;
    }

    constexpr double kHalfDegree = 0.5 + 0.01, kHalfLift = 0.00005 + 0.000005;   // half a step, and the pixel's rounding
    enum Which : int { inPeak, inOpen, inClose, exPeak, exOpen, exClose };
    enum class Kind { stageA, stageB, freeValves };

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
        std::unique_ptr<funkgui::HeadlessHost> host;
        int steps0 = 0;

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
            engine.set("valve.stage", kind == Kind::stageB ? 1.0 : 0.0);
            if (kind == Kind::freeValves)
            {
                set("valve.inKind", 1.0);
                set("valve.exKind", 1.0);
            }
            ws = make(ctx);
            host = std::make_unique<funkgui::HeadlessHost>(*ws, 0, 1.0f);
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
            const std::string where = std::string(stage.name) + (kind == Kind::stageA ? ", stage A" : kind == Kind::stageB ? ", stage B" : ", free")
                                    + ", handle " + std::to_string(h) + (dy > 0.0f ? ", down" : ", up");
            const bool intake = h < exPeak, freeValve = kind == Kind::freeValves;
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
            for (const Kind k : { Kind::stageA, Kind::stageB, Kind::freeValves })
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
            // 11 px, above it and to either side: taken just inside that, not just outside
            for (const int h : { inPeak, inClose })
                for (const auto [x, y] : { std::pair{ 0.0f, -1.0f }, { 1.0f, 0.0f }, { -1.0f, 0.0f } })
                {
                    const std::string where = std::string(s.name) + ", handle " + std::to_string(h) + ", towards " + std::to_string(x) + " " + std::to_string(y);
                    CHECK_MSG(moved(10.0f * x, 10.0f * y, h), where);
                    CHECK_MSG(!moved(12.0f * x, 12.0f * y, h), where);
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
                CHECK_MSG(rig.get("valve.inDurSeat") == 140.0, s.name);
                rig.host->moveTo(p.x - static_cast<float>(230.0 / perPx), p.y, 10);   // 96 degrees past it
                CHECK_MSG(std::fabs(rig.get("valve.inDurSeat") - 192.0) <= kHalfDegree, std::string(s.name) + ": " + std::to_string(rig.get("valve.inDurSeat")));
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
                    funkgui::HeadlessHost host(*ws, 0, 1.0f);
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
                            CHECK_MSG(std::fabs(rig.get(cam + "DurSeat") - (out > 0.0f ? 360.0 : 140.0)) < 1e-9, where);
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
            funkgui::HeadlessHost host(frame, 0, 1.0f);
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
