# Slow states that stuck in `float` (HEAT, 24 Dec 2026, from 20:55 UTC; the lead's card, on VER's sweep)

## State, 30 Dec 2026 (10:04 UTC)

**Filed, both:**
- `patches/heat-slow-states.patch` 45c99905a909…: the nitrous bottle, the intercooler's core, the tyre's tread. P: keys only, by measure. D: its hunks taken.
- **`patches/heat-exhaust-walls.patch`, sha256 549c39138b9fda2a95f0f6b5ffa10ea0b7cd853b0130305db45882ed23da566e**: both exhausts' walls, over `s1-guard-bounds` 04e6dd49, `heat-slow-states` and `d-car-speed` 6210875e. Two commits; `sim/` f1cbd1f5, `tests/` 089e3d98.

**VER: GO, both commits** (30 Dec 10:38; its own tier the same; the economy four's walls after 1500 s within 0.01 K of its own double-wall copy). **G: GO at 12:21, withdrawn at 12:24 on its own stack's cases: see below; traced, not the walls; G's word on that is awaited.** P's values bake runs with it since 12:21, 16th of the tables' twenty. Reader from now: VER2.

**Its checks, on that very tree (a50a266c):**
- Build: no warning. Lint: ok, 733 sources.
- **The whole tier: 1056 passed, 1 failed, 0 skipped of 1057:** `host.sim.bakes`, the keys, by design. The ten `ref.null` entries, `exhaust.harness` and `exhaust.engine-1` pass, bit for bit against the mended copy.
- Nightly: fuzz, guard, and "model 1 at its defaults is model 0 in the engine, every layout, in full", 9 of 9; core's `[guard]` 11 of 11.
- Applies after `heat-coolant`, `d-neutral-paddle`, `h2-idle-law`, `heat-slow-states` and `d-car-speed` without a conflict; not built so.
- **The census: 297 of 306 move** (against `d-car-speed`'s tree). The nine that do not: the five two-strokes, `cams/compression-brake` and three of `combo/findings`.

**The nulls of the older exhaust against `sim/ref` as it is, without the stated change:** all ten `ref.null` entries fail, at -3 to 17 dB for a bound of 100: every preset, every layout, all views and rates. **They part at once, not after minutes:** the first sample that differs comes 0.05 s after the key on `v8.json`, 0.08 on `v10.json`, 0.23 on `combo/small-four`. By the second second the v8 is at 7 dB, and all three are at -2 to -4 from the pedal on. One last bit in a wall sends the two engines apart. With the change all ten pass. So nothing compares with the untouched original any more but through the stated patch, as with D's.

**The Scope's case, red on 25 Dec: the case was wrong, not the mend.** It held ONE idle cycle's peak pressure to 1.0 MPa. Idle cycles peak from 0.94 to 1.47 (sd 0.1). Twelve runs a float's step apart: red on 4 without the walls, on 5 with them; 480 later cycles a tree: mean 1173 and 1175 kPa, sd 99 and 100. The bound stays (34 kPa in the plenum compressed ten to one is some 0.7 MPa: it does tell a burn); the mean of ten cycles is held to it: 1.15 to 1.17 on all 24 runs. Second commit of the patch; the lead's ruling: accepted, with VER's read.
  - **Which way the bound reads: AT LEAST.** The mean peak must be over 1.0 MPa; 1.15 to 1.17 passes with some 15 % in hand.
  - **What the case is for:** that the Scope's pressure trace is cylinder 1's own, whole and in Pa: compression with a burn on it, its top near the top of compression (the next check). It catches a trace too low by a seventh or more, or one without its burn (some 0.7 MPa, by arithmetic).
  - **A break still red:** the trace written a fifth low in `scopeTap` (`engine.fm:1854, :1930`): mean 928 kPa, red. **And the burn put out, by measure (30 Dec 10:40, VER's open point):** cylinder 1's heat set to 0 (`cy->qTot`, all five places in `combustion.fm`), the engine running on the rest: ten cycles' mean **720 kPa, red**; the cycles 700 to 734, at the top of compression. So the bound stands 0.28 MPa over compression alone and 0.15 under the burning mean. (My first two tries broke `charge1()`'s firing, which the default build does not use: nothing moved by a bit, and the case passed for that reason.) **What it does not catch:** a trace a tenth low passes. The old form was no sharper: it read one cycle against the same figure.

**For HEAT's NEXT patch, words only, never while a bake runs (a comment under `sim/` moves the keys):**
- G's nit: `heat2.fm` says "up to 33 K short", `refexhaust.fm` and `ref-exhaust-walls.patch` "up to 28 K". Both are true, of different exhausts. One wording for all: "after 25 minutes of idle from cold, 10 to 33 K short on three builds of the new exhaust, 7 to 28 K on two of the older".
- D's line (the lead, 30 Dec 10:05; D's words, VER's LOW), above `applyUnifiedDiff()` in `tests/support/Ref.h`:

```
    // (the applier reads sim/ref's top level only, and skips a hunk line that is wholly empty: a context line whose
    // one space an editor stripped does not match, and the reference is not built: a red naming the hunk, never a
    // silent pass. Keep a stated patch's whitespace as git writes it. VER's LOW, 30 Dec)
```

**G's question, which cases compare `refexhaust.fm` with `sim/ref` itself:** none. It is included by `harness.fm` alone, and only the builder is held against it.

**D's reckoning, for the tread:** stuck 12 K warm, a sport, semi-slick or slick tyre, or a bike's, kept 2 to 6 % of grip it had not earned after a stop; a street, economy or truck tyre nothing.

VER's page: `ver-float-steps.md`. A `float` stepped by less than half its own step does not move. This page: the mend, its cases, what it moves, what is left, and a proposal on a stopped engine.

**Two commits, because one can land and one must wait:**

| commit | what | state |
|---|---|---|
| 1 | the nitrous bottle, the intercooler's core, the tyre's tread | **FILED:** `patches/heat-slow-states.patch`, sha256 45c99905a909838e05543c0b7e9b62b1894dbbbb452d55d92c5f7d55a46309c3 |
| 2 | the exhaust pipes' walls, both exhausts | **FILED:** `patches/heat-exhaust-walls.patch`, over D's `d-car-speed.patch` and its list |

## G's three reds on the walls over its own stack (30 Dec, 12:46 to 13:01 UTC): not the walls

G withdrew its GO at 12:24: its `[rebuild]` cases, 3 of 957 assertions red with the walls, green without. Traced on its stack (`g-junction-step`, `g-rebuild-glide`, `g-rebuild-pack`, `g-three-pass-packed` 6676e6ae, over `s1-guard-bounds`, `heat-slow-states`, `d-car-speed`), with and without the walls' patch; G's figures come out exactly.

**What a load does to the walls, by the code:** on a stopped engine they are put at rest for the new build (`slots.fm`, `heat.rest`). A part changed while it runs keeps them (`exhaust.fm` `apply()`, "the heat kept"), in float as in double; a part that was not there starts with its WALL at the last rest's temperature, and with its GAS at its neighbour's (`heat2.fm`: a section off carries the gas through).

| red | what it is | with the walls | G's base |
|---|---|---|---|
| (a) `v6-35-na` after the default: a flag 0 for 1 | a pipe on its switch's threshold as it warms: 0.5008 or 0.4997 for 0.5. Walls 288.1500 K at the start on both routes | flips | flips too: 2 of 7 runs, walls + 0.03 K |
| (b) hot vee, crossover typed 1 or 0 to 2: rms 0.733, 0.825 | its idle fails 10 % against ITSELF: 45 % of pairs built the same, 2.5 s on | typed over built, 12 runs: 1.01, 1.00 | 1.05, 1.01; 47 % of pairs |
| (c) `first`, muffler typed off: sharpest 1.344 | one draw of the noise | 60 seeds: 0.98 (1.5 sigma), none outside | 1.01, none outside |

### The dip into an X itself (G's card, after the window): not a cold start, 15:24 UTC

On G's base, the four-cam at idle typed into an X: 0.907 and 0.911 of the built for half a second, as G has it. Walls within 0.02 K in every section. The engine's own state differs, and fades on the dip's scale (12 seeds, typed over built): smoothed exhaust flow 0.967 at the switch, 0.985 at 0.5 s, 0.992 at 1 s, 0.998 at 2 s; port gas 1.020, 1.013, 1.009, 1.003; speed equal. A lead, not shown: 1.5 % of flow is not 9 % of sound.

### Do the walls deepen the crossover's transient? No (15:10 to 15:27 UTC)

G, by seeds, hot vee held at 1500 rpm, crossover 1 to 2, half a second on: rms of the built 0.924 without the walls, 0.898 with (12 seeds, some 3 standard errors, one row of eight looked at). Its reading, not shown: walls warmed by the H carry into the X.

| 1500 rpm, typed over built, 0.5 to 1 s after the switch | G's base | with the walls | paired difference |
|---|---|---|---|
| **G's own harness** (`holdSpeed` from the key's end), 36 fresh seeds (predicted: within 0.012) | **0.913** | **0.911** | **-0.002 (standard error 0.007)** |
| the same, eleven of G's seeds | 0.906 | 0.899 | -0.007 (0.012) |
| on the dyno: closed pedal, 36 fresh seeds (predicted: within 0.010) | 0.987 | 0.981 | -0.006 (standard error 0.007) |
| closed pedal, G's twelve seeds | 0.988 | 0.986 | -0.002 (0.009) |
| pedal 0.4, 12 seeds | 0.977 | 0.972 | -0.005 (0.007) |
| full pedal, 12 seeds | 0.977 | 0.982 | +0.005 (0.004) |

- **The carrier is not there:** at the switch the typed and the built walls stand 0.08 K apart at the most (pedal 0.4), 0.005 K with the pedal closed.
- **The dip is G's, and real on both trees** (0.91): it shows where the engine holds its own speed by its pedal, and is a third as deep on the dyno.
- CORRECTED: I had written that G's base moved by itself from 0.900 to 0.924. Those were two ways of seeding (close seeds after the first block, then the recipe's), not a drift.

(The recipe for independent runs: `heat-seeds.md`.)

**A trap, and I was in it: runs nudged by a float's step are not independent.** They share the engine's one random stream, so the same loud firing decides them all. For (c) 80 nudged runs read 1.14 at "12 sigma"; with 60 seeds (`noise.rs` written at block 5, the same in both runs of a pair) it was 0.98. **So the counts of chance on this page made with nudges are worth less than they say:** the census's control (seven outside the spread for five expected; a lean of two sigma) and the Scope's twelve runs. What they showed stands without the counts: the tip alone spreads as far as the patch moves it, and turns that case red by itself.

## The mend: a `double`, each time

The arithmetic of every step is as it was; only the sum is kept in double. Why not a slower pace with the heat gathered between (as `core/heat.fm` does at 20 ms): that moves the dead band and does not close it, and changes when the state is read. The cost is one double add:

| state | stepped | where |
|---|---|---|
| the walls (7 and 5) | every 16 samples | `exhaust/heat2.fm`, `exhaust/exhaust.fm` |
| the core | every 16 | `boost/machine.fm` |
| the tread | every 16 | `vehicle/tyre.fm` (its `u`, one line up, was a double already for this reason) |
| the bottle | every sample, only while it flows | `boost/machine.fm` |

**The audio's cost:** none seen. Five runs a tree of 30 s at 3000 rpm: the runs of one tree differ by up to half, the fastest of each tree by at most 3 %, in no order.

## The cases, bounds stated before the run

| case | bound | tip | mend |
|---|---|---|---|
| walls set 5 K under their rest, a minute at the control's step against steps of 0.1 s | 0.05 K, where 0.2 K and more is due | 0.000 of 0.75 to 1.47 K | within 0.001 |
| bottle against what flowed, 4 s | 1 % | 30 kW: 0 of 0.056 kg; 60 kW: 163 %; 112 kW: 87 % | exact |
| core 2 K warm in still air, 20 s | 0.04 K | 2.000 K, 0.822 due | 0.822 |
| tread 8 K warm at rest, a minute, ten compounds | 0.08 K | nine stay 8.000, one 6.103 for 3.253 | all as due |

## The walls: how far, and what it does to the sound

A cold start and 25 minutes of idle, `float` short of double at the end, K (one run each):

| build | header | collector | main | muffler | tail | the tail's gas, cents flat |
|---|---|---|---|---|---|---|
| economy four | 19.1 | 13.9 | 32.8 | 18.4 | 18.7 | 51 |
| V12 | 19.7 | 13.9 | 29.3 | 28.8 | 20.4 | 59 |
| 5.7 V8 | 17.9 | 10.4 | 24.4 | 29.9 | 18.3 | 46 |
| older exhaust, `v8.json` | 10.8 | 6.9 | 22.1 | 27.7 | 17.7 | 43 |
| older exhaust, `combo/small-four` | 10.2 | 7.1 | 22.1 | 28.1 | 18.5 | 49 |

- The economy four's are VER's figures to 0.1 K, by another probe.
- The cents are from the gas's temperature (the speed of sound goes as its root), not from a recording. The header's gas is 3 to 15 cents flat.
- **In the first ten seconds** the walls differ by 0.7 K at most, and the gas by 1 cent on the new exhaust, 8 on the older small four, whose idle itself wandered.

## Why the walls wait

- **`exhaust.engine-1`**: the new exhaust laid out as the reference is the older one's sound to the bit. The new walls alone break it. Both together: identical again.
- **`exhaust.harness`**: the builder against `refexhaust.fm`, the tests' copy of the reference's exhaust. With commit 2: 28 of 29 cases; five readings at -48 to -60 dB for a bound of -60. With the same three lines in a scratch copy of `refexhaust.fm`: **identical in all 26**. That copy was put back and is in no commit.
- **The nulls of the older exhaust against the reference** (the ten `ref.null` entries of the tier): all pass with commit 2 against the mended copy. Against `sim/ref` as it is all ten fail: the head of this page.
- **What `refexhaust.fm` is: ours, so it is edited, with the reason in its head.** It is "a test's copy, card G" of a part of the original's `engine.fm`, in no `SEED.tsv`, and it already differs on purpose (the carved ducts, `settle()`, the parts left out). G's word is wanted on that too.
- **`sim/ref` is not touched:** its change is `tests/sim/ref-exhaust-walls.patch`, applied to D's copy in the build tree.

## Commit 1's own checks (581080b5 over `s1-guard-bounds` 04e6dd49; `sim/` 300f5170, `tests/` 822ce8af)

- Build: no warning. Lint: ok, 731 sources.
- **The whole tier: 1053 passed, 1 failed, 0 skipped of 1054.** The one: `host.sim.bakes`, the tables' keys, by design.
- Nightly fuzz and guard entries 8 of 8; the core package's `[guard]` 11 of 11.
- Applies after `heat-coolant`, `d-neutral-paddle`, `h2-idle-law` and `d-car-speed`, in that order, without a conflict (not built so).

**An earlier red, not this patch's:** without the guard's patch the nightly fuzz fails shards 100 to 149 and 200 to 249, on the untouched tip as with mine.

## What moves

As filed, the walls' patch moves **297 of 306**, since the older exhaust is in it. (The first form, the new exhaust's walls with the three others: 111, the 83 on the new exhaust and 28 more with an intercooler.) **Commit 1 alone: 58**, each with an intercooler, 14 of them archetypes.

**The tables: baked values move with the walls** (P, 30 Dec 10:08, the knock stage against the window's tree): turbo four 26 of 64 cells, the most 3.2 degrees and only one over 1; hot vee 26, most 0.7; hot hatch 3 and flat-plane 4.5 5, most 0.2. The turbo four's cam torques move by 0.1 to 1.6 N m, its chosen advances by one or two 5 degree steps, on flat tops. It is the drift after the settle, which float walls could not make. **I had expected little; so the walls go in before the values bake.** `heat-slow-states` moves keys only.

### Is the speed's change the patch, or a coin? A coin (25 Dec, 00:03 to 00:21 UTC, the lead's question)

On 31 of the 58 the census's last speed moved by over 10 rpm, on one by 250. **The control:** the census's own script on the tip, the core's first temperature moved by 1 to 10 steps of a float (3e-5 K each), which is nothing physical.

- **The tip alone, so nudged, spreads as far:** 330 rpm on the worst build (1098 to 1428), where the patch moved it 250.
- **Why so wide:** the last instant is one second after the pedal lifts from full, the revs still falling. (I had called it "4 s from cold": wrong.)
- **Patched and nudged alike, the two spreads lie over each other** on all 31. Seven un-nudged patched runs fall just outside the tip's eleven, by 30 rpm at the most; by chance alone some five would.
- **A lean I looked at:** with the un-nudged runs left out, the patch's means are lower by a median of 1.4 rpm, two sigma over the 31. The core's temperature at the end does not explain it: on seven builds it differs by 0.08 K at the most, to both sides, no more than a nudge moves it on the tip. I take it as chance, and it is 1 rpm if not.
- **For the census itself:** on a build with an intercooler its last speed is worth some 15 to 330 rpm. A hash that moves says "a bit moved", and the speed beside it says nothing of how much.

| build (rpm at the last instant; * outside the tip's spread) | tip | patch | tip, 11 runs | patch, 11 runs | means, tip / patch |
|---|---|---|---|---|---|
| parts/superchargers/supercharged-v8-62 | 1418 | 1168 | 1098 to 1428 | 1142 to 1373 | 1300 / 1263 |
| parts/turbos/rotary-twin-13 | 1020 | 887 * | 914 to 1020 | 860 to 989 | 956 / 928 |
| parts/turbos/tractor-15-inline-six | 864 | 947 | 851 to 951 | 858 to 967 | 889 / 926 |
| parts/turbos/flat-plane-v8-39-twin-turbo | 940 | 858 * | 865 to 962 | 854 to 967 | 926 / 908 |
| combo/findings/x026-single-small-pipe | 4408 | 4489 | 4408 to 4501 | 4406 to 4504 | 4454 / 4464 |
| parts/turbos/inline-five-turbo-rally | 866 | 945 | 851 to 993 | 846 to 983 | 936 / 932 |
| parts/turbos/diesel-20-common-rail | 928 | 853 * | 860 to 961 | 851 to 960 | 935 / 896 |
| boost/turbo-four | 2366 | 2437 | 2366 to 2445 | 2367 to 2440 | 2397 / 2403 |
| parts/turbos/twin-turbo-hot-vee-v8-40 | 960 | 892 | 862 to 961 | 878 to 961 | 933 / 920 |
| parts/engines/straight-six-twin-turbo-30 | 3884 | 3825 | 3762 to 3893 | 3786 to 3881 | 3849 / 3843 |
| parts/engines/boxer-four-turbo-unequal | 3636 | 3589 | 3584 to 3636 | 3589 to 3634 | 3620 / 3617 |
| boost/roots-v8 | 845 | 890 | 840 to 943 | 832 to 983 | 896 / 902 |
| archetypes/flat-plane-v8-39-twin-turbo | 4660 | 4618 * | 4648 to 4665 | 4617 to 4663 | 4660 / 4645 |
| parts/turbos/v6-35-twin-turbo-pickup | 859 | 896 | 856 to 961 | 850 to 964 | 907 / 914 |
| parts/turbos/three-cylinder-10-turbo | 906 | 870 | 851 to 962 | 848 to 1026 | 914 / 910 |
| archetypes/boxer-four-turbo-unequal | 4078 | 4042 * | 4053 to 4103 | 3977 to 4103 | 4081 / 4073 |
| parts/turbos/boxer-four-turbo-unequal | 935 | 971 | 850 to 995 | 905 to 983 | 931 / 942 |
| boost/twin-turbo-v8 | 947 | 918 | 852 to 949 | 842 to 936 | 924 / 888 |
| parts/engines/twin-turbo-hot-vee-v8-40 | 4025 | 4053 | 3952 to 4054 | 3958 to 4055 | 4026 / 4036 |
| archetypes/diesel-20-common-rail | 2280 | 2259 | 2257 to 2286 | 2259 to 2287 | 2273 / 2273 |
| parts/turbos/kei-660-triple-turbo | 958 | 937 * | 958 to 1064 | 917 to 1052 | 1015 / 999 |
| archetypes/tractor-15-inline-six | 783 | 763 | 762 to 785 | 763 to 788 | 773 / 775 |
| archetypes/v6-35-twin-turbo-pickup | 3386 | 3366 | 3323 to 3386 | 3322 to 3376 | 3340 / 3341 |
| archetypes/straight-six-twin-turbo-30 | 4257 | 4274 | 4257 to 4288 | 4211 to 4286 | 4274 / 4267 |
| parts/turbos/straight-six-twin-turbo-30 | 931 | 948 | 870 to 975 | 855 to 967 | 933 / 908 |
| archetypes/kei-660-triple-turbo | 4007 | 3990 * | 3991 to 4010 | 3990 to 4012 | 4002 / 4001 |
| combo/findings/x022-supercharger-itb-small-charge | 859 | 874 | 853 to 894 | 867 to 897 | 869 / 877 |
| parts/engines/diesel-20-common-rail | 2089 | 2075 | 2059 to 2097 | 2059 to 2095 | 2082 / 2078 |
| parts/engines/supercharged-v8-62 | 2669 | 2681 | 2667 to 2682 | 2660 to 2681 | 2674 / 2671 |
| combo/findings/x026-redline | 2062 | 2074 | 2044 to 2093 | 2044 to 2085 | 2073 / 2063 |
| parts/engines/pickup-diesel-67-inline-six | 1677 | 1667 | 1662 to 1688 | 1663 to 1687 | 1675 / 1673 |

## Left, on purpose

- **The exhaust port's wall** (`exhaust.fm:874`): 0.4 to 0.8 K, on gas hundreds of kelvin hotter.
- **The rattle filters** (`gears.fm:264`, `bike.fm:140`): some 0.1 rad/s, by VER's reading and mine.
- **My own coolant** (`core/heat.fm`), gathered over 20 ms: it stands within some 0.7 K of its rest, and 1.7 K with `heat-coolant`'s larger block. By reading; only near the air's temperature, where nobody runs.
- `vehicle.fm:1060` (`float won`), the rotor and the long ledgers: VER's page, not mine here.

## A stopped engine: a proposal, nothing built

**Now:** seconds after the key, once the room is quiet, nothing is stepped (`Engine::audible()`, `engine.fm:2317`). Every temperature stands. An engine stopped for an hour starts as hot as it stopped.

**What a restart should find:** each temperature moved by the time that passed, in one step as it wakes. The laws are there already, and all are plain decays once nothing burns:

| state | towards | in |
|---|---|---|
| coolant | the air | 5.7 V8: some 21 minutes, 52 with `heat-coolant` |
| oil, chamber walls | the coolant | 4 and 2 minutes |
| pipes | the air | 3 to 8 minutes |
| core, tread | the air | 22 s; 2 minutes |

By these laws a warm 5.7 V8 in 15 C air restarts, after ten minutes, at some 338 K (354 with `heat-coolant`); after an hour at 293 (313): with its cold idle, as it should. Whether 21 or 52 minutes is right for a real car standing is not sourced here.

**What it would take:**
1. A count of the samples asked for while silent, in `Engine::process` (it is called then, and returns silence). One whole number.
2. At the wake, one function a package: `rest(seconds)`. The coolant first, since the oil and walls follow it. The pipes by their own `soak()` with no flow, in large steps, as a configure does today inside the same call.
3. Three rulings: whether time with the application closed counts (I would say no: it starts warm by its own setting); whether a held warm engine (the dyno, the bakes) is left alone (yes); and that a test which stops, waits in silence and starts again will move.

**Its worth:** a hot restart after a pause sounds hot for a pause of any length now. Small beside the walls, and it can wait.

### The lead's rulings (30 Dec, 10:14): a card after the window, to the owner first; nothing built until they say

1. Time with the application closed does not count.
2. A held warm engine (the dyno, the bakes, any case that holds a temperature) is left alone.
3. A test that stops, waits in silence and starts again will move: each named before the patch with what it will read; no golden made again without its measured reason.

### How long a real engine takes to cool: about 100 minutes, not 21 or 52 (read 30 Dec)

**California Air Resources Board, "Study to define cold and hot start emissions", 93-322 (ww2.arb.ca.gov, open), figure III-5:** a 1996 four-cylinder Honda Accord, its coolant's temperature at the start after soaks of 0 to 720 minutes, in air at 50, 75 and 100 F. Read off the plot to 2 K:

| air | after 10 min | 30 | 60 | 120 | 180 | time constant, from the 10 min point |
|---|---|---|---|---|---|---|
| 10 C | 102 C | 81 | 66 | 44 | 27 | 100 to 112 min (60 to 180 min) |
| 24 C | 103 | 85 | 75 | 53 | 39 | 105 to 115 |
| 38 C | 104 | 91 | 81 | 63 | 50 | 101 to 118 |

- **It first RISES for some ten minutes**, by 5 to 12 K: the block's heat with no flow to carry it. We have none of that.
- Faster at first (some 80 min over 10 to 30), slower at the end (some 145 at 300).
- Its 50 minute points lie under its 60 minute ones. The report's reason: that test followed one cold overnight start, the 60 minute one several short soaks. I left them out.
- **A second, coarser:** a lorry's log (OSTI 1766833, page 11): near 90 C to near 80 C over a 17 minute stop: some 100 to 130 minutes for air at 10 to 25 C. Its air is not given.

**Ours, by the law of `heat.fm`:** a 2.0 litre 17 minutes, 42 with `heat-coolant`; a 5.7 V8 21 and 52. **So a stopped engine would cool some two to two and a half times too fast even with `heat-coolant`, and five to six times without** (the V8 against a four's figure: no V8 was found). The loss with the thermostat shut (10 W/K by the litre to the 0.7) is too large for a car standing. If the card is built, the standing loss wants a figure of its own, some 0.4 to 0.5 of that; the running one is another matter, with air moving over the block.

**What a person would hear:** the cold idle ends at 55 C. At 100 minutes, a warm engine in 15 C air is at some 80 C after twenty minutes and 59 after an hour: **no cold idle after either.** By today's law it would be at 46 and 20 (the 5.7 V8), with `heat-coolant` at 69 and 40. So the line to the owner should not promise a cold idle after a twenty minute pause: a real engine has none.

## The Default and the V8 from cold: the walls' patch moves them, by design (30 Dec 23:52 UTC; the lead's question, N3's row)

**By design, and written above:** "The census: 297 of 306 move", both exhausts, `default.json` and `v8.json` among them. **At every temperature, not in the cold alone.** The null test holds because its reference takes the same change (`tests/sim/ref-exhaust-walls.patch`, a stated one on D's list): it proves the engine equal to the original WITH its walls in double, not to `sim/ref` as it lies.

**The three split,** 253 K, bench, 60 s from cold, 3 s stopped, 60 s, each over `main` alone: `d-car-speed` and `heat-slow-states`: **every value the same.** `heat-exhaust-walls`: from the first wall step the engine runs, 0.25 to 0.33 s.

**What differs is the exhaust pipe's wall** (the headers' read here): 0.1 to 0.2 K on the Default, 0.2 to 0.8 on the V8, a float's stuck steps now taken. From it the gas's temperature, the pipes' tuning, and each burn a hair. **The rest is chance, and here is its size.** `main` against itself, six other moments of the same engine:

| | most apart after the restart, rpm | the first minute | settled idle, off `main`'s |
|---|---|---|---|
| Default: the walls' patch | 689, at 0.5 s (the catch) | 42 | 0.4 |
| Default: six moments of `main` | 240 to 816 | 38 to 92 | 0.0 to 0.3 |
| V8: the walls' patch | 146, at 6.3 s | 8 | 0.2 |
| V8: six moments of `main` | 91 to 220 | 6 to 15 | 0.1 to 0.4 |

(Speed read every 64 samples, so larger than N3's 0.2 s means.) A restart catches and falls from its flare on single firings: one burn's difference moves the moment, and two steep curves a moment apart are hundreds of rpm apart. In a car the load holds the speed.
