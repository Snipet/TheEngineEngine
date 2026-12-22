// tests/ui/views/HandleFrameTests.cpp: the shared handle (ui/kit/handles, package IE-2) on a stage inside the real frame:
// a burst of the arrows or of the wheel holds the document's gesture for its half second of rest, and what the frame does
// in that time must not be lost or mixed with it (AppFrame::closeBursts; the lead's ruling of 22 Dec). The frame's own
// cases, with a stand-in for the handle, are HandleKeysTests.cpp's; the handle's own, on a Board, tests/ui/HandleTests.inc.
#include "ViewKit.h"

#include "kit/handles/Handles.h"

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;
    using tee::ui::HandleSet;

    HandleSet* set = nullptr;   // the last frame's
    funkgui::Point grip{};

    class RealHandleWorkspace final : public tee::ui::Workspace
    {
    public:
        explicit RealHandleWorkspace(tee::ui::WorkspaceContext& c) : Workspace(c)
        {
            set = &make<HandleSet>(c.doc, c.units);
            tee::ui::HandleDef d;
            d.name = "Compression";
            d.x = tee::ui::fieldValue(c.doc, "engine.compression");
            set->add(d);
        }
        const char* id() const override { return "engine"; }
        const char* title() const override { return "ENGINE"; }
        std::vector<std::string> sections() const override { return { "engine" }; }
        bool onHandle(funkgui::Point p) const override { return set->contains(p); }

    protected:
        void layout(const funkgui::Rect& s) override
        {
            set->setPlace(s, true);
            grip = { s.centreX(), s.centreY() };
            tee::ui::HandlePlace p;
            p.grip = grip;
            p.xPerPx = 0.1;
            p.number = { grip.x, grip.y + 40.0f };
            set->place(0, p);
        }
    };

    struct FrameRig
    {
        tee::ui::DemoRig demo{ 4.6, false };
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script leaves a gesture open (GestureWatch.h)
        std::unique_ptr<funkgui::HeadlessHost> host;
        int comp = demo.doc.find("engine.compression");
        tee::test::GestureWatch::End end;

        FrameRig()
        {
            demo.engine.hold(true);
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
            for (tee::ui::WorkspaceSlot& s : slots)
                if (s.id == "engine")
                    s.make = [](tee::ui::WorkspaceContext& c) -> std::unique_ptr<tee::ui::Workspace> {
                        return std::make_unique<RealHandleWorkspace>(c);
                    };
            tee::ui::FrameServices services;
            services.undo = [this] { demo.doc.undo(); };
            services.redo = [this] { demo.doc.redo(); };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine,
                                               &demo.engine, std::move(slots), 1280, 800);
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 2.0f);
            end.of(*watch);
            frame->show(frame->find("engine"));
            host->tick(10);
        }
        double value() const { return demo.doc.get(comp); }
        bool open() const { return demo.doc.gestureOpen(); }
        void f6(bool shift = false)
        {
            funkgui::KeyEvent k;
            k.key = funkgui::Key::f6;
            k.mods.shift = shift;
            frame->key(k);
            host->tick(1);
        }
        // The keys at the handle, by the keyboard alone.
        void tabToHandle()
        {
            for (int i = 0; i < 3 && !set->takesAllKeys(); ++i)
            {
                f6();
                PRESS_KEYS(*host, "tab");
            }
        }
    };

    // Within the half second: undo and redo act on the burst's own step, after the arrows and (handle.frame.wheel) after the
    // wheel, which gives the handle no focus; F6 moves the keys. In a drag all three do nothing.
    VIEW_TEST(testHandleBurstUndo, "handle.frame.burst")
    {
        FrameRig r;
        const double was = r.value();
        r.tabToHandle();
        CHECK(set->takesAllKeys());
        PRESS_KEYS(*r.host, "right,right");
        const double stepped = r.value();
        CHECK(stepped != was && r.open());
        PRESS_KEYS(*r.host, "cmd+z");
        CHECK_MSG(r.value() == was && !r.open(), "an undo after the arrows was swallowed");
        CHECK(set->takesAllKeys());                      // the keys stay at the handle
        PRESS_KEYS(*r.host, "cmd+shift+z");
        CHECK(r.value() == stepped);

        PRESS_KEYS(*r.host, "right");
        CHECK(r.open());
        r.f6();
        CHECK_MSG(!r.open() && !r.frame->keysToText(), "F6 after an arrow was swallowed");
        return 0;
    }

    VIEW_TEST(testHandleBurstWheel, "handle.frame.wheel")
    {
        FrameRig r;
        const double before = r.value();
        const int steps = r.demo.doc.steps();
        r.host->wheel(grip.x, grip.y, 1.0f);
        CHECK(r.value() != before && r.open() && set->focused() < 0);
        PRESS_KEYS(*r.host, "cmd+z");
        CHECK_MSG(r.value() == before && !r.open() && r.demo.doc.steps() == steps, "an undo after the wheel was swallowed");

        r.host->press(grip.x, grip.y);
        r.host->moveTo(grip.x + 10.0f, grip.y);
        const double held = r.value();
        CHECK(held != before && set->held() == 0);
        PRESS_KEYS(*r.host, "cmd+z,cmd+shift+z");
        r.f6();
        CHECK_MSG(r.value() == held && r.open() && set->held() == 0, "a drag was disturbed");
        r.host->release();
        CHECK(!r.open() && r.demo.doc.steps() == steps + 1);
        return 0;
    }

    // Escape always reaches the handle in a drag, a Tab pressed before it too (the board would move the focus off it).
    VIEW_TEST(testHandleTabInDrag, "handle.frame.tab")
    {
        FrameRig r;
        const double was = r.value();
        const int steps = r.demo.doc.steps();
        for (const char* tab : { "tab", "shift+tab" })
        {
            r.host->press(grip.x, grip.y);
            r.host->moveTo(grip.x + 10.0f, grip.y);
            CHECK(r.value() != was);
            PRESS_KEYS(*r.host, tab);
            CHECK(set->held() == 0 && !r.frame->keysToText());
            PRESS_KEYS(*r.host, "escape");
            CHECK_MSG(r.value() == was, std::string("Escape did not take the drag back after ") + tab);
            r.host->release();
            CHECK(!r.open() && !set->typing() && r.demo.doc.steps() == steps);
        }
        return 0;
    }

    // Within the half second another control is taken: two steps, each its own; and Escape takes back the drag alone.
    VIEW_TEST(testHandleBurstApart, "handle.frame.apart")
    {
        FrameRig r;
        const funkgui::Rect v = r.frame->inspectorValueRect("engine.compression");
        CHECK(!v.isEmpty());
        const double was = r.value();
        const int steps = r.demo.doc.steps();
        r.host->wheel(grip.x, grip.y, 1.0f);             // the handle, then the inspector's row
        const double stepped = r.value();
        CHECK(stepped != was && r.open());
        r.host->press(v.centreX(), v.centreY());
        r.host->moveTo(v.centreX() + 30.0f, v.centreY());
        CHECK(r.value() != stepped);
        r.host->release();
        CHECK_MSG(!r.open() && r.demo.doc.steps() == steps + 2, std::to_string(r.demo.doc.steps() - steps) + " steps");
        r.demo.doc.undo();
        CHECK(r.value() == stepped);

        r.host->wheel(v.centreX(), v.centreY(), 1.0f);   // the row, then the handle, taken back
        const double nudged = r.value();
        CHECK(nudged != stepped && r.open());
        r.host->press(grip.x, grip.y);
        r.host->moveTo(grip.x + 20.0f, grip.y);
        CHECK(r.value() != nudged);
        PRESS_KEYS(*r.host, "escape");
        CHECK_MSG(r.value() == nudged, "Escape took back the wheel's step with the drag");
        r.host->release();
        CHECK(!r.open() && r.demo.doc.steps() == steps + 2);
        return 0;
    }
}
