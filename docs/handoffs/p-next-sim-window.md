# The next simulator window: P's trial assembly (31 Dec, 04:2x UTC)

The lead's ask of 04:22: over 1d41b0ad's code (the tables' window, pushed 02:32), in scratch, nothing pushed, the next
window's files by plain `git am` in the lead's provisional order, each by its sum, to know the refiles before the head is
`main`'s. Scratch worktree `nx` (P's scratchpad). Not for tonight's `main`: the application's round goes before it.

## The order tried, and what each did

Every file went on by plain `git am`, in this order, with no hunk refused. **No refile is owed by anyone** for this order.

| # | file (sha256) | author | on? | `sim` after | `tests` after | `content` after | what it touches outside tests |
|---|---|---|---|---|---|---|---|
| 0 | the base: 1d41b0ad | | | 4426ef63 | b22709b0 | d18d2a50 | |
| 1 | heat-ref-staged (c38c359a) | HEAT | on | 4426ef63 | e528f34f | d18d2a50 | none (tests only) |
| 2 | h2-starter-back-v2 (1fc8ac2c) | H2 | on | 76751c98 | 47417aee | d18d2a50 | sim/ecu/ecu.fm, sim/engine.fm, sim/sound/extras.fm, sim/sound/starter.fm |
| 3 | s1-valves-in-place (b9cdbfdd) | S1 | on | ee82b977 | 7234e3be | d18d2a50 | sim/engine.fm, sim/valvetrain/lab.fm, sim/valvetrain/valvetrain.fm |
| 4 | s1-cam-rest (6d2278b0) | S1 | on | a85bf304 | cafc2fd8 | d18d2a50 | sim/ecu/ecu.fm, sim/ecu/ecu1.fm, sim/engine.fm, sim/valvetrain/lab.fm |
| 5 | v-cam-write (9f57e7d4) | V | on | cb902e77 | e86cd943 | d18d2a50 | sim/engine.fm, sim/valvetrain/lab.fm, lobes.fm, valvetrain.fm |
| 6 | n1-pipes-ramp-law-v2 (89dc251f) | N1 | on | 144c6ef1 | 03563adf | d18d2a50 | sim/engine.fm, sim/intake/intake.fm |
| 6b | n1-pipes-ramp-law-rows (44dadf0c) | N1 | on | 144c6ef1 | a6e0f046 | d18d2a50 | none (tests only) |
| 7 | s1-volume-clock (8961c401) | S1 | on | ec05080b | fda75a74 | d18d2a50 | sim/engine.fm |
| 8a | n4-surge-margin (2991773a) | N4 | on | bc7f43fd | b7df7417 | d18d2a50 | sim/boost/machine.fm |
| 8b | n4-diesel-peak (0743e562) | N4 | on | bc7f43fd | b7df7417 | eafa550d | content: diesel-20-common-rail (archetype, engine part, turbo part), archetypes/generate.py |
| 8c | n4-vanes-loop-2 (78d6a151) | N4 | on | aae0cd2c | df579d1f | eafa550d | sim/boost/machine.fm |

Heads: 14a3c790, b553ff6f, bcbec795, 36218c07, 72f3cc10, dd4bcb50, 91793ac0, **cc6fdd13** (the window without N4's
three), e362089a, 45acdbb3, **50f3ba4c** (with them).

- **s1-valves-in-place, third and by itself:** it goes on third, after HEAT's and H2's, as the lead asked. It also goes on
  ALONE on 1d41b0ad (`sim` 1d5548b3). S1's filing over `s1-cam-rest`, V's old 2420dec0 and N1's law needs no refile:
  under everything it is plain.
- **N4's three, last:** they go on after the rest, and the window without them is the head cc6fdd13 (`sim` ec05080b).
  They can land only on the owner's yes, as ruled.

## What the chain must read (the keys hash the sources: every one of these moves them)

The window's `sim` ends at **ec05080b** without N4's three, or **aae0cd2c** with them. The values bake stands on that
tree, with `content` d18d2a50, or eafa550d with N4's diesel peak. Files that move `sim`, and what the chain is to show:

1. **h2-starter-back-v2:** the help acts on the reference's ECU only. The lines the Maps ECU shares are the stall's clock
   (`starterOn == 0`) and the starter's voice. Expect no cell to move. The gate's cold start is where any shared line
   would show, so the gate's readout comes with the chain.
2. **s1-valves-in-place** and **s1-volume-clock:** a size typed while running. The bake types no size, so expect keys
   only. To be measured, not taken by reading.
3. **s1-cam-rest:** keys only by measure on its earlier form b406207f. S1 says the refile's new term acts only on an
   intake parked later than 115 deg after BDC, and the 14 with a cam map park at 71 to 89. Expect keys only; to measure.
4. **v-cam-write:** keys only by measure on its earlier form 4033bf31. This refile, at 18 with the flank at 1.5, is new
   to me. The cam bake writes the cam's advance itself, so this one is the likeliest to move a cam cell; to measure.
5. **n1-pipes-ramp-law-v2:** N1's earlier law (19da62b5) was keys only by measure. To measure on this form.
6. **N4's three:** no bake stage reads a diesel (its spark is refused and it has no cam map). But n4-diesel-peak changes
   the 2.0 diesel's archetype and generate.py, so the generator's twin check and the idle gate on the diesel must be
   read (31 of 31). n4-surge-margin and n4-vanes-loop-2 touch sim/boost/machine.fm, which the boosted petrol builds
   also run. So the chain must say whether a boosted cell moves, not take it by reading.

One chain on the final `sim` (with N4's three or without, as the owner says) gives the keys for the window. Then cell by
cell against bake-maps 6966549a (the window's own, every cell the twenty's) plus the gate's readout, and any cell that
moves is named with its file.

## Not in this order, and still owed to a window after the tables'

- C's `c-idle-gate-v4` (980bac95): kCamBakeVersion 7 and two Spec fields, so every shipped cam and spark table goes
  stale: a values bake. With FP's `fp-cam-refused`, ruled for "the window after the tables'". Not in the lead's list of
  04:22; say whether it joins this window, since it decides whether this bake is keys only or a values bake.
- P's two from the limited point (lead, 30 Dec 19:46):
  - tee-dyno's "(fault)" mark to split into "limited" and "valid 0";
  - for a soft limiter, the bake's top speed a little under the band, so that supercharged-v8-62's 5900 row (and its
    tune's) is measured, not extrapolated.

## Refiles owed, by author

None for this order: HEAT, H2, S1 (three), V, N1 (two) and N4 (three) all go on plainly as filed.

## The lead's ruling (04:24): a values-bake window, after the application's round

The order of windows is:
- **(A)** tonight's tables' window goes to `main` when the soak is green;
- **(B)** then the application's round (IE-C's 23 over 1d41b0ad, the tier 1119 of 1119; no `sim`, no table);
- **(C)** then this `sim` window, over the round's head.

This window's order:
1. the eleven above, in their order, N4's three last and only on the owner's yes;
2. C's `c-idle-gate-v5`: the gate's four with the second lobe skipped, and d41c7aea, over the round's
   `c-economy-keys-classes-v2` 37a1ee07; it sets `kCamBakeVersion` 7 and `kKnockBakeVersion` 7;
3. FP's `fp-cam-refused-v3` (e48cdd0d);
4. P's values bake, with P's two from the limited point.

The chain runs in two stages, so that a moved cell can be laid at one door:
- **Stage 1**, on the `sim` after the seventh file, on the round's head: against 6966549a cell by cell, expecting keys
  alone. A cam cell that moves is `v-cam-write`'s, and is named with its reason before anything is laid on it. The
  starter's v2 is read at the gate's cold start.
- **Stage 2**, after C's gate and FP's: the values bake. Every moved cell is given with its reason, by the rule for a
  values bake (no golden made again for a platform, none loosened).
- If N4's three ride: the generator's twin check and the gate on the diesel, and that no boosted petrol's cell moves by
  `machine.fm`.

When (A) is `main` and (B) is pushed, the trial is run again over the round's head with C's v5 and FP's in their places.
The refiles owed, if any, are known then.

## The state at 05:44 (the lead): what changed since the trial; nothing to assemble yet

- **The round** (IE-C's) now has 24 files: HEAT's `heat-ref-staged` (c38c359a) has left this window for the round and
  goes first, then the 23. X's judge v4 is the 25th if VER-S's GO is in.
- **This window's order**, over the round's head:
  1. `h2-starter-back-v2` (1fc8ac2c): GO from N3 and VER-F. H2's follow-up of cases (tests, README) lands behind it.
  2. `s1-valves-in-place`: PENDING its final sum (0bea9ee1's `sim` unchanged; a class case added).
  3. `s1-cam-rest` (6d2278b0): GO from VER3.
  4. `v-cam-write`: PENDING a third form. 9f57e7d4 is NO GO (a second-stage cam field written alone ran over real
     time), and 9fd58f18 does not land either. The third form goes over both of S1's first two.
  5. `n1-pipes-ramp-law-v2` (89dc251f): GO from VER-G.
  6. `s1-volume-clock`: PENDING its final sum (e8b2df4f's `sim` unchanged).
  7. C's `c-idle-gate-v5`; FP's `fp-cam-refused-v3` (e48cdd0d).
  8. HEAT's `heat-same-engine-v2` (4a961ed2): it changes what a seed means (lint rule 14), so it goes before the values
     bake, making the bake one of the application's engine. It is gated on C restating its case at `EngineTest.cpp:642`
     and on VER-S, and HEAT refiles it over this stack with the lint's marks for S1's and V's files.
  9. Behind it: N1's rows (refiled over HEAT's, with `line`) and X's line for its judge.
  10. P's values bake, the chain in two stages.
- **Not in this window:** N4's three diesels (they ride the turbo window, on the owner's yes); G's stated lengths
  (69a72980 withdrawn; a narrower v2 comes for the turbo window).
- **When the round's head is known and the PENDING sums are in:** the trial again over that head, and the line by itself.

HEAT's `heat-same-engine-v2` matters to the bake beyond its keys. If a seed then means the application's engine, the
seven copies' nudges (the "cells that move under a nudge of the start") would have to be made again on that engine.
That is a question for the values bake, to be measured then.

## HEAT's same-engine (05:48): the values bake must come after it, and its nudges be made again

HEAT's `heat-same-engine-v2` (d43d7721, over 1d41b0ad + c-after-first-v2) lands late: after S1's two, V's cam write and
N1's ramp law's code, before P's values bake, and only once C has restated `tests/host/EngineTest.cpp:642` and VER-S has
read both. HEAT refiles it over the trial stack when the final sums are in, and P sends HEAT the stack's base then.

Until now the bake measured other cylinders than the application plays on 111 of 305 builds: 23 of the 31 archetypes,
all but the 8 eights. The predictor starts up on the build; the application writes the build over the default. With
this patch the predictor and the application have the same CYLINDERS on all 305. They are not yet quite one engine: 44 builds
still differ a little by which way they were opened (G's routes; the largest known, the VR6, 4.3 N m). HEAT traces that
next (HEAT's correction, 06:22). The bake's words will say "the same cylinders as the application", not "the application's
engine", until that is traced. The application's own sound does not change. HEAT's one bake each so far:

| build | knock cells that move | most |
|---|---|---|
| turbo four | 35 of 64 | 3.4 deg (up to 2.6 of that size moves under a nudge of the start alone) |
| V12 | 17 | 1.2 deg |
| economy four | 18 | 0.8 deg |
| flat-plane 4.5 | none | |

The cam maps are not tried yet. For P's values bake this means:
- its moved cells are laid at this door as well as at C's gate, so stage 2 is split: first the values bake on
  C's gate and FP's, then HEAT's same engine. Each moved cell is named with the stage that moved it.
- the seven copies' list of cells that move under a nudge of the start was made on the engine the bake used before.
  It is made again on the one engine (seven copies more, some 2 h of the machine) before the bake's words quote it.

## The tables' window's soak was red (the lead, 05:50): `main` stays at b8aa4a4a; a new gate before any "now"

Run 52887013483, job 163729602450, on 1d41b0ad: 247 of 270. The reds:
- 21 combo entries on N1's click judge;
- two ui picture entries;
- `shell.window.edits`.

The application's round is not called until the reds are read. It then carries their mends and asks for its own soak.
`main` moves on that soak's green.

**THE GATE FROM NOW (the lead's rule):** a `sim` window is not pushed until a session that is not its author has run the
WHOLE NIGHT (the 270, the application's night entries with them) on its assembled tree. This comes before the "now".

`shell.window.edits` and first.json's cam at 6700 rpm floored: the shipped map asks 0 deg at the 6500 rpm row, where
b8aa4a4's asked 6.0. The bake's printout (probes/p-first-cam-6700.txt, re-run on 4426ef63) gives the full-load torque at
6500 rpm as 281.6, 280.4 and 280.6 N m at 0, 5 and 10 deg: a tie inside the cell's scatter, falling only from 20 deg.
The map's 0 is a measured choice inside a tie. Whether the test or a tie-break moves is C's and IE-C's to say. A
tie-break is a bake-version change, so it would come in the values-bake window. C (05:57) confirmed the 0: on its stepped dyno, floored, second lobe, 6 deg against 0 gives +0.5 % at 6000 and 6500 rpm and -1.8 % at 6700, within the spread. The map holds; the script is stale, and M3 mends it.

## For the values bake: a card for C to rule with the bake's version (the lead, 05:57)

**THE TIE-BREAK:** where cells tie inside their error, the cam bake picks one of them, and the map can jump on the 5 deg
grid between rows that tie. A person may see that jump in the phase's trace. The question for C: should the pick lean
toward the larger advance, or toward the row before? Ruled with the bake's version, in the values-bake window; not now.

first.json, full load: the window's map against `main`'s, as the torque the window's engine makes at each. Read from the
window's own cam printout (probes/p-first-cam-6700.txt, interpolated between measured advances):

| rpm | main's map (deg) | torque there (N m) | the window's map (deg) | torque there (N m) | new against old |
|---|---|---|---|---|---|
| 2772 | 50 | 382.0 | 55 | 381.7 | -0.1 % |
| 3131 | 33.4 | 345.9 | 15 | 353.4 | +2.2 % |
| 3357 | 29.7 | 344.9 | 15 | 353.1 | +2.4 % |
| 4143 | 19.0 | 359.6 | 10 | 361.6 | +0.6 % |
| 4929 | 8.4 | 334.8 | 5 | 335.0 | +0.1 % |
| 5714 | 6.0 | 304.1 | 0 | 301.8 | -0.8 % |
| 6500 | 6.0 | 280.4 | 0 | 281.6 | +0.4 % |

So the middle's big move (33.4 to 15 at 3131, 29.7 to 15 at 3357) is worth some 2 % of torque on the window's engine. The
bake moves the second lobe with the first, and less advance is better there. At 5714 the map's 0 is 0.8 % under 5 deg
(304.2 N m), a little more than a cell's error: that is the smoothing's choice, and the tie-break card covers it too.

## G's stated lengths (06:06): G says the lead wants them in this window, over N1's ramp law

`g-stated-lengths-v3` (20cc99f6) touches sim/exhaust/network.fm, sim/exhaust/slots.fm and
tests/sim/exhaust/RebuildKindTest.cpp. It is v2 (3788df1a) plus one comment: the case's seed line is marked
"// lint: moment" for HEAT's rule 14. P checked:
- over 1d41b0ad plus `n1-pipes-ramp-law-v2`, plain `git am`: `sim` 88a49907;
- over the trial stack's head without N4's three (cc6fdd13), plain: `sim` a9cba4c7.

G measured on that stack:
- its case 162 of 162;
- "model 1 at its defaults is model 0" identical to the bit;
- the core [models] cases 511 of 511.

The exhaust is in every build. So the chain's stage 1 must say, cell by cell, that no table moves by it; it is not
taken by reading.

**CONFIRMED BY THE LEAD (06:07):** moved at 06:02 from the turbo window into this one, behind N1's ramp law.
- The first form moved 54 shipped builds and is withdrawn. This one moves none (G's census 0 of 305).
- It mends what a person makes today by typing a pipe's length.
- N4's turbo stack is red without it (`EngineTest:867, :934`).

Still owed before it is ordered: VER-G's read (G's 17 exhaust nightlies on it: 17 of 17, G, 06:22). Nothing is assembled while the
window's red soak stands (N1's bisect is naming the patch).

## H2's follow-up behind the starter (06:12), and whether a README under sim/ moves the keys

`h2-starter-back-cases` (5aa3ce4b, over `h2-starter-back-v2` 1fc8ac2c) stands directly behind v2, first in the window.
It adds VER-F's three breaks as a case each, plus `sim/README.md`'s two calls; no line of code. VER-F reads it.

**A README under `sim/` does NOT move the bake's keys.** The keys hash the program's source as Sim::sourceHash, which
(host/src/Sim.cpp, `sourcesOf`) reads only the `.fm` files under the directory. Measured: the economy four's spark bake on
the window's sim gives key 234370424; on a copy of that sim with a line added to README.md, the same 234370424. So the
`sim` TREE's hash moves (76751c98 to 12768cf3) and the tables' keys do not. A docs-only edit under `sim/` needs no chain.
The tree hash and the key are two different things, and the window's checks name both.

## V's third form (06:20), and the window's list as it stands

`v-cam-write` is now 39d81c16, pushed as 14f337f7. 9f57e7d4 and 9fd58f18 are VOID. V's order, checked by P too over
1d41b0ad by plain `git am` (scratch), each sum read:

| file | sum | sim after |
|---|---|---|
| s1-valves-in-place | 437a2d2a | 646224b6 |
| s1-cam-rest | 6d2278b0 | fc48fec7 |
| v-cam-write | 39d81c16 | 5d2fd1eb |
| n1-pipes-ramp-law-v2 | 89dc251f | de18b470 |
| n1-pipes-ramp-law-rows | 44dadf0c | de18b470 |
| s1-volume-clock | e8b2df4f (not final) | c950ee00 |

V's own measures on it:
- the tier 1106 of 1108 (the bake's pair);
- its nightly green (607 s);
- 166 hashes equal over S1's two;
- no table is asked sooner than 21 ms after the last.

VER3 reads it.

The window's list as it stands, with what is new since 05:44:
- the starter, `h2-starter-back-v2`, and behind it `h2-starter-back-cases` (5aa3ce4b);
- S1's two, V's third form, N1's ramp law and its rows, and `s1-volume-clock`;
- G's `g-stated-lengths-v3` (20cc99f6), behind N1's ramp law;
- C's gate v5, FP's `fp-cam-refused-v3`, HEAT's same engine, N1's rows and X's line, then P's values bake.

Coming:
- H2's and C's mend of the ECU's cam map across the lobe's change (the row of the lobe in use; two builds reached);
- S1's dials that ease, over HEAT's.

The H2 and C mend is a cam-map read, so the chain's stage 1 must say whether a cam cell moves by it.

G's lengths, v4 in v3's place (the lead, 06:25): `g-stated-lengths-v4` (b4527add), two commits: v3's, then one
tests-only commit. P checked over 1d41b0ad by plain `git am`:

| form | sim | tests |
|---|---|---|
| v3 | ad54db94 | 7808cdcd |
| v4 | ad54db94 | 321ff84c |

Over 1d41b0ad plus N1's v2, v4 gives sim 88a49907, v3's to the hash. Its place is unchanged, behind N1's ramp law.

## Readiness (the lead, 06:32), and tonight's red as it now reads

- `g-stated-lengths-v4` (b4527add): VER-G's GO, its 17 exhaust nightlies 17 of 17. Ready behind N1's ramp law.
- `s1-valves-in-place` (437a2d2a): VER3's GO, nothing owed.
- D's `d-clutch-closing` files and rides the APPLICATION's ROUND's head. So the round's push changes `sim/vehicle.fm`, and
  P's keys bake closes that push: the chain on the round's final `sim`, every cell 6966549a's expected, with the gate's
  readout.
- Tonight's red: N1 has withdrawn every name its grid gave (one played draw per point). By VER-S's medians two of three
  rows did not change; the flat-plane 3.9 twin turbo's 2-3 did, and VER-S traces it, code and bake apart.
- What the window's bake changed in flat-plane-v8-39-twin-turbo (sent to VER-S):
  - its knock table goes from all 0 on `main` to real retard at boost. At 1.98 and 2.28 atm: 2914 rpm 14.2 and 11.5 deg,
    3871 6.1 and 10.2, 4829 5.2 and 9.7, 5786 2.4 and 6.8, 7700 1.5 and 5.1; 6743 3.9 at 2.28. This is the mend of the
    spark chain (p-cams-spark-again, c-spark-no-table), not a tie. The values sit inside the window's nudge ranges.
  - its cam rows move inside their nudge ranges, as ties.
  - P offered VER-S one-build variants: the knock table back to `main`'s; then the cam back too.

## A second card for the values bake: a knock table steep between load rows (31 Dec 06:54)

The 3.9 twin turbo's knock cells at full boost step steeply between load rows. At 2914 rpm the retard is 5.1 deg at
1.68 atm, 14.2 at 1.98 and 11.5 at 2.28. The rows from 3871 to 5786 rpm go from 0 at 1.68 to 5 to 10 at 1.98 and 2.28.
A boost crossing 1.68 to 1.98 atm moves the table's retard 5 to 9 deg within one cell.

A card for C, with the bake's version: a bound on the step between neighbouring load cells. It stands on these cells'
own evidence. It is NOT the cause of the spot N1 left open before the 2-3 change: N1's trace
(data/n1-flatplane-23/pre-limiter.txt) has the engine at its rev limiter there, at 822 to 839 rad/s. ecu.knockRetard
moves only 0.02 deg per 10 ms row, on either table, and the step is the limiter's fuel cut switching (engine.flags 0
to 3 about every 10 ms), the same size in every set. P's guess at 06:54 was wrong, and N1 said so.

## The tie-break card's first evidence (VER-S, 07:05): a tie in torque is not a tie in sound

On the flat-plane 3.9 twin turbo's 2-3 on the pull (the nightly's combo judge), VER-S ran the window's simulator, medians
of 40 seeded draws. The row's excess for its bound 2.06:

| cam map | knock table | excess |
|---|---|---|
| main's | main's (all 0) | 1.52 |
| main's | the window's | 1.47 |
| the window's | main's | 1.95 |
| the window's | the window's | 2.26 |

So THE CAM MAP grows the excess, not the knock table. Its cells moved inside their nudge ranges, as ties in torque
(1000 rpm 10 to 20; 1957 to 3871 rpm 35 to 30; 5786 rpm 25 to 30; 7700 rpm 25 to 20), but they are not ties for this
shift. Which cell is not known yet. One-row variants for VER-S: probes/p-variants-3.9/cam-row-<rpm>/. The shift runs from
the limiter (about 7900 rpm) down, so 7700 and 5786 come first.

For the card: a pick that leans to the map last played (the cell the previous bake had), or to the smoother map, would
not have moved these rows. The rule for C to weigh: where cells tie in torque inside their error, keep the previous
bake's cell. The cost is a map that keeps an older choice. The gain is that no shipped sound moves on a coin.

## THE TIE-BREAK, RULED (the lead, 07:05): a baked cell moves only for a gain outside its own scatter

The rule: where the new best and the shipped value tie within the cell's error, THE SHIPPED VALUE STAYS. A bake must not
change how a shipped engine sounds for no torque. C writes it with the bake's version; P's values bake in the next `sim`
window applies it. The window's tables stay as pushed tonight, and the flat-plane's brighter shift is named to the owner
as what it is.

Measured on the window's bake against `main`'s (b8aa4a4) values, cell by cell (probes/p-window-ties-against-main.txt).
A cell's scatter is the spread of its eight readings: the bake and its seven nudges, made on the twenty's tree, whose
cells are the window's. A move is a TIE when |main - window| <= that spread.

**(a) The ties, by table:**

| table | cells moved against `main` | ties (would return to `main`'s) | moved outside their scatter |
|---|---|---|---|
| camIn | 78 | **56** | 22 |
| knockLimit | 332 | **97** | 235 |

By build, the cam (ties / moved): flat-plane 3.9 TT 10/12, flat-plane 4.5 6/6, three-cylinder 10/10, v6-35-na 6/6,
straight-six-twin-turbo 4/4, v6 pickup 4/4, boxer 4/6, the turbo four 6/14, economy four 2/4, V10 2/2, V12 2/2,
straight-six high-rev 0/8.

The ones the lead named:
- **The flat-plane 3.9 TT:** its rows 1957 to 7700 return to `main`'s. The 1000 rpm row, 10 to 20, is outside its
  spread of 5.
- **The 4.5:** all six (45 to 50) return.
- **`first.json`'s top rows** (6.0 to 0 at 5714 and 6500): ties, so they return to 6.0. Its middle rows (33.4 to 15 at
  3131, 29.7 to 15 at 3357) are outside their spread of 10.

The knock's 235 outside are mostly the spark chain's mend: `main`'s 0 where the second stage read only what the first
table left. They must stay, because the mend is a gain the bake measured. The knock's 97 ties are spread over the builds,
chiefly the rotary twin 25/25, the supercharged V8 14/14 and the flat-six 11/12.

**(b) What the values bake would give back:** those 56 cam cells and 97 knock cells to `main`'s values, as `main` ships
them. Where the values bake's own engine has moved (C's gate, FP's, HEAT's same cylinders), a tie is judged against that
bake's own nudges, not tonight's. So the cells are counted again then.

**(c) What it costs in torque:** by construction nothing outside a cell's own scatter. The one measured case,
`first.json` at 5714 and 6500 floored, puts the window's 0 against `main`'s 6.0 at -0.8 % and +0.4 %: inside a cell's
error both ways.

**(d) Beside it, the 5 deg grid:** the cam bake picks among measured advances on a 5 deg grid. So a fresh choice
lands on 0, 5, 10 and so on, and a shipped off-grid value (33.4, 29.7, 19.0) can never be re-chosen exactly. With the
rule, a tie keeps the shipped off-grid value. For a move outside the scatter, the proposal is to smooth the chosen best
across neighbouring rows (the half-step points already measured), so that a person's phase trace does not jump on the
grid. C to weigh it with the version.

The criterion is P's reading of the ruling: |main - window| within the spread of eight. A nudge list of seven is a lower
bound on a cell's scatter, so a cell with spread 0 counts every move as outside. C may set a floor (one grid step for
the cam, 0.5 deg for the knock) so that a cell whose seven nudges happened to agree is not read as having no error.

N4's measure on the rotary (31 Dec 20:52, `n4-gate-stroke`) shows the other side: one bake printed 7.2 deg at
5786/1.49 between zeros, and five nudged bakes of the same tree gave 0.0. A lone cell between zeros is therefore nudged
before it ships; a single bake does not stand for its cell. On the same bake, 2914/1.49 is a tie (1.5 to 3.6 with the
stroke, 1.7 to 3.6 without) and the top load's 5786 a small real move (2.9 to 3.1 against 2.6 to 2.7). The flat-plane's
5786/2.28 and the hot vee's 6500 are not yet nudged. N4's whole bake: `wip-n4-gate-stroke-bake-NOT-FILED.patch`
(sha256 92b949b0…), not filed.

N4 at 22:26: `n4-four-spring-45.patch` (sha256 9ab458f8…) sets the turbo four's wastegate spring to 45 kPa from 60. It lands
with `n4-gate-stroke`, never apart, and both go before P's bake. The four's cells in the WIP bake are of the spring at 60
and are set aside. The flat-plane's and vee's nudges are being run again with the rod (the first moved a figure those
builds do not use).

## Three files' state (the lead, 07:23)

1. C's `c-lobe-mean-v2` (4ba5ff74): tests only, over 1d41b0ad. The control at `EngineTest.cpp:642` is read as the mean
   over nine speeds, bound 0.5 %; the phaser check over the same nine at 0.77 %. VER-S: GO. It lands with or before
   HEAT's same engine, which it gated.
2. H2's `h2-cam-stage` (b30a652b): the ECU reads the cam map's row of the lobe in use inside the stage's band, and sends
   the phase 0.1 s before the lobe changes on the way up. It goes over 1d41b0ad + the starter's two + `s1-cam-rest`
   (`sim` cb9e6505), and V's third form goes on over it. VER3 reads it with C's host half
   (`tests/host/CamStageTest.cpp`, to be filed when its tier is in); one push carries both.
   **For the bake:** C measured that `first.json`'s cam table bakes the same to the bit, and its KNOCK table moves in
   19 of 64 cells, at most 0.88 deg (at 6500 rpm, load 1.93). C's trace: the bake's ramps pass through the stage's
   band on the way to the points above it, and arrive a hair otherwise. Expect those cells. In the two-stage chain
   they fall in stage 1, named to `h2-cam-stage`, and each is judged by the tie rule: a move inside its scatter keeps
   the shipped value.
3. The tie-break: P's counts and the floor on a cell's error are with C, who writes the rule after the stage's band.

Tonight's rows by VER-S's median of 40: of the first eight of the twelve, ONE grew, the flat-plane 3.9 by the window's
cam map.

## The window's head as it stands (the lead, 07:31)

**GO:**

| file | GO from |
|---|---|
| `h2-starter-back-v2` 1fc8ac2c | N3, VER-F, VER-G |
| `h2-starter-back-cases` 5aa3ce4b | VER-F |
| `s1-valves-in-place` 437a2d2a | VER3 |
| `s1-cam-rest` 6d2278b0 | VER3 |
| `v-cam-write` 39d81c16 | VER3, nothing owed |
| `n1-pipes-ramp-law-v2` 89dc251f | VER-G |
| `g-stated-lengths-v4` b4527add | VER-G |
| `c-lobe-mean-v2` 4ba5ff74 | VER-S |

VER3's measures on `v-cam-write`, over 1d41b0ad + 437a2d2a + 6d2278b0 (`sim` 5d2fd1eb):
- the tier alone 1107 of 1109 (the keys' pair);
- its nightly green;
- the census cold and warm identical to the byte;
- a second-stage field written alone 0 blocks over;
- 12 of 12 breaks.

**PENDING:**
- `s1-volume-clock`: its final sum, with the bore's night case;
- HEAT's same engine: VER-S reading; HEAT refiles over the stack;
- `s1-dials-at-rest` c9d7b34b, behind HEAT's: VER3 reading;
- C's gate v5 and FP's cam refused.

**`h2-cam-stage` (b30a652b) DOES NOT LAND ON THE WINDOW'S HEAD.** VER3 found two faults: it chatters on a slow climb
through the change (H2 mends it with a let-go under the setting-off), and it costs at part pedal (up to 2.8 % slower
0 to 60 km/h at a quarter pedal; the small lobe's row of 55 deg is not that lobe's best there). Ruled: it lands only
with the rows made right by the bake, with each lobe's row at the band's edge set to that lobe's own best by load
(C's, with a bake's version). **SO IT JOINS P'S VALUES BAKE'S PUSH:** the bake that makes those rows is the same push
that brings the ECU to read them. In the values bake's chain this is its own stage, after C's gate and FP's, so that
each moved cell is laid at one door:
1. C's gate and FP's;
2. HEAT's same cylinders;
3. `h2-cam-stage` with C's rows by lobe.

## The cell is found (VER-S, 07:33): the flat-plane 3.9 TT's cam row at 7700 rpm

On the flat-plane 3.9 twin turbo's 2-3 on the pull, VER-S's medians of 40 draws on 1d41b0ad, for a bound of 2.06:

| cam map | excess |
|---|---|
| as shipped (the window's) | 2.26 |
| the 7700 rpm row only back to `main`'s 25 deg (cam-row-7700) | **1.58** |
| the 5786 rpm row only back (cam-row-5786) | 2.47, no help |
| without the bake | 1.52 |

So one cam cell carries the row's growth: 7700 rpm full load, 25 deg on `main` and 20 on the window. It is on the nudge
list as a tie (20 to 25), so the tie rule returns it to 25, and the values bake's rule is the cure. The 7700 row is
where the 2-3 starts from the limiter, at about 7900 rpm.

VER-S on the bake's scatter: the turbo four's knock table with the rod nudged by 1e-5 moves 19 to 33 of its 64 cells,
single cells by up to 3.8 deg, on either simulator. That is wider than P's seven nudges read for some cells. It is
evidence for C's floor on a cell's error, and for more than seven nudges where a table is that loose.

## The lead's rulings at 07:32: the cell, HEAT's same engine, and C's stage rows

1. **The 7700 rpm cell is not set back by hand in the round.** A baked table stays what the bake gives. The values
   bake's tie rule returns it, with the other 55 cam ties.
2. **HEAT's `heat-same-engine-v2` (d43d7721): VER-S GO, with three things before it lands:**
   - rule 14 reading `host/`, and X's `Scenario::seed` writing `line` (HEAT has both for its refile over the stack);
   - P's values bake, the chain whole;
   - the nightlies on it (HEAT's 270 are running).

   VER-S baked the turbo four eight times: each simulator, with four rod lengths a hundred-thousandth apart.
   - **The patch moves** 20 to 29 of 64 knock cells, the most 1.8 to 3.8 deg.
   - **The nudge alone, on one simulator, moves** 19 to 33, the most 1.0 to 3.8.
   - **The mean of four, old to new:** +0.09 deg.

   So HEAT's 3.4 deg is the bake's own scatter. The patch puts the tables on the cylinders a person opens and moves them
   by no more than any re-bake does. FOR THE CHAIN'S WORDS (stage 2, HEAT's same cylinders): every moved cell is named
   with that measure beside it. Under the tie rule most such cells keep the shipped value.
3. **C's plan for the cam's stage rows, ruled:**
   - the two stage rows are measured inside the band, on their own lobe, at full and part loads;
   - one load column more, at about 0.85 atm;
   - every other row is bit for bit as today;
   - `kCamBakeVersion` 8.

   It joins P's values bake's push with H2's `h2-cam-stage` rule.

THE VALUES BAKE'S PUSH, as ruled so far:
1. C's gate v5;
2. FP's `fp-cam-refused-v3`;
3. HEAT's same engine and S1's dials;
4. N1's rows and X's line;
5. H2's `h2-cam-stage` with C's stage rows (`kCamBakeVersion` 8) and the tie rule (C's);
6. P's values bake, the chain in stages, every moved cell named with its stage and, where it is a tie, kept.

`s1-volume-clock` FINAL (S1, 08:55): 9bc5a69d. P checked it by plain `git am` over 1d41b0ad, after h2-starter-back-v2,
s1-valves-in-place, s1-cam-rest, v-cam-write, n1-pipes-ramp-law-v2 and its rows: `sim` 62445ed1, S1's to the hash.
VER3's word is to come. It moves no build, but the keys want the bake. Behind HEAT's d43d7721: `s1-dials-at-rest`
c9d7b34b (VER3: GO), then `s1-dials-ninth-case` 8cae7544, tests only.

## Round A's keys (12:11): made, held, and laid last by IE-C; C's threads file is not in A

P's keys commit 7086a10b, `p-round-a-keys.patch` 74821997: `content/builds` alone, key fields only, every cell
1d41b0ad's bake. IE-C lays it last on A, over D's lows and C's timing entry (both tests only): P checks `content/builds`
a346d5fa and `sim` d872f13f in the final tree by hash. K pushes the round on the lead's word, after IE-C's final tier and
asan. C's file on the bake's threads at ECONOMY is NOT in A: it comes first after the round, and nothing of it touches
the keys.

## D's vehicle files for the window (D, 20:32), in their order

Over the round's tree with `d-clutch-case-day-v2`:
1. `d-clutch-state-tel-v4` b9163b47: `sim` 2fd31a1f.
2. `d-starter-own-clutch` 71ea0a19: `sim` 3acc1067.
3. `d-truck-sounds-v4` 2ddec866: `sim` c32df4bc.
4. `d-reverse-stays` cb741302: `sim` 4eb22308.
5. `d-window-cases` 70d8deae: tests only. File 3 never lands without it.
6. `d-signed-speed` c3b26c83, LAST: `sim` c9aec5a3. It lands only if VER-E's GO is in when the window is laid (the
   lead, 20:32); otherwise it is the next window's first. It adds one telemetry field and the line that fills it, and
   nothing in `sim/` reads it.

The tables go stale with any of 1, 2, 3, 4 and 6 (`host.sim.bakes`). These are vehicle files, and the bake's rigs run
on the engine's dyno, where the car is not stepped. So P expects keys only from them, and the chain measures it. The
idle gate's rows are in the car (neutral, clutch engaged), so the gate's readout runs on the final `sim` as for D's
clutch.

## The window over the round's push (the lead, 22:48): every file in its place, with the `sim` after each

P laid it by trial over ce7e9cf2 (K's head, `sim` d872f13f, `content/builds` a346d5fa) at 22:50 UTC in scratch, every
sum read from `docs/handoffs/patches/`. Each file went on by plain `git am` but one. It is laid over ce7e9cf2's head as
it stands once the push is green and `main` has moved. **This window is the keys window: no file in it is to move a
baked cell.** P's keys commit closes it, after stage 1 of the chain.

| # | file | sum | lies | `sim` after |
|---|---|---|---|---|
| **D** | | | | |
| 1 | `d-clutch-state-tel-v4` | b9163b47 | plain | 2fd31a1f |
| 2 | `d-starter-own-clutch` | 71ea0a19 | plain | 3acc1067 |
| 3 | `d-truck-sounds-v4` | 2ddec866 | plain; only with 5 | c32df4bc |
| 4 | `d-reverse-stays` | cb741302 | plain | 4eb22308 |
| 5 | `d-window-cases` | 70d8deae | plain, tests only | 4eb22308 |
| 5a | `d-truck-sounds-words` (D, filed 23:33; VER-E GO 23:51, its LOW closed) | fdbd7a77 | plain, one comment | 4eb22308 |
| **H2's starter** | | | | |
| 6 | `h2-starter-back-v3` (H2, filed 00:03) | 91c3d28d | plain over 1 to 5a | 05293e93 |
| 7 | `h2-starter-back-cases` | 5aa3ce4b | plain behind 6 | 4f71e0e4 |
| 8 | `h2-two-stroke-start` | b2b005b6 | plain behind 7 | f5e14f6d |
| **the page's six, and S1's clock** | | | | |
| 9 | `s1-valves-in-place` | 437a2d2a | plain | daa25015 |
| 10 | `s1-cam-rest` | 6d2278b0 | plain | f4bf8a73 |
| 11 | `v-cam-write` | 39d81c16 | plain | 7d972b10 |
| 12 | `n1-pipes-ramp-law-v2`, then its rows 44dadf0c | 89dc251f | plain | 8df55945 |
| 13 | `g-stated-lengths-v4` | b4527add | plain | ce215d5b |
| 14 | `c-lobe-mean-v2` | 4ba5ff74 | plain, tests only | ce215d5b |
| 13a | `g-rebuild-row-hold` (G; VER-S reads), tests only, WHEN FILED AND READ; the window is not pushed before it | — | tests' place behind G's v4 | ce215d5b |
| 15 | `s1-volume-clock` | 9bc5a69d | plain | f74170cc |
| 15a | `s1-high-band-day` (S1; VER3 GO, `ver3.md` section 7), tests only, in place of the split | e04a84b5 | plain behind 15 | f74170cc |
| **H2's three** | | | | |
| 16 | `h2-redline-at-rest-v2` | a87221ba | plain | ba235aa9 |
| 17 | `h2-opened-live` | b44c210b | plain; needs 16 | c00497cc |
| 18 | `h2-recover-means` | 814bce59 | plain | 9ed65767 |
| **FP's light** | | | | |
| 19 | `fp-clutch-light-v2` | c571a4d1 | plain, no `sim` | 9ed65767 |
| 20 | `fp-clutch-light-warm-v2` | 1147e98e | plain, no `sim` | 9ed65767 |
| 20a | `ie3-layout-6` (IE-3, filed 23:08; VER-G GO measured 23:20; joins on its night's green) | a924afc6 | plain, no `sim` | 9ed65767 |
| **S1's wall** | | | | |
| 21 | `s1-wall-carry` | 11dead43 | plain, last | **0f9dbafd** |
| 21b | `h2-opened-parts` with `stepIs` (H2, filed 00:52) | 71ea706f | plain over 21a | 070dcefd |
| 22 | P's keys commit, after stage 1 | | `content/builds` only | 0f9dbafd |

- `s1-wall-carry` goes last. It lies plain there, and it touches the pipe's wall (`sim/exhaust/duct.fm`) and the other
  sound files, which no bake stage reads. P expects keys only from it. Stage 1 measures it at one door because it is
  last. VER3 and G have given their GO.
- `d-signed-speed` (c3b26c83) joins at **21a, between 20a and the wall, on VER-E's FINAL word** (due about 23:50). VER-E's
  first word (the lead, 23:06): so far no finding above LOW on it or on `d-window-cases`. One LOW is words only: a
  comment in `TruckSoundsTest.cpp` that VER-E withdrew; D mends it. THREE HASHES, ALL RIGHT, NOT A MISMATCH:
  - laid straight after D's four (VER-E's lay, D's page): `sim` c9aec5a3;
  - at 21a in this order, over 9ed65767 (P, 23:07): `sim` faccf7a1;
  - with the wall after it, or laid after the wall: `sim` a4aa026b, the window's final `sim` with it.
  Without its GO the window ends at 0f9dbafd, and it is the next window's first.
- IE-C's map stops at `sim` 3735edcd with 16 of its 18 on (without 9 to 15). This table's 6 to 8 and 16 to 21 are the
  same files. The hashes differ only by 9 to 15.

**(a) `h2-cam-stage`: v3 does not change the ruling.** v3 is a3c85deb. H2's own page files it as "NOT TO LAND ALONE: in
one push with C's rows by load and C's host case". So it waits for the values bake as written, with
`h2-cam-stage-cases` (47ba051d, a test alone) behind it. It needs `s1-cam-rest` under it (item 10 here).

**(b) Not this window, each with why:**
- **The values bake's push:** C's `c-idle-gate-v5` (not filed; v4 is the last on the branch) and FP's `fp-cam-refused-v3`.
  Then HEAT's form A (`heat-same-engine-v2`, which moves baked cells), and on it `heat-predict-start` (9ca729a7) and
  `heat-one-road-v2` (7c598e52, refiled). Then `heat-cooling-field` (1d00a3c6, over one-road; "lands with a bake",
  every key) and the duck's v2 (not filed; `heat-open-duck` 07fb1036 is v1). Then S1's dials, N1's rows with X's line,
  `h2-cam-stage-v3` with its cases and C's rows (`kCamBakeVersion` 8), and P's values bake in stages.
- **`h2-air-conditioner-v2`** (df753b30) only with H2's rotary file (`h2-rotary-idle`, not filed): without it the
  rotaries do not hold their idle. Behind them come `n1-shared-port-4` (2f02c89f) with its count, and `ie3-layout-5`
  (2d357fcb, refused without the air conditioner's). **They join this window if they are filed and read before it is
  laid (the lead, 22:52); see "The four that may join" below.** CORRECTED: P had written that `n1-shared-port-4`'s rows
  are red. That was h2.md's reading of N1's SECOND form (852d0395) under the old law, not of `-4`. On H2's re-centred law
  (N1's section 13.2, 22:06) `-4` gives the same idle to the rpm, and its count case is green.
- **Not filed, so not this window:** `h2-opened-parts` (only a WIP on the branch; it is to carry `stepIs`, which HEAT's
  `heat-switch-keeps` v2 and the glide ask for), `ie3-bank-drag` v2 (v1 only on the branch), and `ie1-gear-says` v3
  over the truck hands (v2 only).

**(c) The night, the cut DEALT AGAIN (the lead, 22:52): by what the owner asked for.** If there is no third soak part:
- **They stay, as the owner's own asks:**
  - FP's clutch light (19, 20): "I do want a clutch slip indicator". It is cut last.
  - The trucks out of neutral: D's `d-reverse-stays` (4), and IE-1's `ie1-gear-says` v3 when it is filed.
  - The truck sounds: `d-truck-sounds-v4` with `d-window-cases` (3, 5).
- **They leave first, as nobody outside asked for them by name:**
  1. S1's wall (21);
  2. H2's three (16 to 18);
  3. then the page's six, by their night weight, heaviest first.
- The night seconds by file are K's reckoning and are not on any page P can find. P has asked K for them, and the
  list by weight goes here when they come.

**Readers' words brought to today (the lead, 22:50):**
- `s1-volume-clock` 9bc5a69d: **VER3, GO WITH 2 LOW** (10:31:55). Its base was 1d41b0ad, the starter v2, 437a2d2a,
  6d2278b0, 39d81c16, 89dc251f and 44dadf0c (`sim` 62445ed1). The tier was 1112 of 1114 with the keys' pair.
  - LOW 1: the tenth break stays green and `mPlenum` is not made again; S1 measures no harm.
  - LOW 2: one day case runs 73 s against 30.
  The PENDING row of 07:31 is closed.
- N1's rows 44dadf0c: **VER-G, GO** with 89dc251f (30 Dec 23:52, `ver-g.md` section 43).
- IE-C's trial holds 24 files in this order over ce7e9cf2 and matches every `sim` hash this page gives.

**N4's last two cells (22:50), nudged by the rod, five a tree:**
- The flat-plane's 5786 top row is REAL: 6.6 to 7.0 without the stroke, 5.4 to 5.9 with it, about 1.2 deg less. Its cam
  there is a tie, and so is its 4829 (knock and cam).
- The hot vee's 6500 at 1.90 is REAL: 4.9 to 5.1 against 3.1 to 4.0. At 2.18 nothing moves; only the axis does.
- The vee's 6500 cam reads 15 to 20 without and 25 all five times with. That is one grid step and inside P's earlier
  range of 20 to 25. By the spread of eight alone it is outside its scatter. **Under the floor of one grid step that P
  proposed, it is a tie.** It falls to C's floor when C writes the rule.
- So the turbo window's real moves are the flat-plane's 5786 top, the vee's 6500 at middling load, and the rotary's
  5786 top load, which is small. The turbo four is to be read on P's bake with its new spring.
- Not nudged: the straight six's 4257, the boxer's 3443, and the vee's 1000 and 1786.

## The four that may join (the lead, 22:52): what would stop them if H2 files tonight

The window is laid only once K's push is green (its soak parts end about 02:30 UTC). Measured over this page's trial
head (`sim` 0f9dbafd) at 22:55:
- `h2-air-conditioner-v2` df753b30: **REFUSED** at `sim/engine.fm:1709`. The three-way merge cannot be built either: its
  base blobs for `sim/ecu/ecu.fm` are not here (it was filed over H2's own item 19, not this order).
  **H2 owes a refile over this window's order** (behind 18), or its rotary file carries it over that order.
- `n1-shared-port-4` 2f02c89f and `n1-shared-port-idle-count` 2f96c9e1: both go on PLAIN over 0f9dbafd, giving `sim`
  c9b1225b. This is without the air conditioner, so it is only a hash and not a place.
- `ie3-layout-5` 2d357fcb: refused here at `EnginePagesTests.cpp:58` and `EngineSidebar.cpp:227`, as IE-C found. It
  goes on behind the air conditioner's file.

What would stop them, in order:
1. **The air conditioner's refile, with `h2-rotary-idle` filed over it**, both over this window's order. Then the
   readers' GO on the rotary file (it is not filed), and on the refile if it changes more than context.
2. **N1's whole tier with both of its files, and H2's new night entry** (N1's section 13.2, "Left"). Both wait for H2's
   file. The count case takes 174 s of one core.
3. **The bake. CORRECTED (N1 through the lead, 23:19): the rotary cars' cells should NOT move by `n1-shared-port-4`.**
   Its census moves by starts and lifts. At held points `-4` never solves at 56 of 60, and the torque is today's to
   0.01 N m. The other four are overrun points of the side-port car. **So the bake owes `-4` its KEYS alone, and a
   loaded cell that moves is looked for in H2's rotary law first.** The text below this item is the earlier reading,
   kept for the record. Earlier: by N1's census, `n1-shared-port-4` moves the two rotary cars and their two engine
   parts. A rotary table is likely to move with them, which a keys window does not allow. The lead ruled at 22:11 that they come "with P's
   bake; the owner's table before anything lands". So if they join, stage 1 names each rotary cell that moves to
   `n1-shared-port-4` and `h2-rotary-idle`. Each is judged by the tie rule against its scatter, not shipped as keys. The
   gate's readout on the rotaries is run in the car with the air conditioner off, as the gate asks. Also owed:
   - the owner's table;
   - the night's room for N1's and H2's entries.
   **N1's measure (22:56, `n1-runner-tally.md` 13.3, `data/n1-shared-port/cells.txt`):** the two rotary cars on the dyno,
   five pedals by six speeds against today's `sim`:
   - At 56 of 60 points `-4` never solves, and the torque is today's to 0.01 N m. That is every point at pedal 0.2 or
     more, and all of `rotary-twin-13`'s.
   - It acts at four points only, all on the side-port car and all under zero torque: pedal 0.05 at 5000, 6500 and
     8000 rpm, and 0.1 at 8000.
   - It adds no Spec field and changes no default.
   So P expects keys only from `-4` at loaded cells. If a loaded rotary cell moves beyond the tie, P looks first at
   `h2-rotary-idle` or at a ramp through an overrun. `nPortSolve`, read before and after the cell, says whether `-4` had
   a part in it.
4. **`ie3-layout-5`** has nothing of its own in `sim`. Once the air conditioner's refile is in, it needs only its own
   lay. IE-C or IE3 checks that it goes on plain behind it, and the tier.

If 1 is not in by the time K's push is green, the four go together to the window after. None of them goes without
the others.

`d-signed-speed`: VER-E has been asked for its word (the lead, 22:52). When H2's starter v3 is filed, P matches it to
05293e93 and tells IE-C.

**Ruled (the lead, 22:54): `ie3-layout-5` comes off the air conditioner's.** The owner's folded layout page (the owner's
decision, 17:58) has no `sim`, and it must not wait behind a rotary bake.
- IE-3 files `ie3-layout-6` over this page's trial head (`sim` 0f9dbafd), without the air conditioner's.
- It JOINS THIS WINDOW at **20a: after FP's light, before S1's wall.** That is the pages' place, beside FP's, and it moves
  no `sim` hash, so the wall stays last. Stage 1 still measures the wall at one door, and the hash after 20a is
  9ed65767. It needs VER-G's word on what differs from -5. P checks that it goes on plain between 20 and 21.
- H2's refile of the air conditioner's then goes over IE-3's page. The other three (the air conditioner's with the
  rotary idle, and N1's two) stay as above: (i) to (iii). If they are not in when K's push is green, they go to the
  window after together.
- K is asked for the night seconds by file (K: `session_01LFAGgPuDhrgAnggttDA8nH`).

**`ie3-layout-6` FILED (IE-3, 23:08): a924afc6, a git am file.** P laid it at 23:08:
- It goes on plain at 20a; the hash stays 9ed65767.
- The wall goes on plain over it: `sim` 0f9dbafd, tree **310381b6**, IE-3's tree to the hash.
- With `d-signed-speed` at 21a: faccf7a1, then the wall, `sim` a4aa026b, tree ad9cfbc8.
- IE-3's measures: ui's day tier 506 of 506 and lint 0 on that tree; its night is running.
- VER-G's word on what differs from -5 is owed.

**Rows from the lead (23:08):**
- `ie3-layout-6` a924afc6: **VER-G: GO, as for -5.** VER-G read it by its difference: every added and removed line is
  -5's, in the same order and the same files; only the context differs. VER-G did not build it on this stack. **It
  joins at 20a on its night's green.** IE-C's trial gives the same tree, 310381b6.
- `d-truck-sounds-words` (D, words only, to be filed in about twenty minutes): goes at **5a, straight behind
  `d-window-cases`**. It has no `sim` and touches neither 2ddec866 nor 70d8deae. The withdrawn "2 to 5 dB(A)" comment
  stands in `d-window-cases`' file, so the hash after 5a stays 4eb22308. P lays it when it is filed.
- `d-signed-speed`: D's answer to VER-E's fourth break is that no car has `car.v` and `speedNow()` differ, by
  construction (`car.fm:567`, `:573`, `:427`, `:475`). VER-E's final word is due about 23:50.
- IE-C is running the day's tier on this page's 22 (1150 day entries against 1127; built, no warning). It lays the
  joiners by trial afterwards.

## H2's plan, ruled (the lead, 23:19)

- **THIS WINDOW:**
  - `h2-starter-back-v3`, over D's five, `sim` 05293e93: P's figure. Its tier is running, and P matches it when it is
    filed.
  - `h2-opened-parts` with `stepIs`, at **21b, after the wall**: plain on the window, `sim` 81b181aa over 0f9dbafd. With
    `d-signed-speed` at 21a the hash after 21b differs, and P lays it when it is filed.
- **THE WINDOW AFTER, together, after 02:30, and nobody waits for them:**
  - the air conditioner's refile, over this window with `ie3-layout-6` in its place (`sim` 7eb26418);
  - H2's rotary idle (not filed). Its night found the fuzz's one-rotor swinging more under the new law, so one rotor
    keeps the old law, and the landing rule is out. The final form's runs are going (`sim` f24c07ec);
  - N1's two.

**Whether `h2-opened-parts` may land WITHOUT HEAT's `heat-switch-keeps` v2 over it: YES, by the code.** P read the
branch's WIP (`wip-h2-opened-parts-NOT-FILED.patch`, 18:47; the filed form is to be read again):
- `Engine::stepIs()` is self-contained in `sim/engine.fm`. It reads only the Spec and its own memory of the last step
  (`stepModel`, `stepCam`, `stepCount`, `stepCycle`, `stepFuel`, `stepSize`, `stepRest`).
- It is called once per call at the head of `readSpec()`, and its answer is used there (the opening's help to the
  crank).
- Nothing in it reads or needs HEAT's file. HEAT's v2 is a second asker over it (the commit says "so that a file which
  keeps the engine through a flip can ask it too (HEAT's)"), not something it rests on.
- With one asker, the answer is the same as with three.
So it may land here on VER3's word on it alone, on the window's base.

For the bake:
- A bake configures fresh engines, and `stepIs` answers NONE on the first call. The dyno rigs change speeds, not the
  Spec, so P expects keys only.
- Its crank hold ("two turns at the least, eight at the most") acts only on an opening over an idling engine. The
  gate's cold starts are fresh, so P expects the gate's readout unchanged, and the readout on the final `sim` shows it.

`ie3-layout-6`: **VER-G's GO is now a MEASURED one (23:20, `ver-g.md` 45b11715), with nothing open.**
- VER-G built it at 20a over 1 to 20 on ce7e9cf2: it goes on plain, `sim` 9ed65767 unmoved, ui's day tier 506 of 506.
- The older air conditioner switch stays where today's program has it (71 fields against 70 in -5).
- VER-G walked it by the keys over a V6, a two-stroke, a rotary and a listed V8, folded and open.
- Not run by VER-G: the nights (IE-3's are 9 of 30 at 23:09, none red), macOS and Windows.
- It joins on that night's green.

**`ui.build`'s growth on the 22 is the stale keys (P, measured, 23:29).** IE-C asked: on its 22 (tree 94fc8413) the day tier
was 1149 of 1150 (`host.sim.bakes` alone red), and `ui.build` took 191.6 s against 28.8. P's test was on round A's
tree with P's keys commit (7086a10b), the same build, `ctest -R '^ui\.build$'`:
- with the keys matching `sim`: 38.2 s (real 40.7 s, user 36.8 s);
- with `content/builds` alone set back to the commit before it (193b31fe: the same tables, the keys of 1d41b0ad's
  `sim`, 58 files), nothing rebuilt: **159.8 s (real 2 min 40 s, user 5 min 23 s)**, and still green.
So with keys that do not match `sim`, the application's bake service bakes the tables live in `ui.build`, on its
threads. The growth goes when P's keys commit closes the window. It is not a cost of any of the 22.

`d-truck-sounds-words` FILED (D, 23:33): fdbd7a77, commit 33c87aaf, one comment. P laid it at 23:35 over ce7e9cf2
after 1 to 5: it goes on plain, `sim` 4eb22308 (`tests` d2cc999c on this base). The rest of the order goes on plain over
it, with `ie3-layout-6` at 20a and `d-signed-speed` at 21a, ending at `sim` a4aa026b, tree 9f26fb6e. D's tier was 1131
of 1132 (the keys). It needs no reader beyond VER-E's line closing its LOW.

**VER-E's FINAL WORD (23:48, `ver-e.md` section 62): `d-window-cases` 70d8deae GO; `d-signed-speed` c3b26c83 GO.**
- VER-E read and ran both on 185d5759 with light v4, the starter, sounds v4 and reverse: all plain, `sim` 4eb22308,
  then c9aec5a3.
- The tier was 1136 of 1137, with `host.sim.bakes` alone red, waiting on P's bake.
- VER-E did not lay the wall over them. In this order the wall goes on plain over 21a (P, 23:35): `sim` a4aa026b.
- **So `d-signed-speed` is at 21a, and the window's final `sim` is a4aa026b.** Before VER-E's GO it was 0f9dbafd without
  it, and becomes a different hash when 21b, H2's `h2-opened-parts`, is filed. What lands is the lead's.
(Recorded 23:50.)

## 1 Jan: the wall leaves; H2's starter v3; stage 1 red on the 22; the whole order's one night (P, 00:18 UTC)

- **`h2-starter-back-v3` FILED (H2, 00:03): 91c3d28d.** P laid it over 1 to 5a on ce7e9cf2: it goes on plain, `sim`
  **05293e93**, the merge's figure. Everything after it lies as before: 9ed65767 after 20a, then `d-signed-speed` at
  21a, `sim` faccf7a1, tree 97dc4133. H2's figures were a tier of 1137 of 1138 (the keys) and 14 of 14 nights.
- **`s1-wall-carry` LEAVES THIS WINDOW (the lead, 00:06).** IE-3's night on the whole order (tree 310381b6) was 29 of
  30. The red was `ui.build.exhaustnightly`: `first.json`, the muffler's length typed 960 samples on, the first write's
  thump at 0.659 of the idle's own against a bound of 0.5. IE-3 measured it commit by commit: 0.10 to 0.11 at every
  `sim` up to 9ed65767 and on ce7e9cf2, and 0.659011 with the wall on top. S1 cures it with a v2 and its own day case.
  It returns in a later window. **So the window ends at 9ed65767 without `d-signed-speed`, or at faccf7a1 with it at
  21a (VER-E's GO is in). H2's two go at 21b when filed.**
- **STAGE 1 ON THE 22 WAS NOT KEYS ONLY (P, 00:04).** The chain ran on IE-C's 22 (tree 94fc8413, `sim` 0f9dbafd, with
  the wall). Both gates were green on all 31. 58 files moved, and their cells moved too:
  - `camIn`: 150 changes;
  - `knockLimit`: 764;
  - the knock tables' load axes in every build: in the 6th digit on the NA builds, up to 0.7 % on the boosted ones.
  The lead's ruling:
  - (a) the file that moves the rigs' numbers is named, with its cause;
  - (b) a file whose cells move beyond ties by C's rule leaves for the values bake's push; one whose moves are all
    ties stays, with its count;
  - (c) a boosted build is bisected too;
  - (d) the files that move an AXIS are named.
  **P's bisect by door, one sim at a time on the same binary:** `small-block-57-carb` (knock) and `v6-35-na` (cam and
  knock). Every door from ce7e9cf2 through `h2-two-stroke-start` (15d37ce2) gives ce7e9cf2's values to the bit, with the
  axis at 0.3132034692115188. The rest is running.
  With the keys baked, `ui.build` took 34.09 s: no finding.
- **NEW STEP, before a window is laid (the lead, 23:59):** the whole order gets ONE NIGHT of every package's entries on
  one tree: IE-C runs everything but `combo`; X runs `combo`, with the old judge beside it for the 53 rows. IE-3's 30
  were the first night on this window's sum. Each file's own night had run on its own base. The lead's word starts
  it, after P's stage 1 on the window as it will be.

## The night's seconds (K, 00:18) and the two-part cut, laid by trial (P, 00:23 UTC)

K's table: the window adds **8,922 s a night** on the soak's runner.
- In two parts at the gate's 0.80 that is 240.6 min middling, over 233, so at least 3,662 s must go.
- In three parts the window goes whole: 163.4 min middling, 183.0 on the slowest class.
- By file:
  - D's 1,654;
  - `s1-valves-in-place` 562;
  - `s1-cam-rest` +101;
  - `v-cam-write` +1,055;
  - N1's ramp law with its rows 2,981;
  - `s1-volume-clock` 2,502;
  - the wall 67 (it has left already);
  - the rest 0.
The lead still asks the owner for three parts.

**The cut for two parts, if the owner has not said yes to three (the lead, 00:19): N1's ramp law with its rows AND
`s1-volume-clock` leave together** (229.1 min). P laid both ways by trial over ce7e9cf2, every sum from `patches/`:
- **(A) Without N1's two and the clock, G kept:** everything lies PLAIN. `sim` after each: ... 7d972b10 (v-cam-write),
  **bc1cf67b** (G), bc1cf67b (C's), 0aefc96f, 1f9ba755, 5b3a9018 (H2's three), 5b3a9018 (FP's two and 20a), **99843698**
  (21a), tree 9bfe42bb. BUT G's `g-stated-lengths-v4` was read and GO'd over N1's ramp law (VER-G section 47; "its
  place is behind N1's ramp law"). Without it, G's `sim` is a tree nobody has run. So (A) needs G's and VER-G's word on
  v4 without N1 beneath: v4 alone over 1d41b0ad was ad54db94, and P checked that it lies, but not its tier on that base.
- **(B) Without N1's two, the clock and G:** everything lies PLAIN. `sim` 54ea2934 after 20a, **547af1fb** after 21a,
  tree 30eef1b3. G adds 0 s a night, so (B) costs no seconds more than (A). **P's pick if nobody has run (A): (B).** G
  goes with N1, as it was filed.
- Either way the set that leaves lies out cleanly: nothing else in the window stands on N1's two or on the clock.
  VER3's base for the clock held N1's law and rows, but the clock leaves too.

**`s1-volume-clock`'s "twenty moments" entry** is at 0.75 of its TIMEOUT on the soak's runner (0.84 on the slowest
class). S1 is asked for a split into two entries of ten before the window is laid: a tests-and-CMake file at **15a,
straight behind `s1-volume-clock`**, with no `sim`. If the clock leaves by the cut, its split leaves with it.

**THE DOOR IS NAMED: `s1-wall-carry`, for the NA builds and the boosted ones alike (P, bisect by door, 00:39 UTC).**
The method: one `sim` tree per door from `git archive`, all run on one binary (the 22's build; the `sim` is read at
run time) with `cams.py` on named builds. A repeat at the 22's head gave the chain's values to the bit.

| door | small-block knock y[1] | v6-35-na knock y[1] | v6 tables | kei knock y[1] | turbo four knock y[1] |
|---|---|---|---|---|---|
| ce7e9cf2 | 0.3132034692115188 | 0.31337254590955554 | A | 0.4067051082090868 | 0.48806690811039444 |
| each of the 16 doors through `h2-recover-means` (9ed65767) | the same | the same | A | the same (at 9ed65767) | the same (at 9ed65767) |
| `s1-wall-carry` (0f9dbafd) | 0.3132033150047584 | 0.3133738015931761 | B | 0.40380696838320823 | 0.4843515826019527 |

"A" means every knock and cam table hashes as ce7e9cf2's. "B" means both tables change. The kei's cam table does not
change. The turbo four's knock and cam tables do.

**So one file brings both the NA axes' sixth digit and the boosted builds' 0.7 %: the wall. It moves an AXIS (the
lead's (d)).** Every other file of the window leaves the rigs' numbers as ce7e9cf2's, to the bit, on these four builds.
The wall has left. Stage 1 proper, the whole chain on the window as it will be (tree 97dc4133, `sim` faccf7a1: the
starter v3, ie3-layout-6, d-signed-speed, no wall), started at 00:39. Expected: keys only.
H2's `h2-opened-parts` at 21b, over faccf7a1: `sim` 070dcefd (H2, 00:33). Not filed yet.

**15a, ruled (the lead, 00:44): `s1-high-band-day` e04a84b5 in place of the split.** It is tests only, and VER3 gives it a GO
with no findings. Its kept player covers the "twenty moments" entry: 447 s to 142 on S1's machine, some 215 s on the
soak's runner for a TIMEOUT of 900 (0.24). P laid it at 00:50 over ce7e9cf2 behind `s1-volume-clock`: it goes on plain,
`sim` f74170cc unchanged, and the window ends at `sim` faccf7a1, tree **607e7acd**, as before but for the tree. It leaves
with the clock if the clock leaves. The chain running on 97dc4133 is the same `sim`, so its keys stand for 607e7acd.

## KNOWN for this window: the turbine outlet's temperature on a twin scroll (S1, through the lead, 00:44)

IE-3's thump was not the wall's own. S1 reproduced it and found an OLDER fault in `sim/boost/machine.fm`,
`downpipe()`. On a twin scroll, with one half blowing out and the other drawing in, the outlet's temperature is the
mixed heat over the NET flow, and it sat at its 2500 K ceiling for 3 ms. The wall only made it meet that fault: 1 of
200 moments over with the wall, 0 of 200 without.
- It is on `main` today and in this window, wall or no wall. Any file that moves the idle can meet it in that night
  case.
- N4 cures it in `machine.fm` for the TURBO window, with P's bake: it moves sound and perhaps boost on twin-scroll
  builds, a values matter.
- For this keys window it stays a named Known. **If `ui.build.exhaustnightly`'s listening case goes red in the
  window's night, IE-3's probe and the outlet's temperature at that moment say whether it is this Known, before anyone
  names another file.**

**21b FILED (H2, 00:52): `h2-opened-parts` 71ea706f.** P laid it at 00:56 over faccf7a1 with 15a in: plain, `sim` **070dcefd**,
H2's figure. The window's tree is **da9d010b**; its `tests` tree d80d9afb differs from H2's 529ae84e only by 15a. H2's
tier, 1149 of 1150, and its 14 of 14 nights were run on the table WITH the wall (3a2c284e), not on faccf7a1.

P read the filed form again. `stepIs()` is as in the WIP: in `sim/engine.fm` alone, reading the Spec and its own step
memory, called at the head of `readSpec()`. Nothing in it is HEAT's. One line more than the WIP, in `sim/ecu/ecu.fm`:
`idlesAnew()`, which runs only when another engine comes in, returns before it touches `ecu.model` 1's idle when the ECU
is not model 1. So the holding stands: it may land on VER3's word on it alone. For the bake, P expects keys only: a bake
opens nothing over a running engine. It still moves the `sim`, so the keys are baked again on 070dcefd after the
faccf7a1 chain.

**STAGE 1 ON THE WINDOW WITHOUT THE WALL: KEYS ONLY (P, the chain, finished 01:09).** The tree was 97dc4133, `sim`
faccf7a1: the window to 21a with H2's starter v3, `ie3-layout-6` and `d-signed-speed`, and no wall. 15a is tests only
and changes no `sim`.
- The build was clean. gen1's idle gate: 31 of 31 within their bands, warm and cold.
- cams.py: rc 0, no kept formula, 982 s. gen2's gate: 31 of 31.
- bake-maps.json sha256 c03c5e42. 58 files move.
- **Every difference against ce7e9cf2 is a key field:**
  - `knockLimitKey` 57;
  - `camInKey` 29;
  - `stillKnocking.key` 9;
  - bake-maps.json's keys.
- **No cell moves, and no axis moves.**
- `ui.build` with these keys: 34.74 s.
So the 22's moves were the wall's alone, as the bisect said. 21b (`sim` 070dcefd) moves the `sim` once more: the same
chain on tree da9d010b started at 01:09. Those keys are the commit's.

## THE WINDOW IS FINAL AT `sim` faccf7a1; THE KEYS COMMIT IS MADE AND HELD (the lead, 01:10; P, 01:16 UTC)

- **`h2-opened-parts` (21b) is OUT of this window.** VER3 found a HIGH: a cam lobe's peak dragged in VALVES writes lift
  and centreline together every frame, `stepIs` takes that for "another's cams", and the engine freezes for the whole
  drag. It goes to the window after, with HEAT's v2. P stopped the chain on 070dcefd, killing only P's own processes.
- **The window:** ce7e9cf2 and 25 files: rows 1 to 20a of the table, 15a included, then 21a. That is IE-C's tree 607e7acd,
  `sim` faccf7a1.
- **P's keys commit 5501c828 over it. The tree WITH the keys is `90d2c8d659e45059e488a36e95c607cc709a58a5`.**
  - `content/builds` 8b7ab8f3, `content` 677732ef, `sim` faccf7a1.
  - The patch is `patches/p-window-keys.patch`, sha256 `41ada483aa5c1fa71e46a32f53b0741504a38fee1165a84723706e10a334361e`,
    patch-id feb55884e997f842.
  - It changes 58 files, all under `content/builds`, key fields only. It has no `[soak]` line.
  - The keys were baked on 97dc4133, which differs from 607e7acd in `tests/sim/core/GeometryInPlaceTest.cpp` alone. The
    keys hash the `sim`, the build and the bake's version, so they are the same for both. The chain's diff was applied
    over 607e7acd byte for byte. lint ok (798).
- The final night (IE-C everything but `combo`, X `combo`) starts on the lead's word, on tree 90d2c8d6.

**20b and 20c, IF THEIR READERS' GO AND NIGHT ARE IN (IE-3, filed 01:02; VER-G and VER-F reading).** They touch `ui/` and
`tests/ui/` alone:
- 20b: `ie3-bank-drag-2` 9ef4ccc1;
- 20c: `ie3-pin-table-carry` bbd9a367.
P laid them at 01:20 over the window's 20a (commit 8d468d34): both go on plain, `sim` 9ed65767. Then `d-signed-speed`
goes on plain, `sim` faccf7a1. **P's keys commit 5501c828 then lies the same over them, by cherry-pick, plain:**
`content/builds` 8b7ab8f3 and `content` 677732ef, as without them, with 58 files. The tree with 20b, 20c and the keys is
`88ff5605bc9fad4367e9e62576865552e77e21fb`. The keys need no new bake for them.

The day tier on the exact tree 90d2c8d6 (the lead, 01:18) started at 01:19 from a clean build. The free bytes at the
start were 25,275,305,984.

## A card for the values bake's push: round the knock table's load axis at the bake (S1's thought; C to rule; P, 01:21)

**What S1 measured (through the lead, 01:02).** The setup was one binary, `tee-dyno --bake-spark`, and P's figures to
the last digit. Then S1 made a change that means nothing: the gas's drift at which a wall is designed again, 1.49 or
1.51 m/s for 1.5 (`duct.fm:379`), without the wall.
- The knock axis' y[1] moves as much as the wall moved it, or more:
  - on the small-block, -1.9e-5 and -2.3e-5 (the wall: -4.9e-7);
  - on the V6, -1.7e-6 and -1.4e-6 (the wall: +4.0e-6).
- Cells move for every such change: 1 of 64 on the small-block, up to 0.16 deg; 14 of 64 on the V6, up to 2.4.
**So any file that changes one sample the rigs play moves these tables that far.** The doors before the wall were "to
the bit" because they touch no sample the rigs play, not because the bake is steady.

**The proposal.** Round the load axis (and the rpm axis, if it is measured) to a fixed grid at the bake: four or five
significant digits, or a step of 0.001 atm. An axis that moves by 1e-5 by chance then lies on the same grid. A keys window
can then tell a file that moves the engine from one that shifts a sample.
- **What the tie rule then sees:** the cells of a table whose axis is unchanged by rounding are compared cell by cell
  against their own scatter, as ruled. Today an axis move of 1e-5 makes every cell "changed" in a byte diff, though the
  rule would call most of them ties. With rounding, the byte diff and the rule agree wherever the axis holds.
- **What it cannot do:** take away the cells' own scatter (the V6's 14 of 64 stay coins). And if the boosted builds'
  axis moves by tenths of a per cent for nothing (P's nudge on the kei and the turbo four, after the tier), rounding to
  four digits will not hold them. Their axis would want a coarser grid, or to be set from the build's stated boost
  rather than measured.
- **What it costs:** one bake version (`kKnockBakeVersion` +1, and `kCamBakeVersion` +1 if the cam's axes are rounded
  too). Every shipped table is re-keyed once, and its cells are baked once on the rounded axes. That is a values bake
  by itself: every knock table's axis moves by up to its rounding, and its cells by the bake's scatter. So it belongs
  in the values bake's push, with the tie rule, where the owner's table comes before anything lands. It is not for a keys
  window. The code is C's (`host/src/Bake.cpp`, where the axis is made). P does not write it.

## `s1-cam-rest` LEAVES THE WINDOW (the lead, 01:33); the tree changes again (P, 01:37 UTC)

- **Why it leaves.** IE-C's first night on the 25 was red on G's `RebuildKindTest.cpp:202`: `first`, with
  `exhaust.bypass` 0 to 1, typed over built 0.693 for a floor of 0.70 (0.752 on ce7e9cf2), the same to the digit three
  times. G walked the 17 `sim` commits and found ONE door: `s1-cam-rest`. Over twelve seeds, the built engine's sharpest
  step grows 18 % and its spread doubles. It goes to the window after, with S1's account of it. H2's `h2-cam-stage-v3`
  rested on it too, for the values bake's push.
- **The day tier on 90d2c8d6 was stopped** at 310 of 1152, none red. That tree is superseded.
- **Without it, laid by trial over ce7e9cf2, everything lies PLAIN.** The `sim` after each group:
  - D's and the words file: 4eb22308;
  - the starter's three: f5e14f6d;
  - `s1-valves-in-place`: daa25015;
  - `v-cam-write`: daaa0913;
  - N1's two: 5003522f;
  - G's and C's: c490ba6d;
  - the clock and 15a: 17a50c5a;
  - H2's three: d3fd2a12;
  - FP's two and 20a: d3fd2a12;
  - 21a: **c8de3a3d**.
  The tree is **97318104cceec2fd575b667c9cdc1e806405a92e**, and the keys chain on it started at 01:36.
- **But two files rest on `s1-cam-rest` by their filings:**
  - `v-cam-write` was filed over `s1-valves-in-place` then `s1-cam-rest` (`v-cam-write.md`:5). VER3 measured it there,
    and its page says the V12 dies of far cam writes unless the cam at rest holds the phasers.
  - `s1-volume-clock`'s VER3 base held 6d2278b0.
  By the rule given for G, they and 15a would leave with it. **That tree lies plain too: without `s1-cam-rest`,
  `v-cam-write`, the clock and 15a, `sim` 2f165341 at 21a, tree 2c5353a8.** The lead rules which.

**REVERSED (the lead, 01:37): `s1-cam-rest` STAYS. The window's tree is 90d2c8d6 again, with the keys made at 01:16
(`p-window-keys` 41ada483, `sim` faccf7a1).** G ran 48 built runs each side of the door. The sharpest step was
1.120e-4 before and 1.142e-4 with the file: +2.0 %, paired t 0.45, up in 23 of 48. No growth. The file changes the
samples of `first`'s built run, not their size. The row's 0.693 is its four fixed seeds' coin, on a row whose spread is
0.22 a seed where the case holds 0.10. G restates the row as a tests-only file, `g-rebuild-row-hold` (row 13a). Until it
is in, the row is a NAMED red on 90d2c8d6: 0.693 for 0.70, deterministic, its cause measured.
**Tried and put aside (01:41): tree 97318104, the window without `s1-cam-rest`, and 2c5353a8, also without `v-cam-write`,
the clock and 15a. They were put aside because the file is innocent by G's 48 runs, and because leaving it out would
take three more files with it.** P's chain on 97318104 was stopped after gen1. The day tier on 90d2c8d6 started again
from a clean build at 01:41.

**For the windows after (noted 01:42):**
- H2: `h2-opened-parts-v2` 2f828e73, over faccf7a1, `sim` 15af241d. 71ea706f and 070dcefd are withdrawn. HEAT's
  `heat-switch-keeps` v2 goes over it, then the air conditioner's refile and the rotary file, neither filed yet.
- N4, for the turbo window before P's bake: `n4-outlet-heat` bccda863, over the 17, `n4-gate-stroke` and
  `n4-four-spring-45`. It can move only the flat-plane's and the rotary's cells. Those are judged by their nudges: the
  rod for the flat-plane, the displacement for the rotary.

**B's wheel probe behind the keys (IE-C at the lead's word, 01:45):** `b-g29-probe-v4` 009b8235, then `-v5` 5ea06fee.
P laid both over 5501c828 at 01:52: plain. The tree is **91b169cbf2177c9e0bc727c3507552639e183df4**, IE-C's to the hash.
`sim` faccf7a1 and `content/builds` 8b7ab8f3 are unmoved. The probe touches `app/`, `shell/`, `docs/controls.md` and
`tests/shell` alone. P's day tier on 90d2c8d6 stands for everything but the shell's entries; IE-C runs the whole tier on
91b169cb.

**HEAT for the values bake's push (HEAT, 01:48):** form A is `heat-same-engine-v3` dcad2310, then `heat-predict-start`
9ca729a7 (unchanged), then `heat-one-road-v3` 7912f03d, filed over main 0429792f.
- On this window's tree 88ff5605, form A goes on only with `git am -3`; the other two go on plain.
- Once HEAT's duck (`heat-open-duck-v2`, the window after) lies under it, one-road does not go on: both write `SimHost.cpp`.
- HEAT lays all three again on that push's base when it stands. P sends HEAT the base.

**20b and 20c (the lead, 01:57):**
- VER-G: GO on both, nothing open, measured (`ver-g.md` section 63). IE-3's night over both: 30 of 30.
- Still owed: VER-F's word on the kit's part of `ie3-pin-table-carry`.
- When it is in, both join. **The tree with 20b, 20c, the keys and B's probe is
  `5f447ae619b5397d20f1903b8ca49adb54472fcf`** (P laid it at 02:03). Everything goes on plain, with `sim` faccf7a1 and
  `content/builds` 8b7ab8f3. Without 20b and 20c, the tree is IE-C's 91b169cb.
- The push: C's mend went out at 01:54 (head 0e841ee6). The window is laid over the mended head once `main` has moved to
  it. Its `sim` and `content` are ce7e9cf2's, so the hashes stand.

**THE DAY TIER ON 90d2c8d6 (P, a clean build, 01:41:40 to 02:11:36): 1152 OF 1152, rc 0.** The build had 0 warnings
and lint was ok (798). The worktree was clean before and after. Free bytes went from 24,922,521,600 to 15,406,432,256.
`host.sim.bakes` passed with the keys. (The lead expected 1151; the count is 1152.) This is the second reading of
everything but `ui`'s and the shell's entries on the window's tree 5f447ae6, which IE-C runs whole. IE-C confirms the
tree 5f447ae6 to the hash.

**The count, 1152 for 1151 (P, 02:18):** the entry that is new is **#399, "core: geometry in place: a plenum growing with
its engine keeps the pressure it stands at"**. It is `s1-high-band-day`'s (15a), a `TEST_CASE` that `ctest -N` lists as
its own entry, and it passed in the tier (229/1152). It is not `d-signed-speed`'s. That file's one new case ("the
speed's way: rolling back is under nought ...", `ReverseTest.cpp`) runs inside an existing vehicle entry and adds none
by `ctest -N`.

**THE BOOSTED BUILDS' AXIS IS SCATTER TO ABOUT A PER CENT (P, measured, 02:22; the lead's 01:02 (2)).** The nudge was
S1's meaningless one: the wall's redesign drift at `sim/exhaust/duct.fm:379` set to 1.49 or 1.51 for 1.5, on the
window's `sim` faccf7a1 without the wall. It was run on one binary with `cams.py`, against faccf7a1's own bake. A 1.50
control (textually different, the same float) gives the same result to the bit on all three builds.
The knock axis y[1..3], the cells moved (of 64), and their largest move:

| nudge | kei-660-triple-turbo | turbo-four-20-gdi | small-block-57-carb |
|---|---|---|---|
| 1.49 | -0.70 / -0.93 / -1.05 %; 4 cells, 0.42 deg | -0.73 / -0.92 / -1.01 %; 29 cells, 3.27 deg; cam 8 | -0.0019 / -0.0027 / -0.0033 %; 1 cell, 0.04 |
| 1.51 | -0.91 / -1.21 / -1.36 %; 4 cells, 0.43 deg | -0.60 / -0.75 / -0.82 %; 28 cells, 2.70 deg; cam 10 | -0.0023 / -0.0033 / -0.0039 %; 1 cell, 0.02 |

**So the wall's 0.7 % on the kei (and 0.8 % on the turbo four) is inside what a change that means nothing gives.**
- The boosted builds' load axis is a coin to about 1 %.
- The turbo four's knock table is a coin in 28 or 29 of 64 cells, up to 3.3 deg.
- The NA axis is a coin in its 5th to 6th significant digit.
What this means:
- **For the owner's table of moved cells in any values bake:** a boosted build's moved cell is read against that depth.
- **For the rounding card:** four or five digits holds the NA axes. It cannot hold a boosted axis that moves by a per
  cent for nothing, because a grid coarse enough to hold it would be coarser than the table's purpose. A boosted axis
  would want to be set from the build's stated boost, not measured from a run. That is C's to weigh.
The wall still lands with a values bake. Data: `docs/handoffs/probes/p-boosted-axis-nudge.txt`.

## "The axis from the build's stated boost, not measured": the first half of the card (P, 02:30 UTC; for C and N4; rides no window)

**(a) What sets a knock table's load axis today** (`host/src/Bake.cpp`, `knockBake`, read on faccf7a1):
- The axis is eight loads, evenly spaced from 0.2 atm to `most` (lines 1159 to 1166).
- `most` is the largest `load` of any valid measured cell, floored at 0.3. It is not a stated figure.
- A cell's `load` is its point's first field, `engine.manifold`, over 101325 (line 1143): the manifold pressure the
  predictor's point read.
- On a turbo, the top step is full pedal with `boost.target` set to the build's own top (lines 1042 to 1044, "boostAuto
  on"). So `most` is the manifold pressure the gate's loop actually reached at the highest speed that reached it.
- **So it is a maximum over runs of a closed boost loop.** A 1 % change of a duct's constant moves it about 1 % because
  the loop's settling and overshoot at the top target move: the measured figure is that sensitive, and the maximum picks
  whichever point overshot most.
- On the NA builds it is the wide-open manifold, near 1.0, which a nudge moves only in the 5th digit.

**(b) What "stated" would be, build by build:** 1 + `boost.target` / 101325, the top target the bake itself commands.
Against today's shipped axis top:

| build | kind | target, kPa | stated top, atm | today's top | today over stated |
|---|---|---|---|---|---|
| `boxer-four-turbo-unequal` | Turbo | 100 | 1.9869 | 1.9889 | +0.10 % |
| `flat-plane-v8-39-twin-turbo` | Twin turbos | 130 | 2.2830 | 2.2756 | -0.33 % |
| `inline-five-turbo-rally` | Turbo | 130 | 2.2830 | 2.3046 | +0.94 % |
| `kei-660-triple-turbo` | Turbo | 65 | 1.6415 | 1.6469 | +0.33 % |
| `rotary-twin-13` | Twin turbos | 70 | 1.6908 | 1.7273 | +2.16 % |
| `straight-six-twin-turbo-30` | Twin turbos | 100 | 1.9869 | 1.9844 | -0.13 % |
| `supercharged-v8-62` | Supercharger | 62 | 1.6119 | 1.6094 | -0.16 % |
| `three-cylinder-10-turbo` | Turbo | 100 | 1.9869 | 1.9883 | +0.07 % |
| `turbo-four-20-gdi` | Turbo | 120 | 2.1843 | 2.2165 | +1.47 % |
| `twin-turbo-hot-vee-v8-40` | Twin turbos | 120 | 2.1843 | 2.1867 | +0.11 % |
| `v6-35-twin-turbo-pickup` | Twin turbos | 100 | 1.9869 | 1.9916 | +0.23 % |

- Nine of the eleven are within 0.35 %.
- The turbo four (+1.47 %), the rotary (+2.16 %) and the five (+0.94 %) overshoot their own target by more than the
  nudge's reach. On those three the measured axis is the loop's overshoot, not the build.
- The supercharger has no loop: its boost is its pulley's, so its `target` field is not what it reaches. Its stated top
  would come from its ratio, N4's field, and wants N4's word.
- The NA builds' stated top would be 1.0 against today's 0.990 to 1.016.

**(c) THE TEST, with the axis HELD.** P's prediction: that the cells would still move. P did not write it down before the
run, so it counts for nothing here. P took the nudged bakes (1.49 and 1.51 at `duct.fm:379`, on faccf7a1, one binary)
and read every row onto faccf7a1's own axis by the bake's own interpolation (linear, clamped at the ends), against
faccf7a1's table:

| nudge | build | cells moved, raw | over 0.5 deg, raw | largest, raw | cells moved, axis held | over 0.5 deg, held | largest, held |
|---|---|---|---|---|---|---|---|
| 1.49 | kei | 4 | 0 | 0.42 | 5 | 0 | 0.41 |
| 1.49 | turbo four | 29 | 6 | 3.27 | 33 | 5 | 3.35 |
| 1.51 | kei | 4 | 0 | 0.43 | 5 | 0 | 0.42 |
| 1.51 | turbo four | 28 | 8 | 2.70 | 35 | 7 | 2.35 |

**THE CELLS DO NOT HOLD ON A FIXED AXIS: the turbo four still moves 5 to 7 cells by over half a degree, up to 3.35.**
So the axis is not the cause of the cells' scatter. The cells themselves are coins: each cell's mean retard over a
boost loop that settles differently. **By the lead's own test, this card is another.** A stated axis would make the
byte diff of the axis quiet, but it would not make the tables steady.
Caveat: holding the axis by reading again is not the bake run with its axis pinned. The measured cells' own loads move
too, and re-reading uses them as they fell. The bake has no door to pin its axis (the axis is made after the
measuring), so a pinned run needs C's code.

**(d) What it would cost, if it were done anyway:** one `kKnockBakeVersion`. Every boosted table's axis would move once,
by today-over-stated: up to 2.2 % on the rotary and 1.5 % on the turbo four, and within 0.35 % on nine. Their cells
would be re-read once, and then bake to the same scatter as now. The NA tables would move by up to 1.6 % (the hot
hatch's 1.0155) if their top were stated as 1.0. It buys a quiet axis for a keys window and nothing for the cells.

**What the cells want instead (P's reading, for C and N4):** the scatter is per cell, in a closed loop's settling. So
it is the tie rule's to judge: a cell moves only outside its own nudge range, as ruled at 07:05. The boosted builds'
ranges will be wide, the turbo four's to 3 deg. The owner's table carries the "within a meaningless nudge's reach"
column, filled from these nudges. Data: `docs/handoffs/probes/p-boosted-axis-held.txt`.

## The second half: why a boosted knock cell moves 3 degrees for nothing. PREDICTIONS, written and pushed before any run (P, 02:32:50 UTC)

What P read first (the code, faccf7a1):
- A knock cell is `retardMean`, knock control's mean retard at a predictor point (`Bake.cpp` 1144).
- On a knock-limited point, the predictor takes that mean over the last two windows of `knockWindowSeconds` (1 s each).
  It calls the point settled when the two windows agree within the tolerance, or at `knockMostSeconds` (8 s)
  (`Predict.h` 101 to 107).
- The retard is a sawtooth: a step per knock, given back at some 2 deg/s.
- A cell whose mean is over 12 deg is measured again with the table applied, up to twice, and its residual is added.
- `cams.py` bakes the spark, then the cam, then the spark again on the cam'd build. So a cam cell that flips also moves
  the second spark bake's cells.
- `tee-dyno --bake-spark` takes `--window`, `--most`, `--hold` and `--boost-hunt` as they stand, so the dwell tests need
  no hook. `tee-dyno --predict --history` gives a point's cycles against time.

PREDICTIONS:
- **P1.** With the turbo four's cam table held (its shipped build, spark bake alone, the three `sim`s 1.50, 1.49 and
  1.51), several cells still move by over 0.5 deg across the three. Most of the 3 deg is the spark stage's own, not a
  cam cell flipping.
- **P2.** The most-moved cells are knock-limited points, most of them with corrections (a mean over 12 deg). There the
  boost has settled: not `boostHunting`, with the boost swing over the two windows under 1 kPa. What moves is the
  retard sawtooth's mean over two 1 s windows, because the count of knocks in two seconds is small. Cells that held are
  points under the knock limit (0 retard), or far into it with many knocks a second.
- **P3.** A longer window shrinks the three-nudge spread about as one over the square root of the window's length. So
  4x (`--window 4 --most 32`) about halves it, and to stand within 0.1 deg a 3 deg cell would need some (3/0.1)^2, about
  900x, which is no dwell anyone would buy. **A longer dwell alone will NOT hold the cells to 0.1 deg.** It will bring
  the worst to about 1.5 deg at 4x.
- **P4.** The 1.49 / 1.51 nudge changes WHEN the knocks fall, not where the mean heads: the same mean within its own
  standard error, a different draw.
- **P5.** The NA small-block's 0.04 is the same mechanism in small: one cell at the knock limit's edge.
The runs follow. Each result is set beside its prediction, right or wrong.

**RESULTS, run 1 (02:36): the turbo four's spark bake alone, its shipped build (cam held), `tee-dyno --bake-spark` with the
defaults, on `sim`s 1.50, 1.49 and 1.51 (about 37 s each, 368 to 382 s of engine time).**
- **P1: RIGHT.** The cells move without the cam. 1786 rpm at 1.05 atm reads 0.0, 3.3 and 0.0. 5714 at 1.96 reads 1.5,
  1.3 and 0.0. 1000 at 0.78 reads 11.5, 11.3 and 12.4. 4929 at 1.93 reads 2.3, 2.5 and 3.3.
- **P2: WRONG in its mechanism.** The measured points' own mean retards move by only 0.3 to 0.4 deg across the three
  nudges, deep cells and shallow alike (`docs/handoffs/probes/p-t4-spark-points.txt`). The big moves come from two
  CLIFFS in the bake's rules, not from a read still moving:
  1. **The knock limit's cliff** (`Bake.cpp` 1149): `cell.limit = retardMean >= knockLimit ? retardMean + margin : 0`.
     With `knockLimit` 0.5 and `margin` 2.0, a point whose mean retard reads 0.6 writes 2.6 deg, and one that reads 0.4
     writes 0. At 5714 rpm and 100 kPa the point read 0.6, 0.6 and 0.3, so the cell at 1.96 reads 1.5, 1.3 and 0.0. A
     0.3 deg coin in the read becomes a 2.6 deg step in the table.
  2. **The cascade's cliff** (`Bake.cpp` 1095 to 1112): a lower step is measured only at the speeds still knocking at
     the step above. At 1786 rpm and pedal 0.25, the point read 0.3, **0.6** and 0.3. Only on 1.49 did it pass 0.5, so
     only 1.49 measured 0.15 and 0.08 there (50 points against 48). Those two new points put 3.3 deg into the cell at
     1.05 atm, where the other two read 0.0.
  The boost at these points is not hunting: the loads agree within 0.03 atm.
- **P4: RIGHT, as far as it goes.** The nudge moves each point's mean within about 0.2 deg of the others, which is a
  different draw of the same mean. The cells are near a cliff, and the draw decides which side they fall on.
- **P3, longer dwell:** running now (`--window 4 --most 32`). **P5:** the small-block follows.

**RESULTS, run 2 (02:43): the same three with the dwell four times as long** (`--window 4 --most 32`). Each bake took
104 to 111 s against about 37, with 948 to 967 s of engine time against 368 to 382.

| measure over the three nudges | default (1 s windows) | 4 s windows |
|---|---|---|
| points measured in all three | 45 (3 only in some) | 45 (3 only in some) |
| knocking points' mean-retard spread, mean | 0.20 deg | 0.14 deg |
| the same, largest | 0.40 deg | **2.10 deg** |
| points' load spread, mean and largest | 0.019, 0.080 atm | 0.029, **0.390 atm** |
| the axis's top | 2.22, 2.19, 2.25 | **2.38, 2.21, 2.28** |
| 1786 rpm at about 1.07 atm | 0.0, 3.3, 0.0 | 0.0, 0.0, 3.0 |
| 1000 rpm at about 0.8 atm | 11.5, 11.3, 12.4 | 14.6, 11.5, 13.0 |

- **P3: RIGHT that a longer dwell alone does not hold the cells. WRONG in how.** The typical read's spread falls less
  than one over the square root would have it: 0.20 to 0.14, where 0.10 was predicted. And the longest dwells find
  points that move far: one load by 0.39 atm, one retard by 2.1 deg, the axis's top by 7 %. N4 names that (22:32): a
  two-valued or hunting held point, such as the turbo four at 1700 to 1800 rpm. The cliffs flip as before. A longer
  dwell costs 2.8x per boosted build and buys nothing here.
- **P5: RIGHT.** The small-block's one knocking cell, 1000 rpm at 0.99 atm, reads 3.0, 3.1 and 3.0. It is the same read
  of a mean retard (about 1.0 deg plus the 2.0 margin), moving by 0.1. It sits far enough over 0.5 that no cliff flips
  it. Its spark bake takes 5 to 7 s.
- **The axis (N4, 02:32, and the code):** a cell's `load` is `engine.manifold` read at the point's END (`PredictPoint::fields`:
  "values at the point's end"). It is one sample, not a mean. N4 measured that the loop's MEAN stands on the target
  (120.0 kPa for 120 held 20 s; the rotary's 70.0 for 70), and that the boost breathes about it by 1.1 to 4.7 kPa (4 to 11
  on the rotary). So the axis's top, the most of the end samples, takes a peak of the breathing where it means a level.
  That explains today's +1.5 % and +2.2 %. N4's warning: a build with an ECU boost map (the four, the kei) has its target
  by speed, so its stated top is the map's most. N4's word for the supercharger: no closed form. Take the MEAN manifold
  held at the table's fastest speed, full pedal, from the bake's first step, rounded up to a 0.05 step.

**What would make the cells hold (P's reading, for C's code and N4's loop; no file):**
1. **Take the cliff out of the cell's rule.** Today a read of 0.6 writes 2.6 and one of 0.4 writes 0. Make the written
   cell continuous through the knock limit: for example, no margin at 0, rising to the full margin by about 1.5 deg of
   read. A 0.3 deg coin in the read then moves the cell by about 0.3 to 0.5 deg, not 2.6.
2. **Take the cliff out of the cascade.** Today a lower step is measured only where the step above read 0.5 or more.
   Measure it where the step above read over a lower bar (0.2), or always. Always costs about +50 % of the points on the
   turbo four (72 against 48), some 55 s against 37 at the defaults.
3. **The load a cell stands at: a mean over its counted windows, not the end sample.** N4 measured that the loop's mean
   is steady while its sample breathes. With (1) and (2) this also gives the axis a level, not a peak.
4. **A longer dwell: not bought** (run 2).
What the cells' scatter would be after (1) to (3) is a prediction: the read's own, about 0.2 deg on the turbo four and
0.1 on the NA builds. It is untested, since each needs C's code. **(2) of the lead's ask, "the loop held open at the
bake's point", is NOT tried.** It needs a hook in the predictor, and the cliffs already account for the 3 degrees.
Data: `docs/handoffs/probes/p-t4-spark/`.

## The order of pushes, ruled (the lead, 02:45; recorded 02:46)

**C takes the finding (C is the bake's author).** C's form:
- the cell rule `limit = (read + margin) × s`, where s is a smoothstep from 0 at a read of 0.25 to 1 at 1.5;
- the cascade's bar moves with it to 0.25;
- a cell's load is the mean over its windows;
- `kKnockBakeVersion` 9;
- P's nudge becomes a night case, red today.

Reads of 1.5 or more write exactly what they do today.

**The turbo window's values bake is held for both of C's bake versions: the knock rule first (not before about 09:00
UTC), then the cam stage band (`kCamBakeVersion` 10).** One values bake goes on top of both, not two.

**The order of pushes:**
1. C's mend. It is out; `main` waits on Windows and C's pinned measure.
2. This window: the 30 files on 5f447ae6, then G's `g-rebuild-row-hold` (13a) and C's small tests file.
3. The turbo window:
   - N4's files, with `n4-outlet-heat` as its condition;
   - C's two bake versions;
   - P's values bake;
   - S1's `s1-wall-carry-v3`, behind the outlet's cure;
   - HEAT's form A.

In that bake, the owner's table of moved cells reads each boosted build against the NEW scatter. P's prediction is
some 0.2 deg on the turbo four; the night case measures it.

**THE TWO-PART CUT (B) IS WITHDRAWN (the lead, 02:49).** The cut tree has another `sim` (547af1fb, not faccf7a1). It
would owe its own keys chain and keys commit, and by tonight's rule its own whole night, including X's `combo`, which
is seven to nine hours. That makes it a tree nobody ran.
- If the owner has not answered when the window is ready, the DEFAULT is **two parts WHOLE on 5f447ae6**, about 240 min
  middling against the 233 line. The line is the lead's own two thirds of the job's 350 minutes, not GitHub's limit.
  Going over by 7 minutes is recorded as an exception with its reason.
- If the owner says three: three parts whole, the same tree.
- The cut comes back only if the whole list cannot fit under the job's limit on the slowest class.
P's cut tree (0993d9b4, with K's split; release build) had been built before the withdrawal reached P. Its
`ctest --preset nightly -N` counts **296**, matching K's count (`docs/handoffs/probes/p-cut-tree-nightly-N.txt`). It is
kept for the record only.

**The window after the keys window, as HEAT gives it (03:12; H2's yes still to come; not laid by P yet):**
1. `h2-opened-parts-v2` 2f828e73;
2. `heat-switch-keeps-v2` 94c04a54, `sim` 283084f0 on 88ff5605;
3. H2's air conditioner v3, not filed;
4. H2's rotaries, not filed;
5. `heat-open-duck-v2`, its tier to run, no `sim`;
6. `heat-angle-glide`, its tier running;
7. `ie3-bank-glide` 1ef8f363, tests only.
HEAT tried them by plain `git am` with H2's drafts: all plain, `sim` d742a746 at the end, the same with HEAT's two
before H2's two. Their base is 88ff5605; this window's final tree is now 5f447ae6 (B's probe behind), so they are to be
laid again there. P lays and hashes them as their sums are filed. They move `sim`, so that window owes its own keys
chain.

## The turbo window: three notes (the lead, 03:53; recorded 03:55, nothing to run)

1. **Bake versions.**
   - `n4-predict-settled` is the only one of N4's files that sets `kKnockBakeVersion` (7 to 8).
   - C's knock rule takes 9, and C's cam band takes `kCamBakeVersion` 10 over it.
   - When it is laid, **N4 edits `n4-predict-settled`'s two version lines to C's numbers, on the order as it then
     stands.** Nobody should find them in a failed `git am`.
2. **The window's condition is met.**
   - `n4-outlet-heat` bccda863: VER-G GO by its sound. VER-F GO, baked whole: 165 builds' sound hashed, 160 the same
     to the bit. The flat-plane, the rotary and three two-turbo combination tests move. The bake moves the flat-plane's
     knock by 22 cells (0.41 deg at most) and the rotary's by 15, one of them by 7.2: the cliff C's rule is to end.
   - `n4-parts-agree` c202155e: VER-F GO.
   - VER-F's tier on them was 1103 of 1105. The two reds are G's stated lengths and `ui.build.overprint` :674 (75 frames
     for over 75), the coin that IE-X's `iex-near-on-map` ends.
   - **So `iex-near-on-map` v3 (42b1a3fa…, with VER-F) goes IN the turbo window, BEFORE N4's files**, or the tier stays
     a coin.
3. **MAY JOIN, DECIDES NOTHING YET: `g-pipe-mean` again, with N4's six lines.** It puts the valve's face on the gas's
   own law, and it mends the owner's turbo complaint.
   - X-051 is green on 27 drives.
   - It adds +3.8 to +8.3 dB at 60 to 250 Hz on five builds, with torque -4.5 % to +2.5 % against pristine.
   - It is G's first card after its row file. If it is read before C's two bake versions are in, it rides the turbo
     window, and P's ONE values bake is made with it. If not, the window goes without it.

**Row 31, LAST, behind B's probe v5 (the lead, 04:00):** `b-bake-lowered-early` 18fccce5, tests only (one case of
`tests/shell/app/BakeLoweredTest.cpp`).
- VER-S: GO. B's tier from empty was 1127 of 1127; the window's entries 21 of 21; the shell 47 of 47.
- P laid it at 04:01 over 5f447ae6: plain. **The tree is `5f8ffdb5704a76115a510dd41081f080494d8f23`**, with `sim` faccf7a1 and
  `content/builds` 8b7ab8f3. The keys stand.
- Still to come: G's `g-rebuild-row-hold` (13a) and C's small tests file.
- At the push, K's `k-host-night-split-v2` (VER3: GO) goes with the lists, as ONE step.
- IE-C names the tree when its runs end.

**THE TREES, BY BASE (P laid both; 04:02). The push's base is `main`'s 0e841ee6: ce7e9cf2 plus C's mend in
`tests/host/EngineTest.cpp`, with `sim` d872f13f and `content/builds` a346d5fa as ce7e9cf2's.**

| base | the 30 (25, 20b, 20c, the keys, B's v4 and v5) | the 31 (and `b-bake-lowered-early`) |
|---|---|---|
| ce7e9cf2 | 5f447ae619b5397d20f1903b8ca49adb54472fcf | 5f8ffdb5704a76115a510dd41081f080494d8f23 |
| **0e841ee6, the push's** | **184364cafeff390b43d1ed590409dada3d843969** | **c18bad7afc9cfa078cf274c4718d3ded837f0346** |

- Over 0e841ee6 every file goes on plain, P's keys by `git am` of `p-window-keys.patch` (41ada483). `sim` is faccf7a1 and
  `content/builds` 8b7ab8f3 in all four trees.
- **P's lay gives IE-C's hashes exactly: 184364ca and c18bad7a.**
- IE-C's day tier on 184364ca: 1171 of 1171; the keys' red is gone, with no warning.
- **The tree to be matched at the push is c18bad7a** (with 13a and C's tests file still to come).

**13a FILED (G, via IE-C 04:05): `g-rebuild-row-hold` 7e563dd4**, behind `g-stated-lengths-v4` and before `c-lobe-mean-v2`.
P laid it at 04:06 over 0e841ee6. Everything behind it goes on plain: **the 31 without B's last file give 90a4662e; the 32
give `9870ef29a877f240cc3f380d86ef2d31069f663a`**, IE-C's to the hash. `sim` is faccf7a1 and `content/builds` 8b7ab8f3,
so the keys stand. VER-S's word on it is still to come, so c18bad7a stays the read tree until then. C's small tests file
is still to come.

**13a: VER-S GO (through the lead, 04:20; VER-S's page 850b351d).** The window's read files are now 32, **tree
`9870ef29a877f240cc3f380d86ef2d31069f663a` over 0e841ee6** (P's and IE-C's to the hash). K's split v2 goes with the lists
as one step.
- Still to come: C's small tests file and X's `combo`.
- IE-C's runs on the 30 over `main`'s head are all green: 1171 of 1171, the window tests 31 of 31, asan 508 of 508, both
  looks clean.

**FOR THE TURBO WINDOW (VER-S's condition, recorded 04:21):**
- G's `g-wall-design-check`, a field check of each used pipe's shelves against what its own gas gives, STANDS BEFORE
  `s1-wall-carry` LANDS.
- `s1-wall-carry` comes as a **v4**: S1 re-makes it with `sim/` the same to the byte, and the bypass row taken back to
  its one plain reading, as G's comment says it must be when the wall lands.
- VER-S's note for the order: G's case seeds by `noise.rs` alone. Under HEAT's form A it needs `line` beside it, and
  HEAT re-lays.
- (HEAT, 04:25) Row 5 of the window after: `heat-open-duck-v2` 60d38334. It is tree 0273d02b over 88ff5605 + 2f828e73 +
  94c04a54, with no `sim/` (it stays 283084f0). Its tier was 1157 passed, 2 failed, 0 skipped of 1159; P has asked which
  two. The glide's sum follows, and it changes `sim`. (Recorded 04:26.)
- (HEAT, 04:26) The duck's two reds are the stale keys' pair and nothing else: `host.sim.bakes` (its five
  `knockLimitCurrent` cases) and `ui.build`. **`heat-switch-keeps-v2` (row 2) does not land without `heat-angle-glide`
  (row 6)** (the lead, 04:25): VER3's two LOWs on it are mended there. HEAT lays its three again over 0e841ee6 (read tree
  9870ef29) when the glide is filed.

## The turbo window: IE-C's first lay by trial (the lead, 04:39; P, 04:40)

IE-C laid the turbo window's files by trial over the next window's 32 (tree 9870ef29): 28 files, 26 plain, 2 not. The
trial's tree is 2b3f25cf, `sim` 239b5457, `content/builds` 4f1525db.
- **The two that do not lie plain, each to be re-filed by its owner over 9870ef29:**
  - B's `b-garage-unsettled` clashes with B's own wheel probe in `tests/shell/CMakeLists.txt`. B files a v4 with that
    list's lines alone changed.
  - HEAT's `heat-same-engine-v3` clashes with `s1-high-band-day` at `GeometryInPlaceTest.cpp:596`. HEAT re-lays, and
    says whether a kept player's reset takes `line` back.

**THE TWO BAKE COUNTERS, each with who sets what (so nobody lays a number twice):**

| counter | in the next window | on the turbo window's lay | who sets it |
|---|---|---|---|
| `kKnockBakeVersion` | 7 | 8, set by `n4-predict-settled` (N4) | then **9 by C's knock rule** (the cliffs) |
| `kCamBakeVersion` | 5 | 9, set by `n4-predict-settled` (N4; "C's band by lobe takes 10", `n4.md` section 50) | then **10 by C's cam stage band** |

So each of C's numbers is the next on its own counter: knock 9 over N4's 8, cam 10 over N4's 9. Whoever lays C's files
checks the counter at the lay. (This corrects P's note of 03:55, which had N4 edit its lines to C's numbers: N4's lines
stand as filed.)

**The two files that were not in the lead's list: BOTH ARE RULED IN AND READ. The lead's list was short:**
- `n4-three-breaks` 412c2335: tests only, one commit over the window's 17 (`GateTest.cpp`, `ScrollTest.cpp`). VER-F:
  GO (`ver-f.md` section 92). It lies plain at the trial's end.
- `n4-inlet-pulse` b975b915: `sim/boost/machine.fm` alone. It adds `boost.mach.outPulse`, the inlet's pulsing alone,
  with the sums as they were (sound and telemetry equal byte for byte, N4). RULED IN (the lead, 31 Dec 12:34,
  `n4.md`:1842), beneath L's `l-one-intake-voice` v2, which plays it at the intake's mouth. VER-F: GO (section 89). It
  lies plain at the trial's end.
- **It touches what N1's sign flip feeds.** `outPulse = snd.inLp2`, and `inLp2` is the inlet duct's filtered flow rate
  computed at `sim/boost/sound.fm`:182 to 184. So **N1's two lines are laid AFTER `n4-inlet-pulse`**, and N1 says
  whether its flip is to turn `outPulse` (and so L's intake voice) too, or only `inlet`. N1 is told.
- **N1 (04:42): the sign flip is NOT in the turbo window.** There is no file, and the owner has not said yes: it leaves
  the reference's sound, so it is theirs to decide. The lead wrote to N1 at 04:09: "a file for the window after the
  turbo's at the soonest". P's words above ("laid AFTER") give its place for whenever it comes, not a window.
  - The flip turns BOTH `inlet` and `outPulse`, and so L's intake voice. That is meant: it is at the source,
    `sound.fm:182`, with `(q - qPrev)` becoming `(qPrev - q)`.
  - Its second line is `airbox.fm:128`. The two lines go together, never one alone.
  - There is no clash with `n4-inlet-pulse`, which touches `machine.fm` only.
  - If the owner says yes, N1 files both lines as one patch over `n4-inlet-pulse`. It makes the baked tables stale by
    their stamp, so it goes before a bake.

### WAITS FOR THE OWNER (not in the turbo window, nor in any window)

- **N1's inlet sign flip** (`sim/boost/sound.fm:182` with `airbox.fm:128`, always together; no file yet).
  - It leaves the reference's sound, and the owner has not answered (nothing from them since 31 Dec 17:58 UTC).
  - **Its order, for the day it comes (the lead, 04:41):** after `n4-inlet-pulse`, BEFORE L's `l-one-intake-voice`.
  - L's intake voice is itself HELD until the turbo window's physics has landed.
  - P's line "N1's two lines are laid AFTER `n4-inlet-pulse`" in the turbo-window section above gives this order only.
    It puts nothing in that window. P never asked N1 to file the flip for the turbo window; N1 has filed nothing, and is
    told the same.

**Row 33, C's small tests file (`c-drop-backstop`, m2): REQUIRED, and the window waits for it (the lead, 04:42).**
- **Why:** C's night durations found a red of its own, by ORDER, in `host.sim.nightly`: once in four runs four abreast,
  `EngineTest.cpp:3974`, a count of compiles 0 for 1.
  - Catch2 orders the cases at random, and three cases let an Economy compile go on running.
  - A case that counts compiles straight after one of them finds that compile in the register and starts none.
  - The same hazard stands at `:3406` (the day's `host.sim.bakes`), `:3509`, `:3750` and `:3773`. It is tests only, and it
    is on `main` today.
- **The mend:** `FullRateProgram::finishAll()` before each count and at the saturation report's start. It rides the small
  file, with the backstop at 1.0 s and the printed compile's end.
  - C shows the red by a chosen order and a planted break, then 50 runs and its tier. VER3 reads.
  - IE-C lays it last, as the 33rd file, and runs `tee-host-tests`' entries and the night entry five times with five
    written seeds.
- It has no `sim` and no `content`, so the keys stand.

### KNOWN ON `main` (named 1 Jan 04:42)

- **A red at `EngineTest.cpp:3406`, `:3509`, `:3750`, `:3773` or `:3974` with a count of compiles off by one is this
  hazard.** It was named 1 Jan 04:42 and has not been run again. The window mends it, with C's row 33.

**The turbo window's order, three lines (the lead, 04:46, from IE-C's trial lay, now 31 files, tree 2f130ae5, `sim`
ddd36321, building again):**
1. **A dependency nobody had written.** S1's wall (`s1-wall-carry`, v3 today, v4 coming) calls `test::keptPlayer()`,
   which only `s1-one-player-v2` brings.
   - **`s1-one-player-v2` 7baec63e (VER-E: GO) is in the turbo window, BEFORE the wall.**
   - N1's `n1-one-bench` 9aa5e7fb rides straight before it. It is tests only (two benches on one player, ended by
     braces), and VER-E reads it. S1's hunk in `EngineTest.cpp` lies clean over it.
2. **HEAT's form A is re-laid over 9870ef29 as a v4** (its sum follows).
   - It answers IE-C's question with a case: a kept player's reset takes `line` back, so no seed leaks.
   - It carries `line` for two of N1's new writes in `RadiateTest.cpp`, which its own lint rule caught.
   - S1's wall v4 writes its one seed (`WallRemakeTest.cpp:77`) through the same helper, so it is clean before or after
     form A.
3. **For the window AFTER** (with the duck and the glide): HEAT's `heat-duck-click`, tests and words, over the glide.
   C's read of the duck's v2 found that the pick case's window began two samples late, so a fall made a step was not
   heard. It is mended: the step reads red at up to 13.6 of an idle, and the duck as it is reads 0.59 at most.

**The window after the keys window, laid by P over 9870ef29 (05:11), HEAT's figures to the hash:**

| # | file | sum | lies | `sim` after |
|---|---|---|---|---|
| 1 | `h2-opened-parts-v2` | 2f828e73 | plain | 15af241d |
| 2 | `heat-switch-keeps-v2` (only with 6) | 94c04a54 | plain | 283084f0 |
| 5 | `heat-open-duck-v2` | 60d38334 | plain, no `sim` | 283084f0 |
| 6 | `heat-angle-glide` | e0ea07d6 | plain | **b4435b58** |

The tree is ae4afb1f. It is laid without H2's air conditioner and rotaries (rows 3 and 4; new sums not yet in).
`heat-duck-click` (tests and words) follows behind 6. `ie3-bank-glide` 1ef8f363 (row 7) is not yet laid. That window
moves `sim`, so it owes its own keys chain on its final `sim`.

## VER-F's second hand on the cliffs, and the unblown read (the lead, 05:14). PREDICTION, pushed before any run (05:15:20 UTC)

VER-F nudged the gas-speed factor of the wall heat (`sim/core/wallheat.fm` :100 and :136, by 1 and 2 parts in 100,000)
on five builds, five bakes each, spark stage alone, cam held. VER-F confirms the cliffs (with C's ramp the moves fall
under 0.7), but finds that they are not the whole:
- **(a) The read itself moves on unblown engines, with no cliff near.** The 3.5 V6 at 3314 rpm and a quarter pedal reads
  5.1, 3.1, 1.8, 1.8 and 2.2 deg. The V12 at 4257, full, reads 2.5, 1.5, 0.8, 3.1 and 2.4.
- **(b) A tie in the loads:** two of the rotary's steps at 4829 rpm at 1.45 atm.
- **(c) The same point reads 0.1 or 7.1 by which speeds ran before it:** 2 such in 705 points.

**P's check, asked:** the same two points under P's nudge (`duct.fm:379`, 1.49, 1.50 and 1.51, one binary, spark stage
alone on the shipped builds): each point's own mean retard, three bakes, and the retard's trace over one dwell.

**P's PREDICTION:**
- My nudge moves both points' mean retard by **more than 1 deg** across the three: a different draw of the same
  chaotic run, just as VER-F's does. So the read's own scatter is a **third cause**, general to unblown builds at some
  points, and C's file must cure it too.
- My turbo four's 0.2 typical was the typical point. VER-F's two are the bad tail.
- The trace will show the mean taken over two 1 s windows holding only a few of the control's sawtooth periods. At
  3314 rpm and a quarter pedal the knocks are few, so the windows' counts are small and the mean jumps by a whole step.

**RESULTS (05:20): VER-F's two unblown points under P's nudge.** The shipped builds, spark stage alone, one binary; three
bakes each (1.50, 1.49, 1.51). Each entry is the POINT's own mean retard, in deg.

| point | 1.50 | 1.49 | 1.51 | spread | VER-F's five (wall-heat nudge) |
|---|---|---|---|---|---|
| `v6-35-na` 3314 rpm, pedal 0.25 | 5.1 | 4.9 | 5.1 | **0.2** | 5.1, 3.1, 1.8, 1.8, 2.2 |
| `v6-35-na` 3314, pedal 1.00 | 3.2 | 3.0 | 3.8 | 0.8 | |
| `v12-65` 4257 rpm, pedal 1.00 | 2.5 | 2.9 | 1.5 | **1.4** | 2.5, 1.5, 0.8, 3.1, 2.4 |
| `v12-65` 4257, pedal 0.50 | 5.2 | 4.6 | 3.2 | 2.0 | |
| `v12-65` 4257, pedal 0.15 | 1.6 | 1.8 | 3.7 | 2.1 | |

- **The prediction was HALF RIGHT.**
  - **The V12: RIGHT.** My nudge moves its point reads by 1.4 to 2.1 deg with no cliff near, so the read's own scatter
    is a THIRD CAUSE beside the two cliffs, and C's file must cure it too.
  - **The V6 at a quarter pedal: WRONG.** My nudge moves it by only 0.2 deg, where VER-F's moves it by 3.3. The bases
    agree (5.1 on both sides).
- So **VER-F's nudge reaches something mine does not: the cylinder's heat.** On that point the wall-heat factor moves
  the knock itself, not only the draw. It reads as a trend over VER-F's five (5.1, then 3.1, then 1.8), not a coin. That is
  a sensitivity of the read to the wall heat, worth VER-F's and HEAT's look: is a part in 100,000 of the wall's gas-speed
  factor meant to move a quarter-pedal knock by 3 deg?
- **The trace over the dwell was NOT obtained.** `tee-dyno --predict --history` prints only the cycles' torque, and with
  the build's table off it did not reach the bake's knock-limited state at that point. The retard's sawtooth over the two
  windows needs a hook in the predictor, which P has not written. Whether the mean is taken over whole periods of the
  control's sawtooth, and how many, is NOT answered here.
- In passing: at 4257 rpm full pedal, with the table off, 1.51 gave the same cycles to the digit as 1.50. A nudge does not
  always reach a given run.
- **For the turbo window (the lead, 05:14):** the values bake waits for **"the table holds under a meaningless nudge on
  blown AND unblown builds"**, not for a date.
Data: `docs/handoffs/probes/p-unblown-nudge/`.

**S1's reading (05:24, `s1-knock-read.md`), and P's second hand on it from the bakes' own print, with no hook (05:25).**
S1 finds that at VER-F's two points the engine does NOT knock in the dwell: 0 knocks are counted. The read is the
retard left by the point run before on the same instance (1000 rpm), falling at 2 deg/s. Set to 0 as the point
begins, both read 0.000.

**P's check:** the bake prints each point's "tooth" (`retardTooth` = the most retard less the mean). For a retard that
only FALLS at 2 deg/s over the two 1 s windows, the tooth is exactly 2.0. Real knocking gives a sawtooth with a small
tooth.

| bake (P's six runs of the night) | points with retard 0.5 or more | of them, tooth 1.8 or more (a pure fall, no knock) |
|---|---|---|
| `v6-35-na`, 1.50 / 1.49 / 1.51 | 17 / 18 / 17 | **7 / 7 / 7** |
| `v12-65`, 1.50 / 1.49 / 1.51 | 20 / 20 / 20 | **8 / 10 / 8** |
| `turbo-four-20-gdi`, three, and three at 4x dwell | 37 to 40 | **0** |
| `small-block-57-carb`, three | 3 | **0** |

VER-F's two points are among them: the V6 at 3314 and a quarter pedal (tooth 2.0), and the V12 at 4257, full, 0.50 and
0.15 (tooth 1.9).

**So S1 is right, and P CORRECTS his 05:21 line.** What P called "the read's own scatter, a third cause" on the V12 is
**retard carried over from the point before**. The nudge moves how long that point held, and so how much retard is
left. It is not knock, and not the draw of a knocking read.
- On the turbo four and the small-block, every read is real knock (teeth of 0.4 to 0.8). There the two cliffs and the
  draw stand as found.
- **The third cause is a carried state of the predictor's instance. Its cure is the point's retard at 0 as it begins
  (S1's 0.000), C's to put in the bake or the predictor.** C's file then cures the cliffs, and this beside them.
- **A finder for anyone, without a hook:** in any bake's print, a cell whose tooth is 2.0 (1.8 or more) with its mean
  over 0.5 is carried retard, not knock.
- VER-F's (c) (the same point reading 0.1 or 7.1 by which speeds ran before it) is, by this, the same cause.
Data: `docs/handoffs/probes/p-unblown-nudge/tooth.txt`.

**The window after the keys window: H2's two FILED (H2, 05:27), and the whole list laid by P over 9870ef29 (05:27):**

| # | file | sum | lies | `sim` after |
|---|---|---|---|---|
| 1 | `h2-opened-parts-v2` | 2f828e73 | plain | 15af241d |
| 2 | `heat-switch-keeps-v2` (only with 6) | 94c04a54 | plain | 283084f0 |
| 3 | `h2-air-conditioner-v3` (replaces df753b30; only with 4) | 486bb492 | plain | 67510b5a |
| 4 | `h2-rotary-idle` | 13979ab4 | plain | **60f4ffdd**, H2's figure |
| 5 | `heat-open-duck-v2` | 60d38334 | plain, no `sim` | 60f4ffdd |
| 6 | `heat-angle-glide` | e0ea07d6 | plain | 4d6d8533 |
| 7 | `ie3-bank-glide` | 1ef8f363 | plain, tests only | **4d6d8533** |

- Every file goes on plain. The tree is 7fa9bcd8, with `tests` c881be01 and `ui` 61ee4920.
- `heat-duck-click` follows behind 6 when filed.
- H2's 3 and 4 move the `sim` key (`host.sim.bakes` is red until a bake). They wait for N1's shared port and the
  lead's word. So this window owes its own keys chain on its final `sim` (4d6d8533 as it stands), and stage 1 must
  show keys only or name the cells. The rotary idle law is the first place to look at the rotaries' cells (N1, 22:56).
- Night: the full forms' entry takes 1005 s of its 1800 TIMEOUT with HEAT's file in (H2 told the lead and HEAT).

## THE WINDOWS' ORDER, stated (the lead, 05:28; P, 05:30)

- **(A) The keys window:** the 32 and C's required small file, on tree 9870ef29 plus it. It is pushed when C's file is
  read and run.
- **(B) H2's and HEAT's window:** the seven laid above, then `heat-angle-glide` v2 (coming: IE-3 found a pick of "V6 15
  degrees" never silenced), `heat-duck-click`, and at its end a tests-only file of HEAT's that makes `flip` a night
  entry of its own (H2 found the core's full-forms entry went from 259 s to 1005 s).
- **(C) The turbo window:** N4's files, the wall, form A, C's bake versions and P's ONE values bake. It waits on C's knock
  rule, which has grown tonight with the carried retard. So it is not today.
- **THEREFORE (B) LANDS BEFORE (C).** IE-C's trial of (C) is laid again over (B)'s tree.
- Had P had the order otherwise? P's list at 02:46 named only (A) then (C), because it was written before (B) had its
  files, and P's page called (B) "the window after the keys window" without placing it against (C). (B) before (C) is
  what P's lays have assumed since 05:11: every lay of (B) is over 9870ef29, (A)'s tree. Nothing of P's stands on another
  order.

**(2) Three tests-only files at (B)'s head, laid by trial over 9870ef29 (05:30):**

| # | file | sum | readers | lies | `sim` |
|---|---|---|---|---|---|
| B0a | `n1-one-bench` | 9aa5e7fb | VER-E: GO | plain | faccf7a1 |
| B0b | `n1-bench-guard` | **251072d5, filed** | P finds NO reader's word on any page | plain | faccf7a1 |
| B0c | `s1-one-player-v2` | 7baec63e | VER-E: GO | plain | faccf7a1 |

All seven go on plain behind them, with `sim` **4d6d8533** at the end, unmoved. The tree with the three is
**`ade9bfdf9fe6970618e770b500745a82672b5a1e`**. `n1-bench-guard` needs a reader.

**(3) "It waits for N1's shared port": what that is today.** The file is **`n1-shared-port-4`** (2f02c89f, filed 31 Dec
21:05). `-3` (172216f1) is superseded and its file removed. Its count case is `n1-shared-port-idle-count` (2f96c9e1,
tests only).
- **Read:** G GO (21:07) and VER-S GO (21:32) on 2f02c89f.
- **Its place, ruled (the lead, 22:11):** AFTER H2's rotary file (with the air conditioner's), then the count case,
  "with P's bake; the owner's table before anything lands". So it does not come before the rotaries' idle; it comes
  after it. It rides in (B) behind row 4, since its count case is red without H2's law.
- **Still owed** (`n1-runner-tally.md` 13.2, "Left"): the whole tier with both files, H2's new night entry, and the two
  rotary cars on `-4` under the new law. N1 runs them once H2's file is filed, which it now is (13979ab4). So N1 has
  work to do, and it needs no setting.
- **Laid by P over (B) through row 4:** both go on plain (`sim` 1323653f). The duck, the glide and the bank-glide go on
  plain behind them: `sim` **05fee6d0**, tree 10c630b5 (without the three head files).
- By N1's measure at held points (13.3), `-4` owes the bake its keys alone.

**(4) Stage 1 on (B) as a trial:** the chain on tree 7fa9bcd8 (`sim` 4d6d8533, without `-4`) started at 05:29. Keys only
are expected, and the rotaries' cells under H2's idle law are where to look. The real chain runs on (B)'s final tree,
which will have `-4` and the glide's v2.

**STAGE 1 TRIAL ON (B): KEYS ONLY (P, chain on tree 7fa9bcd8, `sim` 4d6d8533, 05:29 to 05:59; recorded 05:59).**
- Both idle gates passed, 31 of 31 warm and cold. cams.py: rc 0, no kept formula, 981 s.
- bake-maps.json: sha256 4a0b8db8.
- 58 files move against (A)'s keys (`content/builds` 8b7ab8f3), and **every difference is a key field**:
  `knockLimitKey` 57, `camInKey` 29, `stillKnocking.key` 9, and bake-maps' keys. **No cell and no axis moves, the
  rotaries' included**, under H2's idle law and the air conditioner.
- Without `n1-shared-port-4` (N1's held points say it owes the keys alone) and without the glide's v2. The real chain
  runs on (B)'s final tree.
- **B0b, `n1-bench-guard` 251072d5 (N1, 05:53):**
  - N1's runs are done: 149 of 149 under it alone, day and night, on `main`. With `s1-one-player-v2` over it, 112 of 112
    by day and 24 of 24 by night (less `RadiateTest.cpp`, which does not apply on `main`).
  - N1's "not to be laid yet" note in its commit is lifted for N1's part. **VER-E has it to read.**
  - Its place: after `n1-one-bench`, before `s1-one-player-v2`, as laid above.
- **`n1-shared-port-idle-count` v2 is likely.** Only its tag changes ([rotaries] added), so that its 174 s run in H2's
  rotary entry, not in "the full forms" (1005 s of 1800). The row stays as it is until N1 sends a sum. N1's runs over H2's
  files are going; `sim` 1323653f matches N1's.
- **L's `l-firing-trim` (L, 05:52):** L laid P's recipe from 0e841ee6 and matched both hashes (9870ef29, and 60f4ffdd
  after the duck). L's commit there gives `sim` 120e7a83, and the glide and bank-glide go on plain over it to `sim`
  bcbc365e. Not filed yet.

## State at 06:42 (the lead), each laid or checked by P where a file is in (06:44)

**(A) THE KEYS WINDOW: THE 33.** C's `c-compiles-joined` 07561abc (tests only, +16/-3) is filed. P laid the 33 over
0e841ee6: **tree `6819a64b827997e505ed627c3947e318b6eeb474`**, `sim` faccf7a1. That is K's and IE-C's to the hash,
three hands now. K's lists are filed on it:
- two parts whole: `k-night-lists-window` ab2e5737, tree b77ed649;
- three parts: `k-soak-three-parts-v9` 6ff09e48, tree a19ff3ee.
IE-C's two sets of seeds, four abreast, are due about 07:50. VER3 reads. Then the lead's word.

**(B) H2's and HEAT's window, as it stands:**
- `n1-bench-guard`: VER-E GO.
- `n1-shared-port-idle-count-v2` 21912ff4 replaces 2f96c9e1. It is tests only, the tag [rotaries] added. N1's day tier:
  1153 of 1154 (the keys). `-4` waits for the owner's word on its table before any push.
- P laid (B) over the 33 with `-4` and the count v2 behind `h2-rotary-idle`: all plain, `sim` 1323653f after the count,
  05fee6d0 at the end (glide v1), tree 7acff585. It is without L's trim and the glide v2, neither of them filed in its
  final form yet.
- HEAT's glide v2 carries `heat-duck-click` and the flip entry (TIMEOUT 3000) in one file, and moves `sim/` against v1 by
  one mend, so (B)'s end `sim` will change.
- L's `l-firing-trim` goes after `heat-open-duck-v2` and before the glide.
- IE-C's trial day tier on ade9bfdf: 1176 of 1177 (the keys).
- **`h2-size-alone` (H2, NOT filed; ruled INTO (B) on terms; it does not hold (B)):** the opened four-rotor's idle valve
  (0.32 for 0.15; `h2-rotary-idle` as filed leaves a four-rotor opened over a running engine stopping 65 of 288) and
  the size card. Its place goes by what lies plain:
  - right after `h2-rotary-idle` if the glide v2, L's trim and `ie3-bank-glide` lie plain over it (the meeting is one
    line of `ecu.fm` and `engine.fm`'s `stepIs`);
  - else AFTER them, with H2 laying again.
  When it is filed, P lays it both ways by git and says which holds.

**(C) THE TURBO WINDOW, the exhaust's files in this order, then the rest (all of them move values: ONE bake, P's):**
1. G's converter field: a spec field, null to the bit.
2. N4's WHOLE exhaust for the four: 62 / 62, the downpipe some 34 kPa by that field, the gate 22.3 as it is.
   `GateTest.cpp:81` is restated by a measured trace, to under 1.7 up to 5000 and under 1.8 at 6500 (the lead's yes).
3. G's `g-pipe-mean` v2: a DRAFT on the branch (fb28c71d). D asked for the lent line. VER-F, VER-G, X and N4 are
   reading.
4. N4's small file for the rotary's changeover: the wait 0.2 s for 1 s.
5. C's knock version 9, about 13:00 UTC, over the 33 with `n4-predict-settled` beneath. Its agreed scope:
   - B for every curve, D behind an option;
   - the ramp and the bar;
   - the mean load;
   - the slope at a row's top.
6. `b-garage-unsettled-v4`: VER-F GO; lies plain.

**CARDS with owners:**
- the ECU's boost target falling with deep retard (H2, after the bake);
- the gates' sizes and the other builds' converters against their real cars (N4 and G, fed by N3);
- the worst cylinder or the mean in `knockRetard()` (C, measured first).

**CORRECTION TO (B), a promise to the owner (N1 through the lead, 06:43):** `n1-shared-port-4` (2f02c89f) AND ITS COUNT
STAY OUT OF ANY PUSH UNTIL THE OWNER'S WORD in N1's session. N1 is giving the owner the table now: full-load torque the
same as today to the digit on both rotary cars, and the three- and four-rotor, which stop at idle today, live. **So (B)
is laid BOTH WAYS, and (B) does not wait for that answer.** Both over the 33 with the three head files, laid by P at
06:45:

| (B) | `sim` at the end | tree |
|---|---|---|
| **WITHOUT the shared port** (the default while the owner is silent) | **4d6d8533** | aadd4d52 |
| WITH `-4` and the count v2 behind row 4, for the day they say yes | 05fee6d0 (1323653f after the count) | 7acff585 |

Both end hashes move again when the glide v2 and L's trim are filed.
- The count's new sum: `n1-shared-port-idle-count-v2` 21912ff4 in place of 2f96c9e1. It adds the tag alone, so that its
  135 s run in H2's rotary entry. VER-S gives it one look.
- N1's owed runs over H2's filed pair are done and green:
  - idle, 120 rows on five rotaries: 0 stops, with `-4` and without;
  - the key let go after the catch: 0 of 288;
  - H2's night case green;
  - the day tier with both files: 1153 of 1154 (the keys).
- For (C): D has lent G's two lines in `engine.fm` on one condition: the valve laws are asked again at the end of
  `configure()`, since the draft's sound hung on the host's block size from the first call. G's draft moves to that form
  before it is filed.

**For C's knock version 9 (C asked at 06:58; P answered at 06:55):**
- The files of (C) that touch `host/src/Predict.cpp`, `Bake.cpp`, `Dyno.cpp` or the rig, found by grepping every
  candidate's diff: **`n4-predict-settled`** 40c09cd3 (Bake.h, Predict.h, Predict.cpp) and **`heat-predict-start`**
  9ca729a7 (Predict.h, Predict.cpp). No other file of (C) touches them.
- (B) touches none of them either. Its `host/` files are the duck v2's and the glide's: Build, SimHost, Telemetry.
- Laid over the 33 in this order, all plain, `sim` a72c92b5: `n4-predict-settled`, `heat-same-engine-v4` (a503baca),
  `heat-predict-start`, `heat-one-road-v3`.
- **P's recommendation to the lead:** C lays its file over `n4-predict-settled` AND HEAT's form A group, since form A
  moves baked cells and must sit under the one values bake anyway, so that C lays it once. C's base is then (B)'s tree
  plus these. The lead rules.

**RULED (the lead, 06:55): FORM A SITS UNDER C's v9.** This CORRECTS the 02:45 list, which put form A after the values
bake: form A moves baked cells, so it lies under the ONE bake.
- **The order in (C) for everything that touches `Predict`, `Bake`, `Dyno` or the rig:**
  1. `n4-predict-settled` 40c09cd3;
  2. `heat-same-engine-v4` a503baca (filed 06:53; VER-S reads the re-lay);
  3. `heat-predict-start` 9ca729a7;
  4. C's knock version 9;
  5. then the cam band (cam 10), in the same bake.
- `heat-one-road` (a v4 to come; it meets the duck in `SimHost.cpp`) touches none of C's files, and takes its place by
  what lies plain.
- **C's base, two things kept apart:**
  - **to write and measure on:** the 33 + `n4-predict-settled` + form A v4 + `heat-predict-start`, which P laid all plain
    at 06:56: **tree 3e3fbd0c, `sim` a72c92b5.** C does not wait for (B)'s final form.
  - **to be filed:** C's patch is shown by git to lie plain over (B)'s final tree plus those three (P or IE-C lays it),
    and its night case is run once there before the bake. So C lays once.

**CORRECTION (P, 06:59; C found it): C's write base is tree `d69d7285`, NOT 3e3fbd0c.** P's 3e3fbd0c had
`heat-one-road-v3` on top: it was left from P's first trial lay, which had four files. P read the worktree's head without
reading its log. P's trees after each file over the 33 (6819a64b), the same as C's to the hash:

| after | tree | `sim` |
|---|---|---|
| `n4-predict-settled` 40c09cd3 | 929877c8 | faccf7a1 |
| `heat-same-engine-v4` a503baca | f6d8da09 | a72c92b5 |
| `heat-predict-start` 9ca729a7 | **d69d7285** | a72c92b5 |
| (and `heat-one-road-v3` 7912f03d, not in C's base) | 3e3fbd0c | a72c92b5 |

The `sim` is a72c92b5 on both, so C's measure stands.

**L's `l-firing-trim` FILED (L, 07:19): ea37104c, patch-id 0dd1598d.** It touches `sim/listen/listen.fm`, a new
`tests/sim/listen/FiringTrimTest.cpp` and that directory's `CMakeLists.txt`. Its place is after `heat-open-duck-v2` and
before the glide. P laid (B) both ways over the 33 with the head three (07:20), with the glide still at v1. All plain:

| (B) | after the duck | after L's trim | at the end | tree |
|---|---|---|---|---|
| WITHOUT the shared port (default) | 60f4ffdd | **a094be2c** (L's figure) | **3bf29774** (L's figure) | bf34c8cf |
| WITH `-4` and the count v2 | 1323653f | 678f140e | b04f83c2 | 5c393d59 |

L's trim lies plain over the shared port too; neither touches `listen.fm`. The ends move again with the glide v2.

## The last hour's verdicts and files (the lead, 07:41; recorded 07:42)

**(A):**
- `c-compiles-joined`: VER3 GO WITH 1 LOW (section 15).
- K's two lists: VER3 GO on both (section 16).
- IE-C's seeds are due about 07:50. Then the lead's word.

**(B):**
- `n1-bench-guard`: VER-E GO.
- `l-firing-trim` ea37104c: filed, and VER-G reads. The gain's bound is ruled to be its condition (c). Four drags over
  on the sound itself are a card, "the firing's glide".
- The glide's v2 is in its tier. It answers IE-3's, VER3's two and VER-G's quick hand, each by name. It carries:
  - `heat-duck-click`;
  - the flip entry, at TIMEOUT 3000;
  - a case D asks for: `boost.model` turned on in a running truck-15l-six, in calls of 64 and 4096, the same to the bit.
- `h2-size-alone` is in its tier; its place goes by what lies plain.
- K's four shards for `listen.sim` go at the end of (B)'s tests files (L: LENT; VER-E reads).
- `n1-shared-port-4` and its count v2 stay OUT until the owner's word.

**(C), new or changed:**
- `heat-same-engine-v4` a503baca: VER-S GO.
- `g-wall-design-check`: VER-S GO WITH two mends (a missing tag; a wall made for another BORE passes). G refiles.
- G's `g-pipe-mean` v2 is made, NOT filed. It is laid over (B), with:
  - D's THREE calls: `valveLaws()` at the end of `readSpec()`, `configure()` and `remodel()`;
  - VER-F's flap line;
  - three more mends from G's own list.
  **N4 FOUND A HARM on it:** the surge's edge goes up on the hot vee (2540 to 2840 rpm) and the flat-plane (2850 to
  2910). The sizes are the owner's: both go back to the owner with tables AFTER the edge is read on v2.
- G's `g-converter-stated` (`spec.exhaust.convDrop[side]`): the page is pushed, the code to come. N4's whole exhaust for
  the four waits on it.
- N4's THREE, filed, VER-F GO on each:
  - `n4-rotary-join` 27165a82: the rotary's pull meets VER-F's bar only WITH C's rule as well, so it takes both files;
  - `n4-diesel-110-kw-v3` 48ff01bb, in v2's place;
  - `n4-low-cases` 34e6b0f1.
- A one-seed file of HEAT's is to come under the bake: an engine edited as it runs and the same build opened are to be
  the same cylinders.
- C's knock version 9 is due about 13:00, over P's tree d69d7285.

**Cards:**
- the boost's target by speed (N4), and its cut with retard (H2);
- the 15 grouped day entries over their 90 s line (K);
- the firing's glide (HEAT, VER-G).

**(B) row 6: `heat-angle-glide-v2` FILED (HEAT, 08:24): 35c418d3, in place of e0ea07d6 (do not land).** HEAT's tier was
1178 passed, 2 failed, 0 skipped of 1180. P laid it at 08:26:
- over 9870ef29 and the five before it in HEAT's order (without L's trim): tree **92ee896f**, HEAT's to the hash.
- (B) in full over the 33 with the head three, all plain:

| (B) | after L's trim | after the glide v2 | at the end (with `ie3-bank-glide`) | tree |
|---|---|---|---|---|
| WITHOUT the shared port (default) | a094be2c | **fae2e32f** | **fae2e32f** | 2ed57d4d |
| WITH `-4` and the count v2 | 678f140e | 3612db4a | 3612db4a | 0d515c66 |

The glide v2 lies plain over L's trim, though HEAT measured it without the trim beneath, so its tier has not run over
the trim. HEAT's small duck file follows right behind it when its tier is in. Still to come: that file, `h2-size-alone`
and K's listen shards.
- (HEAT, 08:27) The glide v2 over L's trim is left to the window's tier. **If red there, HEAT's to answer:** "[drag]" and
  "[flip]" in `tee-tests-core`, and "[open]" in `tee-host-tests`. Their sound bounds were measured without the trim. The
  lines go to HEAT, who reads them and loosens nothing.

**A card for (C) or after: the cam at light pedal near idle (S1, 09:05, `s1-knock-no-retard.md` dd2a30381).**
- The V12's quarter-pedal knock at 1000 rpm is the baked CAM, not the spark. At light pedal and low speed the manifold
  stands near ambient, so the cam map, whose load axis is the manifold, gives the full pedal's advance.
- No table on that axis can tell the two pedals apart (`Bake.h`: part load takes the full-load row from 0.95 of the
  air's pressure up). So:
  - **(a) S1's trial**, one line in `Ecu1`: the cams read at a load of no more than 0.6 + 1.2 × pedal. At 0.15 pedal,
    1000 rpm, it gives +41 % on the turbo four, +62 on the V12 and +69 on the mild six. Nothing moves by over 1 % at
    pedal 0.35 and up. **It costs the high-rev six up to 8 %.** Not yet run: the idle, a launch, a fall to idle, the
    tier, the sound.
  - **(b) A table that carries the pedal:** a pedal or throttle axis on the cam map, or a light-pedal row baked at its
    own pedal. Each build bakes its own answer, so the high-rev six keeps its advance. It needs a new shape, a bake
    version and a values bake.
- **P's view:** (a) is the honest first step, with the six's cost named. (b) is the right end, and it belongs with C's
  cam band (cam 10), which touches the cam map's rows already. The lead rules.

**RULED (the lead, 09:06): the cam at a light pedal. (a) NOW, (b) AS A CARD.**
- **(a) S1's cam bound in `ecu1.fm` is a file of S1's for window (C), under the one values bake and BENEATH C's knock
  version 9.** The knock tables are being measured on an engine that has this fault, so the smallest true mend goes
  under them. Its terms:
  - the bound is CHOSEN on all the cam-mapped builds and against what real variable-cam engines do (N3 searches), not
    left at the trial's 0.6 + 1.2 × pedal;
  - the high-rev six's loss of up to 8 % is explained;
  - the idle, a launch, a fall to idle and a tip-in are cased;
  - H2 lends the line;
  - its readers are VER-F, VER-G and N1.
- **The condition that links (a) to (b):** if choosing the bound shows that no one bound is right for all (a build
  losing more than some 2 % anywhere a person drives), the bound becomes a value each build's cam stage bakes for itself:
  one number a build, inside C's cam band (cam 10), in the same values bake. That comes before anyone builds a new table
  shape.
- **(b) The pedal-carrying map:** a CARD on C's cam band's page. It enters (C) only if (a), in either form, proves
  unable.

**(C)'s order under the bake, as ruled:**
1. `n4-predict-settled`;
2. `heat-same-engine-v4`;
3. `heat-predict-start`;
4. **S1's cam bound**;
5. C's knock version 9: B and D; the ramp 0.25 to 1.5; the bar at 0.25; steady loads. NO slope, NO headroom, NO cap:
   VER-F withdrew its cap;
6. the cam band.

C's file is measured once, over S1's. Its time estimate moves for that.

**(B): `h2-size-alone` FILED (H2, 09:17; REQUIRED in (B)): 09c7f21a, patch-id ce4aa60f.** P laid it BOTH WAYS by git over
the 33 with the head three (09:17). **BOTH PLACES LIE PLAIN and give the same tree**, so the EARLY place holds: right
after `h2-rotary-idle`, as H2 filed it.

| (B) | `sim` after size-alone (early) | after L's trim | at the end | tree (early = late) |
|---|---|---|---|---|
| WITHOUT the shared port (default) | f788f36e (H2's) | 2ad72ee1 | **44b9681d** | **3c134893** |
| WITH `-4` and the count v2 | f788f36e | d31002f3 | 1f2c9bed | bb9a6a80 |

H2's 3cfc1d47 (with the duck and the glide v2, without L's trim) is not this table's line.
(B) still to come: HEAT's small duck file and K's listen shards.

**CORRECTION (P, 09:22; IE-C found it): the TREES in P's 09:17 table for `h2-size-alone` were laid on a WRONG BASE.** P
found "the 33" by searching the log of all refs for C's commit's subject. That picked a stray commit of the same
subject (44f91e63, tree b6ab637d), not P's own 33 (tree 6819a64b). The `sim` hashes were right: the stray base's `sim`
is the same. The trees were not. Laid again from 0e841ee6 with the 33 rebuilt and checked (6819a64b), now tagged
`p-A33` in P's scratch so the base is named, not searched:

| (B) with `h2-size-alone` right after `h2-rotary-idle` | `sim` at the end | tree |
|---|---|---|
| WITHOUT the shared port | 44b9681d | **fae0f03f** (IE-C's to the hash; was wrongly 3c134893) |
| WITH `-4` and the count v2 | 1f2c9bed | **1234128d** (was wrongly bb9a6a80) |

- Early and late places still give the same tree (fae0f03f both), so the early place holds.
- P's 08:24 table (before `h2-size-alone`: 2ed57d4d, 0d515c66) was on the right base, and P checked it again:
  2ed57d4d.
- IE-C's other bases for the same order: over a2c92d63, 5a38f19c; over the branch's 6fd0c711, f02bf9cd (3db59575 with
  L's `l-firing-trim-first-level` bb858421 behind the trim). **For the push the base is IE-C's line.**

**(B): L's `l-firing-trim-v2` 21214092 (patch-id ee27e959) IN PLACE OF ea37104c, with `l-firing-trim-first-level` bb858421
behind it (L, 09:21).** v2 changes only `FiringTrimTest.cpp`, for Windows. P laid (B) whole over `p-A33` (6819a64b) at
09:23: all plain, and the `sim` is as before at every step.

| (B) | `sim` at the end | tree |
|---|---|---|
| WITHOUT the shared port | 44b9681d | **74066d67** |
| WITH `-4` and the count v2 | 1f2c9bed | 3e6c34e7 |

The push's base is IE-C's line (the branch's 6fd0c711: 3db59575 with the first-level).

**State at 09:26 (the lead):**
- (B)'s corrected trees are taken. **IE-C's base, the branch's 6fd0c711, is the line for the push**: f02bf9cd without the
  port, and 3db59575 with L's first-level case. `sim` 44b9681d.
- `l-firing-trim-v2` 21214092 REPLACES ea37104c in (B). It mends two Windows faults in one test file (a POSIX call; a
  relative path across two drives). The `sim` is unchanged, and the first-level case lies plain behind it.
- **(C): `g-wall-design-check-v2` e0bf0a53: VER-S GO, nothing left over.** The wrong bore's wall, which was green on v1,
  is red on 20 of 20 runs. So its condition on the rebuild's row hold is met, and **`s1-wall-carry-v4` 1c3fb4d9 may land
  BEHIND it** in (C): the check before the carry, or with it. Its night case is a new name for K's lists.
- H2's `h2-rotary-key` is one line behind `h2-size-alone`. A four-rotor picked live and switched off within some 5 s did
  not start again 40 times of 96; with it, 0 of 96. It is NOT required. It will be filed in about an hour if its tier and
  nights are green: with (B) if (B) is still open then, else the window after. (B) does not wait for it.
- **G's `g-pipe-mean-v2.patch` (515d674e) is NOT FILED.** It stands only as the record of the lay over (B). X's shift
  rows are red on it, and G, N4 and N3 work on the turbine's passing of a front. **It is not laid as a file of (C) until
  G files it.**

**(B)'s newest lay, sent to X for `combo`'s night (the lead's ask; P, 09:54).** The base is the branch's 6fd0c711 (tree
db6e8b5f, `sim` faccf7a1). On it, all plain, in order: `n1-one-bench`, `n1-bench-guard`, `s1-one-player-v2`,
`h2-opened-parts-v2`, `heat-switch-keeps-v2`, `h2-air-conditioner-v3`, `h2-rotary-idle`, `h2-size-alone`,
`heat-open-duck-v2`, `l-firing-trim-v2`, `l-firing-trim-first-level`, `heat-angle-glide-v2`, `ie3-bank-glide`.
**Tree `df9179242b9fc45e1fc71664dd95ff07426730d3`, `sim` 44b9681d**, without the shared port. HEAT's small duck file, K's
listen shards and H2's optional `h2-rotary-key` are not in it yet.

**(B): HEAT's `heat-duck-stopped` FILED (09:55): e8a40b6a**, right behind the glide v2. It changes `sim`. HEAT's figure,
laid without L's trim, is `sim` 92ebd8ef, tree c5f4a329. HEAT's tier was 1181 of 1182 (the stale keys). P laid (B) over
the branch's 6fd0c711 with it at 09:56: all plain, **`sim` 4719dd24, tree `e215639d3729b1973a455d4e458102cb62cffa3b`**,
without the shared port. This supersedes df917924, the tree sent to X at 09:54, which is one file short.

**THE ONE TREE FOR (B)'s NIGHTS (the lead, 09:57): e215639d** (`e215639d3729b1973a455d4e458102cb62cffa3b`, `sim` 4719dd24,
`content/builds` 8b7ab8f3). It is (B) over 6fd0c711 with `heat-duck-stopped`, without the port. P's and IE-C's lays
agree to the hash. X's `combo` night, IE-C's night part A and IE-3's last count all run on it.
**The `sim` 4719dd24 is the line unless H2 moves it.** What may still change it:
1. `h2-size-alone`'s NIGHT CASE. VER3 found it at 09:56: green on the shipped seed, red on 2 of 4 other moments on the
   bench (207 and 218 under a bound of 90). H2 says whether it is a bound too tight or a real dip. A mend of the case
   moves tests only; a mend of the engine moves `sim` and the nights with it.
2. `h2-rotary-key`: one line of `sim`, if it is filed in time and read.
3. K's four shards for `listen.sim` and IE-C's `iec-look-slash`: no `sim`.

**(B) BECOMES FIFTEEN (the lead, 10:10): H2's `h2-rotary-key` is now REQUIRED.**
- **Why:** VER3 found `h2-size-alone`'s night case ("a four-rotor stays close to its idle", bound 90 rpm) red on 2 of 4
  other moments of the noise. H2 traced it to A REAL DIP on `engines/rotary-4` on the bench. With a light pedal let go,
  some turns misfire, some 200 rpm under its idle, and it is back within half a second. It is not the pick and not the
  key. No shipped build has it, and in the car it is 0 of 48 seeds.
- **A KNOWN, with its figures. No bound is widened over it.** The case is made anew over seeds and stands in
  `h2-rotary-key`.
- **`h2-rotary-key`'s `sim`:** one line for the key, and a comment. A four-rotor picked live and switched off within
  some 5 s did not start again 40 times of 96; with it, 0 of 96.
- Its tier and nights run from 10:10; it is to be filed about 11:10. Readers: VER3 and VER-G.
- **The nights on e215639d (`sim` 4719dd24) go on as they are.** With its filing, H2 gives a census of which shipped
  builds and night entries are bit for bit the same with and without its line. Only what the line moves is run again on
  the final tree.
- **(B)'s list then:** the fifteen, with FP's `fp-gears-redrawn-sure` at the head (asked 10:03, for the Windows red),
  K's four shards and `iec-look-slash-v2`. P gives the final tree and `sim` when H2 and FP have filed. K's lists go by
  name on the final tree, where the case's name may be new or renamed (H2 says).

**H2's census for `h2-rotary-key` (the lead, 10:29; `h2.md` item 29), ahead of its filing about 11:10:**
- (B) with `h2-rotary-key` behind all fourteen, plain: **tree fc2edd1a, `sim` e2052fca**, tests 5a6230a1. H2 matched
  e215639d itself first.
- **What the line moves:** what it writes is read in one place only, while the engine cranks. So it reaches only an
  engine of two rotors or more, on the Maps ECU, opened or picked live, AND started again by the key within seconds.
- **Measured, every sample of both channels:**
  - 301 builds of 301 the same to the bit (start, idle, a pedal, stop, start again);
  - opened live, 32 pairs with all the rotaries: 32 of 32 the same until the key is turned again. After it, 4 differ:
    the two shipped rotary twins, by some 20 rpm.
- **So the three nights on e215639d STAND.** Run again on the final tree only:
  - IE-C: the night entry "core: the idle's rotaries, one process", alone (its case is made anew; 5 to 7 minutes), and
    `host.sim.nightly`'s one case that could reach the line;
  - IE-3: the rotaries' picks with the key turned again within seconds, on both ECUs.
- For K: no new night entry and no renamed case. By day, two new cases in "core: engines opened live, one process".
- The files still to come (FP's gears case at the head, K's shards, `iec-look-slash-v2`) move no `sim`. **So `sim`
  e2052fca is (B)'s line from H2's filing on.**
- P lays it when H2 files, and says whether it matches fc2edd1a and e2052fca.
- **P's note for (B)'s KEYS:** any `sim` line moves every table's key, so (B)'s keys chain and commit run on e2052fca,
  not 4d6d8533. Stage 1's trial on 4d6d8533 was keys only. The line acts only while an engine cranks, and the bake's rigs
  start fresh engines, so P expects keys only again. The chain on the final tree shows it.

**(B)'s keys chain, ruled (the lead, 10:30):** P runs it as soon as H2 has filed `h2-rotary-key` and P has laid it and
matched `sim` e2052fca (tree fc2edd1a over 6fd0c711). It does not wait for the files still to come, which move no `sim`.
- **P's expectation, written first: keys only again.** The line acts only while an engine cranks, and the rigs start
  fresh engines.
- If any table's VALUE moves, P says so at once: it is then not a keys commit, and it goes to the lead.
- If a reader (VER3, VER-G) sends H2's file back for a change to its `sim` line, the chain is run again on the new `sim`.

**(B)'s order of laying** (so that K's dry run and the pins' script meet no surprise):
1. the head's tests-only files: `n1-one-bench`, `n1-bench-guard`, `s1-one-player-v2`, then FP's `fp-gears-redrawn-sure`
   when filed and read;
2. the fourteen as they lie;
3. `h2-rotary-key`;
4. `ie3-bank-glide`;
5. K's shards;
6. `iec-look-slash-v2`;
7. the keys commit, last.

IE-3's last count on e215639d is in: 1800 picks on ten engines, with the air conditioner off and on: 0 stop, 0 not
silenced.
- **FP's `fp-gears-redrawn-sure` FILED (FP, 10:38): 0a568b8c, commit c93e3ba8, base 6fd0c711.** Tests only
  (`tests/ui/build/GearsTests.cpp`); no `sim`, no content, no entry added or renamed. VER-E reads it. P laid it at the
  head (4th, after the three) at 10:45, with all behind it plain: `sim` 4719dd24 unmoved, tree 5a71c848 (without the key
  line).
- IE-C matches (B)'s fifteen with FP's file and without H2's key: tree `5a71c8487705b395036e204392021f119d6d3e49`,
  P's to the hash.
- **`iec-look-slash-v2` 430a0083** (in place of cc8a4da6; VER3: GO, no findings) goes after `ie3-bank-glide` and K's
  four shards, before P's keys commit. It touches `scripts/windows-look.py` and `scripts/test-windows-look.sh` alone.

**(C): two of HEAT's (HEAT, 10:50).**
- `heat-spread-in-place` 3ea0cc4d goes straight behind `heat-same-engine-v4`.
- `heat-one-road-v4` ec21f979 goes behind `heat-predict-start`, replacing 7912f03d.
- P laid them at 10:56 over (B) as it now stands: 5a71c848, with FP's head file, L's trim and `heat-duck-stopped`, and
  without H2's key. `n4-predict-settled` went beneath. **All plain:**

| after | `sim` | tree |
|---|---|---|
| `n4-predict-settled` | 4719dd24 | f5efa6d7 |
| `heat-same-engine-v4` | 2e9ce9a7 | 2719ad11 |
| `heat-spread-in-place` | 6b0b00cb | d5b3511a |
| `heat-predict-start` | 6b0b00cb | 69767788 |
| `heat-one-road-v4` | 6b0b00cb | 362d9f59 |

- C's version 9 is not filed, so it is not tried.
- (C)'s order under the bake becomes: `n4-predict-settled`, form A v4, `heat-spread-in-place`, `heat-predict-start`,
  (`heat-one-road-v4`, by what lies plain), S1's cam bound, C's v9, the cam band.

**K's clock verdicts, rows 2 to 6: their owners (P, by `git blame` at 6fd0c711 after unshallowing the clone, 10:58).**

| row | line | the check | last written by (commit, date, session) | owner to tell |
|---|---|---|---|---|
| 2 | `tests/host/EngineTest.cpp:2766` | `during <= 2.5 * alone + 1.0` | 7f2ddfa1, 25 Nov, C's session | **C** |
| 3 | `tests/host/SimHostTest.cpp:571` | `hostMicrosMean < 20.0` ("card C's budget") | 82c87b73, 24 Nov, the lead's first landing (SimHost) | **C**, by its comment |
| 4 | `tests/sim/valvetrain/ValvetrainLabTest.cpp:1058` | `lab8 - ref8 < 170.0` | 6a149cd0, 24 Nov, the lead's first landing (valvetrain) | **the lead names one**: no author's session in the commit |
| 5 | `tests/sim/boost/SafetyTest.cpp:200` | `best[3] - best[0] < 2000.0` | 3b671718, 24 Nov, the lead's first landing (boost) | **N4**, boost's owner today |
| 6 | `tests/shell/app/WindowPostTest.cpp:155` | `median < 20.0` | e108bf92, 17 Dec, FG2's session (now idle) | **the lead names one**: FG2 is done |

**For K, the overlap of K's page with (B)'s fifteen:** by each patch's diff headers:
- `tests/ui/build/GearsTests.cpp` (row (m)) is FP's head file itself.
- `tests/sim/core/EngineTest.cpp` (row 14, line 296, X-007's 30 s) is touched by `n1-one-bench`, `s1-one-player-v2`,
  `h2-opened-parts-v2` and `h2-size-alone`. So row 14's mend, if a line, could ride in (B), over those four.
- **None of rows 2 to 6's five files is touched by any file of (B).**

**(B)'s HEAD as it will lie (the lead, 10:56):** `n1-one-bench`, `n1-bench-guard`, `s1-one-player-v2`,
`fp-gears-redrawn-sure`, then B's `b-economy-drop-joined` (row 1's mend; tests only; VER3 reads) when filed and read;
then the fourteen; `h2-rotary-key` (about 11:45, after a second whole tier alone); `ie3-bank-glide`; K's shards;
`iec-look-slash-v2`; the keys commit last.
- VER3: `h2-size-alone` GO WITH 1 MEDIUM, 1 LOW (section 21).
- VER-G: `heat-duck-stopped` GO, and `s1-cam-light-pedal` GO by sound and feel.
- VER-S: `heat-duck-stopped` GO for its part.

**(C) has grown since 09:07:**
- `s1-cam-light-pedal` e59c91df (0.65 + pedal), then `s1-tune-loads` c19e9923 (four telemetry numbers; keys alone),
  then FP's `fp-tune-dots` (to come).
- HEAT's `heat-spread-in-place` 3ea0cc4d (behind form A v4) and `heat-one-road-v4` ec21f979.
- **C's ONE file** now carries the knock's raise, the cam's row and part-load column, and the versions, all 10. Its
  proposal is due at 11:30 and its estimate is 17:00 to 17:30. It lands WITH S1's bound or not at all.
- G's v2 (515d674e) is NOT FILED and is not to be laid as a file: a shipped build, the 2.0 diesel, surges at a gear change
  under it. N4 measures it over its own diesel file.
- G's `g-converter-stated` is to be filed, with the two generated parameter lists (lent).
- N4's paired-turbo corrections are WITHDRAWN as a card. The vee's two scrolls are held.
- (C, 10:59) Rows 2 and 3 are taken as two cards of C's, after (B): each moved to simulated time, or to the [timing] entry that runs alone, with the bound said. Not before C's knock-bake file.
- **The lead names the other two (10:59):**
  - **row 6** (`WindowPostTest.cpp:155`): **B** takes it. Its paths are `tests/shell/**`, and the margin is wide (M3 read
    0.28 ms of the 20). A card after (B).
  - **row 4** (`ValvetrainLabTest.cpp:1058`): **H2** holds it, since the cam's stage and the valve's law are its ground.
    If it is D's (the three calls of `valveLaws()`), H2 says so at once and hands it on. A card after (B), nothing for
    (B).
- **Row 1 is C's, not B's**, as B showed by the trailer of 3961b1fa. B writes it on the lead's lend of
  `tests/host/EngineTest.cpp` lines 3530 to 3560, in C's form of `:3443`, filed only with C's yes:
  `b-economy-drop-joined`, at (B)'s head. VER3 reads.
- **Row 14** (`tests/sim/core/EngineTest.cpp:296`, X-007's 30 s) is wide by design and is left as it is, though four of
  (B)'s files touch that file. No rider.
- **K's split of "core: the engine's cases, one process"** (the [flip] and [drag] cases into an entry of their own;
  `tests/sim/core/CMakeLists.txt`, lent by the lead) goes at the end of (B)'s tests files, beside K's `listen.sim`
  shards.

**(C), A RULE OF ORDER (the lead, 11:00, on N4's measure of 10:59):** G's pipe's mean (v2, 515d674e, NOT FILED; or the v3
G is making) **LANDS WITH OR AFTER N4's turbo files and the 2.0 diesel's v3 (`n4-diesel-110-kw-v3`, 48ff01bb), NEVER
BEFORE THEM.**
- The shipped 2.0 diesel on v2 surges at its 2-3 gear change 7 times of 8: the boost falls 69 to 72 kPa in 50 ms, and
  the flow to -27 g/s. VER-G found it, and N4 met it again.
- N4's diesel on v2: 0 of 8 (a fall of 31 to 33 kPa).
- N4's tree for it: `main`, the window's 26, (B)'s four, the wall check v2, v2 (`sim` 6e46e0ad), then its 25 turbo files
  with the diesel's v3 and the predictor: `sim` ef0d1654.
- **Tied to an open question of the owner's:** the owner may still refuse the 2.0 diesel's change. If they do, G's form
  cannot land over the shipped diesel as it is.

**KNOWNS, with N4's figures (today's physics, floored and held):**
- the 2.0 diesel at 1610 rpm swings 238 to 269 N m, about once in two seconds;
- the 6.7 pickup swings 20 to 40 N m of 780 to 975, once in two or three seconds;
- the tractor at 604 rpm swings 1425 to 1600 N m, once a second; at 850 rpm, 2208 to 2328, 1.3 times a second (the one
  that is felt).

### FP's word, 11:23 UTC (read at 11:24:22 UTC)

- (B) item 4, `fp-gears-redrawn-sure` 0a568b8c: its tier on 6fd0c711 passed 1193 of 1193, `asan` 508 of 508
  (FP's figures, MEASURED, Linux). Its place in (B) stands.
- (C), behind `s1-tune-loads`: `fp-tune-dots.patch`, sha256 1fa18590afd3519b5c96a9a21a25b6b2113a692fa78b3f96048af91f40ac7866,
  commit 98d444b9. No `sim/`, no content; one case more in `ui.build.tune` (15.8 s). VER-E reads it. It moves no key,
  so it changes nothing in P's one values bake.

### HOLD on `s1-tune-loads` b005c34f, FP's word at 11:33 UTC (read at 11:33 UTC)

- P does not lay or bake `s1-tune-loads` b005c34f in (C). It applies clean over `s1-cam-light-pedal` 7a7b59e4, but it
  deletes the one line in `sim/ecu/ecu1.fm` that reads the pedal's map, so the throttle follows no pedal (FP, MEASURED:
  the V12 on a full pedal reads 0.42 of load). S1 and the lead are told. P waits for S1's next sum.
- The light-pedal file FP names is 7a7b59e4; P's card above names e59c91df. P will lay the one S1 last filed, and will
  match the two before laying.
- `fp-tune-dots` 1fa18590 stays as filed, behind whatever `s1-tune-loads` becomes.

### (B): `h2-rotary-key` LAID AND MATCHED (11:34 UTC); (B)'s head final (the lead, 11:35)

- `h2-rotary-key.patch` sha256 c45be21dd6e338745832f1822b8bb912eab2ce610f67f937ba208a0dd5588796 (filed 6c1aadc4).
  Over 6fd0c711 with the fourteen (e215639d) and it: **tree fc2edd1a, `sim` e2052fca**, tests 5a6230a1,
  `content/builds` 8b7ab8f3 (unchanged). The same tree whether it is laid last or in its place after `h2-size-alone`.
- With `fp-gears-redrawn-sure` 0a568b8c at item 4: tree 072ef8ec, `sim` e2052fca, either place. Over it, all plain and
  `sim` e2052fca throughout: `ie3-bank-glide` (613c4539), `k-core-flips-split` (1a3044b9), `k-listen-shards`
  (62714819), `iec-look-slash-v2` 430a0083 (5768eb29).
- The lead's head for (B), which P's lay matches: `n1-one-bench`, `n1-bench-guard`, `s1-one-player-v2`,
  `fp-gears-redrawn-sure`, `b-economy-drop-joined` (to be filed; VER3 reads), the fourteen, `h2-rotary-key`,
  `ie3-bank-glide`, `k-core-flips-split`, `k-listen-shards`, `iec-look-slash-v2`, then the keys commit.
  (`k-app-cases-shards` of 24 Dec is not in it; it no longer applies to `tests/shell/CMakeLists.txt`.)
- (B)'s keys chain on `sim` e2052fca began at 11:34 UTC. P expects keys only.

### The window after (B): its head (the lead, 11:35)

- `b-shared-sim` fc9c0998 (VER-E GO, section 67; two LOWs), IE-3's `ie3-stage-sides-2` 97dab062 and `ie3-listen-bound`
  785fa044 (tests only; VER-G GO; plain last on e215639d, with the two e6bd69ec), and H2's `h2-size-ports` (VER3's LOW
  of section 21; written, not built). None is in (B).

### (C): S1's pedal line

- `s1-tune-loads` b005c34f is VOID (VER-E NO-GO HIGH, section 68). Whatever ran over it is void.
- S1's renewed `s1-cam-light-pedal` is 7a7b59e4; it replaces the e59c91df on P's card above.
- FP says `s1-tune-loads` 62fbb326 reads the pedal's map again (FP's case). P lays it once S1's and FP's tiers are in,
  with `fp-tune-dots` 1fa18590 behind it.
- The lead's ruling for C's one file (11:32) is C's to carry: the raise (knock version 10), the cam's rows by the probe
  with N1's take-back, one part-load column at load 0.90 (`kCamBakeVersion` 10), spark rows by the probe off, S1's bound
  beneath (the two together or not at all). C's estimate: 17:00 to 17:30 UTC.
- HEAT's "a build is pushed whole" comes for (C) over one-road v4; its tier runs on d5a89a41.

### (B)'s keys chain on `sim` e2052fca: KEYS ONLY (11:34 to 11:59 UTC; P's prediction held)

The chain ran on wm, tree 54fd3e2d. That is the fifteen less FP's gears; FP's file has no `sim/`.

| Step | Result |
|---|---|
| gen1 | idle 31 of 31, warm and cold (11:37) |
| `cams.py` | rc 0, kept the formula 0, 1024 s (11:54) |
| gen2 | idle 31 of 31 (11:58) |

- 58 files under `content/builds`, 141 lines each way. Every change is a key: 57 `knockLimitKey`, 29 `camInKey`,
  9 `stillKnocking/key`. **No value moved.**
- `bake-maps.json` sha256 62873fb1e625bbc7ead6429b02f8ffe2f7ae47e632ecdc8ac48495cc21544902.
- ui.build: 1 of 1 passed, 78.4 s. On 7fa9bcd8 it took 41.7 s, with fresh keys both times; the time is stated only as
  read.
- The keys stay in scratch (the diff's sha256 starts c77d63ff) until the keys commit, last in (B), once
  `b-economy-drop-joined` is filed and laid.

### (C): HEAT's `heat-build-whole` (HEAT, 12:00 UTC)

- `heat-build-whole.patch` sha256 5b10d997618833092beba9295b0b5a56ec920ba1b7880b06adb9e24ec6eb90e5, behind
  `heat-one-road-v4`. HEAT's figure is tree d5a89a41, `sim` c32be379, laid without L's trim, `n4-predict-settled` or
  FP's file beneath. It touches `host/`, `sim/engine.fm`, one line each in `shell/files/BuildFiles.cpp` and
  `assistant/src/Tools.cpp`, and tests.
- P laid it at 12:01 over (B) as it now stands (tree 5768eb29, `sim` e2052fca: all of (B) less `b-economy-drop-joined`
  and the keys). **All plain:**

| after | `sim` | tree |
|---|---|---|
| `n4-predict-settled` | e2052fca | fc2728c8 |
| `heat-same-engine-v4` (form A v4) | 9ccb5804 | 456d0529 |
| `heat-spread-in-place` | e5391873 | 8cd9eb27 |
| `heat-predict-start` | e5391873 | 5f681ec5 |
| `heat-one-road-v4` | e5391873 | d0b25d10 |
| `heat-build-whole` | b2061486 | ab31bc6b |

- It changes `sim`, so it moves (C)'s keys. That is already (C)'s one values bake; it adds no bake.

### PAUSED on the owner's word (the lead, 12:02 UTC): where P stands

- **Done and measured:**
  - `h2-rotary-key` matches H2's tree fc2edd1a and `sim` e2052fca.
  - The rest of (B) lays plain as far as it is filed: tree 5768eb29.
  - (B)'s keys chain on e2052fca changed keys only (see above).
  - `heat-build-whole` lays plain in (C): tree ab31bc6b.
- **Running:** nothing. The keys chain ended at 11:59 UTC. P has no reminders or watchers left; the 11:46 one fired
  and ended.
- **Kept in scratch, not filed:**
  - the keys diff `w/WBK/keys-e2052fca.diff` (sha256 starts c77d63ff);
  - the wm worktree, at tree 54fd3e2d with the keys;
  - wk2, where (B) and (C) are laid (branch `pc`, tree ab31bc6b).
  Scratch may be cleared. If it is, the keys chain is run again on `sim` e2052fca, about 25 min.
- **Exact next step, on the lead's word:**
  1. When `b-economy-drop-joined` is filed and read, lay it at item 5 and match the tree.
  2. Make (B)'s keys commit last: 58 files under `content/builds`, keys only, no [soak] line.
  3. Then (C): lay `s1-cam-light-pedal` 7a7b59e4 and `s1-tune-loads` 62fbb326 (once their tiers are in),
     `fp-tune-dots` 1fa18590, C's one file (C's estimate 17:00 to 17:30), then P's one values bake.
- **Owed to others:** nothing. IE-C and X still need "fc2edd1a / e2052fca, keys only". P asked the lead to pass it on,
  having no session id for either.
