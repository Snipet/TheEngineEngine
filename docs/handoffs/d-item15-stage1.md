# Item 15 stage 1: the engine breathes the stated air (D, the integrator; 10 Dec, 20:57 UTC by `date -u`)

The lead's ruling (10 Dec, on docs/handoffs/d-air-pressure-design.md section 7): **(a)**. Every build feels the stated
air, the core included. The null promises the default: at 101325 Pa every shipped build is identical to the bit. Off
the default nothing is promised to match today. sim/ref/ and boost.fm:353 keep the literal. No gate is built.

**This is a patch file for the next sim window. Nothing under sim/ is pushed.**

**REBUILT 10 Dec, 23:1x UTC: ELEVEN commits on `main` 0a62a51e (the lead's ruling of 22:55).** This supersedes the
ten-commit figures below (sha256 00ec13bc..., tree 779c2716 on 3605efe7), which stay for the record.
- `docs/handoffs/patches/d-item15-stage1.patch`: eleven commits, 1751 lines, sha256
  7f3eeb7410dc6c383d6bcec7d4ccc7fefa2f3acb27a4d8be29c3fcbdff5e2661. `git am` on 0a62a51e gives the tree
  **6cf550e543c1ac6f37870a98d9b091bcc4efd5f0**.
- 0a62a51e's sim/ is 3605efe7's: `git diff 3605efe7 0a62a51e -- sim` is empty. The first ten replay onto it unchanged
  (cherry-picked, no conflict). Lint is ok (582 sources).
- **Commit 11 (sim/combustion/combustion.fm, scripts/lint-air.allow, tests/sim/core/AirTest.cpp):** the reference walls'
  share reads the load over the outside.
  - The `q` line and the `share` line (walls == 0) read `pPlenum / outside()`.
  - Their two lint-air.allow lines leave.
  - The spark, knock, mapB and burn-length reads stay absolute.
  - The [air] case "wide open in a thinner air is full load to the reference walls" runs default on the dyno at 3000 rpm,
    wide open, at 101325 and 80000 Pa, with wallHeat off and with Woschni:
    - **with the line:** IMEP per unit of trapped charge 0.9855; brake ratio 0.7475 (374.9 against 501.6 N m), against
      Woschni's 0.7513. Green.
    - **the break (the line put back to 101325):** 0.9357 and 0.6994. Two checks fail, as B2's balance read 0.938.
  - The [air] tier on the eleven: 7 cases, 2425 assertions, all passed.
  - **The predictions (written 23:07, before any run):**
    - the cruiser's ratio would go from 0.678 (B2's) to 0.72-0.74;
    - default would land within 0.02 of its Woschni twin.
  - **Measured, both held:**
    - default 0.7475 against Woschni's 0.7513 (above);
    - **bike-cruiser** at its torque peak (tee-dyno `--steps 299.3`, 2859 rpm, frozen copies of the ten and the eleven,
      `spec.env.pressure` in a copy of the build): 147.53 N m at 101325 on both, the same to the last digit; at 80 kPa,
      103.49 N m on the ten (0.7015) and **109.01 N m on the eleven (0.7389)**.
    - B2's 0.678 was a Tmax ratio over a sweep. This is one speed, so 0.7015 is the same build's figure on this measure.
      B2's Woschni figure for the cruiser is 0.743.
  - **The null of commit 11 at 101325:** `[.simhash]` with `TEE_SIMHASH_PARTS=1`, all 306 builds, the ten against the
    eleven, frozen copies, one binary; finished 23:16 UTC.
    - **0 of 306 differ** in sound or speed. Both runs passed (86905 assertions each).
    - The prediction (0 moved, written 23:07) held.
- **d2-x085.patch, rebased by D2 onto the eleven (23:20 UTC), sha256 e48796f8d35d96d92eba1e87f39cd8d01d0d8cbb2d93297ac321f9179c674193.**
  - `git am` after the eleven on 0a62a51e gives the tree a8a64c0a5ae76eaeaafb70d0d3a73d63d2401d4d, lint ok (checked
    23:21).
  - That is the same tree my refreshed copy gave. My copy (d2-x085-after-stage1.patch) is withdrawn, so D2's file is the
    one.

- **ONE FILE, in landing order (the lead's list of 21:29, and a tenth commit asked at 21:57):**
  `docs/handoffs/patches/d-item15-stage1.patch`. Ten commits (git format-patch), 1608 lines, sha256
  00ec13bc84e22824ed44215dd12db42f7768a4a7f41f7ade0089c4fd92b7bb6b. It carries D2's refreshed (c)
  (d2-item15-c.patch, sha256 73416061: the case's window ends at the catch, "1 atm" in its comments). `git am` on 3605efe7
  gives the tree 779c271601c12ce64508cfe9160dd428e290e8cb.
- **Base:** 3605efe7 (sim tree c9681433). Apply with `git am`. Applied on 3605efe7 it gives a tree identical to my
  scratch branch (diff 0 lines).
- The separate d-item15-stopped-air.patch is withdrawn: it is commit 9 here.
- **The commits, in order:**
  1. **(sim/, 12 files)** The stage-1 change of 27 Nov (7c955f5d), unchanged. Its subject, which said "local, not
     for push", is reworded (the lead, 21:57). The tree is 779c2716... before and after: no diff moved.
  2. **(tests/sim/core)** AirTest.cpp's hand-off case and the two-stroke's, and the probes `[.item15start]` and
     `[.x045load]`.
  3. **(scripts/)** Lint rule 12: scripts/lint-air.py and scripts/lint-air.allow.
  4. **(tests/sim/core)** The probes `[.item15crank]` and `[.item15rest]`; `[.simhash]` over the parts too; `[.item15start]`
     reading the large diesel at 258 K and 300 K beside its -40 C. (The patch pushed at bd318472 had a commit 4 that
     DROPPED `[.item15start]` and `[.x045load]`; corrected.)
  5. **(sim/core/twostroke/cylinder2.fm, +1; tests)** The two-stroke's exhaust valve handed the outside (G's fault,
     below), and AirTest's schema-walking case.
  6. **D2's (c) A**, as in d2-item15-c.patch (refreshed, sha256 73416061...). Only AirTest.cpp's include block was
     merged: `<cstdlib>`, `<initializer_list>`, `<vector>`.
  7. **D2's (c) B**, unchanged.
  8. **(scripts/)** lint-air.allow names (c)'s three lines: Combustion's guard and its comment (:54, :56), and
     `kStart`'s ratio to 1 atm (:224). The refreshed (c) says "1 atm" in its other comments.
  9. **(sim/engine.fm, tests)** The stopped write (point 2): `dialsMoved()` counts the outside's pressure; the air box at
     rest; AirTest's at-rest case. It lands with X-045's line, as ruled.
  10. **(tests/sim/core)** A pressure written while RUNNING (the lead, 21:57). The default V8 runs at 101325, then 70000 is
      written. Two blocks on, every field named pAmb reads it (57), the engine still runs (state 2), and cylinder 1's
      bias is unchanged (-0.0140790856 both). A configure redraws it, so none ran.
      - With `airToParts()` taken out of `control16()`, it fails at AirTest.cpp:106 on all 57 fields, each 101325. The
        other five cases still pass under that break; only this one sees it.
- **The null of the whole file:** all nine commits against today's base (3605efe7), every build the app can load
  (306), frozen copies, one binary: **306 of 306 IDENTICAL** (21:58:40 UTC, on the rebuilt file).
- **On the final tree:** `[air]`, all six cases, pass with 1279 assertions. sim/ is unchanged from the nulled tree
  (0 diff lines), so the null above holds for this file. The schema walk reads 57 fields named pAmb
  on the four-stroke and 58 on the two-stroke, of 61 in the program. `scripts/lint.sh` is ok.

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
- **The set (the lead's question):** my 167 are content/builds' tee-build files outside parts/. U2's redline case
  (tests/ui/build/EngineSidebarTests.cpp, `build.engine.untouched`) walks the same directory (TEE_UI_BUILDS_DIR is
  content/builds) and tries every .json as a whole build. That's 308 files: my 167, the 139 under parts/ (cams, tunes,
  exhausts and the like, all tee-build files that load as whole builds), and 2 data files that aren't builds. So 306.
- **The null over the other 139** (`TEE_SIMHASH_PARTS=only`, the same frozen copies and binary): **139 of 139
  IDENTICAL** (21:03:57 UTC). **306 of 306 in all.**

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

**D2's read (21:20 UTC by D2's clock; the full report to the lead):**
- **The cause:** the large diesel preset states its air at 233.15 K (-40 C). The ignition gate reads only the
  temperature at the top: 692-705 K with the cranking glow, at both pressures, so 20-40 % of charges light. The
  cranking fuel is an equivalence ratio of the air, so a lit charge gives 0.69 of the heat at 70 kPa (2460 against
  3600 J), and the crank hangs at 180-280 rpm, under the 550 it needs.
- **Sea level is luck:** its 3.488 s at 101325 is one lucky draw. At 228 K it never starts in 15 s, and at 238 K and
  243 K it takes 11 s.
- **At a stated 300 K:** 0.69 s at sea level and 1.11 s at 70 kPa (+0.42 s, inside my predicted 0.1-0.5 s). At 258 K:
  1.0 against 1.8 s. The V8 truck at 300 K lights every charge (816 K at the top).
- **D2's verdict:** (a), the model is right and the build states what it states. Qi and Li 2023 (E3S 441, 02001) put a
  4000 m start at -25 C as hard as -40 C at sea level. Secondary (c): the cranking fuel goes by the air, not by mass.
  Held fixed in mass, 243 K and 248 K start at 70 kPa; 233 K still does not.
- So my P4 for the large diesel was measured at the preset's -40 C air, not at a warm start. At 300 K it would have
  held. `[.item15start]` is to read the diesel at its warm stated air as well (D2's suggestion); any mend is the
  lead's ruling.

**Ruled (the lead, 21:19):** the engine as stated would not start at 3000 m at -40 C without an aid, and should not.
No site of stage 1 is wrong. D2 makes (c), the cranking fuel as a mass (a pump's start stroke), as a patch on top of
this one; chargeDiesel is the core's, so it comes to me to read before the lead.

**The probe as ruled** (`[.item15start]`, 15 s, the stated air written and taken before the key; stage 1's tree,
21:19 UTC). Its 258 K and 300 K rows match D2's to the millisecond:

| large diesel, stated air | at 101325 Pa | at 70000 Pa |
|---|---|---|
| 233.15 K (-40 C, the preset's) | 3.488 s (a draw of the noise: D2's sweep, 228 K never, 238 K 11.0 s) | **does not start in 15 s, and should not** (the ruling above) |
| 258 K | 0.981 s | 1.781 s |
| 300 K | 0.693 s | 1.109 s (+0.42 s: inside P4's 0.1-0.5 s) |

The V8 truck and the default V8, at their stated 300 K: 0.320 against 0.363 s, and 0.235 against 0.224 s. None of
these is asserted as a case until D2's scatter (five draws a temperature) says which temperatures are safe to assert
on.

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

## Two guards against the literal coming back (the lead's break of 21:00 and ruling)

The lead's break put intake.fm's two `pPlenum - outside()` back to `pPlenum - 101325.0f` with pAmb still handed, and
`[air]` passed 34 of 34.

**1. The lint: rule 12 of scripts/lint.sh** (scripts/lint-air.py; stage 1's commit 3).
- The literal 101325 under sim/ outside sim/ref/ may stand only where scripts/lint-air.allow names it: a file and the
  line's text, trimmed, each under its reason. A line may repeat; each occurrence counts. Matching by text, not by
  line number, lets an edit elsewhere in a file leave the list as it is.
- The list holds 63 sites under 8 reasons:
  - each part's guard in `outside()` and its comment (19);
  - words: comments, the Spec's default and its help text (10);
  - the steepening's `0.87 / 101325`, G's (b) (8);
  - **stage 2**: duct.fm's viscosity, impedance, density, :596 and :691, slots.fm:1229 (6). This is stage 2's worklist;
  - boost.fm:353, model 0's absolute boost (1);
  - the compressor's standard inlet and the machine's setup (3);
  - the references and calibrations: the reference combustion's load axis, the knock index, Wolfer's atmospheres,
    ecu1.fm:195, the flame speed's p0 (15);
  - heavy.fm:209, the pump (1).
  - (Commit 11 takes 2 lines out of "the references and calibrations": the walls' share reads the outside.)

**Stage 2's list, added 10 Dec (the lead's messages of 22:37 and 22:55).** These sites hold a density, not the literal,
so lint rule 12 can't see them:
- airbox.fm:58: the box's neck at rho 1.204 (N3's check, n3-item15-check.md section 3).
- engine.fm:1232: a two-stroke's throttle volume flow, as mass / 1.18 (N3's check).
- cylinder2.fm:263: `lastCap`'s 1.18 kg/m^3 (T's read, t-item15-read.md; T is building it).
- The ExpansionChamber's build and retune, to take the pressure (T's read).
- **G's stage 2** (patches/g-item15-stage2.patch; g-item15-read.md):
  - **lint-air.allow, my commit, landing with G's code** (G's brief keeps G out of scripts/; G tried the wording on the
    stage-2 tree and lint-air passes):
    - 2 lines in: the new duct.fm `xf` line, replacing the old one's entry, and duct.fm's guard written twice
      (Valve's and Duct's).
    - 6 lines out, now stale: duct.fm's nu, z, rho and gk lines, and slots.fm's `kap = lossKap(...)` line.
  - **The deviation, for the lead's ruling:** the pipes' z, rho and nu are taken only at configure. Commit 10 promises
    a running write reaches every part within two blocks. The choice is to rule the exception, or move those terms to
    the 16-sample step (not built, not measured).
- A new occurrence fails by file and line.
- **On the lead's break:** `lint: sim/intake/intake.fm:270: the literal 101325 where the outside's pressure is meant
  ...` and the same at `:342`. It failed. Restored, `lint: ok`.

**2. The case at rest at 70 kPa** (AirTest.cpp's third case; in point 2's patch, since it needs point 2).
- The default build, a stated 70000 Pa written while STOPPED, 0.2 s, no key. Every pressure a part holds at rest must
  read 70000:
  - every cylinder's (cylinder.fm's reset);
  - the plenum and the air box (engine.fm's configure at rest);
  - the runners' ends (intake.fm's clear, :137);
  - the walls (wallheat.fm, :66);
  - tel.exhaust.portPressure (exhaust.fm, :1789: its pipes with nothing flowing);
  - tel.engine.tsCrankcase (engine.fm:2022).
- **On stage 1 alone it fails at six of them** (each reads 101325: no configure follows a stopped write). With point 2
  it passes, 75 assertions over the three cases.
- **One site of each at-rest part put back to the literal, one copy each:**

| put back to 101325 | fails at |
|---|---|
| intake.fm:137 (`pEnds = outside()`) | AirTest.cpp:75, "intk.pEnds (intake.fm, clear)" |
| wallheat.fm:66 | AirTest.cpp:75, "wall.pr[0] (wallheat.fm, setup)" |
| exhaust.fm:1789 (portPressure) | AirTest.cpp:75, "tel.exhaust.portPressure (exhaust.fm, writeTelemetry)" |
| cylinder.fm:269 (`p = outside()` in reset) | AirTest.cpp:64, every cylinder named |
| engine.fm, the plenum at rest | AirTest.cpp:75, "intk.pPlenum" |
| engine.fm, the box at rest | AirTest.cpp:75, "intk.pBox" |
| engine.fm:2022 (tsCrankcase) | AirTest.cpp:75, "tel.engine.tsCrankcase" |
| **the lead's break** (intake.fm:270 and :342, the plenum's gauge in the runners' waves) | **passes**: a stopped engine computes no waves. The lint catches it (above) |

- **What the at-rest case cannot see:** sites that only a running engine computes. These are the plenum's gauge in the
  runners' waves (the lead's break), the valves' pipe pressure, the cylinders' ports, rings and gas torque, the
  barometer, the diesel's back pressure, the muffler and the bangs, the truck's compressor, the two-stroke's port, and
  engine.fm:501, which sets a cylinder's charge only under the fade, running.
- The manifold's gauge (`showMap`) is worked out only while running, so its zero at rest is never recomputed. It's not
  read at rest. A break of it passed my first form of the case, so I took that check out rather than leave it hollow.
- The running sites are held by the lint and by the 70 kPa measures, not by a case.

## Point 2: a pressure written while stopped (the lead's ruling of 21:00)

**It meets dialsMoved(), so it lands with X-045's line, as ruled.**
- A stopped engine's at-rest pressures are set only by a configure, and a stopped engine configures only when
  `dialsMoved()` says so (process(), engine.fm:2076).
- `airToParts()` alone, called where the Spec is read, would hand the parts the air but leave the cylinders, the plenum
  and the box at the old pressure. The manifold's gauge would then read a vacuum on an engine at rest.

**The change** (`d-item15-stopped-air.patch`, sim/engine.fm, +5/-2):
- `dialsMoved()` adds `|| spec.env.pressure != airSeen`, where `airSeen` is set in `airToParts()`.
- The air box at rest is the outside, set beside the plenum in configure's stopped branch.

**Measured:**
- `[.item15rest]` on the default V8, the large diesel and the two-stroke: every held pressure 70000.
- The null over all 306 builds, point 2 against stage 1 alone: **306 of 306 IDENTICAL** (21:11:35 UTC).

**Not taken from D2's state:** `hd.pPrev` and `hd.pPrev2` (heavy.fm:156-157), the pressure-rise measure's history, are
set at setup and overwritten by the first sample after the key. Their at-rest value is not a pressure anyone reads, so
Engine does not reach into them. D2's read.

## G's fault: the two-stroke's own valve (G's read, docs/handoffs/g-item15-read.md, 5b57e44c)

**The fault.**
- The two-stroke cylinder holds its own Valve (cylinder2.fm:42, `Valve vE`), which holds `pAmb`. Nothing handed it the
  outside.
- So its solve (`vE.flow`, :423) read 101325 + 2 bE through its guard, while :425 (stage 1's line) took `pAir` for the
  same flow's mass.
- At 101325 the null held. At a stated pressure, the two disagreed.

**The cure** (commit 5): `vE.pAmb = pAir;` before the solve. `pAir` is the step's own argument, the outside Engine hands
`two.step`.

**The case:** AirTest's "every pAmb in the program holds the stated air, the schema walked".
- It walks the program's schema for every leaf named `pAmb` and reads each one, on a running four-stroke (the default
  V8) and a running two-stroke (engines/two-stroke-mx125), at a stated 70000 Pa.
- It leaves out the two-stroke's parts on a four-stroke (`cycleUse` 0) and its cylinders past `two.n`, none of which is
  stepped.
- What it measures: each field's value.
  - With the line: `two.cy[0].vE.pAmb` reads 70000 and the case passes.
  - Without it (stage 1 alone): it reads 0, and the case fails at AirTest.cpp:77, "engines/two-stroke-mx125:
    two.cy[0].vE.pAmb = 0".
- **The null of the line** (306 builds, the line against stage 1 alone): 306 of 306 identical (21:42:59 UTC).

**Why neither guard caught it.**
- **Lint rule 12** looks for the literal 101325. The valve had none at its site: the 101325 it read sits in its guard
  (`outside()`), which is allowed, and the fault was a hand-off that never happened.
- **The hand-off case** checked a list I wrote by hand from `airToParts()`'s own lines. A part handed nowhere could not
  be on that list.
- The schema-walking case reads every `pAmb` the program has, whoever is meant to hand it. A new part that holds one
  and isn't handed it fails by its path, with nothing to add to a list.
- It's also what reads D2's `comb.pAmb` (61 fields in the program with (c), 60 without).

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

## X-085 over this file (D2's d2-x085.patch, its own patch, after (c))

Its sim/ part applies cleanly on this file (`git apply --check`, AirTest.cpp excluded). Its AirTest.cpp hunk fails at the
include block (line 6), which this file merged. It needs D2's rebase onto this file: one hunk. The lint-air.allow line
for its `comb.lnAir = logf(comb.outside() / 101325.0f)` (engine.fm) goes in X-085's own patch, not here.
