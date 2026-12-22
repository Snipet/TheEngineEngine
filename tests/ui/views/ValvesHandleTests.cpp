// tests/ui/views/ValvesHandleTests.cpp: what a hand on VALVES' cam editor does (package IE-C; docs/plan/
// interactive-editing.md sections 3 and 4). Written against the handles VALVES draws itself, before the shared handle
// (ui/kit/handles/) is put under them: every case runs on each stage of stages(), so the same lines hold both.
//
//   valves.handles.moves    each of the six handles (a ring at each peak, a mark at each seat event), on stage A, on
//                           stage B and on free valves: which fields move, by how much, no other; written at every
//                           step of the hand, not at its release; one step of undo, which puts every value back
//   valves.handles.scale    the lift's scale stands still while a hand is on a handle, and refits after
//   valves.handles.reach    the nearest handle takes the press, and only within its reach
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
