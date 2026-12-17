#include "app/Detached.h"

#include "app/Look.h"

#include <funkgui/canvas/Canvas.h>
#include <funkgui/core/Theme.h>

#include <tee/app/Sources.h>

#include <algorithm>
#include <cmath>
#include <functional>

namespace tee::ui
{
    DetachedWorkspace::DetachedWorkspace(std::unique_ptr<Workspace> ws, std::function<bool(const funkgui::KeyEvent&)> toFrame,
                                         std::shared_ptr<int> alive, int width, int height)
        : ws_(std::move(ws)), toFrame_(std::move(toFrame)), alive_(std::move(alive)), width_(std::max(width, kMinW)),
          height_(std::max(height, kMinH))
    {
        if (alive_)
            ++*alive_;
        place();
        ws_->shownChanged(true);
    }

    DetachedWorkspace::~DetachedWorkspace()
    {
        ws_->shownChanged(false);   // a workspace that reads the Scope stops asking for it
        if (alive_)
            --*alive_;
    }

    std::string DetachedWorkspace::windowTitle() const
    {
        const FrameServices* s = ws_->context().services;
        std::string name = s != nullptr && s->buildName ? s->buildName() : std::string();
        if (name.empty())
            name = "Untitled";
        if (s != nullptr && s->unsaved && s->unsaved())
            name += "*";
        return std::string(ws_->title()) + " - " + name + " - TheEngineEngine";
    }

    std::string DetachedWorkspace::headerLine() const
    {
        const AppServices& app = ws_->context().app;
        const std::string all = app.status ? app.status() : std::string();
        return all.substr(0, all.find('\n'));
    }

    void DetachedWorkspace::place()
    {
        ws_->resize(width_, height_);
        ws_->place({ 0.0f, kHeadH, static_cast<float>(width_), static_cast<float>(height_) - kHeadH });
        dirty_ = true;
    }

    void DetachedWorkspace::attach(funkgui::HostServices& host)
    {
        host_ = &host;
        ws_->attach(host);
        place();
    }

    void DetachedWorkspace::resize(int w, int h)
    {
        w = std::max(w, kMinW);
        h = std::max(h, kMinH);
        if (w == width_ && h == height_)
            return;
        width_ = w;
        height_ = h;
        place();
    }

    void DetachedWorkspace::tick(float dt)
    {
        if (beforeTick_)
            beforeTick_();
        ws_->tick(dt);
        header_ = headerLine();
        // The window's title follows the build's name and its unsaved mark; written only when it changes.
        if (std::string t = windowTitle(); t != title_)
        {
            title_ = std::move(t);
            if (host_ != nullptr)
                host_->setWindowTitle(title_);
        }
    }

    std::uint64_t DetachedWorkspace::key() const
    {
        DrawKey k;
        k.mix(width_).mix(height_).mix(ws_->drawKey()).mix(ws_->context().units.revision());
        k.mix(std::hash<std::string>{}(header_));
        for (int i = 0; i < ws_->count(); ++i)
        {
            const Item& it = ws_->item(i);
            if (it.shown())
                k.mix(it.drawKey()).mix(it.settled() ? 1 : 0);
        }
        k.mix(ws_->tooltip().drawKey());
        return k.h;
    }

    bool DetachedWorkspace::needsDraw() const { return dirty_ || key() != drawnKey_; }

    bool DetachedWorkspace::wantsFullRate() const
    {
        if (ws_->moving())
            return true;
        const double s = ws_->context().live.get(telemetry::kState);
        return std::isfinite(s) && s >= 0.5 && s < 2.5;   // cranking or running: the live values move (the frame's rule)
    }

    void DetachedWorkspace::draw(funkgui::Canvas& c, const funkgui::Theme& th)
    {
        const look::Palette p = look::Palette::of(th);
        const float w = static_cast<float>(width_);
        c.rrect(0.0f, 0.0f, w, kHeadH, 0.0f, p.panel);
        c.hairlineH(0.0f, c.snapY(kHeadH - 1.0f), w, p.edge);
        const float x = look::kPad;
        c.text(ws_->title(), x, 8.0f, look::kTitle, p.value);
        const float tx = x + c.textWidth(ws_->title(), look::kTitle) + 18.0f;
        if (!header_.empty())
        {
            const bool error = header_.rfind("error:", 0) == 0;
            const funkgui::Canvas::ClipScope clip(c, { tx, 0.0f, std::max(0.0f, w - tx - look::kPad), kHeadH });
            c.text(header_.c_str(), tx, 9.0f, look::kBody, error ? p.warning : p.text);
        }
        {
            const funkgui::Canvas::ClipScope clip(c, { 0.0f, kHeadH, w, static_cast<float>(height_) - kHeadH });
            ws_->draw(c, th);
        }
        drawnKey_ = key();
        dirty_ = false;
        ++draws_;
    }

    // ---- input: the workspace's ---------------------------------------------------------------------------------------
    void DetachedWorkspace::pointerMove(const funkgui::PointerEvent& e) { ws_->pointerMove(e); }
    void DetachedWorkspace::pointerExit() { ws_->pointerExit(); }
    void DetachedWorkspace::pointerDown(const funkgui::PointerEvent& e)
    {
        dirty_ = true;
        ws_->pointerDown(e);
    }
    void DetachedWorkspace::pointerDrag(const funkgui::PointerEvent& e) { ws_->pointerDrag(e); }
    void DetachedWorkspace::pointerUp(const funkgui::PointerEvent& e)
    {
        dirty_ = true;
        ws_->pointerUp(e);
    }
    void DetachedWorkspace::doubleClick(const funkgui::PointerEvent& e) { ws_->doubleClick(e); }
    bool DetachedWorkspace::wheel(const funkgui::WheelEvent& e) { return ws_->wheel(e); }

    bool DetachedWorkspace::key(const funkgui::KeyEvent& e)
    {
        dirty_ = true;
        if (ws_->key(e))
            return true;
        // The frame's own commands (Cmd or Ctrl with Z, Y or F: undo, redo, the inspector's search) act from here too.
        const bool command = e.mods.cmd || e.mods.ctrl;
        const bool frames = command && e.key == funkgui::Key::character
                            && (e.ch == 'z' || e.ch == 'Z' || e.ch == 'y' || e.ch == 'Y' || e.ch == 'f' || e.ch == 'F');
        return frames && toFrame_ && toFrame_(e);
    }

    funkgui::Cursor DetachedWorkspace::cursor() const { return ws_->cursor(); }
    void DetachedWorkspace::accessibility(std::vector<funkgui::A11yItem>& out) const { ws_->accessibility(out); }
    uint32_t DetachedWorkspace::a11yRevision() const { return ws_->a11yRevision(); }
    void DetachedWorkspace::a11yAction(uint32_t id, funkgui::A11yAction a, double value)
    {
        dirty_ = true;
        ws_->a11yAction(id, a, value);
    }
    void DetachedWorkspace::closeGestures() { ws_->closeGestures(); }
}
