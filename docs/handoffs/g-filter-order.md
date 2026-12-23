# G: a pipe's filter order turning, without a click: `g-filter-order.patch`

Card G, filed 23 Dec 17:47Z; refiled 18:08Z with a third commit, a case only (VER's LOW, below); refiled 19:19Z
with a fourth, comments only (the scan, below). A SIMULATOR patch, a document only: the integrator lands it.

- **The patch:** `docs/handoffs/patches/g-filter-order.patch`, four commits, sha256
  `ff47b355ae9065584e36909354d9fb0c34c0927a2bf70675bd048e576b52e2be`. (The first filing, `2293c66e…26c1`, was its
  first two; the second, `5d132f50…85e5`, its first three. The fourth commit adds comments only, and `[order]` reads
  3 of 3 with the same figures on it; everything else here was measured on sim `96d0993b`.)
- **It goes on:** `bb196ea1` + `n1-pipes-smooth-v2` + `n1-pipes-smooth-v2-2s` + `g-solve-open` + `g-wall-switch`
  (`git am` in that order; checked on a fresh tree, 19:19Z). The tree as it lands: `9926d138`, sim `50500f23`
  (`96d0993b` with the two comments), tests `e13ea98c` (the first filing's tests `76658412`; its tree `d75080e0`, wtD2 `63b0522e`, is the one the tier and the
  nightly below were run on).

## What it mends

A builder pipe takes its steady flow out before its filters (the reference's order) or, when a pass in that order could
gain, after them (`Duct::filtFirst`, chosen every 32 ticks by `XBuild::filterFirst`, slots.fm:1604). The filters are the
wall's shelves, a packing's, the back scattering, and a turbine's low-pass.

When the order turns, every filter's input steps by the steady flow `mF` (up when it turns to after, down when it turns
back), while each filter's state still answers the old input. So the sound steps in one sample: a click. IE-X found it
on the packed resonator's length (44 to 100 times its surroundings) and in steady running with a resonator fitted (up
to 86 times; 35 clicks in 72 minutes over six builds).

The mend, `Duct::turnOrder`: at the turn, each running stage's state moves by its steady answer to the step,
(G − b0)·d, where G is the stage's gain at no frequency, and the step goes on to the next stage as G·d. The low-pass's
state moves by d. The first sample after the turn is the wave as it was, and the new order takes hold from there. The
order still turns when it did; only its step is gone. At the reference's fields the order never turns (its pipes are
passive in the reference's order), so the mend does nothing there.

## Why the order, not the wall (the shared run with IE-X, 14:35Z)

On the tree as it lands (sim 9f3b4980) with IE-X's harness and `iex-click-counter-stack.diff`, build.zrows on the
packed resonator's length, three engines, dragged and typed:

| arm | the six rows, times their surroundings |
|---|---|
| plain | 44.1 / 48.9 (roadster), 43.6 / 100.0 (first), 67.4 / 82.2 (hot-vee); every click frame an order turn to "after", with no wall switch in it |
| IE-X's held order (`iex-click-control-order-held.diff`) | 0.54–1.03 |
| sticky wallOn | 0.12–0.87 |
| both | 0.18–0.90 |

I had predicted that sticky wallOn would read as plain. **It did not: a miss.** Its frames show no order turn at all:
the wall held on keeps that pipe passive in the reference's order, so the order never turns. That is a side effect,
not a mend. The morning's probe that "left the row" was a different one, a sticky filtFirst (never back to 0). The
click is the 0→1 turn, which that probe never touched.

## Evidence (wtD2 63b0522e, on 08b8b33f = the wall switch as it lands, sim 9f3b4980 → 96d0993b)

- **IE-X's rows**, the resonator's length: 0.57–1.01 with the mend (bound 3), against 44–100 plain. Each click frame
  still shows the turn, now at 0.64–1.05.
- **The steady minutes**, IE-X's four filed builds and two made the same way × 1500/2000/2500/3000 rpm ×
  0.15/0.25/1.00, 60 s each. Plain: 35 clicks (IE-X's: 3× its surroundings and 0.03 of the loudest), all on the three
  resonator builds (8 / 16 / 11), worst 86.2 (first-bottle, 3000 rpm, 0.15, at 6.053 s: IE-X's figure to the digit).
  With the mend: 0 of 72.
- **The cases** (`tests/sim/exhaust/FilterOrderTest.cpp`, [exhaust][engine][order][part-2]). first.json with IE-X's
  sizes and a bottle (3, length 0.40 m), built in code. Bound stated before the run: under 3 (IE-X's windowed meter).
  - The length typed 0.40 → 0.80 m at 4 s while idling: 1.81. Without the mend: 79.27, at 4.023 s, fails at :116.
  - Held at 3000 rpm, a 0.15 throttle: 1.53. Without the mend: 76.75, at 6.545 s, fails at :126.
- **The census: at least 32 of 306 files move** (below). [.simhash] with the parts, against 08b8b33f: 18 move;
  IE-X's longer drives: 32, my 18 among them. Its number was read after its run, not written before: from now it is.
- **Exhaust** default entries 4/4; `ref.*` 41/41.
- **Dev tier:** 995 of 996. Red: `host.sim.bakes` alone (the shipped bakes are keyed on the program: red under any
  sim change).
- **Nightly:** 12 of 251 red (14 of the 251 skipped: combo.switch 11 to 14). Red by name:
  - `exhaust.the shipped boosted builds read no valve chatter on a start, a pull and a lug (X-051)`: as predicted,
    the stack predates `a5f688d9` (g-chatter-states-solve), which mends it.
  - `combo.nightly` shards 1, 2, 3, 5, 6, 8, 10, 12, 13, 15 and 16: 16 rows on the selected draw. The base
    (`08b8b33f`) had 11 rows red in six shards; 8 rows are new here (six of them turbo-six-mild pulls with
    boost.model, each within 0.10 of its bound) and 3 of base's went green.

## The combo rows, read over copies (not from the one draw)

The 19 rows (16 red here, the 3 gone green) at nine copies each (`BOUNDPROOF_DT` 0, ±0.01, ±0.03, ±0.05, ±0.07; the
selected draw left out, so 8 a row), the mend against base on one binary (`TEE_SIM_DIR` at base's sim). Bounds
stated before the run (17:36Z): own-event reds within 4 of base's; the mean worst moved under 0.06, no row's over
0.35; the 8 new rows' reds within 3 of base's.

| | own-event red | any-event red |
|---|---|---|
| mend | 6 of 152 | 43 of 152 |
| base | 10 of 152 | 45 of 152 |

- The mean worst, mend less base: -0.048 (sd 0.149); the mend higher on 3 of 19. The largest move +0.30
  (boost+fuel+sound / turbo-six-mild / lift), under 0.35. Held.
- Own-event reds 6 against 10: within 4, held, at its edge.
- The 8 new rows: the mend 3, base 8. **A miss:** the mend lower by 5, more than the 3 I allowed.
- The 8 rows on turbo-v8-dual, large-diesel and turbo-six read the same to the hundredth: their pipes' order never
  turns.

So the selected draw's new reds are that draw's: over the copies the mend reads fewer. Per row:
the table below, as printed.

## VER's LOW, and the third commit (18:08Z)

VER (GO WITH one LOW, 18:04Z): three breaks passed the engine cases. Only the wall's first shelf moved (1.81 / 2.01),
the low-pass's move taken out (as the mend), the backward scattering's moves taken out (1.86 / 1.37). Right by reading,
but nothing held them.

The case added, `a pipe's order turned by hand carries every stage across, both ways` ([exhaust][order]): the probe pipe
running every stage at once (a 20 mm wall, some 3 dB; a packing; a scattering on what comes back; a 3 kHz low-pass), a
steady flow of 1 with a 700 Hz tone in at both ends, its order turned by hand to after and back. The meter: the change
of the tone's notch from sample to sample (a steady flow and tone hold it still; a step moves it by its size). Bound
under 1e-3, stated before the run (18:05Z).

| | far end | near end |
|---|---|---|
| the mend | 1.0e-4 | 3.2e-5, 3.6e-5 |
| the wall's later shelves unmoved | 2.8e-2 | 1.4e-2 |
| the packing's second stage unmoved | 0.108 | 0.053 |
| the scattering unmoved | 1.0e-4 | 0.108 |
| the low-pass unmoved | 1.8 | 1.8 |
| no move at all | 2.0 | 2.0 |

All five breaks red. I had predicted the mend under 1e-5: **a miss**, ten times over at the far end (still a tenth of
the bound). I take the residue for the steady flow's tracker, which follows the wave after the filters in one order and
before them in the other; that is not measured. `[order]` 3 of 3; lint ok.

## Which stages a shipped file turns its order with (the scan, 23 Dec)

The lead's ruling on VER's LOW: does a build turn a pipe's order with the wall, the scattering and the low-pass
running? A scratch tree (08b8b33f, no mend) with IE-X's harness, the counters recast to count each turn by the stages
running at it; both of IE-X's drives over every shipped file; predictions written first, all held.

| at the turn | cold start (16 s), 306 files, 2 not loaded | load drive (23 s), 306, 2 not loaded, 18 stopped |
|---|---|---|
| the wall on | 75 turns in 26 files | 70 in 32 |
| the scattering on | 4, all in `exhausts/dual-x-resonated-valved` | 4, the same file |
| a low-pass | 0 | 0 |
| all three | 0 | 0 |

All three cannot run at once (by reading): the low-pass is set only on a collector's pipe that feeds a turbine
directly (slots.fm:1167); the scattering only on a muffler's pipes and the pipe its inlet follows (the main pipe, the
post pipe or a resonator's link; :605, :631, :652, :1332), never a collector.

Ruled by the lead, branch by branch:
- **The wall's later shelves:** needed in 26 to 32 shipped files; held by the probe case.
- **The scattering's moves:** one shipped file reaches them, and there the step is under its surroundings even with no
  mend (IE-X's windowed meter on the scan tree: 0.13, 0.53, 0.43 cold, 0.85, 0.92 under load), so no case at the ear's
  meter can hold the branch; no engine case is added. Held by the probe case; said in its comment.
- **The low-pass's move:** no shipped file reaches it in either drive; kept, because nothing shows a direct turbine's
  collector can never gain a pass; held by the probe case; said in its comment.

## The moved files: at least 32 of 306 (corrected 23 Dec, IE-X's second measure and the lead)

**A census is a lower bound** for a mend that acts only at an event the drive may not reach: an order's turn, a
wall's switch, a remake. The hash's drive (`[.simhash]`, tests/sim/core/EngineExplore.cpp) plays each shipped build
from its start, 1 s at idle, 1 s at full pedal and 1 s off it, free (mode 0): 3 s in all. A pipe whose order turns
later than that hashes the same with the mend and without it. IE-X's drives are longer: a cold start of 16 s (four
blips and a full-throttle run-up) and 20 s on the dyno. By them 32 files move, all 18 of the hash's among them
(`docs/handoffs/probes/iex-filter-order-moved.txt`). None clicks (IE-X). What the owner is told moves when this lands
is the 32. "0 of 306" from the hash means only "nothing moved in the hash's 3 s".

The 18 by the hash's drive:

archetypes: boxer-four-turbo-unequal, economy-four-15, hot-hatch-16-16v, kei-660-triple-turbo, pushrod-v6-38,
three-cylinder-10-turbo, twin-cam-roadster-18, v6-35-na, v6-35-twin-turbo-pickup; combo/pack/small-four-all;
exhausts/dual-x-resonated-valved; parts/engines: boxer-four-turbo-unequal, kei-660-triple-turbo, pushrod-v6-38,
three-cylinder-10-turbo, turbo-four-20-gdi, v6-35-na, v6-35-twin-turbo-pickup.

The 14 more by IE-X's drives: archetypes: air-cooled-flat-six-36, diesel-20-common-rail, flat-plane-v8-39-twin-turbo,
straight-six-twin-turbo-30, turbo-four-20-gdi, vr6-28; `first` (the default engine); combo/findings/x004-six-launch;
combo/pack/turbo-six-all; parts/engines: air-cooled-flat-six-36, economy-four-15, hot-hatch-16-16v,
twin-cam-roadster-18, vr6-28.

The same holds for my other two counts:

- `g-wall-switch`, 36 of 306 by the hash (the seed alone, its first filing). IE-X's cold starts were run against it:
  36 move, on the seed alone and again with the fade (`iex.md`, its second measure and "36 files move on a cold
  start"). The count agrees; I have not compared the names.
- `g-solve-open`, 306 of 306 identical by the hash. IE-X's drives were not run against it for a census, so far as I
  know; its "0 of 306" means nothing moved in the hash's 3 s, and nothing more.

## The copies' table, as printed

```
row | event | bound | mend: own red/8, any red/8, mean worst | base: same
boost.model+fuel.model+sound.model / turbo-six-mild / pull | lift | 2.45 | 0/8, 5/8, 1.96 | 0/8, 6/8, 1.66
engine.custom+boost.model+exhaust.model / small-four / pull | lift | 1.97 | 0/8, 0/8, 1.30 | 0/8, 0/8, 1.37
engine.custom+exhaust.model+voices.model / turbo-v8-dual / pull | shift 2-3 | 2.58 | 0/8, 0/8, 1.96 | 0/8, 0/8, 1.96
engine.wallHeat+boost.model+exhaust.model / turbo-six-mild / pull | the rest | 2.77 | 0/8, 6/8, 1.47 | 0/8, 4/8, 1.71
engine.wallHeat+boost.model+sound.model / turbo-six-mild / pull | lift | 2.45 | 2/8, 7/8, 2.21 | 4/8, 8/8, 2.47
engine.wallHeat+boost.model+voices.model / turbo-six-mild / pull | the rest | 2.77 | 0/8, 5/8, 1.48 | 0/8, 4/8, 1.72
engine.wallHeat+exhaust.model+ecu.model / large-diesel / pull | shift 3-2 | 2.59 | 0/8, 0/8, 1.82 | 0/8, 0/8, 1.82
engine.wallHeat+exhaust.model+ecu.model / turbo-six / tour | the rest | 2.54 | 0/8, 0/8, 1.98 | 0/8, 0/8, 1.98
engine.wallHeat+exhaust.model+ecu.model / turbo-v8-dual / pull | lift | 2.47 | 0/8, 5/8, 1.72 | 0/8, 5/8, 1.72
engine.wallHeat+intake.model+exhaust.model / turbo-v8-dual / pull | shift 2-3 | 2.58 | 0/8, 0/8, 2.02 | 0/8, 0/8, 2.02
exhaust.model+car.model+sound.model / turbo-v8-dual / pull | limiter | 3.25 | 0/8, 2/8, 2.85 | 0/8, 2/8, 2.85
exhaust.model+fuel.model+car.model / turbo-v8-dual / pull | limiter | 3.25 | 2/8, 4/8, 3.12 | 2/8, 4/8, 3.12
valve.model+boost.model+exhaust.model / turbo-six-mild / pull | shift 2-3 | 2.86 | 0/8, 2/8, 2.25 | 1/8, 3/8, 2.35
valve.model+boost.model+voices.model / turbo-six-mild / pull | shift 2-3 | 2.86 | 0/8, 2/8, 2.25 | 1/8, 4/8, 2.35
valve.model+exhaust.model+car.model / turbo-v8-dual / pull | limiter | 3.25 | 0/8, 2/8, 2.77 | 0/8, 2/8, 2.77
valve.model+intake.model+boost.model / turbo-six-mild / pull | shift 2-3 | 2.86 | 1/8, 1/8, 2.30 | 2/8, 2/8, 2.45
intake.model+boost.model+ecu.model / turbo-six-mild / pull | lift | 2.45 | 0/8, 1/8, 1.80 | 0/8, 1/8, 1.60
engine.custom+engine.wallHeat+boost.model / turbo-six-mild / pull | shift 2-3 | 2.86 | 1/8, 1/8, 2.24 | 0/8, 0/8, 2.52
engine.wallHeat+intake.model+boost.model / small-four / pull | lift | 1.97 | 0/8, 0/8, 1.33 | 0/8, 0/8, 1.32
mend own-event red 6/152 any-event red 43/152
base own-event red 10/152 any-event red 45/152
mean worst mend-base: mean -0.048 sd 0.149 mend higher on 3 of 19
```
