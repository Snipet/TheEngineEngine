// tests/shell/app/DetachedKeysTest.cpp: a workspace in a window of its own (card FG3, docs/handoffs/fg3-detached.md),
// the shell's half that needs no display. (1) The keys: SDL's key events through the window's own order
// (app/WindowEvents.h, the one app/Main.cpp's rawEvent uses) act the same whichever of our windows had the focus, so
// the car is driven with the SCOPE window in front; a command's key from the other window raises the main one, where
// its menu is drawn (app/DetachedWindow.h). (2) Where the window opens (FunkGui's App centres a window or puts it where
// told: finding M-2): on another display when there is one, else beside the main window, else centred.
#include "DetachedWindow.h"
#include "Engine.h"
#include "Options.h"
#include "WindowEvents.h"

#include "input/Controls.h"
#include "input/Keys.h"
#include "input/SdlInput.h"

#include <SDL3/SDL.h>

#include <catch2/catch_test_macros.hpp>

#include <cstdint>
#include <memory>

using namespace tee;

namespace
{
    constexpr std::uint32_t kMain = 1, kScope = 2;   // the two windows' SDL ids

    SDL_Event keyEvent(bool down, int scancode, SDL_Keycode keycode, std::uint32_t window)
    {
        SDL_Event e{};
        e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        e.key.scancode = static_cast<SDL_Scancode>(scancode);
        e.key.key = keycode;
        e.key.down = down;
        e.key.windowID = window;
        return e;
    }

    struct Rig
    {
        app::Options options;
        app::Engine engine;
        std::unique_ptr<input::Controls> controls;
        std::unique_ptr<input::SdlInput> sdl;
        std::unique_ptr<app::WindowEvents> events;
        int commands = 0, raised = 0;
        bool typing = false;                   // a text field of the MAIN frame has the keyboard (Shown::keysToText)
        std::uint32_t focused = kMain;         // the window with the system's keyboard focus

        Rig()
        {
            options.engine = "tone";   // the driver is what is read; no simulator needed
            engine = app::loadEngine(options, 48000.0);
            REQUIRE(engine.error.empty());
            controls = std::make_unique<input::Controls>(*engine.player, *engine.player);
            sdl = std::make_unique<input::SdlInput>(*controls);
            // the window's order as Main makes it: its commands (F9 stands for them: WindowCommands' audio menu) through
            // the same app::commandsRaisingMain Main uses, raising the main window for a command from the other one
            events = std::make_unique<app::WindowEvents>(app::WindowEvents::Parts{
                app::commandsRaisingMain(
                    [this](const SDL_Event& e) {
                        const bool took = e.type == SDL_EVENT_KEY_DOWN && e.key.key == SDLK_F9;
                        commands += took ? 1 : 0;
                        return took;
                    },
                    [] { return kMain; }, [this] { ++raised; }),
                {}, sdl.get(), controls.get(), [this] { return typing; }, [] { return kMain; },
                [this] { return focused; } });
        }
        // the frame's loop too: WindowEvents::frame() once a frame, as Main's beforeTick does
        float throttleAfter(std::uint32_t window)
        {
            events->handle(keyEvent(true, input::key::kUp, SDLK_UP, window));
            for (int i = 0; i < 30; ++i)
            {
                events->frame();
                controls->tick(1.0f / 60.0f);
            }
            const float t = controls->frame().throttle;
            events->handle(keyEvent(false, input::key::kUp, SDLK_UP, window));
            for (int i = 0; i < 60; ++i)
            {
                events->frame();
                controls->tick(1.0f / 60.0f);
            }
            return t;
        }
    };
}

TEST_CASE("a detached window: the driving keys act whichever of our windows has the focus", "[app][keys][detached]")
{
    Rig rig;
    const float fromMain = rig.throttleAfter(kMain);
    CHECK(fromMain > 0.2f);
    CHECK(rig.controls->frame().throttle < 0.05f);   // let go: back up
    const float fromScope = rig.throttleAfter(kScope);
    CHECK(fromScope == fromMain);
}

// REV's finding 3 (17 Dec): "a text field has the keyboard" is the MAIN frame's state. A field focused there (an
// inspector value, the search) holds no key pressed in the detached window, which has the system's focus then: the car
// drives from SCOPE. In the main window the field still takes them (no throttle).
TEST_CASE("a detached window: a field focused in the main frame does not hold the keys of the other window",
          "[app][keys][detached]")
{
    Rig rig;
    rig.typing = true;
    rig.focused = kMain;
    CHECK(rig.throttleAfter(kMain) == 0.0f);   // typing in the main window: no throttle
    rig.focused = kScope;                      // the person clicked SCOPE's window and holds Up there
    const float fromScope = rig.throttleAfter(kScope);
    CHECK(fromScope > 0.2f);
}

TEST_CASE("a detached window: a command's key from it is the main window's, which is raised to show it",
          "[app][keys][detached]")
{
    Rig rig;
    CHECK(rig.events->handle(keyEvent(true, 0, SDLK_F9, kMain)));
    CHECK(rig.commands == 1);
    CHECK(rig.raised == 0);
    CHECK(rig.events->handle(keyEvent(true, 0, SDLK_F9, kScope)));
    CHECK(rig.commands == 2);
    CHECK(rig.raised == 1);
    CHECK_FALSE(app::fromOtherWindow(keyEvent(true, 0, SDLK_F9, 0), kMain));   // a synthetic key names no window
}

TEST_CASE("a detached window: where it opens", "[app][detached]")
{
    const app::ScreenRect main{ 100, 80, 1280, 800 };
    // two displays: centred on the one the main window is not on
    const std::vector<app::ScreenRect> two{ { 0, 0, 2560, 1400 }, { 2560, 0, 1920, 1050 } };
    CHECK(app::placeDetached(two, 0, main, 1280, 800).display == 1);
    CHECK(app::placeDetached(two, 1, main, 1280, 800).display == 0);
    CHECK_FALSE(app::placeDetached(two, 0, main, 1280, 800).positioned);
    // one display with room to the right of the main window: beside it, at its top
    const std::vector<app::ScreenRect> wide{ { 0, 0, 3000, 1400 } };
    const app::DetachedPlace beside = app::placeDetached(wide, 0, main, 1280, 800);
    CHECK(beside.positioned);
    CHECK(beside.x == main.x + main.w + 8);
    CHECK(beside.y == main.y);
    // one display without that room: centred on it
    const std::vector<app::ScreenRect> one{ { 0, 0, 1920, 1050 } };
    const app::DetachedPlace centred = app::placeDetached(one, 0, main, 1280, 800);
    CHECK_FALSE(centred.positioned);
    CHECK(centred.display == 0);
    // no display known: SDL chooses
    CHECK(app::placeDetached({}, -1, main, 1280, 800).display == -1);
}
