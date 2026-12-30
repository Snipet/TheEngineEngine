# P: a steady bake: why each kind of baked cell moves, what would hold it, and how steady that is

23 Dec, 14:21 to 19:47 UTC (`date -u`). Asked by the lead at 14:14 (ruling 4: the mend begins with a page, not code;
nothing is filed until the lead has read it with N2). The measure is in p-bake-coin.md; this page goes on from it. N2's
boost side is in p-bake-coin.md §6.

The tree throughout is the tip 78bec87d: sim 5a71fa80, host b35bf138, one binary. The copies are the build with its
rod length (on the rotary, its displacement) changed by relative 0, ±1e-6, ±3e-6 and ±1e-5. Scratch is at
/tmp/claude-0/sp/nzm/. Nothing here is filed; the scratch host change is kept at
/tmp/claude-0/sp/nzm/scratch-knock-v1.diff.

## 1. The whole set: 31 builds × 7 copies (the lead's ruling 5)

217 bake chains ran 14:21 to about 15:37 at 4 jobs, in about 75 min, not the 2.5 h I estimated. No resume was
needed: the turn was kept alive in waits of at most 10 min. Every chain baked; none failed, none kept the formula.

| | tables | steady (one table in 7) | with a cell more than 1 deg apart |
|---|---|---|---|
| knock limit | 28 | 0 | 16 |
| intake cam | 14 | 1 (v10-52) | 13 |

- Cells: 359 of 2248 differ across copies, 234 by more than 1 deg.
- The 12 knock tables without a cell more than 1 deg apart differ by the axis's 4th digit or by under 1 deg. They are
  the unboosted V8s, the flat six, the hot hatch, the kei, the pushrod V6, the small block, the high-rev six, v6-35-na
  and the economy four.
- The worst knock tables:
  - turbo four 10.20 deg (its shipped cell 9.87 off the copies' median);
  - straight-six twin turbo 7.55; rotary 7.14; v12-65 4.75; flat-plane 39 twin turbo 3.51; hot vee 3.22;
    rotary NA 3.18; vr6 3.01.
- Every cam map with a cell apart moves in whole grid steps, 5 to 15 deg.

The table, build by build (load-axis spread, the shipped draw's distance from the copies' median) is at
/tmp/claude-0/sp/nzm/an2.out. For check five (ruling 3), a build's spread is now known for all 31: a reading moves only
if it falls outside the copies' range.

## 2. (a) Why each kind of cell moves: three causes for the knock limit, two for the cam

Read from the bake's own printout (each cell's load, mean retard and torque) on the seven copies of the turbo four,
the three-cylinder and the rotary.

**Knock limit:**

- **K1: a threshold crossed or not.** The cell is `retard + 2.0` if the point's mean retard reaches 0.5 deg, else 0
  (Bake.cpp:1139). Example: the turbo four at 1786 rpm, full pedal.
  - Mean retard 0.6 on the shipped copy; 0.0, 0.3, 0.0, 0.3, 0.3, 0.0 on the six others.
  - So the cell is 2.6 on one copy and 0 on six. It is carried flat over loads 1.65 to 2.23, the cells the 1796 rpm
    hold runs on.
  - The three-cylinder's 2486 rpm is the same kind.
  - The predictor has the same threshold: a point is measured over two windows only if its retard reaches 0.5
    (Predict.h:106). So a marginal point's retard is read from a short sample, the noisiest where the cell decides.
- **K2: the steps' loads collapse, and their order is the coin.** At some speeds several pedal or boost steps reach
  nearly the same load with different retards. They are sorted by load and joined by straight lines, with the lowest
  carried flat below.
  - Turbo four, 1000 rpm: pedals 1.0 to 0.15 all sit at load 0.98 to 1.03. Their retards are about 4 deg, but 12 at
    pedal 0.15. On the shipped copy that step read 0.98, sorted lowest, and the 0.78 cell interpolates to its limit:
    12.4. On the others it reads 1.00 and the cell is 2.2.
  - Rotary, 3871 rpm: the 63 and 57 kPa steps read 1.55 and 1.57. Their order decides whether the whole speed below is
    2.99 or 0.
  - Rotary, 4829 rpm: four steps at 1.43 to 1.47, retards 0 to 4.7 by copy. Turbo four, 4143 rpm: three steps at 1.57
    to 1.66, retards 0.0 to 0.9.
  - Here the table is many-valued in load: the load does not say the knock.
- **K3: the load axis's top is the most load measured** (Bake.cpp:1149). It moves on every bake, by 0.0001 (unboosted)
  to 0.07 atm (twin turbos). The cells move with it, but continuously and by little. It is why "values moved" is
  always true, not why a person's engine changes.

**Intake cam** (the cam rebaked on each copy with copy 0's knock table held fixed):

- **C1: a search over a flat top.** With the knock table fixed, the cam still moves at 5 of 10 speeds on the turbo
  four and 5 of 8 on the three-cylinder.
  - At those speeds the torque is flat: the turbo four at 3131 and 3357 rpm is within 0.5 % of its best over every
    advance from 0 to 60 deg; at 4143 rpm, over 0 to 40; at 4929, over 10 to 60.
  - The best torque itself moves 0.17 to 0.23 % across copies at the flat speeds. That is the noise, measured.
  - So a cam cell 15 deg apart there is worth under 0.5 % of torque.
- **C2: carried in from the knock table.** The −1e-6 copy's high-speed jumps vanish with the knock table fixed. As
  baked: 4929 rpm at 20 instead of 8; 5714 and 6500 rpm at 15 instead of 6. With the knock table fixed: 0.00 apart at
  5714 and 6500, 2.0 at 4929. A steady knock limit cures C2.

**What a person feels:**
- K1 and K2 move torque: the 1796 rpm hold 385.6 against about 390 (1.2 %).
- C1 moves the cam a long way but the torque under 0.5 %. It may move the sound (overlap); not measured.

## 3. (b) The method for each, its cost, and (c) how steady it is (measured where said)

### K1: remove the threshold (needed, not enough alone: §3a)

- **Scratch:**
  - the cell a smooth function of the mean retard: `r + 2.0 · smoothstep(r / 1.0)`, 0 at 0;
  - the corrections' residual added the same way;
  - the steps pruned only where the retard is under 0.05.
- **Cost:** about 10 % more time on the turbo four's first stage (67 s against 60 s, the same 44 points).
- **Steadiness:** see §3a, each mend measured by itself.
- **A correction, 16:19 (`date -u`):** this page's first version said K1 alone cured the three-cylinder (3 → 0 cells).
  That run stacked K1 with a median merge for K2 and a rounded axis for K3. K1 alone gives the three-cylinder 9
  cells more than 1 deg apart (§3a). The cure there is K1 with K4, the longer read.

### 3a. Each mend by itself (the lead's 14:21 and 15:59: measured before they are stacked)

The knock limit's first stage on the seven copies, one binary. Each mend is behind its own switch; with none set, the
binary reproduces today's bake bit for bit (checked on the turbo four's copy 0). Cells more than 1 deg apart, the widest:

| mend | turbo four | three-cylinder | rotary | the first stage's engine time (turbo four) |
|---|---|---|---|---|
| none (today) | 17, 3.19 deg | 3, 1.39 | 21, 7.14 | 324 s |
| K1 alone (smooth cell) | 14, 2.99 | 9, 1.39 | 14, 6.67 | 324 s (44 to 46 points against 44) |
| K2 alone (near loads merged by the largest limit, the column non-decreasing) | 15, 2.93 | 3, 1.26 | 32, 7.14 | 324 s |
| K3 alone (the axis top from the boost target) | 12, 3.19 | 3, 1.39 | 21, 7.14 | 324 s |
| K1 + K2 + K3 | 9, 2.91 | 9, 1.26 | 32, 7.14 | 324 s |
| **K1 + K3 + K4** (every point with any retard read over two windows of 2 s, 16 s at most) | **3, 2.26** | **0, 0.69** | **28, 4.87** | 506 s (1.6 x) |

- **K4 is the cure the lead named first:** "a decision over several cycles". Under the window threshold
  (Predict.h:106, 0.5 deg) a point's retard is read from a short sample, the noisiest where the cell decides. Read
  over windows, the turbo four's 1786 rpm row reads 4.7, 5.2, 4.7 and 4.9 deg at full pedal on four copies, and its
  cells agree to under 0.5 deg.
- **K1 alone is needed but not enough.** It removes the step, but a cell on the ramp still carries the short read's
  noise, amplified (the ramp rises 2 deg over 1 deg of retard).
- **K1's pruning hides no cell today's bake measures.** On all 21 runs it measured as many points as today's or more
  (turbo four 44 to 46 against 44; three-cylinder 52 to 53 against 50; rotary 31 to 32 against 28 to 31).
- **K1's half-raised cells (N2's count):** cells measured with 0 < retard < 0.5, by copy:
  - turbo four 0, 2, 1, 0, 0, 1, 0;
  - three-cylinder 1, 2, 3, 3, 3, 3, 3;
  - rotary 2, 3, 2, 0, 1, 1, 2.
  The torque given up there is not yet measured; it comes with the chain (§3b).
- **K2 as proposed (the largest limit, non-decreasing) is wrong, and is withdrawn.** It makes the rotary worse (32
  cells), and a shipped build does have a column that needs less retard at more load (the lead's question 1).
  Over the 31 builds, with each cell the median of its seven copies, the columns that drop by more than 1 deg going up
  in load, on all seven copies:
  - straight-six-twin-turbo-30, 1000 rpm, 0.97 → 1.23 atm: 27.1 → 7.8 deg;
  - v12-65, 1000 rpm, 0.88 → 1.00 atm: 35.1 → 11.0 deg.
  The reason is in the spark formula (sim/combustion/combustion.fm, the dilution's advance `25·min(dx, 0.3)`). At low
  speed a low pedal reaches nearly full manifold pressure with a dilute charge. Its spark is lit earlier, and it
  knocks more at the same load. A non-decreasing column would put 27 to 35 deg of retard on those engines at full
  load and 1000 rpm, against the 8 to 11 they need. So the load does not say the knock there. K2 stays unsolved in
  the cell: it needs the steps held at a load (below) or a table axis that carries the dilution.
- **K3 is cosmetic but free.** It stops the axis moving and takes the turbo four from 17 to 12. It keeps "values
  moved" false on an unchanged engine. For an unboosted engine the top is 1.0; a supercharger keeps the sample.
- **(E1), N2's count of differing cells at boost-hunting points:** not counted. The knock bake's printout does not
  carry the flag, so it needs the bake instrumented. With K4, every point with any retard is read over windows
  whatever the flag says, so the flag no longer switches the knock cell's estimator. The cam's torque cells are
  where (E1) still applies.

### K2: no local rule holds it (measured); two cures

- **Measured:** merging the steps whose loads lie within 0.03 atm (their median limit) moved the coin to the 0.03
  boundary. Turbo four, 4143 rpm: loads 1.57 / 1.62 / 1.66 stay three, but 1.62 / 1.63 / 1.63 become one, so the speed
  below reads 0 or 2.4. A monotone fit (pooling the steps that fall) has the same flaw, unmeasured. Any rule over
  points sorted by an outcome inherits that outcome's last digit.
- **Steady in itself (proposed; not built):** steps that hold a load instead of an input. The bake sets each step's
  manifold pressure (the throttle and the gate closed on it) at the table's own loads and reads the retard there.
  - No two cells share a load, and nothing is sorted or extended flat.
  - Cost: the same points, or fewer; the code is the dyno's load hold (host and sim: not mine to write).
  - Of the lead's two cures it is "a decision that does not hang on one sample": each cell is one point at one load.
    With K1 removed, the retard's own noise then gives each cell its spread.
- **Blunt: a median over copies (measured, offline): it does not cure K2 or K1.** Two medians of 3 copies against each
  other, over the 31 builds:
  - knock cells more than 1 deg apart: 29, against 43 between single copies; widest 3.18 against 4.54;
  - cam cells more than 1 deg apart: 40 against 42.
  - Why: a cell sitting on a threshold or an order flips about half the time, and the median of a few such draws flips
    with it. A median steadies noise around a smooth value, not a coin.
  - So it is right only after K1 and K2 are gone, as a guard on the noise left. Cost: N times the bake: about 75 min a
    pass of the 31 at 4 jobs, so about 4 h at N = 3.

### K3: leave the axis to the sample, or take it from the build

- The drift moves cells continuously and by little. Rounding is worse (above).
- If "values moved" must read false on an unchanged engine: take the top from the build, not the measure (the
  highest boost step's target as absolute pressure, 1.0 unboosted). It costs nothing. It is a check-five matter more
  than a person's.

### C1: a tie rule (measured offline on the fixed-knock rows; the cross-speed path left out)

Rules tried on each speed's row of torque by advance, seven copies: speeds more than 1 deg apart, widest.

| rule | turbo four | three-cylinder |
|---|---|---|
| as baked (best, floor, path across speed) | 5, 15 deg | 5, 10 deg |
| the row's best alone | 8, 55 | 3, 5 |
| least advance within 0.5 % | 6, 60 | 2, 5 |
| middle of the band within 0.5 % | 6, 52.5 | 3, 5 |
| the band's torque-weighted centre (0.5 %) | 8, 51.5 | 2, 1.3 |

- On the three-cylinder, whose rows have a top, the weighted centre is steady to 1.3 deg.
- On the turbo four no rule within a row holds. From 4143 rpm up its rows are flat over 40 to 60 deg: the cam does not
  matter for torque there, and any search chooses noise.
- **Proposed:**
  - (i) the weighted centre of the band within the measured floor (twice the cell's standard error, else 0.5 %);
  - (ii) where the band covers more than about 20 deg (no preference beyond the noise), no search: keep the reference,
    the formula's own phase (camInAuto's). That is steady by construction, and where the cam does not matter it costs
    no torque;
  - (iii) the path across speed as now, over what (i) and (ii) give.
- Not built or measured as a bake. The 20 deg band test is itself a threshold, but on either side of it the choice is
  near the band's centre.

### 3b. The whole chain with the mends (spark, cam, spark again), and the cam (measured 16:58 to 17:42)

The turbo four and the three-cylinder, seven copies each, through the bake as cams.py runs it. First with the knock
mends that worked (K1 + K3 + K4), then with C1 as well. C1 as built: at the bake's end, where the map's phase and the
formula's (the auto schedule's) are compared at full load, a tie goes to the formula. The map is kept only where it
beats the formula by more than 0.5 %, the measured noise (0.17 to 0.23 %) with room. Today it is kept unless it loses
more than 2 %. Cells more than 1 deg apart, the widest:

| build, table | today | K1 + K3 + K4 | K1 + K3 + K4 + C1 |
|---|---|---|---|
| turbo four, knock limit | 4, 10.20 deg | 4, 3.19 | 4, 3.19 |
| turbo four, intake cam | 14, 15 | 8, 14 | 6, 10 |
| three-cylinder, knock limit | 8, 2.88 | 4, 1.80 | 3, 1.91 |
| three-cylinder, intake cam | 12, 10 | 10, 10 | 10, 10 |

- **C2 needs no mend of its own, and the measure shows it.** With the knock mends in, the turbo four's cam is the same
  on all seven copies from 4143 to 6500 rpm. Today the −1e-6 copy put 20 and 15 deg there instead of 8 and 6.
- **C1 as built adds little.** What still moves is the search's own choice on the flat top: the turbo four at 2571 and
  2772 rpm, 50 to 60 deg; the three-cylinder at 2486 to 4714 rpm, 30 to 50 deg. The end-of-bake tie rule does not
  reach it. The offline test (§3, C1) found the weighted centre of the band steady on the three-cylinder and no rule
  in the row steady on the turbo four. So the next form of C1 is (ii): no search where the band is wide. Not built.
- **What is left in the turbo four's knock limit:**
  - 1000 rpm, load 0.77: 2.1 or about 5, by copy. That is K2, the collapsed loads.
  - 1786 rpm, loads 1.62 to 2.18: 1.34 to 3.01. That is a smooth cell's noise.
  - The rotary is K2 throughout (§3a).
- **The 1796 rpm hold (EngineTest.cpp:1016) on the mended tables** (first.json, each copy's tables, the median of five
  air nudges):
  - shipped 385.63; the seven copies with K1 + K3 + K4: 387.44, 385.37, 385.98, 384.91, 384.85, 385.21, 385.50;
  - a spread of 2.59, against 5.84 today. Every copy now sits near the pin, 384.2, instead of 4 to 6 N·m above it.
  - The same readings with C1 (the cam at 1786 rpm is 60 deg on every copy).
  - Part of the 2.59 is the reading's own: one copy's five air nudges span about 3 N·m.

**The sound (the lead's question 2): the listening figure for the worst cam cells that move.** first.json held on the
dyno at full load, 4 to 8 s. The shipped tables against the −1e-6 copy's, and against the shipped tables with only the
air nudged by 0.01 K, the floor of what differs anyway. Third-octave bands, 50 Hz to 10 kHz:

| held at | tables | intake phase | torque | level | bands against the shipped: rms (largest) |
|---|---|---|---|---|---|
| 2772 rpm (C1: the flat top) | −1e-6 copy's | 45.1 against 49.5 deg | 348.0 against 344.0 N·m | +0.04 dB | 0.64 dB (1.87 at 63 Hz) |
| 2772 rpm | shipped, air +0.01 K | 49.5 | 344.3 | 0.00 | 0.45 (2.01 at 63 Hz) |
| 4929 rpm (C2: from the knock table) | −1e-6 copy's | 20.0 against 8.4 deg | 324.4 against 334.8 N·m | −0.39 dB | 1.04 (3.28 at 79 Hz) |
| 4929 rpm | shipped, air +0.01 K | 8.4 | 335.5 | +0.03 | 0.59 (2.63 at 50 Hz) |

- **C1's flat-top move** is at the floor in the ear (0.64 against 0.45 dB) and costs about 1 % of torque in the running
  engine. That is more than the bake's 0.5 %: the bake reads each cell alone, the engine runs the whole map.
- **C2's move** is twice the floor in the bands, 0.4 dB quieter and 3.1 % less torque. It is the one a person would
  hear, and the knock mends remove it.
- **The band for C1's tie rule:** 0.5 %, from the measured floor 0.17 to 0.23 % with room. A rule that only reads the
  bake's own cells would need at least 1 %, because the running engine differs from the cell by that much at 2772 rpm.

**(The lead's question 3) Is the median over copies still needed after the mends?** For what is left, partly.
- The turbo four's 1786 rpm row (1.34 to 3.01) is noise on a smooth cell now. A median of 3 copies would narrow it,
  roughly by the square root of 3, to about 1 deg. Not measured.
- It would not cure K2: the 1000 rpm cell and the rotary are an order, not noise.
- Cost: K4 already costs 1.6 times the engine time. A median of 3 on top makes about 5 times today's bake: about 6 h a
  pass of the 31 at 4 jobs.
- So it is not proposed. K2's load-held steps come first.

**The proof (the lead's (iv)), with its minutes:** a nightly case baking first.json on five rod-nudged copies with K4
costs about 30 core-minutes, about 8 min at 4 jobs, plus about 2 min for the hold. Bounds, stated before any run:
every knock cell's spread under 1 deg, every cam cell's under one grid step (5 deg), and the 1796 rpm hold's spread
under a quarter of its bound (1.92 N·m).
- On today's tip it is red: 10.20 deg, 15 deg, 5.84 N·m.
- With K1 + K3 + K4 + C1 it is still red: 3.19 deg, 10 deg, 2.59 N·m. The mends measured here do not reach its bounds.
- So the proof cannot go green until K2 (load-held steps) and C1's second form are in.
- For the record: the whole set's spread (217 chains, about 75 min today, about 2 h with K4) is a bake's own check,
  not a nightly.

### 3c. K2's cure: load-held steps, the host's own loop (the lead's 16:07; measured 17:45 to 18:04)

**The design (scratch, in Bake.cpp, behind a switch for the named speeds only; nothing asked of the simulator).** For
each of the table's loads (0.2 atm to K3's top), the host chooses the setting and then measures there:
- below what full pedal gives at the gate's spring: it bisects the pedal, at the spring's boost target;
- above it: it bisects the boost target, at full pedal;
- above what full pedal at the top target gives: the top point stands for them (unreachable, carried flat as now).
- It takes the largest setting whose load is at or under the target plus 0.02 atm (6 halvings), then measures that
  point with K4's windows. Its cell is K1's smooth cell.
- "The largest setting" makes the answer unique even where the load hardly moves with the pedal. The turbo four at
  1000 rpm reads 1.00 to 1.03 atm over pedals 0.25 to 1. The search comes down from full pedal, so it measures the
  full-pedal side of a many-valued column.
- What it leaves out: the dilute low-pedal condition (the turbo four at 1000 rpm, pedal 0.15: 12 deg at 0.98 atm) is
  not sampled. Its cell is interpolated (0 at 0.77, 3.1 at 1.05). Knock control takes the rest at run time, as it does
  for any cell. That is a judgement, said here for N2 to pass or not.
- Held cells get no correction pass in the scratch (their retards here are all under correctAbove, 12 deg). A patch
  would need the pass, measured at the held settings.

**Steadiness on the four columns K2 names** (stage 1, seven copies, K1 + K3 + K4 everywhere; held steps at these
speeds only). Cells more than 1 deg apart of 8, the widest:

| column | today | K1 + K3 + K4 | + held steps |
|---|---|---|---|
| turbo four, 1000 rpm | 3, 3.19 deg | 0, 0.82 | **0, 0.19** |
| turbo four, 4143 rpm | 7, 2.94 | 1, 2.26 | **0, 0.58** |
| rotary, 3871 rpm | 7, 2.99 | 8, 3.41 | **0, 0.96** |
| rotary, 4829 rpm | 8, 7.14 | 8, 3.90 | **0, 0.50** |

- **Every load was reached from the host,** by pedal and boost target alone. Full pedal at the top target gave
  1.58 to 1.63 atm at the rotary's 3871 rpm and 1.47 to 1.48 at 4829; at the spring, 1.44 to 1.50 and 1.35 to 1.36.
  The rotary's non-monotonic steps (its 57 kPa target reading more load than its 63) did not stop the bisection: it
  converges on a crossing, and the copies agree on it. **So the held step asks nothing of the simulator.**
- **The cost is the open question:**
  - 22 points held at the turbo four's 1000 rpm (most loads unreachable), 51 at its 4143, 51 and 44 at the rotary's;
    today's whole first stage is 44 points.
  - Wall time with 2 speeds held: 131 to 253 s a copy, 4 copies at once, against about 85 s for K4 alone.
  - Every speed held would be about 8 x 50 = 400 points a stage, about 9 times today's: about 25 min a build's chain,
    3 h or more for the 31 at 4 jobs.
  - The bisection can be made cheaper: start each load from the one above's bracket, and use 3 secant steps in place
    of 6 halvings. That should take it to about 4 times today's; not measured.
  - Or hold only where steps collide: the speeds whose step loads lie within 0.05 atm of each other. A plan for C.

### 3d. Filed for reading: the knock bake's patch, K1 + K3 + K4 (the lead's 17:43, ruling (a))

docs/handoffs/patches/p-bake-steady-knock.patch, sha256 12154a329aebbc60761bdab679ee8aa9275b88392cf0c8f0ecd580adea6230b3,
on 045486e3 (host 5ee0c2b2, sim 5a71fa80). It waits in the window "the bake made steady" and does not land alone.
C reads it as the host's owner, VER measures it a second time, and N2 passes K1's cell and K4's windows as the
engine's side.
- What it does: K1, K4 and K3 as measured in §3a, without the scratch's switches, and kKnockBakeVersion 6 → 7.
- It reproduces the scratch measure bit for bit: the turbo four's copy 0 gives the same x, y and z as the scratch
  K1 + K3 + K4 (the key differs, by the version).
- Its tests:
  - host.sim.bakes is red in 5 of 19 cases, all at EngineTest.cpp:1423, the V12 "as shipped: baked on this program".
    That is by design: the version makes every shipped table stale until the window's bake.
  - The nightly case on the cell's rule ("the knock limit baked on the turbo four") is restated in the new rule and
    passes, 75 assertions.
  - Lint ok.
- The rotary reads worse with it, 28 cells against 21 (the lead's question). The rise is at 5786 rpm, 2 cells to 8.
  There its two top boost steps read 1.54 and 1.55 atm, the lower target sometimes the more, so their order decides the
  cells: K2's coin. K4 shows it more because the retard there now reads 0.3 to 0.4 deg, on K1's ramp, instead of a clean
  0. The load-held steps cure that kind (§3c: the rotary's 3871 and 4829 rpm went to 0 cells).
- The proof is still red with it alone (3.19 deg, 10 deg, 2.59 N·m against 1, 5 and 1.92), and its head says so.

### 3e. C1's second form, and which pedal a held step stands at (the lead's 17:43 (b) and (c); measured 18:07 to 18:36)

**C1's second form.** Where a speed's cells within 1 % of its best span 20 deg or more, there is no preference beyond
the noise: the bake takes the formula's own phase (the auto schedule's, read at the bake's end) instead of the
search's choice. Scratch only. The band is 1 % because the running engine differs from the bake's lone cell by about
that at 2772 rpm (§3b). Through the chain, with K1 + K3 + K4, seven copies; cells more than 1 deg apart, the widest:

| build, cam | K1 + K3 + K4 | + C1 (tie to the formula, 0.5 %) | + C1's second form |
|---|---|---|---|
| turbo four | 8, 14 deg | 6, 10 | 6, 12.5 |
| three-cylinder | 10, 10 | 10, 10 | 10, 10 |

- **Where the top is wide it holds.** The turbo four at 2772 rpm takes the formula's 37.5 to 38.1 deg on 6 of 7 copies.
  The seventh's band fell just short of 20 deg, so it searched and chose 50.
- **Where the top is 10 to 15 deg wide it does not apply,** and the search still hops between neighbouring grid
  steps: the turbo four at 2571 rpm (55 or 60), the three-cylinder at 2486 to 4714 rpm (30 to 50).
- The offline test (§3, C1) found the band's torque-weighted centre steady on the three-cylinder's rows (1.3 deg).
  So the next form is both: the centre where the band is narrow, the formula where it is wide. Not built.
- The span test is itself a threshold: the seventh copy at 2772 rpm is on it.
- **The listening figure, again, at 2772 rpm.** The formula's 37.7 deg (copy 0) against a copy that kept the search's
  49.4: 0.50 dB of band rms, against a floor (the air nudged 0.01 K) of 0.57. That is under the floor: small, and not
  to be told from the noise. In the running engine the formula's phase makes 350.8 N·m against 344.8, and against
  today's shipped 344.0 (49.5 deg). Here the reference is also the better phase.

**Which pedal a held step stands at, where several pedals give one load (the lead's (b)).**
- The turbo four at 1000 rpm reads 1.00 to 1.03 atm from pedal 0.25 to 1. Its retard there is about 1 deg at full
  pedal and 12 at pedal 0.15 (0.98 atm), so its cells would be about 3 and 14 deg.
- The table is read by speed and load alone, so one cell serves both. My scratch stood at the largest pedal (the
  full-pedal side, 3.1 deg).
- **The cost of standing at the worst instead (measured):** first.json's 1000 rpm column from 0.77 atm up set to 14 deg
  against 3.1. At 1000 rpm full pedal, the median of five air nudges reads 162.3 N·m against 166.5: 2.5 % of torque.
  In return, a low pedal at that load gets from the table the retard it needs, not from knock control's single knocks.
- **Ruled (the lead, 18:18): the largest pedal that holds** (C's rule and my scratch's agree). The worst-of-them
  proposal I sent at 18:37 crossed that ruling and is withdrawn. Its measured cost (2.5 %) stays here as information.
  What the rule leaves out, in the table's words: at the turbo four's 1000 rpm the dilute state a low pedal reaches
  (one atmosphere at pedal 0.15: 81 N·m, 6.7 to 7.0 deg of retard, against 143 to 166 N·m and 0.9 to 1.6 deg from
  pedal 0.25 up) is not in the table; knock control takes it at run time. N2 measures what that is for a person.
- **K2 is C's form** (the lead, 18:18): a servo in the predictor's point loop, about today's cost, measured by C.
  My bisection (§3c) stands only as the measure that showed the held step cures K2; it is not to be filed.

### 3f. C1's third form: a blend, no switch (the lead's 18:43; measured 18:45 to 19:10)

**Built (scratch):** the cam cell is the band's torque-weighted centre and the formula's phase, mixed by a weight that
rises smoothly with the band's width: a smoothstep from 10 to 25 deg. The band is the cells within 1 % of the best;
the weights fall to 0 at 2 %. Through the chain with K1 + K3 + K4, seven copies. Cam cells more than 1 deg apart, and
the widest:

| build, cam | second form (switch at 20 deg) | third form (blend) |
|---|---|---|
| turbo four | 6, 12.5 deg | 10, 30.9 |
| three-cylinder | 10, 10 | 6, 6.3 |

By speed, at full load (copies 0, +1e-6, −1e-6, +3e-6, −3e-6, +1e-5, −1e-5):
- **Most speeds are now steady to under 2 deg:** 13 of 18 across the two builds. For example the turbo four at 2571 rpm
  is 54.3 to 56.2 (55 or 60 before); the three-cylinder at 3229 to 4714 rpm and 6200 is within 0.5.
- **Two clusters remain at three speeds:** the turbo four's 2772 rpm (41 against 47.7 on one copy), its 4143 (19 against
  26 on one), and the three-cylinder's 5457 (22.4 against 28.6). The blend is smooth, but its input is not. The band's
  width is read on the 5 deg grid (hi − lo of the cells in the band), so a cell entering or leaving the band moves the
  width by 5 deg, a third of the 10 to 25 deg stretch. **The next form takes a width that is itself continuous:** the
  band's torque-weighted spread (the second moment of the same weights). Not built.
- **One copy is far off at 6500 rpm:** the turbo four's −1e-6 copy reads 36.9 deg where the six others keep 6.0.

**The listening figure, where it moves most** (first.json held at full load; the bands against copy 0's tables; the
floor is copy 0 with the air nudged 0.01 K):
- **2772 rpm (41.3 against 41.0 deg):** 0.34 dB of band rms against a floor of 0.44. Under the floor. Torque 351.0
  against 350.8.
- **6500 rpm (36.7 against 6.0 deg): heard.** 1.84 dB of band rms against a floor of 0.25 (4.78 dB at 400 Hz); the
  level 1.6 dB down; torque 240.6 against 284.1 N·m, **15 % less**. Yet the bake's own row at 6500 rpm was flat to
  about 2 % over 0 to 60 deg (282.7 to 288.9 on the fixed-knock row). So a cell the bake reads as a tie costs 15 % in the
  running engine.
- **Not yet traced; my reading, unmeasured:** the cam cells are measured on the first spark stage's knock table, and
  the bake then bakes the spark again on the chosen cam. A phase that was a tie on the first table may knock on the
  second, which is tuned for the phase the other copies chose. If so, the tie band must be read with the knock table
  the map will ship with: the acceptance after the second spark stage, or the second stage folded into the cam's own
  read. That is the next measure, before any C1 form is filed.

### 3g. The proof on the stacked tree, and the 6500 rpm cell traced (19:13 to 19:38)

**The tree:** C's c-k2-stack-scratch.patch (sha256 e2e872ae…), C's K2 v4 with my K1 + K3 + K4 on it, on 2ff77d4c
(sim 5a71fa80, host 65be4443). TEE_K2_HOLD=1. The proof is first.json on five rod-nudged copies, through the whole
chain, against the bounds stated before any run. Wall time: about 15 min for four copies at once, 20 min for all five.

| bound | result |
|---|---|
| knock cells' spread ≤ 1 deg | **red: 1.35**, 2 cells of 64 (1786 rpm load 1.62: 0.61 to 1.86; 2571 rpm load 1.33: 1.46 to 2.81) |
| cam cells' spread ≤ 5 deg | **red: 32.8**, 10 cells of 40 |
| the 1796 rpm hold's spread ≤ 1.92 N·m | **green: 0.89** (385.01 to 385.90; 5.84 today) |

- **The knock limit is close:** what's left is K1's ramp with the retard's noise, cells under 3 deg.
- **The cam has a new failure on the stack.** One copy's map reads 0.00 (parked) at 3131 to 4929 rpm where the others
  read 32.7 to 8.2. It is not seen on the K1 + K3 + K4 tree alone. With C to trace.
- **The rest of the cam is C1's flat top** (2772 rpm, 50 or 60), and no C1 form is in the stack.

**The 6500 rpm cell (§3f) traced:**
- **Not the knock table:** both copies' 6500 rpm knock columns are all 0.
- **Not the formula:** its phase there is 6 deg (284 N·m). The 36.9 was the band's weighted centre.
- **It is the cam bake's own cell.** Its row at 6500 rpm reads 283.4 N·m at 35 deg and 287.5 at 40. The dyno's held step
  on the map (36.7 deg) reads 240.8, and the render agrees (240.6). The trapped mass falls 14 %, and the turbo shaft runs
  12042 rad/s against 13356.
- So at 6500 rpm the cam bake's point does not read what the engine settles to at that phase.
- **My reading, unmeasured:** the point settles before the turbo spools down at the worse phase. If so, the cam's points
  want K4's kind of settle: two windows that agree, the shaft included. That's the predictor's, for C and N2. Until it
  is mended, no tie rule can be trusted at a boosted engine's high speeds. The C1 forms here are measured on cells
  that may be wrong there.

### 3h. The cam bake's flat tops are its own error from about 3300 rpm up; what ships (the lead's 19:11; 19:40 to 19:47)

**The 6500 rpm row played on both knock tables** (the turbo four's −1e-6 copy; first.json; the dyno's held step at
full pedal, the cam row set to each phase; the median of three air nudges):

| cam | on the first spark stage's table | on the shipped table |
|---|---|---|
| 6 deg | 284.2 N·m | 283.1 |
| 20 | 270.7 | 271.4 |
| 36.7 | 239.7 | 240.6 |
| 50 | 206.6 | 208.6 |

- Knock control's retard is 0.00 to 0.02 deg throughout, so the knock table is not the cause. My reading at 19:11 is
  wrong.
- The engine is not flat there. It loses 27 % from 6 to 50 deg, where the cam bake's row read 280 to 288 N·m over
  0 to 60.

**The same test at other speeds** (held step against the cam bake's own row, N·m at 10 / 30 / 50 deg):

| speed | held step | cam bake's row |
|---|---|---|
| 2772 rpm | 343.8 / 378.5 / 386.0 | 339.7 / 369.5 / 380.6 (agrees in shape) |
| 3357 rpm | 359.7 / 348.5 / 333.4 (falls 7 %) | 349.2 / 349.0 / 349.1 (flat) |
| 4929 rpm | 336.2 / 311.1 / 274.2 (falls 18 %) | 333.6 / 335.0 / 337.5 (flat) |

- **So from about 3300 rpm up on the turbo four, the "flat top" is the cam bake mis-measuring.** The engine has a clear
  best at the low end. The tie the C1 forms resolve does not exist there; the bake's cells are wrong.
- **The likely mechanism is C's 19:28 finding:** the exhaust's slow heat, and the boost with it, unsettled in a point.
  The cam bake sweeps each advance across the speeds, and each point reads the heat the one before it left.
  Unmeasured for the cam bake; C's v5 settle is the cure in kind.
- **The question of flat tops is asked again from the start,** after the cam bake's points are settled. Every C1 form
  measured here stands on those cells and is set aside until then.

**What ships today, cam cells, from the 31 × 7 data:**
- Shipped cells that stand alone against their six copies by more than a grid step: 3. In the running engine
  (held step, the shipped map against a copy's, the knock table as shipped):

| build, speed | shipped | the copies' | torque the shipped gives up |
|---|---|---|---|
| boxer-four-turbo-unequal, 5886 rpm | 12.7 deg, 348.7 N·m | 20.0 deg, 351.0 | 0.66 % |
| three-cylinder-10-turbo, 3229 rpm | 40.3, 177.0 | 44.6, 177.6 | 0.30 % |
| turbo-four-20-gdi, 2772 rpm | 49.8, 385.6 | 59.3, 386.1 | 0.15 % |

- **No odd draw in what ships is a 6500-rpm kind of fault;** the largest costs 0.66 %.
- **But the bake's error is in every draw alike,** so a fault would not show as an odd draw. The shipped maps against
  the formula's phase, held at every speed (turbo four, three-cylinder, boxer): the shipped map beats or matches the
  formula everywhere, except the boxer at 5885 rpm (−1.6 %) and 5072 (−0.7 %).
- Against a lower phase, the shipped turbo four at 3357 rpm (30 deg, 348.5 N·m) gives up about 3 % to 10 deg
  (359.7). The formula sits at 30 there too. So both the shipped map and the formula give up about 3 % at that speed.
- **Not yet known for every build:** the true best phase per speed. A census of held steps (7 phases × each cam
  speed × 14 builds × 3 nudges, about 1.5 h) would give "what each shipped engine gives up, the largest first". Asked.

### 3i. The census: what each shipped phased engine gives up to its cam map, by held steps (the lead's 19:47)

21:37 to 21:59 (`date -u`). 282 runs: the 14 builds with an intake phaser; each run a fresh engine with its cam map set
to one phase at every cell (0 to 60 deg by 10, within the build's range) or the shipped map. Each is stepped through the
map's speeds at full pedal on the stepped dyno, with three air nudges each; the medians are compared.

**A correction, 23:07 (`date -u`): the figures below mix two faults.** N3 found (22:28) that on several shipped builds
cylinders lose whole charges while the intake phase MOVES (the closing stepped over between two samples). The census
compared the shipped map (whose phase moves) with constant phases, so where charges are missed it charged the map
with that loss. The straight-six twin turbo's 4.42 % at 1817 rpm is that, not the map: held constant, the shipped
64.7 deg beats 60. The two "hypersensitive" cells are a dropped charge caught or missed. The turbo four's three cells
are not touched (0 missed); they are C's lobe bug. The shipped rows are to be run again with the shipped phase held
constant, and the twelve restated by kind.

**How each run holds its phase:** through the cam map (spec.ecu.maps.camIn, every cell the one phase), so the ECU's
phaser applies it to the cam as the running engine does, both lobes where the engine has two. Not through a spec
field. **Its direction:** each run is a fresh engine stepped upward through the speeds, so it reads a step's state as
reached from below. A state reached only from above after a long hot hold (C's and VER's turbo four at 1733 rpm) is
not measured.

**How each step is known to have settled.** The stepped dyno holds a turbo's step until the shaft's speed over its last
second is within 0.5 % of its mean (DynoPlan::shaftDrift), with the exhaust's heat settled, and flags a step still
spooling. **No step in the 282 runs was flagged.**

**A correction, 23:39 (`date -u`): the path control was void.** I wrote that a sample stepped in reverse order read the
same torque to 0.00 %, so no reading depends on the path. But tee-dyno sorts its steps (tools/tee-dyno/main.cpp:320),
so "reversed" ran the same order twice. (A first check by `--min-hold 10` was void too: that option is the
predictor's, not the stepped dyno's.)
- Measured since: where the shipped phase sits on a grid phase (37 cells), the same phase stepped from below against a
  fresh engine at that speed alone differs by median 0.23 %, 90th percentile 1.0 %, at most 2.6 % (v10-52 at 5228 rpm).
  The largest are on unboosted engines, so it isn't the turbo shaft. Not traced.
- The three air nudges' spread at a cell: median 0.57 %, 90th 1.16 %, at most 4.8 %.
- **OPEN: a held step's memory.** On engines without a turbo, the stepped dyno's settle (the shaft's drift and the
  exhaust's heat) leaves something slow behind, worth up to 2.6 % of torque. The bake's own points are held steps too.
  Not traced; whose it is, is not yet said.
- **Method, for every probe that leans on a tool's order:** `tee-dyno --steps` sorts the speeds it is given and steps
  upward through them on one engine, each step settled from the one before. A "reverse order" run is the same run.
  The re-run uses one fresh engine per cell and speed.
- So figures near 1 % in the table below are inside the meter's own noise. The census is being run again with every
  cell a fresh engine at its one speed (2304 runs), and the table restated on that one meter.

**The shipped map against the best of the phases, where they differ by at least 2 deg, giving up more than 1 %, the
largest first** (114 cells in all):

| build | speed | shipped | best of 0 to 60 | gives up |
|---|---|---|---|---|
| straight-six-twin-turbo-30 | 1817 rpm | 64.7 deg, 474.2 N·m | 60 deg, 495.1 | 4.42 % |
| turbo-four-20-gdi (first.json's tables) | 3356 | 29.7, 348.9 | 10, 359.9 | 3.16 % |
| turbo-four-20-gdi | 3135 | 33.5, 349.5 | 10, 359.7 | 2.90 % |
| turbo-four-20-gdi | 4144 | 19.0, 359.3 | 0, 367.3 | 2.24 % |
| straight-six-32-high-rev | 1953 | 35.3, 286.6 | 40, 292.7 | 2.13 % |
| v6-35-twin-turbo-pickup | 3696 | 35.2, 601.1 | 30, 612.0 | 1.80 % |
| boxer-four-turbo-unequal | 5885 | 12.7, 344.5 | 20, 349.8 | 1.55 % |
| v12-65 | 4258 | 20.1, 523.9 | 10, 531.2 | 1.40 % |
| straight-six-twin-turbo-30 | 3437 | 35.1, 528.5 | 30, 535.2 | 1.27 % |
| straight-six-32-high-rev | 4828 | 35.0, 308.6 | 50, 312.4 | 1.22 % |
| straight-six-twin-turbo-30 | 2628 | 50.0, 566.1 | 60, 572.9 | 1.21 % |
| straight-six-32-high-rev | 2914 | 35.0, 294.3 | 40, 297.3 | 1.01 % |

- **12 cells give up more than 1 %, 5 more than 2 %, 2 more than 3 %.** The largest is 4.4 %, the straight-six twin
  turbo at 1817 rpm. The default engine (first.json) gives up up to 3.2 %, at 3135 to 4144 rpm, where the cam bake's
  rows were flat (§3h).
- **Lower bounds:** the grid is 10 deg, so a best between grid steps gives up more. Full pedal only; part loads are
  not measured.
- **Not a cam difference:** two cells give up more than 1 % with the shipped phase within 2 deg of the best:
  v6-35-twin-turbo-pickup at 3009 rpm (2.7 %) and flat-plane-v8-45 at 3203 (1.4 %).
  - At the V6's 3009 rpm, setting the next row's 35 deg to 50 moves the step's phase only from 49.7 to 50.0, and its
    speed by 5 rpm, but the torque from 615.6 to 631.1 N·m.
  - That point is hypersensitive by itself (a boost or gate edge, likely). The census can't judge it, and it is said
    here for N2.
- This is the truth the mended cam bake is judged against: on the same runs, its map should give up under 1 % at every
  cell.

### 3j. The census on one meter, restated by kind, and the reference's bound (23:38 to 00:54, `date -u`)

**The meter:** every cell a fresh engine stepped at its one speed (no step before it). That is 2304 runs: the 14 phased
builds, each with the shipped map and with the map set to each phase 0 to 60 by 10, three air nudges. The phase is held
through the cam map (both lobes as the ECU applies it), and the dyno holds each step until the shaft and the exhaust's
heat settle. None was flagged still spooling. A fresh engine at its own speed reads each state from a cold start:
a state reached only from above after a hot hold is not measured.

**The split:** for each cell, three readings:
- the shipped map (its phase moving, as the ECU drives it);
- the shipped phase HELD constant (N3's missed charges are the difference from the first);
- the best grid phase held (the map's choice is the difference from the second).

**The census's own noise on this meter:** the three air nudges' spread at a cell is median 0.25 %, 90th percentile
0.63 %, 95th 0.77 % (at most 8.3 %, at one cell). The stepped meter's was 0.57 / 1.16 %.

**What the shipped maps give up, largest first, more than 1 %, by kind** (114 cells):

| build | speed | shipped | gives up | missed charges | the choice | kind |
|---|---|---|---|---|---|---|
| straight-six-twin-turbo-30 | 1833 rpm | 64.6 deg | 3.91 % | +6.78 % | −2.98 % | a missed charge (held, the shipped phase beats 60) |
| turbo-four-20-gdi | 3355 | 29.8 | 3.42 % | +0.10 | +3.44 | C's lobe (above 3100 rpm, the stage speed) |
| v6-35-twin-turbo-pickup | 3008 | 49.7 | 3.35 % | +3.25 | +0.10 | a missed charge |
| straight-six-twin-turbo-30 | 2623 | 50.1 | 3.04 % | +2.67 | +0.38 | a missed charge |
| turbo-four-20-gdi | 3135 | 33.4 | 3.02 % | +0.03 | +3.09 | C's lobe |
| turbo-four-20-gdi | 4144 | 19.0 | 1.80 % | −0.03 | +1.86 | C's lobe |
| turbo-four-20-gdi | 6498 | 6.0 | 1.64 % | +0.35 | +1.31 | C's lobe |
| four-cam-v8-50 | 6314 | 19.6 | 1.63 % | +1.67 | −0.04 | a missed charge |
| straight-six-32-high-rev | 1959 | 35.2 | 1.53 % | +1.39 | +0.14 | a missed charge |
| straight-six-32-high-rev | 4828 | 35.0 | 1.13 % | −0.00 | +1.14 | a true choice (35 against 50 deg) |

- **Ten cells over 1 %:**
  - 5 missed charges (S1's fault: the closing stepped over while the phase moves);
  - 4 of C's lobe (only the turbo four is two-stage with a phaser);
  - 1 true choice, 1.14 %.
- The rest are under 1 %, inside about 1.3 times the nudges' 95th percentile.
- **The three mends in hand cover nine of the ten:** S1's for the missed charges, C's c-cam-both-lobes for the lobe.
  The tenth is the cam bake's own choice.
- **The reference's bound for the mended cam bake:** at every cell, the mended map, with its phase held, gives up no
  more than **1.0 %** against the best grid phase held, as the median of three air nudges on this meter.
  - The nudges' 95th percentile is 0.77 %, so 1.0 has about 1.3 times that for room.
  - A best between two 10 deg columns can cost a fraction of a per cent with nothing wrong. On the rows measured, the
    torque falls by at most about 1 % over 10 deg near a best, so half a column costs at most about 0.25 %, within the
    room.
  - The bound judges the cam's choice only. Missed charges are S1's to cure and are judged on the held phase.
- The published figures of §3i (the stepped meter) are superseded by this table.

### 3k. K1's ramp, by measure (the lead's 20:58; 00:54 to 01:14, `date -u`)

On C's v6 tree (c-k2-stack-scratch-v6.patch 12b0de06…, with TEE_K2_HOLD=1 TEE_BOOST_ROUNDS=-1 TEE_KNOCK_MOST=16, the
window's form): the knock limit's first stage of first.json on the proof's five rod-nudged copies, four ramps.

| ramp | widest knock cell spread | cells over 1 deg | a copy's wall time |
|---|---|---|---|
| today's (0 to 1 deg of retard) | 4.52 deg | 3 of 64 | 182 s |
| wider (0 to 2 deg) | 4.52 | 3 | 181 s |
| 4 s windows (P_KW=4) | 4.52 | 3 | 184 s |
| started at 0.5 (0.5 to 1 deg) | 4.52 | 4 | 181 s |

- **No ramp brings the knock limit under the 1 deg bound.** The worst cell is the same on all four: 6500 rpm, load 1.90,
  0.00 / 2.3 to 3.1 / 3.79 / 4.52 / 0.5 to 1.0 by copy.
- **Its cause is not the ramp.** The bake's own printout at 6500 rpm, the 91 kPa step:
  - the held load reads 1.90, 1.83, 1.97, 1.90, 1.90: two copies outside the 0.02 atm tolerance;
  - the retard at the held load reads 0.0, 0.7, 2.7, 2.5, 0.4 deg.
  So the hold doesn't land there every time, and where it does, the knock itself varies by 2.7 deg between copies.
  A wider ramp lowers the cell's slope (one copy 3.13 → 2.31) but not the retard's spread.
- **The 4 s windows changed nothing, to the bit.** On C's tree the held point's windows come from its own settings
  (TEE_KNOCK_MOST and the hold's), not from KnockBakeOptions::windowSeconds. So the longer read was not tested here;
  C to say where its window is set.
- **Proposed:** keep today's ramp (no variant buys anything measured). The cure is at 6500 rpm's held point: the hold
  landing within tolerance (C's), and the retard read over windows long enough for its sawtooth there. To be measured
  with C's window setting, on this cell first.

### 3l. The proof on C's v6, with the pickup diesel's points (01:15 to 01:43, `date -u`)

C's c-k2-stack-scratch-v6.patch (12b0de06…) on 2ff77d4c, in the window's form (TEE_K2_HOLD=1 TEE_BOOST_ROUNDS=-1
TEE_KNOCK_MOST=16), with the cam bake moving both lobes. first.json on the proof's five copies, the whole chain, the
bounds as stated before any run:

| bound | v4 stack (19:38) | v6 |
|---|---|---|
| knock cells' spread ≤ 1 deg | 1.35 | **8.80** |
| cam cells' spread ≤ 5 deg | 32.8 | **15.0** |
| the 1796 rpm hold's spread ≤ 1.92 N·m | 0.89 | **5.82** (four copies 390.4 to 391.0, one 385.18) |

**PROOF RED, worse than v4 on the knock and the hold.** The cells:
- **The knock at 1786 rpm, loads 1.90 and 2.18:** one copy (+3e-6) reads 4.01 and 8.80 deg where the four others read
  0. That is the cell the 1796 rpm hold runs on, so the hold's spread returns to 5.8 N·m. One copy's held point there
  knocked (or held a different state, as C's turbo four at 1733 rpm does).
- **The rest of the knock:** 2571 rpm load 1.33 (0.68 to 3.33, K1's ramp and the retard's noise); 6500 rpm load 2.18
  (1.47 on one copy).
- **The cam, with both lobes moved:** the flat-top hop at 2571 to 2772 rpm (45 to 60 deg) remains. 4929 and 6500 rpm
  now read 0 to 10 deg by copy (C's mend made those rows real; their best is at the low end, so a 10 deg spread there
  is the search between near-equal cells). C1's forms are to be measured again on this tree.

**The pickup diesel's knock-bake points on v6** (seven copies; a diesel ships no knock table, so these are the bake's
own readings, judged as points):
- **The top step's crest is still there:** at 2014 rpm the 200 kPa step's load reads 2.75 to 3.13 atm by copy; at 2267,
  2.89 to 2.97. v6's periodic press does not refuse a crest at the diesel's top target.
- **The held steps do not hold the diesel:**
  - at 2014 rpm, the held load 2.54 to 2.58 atm reads 834 to 1037 N·m by copy;
  - at 2267 rpm, 762 to 1036;
  - a lower held load lands 1.51 to 2.13 atm where one load is asked.
  So at one held load the diesel's torque varies by 20 %, and the hold misses its load by up to 0.4 atm. Two states at
  one load (a VGT's?) or a hold that settles early. With C, and N3 (tracing the diesel).
- These are measured, not traced. For C: the turbo four's 1786 rpm copy, and the diesel's held steps.

### 3m. Which of 3l's two failures are the engine's own states (the lead's 01:44; 01:44 to 01:56, `date -u`)

**The pickup diesel: NOT the engine's.** The running engine (tee-render, today's simulator), held on the dyno at
2014 rpm, full pedal, the 160 kPa target with boostAuto, 30 s from a warm start; 20 to 30 s read. Four copies,
including the one the bake read at 834 N·m:
- torque 1033 / 1032 / 1033 / 1032 N·m, manifold 2.58 atm, boost 160.2 kPa on all four;
- one small cycle on all four alike: a 5 kPa swing at 0.70 Hz.
So the engine has one state there, and no 56 to 65 kPa surge cycle. The bake's 762 to 1037 N·m at that load is the
bake's own point reading, not the engine's two states. It stays C's and mine.

**The turbo four's odd copy at 1786 rpm: the engine's two states.** The second spark stage run again on the copy and
on copy 0, printouts kept, at 1786 rpm, full pedal, the 120 kPa target:
- copy +3e-6 reaches 2.18 atm, 384 N·m, 6.8 deg of retard;
- copy 0 reaches only 1.64 atm, 309 N·m, no retard.
The same setting lands on two levels, so that is the starved scroll's upper and lower states (C's and VER's). It goes
with the twin-scroll fault. The running engine from a cold start sits on the lower one (252 N·m at 31 kPa, both
copies' tables alike).

### 3n. The longer read, on C's v6c (01:56 to 02:23, `date -u`)

C's c-k2-stack-scratch-v6c.patch (8ca07f76…): the held block's windows made floors, so a longer value of
KnockBakeOptions::windowSeconds now reaches the held points; and TEE_BOOST_WINDOWS=1, the crest refused. The knock
limit's first stage of first.json on the proof's five copies, with TEE_K2_HOLD=1 TEE_BOOST_ROUNDS=-1 TEE_KNOCK_MOST=16
TEE_BOOST_WINDOWS=1:

| windows | widest knock spread | cells over 1 deg | the 6500 rpm / 1.90 cell, by copy | a copy's wall time |
|---|---|---|---|---|
| 2 s (today) | 3.54 deg | 3 of 64 | 1.79 3.13 2.39 4.52 0.97 | 267 s |
| 4 s | **1.63** | 3 | 3.24 2.92 3.42 4.07 3.63 (spread 1.15) | 388 s |
| 8 s | 1.97 | 2 | 3.58 3.98 3.11 3.38 2.01 | 323 s |

- **The longer read helps but does not reach the 1 deg bound.** 4 s halves the widest spread (3.54 → 1.63) for about
  1.45 times the knock stage's time. 8 s buys no more.
- **The retard varies at one held load, even over 8 s:** at 6500 rpm the 91 kPa step held at 1.90 atm reads 1.6, 2.0,
  1.4 and 0.6 deg on the four copies that land there. That is about ±0.7 deg of the engine's own knock at a settled
  point, and on K1's ramp it becomes about ±1 deg of cell.
- **The hold still misses on some copies:** at 2 s, 1.79 / 1.83 / 1.71 against 1.90; at 4 s, 2.19 / 1.72; at 8 s,
  1.68. That is C's.
- The other cell over 1 deg, at 4143 rpm load 1.62, is K1's ramp with the retard's noise too (1.11 to 1.98 at 4 s).
- **Proposed:** 4 s windows in the real form (the option made the one place for it, as the lead asks). Then the
  knock's own scatter at a settled point sets a floor on how steady a cell can be, about ±0.7 deg of retard at this
  cell. Either the bound is drawn from that scatter (say 1.5 deg), or the cell takes the median of several held reads.
  The lead's to rule.

### 3o. One level or two at 1786 rpm on N2's re-matched turbo four (the lead's 01:55; 02:24 to 02:33, `date -u`)

N2's scratch-t4-rematch.patch (e20bffcf…, content only, not for landing): spec.boost's scrolls "Single scroll",
turbAR 0.45, gateDiameter 0.0223. Its three lines were put on each of the proof's five first.json copies (the cam
stage's output, the second spark stage's input). Then the second spark stage on the same v6 tree and switches as §3m.

| 1786 rpm, full pedal, the 120 kPa target | load | torque | retard |
|---|---|---|---|
| shipped boost, copy 0 | 1.64 atm | 309 N·m | 0.0 deg |
| shipped boost, copy +3e-6 | 2.18 | 384 | 6.8 |
| re-matched, all five copies | 1.26 to 1.27 | 238 to 240 | 0.0 |

- **On the re-matched content the five copies agree: one level.** The odd copy joins the other four.
- So the two levels at 1786 rpm are the starved scroll's, as ruled, and with it fed the knock cell there is one-valued.
- **As N2 says, the level is not the one the engine will ship with:** this first re-match is lazy below 2000 rpm
  (1.27 atm at 1786, against 1.64 on the shipped lower state).
- One thing still moves by copy on this content: the 1.05 atm held step's torque reads 134 to 149 N·m, with no knock,
  so it does not touch a cell. It's the held point's own reading (C's).

### 3p. The idle-speed cell (the lead's 00:34, N3's finding; 02:33 to 02:34, `date -u`)

**Where the bakes' lowest speeds sit:** both bakes start their speed axis at 1000 rpm (KnockBakeOptions::speeds over
the predictor's from and to: "0: 1000 rpm, the redline less 300"). The default engine idles at 750 rpm, the V12 at 900.
So a pull-away from idle reads the 1000 rpm row carried flat below the axis: an extrapolation to a speed no bake
measured.

**Which cells it reads:** at light pedal near idle the manifold is still near the outside pressure, so the cam map's
load axis (0 / 0.75 / 0.95 / 3.0) gives its full-load columns. On first.json the 1000 rpm row is 0 / 0 / 60 / 60 deg,
so the cam asks 60 deg at 750 rpm and 0.15 pedal.

**One held point, by my hand** (first.json on today's simulator, the stepped dyno at 750 rpm):

| pedal | shipped map | the cam at 0 |
|---|---|---|
| 0.15 | phase 60 deg, 73.1 N·m, knock retard 15.0 deg (at its stop), manifold 0.98 atm | 103.5 N·m, no knock, 0.97 atm |
| 0.25 | phase 60 deg, 113.4 N·m, knock retard 12.5 deg | 108.1 N·m, no knock |

- At 0.15 pedal the shipped map makes 29 % less torque and knocks at the stop. That matches N3.
- At 0.25 the cam's 60 deg gives a little more torque (+5 %), but with 12.5 deg of knock retard.
- The knock table there gives 5.8 deg at about 1 atm (the 1000 rpm row), far short of what the 60 deg cam needs at
  750 rpm. Knock control does the rest, at its stop.

**What the map should hold there, and the proposed form:**
- An engine at 750 rpm with its plenum at atmosphere is lugging. A real map parks the cam there, and the measure
  agrees: 0 deg beats 60 at 0.15 pedal, without knock.
- **The bakes' speed axes should start at the build's idle speed, not 1000 rpm.** The cam bake then measures the
  lowest row where a pull-away happens, and chooses on the light pedals that reach atmosphere there, not on full
  pedal alone (at idle speed, full pedal and 0.15 pedal reach the same manifold pressure).
- The knock bake would measure the same row, so the knock limit there is not carried flat from 1000 rpm.
- Cost: one more row of 8 to 10 in each bake, about +10 to 12 % of the bake's time.
- With S1's gap (measure the lower pedals after a clean one), this is the same shape: knock coming back as the pedal
  falls. One rule serves both.
- Not built; for C (the speed axis) and me (the cam's choice at light pedal).

### 3q. The knock at the stop on full boost: the shipped tables are short, by a fault in cams.py's chain (02:36 to 02:41, `date -u`)

**The held point (the lead's 00:34, N3's finding):** the shipped builds at full pedal on the stepped dyno:
- twin-turbo-hot-vee-v8-40 at 2301, 2545, 2559 and 2857 rpm: knock control's retard 14.95 to 14.97 deg, its stop;
- v6-35-twin-turbo-pickup at 2298 to 2848 rpm: 14.88 to 14.99 deg.
At those cells (full boost, 2.0 to 2.2 atm) the shipped tables hold 0.0 deg.

**Which is short: the table.** The knock bake's first stage measured heavy knock there: on the hot vee at 2571 rpm a
retard of 14.9 deg, cell 19.6 (still knocking); on the V6 at 2343 rpm 14.7 deg, cell 18.4. The shipped table comes
from the second stage, and on the second stage those cells are 0.0.

**Why: the fault.** cams.py bakes spark, then cam, then spark again; the spark again bakes on the cam stage's output.
That build carries the first stage's table with knockLimitAuto off. The knock bake measures on the build as given
(Bake.cpp, stepBuildOf: build.save(), table and all), so the second stage read only the retard that table left. That
is 0 where the table covered it, and the second stage wrote it as the table.
- Shown directly: the hot vee's cam-stage build (knockLimitAuto off, 19.6 at 2571 rpm) baked again: retard 0.0 at
  2571 and 3357 rpm full boost, a 0.0 table.
- The running engine on the first stage's table: knock retard 5.1 / 0 / 0 at 2302 / 2546 / 2855 rpm, against 15 at
  the stop on the shipped table.
- The application's own background bake sets knockLimitAuto on before it bakes a stale table (Bake.cpp:2025). It is not
  touched; only cams.py's chain is.

**How far it reaches:** on all 14 phased builds the second stage dropped cells the first had by more than 2 deg. 160
cells in all:
- v6-35-twin-turbo-pickup 30 (the most 18.4 deg); twin-turbo-hot-vee-v8-40 24 (19.6); three-cylinder-10-turbo 20 (13.2);
- turbo-four-20-gdi, the default engine, 18 (14.0); flat-plane-v8-39-twin-turbo 18 (17.9);
  straight-six-twin-turbo-30 16 (13.5);
- v12-65 11 (8.6); four-cam-v8-50 9 (6.9); economy-four-15 5; v6-35-na 3; boxer 2; flat-plane-v8-45 2; the high-rev six
  1; v10-52 1.
Part of a drop could be real (the cam's new phase knocks less), but where the first table covered a cell the second
stage reads 0 by construction, so the table can't be told from the cam there.

**The mend, filed for the steady bake's window:** docs/handoffs/patches/p-cams-spark-again.patch, sha256
c712867c7265a233a6e6be06f3200f9d1097a12477fb89d58785a216a56e85de, on ad07a0a5. Before the spark again, the cam stage's
output has its knock table removed and knockLimitAuto set on.
- Measured on the hot vee: 17.9 / 14.7 deg at 2571 / 3357 rpm full boost (shipped 0.0 / 0.0). The running engine's
  knock retard is 0.9 / 0.0 at 2551 / 2853 rpm, against 15.0 / 15.0 on the shipped table.
- **It moves values on every phased build when baked:** for the steady bake's window, with the owner told first.
  Content tooling (mine), no host change.

### 3r. What the 6500 rpm / 1.90 atm scatter is made of (the lead's 02:24; 02:43 to 02:48, `date -u`)

The lead asked whether the knock's scatter at that cell is WITHIN one engine over time or BETWEEN copies. The three
copies whose 8 s hold landed at 1.90 atm (§3n: the bake read 1.6, 2.0 and 0.6 deg there), each run as the running
engine (tee-render, today's simulator) held on the dyno at 6500 rpm, full pedal, the 91 kPa target, with no knock table
(the first stage's input), for 100 s. Knock control's retard was read every block.

| copy | manifold, 20 to 100 s | 20 successive 4 s windows' mean retard | their sd | their range |
|---|---|---|---|---|
| 0 | 1.927 atm | 3.27 deg | 0.12 | 3.08 to 3.51 |
| +1e-6 | 1.927 | 3.20 | 0.17 | 2.98 to 3.55 |
| −3e-6 | 1.927 | 3.27 | 0.15 | 3.07 to 3.59 |

- **Between copies: sd 0.04 deg.** The engine does not differ under the nudge.
- **Within one copy over time: sd 0.12 to 0.17 deg** over 4 s windows. Small.
- **The engine settles fast:** from a direct start the 4 s windows read 2.5 at 2 to 6 s, then 3.1 to 3.6 from 6 s on, on
  all three copies.
- **So the bake's 0.6 to 2.0 deg is neither the engine's scatter nor its own drift over time.** It is the bake's held
  point reading low by 1.2 to 2.6 deg, by an amount that varies by copy. The point is reached through the hold's search
  (probes at other settings before it), and it reads before the knock comes up to the level the engine settles to.
- **The cure is in the held point's reading, not in the bound or a median:** the point must reach the engine's settled
  knock before its windows count (the knock's own settle, as the shaft's and the heat's). With that, at this cell, the
  copies would agree to about 0.04 deg plus the windows' ±0.15. That is well under the 1 deg bound, so the bound stays
  as stated. C's (the held point) and mine (the read), and it costs seconds at the cells that need it.
- The held step at 1.05 atm reading 134 to 149 N·m by copy, with no knock (§3o), is likely the same kind on the
  torque side: a held point read before it settles. Not run.

### 3s. The proof again, with the chain mended (the lead's 02:43 (1); 03:20 to 03:49, `date -u`)

C's v6c (8ca07f76…) with p-cams-spark-again applied to its cams.py, in the window's form (TEE_K2_HOLD=1
TEE_BOOST_ROUNDS=-1 TEE_KNOCK_MOST=16 TEE_BOOST_WINDOWS=1) and 4 s windows (P_KW=4). first.json on the proof's five
copies, the whole chain, the bounds as before:

| bound | v6 (01:43) | v6c + the chain mend |
|---|---|---|
| knock cells' spread ≤ 1 deg | 8.80 | **8.08** (4 cells) |
| cam cells' spread ≤ 5 deg | 15.0 | **10.0** (2 cells) |
| the 1796 rpm hold's spread ≤ 1.92 N·m | 5.82 | **1.08: GREEN** (384.12 / 384.99 / 384.34 / 384.00 / 383.91) |

- **The hold is green on the window's form for the first time,** and every copy is near the pin (384.2).
- **The knock limit's four cells over 1 deg:**
  - 1000 rpm, load 0.77: one copy 8.08 where four read 0. This is the low-speed many-valued column (K2's kind, §2), at
    the idle-speed edge (§3p).
  - 6500 rpm, load 1.90: one copy 0.05 where four read 3.5 to 3.8. That is the held point reading before the knock
    settles (§3r), on the copy whose hold reads it earliest.
  - 6500 rpm, load 2.18: 6.2 to 7.5 (spread 1.28); 4929 rpm, load 1.90: 0.89 to 2.06 (spread 1.17). The retard's own
    read, which the settled-knock rule (§3r) should close.
- **The cam:** the flat top at 2772 rpm, 45 to 55 deg. No C1 form is in it.
- **Which of tonight's findings the chain fault changed:** the proofs' knock and hold figures, which were baked through
  the chain (this run supersedes them), and the census's shipped-map cells, whose knock tables were short.
  - Not changed: K2's collapsed loads and the 6500 rpm spread. Those were first-stage measures.
  - The diesel isn't phased, so no spark again runs for it.

### 3t. States that take minutes (S1's 01:24; 03:44 to 04:05, `date -u`)

**The straight-six twin turbo at 1833 rpm, held 400 s** (the running engine on the fourth window's tree, full pedal):
- the shipped map (its phase moving, charges missed) climbs slowly: 408 N·m at 37 kPa (4 to 24 s), 479 at 65 (120 s),
  498 at 72 kPa (380 to 400 s);
- the shipped phase held at 64.6 deg: 406 at 33 kPa (4 to 24 s), then 562 N·m at 100 kPa (the gate's setting) from
  about 120 s on.
- **So that cell gives up 11.4 % (498 against 562 N·m), not the census's 3.9 %, and it takes about 2 minutes to
  show.** S1 is right: the census's step there was still climbing.
- The stepped dyno's settle rule (the shaft's drift under 0.5 % over its last second) passes a state that climbs this
  slowly. The census's "no step flagged spooling" does not cover states that take minutes.

**Which other cells take minutes:** the boosted builds' low speeds, the shipped map at full pedal, held 400 s. The
torque at 14 to 24 s against 380 to 400 s:

```
straight-six-twin-turbo-30    2623 rpm, shipped map, full pedal: 14-24 s 555 N m 100 kPa; 380-400 s 560 N m 100 kPa (+0.9 %)
flat-plane-v8-39-twin-turbo   1958 rpm, shipped map, full pedal: 14-24 s 335 N m 11 kPa; 380-400 s 346 N m 14 kPa (+3.4 %)
twin-turbo-hot-vee-v8-40      1786 rpm, shipped map, full pedal: 14-24 s 402 N m 16 kPa; 380-400 s 424 N m 21 kPa (+5.4 %)
twin-turbo-hot-vee-v8-40      2571 rpm, shipped map, full pedal: 14-24 s 678 N m 109 kPa; 380-400 s 690 N m 112 kPa (+1.8 %)
v6-35-twin-turbo-pickup       1673 rpm, shipped map, full pedal: 14-24 s 400 N m 17 kPa; 380-400 s 412 N m 20 kPa (+3.0 %)
v6-35-twin-turbo-pickup       2343 rpm, shipped map, full pedal: 14-24 s 647 N m 101 kPa; 380-400 s 647 N m 100 kPa (+0.0 %)
three-cylinder-10-turbo       1743 rpm, shipped map, full pedal: 14-24 s 103 N m 12 kPa; 380-400 s 105 N m 14 kPa (+1.7 %)
three-cylinder-10-turbo       2486 rpm, shipped map, full pedal: 14-24 s 125 N m 32 kPa; 380-400 s 147 N m 57 kPa (+17.7 %)
turbo-four-20-gdi             1786 rpm, shipped map, full pedal: 14-24 s 249 N m 30 kPa; 380-400 s 385 N m 120 kPa (+54.6 %)
boxer-four-turbo-unequal      1816 rpm, shipped map, full pedal: 14-24 s 180 N m 6 kPa; 380-400 s 182 N m 7 kPa (+0.9 %)
inline-five-turbo-rally       2000 rpm, shipped map, full pedal: 14-24 s 198 N m 10 kPa; 380-400 s 205 N m 12 kPa (+3.6 %)
kei-660-triple-turbo          2500 rpm, shipped map, full pedal: 14-24 s 62 N m 13 kPa; 380-400 s 65 N m 16 kPa (+3.3 %)
```

- **Two large ones:**
  - the turbo four at 1786 rpm, +54.6 % (30 → 120 kPa): from below it reaches the twin scroll's upper state, but only
    after minutes;
  - the three-cylinder at 2486 rpm, +17.7 % (32 → 57 kPa).
- **Smaller climbs:** the hot vee at 1786 rpm +5.4 %; the inline five, flat-plane twin turbo, kei and V6 pickup at low
  speed +3.0 to +3.6 %.
- **Settled within 20 s, within about 2 %:** the six at 2623 rpm, the hot vee at 2571, the V6 at 2343, the
  three-cylinder at 1743, the boxer at 1816.
- **What it means for the census and for every bake:** any point read in its first tens of seconds at these cells reads
  a state the engine leaves in minutes. The census's figures there, and every bake's cells there, are early readings.
  - The settle rule wants a slower test: the boost's (or the shaft's) windows agreeing over a long enough span to see a
    0.1 %-a-second drift. Or these cells need to be known and held for minutes.
  - For C (the predictor's settle), with N2 (the boost model: whether the minutes-long climb is itself right).

### 3u. The cost in a person's terms: the flat-plane 3.9 at 2310 rpm (N3's economy card; 09:15 to 09:22, `date -u`)

**N3's finding** (`n3-economy.md` §3): bake the flat-plane 3.9 three times at 96 kHz, with the rod nudged by a
millionth, and run each table at 2310 rpm, full pedal. It gives 568, 518 and 569 N m. So a person who edits that build
and lets the application bake again has about one chance in three of losing 9 % of its torque there, by nothing they
did. (The hot vee at 2040 rpm: 532 to 551.)

**Which cause it is: C1, the cam's flat top, on a grid too coarse for the spool knee.** It is not K1's 0.5 deg cliff,
and not a point left unsettled.

How this was measured:
- The tree: the guard-mend tree, whose values equal shipped. Its bake with no nudge gives back the shipped tables
  exactly.
- Five bakes of that build: the rod at 0, ±1e-6 and ±3e-6.
- Each table run on `tee-dyno` at 2310 rpm, full pedal. My levels are below N3's (about 455 against 568 N m, with the
  boost at 33 to 37 kPa), but the order is the same.

| tables (knock, cam) | at 2310 rpm | knock retard | intake cam |
|---|---|---|---|
| shipped, shipped (the rod at 0; the −1e-6 and −3e-6 copies take the same cam and read 454.2) | 455.4 N m, boost 35.6 kPa | 0.63 deg | 35.0 deg |
| the +3e-6 copy's both | 438.2 N m (−3.8 %), boost 33.0 | 0 | 30.0 |
| shipped knock, the copy's cam | 436.0 N m (−4.3 %), boost 32.3 | 0 | 30.0 |
| the copy's knock, shipped cam | 459.9 N m (+1.0 %), boost 36.8 | 0 | 35.0 |

- **The cam map decides it.** The copy's knock table is no worse.
- Two copies of the five (+1e-6 and +3e-6) took the lower cam. The +1e-6 copy's is 31.8 deg at 2310, and gives 439.5 N m.
- **The copy's cam map is one grid step lower on four rows:** 30 against 35 deg at 1957, 2914 and 3871 rpm, 25 against
  30 at 4829. The idle row is 15 against 10.
- **At the bake's own grid speeds the two advances are a tie:** 30 deg against 35 is −0.5 % at 1958 rpm, −0.3 % at 2921
  and −0.3 % at 3871 (held 20 s each). So the bake's choice between them is a coin, C1's flat top.
- **Between the grid speeds the choice is worth 4 to 9 %.** 2310 rpm is on the turbo's spool knee: the boost is 14 kPa
  at 1958 and 119 kPa at 2921. There the cam moves the turbine's flow, and with it the boost, and the bake never
  measures there.

**So the first thing the steady bake must cure:** a cam row's advance chosen from a tie at the grid speeds, where the
choice matters between them.
- Either the cam's speeds are where the boost climbs (a row on the knee), or a tie is settled by a rule that does not
  move with the coin: the lower advance, or the shipped one within the tie's band.
- Beside it: K1's cliff (HEAT's air-cooled six, `heat.md` §10), the windows, the settled retard and the idle row.

### 3v. Boosted cells at their spool point: one run reads a boost with two states (30 Dec, 11:10 UTC)

VER-F measured on the tip, in `ver-f.md`, a boost that settles in one of two states at low speed and full load, chosen
by a nudge of a few float steps:
- the 2.0 diesel at 1800 rpm: 183 or 200 kPa, 238.7 to 263.5 N m (9 %);
- the hot vee at its point: 699 to 717 N m (2.5 %).

**What the bake does there:**
- **No stage reads a diesel.** No diesel ships a knock table, and none is phased.
- **Every boosted cell is read by ONE run.** The knock stage reads each speed × pedal cell once, over its windows,
  and writes its retard from that reading. The cam stage reads one torque per advance per speed, from one curve.

**Where the coin sits, the hot vee:** two rod copies (±1e-5) on the window's tree (head f0834ad).
- +1e-5: 30 cells move, none by more than 1 deg.
- −1e-5: 28 cells move. The three that move by more than 1 deg are all at 2571 rpm, on its full-boost cells:

| load | the tree | the −1e-5 copy |
|---|---|---|
| 1.94 atm | 15.3 deg | 18.9 deg |
| 2.23 atm | 17.8 deg | 15.3 deg |
| 1.07 atm | 0.0 deg | 2.4 deg |

- The load axis's top, the most boost measured, moves with them.
- 2571 rpm is the hot vee's spool point at full load: knock control corrects twice there, with a residual of 0.4 deg.
- At every other speed the copies move cells by under 1 deg: the flat tops (C1) and K1's 0.5 deg cliff.

**The same shape, expected:**
- §3u: the flat-plane 3.9 at 2310 rpm, on its spool knee, a cam tie worth 4 to 9 %.
- §3t: the turbo four at 1786 rpm, +55 % between its two states.

**Ruled (the lead, 11:00):**
- The values bake does not wait for this: the shipped tables were read the same way.
- Its commit names the cells that are coins by the rod copies, so that nobody reads a later move there as a patch's
  doing.
- The form for such a cell, read from both sides (spooling up and down) or held until the boost has one value, is
  decided after VER-F's map. If a mend makes the state unique, the form needs no change. If the model truly has two
  branches, this is the card, with its cost in bake time said first. VER-F's candidate: the rotor's `float omega`
  (`boost/shaft.fm:58`) and model 0's spool filter, in double.

### 3w. VER-F's three petrol points, and how long the bake holds a cell (30 Dec, 12:02 UTC)

VER-F's readings (`ver-f.md`, the end of section 63):
- **The turbo four at 1786 rpm, full pedal:** the +55 % is TIME, not a branch. 243 N m at 10 s, creeping, then a jump
  to 381 after 200 to 220 s from below (140 to 160 s from above), and it stays. "The bake must hold until the boost is
  still."
- **The flat-plane 3.9 at 2310 rpm:** two TRUE branches by approach. After 300 s, 425 N m without surge from below, and
  442 in surge from above (4 %).
- **The hot vee at 2571 rpm:** one state, DEEP SURGE from both sides, the flow reversed two fifths of the time. The
  knock reading is taken inside it.

**How long each form holds a cell:**

| form | an ordinary cell | a knock-limited or boost-hunting cell |
|---|---|---|
| today's (in this window's stack) | up to about 3 s of cycles on a boosted build (`maxCycles`, or 3 s of cycles) | the mean of its last two windows of 1 s, held 8 s at most (`knockWindowSeconds` 1, `knockMostSeconds` 8) |
| the steady form, accepted 23 Dec, NOT in this stack (`p-bake-steady-knock.patch`) | the same | every cell with any retard read over two windows of 2 s, held 16 s at most |

- Both forms press the heat settle twice at each point (§3s).
- Neither holds anything near the 200 to 220 s the turbo four needs.

**From which side each form approaches:** each curve runs at one pedal, stepped upward in speed on one engine. A lower
pedal is measured only where the pedal above it still knocked. So every point is approached from BELOW in speed: the
engine arrives spooling up.

**So, at the three:**
- **The turbo four at 1786:** both forms read it at 8 s or 16 s, before the boost is still, so on the creep's low side
  (VER-F's 243 N m at 10 s), not the 381 it reaches after 200 s. Neither form would hold 220 s. To read it settled, a
  boosted cell would need a hold-until-still with no cap, or a cap of some 250 s. At today's rate (324 s for about 44 points,
  some 7.4 s a point, §3b) that is about 34 points' worth of bake time for that one cell.
- **The flat-plane 3.9 at 2310:** both forms come from below, so they read the branch without surge (VER-F's 425), but
  at 8 or 16 s, not settled. The cam tie of §3u sits on the same knee.
- **The hot vee at 2571:** one state, so the side does not matter, but every reading of it is inside deep surge. The
  coin of §3v (its three cells over 1 deg) is a surge cell's knock read over 1 s windows.

**For this window's bake (the lead, 12:00):** today's chain. Its commit names these cells for what they are: the turbo
four's low-speed full-load cells read before the boost is still; the hot vee's at 2571 read inside surge; the
flat-plane 3.9's at 2310 on one of two branches (the branch without surge, approached from below).

## 4. (d) What would move in what ships, and (e) the holds re-made: not yet measurable

Both need the steady bake built: K1, K3 and K4 in the knock bake; C1's second form in the cam bake; K2 by load-held
steps. That is host and sim code, the lead's to place, and C reads it as the host's owner. The one bake that follows
moves every table of every build once, and the owner is told before it goes in (ruling 4d). When it exists:
- the seven copies again through it, for (c) on the whole bake;
- what moves against what ships: cells, the largest, torque at the pinned holds and the power figures;
- the holds pinned on baked values re-made by name. N2's list (p-bake-coin.md §7): EngineTest.cpp:1016 (1796 rpm),
  :891 (1503 rpm, stands today), :742-756 (X-060), :2139 (the economy four's "apart").

What can be said now, measured on the turbo four: with K1 + K3 + K4 the 1796 rpm hold reads 384.85 to 387.44,
around its pin of 384.2. The pin was set near today's shipped draw, which happens to sit where the mended bake lands.

## 5. What is asked

- **The lead, with N2 and C:**
  - K1 + K3 + K4 (scratch, kept at /tmp/claude-0/sp/nzm/scratch-v3.diff with the switches) as the knock bake's patch:
    it removes the coin where the cause is the threshold or the short read, and costs 1.6 times the engine time;
  - K2's load-held steps (§3c): measured on the four columns, cured, needing nothing of the simulator; C to say where
    they sit, and the cost to be cut before a whole bake;
  - whether C1's second form (no search where the band is wide; keep the formula's phase) is wanted, and measured
    next.
- Until then, by ruling 1, no value-moving bake enters a window. The fourth window's bake must show "values moved 0".
