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
| straight six, 1800 (NOT TO BE QUOTED: VER-E reads 518, 532 and 18 s; it stands between two states there, 500 or 562 N m) | 438, 463, 462 | 474, 544, 567 | 45 to 5.2 |
| turbo four, 1800 | 263, 275, 280 | **281, 307, 383** | 59 to 8.7 |
| flat-plane 3.9, 2500 | 420, 468, 544 | 407, 453, 529: WORSE, and 534 for 598 at 60 s | 11.8 to 9.5, of less |

- **It gives what my trial gave, and more on the six and the four, on a figure that can be defended.** The six's 567 stands beside N4's real 550.
- **The flat-plane loses:** its length helps it here, and its class carries tuned headers. Left as it is.
- **It is one field in a build's file.** No simulator patch, no other build touched, no census. It wants those builds' tables baked again.

**What it needs before it is a proposal:** a second hand on the geometry, better a measured manifold; the runs again with N2's feed and the match (made ON these lengths, not before); how it sounds (the pulses come closer together); the pull in sixth.

**So the turbo window, as I propose it:** N2's five; the lengths of the vee, the six and the four (and the other logs, each by its own bore spacing); the match on both; the values bake. The header out of the wind may ride along or wait: it is the only change of mine to the simulator, and worth 3 % at the most.

## 5. The lead's 23:26, answered as far as tonight goes (VER-E: read your own geometry first, not sections 4 and 5)

**(2) What the field is: THERE IS A SECOND PIPE NOBODY COUNTED.** From the valve to the wheel the model has, in `slots.fm`:

| part | field | today on every turbo archetype |
|---|---|---|
| the port | none (its heat alone, 1.6 port diameters, `portLoss()`) | no length in the waves |
| the primary, one a port | `exhaust.primLen` [a port], 0: the layout's | 0.28 to 0.46 m: the table below |
| **the pipe after the collector, UP TO the turbine's housing** | **`exhaust.colLen` [a collector], 0: 0.38 m** | **0.38 m, on all of them** |
| the housing | `boost.housingVolume`, 0: from the wheel and the A/R | a volume, no pipe |

The housing's junction is on the FAR end of the collector's pipe (`slots.fm:559`), and the main pipe begins at the wheel's outlet. So nothing is counted twice, and shortening `primLen` alone leaves 0.38 m that no log manifold has. The heat follows both fields. **Port to turbine today, m:**

| boxer | V6, both sixes, the threes, tractor | turbo four, 2.0 diesel | five | flat-plane | rotary | hot vee |
|---|---|---|---|---|---|---|
| 0.66 | 0.72 | 0.75 | 0.78 | 0.81 | 0.83 | 0.84 |

**Both pipes short, tried** (`colLen` 0.06 m; the primaries by section 4's rule: 0.16 for a row of four, 0.13 for three; the 23, half-fed; one run each; N m at 3, 5, 10 s; when it is at 90 % of its last boost):

| build, rpm | today | the collector's pipe alone | both |
|---|---|---|---|
| hot vee, 2000 | 432, 450, 456; 86 s | 438, 466, 480; 51 | 472, 508, 535; **9.6** |
| straight six, 1800 | 438, 463, 462; 45 | 476, 505, 508; 24 | 543, 563, 566; **3.2** |
| turbo four, 1800 | 263, 275, 280; 59 | 274, 287, 311; 20 | 286, 326, 377; **6.7** |
| flat-plane, 2500 | 420, 468, 544 | 415, 461, 522 | 383, 414, 438: worse |
| boxer, 3000 (its headers left at 0.28) | 268, 284, 294; 60 to 71 | 265, 281, 295; 39 | not a case |

Real engines of these kinds take some 1.5 to 3 s (the lead's figure): the six is there; the vee, half-fed, is not, and still ends at 554 for a real 700: a length does not mend that.

**(3) What it does to the sound: a first look** (both pipes short, the application's listener, warm; idle 10 s, then 3000 rpm floored 10 s; new less old, dB; one run each):

| | 31 Hz | 63 | 125 | 250 | 500 | 1 k | 2 k | 4 k | 8 k | A-weighted |
|---|---|---|---|---|---|---|---|---|---|---|
| vee, idle | +1.8 | +0.5 | +2.4 | +0.3 | +0.7 | +0.1 | +2.2 | +1.4 | -0.4 | +0.6 |
| vee, 3000 | +2.4 | +5.0 | +4.7 | +2.7 | -1.8 | -2.3 | -0.8 | -1.5 | -1.3 | -0.2 |
| six, idle | -0.9 | +1.5 | -3.1 | +2.7 | +1.7 | -2.8 | +1.6 | +0.4 | +2.0 | +0.2 |
| six, 3000 | -0.3 | +3.9 | +3.6 | +2.8 | -4.3 | -2.0 | -0.5 | -1.5 | -0.3 | +1.3 |
| four, idle | -0.6 | +1.4 | -2.4 | -2.8 | +2.6 | -3.2 | +1.7 | +2.2 | +1.3 | 0.0 |
| four, 3000 | -0.2 | +2.2 | +3.4 | +3.1 | -2.4 | -2.6 | -2.0 | -2.6 | -2.4 | -1.3 |

- **Floored, all three are deeper:** 2 to 5 dB more from 63 to 250 Hz, 2 to 4 less at 500 and 1000. As loud, within 1.3 dB. A person will hear it. At idle the changes go both ways.
- **The idle and the start do not move:** 650, 650 and 750 rpm, the swing the same within 0.1 rpm, the first start in 0.24 to 0.30 s, old and new.
- **At 3000 floored:** the vee 735 to 730 N m, the six 557 to 579, **the four 344 to 317**, its knock retard 13.0 to 14.8 degrees on a table baked for the old pipes (the six's 11.1 to 9.8). So the tables must be baked before the top is judged.
- *Not done, and not before the lengths are two hands':* the census, the goldens by name, the tables, the pull in sixth.

**(5) The flat-plane, left alone, with its source's line:** Ferrari's page on the 488 GTB (ferrari.com/en-US/auto/488-gtb, a search's extract) gives its exhaust headers "longer, equal-length tubing". So its class has long tubes by its maker's word, and shortening it loses torque here.

## 6. Laid beside VER-E's geometry (the lead's 23:30; written before it had read section 4)

**AGREED: two pipes in series, `primLen` and then `colLen`, 0.38 m whatever the engine.** Found by both hands from `slots.fm`, separately (section 5). **And VER-E is right on a point I had missed: the model's primary begins at the VALVE,** the port in the head having heat but no length. So the port's own 60 to 100 mm belong in `primLen`, and my 0.13 to 0.16 m left them out.

**The whole path, valve to housing, m:**

| | VER-E's range | mine, the port now counted | today |
|---|---|---|---|
| hot vee, a row of four | 0.17 to 0.30 | 0.26 | 0.84 |
| straight six, two rows of three | 0.14 to 0.27 | 0.23 | 0.72 |
| turbo four, its manifold cast into the head | 0.15 to 0.25 | 0.20 | 0.75 |

Mine: the port 0.08; along the row one bore spacing for four (0.09) or two thirds for three (0.06); 0.03 to 0.04 out from the head to the log; the housing's neck 0.05 to 0.06. For the four, whose log is in the head, no run out from it and a shorter port. All rule and judgement: neither of us found a measured manifold.

**How to split it, proposed:** `colLen` is the housing's inlet neck, from where the runs have met to the volute: **0.06 m on every log**, since the log itself is already the "collector". `primLen` is all the rest: **vee 0.20, six 0.17, four 0.14.** The log's own bore has a field, `colVol` (a chamber at the collector): left at 0, not tried.

**How much the choice inside VER-E's range matters** (`colLen` 0.06, `primLen` the rest; the 23, half-fed; one run each):

| build, rpm | end of the range | N m at 3, 5, 10 s | 90 % of its last boost at | 3000 floored, N m (as shipped) |
|---|---|---|---|---|
| hot vee, 2000 | short, 0.17 | 475, 518, 539 | 8.2 s | 728 (735) |
| | long, 0.30 | 464, 496, 524 | 15.4 | 732 |
| straight six, 1800 | short, 0.14 | 563, 567, 565 | 2.8 | 580 (557) |
| | long, 0.27 | 512, 566, 569 | 3.6 | 576 |
| turbo four, 1800 | short, 0.15 | 286, 325, 374 | 6.6 | 302 (344) |
| | long, 0.25 | 287, 322, 379 | 7.1 | 322 |

**So the low end does not hang on the last centimetre:** against today's 86, 45 and 59 s, both ends of the range tell the same story. The four's top at 3000 does feel it, on a table not yet baked for either.

**Which pipe does what to the sound,** 3000 rpm floored, new less old, dB, 63 / 125 / 250 / 500 / 1000 Hz:

| | the primary alone (0.17) | the collector's pipe alone (0.06) | both, the long end | both, the short end |
|---|---|---|---|---|
| vee | +3.0 +2.4 +1.2 +3.7 -0.8 | +1.6 +0.9 -1.3 -1.0 -0.5 | +4.2 +3.4 +1.2 -1.7 -1.0 | +5.5 +5.6 +3.8 -2.0 -2.5 |
| six | +1.7 +1.0 +0.7 +0.2 -0.5 | +1.8 +1.1 0.0 -4.5 -0.7 | +3.2 +2.5 +1.6 -4.4 -0.4 | +4.3 +4.4 +3.6 -4.1 -1.9 |
| four | +1.0 +1.8 +1.8 +2.1 -1.0 | +1.0 +1.1 +0.2 -1.3 -0.5 | +2.5 +3.1 +2.6 -2.2 -1.9 | +2.9 +4.2 +4.2 -2.8 -3.6 |

The shorter the whole, the deeper the note. The long end changes it least, one more reason to lean to it.

**The unblown builds' 0.38 m, only said:** there it is no path to a turbine but the pipe between the merge and the main pipe, which begins behind it. It reads as a tubular header's collector and front pipe, and splits one long pipe in two. I see nothing wrong in it and have not looked for a source. Not to be touched in this.

## 7. The lead's 23:40: what is owed before this is a proposal (30 Dec, by 23:48 UTC; VER-E agreed the three lengths, vee, six and four, at 23:43: two rules agreeing, no measurement)

**Every length below: by rule and judgement, no measured manifold.** Provisional until VER-E's yes.

### (1) The shortest pipe: nothing clamps, at any rate the application offers

The engine runs at 96 kHz inside, or 48 in Economy; the device's rate (44.1, 48, 96) sets only the listener's last step (read: `engine.fm` `setupAll`). A pipe is a delay with a fraction, held to at least 2 samples (`duct.fm` `setDelay`), said nowhere. Read from the turbo four running floored, samples:

| | 2000 rpm | 5500 rpm, the hottest | the least a strong pulse can make it (its law, at the most 1.56 times quicker) |
|---|---|---|---|
| `colLen` 0.06, 96 kHz | 8.8 | 8.1 | 5.2 |
| `colLen` 0.06, Economy | 4.4 | 4.1 | **2.6, still over the 2** |
| `primLen` 0.14, 96 kHz / Economy | 19.1 / 9.6 | 17.7 / 8.8 | 11.3 / 5.7 |

So 0.06 m may stand. **RULE, beside every length: NO NECK (`colLen`) UNDER 0.05 m.** Under 0.046 a strong pulse in Economy meets the stop, and nothing says so.

**The same engine in Economy?** N m at 3, 5, 10 s, 90 % of the last boost, floored as before:

| build, rpm | 96 kHz | Economy | Economy, today's pipes |
|---|---|---|---|
| vee, 2000 | 468, 503, 529; 9.6 s | 472, 513, 539; 9.2 | 437, 456, 478; 29 |
| six, 1800 | 530, 568, 566; 3.3 | 542, 564, 568; 3.1 | 444, 472, 473; 19 |
| four, 1800 | 288, 325, 377; 6.6 | 295, 348, 375; 5.5 | 267, 282, 299; 28 |

Within 2 % but the four's 7 % at 5 s, on the steep of its boost. Economy comes up a little sooner, with today's pipes too (the four's 299 for 280 at 10 s). The note in Economy: section 8.

### (2) The other turbo builds: a length each, and each run

`primLen` = the port, the run out, and the mean run along the row (one spacing for four, two thirds for three, 1.2 for five, 1.5 for six into one); `colLen` 0.06 (the tractor 0.07). Bore spacings by rule from the bores.

| build, rpm | `primLen` + `colLen`, m | today, m | N m at 3, 10, 60 s: today | with it | boost's swing, kPa: today, with it |
|---|---|---|---|---|---|
| 2.0 diesel, 1750 | 0.20 + 0.06 | 0.75 | 245, 238, 250 | 265, 248, 257 | 8.7, 9.4 |
| pickup diesel, 1300 | 0.32 + 0.06 | 0.72 | 721, 821, 852 | 773, 869, 882 | 8.6, 9.1 |
| tractor, 1000 | 0.42 + 0.07 | 0.72 | 1892, 2572, 2549 | 1963, 2510, 2552 | 0.9, 1.1 |
| V6 pickup, 1800 | 0.185 + 0.06 | 0.72 | 414, 421, 426 | 450, 457, 467 | 0.2, 0.2 |
| five, 2500 | 0.22 + 0.06 | 0.78 | 238, 233, 234 | 268, 266, 267 | 0.4, 0.4 |
| three, 2000 (CORRECTED by VER-E: section 9) | **0.10 + 0.06** | 0.72 | 109, 110, 111 | 120, 121, 122 | 1.8, 2.5 |
| kei, 3500 | 0.14 + 0.06 | 0.72 | 95, 94, 95 | 96, 96, 96 | 2.1, 1.9 |
| rotary, 3000 | 0.17 + 0.06 | 0.83 | 305, 307, 311 | 316, 317, 316 | 3.2, 0.4 |

- **The boxer and the flat-plane are left:** their classes carry long tubes (the boxer's unequal headers are its point; the flat-plane's by its maker's word).
- **The petrols on their threshold gain most:** the V6 and the five 9 to 14 %, the three 10. The kei and the rotary hardly move.
- **The diesels gain 3 to 6 % and still flutter as they did:** N4's vanes were tuned on the long pipes, and whether they hunt on these is N4's to read, with N4's patches. These rows are without them.
- One run each. 80 N m before the step, but the big diesels (77 to 98, and 5 to 11 on the tractor).

### (3) For the owner's ear, in the application as it is on `main`

**Four build files, ready,** in `docs/handoffs/probes/headers-listen/`: `four-proposed.json`, `four-long-end.json`, `six-proposed.json`, `six-long-end.json`. The shipped builds with these two fields and their name changed. Loaded and played headless on `main`'s simulator (idle, a blip, floored at 1500, 3000 and 3500 rpm): no fault, peaks within 0.15.

1. **Ctrl+O** (Cmd+O on a Mac): the shipped build first, `content/builds/archetypes/turbo-four-20-gdi.json`; later the two files. The six: `straight-six-twin-turbo-30.json`.
2. **Return** starts it. Listen to 5 s of idle, then tap **W** twice.
3. **DYNO**: an engine run in steps, 1500 to 3500 rpm, dwell 5 s, pedal 1: **START RUN**. It passes 3000 at its fourth step.
4. The next file, and the same again. The program may say its knock table is old: it is, it was baked for the long pipes. Leave it for a first listen.

**By hand instead, on EXHAUST:** click a primary, then **Primary length**, and type `140 mm`; every cylinder's is its own (four on the four, six on the six). Click the collector, then **Collector pipe length**, `60 mm` (two on the six). The range is 0 to 3 m and 0 to 1.5 m; **0 is not "none" but the layout's**. A value may be typed with its unit, dragged or wheeled.

**Heard by the meter on `main`,** less today's, dB, 63 / 125 / 250 / 500 / 1000 / 2000 Hz:

| | idle | 3000 floored |
|---|---|---|
| four, proposed | +1.3 -2.8 -3.3 +4.0 -3.3 +0.6 | +4.2 +3.7 +4.8 -2.9 -2.5 -1.9 |
| four, the long end | +1.4 -2.0 -1.7 +2.5 -0.1 +1.4 | +1.6 +3.2 +3.9 -2.6 -1.7 -1.4 |
| six, proposed | +0.8 -3.8 +1.9 +1.0 -2.6 +1.0 | +4.0 +3.1 +1.8 -4.0 -1.9 +0.5 |
| six, the long end | +0.3 -4.4 +1.5 +0.2 -0.4 +1.2 | +3.6 +2.7 +1.4 -4.3 -0.1 -0.3 |

**The manual is behind the program:** `docs/manual/workspaces/exhaust.md` opens with "the builder's settings change the drawing ... but not the sound or the power". On these builds they change both. P's page, told to the lead.

## 8. (4), begun: the vee, the six and the four (30 Dec, by 23:55 UTC)

**The note in Economy: the pipes do the same to it.** New less old agrees between 96 kHz and Economy within 0.7 dB in every octave from 31 Hz to 8 kHz floored at 3000 rpm, within 1.0 at idle. Economy itself, on the new pipes against 96 kHz: floored within 0.7 dB to 4 kHz, 1.9 to 2.6 less at 8 kHz, as on today's pipes (1.7 to 2.6).

**The census, by construction:** the change is content, so a file whose text does not change cannot move. **Six of the 306 do:** the three archetypes and the three `parts/engines/` of the same names (the engine part carries the exhaust). It is written in `content/builds/archetypes/generate.py`, which makes both, never in the files by hand. The other parts of these names (cams, turbos, tunes) carry no exhaust.

**What opens these builds by name, so must be read again** (searched, not run):

| | which of the three |
|---|---|
| targets: `content/validation/archetypes/`, its `scenarios/qm/` | all: torque, power, the quarter mile |
| `tests/host/EngineTest.cpp` (`host.sim.cases`, `host.sim.bakes`), `LoaderTest.cpp` | six, four; four |
| `tests/sim/calibration/boost/GateTest.cpp`, its harness | six, four; four |
| `tests/sim/calibration/na/` `WarmStartTest`, `StartTest` | all; four |
| `tests/sim/core/` `EngineTest`, `GearsTest`, `GeometryInPlaceTest` | four; four; vee, four |
| `tests/sim/exhaust/` `EngineTest`, `ValveTest` | six, four; all |
| `tests/sim/combo/` `ComboTest`, `LeverTest` | vee |
| `tests/ui/build/` (text, overprint, listening) | all: the page would show two lengths typed where it shows the layout's |

Which of them hold a number that moves is known only by running them, on the tree they land on.

**The tables:** the three's knock limits and cam maps are baked for the old pipes (`data/bake-maps.json`, `cam-maps.json`): all three again, a values bake. N4 bakes its own for its rows; the ones that land are P's.

**Not started, and why:** the tier with the change in it. It belongs on `main` after the window, over N2's five, with the tables baked. On anything earlier its reds would be the old tables'.

## 9. VER-E's look at the other eight (31 Dec, 00:06 UTC)

**Yes to seven, as geometry:** the 2.0 diesel, the pickup diesel, the tractor, the V6, the five, the kei, the rotary.

**One no, and VER-E is right: the 1.0 three** has its manifold cast in the head, and I had taken the run out of the head off the turbo four and not off it. **0.10 + 0.06.** The source: the engine of its bore and stroke (71.9 x 82 mm) is Ford's 1.0 EcoBoost, "with an integrated exhaust manifold", cast inside the head's cooling jacket (WardsAuto, a search's extract). Run again: 120, 121, 122 N m at 3, 10, 60 s, in Economy 123, 123, 125.

**So eleven builds have two hands' lengths.** Rule and judgement still, no measured manifold.

**Said, not proposed:** a manifold cast in the head gives its heat to the COOLANT. The model cools these runners in the car's air like any header, and only the port feeds the coolant. For the four and the three that puts the heat in the wrong place; how much, not measured.

**The boxer, left as it is, has a slip of the heat's (VER-E's find):** its second bank's primaries are 1.75 times as long in the waves (`hdrBank1`: 0.66 m to the housing on one bank, 0.86 on the other), but `sections()` gives the walls' heat one length and leaves the 1.75 out. The heat sees 0.28 m where the mean of the two banks is 0.38. A simulator's mend, for the header's patch, if the lead wants it; it would cool the boxer's gas a little more.

**RULED (the lead, 31 Dec 00:05): THE THREE DIESELS' LENGTHS DO NOT LAND** until N4 has mended the vanes' loop for them: on these the 2.0 floored at 3000 runs 22 % over its boost for 7.0 s, for a bar of 16 % and 3 s (N4's reading). They keep today's pipes. The turbo window carries the PETROLS' lengths: the vee, the six and the four; then the V6, the five, the three, the kei and the rotary once N4 has read them.

## 10. The petrol side as it stands (the lead, 31 Dec 01:35; `n4.md` section 32, the builds in `data/n4-lengths/`)

- **Lengths land on:** the vee, the six, the four, the V6, the five, the three (0.10 + 0.06), the rotary. **Keep today's pipes:** the boxer, the flat-plane, and now THE KEI (its length adds a flutter passing 2500 rpm in five pulls of five, by N4), and the three diesels.
- **Chosen with them by N4:** the vee's turbo size 0.80 (0.75 the owner's other choice), the six's A/R 0.45, the four's 0.50.
- **Mine, once the tables' window has landed, not before:** the census, the goldens by name, the note by bands, and the two sound files made again, all ON N4's BUILDS with those sizes. The files of 30 Dec have the lengths alone: they are not what would land.

## 11. FOR THE OWNER'S EAR: what would land, four engines (31 Dec, by 02:40 UTC)

**The files** (in HEAT's session, never committed), each: today first, then what would land. Per version 24 s: idle 4 s, a blip, floored on the dyno from 1500 to 4500 rpm in 10 s (3000 at the fifth second), then held at 2500 floored for 5 s. One gain for a whole file, so the difference in loudness is true. The build's own camera, the application's warm start.

| file | first, at 0 s | second, at 25 s | third, at 50 s |
|---|---|---|---|
| `hot-vee-v8.wav` | today | N2's five, short pipes, turbo size 0.80 | the same at size 0.75 |
| `twin-turbo-six.wav` | today | N2's five, short pipes, A/R 0.45 | the same on its shipped housing |
| `turbo-four.wav` | today | N2's five, short pipes, A/R 0.50 | |
| `pickup-v6.wav` | today | N2's five, short pipes, its own turbos | |

"Today" is the window as pushed (1d41b0ad: `sim` 4426ef63, content with P's bake). "Then" is that simulator with N2's five and N4's builds as played. "Try first" is the turbo four: its render is the same to the sample. No fault in any.

**Less today's, dB, by octave from 31 Hz to 8 kHz; the last is A-weighted:**

| | | 31 | 63 | 125 | 250 | 500 | 1 k | 2 k | 4 k | 8 k | A |
|---|---|---|---|---|---|---|---|---|---|---|---|
| vee, 0.80 | idle | +3.5 | +2.4 | +2.1 | -0.4 | -4.0 | +2.1 | +5.8 | +3.5 | +2.0 | +2.2 |
| | through 3000 | +3.8 | +5.8 | +3.7 | +3.9 | +4.3 | +8.1 | +9.6 | +10.4 | +11.1 | **+8.1** |
| | 2500 held | -1.2 | +5.0 | +5.6 | -2.0 | +4.7 | +10.0 | +10.5 | +11.2 | +12.0 | **+7.8** |
| six, 0.45 | idle | +2.2 | +4.2 | +4.8 | +2.3 | +2.6 | +0.5 | +3.8 | +3.2 | +0.1 | +2.8 |
| | through 3000 | +1.5 | +5.5 | +3.8 | +5.0 | +2.3 | +7.4 | +8.2 | +8.5 | +8.5 | **+6.2** |
| | 2500 held | +1.3 | +4.7 | +4.3 | +5.4 | +4.4 | +6.7 | +7.6 | +7.1 | +7.5 | **+6.1** |
| four, 0.50 | idle | +1.7 | +3.8 | +0.8 | -2.6 | +6.1 | -5.5 | +3.7 | +2.1 | +2.9 | +2.6 |
| | through 3000 | +1.8 | +2.6 | +4.5 | +2.5 | +2.6 | +4.1 | +5.8 | +8.1 | +9.2 | **+6.0** |
| | 2500 held | +1.5 | +3.8 | +1.6 | +3.0 | +2.9 | +4.8 | +6.6 | +8.5 | +9.7 | **+6.5** |
| V6 | idle | +0.7 | +1.3 | +2.0 | -1.6 | +2.7 | -3.0 | +1.9 | +1.1 | +0.5 | +0.9 |
| | through 3000 | +0.4 | +3.7 | +3.2 | +2.5 | -0.8 | -0.1 | +0.6 | +0.8 | +1.0 | +0.5 |
| | 2500 held | +0.9 | +2.6 | +3.1 | +2.8 | -1.2 | -0.7 | 0.0 | 0.0 | +0.2 | 0.0 |

The vee at 0.75 and the six on its shipped housing: as their second versions within 1.2 dB, all but the vee's 31 Hz held (1.9).

**NEW, AND NOBODY HAD SAID IT: THREE OF THE FOUR COME OUT 6 TO 8 dB LOUDER FLOORED, AND BRIGHTER.** Not the lengths: they alone give the vee 1.4 dB held at 2500. Taken apart, held 2500, A-weighted: the four fed alone +6.8, with everything +6.5; the vee fed alone +2.5, lengths alone +1.4, all of it with the smaller turbo +7.8. The V6, one scroll already, does not get louder.

**The cause is today's fault, by reading and one check.** `machine.fm`'s `downpipe()` takes the gas leaving the turbine at the MEAN of its two houses. With one empty and cold, that is some 650 K for 1050, so the pipe behind the turbine is given about two thirds of the volume it should carry. The turbo four, held at 2500, the same torque and the same mass of gas (0.103 and 0.106 kg/s): Mach in the tail 0.169 today, 0.252 fed. The rushing noise goes by a high power of that speed. **So today these engines are too QUIET, and fed they come to where the healthy V6 stands** (dB, A-weighted, held 2500, the file's own scale):

| | V6 | vee | six | four |
|---|---|---|---|---|
| today | -32.5 | -39.9 | -42.0 | -37.3 |
| then | -32.5 | -32.1 | -35.9 | -30.8 |

It goes for every build with a twin scroll on one collector. *Not run:* the other cameras, the car's cabin, Economy.

**The recipe in the application's window (section 7), on these builds:** the files are N4's, `docs/handoffs/data/n4-lengths/m.*.json`, but **the application as it stands cannot play "then": N2's five are not in it.** Opened today they play the pipes and the turbo's size on a turbine still half fed. So for this the sound files are the only true ones. Opening N4's files in the window: not tried.

## 12. Louder, not squashed: the peaks, the cameras, the other archetypes (31 Dec, by 03:07 UTC)

**Asked by the lead (02:40).** The dyno, warm start, heat free: idle; the gain's own point (45 % of the redline, throttle 0.3); floored from 25 to 98 % of the redline in 10 s; then on the engine's limiter, pedal down, no load. Loudness in LU (K-weighted, both channels); the limiter's depth from `tel.sound.limiter`. One run each; both trees as in section 11.

**(1) THE OUTPUT'S LIMITER NEVER ACTS on the three, today or fed,** in any of ten places: seven cameras in the field, and the tailpipe, the rear and the driver's seat in the tunnel. It works from 0.70 of full scale. The highest peak of all: the vee fed, behind the car in the tunnel, 0.61 (today 0.42). So the owner hears louder engines, not squashed ones.

**(2) The cameras,** floored, LU, today to fed; the highest peak fed, over the pull and the limiter:

| camera | vee | six | four |
|---|---|---|---|
| Tailpipe (the default) | -26.3 to -20.6; 0.36 | -28.8 to -23.0; 0.30 | -28.3 to -24.0; 0.18 |
| Rear | -24.8 to -18.7; 0.42 | -26.7 to -21.0; 0.30 | -27.9 to -23.1; 0.20 |
| Side | -24.9 to -19.9; 0.42 | -26.3 to -21.2; 0.34 | -26.4 to -24.0; 0.20 |
| Engine bay | -26.7 to -23.9; 0.24 | -26.6 to -24.9; 0.20 | -24.8 to -23.7; 0.18 |
| **Driver** | **-30.5 to -26.4; 0.23** | **-30.0 to -25.1; 0.21** | **-30.0 to -27.1; 0.14** |
| Trackside | -27.1 to -22.3; 0.30 | -29.2 to -23.7; 0.25 | -28.9 to -25.5; 0.14 |
| Chase | -26.0 to -19.8; 0.37 | -28.3 to -22.1; 0.26 | -29.5 to -24.1; 0.17 |
| Tunnel: tailpipe | -23.5 to -17.9; 0.50 | -25.8 to -20.1; 0.38 | -25.5 to -21.4; 0.26 |
| Tunnel: rear | -22.3 to -16.3; 0.61 | -24.0 to -18.5; 0.41 | -24.7 to -20.8; 0.27 |
| Tunnel: driver | -30.0 to -25.9; 0.24 | -29.4 to -24.7; 0.20 | -29.5 to -26.7; 0.13 |

**In the driver's seat the step is smaller: 3 to 5 LU.** Outside, 2 to 6; in the bay 1 to 3. At idle 3 to 6 everywhere.

**(3) The fixed gain and the 31.** Its one gain (+3.7 dB) was matched on `first.json`, "Try first", at that mid load (`places-sound.md`, section 2), and `first.json` IS the turbo four. **At that very point it now stands 5.8 LU louder fed: -33.4 to -27.6.** **BUT THE MATCH HARDLY MOVES (L, 03:47; `l-gain-census.md`): the gain was matched against the reference listener on the same build, and both rise alike: matching again would move it 0.1 dB, not 5.8.** I had left that out.

**Fed, none of the three is among the loud ones.** Floored, the default camera, LU:

| | |
|---|---|
| the limiter at work in the pull (6 of 31) | V12 -10.6, high-revving six -11.3, flat-plane 4.5 -11.6, big-bore V8 -11.7, two-stage 2.0 -12.9, the unblown rotary -14.2 |
| louder than any of the three fed | flat-plane 3.9 -14.9 (fed -13.9), V10 -15.9, five -17.5 (short pipes -16.2), big block -18.2, four-cam -18.3, supercharged V8 -18.4, V6 -19.6, small block -19.9, air-cooled six -20.2 |
| **the three fed among the rest** | pushrod V6 -20.6, **VEE -20.6**, VR6 -22.8, **SIX -23.0**, pickup V6 -23.6 (short pipes -22.8), **FOUR -24.0**, tractor -24.5, boxer -24.7, pickup diesel -24.8, economy four -25.2, hot hatch -25.3, roadster -25.4 |
| the quiet end | *vee today -26.3, four today -28.3, six today -28.8*, 2.0 diesel -29.6, three -29.8 (short pipes -28.7), rotary -31.0 (-30.4), kei -33.6 |

**What this shows besides, not of this window:** the output's limiter works 50 to 100 % of the pull on those six unblown engines, up to 14 dB deep, and on eleven of 31 on their rev limiter. There the owner does hear a squashed engine, today. Known in kind (`listen.md`: "still 10 to 16 dB deep on the free rev for the loudest few"); the count is new. The span from the V12 to the kei is 23 LU.

## 13. The census and the tier with what would land (31 Dec, 03:50 UTC)

**The tree:** 1d41b0ad, N2's five, and the seven lengths as N4 played them (vee 0.80, six 0.45, four 0.50, V6, five, three, rotary), their tables N4's. In HEAT's worktree, pushed nowhere.

**The census of files: 25 of the 306 change** (section 8 said six: that was the lengths alone): the seven archetypes and `first.json`, which is the turbo four and must be kept the same as it; their seven `parts/engines/` and seven `parts/tunes/` (the tables); three `parts/turbos/` (vee, six, four). N2's five besides move every turbo build by the simulator: N2's census, not run here.

**The default tier: 1098 passed, 6 failed, 0 skipped of 1104.** Each of the six run again alone on the same tree WITHOUT the seven builds:

| red | without the builds | what it is | who |
|---|---|---|---|
| `host.sim.bakes` (`EngineTest.cpp:1606`, five cases) | red | every baked key is stale under N2's simulator | the values bake, P |
| `ui.build` (`bake.cells`, `bake.checked`) | red | the same | the same |
| `host.sim.cases` (`EngineTest.cpp:1075`) | red | `first.json` at 1503 rpm made 224.7 N m by the case; 204.5 with N2's alone, **216.5 with the builds** | a figure to restate by its own rule, as N2's page says |
| `calibration.boost.rest` (`ScrollTest.cpp:79`) | green | it opens the turbo four as its example of a twin scroll on one collector, and the four is now a single scroll | the case must set `boost.scrolls` itself |
| `core: the engine's cases, one process` (`EngineTest.cpp:867`, `:934`) | green | **a slip that was asleep: below** | G's file |
| `ref.null: ... a start in its own air` | green | **a coin of the test helper's, already on the branch:** below | HEAT's patch |

No golden of a picture and no scenario's band moved. The nightlies were not run.

**The slip that was asleep: a build with a stated pipe length runs a hair differently by how it was loaded.** `first.json` written after a default start against started up on it, at 1500 rpm floored, noise and biases paired: 233.38 and 233.22 N m; the case wants them equal to the bit, and they were. Either length alone does it; the turbo's change does not. Its first trace is in the pipes' running mean in the first block (`net.d[].mInF`), 0.003 to 0.02, every size the same. **By a trial: emptying the exhaust once more after its pipes are sized (`exh.clear()` after `pipes()` in `configure()`) makes the two routes equal to the bit.** So something is left in the pipes from the sizes they had before. No shipped build states a length today, so nobody could meet it. Nobody would hear it; but the case is right, and it stands in this window's way. The trial is not the mend: it moves both routes (233.67), so perhaps every build's start: G's to choose. **Narrowed (04:00): it is the pipes' own, not the walls': `exh.b.net.settle()` alone after `pipes()` does the same (233.667263 both ways): that writes only the steepening pipes' kept delays (`fd`, `rF`, `ageF`, `dPrevF`) from `dNom`. The builder settles them as it builds (`slots.fm:759`); `pipes()` comes after.**

**The coin:** `refMendedDirectory()` wrote the null's reference in place, in every test process at once. **`patches/heat-ref-staged.patch`, sha256 c38c359a6d80e2662b96ce3bef8f707cb0fe970dac547db6c7d2088c267d524e,** tests only, over 1d41b0ad (it replaces `heat-ref-whole`, filed an hour before without a case): 5 of 80 runs red before, 0 of 80 after, eight at a time. **Its case,** eight threads at once, thirty rounds: 0 of 2640 files cut short; with the old way put back 457 to 495. **On Windows** a rename onto a directory that stands is refused, and that one is used; refused with none standing (a scanner holding a file), the process uses its own copy. Read, not run there.

## 14. Two more for the owner's ear: the flat-plane 3.9, and the turbo four on A/R 0.45 (31 Dec, 05:54 UTC)

From N4's stack itself (`n4.md`, section 40: `sim` 5cba88a8, `content` ea8dd58a with the vee at 0.80 and the four at 0.45), the same form as section 11, "today" 1d41b0ad. One run each; the tables not baked again; no fault in any. In HEAT's session, never committed.

| file | at 0 s | at 25 s | at 50 s |
|---|---|---|---|
| `flat-plane-39.wav` | today | both scrolls fed, efficiency 0.75, its pipes left | |
| `turbo-four-045.wav` | today | A/R 0.45 | A/R 0.50 |

Less today's, dB, by octave; the last is A-weighted:

| | | 31 | 63 | 125 | 250 | 500 | 1 k | 2 k | 4 k | 8 k | A |
|---|---|---|---|---|---|---|---|---|---|---|---|
| flat-plane 3.9 | idle | +0.3 | +2.4 | -0.5 | -0.1 | +3.7 | +8.0 | +8.1 | +6.0 | +4.1 | +1.5 |
| | through 3000 | -1.3 | +2.8 | +1.6 | +0.5 | +3.6 | +1.9 | +1.9 | +2.5 | +3.0 | **+1.2** |
| | 2500 held | +0.9 | +2.1 | +1.0 | +3.9 | -0.3 | +1.0 | +1.4 | +1.9 | +2.4 | **+1.7** |
| four, 0.45 | idle | +1.7 | +3.7 | +0.6 | -3.0 | +6.0 | -5.6 | +4.0 | +2.3 | +3.3 | +2.5 |
| | through 3000 | +2.8 | +2.0 | +3.8 | +2.0 | +2.6 | +4.1 | +5.9 | +8.1 | +9.3 | **+6.1** |
| | 2500 held | +0.9 | +3.3 | +1.3 | +2.7 | +2.8 | +4.8 | +6.5 | +8.4 | +9.6 | **+6.5** |
| four, 0.50 | through 3000 | +1.7 | +2.6 | +4.5 | +2.6 | +2.1 | +3.9 | +5.8 | +8.2 | +9.2 | **+6.0** |
| | 2500 held | +1.9 | +3.9 | +1.8 | +2.8 | +2.7 | +4.9 | +6.5 | +8.4 | +9.6 | **+6.5** |

Loudness, LU (K-weighted), as in section 12:

| floored, 25 to 98 % of the redline | today | then |
|---|---|---|
| flat-plane 3.9, its own camera (the tailpipe) | -14.9, peak 0.47 | -13.9, peak 0.57 |
| the driver's seat | -18.1, peak 0.70 | -16.8, peak 0.32 |
| four, its own camera | -28.3 | 0.45: -24.1; 0.50: -24.0 |
| the driver's seat | -30.0 | 0.45: -27.3; 0.50: -27.1 |
| four at the gain's own point, its own camera | -33.4 | 0.45: -27.8; 0.50: -27.5 |

- **The four: 0.45 and 0.50 cannot be told apart by their levels:** 0.2 LU at the most floored, 0.5 dB in any octave from 500 Hz up. The choice is the torque's alone. (In the driver's seat at the mid load 0.45 is 0.9 LU the louder.)
- **The flat-plane gains the torque and hardly the noise:** 1 LU floored, not the 6 to 8 dB of the other three. The change a person may hear is at idle: 8 dB more between 700 Hz and 3 kHz, from the tailpipe.
- **The output's limiter:** in its pull at the tailpipe never, before or after (0.70 is where it works). ON THE ENGINE'S REV LIMITER, pedal down, always: today 5.7 dB at the deepest, fed 8.1. So there it is squashed, and a little more than today. In the driver's seat today's pull touches it once (12 % of the pull, 3.5 dB), fed never: one reading, not looked into.
- **Among the 31, floored:** seventh loudest today, sixth fed: past the unblown rotary (-14.2), behind the V12, the high-revving six, the flat-plane 4.5, the big-bore V8, the two-stage 2.0.
- **NOT TO BE MIXED UP: the flat-plane 4.5 is another build,** unblown: -11.6 LU floored, the limiter at work through the whole pull, 14.4 dB at the deepest. Nothing here touches it.
- *Not run:* the other cameras, the tunnel, Economy.

**The census of N4's whole stack (31 Dec, 06:19 UTC; simulator and content, vee 0.80, four 0.45, not baked again): the sound of 50 of the 305 shipped builds changes, 4 s with a start and a rev; the other 255 are the same to the bit.** All 50 have a turbo: the 13 turbo archetypes with their engine part and their turbo part (39), `first`, the two of `boost/`, four of `combo/pack/` and four findings (X-004, X-021, X-024, X-036). The three diesels are among them, by N4's own three patches. 25 files' text changes. After the bake the turbo builds' tables move too: not in this count.

### What the flat-plane's idle is (the lead's question, 31 Dec, 06:05 UTC)

**It is not the feeding. It is the pairs: which cylinders' pipes join.** Taken apart at idle, the tailpipe, three moments of the engine each, less today's at the same moment, dB by octave:

| | 31 | 63 | 125 | 250 | 500 | 1 k | 2 k | 4 k | 8 k |
|---|---|---|---|---|---|---|---|---|---|
| **today's simulator, the pairs alone** | +0.5 | +2.9 | -0.4 | -0.3 | +3.1 | **+7.3** | **+7.9** | +6.2 | +4.2 |
| N4's simulator, today's build (the feeding alone) | +0.9 | +2.5 | +1.0 | -1.2 | -2.1 | +1.1 | +3.3 | +2.5 | +1.2 |
| with the pairs | +0.5 | +2.5 | -0.5 | -0.3 | +3.5 | +7.6 | +7.8 | +6.0 | +3.9 |
| all of it (the efficiency too) | +0.4 | +2.5 | -0.4 | -0.1 | +3.6 | +7.7 | +7.9 | +6.1 | +3.9 |

The three moments agree within 1 dB. The efficiency adds nothing at idle.
- **What changes:** each bank's four pipes met in one collector; with the pairs 1 and 4, 2 and 3 meet first, and each pair has a scroll. *By reasoning, not measured:* a pulse then meets one other pipe at its first joint, not three, and keeps more of its sharp edge to the tail.
- **How much of it is heard:** those octaves lie 26 to 31 dB under the 125 Hz one at today's idle. The whole is +1.5 dB(A): a little crisper, hardly louder.
- **Does a real one idle so? NO SOURCE FOUND, either way.** The one measurement found of joining in pairs against four at once is Honda's (Oouchi, Aguro, Hisanaga, *Honda R&D Technical Review* 17-2, October 2005, pp. 84 to 89, read whole): there four at once is the LOUDER, by some 8 dB above 4 kHz, the two alike from 1 to 2.5 kHz. But that is under load, beside the manifold, the noise of its thin walls; not the tailpipe, not idle. It neither supports this nor refutes it.
- And the pairs are themselves a choice (`n4.md`, section 40: which cylinders feed which scroll is not published). **So this idle rests on a chosen figure: the owner's ear is the judge.**

## 15. `heat-ref-staged-2`: VER-E's two LOWs on the mended reference (filed 31 Dec, 06:18 UTC)

`patches/heat-ref-staged-2.patch`, sha256 `d12b03959f8c315aab89eb771a3f9350e64c8d48a079a0378b8d458cc4b4f090`, tests only, over 1d41b0ad and `heat-ref-staged`; tree c8dcbf64. Reader: VER-E. **Refiled 31 Dec, 06:41 UTC (it was 1577f776):** the new case wanted the copy under its content's name, and would have been red on Windows for a scanner's one refused rename (VER-E). It asks now that the copy is whole; and it plants in a second directory, so that it deletes nothing it needs again. Every rename refused: green. `Ref.h` the same to the letter.

- **(7) The case emptied another run's directory.** Each case now has one of its own, by random numbers. Two at once in one build tree, 20 times: 0 of 40 red (VER-E had 17 of 20).
- **(8) No case failed on a name two processes could share.** So the name is random no more: a copy goes into the first numbered directory the process is ITSELF the one to make, which the system grants once whoever asks. A new case: four hundred directories half written by others stay as they are, and what is given is whole; and a letter changed in one file is another copy.
- **Broken and red:** the name by the process's own count alone; the key without the contents. (My first form of the case planted two directories, not 400, and was GREEN on the first of these.)
- **80 starts, eight at a time from an empty copy: 0 red. The whole default tier on 514746da, before the case's few lines changed: 1106 passed, 0 failed, 0 skipped of 1106.**
- **Left (VER-E's 9):** a finished copy damaged later stays until `ref-mended` is deleted; killed runs leave directories. Windows: read, not run.

## 16. For the owner's ear: the three-cylinder 1.0, and whether its flutter is heard (31 Dec, 06:33 UTC)

`three-10.wav` (HEAT's session, never committed): at 0 s today (1d41b0ad), at 22 s turbo size 0.70 on the short manifold (N4's `m.three.z70.json` adb978a5 on N4's whole stack, `sim` 5cba88a8). Each: held floored at 1700 rpm for ten seconds, settled as N4 settles it; then pulled on the engine dyno from 1500 to 3000 in ten. The tailpipe; one gain, +21.7 dB. One run each; the tables not baked again; no fault.

**IS THE FLUTTER HEARD AT THE TAILPIPE? TODAY's, NO. THE 0.70's, YES, at 1700:** one firing in three comes out different, 14 times a second: by the spectrum a limp in the note, not a chirp.

| held floored | air running back | N m | the note once a cycle; twice; four times; five times, dB under the firing's own |
|---|---|---|---|
| 1700 today | 12 % | 105 | 41, 39, 44, 41 |
| **1700, 0.70** | **36 %** | 157 | **10, 13, 16, 21** |
| 1900 today | 11 % | 109 | 40, 39, 43, 40 |
| 1900, 0.70 | 13 % | 167 | 30, 34, 33, 41 |
| 2000 today; 0.70 | 10 %; none | 112; 170 | 42, 41, 45, 41; 43, 44, 41, 44 |
| 2200 today; 0.70 | none; none | 121; 172 | 43, 41, 46, 41; 44, 44, 41, 43 |

- **Why today's is not heard:** its air runs back at every firing alike (42.5 Hz), so it only shapes each pulse. The 0.70's runs back once an engine cycle (14.2 Hz), so one cylinder of the three is served otherwise.
- **It is the flutter and not the manifold:** from 2000 up, the same build with no air running back, the limp is gone to the last few dB of today's.
- Whether a real three does this there is not claimed: N4 and VER-F judge the model's running back too deep at the firing pulse (`n4.md`, 20 in its list).

**The rest, 0.70 less today, dB by octave, the last A-weighted:**

| | 31 | 63 | 125 | 250 | 500 | 1 k | 2 k | 4 k | 8 k | A |
|---|---|---|---|---|---|---|---|---|---|---|
| held at 1700 | -3.2 | -1.2 | +1.7 | +5.5 | +12.1 | +6.2 | +6.1 | +10.2 | +8.7 | **+4.5** |
| the pull | -2.9 | -1.5 | +1.0 | -0.6 | +4.5 | +6.4 | +8.0 | +10.4 | +11.3 | **+6.1** |

Floored from 25 to 98 % of the redline, LU: its own camera -29.8 to -29.0, the driver's seat -32.2 to **-34.8, quieter;** the peak there 0.07 to 0.16, one reading, not looked into. The output's limiter never acts. So: louder low down, where it now makes its torque, and as loud as today over the whole pull.

**IN THE ENGINE BAY IT IS THE LOUDEST THING THERE** (31 Dec, 06:37 UTC; the same holds, the camera in the bay; one run each; `three-10-engine-bay.wav`, the same order, raised 7.0 dB):

| held floored | the note once a cycle; twice; four times; five times, against the firing's own, dB | how much the 100 to 500 Hz swings once a cycle; 500 to 2000 |
|---|---|---|
| 1700 today | -54, -45, -60, -56 | 2 %; 1 % |
| **1700, 0.70** | **+4, 0, 0, -4** | **58 %; 55 %** |
| 2200 today | -43, -56, -50, -60 | 1 %; 0 % |
| 2200, 0.70 | -40, -58, -40, -54 | 1 %; 2 % |

- At 1700 the once-a-cycle tone stands OVER the firing's, and the hold is **+10.7 dB(A)** over today's there (+20 dB in the octave at 500 Hz, +19 at 250): a chuffing, 14 a second. At 2200, no air running back, no trace of it (+4.8 dB(A), another turbo's sound).
- Today's flutter in the bay: not heard as one either; it stays at the firing's own beat.
- **So for the owner's choice: from the tailpipe a limp; under the bonnet, below some 1900 rpm floored, plain to hear.** The driver's seat at this hold: not run.

*Not run:* the hold from a pull or a cruise; the driver's seat and the other cameras at the hold.
