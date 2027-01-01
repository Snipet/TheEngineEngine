# One compiled player a process (S1, 1 Jan 2027)

Patch: `patches/s1-one-player-v2.patch`, sha256 `7baec63e`, tests only, over the window's order with `s1-high-band-day` e04a84b5 (after `h2-recover-means`; sim/ untouched). For the push after the window.

**In short.** The day's tier compiled the simulator 604 times, 2,082 CPU-seconds of it on my machine. Up to 660 of those were a second or later compile in one process. This file takes the simulator's own tests' share: some 208 seconds of entries' time, every line they print the same.

**v2** (04:26 UTC) is v1, `4567d697`, and one case more firmly held, VER-E's LOW (`ver-e.md`, 63): EngineTest's "a kept player reset is a fresh player, to the bit" now leaves every control of the engine before it set (pedals, lever, counters, mode, dyno) and holds that the next one's are a fresh player's, and its samples with them. With `controls_ = Controls{}` taken out of `EnginePlayer::begin` the case is red twice, by the controls and by the samples; v1 was green on it.

## The count

Counted by a line written at each compile (scratch, not in the patch), over the whole day's tier, 31 Dec 23:25 to 23:48.

| whose | repeats, CPU-s at most | |
|---|---|---|
| the exhaust, the core, the vehicle | some 250 | this file |
| `tee-shell-app-tests`, `tee-shell-frame-tests` | some 330 | B's ground: **a card** |
| the combo, the two-stroke, the ECU, the balance, `tee-tests` | some 60 | left: one repeat or two an entry |

The application's entries compile two to six times each. Read and measured since: `s1-app-tests-share.md` (they may share: 215 CPU-s of the day's; some of the 330 are compiles the cases need).

## What is done

`test::keptPlayer()` (`tests/sim/Twin.h`): one player at 48 kHz a process, reset at each taking. That a reset player is a fresh one to the bit is EngineTest's case "a kept player reset is a fresh player, to the bit".

| entry, old against new side by side, four at once | old, s | new, s |
|---|---|---|
| `exhaust.engine-2` (11 compiles to 2) | 136 | 67 |
| `core: the engine's cases, one process` (8 to 3) | 269 | 229 |
| a bore dragged out and brought back (8 to 1) | 83 | 33 |
| a big engine at rest (3 to 1) | 26 | 11 |
| a listed engine's dial dragged at idle (2 to 1) | 21 | 12 |
| `exhaust.harness` | 82 | 74 |
| `road: the reference's car coasting` (2 to 1) | 18 | 10 |
| a bore dragged at full throttle (2 to 1) | 29 | 22 |

In the whole tier, two nights apart in load, `core: the engine's cases`, its longest entry of these, went from 354 s to 257.

**Left with players of their own:** EngineTest's proof itself; `EngineTest.cpp`'s two in the exhaust, alive together; the walk of rebuilds, two alive; night cases alone in their process.

## The proof

The eight entries, old binary and new, on five simulators: the window's stack; the pipes stepped; the volume at 20 a second; the junction's impedance stepped; the throttle 5 % too large at each step of a size. **Every line printed is the same** but for stopwatch figures and the count of assertions, which falls by one for each compile saved. The same cases are red: one in `exhaust.engine-2` on the first and one on the third of the broken four; the other two broken ones are red in none of the eight, old or new.

## Runs

**v1, alone on the window** (1 Jan 2027, 02:46 to 03:48 UTC): the window's 30 files by plain `git am` on tree 5f447ae6 (`sim` faccf7a1, `content/builds` 8b7ab8f3), this file alone on top: tree ba4c47ca. Without `g-rebuild-row-hold` and C's small file, which were not filed then.

| | passed | failed | skipped | of | s, four at once |
|---|---|---|---|---|---|
| the day's tier | 1171 | 0 | 0 | 1171 | 1137 |
| the simulator's nights | 100 | 1 | 0 | 101 | 2601 |

`host.sim.bakes` is green (82.5 s). The one red is "every part a rebuild switches is the one built from the start: flags and settled sound", one row of its 45: `first`, `exhaust.bypass` 0 to 1, the sharpest step 2.5 s on, 0.693 for 0.70. IE-C's night on the window WITHOUT this file has the same row at the same 0.693 (read on the lead's queue page), and this file does not touch that case: it is the window's, and `g-rebuild-row-hold`'s to restate. Nothing was run again. The application's nights (`ui.*`, `host.*`) were not run with this file: it changes no test of theirs.

**v2, over `main`'s head with G's row file** (tree 974d086a; alone over the window 5f447ae6, 4525be8e): the eight day entries below 8 passed, 0 failed of 8; lint ok. The night entry that holds G's row: passed, 620.7 s. VER-E: GO (04:34). It does not lie alone: `s1-wall-carry-v4` needs it.

**v1, over `main`'s head with G's row file** (04:04 to 04:15 UTC): `main` 0e841ee6, the window (tree 184364ca), `g-rebuild-row-hold` 7e563dd4 (90a4662e), this file unchanged by plain `git am`: tree 2ea6eec2. Without C's small file. The entries this file touches, and the night entry that holds the row: 9 passed, 0 failed, 0 skipped of 9. The night entry took 627.5 s of its 3600; `first` / `exhaust.bypass` 0 to 1 is inside G's new holds (sharpest 2.5 s on 0.763, 5 s on 1.046; rms 1.002 and 0.992).

**Earlier, under the wall's file**, on the window's older order with `s1-high-band-day`, this file and `s1-wall-carry-v2` on top (tree 0734718f): the day's tier 1148 passed, 1 failed of 1149, the one `host.sim.bakes`, the keys stale after the wall's edit of `sim/`. The exhaust's, the core's, the vehicle's and three of the interface's nights: 74 of 75; the one red is the turbine's (`s1-wall-carry.md`, its first section). My container was restarted in the middle of the nights: 50 had ended, all green, and only the 25 that had not were run after.
