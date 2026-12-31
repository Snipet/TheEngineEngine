# A clutch-slip indicator: the proposal (FP, 31 Dec; the owner's words: "And I do want a clutch slip indicator.")

**BUILT, 31 Dec: `docs/handoffs/patches/fp-clutch-light.patch`**, sha256 9cac741aa270e53247b3e4d27221e0806d008468535aadb8a628d49de414d900, commit 988138f, over the round with `d-clutch-closing-v3`, `d-clutch-closing-lows` and `d-clutch-state-tel` (94b86441), which it needs. It waits for the owner's eyes and a reader. The tier and `asan` run from 11:49 UTC; their lines follow here.

- `ui/app/Cockpit.{h,cpp}` (`RpmBar::setSlip`), `ui/app/AppFrame.cpp` (the one place that asks: `car.clutchState` 3, then `car.clutchSlip` in rpm). No timer of its own: the 0.3 s is the simulator's.
- **The words** after the scale's unit: "CLUTCH SLIPS 4213 RPM", "CLUTCH SLIPS" or "CLUTCH" by the room; LIMITER or SHIFT goes under the digits where they leave it none, as it did. A truck's bar in the smallest windows has room for one: the words take the unit's place while the slip lasts. A screen reader hears "the clutch slips 4213 rpm".
- **On the overrun** the hatching runs from the engine's needle up to the road's speed.
- **MEASURED, Linux, 8 s flat out from rest** (`build.car.slip`): `engines/rotary-4` shows it 5.14 s, 5,538 rpm at most, its lower end within 0.9 % of the road's speed in that gear; `default`, `v8` and a big block with a converter 0.00 s, though they slip 1,651, 2,384 and 1,933 rpm on the way.
- **Cases:** `over.clutch` (16 windows, car and truck, three redlines, with LIMITER and with SHIFT), `build.car.slip`. Broken and red: the state not asked; asked for more than 0; nothing wired; rad/s; the other sign; the overrun left out; the number always, and never; the unit never giving way, and always; LIMITER judged by the unit alone; no hatching; drawn from 0; the bar not drawn again when the slip alone moves.
- **Not in it:** DRIVE's own large dials and dashboards do not show it; the bar is under them on every page. Never seen in a real window, on macOS or on Windows.

**CHOSEN: B** (31 Dec, 10:47 UTC, by the lead's message: the owner answered "Go with your recommendations" to a list that asked which form, and the lead takes that as B, to be corrected when they see it built). To build on D's value (`tel.car.clutchState`, and the reference's car's own `clutchSlip`), in D's file for the next `sim` window; lit by D's law below, held 0.3 s; a pull-away and a shift's closing not
counted; converters never. It lands with that window or directly after it, and pictures of the built thing go to the owner first.

**The proposal's page.** Three forms, drawn by the application over a real run (`engines/rotary-4` in third, 6,320 rpm, 60 km/h; `default` for the clutch that holds), on a private page of the owner's: https://claude.ai/artifact/FeHU2FAEVD5DMYfeYQNL6v

- **A.** A square, hatched lamp beside the rev bar's shift lights, always there.
- **B, chosen.** The revs the clutch loses, hatched on the rev bar itself, from where the wheels would hold the engine to where it is, with the words; nothing when the clutch holds.
- **C.** A notice over the car on DRIVE: revs in, revs out. It can go with A or B. DRIVE's other three dashboards are not drawn.

**What the simulator says today** (READ, `sim/vehicle/car.fm`): `tel.car.clutchSlip` is filled in `vehicle16` and `bike16` alone: **on the reference's car (158 shipped builds, the rotaries that slip for the whole pull among them) it is 0.** The pictures reckon it in the application: the engine's speed less the road speed times
the gear's overall ratio (`PlayedCar`). That holds the tyres' slip too (`default` at 128 km/h in third: 7 %), so under 15 % it says nothing. One value in the reference's branch of `sim/` would make it exact.

**How long a clutch slips over 10 rad/s**, MEASURED, Linux, 25 s flat out from rest, on `d-clutch-closing`'s first form:

| | from rest | at a shift |
|---|---|---|
| `default`, the reference's car; pressed | 0.82; 0.85 s | 0.25 to 0.31; 0.31 to 0.42 |
| `v8` | 2.62 | 0.29 to 0.35 |
| `diesel-marine-v12` (18 gears) | 0.11 | up to 0.23 |
| `flat-plane-v8-45` (dual clutch) | 0.29 | 0.20 to 0.44; fourth 0.92, fifth 0.95 |
| `bike-naked-twin` | 0.38 | 0.22 to 0.39 |
| `rotary-4`, pressed | 1.20 | 1.37, 1.72 |
| `rotary-4`, the reference's car | the whole 25 s | |
| `default`, pressed, a clutch of 300 N m | the whole 25 s | |
| `big-block-74` (automatic), `economy-four-15` (CVT): converters | 10.06; 24.91 | |

**D's law** (10:05 UTC, by reading; [d-clutch-closing.md](d-clutch-closing.md) is its page). A clutch slips, for a light, when it is APPLIED (the shift over, the pedal up, the paddles' robot whole) and the slip stays over some 5 rad/s; before that it is closing by design, and so a truck's long pull-away is told from a slip. The telemetry has no word for
"applied". So one value from D, in a window: `tel.car.clutchState` (0 open, 1 closing, 2 shut, 3 slipping), and the reference's car's `clutchSlip` with it. A light on 3 held for 0.3 s. On the overrun: lit. A bike's slipper: no, it has its lamp. A converter: no.
**Without that value** my rule is a guess: the slip reckoned from the DRIVEN WHEELS' speed (dark while `car.flags` bit 1 says a wheel spins; the reference's car gives neither), held for 1 s, a pull-away from rest not counted. The table shows why 0.5 s would light on a hard launch.
