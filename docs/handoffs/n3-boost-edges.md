# N3: the boosted points that read two values, traced

23 Dec, 22:03 to 22:50 UTC (`date -u`). Asked by the lead. The air is 288.15 K in every
run, unless said. Measuring and tracing only: no code is proposed, and
nothing but this page is pushed.

## 0. The answers

| point | answer | whose |
|---|---|---|
| 1. pickup diesel, 2521 and 2774 rpm | **One level, 200 kPa.** The high cell is the boost's overshoot, accepted at its crest | the predictor's stop (host: P, C); the overshoot is the vanes' loop (N2) |
| 2. V6 pickup, near 3009 rpm | **Not a boost edge.** Whole charges are lost while the intake cam's phase moves (section 2) | the valvetrain's and cylinder's events: the lead to name |
| 3. flat-plane-v8-45, 3203 rpm | **The same fault.** This engine is naturally aspirated: it has no surge line | the same |
| 4. rotary's pair | Its second turbo's gate is never given the duty: it opens at its 50 kPa spring under a 70 kPa target | the boost model: N2 |
| 5a. straight-six, 2600 rpm | **The surge at 60 to 100 kPa is the lost charges.** With the phase still there is none at any target | as point 2 |
| 5b. straight-six, 1817 rpm | The 4.4 % is the lost charges, not the map. With the phase still, **two levels** (section 5) | as point 2; the two levels: N2 |

## 1. The tree and the tools

- Tree 9cbbbd2: sim 5a71fa80, content 4d3f86f4, host 5ee0c2b2, tools b953fe4a. The simulator is unmodified; the tip has
  moved since in documents only.
- **"The rig"** below is a scratch program that includes host/src/Predict.cpp whole and drives its own Rig class (the
  bake's drive). It reads the instance's memory and writes only what the predictor writes, except where a shaft's speed
  is said to be set.
- **Its control:** at the bake's eight speeds it gives `tee-dyno --bake-spark`'s loads and torques to every printed
  digit. A copy of Predict.cpp with one print line added gives the same points as the untouched one.
- `tee-dyno`'s stepped figures are marked. They are not compared with the rig's.
- "From below" is from idle or 1000 rpm, warm; "from above" is after 90 to 180 s at a higher speed. No settle is pressed
  unless said. phi/phiK is the compressor's flow over its surge line's; under 0 the flow reverses.
- All builds are in content/builds/archetypes. All figures are MEASURED unless marked READ.

## 2. The fault behind points 2, 3 and 5: a charge is lost when the intake closing moves past the crank

**READ:**
- `Valvetrain::place()` rewrites each cylinder's `ivo` every 16 samples from the phaser (valvetrain.fm:147, :200).
- The intake closing is found by `passed(before, a, ivc)` (cylinder.fm:458), with `ivc` as it stands at that sample.
- If the closing moves earlier past the crank between two samples, the test is false on both. `ivcNow` never comes, so
  `comb.charge` is never called (engine.fm:1917): that cylinder has no fuel and no heat for the cycle.

**One loss, traced** (V6 pickup, 3014 rpm, the rig): cylinder 3's closing due at t = 1.915 s made no charge. The cycle's
torque went from 632 to 511 N m. The boost then dipped to 98.7 kPa and recovered. Other losses took it to 88 to 96 kPa.

**Counted** (the rig, 30 s; "still" is a content copy whose cam map holds the shipped run's mean phase at every cell):

| build, rpm | shipped: charges lost | N m | still: lost | N m |
|---|---|---|---|---|
| v6-35-twin-turbo-pickup 3009 | 48 of 4515 (1.06 %) | 617.7 | 1 | 626.3 |
| v6-35-twin-turbo-pickup 3014 | 46 of 4521 (1.02 %) | 617.8 | 1 | 626.2 |
| v6-35-twin-turbo-pickup 3686 | 44 of 5528 (0.80 %) | 603.2 | 0 | 609.0 |
| straight-six-twin-turbo-30 1814 | 49 of 2721 (1.80 %) | 472.7 | 0 | 482.8 |
| flat-plane-v8-45 3200 | 44 of 6404 (0.69 %) | 405.9 | 0 | 410.6 |
| turbo-four-20-gdi 3356, 4144 | 0 | 347.7, 357.8 | 0 | 347.6, 357.7 |

- The phase dithers wherever the map slopes with speed, by the crank's own ripple. At the V6's 3014 rpm it moves
  between 48.4 and 50.0 deg.
- **Corrected (S1's find, confirmed here):** the turbo four does not escape. It loses none, but gets charges TWICE: the
  closing moved later, past the crank, is met again. This table's count could not see that; section 2c's does.
- The single loss in each still V6 run is not traced (it may be the count's own edge).

**By tee-dyno** (`--measure 10`), shipped then still: V6 3014 622.5, 629.6; flat-plane-v8-45 3200 408.4, 410.7;
straight-six 1814 483.2, 507.8.

### Point 2, the V6
- At tee-dyno's default 0.25 s measure, the shipped build's step at 3010 to 3016 rpm reads 601.8, 600.1 and 629.2 N m on
  three air copies, at 98 to 100 kPa. The window catches a lost charge or it does not.
- P's change (the next row at 50 deg) stops the phase moving there: 627.5, 628.9, 630.6.
- **One level:** five minutes from below and from above end at 616.2 and 618.4 N m, 100.0 kPa. Thermal settles pressed:
  617.4, 617.5. After a 3 s lift: 618.6, 615.4.

### Point 3, flat-plane-v8-45
- READ: its boost kind is "Natural". The engine with a 130 kPa target is flat-plane-v8-39-twin-turbo.
- Its 0.25 s reading is 403.5 shipped and 410.7 still, 1.8 % apart (tee-dyno).

### What it touches
- **P's census** (p-bake-steady.md 3i) compares a moving shipped phase with fixed ones. Where charges are lost, the loss
  is counted against the map. The straight-six's 4.42 % is this: the shipped 64.7 deg held still makes 507.8 N m
  against 496.2 at 60 deg (tee-dyno, 10 s). The turbo four's cells at 3356 and 4144 rpm lose no charges.
- **The bakes are not touched:** they hold the phase with no range.
- The other phased builds and the exhaust phasers: section 2c.

## 2b. Why the phase moves at a held speed, and what a person meets (the lead's 22:29; 22:51 to 22:56 UTC)

**The map is read at the crank's instantaneous speed (READ: ecu1.fm:161, :204), and the crank ripples with each firing.**
Traced every 16 samples for 0.4 s (the rig, 288.15 K). Both builds are custom layouts, held by the program's dyno.

| | V6 pickup, 3014 rpm | turbo four, 3356 rpm |
|---|---|---|
| crank speed within the trace, rad/s | 292 to 324 (lost charges in it) | 344 to 356 |
| phase asked, deg | 48.1 to 50.0 | 29.1 to 30.8 |
| most the phase moves in 16 samples | 0.0334 deg (its slew limit, 200 deg/s) | the same |
| intake closing, in the firing period | 105 deg of 120 | 43 deg of 180 |
| the phase advances there | 84 % of steps | none: it is always retarding |

- So it is not a hunt and not the two-stage switch. The phaser chases the ripple at its slew limit, once a firing, always
  at the same crank angles. **A closing that falls where the phase advances is lost; where it retards, it comes twice.**
  The V6 is the first kind and the turbo four the second.
- The size fits: a step of 0.0334 deg against the crank's 3.0 deg in the same 16 samples is 1.1 % of closings, against
  1.0 % counted.

**Driving, the V6 in its car** (its automatic in D, from rest, `ctl` as p-pull-auto, warm, 288.15 K; the closings
counted by the engine's own nIvc):

| pedal | time | closings | lost |
|---|---|---|---|
| full, 13 s pull | 13 s | 2232 | 0 |
| full | 45 s | 9765 | 0 |
| 0.7 | 45 s | 8800 | 3 |
| 0.5 | 45 s | 7532 | 29 |
| 0.3 | 45 s | 6424 | 26 |

(Read every 16 samples: a closing met twice is not seen here.)

- A hard pull runs through the map's slope (3014 to 3686 rpm) in under a second, in first gear, and stays above it.
- At a third to half pedal the box holds the engine on that slope. There one to four cylinders miss in a bad second, and
  about one every 1.5 s over the whole drive: a random single miss at a steady road speed.
- One run each. The same 13 s pull with the phasers fixed loses none.

### 2c. The baseline a mend is judged against (the lead's 22:50; 23:00 to 23:08 UTC)

Unmodified simulator, the rig on the program's dyno, 288.15 K. Each cell is a hold at a speed of the build's own cam map,
settled (3 s, the three settles, 2 s), then 20 s read sample by sample. An event is **lost** where a cylinder goes over
1.5 cycles without it, **twice** where it comes again within half a cycle. Expected closings are those seen, plus lost,
less twice. One run a cell. The limiter acted in none.

**Intake closings, full pedal** (rpm: lost, twice of expected; cells with neither are listed last):

| build | cells |
|---|---|
| boxer-four-turbo-unequal | 1000: 0, 12 of 667; 1814: 0, 1 of 1210; 2629: 1, 0 of 1752; 3443: 0, 3 of 2296; 5886: 19, 0 of 3923; 6700: 0, 24 of 4467. None: 4257, 5071 |
| economy-four-15 | 2514: 2, 0 of 1677; 3271: 2, 0 of 2181. None: 1000, 1757, 4029, 4786, 5543, 6300 |
| flat-plane-v8-39-twin-turbo | 3871: 15, 0 of 5162; 4829: 14, 0 of 6439; 5786: 1, 0 of 7715. None: 1000, 1957, 2914, 6743, 7700 |
| flat-plane-v8-45 | 2100: 31, 2 of 2800; 3200: 28, 3 of 4266; 6500: 0, 42 of 8667; 7600: 50, 0 of 10132; 8700: 31, 18 of 11600. None: 1000, 4300, 5400 |
| four-cam-v8-50 | 1000: 0, 15 of 1334; 1886: 13, 3 of 2514; 2771: 12, 0 of 3696; 3657: 24, 0 of 4876; 4543: 13, 0 of 6057; 5429: 9, 0 of 7238; 6314: 27, 1 of 8419. None: 7200 |
| straight-six-32-high-rev | 1000: 21, 0 of 1000; 1957: 30, 0 of 1957; 5786: 9, 0 of 5785; 6743: 0, 22 of 6743; 7700: 0, 23 of 7700. None: 2914, 3871, 4829 |
| straight-six-twin-turbo-30 | 1814: 37, 0 of 1814; 2629: 39, 0 of 2629; 3443: 42, 0 of 3443; 4257: 30, 0 of 4256; 5071: 0, 23 of 5071. None: 1000, 5886, 6700 |
| three-cylinder-10-turbo | 2486: 0, 23 of 1243; 3229: 0, 16 of 1614; 3971: 0, 20 of 1986. None: 1000, 1743, 4714, 5457, 6200 |
| turbo-four-20-gdi | 2571: 0, 21 of 1714; 2772: 0, 23 of 1848; 3131: 2, 21 of 2087; 3357: 0, 27 of 2238; 4143: 0, 19 of 2762; 4929: 4, 0 of 3285. None: 1000, 1786, 5714, 6500 |
| twin-turbo-hot-vee-v8-40 | 1000: 0, 7 of 1334; 2571: 9, 0 of 3429; 3357: 20, 0 of 4476. None: 1786, 4143, 4929, 5714, 6500 |
| v10-52 | 1000: 7, 0 of 1666; 2057: 0, 5 of 3429; 4171: 0, 52 of 6952; 5229: 12, 0 of 8714; 6286: 29, 25 of 10476; 7343: 62, 3 of 12238; 8400: 6, 0 of 14000. None: 3114 |
| v12-65 | 1000: 18, 0 of 2000; 2086: 0, 4 of 4172; 4257: 58, 0 of 8513; 5343: 3, 62 of 10686; 6429: 29, 6 of 12857; 7514: 0, 81 of 15029; 8600: 61, 1 of 17200. None: 3171 |
| v6-35-na | 3314: 19, 0 of 3315; 4857: 7, 0 of 4857. None: 1000, 1771, 2543, 4086, 5629, 6400 |
| v6-35-twin-turbo-pickup | 3014: 32, 0 of 3014; 3686: 38, 0 of 3685. None: 1000, 1671, 2343, 4357, 5029, 5700 |

**All three events at 0.3 pedal,** four map speeds a build, 10 s each (lost, twice; only cells where an exhaust event slipped):

| build, rpm | intake closing | exhaust opening | exhaust closing | expected |
|---|---|---|---|---|
| flat-plane-v8-39-twin-turbo 1957 | 0, 0 | 0, 33 | 23, 0 | 1305 |
| flat-plane-v8-39-twin-turbo 4829 | 9, 0 | 13, 0 | 0, 0 | 3219 |
| flat-plane-v8-45 2100 | 0, 25 | 0, 21 | 24, 0 | 1400 |
| four-cam-v8-50 1886 | 0, 0 | 0, 4 | 1, 0 | 1257 |
| four-cam-v8-50 4543 | 0, 20 | 12, 0 | 0, 6 | 3028 |
| straight-six-32-high-rev 1957 | 10, 0 | 19, 0 | 0, 25 | 978 |
| straight-six-32-high-rev 4829 | 16, 0 | 5, 0 | 0, 9 | 2415 |
| straight-six-twin-turbo-30 4257 | 8, 0 | 0, 5 | 1, 0 | 2128 |
| three-cylinder-10-turbo 3229 | 0, 7 | 0, 8 | 0, 10 | 807 |
| three-cylinder-10-turbo 3971 | 0, 11 | 11, 0 | 0, 6 | 993 |
| twin-turbo-hot-vee-v8-40 4143 | 0, 0 | 15, 0 | 0, 1 | 2761 |
| v10-52 2057 | 0, 20 | 8, 2 | 29, 0 | 1715 |
| v10-52 5229 | 0, 0 | 2, 0 | 0, 10 | 4357 |
| v12-65 2086 | 27, 0 | 21, 0 | 0, 17 | 2083 |
| v12-65 5343 | 0, 0 | 0, 11 | 0, 0 | 5343 |
| v6-35-na 1771 | 15, 0 | 0, 0 | 0, 1 | 885 |
| v6-35-na 4086 | 0, 14 | 0, 9 | 0, 0 | 2043 |
| v6-35-twin-turbo-pickup 3014 | 17, 0 | 1, 0 | 17, 0 | 1508 |
| v6-35-twin-turbo-pickup 3686 | 17, 0 | 0, 11 | 8, 0 | 1842 |

- **All 14 phased builds are touched:** 63 of the 114 full-pedal cells, 31 of them over 0.5 % of closings and 16 over
  1 %. The most: straight-six-32-high-rev at 1000 rpm, 2.1 % lost, and straight-six-twin-turbo-30 at 1814, 2.0 % lost.
- Over all full-pedal cells: 916 lost and 608 twice of 521,667.
- **At full pedal no exhaust event slips** in any cell (the exhaust phase stands still there). At 0.3 pedal they do in 19
  of 56 cells, on 11 builds; the intake closing slips in 44 of the 56.
- By cylinder it can be very uneven: flat-plane-v8-45 at 3200 rpm loses 2, 13, 0, 1, 0, 0, 0, 12.

**One pull through the gears** (start, first at 3 s, full pedal 4.6 to 13 s, then closed to 18 s, every sample read):

| build | intake closing | exhaust opening | exhaust closing |
|---|---|---|---|
| V6 pickup, automatic in D | 0 lost, 0 twice of 3013 | 0, 0 | 0, 2 |
| turbo four, dual clutch by the paddle | 0, 3 of 2229 | 4, 1 | 1, 3 |

- On the turbo four the doubled closings come in first gear, in the two seconds whose mean speeds are 2757 and 5077 rpm. The lost exhaust openings come in the
  two seconds after the lift, as the exhaust phaser moves.

## 3. Point 1: the pickup diesel's high cell is a crest

pickup-diesel-67-inline-six, target 200 kPa, full pedal, the rig.

| rpm | from below, 5 min | from above, 5 min | settles pressed | after a 3 s lift |
|---|---|---|---|---|
| 2267 | 200.0 kPa, 1017.7 N m, vanes 0.729 | 200.0, 1018.1, 0.731 | 1018.1, 1017.4 | 1018.6, 1016.8 |
| 2521 | 200.0, 1020.7, 0.839 | 200.0, 1021.2, 0.842 | 1020.5, 1020.8 | 1021.0, 1020.3 |
| 2774 | 200.0, 1015.1, 0.941 | 200.0, 1016.1, 0.943 | 1015.8, 1016.7 | 1016.2, 1015.1 |

- From below, the boost arrives within 40 s. The torque and the walls stop moving at about 180 s.
- **17 copies nudged by the rod's length** (relative, to 1e-5). Every high cell stopped at 1.4 to 2.2 s with the
  hunting flag off. Every low one ran 5.0 to 8.1 s with it on.

| rpm | high cells | their load, atm |
|---|---|---|
| 2014 | 7 of 17 | 3.08 to 3.11 |
| 2267 | 15 of 17 | 3.23 to 3.30 |
| 2521 | 1 of 17 | 3.27 |
| 2774 | 0 of 45 | |

- **Why:** the predictor calls the boost steady when it moves under 1 % a cycle. At an overshoot's crest that is true and
  the torque is flat, so the point is accepted. The hunting test runs only after 1.5 s. The last digits decide which
  comes first.
- **The high level does not persist:** the 2521 copy that read 3.27 atm, held on from that instant, was at 200.7 kPa in
  the second second and at 200.0 kPa, 1020.9 N m five minutes later.
- **The shipped copy's own 2267 rpm cell is a crest:** 3.28 atm and 991 N m, against 2.97 and 1018 settled.
- **Not reproduced:** 3.33 atm at 2774 rpm on this tree. Reached from 2267 or 2521 rpm that point does stop early (0.7 to
  1.5 s), at 2.95 to 3.13 atm.
- The overshoot is large, up to 252 kPa on a 200 kPa target after the bake's step from 2014 to 2774 rpm. That is the
  vanes' loop: N2's to judge.
- Also: at 1507 rpm the cell runs out its 8 s still arriving, 2.02 to 2.58 atm over the 17 copies.

## 4. Point 4: the rotary's second gate

rotary-twin-13, the rig.

- **The pair (READ):** "Sequential", joining at 4500 rpm. The two turbos are the same size (inducer, wheel, nozzle, speed
  limit). The second turbine is fed from the first's housing through a transfer valve of one nozzle's area.
- **One level, uneven:**

| 5573 rpm | boost kPa | N m | shafts, krpm | gates | before the turbines, kPa | phi/phiK, mean |
|---|---|---|---|---|---|---|
| from below, 5 min | 51.3 | 288.1 | 118.4, 100.3 | 0.00, 0.62 | 239, 160 | 3.01, 0.42 |
| from above, 5 min | 51.4 | 288.2 | 118.6, 100.4 | 0.00, 0.63 | 240, 160 | 3.00, 0.42 |

- It comes back after a lift, and does not move with the thermal settles. At 7318 rpm: 47.9 kPa, gates 0.00 and 0.75.
- **An even start does not hold:** both shafts set to 109 krpm were 15 krpm apart 0.2 s later and near the level
  again in 40 s (117.8 and 100.1).
- **Why (READ):** the first gate's signal is the boost bled by the duty. For a sequential pair's second turbo the code
  takes the boost unbled (machine.fm:1373-1374). So its gate opens as the boost passes the 50 kPa spring, while the loop
  asks for 70 and holds the first gate shut. The second turbine is starved, and its compressor cannot push into the pipe.
- **Tested by content copies, the spring alone changed:**

| spring | 5573 rpm: boost, N m | gates | second's phi/phiK, mean | surge flag | 7318 rpm: boost, N m |
|---|---|---|---|---|---|
| 50 (shipped) | 51.3, 288 | 0.00, 0.62 | 0.42 | 0.73 | 47.9, 251 |
| 70 | 57.2, 304 | 0.06, 0.22 | 1.02 | 0 | 51.6, 274 |
| 90 | 70.0, 331 | 0.09, 0.09 | 1.18 | 0 | 62.3, 297 |

- At 90 kPa it holds its target with no surge. The shafts are still 10 krpm apart at 5573 rpm: the transfer valve's drop
  (251 against 196 kPa), not the gate.
- This shows the cause. It does not propose 90 kPa.

## 5. Point 5: the straight-six

straight-six-twin-turbo-30, the rig.

### 2600 rpm: the surge is the lost charges
Held 40 s from below at each target. "Swing" is the boost's cycle means over 10 s.

| target kPa | shipped map: swing kPa, least phi/phiK | charges lost in 20 s | phase still: swing, least phi/phiK | lost |
|---|---|---|---|---|
| 60 | 9.7, -0.29 | 33 | 1.0, 1.66 | 0 |
| 70 | 8.2, -0.26 | 42 | 0.8, 1.62 | 0 |
| 80 | 16.6, -0.30 | 29 | 1.0, 1.47 | 0 |
| 90 | 11.8, -0.32 | 30 | 1.0, 1.36 | 0 |
| 100 | 12.4, -0.35 | 32 | 1.2, 1.25 | 0 |

- A lost charge knocks the flow back for a moment. Whether a short window sees it explains N2's order (60 and 90, not
  70 and 80); that link is judgement, N2's own runs were not repeated.
- Five minutes at 100 kPa, below and above: shipped 554.5 and 554.8 N m; still 567.6 and 567.6. One level each.

### 1814 rpm: with the phase still, two levels
| | boost kPa | N m | surge flag | phi/phiK, mean and least |
|---|---|---|---|---|
| from below, 300 s | 69.1 | 496.9 | 0.79 | 1.31, -0.34 |
| from above, 660 s | 100.0 | 558.7 | 0 | 1.15, 0.94 |

- Neither moves in its last windows: 68.9 to 69.1 kPa below, 100.0 above from 120 s on. Thermal settles: 70.1 and 100.0.
- **What separates them is the compressors' surge, not the walls' heat.** With only the shafts' speed set to 113.8 krpm
  the lower point went to 100.0 kPa in 10 s, its pipe wall still at the lower level's 770 K, and stayed there 250 s.
- The upper is not fragile to its shafts alone: set to 99.2 krpm it was back at 100 kPa in 4 s.
- **A lift ends the upper.** After 0.5 s or 3 s off the pedal it comes back on the lower (71.5 and 69.5 kPa). So by the
  lead's test (d) only the lower comes back by itself; the upper is reached from a higher speed only.
- **What ships has one level there:** from above it falls from 79 to about 64 kPa in 200 s and ends at 63.9, against 62.7
  from below. The lost charges are the likely reason (judgement). Mending them would bring the second level out.
- **At 300 K the two levels stand too** (420 s each): 69.8 kPa, 479.8 N m from below; 100.0 kPa, 535.9 N m from above.
- Knock, at 288.15 K: the retard is 8.6 deg on the lower and 12.7 on the upper, neither at its 15 deg ceiling. The knock
  count rises 7.8 a second on both. Whether the retard's heat helps hold the upper is not tested.
- N2 finds this build's second scroll is never fed (n2-the-gate.md, 2e part 4c). Whether the two levels survive that
  mend is not known.

## 6. N2's surge census, read again with the phase still
One run each: 14 s held, 20 s counted, then a 6 s window (swing kPa, least phi/phiK, surge flag's share).

| build, rpm | shipped | phase still | read |
|---|---|---|---|
| flat-plane-v8-39-twin-turbo 2787 | 21.0, -0.52, 0.50 | 20.8, -0.52, 0.50 | true surge; no charge lost |
| flat-plane-v8-39-twin-turbo 3000 | 26.5, -0.52, 0.48 | 26.3, -0.52, 0.48 | true surge |
| twin-turbo-hot-vee-v8-40 2445 | 13.3, -0.51, 0.50 | 13.1, -0.51, 0.50 | true surge; no charge lost |
| straight-six-twin-turbo-30 2140 | 16.5, -0.44, 0.72 | 2.1, -0.33, 0.72 | the flow does reverse; the swing is 33 lost charges |
| turbo-four-20-gdi 1973 | 1.6, 1.08, 0 | 1.9, 1.08, 0 | no surge found (as VER) |

- So by the ruled test (a swing over 5 kPa) the straight-six at 2140 rpm is not in deep surge once no charge is lost.

## 7. The twin-scroll turbines: the third reading (the lead's 22:20)
The rig, 288.15 K, unmodified simulator: BoostHousing's own pressure, mean of the last 20 s of a 40 s hold, kPa absolute.

| build | rpm | turbo 0: scroll 0, scroll 1 | turbo 1: scroll 0, scroll 1 |
|---|---|---|---|
| turbo-four-20-gdi | 2500 | 225.5, 82.6 | |
| | 6700 | 296.9, 91.4 | |
| flat-plane-v8-39-twin-turbo | 3300 | 231.9, 60.9 | 233.4, 60.2 |
| | 7000 | 344.1, 40.8 | 346.4, 40.6 |
| straight-six-twin-turbo-30 | 2600 | 206.7, 78.3 | 207.4, 78.0 |
| | 6000 | 280.3, 60.7 | 282.8, 59.8 |
| twin-turbo-hot-vee-v8-40 | 3500 | 246.5, 68.9 | 247.6, 68.6 |
| | 6500 | 352.2, 58.2 | 354.2, 57.7 |

- **N2's finding holds on all four:** the second scroll stands under the outside air.
- `houseSeen` is 1 on the turbo four and 5 on the other three: only each turbo's scroll 0 is ever fed.
- READ: the straight-six's two collectors go to 2 x group, so to each turbo's scroll 0 (machine.fm:681). The two V8s and
  the four take their scroll from the group, and by `houseSeen` only group 0 of a bank arrives.
- **The figures differ from N2's** (271.7 and 87.8 on the four at 6700; 248.8 and 60.5 on the flat-plane at 7000). N2's
  were on a scratch simulator. Which change makes the difference is not traced.

## 8. Owed, if wanted
- What a doubled charge does to the torque and the sound, and what a lost exhaust event does.
- The straight-six's two levels after the scroll's and the charges' mends.

## 9. The turbine as a map: a second hand on N2's 3g (the lead's 02:58; 24 Dec, 02:59 to 03:05 UTC)
**The answer: N2's finding holds.** The model reaches its full flow too early: it passes too much gas at low expansion
ratios. Its size is right. I read N2's section only after my own figures were made.

| share of the plateau | at 1.2 | at 1.5 | stops rising at |
|---|---|---|---|
| **the model**, every size tried | **78 %** | **97 to 98 %** | **1.75 to 1.85** |
| Garrett GT2052, 47 mm, A/R 0.50, 2023 page | about 63 % (its curve starts at 1.21) | 84 % | about 2.5 |
| the same turbine, 2005 page | none (starts at 1.25, about 63 %) | 83 % | about 2.5 |
| Garrett GT2252, 50 mm, A/R 0.67, 2023 page | 61 % | 85 % | about 2.25 |
| the same turbine, 2005 page (its A/R is in doubt) | 60 % | 84 % | about 2.4 |
| BorgWarner's sizing chart, 58 mm, A/R 0.64 | 48 % | 81 % | about 2.5 |

### The model (MEASURED)
- **Tool:** a scratch module that calls the unmodified BoostMachine: a stiff source of gas at one temperature on every
  scroll, a stiff sink at the outside's pressure, the rotor held, control() never called. The gate's flow read 0.
- **Tree:** sim 108c8099, each file of sim/boost checked by its git hash; the whole-engine rig on it prints source hash
  3252d30a5361488f. The nozzle areas below are read from that rig's running engines.
- 2.2 s a point; the flow 1 s earlier is the same to six decimals. Gas at 873 K; at 1173 K the shares move by under 1 point.
- Corrected flow, lb/min, to 288.15 K and 101.325 kPa at the turbine's inlet:

| expansion ratio | 1.1 | 1.2 | 1.35 | 1.5 | 1.75 | 1.85 | 2.0 | 2.5 | 3.0 |
|---|---|---|---|---|---|---|---|---|---|
| turbo four as shipped: 431 mm2 (A/R 0.566) | 7.79 | 10.15 | 11.91 | 12.74 | 13.23 | 13.27 | 13.09 | 12.97 | 12.97 |
| turbo four, A/R 0.45: 343 mm2 | 6.19 | 8.07 | 9.46 | 10.12 | 10.51 | 10.54 | 10.37 | 10.34 | 10.30 |
| V6 pickup, one of its two: 338 mm2 (A/R 0.454) | 6.10 | 7.96 | 9.34 | 9.99 | 10.37 | 10.40 | 10.18 | 10.32 | 10.18 |
| the GT2052's sizes put in the model | 6.45 | 8.41 | 9.87 | 10.56 | 10.97 | 11.00 | 10.91 | 10.76 | 10.67 |
| the GT2252's sizes put in the model | 9.27 | 12.09 | 14.18 | 15.17 | 15.75 | 15.79 | 15.64 | 15.57 | 15.40 |

- The plateau is the mean of the figures at 2.5 and 3.0. Against the greatest flow (at 1.85) the shares are 76 and 96 %.
- **The rotor's speed changes nothing:** held still and held at a blade speed ratio of 0.7, every figure is the same.
- **A small fault beside it:** the flow falls 2 to 3 % past 1.85. With the housing's volume set to 3 L the plateau rises
  to 13.37 (one orifice of that area by hand: 13.4), so the sag comes from the housing's own give over a sample
  (`zc`, machine.fm:781) in a small housing. The shares at 1.2 and 1.5 are then 78 and 97 %. Owner: N2.
- Both scrolls are fed here. In the running four only one is (section 7), so the engine does not see this whole map.

### The published maps (READ, by eye and by tracing the curve's pixels; about 0.2 lb/min, 0.3 at the lowest ends)
Corrected gas turbine flow, lb/min, against "pressure ratio":

| chart | 1.2 | 1.25 | 1.35 | 1.5 | 1.75 | 2.0 | 2.5 | 3.0 |
|---|---|---|---|---|---|---|---|---|
| GT2052, 47/40 mm, 0.50, 2023 | 7.1 (at 1.21) | 7.5 | 8.3 | 9.5 | 10.55 | 11.0 | 11.3 | 11.3 |
| GT2052, 2005 | none | 7.0 | 8.4 | 9.3 | 10.25 | 10.7 | 11.1 | 11.2 |
| GT2252, 50/43 mm, 0.67, 2023 | 9.6 | 10.5 | 12.0 | 13.4 | 14.7 | 15.4 | 15.7 | 15.6 |
| GT2252, 2005 | 6.4 | 7.3 | 8.1 | 8.9 | 9.9 | 10.4 | 10.7 | none |
| GT2554R, 53 mm, 0.64, 2023 | 9.1 | 9.7 | 10.8 | 12.1 | 13.3 | 13.9 | 13.95 | 13.95 |
| G25-550, 54 mm, 0.49, 2023 | none | none | 10.3 | 11.6 | 12.9 | 13.85 | 15.0 | 15.5 |
| GT2860R, 54 mm, 0.57, 2023 (by eye) | 8.0 | none | none | 11.1 | none | 13.3 | 14.3 | 14.6 |
| GT2860R, 54 mm, 0.64, 2023 (by eye) | 9.8 | none | none | 13.1 | none | 15.2 | 16.3 | 16.4 |

- The last three wheels are larger than asked. The GT2554R gives 65 and 87 %; the G25-550 74 % at 1.5, still rising at 3;
  the GT2860R 55 and 76 % at 0.57 (rising to about 3) and 60 and 80 % at 0.64. So Garrett's range is 55 to 65 % at 1.2 and
  74 to 87 % at 1.5, and the smaller housing of a wheel rises later.
- **Sources:** Garrett Performance Catalog Volume 8 (garrettmotion.com, Catalog-Volume-8_digital.pdf), pages 14, 50, 51,
  52 and 54; the 2005 Garrett catalogue (jimwolftechnology.com, GARRETT_2006_catalog.pdf), pages 9 and 16; BorgWarner's
  MatchBot chart "Turbine Sizing Selector" (borgwarner.com/matchbot, images/turbinemap.jpg).
- **The GT2252's two pages do not agree on size** (10.7 against 15.7). The 2005 chart is headed with the compressor's
  figures (52.0 mm, 60 trim, 0.51), so I do not know which housing it shows. Only its shape is used.
- BorgWarner's chart is one shape scaled to every size, a sizing aid and not a test of one turbine.

### What "corrected" is corrected to
- **BorgWarner says it, in its own program** (borgwarner.com/matchbot/bot.js): flow x sqrt((T in F + 460) / 519) / (P3 / the
  barometer), under the label "Turbine Corrected Flow @ 59F". That is 288 K and the day's own pressure. Its guide
  (EFR Technical Training Guide, page 17) gives phi = mass flow x sqrt(absolute temperature) / absolute pressure.
- **Garrett: not found.** The two catalogues and Turbo Tech 103 print no reference for the turbine's flow.
- **It does not touch the finding:** a share of the plateau is the same on any reference. Only the size comparison moves:
  on 545 R and 13.95 psia the model's figures would all be 7 % lower.

### Side by side, the GT2052's own sizes in the model
- The plateau: 10.7 against 11.2 to 11.3, so the model is 5 % small there. At 1.5 it passes 11 to 14 % more, at 1.2 about
  18 % more. For the GT2252: 1 % small at the plateau, 13 % more at 1.5, 26 % more at 1.2.
- **What it costs (worked out from the two maps, not run):** for the same gas flow, where the real GT2052 stands at 1.5 the
  model stands at 1.39 to 1.41, and at 1.25 it stands at 1.17. The gas then has 1.2 and 1.4 times more work to give in the
  real one.
- BorgWarner's program itself calls a turbine choked above 1.85, though its chart rises to about 2.5.

### What I could not find, and what is not shown
- A map of a 47 to 50 mm wheel by speed line. Each of these charts is one line, so how far the wheel's own speed lowers the
  flow at 1.2 cannot be read. The curves end at 1.17 to 1.25, some with a hook: **1.2 is the weaker reading, 1.5 the firm
  one.**
- Whether Garrett's ratio is total to static. Its charts do not say. The model's is the housing's pressure over the
  downpipe's.
- The GT2056 (47 mm, A/R 0.46), the nearest to 0.45: its 2005 page says "Coming Soon".
- **That this is why the turbo engines come on boost late.** It works in that direction, but no engine was run with another
  flow law, and the unfed scroll acts on the same symptom. A run with the mended law and a fed scroll, each alone, would
  split them.

## 10. N2's stage law on the same probe (N2's 04:38; 24 Dec, 04:38 to 04:40 UTC)
**Two answers: the law does what its page says with both scrolls alike, and it goes wrong when a twin scroll's two
pressures differ.** All MEASURED, one run each, on a scratch copy of sim 108c8099 with docs/handoffs/patches/n2-stage-law.patch
(sha256 9b7e0461) applied; turbine.fm and machine.fm come out as the patch's own blobs (006d212a, 482797d3). The
unpatched control printed section 9's table again byte for byte.

**1. The shares** (gas at 873 K, both scrolls alike, over the mean at 2.5 and 3.0):

| | at 1.2 | at 1.5 | the bounds N2 asks for |
|---|---|---|---|
| unpatched | 0.776 to 0.785 | 0.974 to 0.986 | fails both |
| patched, five sizes | 0.684 to 0.692 | 0.893 to 0.904 | under 0.72 and 0.92: passes |
| patched, the housing at 3 L (no sag) | 0.684 to 0.688 | 0.884 to 0.890 | passes |

- At 1.5 the room under 0.92 is about 0.016. The plateau is unchanged.
- The GT2052's sizes now pass 9.7 lb/min at 1.5, against 9.3 and 9.5 on its two charts (10.6 before).

**2. A fault in the patch: one ratio is kept for two scrolls.** `stageShare(ratio)` reads `turb[t].ratio`, which work()
writes for each scroll in turn, so both scrolls take the share of the last one to flow forward. Swapping the two scrolls'
pressures should change nothing. The turbo four's turbine, inlet pressures over the outside's, total flow in kg/s:

| scroll pressures | unpatched | swapped | patched | swapped | the patch's difference |
|---|---|---|---|---|---|
| 2.0 and 1.1 | 0.08687 | 0.08687 | 0.07556 | 0.08445 | 12 % |
| 2.0 and 1.02 | 0.08379 | 0.08379 | 0.07199 | 0.08148 | 13 % |
| 2.5 and 1.5 | 0.11372 | 0.11372 | 0.10429 | 0.11377 | 9 % |

- A twin scroll fed as it should be has unequal scrolls at every pulse, so this bears on N2's runs with the feed and the
  law together. How much it moves them is not measured. Single-scroll builds cannot show it.
- Owner: N2.

**3. The refiled patch mends it** (N2's 05:29; sha256 010529dc, blobs f7f02e80 and 9615eebf, the same probe, 05:29 UTC;
MEASURED, one run each). All three pairs now give the same total flow when swapped, to every printed digit: 0.080030,
0.076731 and 0.108997 kg/s. With the scrolls alike, the map is the first filing's byte for byte, so the shares above
stand. The engine was not run on it here.
