# The simulator window's bake, rehearsed on its exact tree (P, 21 Dec 22:35 UTC by `date -u`)

The lead asked for this at 22:05 on 21 Dec, so the window's bake would be a known quantity. Nothing was pushed but
this page. The baked commit waits on a local branch, ready to push if the window's final trees match.

## The tree

- **The base:** 9258f6f2, the working branch at code 26fc1e55, which `main` has reached.
- **The patches:** applied with `git am --3way` from `docs/handoffs/patches/`, in the lead's order: i-bore-cap,
  x-089-cap, item15-stage2-029, i-lint-air-stage2, n1-overrun-mends, g-n1-mend-iii-029, k-item19-029, n2-item20-029,
  m-di-fuelcut, d2-droop-flag, n1-x089-bound-noi17, x-089-bound, n1-itb-books-noi17, x-089-cure. That is 24 commits,
  all clean.
- **The trees:** **sim 9be9960e**82b8671dc9b55819332c1ddd5424f492, host af9a7561, tools b953fe4a, content
  fdbdae87. Only `sim/` moved from the base. The lead, X and the integrator have the same sim tree.
- **Not in it:** item 17 and its exhaust hold. They come later as a pair, with their own bake.

## The prediction, sent at 22:05 before the bake

- **Keys:** all 44 move (29 knock-limit tables, 15 intake cam maps), because `sim/`'s text changes.
- **Values:** only straight-six-32-high-rev's two tables move, its knock limit and its cam map, through N1's ITB books.
  It is the only archetype in N1's table (1.6 % and 1.4 %), and first.json is not in it.
- **Why nothing else moves:**
  - the bore cap, item 15 stage 2 (on the standard day, as every archetype is), the overrun mends and G's (iii) measured
    0, and they act on overrun charges where the bake measures full load;
  - item 19's three governed diesels are not archetypes, and the archetype diesels carry no tables;
  - item 20's six diesels run the reference boost, the archetypes the Machine;
  - M's fuel cut is sound only; D2's flag and N1's bound are 0.

## What the bake did: exactly the prediction

- **Keys:** all 44 moved. 29 knock-limit tables (the 28 petrol archetypes and first.json), 15 intake cam maps (14
  and first.json).
- **Values moved in two tables, both straight-six-32-high-rev's:**
  - **its knock limit:** +0.44 deg (from 1.8 to 2.2, at the top speed row's seventh load point) and +0.26 deg (from
    2.8 to 3.1, at the fourth speed row's last load point). Every other cell is the same. The load axis's fifth point
    moved in the fourth decimal (0.654 to 0.655);
  - **its intake cam:** -5 deg at two speeds (the fifth row from 40 to 35, the last from 25 to 20). Every other row is
    the same.
- **Everything else:** the other 28 knock tables and 14 cam maps are bit-identical on the same axes. The three diesels
  carry none.
- **The diff:** 58 files. The lines other than keys are only the six's archetype file, its tune part and the bake maps
  (28 lines each).
- **The gate:** 31 archetypes idle within their bands, warm and cold, before and after.
- **The five proofs** (first.json, v10-52, tractor-15-inline-six, hot-hatch-16-16v, straight-six-32-high-rev): current
  at once, cache files 0.
- **On the baked tree:** `host.sim.bakes` passes (66.7 s) and `shell.app.garage` passes (55.9 s). Both were red before
  the bake by the key alone.

## The validation targets of the one build whose values moved

`report.py --only straight-six-32-high-rev`:
- **before:** on the base's `sim/` and `content/` (9258f6f2);
- **after:** on the rehearsal's.

The cited source is BMW S54, en.wikipedia.org, "looked up" (252 kW at 7900 rpm, 365 N m at 4900). Its bands are the
kind's (makers' figures from memory, firm to 5 %), on the steady points.

| Target | Band | Before | After | Side |
|---|---|---|---|---|
| Peak power | 245 to 260 kW | 227.9 kW | 224.8 kW | miss, both |
| **Speed at peak power** | 7600 to 8000 rpm | 7848 rpm | **7081 rpm** | **in, then out: a new miss** |
| Peak torque | 355 to 375 N m | 320.0 N m | 321.4 N m | miss, both |
| Speed at peak torque | 4600 to 5200 rpm | 6315 rpm | 6469 rpm | miss, both |
| Hot idle | 750 to 950 rpm | 849.7 rpm | 849.9 rpm | in, both |
| VE at its torque peak | 0.82 to 1.02 | 0.8736 | 0.8754 | in, both |
| VE low down | 0.70 to 0.95 | 0.8271 | 0.8279 | in, both |
| Port gas at full load | 1100 to 1300 K | 1146 K | 1147 K | in, both |
| Header gas at full load | 900 to 1100 K | 999.3 K | 1001 K | in, both |
| Quarter mile, time | 11.96 to 14.48 s | 13.39 s | 13.38 s | in, both |
| Quarter mile, trap | 44.5 to 51.3 m/s | 48.24 m/s | 48.28 m/s | in, both |
| Top speed | 74.7 to 85.9 m/s | 79.53 m/s | 79.56 m/s | in, both |

**The new miss is the speed at peak power.** The peak moved from 7848 to 7081 rpm, while the power itself moved only
-1.4 %. The curve's top is broad, so a small change in the ITB books moves its highest point a long way. The table
moves are N1's ITB books, as predicted. This row is for N1, not for the bake.

## The bake's minutes on this container

| Step | Wall clock |
|---|---|
| Rebuild at the tip (`sim/` and the tests that compile it moved: 516 steps) | 6 min 31 s (22:04:24 to 22:10:55) |
| Generate + gate | 2 min 55 s |
| cams.py, the whole bake, 4 jobs | 12 min 24 s (22:13:50 to 22:26:14) |
| Generate + gate again | 2 min 42 s |
| The five proofs, the two named tests | about 1 min 30 s |
| Validation of the one moved build, before and after | 3 min 12 s |

**About 26 min from the start to the baked commit.** The whole default tier on the merged state adds about 15 min, so
**about 45 min to the push without a tier before the bake, about 60 with one.**

## The baked commit

**25fc3e85**, on the local branch `p-rehearsal`, never pushed. Its message carries the counts and `[soak]` on a line of
its own. If the window's final trees of `sim/`, `content/`, `host/` and `tools/` equal this rehearsal's, this is the
window's bake, pushed on the lead's word after the whole tier on the merged state. If any of them differs, I bake again
on the window's tree.
