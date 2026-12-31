# d-clutch-closing: a closing is on the estimate's capacity; the torque seen holds the clutch once it is shut (card D, 31 Dec)

**FILED for VER-E (its reader; it read v2), P, IE-C and the lead, by the lead's ruling of 06:28.** v2
(`d-clutch-hold-v2`) was landed to hold a shut clutch in top gear floored. It also closed every floored upshift of
every model-1 car on that capacity, unasked: in about half the time, at up to 1.5 times the torque. This patch takes
that back and keeps the hold.
- **Exactly what "as before v2" covers** (VER-E's point 5): a closing shut within some 0.8 s of its shift (every floored
  upshift of the dual clutches and the paddles measured here) is the same as before v2, to the bit. A longer one is
  quicker than before v2, by the guard's design: the rotary; the two-stage's 1-2 (2.53 s before v2, 0.94 on v2, 1.52
  now, VER-E's figures); a foot's shift to third at full throttle.

**The patch (THIRD FILING, 31 Dec 11:05, by the lead's ruling of 10:14 on VER-E's second medium):**
`docs/handoffs/patches/d-clutch-closing-v3.patch`, sha256
0e4e66fae0253d1cd844f39abdbb6daa20dc51231387b12bb9e11f53212258c2, commit 02f8f852.
- It goes over 1d41b0ad (sim 4426ef63, tests b22709b0) by plain `git am` (checked in a fresh worktree).
- It gives sim d872f13f, tests a36166a9. It changes `sim/vehicle/vehicle.fm`, `tests/sim/vehicle/ClutchHoldTest.cpp` and
  `tests/sim/vehicle/EngineTest.cpp`. No content, no entry added.
- **It replaces both earlier filings:** the first, `d-clutch-closing.patch` (4f703d30, b6bf806d, sim 45684c2d), and the
  second, `d-clutch-closing-v2.patch` (32d32ae3, 80292661, sim d8d468db). "The refile" below is the second.
- **VER-E's LOWs** go over it as a tests-only file, `d-clutch-closing-lows.patch` (its section, below).
- Where a figure below was read on an earlier filing and not again, it says so.

## The law

- **A closing** runs from an opening (a shift under way, the robot under 1, the pedal's engagement under 1) until the
  clutch is fully applied and the slip is under 3 rad/s. Through it the clutch has the estimate's capacity, 1.35 ×
  `peakTq`: the law before v2.
- **Once shut**, the capacity is brought up to v2's, 1.35 × max(estimate, torque seen), over 0.25 s. Stepped, the
  clutch's torque rose at up to 669 N m per ms at the lock.
- **The guard:** a closing still slipping 0.6 s after the clutch is fully applied (0.8 s from a paddle shift's
  opening; the paddles' clutch is whole again by 0.21 s) is brought up to the full over 0.5 s. Without it an engine past
  its estimate never locks (the rotary).
- **A shift puts the guard's seconds to nought** (the refile): any shift, by the paddles or by the lever (the gear
  changing), so a gear asked before the last closing was shut begins its own closing on the estimate.
- **A hand-set clutch** (`car.clutchTorque`) is its capacity throughout. The lock-up (`lockCap`), the bike and the
  reference's car (model 0) are untouched.

## The third filing: the launch helper on the full capacity (MEASURED, 31 Dec 10:36 to 10:42 UTC)

- **The medium (VER-E's, on the refile):** the launch helper (traction control on) took its clutch from `dryCap()` too.
  A launch is one long closing, so the helper was on the estimate; and with each shift starting the guard again, an
  engine past its estimate never shut its clutch. The rotary on drag slicks hung at its limiter from second to fifth.
- **The cure is VER-E's:** in `Vehicle::launch()` the clutch is sized on the full capacity (`fullCap()`: a hand-set
  clutch its own, else 1.35 x max(estimate, torque seen)), as on v2. The helper holds the launch to the tyres itself.
- **Its case,** by day: `rotary-twin-13`, tyre 6 (drag slicks), traction control on, floored on the paddles, up at 95 %
  of the redline; 0 to 100 km/h under a tenth over the time before v2 (8.18 s).

  | | before v2 | v2 | the refile | this filing |
  |---|---|---|---|---|
  | 0 to 100 km/h, my case | 7.44 s | 6.85 | **14.13** | 6.85 |
  | VER-E's own probe | 7.58 | 6.97 | 13.99 | 6.97 (its trial of the cure) |

  So with the helper on, this engine is quicker than before v2, as v2 was. The case does not hold the quicker side.
- **The roadster's helper case, looked at again:** on the refile it passed only because the guard came in. Now it passes
  with the guard taken out too (199.3 to 200.1 N m over six engines, against 189.7 on the estimate alone, which is red).
- **What it can move:** by reading, only a launch with traction control on (`launch()` returns at once without it). So
  the table of 43, the `[idle]` lines and FP's launches were not run again on this filing. The large diesel's two rows
  were: all 11 windows the same as without v2.

## The refile: VER-E's medium on the first filing (4f703d30), ruled in by the lead at 08:52

- **The medium:** the guard's seconds were carried into the next gear when it was asked before the last closing was
  shut. The rotary pressed every 0.8 to 1.4 s began a closing at up to 1.93 times the estimate (VER-E): v2's closing
  again. The two-stage at 1.38. Never on an engine that shuts within the guard.
- **The cure, VER-E's one condition, as it tried it:** a shift, or the gear changing, puts the seconds to nought. I
  added the gear's change so that a lever-and-pedal shift (which sets no `box.shifting`) does it too.
- **Its case**, red on 4f703d30: the rotary and the two-stage floored from first, up at 0.8, 1.0, 1.2 and 1.4 s apart.
  Over the first 0.3 s of each upshift, while the clutch passes anything, its capacity is the estimate's, to 0.5 N m;
  the last gear, held, shuts within 3 s.

  | | 4f703d30 | the refile |
  |---|---|---|
  | rotary-twin-13: off the estimate, at the most | 290.19 N m | 0.00 |
  | rotary: the last gear, held, shut after | 1.83 s | 2.36 s |
  | two-stage-cam-20: off the estimate | 80.37 N m | 0.00 |
  | two-stage: the last gear shut after | 1.19 s | 1.84 s |

- **Its price** (VER-E's): a slower chain on the rotary, the last gear 1.93 s for 1.36 by VER-E's own probe; 2.36 for
  1.83 by my case.
- **The lead's question: can a shift putting the seconds to nought leave a rotary that never locks?** Only while the
  shifts keep coming. Each one starts the guard again, and the guard needs the clutch fully applied and slipping for
  0.6 s (some 0.8 s from a paddle shift's press). Through a chain faster than that, an engine past its estimate slips
  in each gear as it did before v2: the revs run ahead of the road. The gear it is then held in locks once the guard
  has brought it up: 2.36 s after the last press on the rotary. There are five gears, so a chain of upshifts ends.
  A person who keeps tapping up and down faster than 0.8 s would meet the pre-v2 slip for as long as they do; I have
  not measured such a run.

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

## The proof, by the shift itself (N1's, measured on the first filing; n1-combo-bisect.md, "(B) the third column")

The refile does not touch a closing shut within the guard, and this one is shut in 0.021 s; not run again.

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

| at the patch (both filings, the same but one figure) | the six | flat-plane V8 4.5 | V12 6.5 |
|---|---|---|---|
| 1-2 / 2-3 / 3-4 closing | 0.215 / 0.379 / 0.434 s | 0.199 / 0.372 / 0.459 | 0.152 / 0.192 / 0.250 |
| the clutch's most | 553 / 554 / 555 N m | 464 / 466 / 468 | 670 / 671 / 672 |
| steepest rise | 71.5 / 76.6 / 104.5 N m per ms | 84.1 / 113.2 / 147.4 | 106.5 / 112.1 / 167.4 |
| against the twin | the same to the sample until shut, all nine | | |
| top gear, the most slip; the twin's | 0.0; 65.5 rad/s | 0.0; 81.3 (82.1 on the refile: the twin's climb through the gears restarts its guard at each shift) | 0.0; 54.8 |

**The guard** (the rotary-twin-13 by day): every floored upshift shut within 2.0 s, one past 0.8 s. Shut after 1.280,
1.506 and 1.610 s.

**A pull-away after a stop** (the six by day): floored 2 s in first (the torque seen over the estimate: 1.04 times it
at the pull-away), braked to a stop, 1.5 s standing in first, or put in neutral and back, then floored. Until the
clutch is fully applied its capacity is the estimate's, to 0.5 N m: 0.00 both ways.

**A quick chain of shifts** (the rotary and the two-stage by day): each closing begins on the estimate (above, the
refile's table).

**`engine.launch`'s closing line, restated:** third synchronised after 8.18 s and by 8.43 (it was "by 8.18"). On the
patch the six engines read 8.299 to 8.331 s, the estimate's own range; v2 read 8.000 to 8.064 s, now red. 8.43 is a
tenth past the base's latest; the margins are three to four times the six engines' whole spread (0.032 s).

**The breaks, each in a copy of the sim, read with TEE_CORE_SIM, all of `[clutch]` (08:59 UTC, on the refile):**

| the sim | the closing cases |
|---|---|
| v2 (4426ef63) | red: all nine shifts part from the twin 1 to 3 ms after the press (the 2-3s close in 0.150 to 0.230 s at 681 to 958 N m); the rotary's upshifts all shut by 0.739 s, none past the guard; the pull-away and the chain cases; engine.launch's line (8.000 to 8.064 s) |
| without v2 (c28f1300) | red: the shifts the same to the sample, but top gear slips 56 to 81 rad/s, the rotary never shuts, and the chain's last gear never shuts |
| the guard out (`return clutchCap;` in a closing) | red: the rotary never shuts, nor the chain's last gear. (On the refile the launch helper's roadster went red here too; on the third filing it does not) |
| the ramp stepped (`return full;` once shut) | red: the steepest rise 270 to 861 N m per ms |
| the trial (`probes/d-clutch-closing-trial.diff`) | red on the pull-away case: 27.01 N m off |
| the first filing (4f703d30) | red on the chain case alone: 290.19 and 80.37 N m off |
| the refile (32d32ae3) | red on the rotary's slicks launch alone |
| the helper on the estimate alone (`most = clutchCap`) | red on the slicks launch and the roadster |

- I swapped the two-stage cam out of the three builds. Its top-gear tell was a coin (1.8 rad/s against 5.2 on the
  estimate), and its closings run past the guard (1.5 s).

## The tier, alone (MEASURED, 31 Dec)

- **On the third filing, 02f8f852:** a full build, 0 warnings; lint exit 0. `ctest -LE nightly -j4`, nothing else on the
  machine, 10:42:38 to 11:00:32 UTC: **1102 passed, 2 failed, 0 skipped of 1104**, the same two. `vehicle.clutch`
  72.26 s alone, `vehicle.clutch.nightly` 113.43 s alone (limits 900).
- **On the refile, 80292661:** a full build, 0 warnings; `scripts/lint.sh` exit 0. `ctest -LE nightly -j4`, nothing else
  on the machine (the container fresh from a restart at 08:49), 09:00:09 to 09:16:40 UTC: **1102 passed, 2 failed, 0
  skipped of 1104.** The two are `host.sim.bakes` (`knockLimitCurrent`) and `ui.build`: the stale keys, as on v2's tier
  (any change under `sim/` turns both red until P's bake).
- On the first filing, b6bf806d, 07:03:15 to 07:19:33 UTC: the same, 1102 passed, 2 failed, 0 skipped of 1104.
- **Entries:** by day 1104, by night 270, as on 1d41b0ad: none added.

  | entry, on the refile | where it was read | time | limit |
  |---|---|---|---|
  | `vehicle.clutch` | in the tier, -j4 | 65.81 s (21.75 on v2) | 900 |
  | `vehicle.clutch` | by its ctest entry, alone | 64.25 s | 900 |
  | `vehicle.clutch.nightly` | by its ctest entry, alone, after the tier | 105.06 s | 900 |
  | `vehicle.engine` | in the tier, -j4 | 30.10 s | 900 |
  | `vehicle.launch` | in the tier, -j4 | 25.59 s | 900 |

- The by-day entry has grown by some 43 s, mostly the six's closing case (38.7 s); the chain case adds some 3 s. It is
  under two thirds of its limit with room on the slowest runner class; I have not run it there.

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
- **On the law, all 11 windows of each row are the same, to the digit, as without v2** (on the first filing, 07:20, and
  on the refile, 09:25 UTC). So the cut came with v2's
  faster shifts (the engine some 3 % faster at the lift, X's reading), not with the hold. The prediction is met.

## The table of 43 (the feel probe, 0-100, the 402 m, the spin by gear; MEASURED, 07:34 to 07:52 UTC, the refile 09:23 to 09:32)

**The refile against the first filing:** the same on 41 of the 43, in every figure. The two that differ:
- **rotary-twin-13: 0-100 in 9.10 s** (7.51 on the first filing; 11.45 without v2, 6.01 on v2); the 402 m 16.45 s
  (15.26). The probe shifts it at once on the revs, so it climbs to fifth by 5.3 s through a chain of quick shifts, each
  now slipping on the estimate, and locks in fifth. That is the refile's price, as VER-E named it.
- x025 (the two-stroke rotary finding): the same times; its top slip 0.863 for 0.866.

The first filing's table, against the sims without v2 and with it:

No prediction was written before this table. One content (1d41b0ad's), the default engine, three sims: without v2
(c28f1300) / v2 (4426ef63) / this law.

- **37 of the 43 run 0 to 100 in the same time as without v2, to the hundredth; 6 the same in every figure.**
- The moves over 0.5 %:

  | build | 0-100 s | 402 m s | spin s by gear that moved |
  |---|---|---|---|
  | rotary-twin-13 | 11.45 / 6.01 / **7.51** (the refile: 9.10) | 17.59 / 14.12 / 15.26 (16.45) | 2: 0.00 / 1.91 / 0.00 |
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
  **all pass both ways.** On the refile (09:23 to 09:58 UTC) every printed line is the first filing's. Of the 252 lines they print, 244 are the same.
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

## FP's launch, on the first filing (FP's measure, Linux, 08:49 UTC; passed on as FP gave it; FP runs it again on the refile)

- `engines/w16` pressed, floored from rest to 100 km/h (paddles, all wheels, Semi-slick): **3.31 s**, against 3.64 on v2.
  The reference's car is 3.31. FP's nightly case (the pressed car within a tenth of the reference's) is green again.
- The rotaries: rotary-4 3.88 s (3.65 on v2), rotary-3 3.87, ref-16-rotary-2 3.62.
- Over FP's 158 builds, pressed against the reference's car: 142 of 146 within a tenth. The only two quicker are rotaries,
  where the reference's own clutch slips. FP did not compare v2 and this patch build by build.

## VER-E's LOWs, held: a tests-only file after the refile (MEASURED, 31 Dec 10:05 to 10:30 UTC)

**The file, laid over the third filing:** `docs/handoffs/patches/d-clutch-closing-lows.patch`, sha256
d074bc44e9f82192ecf0b602cfb1490b8f564b1817ff545d3efedb0757c1af74, commit 2d676ba0. (It was f2e6984a, 3977b606, over the
refile; the two cases' text is the same, only its place in the file moves.)
- Tests only: `tests/sim/vehicle/ClutchHoldTest.cpp`. The sim stays d872f13f; tests a36166a9 go to ae16e98b. No entry
  added: both cases are in `vehicle.clutch`.
- The breaks below were read over the refile's sim. Both cases pass over the third filing's.
- **The cases:**
  - **The pedal and the lever:** the rotary as a manual, by the pedal and the lever. A quick 1-2 by the pedal leaves
    second applied and slipping (286.7 rad/s; the guard 0.30 of the way up). 0.75 s on, the pedal goes down and the
    lever goes into third. While the pedal comes up in third, the capacity is the estimate's: 0.00 N m off, 574 reads.
  - **The times:** the rotary's floored 1-2 on the paddles is applied 0.210 s after the press and shut 1.280 s after.
    It is 0.000 of the way up at 0.55 s applied, 0.501 at 0.85 s, and takes no step down at the lock (0.00 N m). The
    six's 1-2, shut in 0.215 s, is 0.500 of the way up 0.125 s after the shut and 1.000 at 0.30 s.
- **Each LOW red on its break, in a copy of the refile's sim:**

  | the break | red on |
  |---|---|
  | the pedal not an opening (`applied` without the engagement) | the pedal case: second already shut when the pedal went down (its precondition), then 185.91 N m off |
  | the lever's half out (`if (box.shifting)` alone) | the pedal case: third 57.32 N m off |
  | the guard from 0.8 s applied | the times: 0.101 of the way up at 0.85 s |
  | the guard's rise over 0.25 s | the times: 1.000 at 0.85 s |
  | the lock's ramp over 0.1 s | the times: 1.000 at 0.125 s after the shut |
  | the first filing's fall (the ramp started again at the shut) | the times: a step down of 190.30 N m at the lock |

- **The tier over the refile** (3977b606) alone, 10:09:55 to 10:27:15 UTC: **1102 passed, 2 failed, 0 skipped of 1104** (the stale
  keys: `host.sim.bakes`, `ui.build`). Lint exit 0, 0 warnings. `vehicle.clutch` 77.09 s alone (64.25 on the refile;
  limit 900); `vehicle.clutch.nightly` 113.50 s alone (limit 900).

## Still owed

- The lock-up's capacity (`lockCap`) on the same law: over the turbo window's stack, later.
- LOW 2 and 3 from v2's read (`forgetTorque()` out of `Vehicle::reset()`, a comment's place) go with the next `sim/`
  change, not this one, so that this patch is the closing alone.

## The click at the lift, triples 12 of 16 (N3's night on the round's tree; read and run by card D, 31 Dec 13:44 to 13:56 UTC)

The row: boost.model + fuel.model + car.model / turbo-six-mild / pull; 2.48 the night's bound, 4.43 with `d-clutch-closing-v3`, 1.66 without.

**The closing law does nothing at the lift; it moves the car's history, and the row's step depends on it.** MEASURED, sim 1d41b0ad
against 02f8f852, content of 1d41b0ad, kind 1:

- **Reproduced:** the lift reads 4.43 for 1.66 (dT 0), and 3 of the other 4 temperature copies are over 2.41 where none was.
- **The clutch is shut and has been for 1.8 s.** The shift into third at 8.5 s locks some 25 ms later than it did; the capacity is the
  full one again by 8.94 s; the lift is at 10.5. The slip is 0.000 rad/s through the lift, on both. The dual clutch opens nothing.
- **The proof:** the same sim with the closing law switched off from 0.8 s into third gear (the full capacity, as in 1d41b0ad) plays **the
  same to the bit to 10.99 s, at 24 of 24 shift timings,** the excess of 4.43 among them. (After 11.0 s the downshift is a closing, and
  differs, as it should.)
- **1d41b0ad has the same click at other timings.** Both upshifts moved together over plus and minus 0.3 s in 144 steps of 4.2 ms:

| the lift's excess | without the file | with it |
|---|---|---|
| over 2.41 | 34 of 144 | 43 of 144 |
| over 2.4772 (the night's bound for the row) | 31 | 39 |
| over 2.97 | 17 | 21 |
| median; mean; the largest | 1.61; 1.89; 3.75 | 1.82; 2.01; 4.49 |

  The timings are not independent draws (the figure runs in waves some tens of ms long, with the boost's swing at the lift), so 43 for
  34 is not shown to be a difference, nor shown not to be. At the script's own timing the two trees stand on different parts of the wave.
- **`main` has it too, MEASURED** (b8aa4a4a's `sim` and content, 15:13 to 15:16 UTC, the same 144 timings): over 2.4772 on 32, over 2.41 on 36,
  the largest 3.99, the median 1.67; at the script's own timing 1.23. So the owner's own build of this car clicks at a lift at some timings.
- **Each timing's figures:** `probes/d-lift-timings.txt` (without the file: 1d41b0ad's `sim`; with: 02f8f852's) and
  `probes/d-lift-timings-main.txt`.
- **The source is found by N3** (14:43 UTC, `n3-shard-2.md`): the wastegate, shut at the lift, pushed open by the turbine housing's pressure.
- **Why 40 copies do not see it (by reading):** a copy is a nudge in temperature, which hardly moves when the shift locks. 30 of 40 is the figure of one
  timing, not of the build.
- **What the step is:** one pressure front, 0 to 0.8 in two samples, some 40 ms after the throttle begins to shut; there in both trees.
  With `fuel.model` off it is there too (3.08 without the file, 3.14 with it, over 24 timings). I did not trace its source (N3 did, above); not the
  driveline by the above.
- **The other rows:** by reading, every row with `car.model` on that shifts has its history moved so. I have not run them.
- **Could VER-E's sets have seen it?** The 12 shifts and the launches compare the shift itself. A lift after one would show this only at an
  unlucky timing, and its twin without the file at another.
