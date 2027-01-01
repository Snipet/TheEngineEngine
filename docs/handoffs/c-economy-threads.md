# Economy bakes on the workers, the program kept a while (C, 31 Dec 2026)

*The first file after the application's round, over A's tree `eb08c432`. The lead's rulings of 12:18, 12:44 and 12:49 UTC.*

**v3 (the lead's 15:38: the measure's line where a soak's summary finds it), THE FILE TO APPLY:** `docs/handoffs/patches/c-economy-threads-v3.patch`, sha256 `49a011d886aff76d04c6d3652facbd7080c889705237aa9ca13f3fa2a866e725`; commit `da74e8ad` over `eb08c432`; patch-id `a076bd24589674dbe3113825b640c2fc0629b1ed`. 6 files, +273/-26. Against v2, one file, +16: the measure case prints its line also as `::warning::the Economy player beside the bake (<platform>, <n> usable cores, <n> bake workers): ...`, which the soak's warnings step gathers from LastTest.log on every platform. On mine: `host.sim.economy.measure` passed alone, 169 s, the line in LastTest.log reading "(Linux, 4 usable cores, 3 bake workers): alone: 5625 blocks, 0 late ... beside: 6403 blocks, 0 late ...". A print, no check: nothing to break. Tier alone: passed 1123, failed 0, skipped 0 of 1123. Lint ok. No tsan or asan. VER3 read v2: GO, no findings.

**v2 (VER3's three LOW, the lead's 14:44):** `docs/handoffs/patches/c-economy-threads-v2.patch`, sha256 `663be597c271d7bbf82273b3bd2142c91becaa4e8a10234227b0f53400b255d0`; commit `fed1b561` over `eb08c432`; patch-id `ecf45671feb76bb5aa11a2983f438e35f6dabc8b`. 6 files, +257/-26. Against v1, two files, +18/-5: the keep case counts the lowered workers of its first bake (`backgroundCount(Worker)`: 39 started on 4 cores, 133 s; 0 under taskset to 2, 278 s; broken by hand with the round's one-worker line back, red at `EngineTest.cpp:3963`, 0 > 0); the words of `Bake.cpp:2205` and of the commit say what two cores do (one worker, three weighed and not taken). Tier alone: passed 1123, failed 0, skipped 0 of 1123. Lint ok. No tsan or asan.

The v1 file, kept for its sums:
**File:** `docs/handoffs/patches/c-economy-threads.patch`, sha256 `29c420cb809b1af0328443cede44d7363c27fde6f571cfd568ab0f0bbf26b0ba`; commit `7d9eb3fa` over `eb08c432` (A's final tree, rebuilt from IE-C's rows 1-39); patch-id `2d3ba1cfe5902e9d187f9a6833068b19cdc468e9`. 6 files, +244/-26.

**Tier on the patched tree, alone:** passed 1123, failed 0, skipped 0 of 1123. Lint ok (776 sources). No tsan or asan run on this file.

**New cases:** nightly "an Economy bake's tables are the same to the bit on one worker and on several" (91 s); nightly "an Economy service keeps its full-rate program a while after a bake, and lets it go after" (92 s); default (Linux) "the predictor's workers count the cores the process may use, not the machine's". The measure entry `host.sim.economy.measure` passes, 124 s; its counts are now `compilesFirst == 1` and `compiles == 1` (the second bake on the same service).

**Broken by hand (reverted, checked with cmp):** shares from the worker count: red at `EngineTest.cpp:3916`. No keep: red at `EngineTest.cpp:3955`, 1 == 0. The machine's cores in place of `sched_getaffinity`: red at `PredictTest.cpp:549` (4 == 2) and `:550` (3 == 1).

## What a person waits for after an edit at ECONOMY (measured)

The economy four, one edit (compression +0.1), the application's options (default `CalibrationBakeOptions`, lowered, the idle scenarios), the ribbon's `PredictService` on the playing 48 kHz program with the bake yielding to it, the player beside at 0.3 throttle. Three runs each, alternated; nothing else running. Seconds from the edit to the tables; the player's late blocks and 99.9th.

| | 4 cores | 2 cores (taskset) |
|---|---|---|
| The round as is (full rate, 1 thread, lowered) | 79.9 / 80.1 / 79.9; 0 late; 1.92-2.09 ms | 77.4 / 79.4 / 79.5; 1 late in one run (14.96 ms); 5.04-5.37 |
| Full rate, 2 threads, lowered | 60.0 / 59.6 / 59.2; 0 late; 1.78-1.91 | |
| **Full rate, the options' own workers, lowered (this file)** | **42.0 / 42.2 / 42.1; 0 late; 2.11-2.19** | 49.3 / 52.6 / 52.2; 0 late; 5.36-5.42, BUT ON THREE WORKERS (the count before `usableCores`, below). As filed, two cores give ONE worker, as the round: some 60 to 67 s (VER3's 67 s first edit, 59 s second), 0 late, the worst block 4.2 ms. Three there were weighed and not taken (the lead's ruling, 31 Dec 14:44): 45 and 40 s, 0 late, but the worst block 7.3 ms; on a two-core machine the sound comes before the bake's seconds |
| 48 kHz, 1 thread, lowered | 37.3 / 37.3 / 37.4; 0 late | 36.4 / 37.1 / 37.2; 0 late |
| Full rate, 1 thread, not lowered | 80.1 / 79.9 / 80.0; 0 late | 78.1 / 79.8 / 79.7; 0 late |
| "Before" (48 kHz, workers, not lowered) | 18.4 / 18.3 / 18.2; 0 late | 22.4 / 22.8 / 22.9; 0 late |

The ribbon was the same in every row (coarse 0.6-1.1 s, whole 1.2-1.7 s). The full-rate compile is 7.0-7.5 s of each full-rate figure. The round's 4.3 times on 4 cores is some 2.1 from the full rate (80 against 37) and 1.9 from the one thread (80 against 42); the lowering costs nothing measured.

On 2 cores, ten more runs each of the round as is and of "before": 0 late in all twenty (some 75,000 and 21,500 blocks); the round's worst block 5.36-5.47 ms in every run, "before"'s 5.93-10.37 (0.3 ms from late in one). The one late block above did not come back; it had no timestamp and is not placed.

Under taskset the options' "cores less one" read the machine's 4 (`hardware_concurrency`): 3 workers on 2 cores, and still no late block. So the 2-core figures above are of three workers, not of what this file does there. This file counts the cores the process may use (`usableCores()`: `sched_getaffinity` on Linux; elsewhere the machine's, which macOS and Windows give a process unless it narrows itself).

## The full-rate program: compiled for each bake before, kept a while now

Measured on the round: one service, two edits one after the other, 4 cores: one compile for EACH bake (its "preparing" ending 8.9 s into both), because the service let the program go as soon as it was idle. VmRSS: 133 MB before the first bake, 213 at its end and 213 idle after it, 187 when the whole service went: the allocator keeps the pages, so letting the program go gave nothing back that the process could see. B read 289 MB against 225 in the application.

Now (`CalibrationBakeOptions::keepFullRateSeconds`, 120 s by default) the program is kept two minutes after the service goes idle, then let go. A second edit inside that saves the 7 to 9 s compile. While kept, the program's memory is held for it and nothing else can use it; measured above, the process kept those pages even when it was let go.

## What changes

- `host/src/Predict.cpp`, `Predict.h`: `usableCores()`; `PredictOptions::threads` 0 takes it less one (1 to 6).
- `host/src/Bake.cpp`: at Economy the bake runs on the options' own workers (the line that held it to one is gone); the full-rate program kept `keepFullRateSeconds` after the service goes idle.
- `host/include/tee/Bake.h`: `keepFullRateSeconds`.
- Cases: the tables the same to the bit on one worker and on three (nightly); a second bake inside the keep compiles nothing, one after it compiles once (nightly, the keep 3 s); a thread held to two cores reads 2 and a service there runs one worker (default, Linux). The measure entry: its second bake on the same service (as the application's), the counts 1 and 1, each late block printed with its time and where it fell.
- What a bake yields and its keys: unchanged. The keys hash the build's fields, the program's `bakeHash` and the versions, no option; the tables are the same to the bit on any number of workers (the new case, and `PredictTest.cpp`'s curve on 1, 2 and 3 workers). P's chain bakes through tee-dyno at the full rate with the predictor's workers and is untouched.
