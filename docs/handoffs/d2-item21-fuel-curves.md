# Item 21: a full-load fuel curve for the three governed diesels (D2; 10 Dec, 22:48 UTC by `date -u`)

- **The ruling (the lead's, 22:46):** the model's torque at rated is 0.97 of the peak, against the class's 0.70 to 0.77,
  because diesel-v8-truck, diesel-marine-v12 and diesel-mechanical-classic state no full-load fuel curve. So each
  makes the pump's flat full load at every speed.
- **The form:** a content patch file on a scratch tree over the ten + X-085. No sim/ change.
- **The fields:** spec.ecu.fuelCurveRpm and fuelCurveMg, eight points, mg a stroke at full rack, a cylinder.
  - Linear between points, held outside them.
  - Read while running only: cranking keeps the pump's start quantity (heavy.fm:209-218).
  - The smoke limiter (the compensator, afc) still caps them by the air.

## The curves, and where each figure comes from

The flat pump today is `0.75 / 14.5 x (101325 + fuelBoost) / (287 x 320) x Vcyl x 0.92` (heavy.fm:209):
- v8 truck 266.1 mg (fuelBoost 150 kPa);
- marine 280.3 mg (140 kPa);
- classic 255.5 mg (110 kPa).

Each curve keeps that figure at its plateau, so each engine's peak torque stays its own. The class sets only the fall
to rated: torque goes with the fuel a stroke where the air is ample.

**diesel-v8-truck, from the Scania DC16** (brochure SCA0837):
- the plateau to 1350 rpm: published ("2800 Nm at 925-1325 r/min", "3050 Nm at 925-1350", "3300 Nm at 950-1400");
- power held from there to rated: derived (the 530's 390 kW flat from 1325 to 1900 rpm on its curve page);
- so T ∝ 1350 / n past 1350 rpm.

| rpm | 600 | 1000 | 1350 | 1500 | 1700 | 1900 | 2000 | 2200 |
|---|---|---|---|---|---|---|---|---|
| mg | 266.1 | 266.1 | 266.1 | 239.5 | 211.3 | 189.1 | 179.6 | 163.3 |
| basis | published plateau | published | published | derived | derived | derived | derived | derived |

**diesel-marine-v12, from the Caterpillar C32 ACERT** (LEHW0049-01, a 32 L V12, not a marine rating):
- the torque from its published full-load power by speed: derived;
- the peak at 1400 rpm, 0.866 of it at 1800, 0.743 at 2100;
- flat below 1400 rpm, where its own fall is the air's (the model's compensator makes that).

| rpm | 600 | 1000 | 1400 | 1600 | 1800 | 1900 | 2000 | 2200 |
|---|---|---|---|---|---|---|---|---|
| mg | 280.3 | 280.3 | 280.3 | 261.5 | 242.8 | 231.2 | 219.7 | 208.2 |
| basis | derived | derived | derived (C32's peak) | derived | derived | derived | derived | derived |

**diesel-mechanical-classic, from the Cummins NTC-400 Big Cam III** (TM 9-2815-225-34P):
- the peak at 1300 rpm: published ("1300 lb-ft @ 1300 rpm");
- 0.769 of it at rated 2100: derived (400 bhp at 2100 rpm is 1356 N m, over 1763);
- a straight line between: judgement (no curve was found).

| rpm | 600 | 1000 | 1300 | 1600 | 1900 | 2100 | 2300 | 2500 |
|---|---|---|---|---|---|---|---|---|
| mg | 255.5 | 255.5 | 255.5 | 233.4 | 211.2 | 196.5 | 196.5 | 196.5 |
| basis | published peak | published | published | judgement | judgement | derived | held | held |

## Predictions, written before any run (22:48 UTC)

Full pedal on the dyno, 4 s settled, 1 s averaged.
- **Before** is the ten + X-085 at 101325 Pa (identical there to today's sim: the null). The before figures are
  today's, measured at 22:37 (d2-x059-sources.md section 5).
- **After A:** the curves alone.
- **After B:** the curves with item 20's change (`mRef` from the rated speed: N2's, not landed; shown because item 21's
  shape reads right only with it).

Torque N m. The share is of the curve's own peak.

| build | rpm | before | after A (predicted) | after B (predicted) |
|---|---|---|---|---|
| v8 truck | 1000 | 2322 | 2322, unchanged | some 2697 |
| | 1200 | 2752 | 2752, unchanged | some 3156 |
| | 1400 | 3155 | 3000-3150 (x 0.964) | 3020-3180 |
| | 1600 | 3186 | 2650-2800 (x 0.844) | 2650-2800 |
| | 1900 rated | 3075 | 2150-2300 (x 0.711); share of peak 0.69-0.76 | 2150-2300, share 0.68-0.75 |
| marine V12 | 1200 | 2677 | unchanged | some 3344 |
| | 1400 | 2996 | unchanged | some 3549 (the peak) |
| | 1600 | 3335 | 3080-3250 (x 0.933) | 3260-3420 |
| | 1800 rated | 3446 | 2950-3100 (x 0.866) | 2950-3100, share 0.83-0.88 (C32 0.866) |
| classic | 1200 | 2016 | unchanged | some 2089 |
| | 1400 | 2121 | 2040-2120 (x 0.971) | 2060-2140 |
| | 1600 | 2160 | 1950-2050 (x 0.913) | 1970-2070 |
| | 2100 rated | 2109 | 1600-1700 (x 0.769); share 0.76-0.82 (NTC 0.77) | the same |

The bands allow torque falling a little less than the fuel (a leaner burn's efficiency).

**What else moves (predicted):**
- **at rated, full pedal:** the smoke number falls (the equivalence ratio falls with the fuel: some 0.29 lower at
  0.71 of the fuel); the exhaust's port gas is cooler by some 80-200 K;
- **the governor's droop line and high idle:** unchanged (at no load the rack asks less than the curve);
- **idle:** unchanged (the curve is held at its first point, far over what idle asks);
- **cranking:** unchanged (the start quantity);
- **every other shipped build:** unchanged to the bit (content of the three only).

## The measures (22:48-22:54 UTC by `date -u`)

- **The patch:** `docs/handoffs/patches/d2-item21-fuel-curves.patch`, one commit, content only (the three builds'
  `spec.ecu.fuelCurveRpm`, `fuelCurveMg` and a notes sentence each). 94 lines, sha256 starts 04836528769dc59e.
  - It applies with `git am` after the ten (00ec13bc) and d2-x085.patch (8bff9bc5) on 3605efe7.
  - It also applies on the branch tip's content alone: it needs no sim/ change.
- **lint:** ok.
- **The null:** `[.simhash]` over the 167 shipped builds against the ten + X-085: **exactly the three differ**
  (diesel-marine-v12, diesel-mechanical-classic, diesel-v8-truck); 164 identical. Predicted: right.
- **The runs:** a local probe (`[.d2i21]`), one binary built in the ten + X-085's tree; full pedal on the dyno, 4 s
  settled, 1 s averaged; free: 2 s idle, then 4 s at full pedal.
  - Before and after A run on that tree.
  - After B runs on its sim with item 20's `mRef` change (scratch only).

| build | rpm | before: N m (smoke, port gas K) | after A | after B | predicted (A / B) | |
|---|---|---|---|---|---|---|
| v8 truck | 1000 | 2321.97 (1.28, 960) | 2317.50 | 2694.61 | unchanged / ~2697 | right (A: -0.2 %, see below) |
| | 1200 | 2751.79 | 2748.10 | 3154.45 | unchanged / ~3156 | right |
| | 1400 | 3155.15 (1.27, 1013) | 3073.27 (0.93, 1002) | 3074.23 | 3000-3150 / 3020-3180 | right |
| | 1600 | 3185.75 | 2715.32 | 2715.00 | 2650-2800 | right |
| | 1900 rated | 3074.51 (0.98, 1018) | 2212.24 (0.00, 797) | 2215.47 (0.00, 792) | 2150-2300 | right |
| marine V12 | 1000 | 2377.74 (1.28, 763) | 2379.50 | 2872.08 | unchanged | right |
| | 1200 | 2677.17 | 2673.55 | 3340.72 | unchanged / ~3344 | right |
| | 1400 | 2996.48 | 2996.87 | 3549.20 | unchanged / ~3549 | right |
| | 1600 | 3334.74 | 3224.01 | 3296.89 | 3080-3250 / 3260-3420 | right |
| | 1800 rated | 3445.94 (0.90, 809) | 3019.00 (0.12, 757) | 3022.83 (0.11, 737) | 2950-3100 | right |
| classic | 1000 | 1725.02 (1.78, 1041) | 1725.10 | 1838.76 | unchanged | right |
| | 1200 | 2016.16 | 2017.57 | 2088.94 | unchanged / ~2089 | right |
| | 1400 | 2120.84 (0.77, 1089) | 2077.56 (0.57, 1072) | 2101.21 | 2040-2120 / 2060-2140 | right |
| | 1600 | 2160.43 | 1996.13 | 2014.58 | 1950-2050 / 1970-2070 | right |
| | 2100 rated | 2109.31 (0.14, 1043) | 1652.13 (0.00, 864) | 1658.48 (0.00, 851) | 1600-1700 | right |

### Against the sources: each engine's torque as a share of its own peak, at four speeds (after B; after A in brackets)

| build | 1000 rpm | 1200 rpm | 1400 rpm | rated | the source |
|---|---|---|---|---|---|
| v8 truck | 0.85 (0.75) | 1.00 (0.89) | 0.97 (1.00) | **0.70** (0.72) | DC16: 1.00, 1.00, 0.95-1.00 (published plateau; derived past it), **0.70** at rated (derived) |
| marine V12 | 0.81 (0.79) | 0.94 (0.83) | 1.00 (0.93) | **0.85** (0.94) | C32: 0.81 at 1100, 0.94, 1.00, **0.866** at 1800 (derived from published power) |
| classic | 0.88 (0.83) | 0.99 (0.97) | 1.00 (1.00) | **0.79** (0.80) | NTC-400: the peak at 1300 (published), **0.77** at rated (derived) |

- **The fall to rated is now the class's** with the curves alone (after A): 0.72, 0.94 and 0.80, against 0.97 to
  0.98 before. The marine's 0.94 under A is because its peak with today's turbo sits at 1600.
- **The low-speed side is item 20's:**
  - The V8's 1000 rpm stays 0.85 against the DC16's 1.00 even with item 20: the air at 1000 rpm (boost 106 kPa) is not
    the fuel's, so no fuel curve can lift it. That is the turbo's match (and the class's FGT reaches its plateau at
    925 rpm), not item 21's.
  - The NTC's peak at 1300: the model's is at 1400 (after A and B). Its fall below 1300 is the aneroid's in the model,
    as the forum post says of the real one.

### What else moved

- **Smoke at rated:** 0.98 to 0.00 (v8), 0.90 to 0.12 (marine), 0.14 to 0.00 (classic). Predicted to fall: right.
- **The port's gas at rated:** -221 K (v8, 1018 to 797), -52 K (marine, 809 to 757), -179 K (classic). Predicted -80
  to -200 K: WRONG on the v8 (more) and on the marine (less).
- **Idle:** 850.8 to 850.8 (v8), 815.0 to 814.9 (marine), 1136.5 to 1138.7 rpm (classic, its hunting flyweight
  governor). Predicted unchanged: right.
- **The free top at full pedal:** 2034.5 to 2020.5 (v8, -14), 2128.4 to 2084.1 (marine, -44), 2464.9 to 2447.9
  (classic, -17). Predicted unchanged: **WRONG.** The curve's points past rated (2000 and 2200; 1900 to 2200; 2300 and
  2500) take fuel from the droop line's top, so the governor's run-out meets less fuel. The governor's droop itself is
  untouched; only where the full-load line meets the run-out moves.
  - If the run-out should stand where it was, the curve's points past rated could hold the rated figure (one choice
    for the lead). The DC16's and C32's published curves end at rated and say nothing past it.
- **The points meant to be unchanged moved 0.1-0.2 %** (the v8's 1000 rpm -0.2 %). The curve's 266.1 mg is the pump's
  266.06 rounded to a tenth. Not worth a decimal.
- **Cranking:** the start quantity is untouched (heavy.fm:216: the curve reads while running only). Not measured
  separately: the starts lie inside `[.simhash]`'s run, which moved for these three only through the running engine.

**Nothing in the fuel curve's fields was missing** for the shape: eight points were enough for each.

## Refreshed (the lead's ruling of 22:58): the points past rated hold the rated figure (23:01 UTC by `date -u`)

- **The change.**
  - v8 truck: 2000 and 2200 rpm now hold 1900's 189.1 mg (were 179.6 and 163.3).
  - marine: 1900, 2000 and 2200 hold 1800's 242.8 mg (were 231.2, 219.7 and 208.2).
  - classic: already held its 2100 figure past 2100 (2300, 2500: 196.5). Only its notes changed.
  - Each notes sentence says so.
- **The file:** `d2-item21-fuel-curves.patch` is refreshed. It applies after the ten + d2-x085.patch, and on the
  tip's content alone. lint ok.
- **The three hashes** (`[.simhash]`, 167):
  - against the ten + X-085: exactly the three differ, as before;
  - held against sloped: the v8 truck and the marine differ;
  - the classic is identical to the bit (its curve did not change; its notes are not read by the sim).
- **The rated points:**
  - v8 1900 rpm: 2213.81 N m (was 2212.24 sloped), smoke 0.00, port gas 798 K;
  - marine 1800: 3018.19 (3019.00), smoke 0.12, 757 K;
  - classic 2100: 1652.13, unchanged.

| free top at full pedal, rpm | before (flat pump) | sloped past rated | held past rated |
|---|---|---|---|
| diesel-v8-truck | 2034.5 | 2020.5 (-14.0) | 2021.7 (**-12.8**) |
| diesel-marine-v12 | 2128.4 | 2084.1 (-44.3) | 2099.4 (**-29.0**) |
| diesel-mechanical-classic | 2464.9 | 2447.9 (-17.0) | 2447.9 (**-17.0**, the same curve) |

**The fall does NOT go away. Holding past rated takes back only part of it** (v8 1.2 of 14 rpm, marine 15 of 44, the
classic none).

- **The cause is the rated figure itself, not the points past it.** The governor's rack is a share of the full-load
  fuel at the speed (heavy.fm:274-299). The droop line runs in rack from 1 at high idle - droop x rated to 0 at high
  idle.
  - Free at full pedal, the engine settles where rack x full-load fuel meets its friction's fuel.
  - Past rated the full-load fuel is now the rated figure: 0.71, 0.87 and 0.77 of the flat pump's. So the same
    friction needs more rack, which lies lower on the droop line.
- **A real pump's all-speed governor droops in rack travel the same way.** A pump calibrated to a lower rated delivery
  runs out a little below the same high-idle setting. That is the model's arithmetic and the real pump's alike.
- **Keeping the old top exactly** would need the flat pump's fuel past rated: a figure above rated that no source
  states. Or the high idle stated per build (`spec.ecu.highIdle`), to put the run-out where the build wants it.
  Neither is done; the lead's to rule.
