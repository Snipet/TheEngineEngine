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
