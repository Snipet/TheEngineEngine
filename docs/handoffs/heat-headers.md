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
- **Looked up since: section 3. The trial does not stand.**

**(b) The turbine's: HALF OF IT IS STARVED, and it stands on its threshold.** On the four twin-scroll archetypes read or named before (the vee, the straight six, the flat-plane 3.9, the turbo four) the second scroll gets no gas: at full pedal the vee's houses stand at 1052 K and 285 K, the empty one under the outside's pressure (97 kPa; the flat-plane's 60). **Known since 23 December and mended on file: N2's `twin-scroll-feed.md`,** waiting for the owner's word and a new match.
- `tel.boost.turbineInTemp` shows the mean of the two: some 670 K where the gas is 1050. A wrong gauge on these builds, and nobody should judge the spool by it.
  **It goes with N2's series** (read in `n2-scroll-feed.patch`, `telemetry()`): a turbo fed by one collector shows its one house. The same lines mend two more that show the mean today: the turbine's inlet pressure and its ratio over the intake's (the vee at 2000: some 116 kPa shown for 135).
- The starved half flatters the low end: the same vee as one scroll, not matched again, makes 409 N m at 2000 for 521 and 526 at 2500 for 691; the turbo four at 1800 219 for 383. The wait then goes (it is off the steep), with the boost.
- So any tuning of the spool or the sizes on these four is on half a turbine. **The scroll's feed and its match come before the spool card on them;** the boxer (one scroll) is the clean engine to work on.

## The order, agreed by the lead (30 Dec 21:19), after the window

1. The owner's word on N2's twin-scroll series, and its match.
2. The hot vee's header length, with a source. NOT the factor (section 3).
3. The header out of the car's wind (the main pipe and the tail keep it), in the same patch.
4. N4's turbine side, read again on that.

## 3. THE SOURCE: the header's factor must NOT be cut (30 Dec, the lead's 23:14; read this before N4's column "with the header's heat")

**My trial at a third is refuted. What is published puts the factor at 1.5 OR MORE.** Our law is Dittus and Boelter's for a steady flow in a pipe; the factor is what the pulses, bends and entrance add.

| source | what it says | how I read it |
|---|---|---|
| Condie and McEligot, SAE 950618 (1995): a V6's exhaust pipe, heated, the engine turned as an air pump | 3 to 8 times a modified Dittus-Boelter up to 1750 rpm; about 2 with STEADY flow from the same kind of manifold | the abstract |
| Malchow, Sorenson, Buckius, SAE 790309 (1979): the straight of a petrol engine's exhaust port | "due to the pulsing flow, about 50 % greater than given by steady flow correlations" | through Colorado State's course page (engr.colostate.edu/~allan/heat_trans/page9) |
| "Transient heat transfer modelling in automotive exhaust systems", IMechE 1997 | Nu = 0.0774 Re^0.769 for exhaust parts | a search's extract; its page not opened |
| Wendland, SAE 931085 (1993) | measured over ideal Nusselt about constant for each part | a search's extract |
| *Computation* 13 (2025) 223: a diesel's manifold, the wall's heat flux measured | steady pipe laws UNDERPREDICT it | the abstract |

**In our terms,** the hot vee's header at the first second (8 g/s a branch, Re 6100): the share-of-heat number NTU is 0.22 by Dittus and Boelter, 0.32 with our 1.5, 0.48 by the port law `portLoss()` already uses, 0.69 by the 1997 one. So 1.5 is at the LOW end, and 0.5 is a third of the least anybody measured. I have found nothing under 1.

**Not found:** a turbo petrol engine's measured loss from port to turbine, in per cent or kW; a pedal's step with a cold and a hot manifold; a hot vee's runner length. A 5.5 L marine diesel's WATER-COOLED manifold loses up to 47 kW (Chalmers thesis, figure 1.2): no guide for a dry one.

**What each choice does** (the 23, half-fed turbines as shipped, one run each):

| header | hot vee, 2000: N m at 5 s, 10 s, 160 s | boxer, 3000: 10 s, 160 s |
|---|---|---|
| as it is: 1.5, 0.46 m | 450, 456, 521 | 294, 336 |
| my trial: 0.5 | 498, 544, 585 | 331, 396 |
| the 1997 law: about 3.2 | 423, 427, 477 | 276, 302 |
| **1.5, the vee's header 0.21 m** | **492, 539, 593** | not touched |
| 3.2 and 0.21 m | 461, 488, 566 | not touched |

- **So the honest source makes the boxer's low end weaker, not stronger.** It is short of its boost for another reason than the header's heat.
- **On the hot vee the LENGTH does what the trial did.** 0.46 m is far from the engine: a hot vee is built to shorten the runners (BMW N63, Wikipedia: "decreases the exhaust runner length"). 0.21 m was MY GUESS, for the heat alone: section 4 does it whole.

**What falls:** N4's third column (`n4.md` 27 to 29) for the six, the flat-plane and the four rests on a factor nobody measured. **What stands:** the feed and the matches without it.

**What I propose:** no change of the factor in the turbo window. The header LENGTHS (section 4), with N2's feed and match. The header out of the wind on its own merits (at most 3 %).

## 4. THE HONEST LEVER: the turbo builds' headers are too LONG, and it is CONTENT, not the simulator (30 Dec 23:26)

**Where today's lengths come from:** no engine. Every turbo archetype but the rotary and the supercharged V8 says `headers` 0, which is 0.61 times its layout's length, and the layouts' lengths are a naturally aspirated engine's tubes (0.55 to 0.75 m, `layouts.fm:94`). The builds' own notes call it judgement. The result: 0.46 m on the hot vee, 0.43 the flat-plane, 0.37 the turbo four, 0.34 the straight six, 0.28 the boxer.

**What a log manifold's geometry gives.** Cylinders in a row a spacing apart, the turbo at the row's middle: the mean run along the head is ONE spacing for four cylinders, two thirds of one for three. The hot vee's class: 90 mm (Mercedes-AMG M177/M178, by its specification tables, a search's extract). With 50 to 80 mm out of the port (judgement): **some 0.14 to 0.17 m for four, 0.11 to 0.14 for three.** Not a measured manifold; I found none. Equal-length and cross-bank manifolds are longer: the flat-plane's class and the boxer's unequal headers are not logs.

**Tried whole:** a copy of each build with its own field `exhaust.primLen` at 0.17 m on every port, so the pulses move with it. The factor left at 1.5; the 23; turbines half-fed as shipped; from 80 N m, floored, the speed held; one run each:

| build, rpm | N m at 3, 5, 10 s: today | at 0.17 m | 90 % of its last boost at |
|---|---|---|---|
| hot vee, 2000 | 432, 450, 456 | 460, 502, 531 | 86 to 29 s |
| hot vee, 2500 | 602, 670, 675 | 676, 674, 681 | 4.6 to 2.9 |
| straight six, 1800 | 438, 463, 462 | **474, 544, 567** | 45 to 5.2 |
| turbo four, 1800 | 263, 275, 280 | **281, 307, 383** | 59 to 8.7 |
| flat-plane 3.9, 2500 | 420, 468, 544 | 407, 453, 529: WORSE, and 534 for 598 at 60 s | 11.8 to 9.5, of less |

- **It gives what my trial gave, and more on the six and the four, on a figure that can be defended.** The six's 567 stands beside N4's real 550.
- **The flat-plane loses:** its length helps it here, and its class carries tuned headers. Left as it is.
- **It is one field in a build's file.** No simulator patch, no other build touched, no census. It wants those builds' tables baked again.

**What it needs before it is a proposal:** a second hand on the geometry, better a measured manifold; the runs again with N2's feed and the match (made ON these lengths, not before); how it sounds (the pulses come closer together); the pull in sixth.

**So the turbo window, as I propose it:** N2's five; the lengths of the vee, the six and the four (and the other logs, each by its own bore spacing); the match on both; the values bake. The header out of the wind may ride along or wait: it is the only change of mine to the simulator, and worth 3 % at the most.
