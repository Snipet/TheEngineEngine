// tests/shell/app/KeysTypingTest.cpp: while a text field of the frame has the keyboard, no key drives the car and the
// keys the field wants reach it (the owner's report, 29 Nov, 4.2: "Pressing Return in the Save As field to save ...
// started the engine"; a space lost in every field). The real way: SDL's key and text events, as SDL makes them, through
// the window's own order (app/WindowEvents.h, the one app/Main.cpp's rawEvent uses), and what it does not take on to the
// frame as FunkGui's DesktopHost delivers it (keyFromSdl for a key; each code point textIsCharacter keeps for text).
// The field is opened through the frame's own click (AppFrame::openTextEntry, U1's). The driver is read from the
// controls' frame (input/Controls.h) after its tick.
#include "Engine.h"
#include "Offline.h"
#include "Options.h"
#include "WindowEvents.h"

#include "input/Controls.h"
#include "input/Driver.h"
#include "input/SdlInput.h"
#include "player/SimAdapter.h"

#include "app/AppFrame.h"
#include "tee/Build.h"
#include "views/garage/GarageView.h"
#include "views/garage/GarageWorkspace.h"
#include "views/valves/ValvesWorkspace.h"

#include <funkgui/desktop/DesktopInput.h>
#include <funkgui/panel/HeadlessHost.h>

#include <SDL3/SDL.h>

#include <catch2/catch_test_macros.hpp>

#include <memory>
#include <string>
#include <vector>

using namespace tee;

namespace
{
    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        app::Shown shown;
        std::unique_ptr<funkgui::HeadlessHost> host;
        std::unique_ptr<input::SdlInput> sdl;
        std::unique_ptr<app::WindowEvents> events;
        // GARAGE as the frame shows it: the present workspace, or with `pilot` the pilot (UI-P1: --pilot garage)
        ui::GarageWorkspace* garage = nullptr;
        ui::GarageView* view = nullptr;

        explicit Rig(bool pilot = false)
        {
            if (pilot)
                options.pilots = { "garage" };
            options.engine = "sim";
            options.sim = TEE_SOURCE_SIM_DIR;
            engine = app::loadEngine(options, 48000.0);
            REQUIRE(engine.error.empty());
            REQUIRE(engine.sim != nullptr);
            REQUIRE(engine.sim->waitReady(120.0));
            controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
            shown = app::makePanel(options, engine, *controls, false);
            REQUIRE(shown.problem.empty());
            REQUIRE(shown.keysToText);
            host = std::make_unique<funkgui::HeadlessHost>(*shown.panel, 0, 1.0f);
            sdl = std::make_unique<input::SdlInput>(*controls);
            // the window's order, as Main makes it (no commands or device in a test: neither takes these keys)
            events = std::make_unique<app::WindowEvents>(app::frameParts(shown, *sdl, *controls));
            const std::vector<std::string> ids = shown.workspaces();
            for (std::size_t i = 0; i < ids.size(); ++i)
                if (ids[i] == "garage")
                {
                    shown.showWorkspace(static_cast<int>(i));
                    garage = dynamic_cast<ui::GarageWorkspace*>(&frame()->workspace(static_cast<int>(i)));
                    view = ui::garageViewOf(frame()->workspace(static_cast<int>(i)));
                }
            REQUIRE((pilot ? view != nullptr && garage == nullptr : garage != nullptr && view == nullptr));
            frames(5);
            // Save As shows on the current build's card: a shipped whole build opened, and chosen
            std::string id;
            for (const ui::garage::BuildSummary& b : library().builds())
                if (b.part == ui::garage::Part::whole && !b.user)
                {
                    id = b.id;
                    break;
                }
            REQUIRE_FALSE(id.empty());
            std::string why;
            REQUIRE(library().load(id, ui::garage::Part::whole, why));
            frames(3);
            choose(id);
            frames(3);
        }

        ui::AppFrame* frame() const { return dynamic_cast<ui::AppFrame*>(shown.panel.get()); }
        // The garage's own, whichever it is.
        ui::garage::Library& library() const { return garage != nullptr ? garage->library() : view->library(); }
        void choose(const std::string& id) const { garage != nullptr ? garage->choose(id) : view->choose(id); }

        // The window's frames: the order's once-a-frame, the controls, the engine, the panel.
        void frames(int n)
        {
            for (int i = 0; i < n; ++i)
            {
                events->frame();
                controls->tick(1.0f / 60.0f);
                engine.frame();
                if (shown.frame)
                    shown.frame();
                host->tick(1);
            }
        }

        // One SDL event through the order; what it does not take, to the frame as DesktopHost would.
        void deliver(const SDL_Event& e)
        {
            if (events->handle(e))
                return;
            if (e.type == SDL_EVENT_KEY_DOWN)
            {
                funkgui::KeyEvent ev;
                if (funkgui::desktop::keyFromSdl(static_cast<uint32_t>(e.key.key), static_cast<uint16_t>(e.key.mod),
                                                 false, ev))
                    shown.panel->key(ev);
            }
            else if (e.type == SDL_EVENT_TEXT_INPUT)
            {
                const std::string_view text(e.text.text);
                std::size_t at = 0;
                for (char32_t cp = funkgui::desktop::nextCodePoint(text, at); cp != 0;
                     cp = funkgui::desktop::nextCodePoint(text, at))
                    if (funkgui::desktop::textIsCharacter(cp))
                    {
                        funkgui::KeyEvent ev;
                        ev.key = funkgui::Key::character;
                        ev.ch = cp;
                        shown.panel->key(ev);
                    }
            }
        }

        static SDL_Event keyEvent(bool down, int scancode, SDL_Keycode keycode)
        {
            SDL_Event e{};
            e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
            e.key.scancode = static_cast<SDL_Scancode>(scancode);
            e.key.key = keycode;
            e.key.down = down;
            return e;
        }
        void keyDown(int scancode, SDL_Keycode keycode) { deliver(keyEvent(true, scancode, keycode)); }
        void keyUp(int scancode, SDL_Keycode keycode) { deliver(keyEvent(false, scancode, keycode)); }
        void text(const char* t)
        {
            SDL_Event e{};
            e.type = SDL_EVENT_TEXT_INPUT;
            e.text.text = t;
            deliver(e);
        }

        // A key pressed and let go as SDL reports it: the key down, its text (a printable key's, as SDL sends it; a
        // space's too, which FunkGui's text path skips), the key up.
        void press(int scancode, SDL_Keycode keycode, const char* typed)
        {
            keyDown(scancode, keycode);
            if (typed != nullptr)
                text(typed);
            keyUp(scancode, keycode);
            frames(1);
        }

        const ControlsFrame& driver() const { return controls->frame(); }
    };
}

namespace
{
    void case0(bool pilot)
    {
        Rig rig(pilot);
        REQUIRE(rig.frame()->openTextEntry("Save as") == ui::AppFrame::Opened::typing);
        rig.frames(2);
        const int shiftsBefore = rig.driver().shiftUp;

        // "V8 e": a letter the driver binds (E: shift up), a space (the handbrake), as SDL sends them
        rig.press(SDL_SCANCODE_V, SDLK_V, "V");
        rig.press(SDL_SCANCODE_8, SDLK_8, "8");
        rig.keyDown(SDL_SCANCODE_SPACE, SDLK_SPACE);
        rig.text(" ");
        rig.frames(2);
        CHECK(rig.driver().handbrake == 0.0f);   // the space held: no handbrake
        rig.keyUp(SDL_SCANCODE_SPACE, SDLK_SPACE);
        rig.press(SDL_SCANCODE_E, SDLK_E, "e");
        CHECK(rig.frame()->textEntryText("Save as") == "V8 e");
        CHECK(rig.driver().shiftUp == shiftsBefore);   // E typed, not a shift

        // Return: Save As saves (the field closes), the engine is not started
        rig.keyDown(SDL_SCANCODE_RETURN, SDLK_RETURN);
        rig.frames(2);
        CHECK(rig.driver().ignition != 2);
        rig.keyUp(SDL_SCANCODE_RETURN, SDLK_RETURN);
        rig.frames(3);
        CHECK_FALSE(rig.frame()->keysToText());
        bool saved = false;
        for (const ui::garage::BuildSummary& b : rig.library().builds())
            saved = saved || (b.user && b.name == "V8 e");
        CHECK(saved);
        CHECK(rig.driver().ignition != 2);
    }

    // Return held (the starter; "hold: stop" on a running engine) when a click gives a field the keyboard: the key is let go
    // for the driver at that moment. A press that already cranks a stopped engine finishes its crank (input/Driver.h: a tap
    // is enough, at most crankMax), but the key still held no longer counts: the start ends while Return is still down, so
    // it cannot become a hold. Its key up, later, is the host's, and does not commit the field. On today's order the key
    // held keeps the start on for as long as it is down.
    void case1(bool pilot)
    {
        Rig rig(pilot);
        rig.keyDown(SDL_SCANCODE_RETURN, SDLK_RETURN);   // the starter held, no field
        rig.frames(3);
        REQUIRE(rig.driver().ignition == 2);
        // a click into Save As meanwhile; Return still down
        REQUIRE(rig.frame()->openTextEntry("Save as") == ui::AppFrame::Opened::typing);
        rig.frames(static_cast<int>(60.0f * (input::DriverSettings{}.crankMax + 0.5f)));
        CHECK(rig.driver().ignition != 2);               // the crank over, the held key not counted
        rig.keyUp(SDL_SCANCODE_RETURN, SDLK_RETURN);     // its key up: the driver's (it took the press), already let go
        rig.frames(2);
        CHECK(rig.driver().ignition != 2);
        CHECK(rig.frame()->keysToText());                // a lone key up did not commit or close the field
    }

    void case2(bool pilot)
    {
        Rig rig(pilot);
        REQUIRE(rig.frame()->openTextEntry("Save as") == ui::AppFrame::Opened::typing);
        rig.frames(2);
        rig.keyDown(SDL_SCANCODE_W, SDLK_W);   // the throttle's key, held while typing
        rig.text("w");
        rig.frames(5);
        CHECK(rig.driver().throttle == 0.0f);
        rig.press(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, nullptr);   // the field let go, W still down
        rig.frames(2);
        CHECK_FALSE(rig.frame()->keysToText());
        rig.frames(10);
        CHECK(rig.driver().throttle == 0.0f);   // the driver never saw W go down
        rig.keyUp(SDL_SCANCODE_W, SDLK_W);
        rig.frames(2);
        CHECK(rig.driver().throttle == 0.0f);
        rig.keyDown(SDL_SCANCODE_W, SDLK_W);    // pressed again: it drives
        rig.frames(10);
        CHECK(rig.driver().throttle > 0.0f);
        rig.keyUp(SDL_SCANCODE_W, SDLK_W);
    }

    // FG4's case for FG2 (17 Dec): a key's release goes where its press went (app/WindowEvents.h). A press the frame took
    // while a field typed, released after the field let go, is the frame's release, not a lone up for the driver.
    void case3(bool pilot)
    {
        Rig rig(pilot);
        REQUIRE(rig.frame()->openTextEntry("Save as") == ui::AppFrame::Opened::typing);
        rig.frames(2);
        const bool downTaken = rig.events->handle(Rig::keyEvent(true, SDL_SCANCODE_SPACE, SDLK_SPACE));
        CHECK_FALSE(downTaken);                          // the press: the host's (the field types)
        rig.text(" ");
        rig.press(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, nullptr);   // the field let go, Space still down
        rig.frames(2);
        REQUIRE_FALSE(rig.frame()->keysToText());
        const bool upTaken = rig.events->handle(Rig::keyEvent(false, SDL_SCANCODE_SPACE, SDLK_SPACE));
        CHECK(upTaken == downTaken);                     // the release: the host's too
        rig.frames(2);
        CHECK(rig.driver().handbrake == 0.0f);
    }

    // Its mirror: a press the driver took, released after a field began typing, is still the driver's release (the host's
    // frame never sees a lone up), and the driver is let go.
    void case4(bool pilot)
    {
        Rig rig(pilot);
        const bool downTaken = rig.events->handle(Rig::keyEvent(true, SDL_SCANCODE_SPACE, SDLK_SPACE));
        CHECK(downTaken);                                // the press: the driver's (the handbrake)
        rig.frames(3);
        CHECK(rig.driver().handbrake > 0.0f);
        REQUIRE(rig.frame()->openTextEntry("Save as") == ui::AppFrame::Opened::typing);
        rig.frames(2);
        REQUIRE(rig.frame()->keysToText());
        const bool upTaken = rig.events->handle(Rig::keyEvent(false, SDL_SCANCODE_SPACE, SDLK_SPACE));
        CHECK(upTaken == downTaken);                     // the release: the driver's
        rig.frames(12);                                  // (the handbrake eases off over 0.1 s)
        CHECK(rig.driver().handbrake == 0.0f);
        CHECK(rig.frame()->keysToText());                // the field untouched by it
        CHECK(rig.frame()->textEntryText("Save as").find(' ') == std::string::npos);
    }
}

TEST_CASE("keys while typing: Return, a space and a letter are Save As's; none drives the car", "[app][keys]")
{
    case0(false);
}

TEST_CASE("the pilot (GARAGE as a View): keys while typing: Return, a space and a letter are Save As's; none drives the car", "[app][keys][pilot]")
{
    case0(true);
}

TEST_CASE("keys while typing: Return held as a field opens lets the starter go", "[app][keys]")
{
    case1(false);
}

TEST_CASE("the pilot (GARAGE as a View): keys while typing: Return held as a field opens lets the starter go", "[app][keys][pilot]")
{
    case1(true);
}

TEST_CASE("keys while typing: a driving key still down when the field closes does not drive until pressed again", "[app][keys]")
{
    case2(false);
}

TEST_CASE("the pilot (GARAGE as a View): keys while typing: a driving key still down when the field closes does not drive until pressed again", "[app][keys][pilot]")
{
    case2(true);
}

TEST_CASE("keys: a key's release goes where its press went (FG4 for FG2)", "[app][keys]")
{
    case3(false);
}

TEST_CASE("the pilot (GARAGE as a View): keys: a key's release goes where its press went (FG4 for FG2)", "[app][keys][pilot]")
{
    case3(true);
}

TEST_CASE("keys: a key the driver took is released to the driver though a field types by then (FG4 for FG2)", "[app][keys]")
{
    case4(false);
}

TEST_CASE("the pilot (GARAGE as a View): keys: a key the driver took is released to the driver though a field types by then (FG4 for FG2)", "[app][keys][pilot]")
{
    case4(true);
}

// The window losing the keyboard (FG4's keysLost, wired by app/Main.cpp's rawEvent): the main window's focus lost,
// minimised or hidden ends the holds its keys began; another window's events, and the rest of this window's, do not.
TEST_CASE("keys: the window's focus lost, minimise and hide end its holds; nothing else does", "[app][keys]")
{
    const auto ev = [](Uint32 type, SDL_WindowID id) {
        SDL_Event e{};
        e.type = type;
        e.window.windowID = id;
        return e;
    };
    for (const Uint32 t : { SDL_EVENT_WINDOW_FOCUS_LOST, SDL_EVENT_WINDOW_MINIMIZED, SDL_EVENT_WINDOW_HIDDEN })
    {
        CHECK(app::WindowEvents::losesKeys(ev(t, 7), 7));
        CHECK_FALSE(app::WindowEvents::losesKeys(ev(t, 8), 7));   // SCOPE's window's, not the main one's
        CHECK_FALSE(app::WindowEvents::losesKeys(ev(t, 7), 0));   // no window yet
    }
    for (const Uint32 t : { SDL_EVENT_WINDOW_FOCUS_GAINED, SDL_EVENT_WINDOW_RESTORED, SDL_EVENT_WINDOW_SHOWN,
                            SDL_EVENT_WINDOW_RESIZED, SDL_EVENT_KEY_UP })
        CHECK_FALSE(app::WindowEvents::losesKeys(ev(t, 7), 7));

    // and the frame's holds end through Shown::keysLost (the frame's keysLost: FG4's, tested in tests/ui)
    Rig rig;
    REQUIRE(rig.shown.keysLost);
    rig.shown.keysLost();                 // safe with nothing held
    rig.frames(2);
}

// Shift in a drag is the drag's fine step, and Left Shift is the clutch (the lead's ruling, 22 Dec): a Shift pressed while
// a control is dragged (AppFrame::dragOpen) reaches neither the clutch then nor after the drag, held on, until its next
// press; one already down when the drag began stays the clutch; every other key drives as ever. On an inspector's row
// and on a VALVES cam. Fails under: WindowEvents::handle without its dragOpen clause.
TEST_CASE("keys: a Shift pressed in a drag is the drag's, not the clutch; every other key drives", "[app][keys]")
{
    Rig rig;
    REQUIRE(rig.shown.dragOpen);
    ui::AppFrame& f = *rig.frame();
    for (const bool row : { true, false })
    {
        INFO((row ? "an inspector's row" : "a VALVES cam"));
        f.show(f.find(row ? "engine" : "valves"));
        rig.frames(10);
        funkgui::Point at{};
        if (row)
        {
            REQUIRE(f.openInspectorValue("engine.compression") == ui::AppFrame::Opened::typing);
            rig.press(SDL_SCANCODE_ESCAPE, SDLK_ESCAPE, nullptr);
            rig.frames(20);
            const funkgui::Rect v = f.inspectorValueRect("engine.compression");
            REQUIRE_FALSE(v.isEmpty());
            at = { v.centreX(), v.centreY() };
        }
        else
            at = ui::valvesHandle(f.workspace(f.find("valves")), 0);
        const auto pointer = [&](char what, float dx) {
            funkgui::PointerEvent e;
            e.x = at.x + dx;
            e.y = at.y;
            if (what == 'd')
            {
                f.pointerMove(e);
                f.pointerDown(e);
            }
            else if (what == 'm')
                f.pointerDrag(e);
            else
                f.pointerUp(e);
            rig.frames(2);
        };
        const auto shift = [&](bool down) {
            down ? rig.keyDown(SDL_SCANCODE_LSHIFT, SDLK_LSHIFT) : rig.keyUp(SDL_SCANCODE_LSHIFT, SDLK_LSHIFT);
            rig.frames(20);
        };
        // no drag: the clutch, as ever
        shift(true);
        REQUIRE(rig.driver().clutch > 0.5f);
        shift(false);
        REQUIRE(rig.driver().clutch < 0.01f);

        // pressed in the drag, before its first move; the throttle's key still drives; held past the drag's end, repeating
        // as a held key does. (A cam opens its gesture at the press; for the row the test opens one there, as a handle
        // does.)
        pointer('d', 0.0f);
        if (row)
            rig.engine.sim->build().beginGesture();
        REQUIRE(f.dragOpen());
        shift(true);
        CHECK(rig.driver().clutch < 0.01f);
        pointer('m', 10.0f);
        CHECK(rig.driver().clutch < 0.01f);
        rig.keyDown(SDL_SCANCODE_W, SDLK_W);
        rig.frames(10);
        CHECK(rig.driver().throttle > 0.0f);
        rig.keyUp(SDL_SCANCODE_W, SDLK_W);
        pointer('u', 10.0f);
        if (row)
            rig.engine.sim->build().endGesture();
        CHECK_FALSE(f.dragOpen());
        SDL_Event again = Rig::keyEvent(true, SDL_SCANCODE_LSHIFT, SDLK_LSHIFT);
        again.key.repeat = true;
        rig.deliver(again);
        rig.frames(20);
        CHECK(rig.driver().clutch < 0.01f);
        shift(false);
        CHECK(rig.driver().clutch < 0.01f);
        shift(true);
        CHECK(rig.driver().clutch > 0.5f);   // its next press

        // that press still down as a drag begins: the clutch stays in, through the drag and after, until its up
        pointer('d', 0.0f);
        pointer('m', -10.0f);
        CHECK(f.dragOpen());
        CHECK(rig.driver().clutch > 0.5f);
        pointer('u', -10.0f);
        CHECK(rig.driver().clutch > 0.5f);
        shift(false);
        CHECK(rig.driver().clutch < 0.01f);
    }
}
