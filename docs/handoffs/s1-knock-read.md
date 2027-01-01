# Why a knock read moves by degrees for a change of one part in 100,000 (S1, for C; VER-F and P read)

Asked by the lead, 1 Jan 2027, 05:17 UTC. A study, no patch. The two points are VER-F's: `v6-35-na` at 3314 rpm, pedal 0.25; `v12-65` at 4257 rpm, full.

**In short** (05:35 UTC; more to come). **At both points the engine does not knock.** The read is the retard the point before left, given back at 2 degrees a second; the nudge only moves the moment the dwell ends. Where an engine does knock, today's window reads it within 0.1 degree. So the read wants its history taken away, not a longer window, not a count of knocks, not another quantity.

## What was found

All on the window's `sim` faccf7a1, by VER-F's nudge, with a scratch copy of `Predict.cpp` that logs each cycle. Nothing of it is filed.

**1. The two points, five bakes each.** Reckoned: each cylinder's retard at the point's first moment less 2 degrees a second, no knock, averaged as the bake averages it.

| | begins with, degrees | held, s | knocks in the dwell | read | reckoned |
|---|---|---|---|---|---|
| V6, 3314 rpm, pedal 0.25, 0 | 11.0 to 11.8 | 4.20 | 0 | 5.114 | 5.119 |
| +1e-5 | 11.0 to 11.8 | 5.50 | 0 | 2.515 | 2.525 |
| +2e-5 | 11.0 to 11.8 | 4.85 | 0 | 3.824 | 3.832 |
| -1e-5 | 11.0 to 11.8 | 5.90 | 0 | 1.744 | 1.751 |
| -2e-5 | 10.2 to 11.8 | 4.63 | 0 | 4.001 | 4.015 |
| V12, 4257 rpm, full, 0 | 11.3 to 13.2 | 5.86 | 0 | 2.488 | 2.496 |
| +1e-5 | 11.4 to 13.3 | 6.60 | 0 | 1.310 | 1.308 |
| +2e-5 | 11.3 to 13.3 | 6.68 | 0 | 1.120 | 1.126 |
| -1e-5 | 11.3 to 13.2 | 6.62 | 0 | 1.220 | 1.233 |
| -2e-5 | 11.3 to 13.3 | 6.60 | 0 | 1.253 | 1.250 |

**Where it comes from:** the curve's eight speeds are dealt to three instances; the one that runs these points has just run 1000 rpm, where the engine knocks hard and holds 11 to 15 degrees.

**Why the dwell ends early:** once `knockLimited` is set (the retard at 0.5 or more: the leftover sets it in the first cycle), `Rig::point` stops when two windows' TORQUES agree within 1 %. A retard falling 2 degrees between the windows can pass that. The other branch asks that the retard be steady; this one does not.

**The proof:** the retard put to 0 as each point begins: both points read 0.000, nudged and not; on the V6 every speed from 2543 rpm up, on the V12 from 3171 up.

**How common:** of the points called knock-limited in those five bakes, 69 of 114 on the V6 and 36 of 126 on the V12 had no knock in the dwell.

**2. Where the engine does knock the read is steady.** The V6 at 1771 rpm and the V12 at 2086, full pedal, the retard begun at 0, 41 runs each (20 nudges either way), 40 s:

| window, from 6 s on | V6 read (sd), degrees | V12 read (sd) |
|---|---|---|
| 2 s (the bake's own two windows) | 3.644 (0.071) | 2.201 (0.048) |
| 4 s | 3.660 (0.042) | 2.198 (0.032) |
| 8 s | 3.672 (0.033) | 2.204 (0.023) |
| 16 s | 3.667 (0.021) | 2.198 (0.015) |
| the first 10 knocks (1.2 s; 0.6 s) | 3.644 (0.083) | 2.180 (0.062) |
| the first 40 (5.0 s; 2.6 s) | 3.665 (0.042) | 2.201 (0.046) |

All 41 lie within 0.2 degree of the mean at every window. A count of knocks does as well as the time that holds them, no better.

**3. The control.** Per cylinder; a knock takes 1.5 to 3 degrees, 2 a second are given back. Once settled a cylinder knocks every 0.77 s (sd 0.20): nearer a sawtooth than I had thought, with some scatter, the cylinders not in step. The mean over the retarded cylinders and over all are the same wherever all knock.

**4. The coin is there and does not matter.** The nudged runs part from the unnudged (a cylinder's retard by over 0.5 degree) after 2.4 to 5.9 s, and the mean does not care.

**5. Entering a point makes knocks of its own.** Started fresh, the V12 at 2086 rpm reads 3.58 over 2.1 to 4.1 s and 2.20 from 6 s on. So a cure is best judged against a long hold: running now, four engines, for three forms.

## How my predictions did

1 in part (random gaps, but sd a quarter of the mean, not half). 2 missed (the spread is 0.05 to 0.07, not 0.4 to 1.5). 3 missed. 4 missed (it holds within 0.2 already). 5 right. 6 right, and it does not matter. 7 right, and it is nearly the whole. 8 not run: not needed.

## Predictions, written at 05:18:33 UTC from reading alone, before any run

What I read: `sim/ecu/knockctl.fm`, `sim/combustion/knock.fm`, `combustion.fm`; `Rig::point` and `knockRetard` in `host/src/Predict.cpp`; `bakeKnockLimitAt` in `host/src/Bake.cpp`.

1. **No limit cycle: a random process.** Each cylinder has its own retard: up 1.5 to 3 degrees at a knock, down 2 degrees a second. Each charge draws its own heat, spark and burn from the engine's random stream, so whether a cycle knocks is drawn each time. The knocks of a cylinder will come at irregular gaps (the spread of the gaps at least half their mean), about one a second a cylinder once it has settled, by the balance of 2 degrees a second.
2. **The window cuts it short.** The bake takes two windows of 1 s: some 10 to 15 knocks on the V6, twice that on the V12. The read's sd over nudges: 0.6 to 1.5 degrees on the V6, 0.4 to 1.0 on the V12.
3. **The read is a mean over the cylinders that are retarded at that moment, not over all** (`knockRetard`): a cylinder that reaches 0 leaves the mean and lifts it. I expect this to add to the spread where few cylinders knock, and a mean over all the cylinders to be steadier by a quarter or more.
4. **Longer windows:** the spread falls as one over the root of the time: at 8 times the window (16 s) still over 0.2 degree on the V6.
5. **A fixed count of knocks** does no better than the time that holds as many.
6. **A coin:** yes, at the single cycle. The same random numbers are drawn with and without the nudge, so the runs agree until one marginal cycle knocks in one and not in the other; from there the two retards part by a step and the later cycles are other cycles.
7. **The history:** the retard itself. A point starts with the retard the last one left, which sheds 2 degrees a second, so up to 7.5 s, while the read may be taken over the first 2 s, as soon as two windows' TORQUES agree within 1 %. I expect the start's retard to move the read by more than the walls or the manifold do.
8. **A continuous margin** (the end gas's integral at the burn's end, each cycle, with knock control off) will hold within the equal of 0.2 degree in the time the bake spends today.
