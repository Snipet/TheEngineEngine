# P: the bake is a coin. A measure of how far its tables move from copy to copy, why, and a mend to propose

23 Dec, 13:36 to 14:18 UTC (`date -u`). Asked by the lead at 13:33, after check five on N1's draft n1-dyno-inertia
moved 43 of 44 baked tables. Scratch runs only; nothing is filed. N2 adds the boost side (section 6).

The tree is the tip 78bec87d: sim 5a71fa80, host b35bf138. One binary (RelWithDebInfo). The scripts and output are
kept at /tmp/claude-0/sp/nzm/ (nz.py bakes the copies, an.py spreads them, hold.py reads the hold).

## 1. The nudge

- **A first pass with the air nudged was void.** The bake measures in the standard day whatever the build states
  (host/src/Bake.cpp:183-200, `atBakeAir`: 288.15 K and 101325 Pa, the lead's ruling of 26 Nov). A temperature nudge
  never reaches it. All seven copies came out bit-identical, which says nothing about the search.
  holds.py's own air nudges still work: the dyno step it reads does not reset the air.
- **The nudge used:** the connecting rod's length (`engine.rodLength`), by relative 0, ±1e-6, ±3e-6 and ±1e-5. That
  is at most 1.4 µm on the turbo four. The rotary has no rod, so its displacement is nudged by the same shares.
  - The sim reads it every step. At ±1e-5, first.json's 1796 rpm step reads 384.57, then 383.74 and 385.94 N·m.
  - The rod length is in the key, so each copy carries its own key. That does not matter for a measure.
- **Repeatable on equal input:** the 0 copy is bit-identical to the shipped table in every table of all three
  builds. The bake is deterministic per input; it is the input's last digits that decide.

## 2. The tables across seven copies

The three builds are the ones whose cells moved most under n1-dyno-inertia. first.json is generated from
turbo-four-20-gdi and carries its tables, so the two are one bake. All 21 bake chains baked: spark; cam, then spark
again where a phaser is fitted. None kept the formula. Every table gave seven distinct tables in seven copies.

| build | table | load axis top, seven copies | cells that differ | by more than 1 deg | widest spread |
|---|---|---|---|---|---|
| turbo-four-20-gdi | knock limit | 2.206 to 2.259 (shipped 2.228) | 9 of 64 | 4 | 10.20 deg |
| turbo-four-20-gdi | intake cam | (axis fixed) | 16 of 40 | 14 | 15 deg |
| three-cylinder-10-turbo | knock limit | 1.976 to 1.987 | 13 of 64 | 8 | 2.88 deg |
| three-cylinder-10-turbo | intake cam | (axis fixed) | 12 of 32 | 12 | 10 deg |
| rotary-twin-13 | knock limit | 1.711 to 1.734 | 28 of 64 | 21 | 7.14 deg |

Cells, in copy order 0, +1e-6, −1e-6, +3e-6, −3e-6, +1e-5, −1e-5 (copy 0 is the shipped table):

A correction, 15:43 (`date -u`): the first version of this list named the cells as (load, speed) by mistake. The tables are
stored as `z[speed][load]`. The counts and spreads are unchanged; the positions below are corrected.

- **turbo four, knock limit:**
  - (1000 rpm, load 0.78): 12.36, 2.16, 2.24, 2.56, 2.45, 5.27, 2.49. The shipped value stands alone.
  - 1786 rpm, loads 1.65, 1.94 and 2.23: 2.61 on the shipped copy, 0.00 on all six others. These are the cells the
    1796 rpm held step runs on (section 3).
- **turbo four, intake cam** (the same in both loads 0.95 and 3.00):
  - 2772 rpm: 50, 60, 45, 60, 60, 50, 55.
  - The −1e-6 copy alone moves the high speeds: 4929 rpm at 20 instead of about 8.4; 5714 and 6500 rpm at 15
    instead of 6; 3357 rpm at 40 instead of about 29.7.
- **three-cylinder, knock limit:** 2486 rpm, every load, is 0 or about 2.7 by copy: 0, 2.70, 0, 2.67, 0, 0, 0 at the
  low loads.
- **three-cylinder, intake cam:** 3229 rpm: 40, 45, 50, 50, 45, 50, 40.
- **rotary, knock limit:**
  - 4829 rpm, loads 0.2 to 1.30: 4.61, 3.22, then 0 on the five others;
  - 4829 rpm, loads 1.51 and 1.73: 0, 0, then 4.72, 5.22, 4.54, 5.46, 7.14;
  - 1957 rpm, loads 1.51 and 1.73: 9.08, 13.18, 9.20, 9.32, 11.14, 9.15, 13.09;
  - 3871 rpm, every load to 1.51: 2.99 on the shipped copy, 0 on the six others.

## 3. The pinned holds on each copy's tables

first.json as shipped, its knock limit and intake cam replaced by each turbo-four copy's. Each reading is the median
of five air nudges (0, ±0.01, ±0.03 K), as check five reads it.

| hold | pin, bound | shipped tables | the six other copies | spread | worst against the bound |
|---|---|---|---|---|---|
| 1796 rpm held step (EngineTest.cpp:1016; holds.py names it :993) | 384.2 ± 7.68 | 385.63 | 389.73, 391.47, 390.13, 390.50, 389.81, 389.66 | 5.84 | 7.27 of 7.68 (95 %) |
| 1503 rpm held step (EngineTest.cpp:891) | 224.7 ± 4.49 | 225.91 | 225.35, 226.02, 225.42, 226.20, 225.50, 225.46 | 0.85 | 1.50 of 4.49 (33 %) |

- At 1796 rpm the shipped draw is the low one: every other draw reads 4.1 to 5.8 N·m above it. The pin sits near the
  low draw, which is why each re-bake "moves" this hold by about +4.5 N·m:
  - the first window's 384.2 → 390.5;
  - n1-dyno-inertia's 385.16 → 390.05.
  Both are new draws, not mechanisms. n1-dyno-inertia's knock cell (12.36 → 5.15) and its hold lie inside this spread.
- At 1503 rpm the step is far from the knock rows, and the coin barely shows.

## 4. Why (read from the code; not measured cell by cell)

1. **The knock limit's cell is a cliff** (host/src/Bake.cpp:1139, options at host/include/tee/Bake.h:165 and :172):

   `limit = retardMean >= knockLimit (0.5 deg) ? retardMean + margin (2.0 deg) : 0`

   A point whose mean retard reads 0.49 gives 0; one reading 0.51 gives 2.51. That is a step of at least 2.5 deg for
   a hair's difference. The 0 and about 2.6 cells above are exactly that.
2. **The pedal steps prune on the same cliff** (Bake.cpp:1142-1143). Only the speeds still knocking (retard ≥ 0.5)
   are measured at the next step down. One flip changes which lower cells are measured at all, so a whole row comes
   or goes: the rotary's 3871 and 4829 rpm, the three-cylinder's 2486 rpm.
3. **The load axis is the most load measured** (Bake.cpp:1149-1156): `most` is the maximum over every valid cell.
   Every sample's last digit moves the top of the axis, and with it every row's load. So vk.py's "values moved" is
   true on every re-bake: its "inf" is the axis.
4. **The intake cam is chosen on a 5 deg grid, on the knock limit's table** (spark, cam, spark again). Torque is flat
   near its best, and the floor and the smoothing (Bake.cpp:630-704) choose among near-equal cells, so a different
   knock table, or a sample's last digit, picks a neighbour 5 to 15 deg away. The −1e-6 copy's whole-row moves follow
   its knock table.
5. **A point that hunts** (N2, n2-boost-hunt.md): a cell measured at a point whose boost hunts is one sample of a limit
   cycle. Section 6 is N2's.

## 5. The mend: proposed in order of cost. Host code, so the lead's to place; nothing is proposed for the fourth window

- **(A) A cell without a cliff (no measured cost).** Make the cell continuous in the retard:
  `limit = retardMean + margin · s(retardMean / knockLimit)`, with `s` 0 at 0 and 1 at 1 and above (smoothstep), so
  0.49 and 0.51 give nearly the same cell.
  - Prune the steps with hysteresis: measure the next step down while retard ≥ knockLimit / 2. That costs the points
    of the speeds that are near knocking.
  - This removes items 1 and 2 at the root. It changes every table once (a bake that moves values) and moves the
    knock-limit bake's version, so every key.
- **(B) A load axis that does not ride a sample (no cost).** Set the axis top from the build, not from the
  measurement: the boost target's absolute pressure for a turbo (the highest step's target, /101325), and 1.0 for an
  unboosted engine. Alternatively, round `most` to 0.05 atm. This removes item 3.
- **(C) A cam choice with a tolerance.** Among the advances within the row's floor of its best, take the median
  advance, not the one nearest a neighbour. Better: fit a parabola through the best and its two neighbours and round
  to the grid. This narrows item 4; (A) narrows it more, since the cam rides the knock table.
- **(D) A median over copies (costly; a check, not the cure).** Bake N nudged copies (the rod length, as here, or
  better a nudge the bake owns: the start's phase or its first block) and ship the median of each cell.
  - Cost: N times the bake, about 12 min a pass of the 31 at 4 jobs, so about 1 h for N = 5.
  - It cures the draw but keeps the cliff; a cell near it is then the median of 0s and 2.5s.
  - Better kept as the proof of (A) to (C) than as the mend.
- **(E) The points that hunt:** N2's (section 6).

**The proof I propose for (A) to (C):** a nightly case that bakes first.json on five rod-nudged copies, as here
(about 4 min on one core), and pins:
- each cell's spread across the copies under 1 deg (knock limit) or one grid step (cam);
- the 1796 rpm hold's spread under a quarter of its bound.
On today's tip that case fails: 10.2 deg, 15 deg, and 5.84 N·m against 1.92. That is the planted red it needs.

**What changes in check five until then:** read a move against the build's spread, not against the one shipped draw.
A hold moves only if the after reading falls outside the copies' range. On the measured three this costs 7 bakes a
build, about 15 min; on all 31, about 2.5 h at 4 jobs. Not run.

## 6. The boost side (N2)

N2, 23 Dec 14:3x UTC. Measured on 7c2da4b4 (sim 5a71fa80) in n2-boost-hunt.md; the rule read from the code.

- **The hunt is real at some points and certain there.** Held, by C's meter (cycle-mean swing at 20 to 26 s), the
  turbo four's 6700 rpm point swings 24.7 kPa on 77 (first.json reads the same curve), the flat-plane twin-turbo V8 at
  2787 rpm 21 kPa on 118, the rotary at 4127 rpm 15 on 67, and the 2.0 CR at 3940 rpm 10.6 on 167. Each is the same on
  every copy. Its period is about 0.46 s on the turbo four, against a cell's last few cycles of 30 to 60 ms.
- **The flag is the coin.** The predictor flags such a point on only some copies: the turbo four's top on 3 to 6 of
  9 (G, C, N2). Across the fleet, 0 to 8 points a build are flagged on some copies and not others. Most of the
  predictor's largest flagged swings (67 to 100 kPa on the diesels) are spool transients that hold to 4 to 6 kPa.
- **So the bake's cell switches its estimator on that coin** (host/src/Bake.cpp:278-286). Flagged, a cell is the
  predictor's mean over whole windows. Unflagged, it is the mean of its last `cycles` counted cycles, which at a
  hunting point is a sample of the limit cycle at whatever phase the point stopped. The same point therefore gives
  either a window mean or one phase of a 25 kPa cycle, by draw.

**(E), proposed** (host code, the lead's to place):
- (E1) The estimator must not turn on the flag. For a point on a boosted build, take the mean over whole windows
  whenever the boost's swing over the last window is above the cell's floor, measured continuously, not by the flag's
  yes or no. Or take it on every boosted point: at a point that does not hunt the two agree within the floor, so the
  cost is only the windows' length.
- (E2) Until the loop's mend lands (n2-boost-hunt.md section 6, a window after the fourth), the four certain hunters'
  cells are marked as such in the bake's report. A cell there measures a limit cycle, not a torque. P's suggestion
  stands as the alternative: mark the cell missing and fill it from its neighbours.
- (E3) The proof: (E1) on first.json's five rod-nudged copies, in P's nightly case. The 6700 rpm row's cells' spread is
  then judged as the others are.

Not measured: how many of P's seven tables' differing cells sit at flagged points. That count is owed with (E1).

### 6b. (A)'s smooth cell, from the engine's side (N2, 23 Dec 15:5x UTC; read from the code, not measured)

Where the table is read: sim/combustion/combustion.fm:409-411, ECU model 1 only. The spark is best torque less
`max(knockLimit.at(rpm, pPlenum / 101325), 0)`, read bilinearly between the four cells about the point (Map16::at).
The live knock control's per-cylinder retard then acts on top (:413, `ecu->one.knock.retard`).

1. **The read is already continuous.** Today's cliff (a cell 0 at a retard of 0.49°, 2.51° at 0.51°) is a step in a
   cell's VALUE across bake draws. At the engine it shows as a ramp across the cell's spans in speed and load, never
   as a step in time. A smooth cell changes nothing in how the table is read; no sim/ change is needed for (A).
2. **What a half-raised cell does to the spark.** A cell whose point barely knocks (mean retard 0.25°, under today's
   0.5°) gets `0.25 + 2 × s(0.5) = 1.25°` instead of 0. Today the live loop retards such a point itself, about 0.25°
   on average and by single knocks. With (A) the table takes 1.25° first, and the live loop then has little or nothing
   to do there: fewer knocks heard, and the knock lamp quieter. The cost is spark given up where little was needed,
   about 1° at these cells. **Judgement, not measured:** near best torque a degree is a few tenths of a per cent of
   torque.
3. **Where it acts.** Only on cells with 0 < retardMean < knockLimit, the ones today's rule sets to 0. Cells at or
   above 0.5° are unchanged, since s = 1. What it moves on a build is the count of such cells and the torque the
   curve gives up there. Both are measurable on P's seven first.json copies before anything lands. That is owed with
   (A), with the 1796 rpm hold read beside it (EngineTest.cpp:1016).
4. **One interaction.** The bake's correction pass measures a residual with the table applied (Bake.cpp:1223-1275).
   A half-raised cell lowers the residual it measures there, so the correction should not add back what s() took
   off. The proof case P proposes catches that if each cell's spread is judged after the correction.

## 7. The holds that rest on baked values (N2's list, 14:14)

- **EngineTest.cpp:1016 (the 1796 rpm held step):** measured in section 3. A re-bake can put its median
  5.5 to 7.3 N·m from the pin, against 7.68: up to 95 % of its bound. A coin by construction until (A) to (C).
- **EngineTest.cpp:891 (the 1503 rpm held step):** measured in section 3. A spread of 0.85; at most 33 % of its bound.
  It stands.
- **EngineTest.cpp:742-756 (X-060, flat-plane-v8-45's 8700 rpm rate):** rests on that build's baked cells. Not
  measured across draws here (its seven copies cost about 5 min, then its 153-nudge rate on each).
- **EngineTest.cpp:2139 (the economy four's cam bake "apart"):** a bake inside the case, at fixed air, so it is
  deterministic per tree only. Its spread across draws needs the case run on nudged copies, which is a test change and
  not done.
- **Not on baked values:** EngineTest.cpp:349 (the twin-turbo six's boost) and the rev-limit scenario's peaks.

## 8. What is asked

- The lead: whether (A) and (B), with the proof above, are wanted, and for which window. They are host code; I can
  draft them as a patch in docs/handoffs/patches/ and measure them on the seven copies here.
- Whether to run the spread on all 31 builds (about 2.5 h) before that, as a baseline.
- n1-dyno-inertia: its moves lie inside the measured spread, so this measure finds no mechanism for N1 and N2 to owe.
