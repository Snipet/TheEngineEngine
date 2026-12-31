# B: the G29 on Windows without outside software: the probe's two roads (the code filed: `b-g29-probe.patch`)

*31 Dec 2026, 14:15 UTC by `date -u` (14:15:45); the lead's four things taken at 14:16 (`date -u` 14:16:39). The lead's card of 10:30 UTC: the probe grown to try both of M3's roads
(`docs/handoffs/m3-wheel.md`) and print what it finds, so that the owner runs one thing on their machine and we
know. This page says what it would send to the wheel, whether anything it sends could leave the wheel in a state a
person must undo, and how that is undone. Read from the code (`shell/input/g29/`, `app/InputProbe.cpp`) and the
sources M3 names. Nothing here has run on a wheel or on Windows. The code comes after the round, on the lead's word.*

## What the probe does today, and keeps doing

`TheEngineEngine --probe-input` (app/InputProbe.h) lists what SDL sees of the game controllers, then prints every
change for 60 s. It sends nothing to any device and nothing off the machine. It writes no file of its own: the owner
redirects its print to one. It turns off SDL's own Logitech driver so that nothing sends the wheel a command. That
part stays as it is, and runs first in every run below.

## Nothing is sent by a plain run (the lead, 14:16)

`--probe-wheel` alone is road 2 below: it only reads and prints, whatever the switch's place. Road 1's two reports go
out only with a second word the owner types on purpose: `--probe-wheel --switch`. Even then the probe first prints:
- what it will send, byte for byte;
- to which device (vendor, product, version);
- what state that leaves;
- how it is undone.

So the first print is made with no risk, and the owner chooses the second knowing what it does. The probe never asks
for any outside software (the owner's rule).

## Road 1 (only with `--switch`): the switch at PS3, the mode change sent from Windows

**What is sent.** The same two output reports our macOS reader has sent at every plug-in since G29 support landed.
The owner's wheel on macOS ran on it on 26 and 27 Nov. The reports are `G29.h`'s `kToNative`, from Linux's hid-lg4ff
`lg4ff_mode_switch_ext09_g29`. They are the wheel's run-time commands, not firmware. Report id 0, 7 bytes each:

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
It stops at the first form that brings it back. No other command is ever sent: no range, no spring, no force, no
lights.

**What it prints, so that the print alone tells what happened** (the lead, 14:16):
- the device's identity before (vendor, product, version, SDL's path) and after (C294 still, or C24F);
- each form tried, its bytes exactly as written, and what the write returned;
- which form took, or that none did.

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
- whether Windows' own HID driver, or Logitech's software where it is installed, fights the switch (for example by
  switching the wheel back, or by holding the device so that the write fails);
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

1. **First, nothing sent:** the switch at PS4, `TheEngineEngine.exe --probe-input --probe-wheel > wheel-ps4.txt`.
   It reads the wheel's raw reports (road 2): press the clutch, then each gate. Then the switch at PS3, the same
   command `> wheel-ps3.txt`: that prints today's joystick view of compatibility mode, and the raw reports there too.
2. **Only if the owner chooses to:** the switch at PS3, G HUB closed if it is there,
   `TheEngineEngine.exe --probe-input --probe-wheel --switch > wheel-switch.txt`. The probe prints what it will send
   and how to undo it, sends road 1's reports, and prints what came. If the wheel came back in its own mode, it goes
   on to listen for 60 s, so the same print gives that mode's table. The owner moves everything once, as M3's list
   has it.
3. After step 2, unplug the wheel and plug it in again (road 1's undo).
4. Send the files.

`--probe-wheel` and `--switch` are the only new options. Without them the probe is exactly today's.

## Bounds the code keeps

- Without `--switch` it writes no output report at all, to any device.
- With `--switch` it sends only to a G29 in compatibility mode, only the two reports above, each form once. Nothing at
  PS4.
- It changes nothing outside the application's own process: no driver, no setting, no file but its print.
- It sends nothing off the machine.
- Its print says, before it sends anything, what it is about to send and how to undo it (unplug the wheel). After,
  it says what came.
- Its cases (CI, no wheel) drive the probe's logic over a fake HID device, as `tests/shell/G29JoystickTest.cpp` drives
  the reader:
  - without `--switch`, no output report written at all;
  - with it, the two forms in order, each at most once, stopping at the first that works;
  - never to another device: a G920, a G27 and a gamepad, each named in the case;
  - nothing sent at PS4;
  - the print: identity before and after, every report's bytes as sent, which form took.

## After it has run

- If road 1 works: the Windows reader sends the same two reports at plug-in, as macOS does. The table for the wheel's
  own mode comes from the same print, and the clutch and shifter are read on Windows.
- If only road 2 works: a table for PS4, read through SDL's HID API.
- If neither works: no clutch on Windows without G HUB. The eighteen-speed needs Left Shift there, or a clutch the
  application works itself (M3's last paragraph).

## The code, filed (31 Dec, 19:39 UTC by `date -u` 19:39:04)

The file is `patches/b-g29-probe.patch` (sha256 fbca60c6), one commit, ab988628 (tree ce22dd38), over the branch at
b9e7fa17. A plain `git am` applies it with no `-3`, and it applies plain on f237ecd1 too. It touches B's paths only:
`shell/input/g29/WheelProbe.{h,cpp}` (new), `app/InputProbe.*`, `app/Options.*`, `app/Main.cpp`,
`tests/shell/WheelProbeTest.cpp` (new), the two CMake lists, and `docs/controls.md`.

- **How it is built.** The logic is plain C++ over a `HidPort` (`input/g29/WheelProbe.h`), in the shell's core. The
  application gives it SDL's HID API (`SDL_hid_enumerate`, `_open_path`, `_write`, `_read`,
  `_get_report_descriptor`). Form (b)'s length is read from the device's report descriptor: the largest output report,
  plus the report id's byte, as Windows gives it.
- **What is new to say:**
  - The notice waits 3 s before anything is sent: Ctrl-C there sends nothing.
  - `--switch` without `--probe-wheel`, and `--probe-wheel` without `--probe-input`, are refused with the reason.
  - Before each form the device is listed again. It must still be the same path and still a G29 in compatibility mode,
    or nothing more is sent.
  - On Windows, SDL's HID API (hidapi) may itself pad form (a) to the device's length. If it does, (a) and (b) reach
    the wheel alike, and the print's "returned" shows it.
- **Cases** (`[wheel][probe]`, 9, over a stand-in port; no device is opened):
  - nothing written without `--switch`;
  - form (a) once, stopping when it takes;
  - form (b) at 17 bytes only after (a) did not take;
  - neither taking: each sent once, and said;
  - never to a G920, a G27, an F310 gamepad or a 0xC294 with a G27's version;
  - nothing to a G29 at PS4 or in its own mode, though both are still read;
  - every line of the notice before the first write, the identity before and after, each report's bytes and return;
  - the raw reports, each that differs printed, and the bytes that moved;
  - the descriptor's length.
  
  The app entries `shell.probe.wheel` and `shell.probe.switch` cover a machine with no wheel: nothing read or
  written.
- **Breaks:**
  - The switch sent without `--switch`: red, the PLAIN case.
  - Any G29 taken for one in compatibility mode: red in 5 cases.
  - Not stopping at the first form that took: red only with the re-check before each form taken out too. Either guard
    alone stops it, since the wheel is no longer in compatibility mode by then. The stand-in keeps the same path when
    the wheel comes back, the hardest case: on a real machine the path changes as well, so the open fails besides.
- **The tier on ab988628**, every tree from empty, 19:00 to 19:38 UTC:
  - lint ok (781 sources);
  - the `dev` tree with no warning of ours, `ctest -LE nightly`: passed 1131, failed 0, skipped 0 of 1131;
  - the app tree with no warning of ours: the window step passed 23, failed 0, skipped 0 of 23 (the two new probe
    entries among them); its other `shell.` entries passed 43, failed 0, skipped 0 of 43.
- **Not run:** on Windows, or on a wheel. That is the owner's run (above).
