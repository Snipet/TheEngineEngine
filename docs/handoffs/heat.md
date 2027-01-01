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

**Section 7 says which of these I have since read myself**; the rest were opened by a helper only. "Graph": read off a plot.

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

**Points 2, 3 and 5 and the hand projections below are replaced by section 7.**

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

## 7. The capacity: the sources re-read, and the table measured (24 Dec 02:20 UTC)

Asked by the lead with the rulings of 01:59: (a) the lines of `engine.fm` lent, (b) the dyno as a test cell, (c) overheating
standing allowed if its timing is a real engine's, (d) no capacity chosen to fit the nightly band; the sources first.

### Read by me, page by page

| what | figure | where |
|---|---|---|
| heat to the coolant, **turbocharged direct injection, full load** (it was "not found") | 19, 22, 27, 32 kW beside 42, 52, 81, 93 kW of brake: 0.45, 0.42, 0.33, 0.34. 1.5 L; the numbers printed on the maps' top line. "Up to 50 %" of the fuel at low speed and load | Duan et al., Thermal Science 24 (2020) 1A, figs 9a and 17a, pp. 251, 255 |
| the same, naturally aspirated, full throttle | about 0.55 to 0.9 of the brake (graph); "approximately 60 %" is the load it sizes for | S4, fig. 2.7 p. 37; p. 31 |
| the same, part load | 38.5, 28.4, 23.9 % of the fuel | S1, fig. 6.8 p. 185 |
| a radiator's size | 33 kW (0.6 of 55 kW) at 20 m/s in second gear; the radiator chosen passes 35 kW at 58 K and 0.7 m3/s | S4, pp. 16 to 17 |
| the same, against air | 320 W/K at 0.3 m3/s, 600 at 0.7, 735 at 1.0 (graph); 0.3 m3/s is the target standing | S4, fig. 4.15 p. 150; p. 138 |
| masses | 1.0 L: block 22.7, head 7.9, crank 6.4, cams and valves 4.7, rods 1.2, pistons 0.7 kg | S2, fig. 23 p. 61 |
| | 1.25 L: 29.5 kg, 1.4 L of coolant; 2.5 L V6: 46 kg, 2.9 L (graph) | S3, fig. 3.6 p. 213 |
| specific heats | cast aluminium 871, grey iron 470 J/kg K | S3, table 7.1 p. 188 |
| **an idle's warm-up** (no curve found; two end points) | -10 to 80 C: 30 minutes idling, 12 driving. The vehicle's size is not given | Natural Resources Canada, FleetSmart idling toolkit, p. 7 |
| | a 1.0 L turbo on a bench, the radiator shut off, 5.4 L of coolant: 70 C after 774 s, 80 C after 1118 s, stood 24 h. Its speed and load are not given | MDPI Energies 17 (2024) 4556, p. 10 |
| a test cell | the radiator replaced; the coolant controlled to 85 C | EPA, SAE 2018-01-0319 |

Not re-read: S5, the ijraset paper, Mobil's sheet, the thermostats' and Opel's pages. The proposal takes no number from them.

**The capacity the masses give:** 28, 26 and 44 kJ/K for the 1.0, 1.25 and 2.5 L, which is 28, 22 and 19 kJ/K a litre (as
litres^0.9). **I take 22.** Judgement in it: the 1.0 L's block and shafts taken as iron and its coolant as 1.15 L; the
other two taken as 63 % aluminium (the 1.6 L aluminium head and block over the 1.25 L's mass); 3.7 kJ/K a litre of
coolant. Oil is left out: heat.fm keeps it apart.

### The table, measured

A prototype in a scratch copy of `sim/`, not the patch: the heat from the walls and ports with 0.6 of the friction; the
radiator 0.6 of the reference power over 58 K at 20 m/s; the standing fan 0.53 of that; the dyno's cell at the whole.
**With its switch off it is the unmodified simulator byte for byte** (a dyno and a car run, 25 s, every column). One run each.

| | today | 14 | 18 | 22 (sourced) |
|---|---|---|---|---|
| idle, turbo four, 288 to 363 K | 318 s | 392 s | 505 s | **620 s** |
| the same, 293 to 363 K within that run | | 373 | 480 | **590** |
| car, full pedal from cold (288 K air), settled within 2 K at: turbo four | clamp | 25 s | 30 s | **35 s** |
| V6 pickup | clamp | 26 | 31 | **37** |
| V6 without a turbo | 409 K at 100 s | 33 | 43 | **53** |
| and the coolant then | 409 to 420 K | 369 to 370 K | 369 to 370 K | **369 to 370 K** |
| full pedal on the brakes, the fan working: 383 K at | pickup 9 s, four 15 s | never | never | **never** |
| the same with no fan: pickup / V6 without a turbo / turbo four | | 14 s / 26 s / never | 15 / 31 / never | **17 / 36 / never** |

- **The band moves.** At 22 the 2 L takes 590 s from 20 to 90 C, 9.8 minutes, outside 3.5 to 8. Both idle end points found
  are slower still.
- **With the fan working it does not overheat standing:** 370 to 373 K in 288 K air; in 313 K air 372 K, and the pickup 378.
  My hand projection of 397 to 420 K had a smaller radiator, from judgement; this one is S4's rule.
- **With no fan the pickup lights the warning in 14 to 17 s at any of the three.** That is arithmetic, not the capacity:
  some 230 kW at the crank, held on the brakes, and only 15 K from 368 to 383.
- "On the brakes" is not quite standing: at full pedal the turbo four creeps at 5 m/s and the V6 without a turbo at 2.
- In 313 K air, full pedal moving, capacity 18: 371 to 372 K on all three. On the dyno the pickup at 5000 rpm: 370 K, 564 N m
  (565 held, 537 today).

### The reference power, at rest from the build

12 bar of BMEP x (1 + 0.75 x the boost target in atmospheres) x the displacement x 0.9 of the redline; a diesel 0.6 of that,
a rotary twice. The four factors are judgement, set against the published peak power (the validation targets' middle) of the
31 archetypes: 0.80 to 2.03 of it. Lowest: the 2.0 diesel 0.80, the flat-plane V8 0.86, the two-stage 2.0 0.91. Highest: the
carburetted small block 2.03, the big block 1.85. Too large costs nothing at full load, the thermostat holding. The 10 bar
of section 5 gave 0.50 to 2.15. Against the measured peak: with the patch.

### Which paths are the test cell

| path | today | after |
|---|---|---|
| the mode button's DYNO, and any run in MODE_DYNO_ENGINE while the engine runs | the bench fan, free to 420 K | the cell cools it |
| `host/src/Dyno.cpp`; the predictor; the bake's loads that are warm | held at 368 K by the host | the same |
| the bake's cold-start idle check (`Bake.cpp:807` to 819) | NOT held | **it can move** |
| the chassis dyno | not read yet | not read yet |

So the bake is not inert by assumption: its cold idle case runs free. To be measured with the patch.

**S1's `s1-cam-maps-smoothed.patch`** has one hunk in `engine.fm`, at 1757; mine is at 1589. They should not meet; applying
both in either order will be shown with the patch.

## 8. The patch: `patches/heat-coolant.patch` (24 Dec 04:00 UTC)

**Refiled 24 Dec 05:10 UTC: sha256 `755552d364fbd834b1709966aefe2bdf911d1de2aa5d1d8e33e3b9112be014ef`. The whole default tier was run on this very tree: 1055 of 1056, the one red `host.sim.bakes`, by design.** One commit on 47c0d541. By the lead's rulings of 01:59 and
02:01. Not applied; it lands only in a simulator window, on the lead's word by name.

**What it does,** under the physical walls alone: section 7's prototype, with
- the reference power as `Engine::ratedPower`, from `machineVd()` (a rotary and a two-stroke at twice their size);
- a two-stroke's heat from its own cylinders (it gave its coolant no burn heat at all);
- the road's air for the reference car too (card D's finding: `engine.fm` 1590 gave it to the vehicle model alone);
- still air at 0.02 of the new, larger radiator (it was 0.05 of the old). The default's fan then cycles 8 times in 600 s at a
  warm idle, the count the lead ruled in on 24 Nov; left at 0.05 it never comes on.

**The lead's three timings,** on the patch:

| | figure |
|---|---|
| idle, the 2 L turbo four, to 363 K | 579 s from 293 K (the nightly case); 620 s from 288 K (the prototype's: same constants) |
| standing on the brakes at full pedal, to COOLANT HOT, 383 K | **never with the fan working:** pickup 374 K in 288 K air and 378 in 313; the other two 372 in 313. **No fan: the pickup 16 s** |
| settling in a moving car, full pedal from cold, turbo four | 36 s, at 369 K |

What sets the 16 s, as asked: not the capacity (14 to 17 s over 14 to 22 kJ/K a litre) but some 230 kW on the brakes and the
warning's threshold only 15 K over the warm start. It takes a failed fan.

**Every archetype in its car,** full pedal for 100 s from the application's warm start, 288.15 K, one run each: **the most any of
the 31 reaches is 373.1 K** (the V10), and none passes 375. Before (N3, section 9 of its page): 23 of 30 on the 420 K clamp, the rest 397 to
419. The tractor gives no reading here either (it stays at 6 m/s). The air-cooled flat six has a "coolant" of 372 K: the
model has no other cooling for it.
- **The torque is back:** free on the dyno 642, 563, 333 and 293 N m (the pickup at 2559 and 5000, the four at 5000, the V6 without a
  turbo at 6000) against 642, 565, 334 and 294 held.
- **The reference power against the most each made in that run:** 0.69 (the 2.0 diesel) to 1.53 (the kei), the tractor
  left out. The diesel at 0.69 still holds 372.6 K.

**What must not move does not:** 4 s of sound, coolant and torque hashed on all 306 builds: the 231 on the reference's walls are
the same to the byte, all 75 on the physical walls differ.

**The bake, by measure:** it is NOT inert. Its keys move, and its values with them. Baked on both simulators in cams.py's order:

| build | table | cells moved, most | the old simulator, its rod longer / shorter by 1 in 100,000 |
|---|---|---|---|
| turbo four | first knock limit | 27 of 64, 2.14 degrees | 27, 0.85 / 27, 2.63 |
| | cam map | 10 of 40, 5.0 | 8, 5.3 / 10, 5.0 |
| | knock limit on that cam | 9 of 64, 10.2 | 9, 7.1 / 9, 9.9 |
| hot hatch | knock limit | 4 of 64, 0.18 | 4, 0.16 / 4, 0.22 |

So on these two it moves no further than the bake's own answer to nothing. (A first control, the air nudged by 0.01 K, was void: the bake
sets its own air.) The bake's idle check from cold: 1005 rpm against 995.

**The cases:** `HeatTest.cpp`, seven: the capacity and the three heats; the radiator on the road, in a cell, by its fan and
in still air; the reference's walls to the bit; the heat against the engine's own books; the pickup in its car and on the
dyno; the reference car's air; a two-stroke's coolant. **Sixteen breaks, one at a time, each caught.** The sum read every 16 samples is within 1 % of
a two-stroke's books kept every sample.

**Two cases of this file's own restated:** the nightly idle's band, 3.5 to 8 minutes, now 8 to 13 (its reason and sources in its
comment), its fan watched only on the way to 363 K, as its comment always said; the fan-cycling case plays 14 s, not 10 (the fan goes off at 8.3 s).

**The tier on the final tree:** 1053 of 1056; no warning; lint 0. The 21 nightly cases nearest it (core, combustion, diesel, ECU,
starts, fuzz corners): all pass. The whole soak was not run. **The three red, none re-run to green:**

1. `host.sim.bakes`: by design, every key stale until the window's bake.
2. `combustion.integrated`, "H8 (quick): at 30 degrees regular knocks and E85 does not". It runs a cold engine for 5 s and
   wants a warm one's knock. The old coolant stood at 357 K by then and gave 3.0 knocks a second on a bound of 2; now it is at 313 K and gives none. Set warm first (Warm.h's coolant, oil and
   walls written after `bench()`), it gives 338 and E85 none. **Not my file: asked.**
3. `diesel.governor-injection`, two checks. **Not my files: asked.**
   - `InjectionTest.cpp:58`, "later timing lowers the combustion noise". It reads one instant of a cold engine. **Held warm and settled the
     statement is false on the old simulator as on the new:** by the eighth second 131 Pa retarded against 126 not (old), 132 against 124 (new). The pilot's
     half holds on both. A finding for the diesel's owner, not made by this patch, which only shows it.
   - `GovernorTest.cpp:285`, a swing under 9.6 N m. It passed on the tier's first run and failed on the second, a constant 0.03 % apart. At 2500 rpm over the 17
     nudges: old 0 over of 17, median 6.38, most 9.32; new 3 of 17, median 6.71, most 10.36; Fisher p 0.23: not separable.

**S1's patch:** `s1-cam-events` and `s1-cam-maps-smoothed` with this one, before or after: both orders apply and give one tree,
and the engine cases here pass on it.

### The lead's ruling of 02:21, answered

- **The exponent:** the 0.9 is kept, not fitted. 22 is one number set to three points and misses them by -22, +1 and +14 %. A fit of both
  numbers gives 26 at the 0.54th power, within 11 %; that is two numbers from three points, and it would take a 7 L engine from 127 to 75 kJ/K, far
  outside them. It is in the code's comment.
- **The cruise:** 0.3 pedal held 240 s from the warm start, 288.15 K, all 31 archetypes, the box shifting itself (N3 shifted by hand at 55 % of
  the redline): **none over 370.5 K.** Before (N3): 3 on the clamp, 16 of 30 past 383.
- **A 313 K day,** full pedal 100 s, the five hottest: V10 379 K, the 1.5 economy four 379, the 2.0 diesel 378, the hot hatch 377, the
  air-cooled flat six 376. None reaches 383.
- **How a person comes to have no fan:** the voices' setting "Cooling fan" at None (`voices.fan` 0). It takes the fan from the radiator as
  well as from the sound.
- **The chassis dyno:** the car stands on the rollers (`Vehicle::speedNow` is the car's), so its radiator has its own fan alone. A person
  reaches it only through the host's dyno run (`Dyno.cpp`), which holds the engine warm.
  A real chassis cell blows air at the car's front at about the rolls' speed (card D, 24 Dec; no source looked up). When a person can meet it, that
  mode should supply its own air from the rolls' speed (`Vehicle::vr`), as the engine dyno's cell does here. Not in this patch.
- **The bake moves values** on both builds measured (above). So by the ruling it goes with the steady bake, not a keys-only window. The other 29 were not baked.

### The three reds, mended by the lead's rulings of 04:15 (this replaces points 2 and 3 of the tier's list above)

- **H8 (quick):** the engine set warm by `warmEngine()`, whole, after `bench()`. Regular 338 knocks a second against a bound of over 2, E85 0
  against under 1. The bounds are not moved.
- **Later timing and a diesel's noise:** a census now, printed and not judged: warm and settled 124 Pa at the timing, 132 with it 6 degrees later
  (the old simulator 126 and 131). It does not fall. OPEN in `docs/models/diesel.md`, and mine as a second card once this patch is read.
- **The torque ceiling's ripple:** a `[nightly]` case of its own (the lead, 04:43: moved, not split), the median of five copies against the same 9.6 N m,
  the air nudged by the combination judge's own five (`kBoundNudges`: 0, -0.07, -0.03, 0.03, 0.07 K): 6.6 at 2500 rpm (5.4 to 10.4), 5.5 at 3000 (4.1 to
  7.4), 53 s. The fast case keeps one copy and every other check, 22 s, and says in its comment why no ripple check may come back. Its entry took 125 s in
  the tier, against 89 on the patch's first run: the noise's census is part of that.
- **H8's nightly brothers** (H2's question): they do lean. They start from a cold `bench()` and warm as they sweep (H6 from 348 to 379 K, H8's boost
  sweep from 309 to 345). Held warm throughout they all still hold, moved by a step at most: regular's onset 25 degrees for 27.5, methanol's boost
  level 0.8 for 0.9, H6's best (20 degrees) and H7's (0.9) the same. Left as they are.
- The hashes of the 306 builds were taken before the exponent's comment; the simulator's code has not changed since, comments apart.

**For the core's owner, not this card's:** at full load the walls and ports, with 0.6 of the friction, come to 0.52 to 0.55 of the brake power on the two
turbocharged petrol engines measured, where the one source for such an engine gives 0.33 to 0.45 (Duan et al., Thermal Science 24 (2020) 1A, 243-257, figs 9a and
17a; 1.5 L). The cylinder's wall heat (`wallheat.fm`) may run somewhat high. The patch takes the walls as they are.

**Open:** a motorcycle's or a truck's grille (card D asks; no source, a car's for all);
turbocharged engines may still take somewhat too much heat (0.52 to 0.55 of the brake against Duan's 0.33 to 0.45).

## 9. VER's reading of 755552d3: GO (the lead's message of 05:23, 24 Dec)

By VER's own runs on the application's path (`tee-render`, 288.15 K, a cold start, nothing held):
- **The default turbo four in its car,** full pedal 100 s: before, 383 K at 13 s and the clamp at 19, 316 N m and 7.2 degrees of retard over 60 to 100 s; with
  the patch 368.8 K at 45 s, settling at 369.1, 325 N m and 4.7 degrees.
- **The 2.0 diesel,** full pedal on the dyno: before, 372.9 K by 40 s; with the patch 352.1 at 60 s, 369.5 from 120. Its torque and steady boost unchanged after 300 s.
- **Its breaks,** each caught by `[heat]`: the radiator at half the rated power; half the walls' and ports' heat; the capacity at 9.

**Its limits, as VER states them:**
- The four factors inside `ratedPower` remain judgement, held by the cases only as their product.
- Not done by VER: the sources not re-read; the census of 306 builds not re-run.
- Its V6 pickup run was void (its own key presses left the automatic in neutral), so the pickup stands on my case alone.

It goes last in "the tables' faults" window, after P's rehearsal on all 31 builds. The second card is its own page, [diesel-noise.md](diesel-noise.md).

## 10. The air-cooled six's knock table in P's rehearsal, traced (24 Dec 07:57 UTC)

P's part 2 moved `air-cooled-flat-six-36`'s table by up to +2.6 degrees at 2543 and 3314 rpm, beyond its seven copies. The lead's question: the patch's honest effect, or a slip?

**Neither. It is a coin of the bake's, and the patch is no slip. No refile, and no need to run part 2 again for that build.** Trees: tf5 (sim 96e080ce) and tf6 (029e50b0), rebuilt from P's sums; both of P's tables come out again.

**1. The patch's only road into a held point is the coolant, and it is 0.1 K.** The bake writes the coolant back to 368 K each cycle and the heat steps in between:

| mean over 30 s, held as the bake holds it | tf5 | tf6 |
|---|---|---|
| coolant, 2543 rpm, full pedal | 368.10 K | 367.99 K |
| coolant, 3314 rpm, 0.25 pedal | 368.06 | 367.99 |
| oil; chamber's walls | 378.00; 455.00 | 378.00; 455.00 |
| intake air | 310.79, 310.88 | 310.77, 310.87 |

With the coolant's step taken out of both (it stands at 368 K exactly) **the two trees' bakes are the same in every figure printed** (retard to four decimals, torque to two). So there is no other state, no fins, no share of heat.

**2. And that frozen table is the "moved" one.** tf5, WITHOUT the patch, its coolant truly held, writes 2.6 at 2543 rpm / 0.99 atm and 1.3 / 2.3 / 2.8 at 3314. The patched engine's coolant simply stays nearer the 368 K the bake asks for.

**3. Why 0.1 K makes 2.6 degrees: the bake's rule has a step in it.** A cell whose mean retard is under 0.5 degrees is written as 0; at 0.5 it is written as the retard plus 2, and only then is the next pedal down measured at all. These cells sit on it:

| mean retard, degrees | tf5 | tf6 | written |
|---|---|---|---|
| 2543 rpm, full pedal | 0.479 | 0.638 | 0 against 2.6 |
| 3314 rpm, 0.25 pedal | 0.137 | 0.889 | 0 against 2.9, and the cells between |

**4. It is the same coin on both trees once it is tossed.** The coolant's hold moved by -0.5 to +0.5 K, 11 bakes a tree:

| written above 0 | tf5 | tf6 | Fisher p |
|---|---|---|---|
| 2543 rpm, 0.99 atm | 8 of 11 | 11 of 11 | 0.21 |
| 3314 rpm, 0.77 atm | 2 of 11 | 6 of 11 | 0.18 |

**Why P's copies did not show it:** a rod nudged by 1e-5 is too small to toss this one. Over 21 rod nudges to +-2e-5, tf5 writes 0 twenty times (and the whole "moved" table once, at -2e-5, a nudge P did not have); tf6 writes 2.6 all 21 times. 0.05 K of coolant does toss it.

**5. What is left, said plainly.** Over windows of 10 s for the bake's 1 s (ten holds a tree) the patched engine knocks a hair more: +0.044 degrees at 2543 rpm full pedal (0.434 to 0.478, p 0.001), +0.058 at 3314 and 0.75 (p 0.01), +0.015 at 3314 full (p 0.46). It comes through the coolant (1), but
not by its mean: moving the hold by half a kelvin either way shows no trend. I do not know why. Over those windows both trees write **0** at 3314 rpm / 0.77 atm every time, and at 2543 / 0.99 tf5 0 of 10 and tf6 3 of 10.

**5b. Traced a step further (24 Dec 08:48 UTC): the hair belongs to the old coolant's ripple under the bake's hold, not to the patch.** On tf5 the coolant climbs between each write-back and is pulled down again, a sawtooth of some 0.1 K about its mean; on tf6 it hardly moves. tf5 with that step frozen, so no
sawtooth, the same ten holds and 10 s windows:

| mean retard, degrees | tf5 | tf5, coolant frozen | tf6 |
|---|---|---|---|
| 2543 rpm, full pedal | 0.434 | **0.474** | 0.478 |
| 3314 rpm, full pedal | 0.562 | 0.568 | 0.577 |
| 3314 rpm, 0.75 pedal | 0.431 | 0.461 | 0.489 |

Frozen tf5 and tf6 cannot be told apart (p 0.47, 0.62, 0.29). tf5 and frozen tf5 can, at 2543 rpm (+0.040, p 0.002). So the patched engine reads what the old one reads when the bake's 368 K is truly held. At 3314 and 0.75 the frozen tree stands between the two and ten holds do not separate it from either. **The road from the coolant to the knock is the charge's heating in the manifold and ports** (`sim/intake/intake.fm`: the walls stand at the coolant's temperature, a rise of about 0.25 of the difference). With the intake alone given 368 K and the
heat model left to ripple, tf5 reads 0.470 at 2543 rpm, the frozen tree's figure (p 0.67) and not tf5's (p 0.001). So any change to the coolant's model reaches a baked table through the intake air, by a few hundredths of a kelvin. *Not known:* why a sawtooth that small lowers the knock's mean.

**6. Does this engine truly run cooler?** Yes, with nobody holding it (dyno, 3314 rpm, after 200 s): 366.9 K for 372.1 at 0.25 pedal, 368.0 for 375.8 at full. The bake never sees that: it holds 368 K on both. In this model the "coolant" of an air-cooled engine is its head and case: there is no separate path for fins.

**For the owner's table:** that row is the bake's own coin, 0 or 2.6 degrees on a cell with half a degree of knock; the torque at stake is that of 2.6 degrees of spark there, not measured. **For the bake's owner (C):** the step at 0.5 degrees, met by a one-second mean, can flip any cell that sits on it, on any change under `sim/`. A limit that
starts from 0 at the threshold, or a longer mean near it, would end that; not tried.

## 11. The oil has no heat of its own at power (P's question from FP's drive, 30 Dec; sources and a direction, no patch)

**CORRECTED the same day by a petrol engine (below): "too slow at a light load already" held for one diesel and does not hold in general.** On a petrol car in town our 240 s is right to 2 K. What stands is high power.

**The question:** the flat-plane 4.5, five minutes flat out with `heat-coolant`: oil 354 K and still climbing, 4.2 % under the curve (P). `heat.fm` has the oil follow the coolant + 10 K, 240 s behind, whatever the power. No heat of its own reaches it. `heat-coolant` does not touch that line; before it the oil only looked quicker because it chased a coolant that was too hot.

**What two measured warm-ups say** (both opened and read, the figures taken off the plots by eye, to 1 K or so):

| source | engine | measured |
|---|---|---|
| Torregrosa et al., *Heat Transfer Engineering* 32(10), 2011, figure 17 (author's version, riunet 10251/76645) | a car's diesel, 50 N m at 1500 rpm | the oil only 5 to 9 K under the coolant all the way: at 205 s 51.5 and 58.5 C, at 395 s 74 and 82.5 |
| Minovski, licentiate thesis, Chalmers 2015, figures 4.14 and 4.15 | a truck's diesel, a drive cycle | the sump ends at some 115 C with the radiator's inlet at 82: **33 K over it, not 10** |

**Our law on Torregrosa's own coolant curve:** 42 C at 205 s and 64 at 395: **10 K too cold at a light load already.** The curve is met (1.6 K rms) by some 125 s with the + 10, as well by 210 s with + 20, so it does not settle the pair.

**Why there should be heat of its own:** the same paper: of the piston's heat part goes by the rings to the coolant, "most of it, though, is transferred to the oil" (an engine with a cooling jet and a gallery). Its fitted conductance from piston to oil grows with the piston's speed to the 0.69.

**The direction, for the lead's word:** the oil as a mass of its own: a share of the friction and of the piston's heat in, a conductance to the coolant out. It then warms faster at power and stands further over the coolant there, and does neither at idle.

**Not found, so no figure proposed:** the friction's share the oil keeps; the oil's heat at full load; a petrol engine's warm-up at high load; the oil's mass by engine size. Tried and not open to a program, so not read: Nottingham's theses (Roberts, Zammit), DieselNet's full article, two copies on core.ac.uk.

**What it would touch:** a car's first minutes (friction, by the oil's thickness). The curves and the bakes hold the oil at 378 K: its lag cannot move them, but if the oil should stand hotter than that at full power, the hold itself is the question, and that would.

**The size, if the hold should move** (P, 30 Dec 09:47, measured on the flat-plane 4.5 at 7878 rpm, full pedal): fmep 2.387 bar with the oil held at 378 K, 2.305 at 389, 2.102 at 430 (coolant and walls raised with it). So a hotter hold in `Warm.h` moves every baked cell's torque, the cam's best advance and the knock's spark: a values bake of its own, in the window it lands in. The lag alone moves no bake.

### Petrol engines, found and read 30 Dec (the lead's reading card, 10:14)

**(a) A light load, measured: our law is right there.** Li, Andrews, Zhu et al., Leeds, SAE 2005-01-3896 (eprints.whiterose.ac.uk 2041, open; figures 6 and 7, read off the plots to 2 K): a 1.8 petrol Ford Orion on a town circuit, water and oil logged, two oil probes.

| | water, C, at 100 / 200 / 300 / 400 s | oil at the top of the sump | our law on that water |
|---|---|---|---|
| summer | 45 / 71 / 85 / 85 | 31 / 44 / 57 / 70 | 29 / 43 / 58 / 71: **1.6 K rms over 700 s** |
| winter | 31 / 56 / 62 / 78 | 24 / 42 / 48 / 59 | 13 / 27 / 41 / 55: 6.7 K rms, ours the colder early |

- The bottom of the sump, which the pump draws, runs 10 to 30 K colder still for the first five minutes. Against it our oil is 7 K (summer) to 11 K (winter) too WARM.
- So at light load the two engines disagree: Torregrosa's diesel wants some 125 s, the Ford 250 at the top of its sump and 330 to 390 at the bottom. **240 s stays inside what is measured. No change is asked for there.**

**(b) High power: the steady gap, not the lag.** A V8 petrol engine's oil model held against its dynamometer data, by a summary (Bob is the Oil Guy, copied at gomog.com/allmorgan/sumptemps.html): **the sump 18 to 20 K over the coolant at 2000 rpm, some 50 K over it at 4000 rpm full throttle.** Where the oil's heat comes from:

| | 2000 rpm | 4000 rpm |
|---|---|---|
| the piston's underside | 76 % | 72 % |
| main and big-end bearings | 13 % | 19 % |
| the pump | 8 % | not given |
| head, cam bearings | 3 % | not given |

**A second hand's words, not the paper's:** it is likely SAE 2001-01-1073 (a V8 spark-ignited engine's lubrication model); its page refused a program, so I have not checked one figure against it. Ours is + 10 K at every speed and load.

**What the card now has:** at light load, leave the 240 s and the + 10 to 20. At power, a gap that grows with the piston's heat, to some + 50 K at 4000 rpm full load on a V8, three quarters of it from the pistons.
**Still not found:** a petrol engine's oil against TIME at high load; the first paper itself; the oil's mass by engine. So the target is sourced (second hand), its speed is not.
**And it meets the hold:** + 50 K over a 368 K coolant is 418 K, for `Warm.h`'s 378. By P's figures (2.387 bar at 378, 2.305 at 389) that moves every full-load cell. Engines with an oil cooler sit lower; none of ours says whether it has one.

## 12. N4's and VER-E's "420 K at full pedal": this card's own fault, still on `main`, mended by leg 8 (30 Dec 19:52 UTC)

N4 (`n4.md` 23) and VER-E found on `main` what section 2 reproduced on 24 Dec. `heat-coolant` mends it; it is leg 8 of the tables' window and has not landed. The lead's four questions:

**1. On the window's change: gone.** `main`'s simulator (b8aa4a4a) against the same with leg 8 alone, in scratch. The dyno, full pedal 100 s from the application's warm start, the build's own air; the torque is the mean of the last 20 s. One run each. The probe has no seed and changes nothing but the heat, where held.

| build, rpm | `main`, free | leg 8, free | `main`, held at 368 K |
|---|---|---|---|
| boxer turbo four, 4000 | 420 K, 388 N m | **367.8 K, 405** | 404 |
| turbo five, 3000 | 420, 414 | **366.8, 434** | 433 |
| hot vee, 3000 | 420, 690 | **367.0, 739** | 732 |
| V6 pickup, 5000 | 420, 538 | **369.8, 565** | 565 |
| `first`, 5000 | 420, 320 | **369.0, 334** | 334 |
| flat-plane 4.5, no turbo, 6000 | 420, 448 | **369.5, 469** | 470 |
| four-cam V8, no turbo, 6000 | 420, 462 | **371.0, 480** | 475 (wanders 475 to 479) |
| big block, no turbo, 4500 | 420, 504 | **370.2, 529** | 530 |
| economy 1.5, no turbo, 5000 | 398, 138 | **370.8, 142** | 142 |
| `default` (the reference's walls), 5000 | 420, 436 | 420, 436: the same | 443 |

The boxer's and the five's rows on `main` are N4's figures again (388 for 405, 412 for 434): a second hand on both. The hot vee has wandering windows (727 to 739), so its 739 against 732 is no gain.

**2. What a real one rejects.** Sections 3, 4 and 7, read then, not from memory: 0.55 to 0.9 of the brake power at full throttle without a turbo, 0.33 to 0.45 on a 1.5 L turbocharged direct-injection engine. `main` puts in 1.16 to 1.49 of it: about double. Leg 8 puts in 0.52 to 0.68, from the engine's own walls and ports. Its radiator is sized for 0.6 of the rated power over 58 K at 20 m/s; `main`'s goes by displacement alone.

**3. Unblown engines do it too:** the table's last five rows: four at the ceiling on `main`, the 1.5 at 398 K.

**4. The mend is filed and read (VER: GO).** What it moves: every sustained full-load figure played free. **"The bake holds the heat, so no cell" is NOT right:** section 8 measured that knock and cam cells move, though no further than the bake's own answer to nothing. That is why it rides with the values bake.

**What stays after the window:** the builds on the reference's walls (231 of the 306 files, `default` among them) keep the original's coolant to the bit, for the null test, and run to 420 K at full load. On `default` at 5000 rpm it costs 1.4 % of the torque. To mend those would leave the owner's original, so it is the owner's word, not a card.

### 12b. On the road (the lead's rows of 19:34 and 19:42, VER-E's and N4's cars; run 30 Dec, by 19:59 UTC)

Full pedal from rest through the gears for 60 s, a manual shifted at 0.9 of its redline, the road's wind on, warm start, heat free. One run each; the same two simulators.

| car | `main` | leg 8, the most in 60 s | speed at 60 s: `main` / leg 8 / held |
|---|---|---|---|
| boxer turbo four | 420 K at 10.8 s, and stays | **370.0 K** | 265 / 270 / 271 km/h |
| turbo five | 420 K at 8.4 s | **370.2** | 211 all three (on its limiter) |
| flat-plane 4.5, no turbo | 420 K at 8.7 s | **371.3** | 325 / 329 / 330 |
| 2.0 diesel | 412 K at the most | **372.6** | 220 all three |

- **The boxer's fall from 398 N m to 332 (VER-E's drive) is mostly the engine's own curve, not the heat.** At 5500 to 6500 rpm it makes 331 to 335 N m on `main`, 343 to 346 with leg 8, 343 to 347 held. The heat is some 12 N m of it.
- **N4's six other dyno points, with leg 8:** 366 to 372 K, for 387 to 420 on `main`; the torque within 0.5 % of the held engine's, but the boxer at 3000, still climbing after 100 s in both (305 against 301).
- **The road's air.** VER-E reads it right on `main`: the fan already gives the full 1, so the wind adds nothing. Leg 8 has a standing fan at 0.53 and the road up to 1 from 20 m/s. It still stops at 1 there, where a real car's flow goes on growing; no car above needs more, so I propose no second mend.

### 12c. The builds on the reference's walls, for the owner's word (30 Dec)

**(a) Which a person opens: 90 of the 231 files.** The other 141: 108 parts (a part runs on whatever engine it is put on) and the 33 of `combo`, test fixtures the library never shows.

| of the 90 | full pedal 60 s on the dyno, at 0.85 of the redline, `main`, warm start, one run each |
|---|---|
| **60 at the 420 K ceiling** | the Default, `v10`, `boost`'s three, seven of `cams`' ten, `cars`' three, `exhausts`' eight, the adventure twin, the superbike and the 600, and 34 of `engines`' 51 |
| 19 between 388 and 419 K | the V8 and its four `listeners` builds (407), two cams, two bikes, 10 of `engines` |
| 11 under 385 K | both diesels, the cruiser and its V-twin, one single, the five two-strokes, and the compression brake's cam, which does not run at all (leg 10 takes it out) |

NOT among them, so mended by leg 8: all 31 archetypes, `first`, the two trucks, the mechanical, tuned and V8 diesels.

**(b) A mend that keeps the null test: one new choice in the Spec, "Cooling: Reference / Physical".** Leg 8's coolant already sits behind one gate, today tied to the wall heat. The Spec's default stays Reference, so the original's coolant is there to the bit; the null cases, which open these same files, set it back to Reference; the 90 files say Physical.
**Tried in scratch** (leg 8 with its gate always open, one line; ten of the 90, 100 s): every one stands at 365 to 373 K, its torque within 0.5 % of the engine held at 368 K. No ceiling, no new law.

| at 0.85 of the redline | `main`, free, 60 s | gate open, 60 s | held, 60 s |
|---|---|---|---|
| Default | 420 K, 387 N m | 369, 391 | 392 |
| V8 | 407, 586 | 366, 592 | 591 |
| V10 | 420, 446 | 366, 449 | 449 |
| turbo four | 420, 264 | 373, 266 | 266 |
| roots V8 | 420, 630 | 372, 629 | 629 |

**What it costs:**
- As played, the Default and the rest are no longer the owner's original to the bit: up to some 1.3 % more torque after half a minute flat out, a true gauge, and a cold idle that settles later (as leg 8's own price).
- One field in the Spec, 90 files, and every test that opens one of them by name read again: not counted. None of the 90 carries a baked table (searched), so no values bake for them.
- The null test then proves the simulator can still be the original, no longer that the shipped files are.

## 13. The roadster's thump at 1760 (G's finding, the lead's question): the engine stands elsewhere in its cycle, and that is all (31 Dec, 05:12 UTC)

**The question:** the muffler's length typed at 4 s of idle thumps 3.6 times as hard after the window, and 0.28 of the rise in its share came with `heat-coolant`. Expected?

**Yes, and G's reading is right; measured.** The same row by a probe of its own, `sim` before and after 1332a0d4, content at 1d41b0ad; it gives G's two figures to every digit (0.00159146 and 0.00504422). One run each, 38 starts 160 samples apart, over one cycle:

| | before | after |
|---|---|---|
| the crank when the write lands, starter held 1760 samples on | 206 degrees | 270 degrees |
| the same, at each of the 38 starts | | **62 to 66 degrees later, every one** |
| the thump there, of the idle's own | 0.12 | 0.40 |
| **the worst of the 38** | **0.398** (at 117 degrees) | **0.404** (at 247 degrees) |
| the mean of the 38 | 0.235 | 0.242 |
| the idle | 1109 to 1124 rpm | 1114 to 1129 rpm |

- Laid over each other by the START, the two curves are 0.165 apart (rms). Laid over by the CRANK's angle, 0.044. The old engine's curve read at 270 degrees is 0.36.
- **Why so far:** a different heat turns the engine a little differently over the 4 s from the key. 64 degrees is 0.18 of a turn in some 70.
- **So a moment fixed in samples does not hold a place in the cycle:** any patch that touches the heat, the friction or the idle moves every such row, up or down. The row's worst over the cycle is the figure to hold.
- *Not run:* the walls' own step (82d6b6de, G: 0.40 to 0.45 at 1760) and the bake's; the other rows and engines; the starts between these.

## 14. The cooling for the 90 on the reference's walls: a proposal (the lead, 09:51: the owner has taken the recommendation; 31 Dec, 09:53 UTC)

**The recommendation:** the 90 builds of 12c, the Default among them, get the corrected cooling as shipped, the original behind a switch. Nothing lands before the owner has the sound's figures, if the Default's sound moves by more than its own scatter.

**Prediction, before the run** (the 90, warm start: idle a minute, floored at 0.85 of the redline 40 s, idle again; today, corrected, and today at another moment for the scale):
- idle after the warm start: the same within the engine's own scatter on nearly all; today's coolant sits at its thermostat there too;
- floored: the torque up 0 to 1.5 %, the level within 0.2 dB, no octave by more than 0.5;
- idle just after the pull: the largest step: today's coolant is still over 400 K, its fast idle and friction the same (both are done by 363 K), so under 0.3 dB;
- the Default: not to be told from itself by ear in any of the three.

### 14a. Measured (31 Dec, 10:52 UTC): THE DEFAULT's SOUND DOES NOT MOVE by more than its own scatter

A scratch simulator, form A's with the corrected cooling on for every engine (one line), against the same without it. The library's builds on the reference's walls are **89 now** (the compression brake's cam has left). Warm start, as the application starts. One run each, and one more of today's at another moment for the scale. The left channel at each build's own camera.

| | corrected less today | today at another moment, less today |
|---|---|---|
| idle, warm, dB(A): middle; 90 %; | 0.02; 0.11 | 0.02; 0.11 |
| floored at 0.85 of the redline, after 40 s | 0.04; 0.14; most 0.21 | 0.02; 0.08; most 0.18 |
| idle, 30 s after that | 0.04; 0.19 | 0.02; 0.09 |
| the octave that moves most: middle, idle; floored; after | 0.35; 0.49; 0.43 | 0.33; 0.48; 0.30 |
| torque after 40 s | **+0.8 % in the middle, -0.2 to +7.0** | 0.0; -0.3 to +0.3 |
| the coolant: idle; floored; after, middle, K | 372; **369 (all of them 365 to 373)** | 364; **420 (363 to 420)**; 364 |

- **THE DEFAULT:** idle 0.0 dB(A), no octave over 0.4; floored 0.0, one octave -1.6 dB (at 31 Hz, some 30 dB under the loudest); idle after -0.1. 700 rpm in each. 387.4 to 390.8 N m (+0.9 %). Its own other moment is as far off, but for that one octave (0.3).
- **The V8 and the V10:** 0.1 dB(A) or less in all three; +0.8 % each.
- **Torque, the largest: the bikes. The triple +7.0 %, the 600 +6.3, the superbike +6.2, five more +6.0 to +6.4:** all stood at the false 420 K.
- **Sound, the largest:** `engines/two-stroke-road-twin` +1.4 dB(A) idling after the pull (its own scatter 0.0). `cams/hot-street`, `cams/race`, the three- and four-rotor wander as far by themselves; the rotors stop at idle in the script, today and corrected.

**FROM COLD IT IS ANOTHER WARM-UP, AND THERE THE SOUND DOES MOVE.** 300 K, idling, to 353 K:

| | today | corrected | the idle on the way, 60 s after the start |
|---|---|---|---|
| Default | 221 s | 416 s | 750 to 816 rpm |
| roots V8 | 221 | 398 | 789 to 805 |
| superbike | 148 | 341 | 1318 to 1455 |
| V8 (`v8.json`) | 166 | **799** | 1306 to 1540 |
| V10 | 186 | **815** | 1231 to 1460 |

The fast idle lasts as long as the engine is cold, so it is up to 230 rpm higher for minutes. **The application starts engines warm unless a person asks for cold:** who never does, never meets this. (The large diesel does not start from cold in this script, either way.)
- **The fan:** the electric fan comes on now, some 3 to 4 % of the time at a long warm idle of the Default, the roots V8 and the superbike, off at 373 K; today never, for the coolant never passes 364. Whether it is heard under these builds' voices: not run.

**The prediction:** the torque's middle met, its top MISSED (the bikes); the level met; no octave over 0.5: MISSED at the edge (the middle 0.49, their own scatter as large); the Default not to be told by ear: met by the figures, warm.

### 14b. The proposal (nothing written in `sim/`)

1. **The switch: `engine.cooling`, "Cooling", "Reference" or "Physical",** on ENGINE beside "Wall heat", whose words it uses ("Cylinder heat", its group). Its help: "Reference: the original's coolant, which climbs to 147 C under a long full pedal. Physical: the coolant takes the engine's own heat and a radiator of its power holds it." With Woschni's walls the cooling is physical whatever it says, as today: greyed there, and said.
2. **THE SPEC's DEFAULT STAYS "Reference"; the 89 files say "Physical".** So:
   - at Reference the engine is today's to the bit: one integer in one gate (`engine.fm:1666`). The census is to show it;
   - **a build a person has saved stays as it was:** its file does not have the field, so it keeps the original until they switch it. A new build starts from `default.json`, corrected;
   - the null's cases compare with `sim/ref` through these same files: one line in their loader sets the field back. `sim/ref/` and the goldens untouched.
3. **Which tests open one of the 89 by name** is not counted: 74 test files name a build of these folders or could. A case that holds the reference model goes to "Reference", its figures untouched; one that asks what a person meets keeps the file as it is and is named with what moves. That list comes with the file, and no golden is made again without the lead's word.
4. **Tables:** none of the 89 has one. A new field moves the program's hash, so every table's key goes stale: it wants to ride a window with P's bake.
5. **The label:** the owner said "keep the familiar sound and correct the label". Warm, that is what this does: the gauge and the long pull are put right, the sound stays.

**FOR THE OWNER BEFORE IT IS WRITTEN: ONE POINT.** From cold, a slower warm-up and a longer fast idle, on the V8 and V10 some 13 minutes for 3. It is what the 31 archetypes do already. *My recommendation: take it, as part of "corrected".*

### 14c. Peak torque and power, by build (31 Dec, 11:25 UTC)

Warm start, 40 s floored at 0.85 of the redline, then twelve speeds from 0.97 down to 0.37 of it, 2.5 s to settle and 1.5 s read. One run each, on the file's own switch. A hot engine's figures: in a first pull from an idle there is no such difference.

- **NOTHING MOVES BY A TENTH.** Peak power +0.8 % in the middle, peak torque +1.9 %.
- **THE MOTORCYCLES GAIN, AND MORE THAN THE EIGHT I NAMED at one speed: thirteen by +4.7 to +6.5 % of power,** the screamer V4 the most (87 to 92 kW), then the 600, the triple, the crossplane four, the superbike (74 to 78). Six more by 1.4 to 3.2 %. All stood at the false 420 K.
- The largest loss 1.5 %, `engines/ref-00-single`, whose coolant barely differs: within what one run reads.

| build | torque today, N m at rpm | corrected | | power today, kW at rpm | corrected | |
|---|---|---|---|---|---|---|
| `bike-adventure-twin` | 96 at 3780 | 99 at 3780 | +3.1 % | 70 at 8730 | 74 at 8730 | +5.1 % |
| `bike-cruiser` | 147 at 2613 | 149 at 2613 | +1.4 % | 64 at 5335 | 65 at 5335 | +1.4 % |
| `bike-naked-twin` | 53 at 3650 | 54 at 6950 | +3.4 % | 42 at 9700 | 44 at 9700 | +5.5 % |
| `bike-small-single` | 28 at 4410 | 28 at 4410 | +1.4 % | 23 at 10185 | 23 at 10185 | +3.1 % |
| `bike-superbike` | 70 at 8960 | 74 at 8960 | +5.4 % | 74 at 12040 | 78 at 12040 | +6.3 % |
| `bike-supersport-600` | 42 at 12000 | 44 at 12000 | +6.2 % | 60 at 15520 | 64 at 15520 | +6.4 % |
| `boost/roots-v8` | 714 at 3445 | 715 at 3445 | +0.1 % | 389 at 6305 | 389 at 6305 | -0.0 % |
| `boost/turbo-four` | 307 at 4480 | 310 at 4480 | +0.9 % | 176 at 6790 | 177 at 6790 | +0.1 % |
| `boost/twin-turbo-v8` | 816 at 2730 | 828 at 2730 | +1.5 % | 385 at 6305 | 384 at 6305 | -0.1 % |
| `cams/continuous-lift` | 504 at 3088 | 514 at 3088 | +2.0 % | 297 at 6305 | 299 at 6305 | +0.6 % |
| `cams/cylinder-deactivation` | 482 at 3088 | 494 at 2372 | +2.4 % | 228 at 5232 | 231 at 5232 | +1.2 % |
| `cams/dohc-vvt` | 501 at 3088 | 510 at 3088 | +2.0 % | 297 at 6305 | 298 at 6305 | +0.5 % |
| `cams/early-intake-closing` | 460 at 2372 | 465 at 2372 | +1.2 % | 173 at 4875 | 174 at 4875 | +0.5 % |
| `cams/hot-street` | 459 at 4160 | 467 at 4160 | +1.7 % | 240 at 6305 | 242 at 6305 | +0.6 % |
| `cams/late-intake-closing` | 330 at 4875 | 336 at 4875 | +1.9 % | 192 at 6305 | 194 at 6305 | +0.8 % |
| `cams/race` | 423 at 4160 | 431 at 4160 | +1.9 % | 247 at 6305 | 248 at 6305 | +0.4 % |
| `cams/stock-v8` | 481 at 3088 | 490 at 3445 | +1.9 % | 224 at 5232 | 226 at 5232 | +1.2 % |
| `cams/two-stage` | 494 at 3445 | 504 at 3445 | +2.1 % | 274 at 6305 | 276 at 6305 | +0.6 % |
| `cars/awd-turbo-six` | 480 at 3445 | 489 at 3445 | +1.9 % | 235 at 6305 | 238 at 5232 | +1.2 % |
| `cars/light-fwd-four` | 480 at 3445 | 489 at 3445 | +1.9 % | 235 at 6305 | 238 at 5232 | +1.2 % |
| `cars/rwd-v8-coupe` | 480 at 3445 | 489 at 3445 | +1.9 % | 235 at 6305 | 238 at 5232 | +1.2 % |
| `default` | 480 at 3445 | 489 at 3445 | +1.9 % | 235 at 6305 | 238 at 5232 | +1.2 % |
| `diesel-marine-v12` | 3677 at 1106 | 3678 at 1106 | +0.0 % | 649 at 1729 | 649 at 1729 | -0.0 % |
| `engines/bike-boxer-twin` | 96 at 3780 | 99 at 3780 | +3.1 % | 72 at 8730 | 75 at 8730 | +4.7 % |
| `engines/bike-i4-600` | 43 at 12000 | 46 at 12000 | +6.0 % | 61 at 15520 | 65 at 15520 | +6.2 % |
| `engines/bike-i4-crossplane` | 67 at 5880 | 71 at 5880 | +5.7 % | 73 at 12810 | 78 at 12810 | +6.3 % |
| `engines/bike-i4-screamer` | 66 at 6887 | 70 at 6090 | +6.3 % | 77 at 13267 | 82 at 13267 | +6.2 % |
| `engines/bike-single` | 27 at 4410 | 27 at 4410 | +0.7 % | 22 at 10185 | 23 at 10185 | +3.2 % |
| `engines/bike-triple` | 56 at 6175 | 59 at 6175 | +5.7 % | 60 at 12610 | 64 at 12610 | +6.4 % |
| `engines/bike-twin-180` | 52 at 3832 | 54 at 5565 | +3.3 % | 42 at 9607 | 44 at 9607 | +5.5 % |
| `engines/bike-twin-270` | 52 at 3650 | 53 at 6950 | +3.1 % | 41 at 9700 | 43 at 9700 | +5.7 % |
| `engines/bike-twin-360` | 47 at 3360 | 48 at 3360 | +0.6 % | 33 at 7760 | 33 at 7760 | +2.1 % |
| `engines/bike-v4-bigbang` | 82 at 9035 | 84 at 9035 | +2.9 % | 91 at 12610 | 93 at 12610 | +2.6 % |
| `engines/bike-v4-screamer` | 72 at 6887 | 75 at 6887 | +4.9 % | 87 at 14065 | 92 at 14065 | +6.5 % |
| `engines/bike-vtwin-45` | 147 at 2613 | 148 at 2613 | +1.1 % | 64 at 5335 | 65 at 5335 | +1.7 % |
| `engines/bike-vtwin-90` | 82 at 4015 | 85 at 4015 | +4.0 % | 66 at 9460 | 70 at 9460 | +5.9 % |
| `engines/inline-8` | 468 at 3243 | 477 at 2818 | +2.0 % | 230 at 6215 | 231 at 6215 | +0.8 % |
| `engines/ref-00-single` | 346 at 2367 | 346 at 2367 | -0.2 % | 102 at 3258 | 100 at 3258 | -1.5 % |
| `engines/ref-01-twin-360` | 462 at 2310 | 464 at 2310 | +0.5 % | 153 at 3915 | 153 at 3648 | +0.0 % |
| `engines/ref-02-twin-270` | 458 at 2310 | 460 at 2310 | +0.5 % | 154 at 3648 | 155 at 3915 | +0.6 % |
| `engines/ref-03-vtwin-45` | 466 at 2310 | 471 at 2310 | +1.1 % | 154 at 3915 | 154 at 3648 | +0.7 % |
| `engines/ref-04-inline-3` | 492 at 2645 | 498 at 2338 | +1.3 % | 182 at 4176 | 184 at 4176 | +1.2 % |
| `engines/ref-05-inline-4` | 484 at 2237 | 492 at 2574 | +1.5 % | 199 at 4933 | 200 at 4933 | +0.5 % |
| `engines/ref-06-flat-4` | 487 at 2574 | 496 at 2574 | +2.0 % | 200 at 4933 | 201 at 4933 | +0.6 % |
| `engines/ref-07-xplane-i4` | 472 at 2237 | 482 at 2237 | +1.9 % | 197 at 4596 | 199 at 4596 | +1.0 % |
| `engines/ref-08-inline-5` | 480 at 2772 | 488 at 3135 | +1.6 % | 213 at 4951 | 214 at 4951 | +0.7 % |
| `engines/ref-09-v6-60` | 489 at 2560 | 498 at 2560 | +1.7 % | 224 at 5647 | 226 at 5647 | +0.9 % |
| `engines/ref-10-inline-6` | 477 at 2560 | 486 at 2560 | +1.8 % | 223 at 5647 | 225 at 5647 | +0.9 % |
| `engines/ref-11-flat-6` | 488 at 3332 | 499 at 2560 | +2.2 % | 224 at 5647 | 226 at 5261 | +0.6 % |
| `engines/ref-12-v8-cross` | 480 at 4092 | 489 at 4092 | +1.9 % | 239 at 6215 | 241 at 6215 | +0.8 % |
| `engines/ref-13-v8-flat` | 486 at 4092 | 493 at 4092 | +1.5 % | 243 at 6215 | 245 at 6215 | +0.8 % |
| `engines/ref-14-v10-72` | 484 at 3950 | 494 at 3950 | +2.0 % | 257 at 6238 | 260 at 6238 | +1.1 % |
| `engines/ref-15-v12-60` | 475 at 3712 | 485 at 3712 | +2.1 % | 269 at 6628 | 270 at 6628 | +0.4 % |
| `engines/ref-16-rotary-2` | 1468 at 8730 | 1481 at 8730 | +0.9 % | 1342 at 8730 | 1354 at 8730 | +0.9 % |
| `engines/rotary-3` | 1805 at 6305 | 1818 at 6305 | +0.7 % | 1192 at 6305 | 1200 at 6305 | +0.7 % |
| `engines/rotary-4` | 2415 at 3445 | 2469 at 3445 | +2.2 % | 1475 at 6305 | 1486 at 6305 | +0.8 % |
| `engines/triple-tplane` | 491 at 2645 | 497 at 2338 | +1.2 % | 184 at 4176 | 185 at 4176 | +0.8 % |
| `engines/twin-180` | 483 at 2578 | 487 at 2310 | +0.9 % | 158 at 3915 | 158 at 3915 | -0.1 % |
| `engines/two-stroke-kart` | 7 at 6388 | 7 at 6388 | +0.0 % | 10 at 14088 | 10 at 14088 | +0.0 % |
| `engines/two-stroke-mx125` | 11 at 10062 | 11 at 10062 | +0.0 % | 12 at 10750 | 12 at 10750 | +0.0 % |
| `engines/two-stroke-road-twin` | 21 at 8600 | 21 at 8600 | -0.5 % | 20 at 9150 | 20 at 9150 | +0.0 % |
| `engines/two-stroke-triple` | 40 at 6880 | 40 at 6880 | -0.2 % | 30 at 7760 | 30 at 7760 | +0.0 % |
| `engines/two-stroke-utility` | 3 at 3650 | 3 at 3650 | +0.0 % | 2 at 9700 | 2 at 9700 | +0.0 % |
| `engines/v10-90` | 485 at 3950 | 495 at 3950 | +2.1 % | 258 at 6238 | 260 at 6238 | +0.8 % |
| `engines/v16-45` | 478 at 3550 | 491 at 3550 | +2.7 % | 296 at 8365 | 298 at 8365 | +0.5 % |
| `engines/v4-65` | 489 at 2574 | 496 at 2574 | +1.5 % | 198 at 4596 | 200 at 4596 | +0.7 % |
| `engines/v4-90` | 486 at 2911 | 495 at 2574 | +1.9 % | 198 at 4933 | 200 at 4259 | +0.7 % |
| `engines/v6-90-common` | 490 at 2560 | 500 at 2560 | +2.0 % | 224 at 5261 | 226 at 5261 | +1.0 % |
| `engines/v6-90-split` | 491 at 2560 | 499 at 2560 | +1.6 % | 225 at 5647 | 228 at 5647 | +1.1 % |
| `engines/vr6` | 484 at 2560 | 492 at 2560 | +1.6 % | 221 at 5647 | 223 at 5647 | +0.6 % |
| `engines/vtwin-60` | 496 at 2310 | 498 at 2310 | +0.4 % | 157 at 3648 | 158 at 3648 | +0.7 % |
| `engines/vtwin-90` | 491 at 2043 | 496 at 2310 | +0.9 % | 157 at 3915 | 158 at 3915 | +0.3 % |
| `engines/w12` | 478 at 3712 | 488 at 3712 | +2.2 % | 270 at 6628 | 272 at 6628 | +0.6 % |
| `engines/w16` | 478 at 3550 | 491 at 3550 | +2.7 % | 296 at 8365 | 298 at 8365 | +0.6 % |
| `exhausts/dual-x-resonated-valved` | 485 at 3445 | 493 at 3445 | +1.7 % | 239 at 6305 | 242 at 5232 | +1.0 % |
| `exhausts/four-4-2-1` | 476 at 2372 | 487 at 2372 | +2.4 % | 233 at 5232 | 236 at 5232 | +1.1 % |
| `exhausts/glasspack-straight-through` | 489 at 3445 | 498 at 3445 | +1.8 % | 244 at 6305 | 245 at 5232 | +0.7 % |
| `exhausts/log-manifold` | 482 at 3445 | 491 at 3445 | +1.9 % | 237 at 6305 | 238 at 5232 | +0.5 % |
| `exhausts/reference-topology` | 481 at 3445 | 490 at 3445 | +2.0 % | 236 at 6305 | 238 at 5232 | +1.0 % |
| `exhausts/straight-pipes` | 490 at 3445 | 499 at 3445 | +1.8 % | 249 at 6305 | 251 at 6305 | +0.8 % |
| `exhausts/v8-180-degree` | 485 at 3445 | 494 at 3445 | +1.9 % | 238 at 5232 | 241 at 5232 | +1.3 % |
| `exhausts/zoomies` | 490 at 3088 | 501 at 3088 | +2.2 % | 246 at 5232 | 249 at 5232 | +1.2 % |
| `large-diesel` | 2165 at 1622 | 2157 at 1622 | -0.4 % | 521 at 2319 | 521 at 2319 | +0.1 % |
| `listeners/v8-driver` | 672 at 4160 | 681 at 4160 | +1.2 % | 342 at 5947 | 345 at 5947 | +0.9 % |
| `listeners/v8-tailpipe` | 672 at 4160 | 681 at 4160 | +1.2 % | 342 at 5947 | 345 at 5947 | +0.9 % |
| `listeners/v8-trackside` | 672 at 4160 | 681 at 4160 | +1.2 % | 342 at 5947 | 345 at 5947 | +0.9 % |
| `listeners/v8-tunnel-chase` | 672 at 4160 | 681 at 4160 | +1.2 % | 342 at 5947 | 345 at 5947 | +0.9 % |
| `v10` | 669 at 4505 | 682 at 4505 | +2.0 % | 363 at 6375 | 368 at 6375 | +1.2 % |
| `v8` | 672 at 4160 | 681 at 4160 | +1.2 % | 342 at 5947 | 345 at 5947 | +0.9 % |

### 14d. The file: FILED, `heat-cooling-field.patch`

Written as 14b has it, over `makeLive`'s. So far: the null's free revs with these files at "Reference": no difference at all; the coolant of the Default and the superbike 369 and 370 K where the original's is 420; a file without the field "Reference". Under Woschni's walls or the physical burn the row leaves the page and the search says why. 89 files: one line in 67, a section of one line in 22; `default.json`'s note put right. The whole tier runs next.

**The first whole tier (tree 201784e7): 1098 passed, 8 failed, 0 skipped of 1106 (31 Dec, 15:17 UTC).** Two are the stale keys (`host.sim.bakes`, `ui.build`: the same lines as without the file). Five are mine, mended: the three car-only files carried an engine's section (`vehicle.cars.files` and the garage's library: they no longer do, **so 86 files, 19 of them with a section of one line** (cams, exhausts, boosts)); `docs/parameters.md` made again; 70 fields for 69 on a two-stroke's page; "every field of the default build at its default", but this one. The eighth is a coin of the idle's cases, H2's row: `engines/bike-v4-screamer` with the air conditioner on.

**The coin counted: does the cooling stop engines under the air conditioner? No.** 24 moments of the screamer: dead 2 before, 1 with it. The builds the file changes, two moments each: the same 24 builds stop in both, 49 of 178 before and 47 with it (the screamer once, before). They are the small bikes, the two-strokes, the rotaries, the V16 and the W16: engines that never carried one. Told to H2.

**FILED (31 Dec, 16:13 UTC): `patches/heat-cooling-field.patch`,** sha256 `1d00a3c620fa0e0dab9fa5be8e9f93c060c5d95afcf1ec8a5f7d8414f5f65286`, tree d7c17187, over `heat-one-road-v2`. Reader: VER-S. It lands with a bake: a new field moves the program's hash and every table's key.
- **The whole default tier on that tree: 1103 passed, 3 failed, 0 skipped of 1106:** the two stale keys, and H2's coin (the screamer under the air conditioner). A second tier before it had one more red, my own case naming a car-only file. **No nights run on it.**
- **At "Reference" nothing changes: 89 of 89 builds the same sound to the bit** (the 86, and the three car-only files), 7 s from the key to the floor, against the simulator and the files without it.
- **What a person meets, from 14a and 14c:** the Default's sound where it was, warm; coolant 365 to 373 K under a long full pedal for 420; peak power 0.8 % up in the middle, none by 10 %; **a cold engine warms up two to five times slower** (the Default 416 s for 221, the V8 799 for 166).

## WHERE HEAT STANDS: PAUSED by the owner's word (1 Jan, 12:04 UTC)

**Filed, all pushed, each with its sum on its page and in the patches' README:**
- Window (B): `heat-switch-keeps-v2` 94c04a54, `heat-open-duck-v2` 60d38334, `heat-angle-glide-v2` 35c418d3, `heat-duck-stopped` e8a40b6a (GO: VER-S, VER-G, VER3; the glide's v2 VER3, VER-G).
- Window (C), in this order: `heat-same-engine-v4` a503baca, `heat-spread-in-place` 3ea0cc4d, `heat-predict-start` 9ca729a7, `heat-one-road-v4` ec21f979 (GO: VER-S on each), `heat-build-whole` 5b10d997 (not read yet: VER-S, VER3, VER-G, A, C).

**Running at the pause, let run to their end because a filed file needs them:** the flips' and the openings' nights on `heat-build-whole`'s tree d5a89a41, begun 12:00. The drags' is in: green. Their line goes on `heat-build-whole.md`, 5.

**Next, on the lead's word:** the sizes of rotaries and two-strokes by hand, `heat-size-glide.md`: begun, its exact next step written there. **Owed:** IE-3, what comes of it. For `heat-build-whole`'s page: the span of the interface's own small steps, asked by the lead at 12:00 (the assistant's stands for them by size only: under 0.1 ms for 20 fields; theirs not measured).

**Left, older:** the hidden case over every build (`[.openall]`, `OpenDuckTest.cpp`) still expects one engine that stops by itself, and was not tried since the rotaries hold their idle; `heat-cooling-field` rides the values bake.
