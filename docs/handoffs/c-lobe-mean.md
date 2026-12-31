# The second lobe's case reads nine speeds, and bounds each check's mean by its own spread (C, 31 Dec): `patches/c-lobe-mean-v2.patch`

**Filed (v2, the lead's correction of 06:35):** `patches/c-lobe-mean-v2.patch`, the file sha256 4ba5ff744540311d3166181be1be9cf21183d871dcd7023caac5f49d00955d5e, ONE commit
**54de66c9** over **1d41b0ad**, tests only. v1 (`c-lobe-mean.patch`, 537a765b, 0d5c9c51) is superseded: its 1.0 % rested
on a spread the measure as filed does not have.
- **The control's bound is 0.5 %**, by the lead's rule written before the count: five times the spread of the nine's
  mean from one simulator to the next, rounded up to a tenth, not under 0.5 % nor over 1.0 %.
- **Why the in-run se (0.03 %) was not the number:** the nine points of one curve are approached each from the one
  before, so they move together. HEAT's nine were one-point curves, each approached afresh: sd 0.40 %. The scatter
  inside one run is not the scatter between simulators, and a bound must clear the second.
- **The second, measured** (the same test binary, the control's logic in a scratch case, TEE_SIM_DIR and
  TEE_CONTENT_DIR at each tree's own sim/ and content/):

  | Simulator | Nine-speed mean |
  |---|---|
  | 2ad8e81 (df5fde86 reads the same) | -0.021 % |
  | 1baca04f | -0.099 % |
  | 1332a0d4 (5656130f reads the same) | +0.002 % |
  | c6c43146 | -0.007 % |
  | 1d41b0ad (82d6b6de and 79a6e3fa read the same) | +0.042 % |
  | heat-same-engine's form A | -0.035 % |

  Six that differ: spread (sd) 0.047 %, five times 0.23 %, rounded up 0.3 %, so the floor: **0.5 %**. Both trees clear
  it widely: +0.04 % and -0.04 %. The tier was not run again for the one number (the lead's word); the case is green on
  1d41b0ad (43 assertions), and lint ok.
- The phaser check as filed in v1 (0.77 %).

---

# The second lobe's case reads nine speeds, and bounds each check's mean by its own spread (C, 31 Dec): `patches/c-lobe-mean.patch`

**Filed:** `patches/c-lobe-mean.patch`, the file sha256 537a765bd8bebc195e8532a8acf77ba5aecba9183d474edaa341985173c9f53b, ONE commit **0d5c9c51** over **1d41b0ad** (tests only:
`tests/host/EngineTest.cpp`, the case "the cam bake moves both intake lobes: above a two-stage cam's stage speed ...").
It gates HEAT's form A (heat-same-engine) and lands with or before it. Its reader is VER-S, with HEAT's.
- Its tier, run alone: passed 1104, failed 0, skipped 0 of 1104 (1457 s with the build). Lint ok.

## Why (HEAT, 31 Dec; the lead's ruling, 05:54)

The case's control ("the first lobe moved alone changes nothing", within 0.5 % at one point, 4500 rpm) was one reading
of a short knock-limited point. HEAT's nine speeds 0.4 % apart: on today's code mean +0.02 %, sd 0.40, and 2 of 9 over
0.5 % alone; with form A mean +0.12 %, sd 0.61, 3 of 9 over, and 4500 itself -1.26 %. One point is a coin.

## What it holds now

- **What the case is for:** c-cam-both-lobes (the bake moves a two-stage cam's second lobe with the first). The row
  check is red on that fault. The control holds its premise: above the stage, the first lobe alone changes nothing.
- **Each check reads nine speeds 0.4 % apart about 4500 rpm**, all above the stage (a REQUIRE), and bounds the MEAN of
  its difference. A mean's bound is five standard errors of the noisier tree: form A's sd 0.61 %, se 0.20, gives 1.0 %.
  Each check prints its mean and its standard error.
  - The control: mean within **1.0 %** (EngineTest.cpp:670).
  - The bake's two cells at the nine; the row check at 4500 as before (40 degrees under 95 % of 0).
  - The phaser check: the mean of the bake's 40 degree cells against the engine held at 40, within P's meter
    **0.77 %** (:713). Its own five standard errors are narrower (0.16 % and 0.26 %), so the bound stays.

| Tree | Control: mean (se) | Phaser check: mean (se) |
|---|---|---|
| 1d41b0ad | +0.04 % (0.03) | +0.01 % (0.03) |
| heat-same-engine's (form A over 1d41b0ad + c-after-first-v2) | -0.04 % (0.03) | -0.11 % (0.05) |

- **The break:** the control's nine about 2500 rpm (below the stage, the first lobe the cam in use): **+18.3 %**, red,
  on 1d41b0ad and on heat-same-engine's tree.
- The case: 13 s before, 25 s now.

An admission, for the record: my first count (on the 0.5 % form) came before the bound was written; the bound above is
set from HEAT's nine and the measure's own spread, by the lead's rule, not from my runs.
