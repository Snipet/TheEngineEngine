# The wheel (Logitech G29) without outside software: what is read (M3, 31 Dec, 10:29 UTC)

*Asked by the lead and IE-C. **Read** from the code at b8aa4a4a (`shell/input` is the same on the branch), from SDL 3.4.20's source in our tree and from
the pages named below. Nothing here was run on a wheel or on Windows.*

**In short: on Windows today the application takes nothing from the wheel: no pedal, no paddle, no shifter, with or without G HUB.**
The table saying which axis and button is which is empty for every mode (`shell/input/g29/G29Joystick.cpp`, `joystickTable` returns
null), until the owner's `--probe-input` from Windows. **I told the lead at 10:21 that on Windows the wheel's line says its clutch and
shifter are not read: wrong of today.** That line is for a table that does not exist yet.

| Without outside software | Pedals (throttle, brake) | Clutch | Shifter | Paddles, buttons | Spring, lights | Seen working |
|---|---|---|---|---|---|---|
| macOS, switch at PS3 | read | read | read | read | sent | the owner, 26 and 27 Nov: the wheel, and the shifter and clutch on a manual |
| Linux, switch at PS3 | read | read | read | read | sent (lights need a udev rule) | never on a real wheel |
| **Windows, any mode** | **no** | **no** | **no** | **no** | never sent | the application only says "G29 seen" |
| any system, switch at PS4 | no | no | no | no | no | it says to set the switch to PS3 |

macOS and Linux put the wheel in its full mode (macOS: we send it; Linux: the kernel does). In the compatibility mode it starts in, it
has no clutch and no shifter to read (`G29.h`, after Linux's hid-lg4ff).

**What Windows says now:** "G29 seen (compatibility mode): its controls are not yet mapped on this system: run TheEngineEngine
--probe-input and paste what it prints" (or "its own mode, as with Logitech G HUB"). It goes in the status line, which is cut on the
screen (docs/handoffs/m3.md), and under the WHEEL row of SETTINGS.

**So for the trucks:** on a Mac the wheel's clutch pedal is read, so pedal down and then a gate should work. On Windows neither the
pedal nor the gates do anything: Left Shift is the only clutch.

## Has anyone the owner's print?

Not in the tree: I searched `docs/`, `app/`, `shell/` and `tests/`. docs/plan/integration-queue.md says the tables wait for it, and
leaves open with the owner whether G HUB is acceptable. I cannot see the owner's messages: the lead can.

## What the owner would do (Windows, about 5 minutes)

1. Set the switch on the wheel to **PS3**. Plug it in. Close G HUB if it is there (quit it from the tray).
2. Open a Command Prompt in the application's folder and type: `TheEngineEngine.exe --probe-input > wheel.txt`
3. It listens for 60 seconds and shows nothing meanwhile. One at a time, with a pause between: wheel full left, full right; throttle;
   brake; clutch; right paddle; left paddle; each gate 1 to 6 and reverse; each button; the d-pad's four ways; the dial both ways.
4. Send `wheel.txt`, saying the order used. If G HUB is installed, once more with it running.

The probe sends nothing anywhere. With the PS3 print alone, steering, throttle, brake, paddles and buttons can be mapped: one table.

## Can the clutch and the shifter be had without G HUB?

**Not known; two roads worth trying, both without a driver of ours.**

1. **The switch at PS3, the mode change sent from Windows all the same.** The wall as our code has it (the wheel takes 7 bytes, Windows
   sends 17) rests on a comment in SDL's `SDL_hidapi_lg4ff.c`: the full-length reports "do not work on the device". Microsoft's page
   agrees on the length. But two published libraries send this very switch from Windows, adding only a leading zero: the Node library
   `logitech-g29` 3.0.1 and the Rust crate `lib-g29` 1.0.1. The first says some Windows users may need to run G HUB **once** "to setup drivers". So
   the sources disagree, and only a wheel on Windows can tell. The trial: a small program that sends the two reports each way Windows
   offers and looks for the wheel coming back as 046D:C24F.
2. **The switch at PS4, only read.** A GIMX developer's posts of 2015 say the wheel's report there carries the clutch as two bytes after the
   brake's; the shifter's place was only a guess. Nothing need be sent to change mode. SDL's joystick view may not show those bytes: it
   would be a raw read (SDL has one, `SDL_hid_read`), and our probe does not print it. Whether the wheel sends the report to a PC
   unasked is not known.

**What it takes** (judgement): first the PS3 print, one table, and most of the wheel works on Windows. Then one trial program for the owner that does both
roads and prints what came: until it has run, promise no clutch on Windows. If both fail, a wheel on Windows has no clutch without G HUB,
and an eighteen-speed there needs Left Shift or a clutch the application works itself: a further reason for that choice.

Sources: [logitech-g29](https://www.npmjs.com/package/logitech-g29), [lib-g29](https://docs.rs/crate/lib-g29/1.0.1),
[GIMX forum](https://forum.gimx.fr/viewtopic.php?p=7231),
[HidD_SetOutputReport](https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/hidsdi/nf-hidsdi-hidd_setoutputreport).
