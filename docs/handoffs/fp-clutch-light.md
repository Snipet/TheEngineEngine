# A clutch-slip indicator: the proposal (FP, 31 Dec; the owner's words: "And I do want a clutch slip indicator.")

**BUILT, 31 Dec, two files, over the round with `d-clutch-closing-v3`, `d-clutch-closing-lows` and `d-clutch-state-tel-v4` (b9163b47), which they need:**

1. `docs/handoffs/patches/fp-clutch-light-v2.patch`, sha256 c571a4d1917350887ba211e40db7faecb6576d3b53ae609381519aa6f94c2096 (applies as filed; VER-E: GO).
2. `docs/handoffs/patches/fp-clutch-light-warm-v2.patch`, sha256 1147e98e0f15b936abf53cdea8533d97891ee8054c516ebe270b15a106f94ce5, commit 31d835a6: tests only.

It waits for the owner's word. MEASURED, Linux, on both, 31 Dec, 13:31 to 14:04 UTC: the tier passed 1144, failed 1, skipped 0 of 1145 (`host.sim.bakes`: the shipped keys, stale until the window's bake); `asan` passed 504, failed 0, skipped 0 of 504. That run had the second file's first form, with `build.car.slip` inside `ui.build.car` (60.5 s of its 90 beside the other tests, 32.5 before). By the lead's word it has an entry of its own now, `ui.build.car.slip` (21.5 s beside two others, `ui.build.car` 33.8): one line of `tests/ui/CMakeLists.txt`, 1146 entries; the nine entries it touches or neighbours run again, 9 of 9.

**What a person sees** (MEASURED, Linux, D's v4, 20 s flat out from rest, up a gear at 95 % of the redline; warm, as the application starts an engine, is the one that counts):

| | warm | cold |
|---|---|---|
| `default`, the hot hatch, the roadster, the automatic big block, `engines/w16`, the air-cooled flat six on the reference's car, the V12 6.5 on its own (vehicle) model | 0.00 s each | 0.00 each |
| `v8` | 1.52, in first from 3.83 to 5.35 s, up to 690 rpm: its torque's peak is 682 N m on a clutch of 640 | 0.00 |
| the V12 6.5 on the reference's car | 4.92: 0.13, 1.25 and 3.54 s after its shifts into third, fourth and fifth, up to 715 rpm | 0.35 |
| `engines/rotary-4` | 16.45 | 16.86 |
| `parts/engines/rotary-twin-13` | 14.26 | 14.31 |

D's first form lit at every ordinary shift near the redline (hot hatch 3.06 s in the twenty, roadster 2.42: VER-E's finding), and my first case was too kind to see it: shifts at 90 %, the default and a cold V8 alone, and a "converter" that was none. Now `build.car.slip` (12.6 s) is warm and holds the rotary, the V8's slip in first, and the default, hatch, roadster and automatic dark: red over D's first form, and cold. `build.carnightly.slip` holds the V12: red over D's second, and cold.

- `ui/app/Cockpit.{h,cpp}` (`RpmBar::setSlip`), `ui/app/AppFrame.cpp` (the one place that asks: `car.clutchState` 3, then `car.clutchSlip` in rpm). No timer of its own: the 0.3 s is the simulator's.
- **The words** after the scale's unit: "CLUTCH SLIPS 4213 RPM", "CLUTCH SLIPS" or "CLUTCH" by the room; LIMITER or SHIFT goes under the digits where they leave it none, as it did. A truck's bar in the smallest windows has room for one: the words take the unit's place while the slip lasts. A screen reader hears "the clutch slips 4213 rpm".
- **On the overrun** the hatching runs from the engine's needle up to the road's speed.
- **Cases:** `over.clutch` (16 windows, car and truck, three redlines, with LIMITER and with SHIFT), `build.car.slip`, `build.carnightly.slip`. Broken and red: the state not asked; asked for more than 0; nothing wired; rad/s; the other sign; the overrun left out; the number always, and never; the unit never giving way, and always; LIMITER judged by the unit alone; no hatching; drawn from 0; the bar not drawn again when the slip alone moves.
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
