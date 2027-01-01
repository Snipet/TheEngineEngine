# B: the bake's lowering read as soon as its thread runs (`b-bake-lowered-early.patch`): FILED for VER-S

*1 Jan 2027, 03:57 UTC by `date -u` (03:57:50). The lead's card of 02:19, filed on the lead's word of 03:02. Tests
only: `tests/shell/app/BakeLoweredTest.cpp`, the one case "app: the bake is below the audio where a device plays,
and not lowered with none" (today's line 94).*

## The file

`patches/b-bake-lowered-early.patch` (sha256 18fccce5), one commit, a5e39a5c (tree 1492865b), over the branch at
a542aaff1. A plain `git am` applies it with no `-3`, and it applies plain on b38d076d9 too.

## Why: where the case's seconds went (MEASURED, Linux, 4 cores, alone, three runs)

21.1 s in all (20.9 to 21.4):
- the engine's load and its first compile: 7.9 to 8.5 s;
- then two passes, with an audio device and with none, each of:
  - the mild six opened, its bake at FULL waited to its end: 3.9 s;
  - an edit, and that bake waited to its end: 2.5 s.

## The fact is there much earlier (READ, and VER-S's read the same)

- A `CalibrationBakeService` starts one thread, its coordinator, in its constructor (`host/src/Bake.cpp:1598`).
- That thread lowers itself as its first act, before it takes the lock or any bake (`Bake.cpp:2034-2035`:
  `if (options_.lowered) lowerThisThread(Background::Bake);`). It then runs every bake of that service in its loop:
  the opening bake and an edit's alike.
- So the count of bake threads that lowered themselves is final for the service once its thread runs. Waiting for
  a bake's end adds nothing to either half, and neither does an edit's bake after it.
- VER-S: this is the one call site that counts `Background::Bake`. Its workers count as `Worker`, the full-rate
  compile as `Compile`. The states Baking and Checking are set only on that same thread, after that line. What is
  given up is a later bake thread lowered, or not, apart from the first; no code makes one today. The workers' own
  lowering was never in this case's count (EngineTest's bake cases have it).

## What the case does now

1. Open the build, with no bake cache.
2. **The premise, a REQUIRE:** frames, by the bake's progress, until its own thread runs (its words begin "Baking" or
   "Checking"; never "Bak", since "Bakes in a moment" is set by the interface's side and proves nothing: VER-S). A 0
   is then a thread that did not lower itself, never one not yet begun.
3. Read the count, then drop the panel while its bake runs: a drop mid-bake, twice a run. The drop measured 0.02 s
   each time. The process ends clean after it by this tier; whether any thread is left is for the sanitizer's tier
   to say. I have not run that one.

**No bake cache** (VER-S's find, 1 Jan 03:04): a table found in a cache by its exact key is taken with no word at
all ("Checking" is for one from another program), so the premise would wait. The case clears `TEE_CACHE_DIR` before
each panel (`_putenv` on Windows, `unsetenv` elsewhere). MEASURED, the guard's red:
- the old form of the case, run with `TEE_CACHE_DIR` set to a folder: green, with 3 files left in it;
- the early read without the guard, over that folder: it did not pass. It was still waiting when a 600 s timeout
  killed it, with no output. Its own 300 s stall check did not report first, and I do not know why;
- with the guard, over the same folder: green, 11.3 s.

An earlier claim of mine (that two runs over one cache folder were both green, so there was no condition) was wrong:
the early read writes no table, so those runs never had a cache. VER-S caught it.

## Seconds, before and after (MEASURED, Linux, 4 cores)

| | before | after |
|---|---|---|
| the case alone (three runs each) | 21.1 s | 11.2 s |
| the case, four abreast in the eight `shell.app.cases` shards | 20.78 s | 12.54 s |
| `shell.app.cases.8`, four abreast | 53.36 s | 49.55 s |

What is left is the 7.9 s engine load, which only a kept engine a process would spare: the card already ruled for
later.

**On Windows**, K's figures from CI's logs: 58.3 and 59.0 s on 0429792f; 77.1 s on ce7e9cf2; 79.9 s on the mended
head. Not measured here on Windows.
- Whether my full-rate cards (bacbc1005) caused the rise: NOT on Linux's evidence. I measured the case in its old
  form, three runs each, on 0429792f, the head, and the head with bacbc1005 reverted: 20.6 to 20.9 s on all, every
  phase the same to a tenth, and no full-rate compile started on any. At QUALITY Full, `FullRateProgram::of(the
  playing program)` hands back the playing program itself.
- **K's third Windows reading (the lead, 03:58 UTC):** `main`'s own run of the SAME tree, 0e841ee6, gave the case
  48.777 s, against 79.895 s on an earlier run of that tree (and `shell.app.cases.8` 108.96 s). The readings in all:
  58.290 and 58.951 on 0429792f; 77.138 on ce7e9cf2; 79.895 and 48.777 on 0e841ee6, two runs of one tree. So on
  Windows the rise is MOSTLY THE RUNNER: between those two runs the two assistant cases moved by 0.84 to 0.86 of
  their time, the bake case by 0.61.
- The lead's guess below is NOT SHOWN AND NOT REFUTED by those readings. It was to be held against the next Windows
  log, not a finding: the case waited for the END of bakes
  lowered by design, in a shard beside entries that bake at normal priority, and Windows gives a BELOW_NORMAL thread
  far less there than Linux gives a nice-10 one. If so, this form is the cure: it no longer waits for what is
  lowered.

## What this case no longer times, and which case does

This case no longer times a lowered bake to its end, and no longer makes an edit's bake. A bake waited for to its
end, lowered, is still timed by:
- `tests/shell/app/QualityBakeTest.cpp` (its `settled()`, by the bake's progress, and the roadster's bakes);
- `tests/shell/app/FullRateCurveTest.cpp`.

So a bake that became slow to end would still show in those entries' seconds.

## Breaks, each red at its own half (MEASURED)

- The bake not lowered with a device (`app/FrameSources.cpp`, LateBake's `options.lowered = false`): "with a device",
  `0 == 1`.
- The bake lowered with no device (`options.lowered = true`): "no audio device", `1 == 0`.
- The cache guard taken out, over a filled cache: no pass (above).

## The tier on a5e39a5c, every tree from empty, 03:17 to 03:57 UTC

- lint ok (784 sources);
- the `dev` tree with no warning of ours: passed 1127, failed 0, skipped 0 of 1127;
- the app tree with no warning of ours: the window step passed 21, failed 0, skipped 0 of 21; its other `shell.`
  entries passed 47, failed 0, skipped 0 of 47.

## VER-S's GO (1 Jan, 04:00 UTC)

READ whole. MEASURED on Linux, over 0429792f with HEAT's three files:
- green three times, 9 to 10 s;
- green over a cache folder holding the six's finished bake, where today's form waited 300 s and went red;
- with the lowering taken out of `coordinator()`, red at the device half (`0 == 1`).

VER-S did not run the other break or the tier.
