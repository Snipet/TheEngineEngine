# G: the wall filters' switch (duct.fm:329), mended: `g-wall-switch.patch`

**REFILED ON THE FOURTH WINDOW'S STACK (14:15Z, 23 Dec): the seed, its field, the off fade, and three cases.** The first filing (41fe1bba, the seed alone, on the plain tree) is replaced. It is read in the sections below that one, which keep their first figures.

Card G, 23 Dec. The patch `docs/handoffs/patches/g-wall-switch.patch` (sha256 e8a9d9a4f9eb2c5722340c70cfb8653cbdb0ceb2d61159a0cef3cf77c37643f8) holds five commits. They go on the stack: the tip bb196ea1 (sim 5a71fa80, unmoved on the tip through 62de26f0) + `n1-pipes-smooth-v2.patch` + `n1-pipes-smooth-v2-2s.patch` + `g-solve-open.patch`.
- **As it lands, CORRECTED 14:33Z (IE-X's catch).** The patches as filed now (g-solve-open 1fd397ae) give sim 9f3b4980, tests 8ba4641f, checked by `git am` of all four on a fresh worktree of bb196ea1.
- **The tests trees, CORRECTED 15:38Z (VER's catch, checked by `git am` of each filing on a fresh worktree of bb196ea1).** Under each `g-solve-open` filing, sim/ is 3f594a4d up to the 12:09 filing, and the tests tree differs only in `tests/sim/exhaust/RadiateTest.cpp`:
  - with the 10:33 filing (fd920df4): tests 977b683d, VER's;
  - with the 12:09 filing (384095ae): tests 41dae1d9;
  - as filed now (1fd397ae, with the tailD commit): sim 9f3b4980, tests 8ba4641f;
  - my measured tree: tests 9327560c. It carried g-solve-open's mend commit alone (b1d39282), without its RadiateTest cases, so it matches no filing. I wrote earlier that it carried the 12:09 filing: wrong for its tests, right for its sim.
- **What was measured.** Every figure below was measured on sim 3f594a4d, tests 9327560c. The two trees differ only by g-solve-open's later commits: `tel.exhaust.tailD` (exhaust.fm, network.fm `openD()`, telemetry.fm) and its RadiateTest case. Those write telemetry, not the sound. I have not re-measured on 9f3b4980; IE-X's second measure runs on it.

1. 9f3ddaba, the seed: a wall coming on takes up its shelves at the wave's steady state, s = (1 − b0)·x.
2. 24bb751f, the field: the seed is gated on its own hidden field `exhaust.wallSeed` (default 1). The identity tests set it to 0.
3. a850ee41, the off fade: a wall going off runs its shelves on for 2 ms (`kWallFadeS`) while the output slides to the bare wave. A wall that comes back on inside the fade is not reseeded. The DuctLanes seed is removed as dead code.
4. 2e1090f0, a case: a wall coming on by itself in steady running makes no click (IE-X's load sweep).
5. 837339e7, a comment: the case states its figures on the stack.

The moved files: under the gate, the seed alone moves the 36 tabled at the end, measured on the first filing. They have not been re-swept on the stack with the fade.

## Evidence on the stack (wtD2 837339e7, sim 3f594a4d, unless said)

- **The edit case** (`WallSwitchTest.cpp`, the three-cylinder's bore +12 %, VER-G's drive). Bounds stated before the run: tick < 0.2 of the idle's loudest sample, peak < 1.5×.
  - The whole cycle (nightly case, 75 starts): held and given back 0.013 at worst, dragged 0.012, none over.
  - With `kWallFadeS` 0 (no fade): 0.316 and 0.308, 34 and 35 of 75 over.
  - On the plain tree (0b92f624, no N1 ramp), the held drive's return glides by itself and reads up to 0.244. IE-X's never-off control reads 0.252 beside it, and both are 15 of 75 over. So the lead ruled the patch is judged on the stack, the tree it will meet.
- **Fade length.** Chosen on the three-cylinder's bore (IE-X's harness, `build.zbore EACH=1`, the worst switch over the idle's loudest):
  - no fade: offs 0.289, ons 0.227;
  - 0.5, 2, 8 and 32 ms: all 0.11 / 0.09;
  - with 2 ms, the run's worst corner equals IE-X's never-off floor within noise.
  - 2 ms because the lengths cannot be told apart. (The resonator-length row is not a wall switch: it is the filter order turning, `filtFirst`, IE-X's find, and it is g-filter-order's.)
- **The steady case** (IE-X's load sweep, `docs/handoffs/probes/iex-steady.txt`). The twin-turbo V8 with other sizes on its pipes, no resonator, 2000 rpm on the engine dyno at a quarter throttle. Two walls come on by themselves as the pipes warm. Bound stated before the run: the sharpest corner from 2.5 s under 3× its surroundings.
  - Measured 1.42 (at 3.10 s, no switch near).
  - With `exhaust.wallSeed` 0 it reads 23.4 at 4.52 s, where the walls come on, and fails.
- **Cold starts, by direction** (IE-X's `build.zstart`, counter-2):
  - The stack without the wall switch: ON 193 switches, 3 over 3× (22.08, 8.86, 7.87); OFF 80, worst 1.51.
  - With it: ON 192, 1 over 3× (the diesel-20's 8.86, the knock, not the wall); OFF 80, worst 1.51.
- **Tier.**
  - `ctest --preset dev` on a850ee41 (the three sim commits; the two after are tests only): 994/996. The reds are host.sim.bakes (EngineTest.cpp:1422 ×5, the shipped bakes keyed on the program, stale under any sim change) and host.sim.cases (:636–637, the turbo-four's top-point hunting, a coin by C's nine copies). Both are red on the stack without the wall switch too.
  - The exhaust's default entries on 837339e7: 4/4.
- **Nightly, every nightly entry run on purpose** (label `^nightly$`, 251 entries, 837339e7): 244/251, 7 red by name.
  - exhaust X-051: the stack predates a5f688d9 (g-chatter-states-solve, on the tip). It runs the old case, which judged the passes.
  - combo.nightly triples, shards 3, 5, 6, 9, 13, 15: the same 13 rows as the first filing's nightly (below), every excess equal to the digit.
  - host.sim.nightly is green.
- **The 13 rows over nine copies on the stack** (the nightly's own judge, `[.boundproof]`; env.temperature 293.15 + 0, ±0.01, ±0.03, ±0.05, ±0.07 K). The wall switch on is compared with `BOUNDPROOF_SET exhaust.wallSeed=0`, which gates the seed and the fade both: the stack without it. **Prediction written first: own-event reds within 2 of 104 between on and off. It read 4 apart: a MISS by its own words**, on the kind side (fewer reds with the switch). The spread explains it: the rows' mean worst differs by −0.003 with sd 0.196, so 2 against 6 is inside what the copies throw. Over the eight nudged copies, the nominal left out:
  - own-event red: 2 of 104 on, 6 of 104 off;
  - any-event red: 14 against 19;
  - mean worst on − off: −0.003, sd 0.196, higher on 7 rows of 13.
  - The 11 files with the switch off are identical, window for window, to this morning's off files on the plain tree: N1's ramp and solveOpen leave these rows unmoved. Eight of the 11 files with the switch on differ in 2–10 windows (the fade), with the same totals.
  - No difference the copies can see.

## The follow-up: `g-wall-rise.patch` (filed 23 Dec 20:14Z; refiled 21:18Z with a fourth commit, cases only), the lead's ruling of 15:30

A SIMULATOR patch, a document only. `docs/handoffs/patches/g-wall-rise.patch`, four commits, sha256
`251f60f31c3786a1cf8a0db5a5c9e589248e223a8a7578da1a016a5ed9908e32` (the first filing, `98c1a5d7…dc1fc33`, was its
first three; VER-G's GO on it, 20:48Z). It goes on this patch's stack (`bb196ea1` + `n1-pipes-smooth-v2` + `-2s` +
`g-solve-open` + `g-wall-switch`): tree `e8c0ae9d`, sim `cc252526` (unchanged), tests `0b6f977d` (`git am` checked on
a fresh tree). It also applies over `g-filter-order` (checked).

**The fourth commit (VER-G's LOW and the lead's two):**
- **Off again inside the rise**, forced at three points: the return at 3/4 of the fade, the bore opened again at 1/4,
  1/2 and 3/4 of the rise (harness.fm `probeWallOff2`); the same bound, under 1.5 of the plain fade's, stated before
  the run (21:00Z). The mend 0.45, 0.73, 0.83; VER-G's break (a fade begun whole there; 0.278 in the engine)
  4.56, 3.23, 1.62. Predicted: the break fails at 1/4 and 1/2 (held), 3/4 unsure (it fails).
- **The whole cycle's 0.021 on Linux alone.** It is drawn from Linux's 600 starts; the case is [nightly], which runs
  each night on Linux, and on macOS and Windows only under a push's [soak-all]. There its bound is the old loose 0.2,
  **not drawn**, until a [soak-all] that goes for its own reason prints their 150 starts (the case prints every tick
  to 4 places); no push is made to get it. It stands in the queue until then.
- On the tip (c83d4e0e): [wall] 4 of 4 (507 assertions; the whole cycle's highest 0.0137); lint ok.

**(1) A wall on again inside its 2 ms fade** (VER-G's LOW: it went from the half-faded wave to its shelves whole in one
sample, 0.23 forced at a quarter of the fade). It now rises back from the weight the fade had reached, by 1/N a sample;
going off inside that rise, it fades from where the rise stood (`Duct::wallRise`). The case, `a wall coming on again
inside its fade slides back up without a step` ([exhaust][wall]): one pipe of the harness, an 8 kHz tone, its bore
125 and 137 mm across the line, the return forced at 1/4, 1/2 and 3/4 of the fade; the tone's notch from the switch
on, against the plain fade's. Bound under 1.5, stated before the run (17:40Z).

| | 1/4 | 1/2 | 3/4 |
|---|---|---|---|
| the mend | 1.00 (its own corner 0.78) | 1.00 (0.51) | 1.00 (0.29) |
| without it (08b8b33f's duct.fm) | 1.75 | 3.59 | 5.36 |

The first run read 1.00 at all three and I did not take it: the largest sits at the switch off itself, the same in
every run, so I ran the old duct.fm under the same case before believing it (it fails at all three). The case now
prints the return's own corner too. Predicted: the mend 0.9 to 1.3 (held); the old over 3 at all three (**a miss**:
1.75 at 1/4).

**(2) The whole cycle's bound drawn from its spread.** VER-G's 450 starts (`probes/verg-wall-starts.txt`, each start's
larger of out and back) with my 150 on the mend, to 4 places: 600, mean 0.0112, sd 0.0011, the highest 0.0140. The
larger of mean + 6 sd (0.0177) and 1.5 times the highest (0.0210): **0.021**, in place of 0.2. My 150: mean 0.0114,
highest 0.0137, none over. VER-G's six breaks that passed under 0.2, each read here (predictions written 18:46Z):

| break | the whole cycle at 0.021 | the forced case |
|---|---|---|
| the backward wave not seeded | **fails**: 0.130, 61 of 150 over (I predicted a pass: a miss) | passes |
| the backward wave not faded | passes: 0.0137 | passes |
| a fade of 0.1 ms | **fails**: 0.046, 99 of 150 over | passes |
| the shelves standing still in the fade | passes: 0.0190 (I predicted a fail: a miss) | passes |
| seeded again inside the fade | (never met by itself) | **fails**: 7.05, 4.69, 2.39 |
| the fade not ended by a wall coming on | (never met by itself) | passes: 1.00 |

Held: three of six. Not held: the backward wave not faded, the shelves standing still in the fade (0.0190 against
0.021), the fade not ended by a wall coming on.

**(3) The steady case says what it guards:** the seed at a wall coming on, through its field; not the fade. It prints
`tel.exhaust.walls` (new, read only; `docs/models/exhaust.md`) each time it moves: 11 from the start, 13 at 4.517 s,
15 at 5.998 s. Read every 80 samples, so a pipe off and another on inside one read would not show. Still 1.42 at 3.097 s.

**Measured:** on the tip (af386965), [wall] 4 of 4 and lint; the exhaust's default set 58 of 59 on the same
simulator before the tests' last edits (comments and the 0.021), red X-051 alone (the stack
predates `a5f688d9`: I had predicted all green and forgot it, a miss). **Census, its number written before the
run (19:58Z): 0 of 306 move in the hash's 3 s** (TEE_SIMHASH_PARTS=1, through TEE_CORE_SIM against 08b8b33f's sim): a
lower bound; the rise acts only on a wall on again inside a fade, which no drive met by itself (VER-G's 94 drives).
VER-G confirms this patch alone.

## Owed before a window

- The 36 moved files table (at the end) is the first filing's, the seed alone. It is swept again on this stack, with the fade, before the patch enters a window.
- X-051's red on the stack is the stack predating a5f688d9. When the fourth window is called, the refile's base note is rebased onto the tip that window makes.
- It waits for two things that are not G's: the fourth window landing under it, and X's judgement over copies (being reworked with like-for-like references).

## The first filing (07:15Z, 41fe1bba: the seed alone, on `g-valvesolve-default-0.patch` 0b92f624), kept for its figures

## What it mends

A pipe's wall filters (three first-order shelves, `Duct::wallOn` when the loss at 10 kHz passes 0.5 dB) switch on
and off as the gas warms or a length or bore is edited. At an off→on switch the shelves took up the states they held
when they last went off. Those states belong to another moment's waves, so the sound stepped in one sample: a click.
IE-X measured it at a cold start (three-cylinder 22×, kei 7.9×) and VER-G heard it on a bore edit.

The mend: at an off→on switch, each shelf's state is put at its steady state on the next sample's wave,
s = (1 − b0)·x. Each shelf passes the lows whole, so the first sample after the switch is the wave unchanged and
the shelves take hold from there. Off switches are not touched. IE-X's second measure shows they still click on an edit (below).

The mend is a departure from the reference, like `portHeat` and `flowClose`. A hidden field,
`spec.exhaust.wallSeed` (default 1, "Whole"; 0, "Reference"), goes through `XBuild::wallSeed` to each builder
pipe's `Duct::wallSeedOn` in `shape()`. Model 0's pipes never seed, and neither do intake runners. The two identity
tests (EngineTest.cpp:105–108, ExhaustTest.cpp:40) set the field to 0 beside the other departures they already
turn off. Their bounds are unchanged.

The second commit exists because the first gated the seed on `Duct::wallWhole`. Its tier failed both identity
tests: exhaust.engine-1 measured −0.03 to −1.6 dB against ≥ 60, and exhaust.harness −55.5 and −54.2 dB against
< −60. Those two reds are why the gate is now its own field.

## Evidence (the tip with the default at 0; IE-X's harness, `build.zstart`: a cold start over 16 s, each switch's 3 ms corner against the 30 ms either side)

- **Moved files.** 36 of 306 files move and 270 are identical (table below). Under the final gate (8ac0145d) the
  sweep is identical line for line to the first gated form's, on all 306 files and all 274 switch rows, the 81 off
  switches included.
- **On switches.** Tip: 194 on switches, 3 over 3×: three-cylinder (part) 22.08×, the diesel-20's archetype
  8.86× and the kei (part) 7.87×. Mended: 193 on switches, one over 3×, the diesel-20's at 8.86×. It is unchanged
  and is the knock, not the wall.
- **What an off switch does: CORRECTED (08:51Z).** On the cold starts: tip 80 off switches, none over 3×; mended 81, worst 1.51× (diesel-marine-v12). But on an EDIT an off switch still clicks, and this patch doesn't touch it. IE-X's second measure (iex.md, de2ffccc, `iex-click-counter-2.diff`, the two directions apart) found the three-cylinder's bore +12 %, dragged and held, at 0.40 of the idle's loudest against 0.03 with the filters held on, and the packed resonator's length (the pipe beside it shortened past the half-dB line, slots.fm:1033) the same to every figure. I wrote earlier that an off switch "leaves its shelves' states as they are and passes the wave whole from the next sample, so there is nothing to step". That was wrong: dropping the shelves steps the output from the shelved wave to the bare one, by as much as the shelves were taking off. My cold starts hold few off switches on a pipe carrying sound, and VER-G's meter (the tick over the idle's own) read it smaller than IE-X's (the worst corner over the idle's loudest).
- **Edit case** (`tests/sim/exhaust/WallSwitchTest.cpp`, [exhaust][engine][wall][part-2]). This is VER-G's drive:
  the three-cylinder's bore at 800-sample frames, the hand at frame 240.
  - +12 % over 60 frames, held 1.5 s and given back: tick 0.130, peak 1.05× the idle's.
  - +12 % dragged over 3 s: tick 0.049, peak 1.03×.
  - The bounds are tick < 1 and peak < 1.5. At the tip the same case reads 11.391 / 6.83 and 7.552 / 4.03, and
    fails.
- **VER-G's three ways** (`verg-return.cpp.txt`, the three-cylinder's bore +12 %, the twelve moments, N1's
  `shapeUsed` line in for all three), measured on the final gate. Tip → mended:
  - way 1 (VR_OUT=60, given back), the tick at the return: 0.56–6.74 → 0.054–0.144; the peak 1.01–3.63× →
    1.00–1.21×.
  - way 2 (VR_OUT=150, given back, at rest), at the return: 0.52–11.39 → 0.082–0.227; the peak 1.13–6.83× →
    1.03–1.21×.
  - way 3 (VR_OUT=180, dragged, not given back), on the way out: the four moments that clicked,
    7.55 / 5.12 / 7.79 / 7.61 → 0.049 / 0.350 / 0.235 / 0.253. They are now inside the 0.09–0.41 the other eight
    moments read at the tip and still read.
- **Reference.** ref.null 11/11; exhaust.engine-1, engine-2 and harness pass.
- **Tier** (`ctest --preset dev`, 8ac0145d): 986/988, as predicted. The reds are host.sim.bakes
  (EngineTest.cpp:1399 ×5) and host.sim.cases (:636–637), both stale tables, as on the default-0 patch.
- **Nightly, run on purpose** (label `^nightly$`, `-R '^host\..*nightly|^combo\.nightly'`, 24 entries): 17/24. host.sim.nightly is red at :993 only (first.json's hold, below). Six combo.nightly triple shards are red
  (3, 5, 6, 9, 13, 15), with 13 click rows, each on "excess over its firing periods, by event". The base
  0b92f624 passes the same six shards, 6/6, at the nominal draw. The copies (the hidden [.boundproof] case, the
  nightly's own judge; nine copies, env.temperature 293.15 + 0, ±0.01, ±0.03, ±0.05, ±0.07 K; seed on against
  `BOUNDPROOF_SET exhaust.wallSeed=0`, which reaches the engine on this live route) show them to be coins. Over the
  eight nudged copies, the nominal left out because the rows were chosen for being red there:
  - red on the row's own event: 2 of 104 with the seed, 6 of 104 without;
  - red on any event: 14 against 19;
  - the mean worst window is higher with the seed on 7 rows of 13; the mean difference is −0.004, sd 0.196.

  | row (switches / build / drive / event) | bound | worst, mean of the 8 copies: seed on | seed off |
  |---|---|---|---|
  | intake.model+boost.model+ecu.model / turbo-six-mild / pull / lift | 2.45 | 1.60 (0 red) | 1.91 (1 red) |
  | exhaust.model+fuel.model+car.model / turbo-v8-dual / pull / limiter | 3.25 | 3.12 (2 red) | 2.97 (1 red) |
  | engine.wallHeat+intake.model+exhaust.model / turbo-v8-dual / pull / shift 2-3 | 2.58 | 2.02 (0 red) | 1.96 (0 red) |
  | engine.wallHeat+exhaust.model+ecu.model / turbo-six / tour / the rest | 2.54 | 1.98 (0 red) | 2.13 (2 red) |
  | engine.wallHeat+exhaust.model+ecu.model / large-diesel / pull / shift 3-2 | 2.59 | 1.82 (0 red) | 1.68 (0 red) |
  | engine.wallHeat+exhaust.model+ecu.model / turbo-v8-dual / pull / lift | 2.47 | 1.72 (0 red) | 1.37 (0 red) |
  | engine.custom+exhaust.model+voices.model / turbo-v8-dual / pull / shift 2-3 | 2.58 | 1.96 (0 red) | 2.14 (0 red) |
  | exhaust.model+car.model+sound.model / turbo-v8-dual / pull / limiter | 3.25 | 2.85 (0 red) | 2.93 (1 red) |
  | engine.custom+engine.wallHeat+boost.model / turbo-six-mild / pull / shift 1-2 | 2.74 | 1.81 (0 red) | 2.02 (0 red) |
  | engine.custom+engine.wallHeat+boost.model / turbo-six-mild / pull / shift 2-3 | 2.86 | 2.52 (0 red) | 2.25 (0 red) |
  | engine.custom+engine.wallHeat+boost.model / turbo-six-mild / pull / shift 3-2 | 2.53 | 1.81 (0 red) | 1.92 (1 red) |
  | valve.model+exhaust.model+car.model / turbo-v8-dual / pull / limiter | 3.25 | 2.77 (0 red) | 2.76 (0 red) |
  | engine.wallHeat+intake.model+boost.model / small-four / pull / lift | 1.97 | 1.32 (0 red) | 1.30 (0 red) |
- **first.json's held turbo step** (host.sim.nightly, EngineTest.cpp:993, |T − 384.2| ≤ 2 %). The un-nudged draw
  read 392.3 N·m after 33.5 s with the mend, against 391.5 after 24.9 s on the base. On the lead's ruling I ran nine
  copies of each, the air's temperature nudged by 0, ±0.01, ±0.03, ±0.05 and ±0.07 K:

  | | torque N·m, mean ± sd | range | over 2 % | seconds held |
  |---|---|---|---|---|
  | base 0b92f624 | 390.78 ± 0.92 | 389.1–392.4 | 1 of 9 (392.4 at −0.03 K) | 24.3–34.3, mean 27.1 |
  | mend 8ac0145d | 390.01 ± 1.25 | 388.2–392.3 | 1 of 9 (392.3 at 0 K) | 24.2–33.5, mean 28.0 |

  One distribution: the mend is not shown to move the hold. The case itself sits at +1.6 % of its 2 % on the mean,
  with one draw in nine over the bound on either tree. It went to N2 and P as a finding (the lead rules on it with
  their reads); its bound is unchanged.
- **The field on the dyno's route.** Hidden fields are not written to a build's file (host/src/Build.cpp:195–200),
  and runDyno works on `copy.load(build.save())`. So on that route a hidden field reads its default: setting
  `exhaust.wallSeed` 0 there does not select the reference. This is so for every hidden field (valveSolve and
  flowClose too) and is by design. The base above was therefore run from the base's own sim/. With the seed wired
  off in the code, the mend's tree reproduces the base's 391.5 / 24.9 to the digit.
  A question for the host owner's list for the next host window, not a fault: should a departure stated on a build reach its own dyno? Until it does, any case that states `valveSolve 1` and then measures through the dyno measures the passes; every witness of the pair's return is to be checked for that route. (The two `ValveTest` cases take the field: they don't go through the dyno.)

## The 36 moved files (tip → mended)

**A lower bound (23 Dec, the lead's ruling on g-filter-order's census).** The hash's drive is 3 s (a start, 1 s idle,
1 s full pedal, 1 s off, free), and a wall's switch may fall later. IE-X's cold starts (16 s) were run against this
patch: 36 files move, on the seed alone and again with the fade (`iex.md`, the second measure). The count agrees; the
names were not compared. So: at least 36.


| file | switches | worst ON switch, times its surroundings | worst OFF switch | sharpest corner at a switch |
|---|---|---|---|---|
| archetypes/air-cooled-flat-six-36.json | 8 → 8 | 1.02 → 0.77 | 1.06 → 1.06 | 0.05268 → 0.04600 |
| archetypes/big-block-74-pushrod-v8.json | 5 → 5 | 1.19 → 1.19 | 0.00 → 0.00 | 0.00448 → 0.00448 |
| archetypes/boxer-four-turbo-unequal.json | 4 → 5 | 0.82 → 0.81 | 0.67 → 0.98 | 0.02249 → 0.03412 |
| archetypes/diesel-20-common-rail.json | 6 → 6 | 8.86 → 8.86 | 0.82 → 0.84 | 0.02698 → 0.02698 |
| archetypes/economy-four-15.json | 5 → 5 | 0.71 → 0.86 | 0.54 → 0.84 | 0.02752 → 0.02868 |
| archetypes/flat-plane-v8-39-twin-turbo.json | 5 → 5 | 0.68 → 0.56 | 0.48 → 1.12 | 0.07106 → 0.04197 |
| archetypes/hot-hatch-16-16v.json | 2 → 2 | 0.80 → 0.83 | 0.90 → 0.94 | 0.03370 → 0.03370 |
| archetypes/kei-660-triple-turbo.json | 3 → 3 | 0.92 → 1.08 | 0.00 → 0.00 | 0.00015 → 0.00017 |
| archetypes/pushrod-v6-38.json | 11 → 11 | 0.93 → 0.93 | 0.88 → 1.36 | 0.02199 → 0.01842 |
| archetypes/small-block-57-carb.json | 4 → 4 | 0.78 → 0.78 | 0.00 → 0.00 | 0.02318 → 0.02318 |
| archetypes/straight-six-twin-turbo-30.json | 5 → 5 | 0.51 → 0.48 | 0.00 → 0.00 | 0.00016 → 0.00017 |
| archetypes/three-cylinder-10-turbo.json | 3 → 3 | 0.35 → 0.85 | 0.00 → 0.00 | 0.00022 → 0.00022 |
| archetypes/turbo-four-20-gdi.json | 5 → 5 | 0.82 → 0.83 | 0.64 → 0.65 | 0.01748 → 0.02313 |
| archetypes/twin-cam-roadster-18.json | 4 → 4 | 0.79 → 0.79 | 0.47 → 0.43 | 0.03766 → 0.03768 |
| archetypes/v6-35-na.json | 8 → 8 | 0.75 → 1.09 | 0.45 → 0.94 | 0.01663 → 0.01051 |
| archetypes/v6-35-twin-turbo-pickup.json | 8 → 8 | 0.86 → 0.84 | 0.68 → 0.52 | 0.01593 → 0.01670 |
| archetypes/vr6-28.json | 5 → 5 | 1.14 → 1.22 | 0.00 → 0.00 | 0.00366 → 0.00366 |
| combo/findings/x004-six-launch.json | 2 → 2 | 0.58 → 0.58 | 0.41 → 0.67 | 0.04477 → 0.04477 |
| combo/pack/small-four-all.json | 2 → 2 | 0.74 → 0.74 | 0.68 → 0.78 | 0.17556 → 0.17216 |
| combo/pack/turbo-six-all.json | 2 → 2 | 0.87 → 0.87 | 0.66 → 0.50 | 0.11060 → 0.11060 |
| exhausts/dual-x-resonated-valved.json | 4 → 4 | 0.55 → 0.37 | 0.55 → 0.70 | 0.10943 → 0.10943 |
| first.json | 5 → 5 | 0.82 → 0.83 | 0.64 → 0.65 | 0.01748 → 0.02313 |
| parts/engines/air-cooled-flat-six-36.json | 4 → 4 | 0.62 → 0.62 | 0.78 → 0.78 | 0.04902 → 0.04906 |
| parts/engines/big-block-74-pushrod-v8.json | 5 → 5 | 0.74 → 0.80 | 0.00 → 0.00 | 0.00720 → 0.00720 |
| parts/engines/boxer-four-turbo-unequal.json | 6 → 7 | 0.95 → 1.04 | 0.77 → 0.78 | 0.04020 → 0.04085 |
| parts/engines/diesel-20-common-rail.json | 4 → 4 | 0.01 → 0.01 | 0.98 → 0.84 | 0.00154 → 0.00139 |
| parts/engines/economy-four-15.json | 3 → 3 | 0.60 → 0.43 | 0.46 → 0.42 | 0.02075 → 0.01835 |
| parts/engines/kei-660-triple-turbo.json | 2 → 2 | 7.87 → 0.48 | 0.00 → 0.00 | 0.15224 → 0.00145 |
| parts/engines/pushrod-v6-38.json | 15 → 15 | 1.06 → 1.06 | 0.72 → 0.97 | 0.06146 → 0.08673 |
| parts/engines/small-block-57-carb.json | 3 → 3 | 0.61 → 0.61 | 0.00 → 0.00 | 0.01172 → 0.01172 |
| parts/engines/straight-six-twin-turbo-30.json | 5 → 5 | 0.87 → 0.87 | 0.00 → 0.00 | 0.00086 → 0.00086 |
| parts/engines/three-cylinder-10-turbo.json | 3 → 3 | 22.08 → 0.74 | 0.00 → 0.00 | 0.23670 → 0.00217 |
| parts/engines/turbo-four-20-gdi.json | 5 → 5 | 0.88 → 0.83 | 0.50 → 0.87 | 0.01754 → 0.01522 |
| parts/engines/v6-35-na.json | 16 → 14 | 0.76 → 0.92 | 0.85 → 0.77 | 0.05874 → 0.08659 |
| parts/engines/v6-35-twin-turbo-pickup.json | 12 → 12 | 0.90 → 1.13 | 0.89 → 0.80 | 0.04596 → 0.06601 |
| parts/engines/vr6-28.json | 5 → 5 | 0.72 → 0.72 | 0.00 → 0.00 | 0.00599 → 0.00599 |
