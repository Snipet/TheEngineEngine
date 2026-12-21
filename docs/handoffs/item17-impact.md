# Item 17's impact on the 83 builds it moves (G, 21 Dec; written 18:41 UTC by date -u)

For the lead's ask of 17:17. Item 17 is the exhaust valve's converged flow solve, its bracket mend and the face
law K (g-item17-x060.patch, refreshed on item 15 stage 2 as g-item17-x060-029.patch). It moves every build
with exhaust.model on, by design (exhaust.valveSolve defaults to 1): 83 of 306 build files.

**The table:** docs/handoffs/item17-impact-83.csv (sha256 8a9e43e4703d07fd3295eee0a9727d068c222e7c8af20f2c93b2b2373c861380), one row per build, valveSolve 0 and 1 side by side.

## Method

- One binary, on 694da7ce + the cap (ff215ef7) + item 17 (1d86aeaf), run 17:26 to 17:44 UTC.
- For each build, with exhaust.valveSolve 0 and 1 set through the player and the build API:
  - the predictor's curve at 12 points (peak torque, peak power, the speed of each, knock-limited, limited and
    invalid points);
  - a start, then 4 s of idle (speed, manifold pressure and level over its last second);
  - a 4 s full-load hold on the engine dyno at the build's own peak-power speed (level, knock retard and limiter
    over its last second);
  - restarts (FLAG_FAULT), counted over the whole run.
- Level: the listener's default output (fixed-gain true level), dBFS.
- Identity: the same runs with valveSolve 0 on item 17's tree against the tree without item 17, hashed.
- Stage 2 is a null at 101325 on all 306, so these figures stand on the ruled order.

## Summary

- **Identity:** valveSolve 0 hashes identical to the tree without item 17 on 83 of 83. valveSolve 1 differs on all 83.
- **Medians (1 against 0), with the median size of a move:**

  | measure | median | median size |
  |---|---|---|
  | peak torque | -0.01 % | 0.15 % |
  | peak power | -0.28 % | 0.46 % |
  | idle speed | +0.1 rpm | 0.4 rpm |
  | idle manifold | +1 Pa | 29 Pa |
  | idle level | 0.00 dB | 0.02 dB |
  | level at peak power | -0.03 dB | 0.06 dB |

- **19 of 83 move over 1 %.** The largest:
  - peak power: boxer-four-turbo-unequal +5.38 %, parts/engines/turbo-four-20-gdi +3.23 %, big-bore-70-pushrod-v8
    -2.80 %;
  - peak torque: parts/engines/straight-six-twin-turbo-30 +2.12 %;
  - level at peak power: exhausts/straight-pipes +1.32 dB.
- **Peak speeds:** moves of 600 to 2800 rpm on ten builds are the 12-point grid picking another near-equal point on a
  flat top. The peak itself moves under 0.4 % on those builds.
- **No change of kind:** no stall, no restart, no invalid point. Knock-limited points change by one on four builds.
- **The old solve's own error:** per sample, up to 98 % off the root on chattering samples. Per curve point, a
  predictor spread of 0.4 to 1.5 % under ±0.15 K nudges. The medians sit inside that. The boxer, the turbo four and
  the big-bore V8 sit beyond it: corrections of the passes at the curve's top.

## The cited figures (the lead's question 3)

The [calibration] cases are in the default tier and pass on the stack with item 17 (746/747, host.sim.bakes the
one red). The archetypes held to published figures are the nine with cited peak targets in
content/validation/archetypes (tee-validate; the cited targets are reported, never failed).

They were run on the stack with item 17, as shipped, against the same with valveSolve's default set to 0 in a scratch
copy of sim/. (A content copy that wrote valveSolve 0 into the build files changed nothing at all: the hidden field
is not taken from a build file.) Distance to the cited range, before and after; 0 means inside:

| archetype | figure | cited range | before | after | change |
|---|---|---|---|---|---|
| air-cooled-flat-six-36 | Peak power | 180-195 kW | 220.4 MISS | 219.9 MISS | -0.23 %, distance +25.4 -> +24.9 kW |
| air-cooled-flat-six-36 | Peak torque | 300-320 N m | 367.7 MISS | 366.4 MISS | -0.35 %, distance +47.7 -> +46.4 N m |
| air-cooled-flat-six-36 | Speed at peak power | 5800-6300 rpm | 6555.6 MISS | 6555.6 MISS | +0.00 %, distance +255.9 -> +255.9 rpm |
| air-cooled-flat-six-36 | Speed at peak torque | 4500-5000 rpm | 5404.9 MISS | 5404.9 MISS | +0.00 %, distance +404.9 -> +404.9 rpm |
| big-bore-70-pushrod-v8 | Peak power | 370-385 kW | 407.7 MISS | 399.5 MISS | -2.01 %, distance +22.7 -> +14.5 kW |
| big-bore-70-pushrod-v8 | Peak torque | 630-645 N m | 636.6 pass | 637.1 pass | +0.08 %, distance +0.0 -> +0.0 N m |
| big-bore-70-pushrod-v8 | Speed at peak power | 6200-6400 rpm | 6422.9 MISS | 6422.9 MISS | +0.00 %, distance +22.9 -> +22.9 rpm |
| big-bore-70-pushrod-v8 | Speed at peak torque | 4600-5000 rpm | 5124.2 MISS | 5124.2 MISS | +0.00 %, distance +124.1 -> +124.1 rpm |
| economy-four-15 | Peak power | 80-97 kW | 90.5 pass | 89.9 pass | -0.66 %, distance +0.0 -> +0.0 kW |
| economy-four-15 | Peak torque | 135-156 N m | 147.7 pass | 146.2 pass | -1.02 %, distance +0.0 -> +0.0 N m |
| economy-four-15 | Speed at peak power | 6000-6600 rpm | 6454.4 pass | 6454.4 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| economy-four-15 | Speed at peak torque | 4000-4800 rpm | 5148.0 MISS | 3262.0 MISS | -36.64 %, distance +347.6 -> -738.2 rpm |
| four-cam-v8-50 | Peak power | 300-345 kW | 352.6 MISS | 351.2 MISS | -0.40 %, distance +7.6 -> +6.2 kW |
| four-cam-v8-50 | Peak torque | 520-575 N m | 506.8 MISS | 502.7 MISS | -0.81 %, distance -13.2 -> -17.3 N m |
| four-cam-v8-50 | Speed at peak power | 6500-7200 rpm | 7353.0 MISS | 7353.0 MISS | +0.00 %, distance +152.8 -> +152.8 rpm |
| four-cam-v8-50 | Speed at peak torque | 4200-4800 rpm | 6325.5 MISS | 6325.5 MISS | +0.00 %, distance +1525.0 -> +1525.0 rpm |
| hot-hatch-16-16v | Peak power | 91-103 kW | 107.0 MISS | 107.5 MISS | +0.47 %, distance +4.0 -> +4.5 kW |
| hot-hatch-16-16v | Peak torque | 142-147 N m | 155.0 MISS | 155.1 MISS | +0.06 %, distance +8.0 -> +8.1 N m |
| hot-hatch-16-16v | Speed at peak power | 6600-7200 rpm | 6618.6 pass | 6618.6 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| hot-hatch-16-16v | Speed at peak torque | 5200-6000 rpm | 6327.4 MISS | 6618.6 MISS | +4.60 %, distance +327.5 -> +618.8 rpm |
| rotary-twin-na-side-port | Peak power | 165-190 kW | 203.9 MISS | 204.9 MISS | +0.49 %, distance +13.9 -> +14.9 kW |
| rotary-twin-na-side-port | Peak torque | 205-220 N m | 230.7 MISS | 229.4 MISS | -0.56 %, distance +10.7 -> +9.4 N m |
| rotary-twin-na-side-port | Speed at peak power | 8000-8800 rpm | 8824.5 MISS | 8824.5 MISS | +0.00 %, distance +24.8 -> +24.8 rpm |
| rotary-twin-na-side-port | Speed at peak torque | 5000-6000 rpm | 5314.2 pass | 5314.2 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| turbo-four-20-gdi | Peak power | 158-172 kW | 198.9 MISS | 198.7 MISS | -0.10 %, distance +26.9 -> +26.7 kW |
| turbo-four-20-gdi | Peak torque | 335-370 N m | 391.8 MISS | 393.7 MISS | +0.48 %, distance +21.8 -> +23.7 N m |
| turbo-four-20-gdi | Speed at peak power | 4500-6200 rpm | 6663.5 MISS | 6663.5 MISS | +0.00 %, distance +463.1 -> +463.1 rpm |
| turbo-four-20-gdi | Speed at peak torque | 1500-4400 rpm | 2144.8 pass | 2144.8 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| twin-cam-roadster-18 | Peak power | 95-112 kW | 114.7 MISS | 114.2 MISS | -0.44 %, distance +2.7 -> +2.2 kW |
| twin-cam-roadster-18 | Peak torque | 155-172 N m | 179.0 MISS | 178.8 MISS | -0.11 %, distance +7.0 -> +6.8 N m |
| twin-cam-roadster-18 | Speed at peak power | 6300-7000 rpm | 6563.2 pass | 6563.2 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| twin-cam-roadster-18 | Speed at peak torque | 4500-5500 rpm | 4383.1 MISS | 4383.1 MISS | +0.00 %, distance -116.5 -> -116.5 rpm |
| v6-35-na | Peak power | 195-225 kW | 193.6 MISS | 192.0 MISS | -0.83 %, distance -1.4 -> -3.0 kW |
| v6-35-na | Peak torque | 335-365 N m | 347.3 pass | 348.9 pass | +0.46 %, distance +0.0 -> +0.0 N m |
| v6-35-na | Speed at peak power | 6000-6700 rpm | 6554.6 pass | 6554.6 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| v6-35-na | Speed at peak torque | 4500-5000 rpm | 2777.9 MISS | 2777.9 MISS | +0.00 %, distance -1721.7 -> -1721.7 rpm |

**Pass or miss changes on none of the 36 cited figures.**
- Closer to its cited figure: the big-bore V8's peak power, 22.7 kW over to 14.5 kW over.
- Farther: the four-cam V8's peak torque (13.2 to 17.3 N m under) and the v6 3.5's peak power (1.4 to 3.0 kW under).
- The economy four's and the hot hatch's speed at peak torque move far, on flat tops: missing before, missing after.

## A correction (written 20:05 UTC by date -u), on N1's finding (docs/handoffs/n1-exhaust-bound.md, 858af6e4)

The summary above calls the largest movers "corrections of the passes at the curve's top". For the largest, that is
probably wrong.
- The overshoot is item 17's own: N1's per-sample bound on the exhaust valve moves 79 builds with item 17 in, and 0
  without it. At overlap the converged root, applied in one explicit step over a clearance volume, carries the
  cylinder past the face pressure (a few Pa, 74.5 at most). The passes never reached that root.
- Held by the bound, the unequal-header boxer falls 4.9 % in peak power, against item 17's +5.4 %. So most of that move
  is the overshoot, an artifact of the step.
- Proposed to the lead (20:06): the hold rides with item 17 under its own gate (convE), and this table is re-run with
  it in. Until then the table's large movers are not evidence that the passes were wrong there.
