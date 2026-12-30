# d-clutch-hold: a dry clutch holds the engine it is fitted to (card D, 30 Dec)

**FILED for VER2: law (ii), the lead's rulings of 11:01, 11:18, 13:28 and 15:53.**
`docs/handoffs/patches/d-clutch-hold.patch` (sha256 ad473481921033ed5f621fb99c99c052974e24f517f23c7eba7e1c7992cf257f)
is commit 31e418aa over the guard stack (e97ac65b + s1-guard-bounds + p-guard-bounds-bake, f2ce0d51); its sim tree
is **da705d1, the same as 5a973761's**, which VER2 read and gave GO WITH 1 MEDIUM and 3 LOW. This refile is tests
only. It replaces the NOT-FILED patch of the first law (3b665b7), which is withdrawn.

**Refiles:**
- 4b2aee1e (13:23): third's closing line.
- 289e219e (14:24): crossed VER2's verdict of 13:28. It is not to be read.
- 5a973761 (15:20): VER2's GO WITH 1 MEDIUM and 3 LOW.
- **This one, tests only, on the lead's ruling of 15:53 (and K's word of 16:51 on the row):**
  - one `vehicle.clutch` entry, its long cases and further engines by night;
  - the application's engine among each seeded case's draws;
  - the helper's "old law" put right.
  - LOW 2 (`forgetTorque()` in `Vehicle::reset()`, which no case can hold) comes out with my next `sim/` change, and
    so does LOW 3 (the comment's place).

**The tests' time and the `vehicle` row (K's word, 16:51, and the lead's):**
- `vehicle` is written as **over its 100**, by what remains: 174 test-s here, **109 scaled**. This runner is 1.59
  times the reference by tee-bench's -O2 compile. On the base tree it was 148 here, 93 scaled.
- No new prefix: a new name would have taken the default 80 without anyone weighing it.
- **`vehicle.clutch`** (by day, `[clutch]~[nightly]`, one process, one kept player, one compile, TIMEOUT 900): 25.3 s
  here. Its five cases are the cycle's angle, the helper, the load in place, the halving, and `engine.launch` on two
  draws.
- **`vehicle.clutch.nightly`** (`[clutch][nightly]`, TIMEOUT 900): 62.6 s here. It takes:
  - the rotary flat out, then eased off and floored (21.8 s here; K: some 25 on the slowest runner class);
  - the triple's pulse (24.2 s here; some 27 there, at §3's 30 s);
  - the further four engines of the launch and of the helper.
- `vehicle.engine` is back at the base's time (59.3 to 61.2 s here, both trees).
- **Every break is still red by day** (16:53-16:54, the day's entry as it is filed), so none is caught only by night:

  | break (one line in a copy of `sim/`) | red by day in |
  |---|---|
  | dryCap on the estimate alone | the helper (both draws) and `engine.launch`'s closing (both draws) |
  | `cycRad`'s line out of `engine.fm` | the cycle's angle (all three builds) |
  | `forgetTorque()` out of `Engine::configure` | the load in place and the halving |
  | the helper on the estimate (`most = clutchCap`) | the helper (both draws) |

**Which engine each figure is (heat-seeds.md, the lead's 16:22 and 16:29):**
- Every case makes its engine as the application does, the fresh-open one: the Bench's `reset(48000)` then
  `applyBuild`. Temperatures are free: no case holds them.
- In the seeded cases the first draw (k = 0) writes no seed: **the default engine**. Each further draw writes
  `noise.rs` = 1 + 1000003 k before the first block: **another engine off the line** (kind 3).
- My earlier "six seeds" were all kind 3, and my "seed 0" was seed 1, not the default. The default engine's figures,
  each by itself, are given below.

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
- On the twin-cam roadster on drag slicks it passes 199.1 N m on the default engine, and 199.3 to 200.2 over twelve
  other engines (six mine, six VER2's). With the helper on 1.35 × the estimate alone (the break) it passes 189.7 on
  all six. A case holds that.
- **What the case does not tell** (VER2's LOW 4, corrected): the base's own helper, on the larger of 1.35 × the
  estimate and the most of 16-sample means, passes the same 199.1 and 199.7 here, because the tyres' target binds
  both. So the case holds the helper off the estimate alone, not the base's helper apart from this one. My earlier
  "its old law, 1.35 × the estimate" was the break's law, not the base's.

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

Each is red on its own break of the law (a one-line change in a copy of `sim/`).

**By day, `vehicle.clutch`** (ClutchHoldTest.cpp, and EngineTest.cpp's `engine.launch` tagged `[clutch]`):

| case | (ii), the default engine | red on |
|---|---|---|
| the cycle's angle on car.model 1: v6-35-na 720°, two-stroke-triple 360°, rotary 1080° | 720, 360, 1080 | `cycRad` out: 0, 0, 0 |
| the launch helper, roadster on drag slicks: capA > 1.027 × 1.35 × estimate (the default engine and one other) | 199.1 | `most = clutchCap` or the estimate alone: 189.7 |
| another engine loaded in place while driving (rotary → kei): the cap 1 s on < 1.35 × 1.5 × the kei's estimate | 103 | `forgetTorque` out: 410 |
| the rotary's size dial halved in place: tqSeen down with the estimate | 309 → 160 | `forgetTorque` out: 309 → 294 |
| `engine.launch`, the default engine and one other: a spin in first; third synchronised by 8.18 s; no spin and the clutch holding over 8.5 to 10 s | 2.40 s; 8.064 s; 0.00 s, 0.000 | the estimate alone: 8.309 s (the closing); the pulse's clutch: 1.51 s of spin |

**By night, `vehicle.clutch.nightly`:**

| case | (ii), the default engine | red on |
|---|---|---|
| `rotary-twin-13` flat out: slip 5 to 8 s after the last upshift < 1 rad/s; then 18 s at 15 % pedal and floored: slip 2 to 5 s after < 1 | 0.000; 0.000 | the estimate alone: some 400 and 430 |
| the triple in sixth, 3 s on: mean < 1.06, each cycle's most < 2.74, 80 to 92 cycles | 0.807, 2.255, 86 | the estimate alone: 1.272 to 1.354, 3.125 to 3.243; `cycRad` out: 6,000 cycles |
| the launch's and the helper's further four engines | | |

- **Each length, and why.**
  - The rotary reads 5 to 8 s after the last upshift: the estimate alone never locks, so 3 s of reading tell it.
  - Its cruise is 18 s: 12 s is the least that fades the memory under 1/1.35 of what the floor makes (262 N m against
    290). The case checks it on each run (198 → 267 against 289).
  - The triple reads 3 s after sixth, for 2 s: 86 of its cycles.
  - The helper's launch is 3 s; the launch is the coupe's 10 s.
- **The bounds, from spreads of other engines (kind 3) with the default engine given by itself:**
  - the triple's (1.06 and 2.74), midway between the law's 0.804 to 0.856 and 2.235 to 2.358 and the estimate's
    1.272 to 1.354 and 3.125 to 3.243, six engines each;
  - the helper's 1.027, midway between 199.3 to 200.2 and 189.7;
  - the launch's closing, 8.18 s, midway between 8.000 to 8.064 (twelve engines) and the estimate's 8.299 to 8.331.
- **Draws by day:** the launch and the helper take the default engine and one other. Their margins are some twice
  (the closing) and five times (the helper) the twelve engines' whole spread, so no draw is a coin. The other four go
  by night.
- **The force budget is printed, not held.** Its margin is chance: sliding less drive on wheel 2 ran −14 to +42 N on
  some 3,200 across the engines (VER2: red on 2 of 6 as a CHECK). The base's ran +31 to +97, the pulse's −392 to
  −306.
- **What tells which apart in the launch:** the spin in third's hold tells the pulse's clutch from this one, and the
  closing tells the base from it. The base also hooks up in third: it closes third in some 0.8 s, then holds.
- **The load in place** reads a kei that is not the fresh-open one: its cylinders' biases are drawn again at that
  configure. That is no matter to the claim, which is about the clutch's memory; the case's comment says so.
- **Gone:** the two-stroke rotary's flat-out section (it held on the estimate alone) and the lift case (its spin in
  third no longer arises).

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

- **The table is the default engine's** (the feel probe writes no seed), and it reads the same digits on da705d1 as
  on e2e0318.
- **`four-cam-v8-50`, the row nearest its line,** over six other engines (kind 3): 0 to 100 in 7.70 to 7.72 s on the
  base, 8.31 to 8.36 s on this sim, +7.8 % to +8.6 %, under the tenth on all six. The default engine: 7.72 → 8.32,
  +7.8 %.
- **Which is nearer the real car** (the lead's question):
  - The build's notes give the engine's figures (300 to 343 kW, 530 to 570 N m, makers' figures) and no time.
  - A car of the kind is Ford's Mustang GT, the 5.0 Coyote four-cam V8 with the six-speed manual: Car and Driver
    tested 0 to 60 mph in 4.3 s at 3,782 lb, about 1,715 kg (2016), and 4.2 s (2024). The build is 1,750 kg.
  - So the real car is some 4.5 to 5 s to 100 km/h. The base's 7.7 s is the nearer, by 0.6 s, but both are some 3 s
    slower than the real car.
  - That gap is not the clutch's. It is the probe's full-pedal launch spinning the Sport tyres: 1.2 s in first, and
    4.1 to 6.0 s in fourth on both trees. It is a finding for the tyres' and the launch's owner: I name it, and I have
    not traced it.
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

## Checks on 31e418aa (30 Dec, dev RelWithDebInfo, a full build with 0 warnings)

- **The sim tree is da705d1, as 5a973761's.** So these carry from 25fb7e5e: census 0 of 306 (a lower bound),
  [guard] 11 of 11, fuzz #220-#225 6 of 6, null 11 of 11. VER2's read of the `sim/` hunks holds.
- **The whole default tier** (`ctest -LE nightly -j4`, 16:59-17:25 UTC): **1053 passed, 1 failed, 0 skipped of
  1054**. The failure is `host.sim.bakes`, the stale keys, as before this patch. There are six entries fewer than on
  25fb7e5e: the clutch's cases are now one entry, and two of them go by night.
- **The nightly entries, by ctest's entry and its limit** (17:25-17:26): `vehicle.clutch.nightly` passed in 76.16 s
  against TIMEOUT 900; `vehicle.engine.nightly` passed in 34.73 s against 3600. Both are under two thirds of their
  limit here.
- **The breaks, on the day's entry as filed** (16:53-16:54): each red by day, in the table at the head.
- **lint:** exit 0 (732 sources).
- **The `vehicle` row:** over, 109 scaled against 100 (above).

## Next, not in this patch

- **The hub (a card after the window).** A real car carries each firing's pulse between the engine and the friction
  face: the disc's sprung hub, or a dual-mass flywheel. Modelled, it would take the triple's and `small-four-all`'s
  slip at each firing to nothing. It wants a source for the damper's rate and travel, for a small turbo triple and for
  a V8.
- **My half-law probe** (closing the shifts on the old capacity) stays unfiled.
- **With my next `sim/` change** (the lead's ruling of 16:50): `forgetTorque()` comes out of `Vehicle::reset()`, with
  a line saying why it was never needed (a reset keeps the engine; another engine goes through `Engine::configure`).
  The forgetting's comment moves so that it does not sit between dryCap()'s comment and dryCap().
- **My prediction was wrong in where** (11:04, before the first pulse runs). I named the kei and the air-cooled six to
  chatter. The six holds, the kei slips 0.14 rad/s at each cycle's most, and the triple, which I did not name,
  chatters.
