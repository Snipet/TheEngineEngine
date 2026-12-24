# N2: "the gate": the poppet's push, the gate loop's hunting, the vanes at idle (one page, one census, one window)

23 Dec, from 16:30 UTC (`date -u`). The lead's ruling (16:05, 16:24): the three are one family, the turbine's flow
control, and are designed together. They land in or after P's "bake made steady" window, with one bake of the
boosted builds. This page is a DESIGN with its measures; no code is filed. The files are mine: sim/boost/machine.fm
(and, for (3), possibly sim/ecu's boost target).

The measures behind it:
- n2-boost-cut.md §6 (the push), §9 (the idle);
- n2-boost-hunt.md (the hunts);
- diesel-idle.md §7 (the vanes' take).

## 1. The poppet's push (`kFace`, machine.fm:647; used at :1340-1341 and :1371-1376)

**Today:** `push = 0.03 × (housing − outside)` is added to the actuator's boost signal against its spring. The file
calls 0.03 "judgement". It holds a half-size turbine's gate shut against 3 bar in a free rev, and that is the owner's
click (n2-boost-cut.md §6).

**The law, sourced.** Deere & Company (not GM: corrected, §2e part 5), US 9,835,094 B2, eqs. 72 to 76 (read in full): the gate's balance takes the drop across the
valve times the seat's area, scaled by the levers, against the actuator's pressure times the diaphragm's area. As an
equivalent boost:

    k = (A_seat / A_diaphragm) × (r_valve / r_actuator) ≈ (d_seat / d_diaphragm)² × lever ratio

BorgWarner's EFR guide (p. 30) confirms the effect qualitatively: a soft-sprung gate "will blow open when exposed to
turbine inlet pressures prior to when it is commanded".

**The arithmetic, dimension by dimension** (each read in full; texts in scratchpad/dl4/):

| dimension | value | read in |
|---|---|---|
| internal gate seat, small | 20 mm | Edling Huvén, KTH MSc MMK 2010:81, p. 22 (a Scania gate: "the wastegate opening has a diameter of 20mm"; its lever "designed so that the force on one side of the lever is the same as the other side"; §2e part 5) |
| internal gate port, EFR | 31 and 36 mm (heads 36 and 42) | BorgWarner EFR Technical Training Guide, pp. 25-26 |
| internal actuator, aftermarket | 57 and 76 mm outer diameter | Turbosmart vIWG sheet ("Actuator/Valve ratio: Turbo dependant") |
| lever | 1:1 | Edling Huvén, as above |

- k at a 1:1 lever: (20/76)² = 0.069 at the lowest, (36/57)² = 0.40 at the highest. A 2.0 L-class gate (25 mm seat)
  against a 60 mm effective diaphragm gives (25/60)² = **0.17**. The diaphragm's effective diameter is smaller than
  its housing's outer one, so these are low by that.
- **No maker's k is published** in what was read.
- The bracket is 0.07 to 0.40. Today's 0.03 lies under all of it.

**One constant, or each build's own** (the lead's (ii)):
- Each build already has its gate's seat: `dg`, stated or matched to its flow (machine.fm:613).
- But no build has an actuator. A per-build k would need a diaphragm the build does not state, and inventing one per
  build is a second unsourced number.
- Real actuators grow with their gates: the 57 and 76 mm units serve different turbos, and the ratio is "turbo
  dependant". So a fixed diaphragm against each build's seat would overstate big gates.
- **Proposed: one constant, 0.17** (the 2.0 L-class geometry above, a 1:1 lever), until builds carry an actuator
  size. That would be a spec field, the lead's to place. It is chosen from the geometry: the click is gone from 0.1
  up (n2-boost-cut.md §6), so the click does not pick 0.17 out of 0.1 to 0.4.
- VER reads the sources a second time when it is filed.

## 2. The gate loop's hunting (n2-boost-hunt.md)

- **Today:** one set of gains for every build, set against the turbo four (P 0.15 over a feed-forward; VGT P 0.5,
  I 1/s; machine.fm:1302-1345).
- **Held, four points hunt for good:** the turbo four at 6700 rpm (24.7 kPa on 77), the flat-plane twin-turbo V8 at
  2787 (21 on 118), the rotary at 4127 (15 on 67), the 2.0 CR at 3940 (10.6 on 167). Three top points stand far under
  their boost: the rally five, the kei, the V6 pickup.
- **What `kFace` 0.17 does to those seven** (measured 16:3x to 16:5x UTC; C's held meter, cycle-mean swing at 20 to
  26 s, three copies 0 and ±0.04 K; scratch sim with only `kFace` moved):

  | point | swing (kPa), kFace 0.03 | swing (kPa), kFace 0.17 | held boost (kPa), 0.03 → 0.17 |
  |---|---|---|---|
  | turbo four, 6700 rpm | 24.8 24.7 24.5 | **37.8 37.6 36.8** | 77 → 80 |
  | rotary, 4127 rpm | 15.3 15.1 15.4 | **21.8 22.1 21.8** | 67 → 68 |
  | flat-plane twin-turbo V8, 2787 rpm | 21.4 20.8 20.8 | 20.7 20.5 21.2 | 118 → 118 |
  | 2.0 CR, 3940 rpm (VGT: the gate is a relief only) | 10.9 10.7 10.3 | 10.9 10.7 10.3 | 167 → 167 |
  | rally five, 6900 rpm (a low top point) | 0.8 | 0.8 | 24 → 24 |
  | kei, 7700 rpm (a low top point) | 0.6 0.5 0.6 | 0.4 0.6 0.5 | **20 → 17** |
  | V6 pickup, 5900 rpm (a low top point) | 0.4 | 0.4 | 15 → 15 |

  **Read (measured):**
  - **The push alone makes two hunts worse:** the turbo four by half again (24.7 → 37.4 kPa), the rotary by 45 %.
  - **It lowers one low top point further:** the kei, 20 → 17 kPa.
  - The housing's pressure through the push is a second path round the gate's loop: more pressure, more lift, less
    pressure. With today's gains it adds to the loop's gain where the loop already hunts.
  - **So the push cannot land without the gate loop's mend.** The lead's ruling is borne out by measure: one page, one
    window.
  - The three low top points are not the gate's hunt (swings under 1 kPa). They are boost the turbine cannot make at
    the redline: their own trace, not done.
- **Which part of the loop hunts** (measured 16:5x to 17:1x UTC; C's held meter, three copies; scratch sims, one change
  each):

  | point | as shipped | kFace 0.17 | 0.17, proportional gains ×0.5 | 0.17, gains ×0.25 | loop open (duty = feed-forward only), kFace 0.03 | loop open, kFace 0.17 |
  |---|---|---|---|---|---|---|
  | turbo four, 6700 rpm | 24.7 kPa (boost 77) | 37.4 (80) | 39.8 (81) | 41.5 (81) | **1.5 (91)** | **1.0 (162)** |
  | rotary, 4127 rpm | 15.3 (67) | 21.9 (68) | 18.5 (69) | 14.7 (69) | **2.0 (67)** | 2.6 (71) |
  | flat-plane twin-turbo V8, 2787 rpm | 21.0 (118) | 20.8 (118) | 20.9 (118) | 20.9 (118) | **20.7 (118)** | 20.9 (118) |
  | 2.0 CR, 3940 rpm (VGT) | 10.6 (167) | 10.6 (167) | 10.7 (167) | 10.9 (166) | not run (VGT loop) | |

  **Read (measured):**
  - **The turbo four's and the rotary's hunts are the loop's,** since they go with the loop opened. They are **not its
    proportional gain's**: a half and a quarter of it leave the turbo four's hunt as large or larger. What remains is
    the integral. It acts only within 10 % of the target and is bled over 0.3 s outside that window
    (machine.fm:1342-1345). That is a switched law: a decision taken as the boost crosses a line, the week's family of
    corner. **Suspected, not yet isolated:** the window's switch, not the integral's rate.
  - **The flat-plane twin-turbo V8's hunt is the plant's own:** 20.7 kPa with the loop open. The gate's mechanical loop
    (spring, span, poppet push, 40 ms lag) and the shaft ring by themselves, as machine.fm:644's comment records of an
    earlier gate. Or its two turbos interact. Not traced.
  - **The feed-forward reads `kFace` too** (:1340-1341). With 0.17 and the loop open, the turbo four's boost runs to
    162 kPa against 91. The feed-forward adds duty to cancel the push it now sees, so the push and the feed-forward
    must change together, and the feed-forward's law be checked against the actuator's.
  - The 2.0 CR's VGT hunt (10.6 kPa) does not move with the proportional gain either. Its loop opened is not run yet.

- **Mend design, in this order** (each a measure before a line):
  1. the turbo four's and the rotary's: isolate the integral's window switch, then replace it with a continuous law
     (an anti-windup that does not switch on a line), the gains then read from each point's plant by a published rule;
  2. the flat-plane's: trace the open-loop ring (the gate's own loop against the shaft, or the pair);
  3. the 2.0 CR's VGT: the same open-loop test on its loop;
  4. `kFace` from the geometry with the feed-forward made consistent with it;
  5. the held census.

- **The first run of the loop's design, written before it ran** (16:4x UTC). Two variants of the wastegate loop
  (machine.fm:1342-1346), each with `kFace` 0.17:
  - **(i) no integral:** u = ff + 0.15 e, to isolate the integral;
  - **(ii) a continuous window:** the integral's weight w = 1 − smoothstep((e − 0.05) / 0.10), from 1 at e ≤ 0.05 to 0
    at e ≥ 0.15. The integral grows at w × e and bleeds at (1 − w) over 0.3 s. Today's step at e = 0.1 is gone; the
    bounds are as today.

  **Predictions** (C's held meter, 20 to 26 s, three copies; the shipped and kFace-0.17 rows above for comparison):

  | point | (i) no integral | (ii) continuous window |
  |---|---|---|
  | turbo four, 6700 rpm (37.4 kPa at 0.17) | under 3 kPa; boost under its target by the P's steady error | under 8 kPa: the switch removed, the integral's slow gain left |
  | rotary, 4127 rpm (21.9) | under 4 kPa | under 8 kPa |
  | flat-plane twin-turbo V8, 2787 rpm (20.8) | unchanged, 19 to 23 kPa (it rings with the loop open) | unchanged |
  | 2.0 CR, 3940 rpm (10.6; VGT, another loop) | unchanged | unchanged |
  | the mild six's tour cut (X's meter; 2.66 to 3.48 as shipped, 1.50 to 1.71 at kFace 0.2) | 1.4 to 2.0 | 1.4 to 2.0 |

- **The first run, measured** (16:5x UTC; C's held meter, 20 to 26 s; kFace 0.17 in each row; the copies differ by
  dT 0 and ±0.04 K and agree within 1.5 kPa).

  **The predictions failed for the integral: it is not the cause.**

  | point | as at 0.17 | (i) no integral | (ii) continuous window |
  |---|---|---|---|
  | turbo four 6700 | 37.4 | **57.7** (mean 111 kPa) | 37.8 (mean 80) |
  | rotary 4127 | 21.9 | 18.5 | 21.7 |
  | flat-plane 2787 | 20.8 | 20.7 | 20.8 |
  | 2.0 CR 3940 | 10.6 | 10.7 | 10.7 |

  **The plant, by a held duty step.** The duty was held at U0 and stepped by 0.05 (the loop out; turbo four 6700,
  rotary 4127):
  - At a held duty the plant is quiet: swings 3.8 to 5.9 kPa (turbo four) and 2.7 to 4.8 (rotary).
  - Its gain is 52 to 90 kPa per unit duty (turbo four; U0 0.1 to 0.4) and 36 to 75 (rotary).
  - It settles in some 0.15 s, with no dead time a 10 ms row resolves.
  - So the loop's own gain at the target, 0.15 / tg x 70 kPa, is about 0.13. That cannot ring a first-order plant.

  **The cause, measured: the feed-forward's push term.** `ff = 1 - (gateSpring - push0) / tg` reads the housing's
  pressure at every control step. With the gate on its stops, that is a second, fast loop: housing pressure → push0 →
  ff → duty → gate. The physical push on the poppet opens the gate as the housing pressure rises; the ff's copy of
  it shuts the gate by signal / tg as much. In the traces the gate swings its whole travel (0.25 to 1.0) at about
  1.2 Hz, while the duty's own term moves it 0.01.

  | variant (kFace 0.17) | turbo four 6700 | rotary 4127 | flat-plane 2787 | kei 7700 |
  |---|---|---|---|---|
  | ff without push0 | 0.6 (boost 61) | 0.6 (49) | **0.5** (109) | 0.4 (15) |
  | push0 low-passed 0.3 s, integral (ii) | **0.6** (73) | **0.7** (70) | 20.8 (119) | 0.5 (18) |
  | push0 low-passed 1.0 s | 0.6 (73) | 0.9 (70) | 20.9 (118) | 0.4 (18) |
  | push0 low-passed 3.0 s | 0.6 (73) | 0.8 (70) | 20.6 (119) | 0.4 (18) |

  - The turbo four's target at 6700 rpm is some 76 kPa by its taper: 1.2 bar to 4500 rpm, 0.7 by 7000.
  - The low-passed push holds 73 kPa with a swing of 0.6; the same loop with the fast push held a mean of 80 with
    a swing of 37.
  - Without push0, the ff opens the gate too far. The steady error is then left to the integral, whose window stays
    shut (the error is over 0.15).

  **The flat-plane is not the loop: it is the compressor's deep surge.** It was measured with push0 low-passed, so
  the gate sits shut (0.01 to 0.05):
  - the compressor's flow goes −0.04 to +0.26 kg/s at 14 Hz (period 0.07 s);
  - the surge flag (boost.flags 1) is set in half of each cycle;
  - the ratio swings 1.97 to 2.36.

  With the gate at 0.12 (ff without push0: boost 109 kPa) the flow holds 0.098 kg/s, with no flag and no swing. So
  at 2787 rpm its pair cannot hold more than about 115 kPa of its 130 target left of surge. This is a matching
  question (the matching rule's rated point; task (20), the surge-line cap of (b)), not the gate's.

  **The mild six's tour cut**, X's meter, over five copies: 1.43 to 1.81, with both kFace 0.17 and kFace 0.17 plus
  push0 low-passed 1.0 s. That is inside the 1.4 to 2.0 predicted. The free rev's gate is shut, so the loop law does
  not reach it.

  **What the mend becomes, for the lead's ruling:**
  - (a) kFace 0.17 (§1);
  - (b) the ff's push0 low-passed. The time constant is the open question; a source is wanted. Measured, 0.3 to
    3 s all serve, and the gate's own 40 ms actuator lag sets a floor some ten times under them;
  - (c) the integral's window made continuous, (ii). Measured, it changes nothing at these points, but the switch
    remains a discontinuity in the law;
  - the gains stand: the measured loop gain is low, and the hunt was never theirs.

  To measure next: the held census on all builds; the spools (first.json's tip-in, the 133 kPa peak); and the
  2.0 CR's VGT loop with its loop opened.

- **The lead's rulings** (16:56): (a) kFace 0.17, yes, with VER's second reading. (b) push0 low-passed, yes in kind,
  with the constant chosen by what it stands for and the transients measured first. (c) not in this patch.

- **What the slow feed-forward stands for: a maker's source.** US 8,572,961 B2, "Turbocharger control" (Ford Global
  Technologies; Karnik, Buckland), read at patents.google.com:
  - "Feed-forward control 1010 may include a static feed-forward term and/or a dynamic feed-forward term."
  - "The static feed-forward term may calculate a feed-forward component from one or more engine operating
    conditions, including the desired boost, for example."
  - "Mapping to a wastegate duty cycle may include using look-up tables or calculating the wastegate duty cycle."

  So a production feed-forward is a function of the operating point (the speed, the target), not of a sensor in the
  turbine's housing. That text says nothing of learning or slowness. (The Linköping texts the search offered, a
  thesis and an ECOSM 2009 paper, answer 404 at their new address and were not read.)

- **The transients, measured before anything is filed** (17:10 UTC; a scratch probe `[.n2trans]`).
  - The probe runs three cases on each wastegated build:
    - a tip-in at half the redline, pedal 0.15 to 1;
    - a pull from 0.3 to 0.95 of the redline in 8 s;
    - a shift: held at 0.85 of the redline, a lift for 0.3 s while the dyno drops the speed to 0.6.
  - Boost is read against the target row by row: ecu.boostTarget where the ECU gives one, the spec's otherwise.
  - "Shipped" is today's tree; the other columns are kFace 0.17 plus push0 low-passed over the constant shown.
  - Builds left out: five with no target (boost/turbo-four, boost/twin-turbo-v8 and the three combo turbos read 0
    for it), and first.json, which reads the same as the turbo four to the digit.

  **tip-in at half the redline: seconds to 95 % of the target** (kFace 0.17 in every column but the first; the column is push0's time constant)

  | build | shipped | 1.5 s | 0.6 s | 0.3 s |
  |---|---|---|---|---|
  | boxer-four-turbo-unequal | 1.51 | 1.97 | 1.53 | 1.51 |
  | flat-plane-v8-39-twin-turbo | 0.98 | 1.54 | 1.01 | 0.98 |
  | inline-five-turbo-rally | 0.99 | 1.29 | 1.00 | 0.99 |
  | kei-660-triple-turbo | 0.45 | never | never | never |
  | rotary-twin-13 | 0.35 | 2.62 | 1.24 | 0.70 |
  | straight-six-twin-turbo-30 | 0.95 | 1.27 | 0.96 | 0.95 |
  | three-cylinder-10-turbo | 1.00 | 1.42 | 1.02 | 1.00 |
  | turbo-four-20-gdi | 0.65 | 1.23 | 0.68 | 0.66 |
  | twin-turbo-hot-vee-v8-40 | 0.96 | 1.69 | 1.00 | 0.97 |
  | v6-35-twin-turbo-pickup | 1.14 | 1.99 | 1.38 | 1.17 |

  **tip-in: most over the target, kPa** (kFace 0.17 in every column but the first; the column is push0's time constant)

  | build | shipped | 1.5 s | 0.6 s | 0.3 s |
  |---|---|---|---|---|
  | boxer-four-turbo-unequal | 6.4 | 5.4 | 5.3 | 4.6 |
  | flat-plane-v8-39-twin-turbo | 22.9 | 5.6 | 6.9 | 7.6 |
  | inline-five-turbo-rally | 14.0 | 3.2 | 3.3 | 4.3 |
  | kei-660-triple-turbo | 14.2 | -8.2 | -8.2 | -8.2 |
  | rotary-twin-13 | 9.5 | 4.1 | 4.4 | 4.0 |
  | straight-six-twin-turbo-30 | 14.3 | 4.8 | 5.4 | 5.4 |
  | three-cylinder-10-turbo | 10.2 | 6.4 | 6.6 | 5.9 |
  | turbo-four-20-gdi | 21.9 | 7.7 | 9.2 | 8.7 |
  | twin-turbo-hot-vee-v8-40 | 25.0 | 5.5 | 7.2 | 7.3 |
  | v6-35-twin-turbo-pickup | 5.7 | 2.7 | 3.0 | 4.2 |

  **shift (lift 0.3 s, 0.85 to 0.6 of the redline): most over the target after it, kPa** (kFace 0.17 in every column but the first; the column is push0's time constant)

  | build | shipped | 1.5 s | 0.6 s | 0.3 s |
  |---|---|---|---|---|
  | boxer-four-turbo-unequal | 19.3 | 15.5 | 15.4 | 15.4 |
  | flat-plane-v8-39-twin-turbo | 51.3 | 26.7 | 19.5 | 18.3 |
  | inline-five-turbo-rally | 27.0 | 21.0 | 20.8 | 21.0 |
  | kei-660-triple-turbo | 33.5 | 7.9 | 7.9 | 7.9 |
  | rotary-twin-13 | -2.6 | -10.1 | -12.5 | -10.3 |
  | straight-six-twin-turbo-30 | 37.2 | 23.6 | 18.9 | 16.9 |
  | three-cylinder-10-turbo | 31.2 | 23.4 | 19.3 | 19.4 |
  | turbo-four-20-gdi | 47.2 | 23.4 | 19.1 | 18.8 |
  | twin-turbo-hot-vee-v8-40 | 47.3 | 27.5 | 19.3 | 19.3 |
  | v6-35-twin-turbo-pickup | 28.9 | 19.4 | 17.7 | 17.7 |

  **pull (0.3 to 0.95 of the redline in 8 s): most over the target, kPa** (kFace 0.17 in every column but the first; the column is push0's time constant)

  | build | shipped | 1.5 s | 0.6 s | 0.3 s |
  |---|---|---|---|---|
  | boxer-four-turbo-unequal | 8.8 | 9.2 | 8.2 | 7.9 |
  | flat-plane-v8-39-twin-turbo | 17.2 | 5.5 | 6.2 | 6.1 |
  | inline-five-turbo-rally | 32.8 | 28.5 | 29.0 | 28.5 |
  | kei-660-triple-turbo | 15.2 | 13.1 | 13.1 | 13.1 |
  | rotary-twin-13 | 12.4 | 5.1 | 7.0 | 7.4 |
  | straight-six-twin-turbo-30 | 7.3 | 5.0 | 5.2 | 6.5 |
  | three-cylinder-10-turbo | 9.2 | 10.6 | 9.5 | 9.1 |
  | turbo-four-20-gdi | 11.2 | 12.8 | 11.9 | 11.1 |
  | twin-turbo-hot-vee-v8-40 | 15.2 | 5.6 | 6.3 | 6.1 |
  | v6-35-twin-turbo-pickup | 5.4 | 4.1 | 4.1 | 4.8 |

  **Read (measured):**
  - **The constant is not free on a ramp.** On the held points 0.3 to 3 s read alike; on the tip-in they do not.
    - At 1.5 s (a decade over the plant's 0.15 s settle, the rule as stated) every build reaches its target later
      than shipped: by 0.3 to 0.9 s, and the rotary by 2.3 s.
    - At 0.3 s the reach is the shipped one within 0.03 s on every build but the rotary (0.70 against 0.35).
    - At 0.6 s it is within 0.05 s except the rotary (1.24) and the V6 pickup (1.38 against 1.14).
  - **The overshoots fall at every constant.** Tip-in: flat-plane 22.9 → 5.6 to 7.6 kPa, turbo four 21.9 → 7.7 to
    9.2, hot vee 25.0 → 5.5 to 7.3. Shift: flat-plane 51.3 → 18.3 to 26.7, turbo four 47.2 → 18.8 to 23.4. The pull
    rises by no more than 1.6 kPa anywhere (turbo four 11.2 → 12.8 at 1.5 s; 11.1 at 0.3 s).
  - So the transients choose the constant. 0.3 s, twice the plant's settle, keeps the reach and cuts the overshoot
    as much as 1.5 s does. "Slow beside the plant" by a decade costs a second of reach.
  - **Two costs that do not follow the constant, kFace's own:**
    - **the kei's tip-in** stops at 55.1 kPa of 64.2 at every constant, against reaching it in 0.45 s shipped;
    - **the rotary's shift** recovers to 46 to 48 kPa of 70 in the 6 s, against 56.6 shipped.

    Suspected, not traced: the kei's spring is 10 kPa (P's design: "a low spring under a duty"). At kFace 0.17 the
    poppet's push alone may open the gate past what any duty can close. Both errors stand over the integral's 10 %
    window, so nothing trims them. That would be a case where the window's edge shows ((c)'s own patch).
  - ~~Unexplained, alike before and after: at the pull's top end every build stands far under its target.~~
    **Retracted, measured (17:34 UTC): the probe's own artifact.**
    - On the 8 s sweep the dyno overruns 0.95 of the redline into the limiter: the boxer at 6982 rpm, ECU flags 3
      (limiter, fuel cut), in the last 0.3 s.
    - The probe's "end" and "under" read that cut. Up to it, all three builds traced hold their targets through the
      sweep:
      - the boxer 96 to 104 kPa of 100, from 3800 to 6837 rpm, the gate opening 0.03 to 0.32;
      - the turbo four on its taper, 72 to 91 against 72 to 88;
      - the hot vee 118 to 123 of 120.
    - With sweeps of 16 and 32 s, which end short of the limiter, the end reads 101.8 / 100.3 (boxer), 71.7 / 77.1
      against 72.4 / 74.0 (turbo four) and 118.8 / 121.2 of 120 (hot vee).
    - So the pull's "under" column above means nothing, and its "over" stands (the cut only lowers boost). The
      tip-in and the shift do not reach the limiter.

  **The two costs traced** (17:17 UTC; kFace 0.17 alone on today's tree, no low-pass; content copies in the scratchpad
  with only `boost.gateSpring` changed):

  | case | shipped (kFace 0.03) | kFace 0.17 | 0.17, spring × 1.5 | 0.17, spring × 2 |
  |---|---|---|---|---|
  | kei tip-in: s to target / end kPa (target 64.2) | 0.45 / 67.6 | never / 55.1 | 0.48 / 67.3 | 0.45 / 67.1 |
  | rotary tip-in: end kPa (target 70) | 72.5 | 62.0 | 55.8 | 70.5 |
  | rotary shift: end kPa (target 70) | 56.6 | 46.9 | 65.6 | 75.6 |

  - **Measured: both are kFace's alone,** the same with and without the low-pass.
  - **Measured: both are the spring against the poppet's push.** A stiffer spring restores the target; the kei's
    10 kPa is P's judgement spring.
  - **The arithmetic** (house pressures are the 0.2 s smoothed telemetry, abs):
    - the kei holds its housing at 145 kPa, so the push at 0.17 is about 7.5 kPa against a 10 kPa spring. Near the
      duty's cap the push alone holds the gate 0.11 open;
    - the rotary holds 230 to 290 kPa, so the push is 22 to 32 kPa against 50.
  - **The rotary's shift falls short already as shipped** (56.6 of 70), so part of its cost is old, and not this
    change's.
  - **So (a) is not a constant alone.** Every build's spring was chosen (judgement) while the poppet pushed at 0.03;
    at 0.17 the springs that sit low against their housing's pressure open early.
  - Filing (a) needs, with it, the springs re-read against the push at each build's own target. That touches content
    and baked values, so it is for the lead's ruling. Those are the builds where the push at target is a large share
    of the spring: the kei and the rotary measured; the others not yet listed. The listing is the next measure.

  **The springs against the push at 0.17, listed** (17:25 UTC; kFace 0.17 alone; C's held meter's points, full load,
  20 to 26 s means). The push is 0.17 × (the housing's smoothed pressure − ambient). Its share of the spring is
  sorted high to low; a share near 1 opens the gate whatever the duty.

  | build | rpm | boost kPa | spec target | housing kPa abs | spring kPa | push kPa | push / spring | gate |
  |---|---|---|---|---|---|---|---|---|
  | kei-660-triple-turbo | 7700 | 17 | 65 | 165 | 10 | 10.8 | 1.08 | 0.64 |
  | kei-660-triple-turbo | 3233 | 39 | 65 | 143 | 10 | 7.0 | 0.70 | 0.02 |
  | rotary-twin-13 | 7700 | 42 | 70 | 294 | 50 | 32.8 | 0.66 | 0.00 |
  | three-cylinder-10-turbo | 6200 | 100 | 100 | 281 | 60 | 30.6 | 0.51 | 0.38 |
  | boxer-four-turbo-unequal | 6900 | 100 | 100 | 293 | 70 | 32.7 | 0.47 | 0.34 |
  | rotary-twin-13 | 4127 | 68 | 70 | 224 | 50 | 20.9 | 0.42 | 0.15 |
  | v6-35-twin-turbo-pickup | 3507 | 100 | 100 | 219 | 60 | 20.0 | 0.33 | 0.21 |
  | straight-six-twin-turbo-30 | 6900 | 100 | 100 | 231 | 70 | 22.0 | 0.31 | 0.00 |
  | flat-plane-v8-39-twin-turbo | 7900 | 97 | 130 | 208 | 70 | 18.1 | 0.26 | 0.00 |
  | turbo-four-20-gdi | 6700 | 80 | 120 | 189 | 60 | 14.9 | 0.25 | 0.68 |
  | boxer-four-turbo-unequal | 3280 | 100 | 100 | 204 | 70 | 17.4 | 0.25 | 0.04 |
  | inline-five-turbo-rally | 2900 | 130 | 130 | 207 | 80 | 18.0 | 0.22 | 0.02 |
  | twin-turbo-hot-vee-v8-40 | 6700 | 72 | 120 | 174 | 60 | 12.3 | 0.20 | 0.00 |
  | twin-turbo-hot-vee-v8-40 | 2833 | 120 | 120 | 150 | 60 | 8.2 | 0.14 | 0.17 |
  | inline-five-turbo-rally | 6900 | 24 | 130 | 163 | 80 | 10.4 | 0.13 | 0.00 |
  | v6-35-twin-turbo-pickup | 5900 | 15 | 100 | 142 | 60 | 6.9 | 0.12 | 0.00 |
  | straight-six-twin-turbo-30 | 2140 | 100 | 100 | 142 | 70 | 6.9 | 0.10 | 0.02 |
  | flat-plane-v8-39-twin-turbo | 2787 | 118 | 130 | 143 | 70 | 7.1 | 0.10 | 0.02 |

  - Over half the spring: the kei at 7700 (1.08: its gate 0.64 open on the push alone), the kei at 3233 (0.70), the
    rotary at 7700 (0.66), the three-cylinder at 6200 (0.51).
  - Near half: the boxer at 6900 (0.47) and the rotary at 4127 (0.42). The rest are at 0.33 or under.
  - The spec target column is the spec's. An ECU's taper lowers it at the top (the turbo four's 80 at 6700 is its
    taper's).

  **0.3 s's margin, the lead's condition (1)** (17:34 UTC; kFace 0.17 plus push0 low-passed; C's held meter, two copies,
  dT 0 and +0.04 K):

  | constant (s) | 0.3 | 0.2 | 0.1 | 0.05 | 0.02 | 0.01 | 0.005 | 0.002 |
  |---|---|---|---|---|---|---|---|---|
  | turbo four 6700, swing kPa | 0.6 | 0.6 | 0.6 | 0.9 / 0.7 | 1.1 / 1.4 | **29.8 / 30.1** | 34.9 / 35.8 | 37.1 / 37.3 |
  | rotary 4127, swing kPa | 0.8 | 0.7 / 0.9 | 0.9 / 0.8 | 1.3 / 1.4 | 2.5 / 2.2 | 4.1 / 3.4 | 7.5 / 6.7 | 13.0 / 12.9 |

  - The turbo four's hunt comes back between 0.02 and 0.01 s, so 0.3 s stands 15 to 30 times clear of its edge.
  - The rotary's swing grows smoothly as the constant falls, with no edge; it is under 1 kPa down to 0.1 s.

  **The integral's window against the kei, the lead's test for (c)** (kFace 0.17, the window opened to every error):
  - the kei's tip-in still stops at 55.1 of 64.2: the duty is at its stop, so no integral trims it. The window is not
    what holds it short; the spring is (above).
  - The rotary's shift reaches 49.5 of 70 (46.9 with the window), and its tip-in's overshoot grows from 14.8 to
    57.1 kPa: the windup the window was put in for.
  - So this is not the case (c) lacked. (c) stays out.

  **A feed-forward from the operating point (the lead's condition (2)), judgement.** The source's form is a static
  function of the operating conditions and the desired boost. For this gate that means the poppet's push expected at
  the target: kFace × (p3 − ambient) at the speed and boost asked. The model has no p3 at a target it has not yet
  reached. p3 there follows from the turbine's balance against the compressor's, through the gate's own opening: the
  very unknown the loop is solving. So it cannot be reckoned in closed form from the build's figures. It needs either
  a baked table (the bake's held points by speed and target: the source's look-up table, literally) or an iterative
  solve at each step. Neither is built, so it is not measured beside the 0.3 s filter.
  - What the filter is, against the source: at a held point it converges on that table's entry; on a ramp it lags it
    by 0.3 s.
  - If the lead wants the table, it is a bake stage (with C), and its measure is the same rows.

  **The held census with (a) and (b) in** (17:38 UTC; C's held meter, 20 to 26 s, dT 0; "after" = kFace 0.17 plus push0
  low-passed over 0.3 s, on today's tree; the shipped column is today's tree):

  | build | rpm | swing shipped kPa | swing after | boost shipped kPa | boost after |
  |---|---|---|---|---|---|
| boxer-four-turbo-unequal | 3280 | 5.1 | 0.8 | 100 | 100 |
| boxer-four-turbo-unequal | 6900 | 1.7 | 0.7 | 100 | 100 |
| diesel-20-common-rail | 1980 | 4.2 | 4.2 | 140 | 140 |
| diesel-20-common-rail | 3940 | 10.9 | 10.9 | 167 | 167 |
| flat-plane-v8-39-twin-turbo | 2787 | 21.4 | 20.9 | 118 | 118 |
| flat-plane-v8-39-twin-turbo | 7900 | 6.7 | 0.7 | 123 | 99 |
| inline-five-turbo-rally | 2900 | 1.6 | 1.9 | 130 | 130 |
| inline-five-turbo-rally | 6900 | 0.8 | 0.8 | 24 | 24 |
| kei-660-triple-turbo | 3233 | 3.5 | 1.4 | 54 | 39 |
| kei-660-triple-turbo | 7700 | 0.6 | 0.4 | 20 | 18 |
| pickup-diesel-67-inline-six | 1710 | 3.9 | 3.9 | 178 | 178 |
| pickup-diesel-67-inline-six | 2774 | 2.3 | 2.3 | 200 | 200 |
| rotary-twin-13 | 4127 | 15.3 | 0.8 | 67 | 70 |
| rotary-twin-13 | 7700 | 3.9 | 3.7 | 47 | 39 |
| straight-six-twin-turbo-30 | 2140 | 7.2 | 6.3 | 100 | 100 |
| straight-six-twin-turbo-30 | 6900 | 0.3 | 0.3 | 100 | 100 |
| three-cylinder-10-turbo | 6200 | 2.2 | 0.8 | 100 | 100 |
| tractor-15-inline-six | 1095 | 5.6 | 5.6 | 237 | 237 |
| tractor-15-inline-six | 1714 | 2.8 | 2.8 | 249 | 249 |
| turbo-four-20-gdi | 6700 | 24.8 | 0.6 | 77 | 73 |
| twin-turbo-hot-vee-v8-40 | 2833 | 1.1 | 0.6 | 120 | 120 |
| twin-turbo-hot-vee-v8-40 | 6700 | 3.0 | 3.0 | 72 | 72 |
| v6-35-twin-turbo-pickup | 3507 | 5.6 | 3.5 | 100 | 100 |
| v6-35-twin-turbo-pickup | 5900 | 0.4 | 0.4 | 15 | 15 |

  - **The hunts are gone:**
    - turbo four 6700: 24.8 → 0.6;
    - rotary 4127: 15.3 → 0.8;
    - boxer 3280: 5.1 → 0.8;
    - flat-plane 7900: 6.7 → 0.7;
    - three-cylinder 6200: 2.2 → 0.8;
    - V6 pickup 3507: 5.6 → 3.5.
  - **Unchanged:**
    - the two surge points (flat-plane 2787: 21.4 → 20.9; straight-six 2140: 7.2 → 6.3; §2b);
    - the three VGT diesels, whose loop this does not touch (the 2.0 CR's 3940 at 10.9 is next, its loop opened).
  - **Held boost lost, kFace's, regressions until traced:**
    - flat-plane 7900: 123 → 99 kPa (its push share is only 0.26, so it is not explained by the kei's arithmetic:
      the twin's second gate is not in the telemetry read);
    - kei 3233: 54 → 39;
    - rotary 7700: 47 → 39.
  - The turbo four's 77 → 73 sits on its taper's 76, as before.
  - **Split, measured** (the same three points with each change alone):

    | point | push0 low-passed 0.3 s alone (kFace 0.03) | kFace 0.17 alone |
    |---|---|---|
    | flat-plane 7900 | 123.1 kPa | 96.5 |
    | kei 3233 | 54.4 | 38.8 |
    | rotary 7700 | 47.0 | 41.8 |

    - All three losses are kFace's; the low-pass alone keeps the shipped boost.
    - At kFace 0.17 the flat-plane's first gate reads shut (0.00) while its boost falls. That points at the twin's
      second gate, house 2, which this telemetry does not read. Suspected, not traced.

  **For the ruling:** (b) with 0.3 s and its reason (the shortest constant at which the held hunt is gone, measured,
  and at which the tip-in's reach is the shipped one), not a decade. The kei and the rotary's shift are to be traced
  before (a) is filed: kFace 0.17 alone, without (b), is the measure that separates them.

## 2d. Patch (b), filed: the feed-forward's push followed over 0.3 s (18:27 UTC)

**The patch:** `docs/handoffs/patches/n2-gate-b.patch`, sha256
6c001419f808d2c9a8c28c19bf3674c501f12828b0d0d24550957c59e477f846, on 8f081b86 (sim/boost/machine.fm unchanged on
the branch since cc934603).
- `sim/boost/machine.fm`: the feed-forward's `push0` is the housing's push followed over 0.3 s (`pushSeen`, reset
  with the loop). Its reason, margin and source are in the comment.
- `tests/sim/calibration/boost/HuntTest.cpp`, new, two `[nightly]` cases, 91 s together:
  1. **The held swing,** C's held meter (20 to 26 s, cycle means), the turbo four at 6700 rpm and the rotary at
     4127. Three copies (the air at 0 and ±0.04 K); the median under 5 kPa.
  2. **A tip-in at half the redline** on the ten wastegated builds reaches 95 % of its target no later than shipped
     plus 0.15 s. Its overshoot is printed, not judged: the margin is too thin to bound.

**Its measures:**
- **The held case's bound, over nine copies** (the air at 0, ±0.02, ±0.04, ±0.06, ±0.08 K):

  | point | shipped, nine copies (kPa) | with (b) |
  |---|---|---|
  | turbo four 6700 | 24.11 to 25.07 | 1.06 to 2.01 |
  | rotary 4127 | 14.97 to 15.73 | 1.66 to 2.83 |

  The bound of 5 kPa stands 1.8 times over the largest patched copy and 3.0 times under the least shipped one. The
  case is red on today's tree (medians 24.73 and 15.31) and green with the patch (1.25 and 2.05).
- **The tip-in on the ten:** the reach equals shipped to 0.01 s on all ten. The overshoot falls on all ten, by 0.6
  to 3.9 kPa (the turbo four 21.9 → 18.4, the hot vee 25.0 → 21.1). The shift's overshoot falls by 3 to 8 kPa.
- **What (b) does not cure** (held meter, three copies), left to (a) with the springs and measured again there:
  - flat-plane 7900: 6.7 kPa either way;
  - boxer 3280: copies 0.9 to 6.3, as before;
  - V6 pickup 3507: about 4.8.
  - The three-cylinder 6200 falls only partly (2.1-2.4 → 1.2-1.6).
- **The predictor's census** (tee-dyno --predict, the ten, patched against shipped; points flagged hunting by the
  predictor's 1 % threshold):
  - **flagged:** boxer 13 → 10, flat-plane 12 → 10, five 13 → 9, kei 5 → 7, rotary 12 → 13, straight-six
    14 → 11, three-cylinder 14 → 7, turbo four 10 → 6, hot vee 16 → 13, V6 15 → 9;
  - **every top point's hunt is gone or under 2 kPa** (turbo four 19.4 → 0, flat-plane 10.4 → 0, straight-six
    9.3 → 1.5, three-cylinder 8.9 → 0);
  - **points read worse in the predictor's single reading:** straight-six 3660 (4.8 → 13.6) and 3280; rotary 1893,
    4573 and 6807; three-cylinder 2387; turbo four 1733; hot vee 1733 and 3567. Also the two surge points (straight-six
    2140, hot vee 2833).
  - **Read again on C's held meter, three copies each, shipped against patched:** they are the same within the
    copies' spread:
    - straight-six 3660: 4.7-5.4 against 3.9-4.8;
    - rotary 6807: 1.6-3.8 against 3.7-3.8;
    - rotary 1893: 1.1-1.2 both;
    - three-cylinder 2387: 2.3-2.5 both;
    - turbo four 1733: 3.0 both;
    - hot vee 2833: 0.8-1.3 against 1.1-1.2.

    Those points stand under their targets with the gate shut (the turbo four 1733 at 41 of 120 kPa), where the loop
    does not act. The predictor's worse readings are its own windows on spooling points, not the patch.
  - Predicted torque moved more than 3 % only at the turbo four 1733 (293.4 → 323.7 N m, a spooling point), the kei
    3233 (82.8 → 85.6) and the hot vee 1733 (444.2 → 428.7).
  - The rotary at 6807 holds the surge flag on 71 % of rows with a steady flow, as its 7700 does (§2b).
- **The whole default tier** (`ctest --preset dev`, 1029 entries, the null test included): **1027 pass. Two red,
  both the patch's own consequence:**
  - **`host.sim.bakes`**: `knockLimitCurrent` fails at tests/host/EngineTest.cpp:1422 on the shipped V12. The knock
    table's key hashes the simulator's source (host/src/Bake.cpp:934), so any sim change marks every shipped baked
    table stale. It goes green with the bake in P's window, as the lead ruled.
  - **`host.sim.cases`**: tests/host/EngineTest.cpp:636-637. That case's top-point block uses the turbo four's
    6700 rpm as its hunting fixture ("kept and said hunting ... 19.4 kPa"). With (b) that point no longer hunts
    (top.boostSpread 0.0). The case's 2100 rpm part still passes.
    - No wastegated build's top point hunts over 2 kPa with (b) in (the census above), so the block wants a new
      subject, or a lower bound on a flagged top (the hot vee's 2.0, the straight-six's 1.5, the V6's 1.2: near the
      predictor's 1 % threshold, so coin-prone).
    - That test is VER's (17 Dec). Its restatement is for the lead and VER to rule; the patch does not touch it.
- **The bake's cost with (b), C's measure:** the held bake on the turbo four 54.5 s against 55.1 s wall.

### 2d, part 2. VER's low and VER's pull, answered (19:16 UTC; the lead's two questions of 18:56; every comparison in one run)

**(1) The constant's upper side. VER is right, and my 1.5 s cost was not (b)'s.** The ten's tip-ins (the probe's
scenario, the same as the case's: half the redline, pedal 0.15 to 1 at 8 s), with (b) alone (kFace 0.03) at three
constants:

| build | shipped: reach s / over kPa | 0.3 s | 1.5 s | 3 s |
|---|---|---|---|---|
| boxer | 1.51 / 6.4 | 1.51 / 5.7 | 1.51 / 4.4 | 1.51 / 4.4 |
| flat-plane | 0.98 / 22.9 | 0.98 / 19.6 | 0.98 / 15.8 | 0.98 / 14.6 |
| five | 0.99 / 14.0 | 0.99 / 11.8 | 0.99 / 9.8 | 0.99 / 9.2 |
| kei | 0.45 / 14.2 | 0.45 / 12.2 | 0.45 / 9.8 | 0.45 / 9.1 |
| rotary | 0.35 / 9.5 | 0.35 / 6.2 | 0.35 / 5.0 | 0.35 / 4.5 |
| straight-six | 0.95 / 14.3 | 0.95 / 12.5 | 0.95 / 9.3 | 0.95 / 9.9 |
| three-cylinder | 1.00 / 10.2 | 1.00 / 9.0 | 1.00 / 7.3 | 1.00 / 6.7 |
| turbo four | 0.65 / 21.9 | 0.65 / 18.4 | 0.65 / 15.3 | 0.65 / 14.5 |
| hot vee | 0.96 / 25.0 | 0.96 / 21.1 | 0.96 / 17.0 | 0.96 / 15.8 |
| V6 | 1.14 / 5.7 | 1.14 / 4.6 | 1.14 / 3.6 | 1.14 / 3.5 |

- **The reach is the same to 0.01 s at every constant,** and the overshoot falls further the slower it is.
- The cost I reported at 17:0x ("at 1.5 s every build 0.3 to 0.9 s later") was measured on scratch sims carrying
  kFace 0.17 as well (simAfter, §2). With the poppet's push five times stronger, the slow feed-forward lags a large
  term; at 0.03 it lags a small one.
- **So for (b) alone nothing a case can see bounds the constant from above.** 0.3 s is the shortest that serves on
  the held points: the hunt returns between 0.02 and 0.01 s. It is **not from the Ford patent**, which VER read
  again: a static term, no housing sensor, the valve's force by the inlet-to-outlet difference estimated from boost
  and ambient; the 0.3 s is the measured margin only.
- The reach case guards nothing for (b), as VER says. It is kept for (a), where kFace 0.17 makes the constant cost
  reach. Its measure there is owed in (a)'s census.

**(2) VER's pull on the turbo four** (combo/pull.json; tee-render --build, scratch sims exposing the duty and the
feed-forward's push; one run, both trees):
- **Second gear runs into the rev limiter on both trees:** 6670 to 6800 rpm from some 7.2 s to the 2-3 shift at
  8.5 s; ECU flags 1 or 2 on 18 to 19 of 170 rows; ten cut episodes each, about every 0.08 to 0.3 s.
- **The boost swings with the cuts on both:** shipped 52 to 101 kPa, patched 55 to 95, against a target of 72 to
  73, at some 2.2 Hz. VER's trough of 51.5 at +1.46 s after the 1-2 shift (some 7.96 s) lies inside them.
- **Before the limiter, after the 1-2 shift** (6.5 s), the patched boost is 91 kPa at 6.7 s, 76 at 6.9 and 67 at 7.0
  (target 74; 90 % is 66.6), then 74 to 88 until the cuts begin. It recovers in some 0.5 s, as shipped does.
- **The gate's push:** patched 5.6 to 7.0 kPa through the gear, smooth; shipped 3.6 to 9.7, swinging with the
  housing. The duty: patched 0.12 to 0.25, shipped 0.08 to 0.35. Neither duty stands at a stop. The target tapers
  only on the map's speed axis (83 at 6100 rpm to 72 at 6800).
- **So "never to 90 % before the next shift" is the limiter's,** on both trees, and not (b)'s. The probe's pull, a
  dyno sweep, never sat on the limiter long, which is why the ten did not show it. Whether a 2nd gear held on the
  limiter for 1.3 s is the scenario's intent is X's to say (Combo.cpp writes it).

## 2e. Patch (a), filed: kFace 0.17, the springs by a rule, the poppet through its mechanism (20:14 UTC)

**The patch:** `docs/handoffs/patches/n2-gate-a.patch`, sha256
f910f6c3ab49853826906603d629921f297a10c2228ec7ecf158745c6b6bfe25. It applies after `n2-gate-b.patch` on f54334db
(checked: (b) then (a) on a clean tree gives exactly the tree measured below).

**First, the owner's click.** The mild six's overrun cut on the tour, X's meter, nine copies (the air at 0 and ±0.02
to ±0.08 K):

| | nine copies | median |
|---|---|---|
| shipped | 1.36 to 3.00 | 2.66 |
| (a), with (b) | 1.46 to 1.79 | 1.60 |

**What it holds:**
- `sim/boost/machine.fm`:
  - kFace 0.03 → 0.17, from the geometry (§1), its sources in the comment;
  - the exhaust's push in each gate's balance passed through 3 ms before the clip (`pushGate`), the four sources,
    the bracket and the two measured edges in the comment (§2c parts 3 and 5).
- Content: the ten wastegated builds' `gateSpring`, in `archetypes/`, `parts/engines/`, `parts/turbos/` and
  `first.json` (31 files), by the 18:43 rule. New spring = shipped + 0.14 × (the build's own housing − ambient) at
  its base point, read at full pedal at a speed of its highest target, never at a surge-flagged point; no clamp.

  | build | base read at rpm (gate) | base kPa | highest target / base (2 at most) | spring kPa, shipped → (a) |
  |---|---|---|---|---|
  | boxer-four-turbo-unequal | 6900 (0.38) | 69.8 | 1.43 | 70 → 90.7 |
  | flat-plane-v8-39-twin-turbo | 7900 (0.06) | 61.8 | 2.10 **fails** | 70 → 79.0 |
  | inline-five-turbo-rally | 2900 (0.01) | 77.1 | 1.69 | 80 → 88.9 |
  | kei-660-triple-turbo | 7700 (0.61) | 20.1 | 3.23 **fails** | 10 → 19.4 |
  | rotary-twin-13 | 4127 (0.16) | 44.6 | 1.57 | 50 → 62.9 |
  | straight-six-twin-turbo-30 | 6900 (0.06) | 59.3 | 1.69 | 70 → 80.6 |
  | three-cylinder-10-turbo | 6200 (0.41) | 62.3 | 1.61 | 60 → 77.2 |
  | turbo-four-20-gdi (and first.json) | 6700 (0.68) | 68.4 | 1.75 | 60 → 70.9 |
  | twin-turbo-hot-vee-v8-40 | 2833 (0.18) | 61.5 | 1.95 | 60 → 64.1 |
  | v6-35-twin-turbo-pickup | 3507 (0.23) | 61.3 | 1.63 | 60 → 71.2 |

  - The hot vee's base is read at 2833, whose surge flag grazes (0.3 % of rows): its 6700 is capacity-limited (gate
    0.02, under its target), so the spring does not set the boost there.
  - The flat-plane's base read at 7900 (where its gate barely moves, 0.06) gives a check of 2.10, over the sources'
    "double". At 2787, which the rule excludes for its deep surge, it read 1.86.
  - The kei's 3.2 is its content's old fault (§2c part 6), not this patch's: the owner's question below.
- Tests:
  - `tests/sim/calibration/boost/HuntTest.cpp` (over (b)'s): the tip-in case judged by `settles` (the first time
    from which the boost stays at 90 % of its target or over), each build pinned at the largest of its nine copies
    with (a) (copies within 0.03 s), bound 0.15 s over. A new case, the flat-plane held at 7900, median of three
    copies over 115 kPa: nine copies read 123.0 to 123.2; without the poppet's 3 ms, 100.5.
  - Breaks checked: the feed-forward at 3 s (VER's) fails the settle case on all ten (0.2 to 4.3 s late, the rotary
    5.17 s); the poppet's filter taken out fails the flat-plane case (100.5).
  - `tests/sim/boost/` (N2's rig cases, written with the push at 0.03):
    - EngineTest.cpp:179 restated as the gate's balance: the pipe's signal plus 0.17 of the housing at the spring
      plus the lift's share of the stroke, within 10 % (79 against 77). The pipe alone reads 58 against the 70 it
      read.
    - SurgeTest.cpp's chop starts from a 120 kPa spring, so its boost is over 80 kPa as before (at 100 it held 75.5).
    - LayoutTest.cpp's compound holds its gates shut with a 2000 kPa spring: at 200 and 400 the high stage's gate
      opened under the push (its ratio 1.10, 1.07).

**Its measures:**
- **The held census** (§2c part 7; one run): every held boost within 1 kPa of shipped but two that now sit on their
  targets (the turbo four 76.7 → 73.0, its taper's 72.6; the rotary 4127 67.4 → 70.0). Every swing at or under
  shipped. The duty 0.24 to 0.86 where the target is held.
- **The predictor's census** (tee-dyno --predict, the ten, against shipped):

  | build | points flagged hunting | top point's swing kPa | peak torque N m | points whose torque moved over 3 % |
  |---|---|---|---|---|
  | boxer | 13 → 8 | 5.5 → 0.0 | 405.3 → 405.6 | none |
  | flat-plane | 12 → 7 | 10.4 → 2.3 | 754.9 → 755.9 | none |
  | five | 13 → 6 | 7.1 → 0.0 | 434.1 → 436.1 | 2900 277 → 338 *unsettled; held 425.8 → 426.0*, 6320 386 → 400 |
  | kei | 5 → 5 | 0.0 → 0.0 | 95.0 → 95.7 | 3233 83 → 86 |
  | rotary | 12 → 8 | 0.0 → 0.0 | 311.0 → 312.0 | 7253 252 → 236 *held 240.4 → 243.0*, 7700 231 → 218 *held 231.8 → 233.6* |
  | straight-six | 14 → 10 | 9.3 → 0.0 | 550.5 → 566.3 | 2520 544 → 566 |
  | three-cylinder | 14 → 7 | 8.9 → 0.0 | 179.1 → 178.9 | none |
  | turbo four | 10 → 6 | 19.4 → 0.0 | 391.5 → 391.9 | 1733 293 → 365 *unsettled; held 272.4 → 272.4* |
  | hot vee | 16 → 8 | 8.2 → 0.0 | 731.5 → 738.7 | 1733 444 → 429, 2833 717 → 739 |
  | V6 | 15 → 9 | 6.6 → 1.4 | 643.1 → 641.5 | none |

  **These are the predictor's single readings, not findings about the engine** (the lead's rule, 20:27: a predictor
  figure is not a finding until a held point confirms it). The four moves over 5 % (in italics, the held figures
  beside them: C's meter, 26 s, three copies, §2e part 2) are the same on both trees within 1.1 %. ~~The stiffer
  springs spool their engines earlier; the rotary loses some 6 % at its top~~: withdrawn, measured.
- **The default tier** (`ctest --preset dev`, 1030 entries with the null test): 1025 pass.
  - Two red are (b)'s own, as before: `host.sim.bakes` (the bake's key; green with P's bake), and `host.sim.cases`'s
    top-point block (C's redesign).
  - Three red were the rig cases above, restated in the patch and now green (rerun singly: `boost.rig.layout-turbo`,
    `boost.rig.rest`, `boost.engine-2`).

**What it does not cure or has not traced, by name:**
- the boxer's 3280: nine copies 4.29 to 6.34 shipped, 0.75 to 4.97 with (a); lower, not cured;
- the rotary's shift: it ends at 62.6 kPa against 68.3 shipped (−5.7); untraced;
- ~~the rotary's top: 7253 and 7700 rpm 6 % less torque~~: the predictor's reading; held, +1.1 and +0.8 %;
- the rotary's tip-in from rest: first crossing 0.73 s against 0.35, ending at 68.2 of 70 against shipped's 56.5
  (later, and it stays);
- the two surge points (the flat-plane 2787, the straight-six 2140, §2b) and the three top points short of capacity
  (the five 6900, the V6 5900, the hot vee 6700), none of them the gate's;
- the three VGT diesels: their gates are reliefs over the vanes, and their springs were not re-read; their held
  points are unchanged (§2's census);
- X's known entries on the mild six's pull (Known.h, the boost.model combinations) are X's nightly to read on (a).

**For the owner, with the gate's window, a question of its own: the kei.** Its map asks at the top what its gate
cannot give (§2c part 6). Candidates for P, as the content's keeper:
1. the taper's floor raised (top +8 to 12 %, 52.4 → 58.8 kW);
2. the top target lowered to twice its base (midrange −11 to 15 %);
3. the map that makes the kei class's 64 PS (47 kW): its top-end target lowered until 7700 rpm makes 47 kW. Not
   measured yet. At 65.0 N m at 7700 the build makes 52.4 kW; 47 kW wants some 58 N m there, about 10 % less.

### 2e, part 2. What a person feels: the predictor's moves read again on the held meter (20:25 UTC; the lead's 20:15)

**The predictor's curve before and after (a), every point moved by more than 5 %** (tee-dyno --predict, the ten; the
census of §2e). Peaks: in place on eight of ten, the straight-six's moved from 2140 to 2520 rpm (550.5 → 566.3 N m)
and the hot vee's from 3200 to 2833 (731.5 → 738.7), each within 3 % of shipped.

| build | rpm | predictor, shipped → (a) (N m) | settled (predictor) | **held meter, 26 s, three copies: shipped → (a) (N m; boost kPa)** |
|---|---|---|---|---|
| turbo four | 1733 | 293.4 → 365.1 (+24.4 %) | no, no | **272.4 → 272.4; 41.4 → 41.4** (gate shut, 0.000, both) |
| five | 2900 | 276.6 → 337.6 (+22.1 %) | no, no | **425.8 → 426.0; 130.0 → 130.0** |
| rotary | 7253 | 252.2 → 236.5 (−6.2 %) | yes, yes | **240.4 → 243.0 (+1.1 %); 48.7 → 49.9** |
| rotary | 7700 | 230.6 → 218.2 (−5.4 %) | yes, yes | **231.8 → 233.6 (+0.8 %); 47.2 → 48.3** |

The other eight builds: no point moved by more than 5 %.

- **Measured: the four moves are the predictor's own windows, not the engine's.** Held 26 s at full load, each point
  makes the same torque and boost on both trees within 1.1 %.
  - Two of the four (the turbo four's 1733 and the five's 2900) are points the predictor leaves unsettled, mid-spool.
    Its single window there reads whatever spool it caught.
  - The rotary's two are its surge-flagged top, where the flag stands on 61 to 67 % of rows. Its flag falls a little
    with (a) (0.67 → 0.65 at 7253).
- **So "the stiffer springs spool earlier" and "the rotary's top loses about 6 %" were mine, read off the predictor
  and passed on as (a)'s: wrong.** Held, kFace 0.17 with each build's base kept is the correction the 18:00 ruling
  meant, at full load.
  - ~~The low-end points sit with their gates shut (the turbo four's 1733 at 0.000 on both), where neither the spring
    nor the push acts.~~ Struck for the five (part 3): its gate regulates on the ECU's duty. The turbo four's stands.
  - The second reading the lead asked about (the base kept where the shipped gate first cracks) is not run: the
    first moves nothing a held point can see.
- What does move, measured and already in the head: the tip-ins (settles within 0.03 s of shipped on nine of ten;
  the rotary later and staying), the shift's ends (the rotary −5.7 kPa), the overshoots (down on all ten), and the
  owner's click.
- The predictor's unsettled readings on boosted spool points are C's c-predict-hunt (§2d).

**The kei's third candidate, 47 kW, measured** ((a)'s simulator, the predictor's curve; the shipped kei makes 52.4 kW
at 7700, 65.0 N m):

| kei, with (a) | 7700 rpm: N m / kW | 4127 rpm: N m |
|---|---|---|
| spring 19.4 (the rule), map as shipped | 64.7 / 52.2 | 95.7 |
| spring 16 | 63.4 / 51.1 | 95.8 |
| spring 13 | 63.6 / 51.3 | 94.0 |
| spring 10 (shipped's) | 63.2 / 50.9 | 85.7 |
| gate 22 mm (spring 19.4) | 63.6 / 51.3 | 94.5 |
| gate 28 mm | 61.6 / 49.7 | 93.9 |
| gate 35 mm | 61.3 / 49.5 | 93.8 |

- **47 kW at the top is not reachable by the kei's map, its spring or a gate up to 35 mm.**
  - At 7700 its gate stands 0.61 open, holding some 20 kPa against a map asking 10.
  - A wider gate takes 1.7 kW off at most, a softer spring 1.3; the map moves nothing the gate cannot follow.
- Judgement: its turbine's nozzle at that speed spins the shaft to some 20 kPa with the gate open. So the 47 kW build
  wants the turbine's size (a larger nozzle: `boost.size` or its A/R), or the ECU's own torque limit, which the model
  does not have.
- **So the three candidates for P and the owner:**
  1. the floor raised (top +8 to 12 %, 58.8 kW);
  2. the top target lowered to twice the base (midrange −11 to 15 %, top as shipped);
  3. 47 kW, which no map or spring reaches: it needs the turbine resized, a matching question (task 20's), or an
     ECU torque limit the model lacks.

### 2e, part 3. The held points reconciled with VER's (21:01 UTC; the lead's 20:52)

VER reviewed (a) (f910f6c3) on these trees: a3537868; sim c896df8c, tests 55763a5f, content 2646b9ac. VER's verdict:
GO, with 2 MEDIUM and 3 LOW.

**Our two held readings differ in level, not in "the same on both trees". Measured: the settles are the difference.**
Both readings were run in one binary pass, on tee-dyno, --steps at the point, held 20 s and then measured 5 s:

| build, rpm | tree | settles pressed (the exhaust's, the intake's, the boost's) | not pressed, 25 s | not pressed, 65 s | not pressed, 185 s |
|---|---|---|---|---|---|
| five 2900 | shipped | 436.8 N m; 130.0 kPa; gate 0.029 | 255.3; 37.6; 0.000 | | |
| five 2900 | (a) | 437.0; 130.0; 0.029 | 255.3; 37.6; 0.000 | 301.4; 58.5; 0.000 | **436.9; 130.0; 0.028** |
| turbo four 1733 | shipped | 273.0; 41.8; 0.000 | 244.3; 27.4; 0.000 | | |
| turbo four 1733 | (a) | 273.0; 41.8; 0.000 | 244.3; 27.4; 0.000 | 254.6; 32.3; 0.000 | **269.3; 40.0; 0.000** |

- **VER's figures are the not-pressed run at 25 s** (theirs: 246.3 N m at 37.0 kPa, and 232.1 at 25.5). Mine are the
  pressed run (my meter, 20 to 26 s: 425.8 at 130.0, and 272.4 at 41.4).
- **One settled point, not two.** Held without the settles, the five climbs to the pressed level by 185 s (130.0 kPa,
  436.9 N m). The turbo four is at 40.0 of 41.8 kPa by then and still rising.
  - At 25 s the walls are still cold. That agrees with C's 19:48 reading: unsettled at wide open, 1.28 atm, and 1.40
    fifty seconds later.
  - The figures I gave the owner ("the engine held") are the settled point. VER's is a fair reading of the first
    25 s from a warm start.
- **The gate at each of the four points (settled):**

  | build, rpm | gate state | what holds the boost |
  |---|---|---|
  | five 2900 | **regulating** (0.029 open, on its 130 kPa target) | **the ECU's duty closing the loop.** So my "neither spring nor push acts" is wrong for the five: struck. |
  | turbo four 1733 | **shut** (0.000, at 41.8 of a 120 kPa target, still spooling) | neither the spring nor the push. That line stands for it alone. |
  | rotary 7253 | the first gate 0.005, the second **regulating** (0.73 open); no ECU target | the springs. Shipped → (a): 254.1 → 256.5 N m (+0.9 %); 48.2 → 49.5 kPa |
  | rotary 7700 | the first gate 0.003, the second **regulating** (0.76 to 0.78) | the springs. Shipped → (a): 245.5 → 247.1 N m (+0.7 %); 46.7 → 47.8 kPa |

- **The claim stands as measured.** Settled, each of the four points reads the same on both trees within 1.1 %. Only
  the five's reason was wrong: duty, not a shut gate.

### 2e, part 4. The base, read: (a) does not keep it on four builds (VER's M1; 21:11 UTC)

The base is the boost held at full pedal with the duty at 0: the build's target set to 0, so the loop's tg is 0 and
u is 0. It is read at the rule's point, settled (the settles pressed), on tee-dyno, held 20 s and measured 5 s. A 4 s
hold measured over 1 s reads the same within 0.33 kPa.

| build (rule's point) | shipped base kPa | (a) base kPa | difference | VER's break (spring shipped, on (a)'s sim) | spring measured to keep it |
|---|---|---|---|---|---|
| boxer (6900) | 69.3 | 69.2 | −0.1 | 70: 53.8 (−15.4) | 90.7 (as (a)) |
| flat-plane (7900) | 80.4 | **69.5** | **−10.9** | 70: 63.1 | ~~94.4~~ **90.5, read at 7000** (part 4b) |
| five (2900) | 77.2 | 77.2 | 0.0 | | 88.9 |
| kei (7700) | 19.4 | 19.2 | −0.2 | | 19.4 |
| rotary (4127) | 44.3 | 44.1 | −0.2 | | 62.9 |
| straight-six (6900) | 77.3 | **68.1** | **−9.2** | | ~~93.4~~ **89.5, read at 6000** (part 4b) |
| three-cylinder (6200) | 61.8 | 61.8 | 0.0 | | 77.2 |
| turbo four (6700) | 67.7 | **58.7** | **−9.0** | 60: 50.9 | **83.4** (a: 70.9): 67.7 |
| hot vee (2833) | 61.7 | **57.4** | **−4.3** | | **70.1** (a: 64.1): 62.6 |
| V6 (3507) | 61.3 | 61.3 | 0.0 | | 71.2 |

- **Measured: (a)'s "each build keeps the base boost it had" is false on four of ten.** The census of §2e did not see
  it, because the ECU's duty holds each target.
  - On those four the base moves about 0.72 kPa per kPa of spring (VER's breaks and the corrected springs).
  - The rule assumed 1:1, less 0.14 of the housing.
  - The housing read matches the rule's table: the turbo four's turbine inlet is 78 kPa over ambient.
- **Suspected, not traced:** on these four the push on the poppet does not go as kFace times the mean of the turbine
  inlet's pressure. Two candidates: the node the gate reads, or the pulses through the 3 ms filter. Named open.
- **The springs above are measured, not ruled.** With them all ten keep the base within 1 kPa.
  - Each was found from VER's breaks' slope, and each was read once.
  - The highest target over the base (the "at most double" check) is unchanged by construction, because the base
    is the shipped one.
- **Owed:** (a) refiled with these four springs (in every file that carries them) and the base case (±2 kPa against
  the shipped base stated in it, failing on VER's three breaks). The head's figures are then measured again: the
  tip-in pins, the flat-plane's 7900 held, the census and the tier.

### 2e, part 4b. The base case, and two states at the twins' tops (21:49 UTC)

The predictions were written at 21:21, before the run. They are in the scratchpad's pred-a2.txt and here verbatim in
substance:
1. the base case passes, all ten within 1 kPa;
2. the settles equal their pins, the four changed within 0.1 s;
3. the overshoots within 3 kPa of VER's (a) figures;
4. the flat-plane's 7900 held over 115.

All four held. Found on the way: on the case's own dyno (Bench.h), the two dynos disagree.

- **The flat-plane at 7900 and the straight-six at 6900, measured: two states at the same point, on both trees.**
  - tee-dyno holds a turbo step in rounds, pressing the settles again until the shaft's mean is steady. It reaches
    the gates about 0.8 open and the base at 80.4 and 77.3 kPa.
  - The bench presses the settles once and holds 20 or 60 s. It reaches the gates 0.07 open and the base at 62.6 and
    60.4 kPa shipped, at the same housing pressure, 161 to 171 kPa.
  - Lower, both dynos agree within 0.2 kPa: the flat-plane at 7000, 6000 and 5000; the six at 6000, 5000 and 4000.
  - Not traced: which state a car reaches at those tops, and why the gates part.
- **So the twins' bases are read at 7000 and 6000,** and their springs measured there:
  - **the flat-plane 90.5 kPa** (the rule's 79.0 left the base 8.4 under; 94.4, read at the two-state top, put it 2.9
    over);
  - **the straight-six 89.5** (80.6 left it 6.6 under).
  - The turbo four's 83.4 and the hot vee's 70.1 stand: both dynos agree at their points.
- **A spring keeps the base at one point, not at every speed, measured.** With these springs the twins' base one
  step lower stands 2.6 to 2.7 kPa over shipped (the flat-plane at 6000: 81.9 against 79.2; the six at 5000: 78.9
  against 76.2).
  - The push grows with the housing's pressure, and the housing's pressure grows with speed. At kFace 0.17 the base
    therefore falls with speed more steeply than at 0.03, and a constant spring meets it at one speed only.
  - That is so of every build, by the rule's construction. The rule's point is the build's highest-target speed,
    where the duty has least authority.

**The case, as it will be filed** (calibration boost, nightly; 115 s on one core):
- ten builds, the base at duty 0 at each build's point, held 20 s with the settles pressed (4 s leaves the five
  spooling, 65.5 of its 77.1);
- the shipped base stated, from this dyno on the shipped tree; ±2 kPa.
- On the refile: all ten within 0.7 kPa (the hot vee +0.7).
- VER's breaks on (a)'s sim: the boxer's spring at 70 reads 53.8 (−15.5), the turbo four's at 60 reads 50.9 (−16.7),
  the flat-plane's at 70 at 7000 reads 65.2 (−15.0). Each fails.

**The overshoot pinned (L2):** nine copies of the tip-in on the refile, the largest over target per build:

| build | boxer | flat-plane | five | kei | rotary | straight-six | three | turbo four | hot vee | V6 |
|---|---|---|---|---|---|---|---|---|---|---|
| largest of nine, kPa | 4.5 | 7.3 | 4.3 | 7.6 | 3.5 | 5.3 | 5.5 | 7.6 | 7.6 | 3.4 |
| kFace 0.03, one copy | 5.1 | 17.6 | 11.3 | 9.9 | 7.3 | 11.1 | 8.2 | 16.5 | 19.7 | 4.0 |

- Bound: the pin plus 1 kPa. The nine copies spread 0.5 kPa or less, the V6's 1.5.
- **It holds kFace from below on eight of ten.** The boxer and the V6 overshoot only 0.6 kPa more at 0.03, inside
  any honest room, so the overshoot does not hold them; the base case does, through their springs.
- The settles of all ten equal their pins within 0.03 s.

**L1, as measured:** the comment now reads that at 40 ms the rotary's tip-in settles 0.19 s later, and its held swing
reaches 0.65 to 3.07 kPa (VER's figures). It no longer says "brings the hunt back". **L3:** Deere in the comment and
on the page.

### 2e, part 4c. Why four builds: their second scroll is never fed (a model fault, measured; 22:21 UTC)

These were read on a scratch simulator that reports, as telemetry only: the gate's filtered push, each scroll's mean
pressure, and houseSeen (the bits of the housings any exhaust pipe reached). Each was read at its base with duty 0,
settled.

| build | scrolls | houseSeen | push kPa | 0.17 × the push node's gauge kPa | scroll 0 kPa abs | scroll 1 kPa abs | turbineIn (the scrolls' mean) kPa abs |
|---|---|---|---|---|---|---|---|
| turbo four (6700) | 2 | 1 | 28.94 | 28.96 | 271.7 | **87.8** | 179.8 |
| flat-plane (7000) | 2 (a turbo a bank) | 5 | 25.09 | 25.07 | 248.8 | **60.5** | 154.6 |
| straight-six | 2 (a turbo a bank) | 5 | | | | | |
| hot vee | 2 (a turbo a bank) | 5 | | | | | |
| five (2900) | 1 | | 10.41 | 10.42 | 162.6 | | 162.6 |
| V6 (3507) | 1 (a turbo a bank) | 5 | 13.59 | 13.59 | 181.2 | | 181.2 |

- **Measured:**
  - The push is kFace times its node's gauge pressure, to 0.1 %. The filter and the clip play no part in the 0.72.
  - The four that lose their base are exactly the four twin-scroll builds.
  - On them the gate's node, house[2t], is scroll 0 alone. The rule's housing figure was turbineIn, the scrolls'
    mean.
  - **Scroll 1 averages under the outside air** (87.8 and 60.5 kPa abs against 101.3).
  - houseSeen reads 1 (the turbo four: housing 0 only) and 5 (the twins: each turbo's scroll 0). **No exhaust pipe
    ever reaches a second scroll** on any of the four, shipped and patched alike.
  - So the push reads the scroll that carries all the gas: 170 kPa gauge on the turbo four, against the mean's 78.
- **Suspected, not traced:**
  - housingOf() (machine.fm:692) returns 2 × (group & 1) for a one-bank twin, whatever the scrolls, and
    (group & 1) or 2·bank + (group & 1) elsewhere. A second scroll is fed only if the exhaust builds a second group
    of cylinders on the bank, and on these builds it does not.
  - The nozzle is split per scroll (an = nozzle / scrolls, :810) and the gate's area too (half each, :880-881). So
    half of each stands on a starved scroll. That may bear on the four's spool, top and two-state points, not only
    the gate.
- **So the springs found "by measure" (83.4, 90.5, 89.5, 70.1) would set content around a model fault.** With both
  scrolls fed, the rule's arithmetic from the scrolls' mean is what the push sees. Filed: nothing. The refile (the
  base case, the overshoot pins, Deere, L1; tier 1028 of 1030, the two reds of (b)) waits on the lead's ruling.

- **Ruled (the lead, 22:20):**
  - no content springs set around a model fault: the "springs by measure" are withdrawn unfiled;
  - (a) waits for the scroll's mend, then is measured again with the rule's springs (its base case passes on all
    ten, or the rule is wrong);
  - (b) is untouched.
  - The refile (the base case, the overshoot pins, Deere, L1) is kept in my tree.
- **The scratch simulators are the simulator** (22:27 UTC): content/scenarios/combo/pull.json, run by tee-render on the
  turbo four with (a)'s content, gives the same audio to the byte (sha256 56c9e1dd…f0b7) on the unmodified (a)+(b)
  simulator, on simPHI3 (phi/phiK) and on simPUSH (the push, the scrolls, houseSeen).
- **Where the scroll is lost, read in the code** (the trace is G's to confirm; asked):
  - exhaust.fm:1476-1479 fills hmap[bank × 2 + g] from housingOf(bank, g, banks);
  - slots.fm:375-394 gives each live collector hmap[bank × 2 + its order on the bank].
  - So a second scroll is fed only if the builder makes a second collector on that bank. These four's exhaust is the
    builder with headers 0.
  - Since 1be30697 (24 Nov, "twin turbos on one bank fed by collector group") a one-bank twin maps group 1 to turbo
    1's scroll 0, so a one-bank twin-scroll twin (the straight-six) has no group for either turbo's scroll 1.


### 2e, part 5. The sources, found again: addresses, pages and lines (the lead's 20:52; 21:21 UTC)

A reader fetched each source again at the address given, by pdftotext. The patent's equations and the EFR figure were
read from the rendered page. The scratchpad's dl4 of §1 is gone, so these addresses replace it. Verbatim lines are in
quotes; everything else is a summary.

| source | address | page printed (PDF) | the line as it stands | what changes on this page |
|---|---|---|---|---|
| **US 9,835,094 B2, Deere & Company** (inventors Lahti, Ridenour, Maney, Pipho), **not GM** | patents.google.com/patent/US9835094B2/en; scan: image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/9835094 | cols. 26 to 27 (27 to 28) | eq. 72 "F_wg_dp=(P_em−P_trb_inter)·A_wg"; eq. 73 "F_wg_act_des = u_wg_des·d_wg_act_max·k_wg_act_spring − (r_wg_valve/r_wg_act)·F_wg_dp − F_wg_preload"; eq. 76 "F_wg_act=(P_wg_act−P_baro)·A_wg_act"; "the delta pressure across the wastegate valve 615 tends to push it open" | "GM" struck throughout: §1, the comment in machine.fm. All of eqs. 72 to 76 are read on the scan. The patent's words are "wastegate area" and "wastegate actuator area"; "seat" and "diaphragm" are mine. Its drop is the exhaust manifold's less the turbine's interstage, not less the outside. |
| BorgWarner, *EFR Turbocharger Technical Training Guide* (©2010) | borgwarner.com/docs/default-source/iam/boosting-technologies/efr_technical_training_book.pdf | 25 (26), 26 (27), 30 (31) | p. 25 "a 31mm port (36mm valve head) would be sufficient for the smaller turbine housing, and a 36mm port (42mm valve head) would be used for the larger housings"; p. 30 "the wastegate valve will blow open when exposed to turbine inlet pressures prior to when it is commanded to open by the actuator" | dated 2010, not 2013 |
| BorgWarner / Full-Race, *Guidance for Adjusting the EFR Wastegate System* (March 2013, one sheet; its table is the guide's Fig. 21, p. 30) | full-race.com/media/article/WG_setpoint_3-27-2013.pdf | 1 | "the rod strokes in this direction by up to 17mm. (0.67")"; "By the time 1.4 bar (~20.6psi) is applied, the rod will be fully extended"; the table's row at zero preload: 8.8 psi to crack, 20.6 to full stroke, shaded under "Note 1: Avoid too little preload" | the 4.8 kPa a mm is the zero-preload row's, which the sheet advises against. Kept as a stiffness (preload moves the crack, not the rate), with that said. |
| Liang and Holmbom, *Boost Control with Turbo Speed Sensor and Electric Wastegate*, LiTH-ISY-EX--16/4597--SE (Linköping with Volvo Cars, 2016) | liu.diva-portal.org/smash/get/diva2:937113/FULLTEXT01.pdf | 85 (99), Fig. 5.37; 88 (102) | p. 85 "a peak at around 150 Hz is detected that is not explained by the frequency of the exhaust valves"; p. 88 "For the vacuum actuator a peak at around 150 Hz grows bigger with increasing engine speed" | found; stands. Calling it the actuator's own frequency is the reader's reading, as §2c part 5 says. |
| Edling Huvén, *Electric Motor Control*, MSc MMK 2010:81 MDA 382 (KTH with Scania) | diva-portal.org/smash/get/diva2:459842/FULLTEXT01.pdf | 22 (26) | "the wastegate opening has a diameter of 20mm"; "The lever is designed so that the force on one side of the lever is the same as the other side." | p. 22 only, not 21 to 22. "1:1" and my quote "so the force is the same on both sides" are **not** its words: corrected to the line above. "Seat" is mine; it says "opening". |
| Turbosmart, VIWG internal wastegate sheet | content.speedwaymotors.com/DigitalAssets/assets/charts/37506041155_TECH_2023_1.pdf | 1 | "Actuator diameter 57mm 76mm"; "Actuator/Valve ratio Turbo dependant" | "actuator diameter", not "outer diameter". |
| Turbosmart, IWG75 installation instructions (2015, modified 2020) | images.carid.com/turbosmart/items/pdf/ts-0622-1072-installation-instructions.pdf | 2 | body: "The springs chosen should be rated to the lowest boost level desired."; note 1: "As a rough guide it is possible to double the base pressure when accompanying a Turbosmart IWG75 with a Turbosmart boost controller if the system is adequately sized." | the double is note 1, not note 2; the spring line is in the body |

- **Nothing is struck for not being found.** All the dimensions behind 0.17 are found again, but read by one reader:
  20 mm (Huvén), 31 to 36 mm ports (EFR), 57 and 76 mm actuators (Turbosmart). The bracket (20/76)² = 0.069 to
  (36/57)² = 0.40 stands.
- **The 0.17 is a sourced form (Deere's eqs. 72 to 76) with dimensions read by one hand.** Its 25 mm seat against a
  60 mm effective diaphragm is judged within that bracket, not read.
- The modelling's own departures:
  - the drop is taken against the outside, not the turbine's interstage;
  - Deere's lever ratio is 1, by Huvén's line;
  - a first-order lag of 1 / (2π f) standing for a second-order resonance is a modelling choice.

## 2c. The springs by a rule (patch (a)'s content; the lead's ruling, 17:26)

**What a wastegate's spring is, sourced** (a reader, 17:59 UTC; quotes extracted by the reader, the Turbosmart one from
the PDF itself, the others as the fetch tool gave them):
- **Turbosmart, IWG75 internal wastegate actuator installation instructions** (2015, modified 2020), p. 2, note 2:
  "The springs chosen should be rated to the lowest boost level desired." and "As a rough guide it is possible to
  double the base pressure when accompanying a Turbosmart IWG75 with a Turbosmart boost controller if the system is
  adequately sized."
- **GFB, "How to Choose Wastegate Springs"** (gfb.com.au, undated): "Boost pressure should be no more than double your
  wastegate's 'gate pressure'", with a best performance from "a wastegate spring that gives a gate pressure 10-20%
  lower than your target boost". Past double, the gate "will be blown open by the exhaust pressure".
- **HP Academy, "Wastegate Setup Guide"** (Quinn-Walshe, undated): a spring "rated to your minimum desired boost
  pressure", "a spring close to 15 psi might allow boost to be raised to 30 to 35 psi", and on factory installs a
  "turbine inlet pressure to reach approximately double the boost pressure", which acts "on the wastegate valve,
  pushing it open".
- No maker of turbos or ECUs (Garrett, BorgWarner beyond EFR p. 30, IHI, Link, MoTeC) and no OEM, SAE or textbook
  text with a ratio was found. Haltech's guide treats the spring as the default boost, with no ratio.

**So, sourced:** the base pressure (the boost held with no duty) lies between half the target (all three: "double
the base", the ceiling) and 0.8 to 0.9 of it (GFB's best). The push on the poppet is part of the balance that sets
it.

**The rule proposed:** base b0 = s × target. The spring balances the base boost plus the push at b0, with the housing
at about twice the boost over ambient (HP Academy's factory figure):

    spring = s × target × (1 + 2 kFace)  =  1.34 s × target at kFace 0.17

- The model's own housings at full-load held points stand at 0.8 to 1.9 times the boost over ambient (measured, §2's
  listing: the kei 0.8, the turbo four 1.1, the rotary 1.8, the boxer 1.9). HP Academy's 2 is the upper end of them.
- s is for the lead's ruling, between the sourced 0.5 and 0.85. The shipped springs, judged with the push at 0.03,
  sit at 0.50 to 0.71 except the kei's 0.15, which is outside the sourced range already: under half its target, as
  any spring-by-ratio rule would forbid.

  | build | target kPa | spring kPa, shipped | shipped spring / target | rule, s = 0.5 | rule, s = 0.6 |
  |---|---|---|---|---|---|
  | boxer-four-turbo-unequal | 100 | 70 | 0.70 | 67.0 | 80.4 |
  | flat-plane-v8-39-twin-turbo | 130 | 70 | 0.54 | 87.1 | 104.5 |
  | inline-five-turbo-rally | 130 | 80 | 0.62 | 87.1 | 104.5 |
  | kei-660-triple-turbo | 65 | 10 | 0.15 | 43.6 | 52.3 |
  | rotary-twin-13 | 70 | 50 | 0.71 | 46.9 | 56.3 |
  | straight-six-twin-turbo-30 | 100 | 70 | 0.70 | 67.0 | 80.4 |
  | three-cylinder-10-turbo | 100 | 60 | 0.60 | 67.0 | 80.4 |
  | turbo-four-20-gdi (and first.json) | 120 | 60 | 0.50 | 80.4 | 96.5 |
  | twin-turbo-hot-vee-v8-40 | 120 | 60 | 0.50 | 80.4 | 96.5 |
  | v6-35-twin-turbo-pickup | 100 | 60 | 0.60 | 67.0 | 80.4 |

- **The measure owed, before it is filed:** the kei's tip-in, the rotary's shift and the three held losses (§2:
  flat-plane 7900, kei 3233, rotary 7700) back; and the hunts (b) does not cure (flat-plane 7900, boxer 3280, V6
  3507) measured again with kFace 0.17 and the rule's springs.
- Content copies of all ten, at both s, are the next run, after patch (b)'s tier.

### 2c'. Each build's s, read (the lead's ruling, 18:00: kFace is a correction, not a retune; each build keeps its base)

**The reading** (18:32 UTC, today's tree, kFace 0.03, the loop's duty held at 0): C's held meter's two full-load points per
build. A build's base is read at the point where its gate stands most open, where the spring alone sets the boost.
Where the gate stays shut the turbo's capacity sets it: the five at 6900 (24 kPa), the V6 at 5900 (15), the hot vee at
6700 (52.7, the gate 0.02).

**The new spring keeps that base under the push at 0.17,** by the build's own housing measured at its base point rather
than the rule's "twice the boost". Measured, the housings stand at 0.3 to 3.4 times the base over ambient: the
flat-plane 24 kPa over at 69.9, the boxer 148 at 69.8, the kei 67 at 20.1. So "twice" fits few of them.
- New spring = shipped + 0.14 × (housing − ambient), for each build whose s lies in 0.5 to 0.85.
- For the two read under 0.5, the base is raised to 0.5 × target, the push scaled with it: + (b0new − b0) × (1 + 0.17
  × housing / b0). The two are the kei (0.31; Turbosmart, GFB and HP Academy: a controller doubles the base at most)
  and the rotary (0.44, read at 7700, the surge-flagged mismatch point of §2b; its 4127 reads 44.6 kPa, 0.64).

| build | read at rpm (gate) | base b0 kPa | target | s read | s kept | housing over ambient kPa | spring shipped kPa | spring new kPa |
|---|---|---|---|---|---|---|---|---|
| boxer-four-turbo-unequal | 6900 (0.38) | 69.8 | 100 | 0.70 | 0.70 | 148 | 70 | 90.7 |
| flat-plane-v8-39-twin-turbo | 2787 (0.10) | 69.9 | 130 | 0.54 | 0.54 | 24 | 70 | 73.4 |
| inline-five-turbo-rally | 2900 (0.01) | 77.1 | 130 | 0.59 | 0.59 | 64 | 80 | 88.9 |
| kei-660-triple-turbo | 7700 (0.61) | 20.1 | 65 | 0.31 | 0.50 | 67 | 10 | 38.9 |
| rotary-twin-13 | 7700 (0.21) | 30.6 | 70 | 0.44 | 0.50 | 132 | 50 | 76.0 |
| straight-six-twin-turbo-30 | 2140 (0.07) | 68.0 | 100 | 0.68 | 0.68 | 28 | 70 | 74.0 |
| three-cylinder-10-turbo | 6200 (0.41) | 62.3 | 100 | 0.62 | 0.62 | 123 | 60 | 77.2 |
| turbo-four-20-gdi | 6700 (0.68) | 68.4 | 120 | 0.57 | 0.57 | 78 | 60 | 70.9 |
| twin-turbo-hot-vee-v8-40 | 2833 (0.18) | 61.5 | 120 | 0.51 | 0.51 | 29 | 60 | 64.1 |
| v6-35-twin-turbo-pickup | 3507 (0.23) | 61.3 | 100 | 0.61 | 0.61 | 80 | 60 | 71.2 |

**Predictions, written before the run** (content copies with these springs, kFace 0.17 plus (b); against shipped):
1. **kei tip-in:** reaches 95 % of its target within 0.6 s (shipped 0.45; kFace alone never).
2. **rotary shift:** ends at 56 kPa or more (shipped 56.6; kFace alone 46.9).
3. **the three held losses given back:** flat-plane 7900 at 115 kPa or more (shipped 123), kei 3233 at 50 or more
   (54), rotary 7700 at 44 or more (47).
4. **the three hunts (b) leaves:** flat-plane 7900 under 2 kPa, boxer 3280 under 2, V6 3507 under 4. These are less
   sure: kFace 0.17 with the shipped springs made them 0.7, 0.8 and 3.5; stiffer springs move the gate's operating
   point.
5. **the duty at each held target:** 0.05 to 0.90, clear of both stops (0 and 0.95), except where the target is not
   reached (the five 6900, the V6 5900, the hot vee 6700: duty at its top stop, the capacity's).
6. **the mild six's cut:** not measured here. Its build is combo/turbo-six-mild, which has no gate spring of its own.
   It is read in the cut's census with kFace 0.17 (1.43 to 1.81, §2).

**The run, measured** (18:38 UTC; content copies with the springs above; kFace 0.17 plus (b); C's held meter, one copy; the
duty read from a scratch telemetry field; the tip-in and the shift by the transient probe):

| prediction | measured | held? |
|---|---|---|
| 1. kei tip-in within 0.6 s | 0.45 s (shipped 0.45), 5.3 kPa over (shipped 14.2) | yes |
| 2. rotary shift ends at 56 or more | 64.4 kPa (shipped 56.6) | yes |
| 3. flat-plane 7900 at 115 or more | **100.5** (shipped 123) | **no** |
| 3. kei 3233 at 50 or more | 53.9 (shipped 54.4) | yes |
| 3. rotary 7700 at 44 or more | 49.2 (shipped 47.0) | yes |
| 4. flat-plane 7900 hunt under 2 | 0.74 | yes |
| 4. boxer 3280 hunt under 2 | **7.8** (shipped 5.1 to 6.3) | **no** |
| 4. V6 3507 hunt under 4 | 3.9 | yes, by 0.1 |
| 5. duty at each held target 0.05 to 0.90 | 0.24 to 0.79 where the target is held; the kei at 7700 0.00 (below) | yes, but the kei's 7700 is not at its target: see below |

- **Not predicted:** the rotary's tip-in now reaches its target in 0.85 s, against 0.35 shipped and 0.35 with (b)
  alone: a cost of 0.5 s. The boxer's and the turbo four's tip-ins are as shipped (1.51 and 0.66 s).
- **The kei's ECU tapers its own target to 10.6 kPa at 7700 rpm** (ecu.boostTarget, read in the probe). So its
  shipped 10 kPa spring is its map's lowest target: Turbosmart's "rated to the lowest boost level desired", to the
  letter.
  - The 0.5 clamp lifts its spring to 38.9 kPa, and its base above that target. At 7700 it then holds 32.7 kPa
    against its own 10.6 with no duty: three times its target, where shipped holds 20.1.
  - So the two sourced lines disagree on a build with a taper: "the lowest boost desired" against "a controller
    doubles the base at most". The clamp should read the build's lowest target, not its spec target.
  - Proposed: s is read against the build's lowest commanded target where its ECU has a map, and the 0.5 limit
    applies to the ratio of the highest target to the base (at most double). For the kei, that keeps 10 kPa with a
    highest target of 64.2 (6.4 times its base). That is outside "double" on any real actuator, a content question
    for P (its author) and the lead: the kei's spring and its map cannot both stand by these sources.
- **The flat-plane at 7900:** with the new spring (73.4 kPa) both gates stand about 0.02 open (gate[1] read in the
  probe: 0.0178), the duty at 0.79 off its stop, and the boost falls 123 → 100 kPa against a 130 target.
  - Shipped, both gates are shut there (0.000).
  - Its housing's mean is 102 kPa over ambient, so at 0.17 a mean push of 17 kPa against a 73 kPa spring with 21 of
    signal should not open it.
  - Suspected, not traced: the push's pulse peaks (a V8's pairs at 7900 rpm), not its mean, lift the poppets on
    each pulse. If so, a spring by the mean push is short for a strongly pulsed housing. To read next: the housing's
    pressure through a cycle at that point, against the spring's balance.
- **The boxer at 3280** hunts more with the stiffer spring (7.8 kPa). Its swing scattered across copies already
  (0.9 to 6.3 shipped), so one copy here proves little; nine copies are owed before it is called.

### 2c''. The springs by the lead's reading of 18:43 (no clamp; "at most double" a check)

18:45 UTC. New spring = shipped + 0.14 × (the build's own housing − ambient) at its base point; no clamp. The lowest and
highest targets are the ECU's boost map's where the build has one (the turbo four 70 to 120, the kei 10 to 65), the
spec target otherwise.

  | build | base b0 kPa (read at rpm) | lowest target | highest target | highest / base (check: 2 at most) | base over lowest target | spring shipped | spring new |
  |---|---|---|---|---|---|---|---|
  | boxer-four-turbo-unequal | 69.8 (6900) | 100.0 | 100.0 | 1.43 | 0.70 | 70 | 90.7 |
  | flat-plane-v8-39-twin-turbo | 69.9 (2787) | 130.0 | 130.0 | 1.86 | 0.54 | 70 | 73.4 |
  | inline-five-turbo-rally | 77.1 (2900) | 130.0 | 130.0 | 1.69 | 0.59 | 80 | 88.9 |
  | kei-660-triple-turbo | 20.1 (7700) | 10.0 | 65.0 | 3.23 FAILS | 2.01 over | 10 | 19.4 |
  | rotary-twin-13 | 30.6 (7700) | 70.0 | 70.0 | 2.28 FAILS | 0.44 | 50 | 68.5 |
  | straight-six-twin-turbo-30 | 68.0 (2140) | 100.0 | 100.0 | 1.47 | 0.68 | 70 | 74.0 |
  | three-cylinder-10-turbo | 62.3 (6200) | 100.0 | 100.0 | 1.61 | 0.62 | 60 | 77.2 |
  | turbo-four-20-gdi | 68.4 (6700) | 70.0 | 120.0 | 1.75 | 0.98 | 60 | 70.9 |
  | twin-turbo-hot-vee-v8-40 | 61.5 (2833) | 120.0 | 120.0 | 1.95 | 0.51 | 60 | 64.1 |
  | v6-35-twin-turbo-pickup | 61.3 (3507) | 100.0 | 100.0 | 1.63 | 0.61 | 60 | 71.2 |

- **The check fails on two:**
  - **the kei:** its highest target is 3.2 times its base, and its base (20.1 kPa, today) already stands at twice its
    own lowest target (10 at 7700 rpm and over). Today's kei cannot come down to its own map at the top, with any
    kFace: a content question (below).
  - **the rotary:** 2.28, its base read at 7700, the surge-flagged mismatch point of §2b, where its gate is most open
    (0.21). At 4127 (gate 0.16) its base reads 44.6, which gives 1.57. Which point reads a build's base is the rule's
    weak place. A twin with a steady surge flag at its top gives a base its spring does not set alone.
- **Predictions before the run** (kFace 0.17 plus (b), these springs; only the kei and the rotary differ from the run
  above):
  - kei: tip-in within 0.6 s; 3233 at 50 kPa or more; 7700 near today's 20 (over its 10.6 by the build, as today);
  - rotary: shift ending at 56 or more; tip-in within 0.45 s (shipped 0.35); 7700 at 44 or more;
  - the other eight as in the run above (the flat-plane's 7900 still about 100: its spring is unchanged).
- **Measured** (18:48 UTC):

  | prediction | measured | held? |
  |---|---|---|
  | kei tip-in within 0.6 s | 0.47 s (shipped 0.45), 7.7 kPa over (shipped 14.2) | yes |
  | kei 3233 at 50 or more | 50.2 (shipped 54.4) | yes, by 0.2 |
  | kei 7700 near 20 | 20.1, the gate 0.61, duty 0.00 (its own map asks 10.6) | yes |
  | rotary shift ends at 56 or more | 62.8 (shipped 56.6) | yes |
  | rotary tip-in within 0.45 s | **0.85 s** (shipped 0.35) | **no** |
  | rotary 7700 at 44 or more | 46.8 (shipped 47.0) | yes |

  - **The rotary's slower tip-in is not the clamp's,** as the lead and I read it at 18:43. It stands with the spring
    unclamped (68.5 kPa) as with the clamped one (76.0): 0.85 s both. It comes with kFace 0.17 and a spring of
    either size; with kFace 0.17 and its shipped 50 kPa spring the reach was 0.35 s but short of the target (62.0 of
    70 at 6 s). Not traced.

### 2c, part 3. The flat-plane at 7900: what the model's poppet is made of (18:54 UTC)

**The housing through a cycle, measured** (a scratch sim exposing the housing's pressure and the gate's balance each
control step; the flat-plane at 7900 rpm, kFace 0.17 plus (b), the ruled spring 73.4 kPa):
- the housing swings 264 to 422 kPa absolute at about 260 Hz (period 3.9 ms, a pulse each turbine's four cylinders);
- at each peak over about 405 kPa the gate's clipped balance, `open = clamp((signal (1 − duty) + push − spring) /
  span, 0, 1)`, reads 0.03 to 0.13 for one step, and 0 for the rest of the cycle;
- the lift's 40 ms lag (machine.fm, `turb[t].lift`) averages that clipped series into a steady 0.019.

**So the model's poppet rectifies the pulse: it clips before it lags.** A real poppet and diaphragm have mass and
damping, so the force is filtered by the mechanism before the seat can open; the gate cannot answer a 260 Hz pulse
it never moves for. The mend this points at is the poppet's dynamics, not a stiffer spring for one build.

**Measured: the push in the gate's balance low-passed before the clip** (the lift's 40 ms lag kept; the ruled
springs; kFace 0.17 plus (b)):

| force filter | flat-plane 7900 boost (shipped 123.1) | rotary 4127 swing | rotary 7700 swing (shipped 3.9) | boxer 3280 swing (shipped 5.1 to 6.3) | V6 3507 swing (shipped 4.8 to 5.6) | turbo four 6700 swing |
|---|---|---|---|---|---|---|
| none | 100.5 | 0.74 | 0.83 | 7.8 | 3.9 | 0.55 |
| 5 ms | **123.1** | 0.78 | 3.9 | 4.7 | 4.2 | 0.60 |
| 10 ms | 123.1 | 0.91 | 3.9 | 4.2 | 4.4 | 0.70 |
| 20 ms | 123.1 | 1.13 | 4.1 | 4.9 | 4.7 | 0.73 |
| 40 ms (the actuator's own lag) | 123.1 | **6.2** | 4.2 | 4.8 | 4.1 | 0.93 |

- Any filter of 5 ms or more gives the flat-plane its shipped boost back. Its gates then stand shut (0.000) with the
  duty at its stop (0.95): at 7900 it is the pair's capacity under a 130 kPa target. Its 6.7 kPa swing is shipped's,
  from that capacity, not the loop.
- 40 ms brings back the rotary's hunt (6.2 kPa): a lag inside the gate's own pneumatic loop.
- 5 to 10 ms leave every other point at or under its shipped swing.
- The rotary's 7700 rises from 0.83 to 3.9 with any filter, back to its shipped 3.9. The filterless 0.83 was itself
  the rectifying gate's relief of its steady surge-flag point (§2b).
- **The constant wants a source:** the actuator's mechanical bandwidth (a diaphragm-and-poppet's natural frequency,
  or a maker's response time for the poppet itself, as against the 40 ms pneumatic lag already held). 5 to 10 ms
  is what serves, measured; it is not chosen.
- Without the filter, (a) loses the flat-plane's boost at 7900; with it, (a) and its springs give back every held
  loss measured. (a) is not filed until the constant is sourced and the census rerun.

### 2c, part 4. The rotary's tip-in, again with the force filter in (18:58 UTC; the lead's ruling, 18:54)

| force filter (spring 68.5 kPa, kFace 0.17 plus (b)) | rotary tip-in to 95 % of 70 kPa | rotary shift, end | kei tip-in |
|---|---|---|---|
| none | 0.85 s | 62.8 kPa | 0.47 s |
| 5 ms | 0.73 s | 66.4 | 0.45 |
| 10 ms | 0.58 s | 61.2 | 0.45 |
| shipped | 0.35 s | 56.6 | 0.45 |

- **The filter takes part of it (0.85 → 0.58 s at 10 ms), not all.**
- ~~Traced, the rest is the start, not the spool.~~ **Retracted (19:07 UTC), my probe's error:**
  - the "shipped" trace row I read as the tip-in's start (72 kPa, the shaft at 12,000 rad/s) was the PULL's row at
    8.00 s. I had set `N2_ONLY_PULL=` empty, and `getenv` counts an empty variable as set, so only the pull ran.
  - Read again in one binary, both trees start the tip-in at about 3 kPa:
    - entered from rest: shipped 0.35 s, patched (10 ms filter) 0.58;
    - entered from full load (full throttle 1 to 5 s, then pedal 0.15): shipped 0.32, patched 0.34.
  - So from rest a cost of some 0.23 s stands, and it is untraced.
  - In the same run the shipped rotary's 0.35 s is a crossing it does not hold: it ends the tip-in's 6 s at 56.5 of
    70 kPa, where the patched one ends at 68. Its "reach" is an overshoot that falls away, a weakness of the probe's
    measure for this build.
- Comparisons across runs are void where the host binary was rebuilt over merges in between: the shipped shift's
  56.6 earlier against 68.3 in this run is that. From here, every comparison is within one run.
- (a) is not filed over this half second until that is read.

### 2c, part 5. The poppet's constant: sources and the arithmetic (19:07 UTC; a reader's search, my arithmetic)

**Sourced:**
- **Liang and Holmbom, "Boost Control with Turbo Speed Sensor and Electric Wastegate"** (MSc, Linköping with Volvo
  Cars, 2016), Fig. 5.37, p. 85: "a peak at around 150 Hz is detected that is not explained by the frequency of the
  exhaust valves"; p. 88: "For the vacuum actuator a peak at around 150 Hz grows bigger with increasing engine speed".
  The authors do not call it the actuator's natural frequency; that reading is the reader's.
- **GM, US 11,598,253 B1** (2023): a mechanism's "predetermined resonant frequency ... such as 55-60 Hertz". The fetch
  tool cut the middle of that sentence, and whether it is the bare mechanism's or with the patent's resonator is
  unclear.
- **MHI, US 10,234,038 B2** (2019): the valve body's natural frequency "preferably equal to or less than 33
  [Hz]/√2=23 [Hz]": a design target.
- **BorgWarner EFR internal-wastegate guidance** (2013): the rod strokes "by up to 17mm"; the standard canister
  cracks at 8.8 psi and strokes fully at 20.6. That is a stiffness of about 4.8 kPa per mm over the diaphragm.

**The arithmetic, a mass on a spring** (no source gives the moving mass or the diaphragm's area: both judgement):
- With a 2000 mm² diaphragm (a spring maker's worked example, NorenSpring, as the reader summarised it: no verbatim
  quote), k ≈ 2000 mm² × 4.8 kPa/mm ≈ 9.6 N/mm.
- With 0.2 kg moving (poppet, rod, plate; the lead's rough figure, judgement), f = √(k/m) / 2π ≈ 35 Hz, τ = 1 / (2π f)
  ≈ 4.6 ms. The lead's own rough reckoning, 13 kN/m with 0.2 kg: 41 Hz, 3.9 ms.
- The sourced frequencies give τ = 1 / (2π f): 150 Hz 1.1 ms; 55 to 60 Hz 2.7 to 2.9 ms; 23 Hz 6.9 ms.
- **The bracket: 1.1 to 6.9 ms; the two with a mechanism behind them, 2.8 ms (GM) and 4.6 ms (EFR's stiffness,
  judged mass).**

**The measure across it** (held, the ruled springs, kFace 0.17 plus (b)):

| force filter | 1 ms | 2 ms | 3 ms | 5 ms |
|---|---|---|---|---|
| flat-plane 7900 boost kPa (shipped 123.1) | 111.6 | 123.1 | 123.1 | 123.1 |
| rotary 4127 swing | 0.6 | 0.7 | 0.6 | 0.8 |
| rotary 7700 swing (shipped 3.9) | 3.9 | 2.9 | 4.0 | 3.9 |
| boxer 3280 swing (shipped 5.1 to 6.3) | 4.9 | 4.8 | 4.0 | 4.7 |
| V6 3507 swing (shipped 4.8 to 5.6) | 4.0 | 3.9 | 3.7 | 4.2 |
| turbo four 6700 swing | 0.6 | 0.5 | 0.5 | 0.6 |
| rotary tip-in from rest (shipped 0.35 s, in the same run) | 0.76 | 0.73 | 0.73 | 0.73 |

- 2 ms and over serve on every held point; 1 ms (the 150 Hz reading) gives back only part of the flat-plane's boost.
- The two readings with a mechanism (2.8 and 4.6 ms) both serve. **Proposed: 3 ms**, GM's 55 to 60 Hz, the one
  measured resonance of a mechanism. It sits inside the bracket and inside what serves, so it is a reading and not a
  choice.
- The rotary's tip-in from rest (0.73 s against 0.35) does not follow the constant over 1 to 5 ms; it is untraced.

### 2c, part 6. The rotary's base at 4127, and the kei's two candidates (19:20 UTC; (a)'s sim: kFace 0.17, (b), the poppet's force through 3 ms)

**The rotary, its base read by the lead's rule** (full pedal at a speed of its highest target, never at a
surge-flagged point): 4127 rpm, base 44.6 kPa, highest over base 1.57, inside the check. New spring = 50 + 0.14 ×
(193.4 − 101.3) = **62.9 kPa**.
- Tip-in from rest: first crossing of 95 % at 0.73 s; ends at 68.2 of 70 kPa.
- Shipped, the same binary: crosses at 0.35 s, ends at 56.5.
- Shift: ends at 62.6 (shipped 68.3 in that run).
- So the rotary crosses later and stays, where shipped crosses early and sags. By the lead's ruling the meter says
  both. The shift's 62.6 against 68.3 is a loss of 5.7 kPa at its end; untraced.

**The kei: a build its own sources say cannot exist.** Its map tapers its target from 65 kPa (to 3233 rpm) to 10 (from
7700). Its shipped base is 20.1 kPa, twice its lowest target and a third of its highest (3.2 times over: no actuator
the sources describe doubles its base more than twice). The two least changes that make it a build that could exist,
measured (the predictor's curve; the transient probe; the shipped tree against (a)'s):

| | spring | map | torque at 3680 / 4127 / 5020 rpm (N m) | at 6807 / 7700 | top power (7700) | tip-in |
|---|---|---|---|---|---|---|
| shipped (today's tree) | 10 kPa | 65 → 10 | 94.6 / 95.0 / 85.8 | 66.8 / 65.0 | 52.4 kW | 0.45 s, 14.2 over |
| (a), its spring by the rule, map as shipped | 19.4 | 65 → 10 | 94.3 / 95.7 / 87.1 | 67.4 / 64.7 | 52.2 kW | 0.45 s, 7.6 over |
| candidate 1: the taper's floor raised to half its highest target | 38.9 | 65 → 32.5 | 94.3 / 95.5 / 80.6 | 74.8 / 72.9 | 58.8 kW | 0.45 s, 5.2 over |
| candidate 2: its highest target lowered to double its base | 19.4 | 40.2 → 10 | 80.1 / 84.4 / 83.3 | 66.8 / 64.9 | 52.3 kW | 0.26 s to 40.2, 6.5 over |

- **Candidate 1** keeps the midrange and gives the top 8 to 12 % more torque (peak power 52.4 → 58.8 kW). It pulls
  harder at the top, where the shipped one fades.
- **Candidate 2** keeps the top and takes 11 to 15 % off the midrange's peak (3680 to 4127 rpm). It pulls softer
  through the middle.
- **(a)'s spring with the map as shipped** reads as shipped in torque at every point but holds 20.1 kPa at 7700
  against its own 10.6: the build's contradiction kept, not hidden.
- **Judgement, for P and the owner:** a 660 cc triple's taper to 10 kPa at the top reads as Japan's voluntary 64 PS
  (47 kW) limit for kei cars (recalled, not sourced here). Shipped, it already makes 52.4 kW at 7700. Candidate 1
  takes it to 58.8, further over; candidate 2 leaves the top where it is. Which reading of the build P meant is
  P's to say.

### 2c, part 6b. The kei's three for the owner, read held on the shipped tree (23:33 UTC)

**Set-up:** the shipped simulator and the shipped spring (10 kPa), since (a) waits on the scrolls' mend. The
candidates' maps are as in part 6 (the scratchpad's kc/; their (a) springs set back to 10). tee-dyno held steps,
upward, 20 s and 5 s, the settles pressed, 288.15 K. The kei's turbo is single-scroll: it is not one of the four
starved builds.

| rpm | shipped: N m, kW, boost / its target, gate | (1) the floor raised | (2) the top capped at 40.2 kPa |
|---|---|---|---|
| 3000 | 75.6, 23.8, 32.1 / 65.0, 0.00 | the same | 75.1, 23.6, 31.1 / 40.2 |
| 3680 | 93.8, 36.2, 65.0 / 65.0, 0.05 | the same | **79.5 (−15 %)**, 30.7, 40.2 / 40.2 |
| 4127 | 94.0, 40.6, 62.5 / 62.5, 0.13 | the same | **82.0 (−13 %)**, 35.4, 40.2 / 40.2 |
| 5500 | 70.5, 40.6, 32.3 / 31.3, 0.32 | 72.4 (+3 %), 41.7, 35.5 / 34.8 | 70.6, 40.7, the same |
| 6500 | 63.6, 43.3, **19.9 / 15.1**, 0.52 | **70.0 (+10 %)**, 47.7, 33.3 / 32.5 | 63.5, 43.2, the same |
| 7700 | 64.9, **52.3**, **20.0 / 10.6**, 0.62 | **71.4 (+10 %), 57.6**, 33.6 / 32.5 | 64.5, 52.0, 19.5 / 10.6 |

- **Measured, held: the predictor's figures stand.**
  - Shipped, the kei holds 20 kPa at its top against its own map's 10.6, its gate 0.62 open: its turbine can give no
    less there. The build's map and its turbine disagree.
  - (1) brings the map up to what the turbine gives and more: +10 % at the top, 57.6 kW.
  - (2) keeps the top as it is and takes 13 to 15 % off the midrange's peak.
  - (3), the class's 47 kW: no map, spring or gate up to 35 mm reaches it (part 6, measured on (a); its top is set by
    the turbine's nozzle). It needs the turbine matched again, the boost window's matching, or an ECU torque limit
    the model does not have.
- **For P and the owner:**
  - Shipped already makes 52.3 kW, over the 47 kW the kei class keeps to (recalled, not sourced here).
  - (1) goes further over; (2) leaves the top where it is.
  - Which the build meant is P's to say, and the owner's to hear.
- **Ruled (the lead, 23:35):** neither (1) nor (2). The kei is matched to its class's figure in the boost window's
  matching, with the four twin-scroll builds, and stays as shipped until then.
- **The class's figure, sourced** (a reader, 23 Dec; the lines verbatim in Japanese on the pages):
  - **The 64 PS (47 kW) cap** is a voluntary restraint among JAMA's makers, not a law, held since 1987 and standing
    today.
    - kuruma-news.jp/post/556208 (26 Sep 2022): 「日本自動車工業会において、軽自動車の最高出力（馬力）の上限を64psにするという
      自主規制がおこなわれている」;
    - bestcarweb.jp/news/entame/1494038 (21 Apr 2026): 「1987年から続く64馬力を上限とする自主規制が存続している」.
    - No primary statement of JAMA's own was found.
  - **Makers' sheets for a turbo 660 triple:**
    - Suzuki R06A intercooled turbo (Alto Works HA36S): 47 kW / 6000 rpm, 100 N m / 3000 rpm
      (suzuki.co.jp/suzuki_digital_library/pdf/1_auto/altoworks/34.pdf);
    - Honda S07B turbo (N-BOX): 47 kW / 6000 rpm, 104 N m / 2600 rpm
      (honda.co.jp/Nbox/common/pdf/nbox_spec_list.pdf);
    - Daihatsu KF turbo: 47 kW / 6400, 100 N m / 3600 (a catalogue site only, carview.yahoo.co.jp).
  - **How one stays there:** Honda's S07B page (global.honda/jp/tech/engine/car/S07B_nbox_vtec/) says the wastegate
    is electrically actuated and "precisely controlled to get the optimum boost pressure where boost is needed", and
    that the engine makes its peak power at a lower speed than its predecessor. A map tapering at the top, or a
    turbine's size: not found.
- **Against the build** (shipped, held, part 6b): its peak torque is 94 N m at 3680 to 4127 rpm, against the sheets'
  100 to 104 at 2600 to 3600. Its power is 52.3 kW at 7700 against 47 at 6000. So the shipped kei comes on later and
  makes more, higher.
  - The sources point at a smaller turbine and an electric gate holding the top. The content's map, tapering to 10.6
    kPa at the top, reads as the second of the lead's two ways; its turbine cannot follow it. The match decides.

### 2c, part 7. (a)'s held census, and the boxer's nine copies (19:24 UTC; one run, both trees)

(a) = kFace 0.17, (b), the poppet's force through 3 ms before the clip, the springs by the 18:43 reading with the rotary's
base at 4127 (62.9 kPa). C's held meter, 20 to 26 s, dT 0. The shipped tree carries no duty field (its column reads 0).

  | build | rpm | swing shipped kPa | swing (a) | boost shipped | boost (a) | duty shipped | duty (a) |
  |---|---|---|---|---|---|---|---|
  | boxer-four-turbo-unequal | 3280 | 5.1 | 4.0 | 100.0 | 100.0 | 0.00 | 0.29 |
  | boxer-four-turbo-unequal | 6900 | 1.7 | 0.7 | 100.0 | 100.0 | 0.00 | 0.38 |
  | flat-plane-v8-39-twin-turbo | 2787 | 21.4 | 20.7 | 117.6 | 118.5 | 0.00 | 0.61 |
  | flat-plane-v8-39-twin-turbo | 7900 | 6.7 | 6.7 | 123.1 | 123.1 | 0.00 | 0.95 |
  | inline-five-turbo-rally | 2900 | 1.6 | 1.2 | 130.0 | 130.0 | 0.00 | 0.46 |
  | inline-five-turbo-rally | 6900 | 0.8 | 0.8 | 24.1 | 24.1 | 0.00 | 0.52 |
  | kei-660-triple-turbo | 3233 | 3.5 | 3.5 | 54.5 | 54.4 | 0.00 | 0.86 |
  | kei-660-triple-turbo | 7700 | 0.6 | 0.5 | 20.1 | 20.1 | 0.00 | 0.00 |
  | rotary-twin-13 | 4127 | 15.3 | 0.6 | 67.4 | 70.0 | 0.00 | 0.42 |
  | rotary-twin-13 | 7700 | 3.9 | 3.8 | 47.2 | 48.3 | 0.00 | 0.64 |
  | straight-six-twin-turbo-30 | 2140 | 7.2 | 5.7 | 100.0 | 99.9 | 0.00 | 0.44 |
  | straight-six-twin-turbo-30 | 6900 | 0.3 | 0.2 | 100.0 | 100.0 | 0.00 | 0.77 |
  | three-cylinder-10-turbo | 6200 | 2.2 | 0.8 | 100.0 | 100.0 | 0.00 | 0.47 |
  | turbo-four-20-gdi | 6700 | 24.8 | 0.5 | 76.7 | 73.0 | 0.00 | 0.24 |
  | twin-turbo-hot-vee-v8-40 | 2833 | 1.1 | 0.6 | 120.0 | 120.0 | 0.00 | 0.61 |
  | twin-turbo-hot-vee-v8-40 | 6700 | 3.0 | 3.0 | 71.5 | 71.5 | 0.00 | 0.76 |
  | v6-35-twin-turbo-pickup | 3507 | 5.6 | 3.7 | 100.0 | 100.0 | 0.00 | 0.45 |
  | v6-35-twin-turbo-pickup | 5900 | 0.4 | 0.4 | 15.0 | 15.0 | 0.00 | 0.48 |

- **Every held boost is within 1 kPa of shipped, except two that now sit on their targets:**
  - the turbo four 6700: 76.7 → 73.0, against its taper's 72.6 there, which shipped overshot;
  - the rotary 4127: 67.4 → 70.0, its target.
- **Every swing is at or under shipped.**
  - The hunts are gone: turbo four 24.8 → 0.5, rotary 4127 15.3 → 0.6, three-cylinder 2.2 → 0.8, boxer 6900
    1.7 → 0.7.
  - The rest are at shipped: the surge points (flat-plane 2787 20.7, straight-six 2140 5.7) and the capacity
    points (flat-plane 7900 6.7, hot vee 6700 3.0, rotary 7700 3.8).
- **The duty sits at 0.24 to 0.86 where the target is held,** clear of both stops. The exceptions:
  - the flat-plane 7900, 0.95 at its top stop, which is the pair's capacity under 130 kPa;
  - the kei 7700, 0.00 at its bottom, its base over its own 10.6 target (§2c part 6).
- **The boxer at 3280, nine copies:** shipped 4.29 to 6.34 kPa; (a) 0.75 to 4.97 (two copies near 0.8, seven at 4.0 to
  5.0). It is lower, not cured. The prediction of under 2 fails. Its swing is a slow point's, at 100 of 100 kPa,
  and untraced.

## 2b. Shipped points in compressor surge (the lead's ruling, 16:56: a finding in what ships)

Measured 17:25 UTC on today's tree, as shipped, at C's held points (full load, 20 to 26 s). The surge flag
(boost.flags 1) is read every row; the compressor's flow is boost.flow[0], the first turbo's.

| build | rpm | boost kPa | target | gate | surge flag, share of rows | flow kg/s, min to max | swing kPa | read |
|---|---|---|---|---|---|---|---|---|
| straight-six-twin-turbo-30 | 2140 | 100.0 | 100 | 0.05 | 0.72 | −0.018 to 0.140 | 7.2 | deep surge: the flow reverses, at its target |
| flat-plane-v8-39-twin-turbo | 2787 | 117.6 | 130 | 0.03 | 0.50 | −0.042 to 0.271 | 21.4 | deep surge: the flow reverses, under its target |
| rotary-twin-13 | 7700 | 47.2 | 70 | 0.00 | 0.61 | 0.196 to 0.198 | 3.9 | the flag without a cycle: steady, left of the line |
| twin-turbo-hot-vee-v8-40 | 2833 | 120.0 | 120 | 0.17 | 0.003 | 0.079 to 0.120 | 1.1 | grazing |
| the 14 other wastegated points | | | | | 0.000 | | | none |

- **Two shipped low-speed points cycle in deep surge:**
  - the flat-plane at 2787 rpm (14 Hz, the gate shut; §2's trace);
  - the straight-six twin at 2140 rpm, which holds its 100 kPa target while it does.

  Both ask a pair at a low speed for a ratio its compressors cannot hold right of their surge line. The mend is the
  build's: its target at those speeds (a taper, which an ECU map gives) or its match. That is content, and a baked
  value, not the gate.
- **The rotary at 7700 reads the flag with no cycle.** Its point stands steady left of the line with the gate shut,
  47 of 70 kPa. That is a mismatch at the top (task (17): its pair is weak at 6000 to 7200), and it reads only the
  first turbo's compressor.
- **The three "low top points" are not surge's cousins.** The rally five at 6900 (24 kPa of 130) and the V6 pickup at
  5900 (15 of 100) stand with their gates shut, steady flow and no flag. So do the hot vee at 6700 (72 of 120) and
  the kei at 7700 (20 of 65, its gate 0.61 open). Their shortfall is at the other end: suspected the turbine's or the
  compressor's capacity at the top. The choke flag (2) was not read. Not traced.

### 2b, part 2. The two surge builds: a taper from the compressor's own line (20:34 UTC; (a)'s simulator and springs)

**The line and the margin.** The model's surge line is each speed line's knee, a flow coefficient phiK
(compressor.fm; machine.fm's flag sets below 0.9 phiK with a ratio over 1.15). The taper keeps the compressor's flow at
the line or right of it: phi / phiK at or over 1.0 on every row of the held window. That is 10 % of flow inside the
model's own flag. The margin is the model's flag band; a search found the definition of surge margin but no design
figure for it (judgement, said).

**Measured** (a scratch sim exposing phi / phiK each control step; C's held meter, 20 to 26 s; the build's spec
target swept; the least phi / phiK over the window, then the surge flag's share of rows):

| build, rpm | the highest target with phi / phiK ≥ 1.0 | the sweep (target kPa: boost / least phi/phiK / flag share) |
|---|---|---|
| flat-plane 2000 | 80 (it makes 16 kPa at any target) | 70: 16 / 1.05 / 0; 90: 16 / 0.99 / 0; 130: 16 / 0.88 / 0 |
| **flat-plane 2787** | **110** | 100: 100 / 1.09 / 0; 110: 110 / 1.02 / 0; 120: 113 / −0.51 / 0.37; 130: 118 / −0.52 / 0.50 |
| flat-plane 3300 | 130 (all) | 130: 130 / 1.05 / 0 |
| flat-plane 3800, 4300 | 130 (all) | 130: 130 / 1.18 and 1.31 / 0 |
| straight-six 1500 | 100 (it makes 23 kPa) | all 1.29 to 1.42 |
| **straight-six 2140** | **none: surges at any target** | 50: 69 / −0.29 / 0.01; 70: 70 / −0.30 / 0.11; 100: 100 / −0.33 / 0.72 |
| straight-six 2600 | 80 (not monotonic) | 50: 70 / 0.66; 60: 70 / −0.23; 70: 70 / 1.23; 80: 80 / 1.12; 90: 90 / −0.30; 100: 100 / −0.32 |
| straight-six 3100 | 80 | 80: 80 / 1.09; 90: 90 / 0.98; 100: 100 / 0.82 |
| straight-six 3600 | 100 | 100: 100 / 1.22 |

- **The flat-plane: a taper cures it.** 110 kPa at 2787 rpm, 130 from 3300 (and 80 at 2000, where it makes 16
  anyway). This is a boost map for its "Maps" ECU, which has none today; the turbo four's and the kei's show the
  form. Its 2787 then stands on the line, 1.02, against the 120 kPa sweep point's deep surge.
- **The straight-six: a taper cannot cure it.** At 2140 its boost never falls under some 69 kPa at any target: that
  is its spring's base (68.0 kPa read with no duty, §2c'). The compressor is already in deep surge at its base, with
  the flow reversing (least phi −0.29).
  - Its cure is the base at that speed (the spring, which the 18:43 rule keeps), or its compressor matched smaller
    (task 20's matching). A content and matching question, for P and the lead.
  - It surges a little at 70 kPa too (11 % of rows), and from 3100 its line allows 80 to 100 only.
- **The straight-six's 2600 is not monotonic in its target** (60 and 90 surge, 70 and 80 do not): two states,
  suspected; not traced.
- **The check that would have found them,** as ruled: every shipped boosted build's held grid read for the surge
  flag, red on deep surge. On today's builds it is red on both. With the flat-plane's taper it would be red on the
  straight-six alone, until its content is decided. Not built yet: the next work, with the flat-plane's map, once
  the straight-six's road is ruled.

### 2b, part 3. The flat-plane's map measured, and the surge census of every boosted build (20:43 UTC)

**The flat-plane's map** (content copy; (a)'s simulator and springs; a boost map for its "Maps" ECU, 80 kPa at 2000
rpm, 110 at 2787, 130 from 3300, every gear alike; held 20 to 26 s, against the same build with no map):

| rpm | no map: boost / torque / least phi/phiK / flag / swing | with the map |
|---|---|---|
| 2000 | 15.8 / 356.9 / 0.88 / 0 / 0.8 | the same (the gate shut, the spool's) |
| 2400 | 55.6 / 524.6 / **−0.42 / 0.47** / 2.5 | 55.7 / 524.9 / **−0.42 / 0.48** / 2.5 (the gate shut: no target reaches it) |
| 2787 | 118.3 / 654.4 / **−0.52 / 0.50** / 21.2 | **110.0 / 700.8 / 0.95 / 0 / 0.5** |
| 3000 | 127.2 / 713.1 / **−0.52 / 0.14** / 27.9 | **118.3 / 711.2 / 1.01 / 0 / 0.5** |
| 3300 | 129.8 / 721.2 / 1.05 / 0 / 0.6 | 130.0 / 721.5 / 1.05 / 0 / 0.6 |
| 4300 | 130.0 / 689.0 / 1.31 / 0 | the same |

- **At 2787 and 3000 the map cures it,** and at 2787 the engine makes 7 % more torque (654.4 → 700.8 N m) on 8 kPa
  less boost: the surge cycle cost more than the boost it held. 3000 was a surge point the sweep had not read.
- **At 2400 the flat-plane surges on its spool with the gate shut** (55.6 kPa, the flow reversing): no target
  reaches it, as at the straight-six's 2140.

**The surge census, every boosted build's held grid** (twelve speeds from 1500 rpm to the redline less 100; (a)'s
simulator and springs, the flat-plane's map in; the flag's share of rows, the least phi/phiK of the FIRST turbo):

| build | points with the flag over 5 % of rows or the flow reversing (rpm: flag, least phi/phiK, boost kPa, swing kPa) |
|---|---|
| boxer | 1500: 0.09, −0.22, 5, 0.2 |
| flat-plane | 1500: 0.69, −0.30, 7, 0.5; **2664: 0.38, −0.49, 97, 17.0** |
| five | none |
| kei | 1500: 0.33, −0.46, 5, 0.3; 2082: 0.09, −0.19, 11, 0.6 |
| rotary | 4991 to 7318 (five points): 0.63 to 0.72, phi/phiK +2.2 to +2.9, 50 to 53, 3.4 to 3.9 |
| straight-six | **1991: 0.77, −0.43, 100, 7.7; 2482: 0.56, −0.30, 100, 9.7; 2973: 0.01, −0.27, 100, 8.3** |
| three-cylinder | 1500: 0.25, −0.38, 10, 0.4; 1945: 0.20, −0.21, 18, 1.0 |
| **turbo four** | **1973: 0.01, −0.52, 120, 21.0** |
| hot vee | 1500: 0.81, −0.41, 12, 1.0; 1973: 0.85, −0.40, 39, 3.8; **2445: 0.49, −0.52, 110, 13.7** |
| V6 | none |

- **Three kinds, read (judgement on the reading, measured figures):**
  - **deep surge at boost:** the flow reversing at full boost with a swing of 8 to 21 kPa. The turbo four's 1973
    (new; at its map's 120), the flat-plane's 2664 (between its map's 2000 and 2787: the map wants a point there),
    the hot vee's 2445, the straight-six's three. These are the owner's kind;
  - **reverse flow at a low spool:** 1500 to 2100 rpm, 5 to 18 kPa, swings under 1.1 kPa. The flow reverses at
    some instants (the pulses of a slow shaft); judgement: a mild, quiet surge of a barely turning wheel, of a
    different order from the first;
  - **the rotary:** the flag on 63 to 72 % of rows with its first compressor far right of its line. The flag reads
    either turbo and phi reads the first only, so its second compressor (task 22's "rotary 2nd compressor") is
    suspected; not read.
- **The check, before it is built, needs its definition ruled:** "deep surge" read as the flow reversing (least
  phi/phiK under 0) with a boost swing over some kPa. 5 kPa separates the two kinds here: 7.7 and more against 3.8
  and less. Then it is red today on the turbo four, the flat-plane, the hot vee and the straight-six.
- So the owner's question is wider than two builds: four ship deep surge at low-speed full load, and the turbo four
  (first.json's engine) is one.

### 2b, part 4. The owner's table: the four builds in deep surge, today and mended (20:53 UTC)

Measured on (a)'s simulator and springs (C's held meter, 20 to 26 s at full load, one copy each; a scratch sim exposing
each compressor's flow over its line, phi/phiK, both turbos of a twin). The swing's rate: the boost's up-crossings of
its mean (10 ms means, 1 kPa of hysteresis), a second: what is heard or felt as a beat. "On the line": the least
phi/phiK at or over 1.0. Top-point torques within 100 rpm of the redline read the limiter's cut, so the top is
judged by its boost.

**First, a taper is not a loss everywhere:** the flat-plane at 2787 rpm in surge, 118.3 kPa and 654 N m; on its line,
110.0 kPa and 701 N m: 7 % more torque on 8 kPa less boost.

| build, rpm | today: boost, swing, rate, torque | on the line (a target) | the difference |
|---|---|---|---|
| **turbo four 1973** (first.json's engine) | 120 kPa; 21.0 kPa at 0.5 Hz (a slow two-second surge cycle); 387.3 N m | 100 kPa (phi/phiK 1.18): 365.7 N m | −5.6 % torque; the 21 kPa cycle gone |
| flat-plane 2787 | 118 kPa; 21.2 kPa at ~14 Hz; 654.4 N m | 110 kPa (1.02): 700.8 N m | **+7.1 %** |
| flat-plane 3000 | 127 kPa; 27.9 kPa; 713.1 N m | 118 kPa (1.01): 711.2 N m | −0.3 % |
| flat-plane 2664 | 97 kPa; 17.0 kPa (census) | between the map's points: not measured | owed: a map point there |
| hot vee 2445 | 110 kPa; 13.7 kPa at 13.7 Hz; 663.4 N m | 70 kPa (1.06): 606.7 N m; or 80 kPa (0.93, flag 0): 636.1 N m | −8.5 %, or −4.1 % at 80 |
| straight-six 2140 | 100 kPa; 5.6 kPa at 21 Hz (a buzz: the flow reversing 21 times a second); 559.8 N m | no target reaches it at its base (69 kPa) | the two roads below |
| flat-plane 2400 | 55.6 kPa on its spool, the gate shut; 2.5 kPa at 20 Hz (flag 0.47, the flow reversing); 524.6 N m | no target reaches it | the two roads below |

- **By the ruled definition the flat-plane's 2400 is not deep surge:** its flow reverses (−0.42) but its swing is
  2.5 kPa, under 5. The straight-six's 2140 is just over, at 5.6. The check reads them so.

**The two that no target reaches: the roads, measured:**

| | road 1: the base lowered (spring and target at 2140) | road 2: the compressor matched smaller (the turbine kept) | left as it is |
|---|---|---|---|
| straight-six 2140 | on the line only near a 40 kPa target with a spring of 40 or less (phi/phiK 0.85 to 0.92): 424 N m (−24 %); 50 and 60 kPa still reverse briefly (4 to 5.6 kPa swings); a 40 kPa base under its 100 kPa target is 2.5 times: **fails "at most double"** | inducer 0.9 of matched (26.8 mm): 2140 out of surge (2.29), 570.4 N m (+1.9 %); **but at 6900 the boost falls to −21.8 kPa** (the small wheel chokes, a restriction); at 0.8: −42.1 | 100 kPa, 559.8 N m, a 21 Hz buzz of 5.6 kPa |
| flat-plane 2400 | not open to it: its gate is already shut there | inducer 0.9 (33.7 mm): out of surge, it spools to 130 kPa at 2400, 793.7 N m (+51 %); **but at 7900 the boost falls to −2.1 kPa**; at 0.8: −28.8 | 55.6 kPa on its spool, 524.6 N m, the flow reversing at 20 Hz, 2.5 kPa |

- **Measured: a uniformly smaller compressor cannot serve both ends** of either build. The low end comes out of
  surge, and the top chokes into a restriction.
- **Road 1 costs the straight-six a quarter of its torque at 2140** and fails the sources' "at most double".
- So for these two, "left as it is" is a real candidate: a big twin-turbo engine lugged at full load near 2100 to
  2400 rpm, its compressors in surge. Judgement: a buzz a person might expect from such an engine there.
- The honest mend for either is the match (task 20's): a compressor with a wider map, or a twin's turbos staged. That
  is beyond this window.

**The rotary's second compressor, read** (the check's need): at 5573 and 7318 rpm its flow reverses (phi/phiK −0.26
and −0.24) while its first stands at +2.9 and +2.2; the boost swings 3.4 to 3.9 kPa at 25 to 33 Hz.
- By the ruled definition (a swing over 5 kPa) it is not deep surge, though one of its two compressors runs with
  its flow reversing on two thirds of the rows, all the way from 4991 to 7318.
- The check reads both turbos, so it prints it. Whether the swing rule should hold for a twin whose other wheel
  carries the boost is for the lead.

**The turbo four's 1973 for the case:** today a 0.5 Hz cycle of 21 kPa, a slow surge the person feels as boost
coming and going every two seconds at 2000 rpm, full load; its map's 100 kPa there takes it away for 5.6 % of
torque.

### 2b, part 5. The surge census read again, settled (23:06 UTC; supersedes part 3's census and part 4's levels)

**Set-up**, given to VER at 22:14:
- the held probe (scratchpad hunt/n2phi4.patch), a fresh engine from rest at each speed, the engine dyno, full pedal
  from 1 s;
- the settles pressed at 3 and 5 s; held 130 s, read 120 to 130 s;
- the build's own 288.15 K; (a)+(b) with the rule's springs;
- twelve speeds a build from 1500 rpm to the redline less 100;
- simPHI3, which gives the unmodified simulator's audio to the byte.

**Drift**, the boost's mean over 125 to 130 s against 120 to 125: at most 0.67 kPa on all 120 rows. Each row is at
its level.

**Why read again:** part 3's census was read at 20 to 26 s. At the turbo four's 1973 rpm that window holds a cold
start's transient, the flow reversing with a swing of 17 to 25 kPa at 20 to 66 s. By 120 s it is gone: 120.0 kPa,
swing 1.35, phi/phiK at least 1.07. That agrees with VER's 130 s holds from both sides. **The turbo four's deep row
is withdrawn: settled, the default engine does not surge at 1973 rpm.**

**Deep surge, settled** (the flow reversing, phi/phiK under 0 on either compressor, and the plenum's swing over 5
kPa):

| build, rpm | boost kPa | swing kPa | least phi/phiK (turbo 0 / 1) | share of rows flagged | torque N m |
|---|---|---|---|---|---|
| hot vee 2918 | 119.7 | **28.6** | −0.50 / −0.52 | 0.03 | 691.3 |
| flat-plane 2664 | 109.7 | 15.1 | −0.52 / −0.51 | 0.52 | 618.4 |
| hot vee 2445 | 108.5 | 13.4 | −0.52 / −0.52 | 0.50 | 644.7 |
| straight-six 2973 | 100.0 | 10.3 | −0.28 / −0.28 | 0.04 | 518.4 |
| V6 3100 | 100.0 | 8.9 | −0.26 / +0.82 | 0.02 | 582.5 |
| straight-six 1991 | 100.0 | 6.0 | −0.36 / −0.34 | 0.78 | 537.6 |
| straight-six 2482 | 100.0 | 5.9 | −0.35 / −0.31 | 0.68 | 530.9 |

- **The straight-six's rows are S1's fault's doing, not the gate's or the match's** (S1, docs/handoffs/s1-cam-events.md,
  7e62306; VER: GO on its patch).
  - The lost charges tip both compressors into surge, and they stay there even if the cam is then frozen.
  - Held 400 s at 1833 rpm, full pedal: today 477 to 489 N m at 67 to 70 kPa; with s1-cam-events, 550 N m at 100 kPa
    (+14 %). It takes 2 to 3 minutes to show.
  - So my two levels at 1814 (69 kPa from below, 100 from above), its 2600 row, and the 1991 to 2973 rows above are
    read again after S1's patch lands.

- **Three of the four builds with deep rows are the twin-scroll builds**, whose second scroll is never fed
  (twin-scroll-feed.md). Their rows are true of today's simulator, not necessarily of the engine meant: the low end
  is where the starved scroll moves the turbine most.
- **The V6's 3100** is the one single-scroll build in surge, and it lies a step from P's hypersensitive 3009. Its
  turbo 0 reverses on 2 % of rows while turbo 1 stands at 0.82: a pair uneven at that point. N3 has the 3009 trace.
- Rows with a small share (0.02 to 0.04) and a large swing are brief reversals that throw the plenum, not a steady
  surge. Named as that.

**Mild** (the flow reversing on a slow spool, swing under 1.5 kPa): boxer 1500, flat-plane 1500, kei 1500 and 2082,
three-cylinder 1500 and 1945, hot vee 1500 and 1973.

**The rotary's pair:** its second compressor reverses from 4991 to 7318 rpm (phi/phiK −0.24 to −0.27, 67 to 74 % of
rows) with swings of 3.8 to 4.1 kPa, its first at +2.2 to +2.9. Ruled (20:56): a pair fallen into its uneven state,
a finding of its own. N3 traces it.

**Clean:** the five; the turbo four (settled).

**So the owner's table of part 4 is withdrawn as it stood:**
- its turbo-four row is a transient;
- its twins' rows wait on the scroll's mend;
- it is restated after the mend, on settled rows, with the V6's 3100 added.

### 2b, part 6. The rotary's second gate, confirmed by my own hand (23:17 UTC; N3's finding)

**Read:** machine.fm:1373-1374. For a sequential pair's second turbo, the gate's balance is s = signal + push, the
boost's signal NOT bled by the duty. The loop holds the first gate shut while the second opens at its 50 kPa spring
on the whole boost. Since 194d0370 (24 Nov), the file's first version of this code; no comment gives a reason.

**Measured** (the shipped simulator, against a scratch copy with those two lines removed so the duty bleeds both
gates; tee-dyno held steps, 20 s and 5 s, the settles pressed; the shipped rotary):

| rpm | shipped: boost kPa, torque N m, gates, surge flag (mean of bits) | both gates bled |
|---|---|---|
| 4127 | 67.1, 307.3, 0.16 / 0.86, 0 | 67.1, 306.9, 0.16 / 0.10, 0 |
| 5573 | 51.7, 289.8, 0.00 / 0.63, 2.28 | **60.4, 315.3 (+8.8 %), 0.11 / 0.06, 0** |
| 7318 | 48.0, 252.7, 0.00 / 0.76, 2.64 | **55.2, 289.1 (+14 %), 0.17 / 0.11, 1.99** |

- **Confirmed:** the second gate standing open on the unbled boost is the rotary's uneven pair. At 5573 the second
  gate shuts from 0.63 to 0.06, the surge flag clears and the torque rises 9 %.
- **Not as N3's spring-90 copy, which held 70.0 kPa:** with both gates bled the boost stands at 60.4 and 55.2 of a 70
  target, both gates a little open, and 7318 still flags. Why the loop holds under its target with both gates partly
  open is not traced: the push on two housings, or the transfer valve's share. It is owed before the mend.
- **The 60 against 70, traced (23:28 UTC):** the loop's integral acts only from 10 % under its target
  (machine.fm:1342, e < 0.1). At 60.4 of 70 the error is 14 %, so the integral is bled to 0. The feed-forward, written
  for one gate's balance with the push of housing 0, leaves both of the pair's gates a little open (0.11 and 0.06).
  - Measured on a scratch with both gates bled and the window at 0.2: **70.0 kPa at 5573 (334.6 N m, +15.5 % on
    shipped's 289.8) and 70.0 at 7318 (312.0 N m, +23 % on 252.7)**, the gates 0.11 / 0.06 and 0.16 / 0.10, the surge
    flag 0 and 0.06.
  - So the rotary wants two things in the mend: the duty on both gates, and a feed-forward that knows a sequential
    pair's two gates, or an integral that reaches. The second touches every wastegated build's loop, so it is a
    choice for the window with the tip-in pins measured again, not a rider on the first.
- **The narrow road alone, measured (23:30 UTC; the lead's 23:28):** both gates bled, and the feed-forward given the
  larger of the pair's two pushes (max of housings 0 and 2), the integral's window left at 0.1.
  - Result, to the digit the same as the bled gates alone: 60.4 kPa at 5573, 55.2 at 7318. **The narrow road leaves
    the rotary short.**
  - **Why, measured:** the gate's signal is the charge pipe before the intercooler (v1), the boost the plenum after it
    (v2). On the rotary at 5573 the pipe reads 78.2 kPa against the boost's 60.4: a drop of 17.8 kPa across the
    charge path. The turbo four at 4500 reads 125.0 against 119.9: 5.1.
  - The feed-forward (1 − (spring − push) / target) assumes the signal is the boost. So on the rotary it cracks the
    gates 18 kPa early, and the integral, out of its window, never closes the rest.
  - So what leaves the rotary short is its charge path's drop, not its pair. Two candidates:
    - a feed-forward on the signal the target wants, the target plus the pipe's present drop (it touches every
      wastegated build, by a little where the drop is small);
    - the rotary's charge path itself, a content question: an 18 kPa drop is a quarter of its signal, and its cooler
      may be small for its flow (X-021's warnings would say).
  - Either is a choice for the window, measured with every build's tip-in pins. The narrow road is still owed as the
    duty on both gates, which evens the pair (+8.8 % at 5573).
- The mend (the duty's bleed on both gates of a sequential pair, or what a real sequential pair's actuator plumbing
  is, with a source) is one cause and one patch for the boost's window. The rotary's tip-in, shift and pull are
  measured again on it.

## 3. The vanes at idle (n2-boost-cut.md §9; diesel-idle.md §7)

- **Today:** at a warm idle the loop drives a VGT's vanes to their floor. That floor is 0.195: the spec's `vaneMin`
  0.3 × 0.65 (machine.fm:600, my 7b69e964 of 25 Nov).
- Why the floor: the target is the spec's fixed one at every load (machine.fm:1282). With ECU model 0, or no baked
  boost map, `ecu.boostTarget()` is −1 (sim/ecu/ecu.fm:480-485), so an idle is always "under target".
- **The fault, as shipped** (warm idle, mix rms): the pickup −42.7 dB (−31.2 on the reference boost), the 2.0 CR
  −43.5 (−36.4), the tractor −44.3 (−26.0). At the tail they are 19.5 to 34 dB under, more than any turbine measured
  even shut (11 to 13 dB, Tiikoja / SAE 2011-01-1525).
- **With the vanes fixed open** (the measure a mend's idle would approach; diesel-idle.md §7), the turbine takes:
  - the pickup 7.3 dB at the tail against Natural;
  - the 2.0 CR 4.9;
  - the tractor 11.5.

  A real open turbine with flow takes 5 to 8. So the pickup and the 2.0 CR come inside; the tractor is 3.5 dB over.
- **Real practice, sourced** (a reader, 16:3x UTC, sources opened and read; texts in scratchpad/dl5/; quotes
  spot-checked):
  - **Heavy-duty, curb idle, mostly to fully shut.**
    - Vos, Shaver, Ramesh, McCarthy, Front. Mech. Eng. 5:52 (2019), a Cummins six with VGT and cooled EGR at 800 rpm,
      1.3 bar: Fig. 7G ("100% is an over-closed VGT") shows about 93 % closed on the fuel-efficient stock calibration
      and about 100 % for thermal management. The stock calibration "depends on elevated exhaust manifold pressure ...
      to drive EGR", by "an over-closed VGT".
    - Joshi et al. (with Cummins), Front. Mech. Eng. 3:8 (2017), pp. 4-6, the same class of engine: the stock idles use
      "a completely closed VGT" (warm-up) and "a mostly closed VGT" (stay-warm).
  - **Heavy-duty, a maker's service document:** Volvo/Mack K52535491 (NHTSA MC-10160192-9999), p. 2, 780 to 840 rpm.
    "VGT position should range between 6% and 14%", and "the VGT will open to 40%" while the DPF outlet is under
    60 °C. The tool's scale is read as % open (the reader's inference from the 40 % "open"), so about 86 to 94 %
    closed. This is a commanded test state, with coolant under 68 °C and EGR forced shut.
  - **6.7 L pickup class:** an aftermarket guide only (Rotomaster TDG, RAM 6.7 L): warm idle "often commands
    moderate-to-high closure", with no number.
  - **Light-duty passenger car:** nothing readable found.
- **So the shut vanes are the engine's practice, not the fault.**
  - The model's 0.195 of the nozzle open, some 80 % closed, sits inside what the sources show for a warm idle.
  - **Candidate (a), no boost target at idle, would contradict the sources, and is dropped.** Candidate (b), a
    load-scheduled floor, is not needed for the idle's position either.
- **The fault that remains is the size of the loss.** At the tail: 19.5 (the 2.0 CR), 29.4 (the tractor) and 34.0 dB
  (the pickup), against 11 to 13 dB measured on a shut turbine (Tiikoja, at 0.021 kg/s, 100 to 400 Hz).
  - That points at how the model's shut nozzle reflects or absorbs an idle's pulses: diesel-idle.md §7's candidate (b),
    "how the housing's small nozzle reflects the pulses, against Tiikoja's plateau". It does not point at where the
    vanes stand.
  - Its measure, owed: the model's tailpipe in third octaves, 100 to 400 Hz, shut against open, with the loss compared
    band by band to Tiikoja's. Under 100 Hz, where an idle's firing orders sit, nothing measured exists. That limit is
    stated, not worked around.
  - **Measured (17:xx UTC): the loss band by band**, the lead's ask. Each diesel's warm idle (p-idle-warm, 8 to 14 s)
    was rendered by tee-render:
    - **tail only:** a scratch sim that passes only exh.outL/R to listen.mix, every other input 0;
    - **the whole mix:** the sim as it is.

    Three ways each: as built, with the vanes fixed (content copy, `boost.vanes` Fixed), and with no turbo (content
    copy, `boost.kind` Natural). Third octaves come from one FFT over the 6 s (Hann window). The loss is the
    no-turbo tail's band level less the case's.

    ### pickup-diesel-67-inline-six
    | band (Hz) | 25 | 31.5 | 40 | 50 | 63 | 80 | 100 | 125 | 160 | 200 | 250 | 315 | 400 | 500 | 630 | 800 | 1000 |
    |---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
    | the turbo as built takes at the tail (dB, against no turbo) | 17.9 | 18.9 | 24.6 | 10.2 | 13.6 | 26.9 | 3.8 | 14.5 | 21.7 | 9.5 | 5.7 | -1.8 | 4.9 | 6.9 | 15.3 | 13.6 | 17.3 |
    | the turbo with its vanes fixed open | 4.2 | 4.7 | 3.5 | 1.5 | 4.4 | 7.4 | 2.6 | 1.7 | 7.5 | -0.9 | 1.4 | -2.2 | 1.5 | -0.7 | 3.8 | 2.3 | 4.4 |
    
    - as built: the mix's power under 100 Hz 96 %; the tail's 78 %
    - vanes fixed: the mix's power under 100 Hz 95 %; the tail's 96 %
    - no turbo: the mix's power under 100 Hz 97 %; the tail's 97 %
    
    ### diesel-20-common-rail
    | band (Hz) | 25 | 31.5 | 40 | 50 | 63 | 80 | 100 | 125 | 160 | 200 | 250 | 315 | 400 | 500 | 630 | 800 | 1000 |
    |---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
    | the turbo as built takes at the tail (dB, against no turbo) | 15.8 | 17.2 | 15.3 | 12.3 | 16.3 | 32.9 | 21.8 | 14.9 | 11.0 | 9.0 | -7.4 | -0.6 | 7.5 | 5.8 | 13.2 | 7.9 | 17.2 |
    | the turbo with its vanes fixed open | 2.6 | 2.7 | 6.1 | 1.1 | 4.8 | 7.0 | 2.6 | 0.1 | 2.1 | -1.6 | 2.0 | 1.7 | -0.3 | -1.9 | 3.0 | 1.8 | 3.5 |
    
    - as built: the mix's power under 100 Hz 97 %; the tail's 98 %
    - vanes fixed: the mix's power under 100 Hz 99 %; the tail's 98 %
    - no turbo: the mix's power under 100 Hz 98 %; the tail's 98 %
    
    ### tractor-15-inline-six
    | band (Hz) | 25 | 31.5 | 40 | 50 | 63 | 80 | 100 | 125 | 160 | 200 | 250 | 315 | 400 | 500 | 630 | 800 | 1000 |
    |---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
    | the turbo as built takes at the tail (dB, against no turbo) | 18.0 | 23.0 | -4.7 | 11.1 | 23.8 | 13.8 | 18.1 | 14.5 | 11.0 | 3.4 | -16.3 | -1.5 | 3.3 | 7.3 | 15.0 | 13.9 | 15.9 |
    | the turbo with its vanes fixed open | 7.7 | 6.8 | 5.4 | 2.9 | 8.4 | 11.3 | 6.3 | 6.8 | 3.4 | 3.0 | -4.1 | 0.6 | 3.6 | 1.7 | 6.5 | 4.1 | 5.2 |
    
    - as built: the mix's power under 100 Hz 92 %; the tail's 96 %
    - vanes fixed: the mix's power under 100 Hz 97 %; the tail's 97 %
    - no turbo: the mix's power under 100 Hz 97 %; the tail's 97 %

    **Read (measured):**
    - **92 to 99 % of an idle's power in the mix, and 78 to 98 % of its tailpipe's, lies under 100 Hz**: the firing
      orders and their first harmonics. So Tiikoja's 100 to 400 Hz can speak to a few per cent of the level only. The
      7 to 18 dB of the mix is decided under 100 Hz, where no measurement exists. That limit stands, as the lead
      allowed.
    - **Inside 100 to 400 Hz the model's shut turbine is not too lossy.** Its loss scatters by band from −16 to
      +22 dB, round 5 to 8 dB on the average: the pickup 3.8 to 21.7, the 2.0 CR −7.4 to 21.8, the tractor −16.3 to
      18.1. Tiikoja's shut vanes, at more flow, read 11 to 13 there. With the vanes open the model takes −2 to +7.5 dB
      against Tiikoja's 5 to 8.
    - **Under 100 Hz the model's shut turbine takes 10 to 33 dB** (the pickup 10.2 to 26.9, the 2.0 CR 12.3 to 32.9,
      the tractor −4.7 to 23.8). Open, it takes 1.1 to 11.3.
    - **Judgement, not measured:** Tiikoja's low-frequency loss is a flat plateau from the flow's losses ("with flow,
      the low-frequency transmission loss forms a flat plateau"). If that plateau extends under 100 Hz, as a
      resistance's would, a real shut turbine there takes some 11 to 13 dB. The model's 10 to 33 is then too much by
      up to 20 dB at the firing orders, and that is where the idle's level goes. This is the claim the mend has to
      test, and the next measure is a low-frequency source: a two-port or an engine measure under 100 Hz.
    - So the mend's target is the shut nozzle's loss at the firing orders, not its loss in the band measured.
- **The model against itself** (the lead's ask (2), 17:01 UTC): is the loss under 100 Hz the nozzle's quasi-steady
  one, or more?
  - **Why quasi-steady should hold there.** The housing (0.2 L) on its pipes is a low-pass with a corner near 6 kHz
    (C = V / (gamma p3) against the pipes' impedance). At 20 to 60 Hz the nozzle is a lumped resistance between two
    pipes.
  - **The reckoning.** The model's own orifice law (gas.fm, gamma 1.30) is linearised at each idle's measured working
    point (a scratch probe, warm idle held 8 to 14 s): the housing's pressure and temperature, the flow (the
    compressor's × 1.017 for the fuel), and the nozzle's area (boost.turbineHas × the vanes). The pipes' impedances
    were read from the solver itself: 1 / Y at the housing and z at the downpipe, a scratch sim exposing them. The
    upstream gas is taken isentropic. With G3 = dm/dp3 and G4 = −dm/dp4, and Z the pipes' mass-flow impedances
    (z / rho), the power transmission loss between the two anechoic pipes is
    10 log10((1 + G3 Z3 + G4 Z4)² / (4 G3² Z3 Z4)).

    | case | p3 kPa abs | T3 K | flow kg/s | nozzle mm² | p4/p3 | quasi-steady loss dB | played under 100 Hz dB (§3 table, 25 to 80 Hz) |
    |---|---|---|---|---|---|---|---|
    | pickup, as built | 174.7 | 576 | 0.0566 | 196 | choked | 30.1 | 10.2 to 26.9 |
    | pickup, vanes fixed | 108.9 | 590 | 0.0493 | 624 | 0.953 | 8.3 | 1.5 to 7.4 |
    | 2.0 CR, as built | 136.9 | 562 | 0.0161 | 78 | 0.736 | 21.9 | 12.3 to 32.9 |
    | 2.0 CR, vanes fixed | 106.5 | 566 | 0.0152 | 260 | 0.975 | 4.8 | 1.1 to 7.0 |
    | tractor, as built | 184.0 | 547 | 0.1272 | 399 | choked | 30.7 | −4.7 to 23.8 |
    | tractor, vanes fixed | 114.9 | 566 | 0.1066 | 894 | 0.901 | 13.1 | 2.9 to 11.3 |

    "Choked": at the mean housing pressure the mean flow is over the choked flow, so the nozzle's pulses are choked.
    It was linearised as choked.
  - **Read (measured, against the model's own law): no dynamics fault.** The played loss lies at or under the
    quasi-steady loss in every case: shut 22 to 31 dB against 10 to 33 played; open 5 to 13 against 1 to 11. Neither
    candidate the lead named (the housing's low-pass, or a reflection counted twice) is needed to explain it. Where
    played exceeds quasi-steady (the 2.0 CR's 80 Hz, 32.9 against 21.9), it is one band and not the rule.
  - **What sets the loss: the idle's expansion ratio.** At the pickup's idle flow, with the area chosen for each
    pressure, the quasi-steady loss is:

    | p3 kPa abs | 105 | 110 | 115 | 120 | 130 | 140 | 150 | 160 | 175 |
    |---|---|---|---|---|---|---|---|---|---|
    | nozzle mm² | 932 | 573 | 451 | 385 | 311 | 268 | 240 | 220 | 198 |
    | loss dB | 5.2 | 10.1 | 13.3 | 15.9 | 19.7 | 22.6 | 24.9 | 26.9 | 29.5 |

    Tiikoja's 11 to 13 dB plateau (100 to 400 Hz) corresponds here to a housing at some 112 to 117 kPa.
  - **One source on that pressure, read.** Vos et al. 2019, Fig. 8A (scratchpad/dl5/vos2019.pdf p. 9, read by eye
    off the plot): a six-cylinder Cummins at curb idle (800 rpm, 1.3 bar BMEP).
    - Exhaust over intake manifold: about 8 kPa on the stock fuel-efficient calibration (its VGT about 93 % closed,
      Fig. 7G);
    - about 120 kPa on the over-closed thermal calibration.

    The model's shut-vane idles stand at 25 to 49 kPa: the pickup 174.7 − 125.6 = 49, the tractor 184.0 − 135.5 =
    48.5, the 2.0 CR 136.9 − 111.5 = 25.4. That is three to six times the stock figure.
    - That engine runs EGR at idle, which takes flow off the turbine, and the figure is read by eye. So it bounds the
      class, not these builds.
  - **So, as the measure now stands** (judgement, from one source): the idle's loss is the model's honest
    quasi-steady loss at too high an expansion ratio. A "93 % closed" vane is an actuator's position, not a share of
    area. The model's floor, 0.195 of the open area, passes the idle's flow only at 1.4 to 1.8 bar. At the stock ΔP of
    some 8 kPa, the same law gives some 10 dB, which is Tiikoja's plateau.
    - The mend this points at: the floor's area, by the idle's back pressure (a source for the pressure, not the
      position). That is where the vanes stand in area, not candidate (a).
    - It is to be measured before it is proposed. Not done.
- **The idle's back pressure by class, from tables** (the lead's ruling, 17:02: more than one source, not by eye
  where a table exists; a reader, 17:55 UTC). The pickup class only has printed figures: Ford's workshop manuals' "Typical
  Diagnostic Reference Values", "Hot Idle" column, scanned tables hosted at charm.li. I read the 6.7 L row myself off
  the scan; the others are the reader's transcription. The pages say "Reference values may vary 20% depending on
  operating conditions, engine load, temperature, altitude, vehicle speed and other factors".

  | engine (Ford Power Stroke) | rpm | EBP abs | MAP abs | BARO | exhaust over intake | VGT duty | page |
  |---|---|---|---|---|---|---|---|
  | 6.7 L, 2011 F-Super Duty | 599 | 105 kPa (15.22 psi) | 99.31 kPa | 14.35 psi (98.9 kPa) | about 5.7 kPa | 53.72 % | PC/ED, table "6.7L 4V F-Super Duty", Sensors/Inputs; EGR_A_ACT 44.01 % |
  | 6.4 L, 2008 F-Super Duty (two-stage) | 688 | 16 psi (110.3 kPa) | 14.5 psi (100.0 kPa) | 14.35 psi | about 10 kPa | 95 % | the same page's 6.4L table |
  | 6.0 L, 2007 F-Super Duty | 726 | 117 kPa (17 psi) | 103 kPa (15 psi) | 96.5 kPa | about 14 kPa | 67 % | the same page's 6.0L table; its KOEO EBP 103 against BARO 96.5 shows a few kPa of slop |

  - **The pickup class, sourced: a warm idle's housing at 105 to 117 kPa absolute, 6 to 14 kPa over the intake.**
    The model's pickup stands at 174.7 kPa, 49 kPa over.
  - All three run EGR at idle (the 6.7 L's valve at 44 %), which takes flow off the turbine. So a turbine passing the
    whole flow would stand somewhat higher at the same area. That is unquantified here.
  - **The light 2.0 class and the heavy and tractor class: nothing printed found.**
    - The VW 2.0 TDI's manual gives the sensor's resistances only.
    - The GM Duramax LML's idle scan list has no exhaust pressure.
    - Castillo et al. (SAE 2013-01-1752) would not download.
    - The heavy class has Vos 2019's plot only (about 8 kPa over the intake, by eye).
  - So the floor's area can be set from a table for the pickup alone. For the 2.0 CR and the tractor the same handle
    would rest on the pickup class's figures and Vos's plot. That is the lead's to allow or not.
  - By the quasi-steady reckoning above, 105 to 117 kPa puts the pickup's loss at some 7 to 13 dB: Tiikoja's
    plateau.

- **The floor's area measured against the sourced band** (23:37 UTC; task 41; one run each).
  - Set-up: the shipped simulator; tee-render's idle-warm scenario; the last 3 s averaged. The spec's vaneMin is swept;
    the model's floor is 0.65 of it.
  - The predictions, written before the run (from the quasi-steady law, flow as area times the root of the drop):
    - the pickup reaches 105 to 117 kPa abs near vaneMin 0.6 to 0.7;
    - the 2.0 CR near 0.45;
    - the tractor near 0.65.

  | build, vaneMin (floor) | rpm | housing kPa abs | intake manifold | housing over intake | vanes | boost kPa | idle rms dBFS |
  |---|---|---|---|---|---|---|---|
  | pickup 0.30 (0.195), shipped | 749 | 138.1 | 110.3 | 27.8 | 0.195 | 9.0 | −52.3 |
  | pickup 0.45 | 749 | 116.4 | 105.1 | **11.3** | 0.293 | 3.8 | −48.3 |
  | pickup 0.60 | 749 | 110.0 | 103.3 | **6.7** | 0.390 | 2.0 | −43.2 |
  | pickup 0.75 | 749 | 107.3 | 102.5 | 4.8 | 0.488 | 1.2 | −40.4 |
  | 2.0 CR 0.30, shipped | 799 | 119.7 | 105.1 | 14.6 | 0.195 | 3.8 | −43.1 |
  | 2.0 CR 0.45 | 799 | 109.9 | 103.1 | **6.8** | 0.293 | 1.8 | −41.2 |
  | 2.0 CR 0.60 | 798 | 106.6 | 102.3 | 4.3 | 0.390 | 1.0 | −39.8 |
  | tractor 0.30, shipped | 699 | 164.7 | 121.0 | 43.7 | 0.240 | 19.7 | −43.6 |
  | tractor 0.60 | 699 | 120.2 | 107.4 | **12.8** | 0.390 | 6.1 | −43.5 |
  | tractor 0.75 | 699 | 113.3 | 104.9 | **8.4** | 0.488 | 3.7 | −39.5 |

  - **Measured: each build reaches the sourced band** (the pickup class's 6 to 14 kPa over the intake, Ford's tables;
    for the 2.0 and the tractor, the lead's allowed resting on that class plus Vos's 8 kPa):
    - the pickup at vaneMin 0.45 to 0.60;
    - the 2.0 CR at 0.45 (shipped's 0.30 stands at 14.6, the band's edge);
    - the tractor at 0.60 to 0.75.
  - The predictions held for the 2.0 CR and the tractor. The pickup reached the band from 0.45, lower than predicted.
  - **The shipped pickup stands at 138.1 kPa, not the 174.7 above** (read on an earlier tree, before G's network and
    the boost's later changes). Its excess over the band is 14 kPa, not 49. The figures above are to be read again on
    today's tree.
  - **The idle is louder as the floor opens, measured:** the pickup by 4 dB at 0.45 and 9 dB at 0.60; the 2.0 CR by
    2 to 3 dB. The tractor's level does not rise steadily: −43.6, then −47.8 at 0.45, then −43.5 and −39.5.
    - Suspected: more of the exhaust's pulse passes a more open turbine to the tail.
    - This is the clatter's question (n2-boost-cut.md §7) from the other side: it is for the owner's ear and X's
      meter, not a number to choose by.
  - **Not measured:** the spool from idle (t90) with the floor opened; the bake's low points; N3's low-speed surge on
    the 2.0 CR (the window's list, item 6), which a more open floor may move either way.
  - Nothing is proposed until those are read. It is a content value (vaneMin, each build's) for P and the boost window.
  - **The link to N3's 2.0 diesel at 2014 rpm** (23:40 UTC; the lead's 23:39; one run each): my held probe, a fresh
    engine from rest, the settles pressed at 3 and 5 s, held 130 s, read 120 to 130 s, 288.15 K, the shipped simulator.
    - Shipped (vaneMin 0.30): 140.0 kPa, the halves 139.96 and 140.07; swing 4.1 kPa; the flow at least +0.065 (no
      reversal); the flag 0; 319.7 N m.
    - vaneMin 0.45: 140.0 kPa; swing 4.4; the flow at least +0.065; the flag 0; 319.9 N m.
    - **So the floor does not move this point. But my set-up does not reproduce N3's cycle** (65 kPa every 2.1 s,
      for good). N3 read the unmodified simulator, each cell held until quiet or 130 s. The difference is the set-up
      (the presses, the start, the order of cells), asked of N3. The link stays open until one set-up shows both.
    - **Not measured,** kept in this one place: the spool from idle with the floor opened; the bake's low points.
  - **What flips the 2.0 diesel's cell at 2014 rpm between steady and N3's cycle, measured** (00:14 UTC; the lead's
    00:10). My probe (scratchpad hunt/n2phi5.patch), one cell, each run a fresh engine started at 2014 rpm, the
    settles pressed at 3 and 5 s, held 130 s, read 120 to 130 s, the shipped simulator, the shipped build, full pedal:

    | rate, block, start | boost, the halves kPa | torque N m | least flow | flagged | cycle-mean swing kPa |
    |---|---|---|---|---|---|
    | 48 kHz, 32 (mine), cold start | 139.96 / 140.07 | 319.5 / 320.0 | +0.065 | 0 | 4.1 |
    | 96 kHz, 32 | 140.03 / 139.93 | 319.9 / 319.6 | +0.065 | 0 | 5.1 |
    | 48 kHz, 256 | 139.96 / 140.07 | 319.5 / 320.0 | +0.066 | 0 | 4.3 |
    | 48 kHz, 512 | 139.96 / 140.07 | 319.5 / 320.0 | +0.066 | 0 | 4.6 |
    | 48 kHz, 32, held warm (LoadOptions::hold = warmEngine()) | 140.07 / 139.94 | 320.3 / 320.2 | +0.066 | 0 | 3.3 |
    | **48 kHz, 32, STARTED warm (LoadOptions::initial = warmEngine())** | **134.87 / 136.54** | **308.6 / 312.3** | **−0.033** | **0.195** | **68.9** |
    | 96 kHz, 32, started and held warm (N3's) | 136.28 / 135.69 | 309.8 / 309.2 | −0.033 | 0.193 | 64.3 |

    - **Measured: the start's temperature flips it.** The rate (48 or 96 kHz) and the block (32, 256 or 512) do not.
      The warm hold alone does not.
    - A cold-started engine settles on the steady state at 140 kPa. An engine started at its working temperatures
      falls into the cycle and is still in it at 130 s.
    - So both are states of the same shipped engine, the start choosing, as N3 found. My prediction (the rate) was
      wrong.
    - **For a person:** the application's own path decides which they get. Timeline.h:60-61 says tee-render and
      tee-validate set LoadOptions::hold, not initial. Whether the application starts warm (initial) is VER's third
      hand.
    - Untraced: what the warm start carries that the warm hold does not (the walls' heat, the exhaust's, or the
      shaft's speed at the first boost). That is the first thing to read in the window.

- **What it moves:**
  - the diesels' boost at idle and their spool from idle (not measured);
  - baked values: the boost at the bake's low points;
  - the clatter standing over the idle. The pickup's key-off reading is 5.54 to 5.67 as built and 2.75 to 2.97 with the
    vanes fixed (measured, n2-boost-cut.md §7).

## 4. One census, before anything is filed

On the 14 boosted archetypes and the 4 boosted combo builds, as built against each mend alone and against all three
together:
- the held boost at each build's top points and at the four hunting points (C's meter);
- the predictor's curve;
- the warm idle's rms and tailpipe;
- X's excess at every event (the cut, the limiter, the starts);
- the spool from idle (t90);
- the bake's check of which baked tables move.
