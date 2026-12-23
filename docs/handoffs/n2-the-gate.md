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
- **What `kFace` does to those seven: not measured yet. It is the first measure of this page's census**, since the
  push enters the feed-forward (:1340-1341) and the balance (:1371-1376). A larger push opens the gate sooner at high
  housing pressure. That may damp a hunt whose gate cycles shut against the housing, or lower a top point's boost
  further.
- **Mend design:** gains from each point's measured plant (the boost's gain and lag to a held step of duty), by a
  published rule read before use. It is proved by the held census.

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
- **Real practice: being sourced** (a reader, sources opened and read). Where a VGT's vanes rest at a warm idle, and
  for which engines: near shut for EGR drive and exhaust heat, or open. The choice between (a) and (b) waits on it:
  - (a) no boost target at idle: the machine's target scaled by load when no ECU map gives one;
  - (b) a load-scheduled vane floor.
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
