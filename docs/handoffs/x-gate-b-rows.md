# B's gate: the rows that stand on their bound on the round's final `sim` (a first draft of the held list)

Written by X, 31 Dec, after 14:17:14 by `date -u`. The lead asked for it at 12:27.

## The draw

- **The tree:** B's gate, ebad0742, `sim` d872f13f (D's clutch closing, third form, over 1d41b0ad's `sim` 4426ef63; one
  file differs, vehicle.fm). The judge is bare v4.
- **The shards, each run once:** G 1, N3 2, N4 3, S1 4. 1 red; 32 NEAR, all with no record; 1 bimodal warning.
- **Against X's window night** (v4 on 4426ef63, 141 of 141 green, 34 NEAR):
  - 30 of the gate's 32 NEAR rows read the same to the digit, median and both ends of the interval over 40 copies. So
    does the bimodal warning.
  - The rows that moved all have car.model on: N3's red, and the flat-plane V8 as built at its limiter and its shift
    2-3.
  - Of the window's 34 NEAR, the flat-plane's shift 1-2 is now over its bound and held by X-055 (1.20 over 40 copies,
    S1). One more is not in the gate's NEAR lists; it is not traced here.

## The red, and its record

- **The row:** boost.model+fuel.model+car.model / turbo-six-mild / pull / lift (N3, triples 12 of 16).
  - Gate: median 1.18 of its bound 2.4772 over 40 copies, interval 1.08 to 1.25.
  - Window night: no copies taken; copy 0 at 0.670. Played at the window's `sim` with the judge's 40 copies: median
    0.646, none of 40 over.
- **The cause** (D, d-clutch-closing.md): the click is not the clutch closing's. D's file moves when the 2-3 shift locks by
  some 25 ms, and so the phase of the boost's swing at the lift. D's sweep of 144 shift timings: over the bound at 31
  without the file and 39 with it. The source of the step is not yet traced.
- **N3's second measure confirms D** (the lead, 14:19): over at 3 of 24 timings by the median of 3 on 4426ef63 and 5 of
  24 on d872f13f; the step is in the exhaust's voice alone. The click is old. N3 holds the card for its source.
- **The record X-097, FILED** (tests only, over v4 and the lock): `docs/handoffs/patches/x-known-x097.patch`, sha256
  6f93cb6874b2e8c8e84d2fa44262fbb8aa6863be660e8904075797e99bdd65fa, commit 75b4c3f2. The combo day groups pass with
  it.
  - Its ground: the judge's 40 copies at seven of the sweep's loudest timings on d872f13f, medians 1.10 to 1.26 of the
    bound.
  - Ceiling 3.382 in excess (the highest, 3.117 at +0.096 s, with a median of 40's 8.5 %); median 2.920; floor 1.21.
  - Its figures are in x-combo-copies.md.
- **Known since it was filed** (N3, `n3-shard-2.md`): the step is the wastegate opening as the throttle shuts, with
  the housing near the top of its swing. With the gate held, 1 of 21 plays is over, against 16. The record's "not yet
  traced" was true when written, and it STANDS AS FILED: its sum is on IE-C's trial tree. The text is set right in
  the first push after the round, in the file that carries `x-known-ceiling` v3. That text names N4 as owner (the
  boost's model, and the gate's hunting, are N4's) and names N3's measure.
- **What the floor does if `g-pipe-mean` lands** in the turbo window and the row reads 0 of 72, as in N3's trial of
  that law. v4's Report.cpp judges a filed record whose row no longer fails, over copies, by its median in excess
  against the floor (1.21) and the all-off bound (2.48):
  - median 1.21 to 2.48: held, and said ("over its floor: held, said");
  - median under 1.21: **red today**, a FAIL_CHECK "filed X-097 STALE ... take the record out".
  So on that night, under v4 as filed, a quiet row would turn the night red through its own record. It must be said,
  not red: the after-round file (the one with v3) changes the stale check to print the record as stale and take it
  out of the census, with no FAIL_CHECK. If `g-pipe-mean` lands before that file, X-097 comes out in the same push.

## Rows on their bound (median of 40 at 0.97 of the bound or over), on d872f13f

Under x-known-ceiling these would be listed as held, each by its own interval. The list mode would draw them again at
80 copies, against the steady references.

| row (pull unless named) | median | interval | shard |
|---|---|---|---|
| small-four / fuel+ecu+voices / shift 3-2 | 1.092 | 0.919 to 1.230 | N4 |
| small-four / engine.wallHeat+fuel+ecu / shift 3-2 | 1.092 | 0.920 to 1.232 | N4 |
| turbo-six-mild / engine.wallHeat+boost+sound / shift 3-2 | 1.068 | 0.918 to 1.153 | N3 |
| turbo-six-mild / boost+fuel+sound / shift 3-2 | 1.059 | 0.972 to 1.129 | N4 |
| turbo-six / intake+exhaust+car / TOUR / start | 1.057 | 0.977 to 1.153 | G |
| turbo-six-mild / engine.custom+boost+car / TOUR / lift | 1.037 | 0.977 to 1.085 | S1 |
| turbo-six-mild / engine.custom+boost+sound / lift | 1.036 | 0.965 to 1.151 | G |
| flat-plane V8 as built / limiter | 1.035 | 1.007 to 1.073 | S1 (moved: 1.019 on the window) |
| turbo-six-mild / boost+fuel+ecu / shift 3-2 | 1.022 | 0.918 to 1.109 | S1 |
| small-four / fuel+ecu+voices / shift 1-2 | 1.020 | 0.922 to 1.209 | N4 |
| small-four / engine.wallHeat+fuel+ecu / shift 1-2 | 1.020 | 0.921 to 1.202 | N4 |
| small-four / engine.custom+exhaust+ecu / shift 2-3 | 0.994 | 0.958 to 1.115 | S1 |
| small-four / engine.custom+boost+ecu / shift 1-2 | 0.992 | 0.944 to 1.035 | N3 |
| turbo-six-mild / engine.wallHeat+boost+exhaust / shift 3-2 | 0.989 | 0.916 to 1.023 | N3 |
| turbo-six-mild / engine.wallHeat+boost+voices / shift 3-2 | 0.985 | 0.919 to 1.023 | N3 |
| turbo-six / intake+fuel+ecu / cut | 0.981 | 0.750 to 1.073 | G |
| turbo-six-mild / engine.wallHeat+boost+ecu / shift 3-2 | 0.976 | 0.915 to 1.074 | G |

- **Held now, by older records** (S1): the flat-plane V8's shift 1-2 (X-055, 1.20 over 40), the small four's
  engine.custom+fuel+ecu at shift 3-2 (X-044, 1.25 over 15), and two of the turbo V8 dual's rows by dc (X-036).
- **Nearest to red, not held:** the flat-plane V8's limiter, its interval from 1.007 against 1.02 needed (0.013 short).
  Then the mild six's boost+fuel+sound at 3-2 and the turbo six's tour start, both from 0.97.
- **What it does not show:** every row here is judged at one shift timing. D's sweep showed that a shift's timing can
  hide a click or make one: N3's red read 0.65 on the window's `sim` and 1.18 on the gate's, at the script's own
  timing, because D's file had moved when the shift locks by some 25 ms. The phase probe (the window's NEAR
  pull rows at 9 timings by 5 temperatures) measures how many more stand so; it runs after the record.
