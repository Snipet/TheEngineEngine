# The tables' window's long run, read row by row: run 52887013483 on 1d41b0ad (the steward)

Written 31 Dec 2026, about 05:53 UTC by date -u, and corrected at about 05:57 UTC. A document only: one source for every reader in place of the log.

**Source:** the log of job 163729602450, linux-x64-soak of run 52887013483, on 1d41b0ad28572d97e9e5eff10f023a7a3cf09ac9, read with `gh api repos/snipet/theengineengine/actions/jobs/163729602450/logs`. All the figures here come from that log, and the tables were made from it by script. Nothing was run again, here or on GitHub.

## The run

- The job ran from 02:32:20 to 05:45:24 UTC, 3 h 13 min of its 350.
- Test step (`ctest --preset nightly`): 23 of 270 failed, every one Failed and none a Timeout. Of the 247 that did not fail, 233 passed and 14 were Skipped: the entries of `combo.switch 11` to `combo.switch 14` (#271 to #284). ctest counts Skipped among "tests passed". The last green long run skipped the same 14. Total Test time (real) 11040.42 s.
- The window's nightly step (`shell.(window|probe).` with label nightly, the application's tree): 8 of 9. `shell.window.edits` failed.
- The warnings step printed no warning line.
- `ui.build.reverse` passed in 300.13 s. `host.sim.nightly` passed in 1500.65 s.
- No `ref.null` entry is in the night, and no "syntax error" appears in the log. This is not HEAT's race (Ref.h:134).
- The last long run before it, 163249880094 on 2ad8e81af (30 Dec), was green.
- By the lead's ruling, main does not move: it stays b8aa4a4a.

## What the 23 are

- 21 combo entries, all in tee-tests-combo. In them, 2002 combo rows were printed: 53 FAILED, 46 "ok (known findings only)", 1903 ok.
  - 52 of the 53 fail on the click's excess over its firing periods, over its bound (Report.cpp:157).
  - 1 fails on dc: `engine.custom+valve.model+car.model` / turbo-v8-dual / tour, 0.0052 against 0.005.
  - Of the 52, the excess over its bound is a ratio of 1.004 at the least, 1.09 at the median and 1.54 at the most. 24 are over 1.10, 8 over 1.25. The most is the shipped flat-plane V8 as built, on the pull, at shift 2-3: 3.17 against 2.06.
  - The judge is the combos' own, in the tree since 23 to 24 Dec, and NOT new in this window. By git, `tests/sim/combo` is the same to the byte at 2ad8e81af, the last long run (251 of 251, green), and at 1d41b0ad. In `tests/support`, only Ref.h changed: 165 lines added, HEAT's mended reference.
  - So the same rows under the same judge were 0 red on the simulator before the window and are 52 red on it. The window's simulator or its bake moved them. Which of the two is not yet measured.
  - (The lead's correction, 05:54: an earlier line of the lead's had named it N1's and new.)
  - It goes to N1 and X, with thresholds written first.
- `ui.build.overprint.near.pictures`, `ui.frame.text.over.1.pictures` and `shell.window.edits` are the application's tests meeting the window's figures. They go to IE-C.
- Tonight's scheduled night will skip, not run a second reading. Main's build.yml counts a red long run as had, and the tip's ten trees are 1d41b0ad's.

### The 23 failed entries

| # | Entry | Time (s) |
|---:|---|---:|
| 243 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 10 of 16` | 817.42 |
| 244 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 11 of 16` | 829.33 |
| 242 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 1 of 16` | 979.33 |
| 245 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 12 of 16` | 859.09 |
| 246 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 13 of 16` | 852.54 |
| 247 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 14 of 16` | 843.36 |
| 248 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 15 of 16` | 851.69 |
| 249 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 16 of 16` | 839.88 |
| 251 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 3 of 16` | 924.15 |
| 250 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 2 of 16` | 955.13 |
| 252 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 4 of 16` | 877.53 |
| 253 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 5 of 16` | 902.07 |
| 254 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 6 of 16` | 818.95 |
| 255 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 7 of 16` | 834.94 |
| 256 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 8 of 16` | 816.34 |
| 258 | `combo.shipped builds on the pull: the kei 660 then the three-cylinder 1.0 then the boxer four then the flat-plane V8` | 134.79 |
| 269 | `combo.switch 10 flipped on and off while the turbo six pulls in gear` | 39.56 |
| 257 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 9 of 16` | 811.17 |
| 292 | `combo.switch 3 with each switch after it` | 94.04 |
| 303 | `combo.switch 6 flipped on and off while the turbo six pulls in gear` | 39.38 |
| 322 | `combo.targets: the fuel-cut and spark-cut limiters against a wheel that spins up in first on a wet road` | 48.68 |
| 1152 | `ui.build.overprint.near.pictures` | 64.63 |
| 1155 | `ui.frame.text.over.1.pictures` | 201.47 |

### The 53 FAILED combo rows

Ratio = the excess over its bound. The reason is the Report.cpp:157 message, verbatim apart from line joins.

| Entry | Switches | Archetype | Scenario | dc | Excess | Bound | Ratio | Reason |
|---:|---|---|---|---:|---:|---:|---:|---|
| 243 | `valve.model+intake.model+boost.model` | turbo-six | pull | 0.0005 | 2.64 | 2.26 | 1.168 | valve.model+intake.model+boost.model / turbo-six / pull: click: shift 2-3: largest step 8.3 times the local level at 8.776 s (bound 30.4; the reference's 15.2); excess over its firing periods 2.64 (bound 2.26, by event, which decides) |
| 243 | `valve.model+intake.model+boost.model` | turbo-six-mild | pull | 0.0021 | 2.86 | 2.63 | 1.087 | valve.model+intake.model+boost.model / turbo-six-mild / pull: click: shift 2-3: largest step 8.4 times the local level at 8.556 s (bound 36.7; the reference's 18.4); excess over its firing periods 2.86 (bound 2.63, by event, which decides) |
| 243 | `engine.custom+valve.model+car.model` | turbo-v8-dual | tour | 0.0052 | 2.48 | 2.72 | 0.912 | engine.custom+valve.model+car.model / turbo-v8-dual / tour: dc: the running stretch's mean is 0.0052 of full scale (bound 0.005) |
| 243 | `valve.model+fuel.model+car.model` | turbo-v8-dual | pull | 0.0046 | 3.37 | 3.14 | 1.073 | valve.model+fuel.model+car.model / turbo-v8-dual / pull: click: limiter: largest step 12.4 times the local level at 7.934 s (bound 27.7; the reference's 13.9); excess over its firing periods 3.37 (bound 3.14, by event, which decides) |
| 244 | `engine.custom+engine.wallHeat+exhaust.model` | turbo-v8-dual | pull | 0.0005 | 2.52 | 2.42 | 1.041 | engine.custom+engine.wallHeat+exhaust.model / turbo-v8-dual / pull: click: lift: largest step 11.1 times the local level at 10.557 s (bound 27.7; the reference's 13.9); excess over its firing periods 2.52 (bound 2.42, by event, which decides) |
| 244 | `fuel.model+car.model+voices.model` | turbo-six-mild | pull | 0.0013 | 2.83 | 2.65 | 1.068 | fuel.model+car.model+voices.model / turbo-six-mild / pull: click: the rest: largest step 16.3 times the local level at 4.345 s (bound 36.7; the reference's 18.4); excess over its firing periods 2.83 (bound 2.65, by event, which decides) |
| 242 | `valve.model+exhaust.model+fuel.model` | large-diesel | pull | 0.0008 | 2.40 | 2.31 | 1.039 | valve.model+exhaust.model+fuel.model / large-diesel / pull: click: shift 2-3: largest step 10.2 times the local level at 8.806 s (bound 16.7; the reference's 8.4); excess over its firing periods 2.40 (bound 2.31, by event, which decides) |
| 242 | `valve.model+boost.model+car.model` | turbo-six-mild | pull | 0.0027 | 2.76 | 2.63 | 1.049 | valve.model+boost.model+car.model / turbo-six-mild / pull: click: shift 2-3: largest step 7.7 times the local level at 8.658 s (bound 36.7; the reference's 18.4); excess over its firing periods 2.76 (bound 2.63, by event, which decides) |
| 242 | `valve.model+boost.model+voices.model` | turbo-six-mild | tour | 0.0009 | 3.09 | 3.05 | 1.013 | valve.model+boost.model+voices.model / turbo-six-mild / tour: click: cut: largest step 9.7 times the local level at 9.768 s (bound 23.7; the reference's 11.9); excess over its firing periods 3.09 (bound 3.05, by event, which decides) |
| 245 | `engine.wallHeat+boost.model+fuel.model` | large-diesel | pull | 0.0014 | 2.32 | 2.31 | 1.004 | engine.wallHeat+boost.model+fuel.model / large-diesel / pull: click: shift 2-3: largest step 9.0 times the local level at 8.587 s (bound 16.7; the reference's 8.4); excess over its firing periods 2.32 (bound 2.31, by event, which decides) |
| 245 | `engine.wallHeat+boost.model+fuel.model` | turbo-six-mild | pull | 0.0029 | 3.35 | 2.63 | 1.274 | engine.wallHeat+boost.model+fuel.model / turbo-six-mild / pull: click: shift 2-3: largest step 10.5 times the local level at 8.790 s (bound 36.7; the reference's 18.4); excess over its firing periods 3.35 (bound 2.63, by event, which decides) |
| 245 | `engine.custom+intake.model+voices.model` | turbo-six | tour | 0.0005 | 2.92 | 2.63 | 1.110 | engine.custom+intake.model+voices.model / turbo-six / tour: click: the rest: largest step 15.7 times the local level at 4.803 s (bound 23.2; the reference's 11.6); excess over its firing periods 2.92 (bound 2.63, by event, which decides) |
| 245 | `boost.model+fuel.model+voices.model` | large-diesel | pull | 0.0014 | 2.40 | 2.31 | 1.039 | boost.model+fuel.model+voices.model / large-diesel / pull: click: shift 2-3: largest step 9.2 times the local level at 8.587 s (bound 16.7; the reference's 8.4); excess over its firing periods 2.40 (bound 2.31, by event, which decides) |
| 245 | `boost.model+fuel.model+voices.model` | turbo-six-mild | pull | 0.0029 | 3.34 | 2.63 | 1.270 | boost.model+fuel.model+voices.model / turbo-six-mild / pull: click: shift 2-3: largest step 10.5 times the local level at 8.790 s (bound 36.7; the reference's 18.4); excess over its firing periods 3.34 (bound 2.63, by event, which decides) |
| 246 | `engine.wallHeat+intake.model+car.model` | small-four | tour | 0.0002 | 2.39 | 2.29 | 1.044 | engine.wallHeat+intake.model+car.model / small-four / tour: click: the rest: largest step 10.2 times the local level at 4.873 s (bound 27.2; the reference's 13.6); excess over its firing periods 2.39 (bound 2.29, by event, which decides) |
| 246 | `exhaust.model+fuel.model+car.model` | turbo-v8-dual | pull | 0.0033 | 3.21 | 3.14 | 1.022 | exhaust.model+fuel.model+car.model / turbo-v8-dual / pull: click: limiter: largest step 13.9 times the local level at 7.452 s (bound 27.7; the reference's 13.9); excess over its firing periods 3.17 (bound 3.14, by event, which decides) |
| 246 | `valve.model+boost.model+sound.model` | turbo-six-mild | tour | 0.0001 | 3.40 | 3.05 | 1.115 | valve.model+boost.model+sound.model / turbo-six-mild / tour: click: cut: largest step 10.4 times the local level at 9.772 s (bound 23.7; the reference's 11.9); excess over its firing periods 3.40 (bound 3.05, by event, which decides) |
| 246 | `exhaust.model+fuel.model+voices.model` | v8 | pull | 0.0017 | 3.07 | 3.01 | 1.020 | exhaust.model+fuel.model+voices.model / v8 / pull: click: shift 1-2: largest step 13.1 times the local level at 6.496 s (bound 19.1; the reference's 9.5); excess over its firing periods 3.07 (bound 3.01, by event, which decides) |
| 247 | `engine.custom+intake.model+exhaust.model` | turbo-v8-dual | pull | 0.0002 | 2.80 | 2.42 | 1.157 | engine.custom+intake.model+exhaust.model / turbo-v8-dual / pull: click: lift: largest step 11.6 times the local level at 10.558 s (bound 27.7; the reference's 13.9); excess over its firing periods 2.80 (bound 2.42, by event, which decides) |
| 248 | `engine.custom+boost.model+car.model` | turbo-six-mild | tour | 0.0007 | 3.69 | 2.86 | 1.290 | engine.custom+boost.model+car.model / turbo-six-mild / tour: click: lift: largest step 10.2 times the local level at 9.723 s (bound 23.7; the reference's 11.9); excess over its firing periods 3.69 (bound 2.86, by time, raised by the reference's highest copy, which decides) |
| 249 | `engine.wallHeat+exhaust.model+fuel.model` | v8 | pull | 0.0017 | 3.07 | 3.01 | 1.020 | engine.wallHeat+exhaust.model+fuel.model / v8 / pull: click: shift 1-2: largest step 13.1 times the local level at 6.496 s (bound 19.1; the reference's 9.5); excess over its firing periods 3.07 (bound 3.01, by event, which decides) |
| 249 | `valve.model+ecu.model+car.model` | turbo-v8-dual | pull | 0.0036 | 3.17 | 3.14 | 1.010 | valve.model+ecu.model+car.model / turbo-v8-dual / pull: click: limiter: largest step 12.3 times the local level at 5.781 s (bound 27.7; the reference's 13.9); excess over its firing periods 3.17 (bound 3.14, by event, which decides) |
| 249 | `engine.wallHeat+boost.model+voices.model` | v8 | pull | 0.0017 | 3.39 | 3.01 | 1.126 | engine.wallHeat+boost.model+voices.model / v8 / pull: click: shift 1-2: largest step 12.8 times the local level at 6.838 s (bound 19.1; the reference's 9.5); excess over its firing periods 3.39 (bound 3.01, by event, which decides) |
| 251 | `valve.model+boost.model+exhaust.model` | turbo-six-mild | tour | 0.0009 | 3.09 | 3.05 | 1.013 | valve.model+boost.model+exhaust.model / turbo-six-mild / tour: click: cut: largest step 9.7 times the local level at 9.768 s (bound 23.7; the reference's 11.9); excess over its firing periods 3.09 (bound 3.05, by event, which decides) |
| 251 | `boost.model+exhaust.model+fuel.model` | large-diesel | pull | 0.0014 | 2.32 | 2.31 | 1.004 | boost.model+exhaust.model+fuel.model / large-diesel / pull: click: shift 2-3: largest step 9.0 times the local level at 8.587 s (bound 16.7; the reference's 8.4); excess over its firing periods 2.32 (bound 2.31, by event, which decides) |
| 251 | `boost.model+exhaust.model+fuel.model` | turbo-six-mild | pull | 0.0029 | 3.35 | 2.63 | 1.274 | boost.model+exhaust.model+fuel.model / turbo-six-mild / pull: click: shift 2-3: largest step 10.5 times the local level at 8.790 s (bound 36.7; the reference's 18.4); excess over its firing periods 3.35 (bound 2.63, by event, which decides) |
| 251 | `engine.custom+fuel.model+ecu.model` | v8 | tour | 0.0011 | 4.83 | 3.44 | 1.404 | engine.custom+fuel.model+ecu.model / v8 / tour: click: cut: largest step 22.4 times the local level at 9.452 s (bound 25.4; the reference's 12.7); excess over its firing periods 4.83 (bound 3.44, by event, which decides) |
| 251 | `fuel.model+sound.model+voices.model` | small-four | tour | 0.0001 | 2.58 | 2.29 | 1.127 | fuel.model+sound.model+voices.model / small-four / tour: click: the rest: largest step 12.7 times the local level at 4.056 s (bound 27.2; the reference's 13.6); excess over its firing periods 2.58 (bound 2.29, by event, which decides) |
| 250 | `engine.wallHeat+boost.model+exhaust.model` | v8 | pull | 0.0017 | 3.38 | 3.01 | 1.123 | engine.wallHeat+boost.model+exhaust.model / v8 / pull: click: shift 1-2: largest step 12.8 times the local level at 6.838 s (bound 19.1; the reference's 9.5); excess over its firing periods 3.38 (bound 3.01, by event, which decides) |
| 250 | `boost.model+exhaust.model+ecu.model` | turbo-six-mild | tour | 0.0010 | 3.23 | 3.05 | 1.059 | boost.model+exhaust.model+ecu.model / turbo-six-mild / tour: click: cut: largest step 10.3 times the local level at 9.766 s (bound 23.7; the reference's 11.9); excess over its firing periods 3.23 (bound 3.05, by event, which decides) |
| 250 | `engine.wallHeat+car.model+sound.model` | large-diesel | pull | 0.0003 | 2.62 | 2.31 | 1.134 | engine.wallHeat+car.model+sound.model / large-diesel / pull: click-shift-cut: shift 2-3: largest step 13.2 times the local level at 8.595 s, at an upshift's cut (the bound there 42, the lead's ruling for ecu.model 1 under fuel.model 0; elsewhere 16.7); excess over its firing periods 2.62 (bound 2. 31, by event, which decides) |
| 250 | `intake.model+boost.model+voices.model` | turbo-six | pull | 0.0002 | 2.49 | 2.26 | 1.102 | intake.model+boost.model+voices.model / turbo-six / pull: click: shift 2-3: largest step 8.5 times the local level at 8.768 s (bound 30.4; the reference's 15.2); excess over its firing periods 2.49 (bound 2.26, by event, which decides) |
| 250 | `boost.model+ecu.model+voices.model` | turbo-six-mild | tour | 0.0010 | 3.22 | 3.05 | 1.056 | boost.model+ecu.model+voices.model / turbo-six-mild / tour: click: cut: largest step 10.3 times the local level at 9.766 s (bound 23.7; the reference's 11.9); excess over its firing periods 3.22 (bound 3.05, by event, which decides) |
| 252 | `intake.model+boost.model+exhaust.model` | turbo-six | pull | 0.0002 | 2.48 | 2.26 | 1.097 | intake.model+boost.model+exhaust.model / turbo-six / pull: click: shift 2-3: largest step 8.5 times the local level at 8.768 s (bound 30.4; the reference's 15.2); excess over its firing periods 2.48 (bound 2.26, by event, which decides) |
| 252 | `engine.wallHeat+fuel.model+ecu.model` | small-four | tour | 0.0004 | 2.71 | 2.61 | 1.038 | engine.wallHeat+fuel.model+ecu.model / small-four / tour: click: cut: largest step 12.9 times the local level at 9.480 s (bound 27.2; the reference's 13.6) ; excess over its firing periods 2.71 (bound 2.61, by event, which decides) |
| 252 | `engine.wallHeat+exhaust.model+car.model` | large-diesel | pull | 0.0004 | 2.71 | 2.31 | 1.173 | engine.wallHeat+exhaust.model+car.model / large-diesel / pull: click-shift-cut: shift 2-3: largest step 12.8 times the local level at 8.617 s, at an upshift's cut (the bound there 42, the lead's ruling for ecu.model 1 under fuel.model 0; elsewhere 16.7); excess over its firing periods 2.71 (bound 2. 31, by event, which decides) |
| 252 | `fuel.model+ecu.model+voices.model` | small-four | tour | 0.0004 | 2.70 | 2.61 | 1.034 | fuel.model+ecu.model+voices.model / small-four / tour: click: cut: largest step 12.8 times the local level at 9.480 s (bound 27.2; the reference's 13.6) ; excess over its firing periods 2.70 (bound 2.61, by event, which decides) |
| 253 | `engine.custom+engine.wallHeat+boost.model` | large-diesel | pull | 0.0015 | 2.69 | 2.41 | 1.116 | engine.custom+engine.wallHeat+boost.model / large-diesel / pull: click: shift 1-2: largest step 9.2 times the local level at 6.588 s (bound 16.7; the reference's 8.4); excess over its firing periods 2.69 (bound 2.41, by event, which decides) |
| 253 | `valve.model+fuel.model+ecu.model` | small-four | pull | 0.0003 | 3.57 | 2.52 | 1.417 | valve.model+fuel.model+ecu.model / small-four / pull: click: shift 3-2: largest step 16.5 times the local level at 11.026 s (bound 18.7; the reference's 9.4); excess over its firing periods 3.57 (bound 2.52, by event, which decides) |
| 253 | `engine.wallHeat+fuel.model+sound.model` | small-four | tour | 0.0001 | 2.56 | 2.29 | 1.118 | engine.wallHeat+fuel.model+sound.model / small-four / tour: click: the rest: largest step 12.7 times the local level at 4.056 s (bound 27.2; the reference's 13.6); excess over its firing periods 2.56 (bound 2.29, by event, which decides) |
| 254 | `intake.model+fuel.model+ecu.model` | small-four | pull | 0.0003 | 2.84 | 2.52 | 1.127 | intake.model+fuel.model+ecu.model / small-four / pull: click: shift 3-2: largest step 15.2 times the local level at 11.027 s (bound 18.7; the reference's 9.4); excess over its firing periods 2.84 (bound 2.52, by event, which decides) |
| 254 | `intake.model+fuel.model+ecu.model` | turbo-six | pull | 0.0006 | 2.45 | 2.44 | 1.004 | intake.model+fuel.model+ecu.model / turbo-six / pull: click: cut: largest step 12.0 times the local level at 10.689 s (bound 30.4; the reference's 15. 2); excess over its firing periods 2.45 (bound 2.44, by event, which decides) |
| 254 | `intake.model+fuel.model+ecu.model` | turbo-v8-dual | pull | 0.0010 | 3.65 | 2.77 | 1.318 | intake.model+fuel.model+ecu.model / turbo-v8-dual / pull: click: cut: largest step 14.9 times the local level at 10.686 s (bound 27.7; the reference's 13. 9); excess over its firing periods 3.65 (bound 2.77, by event, which decides) |
| 254 | `engine.wallHeat+car.model+voices.model` | turbo-v8-dual | tour | 0.0019 | 3.25 | 2.72 | 1.195 | engine.wallHeat+car.model+voices.model / turbo-v8-dual / tour: click: the rest: largest step 11.7 times the local level at 5.173 s (bound 25.8; the reference's 12.9); excess over its firing periods 3.25 (bound 2.72, by event, which decides) |
| 255 | `fuel.model+car.model+sound.model` | large-diesel | pull | 0.0001 | 2.12 | 2.06 | 1.029 | fuel.model+car.model+sound.model / large-diesel / pull: click: lift: largest step 10.5 times the local level at 10.554 s (bound 16.7; the reference's 8.4) ; excess over its firing periods 2.12 (bound 2.06, by event, which decides) |
| 256 | `engine.custom+intake.model+boost.model` | turbo-six | pull | 0.0001 | 2.71 | 2.26 | 1.199 | engine.custom+intake.model+boost.model / turbo-six / pull: click: shift 2-3: largest step 8.1 times the local level at 8.764 s (bound 30.4; the reference's 15.2); excess over its firing periods 2.71 (bound 2.26, by event, which decides) |
| 256 | `boost.model+fuel.model+sound.model` | turbo-six-mild | pull | 0.0002 | 3.06 | 2.47 | 1.239 | boost.model+fuel.model+sound.model / turbo-six-mild / pull: click: lift: largest step 7.9 times the local level at 10.584 s (bound 36.7; the reference's 18.4); excess over its firing periods 2.48 (bound 2.41, by event, which decides) |
| 258 | `as built` | flat-plane-v8-39-twin-turbo | pull | 0.0002 | 3.17 | 2.06 | 1.539 | as built / flat-plane-v8-39-twin-turbo / pull: click: shift 2-3: largest step 10.2 times the local level at 8.846 s (bound 22.1; the reference's 11.0); excess over its firing periods 3.17 (bound 2.06, by event, which decides) |
| 269 | `flip voices.model` | turbo-six | flip | 0.0004 | 2.66 | 2.46 | 1.081 | flip voices.model / turbo-six / flip: click: flip: largest step 14.1 times the local level at 5.034 s (bound 27.6; the reference's 13.8); excess over its firing periods 2.66 (bound 2.46, by time, which decides) |
| 257 | `engine.wallHeat+fuel.model+car.model` | turbo-six-mild | pull | 0.0013 | 2.82 | 2.65 | 1.064 | engine.wallHeat+fuel.model+car.model / turbo-six-mild / pull: click: the rest: largest step 16.3 times the local level at 4.345 s (bound 36.7; the reference's 18.4); excess over its firing periods 2.82 (bound 2.65, by event, which decides) |
| 292 | `intake.model+boost.model` | turbo-six | pull | 0.0002 | 2.48 | 2.26 | 1.097 | intake.model+boost.model / turbo-six / pull: click: shift 2-3: largest step 8.5 times the local level at 8.768 s (bound 30.4; the reference's 15.2); excess over its firing periods 2.48 (bound 2.26, by event, which decides) |
| 303 | `flip fuel.model` | turbo-six | flip | 0.0005 | 2.52 | 2.46 | 1.024 | flip fuel.model / turbo-six / flip: click: flip: largest step 13.1 times the local level at 5.034 s (bound 27.6; the reference's 13.8); excess over its firing periods 2.52 (bound 2.46, by time, which decides) |
| 322 | `ecu.model+car.model` | v8 | limiter-1 | 0.0014 | 4.00 | 3.92 | 1.020 | ecu.model+car.model / v8 / limiter-1: click: limiter: largest step 21.6 times the local level at 6.166 s (bound 40.4; the reference's 20.2); excess over its firing periods 4.00 (bound 3.92, by event, which decides) |

### The 46 rows "ok (known findings only)"

| Entry | Switches | Archetype | Scenario | Excess | Bound | What the row says after |
|---:|---|---|---|---:|---:|---|
| 243 | `engine.custom+boost.model+ecu.model` | small-four | pull | 3.36 | 2.63 |  |
| 243 | `engine.custom+boost.model+ecu.model` | turbo-six | pull | 2.33 | 2.26 | fallback to any event / known silent: X-044 shift 3-2 click |
| 243 | `engine.custom+valve.model+car.model` | turbo-v8-dual | pull | 2.71 | 3.14 | fallback to any event |
| 244 | `engine.wallHeat+boost.model+ecu.model` | turbo-six-mild | pull | 2.70 | 2.47 | known silent: X-069 lift click |
| 242 | `valve.model+boost.model+voices.model` | turbo-six | pull | 2.44 | 2.26 | fallback to any event |
| 242 | `boost.model+sound.model+voices.model` | turbo-six-mild | pull | 3.61 | 2.63 | known silent: X-048 shift 3-2 click, X-071 the rest click |
| 245 | `engine.custom+intake.model+car.model` | turbo-v8-dual | pull | 2.73 | 3.14 | fallback to any event |
| 246 | `valve.model+boost.model+fuel.model` | turbo-six-mild | pull | 3.46 | 2.63 |  |
| 246 | `intake.model+boost.model+ecu.model` | turbo-six | pull | 2.31 | 2.26 | fallback to any event |
| 246 | `valve.model+boost.model+sound.model` | turbo-six | pull | 2.38 | 2.26 | fallback to any event / known silent: X-048 shift 3-2 click |
| 246 | `valve.model+boost.model+sound.model` | turbo-six-mild | pull | 2.71 | 2.63 | known silent: X-048 shift 3-2 click, X-048 shift 1-2 click |
| 247 | `intake.model+boost.model+fuel.model` | turbo-six-mild | pull | 2.63 | 2.47 | known silent: X-048 shift 1-2 click, X-071 the rest click |
| 247 | `engine.custom+exhaust.model+ecu.model` | small-four | pull | 3.26 | 2.63 |  |
| 247 | `engine.custom+exhaust.model+ecu.model` | turbo-six-mild | pull | 3.24 | 2.63 |  |
| 247 | `engine.custom+ecu.model+car.model` | small-four | pull | 2.68 | 2.63 |  |
| 247 | `engine.custom+ecu.model+car.model` | turbo-v8-dual | pull | 3.04 | 3.14 | fallback to any event / known silent: X-030 shift 2-3 click, X-052 limiter click |
| 247 | `intake.model+boost.model+sound.model` | turbo-six | pull | 2.74 | 2.26 | fallback to any event |
| 247 | `boost.model+ecu.model+sound.model` | turbo-six-mild | pull | 3.43 | 2.63 | known silent: X-069 lift click, X-048 shift 3-2 click |
| 247 | `engine.custom+ecu.model+voices.model` | small-four | pull | 2.72 | 2.49 |  |
| 247 | `engine.custom+ecu.model+voices.model` | v8 | pull | 4.08 | 3.61 |  |
| 248 | `engine.wallHeat+exhaust.model+ecu.model` | v8 | pull | 3.61 | 3.01 |  |
| 248 | `engine.wallHeat+exhaust.model+ecu.model` | turbo-six | pull | 2.28 | 2.26 |  |
| 249 | `valve.model+ecu.model+car.model` | small-four | pull | 2.74 | 2.49 |  |
| 249 | `fuel.model+ecu.model+sound.model` | v8 | pull | 3.57 | 3.51 | known silent: X-030 (any event) click-shift-cut |
| 249 | `valve.model+ecu.model+voices.model` | small-four | pull | 2.74 | 2.63 |  |
| 251 | `valve.model+boost.model+exhaust.model` | turbo-six | pull | 2.43 | 2.26 | fallback to any event |
| 251 | `engine.custom+fuel.model+ecu.model` | small-four | pull | 2.89 | 2.52 | known silent: X-030 (any event) click-shift-cut |
| 251 | `boost.model+exhaust.model+sound.model` | turbo-six-mild | pull | 3.59 | 2.63 | known silent: X-048 shift 1-2 click, X-048 shift 3-2 click, X-071 the rest click |
| 251 | `exhaust.model+ecu.model+voices.model` | v8 | pull | 3.04 | 3.01 |  |
| 251 | `exhaust.model+ecu.model+voices.model` | turbo-six | pull | 2.29 | 2.26 |  |
| 252 | `engine.custom+engine.wallHeat+ecu.model` | small-four | pull | 2.65 | 2.49 |  |
| 252 | `engine.wallHeat+fuel.model+ecu.model` | small-four | pull | 2.77 | 2.52 | known silent: X-030 (any event) click-shift-cut |
| 252 | `fuel.model+ecu.model+car.model` | small-four | pull | 3.20 | 2.63 |  |
| 252 | `fuel.model+ecu.model+voices.model` | small-four | pull | 2.78 | 2.52 | known silent: X-030 (any event) click-shift-cut |
| 253 | `engine.custom+valve.model+ecu.model` | v8 | pull | 4.59 | 3.61 | known silent: X-069 lift click |
| 253 | `valve.model+fuel.model+ecu.model` | turbo-six-mild | pull | 2.70 | 2.63 | fallback to any event |
| 253 | `engine.custom+car.model+voices.model` | turbo-v8-dual | pull | 3.06 | 3.14 | fallback to any event |
| 254 | `intake.model+fuel.model+ecu.model` | small-four | tour | 2.76 | 2.61 | known silent: X-071 the rest click |
| 254 | `intake.model+exhaust.model+car.model` | turbo-six | tour | 3.06 | 2.76 |  |
| 254 | `intake.model+exhaust.model+car.model` | turbo-six | pull | 3.06 | 2.98 | fallback to any event |
| 255 | `boost.model+fuel.model+ecu.model` | turbo-six-mild | pull | 3.13 | 2.47 | known silent: X-069 lift click |
| 255 | `boost.model+exhaust.model+voices.model` | turbo-six-mild | pull | 3.00 | 2.63 | known silent: X-048 shift 1-2 click, X-048 shift 3-2 click |
| 256 | `exhaust.model+fuel.model+ecu.model` | v8 | pull | 3.33 | 3.01 | known silent: X-031 (any event) click |
| 256 | `exhaust.model+fuel.model+ecu.model` | turbo-six | pull | 2.98 | 2.26 |  |
| 256 | `engine.custom+fuel.model+car.model` | turbo-v8-dual | pull | 3.09 | 3.14 | fallback to any event / known silent: X-072 shift 2-3 click, X-072 limiter click |
| 257 | `engine.custom+engine.wallHeat+car.model` | turbo-v8-dual | pull | 3.07 | 3.14 | fallback to any event / known silent: X-072 shift 1-2 click, X-072 shift 2-3 click, X-072 limiter click |

## The three others, verbatim

### ui.build.overprint.near.pictures

```
235/270 Test #1152: ui.build.overprint.near.pictures ..........................................................................................................................................***Failed   64.63 sec
sim/ compiled and a frame made: 15.6 s
ui.build.overprint.near.pictures
  FAIL OverprintTests.cpp:676: nameless == 0: archetypes/rotary-twin-13.json: 1 frames with a point on the map and no name
  FAILED  49.0 s

```

### ui.frame.text.over.1.pictures

```
239/270 Test #1155: ui.frame.text.over.1.pictures .............................................................................................................................................***Failed  201.47 sec
sim/ compiled and a frame made: 11.5 s
ui.frame.text.over.1.pictures
  FAIL TextOverTests.cpp:206: false: tune 1280x800, v6-35-twin-turbo-pickup, full throttle: "11.8" over "map)." (1 pairs of glyphs, the worst by 0.65 px at 228,428), in 1 frames
  52 builds (0 files more are none), 8022 frames looked at, 1 places
  FAILED  190.0 s

```

### shell.window.edits (the window's nightly step)

```
4/9 Test #681: shell.window.edits ................***Failed  Required regular expression not found. Regex=[checks: [0-9]+, 0 failed.*tee-app: ok.*
xvfb-run: exit status 0

] 81.10 sec
FAILED: script line 35 at 8.15 s: valve.inPhase > 1 within 4 s, and it is 0 after 4.02 s
engine: the simulator (sim/engine.fm), being compiled while the window opens
audio: dummy (silent): System audio playback device, 44100 Hz, buffer 256 frames (5.8 ms)
audio: SDL reports the device's buffer, not the system's whole output latency: 5.8 ms is the least it can be
file: the first build, /home/runner/work/TheEngineEngine/TheEngineEngine/content/builds/first.json (clean)
note: Try first: turn the key, then floor it on the dyno and watch the turbo spool and the wastegate open in AIR, and the four pulses run down the exhaust in EXHAUST.
window: the first frame 0.46 s after launch
engine: the simulator (sim/engine.fm), compiled in 9.64 s in the background, ready 9.90 s after launch, 712 kB of machine code
await: script line 14 at 0.10 s: param valve.stages == 1 held after 0.00 s
await: script line 15 at 0.15 s: sent valve.stages == 1 held after 0.00 s
await: script line 16 at 0.20 s: sent valve.stageSpeed == 300 held after 0.00 s
await: script line 19 at 0.91 s: engine.state == 2 held after 0.04 s
t=3.52 state=2 rpm=777 stage=0 inPhase=0.00 oil=378.0K
await: script line 23 at 4.07 s: rpm > 3500 held after 1.28 s
await: script line 24 at 4.12 s: valve.stage == 1 held after 0.00 s
await: script line 25 at 4.16 s: valve.inPhase > 1 held after 0.00 s
t=6.53 state=2 rpm=6811 stage=1 inPhase=0.00 oil=378.0K
await: script line 29 at 6.60 s: param valve.inPhaseRange == 0 held after 0.00 s
await: script line 30 at 6.66 s: sent valve.inPhaseRange == 0 held after 0.00 s
await: script line 31 at 6.70 s: valve.inPhase < 0.5 held after 0.00 s
t=8.00 state=2 rpm=6700 stage=1 inPhase=0.00 oil=378.0K
await: script line 34 at 8.11 s: sent valve.inPhaseRange == 60 held after 0.00 s
t=9.52 state=2 rpm=6675 stage=1 inPhase=0.00 oil=378.0K
await: script line 39 at 9.64 s: sent valve.stages == 0 held after 0.00 s
await: script line 40 at 9.71 s: valve.stage == 0 held after 0.00 s
await: script line 42 at 10.61 s: sent valve.stages == 1 held after 0.00 s
await: script line 43 at 10.67 s: valve.stage == 1 held after 0.00 s
t=11.53 state=2 rpm=6724 stage=1 inPhase=0.00 oil=378.1K
t=12.73 state=2 rpm=5894 stage=1 inPhase=0.00 oil=378.1K
t=13.42 state=2 rpm=5306 stage=1 inPhase=0.00 oil=378.1K
t=14.15 state=2 rpm=4808 stage=1 inPhase=0.00 oil=378.1K
t=14.83 state=2 rpm=4326 stage=1 inPhase=0.00 oil=378.1K
await: script line 57 at 15.44 s: engine.state != 2 held after 0.05 s
await: script line 60 at 17.63 s: sent valve.stageSpeed == 350 held after 0.00 s
await: script line 61 at 17.68 s: sent valve.inPhaseRange == 40 held after 0.00 s
await: script line 64 at 18.42 s: engine.state == 2 held after 0.00 s
await: script line 66 at 21.10 s: rpm > 3800 held after 1.15 s
await: script line 67 at 21.15 s: valve.stage == 1 held after 0.00 s
await: script line 68 at 21.20 s: valve.inPhase > 1 held after 0.00 s
t=23.54 state=2 rpm=6718 stage=1 inPhase=0.00 oil=378.1K
await: script line 74 at 24.03 s: quality == 1 held after 14.33 s
await: script line 75 at 24.82 s: engine.state == 2 held after 0.00 s
await: script line 79 at 24.83 s: sent valve.stageSpeed == 350 held after 0.00 s
await: script line 80 at 24.85 s: sent valve.inPhaseRange == 40 held after 0.00 s
t=24.87 state=2 rpm=995 stage=0 inPhase=3.31 oil=378.2K
await: script line 84 at 24.88 s: sent valve.stages == 0 held after 0.00 s
await: script line 85 at 24.90 s: sent valve.inPhaseRange == 0 held after 0.00 s
await: script line 87 at 24.92 s: rpm > 3800 held after 0.93 s
await: script line 89 at 24.97 s: valve.inPhase < 0.5 held after 0.00 s
t=27.04 state=2 rpm=6799 stage=0 inPhase=0.00 oil=378.2K
await: script line 94 at 27.55 s: quality == 0 held after 15.13 s
await: script line 95 at 27.58 s: engine.state == 2 held after 0.33 s
await: script line 98 at 27.61 s: sent valve.stages == 0 held after 0.00 s
await: script line 99 at 27.63 s: sent valve.inPhaseRange == 0 held after 0.00 s
t=27.65 state=2 rpm=753 stage=0 inPhase=0.00 oil=378.2K
await: script line 103 at 27.67 s: sent valve.stages == 1 held after 0.00 s
await: script line 104 at 27.70 s: sent valve.inPhaseRange == 60 held after 0.00 s
await: script line 106 at 28.13 s: valve.stage == 1 held after 0.87 s
await: script line 107 at 28.17 s: valve.inPhase > 1 held after 0.00 s
t=30.50 state=2 rpm=6829 stage=1 inPhase=6.00 oil=378.2K
script: 88 of 88 lines run, 46 of 46 checks
checks: 46, 1 failed
build: "2.0 L turbo four" file=/home/runner/work/TheEngineEngine/TheEngineEngine/content/builds/first.json unsaved=yes models: valve=1/1 intake=1/1 boost=1/1 exhaust=1/1 fuel=1/1 ecu=1/1 car=1/1 sound=1/1 voices=1/1
status: the simulator (sim/engine.fm)   dummy (silent): System audio playback device, 44100 Hz, buffer 256 frames (5.8 ms)
try-first: no card
title: 2.0 L turbo four * - TheEngineEngine
tee-app: FAILED renderer=Vulkan frames=2135 ticks=2135 fps=18.8 audio-callbacks=9483 audio-frames=2427648 largest-request=256 engine-state=2 rpm=5987 faults=0 before-tick=2135 hooks=2135+0 shared=0 watch=0 keys-lost=0+0
tee-app: ended, exit 1
xvfb-run: exit status 1

```

## A second machine: the whole night on 1d41b0ad, on one session (31 Dec, 05:59 to 08:39 UTC)

Run on the lead's word: a measurement on another machine, not a run on GitHub. A 4-core session, the release preset, then the application's tree, as the soak builds them, with no compiler cache.

- **The count:** the same 23 red by name as the soak's: 233 passed, 14 Skipped (the same 14), 23 failed of 270. The window's nine: 8 of 9, `shell.window.edits` red at the same line 35. The two ui picture entries are red with the same lines; the session opens a window under Xvfb.
- **The rows:** every one of the 2,002 rows the soak printed is identical here to the digit, excess and bound, row for row. All 53 FAILED rows repeat; none of the 101 within a tenth of their bound turns red; no row is red here that the soak read as ok. The night is deterministic across the two machines.
- **The cost:** builds 706 s (release configure 23, build 136; application configure 25, build 522); `ctest --preset nightly --parallel 4` 8,641 s; the window's nine 252 s; 2 h 40 min in all. The session runs at 1.354 of the soak's runner over the 53 combo entries, 1.28 over the night.
- **The rows as data:** `docs/handoffs/data/k-night-1d41b0ad-rows.tsv`, tab-separated, with a header line. It holds all 2,746 combo rows of this night, the entries that passed included, which the soak does not print. Beside each are the soak's verdict, excess and bound where the soak printed the row (2,002), and blank where it did not.
