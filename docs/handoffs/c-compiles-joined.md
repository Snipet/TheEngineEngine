# A case that counts compiles joins those running first (C, 1 Jan; the lead's 04:42 ruling, before the window's long run)

`docs/handoffs/patches/c-compiles-joined.patch`: one commit, **tests only** (`tests/host/EngineTest.cpp`, +16/−3), over `main` at 0e841ee6. FILE sha256 07561abc2890509dda68a4721fc1d42140b2989fbb78a1303d294edffdffcfb8; commit 711d7551 (patch-id 7c80a5198c6ff3a9ebeb6edbdd22872630fb9a39).

## The red it mends (in `main` since c-economy-threads v3)

`host.sim.nightly` on the mended tree, four abreast (taskset 0-3 beside 3 busy loops), went 26 of 27. The red was at `EngineTest.cpp:3974` (`CHECK(bake(0.1) == 1)`, 0 == 1), the keep case's first bake.

- **Cause:** while a compile runs, `FullRateProgram`'s register holds the Economy compile strongly (`FullRateProgram.cpp:55`, `compiling`). Three cases let one go while it is still running: the saturation report (:4204), the ten toggles (:3485) and the drop section (:3379). Catch2 orders the cases at random. When the keep case came straight after the saturation report and that compile was still running (under load), the keep case's `of()` found it and started none.
- **The same hazard is in every count of compiles:**
  - the drop section's `== 1` (:3406, the day's tier, `host.sim.bakes`);
  - the toggles' `== 1` (:3509);
  - the turns measure's counts (:3750, :3773);
  - the keep case's (:3974).
- **Shown by order:** `tee-host-tests "the bake's threads read back*,an Economy service keeps*" --order rand --rng-seed 4` puts the saturation report first. Four abreast, on the unmended tree (625f15a3) it is RED at :3974, 0 == 1. With this file it is green.
- **Shown by a plant:** a compile started and let go just before the keep case's `finishAll` (`{ (void)FullRateProgram::of(economy); }`). With the line in place it is green. With the line made a comment it is RED at the same check, 0 == 1. Restored and checked with cmp.

## What it changes

1. **`FullRateProgram::finishAll();` before each of the four counts of compiles**, and a fifth at the start of the saturation report, so that its "player alone" phase is alone. `finishAll` is public and documented ("after it, of() still works"). It joins only compiles already running. It costs nothing when none is running, and one compile's wait when one is.
2. **The drop section's backstop** goes from `seconds < 5.0` to `seconds < 1.0` (VER3's, 1 Jan). That catches a stall of seconds that does not wait for the compile. The compile alone is 7 to 9 s, and the drop's own bound stays the fact that the compile ran on.
3. **The turns measure's compile end** is the compile's own object becoming ready (found again in flight, no compile begun), no longer the second service's first poll that no longer said "preparing" (IE-C's LOW, 1 Jan: 0.018 s in two runs of three). A new check: `f.compileTo - f.compileFrom > 1.0`.

## For every future case (the lead's 04:42)

- **A case that counts compiles (`FullRateProgram::compilesStarted()`) joins those running first (`FullRateProgram::finishAll()`).** A compile let go of by another case can still be running, and `of()` finds it instead of starting one.
- **The run's random seed is in its log.** Catch2 prints "Randomness seeded to: N" at the top. A red that depends on order can be played again in that order by hand, with `--order rand --rng-seed N`, the same filter and `--list-tests` to see the order (IE-C's tool). That is a diagnosis, not a re-run.

## Measured (05:10 to 06:29 UTC)

- **The day's tier, alone** (`cmake --build --preset dev`, `ctest --preset dev`, nothing beside it): passed 1127, failed 0, skipped 0 of 1127 (2168 s). Lint ok.
- **The drop case under load** (`"the bake's keys do not hold the engine's rate*"`, taskset 0-3 beside 3 busy loops): 50 of 50 green, 23 to 37 s each.
- **Saturation then keep (seed 4), four abreast:** on this file 3 of 3 green (223 to 238 s). On the unmended tree, red (above).
- **The measure entry alone** (`host.sim.economy.measure`): green, 154 s.
- **IE-C's own showing** (the window's tree 9870ef29, unmended, four abreast, the nightly filter): seeds 20270121, 20270145 and 20270166 (the saturation report straight before the keep case) are RED all three, at the same check (:4011 there), 0 == 1. 20270112 (one case between) is green. 20270121 alone is green (27 of 27, 957 s). **It takes the order and the load:** a green alone says nothing. IE-C runs those four on this file, four abreast, then a second set.

## The late blocks four abreast (the lead's (4)): nothing shipped regresses

The saturation report read 1500 of 2699 late "with the bake and a compile" on the mended tree, against 233 of 2855 on 0429792f. It was run again alone in a fresh process each time, four abreast, alternating the trees:

| | 0429792f | mended |
|---|---|---|
| with the bake and a compile | 1053/2908, 1525/2639, 1441/2565 | 510/2891, 988/2838, 97/2911 |
| beside 8 busy threads at our priority (no bake) | 384, 484, 54 | 251, 60, 68 |
| beside them lowered (the bake's threads' own phase) | 2, 1, 1 | 2, 0, 0 |

- The spread on each tree is about ten to one, and it is as wide before any bake.
- On four cores, eight busy threads and three busy processes, all at our priority, leave the player a coin.
- The phase that is about the bake's threads, lowered, is 0 to 2 late on both trees.
