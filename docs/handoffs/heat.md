# HEAT: the coolant under load

The card: `sim/core/heat.fm`'s coolant runs to its 420 K clamp at full load. Tree: sim 108c8099, host 5ee0c2b2, content
58040c4a, unmodified. Asked by the lead, 24 Dec.

## 1. Predictions, written 24 Dec 01:34 UTC, before any run

**How they were made.** heat.fm's own coolant equation stepped by hand, the engine reduced to a brake power against time:
the burn 0.93 of the fuel, the brake 0.335 of it, friction 0.05 (the ledger in docs/measurements/calibration/balance).
The air is 288.15 K throughout. In the car: 0.75 of the published power for 40 s, then 0.85. The pedal goes down at 3 s.

| case (air 288.15 K) | start | turbo four 2.0 | V6 pickup 3.5 | V6 3.5, no turbo |
|---|---|---|---|---|
| car, full pedal: 383 K / 420 K at | application's (368 K) | 7 s / 25 s | 6 s / 17 s | 10 s / 48 s |
| the same | cold | 16 s / 34 s | 15 s / 26 s | 21 s / 52 s |
| dyno, near rated speed: 420 K at | application's | 13 s | 11 s | 18 s |
| the same | cold | 19 s | 17 s | 27 s |
| dyno, 2559 rpm, 171 kW: 398 K / 420 K at | application's | | 16 s / 40 s | |
| the same | cold | | 26 s / 51 s | |
| car, a cruise near 20 to 25 kW: it ends at | either | 365 to 368 K | 365 to 368 K | 365 to 368 K |

By judgement, not by the equation:
- Off the dyno on the bench at full pedal, on the limiter: about a third of full load, so no clamp; 368 to 376 K, the fan cycling.
- On the bench held at 2500 rpm: 367 to 373 K, the fan cycling.
- Idle from cold, 288.15 K: the turbo four at 363 K in some 310 s (its documented 289 s is from 293.15 K).
- The oil: about 4 minutes behind, so under 330 K when a cold start's coolant meets the clamp.
- The loss at the clamp against the engine held at 368 K: the pickup at 2559 rpm 5 to 6 % of its torque (N3 read 603
  against 639 N m); the turbo four 2 to 6 %; the V6 without a turbo under 2 %.
