# The next sim window's stack (D, the integrator, holding it for the lead; from 21 Dec, 16:5x UTC)

The lead's ruling of 21 Dec, 16:51: the order below. I build the stack in my own tree on the working branch's tip as
each owner's file arrives, and keep this table. **Nothing under sim/ is pushed before the lead's word and the owner's
permission** (the lead is asking the owner: either this session pushes again, or each owner pushes its own commits in
this order while I check each landed tree against the stack).

The base is 694da7ce (sim tree 1ff0fce0, unchanged since item 15). Checks were made in a scratch worktree with
`git apply --check` (each file alone) and `git am` (in order).

## The table

| # | file (sha256 as it stands) | owner | applies | read by | null at the default, or what moves | measured by |
|---|---|---|---|---|---|---|
| 1 | i-bore-cap.patch (31bb2acf, second version), 1 commit | D | alone and first; tree 9e93c435 on 694da7ce | T (two-strokes out of reach, measured), N1 (GO on both sites; its mutation is now a case) | 0 of 306 move on 694da7ce | D |
| 2 | g-item17-x060.patch (1d86aeaf), 3 commits | G | after 1 | D read G's hunks in D's files (10 Dec) | **83 of 306 move** (valveSolve defaults to 1: every exhaust-builder build); not X-089's cure (D, 17:1x) | D |
| 3 | g-item15-stage2.patch (8288e93f), 1 commit | G | after 2 only (alone: duct.fm:674 fails) | D (the allow lines) | 0 of 306 move against 2 | D |
| 3a | D's lint-air.allow commit (2 in, 6 out) | D | after 3 | — | none (a lint file) | — |
| 4 | t-item15-stage2.patch (a5274227), 5 commits | T | after 3 | — | 0 of 306 move against 3 | D |
| 5 | n1-overrun-mends.patch (fc0da041), 2 commits | N1 | after 4 | — | N1: 167 builds and 139 parts unchanged | N1 |
| 6 | g-n1-mend-iii.patch (50b812f2), 1 commit | G (N1's mend) | **conflicts** after 2, at tests/sim/exhaust/harness.fm:42 | — | — | — |
| 7 | k-item19.patch (5c335ba9), 4 commits | K | alone yes; **commit 4 conflicts** at engine.fm:1014 after 4 and after 8 | D's redRpm list (ruled) | moves the three governed diesels, by design | K |
| 8 | n2-item20.patch (bbfcd420), 1 commit | N2 | alone yes; the same lines as 7's commit 4 | — | moves the three governed diesels | N2 |
| 9 | m-di-fuelcut.patch (d4446bfe), 1 commit (M, 21 Dec 17:00) | M | applies on 694da7ce and after 1-5 and 8 (checked) | — | M: nothing moves at the default (voices.model 0); of 34 renders, first.json's free rev moves from 6.253 s (DI, voices.model 1); audio only, so P's bake sees the same numbers | M |
| 10 | d2-droop-flag.patch (5bd5ea98), 1 commit (D2, 21 Dec 17:14) | D2 | on 694da7ce, and last in the stack (checked) | — | D2: sound, speed and torque 0 of 167; the flag and the lamp move on governed diesels, and host's Predict marks their points from the band's start (1906 rpm on the v8 truck) as limited; no governed diesel carries baked data; its case fails without it at GovernorTest.cpp:325 | D2 |
| — | N1's air-box loop cure (X-089) | N1 | no patch yet; lands when written | — | — | — |
| — | X-090, recover() | D | no patch yet; lands when written | — | — | — |

**Owed, by owner** (asked on 21 Dec unless marked):
- **G:**
  - stage 2 rebased on 1 and 2, with the recompute-on-write ruled on 10 Dec (the patch takes z, rho and nu at
    configure only);
  - (iii) rebased on 2;
  - the cap's read.
- **T:** stage 2 rebased after G's new file; whether a two-stroke reads the valve head or the runners (the cap's reach).
- **M:** done (17:00): the fuel-cut as a commit, d4446bfe.
- **D2:** done (17:14): the flag as a patch, 5bd5ea98; item 21 confirmed current (content, beside P's bake).
- **K, N2, N1, P:** to be woken when the four above are in (the lead's limit: four at a time):
  - K: item 19's commit 4 rebased on the stack;
  - N2: item 20 after it;
  - N1: the overrun mends confirmed on the stack, and the cap's read;
  - P: the re-bake, once at the end, with what moves values (7, 8, 9).

**Not in this stack:**
- **d2-item21-fuel-curves.patch (5c818ac0):** content only, three diesel builds, ruled ACCEPTED on 10 Dec. It goes beside
  P's bake.
- **n1-pops-seam.patch:** has already landed (991a00d3, 2470f87c, 682ba1fe).
- **n1-predict-stage.patch (25 Nov):** host/ and tests only, and doesn't apply on the tip. N1 to say.

**Bake keys:** every file under sim/ moves all of them. P re-bakes ONCE at the end of the window. Values move for 7, 8 and
9, and for 2, 3 and 4 if the measurements running now say so: a value said not to move that does is a finding to the
lead before anything else.

## The bore cap on 694da7ce: its second version (the lead's ruling of 16:58)

**What changed from the first version:**
- **T's read:** a two-stroke reads none of the three, measured on the mx125 with all three at 200 mm. So on a two-stroke
  `tel.valve.heldAtBore` and `boreRaised`'s 4 are 0 (engine.fm's telemetry, `cycleUse != 0`), with a case.
- **N1's mutation, now a case:** the valves' mass taken from the stated diameter (lab.fm:398) passed the first version's
  cases. The new case compares the held head's float speed, with a 60 kN/m spring, to the same build stated exactly at
  its bore, equal to the bit: 670.7262 rad/s both.

**The file:** `i-bore-cap.patch`, sha256 31bb2acf74405198b90e67af84f364a56f4f463aa3fcea92759c51447a3dae64. 267 lines,
6 files, +126 −6. `git am` on 694da7ce gives tree 9e93c4356ca881f467addff1cb66f5f180157742 (checked in a clean
worktree). Lint ok (628 sources).

**Its case:** BoreCapTest, 4 cases, 85 assertions, green. The breaks:

| break | fails |
|---|---|
| the caps out (the two `fminf`s in area.fm and the one in intake.fm) | :36, :37, :38 and :102 |
| N1's mutation, the mass from the stated diameter (dInAsk) | :102 (554.5914 against 670.7262 rad/s) |
| T's zeroing out | :69 and :70 |

**The null on 694da7ce:** `[.simhash]` with the parts, 306 builds, the tip against the tip with the cap: **0 differ**,
both passed (86905 assertions each). This ran on the first version; the second adds only telemetry zeroing on
two-strokes, which no hash reads.

**The nightly's four fuzz tests** (`tee-fuzz --seeds 100-299 --seconds 10`, corners and random; the tip 694da7ce against
the tip with the cap; 800 runs, four at a time on one machine; ended 17:06 UTC):
- **The only seed whose verdict changes is corners 200: it fails on the tip and passes with the cap.**
- Corners 205 (X-039: 1319 restarts at 0.27 s) fails on both.
- Random 136 fails the cost check on both (5.3 R on the tip, 4.8 R with the cap).
- Random 104, which failed the cost check on both trees on 17 Dec, passes on both today (3.9 and 3.5 R). The cost check
  reads wall time, here with four runs sharing the machine.

## The stack's own null, as it grows (`[.simhash]` with the parts, 306 builds, one binary; 21 Dec, ended 17:14 UTC)

- **The cap + item 17 against the cap: 83 of 306 differ.** Item 17's `exhaust.valveSolve` defaults to 1 ("solved to
  convergence (the default)"), so every build that runs the exhaust builder changes. That's by its design; it was not
  measured before tonight. **P's re-bake sees new VALUES for these 83:**
  `archetypes/air-cooled-flat-six-36`, `archetypes/big-block-74-pushrod-v8`, `archetypes/big-bore-70-pushrod-v8`, `archetypes/boxer-four-turbo-unequal`, `archetypes/diesel-20-common-rail`, `archetypes/economy-four-15`, `archetypes/flat-plane-v8-39-twin-turbo`, `archetypes/flat-plane-v8-45`, `archetypes/four-cam-v8-50`, `archetypes/hot-hatch-16-16v`, `archetypes/inline-five-turbo-rally`, `archetypes/kei-660-triple-turbo`, `archetypes/pickup-diesel-67-inline-six`, `archetypes/pushrod-v6-38`, `archetypes/rotary-twin-13`, `archetypes/rotary-twin-na-side-port`, `archetypes/small-block-57-carb`, `archetypes/straight-six-32-high-rev`, `archetypes/straight-six-twin-turbo-30`, `archetypes/supercharged-v8-62`, `archetypes/three-cylinder-10-turbo`, `archetypes/tractor-15-inline-six`, `archetypes/turbo-four-20-gdi`, `archetypes/twin-cam-roadster-18`, `archetypes/twin-turbo-hot-vee-v8-40`, `archetypes/two-stage-cam-20`, `archetypes/v10-52`, `archetypes/v12-65`, `archetypes/v6-35-na`, `archetypes/v6-35-twin-turbo-pickup`, `archetypes/vr6-28`, `combo/findings/x029-rotary-tiny-primary`, `combo/pack/large-diesel-all`, `combo/pack/small-four-all`, `combo/pack/turbo-six-all`, `combo/pack/turbo-v8-dual-all`, `combo/pack/v8-all`, `exhausts/dual-x-resonated-valved`, `exhausts/four-4-2-1`, `exhausts/glasspack-straight-through`, `exhausts/log-manifold`, `exhausts/reference-topology`, `exhausts/straight-pipes`, `exhausts/v8-180-degree`, `exhausts/zoomies`, `first`, `parts/engines/air-cooled-flat-six-36`, `parts/engines/big-block-74-pushrod-v8`, `parts/engines/big-bore-70-pushrod-v8`, `parts/engines/boxer-four-turbo-unequal`, `parts/engines/diesel-20-common-rail`, `parts/engines/economy-four-15`, `parts/engines/flat-plane-v8-39-twin-turbo`, `parts/engines/flat-plane-v8-45`, `parts/engines/four-cam-v8-50`, `parts/engines/hot-hatch-16-16v`, `parts/engines/inline-five-turbo-rally`, `parts/engines/kei-660-triple-turbo`, `parts/engines/pickup-diesel-67-inline-six`, `parts/engines/pushrod-v6-38`, `parts/engines/rotary-twin-13`, `parts/engines/rotary-twin-na-side-port`, `parts/engines/small-block-57-carb`, `parts/engines/straight-six-32-high-rev`, `parts/engines/straight-six-twin-turbo-30`, `parts/engines/supercharged-v8-62`, `parts/engines/three-cylinder-10-turbo`, `parts/engines/tractor-15-inline-six`, `parts/engines/turbo-four-20-gdi`, `parts/engines/twin-cam-roadster-18`, `parts/engines/twin-turbo-hot-vee-v8-40`, `parts/engines/two-stage-cam-20`, `parts/engines/v10-52`, `parts/engines/v12-65`, `parts/engines/v6-35-na`, `parts/engines/v6-35-twin-turbo-pickup`, `parts/engines/vr6-28`, `parts/exhausts/h-pipe-dual`, `parts/exhausts/long-tube-x-pipe`, `parts/exhausts/open-race`, `parts/exhausts/sport-cat-back`, `parts/exhausts/stock-quiet`, `parts/exhausts/truck-stack`.
- **+ G's stage 2 against that: 0 of 306.**
- **+ T's stage 2 against that: 0 of 306.**
- All runs passed (86905 assertions each).

**Item 17 is not X-089's cure** (the tip + item 17, no cap): the reduction fails (1085 restarts, 2.64 s); corner 200 fails
under drives 200 (781 restarts at 110 kPa), 203, 204 and 215 at both pressures. N1's per-sample bound on the intake
valve's flow goes after item 17.

## THE ORDER AS RULED AT 17:24 (the lead): the nulls first, the value-movers where their tables can be read

My tree, branch `stack` on 694da7ce, built in order from the files on the branch:

| step | file (sha256) | applies | sim tree |
|---|---|---|---|
| 1 | i-bore-cap.patch (31bb2acf) | yes | — |
| 2 | item15-stage2-029.patch (3ff1363d), 7 commits: G's stage 2, T's five, G's wall mend | yes, on the cap's second version (tree a148ac6d; G's 0d8b315d is on the cap's first) | — |
| 3 | i-lint-air-stage2.patch: my lint-air.allow commit (the xf line and Duct's guard in; nu, z, rho, gk and slots.fm's kap out; no stale entry left) | yes; lint ok (630 sources) | 57cce67a |
| 4 | n1-overrun-mends.patch (fc0da041) | yes | 1b328946 |
| 5 | g-n1-mend-iii.patch (50b812f2): no longer needs item 17 under it | yes | aec80b64 |
| 6 | k-item19.patch (5c335ba9) | **commit 4 conflicts at engine.fm:1230** (T's lines): K is rebasing | — |
| 7 | n2-item20.patch (bbfcd420) | yes without 6; conflicts after 6 (the same mRef lines): N2 rebases on K's | a791ec75 (without 6) |
| 8 | m-di-fuelcut.patch (d4446bfe) | yes | c96487d4 |
| 9 | d2-droop-flag.patch (5bd5ea98) | yes | 08107271 |
| 10 | item 17 refreshed on stage 2 (G, a -029 file to come), then N1's bound on the intake valve on top | owed | — |
| last | P's re-bake, with `[soak]` | — | — |

**Until P's re-bake,** `host.sim.bakes` (EngineTest.cpp:1089, the shipped V12's knock bake keyed on the sim's hash) is red
on every step: expected, and nothing reads as green before P's step.

**The 306 `[.simhash]` at each step** (with the parts, one binary, each step against the one before; all runs passed;
ended 18:01 UTC):

| step | builds that move | which |
|---|---|---|
| 1-3: cap + G's stage 2 (029) + my allow commit, against the cap | 0 | — |
| 4: N1's overrun mends | 0 | — |
| 5: G's (iii) | 0 | — |
| 7: item 20 (on the stack without 19) | 6 | the six governed reference-boost diesels: diesel-marine-v12, diesel-mechanical-classic, diesel-pickup-tuned, diesel-v8-truck, truck-15l-six, truck-15l-six-bobtail (as N2 said) |
| 8: M's DI fuel-cut | **11** | **first** and ten archetypes: flat-plane-v8-39-twin-turbo, flat-plane-v8-45, four-cam-v8-50, straight-six-twin-turbo-30, three-cylinder-10-turbo, turbo-four-20-gdi, twin-turbo-hot-vee-v8-40, v10-52, v12-65, v6-35-twin-turbo-pickup |
| 9: D2's flag | 0 | — |

**A finding, to the lead and to M:** M's statement was "nothing at the default", having measured the 17 shipped builds,
where only first.json moved. But the ten archetypes above state `voices.model` "Voices" and `fuel.direct` 1 (read from the
build files), so their sound under the cut changes too. That is the change M intends; it is 10 builds more than said. **M confirmed (18:02):** the 11 are exactly the builds in content/ with
voices.model Voices and direct injection, all intended, and the change is audio only by the code. On my side, the final
speed printed for each of the 306 runs is identical before and after M's commit, the 11 included. M corrects M's page.

**Item 19 (K's k-item19-029.patch, e9a623a5):** applies after step 5 in my tree (sim tree 159aa01e). Item 20 then
conflicts at engine.fm:1015, and N2 is rebasing on it. Its own `[.simhash]` is running.

**Item 17's table** (G, 17:46): with valveSolve 0, 83 of 83 identical to the tree without item 17. With 1: the medians are
−0.01 % peak torque and −0.28 % peak power; 19 builds move over 1 %, the largest the boxer turbo four (+5.4 % peak power)
and the big-bore 7.0 V8 (−2.8 %). No stall, restart or invalid point; knock-limited points ±1 on four builds. It lands
only when the lead has read it.

## Items 19 and 20 in their place (21 Dec, 18:1x UTC)

- **k-item19-029.patch** (K, e9a623a5), 4 commits, after G's (iii): applies; sim tree 159aa01e. GearsTest (K's run): 16 cases,
  9965 assertions, pass.
  - `[.simhash]` against step 5: **0 of 306.** The null run is 3 s free (idle, full pedal, lift); no governed diesel
    reaches its cap in it, and the mend (B) moves only the limiter, the shift points and what is shown. So this is a null
    by this measure, not a proof that the cap is inert; GearsTest covers the cap.
- **n2-item20-029.patch** (N2, c8666371), 1 commit, after item 19: applies.
  - `[.simhash]` against item 19: **exactly the six governed reference-boost diesels** (diesel-marine-v12,
    diesel-mechanical-classic, diesel-pickup-tuned, diesel-v8-truck, truck-15l-six, truck-15l-six-bobtail).
  - N2's figures: the V8 truck at 1200 rpm, 2703.06 N m / 106.0 kPa with item 19 + (B), and 3137.3 / 140.0 with item 20
    (+16.1 %). The case passes with item 20 (0.984) and fails without it (0.841).
- M's fuel-cut and D2's flag apply after them. **The whole stack, 19 commits on 694da7ce: lint ok (633 sources).**
- **Left for the window:** item 17 refreshed on stage 2 (G); N1's bound on the intake valve (on item 17); P's re-bake last.

## Item 17 and N1's bound at the end of the stack (21 Dec, 18:4x-19:0x UTC)

- **g-item17-x060-029.patch** (G, 87c5e845), 3 commits, after D2's flag: applies.
  - `[.simhash]` against D2's step: **83 of 306 move, the same 83 as in the old order** (0 names differ).
  - (A first comparison read 63: my error. I had taken the base two commits back, inside item 17's own three. Corrected
    against D2's commit itself.)
  - G's impact table: item17-impact.md and item17-impact-83.csv.
- **n1-x089-bound.patch** (N1, c0a26050), 1 commit, after item 17: applies.
  - `[.simhash]` against item 17: **0 of 306.**
  - On the full stack (sim tree e87f4bd7): the reduction (seed 200) and corner 200 at 110 kPa under drives 200, 203, 204
    and 215 all pass. The cap alone already holds these.
  - **X's multi-valve matrix** (4 or 5 intake valves held at the bore on 30 cc cylinders: 158 of 384 FAILED with the cap
    alone): my prediction that c0a26050 cures all 158 was **WRONG** by N1's own run (v5 at drive 200; v4 bs 2 at drives 200
    and 201 still fail). N1 is revising (the linearisation should use max(p, pq)). X runs the 384 + 128 on this stack
    with N1's revised file.
- **x-089-after-cap.patch** (X, 6e00f88d), tests only: applies after N1's bound. It's the last code step before P's
  re-bake, as X agrees.
- The whole stack: 23 commits on 694da7ce, lint ok (635 sources).

## N1's revised bound in place (21 Dec, 19:0x UTC)

- **n1-x089-bound-029.patch** (N1, 3c2c10b3) replaces c0a26050 after item 17. The bound is now taken at max(p, pq).
  - It applies, then x-089-after-cap.patch after it. **Lint ok (635 sources). The stack is 24 commits; sim tree b806e734.**
  - `[.simhash]` against item 17: **0 of 306.**
  - In place: the reduction (seed 200) and corner 200 under drives 200, 203, 204 and 215, at both 110 kPa and 101325:
    **all 9 ok.**
  - N1: ValveStepTest 4 cases, 196 assertions; its break fails 7.
  - **Open, not this file's (N1):** 13 of X's 384 still fail (5 valves, portIn 2, bs 2: the ITB runners pumping up while
    cranking, the cylinder held). X's 384 + 128 on this stack follow from X.
- **Left before the window:** X's matrix on this stack, the owner's word on the push, and P's re-bake last.

## N1's ITB books (21 Dec, 19:2x UTC)

- **n1-itb-books-029.patch** (N1, a8d3983d), 1 commit (engine.fm, intake.fm, a module case), after n1-x089-bound-029; then
  x-089-after-cap. **25 commits; lint ok (636 sources).**
  - engine.fm (mine): read and taken. Each runner's stiffening excess (qIa − qI) is summed beside qi[] and handed back
    through Intake::given; nothing else moves.
  - `[.simhash]` against N1's bound: **exactly 22 of 306**, all ITB builds; the other 284 are identical. The 22: 19 bikes
    (the six bike-* and thirteen engines/bike-*), straight-six-32-high-rev (archetype and part) and
    x022-supercharger-itb-small-charge. A correction with a table, under the lead's ruling of 19:02; P's re-bake sees
    new values for these 22.

### N1's table measured a second time (D, 21 Dec 19:4x UTC; the lead's ruling of 19:17)

G's probe (docs/handoffs/probes/g-impact-probe.cpp.txt, built once, run on two frozen sim trees: the stack with N1's bound,
and the same with the ITB books; valveSolve at its default 1).

| build | measure | before | after | change | N1's table |
|---|---|---|---|---|---|
| bike-supersport-600 | peak torque | 42.87 N m @ 11773 | 43.58 @ 11773 | +1.66 % | +1.7 % |
| | peak power | 64.87 kW | 65.13 kW | +0.40 % | — |
| | idle | 1505.5 rpm, 77.24 kPa, −25.58 dB | 1502.7 rpm, 77.11 kPa, −23.63 dB | −2.8 rpm, −0.12 kPa, **+1.95 dB** | +1.95 dB |
| engines/bike-single | peak torque | 28.45 N m @ 3727 | 28.47 @ 3727 | +0.07 % | — |
| | peak power | 24.04 kW | 24.73 kW | **+2.87 %** | +2.9 % |
| | idle | 1506.5 rpm, 67.35 kPa, −32.06 dB | 1513.1 rpm, 66.97 kPa, −31.90 dB | **+6.6 rpm**, **−0.38 kPa**, +0.16 dB | +6.6 rpm, −0.38 kPa |
| archetypes/straight-six-32-high-rev | peak torque | 322.04 N m @ 6482 | 319.68 @ 6482 | −0.73 % | — |
| | peak power | 229.77 kW | 229.35 kW | −0.18 % | — |
| | idle | 1095.5 rpm, 40.87 kPa, −26.86 dB | 1095.0 rpm, 40.88 kPa, −26.85 dB | −0.5 rpm, +0.01 kPa, +0.01 dB | — |

- No stall, fault or limited point on either tree.
- The straight six's knock-limited points are 4 on both.
- **Where N1's table gives the same build and measure, the two measurements agree to the printed digit.**
- The overrun's manifold (N1's second probe) was not re-measured.

## The restack without item 17 (the lead's ruling of 21 Dec 20:05 UTC)

Item 17 lands only with the cylinder's hold on the exhaust side (G and N1), last. Everything else is stacked first.
D's scratch branch **stack6** (/home/user/i15). The first eight steps are the same commits as stack5. Then N1's two
commits and X's test commit are cherry-picked straight onto D2's commit b318d675; **all three apply clean**.

| # | step | commit on stack6 | `[.simhash]` against the step before |
|---|---|---|---|
| 1 | the bore cap | 0fa34260 | 0 |
| 2 | item 15 stage 2 (G, T) + D's lint-air.allow | …21560d08 | 0 |
| 3 | N1's overrun mends (i), (ii) | ceaa34b9 | 0 |
| 4 | G's (iii) | 5bf20fbe | 0 |
| 5 | item 19 (K, 4 commits) | be09dbde | 0 (the 3 s run doesn't reach a governed cap) |
| 6 | item 20 (N2) | b02150d9 | the 6 governed diesels |
| 7 | M's fuel cut | ed85a336 | 11, audio only |
| 8 | D2's droop flag | b318d675 | 0 |
| 9 | N1's INTAKE bound, without item 17 | d2057fd6 | **0 of 306** |
| 10 | N1's ITB books, without item 17 | 1b425137 | **22 of 306: the same 22 builds as on item 17** |
| 11 | X's test commit (X-089 leaves Known.h) | 4ef454db | tests only |
| — | item 17 + the exhaust hold | not filed yet | — |

Predictions, written before measuring: 0, the same 22, and the tip against stack5's tip exactly item 17's 83. **All
three held.**
- The tip of stack6 against the tip of stack5 (which had item 17 under N1's two commits): **83 of 306**. This is exactly
  item 17's 83 set (the old order and the 029 order). Two of the 83 are also in the ITB 22:
  straight-six-32-high-rev (archetype and part).
- The X-089 cases on stack6, by tee-fuzz on the frozen tree: the reduction (seed 200) and corner 200 under drives 200,
  203, 204 and 215, at 110 kPa and at 101325. **All 9 ok.** So without item 17, the cap and N1's intake bound hold X-089.
- lint ok (635 sources: item 17's test leaves with it).

### Suites on stack6 (21 Dec 20:2x UTC)

- Passed: intake, diesel, boost, calib-boost, ecu, sound, twostroke, bike.
- combustion: 2 failed **as expected** (its [!shouldfail] cases).
- **core: 6 failed.** All 6 are in GearsTest.cpp:189 and :190, in "Item 19's mend: the capped diesels' air path is the
  uncapped one's" (K's case, from be09dbde).
  - The case pins each capped diesel's torque and boost at 1200 rpm, full pedal, to values measured before item 20.
  - Item 20 moves exactly that air path: it matches a governed diesel's reference turbo at its rated speed.
  - Measured with the same binary on the frozen trees:

| tree | diesel-v8-truck | diesel-mechanical-classic | diesel-marine-v12 | the case |
|---|---|---|---|---|
| item 19 (ky-k19) | 2125.57 N m, 163973 Pa | 1618.72, 150146 | 2145.16, 149193 | passes |
| item 20 (ky-n20) | 2382.02, 183628 | 1712.54, 157738 | 2488.95, 169313 | fails 6 |
| stack6's tip | 2382.02, 183628 | 1712.54, 157738 | 2488.95, 169313 | fails 6 |

  - The failure comes from item 20 against item 19's case. **It was on stack5 too**: the [.simhash] chain can't see it,
    and I didn't run the core suite at step 6. It is not made by the restack.
  - The case's claim (the cap doesn't move the air path) still holds on item 20; only its pinned numbers are pre-item-20.
    Two ways to mend it, for the owners (K, N2) and the lead:
    - re-pin the three pairs to item 20's values (above) in item 20's commit;
    - or make the case pair each diesel with its own uncapped twin on the same tree.
- valvetrain (18 cases) and exhaust (44 cases): passed.
- combo: its full suite runs longer than my 30-minute limit, so it was not run whole. Run alone, and passed:
  - X-089's reduction case (8 assertions);
  - the nightly X-089 case (67 assertions);
  - [fast-1], which holds the silent-Known.h count after X's commit (13 cases, 216 assertions).
  X's 384 + 128 acceptance runs on stack6 follow from X.

### stack7: the stack from the filed patches (21 Dec, 21:2x UTC)

X withdrew x-089-after-cap.patch and filed three test commits in its place (tests/sim/combo only):
x-089-cap after the cap, x-089-bound after the bound, and x-089-cure after the books. N1 filed the -noi17 patches.
D's **stack7** is built from the files on the branch, in X's order:

> 694da7ce, the cap, x-089-cap, item 15 stage 2 … D2 (the same commits as stack6), n1-x089-bound-noi17, x-089-bound,
> n1-itb-books-noi17, x-089-cure.

That is **24 commits**.

- **The whole tree is 6a4279f7, the same as X's built tree, to the bit.** The sim tree is 9be9960e. It equals stack6's,
  where I cherry-picked N1's -029 commits, so N1's -noi17 sim is byte-identical to my picks.
- lint ok (635 sources). combo [fast]: 25 cases, 310 assertions, passed.
- The three X-089 combo cases pass: the reduction (8 assertions), the reduction and corner 200 (67), and the
  multi-valve heads at the bore (336).
- **X's matrix, without item 17:**
  - X: the stack with the bound fails 13 of 384; with the books 0.
  - N1, on base + bound + books: 384 of 384 ok.
- Still open:
  - item 19's pinned case against item 20 (core, 6 checks; above);
  - item 17 with the exhaust hold, last;
  - the owner's word on the push;
  - P's re-bake.

### Suites at every value-moving step of stack7 (the lead's rule of 21 Dec 21:12; run 21:21–22:30 UTC)

At each step: core, combo [fast], and the suites of the area the step touches. Each was built from that step's own
commit. Predictions were written before the run.

| step | commit | core | combo [fast] | area |
|---|---|---|---|---|
| base | 694da7ce | 1 case **failed as expected** (GearsTest :145, 3 checks) | 24/24 | combustion: 2 failed as expected |
| item 19 | c3d57bea | 74/74 passed | 25/25 | ecu 25/25, diesel 43/43 |
| item 20 | e194d028 | **6 failed: GearsTest :189 ×3, :190 ×3 (first red here)** | 25/25 | boost 35/35, calib-boost 12/12, diesel 43/43, ecu 25/25 |
| M | 1525b3b9 | the same 6, nothing new | 25/25 | sound 38/38 |
| the books | 4de27ca4 | the same 6, nothing new | 25/25 | intake 5/5, bike 19/19, valvetrain 18/18 |
| tip (x-089-cure) | 24516623 | the same 6, nothing new | 25/25 | intake, bike, valvetrain as above; combustion: 2 failed as expected |

The one red appears first at item 20, and it is the only one. It is K's item-19 case, mended by way (b) under the
lead's ruling. Item 17's pair runs the same way when it is filed.

**Every "failed as expected", with its reason as written in the case:**
- **GearsTest.cpp:145**, "X-057: the three governed builds' redline is their high idle", `[!shouldfail]`. Red on the base
  because X-057 is open there. Item 19 cures it: green from c3d57bea, where K's commit drops the tag.
  - My one wrong prediction: I wrote "base core green" and missed that this tagged case was there.
- **IntegratedTest.cpp:96**, H6 "half burned 6 to 12 degrees after the top at the best torque", `[!mayfail]`. Measured
  5.56°. The single-zone cylinder with little wall loss has its best torque with half the charge burned near the top.
- **IntegratedTest.cpp:148**, H7 "the exhaust temperature peaks at lambda 1.0 to 1.05", `[!mayfail]`. Measured 0.90. The
  heat's share peaks where the torque does, and the cylinder's gas keeps air's properties whatever burned in it.
- These two are red on the base and at the tip alike. They are not stale bake keys. They are the cylinder's physics,
  card D's (mine), not this window's.

### stack8 / stack9: K's refreshed item 19 and U2's mend (21 Dec, 22:4x–23:0x UTC)

stack7 held k-item19-029.patch from before K's refresh, which is why it failed core at :189 and :190. Rebuilt with the
refreshed file (847d0d5d, way (b): each capped diesel against its uncapped twin) and u2-item19-revlimit.patch:
- **stack8** (U2's mend on top) and **stack9** (U2's mend straight after item 19) give the same final tree, 511cd36a,
  on 694da7ce. The sim tree is 9be9960e, unchanged: the refresh and the mend are tests and ui only.
- core: 78 cases, all passed (K's twin case included). combo [fast] 25/25. lint ok (635).
- `tee-ui-build-tests`:
  - green at the tip;
  - green at the mend's own step in stack9 (after item 19, before item 20);
  - **red without the mend**: EngineSidebarTests.cpp:573, revLimitOf against the model on the three governed diesels
    (marine v12 2361.5 / 1890.0, mechanical classic 2364.9 / 2267.9, V8 truck 2343.3 / 2014.3).
  This is the lead's attribution (item 19 against U2's R1 case), measured independently.

### The window (sim-window-1221.md)

- Step 1 (file 0001, my bore cap) was prepared on the branch's tip 334ad337 in a scratch worktree:
  - commit 53d89dea, the same change as my cap v2;
  - trees sim c5ab86a7, tests 6b3af0ab, ui 19d981af, scripts 36585885 (row 1);
  - lint ok.
- **Not pushed.** My session's rule needs the owner's permission for anything under sim/, and it hasn't been given for
  this window. The lead holds the window at step 1 (23:28) until the owner's word in this session.
