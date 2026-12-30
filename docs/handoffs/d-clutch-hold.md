# d-clutch-hold: a dry clutch holds the engine it is fitted to (card D, 30 Dec)

**FILED for VER2: law (ii), the lead's rulings of 11:01, 11:18 and 13:28.** `docs/handoffs/patches/d-clutch-hold.patch`
(sha256 5a973761e4c58246be9afe0e370af13fd2025bef2e7e6bd22bb36431e20fd52f) is commit 25fb7e5e over the guard stack
(e97ac65b + s1-guard-bounds + p-guard-bounds-bake, f2ce0d51); its sim tree is da705d1. It replaces the NOT-FILED
patch of the first law (3b665b7, the most of 16-sample means), which is withdrawn.

**Refiles:**
- 4b2aee1e (13:23): third's closing line.
- 289e219e (14:24): crossed VER2's verdict of 13:28. It is not to be read.
- This sum, on that verdict and the lead's ruling of 13:28:
  - `engine.launch` on a Bench over six seeds, its budget printed and not held;
  - each bound set midway between seeds' spreads;
  - a true two-stroke;
  - the torque seen put back when the engine is remade (`sim/`, one line in `Engine::configure` and a helper; the
    sim tree moves e2e0318 → da705d1, and VER2's GO on the law was for e2e0318).

**Two builds the mend saves:** `rotary-twin-13`, whose clutch slipped for good flat out in top (400.6 rad/s), and the
`v12-65`, whose clutch slipped for good in seventh on the base tree (70.8 rad/s). Both are 0.000 now.

**Its base:**

- **The round's head, 2ad8e81:** it goes in plainly. The round moved no `sim/` and no `tests/sim/vehicle/` against
  f2ce0d51. Plain `git am` (no three-way) gives sim da705d1, the same as over f2ce0d51.
- **The tables' window:** it touches `sim/engine.fm` and `sim/vehicle/vehicle.fm`, as do `d-neutral-paddle`
  (6e1060fe: gearbox.fm, vehicle.fm) and `d-car-speed` (car.fm, engine.fm). In every order tried (neutral, car,
  clutch; clutch, neutral, car; car, clutch, neutral) the three apply plainly on 2ad8e81 and give one sim tree,
  843f219. No order is needed. (`git am` warns of two trailing blanks in d-car-speed.patch's own lines.)
- **On that combined tree** (843f219, i18's binary with TEE_CORE_SIM at it, 15:15-15:19): the seven clutch cases and
  `engine.launch` over its six seeds pass. Read there: the triple 0.873 and 2.388 over 86 cycles; the kei loaded in
  place 103; the roadster's helper 199.7 at seed 5; the launch synchronised at 8.043 s at seed 5, holding 0.000.

**A change of its own: the launch helper.** `launch()` (vehicle.fm, the ECU's launch on a dual clutch or the paddles)
has sized its clutch on 1.35 × max(estimate, the most of 16-sample means) since P's NA rotary. It now calls the same
`dryCap()`, so it sizes on the cycle's mean, like the dry clutch.

- On most builds it does not show: the traction target's wheel torque binds the launch's clutch first under either
  law. The rotary, both triples, the hot hatch, the two-stage cam and x025, on street tyres and drag slicks, gave the
  same digits with the helper on the estimate.
- It shows on the twin-cam roadster on drag slicks: 199.6 to 200.2 N m over six seeds, against 189.7 on all six on
  its old law (1.35 × 141). A case holds that.

## The fault and the law

The dry clutch's capacity was 1.35 × the engine's own estimate of its peak (`vehicle.fm`, configure and apply). The
estimate is a four-stroke's torque from its displacement, so for a rotary or a two-stroke it is about half the real
torque, and their clutch slipped for good at full pedal (VER-E's find: `rotary-twin-13` in fifth at 7,925 rpm with the
wheels at 6,406).

- **The law:** `dryCap()` = 1.35 × max(peakTq, tqSeen) where `car.clutchTorque` is not set.
  - `tqSeen` = max(tqSeen faded over 60 s, tqCycle).
  - `tqCycle` is the torque handed to `Vehicle::step`, meaned by angle over each whole engine cycle: a block mean, a
    new value once a cycle.
  - The cycle is the engine's `lay.cyc`, which `crankStep` gives the car before each step: 720° for a four-stroke,
    360° for a two-stroke, 1080° for a rotary (one face's whole cycle of the eccentric shaft; each rotor fires once
    in every 360° of it, so the mean is the same over 360°, with one more firing per rotor in the window).
  - A hand-set clutch, and the automatic's lock-up (`lockCap`), are left as they were.
- **Why the mean:** a real dry clutch is sized near 1.3 to 1.5 times the peak mean torque. The most of 16-sample means
  rides each firing's pulse: the air-cooled six read 1,027 N m against a cycle's mean of about 300. 1.35 times that
  is a clutch three to four times a real one's, on 36 of the 43 builds.
- **The 60 s fade** was there before (base tree, vehicle.fm:586, the launch helper's `tqSeen`). It is kept, not new.
- **The torque seen belongs to this engine** (the lead's ruling at 13:28: a measure of a build is a function of the
  build, not its history). `forgetTorque()` puts `tqSeen`, `tqCycle` and the cycle's sums back:
  - at `reset()` (a change of model or of DRIVE);
  - **in `Engine::configure()`, where the engine is remade:** a load of another engine, or its layout, cylinders, size
    (once the dial has rested 0.15 s), fuel, aspiration or custom geometry changed. **The line:** a part that keeps
    the engine (its cams, pipes, boost, tune) does not remake it, and the torque seen stays.
  - Until a whole cycle has turned, the clutch is on the estimate. The next cycle's mean refills it.
  - VER2's find: the rotary, then the kei loaded in place while driving, kept a clutch of 363 N m where 103 is the
    kei's own. Now it is 103 one second on (410 without the line).
  - A dial taken down and back returns to that engine's torque at that size, not to its history.
  - The engine is not remade through a run, so no figure on this page moves with this.
- **The bound after a floor, by its reason:** `tqCycle` is a new value once a whole cycle has turned, and `tqSeen`
  takes it at the next `control()` (every 16 samples). So after the torque rises, the capacity can be under 1.35 ×
  the mean being made for at most two cycles and one `control()` call. Once that has passed it is never under 1.35 ×
  the cycle's mean the engine makes now.
  - Measured: the rotary faded for 70 s at 15 % pedal, then floored, read every 16 samples from 3,435 rpm in fifth.
    The slip is 0.000 at the floor and at most 0.688 rad/s, at 1,935°. It is last over 0.5 at 1,960°, inside the bound
    (2 × 1,080° = 2,160°).
  - Over 2 s, the capacity was under 1.35 × the newest cycle's mean on 7 of 6,000 reads. Each of those was a cycle's
    new mean less than 16 samples old.

## The cases

Each case is red on its own break of the law, a one-line change in a copy of `sim/` (14:29-14:36; the breaks VER2
named, plus the forgetting):

**tests/sim/vehicle/ClutchHoldTest.cpp:**

| case | (ii) | red on |
|---|---|---|
| `rotary-twin-13` flat out: slip 20 to 30 s after the last upshift < 1 rad/s | 0.000 at 260.5 km/h | dryCap = estimate: 400.651 |
| the torque seen faded, then floored: slip 2 to 20 s after < 1 | 0.000 at 177.0 km/h | estimate alone: 430.628 |
| the triple in sixth: mean < 1.07, each cycle's most < 2.75, 80 to 92 cycles | 0.866, 2.377, 86 | estimate alone: 1.276, 3.116; cycRad out: 6,000 cycles |
| the cycle's angle on car.model 1: v6-35-na 720°, two-stroke-triple 360°, rotary 1080° | 720, 360, 1080 | cycRad out: 0, 0, 0 |
| the launch helper, roadster on drag slicks, six seeds: capA > 1.027 × 1.35 × estimate | 199.6 to 200.2 | `most = clutchCap`: 189.7 on all six |
| another engine loaded in place while driving (rotary → kei): the cap 1 s on < 1.35 × 1.5 × the kei's estimate | 103 | forgetTorque out: 410 |
| the rotary's size dial halved in place: tqSeen down with the estimate | 309 → 160 | forgetTorque out: 309 → 294 |

- **The triple's bounds** stand in the gap between VER2's six-seed spreads: with the law 0.855 to 0.871 and 2.349 to
  2.386; on the estimate alone 1.285 to 1.354 and 3.143 to 3.248. The first filing's bounds were the base's own
  figures, which the base passed. Its comment says the cure to nothing is the hub.
- **The roadster's bound** is midway between its spreads, from six seeds each: 199.6 to 200.2 against 189.7.
- **The two-stroke** is a true one (`engines/two-stroke-triple`, its cycle "Two-stroke", with car.model 1). x025 is
  refused its two-stroke cycle and runs as a rotary.
- **The two-stroke rotary's flat-out section is gone.** It held on the estimate alone in top, so it held nothing of
  the law. My first page's "before 0.49" was its lower gears.

**tests/sim/vehicle/EngineTest.cpp, `engine.launch`, on a Bench over six seeds** (`noise.rs` = 1 + 1000003 k before
the first block, docs/handoffs/heat-seeds.md). The reference's 6.2 L V8 in the rear-drive coupe on street tyres,
300 K air, a full-pedal launch on the paddles, up at 5.5 and 7.5 s. Read on three trees, six seeds each:

| holds, on each seed | (ii) | the estimate alone (base) | the pulse's clutch (first law) |
|---|---|---|---|
| spin in first > 0.3 s | 2.40 | 2.40 | 2.40 |
| third synchronised by 8.18 s | 8.011 to 8.064 | **8.299 to 8.331: red 6 of 6** | 7.733 |
| no spin over 8.5 to 10 s | 0.00 | 0.00 | **1.45 to 1.51: red 6 of 6** |
| the clutch's slip over 8.5 to 10 s < 0.5 | 0.000 | 0.000 | 0.000 |

- **The force budget is printed, not held** (the lead's ruling). Its margin is chance: sliding less drive on wheel 2
  ran −14 to +42 N on some 3,200 over the six seeds (VER2: red on 2 of 6 as a CHECK). The base's ran +31 to +97; the
  pulse's −392 to −306.
- **The closing's bound,** 8.18 s (0.68 s after the shift asked), stands midway between this clutch's and the
  estimate's spreads. It replaces 4b2aee1e's 8.25, which was set after one read. What a person feels (half a second
  of falling revs at full pedal) and what would shorten it (the cut held until the clutch synchronises) go on the
  lead's card for the robot clutch's closing, not here.
- **Why the holding line starts at 8.5 s:** a line about holding must not read a closing. Through a closing the
  clutch slips by design. The closing has its own line.
- **What tells which apart:** the spin in third's hold tells the pulse's clutch from this one. The closing tells the
  base from it. The base also hooks up in third, closes third in some 0.8 s, then holds. My first comment ("the
  clutch slipped for good as third closed") was wrong, and the comment now says what the base does.
- **`engine.launch: into third without a spin`** (a Scenario, the default seed): no spin over 3 to 8 s or 8.5 to 10 s;
  drive under the peak. Green.
- **The lift case is gone.** Its spin in third no longer arises.

## (2) The pulse, all 43: no build chatters more than on the base tree

The read: top gear at full pedal, 10 s after the last upshift (no upshift asked in top), then 2 s read every 16
samples. Columns: the mean slip, and each cycle's most slip meaned over the cycles (rad/s), base tree (estimate alone)
→ (ii). Fifteen builds never reach their top gear flat out (drag holds them under 95 % of the redline in the gear
below). They are read the same way in the highest gear they hold.

| build | gear | mean slip | each cycle's most |
|---|---|---|---|
| **three-cylinder-10-turbo** | 6 | 1.276 → 0.866 | 3.116 → 2.377 |
| **small-four-all** (combo pack; highest gear) | 5 of 6 | 2.384 → 2.380 | 6.045 → 6.034 |
| two-stage-cam-20 | 6 | 1.284 → 0.599 | 2.861 → 1.800 |
| twin-cam-roadster-18 | 6 | 0.295 → 0.122 | 1.013 → 0.563 |
| hot-hatch-16-16v | 5 | 0.225 → 0.091 | 0.804 → 0.431 |
| diesel-20-common-rail | 6 | 0.042 → 0.037 | 0.368 → 0.334 |
| straight-six-32-high-rev | 6 | 0.084 → 0.000 | 0.351 → 0.000 |
| air-cooled-flat-six-36 | 5 | 0.006 → 0.000 | 0.060 → 0.000 |
| flat-plane-v8-45 | 7 | 0.005 → 0.000 | 0.037 → 0.000 |
| **kei-660-triple-turbo** | 5 | 0.028 → 0.028 | 0.142 → **0.144** |
| **v8-vehicle** (combo pack) | 6 | 0.007 → **0.008** | 0.095 → **0.097** |
| rotary-twin-13 | 5 | 518.3 → 0.000 | 519.3 → 0.000 |
| v12-65 | 7 | 70.8 → 0.000 | 76.1 → 0.000 |
| the other 30 | | 0.000 → 0.000, or the same both ways | |

- **Over by 0.002, two builds, and why.** The kei three and `v8-vehicle` read 0.002 rad/s over the base. On both,
  the cycle's mean is at or under the estimate: kei 58-60 N m against 76; `v8-vehicle` 465-475 against 474. So the
  capacity is the base's own (the least read over the 2 s: 103 and 640, which is 1.35 × the estimate). The 0.002 is
  the run's different history before the read (kei 6,052 → 6,051 rpm), not the clutch's size. I state it as over the
  bound, as measured.
- **`small-four-all` chatters as much on the base tree** (6.0 rad/s at each cycle's most, in fifth at 8,138 rpm). The
  law leaves its capacity as it was. It and the triple are the two the hub card would take to nothing.
- **The `v12-65`** slipped for good in seventh on the base tree (70.8 rad/s) and holds now.
- **Not reached:** the bikes (`car.kind` Motorcycle, bike.fm's own clutch: all six identical both ways); the
  eighteen-speed tractor (not driven by the paddles; neutral both ways, the same 209.7); `x036` (its engine never
  starts, both ways). No other single or twin drives a model-1 car.

## (3) What the triple's slip costs, and whether a person meets it

- **Top speed and power at the wheels:** sixth, 80 s after the upshift, 2 s read.
  - Base: 205.76 km/h, 79.33 kW.
  - (ii): 205.71 km/h, 79.18 kW.
  - −0.02 % and −0.19 %.
- **What reads the clutch's slip:** nothing a person sees, and one sound.
  - No lamp, temperature or wear is modelled for the car's clutch. `car.flags` has no clutch bit. The DRIVE view's
    "CLUTCH" is the pedal (`cf.clutch`), and its "SLIPPER" lamp is the bike's slipper clutch (`car.bikeFlags`). The
    telemetry `car.clutchSlip` carries a UI label, but no view in ui/ binds it (grep over ui/, app/, shell/,
    content/).
  - The sound: the gearbox whine's pitch is the box's input speed, the crank's less the slip (`engine.fm:1793`,
    `ex.control16`'s wIn). On the triple at 5,192 rpm (543.7 rad/s), the mean slip of 0.845 is 0.16 % of the pitch,
    2.7 cents. Each cycle's most, 2.3 to 2.6 rad/s, is about 8 cents, moving at the firing rate. On the base tree it
    was more: 1.31 mean, 3.2 at each cycle's most.

## (4) and (5) The table of 43: 0-100, the 402 m, the spin by gear (base → (ii))

Bound stated before the runs: within a tenth. **One build over it, `rotary-twin-13`, as predicted:** 0-100 11.48 →
6.05 s (−47.3 %), 402 m 17.61 → 14.20 s (−19.4 %). Its base clutch slipped for good (400.6 rad/s in top); it now
spins 1.8 s in second.

All others are within ±8 %. The largest moves:

| build | 0-100 s | 402 m s | spin s by gear that moved |
|---|---|---|---|
| four-cam-v8-50 | 7.72 → 8.32 (+7.8 %) | 15.43 → 15.97 (+3.5 %) | 4: 4.2 → 5.9, 5: 0.0 → 3.0 |
| hot-hatch-16-16v | 8.45 → 8.18 (−3.2 %) | 16.33 → 16.29 | 1: 1.2 → 1.9 |
| twin-cam-roadster-18 | 8.58 → 8.41 (−2.0 %) | 16.39 → 16.37 | 1: 0.0 → 1.8 |
| three-cylinder-10-turbo | 9.47 → 9.29 (−1.9 %) | 17.22 → 17.11 | |
| v10-52 | 3.88 → 3.95 (+1.8 %) | 11.63 → 11.70 | 1: 0.0 → 2.9 |
| two-stage-cam-20 | 6.91 → 6.79 (−1.7 %) | 15.11 → 15.05 | |
| straight-six-32-high-rev | 7.90 → 7.81 (−1.1 %) | 15.64 → 15.52 | 3: 0.1 → 2.2 |
| v8-vehicle | 7.61 → 7.58 | 15.17 → 15.16 | 3: 0.1 → 1.9 |

- **Against the first law:** the first law moved the same builds the same way (four-cam-v8-50 +8.7 %, v8-vehicle
  +9.5 %). On (ii) the v8-vehicle's +9.5 % is gone (−0.4 %).
- **The four-cam-v8-50's "top slip" 0.00 → 0.84: TRACED, the probe's window, not a fault.**
  - The feel probe reads its slip 20 to 30 s after the latest NEW gear, whichever gear that is. On (ii) the four-cam
    reached fifth at 8.63 s (base 16.52; its spin in fourth differs) and sixth only at 31.67 s.
  - So its window opened at 28.64 s, in fifth, and took in the 5→6 upshift's opening. Four reads at 31.63 to 31.66 s,
    slip about 250 rad/s, carry all of its sum (1,022.7 of 1,022.7 over 1,221 reads: 0.838).
  - In sixth itself the slip is 0.000 on both trees, 19 to 48 s after the upshift. No upshift is ever asked in top
    (the engine stays under 95 % of the redline: 0 asks on both trees). My guess on the first page (the asking) was
    wrong.
  - Its +7.8 % to 100 km/h is its spin: fourth 4.2 → 5.9 s, fifth 0.0 → 3.0 s, on a clutch of 1.35 × 521 N m (the
    cycle's mean) against 1.35 × 385 (the estimate).
- The bikes, the combo diesels and the findings builds: identical, or within 0.3 %.

## Checks on 25fb7e5e (30 Dec, dev RelWithDebInfo, a full build with 0 warnings; predictions written before the runs)

- **The census** ([.simhash], TEE_SIMHASH_PARTS=1, the guard stack's sim against da705d1, 14:37-14:45): **0 of 306
  differ**, a lower bound (the hash's 3 s drive).
- **[guard]:** 11 of 11, 1661 assertions.
- **The six nightly fuzz entries #220-#225:** 6 of 6 (14:45-14:52).
- **The vehicle group** (`ctest -R ^vehicle. -LE nightly`): 43 of 43 (14:52-14:54).
- **The whole default tier** (`ctest -LE nightly -j4`, 14:54-15:14 UTC): **1059 passed, 1 failed, 0 skipped of
  1060**. The failure is `host.sim.bakes`, the stale keys, as before this patch. (VER2 finds `ui.build` red too on
  the round's head with any change under `sim/`: a stale key of its own. My tier runs over the guard stack, where it
  is green.)
- **The null test** (`ctest -R ^ref.null`): 11 of 11 (15:14-15:17).
- **lint:** exit 0 (732 sources).
- **The breaks** (each case red on its own): 14:29-14:36 for ClutchHoldTest.cpp; 14:27-14:32 for `engine.launch` by
  seeds on the base tree and the pulse's.
- **The tables** (the pulse on 43, the feel on 43, the triple's top speed) were read on e2e0318. da705d1 adds only
  the forgetting at a reset and at a remake, neither of which acts through a run: the clutch cases print the same
  digits on both.

## Next, not in this patch

- **The hub (a card after the window).** A real car carries each firing's pulse between the engine and the friction
  face: the disc's sprung hub, or a dual-mass flywheel. Modelled, it would take the triple's and `small-four-all`'s
  slip at each firing to nothing. It wants a source for the damper's rate and travel, for a small turbo triple and for
  a V8.
- **My half-law probe** (closing the shifts on the old capacity) stays unfiled.
- **My prediction was wrong in where** (11:04, before the first pulse runs). I named the kei and the air-cooled six to
  chatter. The six holds, the kei slips 0.14 rad/s at each cycle's most, and the triple, which I did not name,
  chatters.
