# d-neutral-paddle: a manual's paddle into neutral no longer stalls the engine (card D, 24 Dec)

`docs/handoffs/patches/d-neutral-paddle.patch`: one commit (94c6c27), sha256 c8a511e3ab12f387…. It is HEAT's long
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

**The nightly sweep**, about 9 min on 4 cores: all 16 manual archetypes, three ways, 217 assertions green with the
mend.
- **Standing:** the lowest speed after the press is 895 to 1124 rpm. Before the mend it was 222 to 614, or 0.
- **After a stop:** braked at 0.3 from about 9 m/s to a stand by 14-15 s (traced), neutral at 16 s. Every one lives.
- **At speed:** neutral while rolling at 3.6-11.8 m/s. Every one coasts at about 0.13 m/s per second with no engine
  braking, its engine back towards idle.

**What a paddle box should do at speed:** select neutral and drive nothing. The engine falls to its idle, and the car
coasts on drag and rolling resistance. The case holds this as a deceleration under 0.5 m/s² and an engine under
2,500 rpm 2.3-2.8 s after the press.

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
