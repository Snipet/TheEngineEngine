# d-neutral-paddle: a manual's paddle into neutral no longer stalls the engine (card D, 24 Dec)

`docs/handoffs/patches/d-neutral-paddle.patch`: one commit (3cf8dbf), sha256 6e1060fe02757105…. It is the refile of
17:03, which replaces 94c6c27 / c8a511e3. The `sim/` patch-id is unchanged (ddf40de0…), so HEAT's and VER's second
hands carry. It is HEAT's long
census item 1 (`long-quiet.md`): a manual shifted from first to neutral at a stand kills its engine.

**Base:** the guard stack, e97ac65b + s1-guard-bounds (dbe5a4d) + p-guard-bounds-bake (f2ce0d5). The sim tree with
the patch is c6b2c83. It touches `sim/vehicle/gearbox.fm` (8 lines) and adds `tests/sim/vehicle/NeutralTest.cpp`.
It lands in a simulator window, on the owner's word in my session.

## The cause, confirmed

- `gearbox.fm`, the manual's paddle shift: `robot = (to != 0 ? launch : 1.0f) * open`. For neutral, the clutch opens
  by 35 ms and closes again from 60 to 210 ms.
- `vehicle.fm:622` couples through `box.from` while the shift lasts (gA = ratioOf(from), capA = clutch × robot,
  aFrom 1).
- So the clutch closes into FIRST on a standing car. It pulls the car and drags the engine down. This is X-056's
  fault on the other box: the sequential was mended on 27 Nov.

**Measured on the guard stack, before the mend:** started from the key (cold, not HEAT's warm), first, then neutral
5 s later at a stand. The boxer four, the side-port rotary and the supercharged V8 fall to 0 rpm after the press. The
other 13 manuals dip to 222-614 rpm.

## The mend

On the manual's paddles, a press into neutral takes the dogs out at once (gear = 0, no shift timeline), as the
sequential's do. Out of gear nothing is driven, so the clutch's closing afterwards is harmless. Nothing else changes.
At speed the engine is freed and the car coasts.

**The bike:** not affected. Its downshift from first sets gear = 0 at once, and its coupling always uses
ratioOf(box.gear), never a from gear. No change.

## The case (tests/sim/vehicle/NeutralTest.cpp)

**The fast line, in the default tier.** The three manuals that died, standing:
- before the mend: 0 rpm after the press, and the car moved (red);
- after: 921 to 1027 rpm.

**Out of reverse, standing, in the default tier** (VER's low 1, the refile). The mend's `gear != 0` takes reverse to
neutral at once as well, and that path was broken too. The line: down into reverse at a stand, then up into neutral,
on the boxer four, the hot hatch and the supercharged V8.
- With the mend: 1027, 1074 and 921 rpm, the car still.
- Red without the mend, and red with the mend narrowed to `gear > 0`: 0, 594 and 384 rpm (VER's figures).

**The nightly sweep**, about 9 min on 4 cores: all 16 manual archetypes, three ways, **208 assertions** green with the
mend (16 builds × 13). My first page said 217. That was one run of `[neutral]`, which also ran the fast line's 9
(3 builds × 3). VER's 208 is the sweep's own count, and correct.
- **Standing:** the lowest speed after the press is 895 to 1124 rpm. Before the mend it was 222 to 614, or 0.
- **After a stop:** braked at 0.3 from about 9 m/s to a stand by 14-15 s (traced), neutral at 16 s. Every one lives.
- **At speed:** neutral while rolling at 3.6-11.8 m/s. Every one coasts at about 0.13 m/s per second with no engine
  braking, its engine back towards idle.

**What a paddle box should do at speed:** select neutral and drive nothing. The engine falls to its idle, and the car
coasts on drag and rolling resistance. The case holds this as a deceleration under 0.5 m/s² and an engine under
2,500 rpm 2.3-2.8 s after the press.

## Older than this patch: a press during another shift is dropped (VER's find; a proposal, not in this patch)

**What happens:** the manual's paddles read `ups` and `downs` from the counters on every call, and `lastUp`/`lastDown`
advance even while a shift runs. A press is acted on only under `if (!shifting)`, so one made during another shift's
210 ms is used up and lost in silence. VER's case: up to second at 9.0 s, downs at 9.08 and 9.16, and the box ends in
2. The sequential reads the same way over its 60 to 100 ms.

**My proposal, for the box's next window:** keep at most one pending request while a shift runs, as a net count
(+1 or -1: an up and a down cancel). Take it the moment the shift ends, through `asked()`'s usual refusals (the
redline guard on a downshift, reverse only at a crawl). A press beyond the one held is refused, and `refused` is set
so the panel can show it.
- So a double tap gives two shifts back to back, and a burst of three gives two and a refusal. Nothing is lost
  without a sign.
- I have no source in hand for what a particular make does here. The proposal stands on what a person tapping twice
  expects (two gears) and on the box never acting on a press it cannot carry out.
- The case to hold it: up at 9.0 s, down at 9.08: the box ends in 1. Up at 9.0, up at 9.08 from first: ends in 3, the
  second shift starting at 9.21 s.

## Checks (24 Dec, dev RelWithDebInfo, the patch's commit over the base)

Predictions were written at 14:42 UTC, before any of these ran.

- **The census** ([.simhash], TEE_SIMHASH_PARTS=1, one binary, the base's sim against the patch's, 14:56-15:12):
  **0 of 306 differ**, as predicted (its window drives no car). That is 0 of 306 in the hash's 3 s drive, a lower
  bound.
- **[guard]:** 11 of 11, 1661 assertions (15:13).
- **The six nightly fuzz entries** #220-#225 (15:13-15:29): **6 of 6**.
- **The whole default tier** (`ctest -LE nightly -j4`, 15:29-16:10, built with 0 warnings): **1053 of 1054**. The
  one red is `host.sim.bakes`, the 5 stale-key cases at EngineTest.cpp:1422, as with any change under sim/.
- **Movers:** nothing beyond the new case. The census is 0 of 306, and the tier's other 1053 are unchanged in
  verdict.
- **Not run:** the rest of the nightly tier.
- **The refile (3cf8dbf):** its whole default tier (built 17:03 with 0 warnings; `ctest -LE nightly -j4`, 17:03:22 to 17:46:49 UTC) is **1054 of 1055**. The one red is `host.sim.bakes`, the same 5 stale-key cases at EngineTest.cpp:1422.
