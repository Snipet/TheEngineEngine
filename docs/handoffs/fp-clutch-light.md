# A clutch-slip indicator: the proposal (FP, 31 Dec; the owner's words: "And I do want a clutch slip indicator.")

**BUILT, 31 Dec: `docs/handoffs/patches/fp-clutch-light-v2.patch`**, sha256 c571a4d1917350887ba211e40db7faecb6576d3b53ae609381519aa6f94c2096, commit 4ece383, over the round with `d-clutch-closing-v3`, `d-clutch-closing-lows` and **`d-clutch-state-tel-v2`** (e05d7a33), which it needs. VER-E: GO. It waits for the owner's eyes; the tier and `asan` run on D's v4.

**When it lights, before and after D's v2** (VER-E's finding: the first form called an ordinary shift's closing a slip). MEASURED, Linux, 20 s flat out from rest, up a gear at 95 % of the redline, then at 99 %; seconds of state 3:

| | D's first form | D's v2 |
|---|---|---|
| `archetypes/hot-hatch-16-16v` | 3.06, 2.92: some 1 s at each of three shifts | 0.00, 0.00 |
| `archetypes/twin-cam-roadster-18` | 2.42, 2.29: some 0.8 s at each | 0.00, 0.00 |
| `default` | 0.00, 0.00 | 0.00, 0.00 |
| `v8` (4 tonnes: 2 shifts in 20 s) | 0.00, 0.00 | 0.00, 0.00 |
| `engines/rotary-4` | 17.05, 17.05 | 16.86, 16.86 |
| `parts/engines/rotary-twin-13` | 14.51, 14.34 | 14.31, 13.77 |

**That table is of COLD engines, and the application starts warm** (VER-E, whose GO is on v2). The same drive cold and WARM (`warmEngine()` written before the start), shifts at 95 %, on D's v2, MEASURED, Linux, 12:35 UTC:

| | cold | warm |
|---|---|---|
| `v8` | 0.00 | **1.52**, in first from 3.83 to 5.35 s, up to 690 rpm: a true slip, its torque's peak 682 N m on a clutch of 640 |
| `default`, hot hatch, roadster, the automatic big block, `engines/w16`, `archetypes/v12-65` (vehicle model) | 0.00 each | 0.00 each |
| `engines/rotary-4` | 16.86 | 16.45 |

The V12 6.5 on the reference's car slips 12.1 of 20 s by VER-E and D's v2 does not say it: D's v4 does; it joins the table and the case then. The runs of 11:49 and 12:17 were stopped by me, their base being replaced: the one that counts runs on v4.

The first filing of this patch (9cac741a) had a case too kind to see it: it shifted at 90 %, on the default and `v8` alone; and its "converter" was a part's build standing in first on another car. The case now shifts at 95 % on the default, the hot hatch and the roadster, and drives the big block's automatic by its lever, each past 80 km/h; over D's first form it is red on the hatch (2.09 s) and the roadster (1.69).

- `ui/app/Cockpit.{h,cpp}` (`RpmBar::setSlip`), `ui/app/AppFrame.cpp` (the one place that asks: `car.clutchState` 3, then `car.clutchSlip` in rpm). No timer of its own: the 0.3 s is the simulator's.
- **The words** after the scale's unit: "CLUTCH SLIPS 4213 RPM", "CLUTCH SLIPS" or "CLUTCH" by the room; LIMITER or SHIFT goes under the digits where they leave it none, as it did. A truck's bar in the smallest windows has room for one: the words take the unit's place while the slip lasts. A screen reader hears "the clutch slips 4213 rpm".
- **On the overrun** the hatching runs from the engine's needle up to the road's speed.
- **MEASURED, Linux, over D's v2** (`build.car.slip`): `engines/rotary-4` shows it 4.76 s of 8, 5,538 rpm at most, its lower end within 0.9 % of the road's speed in that gear; in 10 s through two shifts the default, the hot hatch, the roadster and the automatic big block show 0.00 s, though they slip 1,686, 3,003, 2,449 and 1,529 rpm at most on the way.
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
