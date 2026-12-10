# Item 15 stage 1: the engine breathes the stated air (D, the integrator; 10 Dec, 20:57 UTC by `date -u`)

The lead's ruling (10 Dec, on docs/handoffs/d-air-pressure-design.md section 7): **(a)**. Every build feels the stated
air, the core included. The null promises the default: at 101325 Pa every shipped build is identical to the bit. Off
the default nothing is promised to match today. sim/ref/ and boost.fm:353 keep the literal. No gate is built.

**This is a patch file for the next sim window. Nothing under sim/ is pushed.**

- **The patch:** `docs/handoffs/patches/d-item15-stage1.patch`. Two commits (git format-patch), 724 lines, sha256 starts
  ec1127c4d720c478.
- **Base:** 3605efe7 (sim tree c9681433). It applies cleanly there (`git apply --check`).
- **Apply:** `git am docs/handoffs/patches/d-item15-stage1.patch`.
- **Commit 1 (sim/, 12 files, +111/-49):** the stage-1 draft of 27 Nov (7c955f5d), cherry-picked unchanged onto
  today's tree. Its message still says "local, not for push", from the day it was written; I'll restate it when it
  lands.
- **Commit 2 (tests/sim/core only):** AirTest.cpp (the case below) and two hidden probes in EngineExplore.cpp,
  `[.item15start]` and `[.x045load]`.

## What it does

- Each part that reads the outside holds `float pAmb` and reads it through `outside()`. `outside()` returns 101325
  while pAmb is 0, which is the case when a rig builds the part alone and never hands it.
- Engine hands `spec.env.pressure` to every part in `airToParts()` (sim/engine.fm:379). It runs at the top of
  `configure()`, of `mechanicsSetup()` and of every `control16()`.
- engine.fm's own sites read `spec.env.pressure` directly.
- At the default, every site computes the same float as today: the default is 101325.0f, the literal's own float.
- No expression is reshaped. The references that stay 101325 are unchanged:
  - the combustion's load axis and the knock table's index;
  - the compressor's corrected flow;
  - the steepening's `0.87 / 101325`;
  - `slots.fm:2328`'s flame-speed reference;
  - `heavy.fm:209`, the pump's full fuel.
- No new 101325 site appeared in sim/ between 27 Nov and c9681433. Every remaining literal outside sim/ref/ is a
  stage-2 site or a reference that stays (a grep of the patched tree).

## The null, whole

- **The run:** `[.simhash]` (tests/sim/core/EngineExplore.cpp) over every shipped build: content/builds without parts/
  and its data files, 167 builds. That is all 31 archetypes and every engine, bike, car, exhaust and combo-finding build.
- **What it hashes:** each build from its start, 1 s at idle, 1 s at full pedal, 1 s off it, free. Both channels' every
  sample and the engine's speed each block go into the hash.
- **The trees:** frozen copies /home/user/n15/old/sim (git archive 3605efe7) and /home/user/n15/new/sim (git archive of
  the patch's commit 1). One tee-tests-core binary runs both.
- **To repeat:**
  `TEE_CORE_SIM=<old>/sim build-dev/bin/tee-tests-core "[.simhash]" > old.txt`, the same with `<new>` into new.txt,
  then `diff <(grep rad/s old.txt) <(grep rad/s new.txt)`.
- **Result: 167 of 167 IDENTICAL** (the diff empty; both runs "All tests passed (47429 assertions)"; 20:52:48 UTC).

## The predictions, written first (20:46:29 UTC), against the measures

The measures are `[.item15pred]` on the new tree, each at 101325 and 70000 Pa (70000/101325 = 0.691). The dyno runs warm,
at full pedal: 5 s to settle, then the mean of 1 s. The idle is the mean of 1 s, 6 s after the start. The cold start
is timed per block. The 15 s start window is `[.item15start]`.

| | predicted | measured | |
|---|---|---|---|
| P1 NA plenum (V8; economy four), 2000/3000/5000 | 0.66-0.72 | V8 0.691, 0.691, 0.691; four 0.688, 0.687, 0.681 (each 31.0-31.4 kPa down) | right |
| P1 NA IMEP | 0.64-0.72 | V8 0.613, 0.627, 0.627; four 0.691, 0.692, 0.726 | WRONG on the V8 (under: it falls more than the air) and on the four at 5000 (0.726) |
| P1 NA FMEP | moves under 5 % | V8 unchanged (1.28, 1.48, 2.00); four -5.7 %, -6.0 %, -4.1 % | WRONG on the four at 2000 and 3000 (a few hundredths of a bar less: its physical friction's ring term) |
| P1 NA BMEP (= brake torque) | 0.55-0.68 | V8 0.564, 0.572, 0.541; four 0.663, 0.663, 0.687 | WRONG at V8 5000 (0.541) and four 5000 (0.687); the V8 loses more than predicted, the four less |
| P2 turbo four, on target (3000, 5000): plenum down about 31 kPa, IMEP 0.80-0.92 | | 5000: 211.4 to 180.0 kPa abs (31.4 down, boost 110960 to 110773 Pa gauge: held), IMEP 0.803; 3000: 221.6 to 153.6 kPa (68.1 down, boost 120617 to 83773: NOT held), IMEP 0.683 | right at 5000 (just); WRONG at 3000: the compressor cannot hold the target there at 70 kPa, so 3000 is below its limit, not on it |
| P2 turbo four below the limit (2000): IMEP 0.60-0.75 | | IMEP 0.633 (plenum 141.5 to 90.5 kPa, 51.0 down) | right |
| P3 idle holds within 25 rpm (V8, four, V10; the V10 the likeliest to sag) | | 870.9 to 870.8; 997.1 to 999.0; 1147.1 to 1147.3 rpm (targets moved by under 2 rpm) | right; the V10 did not sag |
| P4 cold start: V8 within 0.1 s; large diesel and V8 truck LONGER by 0.1-0.5 s; none fails | | V8 0.235 to 0.224 s; V8 truck 0.320 to 0.363 s (+0.043); **large diesel 3.488 s to NOT IN 15 s** (still cranking, 173 rpm, the most 309) | right on the V8; WRONG on the truck (longer, but by under 0.1 s); **WRONG on the large diesel: it does not start at 70 kPa** |
| P5 the null at 101325 | 167 identical | 167 identical | right |

**What the misses say.**
- **The large diesel not starting at 70 kPa** is the one that matters, and its cause is not read.
  - With stage 1, the diesel's cylinders start at the outside (heavy.fm:156-157) and fill from a 70 kPa box.
  - The V8 truck, also a diesel, starts. Whatever sits between them (cranking speed, compression ratio, the cold start's
    heat loss) is the next read. It is D2's to read with me before stage 1 lands. A real large diesel at 3000 m
    starts, usually with more cranking; one that never starts would be a fault.
- **The default V8's IMEP falling more than the air (0.61-0.63)** fits the reference combustion's load axis staying
  at 1 atm. Its advance and burn length are read at pPlenum / 101325 (combustion.fm, section B of the design: a
  reference that stays). So at 70 kPa the V8 burns as a part-load engine.
  - The economy four (fuel.model 1) falls with the air.
  - That's the reference's calibration, not stage 1's. It is a question for C and the combustion's owner: whether a
    load axis "by 1 atm" was meant to read manifold over ambient. That is a calibration's meaning and NOT changed here.
- **The turbo four at 3000 rpm** is short of its target at 70 kPa (the ratio 1.45 times today's at the same gauge).
  So "on target" was wrong for 3000. The prediction's mistake, not the code's.

## The large diesel at 70 kPa (the lead's question of 20:59)

**Measured** (`[.item15start]`, 15 s; `[.item15crank]`, the first 3 s of the key, cranking after 0.3 s):

| | at 101325 Pa | at 70000 Pa |
|---|---|---|
| running after | 3.488 s | not in 15 s (cranking, 173 rpm at 15 s, the most 309) |
| cranking speed, mean | 287 rpm | 220 rpm |
| cylinder 1's peak pressure | 6.41 MPa | 4.62 MPa (0.72) |
| the charge's ignition delay (`comb.diesel.delayDeg`), mean / most | 9.1 / 14.3 deg | 11.4 / 14.0 deg |

The V8 truck, beside it: 535 against 496 rpm cranking, delay 5.1 against 7.9 deg mean, running at 0.320 and 0.363 s.

**What the model has at 70 kPa that a real engine has too:**
- **The end temperature does not fall with the inlet pressure.** The squeeze is polytropic by the volume ratio
  (combustion.fm:242-244, `tc = t exp(nSq lr) + glow`), as it is in a real cylinder.
- **The glow aid:** +200 K while cranking (combustion.fm:243). It's the same at any pressure, as a real plug's is.
- **The ignition delay rises as the pressure falls.** It's Wolfer's 0.44 p^-1.19 exp(4650/T) ms with p in atmospheres
  (combustion.fm:245-246). The 101325 there is the correlation's unit, not the outside, and it stays. At 0.72 of the
  compression pressure the delay is about 1.48 times longer at the same temperature.
- **A slower crank gives the delay more degrees.** The delay in degrees goes with the speed (`tau 0.006 rpm`), and a
  charge lights only if the delay left at the top is under 20 degrees and the top's temperature passes 680 K
  (combustion.fm:249-260, the "white smoke" rule). A real cold or thin-air diesel misses exactly this way.

**What it lacks:**
- **The heat loss's share rising as the density falls.** In a real cylinder less charge loses a larger share of its
  squeeze heat to the same walls, so the end temperature falls too. The model's exponent `nSq` is fixed, so on
  temperature it's if anything optimistic: it doesn't make the start harder than a real one.
- **A start strategy for altitude.** A real ECU or pump compensates at altitude: more start fuel, earlier injection,
  longer glow, a barometric sensor. The large diesel runs the reference fuel model and the reference ECU with no
  governor stated, so none of these.
- **A reason for the slower crank.** It cranks SLOWER at 70 kPa (220 against 287 rpm), where less compression to push
  through should let it crank faster. My reading, NOT measured: at 101325 some charges light during cranking and add
  torque, and at 70 kPa they don't. That is the first thing to read.

**heavy.fm:209 (the pump's full fuel at 101325) does not bear on it.** The large diesel states no governor and no
brake, so `hd.on` is 0 (heavy.fm:193) and nothing of heavy.fm runs on it: not :209, and not stage 1's :156-157 either.
The V8 truck states the electronic governor, so heavy.fm runs on it, and it starts.

**Already marginal at sea level.** A 3.49 s start, cranking at 287 rpm, mean delay 9.1 degrees with peaks at 14. At
70 kPa it moves over the edge.

**What it is:** a finding for its own number, D2's. A 3000 m start is something a real truck does, so a large
diesel that never starts there is a fault in what the model lacks, and NOT a reason to gate stage 1 (the lead,
20:59). D2's first read: whether charges light during cranking at 101325 and not at 70000 (the crank speed's cause),
then the start strategy a real pump or ECU applies. Nothing of it is changed here.

## The case for the lead's break

- **The case:** tests/sim/core/AirTest.cpp, `[core][engine][air]`, in the default tier's one-process `[engine]` run.
- **Case 1:** "item 15: every part that reads the outside air holds the stated pressure". The default build at a stated
  70000 Pa, started, 0.5 s. Each part's `pAmb` is checked equal to it, the part named in INFO. Then `intk.pBox` (the air
  box, the reference's boost at 0) is checked equal to it.
- **Case 2:** "item 15: a two-stroke's cylinders are handed the stated pressure" (engines/two-stroke-mx125):
  `two.pAirSeen`, the pressure its last step was handed, which cylinder2.fm:424 reads as `pAir`.
- **On the patched tree:** both pass, 34 assertions.
- **The break, made here first:** one copy of the patched sim per part, its line in `airToParts()` handing 0 (for the
  two-stroke, engine.fm's `two.step(..., 0.0f, heat.tAmb)`). Each fails at exactly one assertion:

| part handed 0 | fails at |
|---|---|
| `cyl[i].pAmb` (the cylinder: at rest, the ports, the rings' leak, the gas torque) | AirTest.cpp:29, "cyl[0].pAmb" |
| `cyl[i].vE.pAmb`, `cyl[i].vI.pAmb` (duct.fm's Valve: the pipe's pressure with nothing flowing) | AirTest.cpp:29, "cyl[0].vE.pAmb" / "cyl[0].vI.pAmb" |
| `wall.pAmb` (wallheat.fm at rest) | AirTest.cpp:29, "wall.pAmb" |
| `intk.pAmb` (intake.fm) | AirTest.cpp:29, "intk.pAmb" |
| `exh.pAmb` (exhaust.fm) | AirTest.cpp:29, "exh.pAmb" |
| `exh.b.pAmb` (slots.fm, the builder) | AirTest.cpp:29, "exh.b.pAmb" |
| `exh.b.vLaw.pAmb` (the builder's valve law) | AirTest.cpp:29, "exh.b.vLaw.pAmb" |
| `ecu.pAmb` (ecu.fm's barometer) | AirTest.cpp:29, "ecu.pAmb" |
| `hd.pAmb` (heavy.fm) | AirTest.cpp:29, "hd.pAmb" |
| `air.pAmb` (truckair.fm) | AirTest.cpp:29, "air.pAmb" |
| the two-stroke's step handed 0 | AirTest.cpp:43 |

- **What the case does NOT catch:** a part whose own site goes back to the literal (`outside()` replaced by 101325
  inside intake.fm, say) with its pAmb still handed. The case reads the hand-off, not each site. The null and the
  70 kPa measures are what read the sites.
- **Found writing it:** a pressure written while the engine is STOPPED reaches the parts only at the key. A stopped
  engine runs no 16-sample step, and `dialsMoved()` doesn't count the pressure, so no configure follows. The first form
  of the case read every part at 101325 on a stopped engine. It's the same class as X-045 (a stopped engine reports
  the last state until the key). Left as it is (the case starts the engine); a question for the window, with X-045.

## Each owner's sites, for their read (nobody woken; the lead asks, two at a time)

Line numbers are in the patched tree.

| owner | file | sites |
|---|---|---|
| G | sim/exhaust/duct.fm (Valve) | :651 the member and guard; :682 the pipe's pressure with nothing flowing |
| G | sim/exhaust/exhaust.fm | :53 the member; :915 the port gas's density; :1136 the backflow's mass at the port's pressure; :1789 tel.exhaust.portPressure |
| G | sim/exhaust/slots.fm | :87 the member; :1226-1227 the muffler's loss (pB, the ratio); :2303 the bangs' collector (bangP) |
| N1 | sim/intake/intake.fm | :49 the member; :137 the ends at rest (clear); :270 and :342 the plenum's gauge; :310 the box's gauge (plenum1); :332 the ends' mean |
| N1 (H's file) | sim/ecu/ecu.fm | :28 the member; :321 `in->ambient`, the barometer model 1's cam map reads the manifold over |
| D2 | sim/combustion/heavy.fm | :62 the member; :156-157 the starts (pPrev, pPrev2); :262 the back pressure's density. :209 (the pump's full fuel) KEPT at 101325 as a calibration: to confirm. Also, D2's: the large diesel does not start at 70 kPa |
| T | sim/core/twostroke/cylinder2.fm, twostroke.fm | cylinder2.fm:424 the exhaust port's pressure takes the `pAir` its step was already handed; twostroke.fm:39 `pAirSeen`, :216 set in step, :205 the delivery ratio's air density |
| I | sim/vehicle/truckair.fm | :22 the member; :73 the compressor's intake |
| D (mine) | sim/engine.fm, core/cylinder.fm, core/wallheat.fm | engine.fm:379 airToParts(), and spec.env.pressure at :301, :499, :524, :550, :562, :1031, :1187-1193, :1207-1208, :1221, :1269, :1283, :1413, :1437, :1594, :2022; cylinder.fm:41 the member, :269, :418-419, :475, :478, :585; wallheat.fm:51 the member, :66 |

## Where it meets item 17

Item 15 first. Its touch on duct.fm's Valve is one expression (:682, the pipe's pressure with nothing flowing) and its
null is whole today. Item 17 rewrites `Valve::flow` behind a switch and still has X-060 unexplained. Rebased onto
item 15, it carries `outside()` into its solve as one line, under its own null (the switch off, to the bit).
