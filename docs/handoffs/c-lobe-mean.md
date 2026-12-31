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
