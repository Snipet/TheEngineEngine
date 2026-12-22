// tests/ui/views/ValvesHeadTests.cpp: the head from below on VALVES' pilot stage (package IE-C; the drawing is IE-H's,
// HeadBelowTests.cpp): each kind of valve taken by its rim.
//
//   valves.edit.head.place   where it stands: a tab on the small stage, a panel of its own on the large, a tab of the bench's
//                            on one wide and low; never under 300 x 180 px; gone with a two-stroke; no text over text
//   valves.edit.head.drag    the rim follows the hand, for two to five valves, either kind, at each place; one field, one step
//   valves.edit.head.stops   the bore and the least, said; under 10 mm amber; the simulator's own size as a drag's start and Delete's end; a
//                            valve stated over the bore comes away from it at once
//   valves.edit.head.touch   valves that touch: amber words, and the hand goes on
//   valves.edit.head.keys    the keyboard alone: from the cams to the rims, a step, a typed size, on to the buttons
//   valves.edit.head.look    the pictures: on the small stage, and held on the large
#include "ViewKit.h"

#include "app/Look.h"
#include "app/ViewWorkspace.h"
#include "kit/handles/Handles.h"
#include "views/engine/EngineModel.h"
#include "views/valves/HeadBelow.h"
#include "views/valves/ValvesDemo.h"
#include "views/valves/ValvesWorkspace.h"

namespace tee::test::u2
{
    void makeTwoStroke(tee::ui::MemoryDoc& doc, int cylinders);
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels);
}

namespace
{
    using namespace tee::test::views;
    namespace vv = tee::ui::valves;

    constexpr int kIn = 18, kEx = 19;   // in the set: after the cams' three times six

    uint32_t packed(funkgui::Col c)
    {
        return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
    }

    // The pilot's stage, its head shown.
    struct HeadRig : StageRig
    {
        tee::ui::HandleSet& set_;
        int steps0 = 0;

        explicit HeadRig(FrameSize size, const tee::ui::DemoHooks& hooks = true) : StageRig(tee::ui::makeValvesPilotWorkspace, size, 1.0f, 4.6, hooks), set_(*tee::ui::valvesHandles(*ws)) { show(); }
        HeadRig(int w, int h) : StageRig(tee::ui::makeValvesPilotWorkspace, w, h, 1.0f), set_(*tee::ui::valvesHandles(*ws)) { show(); }
        void show()
        {
            press("Head");
            steps0 = demo.doc.steps();
        }
        // The stage's button of that name, pressed where there is one.
        bool press(const std::string& name)
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.title == name && it.visible && it.bounds.w > 0.0f)
                {
                    host->press(it.bounds.centreX(), it.bounds.centreY());
                    host->release();
                    host->moveTo(1.0f, 1.0f);
                    host->tick(30);
                    return true;
                }
            return false;
        }
        double get(const char* path) const { return demo.doc.get(demo.doc.find(path)); }
        void set(const char* path, double v)
        {
            demo.doc.set(demo.doc.find(path), v);
            host->tick(2);
            steps0 = demo.doc.steps();
        }
        int made() const { return demo.doc.steps() - steps0; }
        vv::HeadSizes head() const { return vv::headOf(demo.doc); }
        funkgui::Point rim(bool intake) const
        {
            const vv::HeadPlaces p = vv::placesOf(head(), tee::ui::valvesHeadPlace(*ws));
            return intake ? p.in.rim : p.ex.rim;
        }
    };

    VIEW_TEST(testValvesHeadPlace, "valves.edit.head.place")
    {
        const auto faults = [](HeadRig& r) { return tee::test::u2::textFaults(TEE_DRAW(*r.host), r.ws->stage(), tee::ui::valvesPanels(*r.ws)); };
        const auto fits = [&](HeadRig& r, const std::string& what) {
            const funkgui::Rect at = tee::ui::valvesHeadPlace(*r.ws);
            std::printf("  %s: %g x %g px at %g, %g\n", what.c_str(), at.w, at.h, at.x, at.y);
            CHECK_MSG(at.w >= 300.0f && at.h >= 180.0f, what);
            CHECK_MSG(r.set_.gripRect(kIn).w > 0.0f && r.set_.gripRect(kEx).w > 0.0f, what);
            CHECK_MSG(faults(r).empty(), what + ": " + faults(r));
        };
        {
            // the small stage: a fourth tab, the bench's panel until it is pressed and after another is
            StageRig fresh(tee::ui::makeValvesPilotWorkspace, FrameSize::smallest, 1.0f);
            CHECK(tee::ui::valvesHeadPlace(*fresh.ws).w == 0.0f);
            HeadRig r(FrameSize::smallest);
            fits(r, "small");
            const funkgui::Point rim = r.rim(true);
            CHECK(r.set_.contains(rim));
            CHECK(r.press("Bench"));
            CHECK(tee::ui::valvesHeadPlace(*r.ws).w == 0.0f);
            CHECK(!r.set_.contains(rim));   // no handle over the bench
        }
        {
            // the large: its own panel, no tab
            HeadRig r(FrameSize::large);
            fits(r, "large");
            // the pointer on a rim is on the head, and no cam lights up
            for (const bool intake : { true, false })
            {
                r.host->moveTo(r.rim(intake).x, r.rim(intake).y);
                r.host->tick(1);
                CHECK_MSG(r.demo.selection.hovered() == "valve.head", r.demo.selection.hovered());
            }
            CHECK(!r.press("Head") && !r.press("Bench"));
        }
        {
            // wide and low: the bench's panel, by two tabs
            HeadRig r(1100, 640);
            fits(r, "wide and low");
            CHECK(r.press("Bench"));
            CHECK(tee::ui::valvesHeadPlace(*r.ws).w == 0.0f);
            CHECK_MSG(faults(r).empty(), faults(r));
        }
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
        {
            // a two-stroke has no valves: the panel it had is given back, and its tab
            HeadRig r(size, tee::ui::DemoHooks::of({ "valves", "engine" }));
            CHECK(tee::ui::valvesHeadPlace(*r.ws).w > 0.0f);
            tee::test::u2::makeTwoStroke(r.demo.doc, 1);
            r.host->tick(30);
            CHECK(tee::ui::valvesHeadPlace(*r.ws).w == 0.0f && !r.press("Head"));
            CHECK_MSG(faults(r).empty(), faults(r));
            if (size == FrameSize::smallest)
            {
                // the tab it was on is gone: the first of the two-stroke's is what the panel shows
                r.host->press(500.0f, 500.0f);
                r.host->release();
                CHECK_MSG(r.demo.selection.is("valve.powervalve"), r.demo.selection.path());
            }
        }
        // today's stage has none of it
        StageRig today(tee::ui::makeValvesWorkspace, FrameSize::large, 1.0f);
        CHECK(tee::ui::valvesHeadPlace(*today.ws).w == 0.0f);
        return 0;
    }

    VIEW_TEST(testValvesHeadDrag, "valves.edit.head.drag")
    {
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
            for (int valves = 2; valves <= 5; ++valves)
                for (const bool intake : { true, false })
                    for (const float dx : { 9.0f, -9.0f })
                    {
                        HeadRig r(size);
                        r.set("valve.valves", valves);
                        const std::string what = std::to_string(valves) + (intake ? " intake" : " exhaust") + (dx > 0.0f ? " right" : " left");
                        const double in0 = r.get("valve.dIn"), ex0 = r.get("valve.dEx"), d0 = intake ? r.head().in.d : r.head().ex.d;
                        const funkgui::Point p = r.rim(intake);
                        r.host->press(p.x, p.y);
                        r.host->moveTo(p.x + dx, p.y, 6);
                        CHECK_MSG(r.set_.held() == (intake ? kIn : kEx), what + ": holds " + std::to_string(r.set_.held()));
                        r.host->tick(2);
                        const double d = intake ? r.head().in.d : r.head().ex.d;
                        // it grows towards the other kind; the rim is where the hand is, within half a millimetre's step
                        CHECK_MSG((d > d0) == ((dx > 0.0f) == intake), what);
                        const double pxPerM = vv::placesOf(r.head(), tee::ui::valvesHeadPlace(*r.ws)).pxPerM;
                        CHECK_MSG(std::fabs(r.rim(intake).x - (p.x + dx)) <= 0.0005 * pxPerM * 1.0 + 0.6, what + ": " + std::to_string(r.rim(intake).x - p.x));
                        CHECK_NEAR(d * 1000.0, std::round(d * 1000.0), 1e-6);
                        CHECK(r.demo.selection.is("valve.head"));
                        r.host->release();
                        CHECK_MSG(r.made() == 1, what);
                        CHECK_MSG((intake ? r.get("valve.dEx") == ex0 : r.get("valve.dIn") == in0), what);
                        r.demo.doc.undo();
                        CHECK_MSG(r.get("valve.dIn") == in0 && r.get("valve.dEx") == ex0, what);
                    }
        return 0;
    }

    VIEW_TEST(testValvesHeadStops, "valves.edit.head.stops")
    {
        for (const bool intake : { true, false })
        {
            const char* field = intake ? "valve.dIn" : "valve.dEx";
            HeadRig r(FrameSize::large);
            r.set("valve.valves", 2);
            const int g = intake ? kIn : kEx;
            const double bore = r.head().bore, own = intake ? r.head().in.d : r.head().ex.d;
            CHECK(r.get(field) == 0.0 && r.set_.derivedNow(g));
            const funkgui::Point p = r.rim(intake);
            const float way = intake ? 1.0f : -1.0f;
            r.host->press(p.x, p.y);
            r.host->moveTo(p.x + way * 280.0f, p.y, 20);
            const double most = std::min(bore, r.demo.doc.info(r.demo.doc.find(field)).max);
            CHECK_NEAR(r.get(field), most, 0.0005);
            CHECK(r.get(field) <= most);
            CHECK_MSG(r.set_.said().find(most < bore ? "the most it takes" : "used at the bore") != std::string::npos, r.set_.said());
            // the edge it stands at is hatched on the side the rim cannot go: right of an intake's, left of an exhaust's
            const auto hatched = [&] {
                r.host->tick(1);
                const uint32_t amber = packed(tee::ui::look::Palette::of(funkgui::Theme::byIndex(0)).warning);
                const float at = r.set_.gripRect(g).centreX();
                int side = 0;
                for (const funkgui::Prim& q : TEE_DRAW(*r.host).prims)
                    if (static_cast<int>(q.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::segment) && q.c0 == amber && std::fabs(0.5f * (q.x0 + q.x1) - at) < 20.0f)
                        side += 0.5f * (q.x0 + q.x1) > at ? 1 : -1;
                return side;
            };
            CHECK_MSG(hatched() * (intake ? 1 : -1) >= 5, std::to_string(hatched()));
            r.host->moveTo(p.x - way * 280.0f, p.y, 20);
            CHECK_NEAR(r.get(field), 0.001, 1e-9);
            CHECK_MSG(r.set_.said().find("simulator's own") != std::string::npos, r.set_.said());
            CHECK_MSG(hatched() * (intake ? 1 : -1) <= -5, std::to_string(hatched()));
            // the simulator runs so small a valve as it is stated: a doubt, no stop
            r.host->tick(1);
            CHECK_MSG(r.set_.doubted(g).find("under 10") != std::string::npos, r.set_.doubted(g));
            // back where it was taken, no doubt left: the simulator's own again, not that size stated
            r.host->moveTo(p.x, p.y, 20);
            r.host->release();
            r.host->tick(1);
            CHECK(r.get(field) == 0.0 && r.made() == 0 && r.set_.doubted(g).empty());
            // stated, then Delete
            r.host->press(p.x, p.y);
            r.host->moveTo(p.x + way * 10.0f, p.y, 5);
            r.host->release();
            CHECK(r.get(field) > own && !r.set_.derivedNow(g));
            PRESS_KEYS(*r.host, "tab,tab,tab,tab,tab,tab,tab,tab");   // (by Tab: a press on a handle leaves the keys to the driver)
            if (!intake)
                PRESS_KEYS(*r.host, "tab");
            CHECK(r.set_.focused() == g);
            PRESS_KEYS(*r.host, "delete");
            CHECK_MSG(r.get(field) == 0.0, std::to_string(r.get(field)) + ", on " + std::to_string(r.set_.focused()));
        }
        // stated over the bore (a file's): it stands at the bore, and comes away from it with the hand's first pixels
        HeadRig r(FrameSize::large);
        r.set("engine.bore", 0.060);
        r.set("valve.dIn", 0.078);
        CHECK_NEAR(r.head().bore, 0.060, 1e-9);
        const funkgui::Point p = r.rim(true);
        r.host->press(p.x, p.y);
        r.host->moveTo(p.x - 12.0f, p.y, 4);
        r.host->tick(2);
        CHECK_MSG(r.get("valve.dIn") < 0.0595 && r.get("valve.dIn") > 0.045, std::to_string(r.get("valve.dIn")));
        CHECK_NEAR(r.rim(true).x, p.x - 12.0f, 2.5);
        r.host->moveTo(p.x + 40.0f, p.y, 8);
        CHECK_NEAR(r.get("valve.dIn"), 0.060, 1e-9);
        CHECK_MSG(r.set_.said().find("used at the bore, 60") != std::string::npos, r.set_.said());
        r.host->release();
        return 0;
    }

    VIEW_TEST(testValvesHeadTouch, "valves.edit.head.touch")
    {
        HeadRig r(FrameSize::large);
        r.set("valve.valves", 4);
        r.host->tick(2);
        CHECK_MSG(r.set_.doubted(kIn).empty() && !vv::planOf(r.head()).touching, r.set_.doubted(kIn));
        const funkgui::Point p = r.rim(true);
        r.host->press(p.x, p.y);
        r.host->moveTo(p.x + 30.0f, p.y, 6);
        r.host->tick(1);
        const double d = r.get("valve.dIn");
        CHECK(vv::planOf(r.head()).touching);
        CHECK_MSG(r.set_.doubted(kIn).find("touch") != std::string::npos, r.set_.doubted(kIn));
        r.host->moveTo(p.x + 36.0f, p.y, 4);
        CHECK(r.get("valve.dIn") > d);
        r.host->release();
        return 0;
    }

    VIEW_TEST(testValvesHeadKeys, "valves.edit.head.keys")
    {
        HeadRig r(FrameSize::smallest);
        // Tab: off the button pressed, the stage's last; then the six cams, the two rims, the buttons
        PRESS_KEYS(*r.host, "tab,tab,tab,tab,tab,tab,tab,tab");
        r.host->tick(1);
        CHECK_MSG(r.set_.focused() == kIn && r.demo.selection.is("valve.head"), std::to_string(r.set_.focused()));
        const double d = r.head().in.d;
        PRESS_KEYS(*r.host, "right");
        r.host->tick(60);
        CHECK_MSG(r.get("valve.dIn") > d && r.get("valve.dIn") < d + 0.0016, std::to_string(r.get("valve.dIn")));
        TYPE_TEXT(*r.host, "31");
        PRESS_KEYS(*r.host, "return");
        CHECK_NEAR(r.get("valve.dIn"), 0.031, 1e-9);
        CHECK(r.made() == 2);
        PRESS_KEYS(*r.host, "tab");
        CHECK(r.set_.focused() == kEx);
        // Right is wider, as for every handle, though the exhaust's rim goes left as it grows
        const double e = r.head().ex.d;
        PRESS_KEYS(*r.host, "right");
        r.host->tick(60);
        CHECK(r.get("valve.dEx") > e);
        PRESS_KEYS(*r.host, "tab");
        CHECK(!r.set_.takesAllKeys());   // the buttons
        return 0;
    }

    VIEW_TEST(testValvesHeadLook, "valves.edit.head.look")
    {
        const auto check = [](HeadRig& r, const char* name) {
            const std::string why = tee::test::u2::textFaults(TEE_DRAW(*r.host), r.ws->stage(), tee::ui::valvesPanels(*r.ws));
            CHECK_MSG(why.empty(), std::string(name) + ": " + why);
            golden(name, *r.host);
        };
        HeadRig small(FrameSize::smallest);
        small.set("valve.valves", 4);
        small.host->tick(30);
        check(small, "valves.edit.head.small");
        HeadRig large(FrameSize::large);
        large.set("valve.valves", 4);
        large.host->tick(30);
        const funkgui::Point p = large.rim(true);
        large.host->press(p.x, p.y);
        large.host->moveTo(p.x + 12.0f, p.y, 6);
        large.host->tick(30);
        golden("valves.edit.head.held", *large.host);
        large.host->release();
        HeadRig low(1100, 640);
        low.host->tick(30);
        check(low, "valves.edit.head.low");
        return 0;
    }
}
