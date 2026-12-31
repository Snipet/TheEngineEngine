# v4's night, entry by entry: the times (for K's reckoning of the long run)

Written by X, 31 Dec, from the ctest run file of v4's night (`run-v4-021613.txt`).
- **The tree:** F = b8aa4a4 + `c-economy-keys-classes-v2` + `c-prepare-lock-v2` + `c-after-first-v2` + v4 (6c267956):
  the OLD simulator, `sim` 45adf5c7.
- **How it ran:** every combo [nightly] ctest entry, `ctest -j4`, in one cloud container of 4 cores, nice'd, nothing
  else running. 02:16:13 to 05:05:47.
- "New in v4" marks the entries the tree's judge does not have. Every other entry exists in the tree, and its v4 time
  includes v4's copies (5, 15 or 40 per near row, seeded moments) and its references (80 copies for the 12
  combination references, 20 for the rest).
- **For comparison, read not reckoned:** the tree's judge's triple shards took 811 to 979 s on GitHub's runner tonight
  (K's table, `k-soak-1d41b0ad.md`). v4's take 1,400 to 1,930 s here, and K reckons this container 1.7 to 1.8 times
  quicker than that runner. So v4's shards would be some three times the tree's there. The reckoning is K's.

| # | Entry | Result | Seconds | New in v4 |
|---:|---|---|---:|---|
| 243 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 1 of 16` | Passed | 1928.8 |  |
| 245 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 11 of 16` | Passed | 1871.5 |  |
| 246 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 12 of 16` | Passed | 1812.6 |  |
| 248 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 14 of 16` | Passed | 1621.5 |  |
| 253 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 4 of 16` | Passed | 1591.5 |  |
| 249 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 15 of 16` | Passed | 1517.6 |  |
| 252 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 3 of 16` | Passed | 1510.8 |  |
| 251 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 2 of 16` | Passed | 1444.4 |  |
| 331 | `combo.the archetype corpus: every build of content/builds/archetypes through the tour` | Passed | 1443.3 |  |
| 250 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 16 of 16` | Passed | 1424.4 |  |
| 244 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 10 of 16` | Passed | 1310.3 |  |
| 255 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 6 of 16` | Passed | 1273.6 |  |
| 256 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 7 of 16` | Passed | 1091.7 |  |
| 257 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 8 of 16` | Passed | 1013.6 |  |
| 247 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 13 of 16` | Passed | 988.0 |  |
| 258 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 9 of 16` | Passed | 982.1 |  |
| 254 | `combo.nightly: every triple of switches on every archetype through the tour and the pull: shard 5 of 16` | Passed | 977.0 |  |
| 212 | `combo.archetype turbo-v8-dual with every switch on through every scenario` | Passed | 778.9 |  |
| 200 | `combo.a handful of pairs where packages meet: fuel and ECU then boost and exhaust then ECU and car` | Passed | 640.5 |  |
| 260 | `combo.shipped builds on the pull: the kei 660 then the three-cylinder 1.0 then the boxer four then the flat-plane V8` | Passed | 594.5 |  |
| 199 | `combo.a build loaded over another while it runs: V8 then small four then large diesel then turbo six then V8` | Passed | 558.3 |  |
| 198 | `combo.a build loaded over another while it runs with every switch on` | Passed | 556.9 |  |
| 259 | `combo.nightly: the warm idle on every archetype, with nothing on and with each switch alone` | Passed | 436.8 | yes |
| 214 | `combo.archetype v8 with every switch on through every scenario` | Passed | 411.4 |  |
| 203 | `combo.archetype large-diesel with every switch on through every scenario` | Passed | 392.9 |  |
| 241 | `combo.nightly fuzz: seeds 250 to 299 random and at the corners for ten seconds each` | Passed | 311.3 |  |
| 242 | `combo.nightly soak: every switch on and the turbo V8 driven at random for ten minutes` | Passed | 294.9 |  |
| 211 | `combo.archetype turbo-v8-dual through the tour with nothing switched on and with every switch on` | Passed | 294.6 |  |
| 238 | `combo.nightly fuzz: seeds 100 to 149 random and at the corners for ten seconds each` | Passed | 289.9 |  |
| 206 | `combo.archetype small-four with every switch on through every scenario` | Passed | 289.4 |  |
| 240 | `combo.nightly fuzz: seeds 200 to 249 random and at the corners for ten seconds each` | Passed | 286.8 |  |
| 239 | `combo.nightly fuzz: seeds 150 to 199 random and at the corners for ten seconds each` | Passed | 261.6 |  |
| 202 | `combo.archetype large-diesel through the tour with nothing switched on and with every switch on` | Passed | 241.6 |  |
| 302 | `combo.switch 5 with each switch after it` | Passed | 214.5 |  |
| 222 | `combo.every choice and switch of spec.car stepped while the V8 revs` | Passed | 194.3 |  |
| 321 | `combo.targets: full throttle on the engine dyno makes torque with every switch on: every archetype` | Passed | 189.3 |  |
| 297 | `combo.switch 4 flipped on and off while the turbo six pulls in gear` | Passed | 173.1 |  |
| 223 | `combo.every choice and switch of spec.ecu stepped while the V8 revs` | Passed | 171.9 |  |
| 301 | `combo.switch 5 flipped on and off while the turbo six pulls in gear` | Passed | 168.9 |  |
| 209 | `combo.archetype turbo-six with every switch on through every scenario` | Passed | 162.5 |  |
| 336 | `combo.the judge reads an event after the copies have grown by the count they have` | Passed | 156.3 | yes |
| 320 | `combo.targets: a one-second key starts every archetype with nothing and everything on` | Passed | 154.9 |  |
| 313 | `combo.switch 8 flipped on and off while the turbo six pulls in gear` | Passed | 154.0 |  |
| 224 | `combo.every choice and switch of spec.engine stepped while the V8 revs` | Passed | 141.2 |  |
| 216 | `combo.decisions: each switch turned on while stopped and every switch loaded over: the V8 and the turbo six` | Passed | 134.2 |  |
| 264 | `combo.switch 0 with each switch after it` | Passed | 133.4 |  |
| 290 | `combo.switch 2 with each switch after it` | Passed | 132.8 |  |
| 327 | `combo.targets: traction control on a wet road from rolling: more speed and the slip near its target` | Passed | 127.9 |  |
| 262 | `combo.switch 0 flipped on and off while the V8 pulls in gear` | Passed | 125.3 |  |
| 298 | `combo.switch 4 with each switch after it` | Passed | 121.7 |  |
| 231 | `combo.every switch flipped in the same block while the turbo six pulls in gear` | Passed | 117.0 |  |
| 221 | `combo.every choice and switch of spec.boost stepped while the V8 revs` | Passed | 113.6 |  |
| 229 | `combo.every choice and switch of spec.sound stepped while the V8 revs` | Passed | 106.0 |  |
| 220 | `combo.decisions: with each switch on the default block's torque lies on its size line` | Passed | 102.3 |  |
| 267 | `combo.switch 1 flipped on and off while the turbo six pulls in gear` | Passed | 99.7 |  |
| 328 | `combo.targets: traction control on a wet road holds the driven wheels' slip near its target` | Passed | 98.7 |  |
| 230 | `combo.every choice and switch of spec.valve stepped while the V8 revs` | Passed | 95.7 |  |
| 236 | `combo.nightly fuzz: X-089's multi-valve heads with every valve at the bore under drives 200 and 206` | Passed | 93.8 |  |
| 226 | `combo.every choice and switch of spec.exhaust stepped while the V8 revs` | Passed | 90.3 |  |
| 324 | `combo.targets: the fuel-cut and spark-cut limiters against a wheel that spins up in first on a wet road` | Passed | 88.0 |  |
| 306 | `combo.switch 6 with each switch after it` | Passed | 87.7 |  |
| 335 | `combo.the archetype corpus: v12-65 through the tour` | Passed | 86.6 |  |
| 294 | `combo.switch 3 with each switch after it` | Passed | 86.3 |  |
| 326 | `combo.targets: the soft and throttle limiters against a wheel that spins up in first on a wet road` | Passed | 84.9 |  |
| 322 | `combo.targets: full throttle on the engine dyno makes torque: the V8 and the turbo V8` | Passed | 81.2 |  |
| 319 | `combo.targets: a dog box's upshifts cut and its downshifts blip on the new ECU` | Passed | 77.0 |  |
| 337 | `combo.the judge takes an event over its bound through its third stage to red` | Passed | 76.9 | yes |
| 266 | `combo.switch 1 flipped on and off while the V8 pulls in gear` | Passed | 76.2 |  |
| 227 | `combo.every choice and switch of spec.fuel stepped while the V8 revs` | Passed | 72.5 |  |
| 332 | `combo.the archetype corpus: rotary-twin-13 through the tour` | Passed | 72.3 |  |
| 268 | `combo.switch 1 with each switch after it` | Passed | 71.9 |  |
| 334 | `combo.the archetype corpus: twin-turbo-hot-vee-v8-40 through the tour` | Passed | 71.5 |  |
| 225 | `combo.every choice and switch of spec.env stepped while the V8 revs` | Passed | 68.3 |  |
| 325 | `combo.targets: the new turbo with either ECU makes boost; anti-lag and nitrous switched while it pulls` | Passed | 66.5 |  |
| 201 | `combo.a truck pulls away in its low slot: the tractor through the pull, in one gear` | Passed | 63.0 |  |
| 237 | `combo.nightly fuzz: X-089's reduction and corner 200 under their drives and the corner with its valve and runner under its bore` | Passed | 62.6 |  |
| 270 | `combo.switch 10 flipped on and off while the V8 pulls in gear` | Passed | 59.6 |  |
| 323 | `combo.targets: launch control holds its speed on the new ECU and the new vehicle` | Passed | 59.6 |  |
| 296 | `combo.switch 4 flipped on and off while the V8 pulls in gear` | Passed | 59.4 |  |
| 232 | `combo.fixed X-001: the custom engine over the default build, its geometry at the Spec's defaults, starts and runs` | Passed | 59.2 |  |
| 333 | `combo.the archetype corpus: small-block-57-carb through the tour` | Passed | 59.1 |  |
| 228 | `combo.every choice and switch of spec.intake stepped while the V8 revs` | Passed | 56.0 |  |
| 289 | `combo.switch 2 flipped on and off while the turbo six pulls in gear` | Passed | 53.5 |  |
| 293 | `combo.switch 3 flipped on and off while the turbo six pulls in gear` | Passed | 52.7 |  |
| 288 | `combo.switch 2 flipped on and off while the V8 pulls in gear` | Passed | 47.1 |  |
| 329 | `combo.the archetype corpus: diesel-20-common-rail through the tour` | Passed | 46.6 |  |
| 316 | `combo.switch 9 flipped on and off while the V8 pulls in gear` | Passed | 46.5 |  |
| 300 | `combo.switch 5 flipped on and off while the V8 pulls in gear` | Passed | 46.1 |  |
| 292 | `combo.switch 3 flipped on and off while the V8 pulls in gear` | Passed | 44.8 |  |
| 312 | `combo.switch 8 flipped on and off while the V8 pulls in gear` | Passed | 44.2 |  |
| 304 | `combo.switch 6 flipped on and off while the V8 pulls in gear` | Passed | 43.0 |  |
| 308 | `combo.switch 7 flipped on and off while the V8 pulls in gear` | Passed | 42.9 |  |
| 330 | `combo.the archetype corpus: economy-four-15 through the tour` | Passed | 42.1 |  |
| 263 | `combo.switch 0 flipped on and off while the turbo six pulls in gear` | Passed | 39.1 |  |
| 309 | `combo.switch 7 flipped on and off while the turbo six pulls in gear` | Passed | 37.8 |  |
| 310 | `combo.switch 7 with each switch after it` | Passed | 37.6 |  |
| 317 | `combo.switch 9 flipped on and off while the turbo six pulls in gear` | Passed | 37.4 |  |
| 208 | `combo.archetype turbo-six through the tour with nothing switched on and with every switch on` | Passed | 36.3 |  |
| 271 | `combo.switch 10 flipped on and off while the turbo six pulls in gear` | Passed | 35.0 |  |
| 305 | `combo.switch 6 flipped on and off while the turbo six pulls in gear` | Passed | 34.9 |  |
| 218 | `combo.decisions: each switch turned on while stopped reaches the engine it reaches at start: the default block 2 of 3` | Passed | 33.3 |  |
| 295 | `combo.switch 4 alone` | Passed | 30.6 |  |
| 217 | `combo.decisions: each switch turned on while stopped reaches the engine it reaches at start: the default block 1 of 3` | Passed | 29.9 |  |
| 219 | `combo.decisions: each switch turned on while stopped reaches the engine it reaches at start: the default block 3 of 3` | Passed | 23.9 |  |
| 210 | `combo.archetype turbo-six with nothing switched on through every scenario` | Passed | 23.2 |  |
| 213 | `combo.archetype turbo-v8-dual with nothing switched on through every scenario` | Passed | 23.2 |  |
| 314 | `combo.switch 8 with each switch after it` | Passed | 22.7 |  |
| 215 | `combo.archetype v8 with nothing switched on through every scenario` | Passed | 22.6 |  |
| 307 | `combo.switch 7 alone` | Passed | 21.9 |  |
| 234 | `combo.fuzz: random Specs inside the ranges with seeds 1 to 6 and six seconds of random driving each` | Passed | 21.1 |  |
| 235 | `combo.fuzz: the ranges' corners with seeds 1 to 6 and six seconds of random driving each` | Passed | 17.2 |  |
| 204 | `combo.archetype large-diesel with nothing switched on through every scenario` | Passed | 16.2 |  |
| 265 | `combo.switch 1 alone` | Passed | 16.2 |  |
| 207 | `combo.archetype small-four with nothing switched on through every scenario` | Passed | 15.5 |  |
| 299 | `combo.switch 5 alone` | Passed | 15.5 |  |
| 311 | `combo.switch 8 alone` | Passed | 14.4 |  |
| 287 | `combo.switch 2 alone` | Passed | 14.3 |  |
| 315 | `combo.switch 9 alone` | Passed | 13.6 |  |
| 303 | `combo.switch 6 alone` | Passed | 13.4 |  |
| 318 | `combo.switch 9 with each switch after it` | Passed | 13.3 |  |
| 338 | `combo.the switches reach the same decisions on the default block as on a block one cc larger` | Passed | 13.0 |  |
| 269 | `combo.switch 10 alone` | Passed | 12.9 |  |
| 291 | `combo.switch 3 alone` | Passed | 12.4 |  |
| 261 | `combo.switch 0 alone` | Passed | 12.4 |  |
| 233 | `combo.fixed X-003: the new combustion and ECU together start the V8 at -20 C` | Passed | 11.2 |  |
| 205 | `combo.archetype small-four through the tour with nothing switched on and with every switch on` | Passed | 11.0 |  |
| 279 | `combo.switch 12 flipped on and off while the turbo six pulls in gear` | Skipped | 7.8 |  |
| 280 | `combo.switch 12 with each switch after it` | Skipped | 7.3 |  |
| 285 | `combo.switch 14 alone` | Skipped | 7.1 |  |
| 282 | `combo.switch 13 flipped on and off while the V8 pulls in gear` | Skipped | 7.1 |  |
| 284 | `combo.switch 13 with each switch after it` | Skipped | 7.0 |  |
| 278 | `combo.switch 12 flipped on and off while the V8 pulls in gear` | Skipped | 7.0 |  |
| 276 | `combo.switch 11 with each switch after it` | Skipped | 6.9 |  |
| 274 | `combo.switch 11 flipped on and off while the V8 pulls in gear` | Skipped | 6.9 |  |
| 277 | `combo.switch 12 alone` | Skipped | 6.9 |  |
| 283 | `combo.switch 13 flipped on and off while the turbo six pulls in gear` | Skipped | 6.9 |  |
| 272 | `combo.switch 10 with each switch after it` | Passed | 6.9 |  |
| 275 | `combo.switch 11 flipped on and off while the turbo six pulls in gear` | Skipped | 6.9 |  |
| 281 | `combo.switch 13 alone` | Skipped | 6.7 |  |
| 273 | `combo.switch 11 alone` | Skipped | 6.5 |  |
| 286 | `combo.switch 14 with each switch after it` | Skipped | 6.0 |  |

141 entries; the sum of their times 37009 s (10.28 h of one lane); the night ran 4 abreast, 02:16:13 to 05:05:47 (2 h 49 min).
