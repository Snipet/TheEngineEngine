# A big size typed on a running engine: the ticks, and an engine that stalls (S1, 24 Dec)

## FILED, 31 Dec: a size typed on a running engine no longer starves it

`patches/s1-volume-clock.patch`, sha256 `9bc5a69dd5a85bdb86a132757ec7367dfb76e02b46125ccf9da254ffc9930498`. **FINAL. It replaces e8b2df4f, 8961c401 and 8bdf5305,** which must not land. **Its order,** over the pushed window 1d41b0ad: `h2-starter-back-v2`, `s1-valves-in-place` 437a2d2a, `s1-cam-rest` 6d2278b0, `v-cam-write` 39d81c16, N1's law 89dc251f and rows 44dadf0c, then this; plain `git am`; `sim` 62445ed1. **All the checks below are on that tree.** For VER3; N1 (the hunk in `shapeInPlace`); X (the highest by the judge: the small four to 20 l, 2.63, where N1's law alone reads 2.55; the older exhaust to 170 mm, 2.19).

**What changed since 8bdf5305:**

- **The cost** is `s1-valves-in-place`'s to mend, under this. Four engines typed +30 % and to 250 mm: **none over their time, at most 5.3 ms of 10.67** at 512 a block, 2.6 of 5.33 at 256. Before: 45 blocks over for +30 %, 194 for 250 mm. **Each of 459 fields of a build, alone and beside a bore +30 %, on `first` and a two-stage engine: none over, at most 5.6 ms** (`s1-every-field.md`). The sound was the same to every printed digit in four scenes when that mend went under, so the table of 160 runs below, made on 8bdf5305, stands; its eight rows ran again on this file, green.
- **A landed case changed, by the lead's ruling.** "A larger bore at idle makes nothing over its null in the high band" read 1.503 of the null's step for a bound of 1.5, on `first` x1.18 in one write. It is one draw of a figure that wanders (five streams by four places, `probes/s1-step-at-twenty-moments.cpp.txt`):

  | The simulator | Median | Third worst | Worst | Over 1.5 |
  |---|---|---|---|---|
  | the window 1d41b0ad | 1.26 | 1.47 | 1.54 | 2 of 20 |
  | + starter, valves, cam at rest | 1.19 | 1.39 | 1.42 | 0 |
  | + V's (9f57e7d4), N1's law | 1.19 | 1.39 | 1.47 | 0 |
  | + this | 1.26 | 1.42 | 1.50 | 1 |

  The steps themselves do not grow (worst 4.12 on the window, 3.93 with all, in 1e-4). **The bound stays.** By day that row is held by its band; by night, at twenty moments, **at most three may pass 1.5** (the fourth worst under it). At 3 of 80 a healthy simulator is red once in some 169 runs (three or more: once in 27). The 80 are the same twenty moments on four simulators, so the rate is less sure than its count. This file: 1 of 20. **Its breaks:** the size's ramp out, 20 of 20 over, the median 34 times the null's; the pipes' out too, 20 of 20, 43 times. **Its blind side:** a click at three moments of twenty or fewer passes. One at a quarter of the moments is caught some 85 times in 100, one at two fifths 99 (reckoned).
- **The day's case "typed to the field's largest"** took VER3 57.5 s. Day: `first` to 250 mm, 9.5 s here. Its three other rows are a nightly case.
- **The stated plenum's case runs warm:** 0.83 on the cure, bound 1.0, 84 with the cure taken out.
- **One length for the volume and the bore over the stroke** has its case, on the small four with `engine.boreStroke` x0.6. The length from the volume alone reads 0.11 s for 0.51: red. (x0.55 would ask for less than the 0.5 the engine allows, so it would hold the floor and not the law.)
- **Written while a size is on its way** (`probes/s1-cam-dial-midway.cpp.txt`, the roadster's bore to 107 mm): the intake's centre, its lift, the exhaust's duration, the second stage switched on, a phaser's range. Each lands on a fresh start's engine to the bit, the tables in use included. **A configure in the middle leaves no trace of the size on its way:** against the same configure 3 s after the write, long landed, every field compared is the same to the bit. (Against my fresh start both differ in the same 1745 fields: that start had made the default V8 first and keeps what it left in places this engine does not use, as I read it.)

**What it does:** the volume of the cylinders goes on N1's kind of ramp, 1 a second in its logarithm, and the throttle and the plenum follow it as it stands. A size typed, however large, no longer starves the engine.

**The checks (measured):**

- **N1's own fourteen rows: 14 of 14 green, so my pace stays.** N1's form of 30 Dec: the application's engine, its heat free, twenty renders. The third worst, for N1's bound:

| | Typed | Dragged | By the wheel |
|---|---|---|---|
| Newer, +12 % | 1.15 of 1.63 | 1.15 of 1.67 | 1.08 of 1.66 |
| Newer, +30 % | 1.19 of 1.75 | 1.17 of 1.62 | 1.17 of 1.64 |
| Newer, +70 %, the train | | | 1.04 of 1.50 |
| Older, +6 % | 1.06 of 1.67 | | |
| Older, +12 % | 1.20 of 1.64 | 1.15 of 1.64 | 1.10 of 1.62 |
| Older, +30 % | 1.29 of 2.30 | 1.19 of 2.00 | 1.21 of 1.97 |

  **I had predicted the row "+12 % typed" red.** Wrong.
- **To the largest sizes, typed** (`tests/sim/core/GeometryInPlaceTest.cpp`, nightly; five draws by four moments, the first draw the engine as it comes, the others the same engine with a seed after its first block; the application's order of calls; the warm engine's temperatures HELD). The sharpest corner over the louder of the engine left alone and the engine it becomes. **None stalls, 160 runs of 160; N1's law alone loses 80 of the same 160:**

| | N1's law alone: stalls, of 20 | The worst | **With this: stalls** | As it comes | The third worst | **The worst** |
|---|---|---|---|---|---|---|
| `first`, bore to 170 mm | 0 | 139.33 | **0** | 1.10 | 1.20 | **1.31** |
| `first`, bore to 250 mm | 20 | 4.91 (dead) | **0** | 0.95 | 1.08 | **1.14** |
| `first`, stroke to 250 mm | 0 | 1.17 | **0** | 1.04 | 1.04 | **1.09** |
| `first`, older exhaust, bore to 170 mm | 0 | 61.81 | **0** | 2.19 | 2.10 | **2.19** |
| `first`, older exhaust, bore to 250 mm | 20 | 3.42 (dead) | **0** | 1.76 | 1.93 | **1.94** |
| The hot vee, bore to 250 mm | 20 | 6.45 (dead) | **0** | 1.79 | 1.79 | **2.03** |
| The small four, displacement to 20 l | 0 | 2.55 | **0** | 2.49 | 2.49 | **2.63** |
| The default V8, displacement to 20 l | 20 | 1.23 (dead) | **0** | 1.64 | 1.69 | **2.06** |


- **The census: 0 of 305 builds move,** against the order without this: nothing here runs until a size is written.
- **The tier:** 1112 passed, 2 failed, 0 skipped of 1114. Both fail only because the shipped tables' keys are out of date until a bake: `host.sim.bakes`, `ui.build`.
- **The nightlies** of geometry, the bores, the ramps, the valves, the open end, the dyno and the long fuzz: 58 of 58, N1's fourteen rows, my eight and the every-field two among them.
- **Breaks** (on 8961c401's code, the same ramp), each caught by its own case: the rate at 2; the length from the volume alone; the stated plenum let go; the old way of the valves back (50 and 207 blocks for a bound of 2).
- **Breaks on 8bdf5305's code:** a rate of 20 a second: the ticks and the rate's case red. 0.6: the rate's. The throttle and the plenum only once the size has landed: stall, tick and rate red. The stated plenum let go: both its cases red. **One is green:** the plenum's pressure not kept as it grows (`mPlenum` not made again): at this pace a dip no case notices.

**The fault a night found (30 Dec), and what would have found it here.** N1's "no click on the big engines" read 113 times the control's corner on the 7.4 big block, its bore to 93 mm and back twenty times; the law alone reads 1.72. **That build states its plenum, 3.0 l.** My ramp set the plenum to the engine's own size at every step, and the intake put the stated one back in the same step and counted its gas again, at the air's temperature before the charge's heating: 0.1 % more each time on a cold engine (its charge heated by 0.4 K), an eighth on a warm one (36.5 K), 3000 times a second. The cold idle's manifold rose to 0.88 of the air's in one write and to 2.5 in eight; **the warm one's to 99 in one.** (I first wrote "about a tenth" for the cold runs. That was the warm figure, assumed, not read.) Proved by mending that temperature alone, which cured it, too.

- **The cure:** a stated plenum stays as stated while the size moves.
- **N1's question, answered by measure:** the line that takes the plenum's gas again at each step (`mPlenum`) does not pump. The air it uses is the heated one the plenum stands at (cold 288.5 K, warm 323 to 325 K, equal to the gas's own to 0.01 K). With N1's alternative, the mass by the volumes' ratio, the manifold is the same within 0.005. The roadster and `first` typed to 250 mm, cold and warm: never above the engine left alone during the ramp. Probe: `probes/s1-plenum-in-the-ramp.cpp.txt`.
- **None of my rows could see it:** none of their builds states a plenum. Two shipped engines do, the big block and the small block with the carburettor.
- **What a build may state that the ramp writes** (the lead's question). New at every step with this patch: the throttle's area, the idle valve's, the plenum's volume. The throttle is put back in the same step, before anything reads it. The rest (the bore's parts, the valves, the masses, the boost machine) went by the moving size before this patch. **Each of 14 sizes stated on `first` in turn, the bore typed +30 % and back twice: each stands as stated, the manifold at most 0.47 for 0.40, no tick** (at most 1.95 times its own idle's corner). It is a nightly case now; on the fault it reads 25.9 and 2.93.

**A mistake on the way:** the first tier of 30 Dec had four reds of its own, "lands on the fresh start's engine to the bit": I had kept the ramp's length in a field of its own, which a fresh start holds at 0. N1's `Ramp` keeps it already; the field is gone, and no sample changed (8 scenes, digit for digit).

**At a load** (measured on two-stage and continuous-lift engines only, 5800 rpm full throttle on the dyno, +12 % of bore or +25 % of displacement): the engine runs on, corners at most 1.50 of its own. VER3 has read full throttle and a load by its own probes.

**Beside it:** the dials that ease at a load: filed, `s1-dials-at-rest.md`.


*A trace for the lead: measured and read; no patch. On the tip 3c01989, `first`, warm, idling, unless said. "Corner": the largest second difference of the output after the write, over the louder of the engine left alone and the engine it becomes (N1's meter, `n1-pipes-ramp.md`, section 7).*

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

### The patch as written (twenty moments; the worst, then the median)

| `first` | | N1's law alone: dragged | with the patch | the wheel | with the patch |
|---|---|---|---|---|---|
| +12 % | newer | 1.06 (1.02) | 1.12 (1.03) | 1.16 (1.05) | 1.11 (1.02) |
| | older | 0.92 (0.87) | 0.95 (0.89) | 0.96 (0.88) | 0.94 (0.91) |
| +30 % | newer | 1.25 (1.12) | 1.17 (1.08) | 1.53 (1.26) | 1.16 (0.98) |
| | older | 1.14 (0.99) | 1.15 (1.03) | 1.15 (1.06) | 1.15 (1.06) |
| 170 mm | newer | 1.36 (1.24) | 1.31 (1.21) | 1.44 (1.31) | 1.51 (1.32) |
| | older | 1.61 (1.53) | 1.56 (1.50) | 1.91 (1.70) | 1.86 (1.69) |
| 250 mm | newer | 1.15 (0.99) | 1.07 (0.92) | 1.45 (1.22) | 0.98 (0.88) |
| | older | 1.92 (1.84) | 2.00 (1.84) | 2.35 (2.24) | 2.10 (2.01) |

| Typed, other builds and sizes | N1's law alone | With the patch |
|---|---|---|
| The roadster, bore to 170 mm | 4.11 (2.26) | 1.10 (1.00) |
| The roadster, bore to 250 mm | 2.70, **dead** | 1.10 (1.00) |
| **The default V8, displacement to 20 l** | 1.35, **dead** | 1.93 (1.73) |
| The small four, displacement to 20 l | 2.07 (8 moments, the tip) | 2.14 (1.97) |
| The hot-vee V8, bore to 170, 250 mm | 65 (4.13), 5.96 (4.57), **dead** | 2.40 (2.31), 2.87 (2.65) |
| `first`, stroke to 250 mm, newer, older | 1.00, 0.94 (8 moments, the tip) | 0.93, 0.94 |

Typed on `first`, with the patch: +12 % 1.71 newer, 1.17 older; +30 % 1.75 and 1.33; 170 mm 1.49 and 2.11; 250 mm 1.29 and 1.91. **None stalls, in any row.** Every row as printed: `data/s1-large-size-rows.txt`.

**How it follows the hand** (`first`, newer; seconds after the change begins):

| Bore +30 % | The volume half there, today / patch | 95 % there | The pipes 95 % there, N1's law / patch |
|---|---|---|---|
| dragged over 1 s (the hand: 0.54, 0.96) | 0.58 / 0.57 | 1.00 / 0.99 | 1.09 / 1.09 |
| the wheel (the hand: 0.41, 0.71) | 0.42 / 0.43 | 0.76 / 0.74 | 0.85 / 0.85 |
| typed | 0.03 / 0.14 | **0.12 / 0.23** | 0.52 / 0.52 |

## The older low item: the pipe dials that ease at a load

**The cause, read and confirmed:** `configure()` does set the smoothed dials to the file's, in the reference, too. But a stopped engine is configured again only if `dialsMoved()` says so, and that asks about the layout, the fuel, the air, the size and the geometry, not about these dials. A build that differs in them alone starts from the last ones: `parts/exhausts/truck-stack` begins at a muffler of 0.500 for the file's 0.600 (measured, loaded alone or after the default V8; after `first` or the V12, which change the layout, it begins at 0.600).

**How much, measured 30 Dec** (every file loaded onto the stopped default, `s1-dials-at-a-load` probe): 6 of 306, all exhaust parts; the pipe dials ease for some 0.3 s into the start. The same for a dial turned by hand on a stopped engine. **A low item.**

**The cure is filed: `s1-dials-at-rest.md`.** Tried and dropped before it: setting the eased dials and re-making the pipes without a configure. It left the cylinders' volumes, the runners and the idle where they were.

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

## After the window: the day case's cost, and the plenum's line (31 Dec)

`patches/s1-high-band-day.patch`, sha256 `e04a84b5`, tests only, over s1-volume-clock 9bc5a69d.

**The high band's day case: 62 s to 17 alone, 17.4 s with four entries at once.** Most of it was not listening. Each of its six runs compiled `sim/` for a player of its own. The kept player, reset, is a fresh one to the bit (EngineTest holds that), so the runs share one compile. `first`'s null was played twice and is played once. And it says 5 s but heard 10, its blocks counted at 256 samples and played at 512: the day now hears 5; the night keeps its 10, its bounds having been read on them.

The old form against the new, high band over the null (dB) in the case's three drives, on six simulators:

| simulator | old | new | verdict, both |
|---|---|---|---|
| the window's | +2.6, +1.9, +0.8 | the same | green |
| the pipes stepped | +21.2, +13.8, +8.4 | the same | red, 5 checks |
| the pipes in 10 ms | +3.2, +2.5, +2.0 | the same | green |
| in 40 ms | +2.9, +2.6, +0.9 | the same | green |
| in 80 ms | +1.6, +2.3, +0.9 | the same | green |
| the volume at 20 a second | +2.7, +1.7, +5.5 | +2.2, +1.5, +5.5 | red, 1 check |

**Is it blind to a ramp of 10 ms? No: on the window's `sim` there is nothing there to hear.** The pipes' shortest ramp made shorter (0.25 s as shipped), the high band's three drives, and beside them the click's day case (bound 2.4):

| the pipes' ramp | high band, dB (bound 5) and step (bound 1.5) | | the click, up / back | |
|---|---|---|---|---|
| each step | +21.2 x55; +13.8 x18; +8.4 x4.8 | red | 28.96 / 4.55 | red |
| 1 ms | +14.7 x12.5; +9.0 x7.8; +3.2 x2.1 | red | 13.33 / 1.46 | red |
| 2 ms | +11.4 x8.0; +6.4 x5.0; +1.3 x1.2 | red | 9.66 / 0.99 | red |
| 4 ms | +7.6 x4.4; +4.1 x3.1; +1.5 x1.1 | red | 3.23 / 0.99 | red |
| 6 ms | +4.1 x2.4; +1.6 x2.3; +1.9 x1.1 | red | 1.54 / 0.98 | green |
| 10 ms | +3.2 x1.5; +2.5 x1.5; +2.0 x1.0 | green | 1.13 / 1.02 | green |
| 40, 80 ms | +0.9 to +2.9, x1.0 to x1.4 | green | 1.13 / 1.04 at most | green |

(The first drive's step is printed and not held, as the case says.) The high band is the finer ear of the two here: red up to 6 ms, where the click is up to 4. Why 10 ms is harmless: since s1-volume-clock the size itself takes at least 0.1 s to arrive, so what the pipes follow creeps, and a ramp of 10 ms has no jump left to hurry.

**On 1d41b0ad it was otherwise:** there 10 ms clicked (2.47, red) and this case was green (+1.5 dB, x1.24), blind to it; the click's case held that law. So the two cases are kept together, and the click's comment (2.76 at 10 ms) speaks of that older simulator. No card: on the window's `sim` I found no ramp that one of the two hears and both let pass.

*Corrected:* I wrote here first that the click's cases "have the 10 ms". On the window's `sim` they do not, and need not.

The click's day case shares the waste: 19 s to 12, its figures the same.

**The plenum's line** (`intk.mPlenum` taken again as the size moves; N1's, 266e96c8; VER3's LOW 1). Taken out, the manifold's least over the way moves by at most 0.011 of an atmosphere: no harm, as said. It stays, since taking it out is a change of `sim/` that buys nothing, and a case now holds it: `a plenum growing with its engine keeps the pressure it stands at` (day, 10 s, most of it the compile). A tenth of a second after the write the manifold stands at 0.990 to 0.995 of the same engine's left alone; without the line, at 0.968 to 0.981. The bound, 0.985, was set on 8 moments and held on 12 others. Red with the line out.

**Runs:** every "geometry in place" entry, day and night, 47 of 47; lint ok. No whole tier: one test file.
