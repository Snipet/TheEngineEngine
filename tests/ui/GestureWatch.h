// tests/ui/GestureWatch.h: no scripted interaction leaves a gesture open on the document (IE-1; the lead's ruling, 22 Dec).
// The host refuses undo while a gesture is open, so one that leaks (a control gone in mid-drag, a beginGesture whose end
// never comes) means no undo for the rest of the session.
//
// One place for every script: a Panel that stands between the HeadlessHost and the Panel under test, passes everything on
// and sees every press, key, wheel turn and tick. A case adds nothing. It fails the running case, once, naming the input
// the gesture was left open after:
//   - the document's gesture open with no pointer held kRest seconds of ticks after the last input (a burst of steps rests
//     for half a second, FieldInspector::step and HandleSet: longer is a leak), wherever in the case that is;
//   - open after closeGestures(): the window hidden or closed, its focus lost, and the host's own end;
//   - open at the case's end, once a burst has had its rest (End, a rig's last member).
// A rig:
//     std::unique_ptr<tee::test::GestureWatch> watch;            // before `host`: it outlives it
//     std::unique_ptr<funkgui::HeadlessHost> host;
//     tee::test::GestureWatch::End end;                          // last: runs while the host is there
//     ...
//     watch = std::make_unique<tee::test::GestureWatch>(*panel, doc, TEE_GESTURE_FAIL);
//     host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, 2.0f);
//     end.of(*watch);
#pragma once

#include "kit/bind/Fields.h"

#include <funkgui/panel/Panel.h>

#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace tee::test
{
    class GestureWatch final : public funkgui::Panel
    {
    public:
        static constexpr double kRest = 0.75;
        using Fail = std::function<void(const std::string&)>;

        GestureWatch(funkgui::Panel& inner, const tee::ui::FieldDoc& doc, Fail fail)
            : inner_(inner), doc_(doc), fail_(std::move(fail))
        {
        }

        // The case is over: a burst is given its rest, then nothing may be open. A pointer still held is the case's own.
        void finish()
        {
            for (int i = 0; i < 60 && doc_.gestureOpen() && !pressed_; ++i)
                inner_.tick(1.0f / 60.0f);
            if (!pressed_)
                closed("at the end of the case");
        }
        struct End
        {
            End() = default;
            End(End&& o) noexcept : watch_(std::exchange(o.watch_, nullptr)) {}
            End& operator=(End&&) = delete;
            ~End()
            {
                if (watch_ != nullptr)
                    watch_->finish();
            }
            void of(GestureWatch& w) { watch_ = &w; }

        private:
            GestureWatch* watch_ = nullptr;
        };

        void tick(float dt) override
        {
            inner_.tick(dt);
            if (!doc_.gestureOpen() || pressed_)
                idle_ = 0.0;
            else if ((idle_ += static_cast<double>(dt)) > kRest)
                closed("with nothing held, " + std::to_string(kRest).substr(0, 4) + " s after the last input");
        }
        void pointerDown(const funkgui::PointerEvent& e) override
        {
            pressed_ = true;
            input("a press");
            inner_.pointerDown(e);
        }
        void pointerDrag(const funkgui::PointerEvent& e) override { inner_.pointerDrag(e); }
        void pointerUp(const funkgui::PointerEvent& e) override
        {
            inner_.pointerUp(e);
            pressed_ = false;
            input("a release");
        }
        void doubleClick(const funkgui::PointerEvent& e) override { input("a double-click"); inner_.doubleClick(e); }
        bool wheel(const funkgui::WheelEvent& e) override { input("the wheel"); return inner_.wheel(e); }
        bool key(const funkgui::KeyEvent& e) override
        {
            input("a key");
            return inner_.key(e);
        }
        void closeGestures() override
        {
            inner_.closeGestures();
            pressed_ = false;
            closed("after closeGestures()");
        }

        // The rest, passed on.
        void attach(funkgui::HostServices& h) override { inner_.attach(h); }
        int width() const override { return inner_.width(); }
        int height() const override { return inner_.height(); }
        void idle(double now) override { inner_.idle(now); }
        void draw(funkgui::Canvas& c, const funkgui::Theme& t) override { inner_.draw(c, t); }
        bool wantsFullRate() const override { return inner_.wantsFullRate(); }
        void pointerMove(const funkgui::PointerEvent& e) override { inner_.pointerMove(e); }
        void pointerExit() override { inner_.pointerExit(); }
        bool magnify(const funkgui::MagnifyEvent& e) override { return inner_.magnify(e); }
        void keyUp(const funkgui::KeyEvent& e) override { inner_.keyUp(e); }
        funkgui::Cursor cursor() const override { return inner_.cursor(); }
        void accessibility(std::vector<funkgui::A11yItem>& out) const override { inner_.accessibility(out); }
        uint32_t a11yRevision() const override { return inner_.a11yRevision(); }
        void a11yAction(uint32_t id, funkgui::A11yAction a, double v = 0) override
        {
            input("an accessibility action");
            inner_.a11yAction(id, a, v);
        }
        bool filesInterest(const std::vector<std::string>& f) const override { return inner_.filesInterest(f); }
        void filesDropped(const std::vector<std::string>& f) override { inner_.filesDropped(f); }
        void filesDragEnter(const std::vector<std::string>& f, float x, float y) override { inner_.filesDragEnter(f, x, y); }
        void filesDragMove(float x, float y) override { inner_.filesDragMove(x, y); }
        void filesDragExit() override { inner_.filesDragExit(); }
        bool resizable() const override { return inner_.resizable(); }
        int minWidth() const override { return inner_.minWidth(); }
        int minHeight() const override { return inner_.minHeight(); }
        void resize(int w, int h) override { inner_.resize(w, h); }
        bool needsDraw() const override { return inner_.needsDraw(); }
        bool wantsTextInput() const override { return inner_.wantsTextInput(); }
        funkgui::Rect textInputRect() const override { return inner_.textInputRect(); }
        void textComposition(const funkgui::TextComposition& c) override { inner_.textComposition(c); }

    private:
        void input(const char* what)
        {
            if (!doc_.gestureOpen())
                last_ = what;            // (the input a leak began at, not the last one after it)
            idle_ = 0.0;
        }
        void closed(const std::string& when)
        {
            if (!doc_.gestureOpen() || said_)
                return;
            said_ = true;
            fail_("a gesture is left open on the document " + when + "; it was opened at or after " + last_
                  + " (undo is refused while it is)");
        }

        funkgui::Panel& inner_;
        const tee::ui::FieldDoc& doc_;
        Fail fail_;
        std::string last_ = "the start";
        double idle_ = 0.0;
        bool pressed_ = false, said_ = false;
    };
}
