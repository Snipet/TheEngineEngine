# Controls

*Taken from [docs/controls.md](../controls.md), which describes the controls as built. When the two differ, that
file is right.*

The keyboard, a gamepad and the cockpit's own on-screen controls all drive the same engine at once: for each pedal
the largest wins, so you can hold the throttle on the keyboard and brake with the pad.

## Keyboard

Keys are read by their place on the board, not their letter, so W, A, S, D sit under the left hand on any layout.

| Key | What it does |
|---|---|
| Up arrow, or W | Throttle. It eases down while held (0.3 s to the floor) and back up when let go (0.18 s) |
| Down arrow, or S | Brake, the same way (0.2 s down, 0.12 s up) |
| Left Shift | Clutch pedal. Only needed with the automatic clutch off |
| Space | Handbrake |
| Return, or keypad Enter | The key: a press cranks until the engine runs (two seconds at most; press again if it did not catch). Held a second while running: off |
| E, or Page Up | Shift up |
| Q, or Page Down | Shift down |
| N | Neutral |
| 1 to 6 | Straight to that gear (the shifts are made for you, one every 0.3 s; a downshift that would over-rev is refused) |
| Z | A truck's splitter: a press turns it on (the high half of each gear) or off |
| X | A truck's range: a press turns the high range on or off |
| J | The engine brake, on a diesel that has one: a press turns it on or off. TUNE's Engine brake switch sets how strong it is (Low, Medium, High); with that Off, J gives High |

The automatic clutch is on: E and Q work like a paddle-shift car's paddles, the car pulls away by itself when you
press the throttle in first, and it does not stall.

## Files and sound

On a Mac, Cmd in place of Ctrl.

| Key | What it does |
|---|---|
| Ctrl+N | A new build, every setting at its default (asks first if you have unsaved changes) |
| Ctrl+O | Open a build |
| Ctrl+S, Ctrl+Shift+S | Save, save as |
| F2 | The File menu: recent files, the library, and loading or saving one part (engine, car, tune) alone |
| F9 | The Audio menu: the output device, its rate and buffer, and the recorder (writes what you hear to a WAV file) |

A build with unsaved changes when the window closes is kept as "Unsaved changes" and opens next time.

## The window

| Key | What it does |
|---|---|
| F1 | The help of the control that has the focus (Tab moves the focus), shown at once, as the hover help shows it after a pause. On the inspector, the help of the focused row. It stays until you press a key, click, or move the pointer |
| F11 | Full screen, and back |

Space or Return on a button, a switch or a dialog's button that has the focus presses it once, however long the key
is held: a held key does not press it again and again. On a control that stays pressed while the key is held (the
reference panel's START, for one), the hold ends when you let the key go, when the window loses the keyboard, is
minimised or is hidden, or, if no release comes, 2.5 s after the key last repeated. The same holds in SCOPE's own
window.

On a Mac keyboard whose top row is set to its special features (the system's default), hold Fn with F1 or F11. On
macOS F11 is also the system's Show Desktop by default (System Settings, Keyboard, Keyboard Shortcuts, Mission
Control); while that shortcut is on, the window may not receive F11.

## Mouse

The cockpit's START, its mode (bench, dyno, drive) and its three pedal bars (press and drag) work as the keys do. A
knob turns by dragging up or down or by the mouse wheel; Shift makes the drag fine, a double click puts it back to its
default.

In the inspector the wheel over a value changes that value, and anywhere else it scrolls the list. Once it scrolls, it
goes on scrolling over the values too, until it has rested for half a second: to change a value you have scrolled to,
wait that half second first. When the list has changed under a pointer that lay still (a search typed, another page
opened from the keys), move the pointer a little first; until then the wheel scrolls. The settings page and its units keep
the same rule.

## Gamepad

Any pad SDL knows. Analogue, with no easing.

| Control | What it does |
|---|---|
| Right trigger | Throttle |
| Left trigger | Brake |
| Left stick, left and right | Steering (nothing reads it yet) |
| Right bumper, or A | Shift up |
| Left bumper, or X | Shift down |
| Start | The key |

The first pad plugged in is the one read. Nobody has tried a pad with these mappings yet: they follow SDL's
documentation.

## Wheel and pedals

Not yet. The wheel's mapping and force feedback are coming in a later version.
