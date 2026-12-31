# The round's night, shard 2 of the long run: every entry's seconds (N4, MEASURED)

31 December 2026, 07:57 to 10:07 UTC. IE-C's files 1 to 30 over 1d41b0ad, tree 14384999; K's list `night-shard-2.txt`, 135 entries; `ctest --preset nightly --parallel 4`, release build, a cloud container of 4 cores. No engine of mine ran beside it; between entries I read files and pushed documents (git, lint).

- **Build: 9.0 minutes** (07:57:40 to 08:06:37). **Tests: 120.5 minutes** on the clock (08:06:37 to 10:07:09), 28,346 test-seconds.
- **127 passed, 7 skipped, 1 FAILED: `host.sim.nightly`,** one check of 86,720: `EngineTest.cpp:3732`. The seven skips are `combo.switch` 11 to 14, by their own rule.
- The last column is X's `x-v4-night-times.md`, the same entry on the old simulator, where it has it.

| # | Entry | Result | Seconds | X's |
|---:|---|---|---:|---:|
| 247 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 1 of 16` | Passed | 2170.9 | 1928.8 |
| 256 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 3 of 16` | Passed | 2125.7 | 1510.8 |
| 257 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 4 of 16` | Passed | 1819.5 | 1591.5 |
| 261 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 8 of 16` | Passed | 1765.0 | 1013.6 |
| 259 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 6 of 16` | Passed | 1485.3 | 1273.6 |
| 253 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 15 of 16` | Passed | 1470.7 | 1517.6 |
| 161 | `host.sim.nightly` | **FAILED** | 1373.2 |  |
| 254 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 16 of 16` | Passed | 1132.6 | 1424.4 |
| 218 | `combo.archetype v8 with every switch on through every scenario` | Passed | 749.6 | 411.4 |
| 469 | `exhaust.every part a rebuild switches is the one built from the start: flags and settled sound` | Passed | 747.7 |  |
| 207 | `combo.archetype large-diesel with every switch on through every scenario` | Passed | 746.4 | 392.9 |
| 213 | `combo.archetype turbo-six with every switch on through every scenario` | Passed | 698.8 | 162.5 |
| 216 | `combo.archetype turbo-v8-dual with every switch on through every scenario` | Passed | 678.1 | 778.9 |
| 1163 | `ui.build.bake.pictures` | Passed | 561.4 |  |
| 416 | `core: the idle's feet, one process` | Passed | 516.1 |  |
| 210 | `combo.archetype small-four with every switch on through every scenario` | Passed | 469.5 | 289.4 |
| 1149 | `ui.build.tunenightly` | Passed | 464.4 |  |
| 418 | `core: the idle's restarts, one process` | Passed | 445.0 |  |
| 417 | `core: the idle's held, one process` | Passed | 381.1 |  |
| 215 | `combo.archetype turbo-v8-dual through the tour with nothing switched on and with every switch on` | Passed | 374.2 | 294.6 |
| 1377 | `shell.app.cases.nightly` | Passed | 328.7 |  |
| 466 | `exhaust.the shipped boosted builds read no valve chatter on a start, a pull and a lug (X-051)` | Passed | 315.6 |  |
| 419 | `core: the idle's jolts, one process` | Passed | 310.6 |  |
| 422 | `core: the idle's cold, one process` | Passed | 283.3 |  |
| 244 | `combo.nightly fuzz: seeds 200 to 249 random and at the corners for ten seconds each` | Passed | 273.9 | 286.8 |
| 646 | `vehicle.neutral: a manual's paddle into neutral, standing, after a stop and at speed, leaves the engine running` | Passed | 269.7 |  |
| 390 | `core: geometry in place: one write of a larger bore at idle makes no click on the big engines` | Passed | 246.7 |  |
| 243 | `combo.nightly fuzz: seeds 150 to 199 random and at the corners for ten seconds each` | Passed | 242.7 | 261.6 |
| 293 | `combo.switch 2 flipped on and off while the turbo six pulls in gear` | Passed | 224.9 | 53.5 |
| 226 | `combo.every choice and switch of spec.car stepped while the V8 revs` | Passed | 224.8 | 194.3 |
| 301 | `combo.switch 4 flipped on and off while the turbo six pulls in gear` | Passed | 216.1 | 173.1 |
| 392 | `core: geometry in place: one write of a larger bore at idle makes no click, twenty writes` | Passed | 204.3 |  |
| 375 | `core: geometry in place: a larger bore at idle makes nothing over its null in the high band, more builds and a slow drag` | Passed | 201.6 |  |
| 298 | `combo.switch 3 with each switch after it` | Passed | 179.4 | 86.3 |
| 306 | `combo.switch 5 with each switch after it` | Passed | 154.3 | 214.5 |
| 331 | `combo.targets: traction control on a wet road from rolling: more speed and the slip near its target` | Passed | 151.4 | 127.9 |
| 220 | `combo.decisions: each switch turned on while stopped and every switch loaded over: the V8 and the turbo six` | Passed | 150.5 | 134.2 |
| 270 | `combo.switch 1 flipped on and off while the V8 pulls in gear` | Passed | 126.0 | 76.2 |
| 1147 | `ui.build.enginenightly` | Passed | 123.7 |  |
| 271 | `combo.switch 1 flipped on and off while the turbo six pulls in gear` | Passed | 119.4 | 99.7 |
| 338 | `combo.the archetype corpus: twin-turbo-hot-vee-v8-40 through the tour` | Passed | 119.2 | 71.5 |
| 326 | `combo.targets: full throttle on the engine dyno makes torque: the V8 and the turbo V8` | Passed | 119.0 | 81.2 |
| 455 | `exhaust.a size typed on a three-pass muffler is not heard as a tick: idle and held at 3000 rpm` | Passed | 117.5 |  |
| 272 | `combo.switch 1 with each switch after it` | Passed | 117.4 | 71.9 |
| 233 | `combo.every choice and switch of spec.sound stepped while the V8 revs` | Passed | 108.4 | 106.0 |
| 235 | `combo.every switch flipped in the same block while the turbo six pulls in gear` | Passed | 107.5 | 117.0 |
| 240 | `combo.nightly fuzz: X-089's multi-valve heads with every valve at the bore under drives 200 and 206` | Passed | 106.3 | 93.8 |
| 332 | `combo.targets: traction control on a wet road holds the driven wheels' slip near its target` | Passed | 103.7 | 98.7 |
| 330 | `combo.targets: the soft and throttle limiters against a wheel that spins up in first on a wet road` | Passed | 102.8 | 84.9 |
| 1174 | `ui.frame.text.over.5.pictures` | Passed | 98.4 |  |
| 1171 | `ui.frame.text.over.2.pictures` | Passed | 95.3 |  |
| 1173 | `ui.frame.text.over.4.pictures` | Passed | 91.4 |  |
| 302 | `combo.switch 4 with each switch after it` | Passed | 85.3 | 121.7 |
| 336 | `combo.the archetype corpus: rotary-twin-13 through the tour` | Passed | 85.1 | 72.3 |
| 316 | `combo.switch 8 flipped on and off while the V8 pulls in gear` | Passed | 82.6 | 44.2 |
| 296 | `combo.switch 3 flipped on and off while the V8 pulls in gear` | Passed | 79.0 | 44.8 |
| 337 | `combo.the archetype corpus: small-block-57-carb through the tour` | Passed | 78.1 | 59.1 |
| 320 | `combo.switch 9 flipped on and off while the V8 pulls in gear` | Passed | 77.5 | 46.5 |
| 274 | `combo.switch 10 flipped on and off while the V8 pulls in gear` | Passed | 74.9 | 59.6 |
| 237 | `combo.fixed X-003: the new combustion and ECU together start the V8 at -20 C` | Passed | 73.1 | 11.2 |
| 329 | `combo.targets: the new turbo with either ECU makes boost; anti-lag and nitrous switched while it pulls` | Passed | 72.2 | 66.5 |
| 547 | `twostroke: engine: the builds: start, idle four-stroking, the band where the class has it` | Passed | 67.6 |  |
| 241 | `combo.nightly fuzz: X-089's reduction and corner 200 under their drives and the corner with its valve and runner under its bore` | Passed | 66.4 | 62.6 |
| 231 | `combo.every choice and switch of spec.fuel stepped while the V8 revs` | Passed | 66.0 | 72.5 |
| 317 | `combo.switch 8 flipped on and off while the turbo six pulls in gear` | Passed | 63.2 | 154.0 |
| 275 | `combo.switch 10 flipped on and off while the turbo six pulls in gear` | Passed | 59.6 | 35.0 |
| 333 | `combo.the archetype corpus: diesel-20-common-rail through the tour` | Passed | 59.4 | 46.6 |
| 327 | `combo.targets: launch control holds its speed on the new ECU and the new vehicle` | Passed | 59.3 | 59.6 |
| 321 | `combo.switch 9 flipped on and off while the turbo six pulls in gear` | Passed | 57.3 | 37.4 |
| 428 | `diesel.diesel governor: on its torque ceiling the engine ripples by little, the median of five copies` | Passed | 53.3 |  |
| 308 | `combo.switch 6 flipped on and off while the V8 pulls in gear` | Passed | 52.5 | 43.0 |
| 334 | `combo.the archetype corpus: economy-four-15 through the tour` | Passed | 51.2 | 42.1 |
| 426 | `diesel.diesel builds, full: each of D2's builds starts, idles, and makes power on the dyno` | Passed | 47.8 |  |
| 500 | `listen.the voices through Places: their share is the reference view's, no tone of theirs over the engine` | Passed | 47.5 |  |
| 232 | `combo.every choice and switch of spec.intake stepped while the V8 revs` | Passed | 47.0 | 56.0 |
| 187 | `calibration.boost.calibration boost: variable vanes past the surge line open (one state, no worse than a fixed nozzle)` | Passed | 45.3 |  |
| 1167 | `ui.build.overprint.near.pictures` | Passed | 42.1 |  |
| 525 | `sound.intake: with intake.model 1 the trumpets of individual throttle bodies are heard over a plenum's snorkel` | Passed | 37.8 |  |
| 457 | `exhaust.every packed pipe's pass is at or under unity, the sweep, in full` | Passed | 37.6 |  |
| 222 | `combo.decisions: each switch turned on while stopped reaches the engine it reaches at start: the default block 2 of 3` | Passed | 36.1 | 33.3 |
| 517 | `sound.engine: the pump through Places: every line of it masked, 10 dB under the engine's own third octave about it` | Passed | 34.0 |  |
| 458 | `exhaust.every random topology is passive, in full` | Passed | 30.2 |  |
| 627 | `vehicle.passive.engine: custom singles at their Spec's corners with each gearbox never run away` | Passed | 29.2 |  |
| 463 | `exhaust.the dual X with stubs and valves soaks, in full` | Passed | 29.1 |  |
| 643 | `vehicle.engine.nightly` | Passed | 29.1 |  |
| 462 | `exhaust.random topologies changed while running stay finite and bounded, in full` | Passed | 27.7 |  |
| 1342 | `shell.headless.economy` | Passed | 27.6 |  |
| 514 | `sound.engine: driven in third the gearbox whines at the constant mesh's 19 teeth; in neutral it does not` | Passed | 26.5 |  |
| 464 | `exhaust.the exhaust port's walls cool the gas, in full` | Passed | 26.1 |  |
| 489 | `listen.the auto level at the defaults: a free rev peaks at 0.3 to 0.6, the idle plainly heard, on builds far apart` | Passed | 25.8 |  |
| 217 | `combo.archetype turbo-v8-dual with nothing switched on through every scenario` | Passed | 24.5 | 23.2 |
| 1165 | `ui.build.dyno.unsteady.pictures` | Passed | 21.1 |  |
| 273 | `combo.switch 10 alone` | Passed | 20.8 | 12.9 |
| 423 | `diesel.diesel brake, full: the compression brake's retarding power rises with speed and with stages` | Passed | 20.6 |  |
| 916 | `ui.frame.pictures` | Passed | 20.4 |  |
| 291 | `combo.switch 2 alone` | Passed | 19.5 | 14.3 |
| 482 | `listen.loudness: the exhaust at full load is one level across the reference's layouts, computed` | Passed | 19.2 |  |
| 311 | `combo.switch 7 alone` | Passed | 19.2 | 21.9 |
| 515 | `sound.engine: levels at idle, each voice alone against the exhaust, A-weighted and in octaves from 250 Hz to 8 kHz` | Passed | 18.3 |  |
| 299 | `combo.switch 4 alone` | Passed | 17.7 | 30.6 |
| 373 | `core: geometry in place: a changed stroke or rod lands on the fresh start's engine to the bit` | Passed | 17.6 |  |
| 307 | `combo.switch 6 alone` | Passed | 16.7 | 13.4 |
| 319 | `combo.switch 9 alone` | Passed | 16.2 | 13.6 |
| 322 | `combo.switch 9 with each switch after it` | Passed | 15.7 | 13.3 |
| 1327 | `shell: the garage's library makes each whole build's curve in the background` | Passed | 15.4 |  |
| 211 | `combo.archetype small-four with nothing switched on through every scenario` | Passed | 14.4 | 15.5 |
| 342 | `combo.the switches reach the same decisions on the default block as on a block one cc larger` | Passed | 14.4 | 13.0 |
| 456 | `exhaust.every exhaust build plays, in full` | Passed | 14.3 |  |
| 511 | `sound.engine: a direct-injection engine's injectors tick while it is fuelled and stop on the overrun's fuel cut` | Passed | 14.1 |  |
| 1336 | `shell.headless.sim` | Passed | 13.5 |  |
| 1164 | `ui.build.bake.jump.pictures` | Passed | 13.5 |  |
| 196 | `calibration-na.a start on the engine dyno: diesels and a boosted engine fire and pull` | Passed | 13.1 |  |
| 641 | `vehicle.launch.nightly` | Passed | 10.6 |  |
| 510 | `sound.engine: a bike's own sequential box whines at its constant mesh's teeth on its input shaft; no final drive's` | Passed | 9.9 |  |
| 1392 | `shell.workspace.drive` | Passed | 9.9 |  |
| 1341 | `shell.headless.fault.expected` | Passed | 9.9 |  |
| 287 | `combo.switch 13 flipped on and off while the turbo six pulls in gear` | Skipped | 9.7 | 6.9 |
| 286 | `combo.switch 13 flipped on and off while the V8 pulls in gear` | Skipped | 9.4 | 7.1 |
| 1385 | `shell.workspace.engine` | Passed | 9.4 |  |
| 1388 | `shell.workspace.exhaust` | Passed | 9.3 |  |
| 290 | `combo.switch 14 with each switch after it` | Skipped | 9.1 | 6.0 |
| 461 | `exhaust.random exhaust topologies changed while the engine runs, in full` | Passed | 9.1 |  |
| 1386 | `shell.workspace.valves` | Passed | 8.8 |  |
| 631 | `vehicle.soak: ten minutes of random pedals, shifts and settings: finite and bounded` | Passed | 8.8 |  |
| 281 | `combo.switch 12 alone` | Skipped | 8.5 | 6.9 |
| 1394 | `shell.workspace.none` | Passed | 8.1 |  |
| 283 | `combo.switch 12 flipped on and off while the turbo six pulls in gear` | Skipped | 7.9 | 7.8 |
| 278 | `combo.switch 11 flipped on and off while the V8 pulls in gear` | Skipped | 7.9 | 6.9 |
| 284 | `combo.switch 12 with each switch after it` | Skipped | 7.8 | 7.3 |
| 177 | `bike.bike.soak: ten minutes of random riding stay finite and bounded` | Passed | 4.0 |  |
| 1310 | `shell: the reference starts, idles, revs and switches off from a ControlsFrame` | Passed | 3.7 |  |
| 812 | `ui.dyno.sheet.pictures` | Passed | 1.3 |  |
| 953 | `ui.garage.pictures` | Passed | 1.2 |  |
| 1041 | `ui.scope.pictures` | Passed | 0.9 |  |
| 963 | `ui.garage.view.pictures` | Passed | 0.4 |  |
