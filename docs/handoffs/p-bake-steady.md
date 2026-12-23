# P: a steady bake: why each kind of baked cell moves, what would hold it, and how steady that is

23 Dec, 14:21 to 16:05 UTC (`date -u`). Asked by the lead at 14:14 (ruling 4: the mend begins with a page, not code;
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

### K1: remove the threshold (measured: it works where K1 is the cause)

- **Scratch:**
  - the cell a smooth function of the mean retard: `r + 2.0 · smoothstep(r / 1.0)`, 0 at 0;
  - the corrections' residual added the same way;
  - the steps pruned only where the retard is under 0.05.
- **Cost:** about 10 % more time on the turbo four's first stage (67 s against 60 s, the same 44 points).
- **Steadiness, the first stage on the seven copies, base against scratch:**

| build | cells more than 1 deg apart | widest |
|---|---|---|
| three-cylinder-10-turbo | 3 → 0 | 1.39 → 0.75 deg |
| turbo four | 17 → 18 | 3.19 → 2.76 |
| rotary | 21 → 33 | 7.14 → 4.52 |

- On the three-cylinder, K1 is the only cause, and it is cured.
- On the turbo four and the rotary the cells left are K2. One part of the scratch backfired: rounding the axis top to
  0.1 atm turned the turbo four's drift into a 0.1 step on one copy. It is dropped below.
- Still to do in the same change: lower the predictor's window threshold for the bake's points (Predict.h:106,
  knockLimit 0.5) so a marginal point is read over two windows. Not measured.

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

## 4. (d) What would move in what ships, and (e) the holds re-made: not yet measurable

Both need the steady bake built: K1 and C1 in the bake, K2 by load-held steps. That is host and sim code, the lead's to
place. The one bake that follows moves every table of every build once, and the owner is told before it goes in
(ruling 4d). When it exists:
- the seven copies again through it, for (c) on the whole bake;
- what moves against what ships: cells, the largest, torque at the pinned holds and the power figures;
- the holds pinned on baked values re-made by name. N2's list (p-bake-coin.md §7): EngineTest.cpp:1016 (1796 rpm),
  :891 (1503 rpm, stands today), :742-756 (X-060), :2139 (the economy four's "apart").

What can be said now: the 1796 rpm hold sits on a K1 cell. Once K1 is smooth, its reading is set by that cell's
retard, 0.0 to 0.6 deg across copies, which gives a cell of 0 to 1.9 deg. That is near the six copies' about 390 N·m,
not the shipped 385.6. Not measured.

## 5. What is asked

- The lead, with N2: whether K1 (smooth cell; scratch exists) and C1 (weighted centre and keep-the-formula) go ahead
  as a patch for a window, and who builds the load-held steps for K2, which is the dyno's.
- Until then, by ruling 1, no value-moving bake enters a window. The fourth window's bake must show "values moved 0".
