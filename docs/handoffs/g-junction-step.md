# G: the junction family: a size gliding steps what a junction and an end see once a control step

Card G. Predictions 24 Dec 05:54Z (below, kept as written); filed 08:16Z; **refiled 12:28Z** (the next section). A SIMULATOR patch, a
document only: the integrator lands it. Scratch: G's `duct/predictions.md` (each prediction stamped before its run).

## v6, 24 Dec 17:49Z: v3's `sim/` (306d784a) WITH THE THREE-PASS CASE: THE FORM, FOR READING (v4 and v5 WITHDRAWN)

**v4's `sim/` is withdrawn, and v5 with it** (the lead, 16:31Z and 16:34Z; reached me 17:49Z): VER-G tried (d), a
new end's `dLast` kept, where I had not, and it is NOT to the bit there. So the two lines in `XNet::open` STAY.

**The patch:** `docs/handoffs/patches/g-junction-step.patch`, four commits, sha256
`3af20f0aad72e635375fef74577c366acd0f4b9706fe4b3fe49fd8ed22fd185f`, on `9c15a372`, tree `81a2033b`, sim `c4a2bd17`
(v3's: the first commit's patch-id equals the filed v3's, so VER-G's GO on v3 carries; v3's finished checks stand: the
whole tier 1052 of 1053 on `d03f33a`, the census 302 of 306, `ref.*` 43 of 43, the fuzz 6 of 6, `[guard]`). The
fourth commit is the three-pass case (tests only), as in v5's section below. **Its run on v6 (`a7911196`), as
predicted:** the default row 1.1994 (bound 1.81); the nightly 1.2041 at idle and 1.7546 held at 3000 rpm (1.81, 2.63),
40 assertions; the exhaust's default entries (`ctest -R ^exhaust. -LE nightly`) 4 of 4. **FOR READING.**

**(d)'s row, where it was tried and where it is not to the bit:**

| where | v4 (the two lines out) against v3 | measured by |
|---|---|---|
| the patch's 230 rows | the same to four places | G |
| rebuilds by `crossD` and by `tailD`, three builds | the same bits | G |
| tails of 0.02 and 0.05 m at 48 and 96 kHz, two rebuilds, three builds | 24 of 24 the same bits | G |
| tails of 1 mm at 96 and 48 kHz, `first` and the four-cam V8, idle and held | 64 of 64 the same bits | VER-G |
| to OPEN STACKS (`primaryTo` -1) of 20 mm or 1 mm, an own `primD` | **21 of 32** the same bits | VER-G |
| a rebuild 5 ms into an open stack's glide | **0 of 32** | VER-G |

My reason (a new system starts at rest; a first wave must cross the whole system before it reaches an end) holds for
a tail. It does not hold for an open stack, whose end sits right behind a valve that may be open. Not heard as a
click (v4's sharpest corner within 4 % of v3's over 48 rebuilds), but not to the bit, so the lines stay. VER-G's 138
earlier runs held no such end.

## v5 (WITHDRAWN: it stands on v4's sim/), 24 Dec 16:32Z: v4 plus the three-pass muffler's case (tests only; `sim/` as v4, 4f47eaf5)

**The patch:** `docs/handoffs/patches/g-junction-step.patch`, four commits, sha256
`2b9d074d3cf39f1b4ac0ba78986380718905e8789a104c0d39fc72489922b7d6`, on `9c15a372`, tree `0d0f59ca`, sim `4f47eaf5`
(v4's, so VER-G's GO on `sim/` carries). The fourth commit is the case the first filings lacked (the lead 13:39Z,
VER-G's drive): `first` with a three-pass muffler (`exhaust.mufKind` 3), the main pipe's bore stated 0.055 and typed
4/3 at 4 s, at idle and held at 3000 rpm at half throttle, against the same start left alone; ten starts nightly, one
in the default tier. Bounds drawn from v4's own ten by the week's rule (each predicted before its run,
`g-predictions-24dec.md`):

| row | the tip | v4 | the area losses' ramp back (v2) | bound |
|---|---|---|---|---|
| idle | 1.13 (highest 1.19) | 1.16 (1.20) | 3.81 (3.93): red | 1.81 |
| held at 3000 rpm | 0.97 (1.75) | 0.98 (1.75) | 7.12 (7.64): red | 2.63 |

On the rally five's straight-through muffler (one of the builds whose losses act) the ramp made no difference (1.53
with it, 1.57 without, the tip 1.54), so it has no row: the ramp's fault was the three-pass branch's own. v5's whole
tier and its nightly, as read on v5 itself:

- **The whole default tier: 1052 of 1053 on `4e4aa537`** (v5). The red: `host.sim.bakes` (program-keyed).
- **The junction nightly:** green, 490 assertions: the three-pass rows 1.2041 and 1.7546 (bounds 1.81, 2.63); the tail
  rows as v4's (`first` 1.6759, the roadster 1.4164, the hot vee 1.4407). Its `sim/` is v4's, so v4's census
  (302 of 306), `ref.*` (43 of 43), fuzz (6 of 6) and `[guard]` stand.

## v4 (WITHDRAWN: (d) is not to the bit on open stacks), 24 Dec 15:30Z (the losses' ramp out; VER-G's break (d) out; every check on v4 itself)

**The patch:** `docs/handoffs/patches/g-junction-step.patch`, three commits, sha256
`ba49a867b2adf3c30dfc0166c7d3d05b286e0661d7eeabac7202aff905f1f0ca`, on `9c15a372` (`git am` on a fresh tree: tree
`89e9370`, sim `4f47eaf`). It applies on the tip and with `g-leave-layout.patch` in either order. Against the first
filing (66b878eb): the junctions' area-loss ramp OUT (the lead's ruling: no measure sees it); the landing's clearing IN
(commit 3: the default tier's red, N1's find); `XNet::open`'s two lines for a new end's `dLast` and `rN` OUT (VER-G's
break (d): to the bit); a line at the node's send saying why it sends with `zJ` (break (a)).

- **The whole default tier: 1052 of 1053 on `136fb48`** (v4). The red: `host.sim.bakes`, the program-keyed V12 table
  (any simulator change; S1's has it).
- **The census:** 302 of 306, the same four (`parts/exhausts/` h-pipe-dual, long-tube-x-pipe, stock-quiet,
  truck-stack: their dials ease at the start). **`ref.*`:** 43 of 43 (41 in the tier, the 2 nightly after).
- **The cases:** all 230 rows (default 5, nightly 225) equal to v3's: default `first` worst 1.5911 (bound 2.51);
  nightly `first` 1.6759, the roadster 1.4164, the hot vee 1.4407 (2.51, 2.12, 2.06).
- **Over `04e6dd49`:** the six nightly fuzz entries 6 of 6, `[guard]` green (core 11 cases, host 4).
- Each prediction before its run: `g-predictions-24dec.md`.

**A CORRECTION: the area losses DO reach the sound, where a build uses them.** My line below ("with every area loss
set to 0, `first`'s sound is identical to the bit: on that build the area losses do not reach the sound at all") is
true of `first` and of the builds tried only, whose mufflers never call `areaLoss`. VER-G measured it otherwise
(13:38Z): with `exhaust.mufKind` 3 (a three-pass muffler) the losses' ramp made `mainD` typed 0.055 to 0.0733 read
4.70 on `first` at idle and 5.48 held at 3000 rpm, against the tip's 1.26 and 0.89 and the losses set at once 1.15 and
0.90. Its reading: in the three-pass branch `shape()` adds the turn's loss to `bKf` after `areaLoss`, and with the ramp
nothing reset it while the size moved. So the ramp was a fault, and out is right for that reason. Where `areaLoss` is
reached, by reading `shape()` (slots.fm): a stepped primary (`primStepAt`), a Helmholtz resonator (`resonator` 2), a
straight-through muffler (`mufKind` 1), a three-pass one (3) and no muffler (0); the reference's chambered muffler (2,
the default) never calls it. Of the 31 archetypes, 8 have such a muffler (all straight-through: the big-bore pushrod
V8, both flat-plane V8s, the rally five, the side-port rotary twin, the high-rev straight six, the two-stage-cam four,
the V12). With `areaLoss`'s two lines at 0, the census moves 7 of 306: the rally five, the rotary twin and the
two-stage-cam four, their three copies under `parts/engines`, and `parts/exhausts/stock-quiet`. On the other five the
areas it joins are, by reading, equal. A case that types a size on a three-pass muffler is being added (red with the
ramp back).

**VER-G's eight breaks, by the lead's rule** (to the bit: the code goes out; small and not zero: it stays if it is the
consistent form, with its figure here and a line in the code). The largest difference from v3 over the 230 rows:

| break | the largest difference | what became of it |
|---|---|---|
| the losses stepped (the ramp out) | 0 on all 230 (v2 against v3): but none of the 230 rows has a muffler that uses the losses (below); on a three-pass one the ramp CLICKS (VER-G) | OUT (the ramp) |
| `nKRamp` not set back | (the losses' ramp's) | out with it |
| (a) a node solving with `zJ` and sending with `z` | 0 on all 230; the census: 1 of 306 moves to the bit | stays: the consistent form; a line in the code |
| (b) the end's `kOut`/`kIn` out of the move | 0.378 (the hot vee) | stays |
| (c) `zJInc` halved | 0.560 (the hot vee) | stays (the ramp itself) |
| (d) `dLast` kept at a new end | 0 on all 230, and to the bit on two rebuilds (`crossD`, and `tailD` given its own) on three builds | OUT: the new system starts at rest and the end's 16-sample ramp is over before a wave reaches it |
| the pair sending with one side's `z` | caught: the cases fail (VER-G) | stays |
| the hot vee's worst over the first filing's (1.44 against 1.37) | the same with the losses' ramp in (v2): not the losses' | why it differs from the first filing's: not traced |

## v3 (SUPERSEDED by v4 above), 24 Dec 13:39Z: the losses' ramp out; v3's own checks all read (the breaks' table to come)

The lead's ruling (11:22Z, reached me at 12:29Z): the losses' ramp OUT (code no measure sees is not landed). The patch
file is v3: three commits, sha256 `306d784a0fe3c9c4215bbc87add355214f430cbb14b2ace02cf67ec9588bdc79`, on `9c15a372`
(`git am` on a fresh tree: tree `5a27d6b`, sim `c4a2bd1`): v2 with the junctions' area-loss ramp taken out (55 lines
out of `network.fm` and `slots.fm`, 2 in). The 12:28Z refile below was v2. Its figures are v2's; the ones here are
v3's own, each predicted before its run (`g-predictions-24dec.md`):

- **The whole default tier: 1052 of 1053 on `d03f33a`** (v3). The red is `host.sim.bakes` (the program-keyed V12
  table). (This container's rebuilt toolchain lists 1053 entries where v2's tree listed 1047; not looked into.)
- **The census:** 302 of 306, the same four. **`ref.*`:** 43 of 43 (41 in the tier, the 2 nightly after).
- **The cases:** the default `first` worst 1.5911 (as v2, to four places). The nightly worst: `first` 1.6759, the
  roadster 1.4164, the hot vee 1.4407, under 2.51, 2.12 and 2.06. The hot vee's worst is over the first filing's
  highest (1.37): v2 is run beside v3 in the breaks' table to see whether the losses' ramp did that.
- **Over `04e6dd49`:** the six nightly fuzz entries 6 of 6 (quiet), `[guard]` green (core 11 cases, host 4).

## Refiled 24 Dec 12:28Z (v2, SUPERSEDED by v3 above): three commits; the first filing (`66b878eb`) was red in the default tier

**The first filing failed the geometry-in-place cases** ("lands on the fresh start's engine to the bit": 5 of 25, 105
assertions, every one in the new duct fields `zJTo` and `zJInc`; N1's find, 10:29Z). A size that had glided and landed
left the move's last target and step behind, where a fresh start has 0. I had run the exhaust's cases, `ref.*`, the
census, the fuzz and `[guard]`, but not the whole default tier. That was my miss.

- **The patch now:** `docs/handoffs/patches/g-junction-step.patch`, three commits, sha256
  `0b11fb898dd61d2231461e47ecd255882d546600a8abf2c23abc7c2cdc301c33`, on `9c15a372` (`git am` on a fresh tree: tree
  `26535f2c`, sim `49c80400`). It applies on the tip and over `g-leave-layout.patch`, and that one over it. (It was
  first made at 11:40Z as `99666ab2...d6fc`, the same tree; a container restart lost that copy before it was pushed,
  and it was made again from the same commits' content.)
- **Commit 3** (`sim/exhaust/` only): once a junction's impedance, an area loss or the open end's design has landed,
  the move's targets and steps are cleared. The ramp's count also lands in the older exhaust's pipes (`readRaw`, now
  `Duct::moveJ` from both reads). Those pipes never read `zJ`, so their sound is untouched. With the clearing alone,
  4 fields were left (`exh.prim[].zJN`, the older pipes); with both, geometry in place reads 25 of 25 (11627
  assertions). The builder's sound is unchanged: the census and the cases read as before.
- **Measured on the refiled tree (26535f2c):** the WHOLE default tier 1046 of 1047. The red is `host.sim.bakes`: the
  shipped V12's knock table is keyed to the program, so any simulator change leaves it stale until the keys are baked;
  S1's patch has the same red. The census: 302 of 306, the same four as below. `ref.*` 43 of 43.
  Over `s1-guard-bounds.patch` (`04e6dd49`), `git am` on it: the six nightly fuzz entries 6 of 6 on a quiet machine
  (260 to 271 s each), `[guard]` green (`tee-tests-core` 11 cases, `tee-host-tests` 4).
- **Its place (VER-G, 09:46Z):** it is the fourth of a set. Alone on today's tree, a WIDER tail bore still clicks 18
  to 48 times on `first` and the hot vee: the wall filter's click, which `g-wall-switch` mends. Over `g-wall-switch`
  (`e8a9d9a4`), `g-filter-order` (`ff47b355`) and `g-wall-rise` (`251f60f3`), the wider bore reads `first` 1.29 to
  0.76 of the engine's own corner, and the hot vee 2.07 to 0.75. The four land together, the walls' three first.
- **The area losses' part (VER-G's LOW): no case can hold it, measured.** Six sizes typed 4/3 (`primD colD mainD
  tailD resD crossD`), five starts, `first` and the hot vee, at idle and at full throttle: with the losses set at once,
  every figure reads the same as the mend to four places. On `first` with `mainD` typed, the two sounds are identical
  to the bit (431616 samples). With every area loss set to 0, `first`'s sound is also identical to the bit: on that
  build the junctions' area losses (`areaLoss` in `shape()`) do not reach the sound at all. Whether the part stays is
  put to the lead. VER-G's other breaks: six of the eight pass (a node solving with `zJ` and sending with `z`; the
  end's `kOut`/`kIn` out of the move; `zJInc` halved; `dLast` kept at a new end; `nKRamp` not set back; the losses
  stepped); the pair sending with one side's `z` fails.
- The predictions and results of 24 Dec are in `g-predictions-24dec.md` (the scratch log, rebuilt after the restart).

## Filed 08:16Z (the first filing): `patches/g-junction-step.patch`, parts (1) and (2) only

- **The patch (first filing, replaced):** two commits, sha256
  `66b878eb6d48a56cc30184c4bf89564d8ee1ba92bc5b099ff18dab6ce9c2b138`. It goes on `9c15a372` (`git am`, checked on a
  fresh tree: tree `6483152f`, sim `ac77ec9b`); `git apply --check` clean on the tip `03dd97ad`, whose `sim/`,
  `content/` and `tests/sim/exhaust/` are those of `9c15a372`. `scripts/lint.sh` ok on the tree.
- **Commit 1** (`sim/exhaust/` only): while a builder pipe's area moves, the impedance its junctions see
  (`Duct::zJ`, in `network.fm`'s node, pair, house and extp solves; the open end and the port keep `z`), the junctions'
  area losses (`bKf`/`bKr`, `slots.fm` `areaLoss`, moved in `XNet::read`) and the open end's reflection and exit losses
  (`XEnd::design`, moved in `solveOpen` by `XEnd::moveOn`) reach each control step's value over that step, a sample at
  a time. At rest, each is set as before.
- **Commit 2** (`tests/sim/exhaust/TailJunctionTest.cpp`): the tail's bore typed to 4/3 at idle, the sharpest corner
  from 4 s to 9 s against the same start left alone. Default tier: `first`, five starts (0, 1200, 2400, 3600, 4800
  samples), bound 2.51. Nightly: 75 starts, `first` 2.51, the roadster 2.12, the hot vee 2.06 (the week's rule,
  max(mean + 6 sd, 1.5 x highest), drawn on the mend before the breaks were run).

### What was measured on it

| typed tail bore, 75 starts, median (highest) | `first` | roadster | hot vee |
|---|---|---|---|
| the tip | 3.18 (70 of 75 at 3 or over) | 1.34 | 2.32 |
| the mend, (1) and (2) | **1.45** (1.68) | 1.33 (1.42) | **1.12** (1.37) |
| (1) alone: the end's part out | 2.62 (2.94): 60 of 75 over 2.51 | | 1.47 |
| (2) alone: the junction's part out | 2.69: 75 of 75 over 2.51 | | 2.33: 70 of 75 over 2.06 |

- **The default case, five starts:** the mend's worst 1.59, green. The tip's worst 3.32 (5 of 5 over 2.51); the end's
  part out 2.75 (4 of 5); the junction's part out 2.82 (5 of 5). Each break fails it.
- **The census** (`[.simhash]`, the parts, against the tip's sim; number written before the run): 302 of 306
  identical; four move because their dials ease at the start: `parts/exhausts/h-pipe-dual`, `long-tube-x-pipe`,
  `stock-quiet`, `truck-stack`. The pipe-shaping dials glide with an 80 ms time constant (`engine.fm` 1607 to 1611,
  `kDial` at 439), so their pipes' areas move for the first 0.6 to 0.8 s (truck-stack's muffler's first chamber,
  188.7 to 202.4 mm by 0.6 s), and the mend acts there as it does on a typed size. My first prediction (0 move) missed:
  said at the time. A lower bound only: the hash's 3 s.
- **The null:** `ref.*` 43 of 43 on the final tree (41 in the default run, and the two nightly entries, block size and
  the three rates, after). `sim/ref` is untouched, and so is the older exhaust (`exhaust.fm`, model 0), our copy of
  the reference.
- **The guard:** over `s1-guard-bounds.patch` (`04e6dd49`), `git am` on this patch: the six nightly fuzz entries 6 of
  6 (#220 to #225, 705 s on four cores) and `[guard]` green (`tee-tests-core` 11 cases, `tee-host-tests` 4). The new
  stores are none of `carried()`'s.
- **Cost, instructions per sample of sound** (valgrind, cachegrind, the core bench; the JIT's compile taken out by
  differencing a 1 s and a 2 s run; the moving figure from 0.25 s after the bore typed; two runs of each start agree
  to under 600 instructions in 4 x 10^10):

  | | tip | mend | difference |
  |---|---|---|---|
  | `first`, at rest | 37 499 | 37 611 | +112 (+0.30 %) |
  | `first`, the bore moving | 36 828 | 36 988 | +160 (+0.43 %) |
  | hot vee, at rest | 63 283 | 63 521 | +238 (+0.38 %) |
  | hot vee, the bore moving | 62 066 | 62 399 | +333 (+0.54 %) |

  Predicted under 1 % at rest and under 5 % moving: held. Not "none at rest" as I first wrote below: the ramps' counters
  are tested every sample.
- **The hot vee was read on one scroll each** (`twin-scroll-feed`: on all four twin-scroll builds the second scroll has
  no pipe, one direct collector a bank; a content matter, told to N2). The figure is a ratio to the engine's own
  corner and would move with a fed scroll.

### The older exhaust is left as it is (part (3) dropped, the lead's ruling, 07:06Z)

The older exhaust model is the faithful copy of the original simulator; a fast change of its tail's size clicks there
as it does in the original; the newer model does not.

- **Who runs it:** 192 of the 306 shipped builds run the older exhaust after a real start (104 outside `parts/`;
  `parts/` holds 29 under cams, 28 under cars, 31 under tunes). Among the 104: `default`, `v8`, `v10`, `large-diesel`,
  `truck-15l-six`, `truck-15l-six-bobtail`, `diesel-v8-truck`, `diesel-marine-v12`, the bikes, the `engines/ref-*`
  set, `cams/*`, `cars/*`, `combo/pack/*` and `listeners/*`. The full list is in G's scratch, `duct/older-builds.txt`.
- **The one-step landing on the older model is a figure, not a case:** 1424 times the engine's own corner at the tip,
  and 1424 with this patch (it does not reach the older exhaust). IE-1's older case at 6 stays green without (3): its
  typed and dragged drives read about 1 on the tip, on this patch and on (3). The half's 8-times case reads 3.31.
- **Why (3) could not be a sample-at-a-time move there:** the older exhaust reads its pipes through `readRaw()`,
  where `Duct::read`'s advance does not run. And moving its areas a sample at a time breaks `ref.null` (the quad turbo
  4.0 to 4.7 dB against 100), because the reference steps them once a control step.

## What it needs now

VER-G's read of the patch; IE-X's ear on the typed bore (the tip against the mend on `first`). N1: the older column of
its ramp table gets no mend.

## What was measured (23 Dec, 21:21Z to 22:35Z; 24 Dec, 04:55Z to 05:01Z)

The typed tail bore (the residual `g-solve-open` entered the fourth window with): idle, the tail's bore typed to 4/3 at
4 s, 75 starts 80 samples apart, the sharpest corner from 4 s over the same start left alone; median.

| arm (scratch tree on the wall stack, `c83d4e0e`) | `first` | roadster | hot vee |
|---|---|---|---|
| A, as it is | 2.94 (30 of 75 at 3 or over) | 1.34 | 2.32 (2) |
| B, the tail's junction holding the tail's old area | 2.74 | 1.36 | 1.43 |
| C, the open end's design held at the old bore | 2.55 | 1.35 | 2.34 |
| D, both | **1.44** (highest 1.68) | 1.37 | **1.13** |

- Two sources, both stepping once a control step while the bore glides: the junction before the tail sees the tail's
  area (its impedance in `zs`, its area loss `bKf`/`bKr`) in steps; the open end's reflection biquad and exit losses
  (`XEnd::design`, `slots.fm:1561`) are redesigned from the bore in steps. The meter takes the sharpest corner, so holding
  either alone leaves the other as the peak. On the hot vee the junction is the larger. (Predicted B under 1.9 on all
  three and C under 1.6 on `first`: both missed on `first`; D under 1.6 on all three: held.)
- The older exhaust: its tail landed in one control step reads 1454 times the engine's own with `g-solve-open`'s older
  half and 5158 without (`g-solve-open.md`, the last section); the half takes three quarters; the rest, by my reading,
  the older exhaust's own junction before the tail, the same kind.
- The hot vee's figures were read with its turbines on one scroll each (`twin-scroll-feed`): the junction's step is
  downstream of the turbine, but the figure is a ratio to the engine's own corner and would move with a fed scroll.

## The mend, three parts, as predicted (before any code; (3) later dropped: above)

1. **The builder's junctions:** a pipe's impedance and its junctions' area losses move every sample across a control
   step while its area is moving (from the last control step's value to this one's), instead of in one step; at rest,
   the arithmetic as now (nothing moves, nothing is taken). In `network.fm`'s pair and node solves; the area loss from
   `slots.fm`'s `areaLoss`, which `shape()` sets.
2. **The open end's design:** while the end pipe's area moves, the reflection biquad's coefficients move every sample
   between the last control step's design and this one's (the same "only while it moves" as `g-solve-open`'s read-again);
   at rest, none taken. `ends.fm` and `slots.fm:1561`.
3. **The older exhaust's junction before the tail** (`exhaust.fm`): the same as (1), for its pipe-to-tail pair.

## Predictions and bounds, stated then (results: above)

- **The typed tail bore, builder, 75 starts on `first`, the roadster and the hot vee:** with (1) and (2), every start
  under 3 on all three (the aim recorded); predicted medians near arm D's (`first` 1.3 to 1.8, the hot vee 1.1 to 1.8,
  the roadster 1.3 to 1.5). With (1) alone, `first` over 2.3 (C's arm says the end stays); with (2) alone, the hot
  vee over 2 (B's arm says the junction stays). Each part's break fails a case.
- **The older exhaust:** the typed drive of the older-exhaust case (6.28 against 6 on the first tree) under 6 with (3),
  and joins the case at 6 as recorded. The one-step landing (the form kept in scratch): under 6 with (3) and the half;
  I am least sure of this one (1454 now): if it misses, it is said.
- **The dragged drives and the half's case** stay green: the older-exhaust dragged case under 6; the 8-times case
  under 6 (3.31 now).
- **The census, written before its run:** 0 of 306 move in the hash's 3 s (the parts act only while a size moves,
  and no shipped file moves a size in that drive): a lower bound only.
- **Cost:** work only while a size moves; at rest none. Predicted: no change at rest in the cost case.

## What it needed (05:54Z)

- A scratch tree on the branch's tip (the fourth window is on it), the three parts as above, the cases: the typed tail
  bore over 75 starts on the three engines as a [nightly] case and a few of its starts as a default case; the older
  exhaust's typed drive judged at 6; the one-step landing as the half's second case after (3).
- VER's or VER-G's read; IE-X's ear on the rows.

## On the list after this (not before)

- HEAT's finding (24 Dec): on the reference's exhaust, `truck-15l-six` as shipped (engine dyno, 1200 rpm, full pedal,
  warm), the exhaust valve's flow chatters sample to sample (cylinder 1, 175 to 230 degrees after firing: 267 Pa rms in
  the pressure's second difference at 96 kHz, up to 2.5 kPa a step); with `exhaust.model` 1 it falls from 198 Pa to 3
  between `valveSolve` 0 and 1. One look: is it heard at the tail, and is it the reference's own behaviour (held by the
  null test, not changed) or something our build of it adds. X-051 may be its kin.
