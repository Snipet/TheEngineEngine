# d-paddle-pending: a paddle press made during a shift is kept for its end (card D, 24 Dec)

`docs/handoffs/patches/d-paddle-pending.patch`: one commit (7a35f07), sha256 58cabb196d74ac16…. It is the lead's ruling of 17:47
on VER's find (`d-neutral-paddle.md`, "Older than this patch").

**Base:** the guard stack + d-neutral-paddle (3cf8dbf). The sim tree with it is 1c4e921. It touches
`sim/vehicle/gearbox.fm` (48 lines in, 5 out) and adds `tests/sim/vehicle/PaddleTest.cpp`. It lands in a simulator
window after d-neutral-paddle, on the owner's word in my session.

## What was wrong

A paddle box (the manual's paddles, the sequential) worked out `ups` and `downs` from its counters on every call, but
acted on them only between shifts. A press made inside another shift (the manual's 210 ms, the sequential's 60 to
100 ms) was used up and lost in silence, so a double tap gave one shift.

## The mend

- **One request kept during a shift,** as a net count (an up and a down cancel). It is taken when the shift ends,
  through `asked()`'s usual refusals.
- **A press past the one kept is refused with its sign.** So is any request the box cannot carry out: a down past 97 %
  of the redline, reverse at speed, past the top or the bottom gear. Before, those last were silent too.
- **The sign:** car.shift 3, held 0.3 s. A sign one call long is 16 samples, under a millisecond, which no panel frame
  and no telemetry block is sure to catch. 0.3 s is some 18 frames of a 60 Hz panel.
- **The sequential** has the same counters, so it gets the same rule. The automatic and the dual clutch read their
  presses the same way and are left as they are: not ruled.
- **No source** for what a particular make does. It stands on what a person tapping twice expects (two shifts) and on
  the box never losing a press without a sign. The owner is told and may say otherwise.

## The cases (tests/sim/vehicle/PaddleTest.cpp)

On the supercharged V8 (manual paddles, taps 80 ms apart) and the rally five (sequential, taps 30 ms apart: its up
is 60 ms):

| case | with the patch | before it |
|---|---|---|
| up, then down inside the up | ends in first | ends in second |
| up, up from first | ends in third | ends in second |
| three ups inside one shift | third, with the sign | second, no sign |
| a down kept from inside an up out of first at its top (642 of 649, 722 of 733 rad/s) | refused at the shift's end with its sign; stays in second | second, no sign |

26 assertions green with the patch. Before it, 10 of 26 are red. The rally's turbo is slow (381 rad/s at 9 s, 546 at
9.75 against 733, traced), so its over-rev case presses at 10.8 s.

## Checks (24 Dec, dev RelWithDebInfo, 7a35f07 over its base; predictions written 17:48 UTC before any run)

- **The census** ([.simhash], TEE_SIMHASH_PARTS=1, one binary, 3cf8dbf's sim against 7a35f07's, 17:58-18:17):
  **0 of 306 differ**, as predicted. That is 0 of 306 in the hash's 3 s drive, a lower bound.
- **[guard]:** 11 of 11, 1661 assertions.
- **The six nightly fuzz entries** #220-#225 (18:18-18:32): **6 of 6**, as predicted. Their random presses come
  0.25 s apart, longer than any paddle shift, so none lands inside one.
- **The vehicle group's default tests:** 40 of 40.
- **The whole default tier** (`ctest -LE nightly -j4`, 18:32-19:10 UTC, built with 0 warnings): **1056 of 1057**. The one red is `host.sim.bakes`, the 5 stale-key cases at EngineTest.cpp:1422, as with any change under sim/.
- **Movers:** nothing beyond the new cases. The one change that can reach other rows is car.shift reading 3 for
  0.3 s where a press is refused; that is telemetry, not physics.
