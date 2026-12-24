# N3: a census of held points over the whole fleet: what is flagged, and what nobody has explained

23 Dec 23:10 to 24 Dec 00:30 UTC (`date -u`). Asked by the lead. Measuring only: no code is proposed. The
simulator is unmodified; its tree is named by section, below. The air is 288.15 K unless said. MEASURED unless
marked READ. **Every cell is a held dyno point, not a drive, and one run.** Tonight's earlier page is n3-boost-edges.md.

**The tree of each section, by the source hash every run prints** (host 5ee0c2b2 throughout):

| sections | sim | source hash |
|---|---|---|
| 1 to 7 (the census, the diesel's states, the light pedal, the idles) | 5a71fa80 (content 4d3f86f4) | 64f5c7defe784363 |
| 8 (the cold start) and 9 (the coolant in the cars) | 108c8099, the fourth window's | 3252d30a5361488f |

**Do the census's rows hold on 108c8099? Every one tried is the same,** to every digit printed. Run again whole, warm, from a
frozen copy:

| row | run again | on 108c8099 |
|---|---|---|
| the three diesels' cycles, large and small | all their cells but the pickup's at 0.15 pedal | the same |
| the half-pedal surges | hot vee and flat-plane twin turbo at 0.5 | the same |
| knock at the stop on full boost | hot vee at 0.5 and 1; V6 pickup at 1 | the same |
| the idle-speed cam | V12 and turbo four at 0.15 | the same |
| the default engine's hunt at 6700 | turbo four at 1 | the same |
| the two-strokes' idle | all five | the same |
| lost and doubled events (n3-boost-edges.md 2c) | V6 pickup, turbo four, straight-six twin turbo and 4.5 V8, the lower half of their speeds at full pedal; the turbo four at 0.3 pedal and its pull | the same |

The other cells were not run again.

## 1. What was held, and how

- **Builds:** the 31 archetypes and first.json (1152 cells); then the 5 two-strokes and 13 bike engines (648 cells). There
  is no two-stroke among the archetypes. The two-strokes and seven of the bike engines are engine files: the rest of each
  build is the defaults.
- **Cells:** 12 speeds from the build's idle to its redline less 100 rpm, at pedals 0.15, 0.5 and 1, upwards.
- **Drive:** the predictor's rig (n3-boost-edges.md section 1) on the program's own dyno. Speeds ramped at 100 rad/s^2.
- **The engine is started and held WARM** (Predict.cpp), which is how the application starts every build (VER's reading). So
  a row here is a person's default engine. A cold start is section 8.
- **The heat:** the exhaust, intake and boost settles pressed after two cycles, then once a second (6 times on a boosted
  build, twice on others), then never again.
- **The hold:** until three 2 s windows agree (torque 0.7 %, boost 0.5 kPa, shaft 0.4 %), or 130 s.
- **The read:** 10 s, every sample.
- **Besides:** the 15 boosted builds from above, full pedal, their six lowest speeds; every build off the dyno, at idle and
  then at full pedal on its limiter.

**How far to trust a boosted level.** 618 of the 645 boosted cells ended by the windows: they are QUIET, not proven
settled. The rule passes a creep under 0.7 % in 6 s (the boxer at 3018 rpm passed it at 79 kPa and was at 93, still
climbing, 300 s later). The 27 that ran the 130 s without agreeing:
diesel-20-common-rail: 1@2014, 0.15@1711; kei-660-triple-turbo: 1@850, 0.5@850, 0.15@850; pickup-diesel-67-inline-six: 1@952, 0.5@952, 0.5@1154, 0.5@1356, 0.15@1154, 0.15@1356, 0.15@1559, 0.15@1761, from above@1559, from above@952; straight-six-twin-turbo-30: 0.5@1786, from above@2355; tractor-15-inline-six: 1@921, 0.5@1031, 0.15@921, 0.15@1031, 0.15@1142, from above@921, from above@810; turbo-four-20-gdi: 1@6700; v6-35-twin-turbo-pickup: 0.15@650; first: 1@6700.

**Not counted on the rotaries:** lost or doubled events and misses by cylinder. A face's cycle is three turns and the
count was made for two. Their closings add up to 0.997 to 1.002 of what is due.

## 2. The remainder: what nobody had explained, largest first

No cell gave a fault or a telemetry value that is not a number. 494 of the 1152 archetype cells are flagged, and 63 of the
648 others. Below, a cell is written pedal@rpm.

| # | build | cells | what it does | cause, as far as traced |
|---|---|---|---|---|
| 1 | diesel-20-common-rail | 1@2014 | boost cycles by 65 kPa every 1.05 s for good; torque 59 N m on 309 | surge against the vanes' loop. A steady state exists at the same point: section 3 |
| 2 | tractor-15-inline-six | 1@921, 0.5@921, 1@810 | 59, 47 and 39 kPa | the same kind (flow reversing); not traced |
| 3 | pickup-diesel-67-inline-six | 1@1559, 1@952 | 56 and 14 kPa | the same kind; 1@1559 traced only as far as section 4 |
| 4 | the three diesels with variable vanes | 20 cells, 18 of them at 0.15 and 0.5 pedal, 700 to 2318 rpm | 5 to 54 kPa every 0.8 to 1.0 s; no surge | **the back-pressure limit's own loop: section 4** |
| 5 | the same three | 23 cells, 700 to 2014 rpm, every pedal | the compressor's flow reverses 9 to 60 % of the time, at 5 to 174 kPa | not traced |
| 6 | twin-turbo-hot-vee-v8-40; flat-plane-v8-39-twin-turbo | 0.5@2300, 0.5@2850; 0.5@2809, 0.5@3445 | in surge at their full 120 and 130 kPa, the flag up 78 to 88 % | half pedal only at the higher speed of each. The target does not fall with the pedal (the link is judgement) |
| 7 | turbo-four-20-gdi and first.json; v12-65; straight-six-twin-turbo-30; v6-35-twin-turbo-pickup | 0.15 at their idle speed | knock control at its 15 deg stop; on the first three builds named EVERY firing knocks | **the cam map read at light pedal: section 5** |
| 8 | twin-turbo-hot-vee-v8-40; v6-35-twin-turbo-pickup | 0.5@2300, 0.5@2850, 1@2300; 1@2559 | knock control at its 15 deg stop at full boost, 40 to 58 % of firings knocking | not traced |
| 9 | four-cam-v8-50 | 18 cells; most at 0.5@1309 | cylinders make 80 to 123 % of the mean work | the cams' overlap: with both parked the spread is 8 %, not 43 |
| 10 | hot vee, big-block-74, v12-65, big-bore-70, bike-superbike, bike-v4-bigbang and others | about 100 cells | 12 to 40 % between cylinders, the same ones each time | not traced. On fixed cams too |
| 11 | flat-plane-v8-39-twin-turbo | 1@2173 | 403.3 N m from below, 407.9 from above, after 300 s each | two levels 1 % apart, both in surge (flag 0.90 and 0.41) |
| 12 | the two-strokes, and the big bike twins, off the dyno | idle | the idle does not hold: section 6 | not traced |
| 13 | boxer 1@4127; three-cylinder 1@6400 | | 4.5 and 4.2 kPa | small; not traced |

## 3. The common-rail diesel at 2014 rpm: two states
Full pedal, target 140 kPa, 300 s holds.

| state | boost | N m | least phi/phiK | surge flag |
|---|---|---|---|---|
| steady | 140.0 kPa, 6 to 8 of swing | 320.2 | 0.90 | 0 |
| cycle | 136.4 kPa mean, 68 of swing | 309.7 | -0.58 | 0.18 |

- **The cycle came** from a fresh start at 2014 (settles at 3 and 5 s, or none), from 1700 rpm, and from 3000. On 12
  copies nudged by up to 1e-5 of the rod's length, all 12 still cycled at 130 s.
- **The steady state came** from 1711 rpm settled, once, on a path that had given the cycle in the census. At 0.8 pedal it
  is steady at 138 kPa.
- **At 300 K** it cycled for over 120 s and then went steady by itself.
- **A 0.5 s lift** ended the cycle on 9 of the 12 copies. The steady state was not seen to start cycling.
- **Which one is met is the start's temperature** (N2's and VER's work, READ from the lead's message of 00:25): started warm
  it cycles; from cold it cycles 20 to 60 s and then holds steady. VER sees the cycle on tee-render too, 4 copies of 5.
- **The period is 1.05 s.** An earlier message of mine said 2.1: my estimator took a double. The traced peaks are at 1.0,
  2.0, 3.0 and 4.2 s, and VER's 1.09 s agrees.

## 4. The vanes' small cycle: the back-pressure limit hunts
READ: past 1.4 times the boost, an integral at 3 a second opens the vanes (machine.fm, bpOpen), and the boost loop stops
integrating while they are held. TRACED at three cells: that opening swings from about 0.02 to 0.33 against the shaft,
the boost loop's integral frozen, the vanes held 100 % of the time.

Content copies with the limit at 3 in place of 1.4 (last 20 s of 60):

| cell | shipped | limit 3 |
|---|---|---|
| diesel-20-common-rail 0.15@1711 | 11.5 kPa | 0.2 kPa |
| pickup-diesel 0.5@1356 | 29.7 | 9.8, and now in surge |
| tractor 0.5@1031 | 54.9 | 198, and now in surge |

The limit's loop is the hunt's cause. Raising the limit is no mend: it lets the vanes shut into surge. The large cycles of
rows 1 and 3 are not this: with the limit at 3 they grow (68 to 109 kPa, 56 to 145).

## 5. Light pedal near idle: the full-load cam, and every firing knocks
At 0.15 pedal and idle speed the manifold still stands near the outside pressure. The cam map, read by manifold pressure,
gives its full-load advance. Content copies, one phase at every cell:

| cell | phase | N m | knocks a firing | retard, deg |
|---|---|---|---|---|
| turbo four 0.15@750 | 60 (as shipped) | 70 | 1.00 | 15.0 |
| | 0 | 102 | 0 | 0 |
| V12 0.15@900 | 50 (as shipped) | 162 | 1.00 | 15.0 |
| | 0 | 186 | 0 | 0 |

So the default engine loses about a third of its torque there, knocking on every firing. The other two builds of row 7 are
taken for the same by likeness, not tested.

## 6. Idle, off the dyno
- **All 32 archetype builds hold their idle's mean,** to the rpm.
- **The two-strokes do not.** Last 15 s of 25, speed over 0.2 s:

| engine | asked | mean | range |
|---|---|---|---|
| kart | 2100 | 2832 | 2548 to 3122 |
| mx125 | 2100 | 2786 | 2506 to 3056 |
| road twin | 1500 | 2162 | 1940 to 2388 |
| triple | 1100 | 1757 | 1527 to 1975 |
| utility | 2100 | 2677 | 2484 to 2859 |

- **The bike twins wander about the right mean:** twin 180, 1099 to 1391 on 1200; V-twin 90, 1130 to 1348; naked twin,
  1103 to 1331; adventure twin, 1125 to 1303.
- Held on the dyno the two-strokes are clean: no misfire in 180 cells, no hunt.
- **A stalled engine off the dyno reads "Running"** at 0 rpm, and the start key does nothing until the key is turned off
  (seen on the V12). READ: ecu.fm looks for a stall only when driving. The three builds that met it (V12, supercharged V8,
  naturally aspirated rotary) had been let go from the dyno with the pedal shut. All start and idle well from the key.

## 7. Flagged, with a cause already known
| cause | builds | cells |
|---|---|---|
| events lost or doubled while a cam moves (n3-boost-edges.md 2) | the 14 phased builds and first.json | 319 cells with a slip: torque swings to 37 % of peak (straight-six-32 0.5@1491), single misses, the straight-six's boost swings of 5 to 13 kPa |
| deep surge at full pedal (N2) | flat-plane twin turbo 1@2809 (22 kPa); hot vee 1@2300, 1@2850 (14, 30 kPa) | 3 |
| surge on boost, small swing | V6 pickup 1@2082, 0.5@2082 (57 and 68 kPa) | 2 |
| flow reversing while hardly spooled, under 30 kPa (N2's second kind) | nine petrol turbo builds | 60 |
| the wastegate loop's hunt (N2) | turbo four and first.json 1@6700 (28 kPa, 0.47 s); rotary 1@3382 and 1@4027 (15 kPa, 0.25 s) and at 0.5 | 6 |
| the rotary's second gate | rotary-twin-13 | above 4500 rpm, every pedal but the lightest |
| the limiter or governor acting 100 rpm under the redline | the three diesels, supercharged V8 (a soft limiter), kart, adventure twin, twin 180 | their top cells |
| the starved second scroll | the four twin-scroll builds and first.json | not visible as a flag: it lies under all their boosted cells |

Up against down: three cells differed. The boxer at 3018 rpm is one level reached slowly; the tractor at 810 rpm is a
cycling cell; the flat-plane is row 11.

## 8. The flagged cells from a cold start
24 Dec 00:33 to 01:23 UTC. **Corrected at 01:40: this pass ran on sim 108c8099** (the fourth window's stack, brought in by
a merge), not on the census's 5a71fa80 as first written. The control: 26 of its cells, all the ones that were gone or
changed and a sample of the rest, run again on 5a71fa80, give the same readings to the byte. So the comparison stands.
The same rig, started cold (coolant 288 K), nothing held, no settle pressed: the
engine warms only by running. One run a cell.
- **196 cells** (sections 2 and 3's causes) each on a cold engine of its own: started at the cell, held 130 s, then 10 s read.
- **The cells with a known cause** (moving cams, the rotary, reversal at low spool) in 47 chains, each from one cold start,
  15 s a cell: a lighter test.
- first.json (the turbo four's engine again) and the limiter's cells were left out.

| flagged warm | from cold |
|---|---|
| the diesels' small cycle, 20 cells | on 15 within a fifth, or larger (tractor 0.15@700: 6 to 11 kPa). The other five, 5 to 6 kPa warm, fall to 1 to 3 |
| the diesels' large cycles | tractor 1@921 and 1@810: 49 and 40 kPa. Pickup 1@1559: 59. **The 2.0 at 2014 rpm: gone,** 140.0 kPa steady after about 50 s |
| the diesels' reversing flow, 23 cells | 20 still. Gone at the 2.0's 1@2014, the pickup's 0.5@952 and the tractor's 0.5@921 |
| half-pedal surge | hot vee at both speeds, flat-plane at 2809: the same. **Flat-plane 0.5@3445: gone** |
| full-pedal surge (flat-plane 2809, hot vee 2300 and 2850) | the same |
| V6 pickup's surge, 1@2082 and 0.5@2082 | gone, at 46 and 53 kPa where the warm engine holds 57 and 68 |
| the default engine's hunt, 1@6700 | 24 kPa (28 warm) |
| knock at its stop on full boost | all 14 cells still at 11.7 to 15.0 deg; more knocks on the hottest: see the coolant, below |
| light pedal at idle speed | V12 still at 15.0 deg, 51 % of firings. Default engine 13.5 deg, 21 %, and 103 N m where the warm engine makes 70. Straight-six none; V6 pickup 11.2 deg |
| uneven cylinders, 118 cells | 115 still over 12 % |
| events lost or doubled, 292 cells | 279 still |
| reversal at low spool, 57 cells | 53 still |

**So nearly every flag is the engine's, not the warm start's.** The clearest exceptions are the 2.0 diesel's large cycle
and the flat-plane's half-pedal surge at 3445 rpm, which this start does not give.

### The coolant runs to its stop
- **133 of the 507 readings end with the coolant at 420 K** (147 C). READ: 420 is a clamp (heat.fm:155). The census proper
  did not see it, because the rig holds the coolant at 368 K.
- It happens in the car too: the V6 pickup, from a cold start, 45 s on the road with full pedal from 4.6 s, ends at 420 K
  with its oil at 308 K. At 0.3 pedal, 381 K.
- READ, the arithmetic: 40 % of the burn's heat goes to the coolant, and the radiator at its most passes about 1.46 kW a
  kelvin for this engine, some 190 kW at the stop.
- What it costs: on the V6 pickup at 2559 rpm every firing knocks with the coolant at 418 K, against 53 % with the coolant held, and the
  torque is 603 N m against 639. The application starts warm but, by VER's reading, does not hold: not tested here.

## 9. The coolant, every build in its car from the application's warm start (for HEAT)
24 Dec 01:40 to 02:02 UTC. **The air is 288.15 K.** Sim 108c8099, from a frozen copy; sim/core/heat.fm is the same file on
5a71fa80 (blob 4106a8c9 in both). One run a build.
- **The start:** the coolant at 368 K, the oil at 378 and the walls at 455 written ONCE (Warm.h's values, which the
  application gives a new engine), then nothing held. By the rig in the driving mode, not the application itself.
- **Full pedal:** first gear at 3 s, half pedal from 3.3 s, full from 4.6 to 120 s. An automatic or CVT shifts itself;
  other boxes are shifted up at 95 % of the redline. The times below are counted from full pedal.
- **Cruise:** 0.3 pedal held from 3.5 to 240 s, shifted up at 55 % of the redline. A steady pedal, so the car gathers speed.
- **Torque lost:** against a second run with the coolant alone held at 368 K, at the same gear and rpm (within 1.5 %), the
  median of the steady seconds with the coolant over 410 K (or past 90 s where it never is).

| build | s to 383 K | to 400 | to the clamp, 420 | most, K | oil at 120 s, K | torque, % | cruise: to 383 | 400 | 420 | most, K |
|---|---|---|---|---|---|---|---|---|---|---|
| rotary-twin-13 | 1.7 | 3.0 | 4.8 | 420 | 398 | -0.4 | 7.9 | 34 | - | 405 |
| flat-plane-v8-39-twin-turbo | 2.1 | 3.7 | 5.1 | 420 | 397 | -2.0 | 20 | 43 | 56 | 420 |
| twin-turbo-hot-vee-v8-40 | 1.5 | 3.2 | 5.5 | 420 | 398 | -4.9 | 31 | - | - | 389 |
| v12-65 | 1.4 | 3.5 | 5.7 | 420 | 398 | -2.8 | - | - | - | 377 |
| rotary-twin-na-side-port | 2.1 | 3.7 | 5.9 | 420 | 397 | -4.2 | 15 | - | - | 391 |
| flat-plane-v8-45 | 1.3 | 3.5 | 6.4 | 420 | 398 | -4.5 | - | - | - | 381 |
| supercharged-v8-62 | 1.3 | 3.6 | 7.0 | 420 | 398 | -0.4 | 41 | 151 | - | 401 |
| v10-52 | 2.7 | 4.6 | 7.1 | 420 | 397 | -3.6 | - | - | - | 382 |
| v6-35-twin-turbo-pickup | 1.8 | 4.1 | 7.4 | 420 | 397 | -4.9 | - | - | - | 383 |
| inline-five-turbo-rally | 3.2 | 5.1 | 7.6 | 420 | 397 | +0.6 | 14 | 30 | 45 | 420 |
| straight-six-twin-turbo-30 | 2.2 | 4.3 | 7.9 | 420 | 397 | -3.8 | 19 | - | - | 398 |
| boxer-four-turbo-unequal | 3.2 | 5.6 | 8.8 | 420 | 397 | -3.3 | 32 | 94 | - | 401 |
| turbo-four-20-gdi | 2.7 | 5.3 | 8.8 | 420 | 397 | -3.7 | 10 | 32 | - | 417 |
| two-stage-cam-20 | 3.9 | 6.4 | 10 | 420 | 397 | -4.6 | 76 | - | - | 390 |
| straight-six-32-high-rev | 1.9 | 6.7 | 13 | 420 | 397 | -4.8 | - | - | - | 379 |
| three-cylinder-10-turbo | 3.5 | 7.1 | 14 | 420 | 397 | -4.9 | 19 | 42 | 98 | 420 |
| air-cooled-flat-six-36 | 3.2 | 8.2 | 17 | 420 | 397 | -3.7 | 98 | - | - | 383 |
| four-cam-v8-50 | 1.9 | 4.8 | 19 | 420 | 397 | -4.6 | - | - | - | 374 |
| hot-hatch-16-16v | 4.0 | 10 | 23 | 420 | 397 | -4.5 | 70 | - | - | 391 |
| twin-cam-roadster-18 | 4.7 | 11 | 24 | 420 | 397 | -4.5 | 79 | - | - | 388 |
| big-bore-70-pushrod-v8 | 1.8 | 6.6 | 28 | 420 | 396 | -5.2 | - | - | - | 374 |
| economy-four-15 | 6.1 | 13 | 34 | 420 | 396 | -4.2 | - | - | - | 372 |
| vr6-28 | 4.6 | 16 | 48 | 420 | 396 | -3.6 | 78 | - | - | 384 |
| v6-35-na | 3.0 | 11 | - | 419 | 393 | -4.2 | - | - | - | 374 |
| kei-660-triple-turbo | 5.2 | 14 | - | 419 | 392 | -4.1 | 24 | - | - | 390 |
| big-block-74-pushrod-v8 | 5.8 | 15 | - | 407 | 388 | -0.0 | - | - | - | 378 |
| small-block-57-carb | 8.5 | 24 | - | 401 | 386 | +0.2 | - | - | - | 379 |
| diesel-20-common-rail | 9.6 | 26 | - | 413 | 390 | +0.4 | - | - | - | 370 |
| pushrod-v6-38 | 4.4 | 32 | - | 400 | 387 | -2.2 | - | - | - | 374 |
| pickup-diesel-67-inline-six | 20 | - | - | 397 | 384 | -0.1 | - | - | - | 371 |

- **23 of the 30 cars reach the clamp at full pedal, half of them within 9 s.** The other seven peak at 397 to 419 K.
- At 0.3 pedal 3 reach it, 7 pass 400 K and 16 pass 383.
- **What it costs at speed:** up to 5 % of the torque. At most 3 % of firings knock in these seconds, hot or held: the heavy
  knock of section 8 is at low speed and full load (the V6 pickup at 2559 rpm), which a pull passes through quickly.
- **The tractor says nothing here:** its eighteen-speed needs a driver's foot to shift, so it sat in third at 13 km/h,
  unloaded (374 K at most).
- **On the bench** (free, no car, full pedal on the limiter, 120 s): the V12 reaches the clamp in 51 s; the V6 pickup and the
  turbo four level at 375 K.

## 10. Owed, if wanted
- Rows 2, 5, 8, 10 and 12 traced.
- The two rotaries' events counted by a three-turn cycle.
- Every cell's figures are kept locally as they were read (about 1,900 cells), not in the repository.
