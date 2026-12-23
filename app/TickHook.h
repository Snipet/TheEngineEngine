// app/TickHook.h: the application's main Panel with the frame's own work run at the start of every tick, wherever
// FunkGui ticks it. The frame's work runs from the top Panels' own tick and from nowhere else (ONE mechanism, the lead's
// ruling of 17 Dec): this forwarder for the main window, DetachedWorkspace::setBeforeTick for SCOPE's window. Why not
// funkgui::desktop::App's AppOptions::beforeTick: it runs in every turn in which a window is due, also when that window
// is minimised or hidden and ticks nothing (FunkGui finding D-3), and never for the frames FunkGui draws from its event
// watch during a resize or an expose (HostWindow::frameAlone -> frame, which call only the per-window hook DesktopHost
// fills: finding D-8, docs/handoffs/funkgui-0.29-findings.md). So the work rides on Panel::tick: it runs exactly where
// DesktopHost's beforeTick ran, just before the Panel ticks, turn or watch alike. app/Main.cpp's tickHook keeps it to
// once a moment, and sets aside for the next turn what must not happen inside a frame (a window closed, a picture read
// back, a window minimised). It can go when App's beforeTick runs for every frame that ticks and for no other.
//
// What it forwards, against include/funkgui/panel/Panel.h at the pin (FunkGui 4195214): all 35 virtuals: attach, width,
// height, tick (after the hook), idle, draw, wantsFullRate, pointerMove, pointerExit, pointerDown, pointerDrag,
// pointerUp, doubleClick, wheel, magnify, key, cursor, accessibility, a11yRevision, a11yAction, closeGestures,
// filesInterest, filesDropped, filesDragEnter, filesDragMove, filesDragExit, resizable, minWidth, minHeight, resize,
// needsDraw, keyUp, wantsTextInput, textInputRect, textComposition. attach hands the inner Panel the window itself as its
// HostServices (setWindowTitle and the rest go straight through). A virtual FunkGui adds later would not be forwarded:
// shell.tickhook.guard (tests/shell/TickHookGuard.cmake) fails then, naming it.
#pragma once

#include "FrameTimes.h"
#include "SteadyNs.h"

#include <funkgui/panel/Panel.h>

#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace tee::app
{
    class TickHook final : public funkgui::Panel
    {
    public:
        // `times`: the frame recorder (app/FrameTimes.h), told when the tick and the draw begin and end; none: null.
        TickHook(funkgui::Panel& inner, std::function<void()> beforeTick, FrameTimes* times = nullptr)
            : inner_(inner), beforeTick_(std::move(beforeTick)), times_(times)
        {
        }

        void tick(float dt) override
        {
            if (times_ != nullptr)
                times_->tickBegins(steadyNs(), dt);
            if (beforeTick_)
                beforeTick_();
            if (times_ != nullptr)
                times_->workEnds(steadyNs());
            inner_.tick(dt);
            if (times_ != nullptr)
                times_->tickEnds(steadyNs());
        }

        void attach(funkgui::HostServices& h) override { inner_.attach(h); }
        int width() const override { return inner_.width(); }
        int height() const override { return inner_.height(); }
        void idle(double now) override { inner_.idle(now); }
        void draw(funkgui::Canvas& c, const funkgui::Theme& t) override
        {
            if (times_ != nullptr)
                times_->drawBegins(steadyNs());
            inner_.draw(c, t);
            if (times_ != nullptr)
                times_->drawEnds(steadyNs());
        }
        bool wantsFullRate() const override
        {
            const bool full = inner_.wantsFullRate();
            if (times_ != nullptr)
                times_->askedFullRate(full);        // (FunkGui asks once a frame, at its end)
            return full;
        }
        void pointerMove(const funkgui::PointerEvent& e) override { inner_.pointerMove(e); }
        void pointerExit() override { inner_.pointerExit(); }
        void pointerDown(const funkgui::PointerEvent& e) override { inner_.pointerDown(e); }
        void pointerDrag(const funkgui::PointerEvent& e) override { inner_.pointerDrag(e); }
        void pointerUp(const funkgui::PointerEvent& e) override { inner_.pointerUp(e); }
        void doubleClick(const funkgui::PointerEvent& e) override { inner_.doubleClick(e); }
        bool wheel(const funkgui::WheelEvent& e) override { return inner_.wheel(e); }
        bool magnify(const funkgui::MagnifyEvent& e) override { return inner_.magnify(e); }
        bool key(const funkgui::KeyEvent& e) override { return inner_.key(e); }
        funkgui::Cursor cursor() const override { return inner_.cursor(); }
        void accessibility(std::vector<funkgui::A11yItem>& out) const override { inner_.accessibility(out); }
        uint32_t a11yRevision() const override { return inner_.a11yRevision(); }
        void a11yAction(uint32_t id, funkgui::A11yAction a, double v = 0) override { inner_.a11yAction(id, a, v); }
        void closeGestures() override { inner_.closeGestures(); }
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
        void keyUp(const funkgui::KeyEvent& e) override { inner_.keyUp(e); }
        bool wantsTextInput() const override { return inner_.wantsTextInput(); }
        funkgui::Rect textInputRect() const override { return inner_.textInputRect(); }
        void textComposition(const funkgui::TextComposition& c) override { inner_.textComposition(c); }

        funkgui::Panel& inner() const noexcept { return inner_; }

    private:
        funkgui::Panel& inner_;
        std::function<void()> beforeTick_;
        FrameTimes* times_ = nullptr;
    };
}
