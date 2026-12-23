# N2: first.json's held turbo step at 1796 rpm: where 384.2 comes from, and judging it over copies

23 Dec, from 05:51 UTC (`date -u`). Asked by the lead at 05:50, from G's finding (nine copies, one over).
Scratch runs only. The patch is tests-only: docs/handoffs/patches/n2-hold-copies.patch.

## 1. Where 384.2 comes from (measured)

**It is the simulator's own reading, pinned, not a sourced figure.**
- It is N1's 20 s hold on `main`'s sim (26 Nov, d586682c), recorded in docs/plan/integration-queue.md:1723.
- It was written into the case at cde897ca (26 Nov 05:18): "1796 rpm ... now 383.4 after 27.1 s held (N1's 384.2
  held 20 s)".
- The only source near it is the cited band for a 2.0 L turbo four's peak, 333 to 368 N m
  (docs/measurements/validation/2026-11-25-*). The pin is already above that band.

**Probe.** A local, uncommitted copy of `heldTurboStep` was used: the outside's temperature nudged, the sim
directory and the build file chosen by environment. It was built into tee-host-tests and run nine times per tree
(0, ±0.01, ±0.03, ±0.05, ±0.07 K, G's nudges). The host is today's (9358a6a5). Old trees came from `git archive`.
The file was restored afterwards.

| sim tree | first.json | mean ± sd (N m) | over 391.88 | at 0 K |
|---|---|---|---|---|
| cde897ca (sim 1ff0fce0), the pin's | cde897ca (ab03f152), the pin's | 385.28 ± 1.20 | 0/9 | 383.41 (cde897ca's own "383.4 after 27.1 s") |
| d586682c (main, sim f23337cc) | d586682c | 385.28 ± 1.20 | 0/9 | 383.41 |
| cde897ca | bake fcc5ff53, 703032e5, 738d5f70, 6ced75ef (each) | 385.28 ± 1.20, bit for bit | 0/9 | 383.41 |
| cde897ca | **bake ba279ff6** (22 Dec) | **390.78 ± 0.86** | 1/9 | 391.50 |
| cde897ca | bake f7ad62d5 | 390.78 ± 0.86 | 1/9 | 391.50 |
| cde897ca | ba279ff6's knock-limit table alone on 6ced75ef's build | 389.62 ± 0.55 | 0/9 | 388.44 |
| cde897ca | ba279ff6's intake cam map alone on 6ced75ef's build | 385.85 ± 1.17 | 0/9 | 383.90 |
| ba279ff6 (sim 67b78c96), the bake's own | ba279ff6 | 390.52 ± 1.32 | 1/9 | 390.05 |
| the tip 82bbabce (sim e206eb4d) | the tip (f7ad62d5's) | 390.52 ± 1.32 (the same draws) | 1/9 (392.95 at +0.03 K) | 390.05 |

**Read:**
- Today's host reproduces the pin's own figure to the digit, so no host change moved the case.
- Every sim change since the pin moves it by −0.3 at most.
- The **+5.5 N m** is one named, intended change: the bake **ba279ff6** (22 Dec, "the bake for the simulator window
  (sim 67b78c96)"). It re-baked first.json's knock-limit table (+4.3 alone; for example, row 0's third cell from 12.4
  to 2.5) and its intake cam map (cells 2 and 3 from 55 and 50 to 60; +0.6 alone).
- The four bakes before it changed only their keys at this point.
- The pin was never made again after that bake. It is stale for an intended change, so it is made again, not loosened.

## 1b. On the tree the next long run plays (measured, 06:2x UTC, the lead's (a))

The tree is the tip 06a5438e with g-valvesolve-default-0 and n1-shape-returned applied in a scratch worktree. Its sim
reads 5a71fa80, as the lead named. first.json is main 56280731's, whose ecu tables match the pin's (ab03f152) and
6ced75ef's cell for cell (checked). The host is today's.

| | mean ± sd (N m) | range | over 2 % of 384.2 | held |
|---|---|---|---|---|
| nine copies (0, ±0.01, ±0.03, ±0.05, ±0.07 K) | **385.28 ± 1.20** | 383.41 to 387.72 | **0/9** (largest gap 3.52 against 7.68) | 24.1 to 33.5 s, none spooling |

These are the pin's own trees' figures, bit for bit. So on the next run's tree this case is not a coin: its mean sits
0.3 % from the pin, and about 3.6 sd inside the bound for a single draw. My first re-pin (390.5) would have been 1.3 %
wrong the other way. It was taken out, on the lead's word, before anything was filed with it.

## 2. The mend: n2-hold-copies.patch (tests only, tests/host/EngineTest.cpp), as filed

**The design** (written before the first run, and kept):
- `heldTurboStep` takes a temperature nudge dT, as the X-060 case does.
- The 1796 rpm case runs five copies (0, ±0.02, ±0.04 K). Each must not be spooling, and the **median** is judged.
- **The pin stays 384.2.** The comment says the pin follows first.json's baked tables, that the bake ba279ff6
  moved it (+4.3 from the knock-limit table, +0.6 from the cam map, to 390.5, 1.9 % of 2 %), and that it is made again,
  by name, the day that pair returns with its bake.

**Measured:**
- On the next run's tree (as above): the five copies read 383.4, 384.3, 386.9, 385.1, 385.9. Median **385.1**; held
  27.1 to 34.0 s; 35 assertions passed; 51.9 s for the case. One copy alone took about 10 s, so the case adds about
  45 s to the nightly.
- On today's tip, which still carries the pair's tables (an earlier draft judged against 390.5; not filed): median
  390.1. Against 384.2 that is 5.9 from the pin, inside the 7.68 bound. A median of five has sd ≈ 0.74 here, so it
  would pass even there. That is a normal-model judgement, not a measured rate.
- The guard is unchanged: the default 0.6 s read of 239 N m fails it by 38 %.

- **Sha256:** fc7085951ead6a1b90cc5a85f78659cf1d9e8068a6eedcc05ceee658e5b3e7c4.
- **Applies to:** the tip (`git apply --check`).

## 2b. What this shows of the first window (the lead's (c))

The first window's bake (ba279ff6) moved a pinned hold by **1.4 %** (384.2 to 390.5 on the mean, 5.5 N m) and nothing
said so. The case passed at 1.6 to 1.9 of its 2 % on most draws, and a 2 % bound on one draw cannot tell a moved
baseline from noise: 8 draws in 9 passed. Only the one red draw, on G's unrelated mend, brought it to light. So a
re-bake can move a hold-pinned case by most of its bound in silence. A pin that follows baked tables should say which
tables it follows, as the comment now does. Then a bake that moves them is a reason to re-read the pin, not a
surprise in a long run.

**What the patch does not do** (the lead, 06:18). A median within 2 % still passes a bake that moves the hold by
1.4 % in silence: the pair's tables read 390.5, inside the bound. The median cures the coin, not the silence. For
the silence, a proposal for P and the lead, not in this patch: every bake's report names the pinned holds it moved,
and by how much. P's checks already compare tables cell for cell, so that is one more line.

**Landing** (the lead's ruling): after the third window's bake, not during the hold. One commit, no `[soak]`, on VER's
re-read and the lead's word. The lead built and ran the patch on the next run's tree (median 385.1, 35 assertions).
Broken by hand (each copy's torque read 3 % high), it gave a median of 396.7 and failed at EngineTest.cpp:1016.

## 3. Every other row of host.sim.nightly near its bound (on the next run's tree, measured 06:20-07:00 UTC)

**The tree.** A scratch worktree: tip 06a5438e + g-valvesolve-default-0 + n1-shape-returned (sim 5a71fa80), with main
56280731's content/builds. tee-host-tests was built there. The ctest command was run as it is:
`tee-host-tests "[sim][nightly]"`, with `-s` for every assertion's expansion.

**One draw:** all tests passed, 59,322 assertions in 20 cases, 0 failed.

**Ranking.** Every assertion whose expansion is two numbers was ranked by the share of its bound it uses (a ≤ b: a/b;
a ≥ b: b/a), keeping each line's worst. The validation tables' two-sided ranges were ranked by margin over half-width.
Structural checks (counts, sizes, `boostTarget >= spring - 1`, exact by construction) are left out. The rows at 75 %
or more, each with nine copies:

| row | at one draw | nine copies | coin? |
|---|---|---|---|
| EngineTest.cpp:756, X-060: the flat-plane V8's 8700 rpm point over the settle floor in ≤ 33 of 153 nudges | 28 (85 %) | grid shifted by 0, ±0.0004, ±0.0008, ±0.0012, ±0.0016 K (fractions of its 0.0021 K step): 28, 20, 25, 29, 26, 24, 19, 23, 25. Mean **24.3 ± 3.1**, 0/9 over; pooled 219/1377 = 15.9 % | **small**: about 0.2 % a run on the copies' own spread, 2.5 % if each nudge were independent (binomial at 15.9 %). Its comment's figures: 18/153 with item 17, 28 without |
| EngineTest.cpp:349, the twin-turbo six's boost < 130 kPa on steps | 100.08 kPa (77 %) | the build's air nudged as above: 99.45 to 100.40 kPa | no: 30 kPa margin, 1 kPa spread |
| EngineTest.cpp:2139, the economy four's cam bake: the two bakes' torques apart ≤ capLoss + floor | 0.0117 ≤ 0.015 (78 %) | identical on all nine: the bake sets its own air (host/src/Bake.cpp:195-198) | not by air. Its 78 % moves only with the tree: the same silence as §2b |
| ValidationTest.cpp:207, "Within full scale" (peak ≤ 1) on bike-superbike, bike-supersport-600, large-diesel, v10 | 0.891, 0.885, 0.844, 0.835 | rev-limit.json sets its own air (300 K at t 0), so the scenario's temperature was nudged: the highest peak in 36 copies was 0.915, sd 0.001-0.030 | no |

**Read:**
- On the next run's tree, the only row that can fail with nothing wrong is X-060. Its chance is 0.2 % to 2.5 % a run,
  not one in eight.
- The single draw of 28 was the top of its own spread. The rate without item 17 is nearer 24 than the comment's 28.
- The rest are not coins. The cam bake's margin, like first.json's hold, moves only when a tree moves it.

## 4. Filing

- VER read the patch (06:32): GO. VER's figures: the next run's tree 385.1 (383.4 to 386.9); with ba279ff6's first.json
  390.4, passing in silence; VER's break (+8 K of air) gives 374.8 and fails at EngineTest.cpp:1016.
- **VER's note for the integrator:** the patch is a plain diff with no From/Subject header, so it applies with
  `git apply`, not `git am`.
- It lands after the third window's bake, on the lead's word: one commit, no `[soak]`.
