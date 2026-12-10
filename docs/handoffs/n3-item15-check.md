# N3: an independent check of item 15 stage 1 (the engine breathes the stated air)

N3, 10 Dec 2026, from 22:29 UTC (`date -u` before each stamp). On the lead's ask of 22:28. A scratch worktree at
3605efe7 with docs/handoffs/patches/d-item15-stage1.patch (sha256 00ec13bc..., checked) applied by `git am` (ten
commits, tree 779c2716, checked), then d2-x085.patch (sha256 8bff9bc5..., checked). Nothing leaves the machine but this
page. One local edit in the scratch tree, not in any patch: my probe (tests/sim/calibration/balance/Balance.cpp) takes
"default" as the Spec's own defaults (the default V8) instead of a build file; it is hidden ([.balance]) and does not run
in the default tier.

## Predictions, written 22:31 before any measurement

The builds: the default V8 (the Spec's defaults: reference intake, exhaust, valves and combustion, model 0 throughout),
economy-four-15 (lab valves, intake model 1, the builder exhaust, Fuels combustion with Woschni's walls), bike-superbike
(lab intake and valves; the reference exhaust and the reference combustion, fuel.model 0). Full pedal on the dyno, three
speeds each, stated outside 101325, 85000 and 70000 Pa, the air's temperature unchanged. The air's ratio, p / 101325:
**0.839** and **0.691**. Every ratio below is against the same build and speed at 101325.

1. **Trapped air a cycle.** Physics: a naturally aspirated engine's VE against the outside's density does not change with
   the pressure (the sound speed and so the tuning are the temperature's; the flow losses scale with the density as the
   pressures do), so the trapped air goes as the air: 0.839 and 0.691.
   - Default V8 (no waves): **0.839 and 0.691 within 0.5 %**; VE against the outside unchanged.
   - Economy four (waves in both pipes, whose impedance and density stage 2 still makes at one atmosphere:
     exhaust/duct.fm:347-348): **above the air at its tuned points**, up to +5 to +7 % at 70 kPa and +2 to +3 % at 85
     (N1 measured 0.732 against 0.681 at 5000); at the air within 1 % where the overlap's pressure is negative.
   - Superbike (waves in its intake only): between them, **0 to +4 %** over the air at 70 kPa.
2. **IMEP.**
   - Default V8 and superbike (the reference combustion: heat share 0.60 + 0.20 pPlenum / 101325, burn length growing
     below 0.8 of it): the air times the share's fall (0.963 at 85, 0.923 at 70) and a little burn length: **0.80 to
     0.81 at 85 kPa, 0.61 to 0.63 at 70** (N1's arithmetic), plus the superbike's wave excess.
   - Economy four (Fuels, a constant share; Woschni's walls going as p^0.8 against the charge as p): the trapped air
     times about **0.993 at 85 and 0.985 at 70**.
3. **FMEP.**
   - Default V8 (the reference friction, a curve in speed alone): **1.00**.
   - Economy four (Chen and Flynn, the ring term as the cycle's peak pressure): **-2 to -3.5 % at 85, -4 to -7 % at 70**,
     the least at the highest speed (the speed terms grow).
   - Superbike: whichever friction it carries; if Chen and Flynn, smaller falls than the four's (high speed).
4. **BMEP (the torque).** Below the IMEP's ratio, because friction does not fall with the air (and pumping, net in the
   IMEP, falls only about as the air): torque ratio = (r_IMEP IMEP - r_FMEP FMEP) / (IMEP - FMEP).
   - Default V8: **0.77 to 0.79 at 85, 0.55 to 0.59 at 70**, lower at the higher speeds (friction's share grows).
   - Economy four: **0.82 to 0.83 at 85, 0.66 to 0.69 at 70** (above the V8's: no 1-atm combustion calibration).
   - Superbike: **0.76 to 0.79 at 85, 0.53 to 0.58 at 70** (the reference combustion and a large friction share at
     high speed).
   Why torque is not the air's ratio: the friction's share (none of it but the ring term falls), the pumping against a
   thinner outside (it falls with the air, so it barely moves the ratio), and the reference combustion's calibration by
   one atmosphere (N1: n1-item15-read.md), which takes 4 % at 85 and 8 % at 70 from the two model-0 burns.
5. **The energy ledger** (released - walls - work - (H_out - H_in) - dU, my probe): closes within **1 %** of the fuel at
   every pressure on all three. Nothing in the books reads the outside.

## 1. The mechanical run (22:50 by `date -u`)

Scratch worktree at 3605efe7; `git am` of the ten (clean, tree 779c2716 as stated); `cmake --preset dev` and
`cmake --build --preset dev -j4` from empty: 22:29:27 to 22:35:28, exit 0, 1007 targets.

**The default tier, the ten applied** (`ctest --preset dev`: 3 jobs, nightly excluded): 22:35:36 to 22:49:02, 804.6 s.
**620 of 622 passed; 2 failed, each run once, not re-run:**
- **host.sim.bakes** (test 99, 63.9 s). Three sections fail at the same assertion: tests/host/EngineTest.cpp:1043,
  `REQUIRE( knockLimitCurrent(build, *sim) )`, with expansion false. The sections:
  - "a loaded build plays on no table this service did not see current; a first launch as before" (:1262);
  - "the wait for the edits to rest: the floor, a share of the expected bake at the measured rate, the ceiling" (:1296);
  - "edits a little apart start one bake; one undone during the wait starts none; the service may go while it
    waits" (:1356).
- **ui.build** (test 735, 141.0 s). tests/ui/build/BuildTests.cpp:404, `b.phase == P::resting && b.staleSpark &&
  b.staleCam && !b.setAside`; :406, `tee::ui::bakeStaleLine(b) == "Old tables in use until baked"`; :407,
  `rig.doc->get(kla) < 0.5 && rig.doc->get(cia) < 0.5`.
- My reading, **not yet shown**: both are the baked tables' currency. Stage 1 changes files under sim/, so tables baked
  against 3605efe7's sim may read stale (or a test that expects them stale sees otherwise). To be shown on the unpatched
  base, below, if time allows.
- While this tier ran, my physics probe (section 2) ran on the fourth core, one at a time, 22:38:16 to 22:41:41. Neither
  failure is a timeout.
- The one local edit in the tree (my hidden probe's "default") is not in any test of the default tier.

**X-085 on top** (`git am`, clean: c22f73e6), an incremental build (5 targets), then `tee-tests-core "[air]"`: **all
tests passed (1623 assertions in 8 test cases)**, 22:49:50. **The tier again** (ten plus X-085; nothing else running):
22:49:54 to 23:02:37, 763.1 s. **621 of 622 passed; 1 failed, run once, not re-run:**
- **host.sim.bakes** (test 99): the same assertion, tests/host/EngineTest.cpp:1043, `REQUIRE( knockLimitCurrent(build,
  *sim) )`, false, now in more sections: "an edit keeps the stale tables playing and undone is current at once"
  (:1056), "an edit of a table's axes or meaning sets it aside, and says which field" (:1218), :1262, :1296 and on.
- **ui.build passed** this time (168.4 s). It failed in the first tier, which ran with my probe on the fourth core; it
  did not fail here. I report both runs as they fell: one failure of ui.build in two runs, not shown to be the patch's.
(23:02 to 23:10 by `date -u`) **The base and a bisection**, in a second worktree, each built and the tests alone:
- **3605efe7, nothing applied:** host.sim.bakes and ui.build **both pass** (55.9 s, 23:06:11 to 23:07:07).
- **Commits 1 to 8** (5acfe327, without commit 9's dialsMoved and commit 10): host.sim.bakes **fails**, five times at
  EngineTest.cpp:1043.
- **Commit 1 alone** (872eac4e, the sim/ change): host.sim.bakes **fails**, the same five.
- **Why** (read, then confirmed by the bisection): EngineTest.cpp:1043 is the `ShippedV12` fixture's
  `REQUIRE(knockLimitCurrent(build, *sim))`, commented "as shipped: baked on this program". knockLimitCurrent compares
  the build's stored `ecu.maps.knockLimitKey` with knockLimitKey(build, sim), which mixes in `sim->sourceHash()`
  (host/src/Bake.cpp:913-914, :967-973). Any change under sim/ makes the shipped archetypes' baked tables stale on the
  new program, so every section built on that fixture fails there. **Not a physics fault of stage 1: a landing
  obligation.** When the sim/ commit lands, the shipped builds' knock-limit (and cam) tables must be re-baked on that
  program (the archetypes' generator and cams.py), or host.sim.bakes stays red. The same staleness is my reading of
  ui.build's one failure (BuildTests.cpp:404, "staleSpark && staleCam" expected), not shown.

## 2. The physics (22:50 by `date -u`; the ten applied, before X-085)

My probe (tests/sim/calibration/balance, `[.balance]`) built in the worktree, so it runs the patched sim: full pedal on the
engine dyno, `env.pressure` written as a Spec field, 3 s settle, 1 s measured, 96 kHz, the air at the Spec's 288.15 K.
VE is the fresh charge trapped a cycle over the outside's density (p / (287 x 288.15)). IMEP, FMEP and BMEP are the
telemetry's. The ledger's residual is released - walls - work - (H_out - H_in) - dU, as a share of the energy released.
(The reference burn keeps no fuel book, so on the default V8 the residual is read against the release, not the fuel.)

| build, rpm | p kPa | fresh g/L/cycle | VE (outside) | IMEP | FMEP | BMEP kPa | N m | plenum kPa | ledger |
|---|---|---|---|---|---|---|---|---|---|
| default V8, 2000 | 101.3 / 85 / 70 | 1.028 / 0.855 / 0.698 | 0.873 / 0.866 / 0.858 | 1187 / 938 / 723 | 126 / 126 / 126 | 1048 / 801 / 587 | 480 / 367 / 269 | 101.1 / 84.9 / 69.9 | 0.27 / 0.27 / 0.26 % |
| default V8, 3500 | | 1.090 / 0.913 / 0.748 | 0.926 / 0.925 / 0.920 | 1267 / 1009 / 788 | 157 / 157 / 157 | 1069 / 818 / 602 | 490 / 375 / 276 | 100.4 / 84.2 / 69.5 | 0.28 / 0.29 / 0.32 % |
| default V8, 5000 | | 1.081 / 0.908 / 0.749 | 0.918 / 0.920 / 0.921 | 1250 / 996 / 780 | 197 / 197 / 197 | 967 / 727 / 523 | 443 / 333 / 240 | 99.9 / 84.4 / 68.9 | 0.33 / 0.35 / 0.37 % |
| economy four, 2000 | | 1.020 / 0.859 / 0.709 | 0.832 / 0.835 / 0.837 | 1241 / 1042 / 855 | 120 / 118 / 114 | 1110 / 915 / 734 | 132 / 109 / 88 | 101.8 / 84.8 / 70.0 | 0.13 / 0.14 / 0.15 % |
| economy four, 3500 | | 1.060 / 0.868 / 0.698 | 0.865 / 0.845 / 0.824 | 1339 / 1094 / 874 | 140 / 135 / 130 | 1175 / 939 / 726 | 140 / 112 / 86 | 97.9 / 84.5 / 70.0 | 0.12 / 0.12 / 0.13 % |
| economy four, 5500 | | 1.134 / 0.959 / 0.799 | 0.925 / 0.933 / 0.943 | 1450 / 1221 / 1010 | 182 / 178 / 174 | 1207 / 991 / 789 | 144 / 118 / 94 | 99.4 / 81.7 / 67.0 | 0.12 / 0.12 / 0.13 % |
| superbike, 5000 | | 0.826 / 0.685 / 0.557 | 0.702 / 0.694 / 0.685 | 982 / 768 / 583 | 150 / 145 / 140 | 816 / 609 / 430 | 65 / 48 / 34 | 99.3 / 83.4 / 69.0 | 0.68 / 0.52 / 0.52 % |
| superbike, 9000 | | 1.003 / 0.839 / 0.687 | 0.852 / 0.849 / 0.845 | 1186 / 935 / 721 | 211 / 205 / 198 | 936 / 695 / 491 | 74 / 55 / 39 | 96.4 / 81.6 / 66.8 | 1.52 / 1.61 / 1.63 % |
| superbike, 12500 | | 0.950 / 0.789 / 0.639 | 0.807 / 0.799 / 0.786 | 1098 / 856 / 648 | 275 / 268 / 261 | 759 / 529 / 333 | 60 / 42 / 26 | 95.0 / 79.3 / 63.1 | 1.29 / 1.30 / 1.35 % |

Ratios to 101325 (85 / 70), against the air's 0.839 / 0.691, and my predictions marked:

| build, rpm | fresh | VE | IMEP | FMEP | torque |
|---|---|---|---|---|---|
| V8, 2000 | 0.832 / 0.679 | 0.992 / 0.983 | 0.790 / 0.609 | 1.000 / 1.000 | 0.764 / 0.560 |
| V8, 3500 | 0.838 / 0.686 | 0.998 / 0.993 | 0.797 / 0.622 | 1.000 / 1.000 | 0.765 / 0.563 |
| V8, 5000 | 0.840 / 0.693 | 1.001 / 1.003 | 0.797 / 0.624 | 1.000 / 1.000 | 0.752 / 0.541 |
| four, 2000 | 0.842 / 0.695 | 1.004 / 1.006 | 0.840 / 0.689 | 0.980 / 0.946 | 0.825 / 0.662 |
| four, 3500 | 0.819 / 0.658 | 0.976 / **0.952** | 0.817 / 0.653 | 0.965 / 0.933 | 0.799 / 0.618 |
| four, 5500 | 0.846 / 0.704 | 1.008 / 1.020 | 0.842 / 0.696 | 0.976 / 0.953 | 0.820 / 0.653 |
| superbike, 5000 | 0.829 / 0.674 | 0.988 / 0.976 | 0.782 / 0.593 | 0.964 / 0.929 | 0.745 / 0.526 |
| superbike, 9000 | 0.836 / 0.685 | 0.997 / 0.991 | 0.788 / 0.608 | 0.970 / 0.940 | 0.743 / 0.525 |
| superbike, 12500 | 0.831 / 0.672 | 0.990 / 0.973 | 0.779 / 0.590 | 0.975 / 0.950 | 0.697 / 0.439 |

**Right or wrong:**
1. *Trapped air.* V8: **right at 3500 and 5000** (VE within 0.7 %), **wrong at 2000** (-0.8 % at 85, -1.7 % at 70;
   unexplained, see section 3). Economy four: **wrong**: +0.6 % at 2000, +2.0 % at 5500 (I said +5 to +7 %; N1 had
   +7.5 % at 5000), and **-4.8 % at 3500**, the other sign. Superbike: **wrong**: -0.9 to -2.7 %, not 0 to +4 %.
2. *IMEP.* V8: **right at 70** (0.609 to 0.624 in 0.61 to 0.63), **0.01 low at 85** (0.790 to 0.797 against 0.80 to
   0.81). Superbike: the reference burn's factor on its own air (0.782 to 0.788 / 0.590 to 0.608): **right in form**.
   Economy four: IMEP over the fresh charge 0.998 / 0.989 to 0.992 against my 0.993 / 0.985: **right**.
3. *FMEP.* V8 1.000: **right**. Economy four -2.0 to -3.5 % / -4.7 to -6.7 %: **right**. Superbike: it carries a
   pressure term too, and it falls **as much as or more than the four's** (-2.5 to -3.6 % / -5.0 to -7.1 %): **wrong**.
4. *Torque.* V8 0.752 to 0.765 / 0.541 to 0.563: **slightly low** against 0.77 to 0.79 / 0.55 to 0.59. Economy four
   0.799 to 0.825 / 0.618 to 0.662: **low** against 0.82 to 0.83 / 0.66 to 0.69, by its VE (3500) and friction. Superbike
   0.697 to 0.745 / 0.439 to 0.526: **wrong**, below 0.76 to 0.79 / 0.53 to 0.58. Its friction is a quarter of its IMEP at
   12500 rpm (275 of 1098 kPa), so a falling IMEP over a near-constant friction takes the torque to 0.44 of sea level at 70
   kPa. That is arithmetic; whether the superbike's friction share is right is a separate question.
   Why torque falls below the air: the friction's share (the ring term is all that falls) and, on the two model-0 burns,
   the 1-atm calibration (N1). The pumping falls about as the air and moves nothing.
5. *The ledger.* Closes within 0.4 % of the release on the V8 and 0.15 % on the four at every pressure: **right**. The
   superbike's residual is 0.5 to 1.6 %, **the same at 101325 as at 70000**: not the outside's. Its 9000 and 12500 rows
   are over my 1 % at sea level too: a book of mine this build's reference exhaust or valves miss, to find, not item 15's.

## 3. What reads wrong at altitude, not on stage 2's list (the queue's 21:33 entry: the ducts' impedance and density,
the reference combustion's heat share and burn length, the spark's load reference)

Read in the patched tree (779c2716), and from section 2. No fix.
- **sim/intake/airbox.fm:58**, `const float rho = 1.204f;`: the air box's neck inertance (rho Le / A, :65) and
  compliance (V / (rho c^2), :66) are made at sea level's density. The resonance (temperature only) is right at altitude,
  but the box's impedance stays sea level's, about 1/0.69 too strong at 70 kPa. It is the ducts' fault in a part that is
  not a Duct (the intake's, N1's), so it is not in G's list. **Shown on the superbike** (23:10 by `date -u`): a
  scratch copy of the patched sim with this one line at 70 kPa's density (`1.204f * 0.6909f`, a test, not a fix), the
  superbike at 70000 Pa: the trapped air over sea level's goes from 0.674 to **0.685** at 5000 rpm and from 0.672 to
  **0.697** at 12500, against the air's 0.691. This line is most of the superbike's VE deficit at altitude. Its owner
  (N1, the intake) would take the box's density from the outside, as the ducts' in stage 2.
- **sim/engine.fm:1232**, `intk.qThr = two.mIn / 1.18f;`: a two-stroke's throttle volume flow is its mass flow over
  sea level's density, so at 70 kPa the volume flow (and what the air box and the intake's sound read from it) is
  about 0.69 of what it should be.
- **sim/core/twostroke/cylinder2.fm:263**, `lastCap = 0.1f * sc.vd * 1.18f;`: the two-stroke's first-back column is a
  tenth of the swept volume at sea level's density; at altitude it should hold about 0.69 of that mass.
- **The economy four at 3500 rpm** (VE -4.8 % at 70 kPa, the other sign from its 5500's +2.0 %): consistent with the
  ducts' one-atmosphere impedance (on stage 2's list), whose overstrong waves help where the engine is tuned and hurt
  where it is not. Listed here only because the sign was not predicted (N1 and I both said "only up"). **Tested** (23:10 by `date -u`): a scratch
  copy of the patched sim with duct.fm:347-348 at 70 kPa (`1.4f * 70000.0f`, `1.35f * 70000.0f`: a test of stage 2's
  first lines, not a fix), the four at 70000 Pa: trapped air over sea level's 0.695 to 0.686 at 2000, **0.658 to 0.678**
  at 3500, **0.704 to 0.680** at 5500 (the air 0.691). Both signs mostly go: stage 2's ducts are the cause, as N1 said for
  5500. A remainder of -1 to -2 % is left at every speed (the ducts' other stage-2 lines, :321, :596, :687, slots.fm:1225,
  were not changed in the test; or the box, above).
- **The default V8 at 2000 rpm** (VE -1.7 % at 70 kPa; no waves in its reference parts): unexplained, measured further
  (23:11 by `date -u`): from 101325 to 70000 Pa the charge at intake closing goes 359.5 to 369.3 K (+10 K; 3500 rpm +8 K,
  5000 +9 K) and the residual 0.0585 to 0.0646 (+0.6 points), the plenum's heated air staying at 305 K: the extra heat is
  taken in the cylinder. The residual's mixing explains some 3 to 4 K. The V8 runs the reference walls (engine.wallHeat
  0, "a fixed share of heat lost"), not Woschni's, so the physical p^-0.2 (about +4 K) is not its law; where its +10 K
  comes from is not found. No site named. One candidate
  read, not measured: the intake's charge heating (intake.fm:184 to 187), whose NTU goes as (mass / mRef)^-0.2 with mRef
  a fixed flow; at 0.69 of the mass the heating rises some 8 %, which is the physical form (a heat transfer coefficient
  as the mass flux to the 0.8), so it may be right.
- Not wrong, checked: intake.fm:185's mRef and engine.fm:1017's (flow scales), valvetrain/bench.fm:23 (the bench's
  standard air), the compressor's corrected flow in boost/machine.fm (standard air by definition).

## Done and not done (23:11 by `date -u`)

1. **Done, the mechanical run:** both patches apply clean and checksum; the ten give tree 779c2716; the tier 620 of 622
   with the ten, 621 of 622 with X-085 on top; [air] 8 of 8 (1623 assertions); host.sim.bakes bisected to commit 1, a
   re-bake owed on landing (the shipped tables are keyed on the program's hash), not a physics fault.
2. **Done, the physics:** three builds, three pressures, three speeds; IMEP, FMEP, ledger mostly as predicted; the
   trapped air's predictions wrong in three places, two of them now traced (the four: the ducts, stage 2; the superbike:
   airbox.fm:58, not on stage 2's list).
3. **Named, not on stage 2's list:** airbox.fm:58 (shown), engine.fm:1232 and cylinder2.fm:263 (the two-stroke's 1.18,
   read, not measured).
4. **Not done:** the V8's +10 K at intake closing (unexplained); ui.build's one failure in two runs (not shown to be the
   patch's or the bake's); the superbike's ledger residual of 1.3 to 1.6 % at sea level (a book of mine, not item 15).
5. **Nothing landed:** the scratch trees and their one-line test edits stay in my scratchpad; only this page is pushed.

## 4. N1's overrun mends, reviewed independently (the lead's 22:55; 23:22 by `date -u`)

docs/handoffs/patches/n1-overrun-mends.patch (sha256 c2d7ca5f...), two commits, `git am` clean on the ten + X-085
(c22f73e6): 6728adfc (i), cde190dd (ii). Built (dev, incremental). (The lead's message reached me at 23:12.)
- **tee-tests-ecu, whole:** all tests passed, 10627 assertions in 24 test cases.
- **tee-tests-core, whole:** 774453 assertions, 774450 passed, 3 failed as expected (the marked ones); exit 0.
- **The null** (`[.simhash]`, TEE_SIMHASH_PARTS=1, one binary, frozen copies of the ten + X-085's sim and the mended
  sim): **306 of 306 identical** (diff of the rad/s lines empty; both "All tests passed (86905 assertions)"; 23:12:45 to
  23:18:13). N1's 167 is the count without the parts.
- **Each mend broken by hand once** (scratch, restored after):
  - (i) broken alone (`lateBurn = false` at combustion.fm:395): **neither case fails** (69 assertions, 2 cases pass).
    With (ii) in, the overrun's toll already sends fuel to the pipe, so "the pipe burns in every lift" holds without
    (i). (i) is not guarded alone.
  - (i) and (ii) both broken: the pipe case fails at OverrunSparkTest.cpp:67, :68, :69, :70.
  - (ii)'s burned line broken alone (`burned = lit`, the toll counted as burned, charge1.fm:90): **the balance case
    passes**: the books stay consistent, the fuel moved from "toll" to "burned". The case checks the fuel's bookkeeping,
    not that the fuel counted burned matches the heat released.
  - (ii)'s toll tally dropped (combustion.fm:426): the balance case **fails** at OverrunSparkTest.cpp:123 (1 of 58).
- **The balance by my own sum, on economy-four-15** (the case's own settings, the build swapped): mixed 5828.92 mg;
  burned 5380.48 + toll out 0.03 + to the pipe 174.03 + flushed 274.33 + held 5.09 = 5833.96 mg: **+0.09 %**, inside the
  case's 0.1 %. On this build the toll is near nil (its charges barely dilute), so the toll term is exercised less than
  on the V8 (1579 mg).
- **Not run:** the default tier on the mended tree (time); N1 ran none either.
- **[air] on the mended tree** (23:23): all tests passed, 1623 assertions in 8 test cases.
- **The lead's find, confirmed by my read:** Combustion's `fuelMixed`, `fuelBurned` and `fuelToll` ("since the
  reset", combustion.fm:75-77) are only added to (:424-426), never zeroed. My economy-four sum ran on a fresh player, so
  it is unaffected. Two further points for N1: they are floats summed over a whole run (a kilogram scale at one sample's
  milligrams: they lose the small terms over minutes), and the balance case would see a non-zeroed carry-over only if
  it ran after another case on the kept player.
- **The ruling (the lead, 23:13):** they ride the next sim window with G's item 17, not tonight's. My verdict below
  stands for that window.
- **Would I let it ride (the next window):** **yes**. No shipped build moves (306 of 306), both test binaries pass whole, and the
  balance closes on a second build. Two weaknesses, for a follow-up, not a block: (i) has no case of its own (assert the
  overrun charges' spark, lit after the top as N1 measured 9 to 18 deg, not only the pipe's energy); (ii)'s case cannot
  see the toll counted as burned (a check that the fuel burned matches the heat released would).

## 5. The twelfth commit (the reference burn's heat share read as pPlenum / outside()): predictions, 23:22 by `date -u`, before it is up

1. **At 101325, against the ten, my three builds bit for bit:** identical. outside() returns spec.env.pressure, whose
   default is 101325.0f, so pPlenum / outside() is the same float division as pPlenum / 101325.
2. **At 80 kPa, a build without wallHeat (the default V8; the superbike too), IMEP per unit of trapped air against sea
   level:** wide open, pPlenum / outside() stays near 1 at 80 kPa as at sea level, so the share is the same: **within 1 %**
   (was about 0.94 in section 2's 85 and 70 kPa reading: IMEP 0.790 over fresh 0.832 = 0.95 at 85 kPa on the V8 at 2000).
   The burn length stays absolute (44 + 11 max(0.8 - pPlenum / 101325, 0)): at 80 kPa pPlenum / 101325 is about 0.78, so
   0.2 deg longer: negligible. At 70 kPa it would be about 1.2 deg (some 1 % of IMEP), the one part left.
3. **Torque at 80 kPa:** then about the air's ratio times the indicated share left after friction: the V8's 0.79 air
   ratio gives about 0.76 at 3500 (friction unchanged on its reference curve).

**Measured** (23:33 by `date -u`): commit 11 of the new file (7f3eeb74..., "combustion: the reference walls' share reads
the load") applied alone (`git apply`, sim/ only) onto a frozen copy of the ten + X-085's sim, my probe's binary,
`BAL_SIM`. IMEP per unit of trapped fresh air (kPa per g/L/cycle):

| build, rpm | 101325 before / after | 80000 before | 80000 after | after against sea level |
|---|---|---|---|---|
| default V8, 3500 | 1162.6 / 1162.6 | 1088.0 (-6.4 %) | 1142.6 | **-1.7 %** |
| superbike, 9000 | 1182.4 / 1182.4 | 1095.0 (-7.4 %) | 1149.3 | **-2.8 %** |

At 101325 nothing moves to the probe's printed digits (not a bit hash). **My "within 1 %" was wrong on both**: the V8 is
inside the lead's 2 %, the superbike is not. The rest is more than the burn length's 0.2 deg I allowed; not found
tonight. Torque at 80 kPa: V8 341.0 to 362.3 N m (0.739 of sea level), superbike 49.7 to 53.0 (0.713).

## Five lines (23:3x by `date -u`; stopped)

1. **Done:** the ten's mechanical run (620/622; the two reds the bake's currency, bisected to commit 1); with X-085
   621/622 and [air] 8/8.
2. **Done:** the physics on three builds at three pressures (predictions pushed first; IMEP, FMEP, ledger mostly right;
   trapped air wrong in three places, two traced: the ducts and airbox.fm:58).
3. **Done:** N1's overrun mends reviewed (null 306/306, ecu and core whole pass, balance +0.09 % on the economy four;
   (i) not guarded alone; ride next window).
4. **Done, the walls commit:** IMEP per gram at 80 kPa from -6.4 % to -1.7 % (V8) and -7.4 % to -2.8 % (superbike); the
   superbike's -2.8 % is outside 2 %, cause not found.
5. **Not done:** the V8's +10 K at intake closing; the superbike's remaining 2.8 %; ui.build's one red (not seen by the
   lead); the eleven's full bit-compare by hash (probe digits only). Scratch trees stay local.
