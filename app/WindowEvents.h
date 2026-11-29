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
// The window's loop and tests/shell/app/KeysTypingTest.cpp go through this one order.
#pragma once

#include "input/Controls.h"
#include "input/SdlInput.h"

#include <SDL3/SDL.h>

#include <functional>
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
        };

        explicit WindowEvents(Parts parts) : p_(std::move(parts)) {}

        // Each event, in the order above: true when taken (the host does not see it).
        bool handle(const SDL_Event& e)
        {
            if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP)
                typing();
            if (p_.commands && p_.commands(e))
                return true;
            if (p_.device && p_.device(e))
                return true;
            return p_.input != nullptr && p_.input->handle(e);
        }

        // Once a frame.
        void frame() { typing(); }

    private:
        void typing()
        {
            if (p_.controls != nullptr)
                p_.controls->setTyping(p_.keysToText && p_.keysToText());
        }

        Parts p_;
    };
}
