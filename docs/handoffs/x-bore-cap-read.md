# X reads the bore cap (21 Dec, 16:48 to 18:3x UTC)

The lead's named read of the integrator's `i-bore-cap.patch` (sha256 ff215ef7…; docs/handoffs/bore-cap.md). Every run was
on scratch worktrees and none is pushed:
- **"tip":** 694da7ce, sim tree 1ff0fce0.
- **"cap":** the same with the patch applied by `git am` (bc398cf5, sim tree 65631d5a).

Predictions were written before each set of runs. They are quoted under each part.

## (c) The nightly's four fuzz tests, tip against cap

**The prediction, written 16:50:** corners 200 ok with the cap, corners 205 unchanged, 0 to 2 random seeds and 0 to 3
other corners changing, no new failure.

**The run:** `tee-fuzz --seeds 100-299`, random and `--corners`, 10 s, each tree reading its own sim: 800 runs.

| | tip | cap |
|---|---|---|
| random, 200 seeds | 199 ok; seed 271 FAILED `cost 4.1 R` | the same 199; seed 271 FAILED `cost 4.1 R` |
| corners, 200 seeds | 198 ok; 200 FAILED (728 restarts, at rest 5.73 s); 205 FAILED (1319, 0.27 s) | 199 ok; **200 ok**; 205 FAILED, identical |

- **What changed:** seed by seed (verdicts and every failure line, the R figures set aside), the ONLY difference is
  corners 200: FAILED on the tip, ok with the cap.
- **No new failure:** the cap exposes none, whether a new seed or another check on an old one. The prediction held.
- **Random 271:** its cost is the same on both trees. The test itself excuses it as X-016's heavy case; tee-fuzz does
  not.
- **The four ctest entries** (`combo.nightly fuzz: seeds 100 to 149` … `250 to 299`): run on the cap's tree with
  X-089's line taken out of Known.h. They pass 4 of 4, in 266 to 297 s each.

## (a) What the cap does to the fuzz's draws

A local probe, not kept, ran each of the nightly's 400 Specs on the cap's tree and read `tel.valve.heldAtBore` and
`tel.intake.boreRaised & 4`.

| | runs | dIn held | dEx held | runner held | any held |
|---|---|---|---|---|---|
| random 100 to 299 | 200 | 13 | 12 | 13 | **28** |
| corners 100 to 299 | 200 | 14 | 11 | 11 | **25** |

**Where the bore comes from.** It is `(1.27 × swept × boreStroke)^(1/3)`, with a cylinder's swept volume kept between
30 cc and 5 L. So:
- **Displacement at its high corner (30 L):** every bore is about 106 mm or more, above every range's top (dIn 80, dEx
  70, runnerBore 80 mm). None of these corners is held: 0 seen.
- **Displacement at its low corner (50 cc):** every bore is 26.7 to 50 mm, so each top corner is held. All 25 held
  corners are low-displacement ones (98 corners have it). The rest are not held because their models are off, their
  field is at its low corner, or their custom bore and stroke give a big swept volume.

**Duplicates:**
- **Corners:** no corner seed duplicates another. Each differs in hundreds of fields, and within a held field the two
  ends stay distinct: the low end 0 means the bore's own fraction, the high end now means AT the bore. What a held
  corner loses is the regime "valve or runner wider than the bore". The model can no longer reach that at all, by the
  owner's ruling, so the fuzz loses no reach the model has. The top corner still lands on the edge of what the model
  can use.
- **Random draws:** these do collapse. In the 13 to 15 % of draws of each field that land above their bore, every value
  tests the same engine, the one at the bore. That spread is wasted, not reach lost.

**My view: keep drawing inside the declared ranges, unchanged.**
- The stated value is the user's input. The cap's own path (the held bits, the Spec keeping the stated value) needs
  fuzzing too, and about 53 of the nightly's 400 runs exercise it.
- A draw that knew the bore would copy the engine's sizing into the fuzz: the layout's cylinder count, the 30 cc floor,
  the custom bore and stroke. It would then drift from the engine's own.
- The draws are per field (each field's generator is hashed from its path). So if the lead wants the spread back, only
  those three fields' draws would move, and every other field of every seed would stay as it is.

## (d) Can a legal draw at the bore still reach X-089? Yes: a multi-valve head

**First search (16 drives × 2 pressures each, 576 runs on the cap's tree): 576 ok.**
- The builds: the reduction made a custom single of 50 to 800 cc, and a "sixteen", at bore/stroke 0.5, 1 and 2.
- **It proves less than it looks,** by a probe of each build:
  - the 50 and 100 cc singles never start (engine.state under 2 throughout), so they tested nothing;
  - the "sixteen" ran as the default layout's eight of 60 cc (engine.cylinders is not taken there).
- **What it does show:**
  - singles of 200 to 800 cc held at the bore: 0 failures;
  - the eight of 60 cc at bore/stroke 2 (a 53.5 mm bore): fails on the tip at 80 mm (1085 restarts), and is ok with
    the cap.

**Second search, after N1's measure** (the cylinder's step at the intake valve; a fill time under a sample). The
reduction itself: eight cylinders at the 30 cc floor, valve and runner stated 80 mm so held at the bore, varied as
follows:
- `valve.valves` 2, 4 and 5 (the cap is per valve: a 4- or 5-valve head's two or three intake valves are EACH held at
  the bore);
- `valve.portIn` 1.35 and 2;
- bore/stroke 1 (33.7 mm) and 2 (42.4 mm);
- 101325 and 110000 Pa;
- drives 200 to 215, 10 s, on the cap's tree: 384 runs.

**Result: 158 FAILED, 226 ok.** Every failure has X-089's signature: 875 to 1115 restarts, at rest at 2.37 to 3.01 s,
`exhaust.portPressure` non-finite.

| valves | bs 1, portIn 1.35 | bs 1, portIn 2 | bs 2, portIn 1.35 | bs 2, portIn 2 |
|---|---|---|---|---|
| 2 | 0 of 32 | 0 of 32 | 0 of 32 | 0 of 32 |
| 4 | 0 of 32 | 17 of 32 | 22 of 32 | 24 of 32 |
| 5 | 24 of 32 | 23 of 32 | 24 of 32 | 24 of 32 |

**What it means:**
- The cap keeps the 2-valve reduction under the step, in all 128 runs.
- A legal 4- or 5-valve head on 30 cc cylinders, every value inside its declared range, crosses it again. Its valves
  are each at the bore, and together they are a geometry no head holds.
- Two ways to keep the fuzz's legal space under the step:
  - the integrator's unruled fractions, which cap the SUM of a head's valves (0.55 and 0.45 of the bore);
  - N1's per-sample bound on the valve's flow (n1-x089-bound.patch, c0a26050…). It does not apply on the cap's tree,
    being made on item 17, so I could not run these 24 builds on it.
- **My prediction was wrong** about bore/stroke 2 at two valves: I expected most of those to fail; 0 of 64 did.

## (b) The patch: X-089 out of Known.h with the cap, and its builds as the regression

**The patch:** docs/handoffs/patches/x-089-after-cap.patch, one commit on the cap's commit, `tests/sim/combo` only (two
files). sha256 6e00f88d51fe0e1231f5d0b452d2e6f6b1bc14257ba3ffffee0de50a7cbd47a4.
- It applies by `git am` on 694da7ce + i-bore-cap.patch.
- It also applies on 043f0d5e + i-bore-cap.patch, checked in a clean worktree.

**What it does:**
- **Known.h:** X-089's line out.
- **`combo.fast-2`:** "fuzz: X-089's eight-field reduction under seed 200's drive for three seconds (it diverged at
  2.64 s)". In its shard it adds about 6 to 8 s here (fast-2 was 50.8 s without it and 59.2 s with it at 4 s; it was
  then cut to 3 s).
- **Nightly:** "nightly fuzz: X-089's reduction and corner 200 under their drives and the corner with its valve and
  runner under its bore". It runs:
  - the reduction under drives 200, 203, 204 and 215, 12 s each;
  - corner 200 at 101325 Pa under 203, 204 and 215;
  - the integrator's watch on the exhaust: corner 200 with dIn and runnerBore stated 30 mm (under its 31.7 mm bore, so
    no cap is taken) and its own 120 mm primaries, at its 110 kPa, under drives 200 to 215.
  - 63 s on the cap's tree.

**Its checks:**

| | tip, no cap | cap |
|---|---|---|
| the fast case | FAILED: 1085 restarts, at rest at 2.64 s, `exhaust.portPressure` | ok |
| the nightly case | FAILED: the reduction under drive 200, and corner 200 at 101325 Pa under 203, 204 and 215 | 23 of 23 rows ok |
| corner 200 under its bore (part of the nightly case) | 16 of 16 ok | 16 of 16 ok |
| `combo.fast-1` to `-3` and `fast-tags` | — | 4 of 4 |
| the four nightly fuzz tests | — | 4 of 4 |
| lint | — | ok (628 sources) |

- **Corner 200 under its bore** passes even without the cap: it watches the exhaust, not the cap.
- **The reduction under 203, 204 and 215** is ok even on the tip. It is kept because it was the lead's set of drives.
- **The words** name N1's measured mechanism, the cylinder's step at the intake valve, not the air box's loop of 17
  Dec.

**What it does not cover:** the multi-valve rows of (d). They fail WITH the cap, so they cannot be cases that pass until
a cure or a ruling covers them.

## After the lead's ruling of 18:46: the packing, N1's bound and books, and X-089's patch in three files

Every run below was on scratch worktrees, and none is pushed. The builds are the 24 of (d)'s second search. The
predictions were written before each run.

### The matrix of 384 on each candidate cure

| tree | sim tree | failed of 384 | where |
|---|---|---|---|
| cap v1 alone (above) | 65631d5a | 158 | valves 4 and 5 |
| cap v2 (31bb2acf) + n1-packing (14cdafcf) | 83a45245 | **0** | (of the 158, 0 remain) |
| the whole stack: 694da7ce + the eleven files in the lead's order, n1-x089-bound-029 (3c2c10b3) last | b806e734 | **13** | valves 5, portIn 2, bore/stroke 2: drives 200, 205, 206, 207, 208, 214 at 101325 Pa; 200, 205, 206, 207, 208, 211, 214 at 110000 |
| the same + n1-itb-books-029 (a8d3983d) | 51f304f1 | **0** | |

- **The packing:** I predicted 0 (about 85 %), and it held.
- **The bound:** I predicted N1's 13, the same row and drives, and it held to the drive. N1's builds and mine agree.
- **The 13's signature:** the guard's restarts and `exhaust.portPressure` non-finite. One adds `valve.dpOverlap` and
  `dpWave`; two add a dc line. By N1's page (n1-itb-books.md) they are the ITB runners' books, not the bound's.
- **The books:** I predicted 0 (about 75 %), and it held.
- **The 128 two-valve runs** are inside each matrix: 0 failed on every tree.
- **The exhaust:** on (d) of the lead's 18:46 message, whether the intake's bound can be the whole cure or the
  exhaust's is needed: on these 384 runs, the intake's bound with the runners' books is the whole cure (0 failed),
  although every failure named `exhaust.portPressure`. That is the matrix's answer only; it says nothing of the
  exhaust's own bound on other builds.

### (a) recounted on cap v2

The second version clears the two bits for a two-stroke, whose ports read neither a valve head nor runners. On v2, 24
of 200 random runs and 18 of 200 corner runs take the cap, 42 in all (v1 read 28 and 25).
- The 11 that v1 counted and v2 does not are two-strokes: random 155, 210, 229 and 237; corners 105, 138, 153, 192,
  210, 270 and 292.
- No verdict moves (two-strokes read neither field).

### X-089's patch, in three files (the lead's ruling: X-089 is not closed by the cap)

x-089-after-cap.patch (6e00f88d) is withdrawn. In its place, one commit each, `tests/sim/combo` only, applied in this
order with `git am`:

| file | sha256 | after | what |
|---|---|---|---|
| x-089-cap.patch | 73906fa2… | i-bore-cap | the reduction in `combo.fast-2` (3 s) and the nightly X-089 case, as before; X-089's line RESTATED: N1's mechanism, the reach "multi-valve heads with every valve at the bore" |
| x-089-bound.patch | 5a90c02f… | n1-x089-bound-029 | a nightly case of the matrix's failing rows on the cap, under drives 200 and 206 at both pressures (the two drives that failed in every failing row), less the row the bound leaves; X-089's line restated for the 13, by N1's mechanism (the ITB runners' books), the owner N1 |
| x-089-cure.patch | fea655f7… | n1-itb-books-029 | X-089's line OUT of Known.h; the multi-valve case gains the last row (28 runs) |

The full sums are in the files' own lines in the lead's queue message.

**Their checks:**

| tree | patches | fast X-089 | nightly X-089 | multi-valve | combo ctest |
|---|---|---|---|---|---|
| cap v2 | cap (+ the cure's case, run as a check) | ok | ok (23 rows) | **FAILS 28 of 28** (as it must on the cap alone) | fast 4 of 4 |
| the stack with the bound | cap + bound | ok | ok | ok (24 rows) | — |
| the stack with the books | cap + bound + cure | ok | ok | ok (28 rows) | fast 4 of 4 and the four nightly fuzz tests 4 of 4 |
| cap v2 + packing | cap + bound + cure | — | — | ok (28 rows) | — |

- **Builds and lint:** every tree built with no warning; lint ok (628 sources).
- **The prediction,** written before the checks, held in every cell. The four nightly fuzz tests ran beside
  `combo.fast-*` here, so their times aren't clean.
- **If the owner rules the packing instead of N1's books:** the cure's file passes on cap + packing as well, so it can
  follow either.

## The window's gate on the restacked tree without item 17 (the lead's ruling of 20:52)

**The tree:** 694da7ce + i-bore-cap, x-089-cap, item15-stage2-029, i-lint-air-stage2, n1-overrun-mends, g-n1-mend-iii,
k-item19-029, n2-item20-029, m-di-fuelcut, d2-droop-flag, n1-x089-bound-noi17 (a1d43655), x-089-bound,
n1-itb-books-noi17 (aa79a3d9), x-089-cure: 24 commits.
- Tip tree 6a4279f7580c2ffaafa09777120f239b2b614155, sim 9be9960e. The integrator's stack7 has the same tree.

**With the books:**
- **The 384 matrix:** 0 failed (20:54 to 21:22). Predicted 0.
- **The three X-089 cases:** pass (8, 67 and 336 assertions).
- **`combo.fast-1` to `-3` and `fast-tags`:** 4 of 4.
- **The four nightly fuzz tests:** 4 of 4.
- **Build:** no warnings.

**Without the books** (the tip at x-089-bound: tree 30938c4f, sim 04ff1950):
- **The matrix:** 13 failed of 384, the same row and drives as on the item-17 stack (valves 5, portIn 2, bore/stroke 2;
  drives 200, 205, 206, 207, 208 and 214 at 101325, and 200, 205, 206, 207, 208, 211 and 214 at 110000).
- **The cases** (the fast one and the multi-valve case's 24 rows): pass.

**combo.fast-2's seconds, alone on the machine (22:11):**

| run | the shard, ctest | the shard without the case | the case alone, in its own process |
|---|---|---|---|
| 1 | 62.0 s | 65.8 s | 15.1 s |
| 2 | 57.6 s | 57.7 s | 15.1 s |

- **The case alone:** 15.1 s, which includes the program's compile (about 6.6 s).
- **In the shard,** which compiles once, its share is about 8 s. That is within the shard's run-to-run noise here
  (4 to 8 s).
- **Against the 30 s rule:** the case is under 30 s alone. The shard was already over 30 s before it: 58 to 66 s
  without it on this machine.

## X-060 on item 17's pair: a rate, not a draw

**The trees:**
- **The pair:** G's tree e59932bb, rebuilt here from the files to the same id.
- **The base:** the gate tree above.

**The draw and the counts:**
- **The default case's draw:** my probe reproduces it, 2.0900 against the floor 1.9562 at 8700 rpm.
- **The nudges:** 153 fixed nudges of the outside's temperature, evenly from -0.16 to +0.16 K about the archetype's
  288.15 K; the V8's default curve at two points.

| tree | top point over the floor | of 51 (every third) | 17 nudges (-0.16 to +0.16) | mean top torque |
|---|---|---|---|---|
| the pair | **18 of 153** | 6 | 3 | 392.14 N m |
| the base | **28 of 153** | 9 | 3 | 396.67 N m |

- **The other points:** the 1000 rpm point is never over (0 of 153 on both). The top point is settled in all 153 on
  both trees.
- **Against G's counts:** G's own nudges gave 13 and 19, and G's means were 392.29 and 396.48. The order is the same
  and the means agree to 0.2 N m.
- **My prediction** (the pair 8 to 20, the base 12 to 26, the pair under the base) held for the pair and the order, and
  was wrong for the base: 28.

**The cost:** one draw of the curve costs about 1.4 s here after the program's compile. The 153 take 3.5 min; 17 take
28 s with the compile.

**The case should state a rate in the nightly tier, and nothing about X-060 by day:**
- **Why not by day:** 17 nudges by day would add some 21 s to host.sim.cases (the host's whole budget is 70 CPU-s). At
  17 they barely separate the trees: at "7 or more of 17" a tree at the base's rate fails 2.4 % of the time, and a tree
  at unhealed item 17's rate (16 of 51) is caught only 27 % of the time.
- **The nightly case:** "X-060: the flat-plane V8's top point is over the settle floor in at most 33 of 153 nudges",
  `[engine][sim][predict][nightly]`, 153 nudges. 34 or more fails: G's own line between a cure and none
  (g-rarefaction-floor.md 6.1).

  | a tree at the rate of | chance it fails (34 or more of 153) |
  |---|---|
  | the pair (18/153) | 0.02 % |
  | the base (28/153) | 12.6 % |
  | unhealed item 17 (16 of 51) | 99.5 % |
  | unhealed item 17 (36 of 153) | 68 % |

  The base is near the line, which is what X-060 says: the tail it names is there without the pair.
- **By day:** the default case keeps every other check (valid, not limited, torque positive, six settled cycles, and the
  floor on every other point of the three archetypes). The V8's top point's error is printed with its floor and not
  judged.

**The patch:** docs/handoffs/patches/x-060-rate.patch, sha256
cefa16c7cca36c34d7cb43822606c6784bd63299edbac77091eb628f2da04f8f. One commit after g-item17-hold-029; tests/host only
(EngineTest.cpp).

**Its checks:**

| tree | the day case | X-060's nightly case |
|---|---|---|
| the pair | passes, printing 2.090 against 1.956 | passes: 18 of 153, 921 assertions |
| the base (the patch applied there too) | passes, printing 1.849 against 1.971 | passes: 28 of 153 |

- **Lint:** ok (636 sources).
- **Its break:** the bound at 17 fails the pair's 18. That follows from the counts and was not run as an edit.
