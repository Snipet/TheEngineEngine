# Q: the cost figures of record for the next sim window (10 Dec)

**In five lines (23:44 UTC):**
1. Item 15 as rebuilt (eleven commits on main 0a62a51e, sha256 7f3eeb74...): identical to the bit at 101325 Pa on all 8 pairs and on all 99 build files under content/builds, both orders; no cost measurable (5 runs +1.7/+3.1 %, 7 runs -1.6/-0.1 %).
2. X-085 over the old ten: identical to the bit on both diesels; no cost measurable (+-2 %).
3. Item 17 (G's patch on the ten + X-085): +1.4 to +3.0 % in three runs (about +2 %), the V8's free revs +3 to 4.5 %; moves the 40 builder builds of 62, no other.
4. GARAGE's cards: all engine time; 10 points and 48 kHz take 65 % off with peaks within 0.4 %, but 48 kHz is refused for boost.model 1 by a stale rule (Predict.cpp:925): C's to drop.
5. X-085 as rebuilt (e48796f8) over the eleven on 0a62a51e: identical to the bit on the three diesels under content/builds/*/ (drive-car, truck; one run, both orders; cost unread at one run). Not done: item 17 on the eleven; X-085's cost at 7 runs; the card recommendation beyond two builds. Tools: qbench, patch-cost.sh, qpredict.

*Package Q, 10 Dec 2026, from 22:29 UTC (`date -u` before each stamp). Base: `main` at 3605efe7 in a worktree, built
fresh in this container (bootstrap, the dev preset, `tee-bench`, `tee-render`, `tee-dyno`, qbench). Each patch applied
with `git am` on 3605efe7 in a second worktree; qbench compares the two `sim/` trees in one process (the host is
3605efe7's for both: the patches touch `sim/`, tests and lint scripts only). The method (docs/measurements/README.md):
the least of N runs a side, alternated, **both orders**, the processor-time ratio beside the wall's, the spread
stated. Nothing left the machine.*

## 1. Item 15 stage 1 (`d-item15-stage1.patch`, ten commits, sha256 00ec13bc...)

22:43 to 22:50 UTC, quiet host (nothing else running; the first look at 22:31, beside the predictor's runs, agreed
within its wider noise: 0.986 and 1.029). 7 runs a side of 6 s, A = 3605efe7, B = item 15 applied, then swapped. R,
the reference V8 by `tee-bench --engine` in the same session: **2240 ns** a 96 kHz sample on drive-car and free-revs
(this container is slower than November's: 1.83 to 1.97 then; 3605efe7's simulator at model 0 reads 1.07 of it).
**Every pair identical to the bit** (item 15 hands every part the same 101325 Pa it used as a literal).

| build | scenario | today, R | B / A (wall, cpu) | swapped: A / B (wall, cpu) | item 15's cost, both orders |
|---|---|---:|---:|---:|---:|
| v8 (the reference's V8) | drive-car | 0.99 | 0.984, 0.985 | 0.992, 0.996 | -0.4 % |
| | free-revs | 1.00 | 1.048, 1.060 | 0.992, 0.990 | +2.8 % |
| typical (twin-turbo V8 combo, every switch, the dual X) | drive-car | 1.94 | 0.962, 0.957 | 0.985, 0.981 | -1.2 % |
| | free-revs | 1.92 | 0.885, 0.890 | 0.970, 0.974 | -4.5 % |
| straight-six-twin-turbo-30 | drive-car | 1.71 | 1.029, 1.022 | 1.009, 1.018 | +1.0 % |
| | free-revs | 1.68 | 0.995, 0.992 | 0.989, 0.987 | +0.3 % |
| two-stroke-mx125 | drive-car | 0.42 | 1.058, 1.036 | 0.997, 0.997 | +3.0 % |
| | free-revs | 0.37 | 0.978, 0.983 | 0.994, 0.993 | -0.8 % |
| all eight | | | **0.978, 0.977** | **0.989, 0.990** | **-0.6 %** |

("Item 15's cost, both orders" is the square root of B / A over the swapped ratio, wall.) **Item 15 stage 1 costs
nothing measurable: -0.6 % over the eight pairs, each pair within +-4.5 %, a pair's own run-to-run spread 3 to 49 %**
(the two-stroke's drive-car spread was the 49 %). In R: 0.00 within +-0.02 R on the V8, +-0.08 R on the typical build.

## 1b. Item 15 as rebuilt: eleven commits on `main` 0a62a51e (`i15-12.patch`, sha256 7f3eeb74...)

23:21 to 23:42 UTC, quiet host. Applied with `git am` on 0a62a51e (the file's own base; both trees at that base,
so the host is 0a62a51e's). The eleventh commit makes the reference walls' share read pPlenum / outside() where it read
pPlenum / 101325: the claim is "null at 101325".
- **Identity: every pair identical to the bit.** 8 pairs (v8, typical, twin-turbo six, mx125; drive-car, free-revs) at
  5 and 7 runs, both orders; and a sweep of all 99 build files under content/builds (archetypes, engines and the rest;
  one run of 6 s on drive-car, both orders): 198 of 198 identical.
- **Cost: nothing measurable.** The whole set, B / A wall (cpu): 5 runs 1.031 (1.030) and 1.017 (1.018); 7 runs
  0.984 (0.988) and 0.999 (1.000). Single pairs ranged 0.955 to 1.088 with spreads to 30 % in the 5-run set; no pair
  moved the same way in all four sets.

**X-085 as rebuilt (`d2-x085.patch`, sha256 e48796f8...), 23:42 UTC:** A = 0a62a51e + the eleven, B = A + X-085.
diesel-20-common-rail, pickup-diesel-67-inline-six, large-diesel on drive-car and truck, one run of 6 s a side, both
orders: **12 of 12 identical to the bit.** One run reads no cost (whole set 1.003 and 1.034).

## 2. X-085 over it (`d2-x085.patch`, sha256 8bff9bc5...)

22:40 to 22:43 UTC, quiet host (nothing else running), 5 runs a side of 6 s, A = item 15 applied, B = X-085 over it,
then swapped. Every pair identical to the bit.

| build | scenario | B / A (wall, cpu) | swapped: A / B (wall, cpu) |
|---|---|---:|---:|
| large-diesel | truck | 0.982, 0.979 | 0.982, 0.994 |
| large-diesel | drive-car | 1.028, 1.029 | 1.008, 1.014 |
| diesel-v8-truck | truck | 1.018, 1.021 | 1.078, 1.077 |
| diesel-v8-truck | drive-car | 1.023, 1.019 | 0.990, 0.983 |
| all four | | **1.014, 1.013** | **1.017, 1.019** |

The two orders point opposite ways (X-085 1.4 % dearer one way, 1.7 % cheaper the other): **no cost measurable, within
+-2 % over the four pairs; a single pair's noise +-5 to 8 %.** One `logf` a charge is some 20 ns a cycle a cylinder:
below anything a render can resolve.

## 3. Item 17 (`g-item17-x060.patch`, three commits on the ten, sha256 1d86aeaf...)

23:05 to 23:13 UTC, quiet host. Both sides carry item 15's ten commits (on 3605efe7); B carries G's three on top
(`spec.exhaust.valveSolve`, default 1, acting under `exhaust.model` 1: the valve's flow solved to convergence, its Psi
below the critical ratio, the face pressure's form K). `docs/measurements/tools/patch-cost.sh`, two runs: 5 runs a side
then 7, each in both orders. The V8 is `content/builds/v8.json` with `exhaust.model` 1 written in; the twin-turbo six
has the builder already. R this session 2182 to 2229 ns (the V8 with the builder reads 1.2 to 1.3 R).

| build | scenario | 5 runs: B / A, swapped A / B, both orders | 7 runs: the same |
|---|---|---:|---:|
| V8, exhaust.model 1 | drive-car | 0.971, 0.935: +1.9 % | 0.988, 1.034: -2.3 % |
| | free-revs | 1.058, 0.968: **+4.5 %** | 1.043, 0.958: **+4.3 %** |
| straight-six-twin-turbo-30 | drive-car | 1.005, 0.995: +0.5 % | (both scenarios) 1.035, 0.998: +1.8 % |
| | free-revs | 0.989, 0.985: +0.2 % | |
| all four | | 1.005, 0.973: **+1.6 %** | 1.026, 0.997: **+1.4 %** |

**Item 17 costs about +1.5 % over these builds with the model on (+1.4 and +1.6 % in two runs), +4.3 to +4.5 % on the
V8's free-revs (the blips and the limiter: the deep rarefactions the converged solve is for), each pair's noise +-3 to
5 %.** In R: about +0.02 R on the V8 with the builder, +0.03 R on the six. G's figure, "+2 to +3 % with the model on,
pair noise +-5 %", agrees within the noise. Not identical to the bit (a different solve, by design): the two renders
part at the first sound (together 0.25 s), as any change of the arithmetic does in this engine; its sound is G's to
judge.

**On the ten and X-085, the lead's base** (23:14 to 23:18 UTC; git am of the ten, d2-x085 and G's three on 3605efe7
gives tree 44b5c933, as the lead stated): 5 runs, both orders: V8 with the builder drive-car 1.065 / 0.930: +7.0 %,
free-revs 1.077 / 1.015: +3.0 %; the six drive-car 0.965 / 1.012: -2.3 %, free-revs 1.061 / 0.955: +5.4 %; **all four
1.037 / 0.978: +3.0 %** (noisier pairs than the first two runs). **Of record, three runs: +1.4 to +3.0 %, about +2 %;
the V8's free revs +3.0 to +4.5 % in each.**

**Which shipped builds it moves** (23:20 UTC): all 62 builds of `content/builds/*.json`, `archetypes/`, `cars/`,
`boost/` and `exhausts/`, once each on drive-car (4 s), the ten + X-085 against the same + G's three: **the 40 with
`exhaust.model` 1 (the builder) differ, the 22 without it are identical to the bit; no other build moves.**

## 4. GARAGE's cards: where a card's time goes on one thread, and how to make it cheaper

Measured with `docs/measurements/tools/predict/qpredict.cpp` (one `tee::predictCurve` on one thread, the defaults of
`PredictOptions` but `threads` 1, on `main`'s host), 22:32 to 22:40 UTC (item 15's first timing run beside it on
another core).

**Where the time goes.** All of it is the engine simulated. `first.json` (the 2.0 L turbo four): 25.96 s of wall for
**113 s of engine time** at 16 points, 7.1 s a point, 2,370 cycles (148 a point: the turbo's boost settling, its windows
of `boostHuntSeconds`); the thread runs the build at 0.23 s a second of engine time, its own cost (about 1.1 R). The
two-stage cam (naturally aspirated): 10.57 s for 56 s of engine time, 3.5 s a point, 24 cycles a point. So a card costs
**points x engine seconds a point x the build's own cost**; the settling rule is not where it goes:

| first.json, one thread | wall | engine time | peak torque | peak power |
|---|---:|---:|---:|---:|
| defaults (16 points, 6 coarse, tolerance 0.01, minCycles 3) | 25.96 s | 113.0 s | 391.5 N m at 2,467 rpm | 190.79 kW at 6,500 |
| tolerance 0.02 | 24.78 | 112.5 | 391.6 (+0.03 %) | 190.79 |
| minCycles 2 | 24.36 | 113.0 | 391.5 | 190.79 |
| 12 points | 20.25 | 90.8 | 390.5 (-0.26 %) | 190.79 |
| **10 points, 5 coarse** | **17.57** | 77.8 | 391.3 (-0.05 %) at 2,222 | 190.51 (-0.15 %) |
| 8 points, 4 coarse | 13.23 | 59.6 | 390.2 (-0.33 %) | 190.56 (-0.12 %) |
| 48 kHz inside (see below), 16 points | 13.69 | 113.7 | 390.3 (-0.31 %) | 190.24 (-0.29 %) |
| **48 kHz inside, 10 points** | **9.16** | 79.0 | 391.5 (0.00 %) at 2,222 | 190.07 (-0.38 %) |

| two-stage-cam-20, one thread | wall | peak torque | peak power |
|---|---:|---:|---:|
| defaults | 10.57 s | 204.7 N m at 6,133 rpm | 179.60 kW at 8,700 |
| 10 points, 5 coarse | 7.41 | 204.4 (-0.15 %) | 179.66 (+0.03 %) |
| 8 points, 4 coarse | 5.53 | 207.1 (**+1.17 %**) at 6,500 | 180.04 (+0.24 %) |
| 48 kHz inside, 16 points | 5.26 | 206.2 (+0.73 %) | 179.94 (+0.19 %) |
| **48 kHz inside, 10 points** | **4.03** | 204.9 (+0.10 %) | 179.76 (+0.09 %) |

**Findings.**
- The tolerance and the minimum cycles move nothing: the points stop on their windows and the turbo's settling, not on
  the two-cycle rule.
- **10 points (5 coarse) keep both peaks within 0.15 %** on both builds and take a third off (26.0 -> 17.6 s, 10.6 ->
  7.4 s); 8 points cross 1 % on the two-stage cam's torque. The peaks' speeds move with the grid (2,467 -> 2,222 rpm):
  the card's words should say the peak's speed to the grid's step, or the card should keep 16 points' speeds near the
  peak only.
- **The 48 kHz inner rate is refused for every build with `boost.model` 1** (host/src/Predict.cpp:925-926: "the inner
  Sim's where it was given and the build allows it", `machine` excluded), a rule older than b9fb66b (27 Nov), since
  which the boost machine takes the engine's rate; and every archetype now has `boost.model` 1 (Machine), even the
  naturally aspirated ones. With the rule dropped in a scratch copy of Predict.cpp (host/ untouched), 48 kHz halves a
  card (26.0 -> 13.7 s, 10.6 -> 5.3 s) with both peaks within 0.73 %.
- **Recommendation (C, the host): drop the `!machine` condition there, and let the library's cards use innerRate
  48000 with 10 points (5 coarse): 26.0 -> 9.2 s and 10.6 -> 4.0 s on one thread (-65 %), peaks within 0.4 %.** DYNO's
  own predicted curve can stay at 96 kHz and 16 points (it is the figure of record); the card says "predicted" either
  way. Its PredictTest's 48 kHz cases (C's, the macOS 0.116 case) should run first on a boost.model 1 build.

## Not done

- Item 17 at 7 runs printed the six's two scenarios together (a filter of mine dropped their lines; the total is
  right).
- 7 runs both orders for X-085 (5 runs were enough to show nothing: the four pairs straddle 1 both ways).
- The predictor's 48 kHz and 10-point cards beyond the two builds above; DYNO's own predicted curve untouched.
