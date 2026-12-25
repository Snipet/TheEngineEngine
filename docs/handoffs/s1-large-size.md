# A big size typed on a running engine: the ticks, and an engine that stalls (S1, 24 Dec)

## PAUSED, 25 Dec (the owner's pause; the lead, 00:09 UTC). S1's whole state

**Filed, nothing landed:**

| Patch | sha256 | Read |
|---|---|---|
| `s1-guard-bounds.patch` | `04e6dd49...` | VER: GO; the integrator took it; waits for the owner's word |
| `s1-cam-events.patch` | `b80186d3...` | VER: GO |
| `s1-cam-maps-smoothed.patch`, refiled over those two | `b02bee01...` | VER: GO on 4df39a54, the same change; the refile not read |

**Half done, in `patches/`, both named NOT-FILED:**

1. **The cam at rest near the idle** (`s1-cam-rest-NOT-FILED.patch`, on the three above; page `s1-cam-rest.md`, its own head). Its checks have ended with **one red of its own, not explained**. It must not be built into the tables' tree yet.
2. **The large size, this page** (`s1-volume-clock-NOT-FILED.patch`, sha256 `2845e8c2d059bd7d1b9dc615fa8af8b3b206445625f7dcf2abf5dcaf07af3be2`). It lies over `g-solve-open-older-held-v2` and N1's law c1a6a59c. **N1's file has moved since (the lead: cfd0cfc), so it wants rebasing.** Measured in full (below); its two quick cases passed; **its tier, its nightlies, N1's nightly sound rows, the census and the long fuzz have not run.** I stopped them for the cam's order.
3. **The dials eased at a load:** one line in `dialsMoved()`, tried in scratch only (`data/s1-dials-at-a-load-scratch.diff`). No case, no checks.

**What I would do next, in this order:** find the cam at rest's red; its bake with P's idle gates, and H2's rows; file it. Rebase the large size on N1's final file, run its checks, file it to N1, VER-F and X. The dials.

**FOR THE LEAD:**

- **The cam at rest changes 15 of the 306 builds, not the V12 alone:** the 14 archetypes with a cam map and `first.json`, in one second of idle, one of full throttle and one after the lift. By how much is not measured.
- **N1's nightly row, newer exhaust, +12 % typed, is bounded at 1.66. I read 1.71 there with my patch, and 1.66 with N1's law alone,** where N1 reads 1.29: our moments differ. N1's own case on my patch decides, and has not run. If it is red, is the row's bound N1's to restate, or my pace to slow?
- **The hot vee typed to 250 mm reads 2.87 with the patch,** the highest of all. I did not measure it before the patch, so I cannot say it is better.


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
| The hot-vee V8, bore to 170, 250 mm | not measured | 2.40 (2.31), 2.87 (2.65) |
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
