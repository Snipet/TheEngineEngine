# Float states that stick: a sweep of `sim/` (VER, 24 Dec)

Asked by the lead (20:29). The class: FP's `sim/vehicle/car.fm:74` `float v`. A `float` is advanced every sample
(dt = 1/96 000 s) or every 16 samples (d16 = 1.667e-4 s) by an increment under half its spacing (ulp ≈ |x|·1.19e-7),
so the add rounds to nothing. Two forms:
- a filter `x += (u − x)·k` stops short of u by about ulp(x)/(2k);
- an unbounded float accumulator loses its resolution as it grows.

Tree read: branch tip afa18d9f (`sim/` as R b57cf4c8). The reading was split three ways: the engine core, boost and
vehicle, and ref/sound/listen. VER then checked every CAN STICK row against the source and measured the ones below.
Linux container; nothing pushed.

**A thing to know before measuring any of these:** a stopped engine is not stepped. Once `Engine::audible()`
(`engine.fm:2317`) is false (the engine stopped, the room's tail over, the car not rolling), nothing advances. So
"cools while standing" cannot be measured after a key-off: it does not happen at all. A key-off run of the economy
four froze every pipe wall 7.6 s after the key, at 388–564 K, for the rest of 1680 s. That is by design and is not this
fault. Any "sticks at rest" row below is therefore moot in the application; it matters only where a state is stepped
at rest (a car rolling, a dyno).

## CAN STICK: measured

| State | Where (update / declaration) | Type, pace | Measured line | Owner |
|---|---|---|---|---|
| Exhaust pipe walls, the builder (model 1) | `exhaust/heat2.fm:79` / `:40 float tWall[XH_SECT]` | float, every 16 (`heatStep(d16)`, slots.fm:1859) | Economy four, a cold start and 1500 s of idle. The same run on a scratch copy of `sim/` with only `tWall` held in double. **At 1500 s, float against double: header 380.31 vs 399.47 K (−19.2), section 1 373.35 vs 387.31 (−14.0), section 3 314.52 vs 347.24 (−32.7), section 5 288.15 vs 306.57 (−18.4: never left the air), section 6 292.06 vs 310.74 (−18.7).** The float walls stopped moving by 600 s; the double ones were still rising. Idle speed equal (743 / 741 rpm). | the exhaust's (the builder's) |
| Exhaust pipe walls, the reference model (model 0) | `exhaust/exhaust.fm:507` / `:108 float tWall[5]` | float, every 16 | READ: the same expression and the same k (≈ 0.4–3.4e-6). The reader's estimate is 18–43 K short at idle, about 9 K at full load. Not run. | the exhaust's |
| The reference engine's pipe walls | `ref/engine.fm:883` / `:294 tWall[5]` | float, every 16 | READ: the same line. A mend changes the null test's bits: the lead's call. | the lead (the reference) |
| Nitrous bottle | `boost/machine.fm:1180` (and the purge `:1186`) / `:215 float nLeft` | float, every sample | REPLAY: the update's own float expression, 10 s, on the default 4.5 kg bottle. **A 30 kW or 48 kW shot uses 0.000 kg (double: 0.140, 0.224). 60 kW uses 0.458 kg (163 % of the 0.280 due), 74.6 kW 132 %, 150 kW 117 %.** Below about 48.8 kW (65 hp; 97.6 kW on a bottle over 8 kg) the bottle never empties. Above that, every step rounds up to one ulp and the bottle empties too fast. | boost's |
| Intercooler core | `boost/machine.fm:1514` / `:154 float tCore` | float, every 16 | REPLAY, default 5 kg core (cCore 4500), standing (gCool 200), from 320 K in 300 K air, 600 s: **float 302.060 K, double 300.000 K**. It stops 2.1 K warm (0.37 K at 30 m/s, about 12 K with a 30 kg core). Net heat under about 410 W is not seen (2.5 kW on a 30 kg core). | boost's |
| Tyre tread temperature | `vehicle/tyre.fm:217` / `:180 float temp` | float, every 16 | REPLAY, car compound (C = 2000 J/K) at rest from 330 K in 300 K air, 1800 s: **float 312.207 K, double 300.000 K**. It stops 12 K warm; a truck stops 49 K warm, a bike 6 K, and a car at 30 m/s 3.1 K. Net heat under about 180 W (car), 730 W (truck) or 90 W (bike) is not seen. With the car rolling it is stepped (`audible()`), so this one is live. | D (the vehicle) |
| The reference's car speed | `ref/car.fm:333` / `:61 float v` | float, every sample | READ: the same fault as car.fm:74. The least force that moves it is m·ulp/(2dt): 1400 kg gives 128 / 257 / 513 N at 16–32 / 32–64 / 64–128 m/s. | the lead (the reference), beside D's mend |
| car.fm's own `v` | `vehicle/car.fm:645` / `:74` | KNOWN (FP's) | — | D |

## CAN STICK by reading, not measured, smaller

- **Exhaust port wall**, `exhaust/exhaust.fm:874` (`:180 tWallPort`, float, every 16): a dead band of 0.4–0.8 K. It
  cannot follow coolant drift slower than 0.09–0.18 K/s. At idle warm-up the margin is 1.3–2.6×, and it lags by up to
  0.8 K (about 39 W per port in qCool). Owner: the exhaust's.
- **vehicle.fm's output shaft `wo`**: declared `double wo` (:165), but stepped through `float won = wo + to*iO*dt`
  (:1060) and written back as `wo = won` (:1159), so the double does no good. The shaft spring to the double wheels
  corrects it: a lag of about 1 ulp, and a torque bias of about 1–3 N m at the wheels. bike.fm uses `double won` and is
  right. Owner: D. One word to mend: `double won`.
- **The turbo's rotor** `boost/shaft.fm:58` (`:22 float omega`, every sample): ±4.5 rad/s dead band near equilibrium
  (0.03 %), no hold. Spin-down margin is 4.5–21× on a GT28-class rotor. For a large 90–100 mm rotor (inferred
  J ≈ 3.2e-4) the margin is about 1–2.4×, so it can stick just above powers of two. Owner: boost's.
- **Gear and chain rattle**: the relative-speed filters `sound/gears.fm:264 lu[3]` and `sound/bike.fm:140 pu[2]`,
  per sample, k 2–5e-4. Their dead band is 0.009–0.195 rad/s, so the backlash angle can walk and strike where physics
  gives none (weak strikes, inferred). Owner: the sound's.
- **ref/sounds.fm:242 turbo `spool`** (per 16, τ up to 4.55 s): up to 8e-4 short, so the whistle is 1.3–2.2 cents
  off. Margin about 2× against "a few cents".
- **listen/scene.fm:822 tap delay `d[]`** past 29 m: slope quantised. At ≥ 58 m: ±1.7 cents, sidebands −46 dBc at
  10 kHz. Bounded. Owner: listen.

## Long-run ledgers (sticking after hours; nothing in a test's length)

Each is a float total reset only at setup. Its margin is about 2^24/N after N adds:
- `combustion/combustion.fm:435-437` fuelMixed / fuelBurned / fuelToll: under 10× after about 2.3 h at 200 firings/s;
- `ecu/overrun.fm:173,266,293,299` total / flushed: each store's last 6e-5·flushed kg is uncounted;
- `exhaust/exhaust.fm:1152-3` flowGiven / flowLet: under 10× after 5–10 h; no reader found in `sim/`;
- `exhaust/slots.fm:2375-2387` bangGiven / bangSwept;
- `exhaust/pop.fm:139,164` released / dropped.

Rest timers stick at 4096 s and run 46 % fast from 2048 s. All are harmless: they are only compared with 0.12–0.8 s,
or used in exp(−t/0.6):
- `engine.fm` layRest :813, shapeRest :820, sizeRest :1603, tsRest :1083;
- `ecu/ecu.fm:260` and `ecu/overrun.fm:65` sinceLift;
- `vehicle/gearbox.fm:164` sinceShift;
- `boost/machine.fm:1471` seqDwell;
- `ref/engine.fm:1423` sinceLift and `:1330` sizeRest.

`ref/engine.fm:1447 holdLeft` = 1e9 never moves (ulp 64), which is the design: the README says the engine never switches
itself off.

## Margin under 10×, no effect found

| State | Margin | Note |
|---|---|---|
| `core/crank.fm:35 omega` | 2.6× for a smooth 1 N m on j 0.13 at 512–1024 rad/s | Inferred dither: the gas torque's ripple is about 260 ulps a sample. No smooth sub-threshold torque on the bench path. `ref/engine.fm:2070` is the same. |
| ECU integrators at a 1 rpm error | idleInt `ecu.fm:228` 2.8×; govInt `:204` 4.5×; `idle.fm:128` trimInt 5.6×; `limiter.fm:117` plateInt 5.6×; `ref/engine.fm:1391` idleInt about 4× | No correction below 0.2–0.4 rpm (0.1–0.8 cents). |
| `combustion/heavy.fm:291` diesel rack at its 1e-3/s floor | 5.6× | |
| `core/heat.fm:162 runT` at 512–600 s | 5.5× (+10 % rate) | Read only below 90 s, where it is 44×. |
| `vehicle/truckair.fm:73` tank pressure at cut-out | 8.2× (10.6× at cut-in) | |
| `vehicle/car.fm` model 0 `wG`, truck in neutral spinning down | 5.8–11.6× | |
| `boost/boost.fm:171` model 0 spool filter | stops about 0.3 % short | τ up to 7.7 s, inferred. |
| `sound/osc.fm:97 Shaft.ph` slow shafts | about 3.3/f cents (1.7 cents at 1 Hz) | Quiet at those speeds. |
| `ref/engine.fm:1719 theta` rate bias | −2.7 cents at 200 rpm, +0.74 at 800, 0 at 3000 | Simulated by the reader. |
| `sound/fan.fm:137 lock` | ≤ 2.5 cents | |
| `listen/listen.fm:1272 autoS` | 0.025 dB short | 4× against 0.1 dB. |
| `listen/cabin.fm:41–42` 12 Hz biquads in float at 96 kHz | pole at 11.05 Hz, not 11.86 (−6.9 %) | Not a stuck state; float32 coefficients, computed by the reader in numpy. |
| `core/heat.fm:156 tCool` near ambient | sticks within 0.8–1.0 K of the air | Harmless, and moot at rest (not stepped). |

## SAFE, with the margin (so the sweep need not be made again)

- **Held in double:** vehicle.fm `ww, v, x, vr`; bike.fm `wo, wf, wr, v, x` (its `won` is double too); strip.fm `t`;
  tyre.fm `u`; engine.fm `airValves, gasExhaust, airThrottle, airTrapped`; core/work.fm `wGross, wPump`; core/dyno.fm
  `ref`; twostroke `mEx, hEx`; cylinder2 `eBurn … massOut`; boost housings `m, ps` and volumes `m, u`; machine.fm
  `sum*`; exhaust.fm `letSince`.
- **Engine heat** (heat.fm, every 20 ms):
  - tCool 76× cooling and 315× warming, in use;
  - tOil 315×, dead band 0.18 K;
  - tSurf dead band 0.02–0.09 K;
  - heatJ and fricJ reset every 20 ms, ≥ 8700×;
  - pOil dead band 23 Pa;
  - ambSm 0.025 K;
  - fanLock and fanHz dead bands 7e-4 and 4e-3 Hz.
- **Cylinder and gas:** cylinder.fm `m, u, mInert, rvMass` ≥ 700×, burnAt 6000×; intake `mPlenum` 900× (dithered);
  intake pEnds 4.6 Pa; exhaust tPort 0.15–0.73 K; ducts, networks and slots filters ≤ 3e-4 relative; twostroke `tPipe`
  0.27–0.55 K; ref/cylinder.fm 3.5e4×; ref/pipes.fm 0.3–0.75 Pa.
- **Crank and dyno:**
  - theta 391× at idle and 122× cranking (sticks only below 0.2 rad/s);
  - tqMean 0.12 N m, tqBrake ≤ 6e-4 relative;
  - dyno integ ≤ 0.2 rpm, dyno tqMean ≤ 5.7e-4 relative;
  - inertia.fm energy step 3.2×, dithered.
- **ECU:**
  - rpmAvg 0.05 rpm, throttle 5e-6;
  - trimInt 45×, `idle.fm:119` slow 0.09 rpm, traction 22×;
  - holdLeft 350×;
  - heavy.fm idleI 15×, ceilK 112×, felt 3.6e-3 rad/s;
  - knock sum > 1e4×;
  - watch 7e-5 relative;
  - valvetrain dpOverlap and dpBack ≤ 3.6 Pa;
  - phaser lands exactly;
  - overrun fuel and air decays.
- **Vehicle:**
  - engage, brakeIn and handIn: 7e-6 short;
  - tqSeen 47–93×;
  - vSet 48× at 10 rad/s² (under 10× below 2 rad/s²);
  - aLag 5.7e-4 m/s² short;
  - twists bounded by their springs: vehicle 5e-5 N m, chain 8e-6 N m, ref/car 1.4e-3 rad/s;
  - car.fm wW tied to v;
  - bike theta 56× at 0.01 rad/s;
  - gearbox t 1400×, cvt, lock;
  - roadranger env, phase 2700×, wShaft 330×;
  - truckair purge, relay and spring.
- **Boost:**
  - mdot, mIc and mNa: 0.14–0.32 Pa dead bands, self-correcting;
  - alPool 2800×;
  - the lift, vane, bov, seq and bypass filters ≤ 5e-5 short;
  - integ 45× at 1e-3;
  - bpOpen 167×;
  - mIcSlow and tIcInSlow 0.09 K;
  - boost model 0 boost and thrSlow;
  - whistle and flutter phases wrapped, ≥ 9e-3.
- **Sound and listen:**
  - Glide reset per block;
  - gears `hzIn/hzOut` 0.001 cents;
  - `lx/px` 1000× finer than their filters;
  - fan hzSet 20×;
  - fuel load, hz and primeLeft 1400×;
  - starter env;
  - valvegear due 1480×;
  - sample counters exact;
  - extras and ref/sounds phases ≤ 0.2 cents;
  - SC spool and boost;
  - ref/sounds thrSlow, boost, bov and flutter;
  - hall phases 570×;
  - places level;
  - laSum exact per lap;
  - accumulators reset every 0.4 s (437×);
  - limiter `lim` 16× against 0.1 dB;
  - `env` 2.3e-3 relative, dithered;
  - rsFrac exact on its grid;
  - scene `rel` 88× at walking pace;
  - freeX/Y/Z snap exactly.

## Not settled by reading

- the knock control's `recover` rate and the phaser's `rate` (both are Spec values);
- the real pipe wall magnitudes in model 0 (only model 1 was measured);
- large turbo rotor inertias;
- boost model 0's tsz range;
- whether anything outside `sim/` reads `flowGiven` or `flowLet`;
- the audibility of the rattle walk;
- whether the reference car's force deficit acts as extra drag near top speed.

## How measured (for a re-run)

- **Walls:** `tee-render --build content/builds/archetypes/economy-four-15.json --scenario ver-idle-long.json --sim <dir>
  --tel exhaust.wallTemperature[0..6],engine.speed --block 4096 --csv`. The scenario: cold, the key held 0.25–2 s,
  1500 s of idle in neutral. `<dir>` is the tip's `sim/`, or a copy with heat2.fm:40/72/79 holding `tWall` and `tw`
  in double.
- **Nitrous, intercooler and tyre:** a C replay of each line's own float expression against the same in double
  (gcc -O2 -ffp-contract=off), at the defaults quoted.
- All of it ran in this Linux container, 20:42–20:52 UTC.

## Added by the lead (not VER's text; 24 Dec, 20:57 UTC)

Everything above is VER's page as sent, placed unedited (12,937 bytes, VER's own count). Two of its rows say "the
lead's call" for `sim/ref/` (the reference engine's pipe walls, `ref/engine.fm:883`, and the reference's car speed,
`ref/car.fm:333`). `docs/plan/01-rules.md` rule 1: the reference is never edited after Phase 0 copies it. It is the
owner's original program, byte for byte, so both stay as they are unless the owner changes that rule; the question is
before them. Placed: the slow thermal states (the walls of `heat2.fm`, the nitrous bottle, the intercooler's core, the
tyre's tread) are HEAT's one patch, each file's owner reading its hunk; `car.fm`'s `v` and `wW` and `vehicle.fm`'s
`won` are D's. Where a null test compares our side with the reference bit for bit and a mend moves our side, the
null's reference is built from a build-tree copy of `sim/ref` with one stated patch applied, kept under `tests/`;
`sim/ref` itself is not touched.
