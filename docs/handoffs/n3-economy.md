# N3: the high idle after a restart, and ECONOMY against FULL

24 Dec, from 06:32 UTC (`date -u`). Asked by the lead. Measuring only: no code is proposed and no file but this page
is changed. Figures are MEASURED unless marked READ, one run each unless said.

**The tree:** sim 108c8099 (source hash 3252d30a5361488f at 96 kHz, 307f65391c388a04 with ECONOMY's define), host
5ee0c2b2, content 58040c4a, from frozen copies.

## 1. A stopped engine started again idles 500 to 700 rpm high, and stays there
**Owner: H2, the idle law** (`sim/ecu/idle.fm`, `IdleControl::control`). It is not ECONOMY: it is the same at both rates.

**The valve's integral is what is out.** It is left wound open by the stop, then latched:
1. Standing still, the speed is a whole idle under the target, so the integral climbs: 0.07 to 1 in some 2.5 s.
2. After the start it is held for 3 s (the law's own rule), then unwinds only while the smoothed speed is under the
   target + 500 rpm (READ).
3. The wound valve holds the engine above that. The integral freezes near 0.6, with the spark's trim at its floor, 0.3.

**The trace** (SimHost, 96 kHz, `first.json`, driving mode as the application opens, 288 K, key off 6 s; means of 1 s):

| | before | at the stand | 1 s after | 10 s | 40 s | 120 s |
|---|---|---|---|---|---|---|
| speed, rpm | 749 | 0 | 1317 | 1447 | 1448 | 1329 |
| **the valve's integral** | **0.066** | **1.00** | **1.00** | **0.65** | **0.65** | **0.57** |
| the valve | 0.066 | 1.00 | 0.73 | 0.30 | 0.30 | 0.28 |
| the spark's trim | 1.00 | 1.35 | 0.34 | 0.30 | 0.30 | 0.30 |
| the target, rpm | 750 | 750 | 750 | 750 | 750 | 750 |
| `ecu.state` | 2 | 0 | 2 | 2 | 2 | 2 |
| coolant, oil, walls, K | 368, 378, 455 | 367, 378, 451 | 368, 378, 450 | 368, 378, 452 | 370, 378, 455 | 372, 379, 458 |
| the two warm shares | 1, 1 | 1, 1 | 1, 1 | 1, 1 | 1, 1 | 1, 1 |

So the heat, the target, the state and the "warm" shares are all as they should be.

**The 31 archetypes** (driving mode, 96 kHz, key off 6 s, read 30 s after the restart; every first start is within 2 rpm of
its target):
- **20 latch,** 510 to 700 rpm over their target. Air-cooled six 1433, boxer four 1428, economy four 1266, flat-plane 3.9
  1548 and 4.5 1644, hot hatch 1480, inline five 1669, the two rotaries 1440 and 1352, straight-six 3.2 1373 and twin-turbo
  1327, turbo four 1448, roadster 1528, hot vee 1275, two-stage four 1577, V10 1581, V12 1580, V6 3.5 1213 and its pickup
  1270, VR6 1397.
- **8 come back,** in 5 to 12 s, after a peak 370 to 650 rpm over: the 7.4, 7.0, 5.7, 5.0 and supercharged 6.2 V8s, the 3.8
  V6, the kei triple, the one-litre triple.
- **The 3 diesels hold their speed,** within 3 s. Their integral winds up too (0.6 to 0.9), but READ: with the heavy governor
  on, the idle's fuel is that governor's own (heavy.fm:304), so nothing follows it.
- After 120 s: the inline five still 1670; the 5.7 V8 and the 2.0 diesel at their targets.

**What makes it, and what does not:**

| `first.json` | first start | after the restart, 60 s |
|---|---|---|
| driving, shipped tables, 96 / 48 kHz | 750 / 750 | 1348 / 1357 |
| driving, tables set aside, 96 / 48 kHz | 750 / 750 | 1421 / 1420 |
| bench, shipped tables, 96 / 48 kHz | 749 / 751 | 751 / 751 |
| bench, tables set aside, 96 / 48 kHz | 750 / 750 | **1402** / 750 |

- These are B's two readings in the window (1410 to 1435 with the tables set aside, 1350 to 1360 with them baked).
- **A stop of 1 s is enough** (1378 after 40 s; 1.5, 2 and 3 s: 1357, 1354, 1325).
- **A stall with the key on does the same.** The crank dragged to a stand, 6 s, then START: 1357 (`first.json`), 1517 (the
  roadster). The law does not ask why the engine stands.
- **How the key goes off does not matter:** 1 to 0 here; B's START held on the running engine gives the same.
- The pedal can clear it, or not: a hard blip (0.3 for 1.5 s) came back to 1328; a small one after it (0.05 for 2 s) to 751.
  One run.

## 2. Is the simulator at 48 kHz the same engine? (06:40 to 09:20 UTC)
**Yes, but for one thing: turbos under their boost target make 2 to 6 kPa more at 48 kHz.** Its cause is measured, and
FULL carries a smaller share of it.

**How:** the predictor's rig, the 31 archetypes, 288.15 K, three copies at each rate (the air nudged by 0 and 0.01 K either
way). Idle: 12 s to settle, 40 s read. Four held cells: full pedal at 0.3, 0.55 and 0.8 of the redline, 0.33 pedal at 0.55;
the heat settles pressed at 5 and 8 s, read from 15 to 25 s. Level: the output's rms at the build's own listener. The figures
are the medians' differences, 48 against 96 kHz, both on the shipped tables.

| | median | nine in ten under | most | the copies' own spread, median |
|---|---|---|---|---|
| idle speed, rpm | 0.02 | 0.04 | 0.09 | 0.06 |
| idle's sd, rpm | 0.02 | 0.07 | 0.66 (rotary) | 0.04 |
| torque, % (124 cells) | 0.17 | 0.68 | 2.2 (hot vee) | 0.10 |
| knock retard, degrees | 0 | 0.37 | 1.05 (flat-plane 3.9) | 0 |
| level at the cells, dB | 0.10 | 0.24 | 0.78 (2.0 diesel) | 0.02 |
| boost, kPa | 0 | 0.90 | 6.4 (2.0 diesel) | 0 |

- **20 of 31 builds differ in nothing** by more than the limits I set (1 % torque, 1.5 kPa, 1 degree, 0.5 dB, 5 rpm) or the
  copies' spread. Every naturally aspirated build and the supercharged one are among them.
- Two of the other 11 are the idle's level alone (the tractor 0.9 dB; the pickup diesel, whose idle level jumps between
  about -42 and -53 dB from copy to copy at either rate: not traced). The other nine are turbos.

**What differs** (boost, kPa, 96 then 48 kHz): hot vee 2040 rpm 52.9, 57.5; V6 pickup 1800 rpm 25.0, 27.7 and 0.33 pedal
96.4, 100.0; kei 2400 rpm 15.2, 16.8; three-cylinder 1950 rpm 18.5, 20.3; inline five 0.33 pedal 107.8, 111.6; boxer 0.33
pedal 79.2, 81.6; flat-plane 3.9 0.33 pedal 84.3, 86.2; 2.0 diesel 3392 rpm 156.6, 163.0. At the target nothing moves.

**The cause: the turbine housing's give over a sample** (`zc`, machine.fm:781; owner N2; n3-boost-edges.md section 9).
- The turbine alone, the V6 pickup's, corrected flow at a ratio of 1.2: 8.18 lb/min with a 3 L housing (no sag), 7.96 at
  96 kHz, 7.73 at 48 kHz. A tighter turbine makes more boost.
- The engine, 65 s held and settled, boost at 96 and 48 kHz:

| | the shipped housing | `boost.housingVolume` 3 L |
|---|---|---|
| hot vee, 2040 rpm | 55.0, 59.2 | 53.1, 53.1 |
| V6 pickup, 1800 rpm | 24.7, 27.4 | 18.2, 18.3 |
| kei, 2400 rpm | 15.1, 16.8 | 10.4, 10.4 |

- Read the pairs, not the levels: a 3 L housing also damps the pulses. So **FULL's own low-end boost is a little high too**;
  by how much is not measured.

## 3. The tables: 48 against 96, and each against its own repeat
**The rate moves the tables no more than the bake's own scatter does.** The bake is the application's chain with its default
options (spark, cam, spark). Its control: first.json baked at 96 kHz gives back the shipped tables exactly. Copies: the rod's
length nudged by 1e-6 either way (the rotary, which has none: the charge volume by 1e-4). Three tables at each rate, so 3
pairs at one rate and 9 across. Cells more than 1 degree apart, a pair on average; in brackets the widest, degrees:

| build | knock, 96 v 96 | 48 v 48 | 48 v 96 | cam, 96 v 96 | 48 v 48 | 48 v 96 |
|---|---|---|---|---|---|---|
| turbo four | 2.7 (10.1) | 0.7 (4.0) | 2.8 (10.2) | 5.3 (15) | 2.3 (15) | 3.6 (15) |
| V6 pickup | 0.7 (2.8) | 1.0 (2.7) | 0.7 (2.8) | 2.0 (5) | 2.0 (5) | 4.2 (10) |
| V12 | 1.3 (2.0) | 5.3 (8.6) | 3.4 (5.7) | 0.7 (5) | 0.7 (5) | 0.4 (5) |
| economy four | 0 (0.1) | 0 (0.6) | 0 (0.4) | 1.3 (5) | 1.3 (5) | 1.1 (5) |
| rotary | 12.3 (4.6) | 9.3 (5.8) | **20.9 (6.9)** | no cam | | |
| flat-plane 3.9 | 0.7 (2.8) | 0.7 (3.2) | 1.0 (2.9) | 5.0 (10) | 4.7 (15) | 4.6 (10) |
| hot vee | 8.7 (3.1) | 6.0 (3.0) | 8.1 (3.4) | 2.0 (5) | 4.3 (10) | 3.9 (10) |

(Of 64 knock cells; of 8 full-load cam rows, 10 on the turbo four.) Two stand out from their repeats: the rotary's knock
table, and the V6 pickup's cam rows, one step of the grid.

**What a table from the other rate costs** (torque at the four cells, the six tables above run at both rates):
- **Keeping the shipped tables at 48 kHz cost nothing at any cell.** The two sets overlap or stand within 0.6 % of each
  other, but for three cells, and in all three ECONOMY's own tables are the worse ones: the flat-plane 3.9 at 2310 rpm (563,
  561, 562 N m on the 96 kHz tables; 512, 505, 559 on its own), one hot vee copy of three (535 against 543 to 563), and the
  rotary at part pedal (156.7 against 154.9).
- **The scatter is far larger.** Flat-plane 3.9, 2310 rpm, run at 96 kHz: tables baked at 96 give 568, 518 and 569 N m;
  baked at 48, 485, 493 and 573. One bake in three at 96 kHz, and two in three at 48, lose 9 to 15 % there. Hot vee, 2040
  rpm: 551, 551, 532 and 520, 551, 542. Owner: P (the bake's steadiness).
- Over the 31 builds at 48 kHz, going from the shipped tables to ECONOMY's own changes torque by 0.03 % in the middle and
  by more than 1 % in seven cells of 124: the flat-plane 3.9 -8.7 and +1.1 %, the hot vee -5.0 and +1.3 %, the flat-plane 4.5
  +1.7 %, the straight-six 3.2 -1.4 %, the rotary -1.2 %.

## 4. The answer
1. **A build may keep one set of tables for both rates.** The other rate's tables cost nothing that the bake's own scatter does
   not cost already. The key can drop the rate on this evidence.
2. **ECONOMY is not a different engine.** It needs no tables of its own.
3. **It is wrong in one place,** the turbine housing's give (N2), and FULL is wrong there by less. Until it is mended a turbo's
   low-end boost reads 2 to 6 kPa higher in ECONOMY.
4. **The high idle was never ECONOMY's:** section 1 (H2).
- For C, inferred, not run: the verified reuse asks full-load torque within 0.5 %. The boost difference alone is up to 2.2 % of
  torque, so a check across the rates can fail for that reason. Dropping the rate from the key avoids the check.
- **Not measured:** the driven car, the two-strokes and bikes, the sound beyond its level (the lost top octave), and other
  builds than the 31.
