# d-clutch-closing: a closing is on the estimate's capacity; the torque seen holds the clutch once it is shut (card D, 31 Dec)

**FILED for VER-E (its reader; it read v2), P, IE-C and the lead, by the lead's ruling of 06:28.** v2
(`d-clutch-hold-v2`) was landed to hold a shut clutch in top gear floored. It also closed every floored upshift of
every model-1 car on that capacity, unasked: in about half the time, at up to 1.5 times the torque. This patch takes
exactly that back and keeps the hold.

**The patch:** `docs/handoffs/patches/d-clutch-closing.patch`, sha256
4f703d307b776c1bdd2b72a3fd61766c973f55e43838d87eb524984b7e4532bb, commit b6bf806d.
- It goes over 1d41b0ad (sim 4426ef63, tests b22709b0) by plain `git am`.
- It gives sim 45684c2d, tests 318140ca. It changes `sim/vehicle/vehicle.fm`, `tests/sim/vehicle/ClutchHoldTest.cpp` and
  `tests/sim/vehicle/EngineTest.cpp`. No content, no entry added.
- Its sim part alone, for a third column: `docs/handoffs/probes/d-clutch-closing-b6bf806d-sim.diff` (N1 ran it).

## The law

- **A closing** runs from an opening (a shift under way, the robot under 1, the pedal's engagement under 1) until the
  clutch is fully applied and the slip is under 3 rad/s. Through it the clutch has the estimate's capacity, 1.35 ×
  `peakTq`: the law before v2.
- **Once shut**, the capacity is brought up to v2's, 1.35 × max(estimate, torque seen), over 0.25 s. Stepped, the
  clutch's torque rose at up to 669 N m per ms at the lock.
- **The guard:** a closing still slipping 0.6 s after the clutch is fully applied (0.8 s from a paddle shift's
  opening; the paddles' clutch is whole again by 0.21 s) is brought up to the full over 0.5 s. Without it an engine past
  its estimate never locks (the rotary).
- **A hand-set clutch** (`car.clutchTorque`) is its capacity throughout. The lock-up (`lockCap`), the bike and the
  reference's car (model 0) are untouched.

## What differs from the trial (`probes/d-clutch-closing-trial.diff`), each found by measuring

1. **The capacity fell at the lock on a guarded closing.** When a closing the guard had already brought up was shut,
   the trial's ramp started again from the estimate. The two-stage cam's 3-4: 260 to 210 N m with the clutch still
   slipping 8 rad/s. Now the ramp starts where the guard left it: 259, then 261 at the shut.
2. **A pull-away after a stop was on v2's capacity.** The trial counted the closing's seconds while standing in first
   with the robot open, and in neutral, where the slip is the crank's own speed, so a closing begun there never ended.
   The six after a stop, 1.5 s standing, then floored: 27.01 N m over its estimate (12.68 after 3 s). Now the seconds
   count only while the clutch is fully applied and slipping, and in neutral nothing is closing: 0.00 N m off, standing
   in first and by neutral.
- Neither touches a floored upshift shut inside the guard: there the law is the trial's, to the sample.

## The proof, by the shift itself (N1's, measured; n1-combo-bisect.md, "(B) the third column")

The flat-plane V8 3.9 as built, the 2-3 on the pull, medians of seven nudges, the window's tables:

| | before v2 | v2 (1d41b0ad) | this law |
|---|---|---|---|
| the shift (to slip under 2 %) | 0.021 s | 0.011 s | **0.021 s** |
| the shaft's most torque | 5056 N m | 5832 N m | **5059 N m** |

- The closing's largest sample step is 0.090; the treble is the window's (the bake's part, not the clutch's).
- **Not the judge's excess.** By VER-S's 40 seeded draws on one content, the flat-plane's 2-3 median is 2.34 without
  v2, 2.26 with it and 2.29 on the trial: the clutch has no share in that row's growth, which is P's tables. My own 21
  temperature nudges on one stream (+0.38 for v2) are struck as a figure.

## The cases (vehicle.clutch by day, vehicle.clutch.nightly), each red on its break

**The design** (the six by day; the flat-plane V8 4.5 and the V12 6.5 by night):
- The floored 1-2, 2-3 and 3-4 are the same, sample for sample, as a twin on the estimate until shut. The twin is
  forked at the closing's start: its own stated capacity is written to its `clutchCap`, which `dryCap()` then returns:
  the law before v2, to the bit.
- The clutch's steepest rise from the press to 0.3 s after the shut is under 250 N m per ms.
- Top gear floored from 1,500 rpm holds (under 5 rad/s), and the twin on the estimate slips (over 5).

| at the patch (b6bf806d) | the six | flat-plane V8 4.5 | V12 6.5 |
|---|---|---|---|
| 1-2 / 2-3 / 3-4 closing | 0.215 / 0.379 / 0.434 s | 0.199 / 0.372 / 0.459 | 0.152 / 0.192 / 0.250 |
| the clutch's most | 553 / 554 / 555 N m | 464 / 466 / 468 | 670 / 671 / 672 |
| steepest rise | 71.5 / 76.6 / 104.5 N m per ms | 84.1 / 113.2 / 147.4 | 106.5 / 112.1 / 167.4 |
| against the twin | the same to the sample until shut, all nine | | |
| top gear, the most slip; the twin's | 0.0; 65.5 rad/s | 0.0; 81.3 | 0.0; 54.8 |

**The guard** (the rotary-twin-13 by day): every floored upshift shut within 2.0 s, one past 0.8 s. Shut after 1.280,
1.506 and 1.610 s.

**A pull-away after a stop** (the six by day): floored 2 s in first (the torque seen over the estimate: 1.04 times it
at the pull-away), braked to a stop, 1.5 s standing in first, or put in neutral and back, then floored. Until the
clutch is fully applied its capacity is the estimate's, to 0.5 N m: 0.00 both ways.

**`engine.launch`'s closing line, restated:** third synchronised after 8.18 s and by 8.43 (it was "by 8.18"). On the
patch the six engines read 8.299 to 8.331 s, the estimate's own range; v2 read 8.000 to 8.064 s, now red. 8.43 is a
tenth past the base's latest; the margins are three to four times the six engines' whole spread (0.032 s).

**The breaks, each in a copy of the sim, read with TEE_CORE_SIM (07:00 UTC):**

| the sim | the closing cases |
|---|---|
| v2 (4426ef63) | red: all nine shifts part from the twin 1 to 3 ms after the press (the 2-3s close in 0.150 to 0.230 s at 681 to 958 N m); the rotary's upshifts all shut by 0.739 s, none past the guard |
| without v2 (c28f1300) | red: the shifts the same to the sample, but top gear slips 56 to 81 rad/s, and the rotary never shuts |
| the guard out (`return clutchCap;` in a closing) | red: the rotary never shuts; the rest green |
| the ramp stepped (`return full;` once shut) | red: the steepest rise 270 to 861 N m per ms |
| the trial (`probes/d-clutch-closing-trial.diff`) | red on the pull-away case: 27.01 N m off |

- I swapped the two-stage cam out of the three builds. Its top-gear tell was a coin (1.8 rad/s against 5.2 on the
  estimate), and its closings run past the guard (1.5 s).

## The tier, alone, on b6bf806d (MEASURED, 31 Dec)

- A full build, 0 warnings. `scripts/lint.sh`: exit 0.
- `ctest -LE nightly -j4`, nothing else on the machine, 07:03:15 to 07:19:33 UTC: **1102 passed, 2 failed, 0 skipped
  of 1104.** The two are `host.sim.bakes` (`knockLimitCurrent`) and `ui.build`: the stale keys, as on v2's tier (any
  change under `sim/` turns both red until P's bake).
- **Entries:** by day 1104, by night 270, as on 1d41b0ad: none added.

  | entry | where it was read | time | limit |
  |---|---|---|---|
  | `vehicle.clutch` | in the tier, -j4 | 65.64 s (21.75 on v2) | 900 |
  | `vehicle.clutch` | by its ctest entry, alone | 61.88 s | 900 |
  | `vehicle.clutch.nightly` | by its ctest entry, alone, after the tier | 112.60 s | 900 |
  | `vehicle.engine` | in the tier, -j4 | 31.29 s | 900 |
  | `vehicle.launch` | in the tier, -j4 | 27.30 s | 900 |

- The by-day entry has grown by some 40 s, the six's closing case (38.7 s). It is under two thirds of its limit with
  room on the slowest runner class; I have not run it there.

## The large diesel's overrun cut (N1's event; MEASURED, 07:20 UTC)

N1 found, on the large diesel's pull rows `engine.wallHeat+car.model+sound.model` and
`engine.wallHeat+exhaust.model+car.model`, a "cut" window from v2's commit on and at no point before it. X read it as
an overrun fuel cut after the lift, in third. **My prediction, written before the run:** the shifts go back to the
base's times and the cut goes with them.

- Each row's own windows (BOUNDPROOF_DT=0), tee-tests-combo built at 1d41b0ad, content 1d41b0ad:

  | first row | without v2 | v2 | this law |
  |---|---|---|---|
  | shift 1-2 | 1.35 at 6.499 s | 1.71 at 6.371 | 1.35 at 6.499 |
  | shift 2-3 (bound 2.31) | 1.47 at 8.594 | **2.62, over** (click-shift-cut) | 1.47 at 8.594 |
  | cut | none | 1.17 at 10.648 | none |

  The second row the same way: the cut 1.21 at 10.691 s on v2, none on the law; its 2-3 2.71 over on v2, 1.69 on the
  law.
- **On the law, all 11 windows of each row are the same, to the digit, as without v2.** So the cut came with v2's
  faster shifts (the engine some 3 % faster at the lift, X's reading), not with the hold. The prediction is met.

## The table of 43 (the feel probe, 0-100, the 402 m, the spin by gear; MEASURED, 07:34 to 07:52 UTC)

No prediction was written before this table. One content (1d41b0ad's), the default engine, three sims: without v2
(c28f1300) / v2 (4426ef63) / this law.

- **37 of the 43 run 0 to 100 in the same time as without v2, to the hundredth; 6 the same in every figure.**
- The moves over 0.5 %:

  | build | 0-100 s | 402 m s | spin s by gear that moved |
  |---|---|---|---|
  | rotary-twin-13 | 11.45 / 6.01 / **7.51** | 17.59 / 14.12 / 15.26 | 2: 0.00 / 1.91 / 0.00 |
  | four-cam-v8-50 | 7.88 / 8.32 / **8.29** (+5.2 %) | 15.64 / 15.93 / 15.86 | 4: 6.54 / 4.91 / 4.95; 5: 2.24 / 4.79 / 4.67 |
  | two-stage-cam-20 | 6.86 / 6.84 / 6.73 (−1.9 %) | 14.98 / 14.97 / 14.94 | 1: 4.50 / 4.30 / 4.51 |
  | straight-six-32-high-rev | 7.78 / 7.66 / 7.71 (−0.9 %) | 15.47 / 15.34 / 15.38 | 3: 0.13 / 2.42 / 0.13 |
  | hot-hatch-16-16v | 8.33 / 8.04 / 8.27 (−0.7 %) | 16.18 / 16.13 / 16.17 | 1: 1.15 / 1.98 / 1.15 |
  | three-cylinder-10-turbo | 9.53 / 9.37 / 9.47 (−0.6 %) | 17.21 / 17.12 / 17.18 | |

- **The rotary:** without v2 its clutch slipped for good in top (400 rad/s). On the law it locks once the guard has
  brought it up, so it is quicker than without v2 and slower than on v2.
- **The four-cam V8:** its +5 % is its tyres spinning in fourth and fifth on the held capacity, as on v2
  (d-clutch-hold.md traced it).
- **v2's extra spin in a gear is gone:** `v8-vehicle`'s third 5.62 to 0.10 s (as without v2), the V10's first 2.83 to
  0.00, the roadster's first 1.57 to 0.00. Their 0-100 is back to the digit.
- The probe's "top slip" on the rotary reads 0.853 on the law (0.0 on v2): its window is 20 to 30 s after the latest
  new gear, and I expect it takes in a guarded upshift's slip, as on the four-cam (d-clutch-hold.md). NOT TRACED.

## F14's rows, and P's question at a start (MEASURED, 07:21 to 07:54 UTC)

- **Every `[idle]` case in tee-tests-core** (27, H2's F14 among them, nightly ones included), on v2's sim and on the law:
  **all pass both ways.** Of the 252 lines they print, 244 are the same.
- The 8 that differ are the "braked from 50 to 60 km/h" rows (the V10, the V12, "Try first"). They drive to speed
  through closings first; the least rpm at the stop moves by 1 to 3. Every row in neutral or at a stand (the cold and
  warm starts, the race cam put in at a stand, another engine opened, the fault, the clutch let up in first just after
  a start) is the same, to the digit.
- **P's question: a clutch shut in neutral at a start, the old capacity or the new?** The new: nothing is closing in
  neutral, so the capacity is 1.35 × max(estimate, torque seen). At idle that is the estimate itself on "Try first",
  the six and the rotary (401.2, 553.1, 210.4 N m). On the two-stage it is 216 against 206.
  - **It carries nothing:** with no gear in, no clutch torque is passed.
  - When first is asked, a fresh closing begins with its seconds at 0, on the estimate.
  - So F14's rows do not move: measured, above.

## FP's launch, on this patch (FP's measure, Linux, 08:49 UTC; passed on as FP gave it)

- `engines/w16` pressed, floored from rest to 100 km/h (paddles, all wheels, Semi-slick): **3.31 s**, against 3.64 on v2.
  The reference's car is 3.31. FP's nightly case (the pressed car within a tenth of the reference's) is green again.
- The rotaries: rotary-4 3.88 s (3.65 on v2), rotary-3 3.87, ref-16-rotary-2 3.62.
- Over FP's 158 builds, pressed against the reference's car: 142 of 146 within a tenth. The only two quicker are rotaries,
  where the reference's own clutch slips. FP did not compare v2 and this patch build by build.

## Still owed

- The lock-up's capacity (`lockCap`) on the same law: over the turbo window's stack, later.
- LOW 2 and 3 from v2's read (`forgetTorque()` out of `Vehicle::reset()`, a comment's place) go with the next `sim/`
  change, not this one, so that this patch is the closing alone.
