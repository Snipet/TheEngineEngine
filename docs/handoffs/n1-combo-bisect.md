# The tables' window's combo reds, bisected (31 Dec; the lead's ruling of 05:54)

The soak on 1d41b0ad had 52 combo rows red against "excess over its firing periods". The judge is X's, unchanged
since 24 Dec. The same rows were 0 red on 2ad8e81, so the window's sim or content moved them. This page names which
commits moved which rows.

**Method.** One `tee-tests-combo` was built at 1d41b0ad. The hidden "nightly bound's proof" case is the nightly's own
judge; it was pointed at each point's own `sim/` and `content/`. There are 25 points: 2ad8e81, each of the window's
23 commits that touch sim/ or content/, and 1d41b0ad with its bake. Twelve rows: the eight over 1.25 and four thin
ones. The tool is `probes/n1-combo-bisect/`; the grid is `data/n1-combo-bisect-1d41b0ad.txt`.

**Checks.** At 1d41b0ad the grid reproduces K's soak to the digit on all twelve rows. At 2ad8e81 all twelve are under.
The flat-plane's shift 1-2 window prints over at both ends (3.12 / 2.30, then 3.55 / 2.33), so I follow its shift 2-3.
Whether the nightly holds shift 1-2 as known is passed to X.

## WITHDRAWN AS A NAMING (31 Dec 06:30; the lead's ruling of 06:23)

**No patch is named from this grid.** Every cell is ONE PLAYED DRAW (copy 0, no seed). VER-S's medians over 40 draws
show that draw to be a coin on these rows:
- the small four valve+fuel+ecu: median 2.58 to 2.25, NOT grown, where the played draw went 1.82 to 3.57;
- the V8 tour custom+fuel+ecu: median 2.38 to 2.45, NOT grown, where the played draw went 2.83 to 4.83;
- the flat-plane as built's 2-3: median 1.39 to 2.26, GROWN, so it is real. VER-S traces it by median.
A row is bisected by its median over 20 draws or more, and only once it is shown to have grown.

What the played grid can still say is the SHAPE:
- **Jumping about, coin-like:** rows 2 to 5 (the small four, the V8 tour, the dual-turbo V8, the mild six
  custom+boost+car).
- **One step that stays, worth a median:** rows 6 to 8 (the mild six's three pull triples, at c6c43146 by their
  bound, then at 82d6b6de) and rows 9 to 12 (one step at 82d6b6de).

The table below is kept as the data it is: played draws.

### (data: played draws) The commits that move a row's played excess over bound by more than a tenth

| commit (author) | what it says | rows moved over 0.1 (the change in excess/bound) |
|---|---|---|
| df5fde86 (S1) | each valve event once a cycle | flat-plane +0.20 (excess) |
| 1baca04f (S1) | the cams' maps by averaged speed | flat-plane -0.22 (excess) |
| 1332a0d4 (HEAT) | the coolant takes the engine's own heat | flat-plane +0.31 (excess); small four +0.14 (both); V8 tour -0.24 (BOUND 3.30 to 4.82) |
| db1088b0 (H2) | the idle valve's integral empties at a stand | small four +0.41 (excess 2.71 to 3.79); V8 tour +0.15; mild six custom+boost+car -0.26 (BOUND 2.89 to 4.80) |
| c6c43146 (D) | the car's speed and wheels in double | small four -0.36; dual-turbo V8 -0.29 (BOUND 2.58 to 4.92); the mild six's three pull triples +0.25 each (BOUND 2.53 to 2.09) |
| ab2d2670 (HEAT) | three slow states in double | flat-plane -0.29 (excess); mild six custom+boost+car +0.13 (both) |
| 82d6b6de (HEAT) | the exhaust pipes' walls in double | **eleven of twelve rows up**, +0.12 to +0.52 (excess, with the bounds moving); the flat-plane +0.12 |
| 9a23e953 (G) | a main pipe scatters only as a muffler's inlet | flat-plane +0.22 (excess) |
| 79a6e3fa (H2) | an engine cranks on no less than its last idle valve | V8 tour +0.65 (excess 2.61 to 4.83); dual-turbo V8 +0.51 (excess 2.23 to 3.65) |
| 92f1df3a (D) | a dry clutch holds its engine | flat-plane -0.26 (excess) |
| 1d41b0ad (P) | the calibration baked | **flat-plane +0.87** (excess 1.38 to 3.17) |

**Where each red row's played draw was last made red (not a naming):**
- 82d6b6de: the small four, the mild six's custom+boost+car, its three pull triples and the four thin rows;
- 79a6e3fa: the V8 tour and the dual-turbo V8;
- the bake 1d41b0ad: the flat-plane as built.

**The reading, as a reading.** The rows move both ways at many commits. The commits that change only precision move
them as much as those that change physics: 82d6b6de moves eleven rows up, c6c43146 moves rows by +-0.25 to 0.36, and
ab2d2670 by -0.29. The reference's own five copies spread by about +-30 % (the flat-plane's whole-run copies at
1d41b0ad: 1.17 to 1.78). So the combination row's excess behaves as one draw from that scatter, and a numerically
neutral change redraws it. That is a reading of the grid, not shown by a cut. Whether the judge reds a healthy
engine at this rate is X's T1. Where only the BOUND moved, the reference's copies moved:
- 1332a0d4 on the V8 tour;
- db1088b0 on the mild six's custom+boost+car;
- c6c43146 on the dual-turbo V8 and the three pull triples.

Next, (B): the flat-plane as built at its 2-3 shift, by ear and measure, the window against 2ad8e81.
