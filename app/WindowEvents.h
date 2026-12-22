// app/WindowEvents.h: the order the window's events take before FunkGui's host sees them (app/Main.cpp's rawEvent,
// after its minimise probe and the assistant's wake): the window's commands (WindowCommands: F2, F9, Cmd/Ctrl with N,
// O or S), the audio device, then the driver (input::SdlInput: the keys and a gamepad). An event one of them takes is
// not the host's.
//
// While a text field of the frame has the keyboard (Shown::keysToText: AppFrame::keysToText, the frame's one rule),
// no key drives the car: the controls are told so before each key (Controls::setTyping: what the keyboard held is let
// go, once), and every key goes on to the host, so to the field: Return saves, a space is a space. FunkGui's host takes Return and Space from
// the key event alone (its text event skips them), so a key the driver took never reached a field in any form (the
// owner's report, 29 Nov, 4.2). Once a frame the same is said again (frame()), so that a field given the keyboard by a
// click lets go of a held key at once, not at the next key.
//
// A key's release goes where its press went (FG4's rule, 17 Dec): whoever took a key's down (the commands, the device,
// the driver, or none of them: the host, so the frame) gets its repeats and its up, whether a field began or stopped
// typing meanwhile. Before, the release went by the typing state at the time of the release: a press the frame took
// while a field typed, released after the field let go, reached the driver as a lone up, and a press the driver took,
// released while a field typed, reached the frame as one. A key whose press this order never saw (held when the window
// opened) goes by the order as before.
//
// The window's loop and tests/shell/app/KeysTypingTest.cpp go through this one order.
#pragma once

#include "Offline.h"

#include "input/Controls.h"
#include "input/SdlInput.h"

#include <SDL3/SDL.h>

#include <cstdint>
#include <functional>
#include <unordered_map>
#include <utility>

namespace tee::app
{
    class WindowEvents
    {
    public:
        struct Parts
        {
            std::function<bool(const SDL_Event&)> commands;   // WindowCommands::event; may be empty
            std::function<bool(const SDL_Event&)> device;     // the audio device's; may be empty
            input::SdlInput* input = nullptr;                 // the driver's keys and gamepad
            input::Controls* controls = nullptr;
            std::function<bool()> keysToText;                 // a text field has the keyboard; empty: never
            // (FG3, REV's finding 3) keysToText is the MAIN frame's: the main window's SDL id, and the window with the
            // system's keyboard focus (0: none known). Either empty: every window is the main one, as before.
            std::function<std::uint32_t()> mainWindow{};
            std::function<std::uint32_t()> focusedWindow{};
            // A control of the main frame is being dragged with the pointer (AppFrame::dragOpen); empty: never.
            std::function<bool()> dragOpen{};
        };

        explicit WindowEvents(Parts parts) : p_(std::move(parts)) {}

        // Each event, in the order above: true when taken (the host does not see it).
        bool handle(const SDL_Event& e)
        {
            const bool key = e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP;
            if (!key)
                return route(e);
            typing(e.key.windowID);
            const int code = static_cast<int>(e.key.scancode);
            const auto it = owner_.find(code);
            if (it != owner_.end() && (e.type == SDL_EVENT_KEY_UP || e.key.repeat))
            {
                // the press's taker gets its repeats and its release (taken, whatever it does with it)
                const Owner o = it->second;
                if (e.type == SDL_EVENT_KEY_UP)
                    owner_.erase(it);
                return deliverTo(o, e);
            }
            // A Shift pressed in a drag is the drag's fine step, not the driver's clutch (the lead's ruling, 22 Dec): the
            // host's, and so are its repeats and its up, whenever they come: held past the drag's end it presses no
            // clutch until it is pressed again. One already down when the drag began is the driver's as before.
            if (e.type == SDL_EVENT_KEY_DOWN && (code == SDL_SCANCODE_LSHIFT || code == SDL_SCANCODE_RSHIFT)
                && p_.dragOpen && p_.dragOpen())
            {
                owner_[code] = Owner::host;
                return false;
            }
            Owner o = Owner::host;
            const bool taken = route(e, &o);
            if (e.type == SDL_EVENT_KEY_DOWN)
                owner_[code] = o;
            return taken;
        }

        // Once a frame.
        void frame() { typing(p_.focusedWindow ? p_.focusedWindow() : 0u); }

        // The window `window` lost the keyboard with this event: its focus lost, or it was minimised or hidden. The holds
        // its keys began then end at once (the Panel's keysLost: FG4's), and their late releases are taken quietly.
        static bool losesKeys(const SDL_Event& e, SDL_WindowID window)
        {
            return window != 0 && e.window.windowID == window
                   && (e.type == SDL_EVENT_WINDOW_FOCUS_LOST || e.type == SDL_EVENT_WINDOW_MINIMIZED
                       || e.type == SDL_EVENT_WINDOW_HIDDEN);
        }

    private:
        enum class Owner { host, commands, device, input };

        // The order; `taker`, when given, says who took it (host: none).
        bool route(const SDL_Event& e, Owner* taker = nullptr)
        {
            Owner o = Owner::host;
            bool taken = false;
            if (p_.commands && p_.commands(e))
            {
                o = Owner::commands;
                taken = true;
            }
            else if (p_.device && p_.device(e))
            {
                o = Owner::device;
                taken = true;
            }
            else if (p_.input != nullptr && p_.input->handle(e))
            {
                o = Owner::input;
                taken = true;
            }
            if (taker != nullptr)
                *taker = o;
            return taken;
        }

        bool deliverTo(Owner o, const SDL_Event& e)
        {
            switch (o)
            {
                case Owner::host: return false;
                case Owner::commands: if (p_.commands) p_.commands(e); return true;
                case Owner::device: if (p_.device) p_.device(e); return true;
                case Owner::input: if (p_.input != nullptr) p_.input->handle(e); return true;
            }
            return false;
        }

        // A field of the main frame holds the keys of the main window only: a key from another of our windows (the
        // detached SCOPE: FG3, REV's finding 3), or a frame while another window has the system's focus, drives the
        // car whatever the main frame's focus is (the field keeps it, for when the person comes back). `window` 0: not
        // known (a synthetic event, no focus reported): the main one, as before.
        void typing(std::uint32_t window)
        {
            if (p_.controls == nullptr)
                return;
            const std::uint32_t main = p_.mainWindow ? p_.mainWindow() : 0u;
            const bool mainsKeys = main == 0 || window == 0 || window == main;
            p_.controls->setTyping(mainsKeys && p_.keysToText && p_.keysToText());
        }

        Parts p_;
        std::unordered_map<int, Owner> owner_;   // each key down, by scancode: who took it (until its up)
    };

    // The frame's part of the wiring: the driver's keys, and what the frame says of the keyboard and the pointer (Shown).
    // The window's loop (app/Main.cpp) and tests/shell/app/KeysTypingTest.cpp both start from it, so that a case fails when
    // one of these is lost: app/Main.cpp itself is compiled only in the application's own tree.
    inline WindowEvents::Parts frameParts(const Shown& shown, input::SdlInput& input, input::Controls& controls)
    {
        WindowEvents::Parts p;
        p.input = &input;
        p.controls = &controls;
        p.keysToText = shown.keysToText;
        p.dragOpen = shown.dragOpen;
        return p;
    }
}
