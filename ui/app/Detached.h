// ui/app/Detached.h: one workspace in a window of its own, beside the frame (card FG3: SCOPE on the second monitor while
// driving; docs/handoffs/fg3-detached.md).
//
//   +------------------------------------------------------------------------------------------------+
//   | SCOPE   the status line's first line                                                            |  header
//   +------------------------------------------------------------------------------------------------+
//   | the workspace's stage: the whole window under the header                                       |
//   +------------------------------------------------------------------------------------------------+
//
// The workspace is a second one, made by its registered factory over the frame's OWN WorkspaceContext, by reference:
// the document, the telemetry and its Live, the Scope, the dyno, the units, the selection and the services are the
// frame's; what is the workspace's alone (SCOPE's FREEZE, its plots, its speed map) is this one's. So it must go before
// the frame (AppFrame::makeDetached makes it; the shell closes its window in Shown::panelGoing).
//
// A Panel of its own (not a Board): every input goes to the workspace, which keeps its items to its stage. As the
// frame: needsDraw() is false while nothing drawn changed (Panel's default would record a frame at every idle tick of
// its window); wantsFullRate() while the workspace moves or the engine cranks or runs. The keys the frame takes for
// itself (Cmd or Ctrl with Z, Y or F) are handed to the frame when the workspace leaves them (`toFrame`), so undo,
// redo and the search act from this window too; the driving keys reach the car by the shell's raw route whichever
// window has the focus (app/WindowEvents.h). The window's title (HostServices::setWindowTitle) is
// "SCOPE - <build name>* - TheEngineEngine", written when it changes. UI thread only.
#pragma once

#include "app/Workspace.h"

#include <funkgui/panel/Panel.h>

#include <functional>
#include <memory>
#include <string>

namespace tee::ui
{
    class DetachedWorkspace final : public funkgui::Panel
    {
    public:
        static constexpr float kHeadH = 28.0f;
        static constexpr int kWidth = 1280, kHeight = 800;   // all six of SCOPE's plots (a stage of 1000 x 640 or more)
        static constexpr int kMinW = 640, kMinH = 440;

        // `ws` lives on the frame's context; `toFrame` takes a command key the workspace left (may be empty).
        // `alive`: its frame's count of such Panels (AppFrame::makeDetached), raised while this one lives: the frame
        // refuses to go first.
        DetachedWorkspace(std::unique_ptr<Workspace> ws, std::function<bool(const funkgui::KeyEvent&)> toFrame = {},
                          std::shared_ptr<int> alive = {}, int width = kWidth, int height = kHeight);
        ~DetachedWorkspace() override;

        Workspace& workspace() const noexcept { return *ws_; }
        // Called at the top of every tick(), before the workspace's own (empty: nothing). The shell's: the frame's work
        // this window's frames need when they come from somewhere its turn does not run it (FunkGui's D-8, FG2's: a
        // live resize draws from the event watch). Whether it runs that work once a turn is the shell's rule, not this.
        void setBeforeTick(std::function<void()> f) { beforeTick_ = std::move(f); }
        // "SCOPE - <build name>* - TheEngineEngine" (the build's name and its unsaved mark from FrameServices).
        std::string windowTitle() const;
        // The header's line: the status line's first line ("" when none).
        std::string headerLine() const;
        int drawCount() const noexcept { return draws_; }

        // funkgui::Panel
        void attach(funkgui::HostServices& host) override;
        int width() const override { return width_; }
        int height() const override { return height_; }
        int minWidth() const override { return kMinW; }
        int minHeight() const override { return kMinH; }
        bool resizable() const override { return true; }
        void resize(int w, int h) override;
        void tick(float dt) override;
        void draw(funkgui::Canvas& c, const funkgui::Theme& th) override;
        bool needsDraw() const override;
        bool wantsFullRate() const override;
        void pointerMove(const funkgui::PointerEvent& e) override;
        void pointerExit() override;
        void pointerDown(const funkgui::PointerEvent& e) override;
        void pointerDrag(const funkgui::PointerEvent& e) override;
        void pointerUp(const funkgui::PointerEvent& e) override;
        void doubleClick(const funkgui::PointerEvent& e) override;
        bool wheel(const funkgui::WheelEvent& e) override;
        bool key(const funkgui::KeyEvent& e) override;
        funkgui::Cursor cursor() const override;
        void accessibility(std::vector<funkgui::A11yItem>& out) const override;
        uint32_t a11yRevision() const override;
        void a11yAction(uint32_t id, funkgui::A11yAction a, double value) override;
        void closeGestures() override;
        // The window lost the keyboard (its focus lost, minimised, hidden: the shell's rawEvent, FG2): every hold a key
        // began in the workspace's items ends now (Board::keysLost).
        void keysLost() { ws_->keysLost(); }

    private:
        std::uint64_t key() const;
        void place();

        std::unique_ptr<Workspace> ws_;
        std::function<bool(const funkgui::KeyEvent&)> toFrame_;
        std::shared_ptr<int> alive_;
        std::function<void()> beforeTick_;
        funkgui::HostServices* host_ = nullptr;
        int width_, height_;
        std::string title_, header_;
        std::uint64_t drawnKey_ = 0;
        bool dirty_ = true;
        int draws_ = 0;
    };
}
