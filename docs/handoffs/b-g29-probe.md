# B: the G29 on Windows without outside software: the probe's two roads (the code: `b-g29-probe-v4.patch`, then `b-g29-probe-v5.patch` over it)

*31 Dec 2026, 14:15 UTC by `date -u` (14:15:45); the lead's four things taken at 14:16 (`date -u` 14:16:39). The lead's card of 10:30 UTC: the probe grown to try both of M3's roads
(`docs/handoffs/m3-wheel.md`) and print what it finds, so that the owner runs one thing on their machine and we
know. This page says what it would send to the wheel, whether anything it sends could leave the wheel in a state a
person must undo, and how that is undone. Read from the code (`shell/input/g29/`, `app/InputProbe.cpp`) and the
sources M3 names. Nothing here has run on a wheel or on Windows. The code comes after the round, on the lead's word.*

## FOR THE OWNER: the G29 on Windows, step by step (1 Jan, 01:45 UTC by `date -u` 01:45:28)

*Not yet: wait for the lead's word that the build with this in it is ready. Nobody here has tried this on Windows
or on a real G29.*

**You need:** the Windows build of `main` (the one the lead points you to), the G29 plugged in by USB, and its power
on. Close Logitech G HUB if it is running. Open a Command Prompt (or PowerShell) in the folder with
`TheEngineEngine.exe`.

**Step 1: just look (nothing is sent to the wheel).** Do it twice, once with the wheel's switch at each position.
- Switch at **PS4**:

      TheEngineEngine.exe --probe-input --probe-wheel > wheel-ps4.txt

  For the next minute: press the clutch all the way and let it go, then move the shifter into each gear, one at a
  time.
- Switch at **PS3**: the same command, with `> wheel-ps3.txt` at the end, and the same moves.

**Step 2: the switch (only if you want to try it).** Switch at **PS3**. Keep your hands, and anything loose, clear of
the wheel: it may turn by itself from stop to stop when it reconnects.

    TheEngineEngine.exe --probe-input --probe-wheel --switch > wheel-switch.txt

1. The window shows what it will send, and to which wheel, then asks you to type a word.
2. Type **SWITCH** and press Enter. Anything else, or nothing for a minute, sends nothing and stops.
3. It then waits up to 30 s for the wheel to come back, and says one of three things:
   - **"it took: the wheel came back in its own mode"**: it worked. For the next minute, do the same moves as in
     step 1 (clutch, then each gear).
   - **"it did not take: the wheel is there as it was"**: nothing changed. You are done.
   - **"the wheel did not come back within 30 s"**: do not unplug it yet. Leave it plugged in for half a minute,
     then run the step 1 command again (without `--switch`, into `wheel-after.txt`). That shows whether it switched
     late.
4. Ctrl-C stops it at any time.

**Step 3: put it back.** Unplug the wheel and plug it in again (or move its switch from PS3 to PS4 and back). It then
starts as it does from the box.

**Step 4: send us the files** (`wheel-ps4.txt`, `wheel-ps3.txt`, `wheel-switch.txt`, and `wheel-after.txt` if you made
one).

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
2. **Only if the owner chooses to, and only after the lead's word (not before v2 has VER-S's GO):** the switch at
   PS3, G HUB closed if it is there, hands clear of the wheel,
   `TheEngineEngine.exe --probe-input --probe-wheel --switch > wheel-switch.txt`. The notice shows in the window
   (stderr) even though the print goes to the file: what it will send and to which device, what will happen to the
   wheel, the caution and the undo. Then it asks for a word: type `SWITCH` and press Enter to send road 1's two
   reports. Anything else sends nothing. It then prints what came. If the wheel came back in its own mode, it goes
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

## v1, filed 31 Dec 19:39 UTC, REPLACED by v2 below (VER-S: NOT AS FILED)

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

## v2: the word typed, Ctrl-C, the notice in the window (31 Dec, 20:32 UTC by `date -u` 20:32:47): REPLACED by v3 below (VER-S: GO with one mend first)

This replaces v1. VER-S read v1 NOT AS FILED. The lead's word to land comes only after VER-S's GO on this form, and
the owner runs nothing until then.

The file is `patches/b-g29-probe-v2.patch` (sha256 7964f176), one commit, f1acf33c (tree 626ff4e7), over the branch
at b9e7fa17. A plain `git am` applies it with no `-3`, and it applies plain on 342bec7c too. It touches B's paths
only.

What changed from v1:
- **Ctrl-C ends the probe at once** (VER-S, measured: in v1 SDL's own SIGINT handler only noted it, and both reports
  were written when the wait was over). `SDL_HINT_NO_SIGNAL_HANDLERS` is set before `SDL_Init`.
- **Nothing is sent on a timer** (the lead's ruling). `--switch` asks for a typed word: `SWITCH`, then Enter, on the
  terminal itself. Nothing is sent, it is said, and the run ends with 3 when:
  - the input is not a terminal, or the window (stderr) is not;
  - the input ends;
  - no answer comes within 60 s;
  - any other word is typed (`switch`, `yes`, an empty line, `SWITCH!`).

  The print itself may go to a file. The notice and the question go to the window as well, so the owner sees them.
  Is "the output redirected" in the lead's ruling the print or the window? I took it as the window: the question
  needs a terminal to be seen on, and the print to a file is what the owner sends back. If the lead meant the print
  too, the owner's command above changes instead.
- **The notice, plain** (the lead's (3)), in the print and in the window before the question:
  - what will be sent and to which device, by its name and ids;
  - what will happen to the wheel;
  - a caution: "a G29 may turn by itself from stop to stop when it connects, and so may do it when it comes back in
    its own mode. Keep your hands, and anything loose, clear of the wheel". It is said as from what is known of the
    G29, not something seen here.
  - how it is undone: unplug and plug in again. That is what the first report asks the wheel to do (hid-lg4ff:
    "revert mode upon USB reset"). It is also how this wheel behaved on macOS, whose reader must send the two reports
    at every plug-in because each plug-in starts in compatibility mode. It is said that this has not been seen on
    Windows, nor on a real wheel by anyone here.
- **One send, not two forms.** VER-S read that hidapi's Windows `hid_write` pads each report to the device's
  `OutputReportByteLength` itself. v1's form (b) would therefore have sent the same bytes a second time. v2 sends the
  two 8-byte reports once each. The notice says the length Windows pads them to, read from the report descriptor.
- **Two wheels:** two G29s in compatibility mode at once send nothing, and the run ends with 3. A G29 already in its
  own mode is not taken for the one that came back (VER-S's LOW).
- **No CI entry passes the flag** (the lead's (c)). `shell.probe.switch` is gone. A case reads the tree's code (app,
  shell, tests, scripts, cmake, .github, host, ui, sim, tools, the root CMake files) and is red if the flag appears
  anywhere but the probe's own files and its cases. The one other match is tee-wheel-dump's own flag of the same name
  (`app/WheelDump.cpp`, macOS, built only by name, never run by a test).

**Cases**: 12 `[wheel][probe]`, and the app entry `shell.probe.wheel` (no wheel, no flag). In each, the stand-in device is red on any
write it was not told to allow. Without the flag the probe only lists, opens, reads and closes; it does not even ask
the length.
- the word typed: the two reports once, and the identity after;
- each road without the word;
- the notice's every line in the print and the window, before the question and before any write;
- never to a G920, a G27, an F310 or a 0xC294 with a G27's version, and nothing to a G29 at PS4 or native;
- two wheels;
- a second run: after it took, nothing; after it did not, the two once more (once a run: the probe keeps no state
  between runs);
- **Ctrl-C:** a child runs the application's own `probeInput` over a stand-in G29. SIGINT comes while the word is
  awaited, and the child must die of it with nothing written (POSIX; on Windows the case is not built);
- the raw reports, the descriptor's length, and the flag search.

**Breaks**, each red where it should be:
- SDL's handlers left in: the Ctrl-C case ("did not end on Ctrl-C");
- the word not needed: the stand-in's refused write;
- the notice in the print alone: the notice and word cases;
- any 0xC24F taken for the one that came back: the two-wheels case;
- a CI entry passing the flag: the search names the file.

v1's breaks still hold.

**The tier on f1acf33c**, every tree from empty, 19:47 to 20:25 UTC:
- lint ok (781 sources);
- the `dev` tree with no warning of ours: passed 1134, failed 0, skipped 0 of 1134;
- the app tree with no warning of ours: the window step passed 22, failed 0, skipped 0 of 22; its other `shell.`
  entries passed 43, failed 0, skipped 0 of 43.

A run with no terminal and no wheel ends 0: there is no G29 in compatibility mode, so nothing is asked.

**Not run** on Windows or on a wheel.

### On Windows, and whose need `--switch` is (the lead, 20:33)

- **Is there a terminal to ask on?** By reading the build: the Windows `TheEngineEngine.exe` is a console program.
  No `WIN32_EXECUTABLE` is set anywhere in `app/Window.cmake`, the app's CMake or the root's, so it is built for the
  console subsystem. Run from cmd or PowerShell, its stdin and stderr are that console, `_isatty` says so, and
  `--switch` can ask there. `> wheel-switch.txt` sends stdout alone to the file, so the plain probe's print reaches
  it. Not seen on Windows: nobody here has run it there.
- **If it is ever built without a console, or started where there is none:** stdin and stderr are no terminal, so
  `--switch` sends nothing and the run ends with 3 (the rule above). On Windows, `--switch` sends nothing when there
  is no terminal to ask on. A way to ask in a window instead is a card of its own, not this file.
- **Whose need is it?** Windows' alone, by what is in the tree and the sources M3 names:
  - On **macOS** the application's own reader (`RacingWheelMac.cpp`, `G29Driver.h`) already sends these two reports
    at every plug-in. The owner's wheel ran on it on 26 and 27 Nov. Nothing there needs the probe.
  - On **Linux** the kernel's hid-lg4ff sends them itself (`lg4ff_mode_switch_ext09_g29`).
  - On **Windows** nothing of ours sends them, and the wheel stays in compatibility mode (0xC294) unless Logitech's
    software (G HUB, or the older Gaming Software) switches it. That is what the owner's rule rules out. This is
    from M3's reading, not seen here.

  So `--switch` is how we learn whether Windows lets us do what Logitech's software and macOS do. The physical switch
  only chooses PS3 or PS4; neither is the G29's own mode.

## v3: VER-S's mend and its two others (31 Dec, 22:25 UTC by `date -u` 22:25:59): REPLACED by v4 below (VER-S: SAFE, one mend more)

This replaces v2. VER-S gave v2 a GO with one mend before the owner is given it. That mend and VER-S's two other
points are made here. The owner still runs nothing until VER-S's word on v3 and the lead's after it.

The file is `patches/b-g29-probe-v3.patch` (sha256 5bb4eb37), one commit, 5bc2dcde (tree e7720c14), over the branch
at b9e7fa17. It applies plain on ddf6d3a8 too. It touches B's paths only.

- **The mend: after a failed write nothing more is sent.** VER-S measured that in v2 the first write could return -1
  and the second would follow, and the probe would then say "it took". The undo rests on the first report, so that
  could leave the wheel in its own mode without the promised undo. Now any write that returns 0 or less stops the
  probe. Nothing more is sent, nothing is waited for, and it says which: "the wheel is as it was" when the first
  failed, "the first report was sent, the second not" when the second failed. The run is refused (3).
- **With no answer, the program ends.** VER-S measured that in v2 the run said "ends with 3" at 61 s, then stayed until
  Enter was pressed: the detached read held stdin's lock, and `exit()` waited for it. Now, when that read still
  waits, the probe flushes its streams and ends with `std::_Exit(code)` (nothing else is left to clean up by then).
- **With two G29s, road 2 reads the one that came back** (VER-S's LOW), not the first listed.
- **Cases:** 15 `[wheel][probe]`, green twice. They are v2's 12 and three new ones:
  - FAILED: a stand-in whose first write fails sends only that one, and whose second fails says so;
  - NO ANSWER: a child's stdin and stderr are a pseudo-terminal, and it runs the real `probeInput` with the console's
    own asker given 1 s, over a stand-in G29. Nothing is typed: it must end by itself with 3, nothing written
    (POSIX);
  - two G29s: the one read is the one that came back.
- **Breaks**, each red at its own case:
  - the second sent after a failed first;
  - no `_Exit` while the read waits ("did not end with no answer", killed after 30 s: VER-S's finding reproduced);
  - road 2 reading the first G29 listed.
- **A note for the build:** glibc's `<fcntl.h>` declares the Linux call `tee(2)`, whose name is our namespace's. The
  case file renames it while that header is read.
- **The tier on 5bc2dcde**, every tree from empty, 21:30 to 22:25 UTC:
  - lint ok (781 sources);
  - the `dev` tree with no warning of ours: passed 1137, failed 0, skipped 0 of 1137;
  - the app tree with no warning of ours: the window step passed 22, failed 0, skipped 0 of 22; its other `shell.`
    entries passed 43, failed 0, skipped 0 of 43.
- **Not run** on Windows or on a wheel. Windows' console read was not looked at by VER-S. There the same `_Exit` ends
  a run whose read still waits.

## v4: after the second report, wait and look, whatever its write returns (1 Jan, 00:20 UTC by `date -u` 00:20:42): FILED

This replaces v3. VER-S read v3 as safe to run, with one mend more before the owner's trial: the second report makes
the wheel leave the computer, so its write may come back as failed BECAUSE it worked. VER-S measured it with a
pretended wheel that takes the switch and returns -1: v3 then said the second was not sent, did not wait, and found
no wheel, though the wheel had switched. So the owner's one trial would have told them the wrong thing. The mend is
the lead's words of 22:41.

The file is `patches/b-g29-probe-v4.patch` (sha256 009b8235), one commit, c14c6a7d (tree 760c974e), over the branch
at b9e7fa17. It applies plain on 7e8569e6 too. It touches B's paths only.

- **After the second report, whatever its write returns:** nothing more is sent, and the wheel is waited for and looked
  at. If the write reported a failure, it says so: "...reported a failure: ... Nothing more is sent; the wheel may
  have switched all the same: waiting to see". Then one of three ends:
  - "it took: the wheel came back in its own mode, as <name> (...)", with "(though the write reported a failure)" when
    it did; road 2 then reads that wheel;
  - "it did not take: the wheel is there as it was, in compatibility mode (no 0xC24F within 5 s)";
  - "the wheel did not come back within 5 s, in either mode: unplug it and plug it in again (it then starts as it
    does from the box)".
- **After a failed first write** (VER-S's LOW): "NOTHING MORE SENT: the wheel should be as it was.", where v3 had "is".
- **Cases:** 16 `[wheel][probe]`, green twice. The new one has a stand-in that takes the switch and returns -1, one
  that never took it, and one whose wheel leaves and never comes back, each with a failed second write; and the
  last end after a good second write too.
- **Breaks**, each red at its case:
  - returning at once after a failed second write, as v3 did: the new case;
  - "as it was" never told from "not back": three cases.
- **The tier on c14c6a7d**, every tree from empty, 23:45 to 00:20 UTC:
  - lint ok (781 sources);
  - the `dev` tree with no warning of ours: passed 1138, failed 0, skipped 0 of 1138;
  - the app tree with no warning of ours: the window step passed 22, failed 0, skipped 0 of 22; its other `shell.`
    entries passed 43, failed 0, skipped 0 of 43.
- **Not run** on Windows or on a wheel.

### VER-S's GO on v4, and its one LOW (1 Jan, 00:24 UTC)

VER-S's GO: the difference read, the 16 cases green twice, and the real program with a pretended wheel on a terminal
giving the right words at each of the three ends and after a failed first write, with two writes at the most.

**The LOW: 5 s to come back may be too short.** VER-S measured a pretended wheel back after 8 s: it was told "did not
come back ... unplug it", though it had switched. Unplugging then undoes what the trial was to see. Windows' first
set-up of a new USB device may take longer than 5 s (VER-S's judgement).

**For the owner, while v4 is as it is:** if the probe says the wheel did not come back, do NOT unplug it at once. Leave
it plugged in for half a minute, then run `TheEngineEngine.exe --probe-input --probe-wheel` again, WITHOUT `--switch`.
That run sends nothing and shows which mode the wheel is in: its own (0xC24F: the switch took) or compatibility
(0xC294: it did not). Unplug it only after that, to undo the switch.

The cure is a wait of 30 s in place of 5 (`WheelProbeOptions::comeBackMs`). It costs nothing with a quick wheel. It
would be a v5, on the lead's word.

## v5: the wait for the wheel 30 s, a line every 5 (1 Jan, 01:40 UTC by `date -u` 01:40:49): FILED

The lead's word of 00:24 on VER-S's LOW. The file is `patches/b-g29-probe-v5.patch` (sha256 5ea06fee), ONE commit,
57c67df4 (tree f501c32c), over v4's own commit c14c6a7d. A plain `git am` of it over c14c6a7d gives tree f501c32c.
It lands as v4, then this. It touches B's paths only (`shell/input/g29/WheelProbe.*`, `tests/shell/WheelProbeTest.cpp`).

- **The wait** for the wheel to come back in its own mode: 30 s, where v4 had 5 (`WheelProbeOptions::comeBackMs`).
  It costs nothing with a quick wheel: the wait ends the moment it is back.
- **While it waits**, a line every 5 s, so that it is not taken for hung: "wheel: waiting for the wheel to come back:
  10 of 30 s (the two reports were sent; Ctrl-C ends the probe here, nothing more is sent)".
- **Ctrl-C during the wait** ends the probe at once: SDL's own handlers are not installed (v2), so nothing more is
  sent. What was sent is already on the screen (each report's "wrote ..." line) before the wait begins.
- **The third end's words**, the time and one more sentence: "the wheel did not come back within 30 s, in either
  mode. Leave it plugged in and run the probe again without --switch: it may have switched late. To undo the switch
  after that: unplug it and plug it in again (it then starts as it does from the box)".
- **Cases:** 17 `[wheel][probe]`, green twice. The new one has a wheel away from the computer while Windows sets it
  up: back at 8 s and at 25 s, it is read as switched, with the lines while it is waited for; back at 31 s, it is not
  back, with the words above.
- **Breaks**, each red at its cases:
  - the wait at 5 s: three cases;
  - no line while waiting: the new case;
  - the third end's old words: two cases.
- **The tier on 57c67df4**, every tree from empty, 01:01 to 01:37 UTC:
  - lint ok (781 sources);
  - the `dev` tree with no warning of ours: passed 1139, failed 0, skipped 0 of 1139;
  - the app tree with no warning of ours: the window step passed 22, failed 0, skipped 0 of 22; its other `shell.`
    entries passed 43, failed 0, skipped 0 of 43.
- **The owner's steps above still hold.** With v5 the slow-wheel note under v4 is what the probe itself now says.
