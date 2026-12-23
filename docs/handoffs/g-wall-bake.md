# G: why the wall switch moves the bake's held points (the lead's question, 23 Dec 21:36Z)

Card G, 23 Dec 22:11Z. A page before any code; no patch with it. Measured in scratch (wtW and worktrees of the wall switch's
stack), predictions written before each run (`duct/predictions.md` in G's scratch).

## The question

P's rehearsal (`p-kept-tables.md`): the fourth window's stack without `g-wall-switch` is bit-inert in the bake; with it,
8 builds leave their own spread at 15 points. The two largest: `pickup-diesel-67-inline-six` at 2521 rpm, the 200 kPa
step, load 3.33 atm against the copies' 2.98 ± 0.01; `v6-35-twin-turbo-pickup` at 3014 rpm, the 87 kPa step, torque
567.0 against 582.6 ± 2.6. A filter's seed cannot move a steady state; a fade on every switch could, if the wall
toggled at that point all the time (the lead's reading, which I shared). Is that it?

## 1. The wall does not toggle there (a miss of my prediction)

My drive, not the bake's: each build warmed, held on the engine dyno at that speed, full throttle, 6 s settling, 6 s
measured. Two sim trees, each with only a counter added: without the wall switch (`e5412f35`, g-solve-open's tip) and
with it (`08b8b33f`).

| | switches a second | walls on, mean (range) | torque, N m |
|---|---|---|---|
| diesel, 2521 rpm, without / with | 0.0 / 0.0 | 2.000 (2) / 2.000 (2) | 935.70 / 934.74 |
| six, 3014 rpm, without / with | 0.3 / 0.3 | 11.81 (11 to 13) / 11.83 (11 to 13) | 631.08 / 629.45 |

I had predicted over 10 switches a second on both: **missed**. No wall toggles at these points; the means of the walls
on are the same. On this drive the trees differ by 0.1 % and 0.26 %.

## 2. The diesel's cell is two-valued

The knock bake's own drive (`tee-dyno --bake-spark`, the fast dyno's settled points) on the same two trees, and P's
seven copies (`rodLength` 0.192 × (1 + n), n 0, ±1e-6, ±3e-6, ±1e-5) on each. The load at full pedal, 200 kPa:

| rpm | without the wall switch: seven copies | with it: seven copies |
|---|---|---|
| 2014 | 2.94 to 3.00 (sd 0.019) | 2.97 to 2.99 (sd 0.008) |
| 2267 | 3.27 to 3.37 (sd 0.041) | 3.24 to 3.34 (sd 0.041) |
| 2521 | 3.28 to 3.38 (sd 0.036) | 3.31 to 3.37 (sd 0.026) |
| 2774 | **2.97, 2.97, 3.15, 3.20, 3.33, 3.33, 3.33** (sd 0.16) | **2.96, 2.98, 2.99, 3.25, 3.28, 3.31, 3.33** (sd 0.17) |

- At 2774 rpm the copies, a millionth of a rod apart, land on one of two loads some 0.36 atm apart (about 2.97 and
  about 3.33), on both trees alike; the torque goes with the branch (about 1011 against 985 N m).
- At 2521 on my trees every copy is on the high branch, with the wall switch and without: means 3.319 and 3.347, inside
  each other's spread.
- My tree without the wall switch reads 3.32 at 2521, P's WITH figure: my base is not P's (P's (A) carries S1's three and
  `n1-remake-speed`, mine does not). On P's tree the seven copies sat on the low branch at 2521 (2.98 ± 0.01), and with
  the wall switch the bake landed on the high one (3.33).

**Corrected (N3, 23 Dec 22:20Z): not two settled states.** N3's five-minute holds from below and above, on the
unmodified simulator, find one level (200.0 kPa, 1020.7 N m at 2521 rpm). The "high" load is the boost's overshoot,
accepted by the predictor at its crest (the point stops at 1.4 to 2.2 s, before the hunting test): a coin in the
point's own stop. The split I measured stands (both trees alike); my reading of it as two states went one step too far.
What follows is kept as it was written.

**So, by my reading (shown on my trees, not on P's), the diesel's 2521 is a branch flip, not a shift.** The cell has two settled states for the same speed and target;
seven copies that happen to share a branch give a σ of 0.01, and any change that nudges the run (the wall switch among
them; on my trees, the difference of base) can land it on the other. The fade and the seed do not move a steady state
there; they move which state the settled point finds.

## 3. The twin-turbo V6 pickup at 3014 rpm, and the turbo four at 2571 rpm

The same seven copies, the bake's own drive, both trees (predicted before the runs: the copies' spread wider than P's,
the two trees' means inside it; both held).

| point | without the wall switch | with it |
|---|---|---|
| V6, 3014 rpm, the 87 kPa step: torque, N m | 585 to 595 (mean 588.9, sd 3.9) | 582 to 598 (mean 587.9, sd 5.3) |
| four, 2571 rpm, pedal 0.25: mean retard, deg | 3.6 to 3.8 (mean 3.71, sd 0.09) | 3.6 to 3.8 (mean 3.69, sd 0.09) |

- **The V6 (the lead's one line):** yes, a bit-level change moves it. A millionth of a rod moves its torque by up to
  ±5 N m on either tree, twice P's 2.6; the wall switch moves the mean by -1.0, inside that. No copy on my trees comes
  near P's 567. P's census (22:00Z) finds the same point hypersensitive with no mend in.
- **The four:** the wall switch moves nothing there on my trees. But my trees read 3.7 deg where P's read 1.11: my base
  is far from P's at this cell, so this run says nothing about P's 1.11 to 1.30. It wants P's tree.

## What this says about the lead's question

- A toggling wall and a fade on every switch: not what happens at these points (0 and 0.3 switches a second, on both
  trees). The threshold-and-blend question stands on its own merits (a threshold is a coin) but is not what moved P's
  points.
- What moved the diesel's: the bake's measure meeting a two-valued cell. That is not the wall switch's to mend, and it
  is a hole in the kept-table measure: a σ from seven copies on one branch cannot see the other. The V6's point is of
  the same kind (a bit-level change moves it as far as the wall switch does, or further).
- **Not shown, and wanting P's tree:** that the diesel's 2521 cell splits on P's tree as it does at 2774 on mine; and
  what moves the four's retard there. My base differs from P's (it lacks S1's three and `n1-remake-speed`), and it
  reads differently at both cells, which is itself the sign that these cells move with any change of the simulator.
- Not known: what makes the cell two-valued (the boost target held at two loads: the gate or the vanes, by the figures
  boost's; not traced here).
