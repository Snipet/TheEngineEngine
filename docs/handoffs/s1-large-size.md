# A big size typed on a running engine: the ticks, and an engine that stalls (S1, 24 Dec)

*A trace for the lead: measured and read; no patch. On the tip 3c01989, `first`, warm, idling, unless said. "Corner": the largest second difference of the output after the write, over the louder of the engine left alone and the engine it becomes (N1's meter, `n1-pipes-ramp.md`, section 7). INTERIM: a wider run (8 moments over a whole cycle, more sizes) is going; its table comes here.*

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

## Where the ticks are made

Each part taken out by itself in a scratch simulator (one engine, one write, 4 moments):

| Tick | When | Taken away by | What it is |
|---|---|---|---|
| The first | 15 ms after the write | holding the cylinders' own volume (3.4 to 0.3 on the older exhaust) | the volume's glide: its first steps are its largest, 1.7 % of the volume every 16 samples to 250 mm |
| The second, newer exhaust | 0.53 s | not re-making the throttle's area (4.0 to 2.3, what is left being the first) | the throttle, three times larger in one sample, on a plenum the big cylinders have emptied |
| The third, where it does not stall (170 mm) | about 0.9 s | holding the masses (older 12.6 to 4.0) or the throttle (to 5.2) | the engine catching itself from 320 rpm with too much air: its first firings |

**Not the source:** the valves made again (the same to every digit without them), the pipes' ramp, the idle and redline, the work and clatter sizes. **Holding the plenum's volume back alone makes it far worse** (84 times): the throttle and the plenum have to go together.

## The older low item: the pipe dials that ease at a load

**The cause, read and confirmed:** `configure()` does set the smoothed dials to the file's, in the reference, too. But a stopped engine is configured again only if `dialsMoved()` says so, and that asks about the layout, the fuel, the air, the size and the geometry, not about these dials. A build that differs in them alone starts from the last ones: `parts/exhausts/truck-stack` begins at a muffler of 0.500 for the file's 0.600 (measured, loaded alone or after the default V8; after `first` or the V12, which change the layout, it begins at 0.600).

**The smallest cure:** the four pipe dials, the turbo's two and the cam's in `dialsMoved()`. Tried in scratch: all four files then start at their own values, whatever was loaded before. **The reference has the same gap** (`ref/engine.fm:1222`), and the null test's path would have to keep it.

**The case the lead asked for, "identical to the bit after two different builds", is not met by this alone.** After `first` or the V12 the first 1.5 s differ on every build, `default` included, dials or none. Something else is kept from the build before (judgement: the random numbers' place and the crank's angle). A case on the pipes' areas would hold; one on the sound would not.

**It is not one mend with the bore's:** the two share the easing, not the cause.
