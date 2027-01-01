// tests/ui/views/ValvesSecondEventTests.cpp: a second exhaust event the engine does not start with is said in amber on VALVES
// (package IE-C; the rule is V's, docs/handoffs/v-cams-start.md, section 7).
//
//   valves.second.rule     where it is said and in which words, at each edge of the window; whatever the lift; not when the
//                          event is off or under the Reference model
//   valves.second.line     drawn whole on both stages, or in fewer words where the whole has no room, never as a bare count, at
//                          every size of the window; first of the lines; gone when the event is moved or turned off
//   valves.second.spoken   a screen reader has it whole, is told when it comes and goes, and has the pilot's other lines too,
//                          as the build or the simulator moves them
//   valves.axis.follows    the lift's axis follows the build, though it is made only when the build has moved
#include "ViewKit.h"

#include "app/Look.h"
#include "views/valves/ValvesModel.h"
#include "views/valves/ValvesWorkspace.h"

#include <algorithm>
#include <cmath>

namespace
{
    using namespace tee::test::views;
    namespace vv = tee::ui::valves;
    using vv::AuxFault;

    uint32_t packed(funkgui::Col c)
    {
        return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
    }
    int letters(const std::string& t) { return static_cast<int>(std::count_if(t.begin(), t.end(), [](char c) { return c != ' '; })); }

    void set(StageRig& rig, const char* path, double v)
    {
        const int f = rig.demo.doc.find(path);
        CHECK_MSG(f >= 0, path);
        rig.demo.doc.set(f, v);
    }

    VIEW_TEST(testValvesSecondRule, "valves.second.rule")
    {
        StageRig rig(tee::ui::makeValvesWorkspace, FrameSize::smallest, 1.0f);
        CHECK(vv::auxFault(rig.demo.doc) == AuxFault::none);   // (off, as it comes)
        set(rig, "valve.model", 1.0);
        set(rig, "valve.auxOn", 1.0);
        CHECK(vv::auxFault(rig.demo.doc) == AuxFault::cannotStart);   // on, at its own defaults
        struct At
        {
            double open, dur;
            AuxFault says;
        };
        for (const At& a : { At{ 680, 60, AuxFault::cannotStart }, { 660, 60, AuxFault::cannotStart }, { 659, 60, AuxFault::mayNotStart }, { 0, 20, AuxFault::cannotStart },
                             { 720, 20, AuxFault::cannotStart }, { 1, 20, AuxFault::mayNotStart }, { 40, 20, AuxFault::mayNotStart }, { 59, 60, AuxFault::mayNotStart }, { 60, 60, AuxFault::none },
                             { 601, 60, AuxFault::mayNotStart }, { 600, 60, AuxFault::none }, { 580, 60, AuxFault::none }, { 470, 190, AuxFault::none }, { 470, 191, AuxFault::mayNotStart },
                             { 460, 60, AuxFault::breathesExhaust }, { 461, 60, AuxFault::none }, { 400, 60, AuxFault::breathesExhaust }, { 399, 60, AuxFault::none },
                             { 460, 200, AuxFault::breathesExhaust }, { 300, 160, AuxFault::breathesExhaust }, { 200, 100, AuxFault::none } })
            for (const double lift : { 0.0005, 0.01 })
            {
                set(rig, "valve.auxOpen", a.open);
                set(rig, "valve.auxDur", a.dur);
                set(rig, "valve.auxLift", lift);
                CHECK_MSG(vv::auxFault(rig.demo.doc) == a.says, std::to_string(a.open) + " for " + std::to_string(a.dur) + ": " + std::to_string(static_cast<int>(vv::auxFault(rig.demo.doc))));
            }
        set(rig, "valve.auxOpen", 680.0);
        set(rig, "valve.auxDur", 60.0);
        set(rig, "valve.model", 0.0);
        CHECK(vv::auxFault(rig.demo.doc) == AuxFault::none);   // the Reference model does not read it
        set(rig, "valve.model", 1.0);
        CHECK(vv::auxFault(rig.demo.doc) == AuxFault::cannotStart);
        set(rig, "valve.auxOn", 0.0);
        CHECK(vv::auxFault(rig.demo.doc) == AuxFault::none);
        // (on a rotary and a two-stroke, and over the shipped builds: ui.build.valves.second)
        return 0;
    }

    VIEW_TEST(testValvesSecondLine, "valves.second.line")
    {
        const funkgui::Col amber = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0)).warning;
        for (const auto make : { tee::ui::makeValvesWorkspace, tee::ui::makeValvesPilotWorkspace })
        {
            const std::string on = make == tee::ui::makeValvesWorkspace ? "today's stage" : "the pilot's";
            StageRig rig(make, FrameSize::large, 1.0f);
            set(rig, "valve.model", 1.0);
            set(rig, "valve.inCentre", 125.0);   // (room over the piston: nothing else amber)
            set(rig, "valve.exCentre", 125.0);
            const auto drawn = [&] {
                rig.host->tick(3);
                int n = 0;
                for (const funkgui::Prim& g : TEE_DRAW(*rig.host).prims)
                    n += static_cast<int>(g.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && g.c0 == packed(amber);
                return n;
            };
            struct Said
            {
                double open;
                const char *whole, *brief;
            };
            const Said all[] = { { 680, "SECOND EXHAUST EVENT LETS THE COMPRESSION OUT AT THE FIRING TOP: THE ENGINE CANNOT START. MOVE IT OR TURN IT OFF", "CANNOT START: SECOND EXHAUST EVENT AT THE FIRING TOP" },
                                 { 630, "SECOND EXHAUST EVENT LETS THE COMPRESSION OUT NEAR THE FIRING TOP: THE ENGINE MAY NOT START. MOVE IT OR TURN IT OFF", "MAY NOT START: SECOND EXHAUST EVENT NEAR THE FIRING TOP" },
                                 { 430, "SECOND EXHAUST EVENT IS OPEN AS THE ENGINE BREATHES IN: IT MAY NOT START OR IDLE. MOVE IT OR TURN IT OFF", "MAY NOT START: SECOND EXHAUST EVENT IN THE INTAKE STROKE" } };
            int whole = 0, brief = 0;
            for (int w = 1100; w <= 2000; w += 75)
            {
                const int h = 700 + (w - 1100) / 3;
                rig.host->resize(w, h);
                rig.ws->place(tee::ui::AppFrame::stageFor(w, h));
                set(rig, "valve.auxOn", 0.0);
                const int calm = drawn();   // (amber of other things)
                set(rig, "valve.auxOn", 1.0);
                for (const Said& s : all)
                {
                    set(rig, "valve.auxOpen", s.open);
                    const int n = drawn() - calm;
                    const std::vector<std::string> says = tee::ui::valvesWarnings(*rig.ws);
                    const std::string at = on + ", " + std::to_string(w) + " x " + std::to_string(h) + ", opening at " + std::to_string(s.open);
                    CHECK_MSG(!says.empty() && says[0] == s.whole, at + ": \"" + (says.empty() ? "" : says[0]) + "\"");
                    CHECK_MSG(n == letters(s.whole) || n == letters(s.brief), at + ": " + std::to_string(n) + " amber letters");
                    (n == letters(s.whole) ? whole : brief) += 1;
                }
                set(rig, "valve.auxOpen", 590.0);
                CHECK_MSG(drawn() == calm && tee::ui::valvesWarnings(*rig.ws).empty(), on + ": moved out of the way, and said still");
            }
            std::printf("  %s: whole %d times, in fewer words %d\n", on.c_str(), whole, brief);
            CHECK_MSG(whole > 0 && brief > 0, on + ": one of the two is never drawn");
        }
        // before the pilot's own lines, which are counted where they have no room
        StageRig rig(tee::ui::makeValvesPilotWorkspace, FrameSize::large, 1.0f);
        set(rig, "valve.model", 1.0);
        set(rig, "valve.inDur1mm", 150.0);
        rig.host->tick(3);
        CHECK(tee::ui::valvesWarnings(*rig.ws).size() == 1);
        set(rig, "valve.auxOn", 1.0);
        const std::vector<std::string> two = tee::ui::valvesWarnings(*rig.ws);
        CHECK_MSG(two.size() == 2 && two[0].rfind("SECOND EXHAUST EVENT", 0) == 0 && two[1].rfind("INTAKE", 0) == 0, std::to_string(two.size()) + " lines");
        return 0;
    }

    // The lift's axis is made again when the build moves, however it moves, and not for every frame: a lobe's top stands under the
    // plot's, at the same share of it, for a lift set and for one let go of after a drag.
    VIEW_TEST(testValvesAxisFollows, "valves.axis.follows")
    {
        for (const auto make : { tee::ui::makeValvesWorkspace, tee::ui::makeValvesPilotWorkspace })
        {
            StageRig rig(make, FrameSize::large, 1.0f);
            set(rig, "valve.model", 1.0);
            const auto higher = [&](double lift) {
                for (const char* f : { "valve.inLift", "valve.exLift", "valve.inLiftB", "valve.exLiftB" })   // (the greatest of them makes the axis)
                    set(rig, f, lift);
                rig.host->tick(2);
                return tee::ui::valvesHandle(*rig.ws, 0).y;
            };
            const float low = higher(0.008), high = higher(0.014);
            CHECK_MSG(std::fabs(low - high) < 0.01f, "the top of an 8 mm lobe at " + std::to_string(low) + ", of a 14 mm one at " + std::to_string(high));
            // a drag holds the axis, and its end lets it follow
            const funkgui::Point top = tee::ui::valvesHandle(*rig.ws, 0);
            rig.host->press(top.x, top.y);
            rig.host->moveTo(top.x, top.y - 40.0f, 5);
            const float held = tee::ui::valvesHandle(*rig.ws, 0).y;
            CHECK_MSG(std::fabs(held - top.y + 40.0f) < 2.0f, "the mark is not under the hand: " + std::to_string(held - top.y));
            rig.host->release();
            rig.host->tick(3);
            CHECK_MSG(std::fabs(tee::ui::valvesHandle(*rig.ws, 0).y - high) < 0.01f, "let go, the axis stands as it was: " + std::to_string(tee::ui::valvesHandle(*rig.ws, 0).y));
        }
        return 0;
    }

    VIEW_TEST(testValvesSecondSpoken, "valves.second.spoken")
    {
        for (const auto make : { tee::ui::makeValvesWorkspace, tee::ui::makeValvesPilotWorkspace })
        {
            const bool pilot = make == tee::ui::makeValvesPilotWorkspace;
            StageRig rig(make, FrameSize::smallest, 1.0f);
            set(rig, "valve.model", 1.0);
            rig.host->tick(3);
            const auto heard = [&] {
                std::vector<funkgui::A11yItem> out;
                for (const funkgui::A11yItem& it : rig.host->accessibility())
                    if (it.title.rfind("Check: ", 0) == 0)
                        out.push_back(it);
                return out;
            };
            CHECK(heard().empty());
            std::uint32_t told = rig.ws->a11yRevision();
            const auto news = [&](const char* when) {
                rig.host->tick(3);
                CHECK_MSG(rig.ws->a11yRevision() != told, std::string(when) + ": a screen reader is not told");
                told = rig.ws->a11yRevision();
            };
            set(rig, "valve.auxOn", 1.0);
            news("on");
            std::vector<funkgui::A11yItem> items = heard();
            CHECK_MSG(items.size() == 1 && items[0].title == "Check: Second exhaust event lets the compression out at the firing top: the engine cannot start. Move it or turn it off",
                      std::to_string(items.size()) + " items, \"" + (items.empty() ? "" : items[0].title) + "\"");
            if (!items.empty())
                CHECK(items[0].role == funkgui::A11yRole::staticText && items[0].readOnly && rig.ws->stage().contains({ items[0].bounds.x, items[0].bounds.y }) && items[0].bounds.w > 200.0f);
            rig.host->tick(30);
            CHECK_MSG(rig.ws->a11yRevision() == told, "told again of nothing new");
            for (const funkgui::A11yItem& it : rig.host->accessibility())   // (its id is nobody else's, past every item's)
                CHECK(it.title.rfind("Check: ", 0) == 0 || (!items.empty() && it.id < items[0].id));
            if (pilot)   // a line more, which the smallest window has no room for
            {
                set(rig, "valve.inDur1mm", 150.0);
                news("two");
                items = heard();
                CHECK_MSG(items.size() == 2 && items[1].title.rfind("Check: Intake", 0) == 0 && items[1].id != items[0].id, std::to_string(items.size()) + " items");
                for (const funkgui::A11yItem& it : rig.host->accessibility())   // (their ids are nobody else's)
                    CHECK(it.title.rfind("Check: ", 0) == 0 || (!items.empty() && it.id != items[0].id && it.id != items.back().id));
            }
            set(rig, "valve.auxOn", 0.0);
            news("off");
            CHECK(heard().size() == (pilot ? 1u : 0u));
            if (pilot)   // what the simulator says alone moves: the build stands
            {
                const auto floats = [&](double rpm) {
                    rig.demo.engine.set("engine.redline", 6000.0 * vv::kPi / 30.0);
                    rig.demo.engine.set("valve.floatSpeed", rpm * vv::kPi / 30.0);
                    rig.demo.ctx.live.reset();
                };
                floats(9000.0);
                rig.host->tick(3);
                told = rig.ws->a11yRevision();
                floats(5350.0);
                news("floats");
                items = heard();
                CHECK_MSG(items.size() == 2 && items[0].title.rfind("Check: Intake valves float from 5350", 0) == 0, items.empty() ? "nothing" : items[0].title);
                floats(9000.0);
                news("floats no more");
                CHECK(heard().size() == 1);
                rig.demo.engine.set("engine.redline", 9500.0 * vv::kPi / 30.0);   // (the redline alone, over it)
                rig.demo.ctx.live.reset();
                news("the redline over the float");
                CHECK(heard().size() == 2);
                CHECK(rig.demo.units.choose(tee::ui::Quantity::rotation, "rad/s"));   // (and the units alone)
                news("in other units");
                items = heard();
                CHECK_MSG(items.size() == 2 && items[0].title.find("rpm") == std::string::npos, items.empty() ? "nothing" : items[0].title);
            }
        }
        return 0;
    }
}
