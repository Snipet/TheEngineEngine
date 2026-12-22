// tests/ui/views/HandleKeysTests.cpp: who has the keyboard while a handle on a stage is used (IE-1; the lead's ruling of
// 22 Dec; docs/plan/interactive-editing.md, section 3). Up, Down and the digits are the driver's pedals and gears; the
// shell gives the driver no key, and lets go what the keyboard held, while AppFrame::keysToText() is true
// (app/WindowEvents.h, Controls::setTyping). The contract, a case each:
//
//   1. a pointer drag never takes the driver's keys, during it or after it (a throttle held by a key stays held);
//   2. Escape always reaches the handle in a drag;
//   3. a press without moving opens typing at the handle, which has the keys until Enter or Escape;
//   4. focus that came by Tab has the keys (arrows step), and Escape gives them back.
//
// The handle here is a stand-in, the smallest that keeps the contract through what an Item has (takesAllKeys, key,
// focusChanged); the shared one is ui/kit/handles.
#include "ViewKit.h"

namespace
{
    using namespace tee::test::views;
    using tee::ui::AppFrame;

    class StandInHandle final : public tee::ui::Item
    {
    public:
        StandInHandle(uint32_t, tee::ui::FieldDoc& doc, int field) : doc_(doc), field_(field) {}
        funkgui::Rect place{};
        std::string typed;
        bool typing = false;

        void tick(float, bool, bool, funkgui::Point) override {}
        void draw(funkgui::Canvas&, const funkgui::Theme&, bool) const override {}
        bool contains(funkgui::Point p) const override { return place.contains(p); }
        funkgui::Point centre() const override { return { place.centreX(), place.centreY() }; }
        void accessibility(std::vector<funkgui::A11yItem>&) const override {}
        bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }
        void specLine(char* out, std::size_t n) const override { std::snprintf(out, n, "handle"); }

        // The Board gives the focus before the press (Board::pointerDown), so a press takes back what Tab's focus gives.
        void focusChanged(bool on) override
        {
            byKey_ = on;
            typing = typing && on;
        }
        bool takesAllKeys() const override { return typing || byKey_; }
        void pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController&, funkgui::HostServices&) override
        {
            byKey_ = typing = dropped_ = false;
            at_ = e.x;
            from_ = doc_.get(field_);
        }
        void pointerDrag(const funkgui::PointerEvent& e, funkgui::GestureController&) override
        {
            if (dropped_)
                return;   // taken back: the rest of the press writes nothing
            if (!dragging_)
            {
                if (std::fabs(e.x - at_) < 3.0f)
                    return;
                dragging_ = true;
                doc_.beginGesture();
            }
            doc_.set(field_, from_ + 0.1 * static_cast<double>(e.x - at_));
        }
        void pointerUp(const funkgui::PointerEvent&, funkgui::GestureController&) override
        {
            if (dragging_)
                doc_.endGesture();
            else if (!dropped_)
                typing = true;
            dragging_ = false;
        }
        bool key(const funkgui::KeyEvent& e, funkgui::GestureController&) override
        {
            if (dragging_ && !dropped_ && e.key == funkgui::Key::escape)
            {
                dropped_ = true;
                return doc_.abandonGesture();
            }
            if (typing)
            {
                if (e.key == funkgui::Key::character)
                    typed += static_cast<char>(e.ch);
                else if (e.key == funkgui::Key::enter || e.key == funkgui::Key::escape)
                    typing = false;
                else
                    return false;
                return true;
            }
            if (byKey_ && (e.key == funkgui::Key::up || e.key == funkgui::Key::down))
            {
                doc_.set(field_, doc_.get(field_) + (e.key == funkgui::Key::up ? 1.0 : -1.0));
                return true;
            }
            return false;
        }

    private:
        tee::ui::FieldDoc& doc_;
        int field_;
        bool byKey_ = false, dragging_ = false, dropped_ = false;
        float at_ = 0.0f;
        double from_ = 0.0;
    };

    StandInHandle* handle = nullptr;   // the last frame's
    class HandleWorkspace final : public tee::ui::Workspace
    {
    public:
        explicit HandleWorkspace(tee::ui::WorkspaceContext& c) : Workspace(c)
        {
            handle = &make<StandInHandle>(c.doc, c.doc.find("engine.compression"));
        }
        const char* id() const override { return "engine"; }
        const char* title() const override { return "ENGINE"; }
        std::vector<std::string> sections() const override { return { "engine" }; }

    protected:
        void layout(const funkgui::Rect& s) override { handle->place = { s.centreX() - 20.0f, s.centreY() - 20.0f, 40.0f, 40.0f }; }
    };
    std::unique_ptr<tee::ui::Workspace> makeHandles(tee::ui::WorkspaceContext& c) { return std::make_unique<HandleWorkspace>(c); }

    struct HandleRig
    {
        tee::ui::DemoRig demo{ 4.6, false };
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<funkgui::HeadlessHost> host;
        int comp = demo.doc.find("engine.compression");

        HandleRig()
        {
            demo.engine.hold(true);
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
            for (tee::ui::WorkspaceSlot& s : slots)
                if (s.id == "engine")
                    s.make = &makeHandles;
            tee::ui::FrameServices services;
            services.undo = [this] { demo.doc.undo(); };
            services.redo = [this] { demo.doc.redo(); };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine,
                                               &demo.engine, std::move(slots), 1280, 800);
            host = std::make_unique<funkgui::HeadlessHost>(*frame, 0, 2.0f);
            frame->show(frame->find("engine"));
            host->tick(10);
        }
        double value() const { return demo.doc.get(comp); }
        // The press, the move and the release on their own (HeadlessHost::drag does all three), through the frame.
        void pointer(char what, float dx)
        {
            funkgui::PointerEvent e;
            e.x = handle->centre().x + dx;
            e.y = handle->centre().y;
            if (what == 'd')
                frame->pointerMove(e), frame->pointerDown(e);
            else if (what == 'm')
                frame->pointerDrag(e);
            else
                frame->pointerUp(e);
            host->tick(1);
        }
    };

    // Rules 1 and 2. Fails under: Board::key not giving a focused item its keys (Escape lost: the value stays dragged).
    VIEW_TEST(testHandleDrag, "handle.keys.drag")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        const double was = rig.value();
        rig.pointer('d', 0.0f);
        CHECK_MSG(!f.keysToText(), "a press alone took the driver's keys");
        rig.pointer('m', 10.0f);
        CHECK(rig.value() != was && rig.demo.doc.gestureOpen());
        CHECK_MSG(!f.keysToText(), "a drag took the driver's keys");
        rig.pointer('u', 10.0f);
        CHECK(!rig.demo.doc.gestureOpen() && rig.demo.doc.steps() == 1);
        CHECK_MSG(!f.keysToText(), "after a drag the handle has the driver's keys");

        // Escape in a drag, a throttle key held or not: the value back, no step, the rest of the press writes nothing.
        const double dragged = rig.value();
        rig.pointer('d', 0.0f);
        rig.pointer('m', 15.0f);
        CHECK(rig.value() != dragged);
        PRESS_KEYS(*rig.host, "escape");
        CHECK_MSG(rig.value() == dragged && rig.demo.doc.gestureOpen(), "Escape did not reach the handle in the drag");
        rig.pointer('m', 25.0f);
        rig.pointer('u', 25.0f);
        CHECK(rig.value() == dragged && rig.demo.doc.steps() == 1 && !rig.demo.doc.gestureOpen());
        CHECK(!f.keysToText() && !handle->typing);
        return 0;
    }

    // Rule 3. Fails under: AppFrame's keysToTextIn not asking a Board's focused item (`takesAllKeys()`).
    VIEW_TEST(testHandleTyping, "handle.keys.typing")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        for (const char* end : { "return", "escape" })
        {
            handle->typed.clear();
            rig.pointer('d', 0.0f);
            rig.pointer('u', 0.0f);
            CHECK_MSG(f.keysToText(), "typing at the handle does not have the keys");
            PRESS_KEYS(*rig.host, "8,6");
            CHECK_MSG(handle->typed == "86", handle->typed);
            PRESS_KEYS(*rig.host, end);
            CHECK_MSG(!f.keysToText(), std::string(end) + " did not give the keys back");
        }
        // The keys go too when a press lands elsewhere.
        rig.pointer('d', 0.0f);
        rig.pointer('u', 0.0f);
        CHECK(f.keysToText());
        rig.host->click(f.stageRect().x + 8.0f, f.stageRect().bottom() - 8.0f);
        rig.host->tick(1);
        CHECK(!f.keysToText());
        return 0;
    }

    // Rule 4; Cmd-Z at a focused handle is the build's undo. Fails under: Board::key without the Escape of an item that
    // takes all keys (`setFocus(-1)`): the keys never come back.
    VIEW_TEST(testHandleTab, "handle.keys.tab")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        rig.host->click(f.stageRect().x + 8.0f, f.stageRect().bottom() - 8.0f);   // the stage has the keys, no item
        rig.host->tick(1);
        CHECK(!f.keysToText());
        PRESS_KEYS(*rig.host, "tab");
        CHECK_MSG(f.keysToText(), "Tab on the stage did not give the handle the keys");
        const double was = rig.value();
        PRESS_KEYS(*rig.host, "up,up,down");
        CHECK_NEAR(rig.value(), was + 1.0, 1e-9);
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK_NEAR(rig.value(), was + 2.0, 1e-9);
        PRESS_KEYS(*rig.host, "escape");
        CHECK_MSG(!f.keysToText(), "Escape did not give the keys back");
        // A handle that has the keys by Tab and is then dragged gives them back to the driver (rule 1).
        PRESS_KEYS(*rig.host, "tab");
        CHECK(f.keysToText());
        rig.pointer('d', 0.0f);
        CHECK(!f.keysToText());
        rig.pointer('m', 10.0f);
        rig.pointer('u', 10.0f);
        CHECK(!f.keysToText());
        return 0;
    }
}
