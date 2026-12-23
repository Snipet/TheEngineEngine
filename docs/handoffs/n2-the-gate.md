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

**The law, sourced.** GM, US 9,835,094 B2, eqs. 72 to 76 (read in full): the gate's balance takes the drop across the
valve times the seat's area, scaled by the levers, against the actuator's pressure times the diaphragm's area. As an
equivalent boost:

    k = (A_seat / A_diaphragm) × (r_valve / r_actuator) ≈ (d_seat / d_diaphragm)² × lever ratio

BorgWarner's EFR guide (p. 30) confirms the effect qualitatively: a soft-sprung gate "will blow open when exposed to
turbine inlet pressures prior to when it is commanded".

**The arithmetic, dimension by dimension** (each read in full; texts in scratchpad/dl4/):

| dimension | value | read in |
|---|---|---|
| internal gate seat, small | 20 mm | Edling Huvén, KTH MSc MMK 2010:81, pp. 21-22 (a Scania gate, assumed; 1:1 lever "so the force is the same on both sides") |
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
  - **Not measured:** the nozzle law's loss at idle flow.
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
