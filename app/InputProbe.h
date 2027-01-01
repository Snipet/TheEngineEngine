// app/InputProbe.h: TheEngineEngine --probe-input [--probe-seconds S]: what SDL sees of the game controllers on this
// machine, for a person to read and paste back (a wheel's facts before the wheel is driven: docs/controls.md).
//
// For every joystick SDL sees: its name, vendor and product ids, SDL's type (a wheel, a gamepad, ...), whether SDL
// takes it for a gamepad, a G29's mode (its own, compatibility, PS4: the Windows reader's table is by mode), its
// counts of axes, buttons and hats, each axis's value at rest, and whether a haptic device opens from it with the
// features it reports (constant, sine, spring, damper, autocentre, gain, ...). Then, for S seconds (60), every change:
// which axis moved and to what, which button went down or up, which hat moved; a device plugged in or out. At the end,
// each axis's rest and the extremes seen, the buttons pressed, the directions each hat went. Any controller, not only
// a wheel: on Windows it is how a G29's table is made (input/g29/G29Joystick.h). Prints to the console only: nothing
// is sent anywhere, nothing is written. With no device it says "none seen" and what may be why.
//
// The probe opens no window and no audio device, and changes nothing on the device (no force is played; SDL's own
// Logitech driver, which would send a wheel commands, is turned off). The one exception is asked for by name:
// --probe-wheel --switch sends a G29 in compatibility mode the two reports of its switch to its own mode, after
// showing what and how it is undone, and only when the owner types the word asked for on the terminal
// (docs/handoffs/b-g29-probe.md); --probe-wheel alone only reads. Ctrl-C ends the probe at once (SDL's own signal
// handlers are not installed).
#pragma once

#include "input/g29/WheelProbe.h"

#include <functional>
#include <string>

namespace tee::app
{
    // Runs the probe for `seconds`; 0 when it ran (devices or none), 2 when SDL's joystick system would not start.
    // `wheel` (--probe-wheel): a G29's raw input reports read through the HID API too (input/g29/WheelProbe.h);
    // `sendSwitch` (--switch, with it): first its switch to its own mode, as that file says. Nothing else is sent.
    // 3: --switch asked, and nothing sent for want of the typed word (or of one G29 alone).
    // `hooks`, a case's alone: the HID port, the asker and the window in place of the console's.
    struct ProbeHooks
    {
        tee::input::g29::HidPort* port = nullptr;
        std::function<tee::input::g29::ConfirmAnswer(const char*, int)> confirm;
        std::function<void(const std::string&)> window;
    };
    int probeInput(double seconds, bool wheel = false, bool sendSwitch = false, const ProbeHooks* hooks = nullptr);
    // The console's asker (ProbeHooks::confirm's default): the word, read from stdin for `seconds` at most, only when
    // stdin and stderr are terminals. A read its time ran out on is left waiting; probeInput then ends the process at
    // its close (std::_Exit, the streams flushed), since exit() would wait for that read.
    tee::input::g29::ConfirmAnswer askOnConsole(const char* word, int seconds);
}
