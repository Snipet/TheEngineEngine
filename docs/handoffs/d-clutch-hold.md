# d-clutch-hold: a dry clutch holds the engine it is fitted to (card D, 30 Dec)

**FILED for VER: law (ii), the lead's ruling of 11:01 and 11:18.** `docs/handoffs/patches/d-clutch-hold.patch`
(sha256 fb805db3a56a367493dab6734d945eb7ddf7bb5a1c330a79e46315ef25c4a412) is commit 486723d0 over the guard stack
(e97ac65b + s1-guard-bounds + p-guard-bounds-bake, f2ce0d51); its sim tree is e2e0318. It replaces the NOT-FILED
patch of the first law (3b665b7, the most of 16-sample means), which is withdrawn.

**A change of its own: the launch helper.** `launch()` (vehicle.fm, the ECU's launch on a dual clutch or the paddles)
has sized its clutch on 1.35 × max(estimate, the most of 16-sample means) since P's NA rotary. It now calls the same
`dryCap()`, so it sizes on the cycle's mean, like the dry clutch. Its launches are the 0-100 column of the table below.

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

**tests/sim/vehicle/ClutchHoldTest.cpp:**

- **Flat out up the gears:** the clutch's slip 20 to 30 s after the last upshift, under 1 rad/s.
  - `rotary-twin-13`: 0.000 at 260.5 km/h (before 400.7 at 162.9: red).
  - The two-stroke rotary (x025): 0.000 at 299.4 km/h (before 0.49 in top; it slipped in its lower gears).
- **The torque seen faded, then floored** (70 s at 15 % pedal in top): 0.000 over 2 to 20 s after the floor, at
  177.0 km/h (before 430.6: red).
- **The pulse, on the small turbo triple** (`three-cylinder-10-turbo`, sixth, full pedal, 10 s after the upshift, 2 s
  read every 16 samples):
  - mean slip 0.866 rad/s; each cycle's most 2.38 over 86 cycles;
  - held under the base tree's own figures, 1.276 and 3.12;
  - its comment says the cure to nothing is the hub.

**tests/sim/vehicle/EngineTest.cpp, `engine.launch`:** restated on this clutch. The coupe's 6.2 L V8 on street tyres,
a full-pedal launch on the paddles.

- In first: spinning 2.40 s of 2.4.
- In third (8.5 to 10 s), per rear wheel by tyre.fm's Street law:
  - wheel 2: drive 3,167 N < sliding 3,205 N < peak 4,283 N (tread 369.7 K);
  - wheel 3: drive 3,143 N < sliding 3,213 N < peak 4,293 N.
  - So the spin brought from second recovers: 0.22 s of spin over 7.5 to 8.5 s, 0.00 over 8.5 to 10 s.
- The clutch closes third by 8.5 s: slip 224 rad/s over 7.5 to 8.0 s, 3.5 over 8.0 to 8.5, 0.000 over 8.5 to 10.
  (The first law's case read 7.75 to 10 s, which is now third's closing: 18.4 there. The window moved to 8.5 to
  10 s.)
- On the first law (the pulse's clutch) the same budget read drive 3,371 > sliding 3,002 and the spin did not recover.
  So that was the clutch's size, not the tyre's.
- **`engine.launch: into third without a spin`** (0.15 pedal in first and second, floored in third from 8 s): no spin
  over 3 to 8 s or 8.5 to 10 s; drive 3,133 and 3,103 N under the peak 4,346. Green.
- **The lift case is gone.** "From the spin in third, a lift to 0.3 hooks up within 0.5 s" needs a spin in third, and
  on this clutch the flat-out launch does not spin there (it read 0.00 s over 8.5 to 9 s, its "was spinning" check
  red). The hook-up it held is now the restated case itself.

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
- **The four-cam-v8-50's top-gear slip** in this probe is 0.00 → 0.84 rad/s, 20 to 30 s after top. It is not the
  clutch's size. With no upshift asked in top, the pulse probe reads 0.000 on both trees at 25 to 27 s after top. This
  probe goes on asking for upshifts at 95 % of the redline even in top gear. I have not traced which of its reads the
  0.84 is.
- The bikes, the combo diesels and the findings builds: identical, or within 0.3 %.

## Checks (30 Dec, dev RelWithDebInfo, 486723d0; predictions written before each run)

- **The census** ([.simhash], TEE_SIMHASH_PARTS=1, the guard stack's sim against e2e0318, 12:03-12:11): **0 of 306
  differ**, a lower bound (the hash's 3 s drive).
- **[guard]:** 11 of 11, 1661 assertions.
- **The vehicle group** ([vehicle], tee-tests-vehicle, ended 12:00:16): 57 of 57 test cases, 1,430,997 assertions.
- **The six nightly fuzz entries #220-#225:** 6 of 6 (12:12-12:19).
- **The null test** (`ctest -R ^ref.null`): 11 of 11 (12:42-12:43).
- **The whole default tier** (`ctest -LE nightly -j4`, 12:20-12:42 UTC, after a full build): **1055 passed, 1
  failed, 0 skipped of 1056**. The failure is `host.sim.bakes`, the stale keys, as before this patch.
- **lint:** exit 0 (732 sources).

## Next, not in this patch

- **The hub (a card after the window).** A real car carries each firing's pulse between the engine and the friction
  face: the disc's sprung hub, or a dual-mass flywheel. Modelled, it would take the triple's and `small-four-all`'s
  slip at each firing to nothing. It wants a source for the damper's rate and travel, for a small turbo triple and for
  a V8.
- **My half-law probe** (closing the shifts on the old capacity) stays unfiled.
- **My prediction was wrong in where** (11:04, before the first pulse runs). I named the kei and the air-cooled six to
  chatter. The six holds, the kei slips 0.14 rad/s at each cycle's most, and the triple, which I did not name,
  chatters.
