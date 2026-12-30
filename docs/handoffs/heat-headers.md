# The header's heat: the cold road, and the boost that waits (HEAT's card with N4; the lead, 30 Dec 20:50; AFTER the window)

Nothing built or filed. All runs are scratch copies of the simulator, one run each: `main` (b8aa4a4a); `main` with `heat-exhaust-walls` alone; "the 23" (the simulator's hunks of the whole window's order on `main`, on `main`'s build files, so no bake in it). Heat free, the application's warm start.

## 1. The cold header on the road is on `main`; the window does not bring it

`heat2.fm` and `exhaust.fm` cool every section by 20 + 4 x the car's speed, W/m2K, the header like the tailpipe. `heat-exhaust-walls` leaves that law alone. Sixth gear, 240 s at 97 km/h, then floored; the torque as it passes each speed, N m:

| car | tree | header's wall at the end of the cruise | 2500 rpm | 3000 | 3500 | 4500 |
|---|---|---|---|---|---|---|
| hot vee (its box set to a sequential) | `main` | 402 K | 397 | 668 | 710 | 677 |
| | walls alone | 398 | 398 | 694 | 702 | 676 |
| | the 23 | 398 | 398 | 731 | 715 | 697 |
| boxer | `main` | 430 | 214 | 245 | 373 | 385 |
| | walls alone | 429 | 215 | 246 | 374 | 386 |
| | the 23 | 429 | 215 | 248 | 381 | 396 |

No regression. The 23's gain at the top is the coolant's: with the heat held the three agree at 4500. (The vee's 3000 is on the steep of its boost: 668 to 731 there is not to be read closely.)

**What the wind costs the pull: little.** The 23 with no wind on the header alone (an upper bound):

| | wall after the cruise | 2500 | the most it gains anywhere |
|---|---|---|---|
| hot vee | 557 K for 398 | 402 for 398 | 3 % (2750 rpm) |
| boxer | 615 for 429 | 217 for 215 | 3 % (3500 rpm) |

So a header out of the wind is right to have, and to see glow, but it is NOT why a car pulls less than its dyno.

## 2. The boost that waits: VER-E's figures come out again, and the wait is the exhaust's walls alone

The 23, the hot vee held at 2000 rpm from 80 N m, floored (N m at 1, 2, 5, 10, 30, 60 s): 377, 412, 450, 456, 482, 494. Settling one slow heat each second:

| settled each second | 90 % of its last boost at |
|---|---|
| none | 86 s |
| the exhaust's | **8.7 s** |
| the intercooler's; the intake's | 85; 85 |

(VER-E's 115 s is on 90 % of a longer run's end.) The boxer at 3000 does NOT follow: 71 s without, 74 with, but to 99 kPa for 68.

**Which side is wrong? Both, by different faults.**

**(a) Mine: the header takes a large share of the gas's heat.** The gas's mean in the collector against the port's exit:

| | first second (cold wall) | after 160 s |
|---|---|---|
| hot vee, 2000 rpm: header 0.46 m x 8 | 1144 to 962 K: 21 % of what it holds over the air | 1253 to 1116: 14 % |
| boxer, 3000 rpm: 0.28 m x 4 | 1255 to 1148: 11 % | 1274 to 1202: 7 % |

- The hot vee's header is the longer, 0.46 m, where a real one's sits in the valley beside its turbos. Its build's note calls that length judgement.
- **Trial, the header's heat transfer at a third** (its factor 1.5 to 0.5; a trial, not a proposal): the vee's 5 s goes 450 to 498 N m, 10 s 456 to 544, its end 521 to 585, 90 % at 31 s for 86. The boxer: 99 kPa for 68, 90 % at 26.5 s for 71.
- *Not known, to be looked up:* a real manifold's loss at a step and settled; whether 1.5 for pulsing flow is right.

**(b) The turbine's: HALF OF IT IS STARVED, and it stands on its threshold.** On the four twin-scroll archetypes read or named before (the vee, the straight six, the flat-plane 3.9, the turbo four) the second scroll gets no gas: at full pedal the vee's houses stand at 1052 K and 285 K, the empty one under the outside's pressure (97 kPa; the flat-plane's 60). **Known since 23 December and mended on file: N2's `twin-scroll-feed.md`,** waiting for the owner's word and a new match.
- `tel.boost.turbineInTemp` shows the mean of the two: some 670 K where the gas is 1050. A wrong gauge on these builds, and nobody should judge the spool by it.
  **It goes with N2's series** (read in `n2-scroll-feed.patch`, `telemetry()`): a turbo fed by one collector shows its one house. The same lines mend two more that show the mean today: the turbine's inlet pressure and its ratio over the intake's (the vee at 2000: some 116 kPa shown for 135).
- The starved half flatters the low end: the same vee as one scroll, not matched again, makes 409 N m at 2000 for 521 and 526 at 2500 for 691; the turbo four at 1800 219 for 383. The wait then goes (it is off the steep), with the boost.
- So any tuning of the spool or the sizes on these four is on half a turbine. **The scroll's feed and its match come before the spool card on them;** the boxer (one scroll) is the clean engine to work on.

## The order, agreed by the lead (30 Dec 21:19), after the window

1. The owner's word on N2's twin-scroll series, and its match.
2. The header's loss: a source for a real manifold's, then the factor and the hot vee's length. It moves every turbo build's low end: a values bake.
3. The header out of the car's wind (the main pipe and the tail keep it), in the same patch.
4. N4's turbine side, read again on that.
