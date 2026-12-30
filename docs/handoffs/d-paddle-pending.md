# d-paddle-pending: a paddle press made during a shift is kept for its end (card D, 24 Dec)

`docs/handoffs/patches/d-paddle-pending.patch`: one commit (787d779), sha256 bc7e4df2fe987595…: the refile of 21:50, which replaces 4bce092 / eb1578d4
(itself the refile of 19:17, replacing 7a35f07 / 58cabb19) and adds the dual clutch and the level case (the lead's ruling, 19:11). It answers the lead's
ruling of 17:47 on VER's find (`d-neutral-paddle.md`, "Older than this patch").

**Base:** the guard stack + d-neutral-paddle (3cf8dbf). The sim tree with it is acd68d3. It touches
`sim/vehicle/gearbox.fm` and adds `tests/sim/vehicle/PaddleTest.cpp`. It lands in a simulator
window after d-neutral-paddle, on the owner's word in my session.

## What was wrong

A paddle box (the manual's paddles, the sequential, the dual clutch) worked out `ups` and `downs` from its counters on every call, but
acted on them only between shifts. A press made inside another shift (the manual's 210 ms, the sequential's 60 to
100 ms) was used up and lost in silence, so a double tap gave one shift.

## The mend

- **One request kept during a shift,** as a net count (an up and a down cancel). It is taken when the shift ends,
  through `asked()`'s usual refusals.
- **A press past the one kept is refused with its sign.** So is any request the box cannot carry out: a down past 97 %
  of the redline, reverse at speed, past the top or the bottom gear. Before, those last were silent too.
- **The sign:** car.shift 3, held 0.3 s. A sign one call long is 16 samples, under a millisecond, which no panel frame
  and no telemetry block is sure to catch. 0.3 s is some 18 frames of a 60 Hz panel. **A panel reads it as a level,
  not an edge:** car.shift is 3 throughout the 0.3 s, so any frame or block taken in it sees the refusal. The case
  reads it at 5, 100, 200 and 280 ms after the refused tap.
- **The sequential and the dual clutch** have the same counters, so they get the same rule. The dual clutch is the box
  most people know paddles from. Its shift lasts the build's shift time, 0.15 s by default.
- **The automatic has no manual mode in this model.** Its gear is the lever's R, N, D and its schedule, and it reads
  no presses, so it has nothing to keep. My page of 19:10 said it "read its presses the same way": wrong. Its
  `if (!shifting)` guards the schedule, not a press.
- **No source** for what a particular make does. It stands on what a person tapping twice expects (two shifts) and on
  the box never losing a press without a sign. The owner is told and may say otherwise.

## The cases (tests/sim/vehicle/PaddleTest.cpp)

On the supercharged V8 (manual paddles, taps 80 ms apart), the rally five (sequential, taps 30 ms apart: its up is
60 ms) and the turbo four (dual clutch, taps 80 ms apart: its shift 0.15 s):

| case | with the patch | before it |
|---|---|---|
| up, then down inside the up | ends in first | ends in second |
| up, up from first | ends in third | ends in second |
| three ups inside one shift | third, with the sign, read as a level 5 to 280 ms after the refused tap | second, no sign |
| a down kept from inside an up out of first at its top (642 of 649, 722 of 733, 693 of 712 rad/s) | refused at the shift's end with its sign; stays in second | second, no sign |

51 assertions green with the patch. Before it, 27 of 51 are red. The turbos are slow in first at full pedal, so each
over-rev case presses at its own top, traced: the rally five 381 rad/s at 9 s and 546 at 9.75 against 733, pressing at
10.8 s; the turbo four on its limiter from some 9.75 s, pressing at 10.5 s.

## Checks of the first filing (24 Dec, dev RelWithDebInfo, 7a35f07 over its base; predictions written 17:48 UTC before any run)

- **The census** ([.simhash], TEE_SIMHASH_PARTS=1, one binary, 3cf8dbf's sim against 7a35f07's, 17:58-18:17):
  **0 of 306 differ**, as predicted. That is 0 of 306 in the hash's 3 s drive, a lower bound.
- **[guard]:** 11 of 11, 1661 assertions.
- **The six nightly fuzz entries** #220-#225 (18:18-18:32): **6 of 6**, as predicted. Their random presses come
  0.25 s apart, longer than any paddle shift, so none lands inside one.
- **The vehicle group's default tests:** 40 of 40.
- **The whole default tier** (`ctest -LE nightly -j4`, 18:32-19:10 UTC, built with 0 warnings): **1056 of 1057**. The one red is `host.sim.bakes`, the 5 stale-key cases at EngineTest.cpp:1422, as with any change under sim/.
- **Movers:** nothing beyond the new cases. The one change that can reach other rows is car.shift reading 3 for
  0.3 s where a press is refused; that is telemetry, not physics.

## Checks of the refile (4bce092 over 3cf8dbf; the same predictions)

- **The census** ([.simhash], TEE_SIMHASH_PARTS=1, one binary, 3cf8dbf's sim against 4bce092's, 19:18-19:35):
  **0 of 306 differ**, a lower bound (the hash's 3 s drive).
- **[guard]:** 11 of 11, 1661 assertions.
- **The six nightly fuzz entries** #220-#225 (19:35-19:50): **6 of 6**.
- **The vehicle group's default tests:** 40 of 40.
- **The whole default tier** (`ctest -LE nightly -j4`, 19:52-20:37 UTC, built with 0 warnings): **1056 of 1057**. The
  one red is `host.sim.bakes`, the 5 stale-key cases at EngineTest.cpp:1422.
- **Movers:** none but the new cases.

## The last refile (787d779: VER's GO WITH 2 LOW and its note, the lead's 19:17)

- **The lever's refusal holds its sign 0.3 s too** (VER's note, ruled in), as one sign of one kind. Before, a lever
  moved into a gear that will not go in (reverse at speed, a gear the synchromesh refuses) and straight out showed it
  only the milliseconds it stood there. The case: away in first, the lever into reverse at speed for 20 ms and back to
  neutral. car.shift reads 3 at 100, 200 and 280 ms after the lever came back, and is over by 450. Before the refile, 0
  at all three.
- **VER's LOW 1, said in the code, no mend:** `ups` and `downs` are one call's counter deltas (16 samples). An up and a
  down inside one call cancel, and a counter that moves by 2 in one call counts once. A script could do that; a person
  cannot.
- **VER's C, new behaviour a person meets:** two taps up from neutral at a stand are first and then second, so the car
  launches in second. It doesn't stall: its lowest 934, 1030 and 773 rpm on VER's three manuals.
- **The blank line at the end of PaddleTest.cpp is out;** `git am` applies the patch with no warning (checked on a
  clean worktree over 3cf8dbf).
- **The cases:** 57 assertions in 3 cases, green.

**Its checks** (787d779 over 3cf8dbf; dev RelWithDebInfo):
- **The census** (3cf8dbf's sim against 787d779's, 22:56-23:14 UTC): **0 of 306 differ**, a lower bound.
- **[guard]:** 11 of 11.
- **The six nightly fuzz entries:** 6 of 6.
- **The vehicle group:** 41 of 41.
- **The whole default tier** (`ctest -LE nightly -j4`, 00:22-01:02 UTC 25 Dec, after the machine's restart cut the
  first run at test 309): **1057 passed, 1 failed, 0 skipped of 1058**. The one failure is `host.sim.bakes`, the 5
  stale-key cases.
