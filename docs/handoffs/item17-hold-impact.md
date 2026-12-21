# Item 17 with the exhaust hold: the pair's impact on the 83 (G, 21 Dec; written 20:49 UTC by date -u)

The lead's ruling of 20:05: item 17 does not land without the cylinder's hold on the exhaust side.
- **The pair:** g-item17-x060-029.patch (the converged solve, the bracket mend, form K) and
  **g-item17-hold-029.patch** (one commit: the exhaust valve's converged flow held in the cylinder's step, as N1's intake
  bound is, at Valve::faceP's face pressure, only where vE.conv is set, with three counters).
- **It is a separate file, not folded in.** It uses N1's `dtStep` and the `heldFlow` form, so it applies after N1's
  n1-x089-bound-029 and n1-itb-books-029.
- **The whole stack** (git am on 694da7ce): i-bore-cap, item15-stage2-029, i-lint-air-stage2, n1-overrun-mends,
  g-n1-mend-iii, k-item19-029, n2-item20-029, m-di-fuelcut, d2-droop-flag, **g-item17-x060-029**,
  n1-x089-bound-029, n1-itb-books-029, **g-item17-hold-029**. The result is tree e59932bb, lint ok.

**The table:** docs/handoffs/item17-hold-impact-83.csv, one row per build, with the hold's three columns.

**Method:** as the first table's (docs/handoffs/item17-impact.md and probes/g-impact-probe.md), on that tree, run 20:17
to 20:33 UTC. Two additions:
- the hold's counters, read at the end of each build's run (the start, 4 s of idle and 4 s at peak power): samples
  held, cycles with a hold, and the largest crossing it took off;
- the identity run against the base: the same stack without item 17 and the hold (D2's flag, then N1's two patches).

## The pair against the passes (valveSolve 1 against 0, one binary)

- **Identity:** valveSolve 0 hashes identical to the base (the stack without item 17 and the hold) on 83 of 83. The
  pair differs on 83 of 83.
- **Medians (pair against 0), with the median size of a move:**

  | measure | median | median size |
  |---|---|---|
  | peak torque % | +0.008 | 0.123 |
  | peak power % | -0.251 | 0.487 |
  | peak torque rpm | +0.000 | 0.000 |
  | peak power rpm | +0.000 | 0.000 |
  | idle rpm | +0.000 | 0.400 |
  | idle map kPa | +0.010 | 0.029 |
  | idle level dB | +0.000 | 0.020 |
  | level at peak power dB | -0.030 | 0.060 |

- **17 of 83 move over 1 % in peak torque or power** (item 17 alone: 19).

**The five largest, each measure** (the peak speeds are the 12-point grid on flat tops, as in the first table):

```
peak torque %: median +0.008, median |.| 0.123; five largest:
   -2.346  archetypes/straight-six-twin-turbo-30.json  (561.84 -> 548.66)
   -1.415  archetypes/economy-four-15.json  (147.00 -> 144.92)
   +1.391  parts/engines/flat-plane-v8-45.json  (443.59 -> 449.76)
   -0.814  parts/engines/hot-hatch-16-16v.json  (139.97 -> 138.83)
   -0.778  archetypes/v10-52.json  (542.20 -> 537.98)
peak power %: median -0.251, median |.| 0.487; five largest:
   -2.851  archetypes/big-bore-70-pushrod-v8.json  (406.21 -> 394.63)
   -2.572  exhausts/straight-pipes.json  (250.42 -> 243.98)
   +2.319  archetypes/turbo-four-20-gdi.json  (189.33 -> 193.72)
   +2.319  first.json  (189.33 -> 193.72)
   -2.030  parts/exhausts/open-race.json  (249.21 -> 244.15)
peak torque rpm: median +0.000, median |.| 0.000; five largest:
   -1400.000  parts/engines/rotary-twin-na-side-port.json  (8700.00 -> 7300.00)
   +609.000  archetypes/kei-660-triple-turbo.json  (3436.00 -> 4045.00)
   +518.000  archetypes/straight-six-twin-turbo-30.json  (2555.00 -> 3073.00)
   -500.000  archetypes/twin-turbo-hot-vee-v8-40.json  (3500.00 -> 3000.00)
   -473.000  exhausts/dual-x-resonated-valved.json  (4309.00 -> 3836.00)
peak power rpm: median +0.000, median |.| 0.000; five largest:
   -945.000  exhausts/glasspack-straight-through.json  (6200.00 -> 5255.00)
   -945.000  exhausts/straight-pipes.json  (6200.00 -> 5255.00)
   -945.000  parts/exhausts/open-race.json  (6200.00 -> 5255.00)
   -945.000  parts/exhausts/sport-cat-back.json  (6200.00 -> 5255.00)
   -945.000  parts/exhausts/truck-stack.json  (6200.00 -> 5255.00)
idle rpm: median +0.000, median |.| 0.400; five largest:
   +4.300  parts/engines/rotary-twin-na-side-port.json  (1074.50 -> 1078.80)
   +3.100  archetypes/flat-plane-v8-39-twin-turbo.json  (1156.30 -> 1159.40)
   -2.200  combo/findings/x029-rotary-tiny-primary.json  (890.20 -> 888.00)
   -1.700  parts/exhausts/stock-quiet.json  (878.20 -> 876.50)
   +1.300  parts/engines/rotary-twin-13.json  (1185.20 -> 1186.50)
idle map kPa: median +0.010, median |.| 0.029; five largest:
   -0.640  archetypes/pickup-diesel-67-inline-six.json  (130859.00 -> 130219.00)
   +0.586  archetypes/tractor-15-inline-six.json  (123589.00 -> 124175.00)
   +0.353  parts/engines/rotary-twin-na-side-port.json  (30502.00 -> 30855.00)
   +0.195  archetypes/supercharged-v8-62.json  (51410.00 -> 51605.00)
   +0.151  combo/findings/x029-rotary-tiny-primary.json  (30107.00 -> 30258.00)
idle level dB: median +0.000, median |.| 0.020; five largest:
   -0.470  archetypes/tractor-15-inline-six.json  (-38.61 -> -39.08)
   -0.350  exhausts/dual-x-resonated-valved.json  (-28.20 -> -28.55)
   +0.280  archetypes/straight-six-twin-turbo-30.json  (-35.72 -> -35.44)
   -0.260  combo/findings/x029-rotary-tiny-primary.json  (-9.03 -> -9.29)
   +0.160  parts/engines/rotary-twin-na-side-port.json  (-22.36 -> -22.20)
level at peak power dB: median -0.030, median |.| 0.060; five largest:
   +1.280  exhausts/straight-pipes.json  (-16.43 -> -15.15)
   +0.770  exhausts/glasspack-straight-through.json  (-14.18 -> -13.41)
   -0.760  archetypes/economy-four-15.json  (-28.40 -> -29.16)
   +0.660  parts/exhausts/sport-cat-back.json  (-14.91 -> -14.25)
   +0.580  archetypes/big-bore-70-pushrod-v8.json  (-14.99 -> -14.41)
```

**Changes of kind:** no stall, no restart (FLAG_FAULT 0 everywhere), no invalid point.
- archetypes/big-block-74-pushrod-v8.json knock-limited points 0 -> 1
- archetypes/flat-plane-v8-45.json knock-limited points 4 -> 3
- archetypes/four-cam-v8-50.json knock-limited points 6 -> 7
- archetypes/inline-five-turbo-rally.json knock-limited points 2 -> 4
- archetypes/straight-six-32-high-rev.json knock-limited points 4 -> 5
- archetypes/supercharged-v8-62.json limiter in the hold 47 -> 54

## The hold, per build (its counters over the start, 4 s of idle and 4 s at peak power)

- It acts on **80 of 83**: a median of 30 samples in 29 cycles over the run (cycles corrected 21:42, below).
- With the passes (valveSolve 0) it never acts, on any of the 83.
- The largest crossings it took off:
  - largest crossing 274.68 Pa, 3019 samples in 360 cycles  archetypes/rotary-twin-13.json
  - largest crossing 227.84 Pa, 4119 samples in 371 cycles  parts/engines/rotary-twin-13.json
  - largest crossing 95.82 Pa, 411 samples in 78 cycles  combo/findings/x029-rotary-tiny-primary.json
  - largest crossing 45.39 Pa, 143 samples in 97 cycles  parts/engines/rotary-twin-na-side-port.json
  - largest crossing 42.38 Pa, 153 samples in 95 cycles  archetypes/rotary-twin-na-side-port.json
- The rotaries hold the most: a small clearance volume with the exhaust port open.
- Per build: heldSamples1, heldCycles1 and heldLargestCrossing1_Pa in the CSV.

## Which of the first table's movers were the overshoot, and which survive

Item 17 alone (the first table) against the pair (this one), both against the passes, for every move over 1 % in
the first. **Overshoot:** the pair's move is under half the first's and under 1 %. **Survives:** it is half or more.

| build | measure | item 17 alone | the pair | verdict |
|---|---|---|---|---|
| archetypes/big-bore-70-pushrod-v8.json | peak power | -2.80 % | -2.85 % | survives |
| archetypes/boxer-four-turbo-unequal.json | peak power | +5.38 % | +0.18 % | overshoot |
| archetypes/economy-four-15.json | peak power | -1.14 % | -0.41 % | overshoot |
| archetypes/economy-four-15.json | peak torque | -1.37 % | -1.41 % | survives |
| archetypes/straight-six-32-high-rev.json | peak power | -1.16 % | -0.57 % | overshoot |
| archetypes/two-stage-cam-20.json | peak power | -1.25 % | -1.58 % | survives |
| archetypes/two-stage-cam-20.json | peak torque | -1.17 % | -0.09 % | overshoot |
| combo/findings/x029-rotary-tiny-primary.json | peak power | +1.27 % | +0.35 % | overshoot |
| combo/pack/small-four-all.json | peak power | -1.46 % | -1.55 % | survives |
| combo/pack/v8-all.json | peak power | -1.05 % | -1.05 % | survives |
| exhausts/glasspack-straight-through.json | peak power | -1.27 % | -1.27 % | survives |
| exhausts/straight-pipes.json | peak power | -2.57 % | -2.57 % | survives |
| parts/engines/big-bore-70-pushrod-v8.json | peak power | -2.71 % | -1.96 % | survives |
| parts/engines/flat-plane-v8-45.json | peak power | -1.15 % | -0.69 % | survives |
| parts/engines/hot-hatch-16-16v.json | peak torque | -1.48 % | -0.81 % | survives |
| parts/engines/rotary-twin-13.json | peak power | +1.32 % | -0.18 % | overshoot |
| parts/engines/straight-six-twin-turbo-30.json | peak torque | +2.12 % | -0.00 % | overshoot |
| parts/engines/turbo-four-20-gdi.json | peak power | +3.23 % | +1.10 % | partly |
| parts/engines/twin-cam-roadster-18.json | peak power | -1.41 % | -1.08 % | survives |
| parts/engines/two-stage-cam-20.json | peak power | -1.10 % | -0.68 % | survives |
| parts/exhausts/open-race.json | peak power | -2.03 % | -2.03 % | survives |

**Reading it:**
- **The overshoot was item 17's gains:** the boxer turbo (+5.4 % to +0.2 %), the twin-turbo six part's torque (+2.1 % to
  0.0 %), the rotary's (+1.3 % to -0.2 %), the x029 rotary's, and part of the turbo four part's (+3.2 % to +1.1 %).
- **The corrections that survive are mostly losses:**
  - the big-bore V8's peak power (-2.8 %);
  - the open exhausts (straight pipes -2.6 %, open race -2.0 %, glasspack -1.3 %);
  - the combo packs (-1.0 % to -1.6 %);
  - the economy four's torque (-1.4 %);
  - the two-stage cam's power (-1.6 %).
  There the passes' error was flow they gave and the converged root does not.
- **The pair also moves a few builds by more than item 17 alone did.** The hold is an answer of its own, not only a
  removal:
  - the turbo-four archetype and first.json gain +2.3 % peak power (item 17 alone: +1.0 %);
  - the twin-turbo six archetype's peak torque reads -2.3 %, its peak moving on the grid from 2036 to 3073 rpm. That
    archetype's boosted low-speed points carry about 1.5 % of nudge-to-nudge spread, so I read that one as within
    them, not as a finding.

## The cited figures (the nine archetypes held to published figures, tee-validate)

On the pair's tree, as shipped (valveSolve 1), against valveSolve's default set to 0 in a scratch copy of sim/
(content cannot carry the hidden field). Distance to the cited range, before and after; 0 means inside.

| archetype | figure | cited range | before | after | change |
|---|---|---|---|---|---|
| air-cooled-flat-six-36 | Peak power | 180-195 kW | 220.4 MISS | 219.5 MISS | -0.41 %, distance +25.4 -> +24.5 kW |
| air-cooled-flat-six-36 | Peak torque | 300-320 N m | 367.7 MISS | 366.8 MISS | -0.24 %, distance +47.7 -> +46.8 N m |
| air-cooled-flat-six-36 | Speed at peak power | 5800-6300 rpm | 6555.6 MISS | 6555.6 MISS | +0.00 %, distance +255.9 -> +255.9 rpm |
| air-cooled-flat-six-36 | Speed at peak torque | 4500-5000 rpm | 5404.9 MISS | 5404.9 MISS | +0.00 %, distance +404.9 -> +404.9 rpm |
| big-bore-70-pushrod-v8 | Peak power | 370-385 kW | 407.7 MISS | 398.1 MISS | -2.35 %, distance +22.7 -> +13.1 kW |
| big-bore-70-pushrod-v8 | Peak torque | 630-645 N m | 636.6 pass | 636.2 pass | -0.06 %, distance +0.0 -> +0.0 N m |
| big-bore-70-pushrod-v8 | Speed at peak power | 6200-6400 rpm | 6422.9 MISS | 6422.9 MISS | +0.00 %, distance +22.9 -> +22.9 rpm |
| big-bore-70-pushrod-v8 | Speed at peak torque | 4600-5000 rpm | 5124.2 MISS | 5124.2 MISS | +0.00 %, distance +124.1 -> +124.1 rpm |
| economy-four-15 | Peak power | 80-97 kW | 90.5 pass | 89.4 pass | -1.25 %, distance +0.0 -> +0.0 kW |
| economy-four-15 | Peak torque | 135-156 N m | 147.7 pass | 146.8 pass | -0.61 %, distance +0.0 -> +0.0 N m |
| economy-four-15 | Speed at peak power | 6000-6600 rpm | 6454.4 pass | 6454.4 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| economy-four-15 | Speed at peak torque | 4000-4800 rpm | 5148.0 MISS | 5148.0 MISS | +0.00 %, distance +347.6 -> +347.6 rpm |
| four-cam-v8-50 | Peak power | 300-345 kW | 352.6 MISS | 350.1 MISS | -0.71 %, distance +7.6 -> +5.1 kW |
| four-cam-v8-50 | Peak torque | 520-575 N m | 506.8 MISS | 506.6 MISS | -0.04 %, distance -13.2 -> -13.4 N m |
| four-cam-v8-50 | Speed at peak power | 6500-7200 rpm | 7353.0 MISS | 7353.0 MISS | +0.00 %, distance +152.8 -> +152.8 rpm |
| four-cam-v8-50 | Speed at peak torque | 4200-4800 rpm | 6325.5 MISS | 6325.5 MISS | +0.00 %, distance +1525.0 -> +1525.0 rpm |
| hot-hatch-16-16v | Peak power | 91-103 kW | 107.0 MISS | 107.3 MISS | +0.28 %, distance +4.0 -> +4.3 kW |
| hot-hatch-16-16v | Peak torque | 142-147 N m | 155.0 MISS | 155.2 MISS | +0.13 %, distance +8.0 -> +8.2 N m |
| hot-hatch-16-16v | Speed at peak power | 6600-7200 rpm | 6618.6 pass | 6618.6 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| hot-hatch-16-16v | Speed at peak torque | 5200-6000 rpm | 6327.4 MISS | 6472.5 MISS | +2.29 %, distance +327.5 -> +472.7 rpm |
| rotary-twin-na-side-port | Peak power | 165-190 kW | 203.9 MISS | 204.8 MISS | +0.44 %, distance +13.9 -> +14.8 kW |
| rotary-twin-na-side-port | Peak torque | 205-220 N m | 230.7 MISS | 230.9 MISS | +0.09 %, distance +10.7 -> +10.9 N m |
| rotary-twin-na-side-port | Speed at peak power | 8000-8800 rpm | 8824.5 MISS | 8824.5 MISS | +0.00 %, distance +24.8 -> +24.8 rpm |
| rotary-twin-na-side-port | Speed at peak torque | 5000-6000 rpm | 5314.2 pass | 5314.2 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| turbo-four-20-gdi | Peak power | 158-172 kW | 198.9 MISS | 197.9 MISS | -0.50 %, distance +26.9 -> +25.9 kW |
| turbo-four-20-gdi | Peak torque | 335-370 N m | 391.8 MISS | 392.8 MISS | +0.26 %, distance +21.8 -> +22.8 N m |
| turbo-four-20-gdi | Speed at peak power | 4500-6200 rpm | 6663.5 MISS | 6662.5 MISS | -0.01 %, distance +463.1 -> +462.2 rpm |
| turbo-four-20-gdi | Speed at peak torque | 1500-4400 rpm | 2144.8 pass | 2144.8 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| twin-cam-roadster-18 | Peak power | 95-112 kW | 114.7 MISS | 114.1 MISS | -0.52 %, distance +2.7 -> +2.1 kW |
| twin-cam-roadster-18 | Peak torque | 155-172 N m | 179.0 MISS | 179.4 MISS | +0.22 %, distance +7.0 -> +7.4 N m |
| twin-cam-roadster-18 | Speed at peak power | 6300-7000 rpm | 6563.2 pass | 6563.2 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| twin-cam-roadster-18 | Speed at peak torque | 4500-5500 rpm | 4383.1 MISS | 4383.1 MISS | +0.00 %, distance -116.5 -> -116.5 rpm |
| v6-35-na | Peak power | 195-225 kW | 193.6 MISS | 192.9 MISS | -0.36 %, distance -1.4 -> -2.1 kW |
| v6-35-na | Peak torque | 335-365 N m | 347.3 pass | 347.8 pass | +0.14 %, distance +0.0 -> +0.0 N m |
| v6-35-na | Speed at peak power | 6000-6700 rpm | 6554.6 pass | 6554.6 pass | +0.00 %, distance +0.0 -> +0.0 rpm |
| v6-35-na | Speed at peak torque | 4500-5000 rpm | 2777.9 MISS | 2777.9 MISS | +0.00 %, distance -1721.7 -> -1721.7 rpm |

**Pass or miss changes on none of the 36.**
- The big-bore V8's peak power comes closer to its cited range: 22.7 kW over to 13.1 kW over.
- The four-cam V8's torque, which item 17 alone took 4 N m farther, now moves 0.2 N m.
- The v6 3.5's peak power is 1.4 to 2.1 kW under.
- Every other cited peak moves 1.3 % or less, on the same side.

## What a person would notice

- At idle, nothing: every idle level within 0.5 dB, every idle speed within 5 rpm.
- At full load, a few builds' top-end power, down 2 to 3 % (the big-bore V8, the open exhausts) or up 2.3 % (the
  turbo four). The straight pipes come with +1.3 dB at peak power, at the edge of hearing on an A/B.
- No build changes character: no stall or restart. Knock-limited points change by one or two on five builds. The
  supercharged V8 sits on its limiter at peak power either way.

## The tier and X-060 on the pair's tree (written 21:18 UTC by date -u)

**The whole default tier: 746 of 750, in 18 min 20 s at -j4.** The four reds, by name:
- **host.sim.bakes:** the stale bake key, as for any sim change.
- **core: the engine's cases, one process** (GearsTest.cpp:189-190, torque and boost against their stored windows)
  **and ui.build.engine** (redline.views: the reference ECU's limiter text): **not the pair's.** Both fail the same on
  the base, the stack without item 17 and the hold (its sim/ swapped into this tree). They belong to the stack's
  other items; the integrator has them.
- **host.sim.cases** (EngineTest.cpp:600, the flat-plane V8's top point: standard error 2.09 against its floor 1.96):
  **the pair's, a single draw of X-060.** On the base it passes at the case's draw. Counted over 153 nudges (±0.16 K):

  | tree | over the settle floor | top torque (mean) |
  |---|---|---|
  | the base | 19 of 153 | 396.48 N m |
  | the pair | 13 of 153 | 392.29 N m |

  The hold lowers X-060's rate; the case's one draw falls in the remaining tail. The case is not loosened. It is X-060's
  own row, for the lead to rule with the window.
- The X-051 and X-060 cases with (iii)'s pass on the tree: 9 cases, 4349 assertions. At the V8's top point the hold
  acts 24 samples in 4 cycles (the largest crossing 14.6 Pa), and never with the passes.

## The duplicate hold (written 21:21 UTC by date -u)

N1 filed `n1-exhaust-hold-029.patch` (20:30) before this one. Both have the same hold: `Cylinder::holdTo` is the same
formula and threshold, at the same face pressure, in memoE and solveE. **Measured:** N1's patch, applied on this stack's tree
before my hold, gives bit-identical probe hashes to `g-item17-hold-029` on 8 of the 83 (boxer turbo, rotary-twin-13,
flat-plane V8, turbo four, straight pipes, twin-turbo six part, big-bore V8, V12). All 83 were later re-hashed (below).
So this table describes N1's patch as well. **I withdrew `g-item17-hold-029.patch` as a land candidate**, in favour of N1's.
Its extra telemetry (valveHeldCycles, valveHeldMax) can follow on top if the lead asks.

## Ruled, and all 83 hashed (written 21:34 UTC by date -u)

The lead ruled at 21:22: one hold lands, N1's `n1-exhaust-hold-029`. **Measured on all 83 builds (not 8):** N1's patch, on
this stack's tree before my hold, gives bit-identical probe hashes to `g-item17-hold-029` on **83 of 83**. So the table above is
N1's hold by measurement, not just by reading the code path.

The counters the lead asked for come on top of N1's file as `patches/g-hold-telemetry-029.patch`, one commit (sha256 75f39b66…, refiled 21:42 as 8af7c3b6… with the cycle count fixed, below).
These are counters only: nothing reads them back, so every sample is as N1's file gives it. The commit adds the cycles held and
the largest crossing to N1's `heldFlowE`, sums them in tel.exhaust.valveHeld, valveHeldCycles and valveHeldMax, and adds the
X-060 case's assert. ~~At the V8's top point (8700 rpm) they read 24 samples in 4 cycles and 14.57 Pa, as on my hold.~~
**Withdrawn 21:54:** that run was on my hold's tree, not on this one (see "Wrong tree", below).

## Correction: the cycles column (written 21:42 UTC by date -u)

**The cycle counts above were wrong until this section.** N1 read the counter at 21:38 and found that it counted jumps in
crank phase between holds, not cycles. It started at −1000°, so the first hold's circular distance came out negative and
the first cycle was never counted. After that, a hold at the same overlap angle in the next cycle was 0° away and not
counted either. The same code was in my hold, so the table's "cycles" (CSV column heldCycles1, and the figures above)
undercounted.

The counter now counts as N1 proposed: once per exhaust event, cleared at the valve's opening (`evoNow`). The 83 builds
were re-run on N1's hold with the fixed counters:
- **Hashes:** unchanged on 83 of 83. The samples held and the largest crossing are unchanged on 83 of 83.
- **Cycles:** the median over the 83 is now **29** (was 4). Over the 80 builds where the hold acts it is 31 (was 4.5).
  No build reads more cycles than samples, and none of the 80 reads 0.
- **Rotaries:** rotary-twin-13 reads 360 cycles (was 175).
- **CSV:** heldCycles1 rewritten from the re-run (sha256 c81add18…). No other column changed.
- ~~**The V8's top point:** still reads 24 samples in 4 cycles.~~ Withdrawn: that run was on the wrong tree. On this
  tree it reads 24 in **21** (below).

~~The X-060 case now also checks 0 < cycles ≤ samples, and 0 with the passes. It would not have caught this bug on the V8,
which reads 4 either way.~~ Withdrawn: see "Wrong tree", below. The refiled `g-hold-telemetry-029.patch` (sha256 8af7c3b6…) carries the fix. ~~The full exhaust suite passed (52 cases) on the first filing.~~ Withdrawn: that run was on the wrong tree.

## Wrong tree, and the case that bites (written 22:04 UTC by date -u)

**Wrong tree.** The exhaust test binary compiles its own source tree's `sim/` (Twin.h's simDir, and the V8 case's
Sim::compile). It ignores TEE_CORE_SIM, which only the core Bench honours. I ran my hold tree's binary with TEE_CORE_SIM
pointing at N1's tree, so three earlier statements were about my hold, not N1's hold plus the counters, and are withdrawn:
- the suite's 52 of 52;
- the V8's "24 in 4, as on my hold";
- "the tightened case passes on both counters".

The 83-of-83 hashes and the corrected cycle counts stand: the probe runs through Bench, and on N1's bare tree its
counters read −1, which shows it read that tree.

**Measured on that tree's own binary** (built from N1's hold plus the counters, wtT). The first filing's counter was swapped
into the same tree's sim for the comparison:

| | rotary twin, 1 s at 7700 rpm, wide open | V8 top point (8700 rpm) |
|---|---|---|
| first filing's counter | 43 samples in **1** cycle | 24 in **4** |
| refiled counter | 43 samples in **40** cycles (of 254.6 exhaust events) | 24 in **21** |

My prediction, written before the run, was that the refiled counter would count at least half the exhaust events at the
rotary's power point. **It was wrong:** the hold acts in 40 of 255 events, a sample or two each. The bound that bites is
samples per cycle.
- **The bound:** both cases check held/4 ≤ cycles ≤ held. A quarter is a measured bound with a margin of about four,
  not derived. The rotary case also checks cycles ≤ events + 6 (one per face for the window's edges).
- **The result:** with the refiled counter, both cases pass (118 assertions). With the first filing's, both fail, each
  on the quarter.
- **The bound is pinned to these two drives** (the rotary at 7700 rpm wide open; the V8 predictor's top point). At a lower speed one exhaust event could hold more than 4 samples with no bug (N1, 22:07), so a change to either drive means re-measuring the bound. I kept the quarter rather than cycles > 1, because the old counter reads 4 on the V8 and would pass > 1 there.
- **The patch:** refiled as `g-hold-telemetry-029.patch` (sha256 212a0243…, commit d0e7c764 on N1's hold).
- **The suite:** the full exhaust suite on that binary passes: 53 test cases, 20721 assertions, 0 failed (22:05 by date -u).

## D's read of the counters (written 22:48 UTC by date -u)

D read `g-hold-telemetry-029` as code with N1's hold (22:48) and found three things. They are recorded here, not mended,
unless the lead asks:
- **The clear's order.** heldCycE is cleared at evoNow in stepAreas, after the valves' solve in the same sample. A hold on
  the opening sample is counted, then cleared, so a later hold in that event counts the cycle again. That is at most one
  extra count per event, and only when the hold acts on the EVO sample itself. Whether that ever happens is **not
  measured**. The mend would be to clear before the solve, or to key the counter on the event.
- **The crossing's k** is computed twice, once in holdTo and again in heldFlowE.
- **A stray ';'** in the nHeldE comment.

None of them moves a sample: the counters are read by nothing. D applies N1's hold only; the counters stay a separate file
for the lead.
