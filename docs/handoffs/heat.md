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

## 2. Reproduced (24 Dec 01:58 UTC)

**How.** A probe outside the repository on tee-render's path (Timeline, SimHost), with the application's warm start
(`LoadOptions::initial`), which tee-render cannot give. It changes nothing in the simulator. Against tee-render on the V6
pickup, cold and held, 30 s: second means of coolant, oil and torque within 0.005, all knock counts equal. The pedal goes
down at 3 s. **Air 288.15 K in every line.** The turbo four's gearbox was made an automatic for the car runs, as in P's
top-speed run. "Held" is the predictor's 368 K coolant, 378 K oil, 455 K walls.

**Time to the clamp, and where it ends** (one run each, except the lines marked *: a second copy, the air 0.01 K off, gave
the same second):

| case | start | turbo four | V6 pickup | V6, no turbo |
|---|---|---|---|---|
| car, full pedal, 383 K / 420 K at | application's * (not the V6 without a turbo) | 8 / 15 s | 7 / 13 s | 8 s / never: settles at 415 K |
| the same | cold | 13 / 20 s | 13 / 18 s | 18 s / not in 100 s (409 K at the end) |
| dyno, 5000 rpm (the last 6000), 420 K at | application's * | 13 s | 12 s | 22 s |
| the same | cold | 18 s | 17 s | 28 s |
| dyno, 2559 rpm | application's | | settles at 417.6 K | |
| car, 0.2 pedal, settles at | either | 370 K (39 m/s) | 371 K (40 m/s) | 371 K (47 m/s) |
| car, 0.3 pedal, settles at | either | | 384 K (50 m/s) | |
| bench, full pedal on the limiter, at 120 s | application's / cold | 375 / 386 K | 375 / 381 K | 374 / 376 K |
| bench, held at 2500 rpm | either | 367 to 373 K, fan cycling | 368 to 373 K | 368 to 373 K |
| idle from cold, 363 K at | cold | 318 s | 360 s | 337 s |

- **From below and above:** the pickup at 2559 rpm (300 s from 368 K and from 419 K) 417.6 and 417.6 K; the V6 without a
  turbo in its car (300 s) 414.9 and 414.8; the pickup at 0.3 pedal (200 s) 383.6 and 383.8.
- **Oil and walls** at the end of a full-pedal car run of 100 s: the oil 394 K from the application's start (390 on the V6
  without a turbo) and 327 to 331 K from cold; the walls 488 to 505 K.
- **What it loses**, against the same engine held, from the application's start (the held runs and these repeated with the
  air 0.01 K off: within 0.7 N m):

| dyno | free | held | loss | knock |
|---|---|---|---|---|
| turbo four, 5000 rpm | 319 N m | 334 | 4.4 % | retard 5.5 degrees against 3.8 |
| V6 pickup, 5000 | 537 | 565 | 4.9 % | 9.3 against 7.5 |
| V6 pickup, 2559 | 613 | 642 | 4.5 % | every firing knocks, against 64 %; 15 degrees both |
| V6 without a turbo, 6000 | 280 | 294 | 4.9 % | none |

  The loss is the hotter coolant, walls and oil together; they were not taken apart.
- **Against the predictions:** right on the dyno near rated speed, the cruises, the idle and the fan's cycling. WRONG:
  the pickup at 2559 rpm and the V6 without a turbo in its car settle just under the clamp; the cold turbo four on the
  bench passes 376 K (391 at the most); the V6 without a turbo loses 5 %, not under 2.

## 3. The cause: the heat put in is about twice an engine's

Below 363 K the thermostat is shut, so the coolant's slope gives the heat heat.fm puts in. Beside it, what the same
engine's own cylinder walls and ports take in the simulator (each cylinder's hA (T - Tw), sampled every block, held warm;
`tel.exhaust.portCoolantHeat`), with 0.6 of the friction as heat.fm has it:

| case | brake | heat.fm puts in (cold oil) | over the brake | walls + ports + 0.6 friction | over the brake |
|---|---|---|---|---|---|
| turbo four, 5000 rpm | 175 kW | 224 kW | 1.28 | 97 kW | 0.55 |
| V6 pickup, 5000 | 296 | 381 | 1.28 | 153 | 0.52 |
| V6 pickup, 2559 | 172 | 201 | 1.16 | 94 | 0.54 |
| V6 without a turbo, 6000 | 185 | 263 | 1.49 | 125 | 0.68 |
| turbo four, idle | 0.4 | 4.4 | | 4.7 | |
| V6 without a turbo, idle | 0.6 | 6.8 | | 7.5 | |
| V6 pickup, idle | 0.5 | 6.5 | | 7.2 | |

- Published, full throttle: 0.55 to 0.85 of the brake power [S4]. So 0.4 of the burn is right at idle and about double at
  full load, and the simulator already computes a better figure and does not use it.
- The port's heat to the coolant is computed (`qCool`, "for the coolant's owner") and never fed to it.
- The radiator is sized by displacement alone: 985 W/K for the 175 kW four, 1464 for the 296 kW pickup.

## 4. Sources

Looked up by a helper of this session, which opened each; **I have not re-read them myself.** "Graph": read off a plot.

| what | figure | source |
|---|---|---|
| heat to the coolant, part load | 38.5, 28.4, 23.9 % of the fuel at 1.6, 4.75, 7.95 bar, 2000 rpm, 1.6 L (friction and ports in) | [S1] Alrayyes, thesis, Nottingham |
| the same, full throttle | 0.55 to 0.85 of the brake over 0.3 to 1.0 of rated speed (graph, after Emmenthal and Hucho); 0.60 to 0.80 | [S4] Fernando, thesis, Durham 1986 |
| masses | 1.0 L turbo 43.6 kg (block 22.7, head 7.9, crank 6.4) [S2]; 1.6 L 56.4 kg and 2.18 L of coolant in the engine; 2.5 L V6 about 46 kg and 2.9 L (graph) [S3] | [S2] Bech, [S3] Morgan, theses, Nottingham |
| a radiator's design case | maximum power in second gear at 72 km/h; 33 kW for a 55 kW car | [S4] |
| the same, against air | 320, 480, 600, 735 W/K at 0.3, 0.5, 0.7, 1.0 m3/s; 0.3 m3/s the target standing with the fan | [S4] |
| highest coolant allowed | 107 to 132 C between makers | ijraset.com FID 8704 (a weak journal) |
| 50/50 glycol boils | 129 C (402 K) under a 15 psi cap | Mobil, data sheet |
| thermostats | 87 C opening, 102 C full (Audi 1.6, manual); 80 to 84 opening (Toyota 3.5 V6) | so heat.fm's 90 and 102 C stand |
| a test cell | its heat exchanger holds the coolant at 85 C | EPA, SAE 2018-01-0319, 2019-01-0249 |
| protection when too hot | fuel cut by cylinder groups above 136 C (Opel 1.4 turbo, P1258) | workshop manual |

URLs: S1 repository.nottingham.ac.uk/bitstreams/066c6a09-798d-4102-9c4c-e330f7297541; S2 .../547a1589-9d1f-4a32-8034-297b8ea9616a;
S3 .../e84e6a01-0a2d-4692-b4fb-001a1aadbd6a; S4 etheses.durham.ac.uk/id/eprint/6872.

**Not found:** a measured share at idle; a full-load share for a turbocharged direct-injection petrol engine; a whole
engine's J/K stated as such; an idle warm-up curve; an engine on a stand with only its own fan, timed.

## 5. The proposal (nothing written in `sim/`)

All of it under the physical walls (Heat's `fanGate`); a build on the reference's walls stays to the bit.

1. **The heat in:** what the engine's walls and ports take, plus 0.6 of the friction, in place of 0.4 of the burn.
2. **The radiator by the engine's power,** as a car's maker sizes it: 0.7 of a reference power over 80 K. The reference
   power: 10 bar of BMEP for each bar of manifold at 0.9 of the redline (223, 314 and 174 kW here). 0.7 is the middle of
   0.55 to 0.85; the 80 K and the 10 bar are judgement.
3. **The fan standing gives 0.45 of the road's cooling,** not all of it (320 of 735 W/K, S4).
4. **On the engine dyno the cell cools it:** full cooling, as the boost already has its test cell (`boost.testCell`).
5. **The capacity:** 14 kJ/K a litre in place of 9. The masses above say more, 30 to 45 kJ/K for engines of 1.0 to 2.5 L.
6. **420 K stays as a guard** that no shipped engine should reach cooled as above. It is not a boiling model.

**Projected by hand, not simulated** (constant heat from section 3's right column, 288.15 K):

| | turbo four | V6 pickup | V6 without a turbo |
|---|---|---|---|
| car, full pedal, or the dyno | 370 K | 371 K | 374 K |
| the same in 308 K air | 372 | 373 | 389 |
| cruise | 366 | 366 | 367 |
| full load standing, own fan only: ends at / 383 K after | 397 K / 18 s | 409 / 14 s | over 420 / 10 s |
| idle, 288 to 363 K (now 318, 360, 337 s) | 478 s | 516 s | 487 s |

- **Standing at full load on its own fan it overheats,** as a real one would by this arithmetic (no timed source found).
  A person sees it: the dash says COOLANT HOT above 383 K (`DriveWorkspace.cpp:480`, `Dash.cpp:29`). It is met in a car
  held on its brakes or the chassis dyno; off the dyno the bench's load is light and the fan should hold it.
- **The nightly warm-up case** (from 293 K): about 441 s, 7.3 minutes, inside its band of 3.5 to 8. With the capacity left
  at 9 it stays near today's; at 18 it leaves the band.
- **What else moves:** the fan's sound (a weaker fan runs longer at a hot idle; its cycling case must be played again);
  knock and torque at full load, up some 4 to 5 % where the clamp was met; the fast idle lasts longer from cold.
- **Outside heat.fm it needs, in `sim/engine.fm` `control16`:** the sum of each cylinder's hA (T - Tw), `exh.qCool`,
  `dynoOn` and the reference power handed to Heat beside `heat.fanGate` (lines 1589 to 1594).
- **Not measured yet:** two-strokes, rotaries, diesels and the other 28 archetypes; whether a sum taken every 16 samples
  is close enough; the bake (it holds these temperatures, so its values should not move; its keys may).

## 6. The 2.0 diesel, and how fast the coolant rises (24 Dec 02:01 UTC)

Asked by the lead: `diesel-20-common-rail` at full pedal, 2014 rpm, stops at the thermostat (VER: never over 374.1 K). Played
here, one run each, 60 s on the dyno, air 288.15 K: from cold 363 K at 23 s, 374.0 K at the most, 372.9 at the end; from the
application's start 372.6 K. It agrees with VER.

- **The same excess is there:** heat.fm puts in 69 kW on 63 kW of brake (1.10); the walls, ports and 0.6 of the friction
  come to 43 (0.65). It does not run away because 69 kW is under what its radiator passes at 375 K, some 85 kW.
- **So which engines meet the clamp** is whether 0.4 of the burn is over what 610 W/K x litres^0.7 can pass.
- **The rise, by hand,** from 288 to 363 K at full load, seconds after the pedal, the proposal's heat in:

| capacity, kJ/K a litre (as litres^0.9) | turbo four | V6 pickup | V6 without a turbo |
|---|---|---|---|
| today (heat and capacity both) | 6 | 5 | 8 |
| 9 | 13 | 14 | 16 |
| 14 | 20 | 21 | 26 |
| 18 | 26 | 27 | 33 |
| 22 | 32 | 33 | 40 |

About half of the fault in the rise is the heat, the rest the capacity. The masses in section 4 would put a 2 L engine near
18 to 22, which takes the idle warm-up from 293 K past 8 minutes: outside the nightly band, which is itself judgement.
