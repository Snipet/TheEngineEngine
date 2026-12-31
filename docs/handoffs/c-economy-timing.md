# The Economy player beside the bake: a measure, not a check (C, 31 Dec 2026)

*v2 (supersedes v1): `docs/handoffs/patches/c-economy-measure-v2.patch` (sha256 `53d74822a3f19e7945eca64b9749599784d8bdeb84fb01f1217773a24f83c002`; commit 7f0160ab over the round's stack, tree `8b015834`; patch-id `6362d6340857df0822b155c745f796e6d4227a77`). Against v1, `tests/host/EngineTest.cpp` alone: v1 counted the compiles before the second bake began and said "one compile" as if over the run; VER3 counted at the end: TWO (nothing holds the full-rate program between the services, so the second bake compiles its own). v2 asserts both: one when the first bake is in (the second service took the compile the first let go), two at the run's end; the words made true; the paced "more than 5000 blocks alone" check dropped (it could not fail; VER3's LOW 2), the window counts kept only as the print's need. `host.sim.economy.measure` alone on v2: passed, 199.8 s. Lint ok. The default tier was run on v1 (1121 of 1121); v2 moves only this nightly case.*

*v1: `docs/handoffs/patches/c-economy-measure.patch` (sha256 `f1df661a1d1ae6eb3ee9a7e11c486f1c6ac5e3365179d2b3c8a45aab08b04967`; commit d38e5f12 over the round's stack, tree `8b015834`; patch-id `8bc82e6b6414d2cf114b0d5eb63eb77f819c90d1`; tests and their CMake only). Default tier on it, alone: passed 1121, failed 0, skipped 0 of 1121; `host.sim.economy.measure` alone: passed, 201.1 s.*

*The mend of `host.sim.nightly`'s red at `EngineTest.cpp:3732` (N4's first pass of the round's night, tree 14384999). Over the round's stack (tree `8b015834`). The lead's rulings of 08:39, 08:51 and 10:34 UTC.*

## What was red

"an Economy player keeps its blocks beside a compile let go and a bake taking it" (c-economy-keys-classes-v2) checked beside's 99.9th-centile block within 2.0 ms of one 20 s stretch alone at the start. N4's night on 4 cores, three entries beside: alone 3.44, beside 6.31, allowed 5.44, no block late. Alone's own 99.9th moved by 2.4 ms between my three green runs with nothing beside (6.35, 8.77, 7.96). N4, five runs alone on the round's tree: room to the bound 0.02 to 2.84 ms. And on the code before the round the same bound reads red in four of five (N4's probe): the red is the bound's, not the round's.

## The form now

- Alone and beside BY TURNS in one run: alone 20 s, beside a compile let go and a bake taking it, alone 20 s, beside a second bake (a second edit, on the program the first left), alone 20 s. Each stretch in windows of 937 blocks (10 s); a window's figure its 99.9th (its worst); each side's figure the median of its windows'. Whatever else the machine runs falls on both sides.
- Measured: the second service takes the compile the first let go (one compile when the first bake is in); the second bake compiles its own (two at the run's end; v1 said one, counted too early: VER3).

## What it measured (every run beside three entries on 4 cores; ms, beside median less alone median)

| Set | Runs | Spread | Median | Late-block check (as written) red |
|---|---|---|---|---|
| Null: nothing in the beside stretches | 20 | -1.83 to +1.47 | -0.29 | 1 (5 late beside, none alone) |
| Break: `lowered = false` (bake and compile at the player's priority), four at a time each beside three of its own | 10 | -1.37 to +4.67 | +2.80 | 6 |
| As shipped | 20 | -0.55 to +3.30 | +0.48 | 1 (7 late) |

The lead's rule for a bound (at least m + 3(L - m) from the null, at most S/2 from m by the break): 4.99 ms against a ceiling under m. THEY CROSS: under load the comparison cannot tell a lowered bake from none, and the late-block count with nothing beside is red one run in twenty. Two of the breaks counted 16 and 17 late while ALONE: their neighbours' unlowered bakes fell on their alone stretches.

## So (the lead's 10:34)

- The case is a MEASURE: `host.sim.economy.measure`, an entry of its own, `RUN_SERIAL`, COST 100000 so it runs first, some 3.5 minutes of the night (222 s by ctest here). It prints both sides' windows, the difference of the medians and the late blocks; it asserts only what cannot be a coin: both bakes applied, one compile when the first bake is in and two at the end.
- `host.sim.nightly` leaves it out by its tag (`[economy-measure]`); the default entries leave it out by `[nightly]` as before.
- Two hidden cases keep the measure's other halves for the card: `[timing-calibration]` (nothing beside; `TEE_TIMING_IDLE_BESIDE` windows each, 6 by default) and `[timing-break]` (`lowered = false`).
- AFTER THE ROUND, a card: the three sets again QUIETLY (one at a time) and the soak's nightly figures; the bound placed by the lead's rule, or the statement that even quiet it cannot tell; the assertion then as a file of its own. Under load nothing is asserted.

## The runs, each

```
== cal 20
  cal-1.log: alone mid 6.18 beside mid 6.31 diff +0.130 ms | late alone 2 beside 0 (allowed 6.0) | 184 s
  cal-2.log: alone mid 7.50 beside mid 6.63 diff -0.870 ms | late alone 1 beside 0 (allowed 4.0) | 184 s
  cal-3.log: alone mid 6.66 beside mid 5.73 diff -0.932 ms | late alone 2 beside 0 (allowed 6.0) | 184 s
  cal-4.log: alone mid 5.97 beside mid 6.31 diff +0.344 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-5.log: alone mid 4.67 beside mid 5.51 diff +0.847 ms | late alone 0 beside 5 (allowed 2.0) LATE-RED | 184 s
  cal-6.log: alone mid 5.67 beside mid 5.50 diff -0.167 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-7.log: alone mid 6.95 beside mid 5.93 diff -1.017 ms | late alone 1 beside 0 (allowed 4.0) | 184 s
  cal-8.log: alone mid 4.81 beside mid 6.28 diff +1.467 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-9.log: alone mid 5.25 beside mid 5.61 diff +0.359 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-10.log: alone mid 5.72 beside mid 5.38 diff -0.338 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-11.log: alone mid 7.74 beside mid 7.04 diff -0.707 ms | late alone 4 beside 1 (allowed 10.0) | 184 s
  cal-12.log: alone mid 6.82 beside mid 4.99 diff -1.827 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-13.log: alone mid 5.87 beside mid 5.62 diff -0.248 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-14.log: alone mid 5.33 beside mid 5.52 diff +0.192 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-15.log: alone mid 6.97 beside mid 6.37 diff -0.597 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-16.log: alone mid 6.79 beside mid 6.41 diff -0.383 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  cal-17.log: alone mid 5.72 beside mid 6.31 diff +0.594 ms | late alone 1 beside 0 (allowed 4.0) | 184 s
  cal-18.log: alone mid 6.43 beside mid 6.24 diff -0.183 ms | late alone 1 beside 3 (allowed 4.0) | 184 s
  cal-19.log: alone mid 6.67 beside mid 6.28 diff -0.387 ms | late alone 0 beside 1 (allowed 2.0) | 184 s
  cal-20.log: alone mid 7.23 beside mid 5.73 diff -1.494 ms | late alone 0 beside 0 (allowed 2.0) | 184 s
  diffs: median -0.293 max +1.467 min -1.827
== case 20
  case-1.log: alone mid 5.95 beside mid 5.73 diff -0.223 ms | late alone 0 beside 0 (allowed 2.0) | 209 s
  case-2.log: alone mid 6.39 beside mid 7.31 diff +0.922 ms | late alone 0 beside 2 (allowed 2.0) | 219 s
  case-3.log: alone mid 5.09 beside mid 6.24 diff +1.155 ms | late alone 0 beside 0 (allowed 2.0) | 215 s
  case-4.log: alone mid 3.90 beside mid 7.19 diff +3.296 ms | late alone 0 beside 0 (allowed 2.0) | 209 s
  case-5.log: alone mid 5.53 beside mid 5.78 diff +0.252 ms | late alone 0 beside 0 (allowed 2.0) | 202 s
  case-6.log: alone mid 3.68 beside mid 5.72 diff +2.042 ms | late alone 0 beside 1 (allowed 2.0) | 209 s
  case-7.log: alone mid 5.56 beside mid 5.01 diff -0.553 ms | late alone 0 beside 0 (allowed 2.0) | 194 s
  case-8.log: alone mid 5.44 beside mid 5.24 diff -0.205 ms | late alone 1 beside 0 (allowed 4.3) | 200 s
  case-9.log: alone mid 5.69 beside mid 5.40 diff -0.293 ms | late alone 1 beside 0 (allowed 4.3) | 200 s
  case-10.log: alone mid 5.90 beside mid 6.49 diff +0.593 ms | late alone 0 beside 7 (allowed 2.0) LATE-RED | 216 s
  case-11.log: alone mid 5.57 beside mid 5.75 diff +0.182 ms | late alone 0 beside 0 (allowed 2.0) | 204 s
  case-12.log: alone mid 5.53 beside mid 5.39 diff -0.138 ms | late alone 0 beside 0 (allowed 2.0) | 197 s
  case-13.log: alone mid 4.06 beside mid 5.47 diff +1.418 ms | late alone 0 beside 0 (allowed 2.0) | 200 s
  case-14.log: alone mid 5.83 beside mid 6.12 diff +0.290 ms | late alone 0 beside 0 (allowed 2.0) | 203 s
  case-15.log: alone mid 5.41 beside mid 6.23 diff +0.820 ms | late alone 0 beside 0 (allowed 2.0) | 200 s
  case-16.log: alone mid 4.79 beside mid 6.59 diff +1.799 ms | late alone 0 beside 1 (allowed 2.0) | 225 s
  case-17.log: alone mid 5.35 beside mid 6.07 diff +0.728 ms | late alone 0 beside 1 (allowed 2.0) | 213 s
  case-18.log: alone mid 5.78 beside mid 6.15 diff +0.362 ms | late alone 0 beside 0 (allowed 2.0) | 216 s
  case-19.log: alone mid 6.25 beside mid 6.32 diff +0.068 ms | late alone 0 beside 1 (allowed 2.0) | 220 s
  case-20.log: alone mid 6.32 beside mid 9.32 diff +3.007 ms | late alone 0 beside 2 (allowed 2.0) | 241 s
  diffs: median +0.478 max +3.296 min -0.553
== break 10
  break-1.log: alone mid 5.13 beside mid 8.28 diff +3.150 ms | late alone 1 beside 23 (allowed 4.7) LATE-RED | 226 s
  break-2.log: alone mid 4.45 beside mid 7.88 diff +3.431 ms | late alone 16 beside 0 (allowed 48.9) | 240 s
  break-3.log: alone mid 3.48 beside mid 8.02 diff +4.542 ms | late alone 0 beside 17 (allowed 2.0) LATE-RED | 238 s
  break-4.log: alone mid 5.19 beside mid 7.16 diff +1.970 ms | late alone 0 beside 10 (allowed 2.0) LATE-RED | 231 s
  break-5.log: alone mid 8.50 beside mid 7.13 diff -1.367 ms | late alone 17 beside 2 (allowed 46.8) | 222 s
  break-6.log: alone mid 4.32 beside mid 8.34 diff +4.024 ms | late alone 0 beside 21 (allowed 2.0) LATE-RED | 237 s
  break-7.log: alone mid 4.83 beside mid 7.27 diff +2.442 ms | late alone 0 beside 16 (allowed 2.0) LATE-RED | 234 s
  break-8.log: alone mid 3.77 beside mid 8.44 diff +4.672 ms | late alone 0 beside 19 (allowed 2.0) LATE-RED | 219 s
  break-9.log: alone mid 3.45 beside mid 3.72 diff +0.278 ms | late alone 0 beside 1 (allowed 2.0) | 191 s
  break-10.log: alone mid 3.04 beside mid 3.62 diff +0.582 ms | late alone 0 beside 0 (allowed 2.0) | 190 s
  diffs: median +2.796 max +4.672 min -1.367
```
