# d-clutch-case-day: the clutch's day entry back to seconds (tests only; card D, 31 Dec)

**FOR B, NOW** (the lead's order of 14:12, on K's read of run 52969687987). Reader: VER-E.

**The patch (SECOND FILING, 14:36 UTC):** `patches/d-clutch-case-day-v2.patch`, sha256
0e470220464ee72c44b9837ff943fae987e7400490c76da53f4b6cde9ba30b03, commit 127a6278, over the branch's tree of 14:27 UTC (sim
d872f13f, tests ebf4ac5f). It gives tests 06f42fb0; `sim` unchanged. One file, `ClutchHoldTest.cpp`. It replaces the first (297bc2d2, 69b88ab8):
one more case goes to the night, since the first stood on the lead's 45 s and not under it (K). The first's file is taken out.

## The miss

`d-clutch-closing-v3` and its LOWs took `vehicle.clutch`, a day entry, from 27.8 to 150.2 s on Linux, 22.9 to 114.1 on macOS and 33.0 to
253.3 on Windows: over the 90 s a grouped entry may take (01-rules section 3). My pages gave the time ("78.71 s") and
nobody held it against the rule: I did not, nor did VER-E, IE-C or the lead. A TIMEOUT of 900 kept it green.

## What moves

- **To the night, their tags alone changed** (`[nightly]` added; the bodies byte for byte), under the EXISTING entry `vehicle.clutch.nightly`:
  the six's three upshifts against its twin (41 s here); the rotary's upshifts; the pull-aways after a stop; the quick chains; the
  rotary's launch to 100 km/h; the guard's and the lock's times; the helper's launch on the roadster (the short launch case holds its
  law by day: red with the helper on the estimate alone, below).
- **By day, four short cases, new:** the six's 1-2; the rotary's guard, change of gear and lock; a stand in first; the launch helper. The
  pedal's case stays by day, as it was.
- **No ctest entry added, taken or renamed,** so K's nightly count and its two parts do not move by this file.

## Times (MEASURED on this machine, quiet, one process)

| | before | after | Linux on the runner, by the ratio 150.2 / 82.7 | Windows, by 253.3 / 82.7 |
|---|---|---|---|---|
| `vehicle.clutch` | 82.7 s | 22.9 to 23.9 s, three runs | some 42 s | some 71 s |
| `vehicle.clutch.nightly` | 114 s (the sum of its cases) | 179 s | some 325 s | not run there |

The runner's figures are ESTIMATES. The soak runs on Linux alone (K). Its 88 s of 1d41b0ad's soak was without the V8's and the V12's case (74 s here),
which came with the closing: 40 s here then, so that ratio is 2.2 and the night's perhaps 390 s; under 600 of 900 by either.

## By day, red on each (MEASURED: a copy of the sim each, on the first filing's eleven day cases, of which ten remain; the last row on the second)

| the break | red by day |
|---|---|
| the first filing (`d-clutch-closing.patch`) | the short rotary (`off < 0.5`, `shut > again + 0.9`) and the pedal's (`most < 0.5`) |
| the second (`-v2`): the launch helper on the closing's capacity | the short launch (`most > 1.2 * est`) |
| the third with that line alone put back | the same |
| the law before the closing (1d41b0ad) | five cases: both `off < 0.5`, `at125 < 0.65`, `synced > 8.18`, two premises |
| the guard at 0.8 s for 0.6 | `at85 > 0.35`, and the pedal's premise |
| the guard's rise over 0.25 s for 0.5 | the short rotary's premise (second is shut too soon) |
| the lock's ramp over 0.1 s for 0.25 | `at125 < 0.65` |
| the capacity dropped at the lock | `fall < 2.0` (198 N m) |
| the pedal not an opening | the pedal's premise |
| the guard's seconds carried over a gear change | the short rotary (177 N m) and the pedal's |
| a stand counted | the short stand |
| the helper on the estimate alone | the short launch |

Where a premise is what fails (a REQUIRE), the case is red but its words name the premise, not the law.

## The tier

`ctest -LE nightly -j4`, 14:39:47 to 14:59:38 UTC: **1122 passed of 1122, 0 failed, 0 skipped.** `vehicle.clutch` 27.6 s in it, 22.9 alone;
`vehicle.clutch.nightly` 177.7 s alone. Lint exit 0. (Light git, lint and grep of mine ran beside it.)
