# The integrator's list in the burst of 10 Dec (D; from 22:29 UTC by `date -u`)

The lead's list of 22:31, in its order. Each item is a page section here and, where built, a patch file over item 15's
ten (`docs/handoffs/patches/d-item15-stage1.patch`, sha256 00ec13bc..., tree 779c2716). Scratch trees only. Nothing
under sim/, host/ or tools/ is pushed.

## 1. X-045 as a patch file: a stopped engine whose switches ask for another exhaust builds it at once

**The patch:** `docs/handoffs/patches/d-x045.patch`, two commits over the ten, 128 lines, sha256
823fa06c5ffc3828b7d4385e25c8a84e333fdd1c9a7f0346ccd38edab9d2a8da.
- `git am` after the ten on 3605efe7 gives tree 28a96eaa3640c4ad968fc6771580955e9ad982f3, my scratch tree's.
- Lint rule 12 is ok on it.

**Commit 1 (tests/sim/combo; X's file, for X's read): X's restated case, as the lead ordered on 29 Nov: first, red on
the tip.** I wrote it because X is on X-081 tonight; it is X's to read and to own.
- `DecisionsTest.cpp`'s stopped-switch case ("decisions: each switch written while stopped reaches the engine
  initialised over the build: every field before the key", `[fast][fast-1]`) counted the model-0 exhaust's pipes as
  apart.
- Each route's snapshot now carries what the engine has in use (`KeySnaps::use`, FieldDiff.h's `readInUse`). A field
  that FieldDiff.h's `inertKind` names "the model-0 exhaust's pipes" is set aside, but only when both routes run the
  builder (`exh.model` 1 on both).
- X-045's two Known.h records (`boost.model` and `exhaust.model`, keyfields-exhaust on the default block) leave.
- **Measured on the ten** (`TEE_SIM_DIR` to a frozen copy):
  - Red on keyfields-exhaust for boost.model and exhaust.model: 1256 and 1258 fields apart, the first `tel.exhaust.model
    0 against 1`.
  - Here the late route's `exh.model` is 0, so nothing is set aside, as it should not be.
  - Every other switch: 0 fields apart.

**Commit 2 (sim/engine.fm): the line.** `dialsMoved()` adds `|| exh.wanted() != exh.model`, after commit 9's pressure
term, with its comment ("built at the load, the lead's ruling of 10 Dec").
- **Measured:** the same case is green on every switch, with 0 fields apart. `boost.model` and `exhaust.model` name 1399
  fields each (the inert pipes among them).
- Predicted both ways before the runs (22:30 UTC). Both held.

**The null** (`[.simhash]` with `TEE_SIMHASH_PARTS=1`: all 306 builds, 167 + 139 `parts/`; the ten against the ten
plus this patch, frozen copies `/home/user/n15/all2` and `x45n`, one binary; both runs passed, 22:37 UTC):
- **The prediction (written first): wrong.** I predicted exactly the ten builds the ruling names would move, and 296 would
  stay identical. **Measured: 16 moved, 290 identical.**
- The 16 are the ten the ruling names:
  - the eight `exhausts/*` presets (dual-x-resonated-valved, four-4-2-1, glasspack-straight-through, log-manifold,
    reference-topology, straight-pipes, v8-180-degree, zoomies);
  - `combo/findings/x038-boost-tiny-primary` and `-tailpipe`.
- Plus six `parts/exhausts/*` part builds: h-pipe-dual, long-tube-x-pipe, open-race, sport-cat-back, stock-quiet and
  truck-stack.
- **Why my prediction missed them:** the 29 Nov measure ran the 167 set without `parts/`. These six are exhaust-only part
  builds, so each one's own exhaust asks for the builder from the load, the same way as the eight presets.
  - That is the line's intended reach, by my read; it is not measured here.
  - I'd name them with the ten in the ruling's list, for the lead to rule.

**Still to do in the window, by the lead's ruling of 21:01:**
- the ten builds' `[.simhash]` rows named as moved by the ruling;
- the exhaust package's tier on the line: **done, 23:03 UTC.** `tee-tests-exhaust` reads the sim from its checkout at
  run time (Rig.h:32, `TEE_SOURCE_DIR`). In my scratch tree I ran it on the ten + X-045 (x045-ten, 2fd2becf), then on the
  ten (item15-all2). **Both: all tests passed, 16268 assertions in 43 test cases.** The prediction (written 22:59: both
  pass with the same counts) held. The tier asserts nothing that the build-at-load moves;
- one `tee-fuzz` run of each x038 finding, for the 10 mm floor (X's tool): **done, 23:06 UTC.**
  - The run: `tee-fuzz --build content/builds/combo/findings/x038-boost-tiny-{primary,tailpipe}.json --seed 298 --seconds 10`,
    `TEE_SIM_DIR` to the frozen copies. tee-fuzz plays through `tee::test::Scenario`, which reads it
    (host/test/Scenario.cpp:51).
  - **On ten + X-045: both "seed 298: ok"** (1.27 and 1.15 x real time). On the ten alone: both ok as well.
  - The prediction (written 23:05: clean on both) held. The floor holds them with the builder built at the load, so
    X-038 stays retired;
- left: the ten builds' `[.simhash]` rows named in the window's null as "moved by X-045, by ruling". The sixteen
  are named above.

## 2. X-058: an automatic put into D at rest (v6-35-twin-turbo-pickup, the start window, 1 of 17)

**Reproduced on today's tree in the judge's own measure** (`BOUNDPROOF="corpus v6-35-twin-turbo-pickup pull"
BOUNDPROOF_DT=0.15`, `[.boundproof]`, 22:32 UTC):
- `window | +0.15 | start | 4.06 | 3.043 | over | 2.83 | event | click`.
- Every other window of that copy is under.
- 27 Nov's figure was 3.57 against 3.22, under the judge of that day.

**Read block by block** (hidden probe `[.x058]`, 10.7 ms blocks from 2.95 s, at dT 0 and +0.15 K; the lever to D at
3.0 s):
- From 3.019 s the box hands neutral to first: `begin(1)` in gearbox.fm's lever branch (`k = 1` when `gear <= 0`),
  `aTo` on a smoothstep over 2.5 x shiftTime.
- The converter's turbine is slowed from 92 to 72 rad/s by 3.061 s, and the output starts to turn: about 1 rad/s at the
  wheels, the car creeping.
- **In the block starting 3.051 s the shafts' twist crosses the driveline's play** (0.0084 → 0.0175 rad; the play,
  `lash`, is 0.009). `Vehicle::open` goes from 1 to 0.
- So `vehicle.fm:909-916` calls `snd.strike(wo - wc)`, and `sound.fm:126-128`, `VehSound::strike`, adds
  `kStrike x min(|dw|, 8)` to the next clunk: "the driveline's play closing (the shafts' thud at 140 Hz and the
  gearbox case's ring at 1350 Hz)".
- The sound's largest step between samples jumps in the next block (it ends at 3.061 s): 0.0017 at dT 0 and 0.0014 at
  +0.15 K, at sample 20 of the block in both, against 0.0001-0.0005 in every block before and after.
- The engine's speed and torque don't step there: 892 rpm, a few N m, falling smoothly as the converter loads it.

**The cause: the driveline's engagement clunk, the play closing as first takes up the car at rest.** It is struck as hard
as the play closes (`wo - wc` at that sample), and that varies with each copy's draw. That is why it reads over in 1 of
17. It's a modelled, deliberate sound: a real automatic thuds when D takes up the driveline.

**Why the judge reads it as a click over:** the reference for this case is car.model 0, the reference's car, with the
lever put back in N (the lead's ruling of 27 Nov). That car never engages, so its start window has no clunk, and the
case's clunk is judged against a window with nothing in it.

**The design, for the lead's ruling (no code):**
- **(a) The judge (X's): name the engagement as its own event.**
  - The lever into gear at rest becomes an event, `engage` or `lever`, like a shift.
  - The ruled fallback for a name the reference lacks, "(c) the RUN makes it: against the reference's worst window over
    any of its events", then judges it, as the run's own shifts are judged today.
  - I'd take this: the event is real, the reference can't have it, and the rule for that case already exists.
- **(b) The sim (car.model 1's, vehicle.fm / sound.fm): soften the engagement's take-up.** A real automatic's forward
  clutch is applied through an accumulator, so the take-up is slower and the thud softer.
  - It would change every automatic's start and the creep, a bake of its own, and has no source in hand.
  - Not proposed without one.
- **Not** a Known.h record: it's in no case's path today (27 Nov). With (a) it would be judged rather than held.

## 3. X-070, X-071, X-073 (my list's families): the 17-nudge spread, each against its own build with no switch

**The measure:** `scripts/combo-spread.sh` on 3605efe7's frozen sim (`/home/user/n15/old/sim`), both sides the same
tree, so each row is read once. Each red row and its control (`none`, the same build, scenario and event). 22:37-22:42
UTC. The count compares the row to its control with Fisher's exact test (two-sided, by hand from the table's counts).

| row | nominal | over of 17 | median | bound |
|---|---|---|---|---|
| X-070 `intake.model+exhaust.model+ecu.model` turbo-six pull, start | 1.58 | 1 | 1.58 | 2.67 |
| control `none`, the same | 1.68 | 0 | 1.64 | 2.67 |
| X-071 `boost.model+exhaust.model+sound.model` turbo-six-mild pull, the rest | 1.60 | 0 | 1.67 | 2.77 |
| control `none`, the same | 1.66 | 0 | 1.71 | 2.77 |
| X-073 `engine.custom+engine.wallHeat+fuel.model` turbo-v8-dual pull, shift 2-3 | **3.17 (over)** | **2** | 2.12 | 2.58 |
| control `none`, the same | 1.78 | 0 | 1.88 | 2.58 |

- **X-070: noise, by this measure.**
  - 1 over of 17 against the control's 0 (p = 1.0).
  - The median is under the control's (1.58 against 1.64) and at 59 % of the bound.
- **X-071: noise, by this measure.**
  - 0 over of 17, so the soak's red draw doesn't come back in 17.
  - The median is under the control's.
- **X-073: a sometimes row, not noise. Its cause is not read tonight.**
  - The nominal draw is over (3.17 against 2.58), and 2 of 17 are over against the control's 0. 2 against 0 of 17 is
    p = 0.49, not a difference by Fisher's test.
  - The median is 0.24 above the control's, which is 9.3 % of the bound, just under the script's 10 % for "moved".
  - So the combination sits closer to the bound at the 2-3 shift than the plain build does.
- **X-073, read further (22:52 UTC):** `[.boundproof]` at the nominal draw on 3605efe7, then a hidden run-only probe
  (`[.x073]`). The probe runs the pull through the combo harness with the combination on and with none. It prints each
  10.7 ms block from 8.40 to 8.80 s with `largestStep` of the left channel.
  - **The combination's worst window is at 8.581 s.** The 2-3 press is at 8.5 s. The reference ECU's shift cut
    (`engine.flags` 2) runs over the blocks 8.507-8.549, and the gear goes in at 8.549. **The worst window is the first
    firings after the cut ends:**
    - blocks 8.571 and 8.581;
    - `largestStep` 5.52 and **7.47**, against 3.5-5.2 in the blocks of steady second before the cut;
    - the engine at 555 → 611 rad/s, the torque at 328 → 403 N m.
    - So it is a `click-shift-cut`: the re-firing after a shift cut, the same kind as X-030's.
  - **With no switch (the control), the same re-firing is at 8.571** (`largestStep` 6.79). The control's worst in the
    2-3 window is later: 8.66 at 8.635 s. That comes right after the engine touches the reference's limiter at 8.613
    (`engine.flags` 3), and the judge reads it at 8.644, excess 1.78, under.
  - **The combination differs in two ways:**
    - its second gear pulls 8 % less torque (about 760 against 830 N m before the cut), so its engine stays off the
      limiter through the shift (686 rad/s at most);
    - its re-firing step is the larger (7.47 against 6.79).
    - By the judge's excess that is 3.17 against the control's 1.78. The excess isn't the raw step: the control's raw
      8.66 reads 1.78. So which part of the run the excess weighs is the judge's, and not read here.
  - **Each switch alone** (`[.x073one]`, the same probe, 22:51 UTC). Prediction written first: fuel.model alone gives
    the louder re-firing, and engine.custom alone keeps the engine off the limiter. **Half wrong:**

    | alone | torque at 8.45 s | step at 8.571 / 8.581 | worst in 8.40-8.80 | limiter blocks |
    |---|---|---|---|---|
    | engine.custom | 804 N m | 4.98 / 4.10 | 6.38 at 8.507 | 0 |
    | engine.wallHeat | 832 N m | 5.39 / 3.81 | 10.23 at 8.645 | 1 |
    | fuel.model | 795 N m | 5.18 / 3.48 | 5.34 at 8.517 | 0 |

    - **No switch alone makes the 7.47 at 8.581.** Each gives 3.5-4.1 there. So the loud re-firing is the three
      together: an interaction, or the cut's end falling at a different phase among the firings. The harness already
      sweeps that phase (`shiftPhase`) for this reason.
    - The 2 of 17 and the median's +9 % fit a phase-dependent re-firing better than a steady fault.
    - engine.custom and fuel.model each alone take some 4 % of the torque and keep the engine off the limiter, which
      bears out the second half of my prediction.
    - wallHeat alone touches the limiter, as the control does (10.23 at 8.645: the limiter touch, judged as part of the
      shift window).
  - **My word for X-073: a sometimes row whose event is the shift cut's re-firing (click-shift-cut).** Its cause in the
    sim is not found. The next step is the phase sweep (`shiftPhase` over a firing interval) on the combination against
    the control. Not run tonight.
  - The probes were run-only and are reverted. They are not kept.

## 4. The flip of intake.model on the turbo six, while running (under X-053, 6 against 0)

**In the judge's own measure** (`[.flipproof]`, index 3, turbo-six; the switch on at 5.0 s, off at 6.5, on at 8.0):
- The first flip on (5.0 s) is the highest: 2.64 over 2.33 at the nominal draw, 2.27 at +0.15 K, 2.06 at -0.15 K.
- The second flip on (8.0 s): 1.52, 2.32 and 1.42.
- The flips off are lower than both.

**Read block by block** (hidden probe `[.x053flip]`, Bench on combo/turbo-six, the same switch writes, 10.7 ms blocks;
run-only, not pushed):

| t (s) | cutG | plenum (Pa) | rpm | torque (N m) | largest sound step |
|---|---|---|---|---|---|
| 4.960-5.003 | 1.000 | 189494 → 186046 | 3629-3637 | 562 → 550 | 0.15-0.20 |
| 5.013 | 0.056 | **161522** | 3469 | 525 | 0.12 |
| 5.024 | 0.190 | 184167 | **3302** | 494 | 0.03 |
| 5.035-5.088 | 0.32 → 0.99 | 186 → 181 k | 3465 → **3950** | 498 → 515 | 0.24, **0.42, 0.53**, 0.32, 0.24 |

- At the second flip on (8.0 s) the same shape is smaller: the plenum goes 152546 → 134175 Pa, and the fade-up's steps are
  0.29-0.35.
- The driveline reads steady through it: `car.m1.engage` 1 and the same gear field in every block, the car at 13.0-13.9 m/s. `intk.pEnds`
  stays 101325 Pa (model 0 doesn't use it).

**What switching does today (read):**
1. `holdModel` (engine.fm:1747-1764) holds the written model, puts the field back, and asks for the fade (`cutWant |= 1`).
2. The output fades out over 6 ms. At the fade's quiet, `configure()` runs (engine.fm:1498-1505). The engine runs on
   under it.
3. Running, `configure()` keeps the plenum, the throttle, the controllers and the heat. But it does reset some state:
   - Each cylinder's charge: one with its exhaust open is set to 101325 Pa, the others to the plenum (engine.fm:467-478).
   - The exhaust's pipes (`exh.clear()`).
   - The intake's runners, airbox state and `pEnds` (`intk.clear()`, intake/intake.fm:120-138).
4. The output then fades back over 80 ms (`cutUp` at 0.08 s, "a new engine fills its pipes").

**The cause, as far as measured:**
- The step is the configure's reset under boost. The plenum drops 24.5 kPa in one block and the engine loses 330 rpm.
- Then the fade-up, 80 ms long, plays the engine as it races back to 3950 rpm, past where it was. So the sound's steps
  in the fade-up are 2-3 times the steady pull's.
- The first flip is louder only because it comes at more boost (186 kPa against 152). The dip is about the same share
  both times: 13 % and 12 %.
- **Not separated:** which reset draws the plenum down. It could be the cylinders' reset charges, the pipes at rest under
  the turbine, or the runners refilling. A probe that skips one reset at a time would tell; it is not run.

**What it should do (design, no code; for the lead's ruling):**
- **(a) I'd take this. A switch that changes neither the layout nor the size takes its section's own path, without a
  `configure()`.**
  - The intake already has one path for 0 → 1: intake/intake.fm:145-153, "a model asked between configures ... taken
    here". It keeps the runners, the cylinders and the pipes.
  - 1 → 0 needs the same: a few lines in `intk.control`.
  - `holdModel` for section 1 would then ask for the view's short fade (`cutWant |= 2`, 12 ms) instead of the configure.
  - It would be measured by this probe and the `[.flipproof]` row.
  - The same question stands for the other sections' flips (X-053's other rows). Each needs its own read: an exhaust
    switch rebuilds pipes, so it does need its configure.
- **(b)** Keep the configure, but don't reset the cylinders and pipes when the layout and the size are unchanged.
  - This is broader. It touches every switch's flip and the stopped route's null.
- Either way, the flip rows of every sim build would move. That needs a `[.simhash]` null over the flips, and the 6
  against 0 recounted.
- **Not** a judge change. The dip is real in the sim's output, not an artefact of the measure.
