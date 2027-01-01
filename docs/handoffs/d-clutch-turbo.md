# d-clutch-turbo: the turbo builds' clutches, today, on the window and on the turbo window (card D, 31 Dec)

**A card for the lead, documents and scratch only: no patch.** What it proposes lands, if the owner says so, with the
turbo window, not before. The lead's four questions of 30 Dec 23:52, on N4's find: the twin-turbo six's clutch slips in
a floored pull in sixth above some 550 N m.

**In short:**
- The six's clutch, and four other turbo builds' clutches, are sized at 1.35 × the engine's own *estimate* of its
  peak, and their engines make more than that.
- The law already filed as `d-clutch-hold` (VER2: GO on ad473481, waiting for its window) sizes them on what the engine
  makes. On the turbo window it gives every turbo build a margin of 1.31 to 1.38, with no slip in the pull.
- One part of a car it leaves alone: an automatic's lock-up. One turbo build (the V6 pickup) is at its edge there.
- Nothing a person sees says the clutch is slipping. The tach and the engine's note are what tell.

## 1. How a build's clutch capacity is set

Read from `sim/vehicle/vehicle.fm` on `main` (b8aa4a4), and the same on the window's 23 and on the turbo window:

- **A field of the car:** `car.clutchTorque` (N m). Where it is set (> 0), it is the dry clutch's capacity, whatever
  the engine. None of the thirteen turbo builds or `first.json` sets it. (Of all the shipped builds, only the NA rotary
  does: 350.)
- **Else a figure derived at configure:** `clutchCap = 1.35 × peakTq`, where `peakTq` is the engine's own *estimate*
  of its peak, `Engine::peakTorque()`. That is 1.6 × a four-stroke's torque from its displacement (0.6 MPa × the swept
  volume / 4π), × (1 + 0.8 b), where b grows with the boost dial (0.35 + 1.05 × the level for a turbo). So it is a
  default by the engine's size and its boost dial, not by what the engine makes.
- **What uses it:**
  - **manual, sequential and dual clutch:** the dry clutch, `clutchCap × the pedal's engagement × the robot's`;
  - **automatic:** the torque converter's band, `1.5 × max(converter ratio, 1) × peakTq`, and the lock-up clutch,
    `lockCap = clutchCap`;
  - **the launch helper** (an ECU's launch on a dual clutch or the paddles) sizes on 1.35 × max(the estimate, the most
    of 16-sample means).
- **The figures, read from the running engine** (each build opened as the application opens it, `main`'s sim; the
  estimate does not move between the three trees):

| build | box | estimate, N m | clutch (and lock-up), N m |
|---|---|---|---|
| "Try first" (`first.json`) | dual clutch | 297.2 | 401.2 |
| boxer-four-turbo-unequal | manual | 337.9 | 456.1 |
| diesel-20-common-rail | manual | 318.8 | 430.4 |
| flat-plane-v8-39-twin-turbo | dual clutch | 608.2 | 821.0 |
| inline-five-turbo-rally | sequential | 347.0 | 468.4 |
| kei-660-triple-turbo | manual | 76.4 | 103.2 |
| pickup-diesel-67-inline-six | automatic | 1083.5 | 1462.7 (band 3088) |
| rotary-twin-13 | manual | 155.9 | 210.4 |
| **straight-six-twin-turbo-30** | dual clutch | 409.7 | **553.1** |
| three-cylinder-10-turbo | manual | 137.3 | 185.4 |
| tractor-15-inline-six | eighteen-speed | 2420.8 | 3268.1 |
| turbo-four-20-gdi | dual clutch | 297.2 | 401.2 |
| twin-turbo-hot-vee-v8-40 | automatic | 598.5 | 808.0 (band 1706) |
| v6-35-twin-turbo-pickup | automatic | 480.1 | 648.2 (band 1368) |

## 2. Each one's margin against its engine's torque: today, on the window, on the turbo window

**How it was read (MEASURED, 31 Dec, 00:04 to 00:11 UTC; the probe is scratch, not filed).**
- N4's pull: the gearbox set to manual, up the gears gently, settled at a steady 1,500 rpm in sixth (fifth where
  there are five), then floored to 92 % of the redline or 30 s.
- On each block: the brake torque (`engine.torque`, its mean over some 0.1 s), the clutch's capacity, and its slip.
- Each build is opened as the application opens it (the default engine, no seed); the heat is free. One run each.
- The trees, each by plain `git am` (sums as N4's):

| tree | sim | content |
|---|---|---|
| `main` (b8aa4a4) | 45adf5c7 | b257829f |
| **the window**: the 23 with P's bake (`p-window-bake.HELD`) | 42261eba | 76837b54 |
| **the turbo window**: the window with N2's five (`n2-stage-law` … `n2-scroll-feed-apply`) | 3ad8c481 | 76837b54 |
| **and each with `d-clutch-hold`** (ad473481, plain on both) | ee4c257d; 20634c05 | 76837b54 |

- The tractor is not pulled: its eighteen-speed box is not driven this way (N4's table too).
- **The margin** is the capacity over the most torque in the pull.
- **A slip "over 5"** is the clutch's slip over 5 rad/s and the speeds it spans. 3,000 to 3,500 rpm: the seconds, as
  N4 timed the six.

| build | `main`: most N m, margin, slip | the window | the turbo window | the turbo window with `d-clutch-hold` |
|---|---|---|---|---|
| **twin-turbo six** | 568, **0.975**, 4.5 | 594, **0.931**, **45 over 5, 2,354 to 2,985 rpm** | 594, **0.931**, **54 over 5, 2,744 to 3,524; 3,000 to 3,500 in 1.65 s** | 595, 1.344, 0.0; 3,000 to 3,500 in 3.40 s |
| **"Try first" / turbo four** (one engine) | 402, **0.999**, 7.7 over 5 | 425, **0.945**, **17 over 5, 2,186 to 2,800** | 404, **0.993**, 6.2 over 5 | 405, 1.323, 1.5 |
| **three 1.0** | 182, 1.021, 8.0 over 5 | 189, **0.979**, 9.0 over 5 | 192, **0.966**, 9.7 over 5 | 191, 1.313, 4.9 (its pulse, below) |
| **rotary** (fifth) | 307, **0.686**, slips for good, 565 | 316, **0.666**, for good | 315, **0.668**, for good | 329, 1.333, 0.0 |
| **V6 pickup** | 643, 1.009, 2.0 | 646, 1.003, 2.7 | 650, **0.997**, 2.7 | 650, 1.363, 0.0 |
| kei three (fifth) | 96, 1.080, 3.6 | 100, 1.027, 4.3 | 100, 1.027, 4.4 | 101, 1.329, 2.4 |
| hot vee V8 | 748, 1.080, 0.2 | 744, 1.086, 0.0 | 772, 1.047, 0.4 | 769, 1.363, 0.0 |
| flat-plane V8 | 703, 1.168, 0.0 | 743, 1.106, 0.1 | 795, 1.033, 0.9 | 793, 1.377, 0.0 |
| five | 434, 1.080, 1.6 | 448, 1.047, 2.2 | 445, 1.052, 2.2 | 444, 1.350, 0.0 |
| boxer | 401, 1.136, 1.2 | 416, 1.097, 2.1 | 411, 1.110, 1.9 | 411, 1.329, 0.2 |
| 2.0 diesel | 336, 1.282, 1.0 | 334, 1.289, 1.1 | 334, 1.289, 1.1 | 333, 1.314, 1.0 |
| pickup diesel | 1005, 1.456, 0.0 | 997, 1.467, 0.0 | 991, 1.476, 0.0 | 991, 1.476, 0.0 |

- **N4's find stands, measured here the same way.** On the window the six's clutch slips from 2,354 to 2,985 rpm, up
  to 45 rad/s. On the turbo window it slips from 2,744 to 3,524 rpm, up to 54 rad/s, and passes 3,000 to 3,500 rpm in
  1.65 s, where it takes 3.40 s with a clutch that holds. On `main` it is at the edge: 568 N m against 553, slipping
  up to 4.5 rad/s here and 7.8 in an earlier run of mine, below 5 or just over it as chance falls.
- **It is not the six alone.**
  - "Try first" and the turbo four (one engine) slip on the window: 425 N m against 401, up to 17 rad/s.
  - The three 1.0 passes its clutch on the window and on the turbo window.
  - The rotary's clutch slips for good on every tree without `d-clutch-hold`: VER-E's find, which that patch mends.
  - The V6 pickup is at its edge on the turbo window (650 against 648).
- **The tractor**, from N4's held table (section 25): 2,816 N m at 1,300 on the window, against 3,268: a margin of some
  1.16. Not pulled here.
- **With `d-clutch-hold`, on both the window and the turbo window: every margin is 1.31 to 1.38.** No build slips over
  5 rad/s. The three's 4.7 and 4.9 rad/s is its pulse at each firing (d-clutch-hold.md: the cure is a sprung hub, a
  card of its own). The pickup diesel's capacity is its estimate's (1,463), which is over what it makes.

## 3. What a real clutch's margin is, and the rule I propose

- **A source.** The torque a clutch must carry without slipping is set as the engine's maximum torque × a safety
  factor. Patent literature gives 1.3 as a working value against inadvertent slipping: a hybrid vehicle's clutch
  control, and a CVT's control system, 1.3 over much of its range. One clutch patent checks it at the speed of the
  engine's peak torque. I have these from a search's summary of the patents listed at the foot, not from their full
  texts, and I do not name which patent gives which. They are examples from specific designs, not a standard: a clutch
  supplier's design guide would be the better source, and I have not found one.
- **The rule: the law already filed, `d-clutch-hold` (VER2: GO on ad473481).** The dry clutch's capacity is 1.35 ×
  the larger of the engine's estimate and the most of its own torque meaned over each whole cycle. That torque fades
  over a minute and is put back when the engine is remade (another engine loaded, or its layout, size, fuel or
  aspiration changed).
  - It is sized on what the engine makes, as a real clutch is on its engine's peak: the factor 1.35 is within the 1.3
    the source names.
  - On the turbo window it gives the thirteen 1.31 to 1.38, and the six 1.344.
  - It applies plainly on the turbo window (sim 20634c05) as on the window (ee4c257d).
- **What it does not make it: a clutch that never slips when abused.**
  - A closing under full pedal still slips: the engine is brought down at the capacity, not at once. The coupe's
    third gear takes 0.55 s (d-clutch-hold.md).
  - A clutch dropped at high speed slips for the same reason.
  - The first cycles after a remake are on the estimate.
  - The three's clutch slips a little at each firing.
- **What it does make it, and the choice that is the lead's:** since the capacity follows the torque the engine has
  shown, a person who raises the boost dial while driving gets a clutch that grows with it. A real clutch is fixed when
  it is fitted, and would slip under an engine tuned past it. Two ways:
  - **(a) As filed:** live. The torque seen keeps a part change (cams, boost, tune), and grows with what the engine
    makes. It never slips for want of size in a steady pull.
  - **(b) Fitted:** the capacity is set once from the build as it is opened (the torque seen at its own tune, frozen
    when the build has run a cycle at full pedal), and a part change after that does not grow it. An engine tuned past
    its clutch then slips, as a real one would. It wants a definition of "the build's own tune" (the build file's
    dials, not the live ones) and a case. Its own law and its own patch: not in d-clutch-hold.
  - **My recommendation is (a), as filed, now, and (b) as a card if the owner wants a tuned engine to outgrow its
    clutch.** No shipped build is tuned past its file at load, so (a) and (b) agree on every build a person opens.
- **The part `d-clutch-hold` leaves alone: the automatic's lock-up** (`lockCap`, still 1.35 × the estimate). On the
  turbo window the V6 pickup's engine makes 650 N m against its lock-up's 648, the hot vee 772 against 808, the pickup
  diesel 991 against 1,463.
  - Read with the gearbox set to manual: not in their own box. An automatic kicks down when floored, so its lock-up's
    load in a floored pull is another reading, not taken here.
  - **Proposed:** the lock-up on the same law (`lockCap` = the dry clutch's capacity), one line. It would be its own
    patch over `d-clutch-hold`, with a case on the V6 pickup in its own box, and VER's read. Not written.

## 4. Does anything tell a person the clutch is slipping?

**No word, lamp, temperature or readout.** Read from the code:
- The car's clutch has no temperature or wear. `car.flags` has no clutch bit.
- The DRIVE view's "CLUTCH" is the pedal (`cf.clutch`), and its "SLIPPER" lamp is the motorcycle's slipper clutch
  (`car.bikeFlags`).
- The telemetry `car.clutchSlip` has a UI label, but no view in `ui/`, `app/`, `shell/` or `content/` binds it.

**What a person does meet:**
- **The tach and the engine's note**, which follow the crank: they run up while the road speed does not. That is what
  N4 saw (3,000 to 3,500 rpm in 0.9 s where 3.8 is right).
- **The gearbox's whine**, whose pitch is the box's input speed (the crank's less the slip, `engine.fm`'s
  `ex.control16`): it stays with the road while the engine's note rises.
- So a slip is heard and seen as a flare, the way a slipping clutch feels in a real car, but nothing names it.
- **A card if the owner wants one:** a "CLUTCH SLIP" lamp on DRIVE, lit while the slip is over some 5 rad/s with the
  clutch pedal up and no shift under way, beside "SLIPPER". UI's owner's, not mine.

## What I have not done

- No patch, no case, nothing under `sim/` or `content/`. The pulls are one run each on the default engine, heat free.
  They are a probe in my scratch tree (`ClutchSweepProbe.cpp`, never committed).
- The lock-up's load in an automatic's own box is not measured.
- The source for 1.3 is patent literature, not a supplier's guide.

Sources (the search's, 31 Dec; read through its summary): [US 9,822,829](https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/9822829),
[US 6,824,483](https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/6824483),
[US 7,472,769](https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/7472769),
[US 9,421,965](https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/9421965).
