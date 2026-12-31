# Controls

*What drives the engine in TheEngineEngine, as built (shell/input/). A Logitech G29 is read on macOS and Linux (below).*

Everything below ends in one `ControlsFrame` a frame (shell/include/tee/app/Sources.h), which is all the engine
sees: the keys, a gamepad and the Panel's own controls are merged, and for each pedal the largest wins.

## Keyboard

Keys are read by their place on the board, not by the letter printed on them, so W, A, S, D are where a hand
expects them on any layout.

| Key | What it does |
|---|---|
| Up, or W | The throttle. It eases down while the key is held (0.30 s for the whole travel) and back up when it is let go (0.18 s). |
| Down, or S | The brake, the same way (0.20 s down, 0.12 s up). |
| Left Shift | The clutch pedal (0.10 s down, 0.30 s up). Only needed with the automatic clutch off. |
| Space | The handbrake. The reference engine's car has none: the key does nothing yet. |
| Return, or keypad Enter | The start key (below). |
| E, or Page Up | A shift up. |
| Q, or Page Down | A shift down. |
| N | Neutral. |
| 1 to 6 | That gear. |
| Z | A truck's splitter: a press turns it on (the high half of each gear) or off. |
| X | A truck's range: a press turns the high range on or off. |
| J | The engine brake (a compression brake): a press turns it on or off. Its stage (Off, Low, Medium, High) is a setting, the ECU's brake switch; with that Off the button gives High. |

**The truck's switches** (Z, X, J) latch like the switches they stand for (a splitter's thumb switch, a range's
flip lever, a dash switch): they reach the simulator as the held bits of its `ctl.buttons` (BTN_SPLITTER,
BTN_RANGE, BTN_ENGINE_BRAKE) until pressed again. On an eighteen-speed a shift press sets them too, for the gear it
asks (below), and Z and X then toggle from there.

**The start key.** Press it and the starter cranks the engine; it goes on cranking by itself until the engine
runs (two seconds at the most: an engine that will not catch is left on, not cranking; press again). Hold it for a second while the engine runs and the engine is switched off. A tap is enough to start: a press
shorter than a frame is still held for 0.15 s. An engine that stalls is switched off, on the BENCH as in the
car: press START again.

**The mode button** (beside START) goes round DRIVE, BENCH and DYNO. BENCH is the engine alone, free. DYNO holds it at the
speed it has as you press, never under its idle, whatever the pedal; an engine started in DYNO is held at its idle. To hold
another speed, take the engine there in BENCH and press again. (The DYNO page's runs are an engine of their own: they
neither read nor move this speed.)

**The gears.** The clutch is the driver's setting, not the car's (the settings file's `driver.autoClutch` and
`driver.shifterLever`, never in a build), three ways, switched at once by F9, "Clutch", with a line of what it means
for the gearbox loaded (a row on the SETTINGS page is U1's, to come):

- **The shifter's clutch is yours** (the default). A wheel's H-shifter is the lever: a gate moves it at once and the
  clutch is the wheel's pedal, so a car can stall and a gear can grind, as a car does. Out of every gate the keys and
  the paddles shift for you; in a gate they do nothing, as in a car. A wheel with no clutch pedal seen has its gates
  sought instead (the status line says why).
- **Automatic**: everything shifts for you, the shifter's gates too (each sought through the gearbox's own shifts,
  a press every 0.3 s, so a gate takes a moment): for a shifter without a pedal.
- **Yours**: the keys move the lever too (1 to 6, N, R), and the clutch is Left Shift or the wheel's pedal; with keys
  only, the status line says "clutch: yours (Left Shift)".

It is a manual's setting (and the reference's car's): a sequential and a dual clutch work their own clutch and seek a
gate whatever it says, an automatic and a CVT are their selector, and the eighteen-speed's lever is the shifter's and
its clutch always yours. On a manual with the shifter in a gate the status line says when the car is in gear at rest
("the clutch, to pull away") and when a gate was refused ("the gear did not go in: the clutch down, or the revs
matched"), so a gear that did not go in is not mistaken for a delay. Until 27 Nov the shifter's gates were always
sought (the owner: "a small delay in shifting ... I cannot stall it"). On 27 Nov the owner ran it on their Mac with
the real G29: "I was able to verify the shifter-clutch logic is correct". That covers the shifter as a manual's lever
and its clutch, nothing more: the automatics' selector from the gates, the eighteen-speed, how the stall feels and the
three-way clutch setting are still unproved on a Mac until the owner says. The tests behind it run on made-up wheel
states through the simulator (`tests/shell/GearboxDrivingTest.cpp`: a gate to its gear in 1 frame against 4 to 40
sought; in first at rest, the clutch let up with no throttle, the engine stalls).

Out of the shifter's gates (and with no wheel), in the default or Automatic, on a manual, a sequential or a dual
clutch, E and Q are the paddles of a paddle-shift car: the gearbox works its own clutch, pulls away by itself when the throttle goes down in
first, and never stalls. A gear key (1 to 6, N) presses the shift up or down for you, once every 0.3 s, until the
gearbox is in that gear; it gives up after twelve presses (a downshift the gearbox refuses because it would take the
engine past its redline). In Yours, a gear key moves an H-pattern lever and the clutch is yours (Left Shift, or the
wheel's pedal).

What a press reaches depends on the build's gearbox (read from the build each frame; the reference's vehicle, `model`
Reference, reads no gearbox and is driven as a manual's paddles whatever the field says):

- **Manual, sequential, dual clutch: the shift counters.** As above: E and Q (and the wheel's paddles) are a shift up
  and down; a gear key or the wheel's shifter seeks that gear through them. A sequential box shifted at a standstill
  can stall today (a shift into second, or back down, with the car still: X-056, the simulator's, until its fix lands):
  pull away in first.
- **Automatic, CVT: the selector.** The box picks its own gears in D; the controls move its selector, R, N, D, held
  whatever the automatic clutch says. E (a paddle up) steps towards D: R to N, N to D. Q (a paddle down) steps towards
  R, and out of D only at a crawl (under 5 km/h): at speed Q does nothing, so a press hoping for a kickdown never drops
  the car into neutral. N is N at any speed; the reverse key R (refused while the car moves
  forwards over 5 km/h; once in, it stays until another gear is asked for; rolling backwards it goes in, up to the
  speed at which it would take the engine past its redline); 1 to 6 and the
  shifter's forward gates D; its reverse gate R; out of every gate N.
- **Eighteen-speed: the lever, and your clutch.** The truck's box has no clutch of its own and no synchromesh in its
  main box: the lever reaches it whatever the automatic clutch says, and the clutch pedal is yours (Left Shift, or
  the wheel's pedal); the application works no clutch and matches no revs, so a shift without the clutch, or without
  the revs matched, grinds as the box says. The keys 1 to 4 (and the shifter's gates 1 to 4) are the lever's
  positions, 5 the L slot (gears 1 and 2, low range), 6 nothing, reverse R, N neutral. E and Q are the next gear of
  the eighteen in order, up or down: the lever's position and the splitter and range that gear wants, refused at 1 and
  18; Z and X then toggle from where the press left them. A truck starts in L (key 5, or the shifter's gate 5) with the
  clutch down: key 1 is third, and a clutch let up there without throttle stalls it. While an eighteen-speed is loaded
  the status line says the clutch is yours and where to start.

Until 27 Nov the automatic, the CVT and the eighteen-speed sat in neutral whatever was pressed (the automatic clutch
held the lever they read at neutral; 13 shipped builds: the owner's report). `tests/shell/GearboxDrivingTest.cpp`
drives a shipped build of each kind from a standstill by the key and by the wheel's paddle through the simulator.

The times are `tee::input::DriverSettings`; they move to the settings file with the bindings in the shell's
second slice.

## Files and the audio device

Taken before the keys above (so Ctrl+S saves and does not brake). On a Mac, Cmd in place of Ctrl.

| Key | What it does |
|---|---|
| Ctrl+N | A new build, every field at its default. With unsaved changes it asks first (discard, or save them first). |
| Ctrl+O | Open a build (a `.json` of `docs/formats.md`), through the system's file chooser. |
| Ctrl+S | Save the build to its file; an untitled one, or a shipped one (the first build, an archetype), asks for a file of your own. |
| Ctrl+Shift+S | Save it as another file. |
| F2 | The File menu: the above, the recent files, the builds of the library (shipped and your own), and a part (engine, car, tune) loaded from or saved to a file apart from the rest. |
| F9 | The Audio menu: the device by name (or the system's default), the rate (or the device's own), the buffer asked for; the QUALITY (Full: the engine at 96 kHz inside, the default; Economy: 48 kHz inside, about half the load, the top octave lost; on Economy the engine's torque is within about a per cent of Full, either way, except a turbo below its boost target, which can make several per cent more until the boost machine's mend (measured: `docs/handoffs/m-rate-strikes.md`); a change compiles the engine again and crossfades to it, the engine cranked back if the key was on; a build on the edge of lighting, such as a diesel whose charge only just lights, may come back on the other branch, lit or misfiring, as after any reload); and the recorder, which writes what is heard to a WAV file in the user's folder (`recordings/` beside `builds/`). |

The top bar shows the build's name with a star while it has unsaved changes. A build still unsaved when the window
closes is kept as the build "Unsaved changes" in your folder of builds, and opens at the next start; otherwise the
build last opened or saved opens. A first launch (nothing remembered) opens the first build, `content/builds/first.json`:
a whole engine with every model on, its name in the top bar, clean, and a TRY FIRST card with its notes' opening
paragraph (closed once, it is not shown again: `tryFirstSeen` in the settings). The other archetypes are in GARAGE.
`--reference` opens no build: the simulator's defaults, every model switch at Reference, for comparisons; `--preset
NAME` opens that build instead of either. The device, the rate, the buffer and the recent files are remembered in the
settings file (`shell/settings/Settings.h`). A device that is unplugged: the system's default plays in its place,
and the named one is taken back when it returns.

## The window's own keys

| Key | What it does |
|---|---|
| F1 | The help of the control that has the focus (Tab moves the focus), shown at once with its focus ring, as the hover help shows after its pause (`ui/kit/gui/GuiPanel.cpp`, `ui/kit/widgets/Board.cpp`). On the inspector, the focused row's help. The help stays on the focused control while the pointer rests elsewhere; a key, a press or the pointer moving lets it go. Nothing focused: nothing. |
| F6 | The keyboard to the other of the inspector and the stage; Tab then goes to that one's own first control, so a handle on the drawing can be reached with the keys alone. F6 by itself takes no key from the driver, and in a drag it does nothing. (Shift with it goes the other way round, the same with two places; Left Shift is also the clutch.) (`ui/app/AppFrame.cpp`) |
| F11 | The window full screen (the display's desktop mode), and back (`ui/app/AppFrame.cpp`, served by `app/Main.cpp` through FunkGui's `Window::setFullscreen`). Taken before any control or workspace sees it; a held F11 toggles once. |

F1 and F11 act with no modifier held. On a Mac keyboard whose top row is set to its special features (the system's
default), hold Fn with them. On macOS F11 is also the system's Show Desktop by default (System Settings, Keyboard,
Keyboard Shortcuts, Mission Control): while that shortcut is on, the window may not receive F11.

**A held key presses once.** Space or Return on a focused button, toggle, switch, or a dialog's button acts at the
press; the key's repeats while it is held do nothing more. The keys that are meant to repeat still do: the arrows,
Page Up and Down, Home, End, a stepper's steps, characters typed, Backspace, Ctrl+Z.

**How long a held key holds.** Space or Return on a control that stays pressed while the key is held (a `down=`
control of a `.gui` interface, the reference panel's START: `ui/kit/gui/GuiItems.h` `PointerSink`, `ui/ref/Strip.h`)
holds until that key's release; a second key pressed meanwhile does not take the hold over. With no release, the
hold ends 2.5 s of real time after the key's last press or repeat (`kKeyNet`); a repeat after that presses nothing.
It also ends when the window loses the keyboard, is minimised or is hidden (`keysLost`, from `app/Main.cpp`'s
window events: the main window, and SCOPE's own window), and when the window closes.

## Mouse

In the frame, the cockpit's **START**, its mode (bench, dyno, drive) and its three pedal bars (throttle, brake,
clutch: press and drag) reach the same frame as the keys.

The reference's panel's own controls reach the same frame: its **START** button is the start key (hold it a second to switch
off), its **throttle strip** is the throttle while it is pressed and dragged, and its gear control asks for a gear
as the keys do. In the plain Panel (`--panel plain`) the strip is the tall bar at the left: press and drag it, and it
springs back when let go; the wheel over it sets a throttle that stays where it is put, until it is wheeled back to
nothing or the strip is pressed.

A knob turns by a drag up or down, or by the wheel over it. In the plain Panel, Shift makes the drag fine and a
double click puts a dial back at its default.

## Gamepad

Through SDL's gamepad interface, so any pad SDL knows. Analogue, with no easing.

| Control | What it does |
|---|---|
| Right trigger | The throttle |
| Left trigger | The brake |
| Left stick, left and right | Steering (nothing reads it yet) |
| Right bumper, or A (the bottom face button) | A shift up |
| Left bumper, or X (the left face button) | A shift down |
| Start | The start key |

The first pad plugged in is the one read; when it is unplugged, the next. Nothing here has been tried with a pad
in hand: the code was written against SDL's documentation and compiled.

## A wheel and pedals

**A Logitech G29** (the wheel, its pedals and the Driving Force Shifter on one USB cable) is read on **macOS** (IOKit)
and **Linux** (the kernel's own driver, hid-lg4ff) with no software of Logitech's installed, and on **Windows** read
only, as a plain joystick (below). The code is TestingPlayground's, where it drove the owner's G29
(`shell/input/g29/SEED.tsv`).

**What is verified where.** macOS: the owner reports (26 Nov, on `main` at b557c4a1) that their G29 "worked well with
the Mac app": the owner's report, not a test of ours, and it says nothing in particular of the lights or the shifter.
On 27 Nov they verified the shifter and the clutch on a manual (above).
Linux and Windows: never yet run with a real wheel. No test here opens a device.

- **The switch on the wheel at PS3.** At PS4 it is not read (the status line says to set it to PS3). At PS3, without
  Logitech's software, a G29 starts in a compatibility mode: the application switches it to its full mode once each
  time the wheel is turned on in the application ("wheel: switching to its full mode"; the wheel leaves and comes back).
- **Read, it is set up as a game sets it up:** 900 degrees lock to lock and a moderate centring spring. Turned off, or
  the application quitting, the spring stops and its shift lights go out. A crash or a force-quit leaves the spring on
  until the wheel is unplugged.
- **macOS asks** whether the application may read input devices (Privacy & Security, Input Monitoring) the first time;
  refused, the status line says where to allow it.

| On the wheel | What it does |
|---|---|
| Throttle, brake, clutch pedals | The pedals: each is the larger of the wheel's and the keys' or a gamepad's (its first 1 % of travel reads released). |
| Right paddle / left paddle | Shift up / shift down (a press each), by default. |
| The shifter | The gate it is in. On a manual, by default, the H-pattern lever itself, at once, and the clutch pedal is yours (the Clutch setting's Automatic seeks it instead, through the gearbox's own shifts); a sequential box or a dual clutch: sought, as a gear key does. An automatic or a CVT: a forward gate is D, the reverse gate R, out of every gate N; the eighteen-speed: its lever's position (gates 1 to 4; 5 the L slot). Out of every gate: neutral. |
| PS button | By default, the start key, held as long as it is held (a press starts a stopped engine; held on a running one, off). |
| The steering | Read but not driven: the car runs in a straight line. |
| Its five shift lights | The DRIVE view's own count (the same five steps below the redline), all five flashing on the limiter. |
| The other buttons | Editing the engine (below): the inspector's hands, by default. |

**Editing from the wheel.** The buttons the wheel does not drive with edit the engine while it runs: no mode, the
pedals, paddles, shifter and PS drive exactly as above. Each is a binding (moved as below), by default:

| On the wheel | What it does (once a press) |
|---|---|
| D-pad up / down | The inspector's row up / down; held, it repeats after 0.35 s, then about 12 a second |
| D-pad left / right | The inspector's page before / after (ENGINE 1, ENGINE 2, VOICES, ...) |
| L2 / R2 | The workspace before / after (GAR, ENG, VLV, AIR, EXH, TUNE, CAR, DYNO, DRV, LSN, SCP) |
| The red dial, a detent left / right | The focused value down / up a nudge (as the mouse wheel over it: a hundredth of its travel; a choice or a whole number, one step) |
| Minus / plus | Ten nudges down / up (with SHARE: ten fine ones); held, they repeat as the rows do |
| SHARE, held | Makes a value's nudge fine (a thousandth, as Shift) |
| The dial's return, cross | Activate: a switch flips, a group folds or unfolds, a choice steps on, a table opens |
| Circle | Back: a table closes, else the focus is let go |
| Square / triangle | Undo / redo |
| L3 | The focused field to its default |
| OPTIONS | The "changed only" filter on and off |
| R3 | Free |

A dial's detent is one nudge, each one counted: the application counts every press the wheel's driver hands it, not
only what a frame's sample sees, so detents faster than the frames are not lost; at most 8 commands a button a frame.
Linux: tested with made-up kernel events (three detents between two frames, three nudges). macOS: compiled by CI,
unproven until the owner turns the dial. Windows: only a frame's sample is known there, so a press counts once a frame.
Minus and plus repeat as the D-pad's up and down do. Editing from the wheel works where its buttons are read:
macOS and Linux today; on Windows once the owner's probe has given its table (below). The commands go to the
frame's `edit()` on the window's thread (`app/WheelEdit.h` names them into the interface's); where there is no frame,
the console says once "editing from the wheel waits for the frame". The whole chain, a D-pad press to a moved focus
and a dial's detent to a nudged value, is tested on made-up wheel states (`tests/shell/app/AskChainTest.cpp`); on the
real wheel it is the owner's to try.

**In the inspector.** The commands act on the inspector's focused row, the one with the orange outline. Until something
has the focus, the first press gives it to the shown page's first row. Up and down move over every row of the page: a
group's heading, a field, a table's OPEN row. The view scrolls so the focused row keeps half a row of the pane beyond
it. The dial and minus/plus nudge the focused value exactly as the mouse wheel over it does: a run of nudges is one step
of UNDO once the dial has rested half a second, and square undoes it at once (the run is closed first). A switch goes
on with a nudge up and off with a nudge down. A value the build refuses (a bore under the least stated, 10 mm) is not
moved. Its row says why in red under it ("Out of range: under the least stated bore, 10 mm (0: derived)") until the
next nudge, and a long sentence wraps rather than being cut. Activate (the dial's return, cross): a switch flips, a
choice steps to the next (after the last, the first), a group folds or unfolds, a table's row opens the table on its own
page with its first cell chosen. On a number, activate does nothing: a number is nudged, not typed, from the wheel. L3
puts the focused field back to its default (one step of UNDO). OPTIONS shows only what has changed and back again, the
focus staying on its field. **In a table** (a map, an array of values): up and down move a row (an array on lines: a
line), left and right a cell (left of the first column is the row's own header). The dial and minus/plus nudge the
chosen cell: a hundredth of its range, or one whole step for a choice or a whole number. A refused value says why on the
table's title line. Circle closes the table and puts the focus back on its row. Everywhere else circle lets the focus
go. (The inspector's side is J2's: `ui/kit/inspect/`.)

**On and off:** the settings page's WHEEL row (on macOS, Linux and Windows; its status line under it), or F9, "Read the racing wheel
(Logitech G29)": on by default, kept in the settings file (`wheelOn`). Off,
the device is left open (shared: another program may read it too) but nothing is read from it or sent to it. The
status line says what the wheel is doing ("wheel: G29 read", "wheel: set the switch on the wheel to PS3", ...), and the
console prints each change. On, the wheel's buttons also edit the engine (Editing from the wheel, above).

**On Linux** the kernel's hid-lg4ff drives the wheel: it switches a G29 at PS3 to its full mode by itself, and the
application reads its input device (`/dev/input/event…`, never grabbed), sets the range through hid-lg4ff's `range`
file (only when it is not 900 already: the kernel sets 900 as it takes the wheel), the spring as force feedback's
autocentre, and the shift lights through hid-lg4ff's LED files (`…::RPM1` to `::RPM5`). The input device is yours
while you sit at your desktop; the `range`, `alternate_modes` and LED files are root's, so without a udev rule the
lights stay dark (the status line says so). A rule that gives them to you, in `/etc/udev/rules.d/99-g29.rules` (then
`sudo udevadm control --reload` and plug the wheel in again; TestingPlayground's, not tried on a wheel here):

    ACTION=="bind", SUBSYSTEM=="hid", DRIVER=="logitech", ATTRS{idVendor}=="046d", ATTRS{idProduct}=="c24f|c294", \
      RUN+="/bin/sh -c 'chmod 0666 /sys%p/range /sys%p/alternate_modes /sys%p/leds/*/brightness'"

`evtest` (its own package) shows what the wheel sends there; `tee-wheel-dump` is macOS's.

**The buttons can be moved.** F9, "Wheel buttons": choose a driving action (start, shift up, shift down, neutral,
handbrake, splitter, range, engine brake) or an edit (the table above), then press the wheel's button for it within
10 s ("wheel: press the button for ..."; a button already held counts once it is let go and pressed again; SHARE is
not taken while it is the modifier: the status line says so). The button loses whatever it did before; a driving action is also taken from the
button that had it (it lives on one), an edit may stay on others too (activate is on two). The status line says the
new binding, and while it listens the buttons drive and edit nothing. "The defaults" puts back the map above. The
bindings are kept in the settings file (`wheelButtons`, as `2:4=shiftup,...,18=e.rowup,...`: a button's bit, the table
of `shell/input/g29/G29.h`, and an action's or an edit's name); a pair it cannot read is left out with a line on the
console. A `wheelButtons` saved before editing from the wheel (no `2:`) keeps every binding in it and gains each edit
on a button it left free: driving wins, an edit never takes a button the owner bound. A binding on SHARE makes it the
owner's, no longer the modifier. The pedals, the steering and the shifter are fixed by the wheel's table, not bound.

**On Windows** the wheel is only read, never written to: Windows sends a device's output reports at the length its
descriptor gives (17 bytes), and the G29 takes its commands (the switch to its full mode, the range, the spring, the
lights) as 7-byte reports, so without Logitech's software nothing can reach it (SDL 3.4 turns its own Logitech driver
off there for the same reason). The application reads it as a plain joystick through SDL and sends it nothing:

- Without Logitech G HUB the wheel stays in its compatibility mode (its switch at PS3): the steering, the throttle
  and brake, the buttons and the paddles are expected; the clutch and the shifter are not expected (a Driving Force
  EX has neither). The status line: "G29 read as a joystick: pedals and buttons; the clutch, the shifter, the range,
  the spring and the lights need Logitech G HUB".
- With Logitech G HUB, G HUB puts it in its full mode and sets the range, the spring and the lights itself; every
  control is expected to read ("G29 read (Logitech G HUB): range, spring and lights are G HUB's"). The application
  never needs G HUB: it says what G HUB would add.
- **Not mapped yet.** Which axis and button is which on Windows has not been seen on a real wheel, so no mode has a
  table yet (`shell/input/g29/G29Joystick.h`): the wheel is seen and its mode said ("G29 seen (compatibility mode):
  its controls are not yet mapped on this system: run TheEngineEngine --probe-input and paste what it prints"), and
  nothing drives from it. `TheEngineEngine --probe-input`, run once in each mode, gives the table.

**Not yet:** force effects beyond the spring (and on Windows, any). A G29 is never opened as a gamepad (SDL's Logitech driver is turned off, so it
cannot reset the spring).

**To see what the wheel sends** (macOS): `tee-wheel-dump` beside the application (`build-release/bin/tee-wheel-dump`)
lists the G29's HID elements with the row of the application's table each one maps to, then prints the elements that
change and what the application reads of them (the pedals, the steering, the gear, the buttons). `--list` only lists;
`--switch` switches a G29 at PS3 to its full mode; `--spring` sets 900 degrees and the spring while it runs; `--leds`
tries each shift light, then lets the throttle light them. Ctrl-C ends it, with the spring and the lights off.

**To see what the computer sees** of any controller: `TheEngineEngine --probe-input` (macOS:
`./TheEngineEngine.app/Contents/MacOS/TheEngineEngine --probe-input`). It opens no window; it lists every game
controller SDL sees (name, ids, SDL's type, axes, buttons, hats, force feedback) and prints their changes for 60 s
(`--probe-seconds S`). It prints to the Terminal only and sends nothing anywhere.

A G29's raw reports too: `--probe-input --probe-wheel`. It opens the G29 (any mode) through the HID API and prints
each input report that differs from the one before, byte for byte, then which bytes moved. It sends nothing. With
`--switch` as well, and only then, the probe offers to send a G29 in compatibility mode (the switch at PS3) the two
reports of its switch to its own mode, the ones macOS sends at every plug-in. It shows, in the window even when the
print goes to a file, what will be sent and to which device, what will happen to the wheel, and how to undo it. It
sends them only when you type the word it asks for (SWITCH, then Enter) on the terminal. Anything else, no terminal,
or no answer within 60 s sends nothing, and the run ends with 3. The wheel may turn by itself when it comes back:
keep hands clear. To undo the switch, unplug the wheel and plug it in again, or move its switch to PS4 and back.
Ctrl-C ends the probe at once. Nothing is ever sent to another device, or to two G29s at once
(`docs/handoffs/b-g29-probe.md`).

## What the engine does with them

The application plays the simulator (`sim/engine.fm`) in the vehicle (the frame's mode is MODE_DRIVE), in neutral:
the pedal is the throttle, and the key is a car's (off, on, start). `--ref-panel` (or `--engine ref`) plays the
reference engine (`sim/ref`) instead, in its own panel, started in **DRIVE CAR**: in a car, in neutral, so the pedal
is the throttle and the engine idles until it is switched off. The reference's `drive` dial (DRIVE, on its panel's
SOUND & DRIVE page) changes that:

- **CAR** and **TRUCK**: as above. The start key cranks only in neutral, or with the clutch pedal down.
- **KEYS** and **PITCH** (the reference as a synthesiser plays it): the engine runs from the start key until the
  start key is held for a second, and then for as long again as the IDLE FOR dial says (the reference switches an
  engine off that nobody is holding a key for). The throttle is the reference's "throttle by hand". There is no
  gearbox, so the shifts and the gear keys do nothing.

## For a machine

`--workspace ID[:PAGE]` opens the frame on a workspace (garage, engine, valves, air, exhaust, tune, car, dyno,
drive, scope), `--size WxH` gives the window or the picture a logical size, `--scale S` a headless picture's pixels
a logical px, and `--dyno-wait S` has tee-headless wait for the dyno ribbon's first curve before it draws:

    tee-headless --workspace exhaust --size 1280x800 --scale 2 --frames 120 --script tests/shell/scripts/workspace.txt --shot out/exhaust.png

A scripted window (`--frames`, `--shot`) opens no build unless one is named (`--first-build FILE`, `--preset NAME`):
the simulator's defaults, as `--reference`, so its pictures and timings do not change with a content file.

`tee-headless` (and the window with `--script`) reads the same keys from a script, by name: `w`, `s`, `up`, `down`,
`e`, `q`, `n`, `space`, `return`, `enter`, `lshift`, `pageup`, `pagedown`, `1` to `6`. `app/Script.h` has the
format (`expect sent PATH` reads a Spec field as the host was sent it, `quality full|economy` changes the
QUALITY, `drop FILE` drops a file on the window as SDL delivers one and `drop app FILE` with no window, as the
system's "Open With" does; the window checks a script's `expect`s as tee-headless does); `tests/shell/scripts/` has scripts that start,
rev, drive and stop the engine.

The other options (`app/Options.cpp`; `TheEngineEngine --help` prints the same list):

| Option | What it does |
|---|---|
| `BUILD.json` (a bare path) | The window: that build file opened over the one the launch opens, as File, Open opens one (Windows' and Linux's "Open With" give the file so). One only: a second, or one beside `--preset`, `--reference` or `--seconds`, is refused (exit 2); tee-headless refuses it (`--preset FILE` there). |
| `--info` | Prints the versions, the renderer and the audio device, and exits. Not with `--screenshot` (refused: nothing would be written). |
| `--version`, `--help` | The version; the list of options. |
| `--sim DIR` | The folder that holds `engine.fm` and `ref/` (default: `sim/` beside the executable). |
| `--set ID=VALUE` | A parameter, set after the preset; may be given many times (`--set size=6.2`). |
| `--checks` | Compiles the engine with the loop budget and the bounds checks. |
| `--quality full\|economy` | The simulator inside at 96 kHz (full, the default) or 48 kHz (economy: about half the CPU, the top octave lost); the settings file's when not given. |
| `--cold` | The engine starts cold (the oil and water at the air's temperature), not warm. |
| `--theme 0\|1` | The theme: 0 graphite, 1 paper. |
| `--dpi S` | The same as `--scale S`. |
| `--seconds S` | Renders S seconds with no audio device, then exits. |
| `--wav FILE.wav` | Writes what was rendered (with `--seconds`, or `--frames` in tee-headless). |
| `--record FILE.wav` | The window's output written to a file while it plays. |
| `--frame-times` | The window: records, in memory, when each frame began and what each part of it cost, and when the window closes prints a page that says how even the frames were and which part made the late ones late. The page is also kept as `frame-times.txt` beside the settings file, to copy from there. For a stutter: run the app with it for a minute, make it stutter, close the window, send the page. Started without a terminal, the environment variable `TEE_FRAME_TIMES=1` asks for the same. |
| `--frame-rows FILE` | The same, and every frame a line of FILE (tab-separated, times in ms); or `TEE_FRAME_TIMES=FILE`. |
| `--rate N`, `--block N` | The rate and block size of a render with no device (48000, 256). |
| `--buffer N` | The buffer asked of the audio device, in frames (the settings file's; 256). |
| `--no-audio` | Opens no audio device. |
| `--keep-going` | With `--seconds` or `--frames`: goes on when the program does not compile. |
| `--expect-fault` | An offline run in which the engine diverges and is restarted still exits 0. |
| `--hold-value PATH=V` | A test's: a value of the simulator's held before every call (`crank.omega=1e7`). |
| `--hold-compile S` | A test's (tee-headless): the engine's compile is held back for S seconds of the run, its frames drawn meanwhile, then waited for. |
| `--minimise-after N` | The window minimised after N frames (hidden if the system does not honour it); what SDL says of it and the ticks are printed twice a second, and the window closes 20 s on (`scripts/run-wake.sh`). |
| `--screenshot FILE.png` | The window's last frame as FunkGui reads it back from the GPU (`Window::writePng`, at the window's device size), written at the end of a machine's run, or when a person closes the window. |
| `--resize-sweep DIR` | After the frames, the window is resized by the program through a sweep of sizes (52; 16 with `--resize-quick`), each size's frame written to DIR as `resize-<nnn>-<w>x<h>.png`, with a line a step. The run fails when the sweep resized nothing. Where the display has no room for a larger window, it sweeps the width only, past the display's edge, or says `resize: NOT RUN` and why. |
| `--resize-quick` | The sweep's 16 sizes: four one px steps, then six large steps one way and six back. Refused without `--resize-sweep`. |
| `--detach ID` | That workspace (`scope`) in a window of its own beside the main one, from the start ([docs/ui/scope.md](ui/scope.md)). |
| `--detached-shot FILE.png` | That window's last frame, written at the end of a machine's run. Refused without `--detach`. |
| `--detach-close-after N` | A test's: that window closed after N frames of the engine's clock. |
| `--detach-minimise A,B` | A test's: the main window minimised after A frames and restored after B (B at least 21 past A), the detached window ticking on; what each window and the frame's own work did is printed. |

`TEE_RESIZE_TRACE=1` in the environment has FunkGui trace every resize event the window receives: when the window
shakes, stretches or lags while its edge is dragged, run the application once with it from a terminal and keep what it
prints.
`TEE_RESIZE_USABLE=WxH` and `TEE_RESIZE_NO_GROW=1` are a test's: they stand in for the display's usable area and for
a system that will not let the window grow, for `--resize-sweep`.
