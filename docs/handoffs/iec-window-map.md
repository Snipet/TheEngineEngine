# How the next `sim` window's files lie over `ce7e9cf2` (IE-C)

*22:48 UTC, 31 Dec 2026, asked by the lead at 22:46. A trial: nothing here is laid for a push; P's page ([p-next-sim-window.md](p-next-sim-window.md)) lays the window. The files are those the lead named final today, in P's order: the vehicle's, H2's, HEAT's, the pages'.*

**One refile is owed: `h2-starter-back-v2` over D's `d-starter-own-clutch`** (context alone). With it 16 of the 18 lie plain in this order; the other two wait for files that are not in the list.

| | File | sha256 | How it lies | `sim` after |
|---|---|---|---|---|
| 1 | `d-clutch-state-tel-v4` | b9163b47 | plain | `2fd31a1f` |
| 2 | `d-starter-own-clutch` | 71ea0a19 | plain; needs the one before it | `3acc1067` |
| 3 | `d-truck-sounds-v4` | 2ddec866 | plain | `c32df4bc` |
| 4 | `d-reverse-stays` | cb741302 | plain; needs `d-starter-own-clutch` | `4eb22308` |
| 5 | `d-window-cases` | 70d8deae | plain; needs the four before it | `4eb22308` |
| 6 | `h2-starter-back-v2` | 1fc8ac2c | **REFUSED** against `d-starter-own-clutch`: `sim/ecu/ecu.fm:361`, the lines round it alone (either way round). By a three-way merge it lies, with the same lines added and taken out | (merged) |
| 7 | `h2-starter-back-cases` | 5aa3ce4b | plain behind the merged one, refused without it |  |
| 8 | `h2-two-stroke-start` | b2b005b6 | plain behind the merged two, refused without them |  |
| 9 | `h2-redline-at-rest-v2` | a87221ba | plain |  |
| 10 | `h2-opened-live` | b44c210b | plain; needs the one before it |  |
| 11 | `h2-recover-means` | 814bce59 | plain |  |
| 12 | `heat-predict-start` | 9ca729a7 | plain. Filed "over form A", which is not here |  |
| 13 | `heat-cooling-field` | 1d00a3c6 | plain. Filed "over `heat-one-road-v2`", which is not here |  |
| 14 | `fp-clutch-light-v2` | c571a4d1 | plain; its word comes from `d-clutch-state-tel-v4` |  |
| 15 | `fp-clutch-light-warm-v2` | 1147e98e | plain; needs the one before it |  |
| 16 | `s1-wall-carry` | 11dead43 | plain (its place guessed: last) | `3735edcd` |
| 17 | `h2-cam-stage-cases` | 47ba051d | **REFUSED**: `CamRestEcuTest.cpp` is not there. Plain behind `s1-cam-rest` 6d2278b0 and `h2-cam-stage-v3` a3c85deb | not on |
| 18 | `ie3-layout-5` | 2d357fcb | **REFUSED**: `EnginePagesTests.cpp:58`, `EngineSidebar.cpp:227`. Plain behind `h2-air-conditioner-v2` df753b30, over H2's six | not on |

D's five give `sim` as P's page names it, to the hash.

**That a file lies plain says only that git laid it.** Two of HEAT's are filed over files that are not here.

## Measured on the 16

Tree `be9ad530`, `sim` 3735edcd, H2's starter by the merge: build, lint, the day's tier, what grew against `54919a92`'s, the night's names. Running.
