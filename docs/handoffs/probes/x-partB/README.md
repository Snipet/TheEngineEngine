# X: part B of the window's final night (combo's entries), predictions

Tree 90d2c8d6 (sim faccf7a1, content/builds 8b7ab8f3), laid in scratch from P's 26 patches over ce7e9cf2. Started
01:27:46 UTC, 1 Jan. It stands for combo although the window is now 5f447ae6: the files after it are in ui/, tests/ui/
and the shell; the report says by what combo links none of them.

## Before the run (written 01:27:23 UTC)

- New judge (v5), the 150 combo night entries from the tree's own ctest -N (they match K's part-1 and part-2 combo
  lines exactly), -j3 in the parts' order: 150 of 150 pass; wall 7.5 to 9.5 h.
- Lane 4, the judge in force on main (0429792f's tests/sim/combo) on the same sim, for N1's 53 rows: "45 +- 8 of 53 red
  again". WITHDRAWN at 02:00:27 UTC as the wrong question: that judge is the v4-era judge, which N1's own file says
  passed all 53 on 4426ef63; the judge that made them red came before v4.

## The corrected prediction (written 02:30:49 UTC, after 15 of lane 4's 49 play() rows were read: those 15 are not predicted)

The 15 read: 15 of 15 ok under the v4-era judge (one X-048 known-silent; the rest clear by their copies, some by
time-fallback windows).

- Of the 38 rows not yet read (34 by play(), one process a row; 4 by their own old entries: 2 turbo-six flip rows,
  the v8 limiter-1 row, the flat-plane V8 as built on the pull): **37 or 38 ok** under the v4-era judge (point: 38).
- Rows of the 53 where the v4-era judge and v5 DISAGREE (one ok and the other red): **0** (my range 0 to 2). If one
  comes, the likeliest cause is a nudged row near its bound, where the two judges play different upshift copies.

The report will show the 53 rows in three columns (v4-era, v5, same or not) and name every row that differs, with its
figures. X-048 and the time-fallback rows will be marked as what they are.

## Results (written 05:25:11 UTC, 1 Jan)

Tree 90d2c8d6 (sim faccf7a1). The final window 5f447ae6 differs from it by G's tests-only file in tests/sim/exhaust/
and by files in ui/, tests/ui/ and the shell. combo reads none of them: ninja -t deps over the 44 objects of
tee-tests-combo and its three in-tree libraries (libtee_host, libtee_test, libtee-combo-harness) lists host/ (482) and
tests/sim/combo and tests/sim/core (42), nothing in ui/, tests/ui/, shell/ or tests/sim/exhaust/. Its other libraries
are LLVM, Catch2 and fminus, and at run time it reads sim/ and content/.

- **New judge (v5), lanes 1-3:** 150 of 150 combo night entries passed, 01:27:46 to 05:24:36 (3 h 57 min). Prediction
  150 of 150: hit. Wall 7.5 to 9.5 h: MISS. Why: I took K's weights
  (seconds on the soak's runner) as this machine's. 78169 weighted seconds ran in 3 h 57 min on 3 lanes, about 42800
  lane-seconds, so this machine ran them some 1.8x faster than the runner (K's one reading: 1.35x on K's machine).
  Lane 4 also freed its core at 03:39. The next such estimate divides the weights by the machine's own ratio, read
  first on one entry.
  - 2818 combo row lines; 323 rows took copies (238 pull, 1 launch, 72 tour, 12 flip).
  - 27 NEAR lines (26 with no record, plus X-097).
  - X-097: NEAR, median 2.03 over 40 copies, against its bound 2.302 and red ceiling 2.438; 17 of 40 over the bound,
    copy 0 at 4.429: held, said. The figures match run 53049823445's soak on ce7e9cf2.
- **Lane 4, the judge in force on main (0429792f's tests/sim/combo), on the same sim:** 53 of 53 of N1's rows ok.
  That is 49 rows by play(), one process a row, through a local probe tagged [nightly] (never pushed), and 17 of 17
  old entries (the 14 turbo-six flip entries, the 2 targets limiter entries, the shipped builds on the pull), which
  hold the other 4 rows. 01:27:46 to 03:39:26. Corrected prediction 37 or 38 of 38 unread: hit (38).
- **The v4-era judge against v5, row for row: 53 the same, 0 differ** (predicted 0: hit). The printed bounds differ on 30
  of the 53 rows (v5 plays its reference copies under the shift nudge); no verdict differs.
- "45 +- 8 of 53 red" was withdrawn at 02:00:27 as the wrong question (see above).
- Free bytes: 23439716352 before, 21481869312 after.

X-048 (known silent) and X-055 are the records shown in the table; "(time fallback)" marks a row judged by time windows,
and "(any-event fallback)" one judged over any event, as each judge prints it.

| row | build | scenario | v4-era judge | v5 | same |
|---|---|---|---|---|---|
| as built | flat-plane-v8-39-twin-turbo | pull | ok excess 3.33 of 2.21 (any-event fallback) ; known silent X-055 | ok excess 3.33 of 2.46 (any-event fallback) ; known silent X-055 | same |
| boost.model+ecu.model+voices.model | turbo-six-mild | tour | ok excess 3.22 of 3.00 (time fallback) | ok excess 3.22 of 3.00 (time fallback) | same |
| boost.model+exhaust.model+ecu.model | turbo-six-mild | tour | ok excess 3.23 of 3.00 (time fallback) | ok excess 3.23 of 3.00 (time fallback) | same |
| boost.model+exhaust.model+fuel.model | large-diesel | pull | ok excess 2.32 of 2.69 | ok excess 2.32 of 2.61 | same |
| boost.model+exhaust.model+fuel.model | turbo-six-mild | pull | ok excess 3.35 of 3.00 | ok excess 3.35 of 3.04 | same |
| boost.model+fuel.model+sound.model | turbo-six-mild | pull | ok excess 3.06 of 2.47 known silent X-048 | ok excess 3.06 of 2.40 known silent X-048 | same |
| boost.model+fuel.model+voices.model | large-diesel | pull | ok excess 2.40 of 2.69 | ok excess 2.40 of 2.61 | same |
| boost.model+fuel.model+voices.model | turbo-six-mild | pull | ok excess 3.34 of 3.00 | ok excess 3.34 of 3.04 | same |
| ecu.model+car.model | v8 | limiter-1 | ok excess 3.53 of 7.47 | ok excess 3.53 of 7.47 | same |
| engine.custom+boost.model+car.model | turbo-six-mild | tour | ok excess 3.69 of 2.53 (time fallback) | ok excess 3.69 of 2.53 (time fallback) | same |
| engine.custom+engine.wallHeat+boost.model | large-diesel | pull | ok excess 2.69 of 2.57 | ok excess 2.69 of 2.59 | same |
| engine.custom+engine.wallHeat+exhaust.model | turbo-v8-dual | pull | ok excess 2.52 of 2.61 | ok excess 2.52 of 2.59 | same |
| engine.custom+fuel.model+ecu.model | v8 | tour | ok excess 4.83 of 3.22 | ok excess 4.83 of 3.22 | same |
| engine.custom+intake.model+boost.model | turbo-six | pull | ok excess 2.71 of 2.52 (any-event fallback) | ok excess 2.71 of 2.52 (any-event fallback) | same |
| engine.custom+intake.model+exhaust.model | turbo-v8-dual | pull | ok excess 2.80 of 2.61 | ok excess 2.80 of 2.59 | same |
| engine.custom+intake.model+voices.model | turbo-six | tour | ok excess 2.92 of 3.02 | ok excess 2.92 of 3.02 | same |
| engine.custom+valve.model+car.model | turbo-v8-dual | tour | ok excess 2.48 of 2.80 (time fallback) | ok excess 2.48 of 2.80 (time fallback) | same |
| engine.wallHeat+boost.model+exhaust.model | v8 | pull | ok excess 3.38 of 3.50 | ok excess 3.38 of 3.64 | same |
| engine.wallHeat+boost.model+fuel.model | large-diesel | pull | ok excess 2.32 of 2.69 | ok excess 2.32 of 2.61 | same |
| engine.wallHeat+boost.model+fuel.model | turbo-six-mild | pull | ok excess 3.35 of 3.00 | ok excess 3.35 of 3.04 | same |
| engine.wallHeat+boost.model+voices.model | v8 | pull | ok excess 3.39 of 3.50 | ok excess 3.39 of 3.64 | same |
| engine.wallHeat+car.model+sound.model | large-diesel | pull | ok excess 1.51 of 2.41 (any-event fallback) | ok excess 1.51 of 2.37 (any-event fallback) | same |
| engine.wallHeat+car.model+voices.model | turbo-v8-dual | tour | ok excess 3.25 of 2.80 | ok excess 3.25 of 2.80 | same |
| engine.wallHeat+exhaust.model+car.model | large-diesel | pull | ok excess 2.14 of 2.80 (any-event fallback) | ok excess 2.14 of 2.75 (any-event fallback) | same |
| engine.wallHeat+exhaust.model+fuel.model | v8 | pull | ok excess 3.07 of 3.50 | ok excess 3.07 of 3.64 | same |
| engine.wallHeat+fuel.model+car.model | turbo-six-mild | pull | ok excess 2.77 of 2.98 | ok excess 2.77 of 2.98 | same |
| engine.wallHeat+fuel.model+ecu.model | small-four | tour | ok excess 2.71 of 2.93 | ok excess 2.71 of 2.93 | same |
| engine.wallHeat+fuel.model+sound.model | small-four | tour | ok excess 2.56 of 2.77 | ok excess 2.56 of 2.77 | same |
| engine.wallHeat+intake.model+car.model | small-four | tour | ok excess 2.39 of 2.77 | ok excess 2.39 of 2.77 | same |
| exhaust.model+fuel.model+car.model | turbo-v8-dual | pull | ok excess 3.21 of 4.26 (any-event fallback) | ok excess 2.35 of 3.05 (any-event fallback) | same |
| exhaust.model+fuel.model+voices.model | v8 | pull | ok excess 3.07 of 3.50 | ok excess 3.07 of 3.64 | same |
| flip fuel.model | turbo-six | flip | ok excess 2.52 of 2.44 (time fallback) | ok excess 2.52 of 2.58 (time fallback) | same |
| flip voices.model | turbo-six | flip | ok excess 2.66 of 2.44 (time fallback) | ok excess 2.66 of 2.58 (time fallback) | same |
| fuel.model+car.model+sound.model | large-diesel | pull | ok excess 1.94 of 2.80 (any-event fallback) | ok excess 1.94 of 2.75 (any-event fallback) | same |
| fuel.model+car.model+voices.model | turbo-six-mild | pull | ok excess 2.77 of 2.98 | ok excess 2.77 of 2.98 | same |
| fuel.model+ecu.model+voices.model | small-four | tour | ok excess 2.70 of 2.93 | ok excess 2.70 of 2.93 | same |
| fuel.model+sound.model+voices.model | small-four | tour | ok excess 2.58 of 2.77 | ok excess 2.58 of 2.77 | same |
| intake.model+boost.model | turbo-six | pull | ok excess 2.48 of 2.52 (any-event fallback) | ok excess 2.48 of 2.52 (any-event fallback) | same |
| intake.model+boost.model+exhaust.model | turbo-six | pull | ok excess 2.48 of 2.52 (any-event fallback) | ok excess 2.48 of 2.52 (any-event fallback) | same |
| intake.model+boost.model+voices.model | turbo-six | pull | ok excess 2.49 of 2.52 (any-event fallback) | ok excess 2.49 of 2.52 (any-event fallback) | same |
| intake.model+fuel.model+ecu.model | small-four | pull | ok excess 2.84 of 2.50 known silent X-030 | ok excess 2.84 of 2.52 known silent X-030 | same |
| intake.model+fuel.model+ecu.model | turbo-six | pull | ok excess 2.45 of 2.59 known silent X-030 | ok excess 2.45 of 2.65 known silent X-030 | same |
| intake.model+fuel.model+ecu.model | turbo-v8-dual | pull | ok excess 3.65 of 3.46 known silent X-030 | ok excess 3.65 of 3.37 known silent X-030 | same |
| valve.model+boost.model+car.model | turbo-six-mild | pull | ok excess 1.66 of 3.00 | ok excess 1.66 of 3.04 | same |
| valve.model+boost.model+exhaust.model | turbo-six-mild | tour | ok excess 3.09 of 2.94 (time fallback) | ok excess 3.09 of 2.94 (time fallback) | same |
| valve.model+boost.model+sound.model | turbo-six-mild | tour | ok excess 3.40 of 2.94 (time fallback) | ok excess 3.40 of 2.94 (time fallback) | same |
| valve.model+boost.model+voices.model | turbo-six-mild | tour | ok excess 3.09 of 2.94 (time fallback) | ok excess 3.09 of 2.94 (time fallback) | same |
| valve.model+ecu.model+car.model | turbo-v8-dual | pull | ok excess 3.17 of 4.28 (any-event fallback) | ok excess 3.17 of 4.29 (any-event fallback) | same |
| valve.model+exhaust.model+fuel.model | large-diesel | pull | ok excess 2.79 of 3.09 | ok excess 2.40 of 2.61 | same |
| valve.model+fuel.model+car.model | turbo-v8-dual | pull | ok excess 3.37 of 4.23 (any-event fallback) | ok excess 3.37 of 4.24 (any-event fallback) | same |
| valve.model+fuel.model+ecu.model | small-four | pull | ok excess 3.57 of 2.50 known silent X-030 | ok excess 3.57 of 2.52 known silent X-030 | same |
| valve.model+intake.model+boost.model | turbo-six | pull | ok excess 2.64 of 2.52 (any-event fallback) | ok excess 2.64 of 2.52 (any-event fallback) | same |
| valve.model+intake.model+boost.model | turbo-six-mild | pull | ok excess 2.86 of 3.00 | ok excess 2.86 of 3.04 | same |
