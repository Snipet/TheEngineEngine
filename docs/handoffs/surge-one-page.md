# The surge of the twin-turbo builds: one page for the lead (N3 and N4, 1 Jan)

**State: agreed by N3 at 09:17 with six changes, all in; the two runs N3 asked for and the cruise table were added after that. 09:20 UTC. Nothing is built, nothing goes to the owner.**
MEASURED unless marked; scratch, one run a cell, on N4's build of G's physics, not on v2's sum. Detail: `n4.md` sections 68 to 72, `n3-surge-pulses.md` sections 8 to 10.

**In one line: three things of ours are wrong against a source (the vee's turbine layout, our rotors' inertia, the compressor line's shape at low flow). With all three put right, the vee at the owner's own size pulls from 1500 rpm with no air running back, and makes 753 N m at 2500 for today's 690. NOT CURED: floored at a speed that is HELD under 2400 rpm, it still surges within 2 to 3 seconds, as every other form does. The inertia does most of the work and has the weakest source.**

## A. Ours, and wrong against a source

| what | ours | the source |
|---|---|---|
| the vee's layout | one scroll a bank | Audi's 86 x 86 mm 4.0, whose bore and stroke our vee has: two scrolls, a bank each (READ). Which cylinders share a scroll its book does not say: our pairs, 270 and 450 degrees apart, are those of BMW's N63TU2 and Audi's earlier 4.0 (READ) |
| the rotor's inertia | 0.0043 (rho d^5) | about 1.5 times that on G's form, 1.2 to 1.3 on today's physics: the Ford's MEASURED shaft ripple, 0.7 % for our 1.27 and 0.89; and Aachen's weighed rotor, 1.4 (EXTRACT, its turbine's size assumed). **No proof: (N3, after this was written: a real bank's pulse, MEASURED by Ford, is taller still than G's, so G's is not too tall.) At the time: if G's pulse is too tall, more inertia only hides it.** The Ford's true rotor inertia would settle it; it is not printed |
| the speed line left of its peak | falls at once, to 0.88 | a plateau to 0.7 of the peak's flow, then down to 0.77 (Ohio State, MEASURED by them) |
| the surge's pace | 5 to 12 Hz | about 2 Hz, Linkoping's car, the two in turns; 3.1 Hz, the Ford, ONE compressor, the other's gate forced shut. **Cause not found** |

**Ours, and right:** the surge line's place (six maps), the outlet's loss for a Y and one cooler, the pickup's wheel (N3 withdraws the 46 mm: that is the 2011 truck's; the 2017 truck our note describes has 51 to 53 mm, ours 54). **Audi's pipe between the two outlets** is no cure in our model: our one volume is that pipe at its widest. Parting the two with a cooler each brings the edge down 200 rpm; a real pipe of 30 or 45 mm gives most of that back.

## B. The engine's own
- The two turbos differ because each bank fires unevenly; that difference starts the surge. This is our runs and Linkoping's simulation, not a measurement.
- Real pairs can take turns: one laboratory MEASURED it, set off by lifting the pedal, on a V6 whose banks fire evenly.
- **CORRECTED at 09:27 (N3's find, `n3-v8-exhaust-pulse.md`): surge at steady full load IS the engine's too.** Ford's public report on a real 5.0 cross-plane twin-turbo V8 with two scrolls a bank: "limited by comp surge" at full load below about 2600 rpm, and its surge line on the engine at 1.23 to 1.44 times the turbo maker's flow. Ours lets go at 1.30 of the knee on today's physics and 1.36 to 1.42 on G's form: the same place. A prototype at a higher load than our vee's (26 to 31 bar for 22); no maker sells that.

## C. What G's form adds
- A pulse 1.7 times as tall before the turbine. The edge, held: the vee 2540 to 2840 rpm, the flat-plane 2880 to 2955. To be read again on v2's sum.

## The roads, build by build, on G's form
Held: swept down from a quiet 3000 rpm and up again. The pull: floored in sixth from 1500; "air back" is the share of time the flow is reversed.

| the vee, size 0.80 | quiet down to; up from | N m in the pull at 2000, 2250, 2500, 3000, 4000 | air back at 2000, 2250, 2500 | s to 4000 |
|---|---|---|---|---|
| **today's physics, as the owner chose it** | 2600; 2600 | 460, 566, 690, 717, 695 | 28, 8, 18 % | 13.2 |
| G's form, as built | 2800; 2900 | 461, 561, 660, 708, 693 | 29, 15, 25 % | 13.4 |
| the makers' two scrolls | 2600; 2600 | 613, 724, 725, 735, 687 | 13, 17, 12 % | 11.7 |
| inertia and shape, the layout as built | 2600; 2600 | 427, 498, 571, 712, 692 | 45, 30, 24 % | 14.1 |
| two scrolls, the shape alone | 2500; 2500 | 571, 644, 718, 734, 688 | 52, 42, 20 % | 12.0 |
| two scrolls, the inertia alone | 2400; 2400 | 578, 697, 731, 733, 688 | 0, 0, 8 % | 11.9 |
| **two scrolls, inertia and shape** | **2400; 2400** | **576, 697, 753, 737, 686** | **none** | **11.9** |
| the same, and a boost target that climbs with speed | 1900; 2500 | 578, 656, 712, 738, 688 | none | 12.0 |

- **The layout matters most, then the inertia.** The shape alone makes the pull worse; without the layout the two corrections do too.
- **Held, it has two states.** Coming down it stays quiet; once it has begun, at 1800, it stays until 2400 to 2500.
- The top: 405 kW for 429 with two scrolls.
- **Every two-scroll row here is probably too kind:** our two scrolls do not leak into each other at all; Ford's model needed a hole 15 mm wide between them. With that hole (1.5 cm2), G's form, run at 09:28:

| two scrolls with Ford's leak | quiet down to; up from | N m in the pull at 2000, 2250, 2500, 3000, 4000 | air back at 2000, 2250, 2500 | s to 4000 |
|---|---|---|---|---|
| no correction | 2600; 2700 | 532, 656, 724, 740, 702 | 12, 18, 17 % | 12.3 |
| **inertia and shape** | 2400; 2400 | **493, 610, 754, 737, 702** | none | 12.6 |
| the same, half the hole | not run | 524, 646, 758, 739, 697 | none | 12.3 |

  So the leak takes back 83 N m of the 116 gained at 2000 and gives the top some of its loss back; the pull stays clean. The hole is set to Ford's measured crossing, one engine's: with it the other scroll's pulse stands 0.28 and 0.44 as high as the cylinder's own on ours, 0.3 to 0.5 on theirs (`n4.md` section 73).

**Floored from a cruise at a HELD speed:** N m after 1, 2, 5, 60 s; air back from 4 to 6 s.

| | 1750 | 2000 | 2250 |
|---|---|---|---|
| today's physics, as built | 362, 406, 454, 469; 30 % | 396, 461, 570, 599; 29 % | 434, 550, 668, 672; 36 % |
| G's form, as built | 361, 408, 453, 469; 30 % | 394, 462, 548, 564; 37 % | 432, 546, 649, 651; 34 % |
| G, two scrolls | 461, 550, 633, 645; 29 % | 491, 623, 713, 715; 36 % | 525, 715, 734, 734; 30 % |
| **G, two scrolls, both corrections** | 429, 511, 584, 605; 45 % | 450, 571, 673, 723; 41 % | 470, 641, 715, 717; 29 % |

- So a car held back at full pedal, a long hill or a trailer, would still flutter low down. More torque than today at every cell, but no cure.

| | today's fault | what ends it |
|---|---|---|
| **the pickup** | the two take turns under 2100 to 2300 | the two corrections (held, quiet from 1800 to 3000, 628 N m at 2000), or a climbing target (quiet, 562 at 2000) |
| **the flat-plane** | held, 2500 to 2900; its pull is clean | nothing tried: the two corrections leave it at 2900; the owner's other size, 0.95, buys 150 rpm |

## What we propose
1. The vee's two scrolls, as a correction of the layout at the owner's own size. Content alone.
2. The inertia and the line's shape as ONE card. It is code, and it moves EVERY turbo build's spool and tables: the other ten are NOT RUN with it.
   **To be measured apart as well:** the shape has the better source and does harm alone; the inertia does the work and has the weaker source. If the inertia falls, the shape should not go in by itself.
   **MEASURED since (`n4.md` section 74, 10:36): N4 no longer proposes 2 as it stands.** On all thirteen: a tenth or more off the first second of most small turbo builds, the diesels' surge deeper, the flat-plane held in its turns to 3700 rpm at 1.25 times. The surge's pace and its not letting go come first.
3. The pickup needs only 2.
4. No boost target by speed for the surge's sake: 1 and 2 do more.
5. OPEN: the surge at a held low speed, and the pace. No sourced cure for either.

**Order: G's v2 sum, then the edges again, then 1 and 2 on the 13 over the whole range, a bake, VER-G's ear, the owner.**
