# d-clutch-case-day: the clutch's day entry back to seconds (tests only; card D, 31 Dec)

**FOR B, NOW** (the lead's order of 14:12, on K's read of run 52969687987). Reader: VER-E.

**The patch:** `patches/d-clutch-case-day.patch`, sha256 297bc2d208934aaca9466c409b51bfe7e042625ca01b6a36ce92ac4ae06ea59d, commit 69b88ab8, over the
branch's tree of 14:27 UTC (sim d872f13f, tests ebf4ac5f). It gives tests f614724b; `sim` unchanged. One file, `ClutchHoldTest.cpp`.

## The miss

`d-clutch-closing-v3` and its LOWs took `vehicle.clutch`, a day entry, from 27.8 to 150.2 s on Linux, 22.9 to 114.1 on macOS and 33.0 to
253.3 on Windows: over the 90 s a grouped entry may take (01-rules section 3). My pages gave the time ("78.71 s") and
nobody held it against the rule: I did not, nor did VER-E, IE-C or the lead. A TIMEOUT of 900 kept it green.

## What moves

- **To the night, their tags alone changed** (`[nightly]` added; the bodies byte for byte), under the EXISTING entry `vehicle.clutch.nightly`:
  the six's three upshifts against its twin (41 s here); the rotary's upshifts; the pull-aways after a stop; the quick chains; the
  rotary's launch to 100 km/h; the guard's and the lock's times.
- **By day, four short cases, new:** the six's 1-2; the rotary's guard, change of gear and lock; a stand in first; the launch helper. The
  pedal's case stays by day, as it was.
- **No ctest entry added, taken or renamed,** so K's nightly count and its two parts do not move by this file.

## Times (MEASURED on this machine, quiet, one process)

| | before | after | Linux on the runner, by the ratio 150.2 / 82.7 | Windows, by 253.3 / 82.7 |
|---|---|---|---|---|
| `vehicle.clutch` | 82.7 s | 24.9 s | some 45 s | some 76 s |
| `vehicle.clutch.nightly` | 113 s (the sum of its cases) | 176.7 s | some 321 s | some 541 s |

The runner's figures are ESTIMATES. Under 45 on Linux is met only to within the estimate. The night's stays under two thirds of its TIMEOUT
(600 of 900), on Windows with little to spare: K should read the first night's.

## By day, red on each (MEASURED: a copy of the sim each, `vehicle.clutch`'s eleven cases)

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

Where a premise is what fails (a REQUIRE), the case is red but its words name the premise, not the law.

## The tier

RUNNING, from 14:30 UTC: the line follows. Lint exit 0.
