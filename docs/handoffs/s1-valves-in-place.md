# A size on its way no longer builds every cam table again (S1, 31 Dec)

`patches/s1-valves-in-place.patch`, sha256 `b9cdbfdd035c3c2f9f4ff43e6df7078b43e55e1ff4d51d58158bd70a17d72025`. **Its order:** the tables' window's 23, `s1-cam-rest` 6d2278b0, `v-cam-write` 2420dec0, N1's law `n1-pipes-ramp-law-v2` 89dc251f and its rows 44dadf0c, then this. `s1-volume-clock` goes over it. It also goes plainly with either of the first two left out. For VER3, before the large size; V (the split below); N1 (`shapeInPlace`).

**What it is for:** on `main` today a bore or a stroke typed on a running engine costs far more than real time while it moves. The sound breaks up. VER3 found it on my larger patch; the fault is older than that patch.

## What it does

While a size moves, `shapeInPlace` made the valves again at each step, 3000 times a second. That solved every cam and built all ten of its tables. A size changes neither the cams nor their lift, only the areas behind the valves.

- **On the way:** the cams stay as they are solved; only the areas in the tables in use are filled again (`Lab::resize`, `Valvetrain::resize`).
- **Where the size lands:** everything is built, once, as a fresh start builds it, to the bit.
- **A cam or a valve written while a size is on its way** goes the old way: the whole build. The size's next steps then fill the new tables.
- **For V, how the build is split from the refill:** `Lab::apply` alone solves cams. `Lab::resize` calls no `solve`: it takes `cam[i]` as it stands, builds the area from it and the new head, and places it at the profile's shift. `lab.resized` says that a whole build is owed; `Lab::setup` clears it.
- A rotary, the reference's valve model and a changed cylinder count go the old way.

## What it costs, before and after (measured)

This session's machine (Intel Xeon, 2.10 GHz), the thread's own CPU time for a block of 512 samples, which lasts 10.67 ms. The warm engine idling; one write. "Before" is N1's law alone, which here is what `main` does.

| Typed | Before: the worst block | Blocks over their time | Behind by | **After: the worst block** | **Over** |
|---|---|---|---|---|---|
| `first`, bore +30 % | 82 ms | 25 | 632 ms | **3.3 ms** | **0** |
| `first`, bore to 250 mm | 91 ms | 28 | 1417 ms | **4.5 ms** | **0** |
| The 7.4 big block, +30 % | 72 ms | 26 | 522 ms | **8.1 ms** | **0** |
| The V12, +30 % | 94 ms | 22 | 634 ms | **8.4 ms** | **0** |

Before: one run; an earlier one read 25, 28, 25 and 26 over. After: the largest of four runs. **So the blocks over on `main`'s own typed bore are gone.**

**At the application's own 256 samples a block (5.33 ms),** two runs each: before, 35 to 49 ms at worst and 44 to 62 blocks over; after, **at most 3.5 ms, none over.**

`first` at 250 mm still stalls with this patch alone: that is the large size's, `s1-volume-clock`.

**The sound is the same to every printed digit** in the three scenes I compared with and without it.

## What was heard live (read in the code; not listened to)

**Gaps. Nothing is dropped, repeated or stretched.** The engine's time stops with the sound and goes on where it was.

- `SimHost::process` runs the block to its end however long it takes, and `Device::render` hands SDL exactly the frames it asked for. A late block is counted (`lateCallbacks`, the application's "dropouts") and nothing else happens: no fallback, no catching up, no lower quality.
- SDL 3.4.20 then has nothing to give the system. On macOS its queue holds six buffers of 256 frames, some 32 ms, at the size we ask for; on Windows about one period beyond the one playing. Past that the system plays silence.
- For `first` +30 %: 0.27 s of engine took 0.9 s to make. What reached the speakers was 5 ms of sound, then a gap up to eight times as long, over and over (judgement, from the measured cost).
- The loop budget, which would stop the engine, is off unless the application is started with `--checks`.

A render to a file never had this fault: it takes longer, and is the same.

## The checks

- **The tier,** on the window's 23, its four tests patches, `s1-cam-rest`, N1's two and this: 1101 passed, 2 failed, 0 skipped of 1103. Both fail only for want of the bake: `host.sim.bakes`, `ui.build`.
- **The nightlies** of geometry, the bores, the ramps, the valves, the open end, the dyno and the long fuzz, on the same tree: 45 of 45. **N1's rows among them: 14 of 14.**
- **The census: 0 of 305 builds move** against N1's law.
- **The case,** without a clock: "a size on its way builds no cam table again until it lands". A mark is left in a table nothing on the way needs; it may be built again in at most 2 of 281 blocks. It reads 1. **The break** (the old way back): 50 blocks, red.
- **Two-stage cams and continuous lift** while the size moves, at idle and at 5800 rpm full throttle on the dyno (measured with the large size over it): at most 3.4 ms a block, corners 1.00 to 1.50 of the engine's own. The old way threw a two-stage engine off its high lobe for 9 blocks; this does not.
- **V's cam travel** (one cam write) with both of mine: at most 5.7 ms a block, none over.

Probes: `probes/s1-size-cost.cpp.txt` (512 a block), `probes/s1-size-cost-256.cpp.txt`, `probes/s1-lift-while-resizing.cpp.txt`.

**A mistake on the way:** my first probe at 256 samples played 512 (the test bench's fixed block) and judged them against half their time. Those readings are thrown away.
