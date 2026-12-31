# d-clutch-capacity: the clutch is a guess from the engine's size, not from what it makes (card D, 31 Dec)

**A card for the lead, documents and scratch only: no patch.** The lead's 30 Dec 23:53, on N4's reckoning:
- (1) confirm it on `main` and on the 23, in each build's own box;
- (2) propose the mend, and say what else reads `peakTorque()`;
- (3) say what it changes for a person who has learned today's cars, and how large it is, for the window after the
  tables'.

The turbo window's side is d-clutch-turbo.md.

**In short:**
- **It is a fault of today's cars.** On `main` the rotary's clutch slips for good, and four more builds' engines are at
  their clutch's edge.
- **On the 23 seven builds slip for 2.6 to 4.9 s** in a floored pull in top gear, up to 72 rad/s, five of them
  unblown: the flat-plane V8 4.5, the V12, the two-stage cam, the air-cooled six, and the rotary.
- **Why:** the capacity is 1.35 × `peakTorque()`, an estimate from the displacement and the boost knob. It lies under
  the cited real engine's peak on twenty-seven of the thirty archetypes, by up to a half (the rotary's 156 against 290 to 315).
- **The mend I propose is content only:** the generator writes the field the car already reads (`car.clutchTorque`)
  from each archetype's cited peak, never under today's. Nothing under `sim/` moves, and nothing else that reads
  `peakTorque()` moves with it.

## 1. Confirmed on `main` and on the 23, in each build's own box (MEASURED, 31 Dec, 00:30 to 00:48 UTC)

**How it was read:**
- Each build is opened as the application opens it (the default engine, no seed), the heat free, one run a cell.
- In its own box: the manual, the sequential and the dual clutch on the paddles.
- Up the gears gently to the gear asked (sixth, or the top where there are fewer; and third, the gear of a pull
  through the torque's peak), settled at a steady 1,500 rpm, then floored to 92 % of the redline or 30 s.
- On each block: the brake torque (`engine.torque`, its mean over some 0.1 s), the capacity, and the clutch's slip.
  "Slips" means over 5 rad/s; the seconds are those over it.
- Trees by plain `git am`, sums as N4's: `main` (b8aa4a4, sim 45adf5c7, content b257829f); **the 23 with P's bake**
  (sim 42261eba, content 76837b54).
- The probe is scratch (`ClutchSweepProbe.cpp`, never committed).

**The builds that slip, in top gear:**

| build (box) | `main`: most N m against the clutch; the slip | **the 23**: most against the clutch; the slip |
|---|---|---|
| **rotary-twin-13** (manual, fifth) | 307 against 210: **slips for good**, 565 rad/s, from 1,549 rpm to the limiter, 6.6 s | 316 against 210: **for good**, 598 rad/s, 1,498 to 7,363 rpm, 4.9 s. In third the same: 393 rad/s from 2,517 rpm |
| **straight-six-twin-turbo-30** (dual clutch) | 570 against 553: 6 rad/s at 2,531 to 2,569 rpm, 0.09 s | 595 against 553: **46 rad/s, 2,361 to 2,988 rpm, 3.9 s** |
| **flat-plane-v8-45** (dual clutch, unblown) | 480 against 464: 3.9 rad/s, under 5 | 514 against 464: **72 rad/s, 4,951 to 5,903 rpm, 4.0 s** |
| **v12-65** (dual clutch, unblown) | 686 against 670: holds (0.2) | 729 against 670: **42 rad/s, 5,872 to 6,834 rpm, 2.6 s** |
| **two-stage-cam-20** (manual, unblown) | 206 against 206: 5.5 rad/s for 0.01 s | 213 against 206: **46 rad/s, 1,538 to 1,970 rpm, 3.2 s** |
| **air-cooled-flat-six-36** (manual, unblown) | 353 against 371: holds (3.3) | 370 against 371: **53 rad/s, 1,542 to 1,966 rpm, 3.4 s** (at the floor's first surge) |
| **"Try first" / turbo-four-20-gdi** (dual clutch; one engine) | 403 against 401: **8 rad/s, 2,319 to 2,762 rpm, 1.4 s** | 424 against 401: **17 rad/s, 2,203 to 2,773 rpm, 3.2 s** |
| **three-cylinder-10-turbo** (manual) | 182 against 185: **8 rad/s, 2,957 to 3,175 rpm, 1.1 s** | 189 against 185: 9 rad/s, 2,799 to 3,438 rpm, 3.7 s |

- **At the edge, slipping under 5 rad/s** (a margin of 1.00 to 1.08 on the 23): the hot hatch, the kei, the twin-cam
  roadster, the four-cam V8 (0.99 in third), the V10, the VR6, the five, the high-rev six.
- **Holding** (1.10 and over): the boxer, the 2.0 diesel, the big-bore, the small-block, the supercharged V8, the
  twin-turbo flat-plane, the NA rotary (its own field, 350).
- **In third** the margins are about the same, but the slips are smaller: the car's inertia through a lower gear lets
  the engine rise sooner. Only the rotary slips over 10 rad/s there.
- **Why the 23 is worse than `main`:** its engines make 2 to 7 % more (s1-cam-events and its maps). The clutch's
  estimate does not move with them.
- **NOT READ: the automatics (5) and the CVT.** My probe left them on lever 0, which is not drive in an automatic, so
  their pulls are not valid and I give none. Their figures with the gearbox set to manual (d-clutch-turbo.md): the hot
  vee 744 against its lock-up's 808; the V6 pickup 646 against 648; the pickup diesel 997 against 1,463. To read
  again, in drive.
- **The tractor** (eighteen-speed): 2,816 N m against 3,268, a margin of 1.16 (N4's held figure). Not pulled.

**What a person sees and hears while it slips:**
- No word, lamp or readout: d-clutch-turbo.md section 4.
- The tach and the engine's note run up while the road speed does not. The gearbox's whine stays with the road.
- On the six on the 23: four seconds of the revs climbing some 600 rpm ahead of the car, at full pedal in top gear.
  It is the "3,000 to 3,500 rpm in 0.9 s" N4 felt.
- On the rotary: the engine runs to its limiter in top gear while the car barely gathers speed.

## 2. `peakTorque()` against what the engine makes, on every archetype, and the mend

**What `peakTorque()` is:** `engine.fm:1835`, 1.6 × `mech.idleTq` × (1 + 0.8 b). `idleTq` is 0.6 MPa × the swept
volume / 4π; b is 0 for no boost, 0.35 + 1.05 × the boost dial for a turbo, 0.25 + 0.75 × it for a supercharger. A
four-stroke's torque by its size and its knob. It knows nothing of cams, revs, a rotary's or a two-stroke's cycle, or
what the bake found.

**What reads it** (read on `main`):

| reader | what it sets |
|---|---|
| `car.drive16` → the reference's own car (`car.fm:199`, model 0) | its clutch, 1.35 × it |
| `car.drive16` → the vehicle model (`vehicle.fm`, model 1) | the dry clutch (manual, sequential, dual clutch) 1.35 × it; an automatic's lock-up the same; its converter's band 1.5 × ratio × it; the launch helper's clutch |
| `car.drive16` → the motorcycle (`bike.fm`) | its clutch, 1.35 × it |
| `ex.control16` → the gearbox's whine (`voices.fm:116`) | its loudness by load, the brake torque over it |

It does not reach the starter (it uses `idleTq`) or the gearing (`gearTq`). A predictor reads neither.

**There is no baked torque curve in a shipped build's tables.** I looked for one, since the lead's message expected
it. A build's ECU maps are the cam map and the knock limit with their keys, and nothing of torque. But each archetype
has its real engine's peak torque, cited, in the validation's table (`content/validation/archetypes/generate.py`, `T`,
the third pair: the range the build is held to, with its sources). That is the figure to size a clutch on.

**The table**: the estimate and today's clutch on `main`; what the engine makes on the 23 (the most of the two pulls,
top and third); and the mend.

| build | box | the estimate, N m | the clutch today | the real engine's peak, cited (the validation's T) | what it makes on the 23 (most of two pulls) | today's margin on the 23 | PROPOSED: 1.35 x the larger of the cited top and the estimate | its margin on the 23 | on the turbo window: made, margin |
|---|---|---|---|---|---|---|---|---|---|
| air-cooled-flat-six-36 | manual | 275 | 371 | 300-320 | 375 | 0.99 | 430 | 1.15 |  |
| big-block-74-pushrod-v8 | automatic | 568 | 767 | 510-540 | not read | - | 767 (today's: 1.35 x cited top would be 730) | - |  |
| big-bore-70-pushrod-v8 | manual | 536 | 723 | 630-645 | 672 | 1.08 | 870 | 1.29 |  |
| boxer-four-turbo-unequal | manual | 338 | 456 | 380-410 | 416 | 1.10 | 550 | 1.32 | 411: 1.34 |
| diesel-20-common-rail | manual | 319 | 430 | 320-380 | 334 | 1.29 | 510 | 1.53 | 334: 1.53 |
| economy-four-15 | CVT | 114 | 154 | 135-156 | not read | - | 210 | - |  |
| first | dual clutch | 297 | 401 | 335-370 | 424 | 0.95 | 500 | 1.18 | 404: 1.24 |
| flat-plane-v8-39-twin-turbo | dual clutch | 608 | 821 | 760-805 | 776 | 1.06 | 1090 | 1.40 | 795: 1.37 |
| flat-plane-v8-45 | dual clutch | 344 | 464 | 520-560 | 525 | 0.88 | 760 | 1.45 |  |
| four-cam-v8-50 | manual | 385 | 520 | 520-575 | 526 | 0.99 | 780 | 1.48 |  |
| hot-hatch-16-16v | manual | 121 | 164 | 142-147 | 163 | 1.00 | 200 | 1.23 |  |
| inline-five-turbo-rally | sequential | 347 | 468 | 380-520 | 449 | 1.04 | 700 | 1.56 | 445: 1.57 |
| kei-660-triple-turbo | manual | 76 | 103 | 100-110 | 103 | 1.00 | 150 | 1.46 | 100: 1.50 |
| pickup-diesel-67-inline-six | automatic | 1084 | 1463 | 1000-1470 | 997 (manual) | 1.47 | 1980 | 1.99 | 991: 2.00 |
| pushrod-v6-38 | automatic | 290 | 391 | 300-330 | not read | - | 450 | - |  |
| rotary-twin-13 | manual | 156 | 210 | 290-315 | 319 | 0.66 | 430 | 1.35 | 315: 1.37 |
| rotary-twin-na-side-port | manual | 100 | 350 (its own field) | 205-220 | 238 | 1.47 | 350 (its own field, kept) | 1.47 |  |
| small-block-57-carb | manual | 438 | 591 | 340-385 | 481 | 1.23 | 591 (today's: 1.35 x cited top would be 520) | 1.23 |  |
| straight-six-32-high-rev | manual | 248 | 335 | 355-375 | 328 | 1.02 | 510 | 1.55 |  |
| straight-six-twin-turbo-30 | dual clutch | 410 | 553 | 450-600 | 595 | 0.93 | 810 | 1.36 | 594: 1.36 |
| supercharged-v8-62 | manual | 704 | 951 | 720-780 | 795 | 1.20 | 1050 | 1.32 |  |
| three-cylinder-10-turbo | manual | 137 | 185 | 170-210 | 189 | 0.98 | 280 | 1.48 | 192: 1.46 |
| turbo-four-20-gdi | dual clutch | 297 | 401 | 335-370 | 424 | 0.95 | 500 | 1.18 | 404: 1.24 |
| twin-cam-roadster-18 | manual | 140 | 190 | 155-172 | 190 | 1.00 | 230 | 1.21 |  |
| twin-turbo-hot-vee-v8-40 | automatic | 598 | 808 | 700-850 | 744 (manual) | 1.09 | 1150 | 1.55 | 772: 1.49 |
| two-stage-cam-20 | manual | 153 | 206 | 205-220 | 216 | 0.95 | 300 | 1.39 |  |
| v10-52 | dual clutch | 398 | 537 | 520-570 | 535 | 1.00 | 770 | 1.44 |  |
| v12-65 | dual clutch | 496 | 670 | 680-730 | 736 | 0.91 | 990 | 1.35 |  |
| v6-35-na | automatic | 264 | 356 | 335-365 | not read | - | 490 | - |  |
| v6-35-twin-turbo-pickup | automatic | 480 | 648 | 630-700 | 646 (manual) | 1.00 | 950 | 1.47 | 650: 1.46 |
| vr6-28 | manual | 213 | 288 | 230-240 | 277 | 1.04 | 320 | 1.16 |  |


- **The estimate is under the cited range on twenty-seven of the thirty archetypes**, by up to a half: the flat-plane 4.5 344 against
  520 to 560; the rotary 156 against 290 to 315; the V12 496 against 680 to 730.
- It is over the range on two: the big-block (568 against 510 to 540) and the small-block (438 against 340 to 385).
  It is within it on one, the pickup diesel.
- **The mend's margin on the 23:** 1.15 to 1.56 on every manual and dual clutch read, and the six 1.36. The lowest are
  the air-cooled six 1.15, the VR6 1.16, "Try first" and the turbo four 1.18, and the small-block 1.23 (its own today's
  kept, since its engine on the 23 makes 481 against a cited top of 385: the sim's engine over its source).

**THE MEND I PROPOSE: (A) a field the build sets, from its source.**
- `generate.py` writes `car.clutchTorque` = 1.35 × the larger of the cited top and today's estimate, rounded to
  10 N m, for every archetype that does not set its own (the NA rotary keeps its 350).
- `first.json` gets the turbo four's 500.
- **What it moves:** the vehicle model's dry clutch, an automatic's lock-up (`lockCap` follows `clutchCap`), and the
  launch helper (it takes the field where one is set).
- **What it does not move:** the converter's band, the whine's loudness, the reference's own car, the motorcycle (no
  archetype is one), and builds without the field. User builds and the `cars/` and combo builds keep today's estimate.
- **Nothing under `sim/` moves.** No bake key moves either: the keys read the engine, valve, intake, exhaust, boost,
  fuel and ECU fields, not the car's (`host/src/Bake.cpp`).
- **It is a fitted clutch.** It is sized once, on what the build's own engine is rated at, as a maker sizes one; the
  1.35 is within the 1.3 the patent literature gives (d-clutch-turbo.md section 3). An engine tuned past it in the
  editor slips, as a real one would.

**(B), already filed: `d-clutch-hold`** (VER2: GO, ad473481). Its live law sizes on the torque the engine has shown.
- With (A) in, (B) still sizes every build without the field: user builds, `cars/`, combos.
- With (A) and not (B), those builds keep today's guess.

**My recommendation: (A) and (B) together.** Shipped builds get a clutch fitted from their source; anything a person
makes gets one from what its engine shows. If only one goes in the window after the tables', (A): it is content only,
and it mends every shipped build.

## 3. What it changes for a person who has learned today's cars

**Not measured for (A).** The nearest measurement is `d-clutch-hold`'s table of 43 (d-clutch-hold.md), whose clutch
also grows where the estimate was low. What it showed, and what to expect of (A), whose clutch is at or over (B)'s on
most builds:

- **Launches.** Where the clutch was smaller than the engine, the car launched on a slipping clutch. With a clutch
  that holds, the tyres take the torque.
  - On (B) the rotary reached 100 km/h 47 % sooner. The four-cam was 8 % slower, from more wheelspin in fourth and
    fifth. Thirty-odd others moved by 2 % or less.
  - Under (A) I expect the same signs, larger where (A)'s clutch is the larger. **To be measured before (A) is
    filed:** the table of 43 on (A), the default engine first.
- **A dumped clutch.** A larger clutch bites harder: more wheelspin, and in a tall gear the engine stalls sooner.
  `engine.stall` ("a clutch dumped at idle in a tall gear stalls the engine") must still pass, and will be read.
- **The limiter's bounce.**
  - Today a slipping clutch at full pedal lets the engine sit at its limiter apart from the road (the rotary).
  - With a clutch that holds, the limiter's cut reaches the wheels: the car surges against the cut in the gear where
    it meets the limiter, as a real one does.
  - Not measured.
- **The closings.** A gear change closes at the larger capacity, so it is shorter: less of the revs-falling half
  second (d-clutch-hold.md: 0.79 s on today's estimate, 0.55 on (B), 0.22 on a clutch three times the size).
- **Top-gear pulls** stop flaring on the seven builds in section 1. The six on the 23 reaches 3,500 rpm from 3,000 in
  some 3.4 s, not the flare.

## How large, for the window after the tables'

- **(A), content only:**
  - `generate.py`: some 10 lines (the field written from `T`, never under the estimate, the NA rotary's kept);
  - the 31 archetype files and `first.json` regenerated, one field each;
  - no bake;
  - tests:
    - a case that every shipped car build's clutch holds its engine in a top-gear pull, a nightly entry (my probe as
      a case, with its breaks);
    - the content's own checks;
    - the cases that read a clutch's figures, read again: `engine.stall`, `engine.launch`, the launches;
  - the tier, and the census (its window drives no car: I expect 0 of 306 by its hash, a lower bound).
  - One commit.
  - Before it is filed: the table of 43 on it, and the automatics read in drive.
- **(B)** is filed already (`d-clutch-hold`, ad473481). It goes on plainly over the 23 (sim ee4c257d) and over the
  turbo window (20634c05).
- **The automatics' lock-up:** with (A) it follows the field, so (A) mends it for shipped builds. With (B) alone it
  stays on the estimate (d-clutch-turbo.md).

## What I have not done

- No patch; nothing under `sim/`, `content/` or `tests/`. One run a cell, on the default engine, heat free.
- The automatics and the CVT are not read in their own boxes.
- What (A) changes for a person is not measured: section 3 says what to read first.
