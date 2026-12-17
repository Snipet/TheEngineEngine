// tests/ui/views/DetachedTests.cpp: a workspace in a window of its own (card FG3; ui/app/Detached.h,
// docs/handoffs/fg3-detached.md). The frame and the detached SCOPE each on a HeadlessHost of their own, over one demo, as
// the application's two windows are over one engine: the frame's OWN WINDOW opens it through FrameServices::detach (a
// small stand-in of the shell's), the frame's SCOPE becomes a card while it is open, the detached one is live off the
// frame's context, rests when nothing moves, follows the units and the build, carries the frame's command keys, and
// goes back by BRING BACK.
#include "ViewKit.h"

#include "app/AppFrame.h"
#include "app/Detached.h"
#include "kit/widgets/Widget.h"
#include "views/scope/ScopeWorkspace.h"

#include <funkgui/panel/HeadlessHost.h>

#include <functional>
#include <memory>
#include <string>

namespace
{
    using tee::ui::AppFrame;
    using tee::ui::DetachedWorkspace;
    using tee::ui::ScopeWorkspace;

    // The frame on its host, and what the shell does for a detached window: one Panel and its host, made by detach and
    // dropped by bringBack (the App's window closed).
    struct TwoWindows
    {
        tee::ui::DemoRig demo;
        std::string name = "Demo V8";
        bool unsaved = true;
        int undos = 0, redos = 0, mains = 0, detaches = 0;
        std::function<bool(const std::string&)> detach;   // the shell's FrameServices::detach
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<funkgui::HeadlessHost> host;
        // the second window (declared after the frame: it goes first)
        std::unique_ptr<funkgui::Panel> panel;
        std::unique_ptr<funkgui::HeadlessHost> second;

        explicit TwoWindows(int w = 1280, int h = 800)
        {
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.buildName = [this] { return name; };
            s.unsaved = [this] { return unsaved; };
            s.undo = [this] { ++undos; };
            s.redo = [this] { ++redos; };
            detach = [this](const std::string& id) {
                ++detaches;
                if (panel != nullptr)
                    return true;    // open already: raised
                panel = frame->makeDetached(id);
                if (panel == nullptr)
                    return false;
                second = std::make_unique<funkgui::HeadlessHost>(*panel, 0, 1.0f);
                second->resize(DetachedWorkspace::kWidth, DetachedWorkspace::kHeight);
                return true;
            };
            s.detach = detach;
            s.detached = [this](const std::string& id) { return panel != nullptr && id == "scope"; };
            s.bringBack = [this](const std::string&) { close(); };
            s.showMain = [this] { ++mains; };
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine,
                                               tee::ui::defaultSlots(), w, h);
            host = std::make_unique<funkgui::HeadlessHost>(*frame, 0, 1.0f);
            host->resize(w, h);
            host->tick(2);
        }
        ~TwoWindows() { close(); }
        void close()
        {
            second.reset();
            panel.reset();
        }
        DetachedWorkspace* detached() const { return static_cast<DetachedWorkspace*>(panel.get()); }
        ScopeWorkspace& detachedScope() const { return static_cast<ScopeWorkspace&>(detached()->workspace()); }
        ScopeWorkspace& frameScope() const { return static_cast<ScopeWorkspace&>(frame->workspace(frame->find("scope"))); }
        // One turn of the application: the main window, then the second (App ticks the windows in the order they opened).
        void turn(int n = 1)
        {
            for (int i = 0; i < n; ++i)
            {
                host->tick(1);
                if (second != nullptr)
                    second->tick(1);
            }
        }
        // Both windows ticked until neither wants full rate, then both drawn (an application at rest).
        void settle()
        {
            for (int i = 0; i < 600; ++i)
            {
                turn(1);
                if (!frame->wantsFullRate() && (panel == nullptr || !panel->wantsFullRate()))
                    break;
            }
            TEE_DRAW(*host);
            if (second != nullptr)
                TEE_DRAW(*second);
        }
        static tee::ui::Button* button(tee::ui::Workspace& ws, const std::string& title)
        {
            for (int i = 0; i < ws.count(); ++i)
                if (auto* b = dynamic_cast<tee::ui::Button*>(&ws.item(i)); b != nullptr && b->title() == title)
                    return b;
            return nullptr;
        }
    };

    funkgui::Point mid(const funkgui::Rect& r) { return { r.x + r.w * 0.5f, r.y + r.h * 0.5f }; }
}

// OWN WINDOW on the frame's SCOPE opens the second window; the frame's SCOPE is then a card and no longer reads; the
// detached SCOPE is live off the frame's demo, all six plots at its size, with no OWN WINDOW of its own; BRING BACK
// closes it and the frame's SCOPE reads again.
VIEW_TEST(testDetachedOpenBack, "detached.open")
{
    TwoWindows t;
    t.frame->show(t.frame->find("scope"));
    t.turn(4);
    tee::ui::Button* own = TwoWindows::button(t.frameScope(), "OWN WINDOW");
    CHECK(own != nullptr && own->shown());
    if (own == nullptr)
        return 1;
    const funkgui::Point p = mid(own->bounds());
    t.host->click(p.x, p.y);
    t.turn(2);
    CHECK(t.detached() != nullptr && t.detaches == 1);
    if (t.detached() == nullptr)
        return 1;
    CHECK(t.frame->detachedShown());
    CHECK(!t.frame->detachedShowRect().isEmpty() && !t.frame->detachedBackRect().isEmpty());
    // the frame's own SCOPE stands still; the detached one reads
    const int frameReads = t.frameScope().scopeReads(), oneReads = t.detachedScope().scopeReads();
    t.turn(30);
    CHECK(t.frameScope().scopeReads() == frameReads);
    CHECK(t.detachedScope().scopeReads() > oneReads);
    CHECK(!t.detachedScope().compact());
    for (const funkgui::Rect& r : t.detachedScope().panels())
        CHECK(!r.isEmpty());
    tee::ui::Button* ownThere = TwoWindows::button(t.detachedScope(), "OWN WINDOW");
    CHECK(ownThere != nullptr && !ownThere->shown());
    CHECK(TEE_DRAW(*t.second).prims.size() > 1000);
    // its title: the workspace, the build and its unsaved mark, the application
    CHECK_MSG(t.second->log.lastTitle == "SCOPE - Demo V8* - TheEngineEngine", t.second->log.lastTitle);
    t.unsaved = false;
    t.name = "Hot cam";
    t.turn(1);
    CHECK_MSG(t.second->log.lastTitle == "SCOPE - Hot cam - TheEngineEngine", t.second->log.lastTitle);
    const int titles = t.second->log.titles;
    t.turn(10);
    CHECK(t.second->log.titles == titles);   // written on a change only
    // SHOW asks the shell to raise it (detach again: no second window)
    const funkgui::Point s = mid(t.frame->detachedShowRect());
    t.host->click(s.x, s.y);
    CHECK(t.detaches == 2 && t.detached() != nullptr);
    // BRING BACK: closed; the frame's SCOPE is live again, its OWN WINDOW back
    const funkgui::Point b = mid(t.frame->detachedBackRect());
    t.host->click(b.x, b.y);
    t.turn(2);
    CHECK(t.detached() == nullptr);
    CHECK(!t.frame->detachedShown() && t.frame->detachedBackRect().isEmpty());
    const int again = t.frameScope().scopeReads();
    t.turn(30);
    CHECK(t.frameScope().scopeReads() > again);
    CHECK(own->shown());
    return 0;
}

// At rest (the engine off, the pointer away), the detached window wants nothing and draws nothing, as the frame; a
// change of units, or the engine starting, wants a frame again.
VIEW_TEST(testDetachedRest, "detached.rest")
{
    TwoWindows t;
    CHECK(t.detach("scope"));
    DetachedWorkspace& d = *t.detached();
    t.demo.engine.set("engine.state", 0.0);
    t.host->move(5000.0f, 5000.0f);
    t.second->move(5000.0f, 5000.0f);
    t.settle();
    t.turn(3);
    CHECK(!d.wantsFullRate());
    CHECK(!d.needsDraw());
    t.turn(60);
    CHECK(!d.needsDraw());
    // the units, in the frame's settings
    t.demo.units.choose(tee::ui::Quantity::pressure, t.demo.units.chosen(tee::ui::Quantity::pressure) == 0 ? 1 : 0);
    t.turn(1);
    CHECK(d.needsDraw());
    t.settle();
    t.turn(1);
    CHECK(!d.needsDraw());
    // the engine running: full rate
    t.demo.engine.set("engine.state", 2.0);
    t.turn(1);
    CHECK(d.wantsFullRate());
    return 0;
}

// The frame's command keys pressed in the detached window: Ctrl (or Cmd) Z undoes, Shift Z and Y redo, F raises the main
// window first; the same letters with no Ctrl or Cmd are not the frame's.
VIEW_TEST(testDetachedKeys, "detached.keys")
{
    TwoWindows t;
    CHECK(t.detach("scope"));
    t.turn(2);
    PRESS_KEYS(*t.second, "ctrl+z");
    CHECK(t.undos == 1);
    PRESS_KEYS(*t.second, "cmd+z");
    CHECK(t.undos == 2);
    PRESS_KEYS(*t.second, "ctrl+shift+z, ctrl+y");
    CHECK(t.redos == 2);
    // Ctrl F: the main window raised AND its inspector's search given the keys, typing (REV's finding 19b: not only the
    // raise). The frame on a workspace with an inspector (SCOPE's own stage is the card while detached).
    t.frame->show(t.frame->find("engine"));
    t.turn(2);
    CHECK(!t.frame->keysToText());
    PRESS_KEYS(*t.second, "ctrl+f");
    CHECK(t.mains == 1);
    t.turn(1);
    CHECK(t.frame->keysToText());
    CHECK(t.frame->inspectorHasKeys());
    PRESS_KEYS(*t.host, "escape");
    t.turn(1);
    PRESS_KEYS(*t.second, "z, y");     // no command: not the frame's
    CHECK(t.undos == 2 && t.redos == 2);
    CHECK(t.second->log.keysIgnored == 0);
    return 0;
}

// REV's finding 3 (17 Dec): Ctrl Z and Y pressed in the detached window are the DOCUMENT's undo and redo even while a
// text field of the main frame holds the keys there (its search, typed in a moment ago): never that field's own text
// undo, in a window the person is not looking at.
VIEW_TEST(testDetachedKeysField, "detached.keys.field")
{
    TwoWindows t;
    CHECK(t.detach("scope"));
    t.frame->show(t.frame->find("garage"));
    t.turn(2);
    CHECK(t.frame->openTextEntry("Save as") == AppFrame::Opened::typing);
    t.turn(2);
    PRESS_KEYS(*t.host, "c,a,m");                      // typed in the main frame's field
    const std::string typed = t.frame->textEntryText("Save as");
    CHECK_MSG(typed.find("cam") != std::string::npos, typed);
    CHECK(t.frame->keysToText());
    PRESS_KEYS(*t.second, "ctrl+z");                   // in SCOPE's window
    CHECK(t.undos == 1);
    PRESS_KEYS(*t.second, "ctrl+y");
    CHECK(t.redos == 1);
    CHECK_MSG(t.frame->textEntryText("Save as") == typed, t.frame->textEntryText("Save as") + " / " + typed);
    CHECK(t.frame->keysToText());                      // the field keeps the keys in its own window
    return 0;
}

// The shell's hook at the top of the detached Panel's tick (FG2's, for FunkGui's D-8): called once a tick, and BEFORE the
// workspace's own tick. Shown by its order: the hook moves the demo's Scope (a newer copy), and SCOPE reads that copy in
// the same tick, which it could not if the hook came after. Unset: nothing (the other cases).
VIEW_TEST(testDetachedBeforeTick, "detached.beforetick")
{
    TwoWindows t;
    CHECK(t.detach("scope"));
    t.turn(2);
    int calls = 0, readsAtHook = -1;
    t.detached()->setBeforeTick([&] {
        ++calls;
        readsAtHook = t.detachedScope().scopeReads();
        t.demo.engine.tick(1.0f / 60.0f);   // a newer Scope copy, for the workspace's tick to read
    });
    for (int i = 1; i <= 5; ++i)
    {
        t.second->tick(1);                  // the detached window alone (the frame not ticked)
        CHECK(calls == i);
        CHECK_MSG(t.detachedScope().scopeReads() > readsAtHook,
                  std::to_string(t.detachedScope().scopeReads()) + " reads, " + std::to_string(readsAtHook) + " at the hook");
    }
    t.detached()->setBeforeTick({});
    t.second->tick(3);
    CHECK(calls == 5);
    return 0;
}

// The build changes in the frame (eight cylinders to six): the detached SCOPE follows (its cylinders and the firing
// order it marks).
VIEW_TEST(testDetachedBuild, "detached.build")
{
    TwoWindows t;
    CHECK(t.detach("scope"));
    t.turn(4);
    CHECK(t.detachedScope().facts().cylinders == 8);
    const int f = t.demo.doc.find("engine.cylinders");
    CHECK(f >= 0);
    if (f < 0)
        return 1;
    t.demo.doc.beginGesture();
    t.demo.doc.set(f, 6.0);
    t.demo.doc.endGesture();
    t.turn(4);
    CHECK_MSG(t.detachedScope().facts().cylinders == 6, std::to_string(t.detachedScope().facts().cylinders));
    return 0;
}

namespace
{
    // An item that holds while a key is down, as a pedal or a strip does (SCOPE has none of its own yet): the hold ends
    // only by keysLost here (HeadlessHost sends no releases).
    struct HoldProbe final : tee::ui::Widget
    {
        bool held = false;
        int lost = 0;
        HoldProbe() : tee::ui::Widget(0) {}
        void keysLost() override
        {
            held = false;
            ++lost;
        }
        void draw(funkgui::Canvas&, const funkgui::Theme&, bool) const override {}
        void accessibility(std::vector<funkgui::A11yItem>&) const override {}
        bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }
        const char* kind() const override { return "probe"; }
    };
}

// FG2 (the lead's C, 17 Dec): SCOPE's window losing the keyboard (the shell's rawEvent on that window's FOCUS_LOST,
// MINIMIZED or HIDDEN) ends the holds its workspace's items began; turns do not, nor the main window's keysLost.
// Fails under: DetachedWorkspace::keysLost not forwarding to its workspace.
VIEW_TEST(testDetachedKeysLost, "detached.keyslost")
{
    TwoWindows t;
    CHECK(t.detach("scope"));
    if (t.detached() == nullptr)
        return 1;
    t.turn(2);
    auto owned = std::make_unique<HoldProbe>();
    HoldProbe& probe = *owned;
    t.detachedScope().add(std::move(owned));
    probe.held = true;                 // a key held in SCOPE's window
    t.turn(4);
    CHECK(probe.held && probe.lost == 0);
    t.frame->keysLost();               // the main window's loss is not this window's
    CHECK(probe.held && probe.lost == 0);
    t.detached()->keysLost();          // SCOPE's window minimised
    CHECK(!probe.held);
    CHECK(probe.lost == 1);
    return 0;
}
