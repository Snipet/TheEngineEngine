# B: the G29 on Windows without outside software: the probe's two roads (a page first; no code yet)

*31 Dec 2026, 14:15 UTC by `date -u` (14:15:45). The lead's card of 10:30 UTC: the probe grown to try both of M3's roads
(`docs/handoffs/m3-wheel.md`) and print what it finds, so that the owner runs one thing on their machine and we
know. This page says what it would send to the wheel, whether anything it sends could leave the wheel in a state a
person must undo, and how that is undone. Read from the code (`shell/input/g29/`, `app/InputProbe.cpp`) and the
sources M3 names. Nothing here has run on a wheel or on Windows. The code comes after the round, on the lead's word.*

## What the probe does today, and keeps doing

`TheEngineEngine --probe-input` (app/InputProbe.h) lists what SDL sees of the game controllers, then prints every
change for 60 s. It sends nothing to any device and nothing off the machine. It writes no file of its own: the owner
redirects its print to one. It turns off SDL's own Logitech driver so that nothing sends the wheel a command. That
part stays as it is, and runs first in every run below.

## Road 1: the switch at PS3, the mode change sent from Windows

**What is sent.** The same two output reports our macOS reader sends every time a G29 is plugged in there
(`G29.h`, `kToNative`, from Linux's hid-lg4ff `lg4ff_mode_switch_ext09_g29`). Report id 0, 7 bytes each:

| report | bytes | what it asks (hid-lg4ff's comment) |
|---|---|---|
| 1 | `f8 0a 00 00 00 00 00` | revert the mode upon a USB reset |
| 2 | `f8 09 05 01 01 00 00` | switch to the G29's own mode, with a detach |

Only to a device that is a G29 in compatibility mode: Logitech 046D:C294 with the G29's version (G29.h's
`identify`: `& 0xFFF8 == 0x1350` or `& 0xFF00 == 0x8900`). Any other wheel, Logitech's included, is left alone,
as the macOS reader leaves it.

**How it is sent.** Through SDL's HID API (`SDL_hid_open`, `SDL_hid_write`), which on Windows writes an output report
to the device's own HID handle. The trial is the length, which is what M3 found the sources disagree on:
- (a) the report id 0 and the 7 bytes (8 bytes in all), as the two published libraries send it;
- (b) the same, padded with zeros to the output report length Windows gives for the device (M3: 17).

Each form is sent at most once. After each, the probe waits 5 s for the wheel to leave and come back as 046D:C24F.
It stops at the first form that brings it back. It prints, for each form, what the write returned and whether a
C24F came. No other command is ever sent: no range, no spring, no force, no lights.

**What state it can leave.** If a form works, the wheel detaches and comes back in its own mode (C24F). That is the
mode macOS and Linux put it in, the one in which its clutch and shifter are reported. Because report 1 asks it to
revert on a USB reset, it stays in that mode only until it is unplugged or loses power.

While it stays, Windows sees a device it may not have seen before (046D:C24F). Windows binds its own HID driver to it
by itself, as for any new USB HID device: that is Windows' doing, not ours, and no Logitech software is involved. A
game that expects the compatibility mode would see the other mode until the wheel is unplugged.

**How a person undoes it:** unplug the wheel and plug it in again, or move its switch PS3 to PS4 and back (the wheel
re-enumerates either way). It then starts in compatibility mode again, as from the box.

**What it cannot do.** These are the wheel's run-time mode commands, the ones Linux sends at every plug-in. They are
not firmware: nothing is written that a person cannot undo by unplugging it. If neither form works, the wheel stays
in compatibility mode and nothing has changed.

**What is not known until it runs:**
- whether Windows passes either length to the wheel;
- whether the wheel acts on it there;
- whether the logitech-g29 library's "run G HUB once to set up drivers" is true of a machine that never had G HUB.

## Road 2: the switch at PS4, only read

**What is sent:** nothing. The probe opens the wheel through SDL's HID API (`SDL_hid_open` on 046D:C260) and only
reads its input reports (`SDL_hid_read`), for the same 60 s as today. It prints the raw bytes of each report that
differs from the one before. The owner presses the clutch, then each gate, one at a time, and the print shows which
bytes move. Nothing changes on the wheel.

**What is not known until it runs:**
- whether the wheel sends its reports at PS4 to a PC that has not first spoken to it as a console does;
- where the clutch's two bytes sit (a GIMX post of 2015 says after the brake's);
- whether the shifter is in the report at all.

## What the owner would do (one program, two runs)

1. **The switch at PS3**, G HUB closed if it is there: `TheEngineEngine.exe --probe-input --probe-wheel > wheel-ps3.txt`.
   It lists the controllers, tries road 1 and says what came. If the wheel came back in its own mode, it goes on to
   listen for 60 s, so the same print gives that mode's table. The owner moves everything once, as M3's list has it.
2. **The switch at PS4:** the same command, `> wheel-ps4.txt`. It finds the wheel at PS4 and tries road 2: press the
   clutch, then each gate.
3. Unplug the wheel and plug it in again (the undo of road 1, if it worked).
4. Send the two files.

`--probe-wheel` is the only new option. Without it the probe is exactly today's.

## Bounds the code keeps

- It sends only to a G29 in compatibility mode, only the two reports above, each form once. Nothing at PS4.
- It changes nothing outside the application's own process: no driver, no setting, no file but its print.
- It sends nothing off the machine.
- Its print says, before it sends anything, what it is about to send and how to undo it (unplug the wheel). After,
  it says what came.
- Its cases (CI, no wheel) drive the probe's logic over a fake HID device, as `tests/shell/G29JoystickTest.cpp` drives
  the reader:
  - the two forms in order;
  - stopping at the first that works;
  - nothing sent to another device or at PS4;
  - the print's words.

## After it has run

- If road 1 works: the Windows reader sends the same two reports at plug-in, as macOS does. The table for the wheel's
  own mode comes from the same print, and the clutch and shifter are read on Windows.
- If only road 2 works: a table for PS4, read through SDL's HID API.
- If neither works: no clutch on Windows without G HUB. The eighteen-speed needs Left Shift there, or a clutch the
  application works itself (M3's last paragraph).
