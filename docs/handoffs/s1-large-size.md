# A big size typed on a running engine: the ticks, and an engine that stalls (S1, 24 Dec)

*A trace for the lead: measured and read; no patch. On the tip 3c01989, `first`, warm, idling, unless said. "Corner": the largest second difference of the output after the write, over the louder of the engine left alone and the engine it becomes (N1's meter, `n1-pipes-ramp.md`, section 7). The proposal's last rows are running.*

**The answer so far.** The bore from 82.5 to 250 mm in one write **kills the engine in 0.3 s**, on both exhausts. The same engine started at 250 mm idles at 750 rpm. The cylinders grow nine times in volume over the dials' 80 ms, while the throttle and the plenum stay the small engine's for half a second: it starves. The ticks N1 found come from the same mismatch, not from the pipes' ramp.

## The stall (measured)

`first`, one write at idle; mean rpm of each tenth of a second after it, then the end. Both exhausts read the same within 20 rpm.

| Bore to | 0.1 s | 0.2 | 0.3 | 0.4 | 0.5 | After 14 s |
|---|---|---|---|---|---|---|
| 90 mm | 746 | 743 | 728 | 725 | 735 | 751 |
| 107 mm (+30 %) | 739 | 720 | 676 | 675 | 712 | 750 |
| 120 mm | 730 | 690 | 617 | 636 | 708 | 750 |
| 140 mm | 717 | 632 | 523 | 591 | 717 | 750 |
| 170 mm | 685 | 520 | **320** | 481 | 841 | 750 |
| **200 mm** | 649 | 367 | 33 | **0** | 0 | **0** |
| **250 mm** | 569 | 69 | **0** | 0 | 0 | **0** |

A drag over a second and the wheel (8 notches in 0.8 s) to 250 mm do not stall it.

## From what size, and which sizes (measured)

One write at idle; the worst of 8 moments over a whole cycle; today's simulator.

| `first`, bore to | Newer exhaust | Older exhaust |
|---|---|---|
| 107 mm (+30 %) | 1.06 | 1.74 |
| 120 mm (+45 %) | 1.17 | 1.81 |
| 140 mm (+70 %) | **2.62** | 2.33 |
| 170 mm (+106 %) | **4.42** | **10.27** |
| 200 mm | 4.32, stalls | 2.67, stalls |
| 250 mm (+203 %) | 3.94, stalls | 3.38, stalls |

- **It begins between +45 and +70 % of bore**, two to three times the engine's volume.
- **The roadster** the same: 1.84 at 120 mm, 3.06 at 170, and at 250 mm it stalls.
- **The stroke does not:** 0.9 to 1.1 up to 250 mm (2.7 times the volume). A stroke turns the crank's own work up with the air it asks for (judgement).
- **A listed engine's displacement** (`combo/small-four`, up to 20 l): 1.4 to 2.1, no stall. It idles at 1300 rpm.
- **The intake valve's size** (to 60 mm): 0.9 to 1.05.

## Where the ticks are made

Each part taken out by itself in a scratch simulator (one engine, one write, 4 moments):

| Tick | When | Taken away by | What it is |
|---|---|---|---|
| The first | 15 ms after the write | holding the cylinders' own volume (3.4 to 0.3 on the older exhaust) | the volume's glide: its first steps are its largest, 1.7 % of the volume every 16 samples to 250 mm |
| The second, newer exhaust | 0.53 s | not re-making the throttle's area (4.0 to 2.3, what is left being the first) | the throttle, three times larger in one sample, on a plenum the big cylinders have emptied |
| The third, where it does not stall (170 mm) | about 0.9 s | holding the masses (older 12.6 to 4.0) or the throttle (to 5.2) | the engine catching itself from 320 rpm with too much air: its first firings |

**Not the source:** the valves made again (the same to every digit without them), the pipes' ramp, the idle and redline, the work and clatter sizes. **Holding the plenum's volume back alone makes it far worse** (84 times): the throttle and the plenum have to go together.

## The proposal: the volume on N1's clock, the pipes on N1's ramp behind it

**One paragraph.** The engine's swept volume, with its bore over stroke, stops gliding over the dials' 80 ms and runs on N1's `Ramp` by N1's kind of law: 1 a second in the logarithm of the volume, so +12 % of bore takes 0.23 s, +30 % 0.52 s and the field's largest step 2.2 s. The throttle's area and the plenum are made from the volume as it stands, each control step, as the bore, the valves, the masses and the boost machine are already. The pipes stay on N1's ramp and N1's constants, both exhausts.

**Twenty moments, typed, warm, the worst (and the median).** N1's law patch (cd2b4713) is the base of every column.

| `first`, bore to | | N1's law alone | **1 a second** | 2 a second |
|---|---|---|---|---|
| +12 % | newer | 1.66 (1.46) | 1.72 (1.56) | 1.72 (1.56) |
| | older | 1.24 (1.04) | 1.10 (0.97) | 1.10 (0.97) |
| +30 % | newer | 1.48 (1.28) | 1.60 (1.41) | 1.57 (1.43) |
| | older | 1.69 (1.22) | 1.42 (1.14) | 1.21 (1.14) |
| 170 mm | newer | 5.28 (3.64) | 1.49 (1.31) | 1.19 (1.13) |
| | older | **110**, some die | 2.11 (2.03) | 2.44 (2.35) |
| 250 mm | newer | 4.02, **dead** | 1.29 (1.18) | 1.38 (1.34) |
| | older | 3.43, **dead** | 1.91 (1.79) | **3.30** (3.21) |

- **None stalls** on the clock, at either rate.
- **Why 1 and not 2:** the older exhaust to 250 mm, 3.30 against N1's bound of 2.52.
- **What it costs:** the cylinders follow a typed +30 % in half a second, where today they are 95 % there in a quarter. The newer at +12 % reads 1.72 against 1.66, near N1's row bound: to be watched in N1's own case.
- **The pipes made from the volume, too, was my first form, and it is worse:** 3.84 on the older at +12 % (8 moments). N1 had said why.

*(The drag, the wheel, the roadster, the hot vee, a listed engine and the stroke are running.)*

## The older low item: the pipe dials that ease at a load

**The cause, read and confirmed:** `configure()` does set the smoothed dials to the file's, in the reference, too. But a stopped engine is configured again only if `dialsMoved()` says so, and that asks about the layout, the fuel, the air, the size and the geometry, not about these dials. A build that differs in them alone starts from the last ones: `parts/exhausts/truck-stack` begins at a muffler of 0.500 for the file's 0.600 (measured, loaded alone or after the default V8; after `first` or the V12, which change the layout, it begins at 0.600).

**The smallest cure:** the four pipe dials, the turbo's two and the cam's in `dialsMoved()`. Tried in scratch: all four files then start at their own values, whatever was loaded before. **The reference has the same gap** (`ref/engine.fm:1222`), and the null test's path would have to keep it.

**"The first second identical to the bit after two different builds" fails on every build. It is not a leak: it is the random numbers.** The engine's generator (`noise`) runs on across a load and is seeded once, when the engine is first made. `configure()` draws each cylinder's own small offset from it (`cyl[c].bias`, up to 2.5 % either way), and the firings' variation follows from it. So the same build loaded after another has other cylinders a little rich or lean, and other luck from one firing to the next.

Traced on `default` after `first`: 4135 fields differ just before the key, nearly all of them of parts that are idle, or caches. Put back to a fresh start's one group at a time, then all but one:

| Put back | The first 2 s against a fresh start |
|---|---|
| nothing | differ, up to 0.52 of full scale |
| **everything** | 0.000002 |
| everything but the random numbers | 0.59 |
| everything but the cylinders' offsets | 0.35 |
| everything but the parts' own noise | 0.0002 |
| everything but the listener's air filter, or its seat | 0.011, 0.007 |
| everything but any other one group (exhaust, intake, boost, valvetrain, heat) | 0.000002 |

**So no gas, heat, pipe or speed of the last engine reaches the next one.** By design as I read it, and the reference does the same (`noise` is not made again by its `configure()`). If the lead wants a build to be the same engine each time it is loaded, seeding the generator from the build in `configure()` while stopped would do it: a choice, and it moves every hash that loads twice. **For the dials' case:** put `noise` and the offsets back in the test, or compare the pipes' areas.

**It is not one mend with the bore's:** the two share the easing, not the cause.
