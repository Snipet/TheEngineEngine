# Gate B, shard 3 of 4: the whole night's quarter on B's final tree (N4, MEASURED)

31 December 2026. Tree ebad0742, IE-C's 44 files on 1d41b0ad assembled by my own hand; K's list `gate-b-shard-3.txt`, 70 entries; K's check on the built tree first: 277. Release, `--parallel 4`, `SDL_AUDIODRIVER=dummy`, 4 cores, no other program of mine beside it (between entries I read files and pushed documents). Nothing run again.

- **67 passed, 3 skipped, 0 failed.** 12:27:47 to 14:05:21 UTC: 97.6 minutes on the clock, 22,328 test-seconds.
- Skipped, by their own rule (the program has 11 switches): `combo.switch 12 alone`; `combo.switch 12 flipped on and off while the turbo six pulls in gear`; `combo.switch 13 flipped on and off while the V8 pulls in gear`.
- NEAR rows: 8, below. BIMODAL: 0.
- Every `copies`, `NEAR`, `reference` and `combo` line: `docs/handoffs/probes/n4-gate-b-shard-3-combo-lines.txt`.

```
NEAR | boost.model+fuel.model+sound.model | turbo-six-mild | pull | shift 3-2 | median 1.059 of its bound over 40 copies, its interval 0.972 to 1.129 | no record
NEAR | engine.wallHeat+fuel.model+ecu.model | small-four | pull | shift 3-2 | median 1.092 of its bound over 40 copies, its interval 0.920 to 1.232 | no record
NEAR | engine.wallHeat+fuel.model+ecu.model | small-four | pull | shift 1-2 | median 1.020 of its bound over 40 copies, its interval 0.921 to 1.202 | no record
NEAR | fuel.model+ecu.model+voices.model | small-four | pull | shift 3-2 | median 1.092 of its bound over 40 copies, its interval 0.919 to 1.230 | no record
NEAR | fuel.model+ecu.model+voices.model | small-four | pull | shift 1-2 | median 1.020 of its bound over 40 copies, its interval 0.922 to 1.209 | no record
NEAR | engine.custom+boost.model+exhaust.model | turbo-six-mild | pull | lift | median 0.956 of its bound over 40 copies, its interval 0.868 to 1.014 | no record
NEAR | boost.model+sound.model+voices.model | turbo-six-mild | pull | shift 2-3 | median 0.818 of its bound over 40 copies, its interval 0.733 to 1.017 | no record
NEAR | valve.model+boost.model+fuel.model | turbo-six-mild | pull | shift 3-2 | median 0.927 of its bound over 40 copies, its interval 0.786 to 1.047 | no record
```

| # | Entry | Result | Seconds |
|---:|---|---|---:|
| 248 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 1 of 16` | Passed | 4746.6 |
| 258 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 4 of 16` | Passed | 4666.5 |
| 262 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 8 of 16` | Passed | 4267.5 |
| 252 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 13 of 16` | Passed | 1388.5 |
| 217 | `combo.archetype turbo-v8-dual with every switch on through every scenario` | Passed | 871.5 |
| 417 | `core: the idle's feet, one process` | Passed | 701.5 |
| 1158 | `ui.build.exhaustnightly` | Passed | 688.7 |
| 419 | `core: the idle's restarts, one process` | Passed | 524.4 |
| 423 | `core: the idle's cold, one process` | Passed | 290.1 |
| 467 | `exhaust.the shipped boosted builds read no valve chatter on a start, a pull and a lug (X-051)` | Passed | 284.5 |
| 326 | `combo.targets: full throttle on the engine dyno makes torque with every switch on: every archetype` | Passed | 263.4 |
| 391 | `core: geometry in place: one write of a larger bore at idle makes no click on the big engines` | Passed | 253.9 |
| 1164 | `ui.build.reverse` | Passed | 243.7 |
| 295 | `combo.switch 2 with each switch after it` | Passed | 241.1 |
| 298 | `combo.switch 3 flipped on and off while the turbo six pulls in gear` | Passed | 230.5 |
| 393 | `core: geometry in place: one write of a larger bore at idle makes no click, twenty writes` | Passed | 222.9 |
| 219 | `combo.archetype v8 with every switch on through every scenario` | Passed | 197.0 |
| 297 | `combo.switch 3 flipped on and off while the V8 pulls in gear` | Passed | 180.9 |
| 269 | `combo.switch 0 with each switch after it` | Passed | 135.0 |
| 631 | `vehicle.road: the reference's car flat out from rest settles where its power meets its drag` | Passed | 134.7 |
| 1176 | `ui.frame.text.over.4.pictures` | Passed | 125.7 |
| 1175 | `ui.frame.text.over.3.pictures` | Passed | 123.3 |
| 333 | `combo.targets: traction control on a wet road holds the driven wheels' slip near its target` | Passed | 109.6 |
| 234 | `combo.every choice and switch of spec.sound stepped while the V8 revs` | Passed | 108.2 |
| 225 | `combo.decisions: with each switch on the default block's torque lies on its size line` | Passed | 102.6 |
| 329 | `combo.targets: the fuel-cut and spark-cut limiters against a wheel that spins up in first on a wet road` | Passed | 86.3 |
| 235 | `combo.every choice and switch of spec.valve stepped while the V8 revs` | Passed | 85.8 |
| 338 | `combo.the archetype corpus: small-block-57-carb through the tour` | Passed | 85.6 |
| 453 | `ecu.integrated.nightly` | Passed | 69.3 |
| 1157 | `ui.build.valvesnightly` | Passed | 62.5 |
| 430 | `diesel.diesel truck, full: a 36 t rig pulls away loaded and climbs a 6 % grade at the speed its power gives` | Passed | 56.9 |
| 233 | `combo.every choice and switch of spec.intake stepped while the V8 revs` | Passed | 54.4 |
| 309 | `combo.switch 6 flipped on and off while the V8 pulls in gear` | Passed | 53.2 |
| 216 | `combo.archetype turbo-v8-dual through the tour with nothing switched on and with every switch on` | Passed | 50.7 |
| 305 | `combo.switch 5 flipped on and off while the V8 pulls in gear` | Passed | 46.7 |
| 205 | `combo.a handful of pairs where packages meet: fuel and ECU then boost and exhaust then ECU and car` | Passed | 44.9 |
| 458 | `exhaust.every packed pipe's pass is at or under unity, the sweep, in full` | Passed | 37.6 |
| 202 | `calibration-na.the intake phaser's schedule cuts no hole in a long cam's full-load curve` | Passed | 37.6 |
| 222 | `combo.decisions: each switch turned on while stopped reaches the engine it reaches at start: the default block 1 of 3` | Passed | 29.9 |
| 492 | `listen.the engine's tilt through Places: every fitted camera against the reference's view` | Passed | 28.9 |
| 518 | `sound.engine: the pump through Places: every line of it masked, 10 dB under the engine's own third octave about it` | Passed | 28.0 |
| 315 | `combo.switch 7 with each switch after it` | Passed | 26.4 |
| 1165 | `ui.build.bake.preparing.pictures` | Passed | 25.7 |
| 628 | `vehicle.passive.engine: custom singles at their Spec's corners with each gearbox never run away` | Passed | 25.6 |
| 465 | `exhaust.the exhaust port's walls cool the gas, in full` | Passed | 22.4 |
| 319 | `combo.switch 8 with each switch after it` | Passed | 21.4 |
| 240 | `combo.fuzz: the ranges' corners with seeds 1 to 6 and six seconds of random driving each` | Passed | 20.4 |
| 424 | `diesel.diesel brake, full: the compression brake's retarding power rises with speed and with stages` | Passed | 16.9 |
| 196 | `calibration-na.X-024 and X-026: every reduced build holds (the full form)` | Passed | 16.2 |
| 300 | `combo.switch 4 alone` | Passed | 15.5 |
| 428 | `diesel.diesel cold, full: every governor and both of H's models at 253 K and 233 K` | Passed | 14.7 |
| 212 | `combo.archetype small-four with nothing switched on through every scenario` | Passed | 14.7 |
| 308 | `combo.switch 6 alone` | Passed | 13.9 |
| 296 | `combo.switch 3 alone` | Passed | 13.8 |
| 312 | `combo.switch 7 alone` | Passed | 13.5 |
| 457 | `exhaust.every exhaust build plays, in full` | Passed | 13.1 |
| 1396 | `shell.workspace.scope` | Passed | 10.8 |
| 1398 | `shell.pilot.none` | Passed | 10.0 |
| 513 | `sound.engine: a naked twin's chain whines at its sprocket's teeth and its lash clunks on and off the throttle` | Passed | 9.4 |
| 1393 | `shell.workspace.car` | Passed | 9.1 |
| 519 | `sound.engine: the starter is package M's while it cranks, and a reduction starter's differs from a direct one` | Passed | 8.7 |
| 1397 | `shell.workspace.none` | Passed | 7.8 |
| 1344 | `shell.headless.fault.expected` | Passed | 7.7 |
| 284 | `combo.switch 12 flipped on and off while the turbo six pulls in gear` | Skipped | 7.5 |
| 282 | `combo.switch 12 alone` | Skipped | 7.2 |
| 287 | `combo.switch 13 flipped on and off while the V8 pulls in gear` | Skipped | 7.2 |
| 1313 | `shell: the reference starts, idles, revs and switches off from a ControlsFrame` | Passed | 3.8 |
| 888 | `ui.exhaust.sheet.pictures` | Passed | 2.0 |
| 1042 | `ui.scope.pictures` | Passed | 0.8 |
| 964 | `ui.garage.view.pictures` | Passed | 0.5 |
