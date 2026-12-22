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

#include "app/ViewWorkspace.h"
#include "kit/inspect/PartCard.h"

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
        bool bursts = false;   // a step by an arrow or the wheel holds the gesture open, as the shared handle's does until it rests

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
            if (!on)
                keysLost();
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
                step(e.key == funkgui::Key::up ? 1.0 : -1.0);
                return true;
            }
            return false;
        }
        bool wheel(const funkgui::WheelEvent& e, funkgui::GestureController&, double) override
        {
            step(e.dy > 0.0f ? 1.0 : -1.0);
            return true;
        }
        void keysLost() override
        {
            if (std::exchange(burst_, false))
                doc_.endGesture();
        }

    private:
        void step(double by)
        {
            if (bursts && !std::exchange(burst_, true))
                doc_.beginGesture();
            doc_.set(field_, doc_.get(field_) + by);
        }
        tee::ui::FieldDoc& doc_;
        int field_;
        bool burst_ = false;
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
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script leaves a gesture open (GestureWatch.h)
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;
        int comp = demo.doc.find("engine.compression");
        bool detached = false;      // the stage is in a window of its own (the shell's answer)
        int undos = 0, redos = 0;   // the services' calls (a MemoryDoc refuses in a gesture by itself; tee::Build does not)

        explicit HandleRig(tee::ui::WorkspaceFactory make = &makeHandles)
        {
            demo.engine.hold(true);
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
            for (tee::ui::WorkspaceSlot& s : slots)
                if (s.id == "engine")
                    s.make = make;
            tee::ui::FrameServices services;
            services.undo = [this] { ++undos; demo.doc.undo(); };
            services.redo = [this] { ++redos; demo.doc.redo(); };
            services.detached = [this](const std::string& id) { return detached && id == "engine"; };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine,
                                               &demo.engine, std::move(slots), 1280, 800);
            watch = std::make_unique<tee::test::GestureWatch>(*frame, demo.doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 2.0f);
            end.of(*watch);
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
                watch->pointerMove(e), watch->pointerDown(e);
            else if (what == 'm')
                watch->pointerDrag(e);
            else
                watch->pointerUp(e);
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

    // The keyboard alone reaches a handle (the lead's ruling, 22 Dec): F6 moves the keys between the stage and the
    // inspector, Shift+F6 back, and the first Tab after it is that pane's own. Tab alone is as it was: it never leaves
    // the inspector for the stage. Fails under: AppFrame::key without its F6 (the handle never has the keys);
    // keysToNextPane without giveKeys.
    VIEW_TEST(testF6, "frame.f6")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        const auto rowsHave = [&] { return f.inspectorRows() != nullptr && f.inspectorRows()->focus() >= 0; };
        PRESS_KEYS(*rig.host, "tab,tab");
        CHECK(rowsHave() && !handle->takesAllKeys());
        const auto f6 = [&](bool shift, bool repeat = false) {
            funkgui::KeyEvent k;
            k.key = funkgui::Key::f6;
            k.mods.shift = shift;
            k.repeat = repeat;
            return f.key(k);
        };
        // F6 moves the keys and does nothing else: the build, its undo and its unsaved mark as they were, and nothing asked
        // of the host (what shell.app.window proves of the function keys the frame does not bind).
        {
            const auto unsaved = [&] {
                for (const funkgui::A11yItem& it : rig.host->accessibility())
                    if (it.value.ends_with(" *") || it.title.ends_with(" *"))
                        return true;
                return false;
            };
            const auto asked = [&] {
                const auto& l = rig.host->log;
                return std::to_string(l.menuRequests) + "," + std::to_string(l.fileRequests) + "," + std::to_string(l.copies);
            };
            const std::uint64_t rev = rig.demo.doc.revision();
            const std::string log = asked();
            CHECK(!unsaved());
            for (const bool shift : { false, false, true, true })
            {
                CHECK(f6(shift));
                rig.host->tick(2);
                CHECK_MSG(rig.demo.doc.revision() == rev && rig.demo.doc.steps() == 0 && !unsaved(), "F6 changed the build");
                CHECK_MSG(asked() == log, "F6 asked the host for something: " + log + ", now " + asked());
            }
        }
        for (const bool shift : { false, true })
        {
            CHECK(f6(shift));
            CHECK_MSG(!f.keysToText(), "F6 alone took the driver's keys");
            PRESS_KEYS(*rig.host, "tab");
            CHECK_MSG(handle->takesAllKeys() && f.keysToText(), "the first Tab after F6 is not on the stage's first handle");
            const double was = rig.value();
            PRESS_KEYS(*rig.host, "up");
            CHECK_NEAR(rig.value(), was + 1.0, 1e-9);
            // On round, from a handle that has every key: the inspector again; its Tab is its own.
            CHECK(f6(shift));
            CHECK_MSG(!f.keysToText(), "the keys went to the inspector and the handle still holds the driver's");
            const double at = rig.value();
            PRESS_KEYS(*rig.host, "tab");
            CHECK(rowsHave() && !f.keysToText() && rig.value() == at);
            // The handle lets go before the next time round.
            CHECK(f6(shift));
            PRESS_KEYS(*rig.host, "escape");
            CHECK(f6(shift));
        }
        // Right after a step whose burst has not rested: the burst is closed, and the keys go (a burst is no drag).
        CHECK(f6(false));
        PRESS_KEYS(*rig.host, "tab");
        handle->bursts = true;
        PRESS_KEYS(*rig.host, "up");
        CHECK(handle->takesAllKeys() && rig.demo.doc.gestureOpen());
        CHECK(f6(false));
        CHECK_MSG(!rig.demo.doc.gestureOpen() && !f.keysToText(), "F6 within a burst's half second did nothing");
        handle->bursts = false;
        CHECK(f6(true));
        PRESS_KEYS(*rig.host, "escape");
        CHECK(f6(true));
        // A held F6 moves the keys once; and in a drag not at all, so that Escape still takes the drag back.
        CHECK(f6(false) && f6(false, true));
        PRESS_KEYS(*rig.host, "tab");
        CHECK(handle->takesAllKeys());
        rig.pointer('d', 0.0f);
        rig.pointer('m', 10.0f);
        const double dragged = rig.value();
        CHECK(f6(false));
        PRESS_KEYS(*rig.host, "escape");
        CHECK_MSG(rig.value() != dragged, "after F6 in a drag, Escape did not reach the handle");
        rig.pointer('u', 10.0f);
        CHECK(!rig.demo.doc.gestureOpen());
        return 0;
    }

    // AppFrame::dragOpen: true from the first move of a drag to its release, on the stage and on a row of the inspector;
    // false for a press whose gesture is not open yet (this stand-in's) and for a wheel's burst (its gesture open, nothing
    // held).
    // Fails under: dragOpen without its gestureOpen() (a press alone), or without its pointerHeld_ (the wheel's burst).
    VIEW_TEST(testDragOpen, "frame.dragopen")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        CHECK(!f.dragOpen());
        rig.pointer('d', 0.0f);
        CHECK_MSG(!f.dragOpen(), "a press alone is called a drag");
        rig.pointer('m', 10.0f);
        CHECK(f.dragOpen());
        rig.pointer('u', 10.0f);
        CHECK(!f.dragOpen());

        const funkgui::Rect v = f.inspectorValueRect("engine.compression");
        CHECK(!v.isEmpty());
        funkgui::PointerEvent e;
        e.x = v.centreX();
        e.y = v.centreY();
        rig.watch->pointerMove(e);
        rig.watch->pointerDown(e);
        e.x += 10.0f;
        rig.watch->pointerDrag(e);
        CHECK_MSG(f.dragOpen(), "a row's drag is not called one");
        rig.watch->pointerUp(e);
        CHECK(!f.dragOpen());
        rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
        rig.host->tick(1);
        CHECK(rig.demo.doc.gestureOpen());
        CHECK_MSG(!f.dragOpen(), "a wheel's burst is called a drag");
        return 0;
    }

    // A part's stage with a handle, as a pilot gives one: a press anywhere on the part selects it, the handle's press too.
    bool cardHandles = true;   // whether the stage answers onHandle
    bool handleAnywhere = false;   // it says yes to any point: whether the frame asked is then seen by the card
    class PartWorkspace final : public tee::ui::Workspace
    {
    public:
        explicit PartWorkspace(tee::ui::WorkspaceContext& c) : Workspace(c)
        {
            handle = &make<StandInHandle>(c.doc, c.doc.find("engine.compression"));
        }
        const char* id() const override { return "engine"; }
        const char* title() const override { return "ENGINE"; }
        std::vector<std::string> sections() const override { return { "engine" }; }
        bool onHandle(funkgui::Point p) const override { return handleAnywhere || (cardHandles && handle->contains(p)); }
        void pointerDown(const funkgui::PointerEvent& e) override
        {
            ctx_.selection.hover("engine.compression");
            ctx_.selection.select("engine.compression");
            Workspace::pointerDown(e);
        }

    protected:
        void layout(const funkgui::Rect& s) override { handle->place = { s.centreX() - 20.0f, s.centreY() - 20.0f, 40.0f, 40.0f }; }
    };
    std::unique_ptr<tee::ui::Workspace> makePart(tee::ui::WorkspaceContext& c) { return std::make_unique<PartWorkspace>(c); }

    // A press a handle takes opens no card and closes one that is open; the part is selected all the same; a press on the
    // part beside the handle opens the card as today, and so does the handle's on a stage that does not answer. The frame
    // as `--pilot` makes it (slotsWithPilots). Fails under: AppFrame::pointerDown without its onHandle.
    VIEW_TEST(testHandleCard, "frame.card.handle")
    {
        cardHandles = true;
        tee::ui::DemoRig demo{ 4.6, false };
        demo.engine.hold(true);
        std::string why;
        std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::slotsWithPilots({ "engine" }, why, { { "engine", &makePart } });
        CHECK_MSG(why.empty(), why);
        AppFrame f(demo.doc, demo.units, demo.engine, tee::ui::FrameServices{}, &demo.engine, &demo.engine, std::move(slots), 1100, 700);
        funkgui::HeadlessHost host(f, 0, 2.0f);
        f.show(f.find("engine"));
        host.tick(10);
        const auto click = [&](float dx) {
            host.click(handle->centre().x + dx, handle->centre().y);
            host.tick(5);
        };
        click(0.0f);
        CHECK_MSG(!f.partCard().isOpen(), "a press on the handle opened the card");
        CHECK_MSG(f.selection().path() == "engine.compression", "the handle's press did not select its part");
        CHECK(handle->typing);
        click(60.0f);
        CHECK_MSG(f.partCard().isOpen(), "a press on the part beside the handle opened no card");
        click(0.0f);
        CHECK_MSG(!f.partCard().isOpen(), "the open card stayed over the drawing at the handle's press");
        cardHandles = false;
        click(0.0f);
        CHECK_MSG(f.partCard().isOpen(), "a stage that does not answer lost its card");
        cardHandles = true;
        return 0;
    }

    // Undo and redo while a control is held do nothing, whatever asks (the keys, the top bar's buttons, a controller):
    // tee::Build would undo the step UNDER the drag. A wheel's burst on a row, open until it has rested, is closed and is
    // the step undone. Fails under: AppFrame::undoRedo without its last `if` (the services called in the drag); without
    // its closeBursts() (the burst neither closed nor undone).
    VIEW_TEST(testUndoInGesture, "frame.undo.gesture")
    {
        using tee::ui::EditCommand;
        HandleRig rig;
        AppFrame& f = *rig.frame;
        const double was = rig.value();
        for (const double v : { was + 1.0, was + 2.0 })
        {
            rig.demo.doc.beginGesture();
            rig.demo.doc.set(rig.comp, v);
            rig.demo.doc.endGesture();
        }
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK(rig.undos == 1 && rig.value() == was + 1.0);
        const auto button = [&](const char* title) {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == title)
                    f.a11yAction(it.id, funkgui::A11yAction::press, 0.0);
        };
        rig.pointer('d', 0.0f);
        rig.pointer('m', 10.0f);
        const double held = rig.value();
        CHECK(held != was + 1.0);
        PRESS_KEYS(*rig.host, "cmd+z,cmd+shift+z,cmd+y");
        button("Undo");
        button("Redo");
        f.edit(EditCommand::undo, false);
        f.edit(EditCommand::redo, false);
        CHECK_MSG(rig.undos == 1 && rig.redos == 0, "in a drag: undo asked " + std::to_string(rig.undos - 1) + " times, redo "
                                                        + std::to_string(rig.redos));
        CHECK(rig.value() == held);
        rig.pointer('u', 10.0f);
        button("Undo");
        CHECK_MSG(rig.undos == 2 && rig.value() == was + 1.0, "after the drag the button does not undo it");
        button("Redo");
        CHECK(rig.redos == 1 && rig.value() == held);

        // The wheel over the row's value, then undo before the burst has rested.
        const funkgui::Rect v = f.inspectorValueRect("engine.compression");
        CHECK(!v.isEmpty());
        rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
        rig.host->tick(1);
        CHECK(rig.demo.doc.gestureOpen() && rig.value() != held);
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK_MSG(!rig.demo.doc.gestureOpen() && rig.value() == held, "the wheel's burst was not the step undone");
        return 0;
    }

    // A burst of steps on a handle is no held drag (the lead's ruling, 22 Dec): undo closes it and undoes it at once, by
    // the keys and by a press on the top bar's button; after the arrows, and after the wheel over a grip that never had the
    // focus. The handle keeps the focus and the keys. Fails under: AppFrame::closeBursts without its closeGestures().
    VIEW_TEST(testUndoBurst, "frame.undo.burst")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        handle->bursts = true;
        const double was = rig.value();
        const auto undoButton = [&] {
            for (const funkgui::A11yItem& it : rig.host->accessibility())
                if (it.title == "Undo")
                    return it.bounds;
            return funkgui::Rect{};
        };
        // the wheel over the grip
        for (const bool button : { false, true })
        {
            rig.host->wheel(handle->centre().x, handle->centre().y, 1.0f);
            CHECK(rig.demo.doc.gestureOpen() && rig.value() == was + 1.0);
            const int undos = rig.undos;
            if (button)
                rig.host->click(undoButton().centreX(), undoButton().centreY());
            else
                PRESS_KEYS(*rig.host, "cmd+z");
            CHECK_MSG(rig.undos == undos + 1 && rig.value() == was && !rig.demo.doc.gestureOpen(),
                      std::string("the wheel, then undo by the ") + (button ? "button" : "keys") + ": swallowed");
        }
        // the arrows, two steps one burst; redo puts it back; the keys still the handle's
        rig.host->click(f.stageRect().x + 8.0f, f.stageRect().bottom() - 8.0f);
        PRESS_KEYS(*rig.host, "tab,up,up");
        CHECK(rig.demo.doc.gestureOpen() && rig.value() == was + 2.0);
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK_MSG(rig.value() == was && !rig.demo.doc.gestureOpen(), "the arrows, then undo: swallowed, or not one step");
        CHECK_MSG(f.keysToText() && handle->takesAllKeys(), "undo took the keys from the handle");
        PRESS_KEYS(*rig.host, "cmd+shift+z");
        CHECK(rig.value() == was + 2.0);
        // a redo right after a step: the step is made, and there is nothing to put back
        PRESS_KEYS(*rig.host, "up,cmd+shift+z");
        CHECK(!rig.demo.doc.gestureOpen() && rig.value() == was + 3.0);
        return 0;
    }

    // A burst on a handle, then a drag of another control within its half second: two steps of undo. Fails under: AppFrame::pointerDown without its closeBursts().
    VIEW_TEST(testBurstThenDrag, "frame.burst.drag")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        handle->bursts = true;
        const double was = rig.value();
        const int fly = rig.demo.doc.find("engine.flywheel");
        const funkgui::Rect v = f.inspectorValueRect("engine.flywheel");
        CHECK(fly >= 0 && !v.isEmpty());
        const double other = rig.demo.doc.get(fly);
        rig.host->wheel(handle->centre().x, handle->centre().y, 1.0f);
        CHECK(rig.demo.doc.gestureOpen());
        funkgui::PointerEvent e;
        e.x = v.centreX();
        e.y = v.centreY();
        rig.watch->pointerMove(e);
        rig.watch->pointerDown(e);
        e.x += 30.0f;
        rig.watch->pointerDrag(e);
        CHECK(rig.demo.doc.get(fly) != other);
        rig.watch->pointerUp(e);
        rig.host->tick(1);
        CHECK_MSG(rig.demo.doc.steps() == 2, "the burst and the drag are " + std::to_string(rig.demo.doc.steps()) + " steps");
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK_MSG(rig.demo.doc.get(fly) == other && rig.value() == was + 1.0, "undoing the drag took the burst with it");
        return 0;
    }

    // The card's own burst (the wheel over a value on it), then undo: closed and undone (the card is the frame's own item,
    // which the stage's closeGestures() does not reach). And a press that is no left press asks for no handle: the card
    // opens as it always did. Fails under: AppFrame::closeBursts without its card line; AppFrame::pointerDown asking
    // onHandle of any press.
    VIEW_TEST(testCardBurst, "frame.card.burst")
    {
        HandleRig rig(&makePart);
        AppFrame& f = *rig.frame;
        cardHandles = true;
        const double was = rig.value();
        rig.host->click(handle->centre().x + 60.0f, handle->centre().y);   // the part, beside its handle
        rig.host->tick(30);
        CHECK(f.partCard().isOpen());
        funkgui::Rect row, value;
        CHECK(f.partCardItem().fieldRect(rig.comp, row, value));
        rig.host->wheel(value.centreX(), value.centreY(), 1.0f);
        CHECK_MSG(rig.demo.doc.gestureOpen() && rig.value() != was, "the wheel over the card's value made no burst");
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK_MSG(!rig.demo.doc.gestureOpen() && rig.value() == was, "the card's burst was not the step undone");

        for (const bool popup : { true, false })
        {
            rig.host->click(f.stageRect().x + 8.0f, f.stageRect().bottom() - 8.0f);
            f.select({});
            rig.host->tick(5);
            CHECK(!f.partCard().isOpen());
            funkgui::PointerEvent e;
            e.x = handle->centre().x;
            e.y = handle->centre().y;
            e.popup = popup;
            e.button = popup ? funkgui::Button::left : funkgui::Button::right;
            f.pointerDown(e);
            f.pointerUp(e);
            rig.host->tick(5);
            CHECK_MSG(f.partCard().isOpen(), std::string(popup ? "a popup's press" : "a right press") + " on a handle was taken for a handle's");
            PRESS_KEYS(*rig.host, "escape");
            PRESS_KEYS(*rig.host, "escape");
        }
        return 0;
    }

    // Outside a drag: Cmd-Y and Cmd-Shift-Z put back, Cmd-Z undoes. F6 with Cmd, Ctrl or Alt is not the frame's F6.
    // Fails under: AppFrame::key's Cmd-Y calling undoRedo(false); its F6 not looking at the modifiers.
    VIEW_TEST(testChords, "frame.chords")
    {
        HandleRig rig;
        AppFrame& f = *rig.frame;
        const double was = rig.value();
        for (const double v : { was + 1.0, was + 2.0 })
            rig.demo.doc.set(rig.comp, v);
        for (const char* redo : { "cmd+y", "ctrl+y", "cmd+shift+z" })
        {
            PRESS_KEYS(*rig.host, "cmd+z");
            CHECK(rig.value() == was + 1.0);
            PRESS_KEYS(*rig.host, redo);
            CHECK_MSG(rig.value() == was + 2.0, std::string(redo) + " did not put the step back");
        }
        rig.host->click(f.stageRect().x + 8.0f, f.stageRect().bottom() - 8.0f);
        PRESS_KEYS(*rig.host, "tab");
        CHECK(handle->takesAllKeys() && f.keysToText());
        for (int m = 0; m < 3; ++m)
        {
            funkgui::KeyEvent k;
            k.key = funkgui::Key::f6;
            (m == 0 ? k.mods.cmd : m == 1 ? k.mods.ctrl : k.mods.alt) = true;
            CHECK_MSG(!f.key(k) && f.keysToText(), "F6 with a modifier moved the keys");
        }
        return 0;
    }

    // The watch itself (tests/ui/GestureWatch.h): a control that never closes its gesture is found, wherever it leaks, and
    // named with the input it began at; a drag held, and a burst within its half second, are not.
    VIEW_TEST(testGestureWatch, "gesture.watch")
    {
        struct Leaky final : funkgui::Panel
        {
            tee::ui::MemoryDoc doc{ tee::ui::demoFields(false) };
            bool lets = true;   // whether the release and closeGestures() end what the press began
            void attach(funkgui::HostServices&) override {}
            int width() const override { return 400; }
            int height() const override { return 300; }
            void tick(float) override {}
            void draw(funkgui::Canvas&, const funkgui::Theme&) override {}
            bool wantsFullRate() const override { return false; }
            void accessibility(std::vector<funkgui::A11yItem>&) const override {}
            uint32_t a11yRevision() const override { return 1; }
            void a11yAction(uint32_t, funkgui::A11yAction, double) override {}
            void pointerDown(const funkgui::PointerEvent&) override { doc.beginGesture(); }
            void pointerUp(const funkgui::PointerEvent&) override { end(); }
            void closeGestures() override { end(); }
            void end()
            {
                if (lets)
                    while (doc.gestureOpen())
                        doc.endGesture();
            }
        };
        std::vector<std::string> said;
        const auto script = [&](bool lets, auto&& body) {
            said.clear();
            Leaky panel;
            tee::test::GestureWatch watch(panel, panel.doc, [&](const std::string& w) { said.push_back(w); });
            funkgui::HeadlessHost host(watch, 0, 1.0f);
            tee::test::GestureWatch::End end;
            end.of(watch);
            panel.lets = lets;
            body(host, panel);
        };
        script(true, [](funkgui::HeadlessHost& h, Leaky&) { h.press(10, 10); h.tick(120); h.release(); h.tick(120); });
        CHECK_MSG(said.empty(), said.empty() ? "" : said.front());
        script(false, [](funkgui::HeadlessHost& h, Leaky&) { h.click(10, 10); h.keys("a"); h.tick(120); });
        CHECK(said.size() == 1 && said.front().find("0.75 s after the last input") != std::string::npos);
        CHECK_MSG(said.size() == 1 && said.front().find("at or after a press") != std::string::npos, said.empty() ? "" : said.front());
        script(false, [](funkgui::HeadlessHost& h, Leaky&) { h.click(10, 10); });
        CHECK(said.size() == 1 && said.front().find("at the end of the case") != std::string::npos);
        script(false, [&](funkgui::HeadlessHost& h, Leaky& p) {
            h.press(10, 10);
            h.tick(2);
            p.lets = false;
            h.press(20, 20);   // held as the host goes: closeGestures() must close it
        });
        CHECK(said.size() == 1 && said.front().find("after closeGestures()") != std::string::npos);
        return 0;
    }

    // What takes a control away in the middle of a drag closes its gesture, or its release does: another workspace, another
    // page's selection, the settings, the chat's place, the window's focus lost. On the stage's handle and on a row of the
    // inspector. (The release still comes, as the system sends it.) The rig's watch is the judge at each end.
    VIEW_TEST(testGestureClosed, "frame.gesture.closed")
    {
        const std::vector<std::pair<const char*, std::function<void(HandleRig&)>>> takes = {
            { "nothing", [](HandleRig&) {} },
            { "another workspace", [](HandleRig& r) { r.frame->show(r.frame->find("valves")); } },
            { "a selection", [](HandleRig& r) { r.frame->select("engine.flywheel"); } },
            { "the settings", [](HandleRig& r) { r.frame->showUnits(true); } },
            { "another page", [](HandleRig& r) { r.frame->showInspectorPage(1); } },
            { "the units", [](HandleRig& r) { r.demo.units.choose(tee::ui::Quantity::length, "in"); } },
            { "the window's focus", [](HandleRig& r) { r.watch->closeGestures(); } },
        };
        for (const bool row : { false, true })
            for (const auto& [what, take] : takes)
            {
                HandleRig rig;
                funkgui::PointerEvent e;
                const funkgui::Rect v = rig.frame->inspectorValueRect("engine.compression");
                e.x = row ? v.centreX() : handle->centre().x;
                e.y = row ? v.centreY() : handle->centre().y;
                rig.watch->pointerMove(e);
                rig.watch->pointerDown(e);
                e.x += 12.0f;
                rig.watch->pointerDrag(e);
                CHECK(rig.demo.doc.gestureOpen());
                take(rig);
                rig.host->tick(3);
                rig.watch->pointerUp(e);
                rig.host->tick(60);
                CHECK_MSG(!rig.demo.doc.gestureOpen(), std::string(row ? "a row" : "a handle") + " dragged, taken away by " + what
                                                           + ": its gesture is left open");
                const int undos = rig.undos;
                PRESS_KEYS(*rig.host, "cmd+z");
                CHECK_MSG(rig.undos == undos + 1, std::string("after ") + what + ", undo is dead");
            }
        // A wheel's burst on a row, left to rest: closed by itself, one step.
        HandleRig rig;
        const funkgui::Rect v = rig.frame->inspectorValueRect("engine.compression");
        rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
        rig.host->wheel(v.centreX(), v.centreY(), 1.0f);
        CHECK(rig.demo.doc.gestureOpen());
        rig.host->tick(60);
        CHECK_MSG(!rig.demo.doc.gestureOpen() && rig.demo.doc.steps() == 1, "a wheel's burst that has rested is still open");
        return 0;
    }

    // Three handles in a row, a Tab stop each.
    std::vector<StandInHandle*> three;
    class ThreeWorkspace final : public tee::ui::Workspace
    {
    public:
        explicit ThreeWorkspace(tee::ui::WorkspaceContext& c) : Workspace(c)
        {
            three.clear();
            for (int i = 0; i < 3; ++i)
                three.push_back(&make<StandInHandle>(c.doc, c.doc.find("engine.compression")));
        }
        const char* id() const override { return "engine"; }
        const char* title() const override { return "ENGINE"; }
        std::vector<std::string> sections() const override { return { "engine" }; }

    protected:
        void layout(const funkgui::Rect& s) override
        {
            for (std::size_t i = 0; i < three.size(); ++i)
                three[i]->place = { s.x + 100.0f + 60.0f * static_cast<float>(i), s.centreY(), 40.0f, 40.0f };
        }
    };
    std::unique_ptr<tee::ui::Workspace> makeThree(tee::ui::WorkspaceContext& c) { return std::make_unique<ThreeWorkspace>(c); }

    // Shift+Tab goes back from handle to handle on the stage; past the first it leaves for the frame's buttons, as it did,
    // and the handle lets go of the driver's keys. Fails under: AppFrame::key without its Shift+Tab lines, or without
    // giving the stage its keys again there (Tab then goes to the inspector).
    VIEW_TEST(testShiftTab, "frame.shifttab")
    {
        HandleRig rig(&makeThree);
        AppFrame& f = *rig.frame;
        const auto at = [&] {
            for (std::size_t i = 0; i < three.size(); ++i)
                if (three[i]->takesAllKeys())
                    return static_cast<int>(i);
            return -1;
        };
        rig.host->click(f.stageRect().right() - 8.0f, f.stageRect().bottom() - 8.0f);
        PRESS_KEYS(*rig.host, "tab,tab,tab");
        CHECK(at() == 2);
        PRESS_KEYS(*rig.host, "shift+tab");
        CHECK_MSG(at() == 1 && f.focus() < 0, "Shift+Tab from the third handle is at " + std::to_string(at()));
        PRESS_KEYS(*rig.host, "shift+tab");
        CHECK(at() == 0 && f.keysToText());
        PRESS_KEYS(*rig.host, "tab");
        CHECK(at() == 1);
        PRESS_KEYS(*rig.host, "shift+tab,shift+tab");
        CHECK_MSG(at() == -1 && f.focus() >= 0, "past the first handle, Shift+Tab did not go on to the frame's buttons");
        CHECK_MSG(!f.keysToText(), "off the stage, and a handle still has the driver's keys");
        PRESS_KEYS(*rig.host, "tab");
        CHECK_MSG(at() == 0, "Tab after it does not come back to the stage's first handle");
        return 0;
    }

    // Tab, Shift+Tab in a drag: the handle keeps the focus, and Escape still takes the drag back. After it Tab goes on as ever.
    // Fails under: AppFrame::key without its Tab-in-a-drag lines.
    VIEW_TEST(testTabInDrag, "frame.tab.drag")
    {
        for (const char* tab : { "tab", "shift+tab" })
        {
            HandleRig rig(&makeThree);
            handle = three[1];
            const double was = rig.value();
            rig.pointer('d', 0.0f);
            rig.pointer('m', 10.0f);
            CHECK(rig.value() != was);
            PRESS_KEYS(*rig.host, tab);
            CHECK_MSG(!rig.frame->keysToText(), std::string(tab) + " in a drag gave a handle the driver's keys");
            PRESS_KEYS(*rig.host, "escape");
            CHECK_MSG(rig.value() == was, std::string(tab) + " in a drag, then Escape: the drag was not taken back");
            rig.pointer('u', 10.0f);
            CHECK(rig.demo.doc.steps() == 0 && !rig.demo.doc.gestureOpen());
            PRESS_KEYS(*rig.host, "tab");
            CHECK(three[2]->takesAllKeys());
        }
        return 0;
    }

    // The stage is asked for a handle only for a press on it: not for one on the open card, which lies over it, nor for one
    // on the inspector, whatever the stage would answer; the card stays as it is without a handle.
    // Fails under: AppFrame::pointerDown asking onHandle without its onStage.
    VIEW_TEST(testHandleAsked, "frame.card.asked")
    {
        cardHandles = true;
        for (const bool any : { false, true })
        {
            HandleRig rig(&makePart);
            AppFrame& f = *rig.frame;
            rig.host->click(handle->centre().x + 60.0f, handle->centre().y);
            rig.host->tick(30);
            CHECK(f.partCard().isOpen());
            const funkgui::Rect card = f.partCardItem().bounds(), v = f.inspectorValueRect("engine.compression");
            CHECK(!card.isEmpty() && !v.isEmpty() && f.stageRect().contains({ card.centreX(), card.y + 4.0f }));
            handleAnywhere = any;
            rig.host->click(card.centreX(), card.y + 4.0f);
            rig.host->tick(5);
            const bool onCard = f.partCard().isOpen();
            rig.host->click(v.centreX(), v.centreY());
            rig.host->tick(5);
            const bool offStage = f.partCard().isOpen();
            handleAnywhere = false;
            CHECK_MSG(onCard, "a press on the card itself was taken for a handle's: it closed");
            CHECK_MSG(offStage, "a press on the inspector was taken for a handle's: the card closed");
        }
        return 0;
    }

    // A burst on a handle of the stage, made by the wheel with no focus there, as the window loses the keyboard: closed at
    // once, and undo takes it back (frame.burst.gone is the inspector's).
    // Two lines of AppFrame::keysLost each do it: closeBursts(), and panes_->keysLost(), which tells every item of the stage.
    // Fails under: both gone (closing the inspector's bursts only, and the panes not told); either alone changes nothing.
    VIEW_TEST(testStageBurstGone, "frame.burst.stage")
    {
        HandleRig rig;
        handle->bursts = true;
        const double was = rig.value();
        rig.host->wheel(handle->centre().x, handle->centre().y, 1.0f);
        CHECK(rig.demo.doc.gestureOpen() && rig.value() == was + 1.0);
        rig.frame->keysLost();
        CHECK_MSG(!rig.demo.doc.gestureOpen(), "the keyboard lost, and the stage's burst is still open");
        PRESS_KEYS(*rig.host, "cmd+z");
        CHECK(rig.undos == 1 && rig.value() == was);
        return 0;
    }

    // The wheel's half second is no drag: Tab and Shift+Tab move the focus in it as ever.
    // Fails under: AppFrame::key's Tab line asking gestureOpen() for dragOpen().
    VIEW_TEST(testTabInBurst, "frame.tab.burst")
    {
        for (const bool back : { false, true })
        {
            HandleRig rig(&makeThree);
            AppFrame& f = *rig.frame;
            rig.host->click(f.stageRect().right() - 8.0f, f.stageRect().bottom() - 8.0f);
            PRESS_KEYS(*rig.host, "tab,tab");
            CHECK(three[1]->takesAllKeys());
            three[0]->bursts = true;   // not the focused one: leaving a handle closes its own burst
            rig.host->wheel(three[0]->centre().x, three[0]->centre().y, 1.0f);
            CHECK(rig.demo.doc.gestureOpen());
            PRESS_KEYS(*rig.host, back ? "shift+tab" : "tab");
            CHECK_MSG(three[back ? 0 : 2]->takesAllKeys(), std::string(back ? "Shift+Tab" : "Tab") + " after a wheel's step did nothing");
            three[0]->keysLost();   // (this stand-in's burst does not rest by itself)
        }
        return 0;
    }

    // Shift+Tab goes back through the stage's stops only while the stage has the keys. From the inspector's rows it leaves
    // for the frame's buttons, and Tab comes round to the rows; with one of the frame's buttons focused it goes on to the
    // one before; with the stage in a window of its own no handle behind the note is reached.
    // Fails under: AppFrame::key's Shift+Tab lines without hasKeys(&current()); without focus() < 0; without detachedShown().
    VIEW_TEST(testShiftTabElsewhere, "frame.shifttab.elsewhere")
    {
        const auto any = [] { return std::any_of(three.begin(), three.end(), [](const StandInHandle* h) { return h->takesAllKeys(); }); };
        {
            HandleRig rig(&makeThree);
            AppFrame& f = *rig.frame;
            const auto rowsHave = [&] { return f.inspectorRows() != nullptr && f.inspectorRows()->focus() >= 0; };
            const funkgui::Rect v = f.inspectorValueRect("engine.flywheel");
            rig.host->click(v.x - 60.0f, v.centreY());   // the row's name
            CHECK(rowsHave() && f.focus() < 0);
            PRESS_KEYS(*rig.host, "shift+tab");
            CHECK_MSG(f.focus() >= 0, "Shift+Tab from the inspector's rows did not reach the frame's buttons");
            PRESS_KEYS(*rig.host, "tab,tab");   // the last button, then the rows
            CHECK_MSG(!any() && rowsHave(), "Shift+Tab from the inspector, then Tab: the keys are on the stage");
        }
        {
            HandleRig rig(&makeThree);
            AppFrame& f = *rig.frame;
            rig.host->click(f.stageRect().right() - 8.0f, f.stageRect().bottom() - 8.0f);
            PRESS_KEYS(*rig.host, "tab,shift+tab");
            const int last = f.focus();
            CHECK(last >= 0 && !any());
            PRESS_KEYS(*rig.host, "shift+tab");
            CHECK_MSG(f.focus() >= 0 && f.focus() < last && !any(), "Shift+Tab from a button of the frame is at " + std::to_string(f.focus())
                                                                       + ", was at " + std::to_string(last));
        }
        {
            HandleRig rig(&makeThree);
            AppFrame& f = *rig.frame;
            rig.host->click(f.stageRect().right() - 8.0f, f.stageRect().bottom() - 8.0f);
            PRESS_KEYS(*rig.host, "tab,tab,tab");
            CHECK(any());
            rig.detached = true;   // and the key comes before the frame's next tick: after it the stage is no pane (Panes::set)
            CHECK(f.detachedShown());
            PRESS_KEYS(*rig.host, "shift+tab");
            CHECK_MSG(three[2]->takesAllKeys() && f.focus() >= 0, "Shift+Tab went back through a stage that is in a window of its own");
        }
        return 0;
    }

    // The watch passes a key's release on: what a stage does while a key is held ends. Fails under: GestureWatch::keyUp empty.
    VIEW_TEST(testWatchKeyUp, "gesture.watch.keyup")
    {
        struct Ups final : tee::ui::Board
        {
            using Board::Board;
            int ups = 0;
            void keyUp(const funkgui::KeyEvent&) override { ++ups; }
        };
        HandleRig rig;
        Ups inner(400, 300);
        tee::test::GestureWatch watch(inner, rig.demo.doc, TEE_GESTURE_FAIL);
        watch.keyUp({});
        CHECK_MSG(inner.ups == 1, "the watch keeps a key's release to itself");
        return 0;
    }
}
