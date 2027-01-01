# The Economy drop's bound: the fact in place of a tenth of a second (C, 1 Jan 2027)

*The macOS red of the push after the round (run 53049823445, head ce7e9cf2, job macos-arm64): `host.sim.bakes`, `tests/host/EngineTest.cpp:3405`, `CHECK(seconds < 0.1)` read 0.1139 s. The lead's orders of 23:25 and 00:48 UTC.*

**File:** `docs/handoffs/patches/c-drop-bound.patch`, commit `625f15a3` over `ce7e9cf2`. One file, `tests/host/EngineTest.cpp`, +8/-8, all of it inside the one block "an Economy service dropped while it prepares returns at once" (lines 3376 to 3406). The block keeps its 31 lines: every other line of the file is the same, at the same line number, so no other case's `__LINE__` moves. Nothing under `host/`. sha256 `50fa4dd6eb60557ae4f9e8464fe97765e8ccfcec770dbb84e61e4b6a7f511c3e`; patch-id `784dbd49c9132398f69ae27f12d703ad7a7c43ed`. Lint ok on the patched tree (784 sources). The whole default tier on it, alone: passed 1127, failed 0, skipped 0 of 1127 (2091 s; run at filing, by the lead's word of 01:23, and ended before 02:07).

## Is the drop slower by the push? No (measured)

The only change under `host/` between `0429792f` (`main`) and `ce7e9cf2` is `c-economy-threads-v3` (`Bake.h`, `Bake.cpp`, `Predict.h`, `Predict.cpp`). A scratch case (not filed) dropped an Economy service while it prepared, 200 times a set. It used the case's options (lowered false, debounce 0), and each drop had a compile of its own (at optimisation 0, to keep the sets short; the drop's road does not read it). The sets ran one at a time with nothing else running. The busy threads spin at normal priority.

| Machine and load | `0429792f` median / 99th / worst | `ce7e9cf2` median / 99th / worst | over 0.1 s |
|---|---|---|---|
| 4 cores, idle | 18.2 / 18.4 / 20.3 ms | 18.3 / 18.5 / 18.5 ms | 0 and 0 |
| 4 cores, 4 busy threads | 18.1 / 22.5 / 22.6 | 18.1 / 22.8 / 24.0 | 0 and 0 |
| 3 cores (taskset), 12 busy threads | 17.4 / 31.1 / 31.9 | 18.1 / 31.6 / 32.2 | 0 and 0 |
| 3 cores, 24 busy threads | 16.0 / 32.0 / 44.0 | 20.0 / 34.8 / 42.7 | 0 and 0 |

On all 1,600 drops the compile was still running when the drop returned.

**What this does not show:** the old bound's miss on `main`'s tree. Linux's scheduler never woke the thread late enough, not even at 24 busy threads on 3 cores (worst 44 ms). So a miss on a loaded macOS runner is inferred, not reproduced: from equal distributions, from the road by reading (below), and from `main`'s own macOS passing twice today on the same code and bound.

## The road, by reading (ce7e9cf2's Bake.cpp)

- `~CalibrationBakeService` (`Bake.cpp:1607-1617`) takes `mutex_`, sets `stop_` and `cancel_`, notifies `wake_` and joins.
- Dropped while preparing, the coordinator is in `while (!fullRate_->waitFor(20 ms) && !cancel_.load()) {}` (`Bake.cpp:2116`). That waits on `FullRateProgram`'s own condition variable, which the destructor does not notify. So the coordinator leaves at the end of its current 20 ms step plus the scheduler's wake-up.
- It then takes the lock for `preparing_` (2120), sees `ready()` false, and `lock.lock(); continue;` (2129-2130) ends it at `while (!stop_)` (2037).
- The push's new road is not on this path. The idle keep (2044-2063) needs `asked_` false and `stop_` false, and `stop_` is checked first. The workers start only in the bake, after the program is ready. The lowering is once, at the thread's start, and this case does not lower.

## The mend (tests alone)

- The fact: the very compile the service began still runs once the drop has returned. `FullRateProgram::of(economy)` finds it not ready, and `compilesStarted()` has not moved. The second half matters: a service that waited frees the program after the wait, so `of()` compiles afresh, and that compile is not ready either. My first form missed this; its own break showed it.
- The wall line is a backstop, in seconds: under 5 (the compile alone is 7 to 9 s).
- The count line is unchanged: one compile for the block.
- The wait for `preparing` is one `while`, as the Economy case below it has it (to give back the lines).

**The break:** `Bake.cpp:2116`'s `&& !cancel_.load()` taken out, so the service waits for the compile. Red at `EngineTest.cpp:3404` (`compileRanOn` false), `:3405` (8.085 < 5.0) and `:3406` (2 == 1). Restored, checked with cmp.

**Under load (four busy loops on all cores), on the mended tree:** the whole entry `host.sim.bakes` 5 of 5 green (126 to 136 s); the one case ("the bake's keys do not hold the engine's rate: a quality change bakes nothing") 50 times in a row by name, 50 of 50 green (23 to 36 s). 0 red. (The lead's form of 00:48; a 50-run loop of the whole entry was stopped in its first round.)

## The soak and this push

The soak's first part on `ce7e9cf2` ended green at 01:16 (144 of 144; `host.sim.economy.measure` 123.76 s there), and its second part was still running at filing. This mend's push carries no `[soak]` line only if IE-C shows two things. First, every program and library but `tee-host-tests` is the same by sha256, with one object differing. Second, the two host entries run whole on the mended tree print the same figures as on `ce7e9cf2`.
