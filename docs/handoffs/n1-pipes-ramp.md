# The pipes' ramp (`kPipesSettle`): how fast a pipe can follow the hand (a table for the lead, then a proposal)

## PAUSED, 25 Dec (03:05Z; the owner's pause of 00:08, the lead's 03:04)

**Filed, as it stands:** `docs/handoffs/patches/n1-pipes-ramp-law.patch`, sha256
`19da62b5799641b268ba7b25b32b7510cf576bee4bf167d5fddb60ce60e11f98` (pushed in 61e287a). One commit, 71ee79e, over
the sim window's tree: branch tip d3b9745, then the thirteen by plain `git am` in the lead's order, then v2 (005a3ebd),
which gives e7917a3, `sim` `a892f255`. The file's tree has `sim` `f3a509ba`, clean. The checks are in §14.4: the tier
1058/1059 (`host.sim.bakes`, red on the window's base too: the keys), census 0 of 310, the 13 rows on the window's
re-measured column, nightly fuzz 6/6. Built with h2-continuous-lift fe85b868. The lead says the window's is 1cd44211;
the two differ in the commit message and one build's notes only, so the trees are the same.

**Waiting for the resume:** VER-F's and VER-G's reading; X's judge on rows 5 and 6 (newer +30 % dragged 1.67, by the
wheel 1.82, held at 1.93); VER-F's weighing of the re-measured tip column (§14.3). The sums went to VER-F, VER-G and
X at 03:04, before the lead's stop reached me. Nothing more goes to them.

**After the pause:** the lead's 00:09, 00:12 and 01:59 reached me only at 03:05. So I ran these after the owner's 00:08
pause: the window's two columns, the final tree's tier, the nightly fuzz, and the sums to VER-F, VER-G and X. The lead's
03:04 takes the filing on the record as it stands. The re-measured tip column is for VER-F to weigh at the resume (the
lead's 01:59). It is not settled by being filed.

**What I would do next:** the shared-port solve (`n1-runner-tally.md` §8). The switch is `joint = customUse != 0 ||
any modelUse[0..10] != 0` in engine.fm's port solve. Every shipped rotary is on the joint path.
- **By file:** `sim/engine.fm` (the switch and the shared port's solve); the rotary cases in `tests/sim/core`; the
  rotaries' table.
- **Then:** the cost by cachegrind, beside R; the census over the shipped builds; P's bake for the keys.
- **The table against real engines:** each shipped rotary's torque and airflow at its sourced points, before and after.

**FOR THE LEAD:** (1) The rows' tip column in the file is the window's measured one (moved up to 0.14 from 24 Dec's);
the rule, 1.5 times it, is unchanged. Is that the right reading of "measured again before the file is final", or should
the column stay 24 Dec's with the window's figures beside it? (2) Answered by X at 03:04 (its page, 326394e3): on the
resume its six cold renders run on f3a509ba and its 0.30 twin, and the two warm rows come after the warm seam.

N1, 24 Dec. These are the lead's questions of 04:52, 04:58, 05:35, 07:06 and 08:21. **Measures first. No patch.**

Two trees, each measured on its own binary with `kPipesSettle` set in its sim and nothing else changed:
- **the tip:** sim `108c8099`, builds `bc7f18e0`;
- **the tip with G's `g-junction-step` 66b878eb:** the same builds. G's tests `g-solve-open-older-held` a68ef04b and
  IE-1's `ie1-long-drags` 33fb552f were applied on both, so their cases could be read.

## 1. What the ramp moves, and what it does not

`kPipesSettle` is read in one place: `Engine::pipesGlide`. It is the smoothstep by which the pipes' and the tail's
**diameters** (`fPipeD`, `fTailD`) reach what the sizes in place ask for. A size in place is the bore, the stroke, or
a listed engine's displacement. So the ramp is **a bore's ramp, not a length's**. No length is on it.

| a person drags | what carries it | the ramp? |
|---|---|---|
| the bore, the stroke, a listed engine's displacement | sizes in place; the pipes' diameters follow over `kPipesSettle` | **yes** |
| a runner's length | the intake's own length filter (`Intake::len`) | no |
| the plenum's volume | taken at once, with the plenum's pressure kept (`Intake::control`) | no |
| a tail's or a header's length, a collector, a muffler | the builder's own glide (`XBuild::glide`, G's) | no |
| the exhaust's shaping dials (headers, pipe, X-pipe, muffler) | the 80 ms dial smoothing (`kDial`) | no |
| a two-stroke's chamber | H2's in-place rebuild (`h2-chamber-waves`) | no |

So the lead's (1) answers itself. A dragged length bends the pitch (a zip or a chirp), but no length is on this ramp.
A bore's change moves a pipe's impedance, not its delay, so it has no pitch to bend. What the ramp guards against is
the **tick**: each step re-sizes every duct, its junctions and the open end.

## 2. The table: each measure against the ramp's length

The lead's (2): for each exhaust model and path, which build, and the figure at each ramp.

| measure (bound) | exhaust, path | 0.08 s | 0.25 s | 0.5 s | 1.0 s | 2.0 s (today) |
|---|---|---|---|---|---|---|
| `first`'s tail bore typed 45 to 60 mm, the sharpest corner over the engine's own (6) | newer, the exhaust's own glide, not this ramp: tip | 3.22 | 3.22 | 3.22 | 3.22 | 3.22 |
| the same | newer, with G's junction mend | 1.43 | 1.43 | 1.43 | 1.43 | 1.43 |
| IE-1's roadster bore drags 10, 25, 45 px, the worst tick (3) / thump (1.7) over the idle's own | newer, in place: tip | 1.55 / 1.19 | 1.11 / 1.20 | 1.24 / 1.16 | 1.02 / 1.12 | 1.15 / 1.16 |
| the same | newer, with G's mend | 1.03 / 1.15 | 1.11 / 1.16 | 1.21 / 1.18 | 1.11 / 1.16 | 1.10 / 1.03 |
| `first` on the older exhaust, its bore dragged +12 % over 1 s (6) | older, in place | 2.20 | 1.22 | 0.98 | 1.04 | 0.98 |
| the same, typed in one write (printed, not judged) | older, in place | 4.29 | 1.73 | 1.33 | 1.08 | 1.00 |
| G's case: the older tail moved 8 times faster than the ramp (6) | older, in place, a stress drive | **67.78** | **12.82** | **11.60** | **6.01** | 3.31 |
| geometry in place, 25 cases (each its own bound) | both, in place | 25 of 25 | | | | 25 of 25 |

Notes:
- The older column is the same on both trees, because G's mend touches only the builder.
- On G's tree the geometry cases read 105 red at 2.0 s as well, all in G's new `zJInc` / `zJTo` fields after a landing.
  That is G's, and is sent.
- "Newer" is the builder, which `first`, the roadster and the hot vee run (their `boost.model` 1 implies it). "Older"
  is the reference's exhaust, `exhaust.model` 0 with no machine: G counts 192 of the 306 shipped files on it.

**Reading.**
- **The newer exhaust:** nothing measured depends on the ramp, down to 0.08 s.
- **The older exhaust:** a natural drag is clean from 0.25 s (1.22 of 6). A typed bore reads 1.73 there, against
  4.29 at 0.08 s. The one figure that needs a second or more is G's stress drive. There the tail moves 8 times faster
  than the pipes beside it, which no person's drag does, since one `kPipesSettle` moves both. It holds G's half
  (3.31 with it, 26.22 without), and it is tied to 2 s as a number: with a shorter ramp its 8 times is a faster
  drive, not the same one.

## 3. The proposal (judgement, for the lead's ruling and the owner's)

**The proposal:** one ramp for both models, **0.25 s**, where today it is 2 s. In the owner's terms, the sound arrives
a quarter of a second after the hand, not two seconds after.
- **The newer exhaust's 114 files** have no measured cost at any ramp.
- **The older exhaust's 192 files** read at most 1.22 on a drag and 1.73 on a typed bore, against 6.

**Why not two ramps:** nothing measured tells the models apart on a natural drag. A second number would be held by no
case.

**What it needs first, and stays owed:**
1. **G's stress case restated** to its drive, not to the ramp: "the tail moved in 0.25 s while the pipes take 2 s", a
   time stated in the case. That's G's to write, with this page. VER-E's LOW said the 2 s stands in it as a number.
2. **A case that holds the number:** the older exhaust's typed bore at the chosen ramp, bounded from a distribution
   over starts, so it is red when the ramp is shortened below. At 0.25 s it reads 1.73 at the case's one start, and
   4.29 at 0.08 s. **Its spread is now measured**, at twenty write times across an idle cycle (4.000 to 4.101 s), with
   the engine left alone at the same moment each time (the tip, sim 108c8099):

   | ramp | the typed bore, over the engine's own corner |
   |---|---|
   | 0.08 s | 3.91 to 4.99, mean 4.28 |
   | 0.25 s | 1.59 to 1.76, mean 1.71 |
   | 2 s | 0.97 to 1.10, mean 1.03 |

   The spreads do not overlap. A bound of **2.5** has room over 0.25 s's worst (1.76) and is red at 0.08 s's least
   (3.91). The case, with the ramp at 0.25 s, is "the older exhaust's typed bore stays under 2.5 times the engine's own
   corner at every write time of a cycle".
3. **The geometry cases at 0.25 s on the final tree, the nightly and a census**, in the simulator window it would go
   in. ~~The census will move: every file whose sizes glide at a load would land 8 times sooner.~~ **My prediction was
   wrong. Measured on the patch (rmp 1fdb4f47, sim 17ce658c, one binary against the tip's 108c8099): 0 of 306 move.**
   No shipped build glides its sizes at a load. The ramp plays only when a hand moves a size on a running engine.
   Geometry in place: 25 of 25 on the patch.

**Also found, by reading, and the lead's (08:59):** `intake.throttleArea` and `intake.plenumVolume`, set back to 0 on
a running engine, keep the last stated value until the next configure. That is a state a fresh start would not have,
and it is mine (the intake). It goes with this patch, with a case: set, set back, compared with a fresh start to the bit.

## 4. `n1-pipes-ramp.patch`: FILED (the lead, 16:08Z, sha256 e69dbddb; VER-G reads the RadiateTest hunk in G's place, VER-F the ramp)

sha256 `e69dbddb975917d57dccab554a7a031a9d4a13136bfe753af33813d88605da28`. One commit (13512cca) over G's `g-solve-open-older-held` a68ef04b (9e9aaa75), over the tip:
`sim/engine.fm`, `sim/intake/intake.fm`, `tests/sim/exhaust/RadiateTest.cpp` and a new
`tests/sim/core/IntakeZeroTest.cpp`. Trees: sim `772252c7` (the same as the version before), builds `bc7f18e0`.

- `kPipesSettle` goes to 0.25 s, with its derivation in the comment. `pipesGlide`'s comment now names the constant.
- The intake's own sizes (`aThrottleOwn`, `vPlenumOwn`): set where the configure and the sizes in place derive them,
  and taken again when the field is 0. A bench that sets the sizes itself, with no engine's own, keeps its own; that
  is `itbbooks.fm`, which went red without the fallback and was mended.
- Cases:
  - "an engine bore typed on the older exhaust at any moment of its cycle stays under 2.5 times the engine's own
    corner": at most 1.76 on the patch.
  - "an intake size set back to 0 on a running engine is the derived one again, as a fresh start has it": green on
    the patch, red on the tip's sim.
- G's case for the older exhaust's half, restated to its own drive (the lead's ruling of 13:31). A pre-run reads the
  engine's own ramp length from `Ramp::s` where it lands (`rampLength()`). The case then sets, each control step,
  `fPipeD.s` to (t / 2 s) of that length and `fTailD.s` to (8 t / 2 s), continuing from the ramp's own `s` when it is
  first seen running. No constant is restated and nothing is added under `sim/`. Against its bound of 6: 3.31 with
  the ramp at 2 s (G's own figure), 2.12 at 0.25 s, and 13.16 at 0.25 s with the older half taken out (red, so the
  case still catches the half). A first try restarted the drive one block late and read 5.34; corrected.

**Measured on 13512cca:**
- The whole default tier is 1046 of 1047. The one red is `host.sim.bakes`, the patch's own stale keys, so its window
  needs P's bake.
- "core: the engine's cases, one process" timed out at 900 s in that run, with 8 tier jobs and 3 nightly jobs on 4
  cores. I predicted it would pass alone. It passed in 213 s.
- Over S1's guard commit (5ce0422d, sim 0d3dac65): the fuzz entries 8 of 8 and `[guard]` 11 of 11.
- The census is 0 of 306, measured on 78ebb69e, whose sim tree is the same, 772252c7.

**The nightly, on 78ebb69e (the same sim):** 102 of the first 104 passed before the run hit its 2-hour limit. The two
reds are fuzz shards (seeds 100 to 149 and 200 to 249). Their output shows S1's guard putting the engine at rest
(FLAG_FAULT: corners 202, 247, 248; random 227, 248), as on the tip. That tree has no `s1-guard-bounds`, and the fuzz
over it is green, as above. The other 147 ran in two halves, 79 of 79 and 68 of 68. The whole nightly is 249 of
251, and the only reds are those two shards.

**G's word (16:10Z, after the filing):** GO on the RadiateTest hunk. One nit: `rampLength()` leaves `c.throttle` as an
earlier case left it in the shared player, so its pre-run could depend on case order; `c.throttle = 0.0f;` closes it.
The line is a test-only change. It goes in on the lead's word, either as a refile or in a later patch.

## 5. The ramp by model, warm and cold: the rule, stated before the table (24 Dec 16:36Z, the lead's ruling of 16:34)

**Why.** VER-F's early figure (not a verdict) is on first, warm, the older exhaust, the bore +12 % in one write. At
0.25 s it reads a median of 2.39 and a worst of 4.56, with 4 to 16 kHz up 5.7 to 6.1 dB; at 2 s, 1.01 and 1.22. My case
runs cold and reads 1.59 to 1.76. The application starts warm as shipped, so warm is what a person has. My line to the
owner, "1.6 to 1.8 times", was a cold engine's. My "nothing depends on the ramp down to 0.08 s" on the newer exhaust was
measured cold too, so it is retaken here.

**The scene.** One scratch probe, not committed: first.json, its own bore and stroke stated, on the bench at idle.
- Warm: `warmEngine()` held each block of 512 from the start. Cold: as the case has it.
- Both exhaust models: the older (exhaust.model 0, boost.model 0) and the newer (first's own).
- The bore +12 % at twenty moments, 4.0 s + 0.0053 s × i, about one idle cycle. Typed in one write, and dragged over
  94 blocks (about 1 s).
- The ramp `kPipesSettle` at 0.08, 0.25, 0.5, 1 and 2 s, each its own sim copy and its own process; nothing else
  differs.
- Read: the sharpest corner after the write (|second difference|, to 9 s), over the same engine left alone at the same
  moment; and the 4 to 16 kHz energy over the 1.5 s after the write (two RBJ high-passes at 4 kHz, two low-passes at
  16 kHz, both channels), in dB over the engine left alone.
- My denominator is the engine left alone. VER-F's is the louder of alone and the engine it becomes, so mine reads the
  same or higher.

**The rule.** For each model separately:
- The bound B is 1.5 times the worst of the 20 moments for a warm, typed change at 2 s, the tip's own ramp. The 1.5 is
  the room, fixed now, before any figure is read, and not moved after.
- The model's ramp is the shortest of the five at which the warm, typed change's worst over the 20 moments is under B.
  The dragged change is reported beside it and must also stay under B.
- If the two models give two different ramps, that is the answer: two ramps by model.
- The median and the band are reported. They are not the rule.

**Predictions.**
- Older, warm, typed, worst: 0.08 s 6 to 10; 0.25 s 3 to 5; 0.5 s 2 to 3; 1 s 1.3 to 2; 2 s 1.0 to 1.3.
- Newer, warm: under 1.5 at every ramp, because the builder's open end smooths its own impedance. I'm least sure of this
  one, since my earlier "nothing depends" was cold.
- Cold, older: as before, about 1.6 to 1.8 at 0.25 s.

## 6. The table (measured 24 Dec, finished 17:12Z): two ramps by model, by the rule of section 5

Sim 772252c7 with `kPipesSettle` changed in each copy and nothing else; builds bc7f18e0; one binary (the scratch probe
over 6bd1591). There are 20 moments a cell. The raw lines are in `docs/handoffs/data/n1-ramp-table.txt`. Each cell
gives the corner over the engine left alone at the same moment, as median / worst, and the 4 to 16 kHz band over
1.5 s, as the worst rise in dB.

| model | ramp | warm typed | warm typed band | warm dragged | cold typed | cold dragged |
|---|---|---|---|---|---|---|
| older | 0.08 s | 6.33 / **7.57** | +4.2 | 3.50 / 4.59 | 4.28 / 5.00 | 2.29 / 2.57 |
| older | 0.25 s | 2.39 / **3.63** | +1.8 | 1.53 / 2.41 | 1.73 / 1.76 | 1.26 / 1.48 |
| older | 0.5 s | 1.59 / **2.53** | +1.0 | 1.23 / 1.52 | 1.24 / 1.43 | 1.04 / 1.22 |
| older | 1 s | 1.24 / **1.34** | +0.5 | 1.26 / 1.38 | 1.08 / 1.18 | 0.96 / 1.08 |
| older | 2 s | 1.10 / **1.23** | +0.05 | 1.19 / 1.26 | 1.02 / 1.10 | 0.99 / 1.03 |
| newer | 0.08 s | 3.71 / **4.07** | +2.4 | 2.28 / 2.40 | 2.84 / 3.02 | 1.67 / 1.77 |
| newer | 0.25 s | 1.51 / **1.60** | +0.7 | 1.26 / 1.36 | 1.20 / 1.30 | 1.09 / 1.20 |
| newer | 0.5 s | 1.25 / **1.37** | +0.3 | 1.16 / 1.35 | 1.17 / 1.23 | 1.11 / 1.16 |
| newer | 1 s | 1.22 / **1.35** | −0.2 | 1.21 / 1.36 | 1.13 / 1.21 | 1.07 / 1.19 |
| newer | 2 s | 1.12 / **1.37** | −0.7 | 1.13 / 1.33 | 1.05 / 1.19 | 1.07 / 1.15 |

(The band below 0 dB at the long ramps is the larger bore's own sound: the engine after the change is not the engine
left alone.)

**The rule, applied** (stated at 16:36Z, before the table):
- **Older:** B = 1.5 × 1.23 = 1.85. The warm typed worst is 7.57, 3.63 and 2.53 at 0.08, 0.25 and 0.5 s, all over B,
  and 1.34 at 1 s, under B. Dragged at 1 s: 1.38. So **1 s**.
- **Newer:** B = 1.5 × 1.37 = 2.06. 4.07 at 0.08 s is over B; 1.60 at 0.25 s is under B. Dragged at 0.25 s: 1.36. So
  **0.25 s**.
- The answer is two ramps by model: 0.25 s on the newer exhaust (every one of the 31 archetypes) and 1 s on the older
  (192 of the library's files).

**My predictions against it:**
- Older, warm, typed: 0.08 s 6 to 10 (7.57), 0.25 s 3 to 5 (3.63), 0.5 s 2 to 3 (2.53), 1 s 1.3 to 2 (1.34) and 2 s
  1.0 to 1.3 (1.23): all held.
- **Newer, warm, "under 1.5 at every ramp": wrong** at 0.08 s (4.07) and at 0.25 s (1.60). My earlier "nothing
  depends on the ramp down to 0.08 s" on the newer exhaust was a cold engine's and a different drive. It does not hold
  warm and typed, and it is withdrawn.
- Cold, older, at 0.25 s: 1.73 / 1.76, as before.

**Against VER-F's early figure** (older, warm, 0.25 s: median 2.39, worst 4.56, band +5.7 to 6.1 dB):
- The medians agree (2.39 and 2.39).
- VER-F's worst (4.56) is over mine (3.63). VER-F's denominator is the larger, so the cause is more likely the moments
  than the reading.
- VER-F's band rise is three times mine (+1.8 dB). My band is the energy over 1.5 s after the write, so a short tick
  is diluted in it. VER-F's window is not known to me. Both readings rank the ramps the same way.

**What this asks of `sim/`** (the lead's ruling, not mine to take): one ramp cannot serve both models. Under this rule
the older exhaust's ramp is 1 s and the newer's 0.25 s. That is a change to `pipesGlide` (the ramp's length chosen by
`Exhaust::wanted()`), so the `sim/` patch-id moves and VER-F's read of the ramp would need redoing. Then the older case
goes warm with its bound from these warm runs, and the refile carries the number the table gives.

## 7. The rate law, measured with VER-F's drives (24 Dec, the lead's hypothesis of 17:13; scratch, nothing filed)

**The law, in a scratch sim** (`docs/handoffs/data/n1-ramp-law-scratch.diff`): each new target's length is
clamp(|target − x| / x / rate, least, 2 s), held along its cubic. Rates come from the warm +12 % column: bore +12 %
moves the pipes +10.7 % (kPipe = scale^0.45).
- Newer: least 0.25 s, rate 0.43 per s.
- Older: least 1 s, rate 0.107 per s.

So +30 % (pipes +26.6 %) takes 0.62 s on the newer and the 2 s cap on the older. The field's largest step, to 250 mm
(+203 %), takes the 2 s cap on both.

**Drives:** warm, first.json, the same 20 moments; typed (one write), dragged (over 1 s) and VER-F's wheel (8 equal
notches of the whole change, 10 a second). Each is read over the louder of the engine left alone and the engine it
becomes (started at the new bore, the same moment). Raw lines are in `data/n1-ramp-law.txt` (the law) and
`data/n1-ramp-law-tip2s.txt` (the tip's constant 2 s, the same drives).

| model | change | law: typed / dragged / wheel (worst) | tip's 2 s: typed / dragged / wheel |
|---|---|---|---|
| newer | +12 % | 1.29 / 1.10 / 1.22 | not run |
| newer | +30 % | 1.34 / 1.63 / 1.67 | 1.29 / 1.05 / 1.03 |
| newer | +203 % | 4.28 / 1.85 / 3.44 | **4.28 / 1.85 / 3.44** |
| older | +12 % | 1.19 / 1.23 / 1.18 | not run |
| older | +30 % | 1.68 / 1.21 / 1.54 | 1.68 / 1.26 / 1.26 |
| older | +203 % | 3.17 / 3.71 / 18.23 | **3.17 / 3.71 / 18.23** |

**What it says:**
- At the field's largest step, the tip's own 2 s ticks the same, to every digit. That includes the older wheel's 18.23,
  with 4 to 16 kHz up 15.8 dB. The law caps there at the tip's length, so this tick is not the ramp's. It is the tip's
  own, a separate source that a large bore change sets off however slowly the pipes move. My prediction (the tip ticks
  there too, the older wheel over 5) held. The source is not found yet. Candidates: the cylinder's own shape glide,
  and the valves, the masses and `sizesInPlace` re-run at 0.5 s while the shape still moves.
- At +12 % and +30 %, the law stays within 1.7 on every drive and both models, against the tip's 1.0 to 1.7. On the
  newer exhaust, the drag and the wheel at +30 % read 1.6 to 1.7 against the tip's 1.0. That is the price of following
  the hand at the 0.25 s least.
- The bounds of section 5 were drawn over the engine left alone, at +12 %. At +30 % the engine it becomes is itself 1.2
  to 1.3 times as loud, so those figures here are over the louder. The tip's +12 % on the louder basis was not run.
  It is owed before any bound is restated.

**Owed, beside the ruling:** the source of the large-step tick (the tip's own), which cannot be cured by any ramp
length up to 2 s; VER-F's arrival case; G's case's dependence on the length (section 4's correction: it reads 2.12,
3.15 and 3.31 at 0.25, 1 and 2 s).

## 8. The law, written: `n1-pipes-ramp-law.patch`, NOT FILED (24 Dec 18:0x; the lead's ruling of 18:00)

sha256 `7973a32f273ec196c57caf4ff9b7da7c958cde2f9c30617994d41304743c46f9`. Two commits over the tip a391343e and G's
a68ef04b: 6bd1591 (the refile with G's line) and 9fb8c02 (the law). Sim `aa6265f0`, builds `bc7f18e0`.
- `pipesGlide`: each new target's length is clamp(|change| / x / rate, least, 2 s), taken once and held along its
  cubic. The newer exhaust: `kPipesLeast` 0.25 s, `kPipesRate` 0.43 a second. The older: `kPipesLeastOlder` 1 s,
  `kPipesRateOlder` 0.107. Both cap at `kPipesLongest`, 2 s. The two-ramp form is set aside.
- In a person's words, the price: on the newer exhaust, a drag or the wheel over a large change reads up to 1.6 to 1.7
  times the engine's own where today it reads 1.0. That buys following the hand in a quarter of a second where today
  takes two. **Corrected (VER-F, 18:36Z):** a small typed change (+12 %) does read worse than the tip on the newer
  exhaust, though under its bound: 1.62 against 1.16 by VER-F's moments and window, and 1.29 against 1.11 by mine. The
  way back from +30 % typed is the nearest to a bound of all: 2.04 against 1.35 (VER-F).
- `IntakeZeroTest` now also holds VER-F's two low breaks: the idle valve follows a stated throttle area (red under its
  break), and the plenum's pressure across a volume write stays within 3 % of an untouched step (measured 1.00009 and
  1.00409 untouched; red at 0.686 under the gas-kept break).

**For VER-F now:** the law in `sim/`, to measure with its own moments and window.

**Not in it yet (the refile):**
- The radiate cases restated warm at +12 % and +30 %, typed, dragged and by the wheel, over the louder basis. The
  bound for each model is 1.5 times the worst of the tip's own constant-2 s readings over those drives, stated at
  18:00Z before the tip's +12 % row on that basis ran. Each case should be red at the law twice as fast (rate × 2,
  least ÷ 2).
- VER-F's arrival case.
- G's case's drive mended to what is measured about its dependence on the length.
- The checks.

**The large step's tick** (bore to 250 mm, on the tip at 2 s): S1's, by the lead's ruling. My rows go with it.

## 9. The law measured on the mended Ramp; the bounds; G's case found (24 Dec 18:40Z)

**VER-F's Ramp mend, taken.** `Ramp::step` read the running cubic's place and rate with the length handed to it, which
under the law is the new target's. A retarget mid-ramp then read the old cubic wrongly and could drop its rate to 0 at
once. The Ramp now keeps the running cubic's own length (`len`, set where the cubic begins). Under a constant length
nothing changes. The two Engine fields the scratch law had (`pipeDur`, `tailDur`) are gone.

**The bounds, by the rule stated at 18:00Z.** The tip's own constant 2 s, warm, over the louder of the engine left
alone and the engine it becomes, worst of 20 moments (raw lines in `data/n1-ramp-tip2s-louder.txt`):
- newer: +12 % typed 1.11, dragged 1.07, wheel 1.09; +30 % typed 1.29, dragged 1.05, wheel 1.03. So B = 1.5 × 1.29 =
  **1.93**;
- older: +12 % 1.09, 1.11, 1.20; +30 % 1.68, 1.26, 1.26. So B = 1.5 × 1.68 = **2.52**.

**The law and the law twice as fast** (rate × 2, least ÷ 2), on the mended Ramp, the same drives (raw lines in
`data/n1-ramp-law-mended.txt`):

| model | change | the law: typed / dragged / wheel | twice as fast | its bound |
|---|---|---|---|---|
| newer | +12 % | 1.29 / 1.10 / 1.22 | **2.36** / 1.49 / 1.65 | 1.93 |
| newer | +30 % | 1.41 / 1.62 / 1.84 | **2.47 / 2.96 / 2.72** | 1.93 |
| older | +12 % | 1.19 / 1.23 / 1.18 | 2.24 / 1.34 / 1.51 | 2.52 |
| older | +30 % | 1.68 / 1.27 / 1.55 | 1.85 / 1.76 / 1.76 | 2.52 |

- The law is green on every drive and both models.
- Its thinnest margin is the newer wheel at +30 %: 1.84 against 1.93, 5 %. The mended Ramp moved it up from the
  scratch's 1.67.
- The law twice as fast is red on the newer exhaust: at +12 % typed, and at +30 % on every drive.
- **On the older exhaust the law twice as fast is NOT red.** Its worst is 2.24 against 2.52. So the older model's
  cases cannot tell the law from the law twice as fast, and they do not hold its number. That is said here and
  nothing is tightened (the lead's ruling of 18:01). The older bound is wide because the tip's own +30 % typed reads
  1.68.

**G's case, found (the lead's ruling of 18:07).** The case's drive was not what it said, as the lead's (c) put it. The
engine runs at 96 kHz inside (`engine.fm`:430), so its control step (16 of its own samples) is 8 host samples at 48
kHz. The drive wrote the ramps' `s` once per 16 host samples, which is two control steps. The step between fell where
the engine's own ramp length put it: a 3 kHz sawtooth in the geometry, different at each length. How it was found:
- ramps owned from their first step: the diameters bit-identical at every logged step, yet the output different in
  that first step;
- no bounds violation with the checks on;
- not the compiled code.

Driven one control step at a time, the case reads 1.99, 2.01 and 1.99 at 0.25, 1 and 2 s, and 13.13 (red against 6)
with the half out. The 2.12, 3.15 and 3.31 were readings of the sawtooth. Nothing in `sim/` reads the ramp's length.

## 10. `g-solve-open-older-held-v2.patch` (24 Dec 18:5x; the lead's ruling of 18:37): G's case with its drive's stepping put right

sha256 `005a3ebdcbd78b364edd4e3a3a4600e817878fbeb84de1a37d3b065f1b113c68`. It is one commit, in a68ef04b's place in the
round (after `c-hunt-census` d1a03170). Tests only: `tests/sim/exhaust/RadiateTest.cpp`. It is G's case exactly, on the
tip's own constant 2 s, with only the drive's stepping changed:
- the speed drive plays chunks of 8 host samples, which is one control step (16 of the engine's own at its 96 kHz),
  where v1 played chunks of 16;
- it advances the tail (speed − 1) × 8 / 48000 s each chunk, where v1 used 16 / 48000;
- the comment says why.

v1 advanced the tail once in two control steps, unevenly (15 to 1), a 3 kHz sawtooth of the drive's own. The case read
that: 3.31 with the half, 26.22 without. v2 reads 1.98 with the half (bound 6, G's) and 13.14 without (red). No bound
was redrawn.

**Checks:** the exhaust binary's default cases (`~[nightly]`) on the tip with v2, and on the tip with `s1-guard-bounds`
and v2. Of the round's patches before G's, only the guard's touches `sim/`, and none touches the exhaust's tests.
Both done: 45 of 45 test cases and 64249 assertions on each, the guard's base at sim 45adf5c7. G: GO, by reading (18:44Z).
The lead: in the rehearsed tree of the round in a68ef04b's place, the exhaust's default entries 41 of 41; the round's 40th.

## 11. `n1-pipes-ramp-law.patch` over v2, NOT FILED (24 Dec 18:46Z), for X's judge and VER-F's hand

sha256 `fb978da24db5467be0fc58ddad194b258a03f6ff2a577d50a8be8845ec4e08da`. One commit (600555b) over the tip a391343e
and `g-solve-open-older-held-v2` (6f84f7a). Sim `6b3f8c0e`. It holds the law on the mended Ramp, which keeps its running
cubic's own length, and VER-F's corrected words in `engine.fm`. Its cases are the per-model form. The per-row form, the
two-sided geometry case and the sound's rows are to come in the refile.

**The exact drives, for X to play what VER-F and I played** (first.json; its own bore and stroke stated, 82.5 and 92.8
mm; warm: `warmEngine()` held each block from the start; on the bench at idle, the throttle 0; the key held the first
second; blocks of 512 host samples at 48 kHz):
- **Typed:** one write of the bore, × 1.30, at the block at 4.0 s + 0.0053 s × i (i = 0 to 19, the 20 moments).
- **Dragged over a second:** a write each block of 512 from that block, 94 writes, linear: the bore × (1 + 0.30 × n /
  94) at the n-th, n = 1 to 94.
- **The wheel:** 8 equal notches of the whole change, 10 a second. Notch j (0 to 7) is written at the first block at
  or after 4.0 s + 0.0053 i + 0.1 j, to the bore × (1 + 0.30 × (j + 1) / 8).
- **The two rows for X:** the newer exhaust (first's own), +30 %, dragged and by the wheel. My worst over 20 moments,
  over the louder of the engine left alone and the engine it becomes: dragged 1.62 and wheel 1.84 under the law (0.43
  a second); the tip 1.05 and 1.03. VER-F: 1.71 and 1.76; its tip 1.22 and 1.16.
- **At 0.3 a second:** one constant changed in `engine.fm` (`kPipesRate = 0.43f` to `0.3f`); nothing else.

## 12. The law's cases, as they stand in `n1-pipes-ramp-law.patch` (NOT FILED; 24 Dec 19:1xZ)

sha256 `cd2b4713de2b562587c0694a93165efedea5ac421b2494da82a443e4ac4760c1`. One commit (e9639d3) over the tip and v2. Sim
`6b3f8c0e`, the same as §11's; only the tests moved.

**The default tier holds the law by its geometry.** "After a typed bore the pipes arrive at the law's length, the
least's, the rate's or the cap's": warm, three sizes a model, each governed by its own term. Measured on the law
(the time from the step the target moved to the step the ramp stood on it):
- newer: +6 % (pipes +5.0 %), the least, 0.2500 s; +30 % (pipes +26.2 %), the rate, 0.6090 s; ×2.2 (pipes +102.6 %),
  the cap, 1.9998 s;
- older: +6 %, the least, 0.9997 s; +15 % (pipes +13.0 %), the rate, 1.2148 to 1.2150 s, the law's 1.2152; +30 %, the
  cap, 1.9997 s.

All within the tolerance. Each break is red where it should be:
- the rate doubled: the rate's sizes at 0.3045 s and 0.9998 s, and the caps at 1.19 and 1.22 s;
- the rate halved: 1.2177 s and 1.9995 s;
- the least halved: 0.1250 s and 0.4998 s.

**A known property, not a fault:** the ramp's own clock (`Ramp::step`'s `s += d16`, summed in float) may run early,
by up to (L / d) × ulp(L) / 2: 0.36 ms over a 1 s ramp, 1.4 ms over 2 s. Measured, it lands up to 0.3 ms early. The
case's tolerance is one control step plus that worst case, as a formula (the lead's ruling of 19:08). An integer step
count in `Ramp` would cure it and move every ramp's bits. It is not in this patch.

**The nightly holds the sound's reason, row by row.** A case a row, 13 rows, twenty moments each (254 samples, 5.3
ms, apart from 4.0 s, 0.10 s in all), about 13 minutes apiece. Each row is under 1.5 times the tip's own 2 s on the
same row:
- the newer: +12 % typed 1.66, dragged 1.61, wheel 1.64; +30 % typed 1.93;
- the older: +6 % typed 1.73; +12 % typed 1.63, dragged 1.67, wheel 1.80; +30 % typed 2.52, dragged 1.89, wheel 1.89.
- The newer's +30 % drag and wheel are over 1.5 times their tip row (1.62 against 1.58, 1.84 against 1.54). They are
  held under the model's 1.93 while X's judge reads them warm.
- Rows that cannot tell the law from the law twice as fast are held by the geometry's case: the newer +12 % dragged;
  the older +12 % dragged and wheel; the older +30 % on every drive.

**The default `[part-2]` entry** with the geometry case and G's takes 1 min 55 s of its 900. G's case on the law reads
2.01.

**The re-aim, shown alone** (the lead's ruling of 18:12; VER-F's reading of `Ramp::step`). first.json, the newer
exhaust, the bore typed ×2.2 at 4 s; its pipes' target moves at 4.5 s, onto a 2 s ramp. Mid-way a second write moves
the target again at 5.30 s. The pipes' diameter is logged every control step (raw lines in
`data/n1-reaim*.txt.gz`).
- **The same way on** (the second write ×2.4): before the mend, the rate per step jumps at the re-aim from 6.41e-6 to
  9.25e-6, a 44 % kink. The old cubic's rate was read with the new length. With the running cubic's own length kept, it
  goes on 6.4075e-6 to 6.4001e-6, and the largest change of rate within 3 steps of the re-aim is 7.5e-9, as anywhere on
  the ramp (3.0e-8). **Continuous in value and in rate.**
- **Back the other way** (the second write ×1.12, below where the pipes stand): in both, the rate goes from 6.41e-6 to
  zero at once. That is the Ramp's own clip of the carried rate toward the new target ("so the cubic never passes a
  target that holds still"). It is the same before and after the mend, and it is a kink in rate, not in value: a
  property of the Ramp since 23 Dec, not of the law. Whether a reversal should glide through zero is for the lead. It
  is not in this patch.

**X's judge on the two rows, warm** (the lead's ruling of 19:00: X's harness runs from a cold start, so its measure on
my warm renders decides). The newer exhaust, first.json warm, the bore +30 %, dragged over 1 s and by the wheel, at
each of my twenty moments. X's measure, as X gave it (19:04Z) and as `tests/sim/combo/Combo.cpp` has it, copied into a
scratch probe:
- flip windows 0.3 s long from each 0.1 s step, from the first write to 0.25 s after the last;
- in each window, the worst sample of either channel's step profile, and its `excessAt` over its ±4 firing periods,
  the firing rate from `engine.speed` / π;
- the worst window's excess.

The bound is 1.76 times the median over 20 reference copies: no write, the air nudged 0 and ±0.005 to ±0.045 K and
+0.05 K around 293.15 K. Each row is judged by the median of 5 copies (dT 0, −0.07, −0.03, +0.03, +0.07 K). Raw lines are
in `data/n1-ramp-judge-warm.txt.gz`.

| row | the tip's 2 s | the law at 0.43 | at 0.30 |
|---|---|---|---|
| dragged: the median over moments / the worst moment, as a share of the bound | 0.543 / 0.561 | 0.540 / 0.561 | 0.541 / 0.561 |
| by the wheel | 0.544 / 0.576 | 0.539 / 0.569 | 0.538 / 0.574 |

No moment is over 0.85 of its bound. Warm as cold (X's 0.57 to 0.58), the judge hears the law's drag and wheel as it
hears the tip's: each row reads what a row identical to its reference reads. So by the lead's ruling the law at 0.43 a
second is final, and these two rows are its stated price. They are over 1.5 times their own tip row by the corner's
measure, and passed by the judge, warm.

## 13. CORRECTION (24 Dec 20:22Z; S1's reading of 20:23): the Ramp mend was missing from the file

`n1-pipes-ramp-law.patch` as pushed at 18:46 (fb978da2) and 19:13 (cd2b4713), and the 7973a32f before them, did **not**
contain VER-F's Ramp mend. `module Ramp` was untouched (no `len`; `step()` read the running cubic with the `dur` handed
to it), and the two Engine fields `pipeDur` and `tailDur` were still there. §9 said they were gone; for the file they
were not.

**How:** I wrote the mend into my working tree uncommitted. A `git checkout -- sim` there, which restored the sim after
each scratch variant, then wiped it. I copied that tree's `engine.fm` into the law's tree later.

**What it touches:**
- Measured figures: none. The sim copies the rows were measured on carry the mend. That covers the law's sound rows, the
  law twice as fast, X's judge warm (at 0.43 and 0.30) and the re-aim shown alone.
- Run on the file's tree before this correction: the geometry case, VER-G's three, the fuzz and `[guard]`, and the
  first readings. All typed except the fuzz. A typed change has one target and one length, so it cannot show the
  mend. The fuzz and the rest are run again anyway.

**Now:** sha256 `c1a6a59c3dace5925552cd0c12adadbaf028e6a366ba7587da5d9db179cb3bc2`, one commit (617c011) over the
tip and v2, sim `d4d7ee42`. Its `engine.fm` has the same code as the measured sim, every line; only comments differ (VER-F's
words). All of the refile's checks are run again on it.

## 14. The file moves again: a ramp at rest holds `len` 0; the re-aim case; the window's tree (25 Dec 00:00Z to 03:00Z)

**Why it moved:** my own tier on `d4d7ee42` found it. In "geometry in place: … to the bit lands on the fresh start's
engine", `fPipeD.len` and `fTailD.len` read 0.25 in place against 0 fresh. A finished Ramp set `from`, `rate0` and `s`
back to rest but left `len` at its last length; `reset()` gives 0. The mend is in the simulator (`len = 0.0f` at the
ramp's end), not a name in the test. With it goes the re-aim case (default tier, `[part-2]`): a bore moved twice the same
way, the second mid-ramp. Its rate must carry across the re-aim: the step's change of rate near the re-aim under twice
that elsewhere. It reads 95.5 times on the file without the Ramp mend (`6b3f8c0e`), red; 0.33 times on the file, green.

**On the way:** one commit, f44e132, over 6f84f7a (the tip a391343 and v2), `sim` `7ab02427`, clean (sha256
`864d33c5…0a3d`, not pushed). Its tree is cfd0cfc's (617c011, then the `len` line and the re-aim case), folded so the
file is one commit. The file pushed now is that commit moved over the window's tree (§14.3).

### 14.1 Nothing heard moves between `d4d7ee42` and `7ab02427` (shown, the lead's 22:08)

One `tee-render` binary, `--build first`, warm, the newer exhaust, the bore +30 % at 4 s, 9 s at 48 kHz in blocks of
512. Only `--sim` differs: `git archive` of 617c011:sim and cfd0cfc:sim.

| Render | `d4d7ee42` | `7ab02427` |
|---|---|---|
| typed (one write) | `9b70bcac…89ae1` | `9b70bcac…89ae1` |
| dragged (94 writes, 1 s) | `324d400b…44985` | `324d400b…44985` |
| control: `7ab02427` with `kPipesRate` 0.30, typed | | `b58b36be…` (differs: `--sim` takes effect) |

The scenarios and the full hashes: `docs/handoffs/data/n1-ramp-audio-equal.txt`.

The tail moved 0.0500 → 0.0631 m in both, so the ramp ran. **So every sound figure and X's measure taken on
`d4d7ee42` (§11–§13) stands for `7ab02427` as it is.** Only the cases, the census and the tier needed the new tree.

### 14.2 The checks on `7ab02427` (cfd0cfc, `git status` clean)

| Check | Result |
|---|---|
| exhaust `[engine][part-2]~[nightly]` | 12/12 (the eleven and the re-aim) |
| G's case (v2) | 2.01 times the engine's own |
| intake size set back to 0 | 68/68 assertions |
| exhaust `~[nightly]`, `--order decl` and `--order rand --rng-seed 1224` | 47/47 both |
| G's case with the older half out | 13.12, red as it must be |
| the older ramp at 0.25 s and at 2 s | 1.99 and 1.99 |
| census (`[.simhash]` parts, tip against law) | 0 of 311 lines differ |
| default tier (`ctest -LE nightly`) | 1052/1053; the one red `host.sim.bakes`: the V12's tables stale against the new sim (keys only, P's 23:21 measure) |
| the 13 nightly sound rows | 13/13 |

Over the guard (s1-guard-bounds over cfd0cfc, local 9445a29, `sim` `903b60ff`, clean): `[guard]` 11/11; the six
nightly fuzz cases 6/6.

**The fuzz's one red on 617c011 over the guard** (`sim` `41f3b3c2`): random seed 221 cost 4.13 R against the bound of
4, while four sound rows held the cores. Alone, seeds 200 to 249: 221 reads 1.93 R on the guard base without the law
(gv2g, `sim` `45adf5c7`) and 1.95 R with it (`903b60ff`). I predicted near 4 on both; **wrong**: the 4.13 was the load.
The law's share is 1 %, within the timing's noise.

### 14.3 Over the window's tree (the lead's 23:21)

The window's tree: the branch's tip d3b9745 and, by plain `git am` in the lead's order, the thirteen (s1-guard-bounds
04e6dd49, s1-cam-events b80186d3, s1-cam-maps-smoothed b02bee01, c-cam-both-lobes bffe3159, p-cams-spark-again c712867c,
c-spark-no-table bdc38969, p-cams-still-knocking 67cd8844, heat-coolant 755552d3, heat-diesel-noise 6cb1631d,
v-compression-brake-out 2353d772, h2-idle-law 86e949b1, d-neutral-paddle 6e1060fe, h2-continuous-lift fe85b868), then
v2 (005a3ebd): e7917a3, `sim` `a892f255`. h2-continuous-lift on the tip now reads 1cd44211 (H2's 638d985 at 23:31,
after the lead's read): the two differ in the commit message and a build's notes only, nothing under `sim/` and nothing
the rows read.

**The file goes plainly over it.** Of the fourteen, only v2 touches `tests/sim/exhaust/RadiateTest.cpp`; the hunk P
found failing at :72 is the file with v2 absent. Over e7917a3 the law's diff equals the one over 6f84f7a, index and
`@@` lines aside.

**The rows' tip column moved with the window** (heat-coolant's warm state and H2's idle: every row is warm, at throttle 0).
Measured there (e7917a3's `sim`, `a892f255`), and the law over it (01cf9f1, `sim` `f3a509ba`), the same binary:

| Row | Model | Move | Tip's 2 s, plain tip (24 Dec) | Tip's 2 s, window | Law, plain tip (`7ab02427`) | Law, window (`f3a509ba`) | Bound (1.5 × window tip) |
|---|---|---|---|---|---|---|---|
| 1 | newer | +12 % typed | 1.11 | 1.15 | 1.30 | 1.31 | 1.72 |
| 2 | newer | +12 % dragged | 1.07 | 1.10 | 1.10 | 1.15 | 1.65 |
| 3 | newer | +12 % wheel | 1.09 | 1.13 | 1.22 | 1.13 | 1.69 |
| 4 | newer | +30 % typed | 1.29 | 1.18 | 1.41 | 1.44 | 1.77 |
| 5 | newer | +30 % dragged | 1.05 | 1.04 | 1.62 | 1.67 | held at 1.93 |
| 6 | newer | +30 % wheel | 1.03 | 1.03 | 1.84 | 1.82 | held at 1.93 |
| 7 | older | +6 % typed | 1.15 | 1.01 | 1.09 | 1.00 | 1.52 |
| 8 | older | +12 % typed | 1.09 | 1.15 | 1.19 | 1.24 | 1.72 |
| 9 | older | +12 % dragged | 1.11 | 1.12 | 1.22 | 1.27 | 1.68 |
| 10 | older | +12 % wheel | 1.20 | 1.14 | 1.18 | 1.12 | 1.71 |
| 11 | older | +30 % typed | 1.68 | 1.73 | 1.68 | 1.73 | 2.59 |
| 12 | older | +30 % dragged | 1.26 | 1.35 | 1.27 | 1.27 | 2.03 |
| 13 | older | +30 % wheel | 1.26 | 1.37 | 1.55 | 1.66 | 2.06 |

I predicted the tip's column would move under 0.1: **wrong for three rows** (7 by 0.14, 4 by 0.11, 13 by 0.11). The law
is under 1.5 times the window's column on every judged row; rows 5 and 6 are still over 1.5 times theirs and stay held
at 1.93, where X's judge is asked again on the final tree. G's case (v2) reads 1.94 on the window (the engine's own
corner 0.000156 there, 0.000154 on the plain tip).

**The final file:** one commit, 71ee79e, over e7917a3; the window's column in the rows' table (tests only), `sim`
`f3a509ba`, clean. sha256 `19da62b5799641b268ba7b25b32b7510cf576bee4bf167d5fddb60ce60e11f98`.

### 14.3a The moved rows: stable, or a draw of their own scatter? (30 Dec 09:45Z; the lead's ruling of 09:29)

The tip's own 2 s on the window's tree (e7917a3, `sim` `a892f255`), the filed test binary, three times. Then the
twenty moments' grid moved by a third and by two thirds of its 5.3 ms step (a scratch build reading the grid's start
from the environment; put back after, the tree clean):

| Row | Three runs | Grid +1.77 ms | Grid +3.53 ms | Moved from 24 Dec's |
|---|---|---|---|---|
| 4 (newer +30 % typed) | 1.18, 1.18, 1.18 | 1.18 | 1.18 | 0.11 |
| 7 (older +6 % typed) | 1.01, 1.01, 1.01 | 1.01 | 1.01 | 0.14 |
| 13 (older +30 % wheel) | 1.37, 1.37, 1.37 | 1.29 | 1.33 | 0.11 |

The runs are the same to the digit: the drive has no seed. I predicted the grid would move each row by up to 0.1:
right for row 13 (by 0.08), **wrong for rows 4 and 7**, which do not move at all. So rows 4 and 7 moved with the
tree, not by their scatter. Row 13 moved about as far as its own grid scatter. The law's row 13 (1.66) is under 1.5
times even its lowest grid figure (1.94).

### 14.3b The rows on distinct blocks: ROWS 5 AND 6 RED (30 Dec 11:23Z; VER-F's verdict, the lead's ruling of 10:43). NOT FILED

**What §14.3 and §14.3a got wrong.** The twenty moments were 5.3 ms apart, but a write lands on a block of 512 samples
(10.7 ms): they fell on ten blocks, 375 to 384, each twice (VER-F). The grid moved by a third and two thirds of a step
gave the same ten, so §14.3a's "rows 4 and 7 do not move" showed nothing: they could not.

**Now** (tests only, `docs/handoffs/patches/n1-pipes-ramp-law-rows-NOT-FILED.diff`, sha256 `4ad75456`, over the law
rebased on the restated click case, db8af66): moment i at block 375 + 16 i (sixteen blocks, 0.17 s, apart: a turn-pair at
750 rpm is fifteen), each required distinct; each run 5 s past its moment. Both columns from the same twenty moments,
each row's worst of the even and of the odd moments printed (its own scatter).

The tip's column on the window's tree (`sim` `a892f255`), read first, and the bounds it gives, stated before the law's
column was read; then the law's (`sim` `f3a509ba`):

| Row | Tip (even / odd) | Bound | Law (even / odd) | |
|---|---|---|---|---|
| 1 newer +12 % typed | 1.12 (1.12 / 1.10) | 1.68 | 1.57 (1.57 / 1.55) | green; **thin**, see below |
| 2 newer +12 % dragged | 1.19 (1.11 / 1.19) | 1.79 | 1.17 | green |
| 3 newer +12 % wheel | 1.13 (1.11 / 1.13) | 1.70 | 1.21 | green |
| 4 newer +30 % typed | 1.39 (1.32 / 1.39) | 2.09 | 1.57 | green |
| 5 newer +30 % dragged | 1.17 (1.17 / 1.13) | held 1.93 | **2.01** (1.56 / 2.01) | **RED** |
| 6 newer +30 % wheel | 1.16 (1.08 / 1.16) | held 1.93 | **2.00** (1.79 / 2.00) | **RED** |
| 7 older +6 % typed | 1.17 (1.15 / 1.17) | 1.76 | 1.37 | green |
| 8 older +12 % typed | 1.41 (1.41 / 1.20) | 2.12 | 1.64 | green |
| 9 older +12 % dragged | 1.17 (1.17 / 1.10) | 1.76 | 1.20 | green |
| 10 older +12 % wheel | 1.31 (1.14 / 1.31) | 1.97 | 1.19 | green |
| 11 older +30 % typed | 1.73 (1.73 / 1.67) | 2.60 | 1.73 | green |
| 12 older +30 % dragged | 1.38 (1.38 / 1.30) | 2.07 | 1.49 | green |
| 13 older +30 % wheel | 1.42 (1.37 / 1.42) | 2.13 | 1.60 | green |

**Rows 5 and 6 are red.** The two held rows read 2.01 and 2.00 against the held 1.93; on the ten doubled blocks they read
1.67 and 1.82, on VER-F's forty consecutive blocks 1.81. The 1.93 is a ruling, not mine to move; X's judge on these two
rows on `f3a509ba` is running. This waits for the lead.

**Row 1 is thin.** On these moments 1.57 against 1.68 (0.11 under). Its own even/odd scatter is 0.02, but across moment
sets it has read 1.31 (the ten doubled blocks), 1.57 (these twenty) and 1.66 (VER-F's forty): a spread of 0.35, more
than its margin. So it is a row the next tree can turn red, and I say so now.

**VER-F's LOW, mended in the same diff.** The arrival case gains the way back: the bore typed down from the larger
engine, 30 % on the newer (the pipes shrink 27.2 %: the law's 0.633 s by the rate) and 15 % on the older (13.3 %:
1.243 s by the rate); on the law 0.6325 s and 1.2428 s, green. The break "the pipes shrink at the least whatever the
change" reads 0.250 s and 0.9998 s: red on both. (I predicted the pipes would shrink 14.8 % for 30 %: wrong; they follow
the bore near its 0.9 power here, the displacement's 0.45.) The two stale names (`kPipesSettle`,
`kPipesSettleOlder`, RadiateTest.cpp:76 and :303) are restated.

### 14.3c The newer rate, chosen by the lead's rule of 11:48 on the worst of twenty (30 Dec 12:3xZ): 0.30 a second. REPLACED by §14.3d (the ruled statistic)

**The price, first** (the owner asked that the pipes follow the hand faster; this is what it costs). The newer
exhaust's pipes at 0.30 a second: a +30 % bore (the pipes 26.2 %) in 0.87 s (0.61 s at 0.43; today's tip 2 s); +12 %
(some 10.6 %) in 0.35 s; every change under some 7.5 % of the pipes (a bore under some +8.5 %) at the least, 0.25 s;
the cap, 2 s, from a 60 % change of the pipes (a bore some +70 %). Still twice as fast as today's 2 s on a large drag.

**The rule, stated by the lead before the measure:** the fastest of 0.36, 0.33 and 0.30 at which rows 5 and 6 sit under
1.5 times the tip's own with room larger than their own scatter (the even and odd moments' difference, and the spread
between two sets of twenty), and VER-G's high band under 3 dB at every block with half a dB to spare.

Two sets of twenty distinct blocks: A at 375 + 16 i, B at 383 + 16 i (a scratch binary reading B's offset from the
environment, not filed). The tip's own (`sim` `a892f255`): row 5 1.17 on A and on B; row 6 1.16 on A, 1.11 on B. Each
rate a scratch copy of the law's `sim` with `kPipesRate` alone changed.

| Row (bound, 1.5 × the tip's own on A) | Rate | A (even / odd) | B (even / odd) | Scatter | Room | |
|---|---|---|---|---|---|---|
| 5 newer +30 % dragged (1.755) | 0.36 | 1.67 (1.56 / 1.67) | 1.60 (1.49 / 1.60) | 0.11 | 0.08 | no |
| | 0.33 | 1.62 (1.34 / 1.62) | 1.45 (1.40 / 1.45) | 0.28 | 0.13 | no |
| | **0.30** | 1.51 (1.41 / 1.51) | 1.40 (1.31 / 1.40) | 0.11 | 0.24 | **yes** |
| 6 newer +30 % wheel (1.740) | 0.36 | 1.64 (1.56 / 1.64) | 1.51 (1.51 / 1.47) | 0.13 | 0.10 | no |
| | 0.33 | 1.51 (1.51 / 1.44) | 1.58 (1.58 / 1.49) | 0.09 | 0.16 | yes |
| | **0.30** | 1.44 (1.44 / 1.39) | 1.45 (1.43 / 1.45) | 0.05 | 0.29 | **yes** |

Rows 1 to 4 pass at all three rates with 0.30 or more of room: row 1 1.38, 1.33, 1.38 (bound 1.68); row 2 1.20 (1.785);
row 3 1.21 (1.695); row 4 1.45, 1.43, 1.45 (2.085). **Row 1 moves**, against the expectation that the least sets it:
its +12 % moves the pipes some 10.6 %, which at 0.43 asked 0.247 s (the least, by a hair) and at 0.30 asks 0.35 s; it
reads 1.57 at 0.43 and 1.27 to 1.38 at the slower rates.

Predicted before the run (VER-G's 0.36 and 0.30 figures): rows 5 and 6 at about 1.67 / 1.64 at 0.36 and 1.51 / 1.44 at
0.30: right.

**So 0.30 by the rule**, waiting on VER-G's high band at 0.30 at every block (its 0.36 read +2.4 and +1.6 dB).

### 14.3d The newer rate on the ruled statistic, the third worst (30 Dec 13:2xZ; the lead's ruling of 12:00): 0.33 a second on one seed. FALLS to seeds (§14.3e): 0.30

**The price, first.** The newer exhaust's pipes at 0.33 a second: a +30 % bore (the pipes 26.2 %) in 0.79 s (0.61 s at
0.43, 0.87 s at 0.30; today's tip 2 s); +12 % (some 10.6 %) in 0.32 s; every change under some 8.3 % of the pipes at
the least, 0.25 s; the cap, 2 s, from a 66 % change of the pipes. Two and a half times as fast as today's 2 s on a large
drag.

**Why the choice changed from §14.3c.** §14.3c read the worst of twenty. The lead then ruled VER-F's statistic (12:00):
a row is held by the **third worst** of its twenty, within 1.5 times the tip's own third worst on the same moments, and
by its worst, a looser second line, within twice the tip's own worst. On that statistic 0.33 clears where on the worst
it did not; so by the same rule (the fastest of 0.36, 0.33, 0.30 that clears with room over its scatter) the rate is
0.33. The tip's column was read first, again, on the same twenty moments (A, 375 + 16 i) and on a second twenty (B,
383 + 16 i): the tip's own third worst for rows 5 and 6 is 1.074 and 1.077, so their bounds are 1.611 and 1.615 (tighter
than the worst gave).

Rows 5 and 6 (scatter: the larger of the even and odd moments' second worst apart, on A and on B, and A's third worst
against B's; room: the bound less the larger of A's and B's third worst):

| Row (bound) | Rate | Third worst A / B | Worst A / B (line) | Scatter | Room | |
|---|---|---|---|---|---|---|
| 5 newer +30 % dragged (1.611) | 0.36 | 1.564 / 1.489 | 1.672 / 1.602 (2.340) | 0.129 | 0.047 | no |
| | **0.33** | 1.343 / 1.392 | 1.620 / 1.451 | 0.049 | 0.219 | **yes** |
| | 0.30 | 1.289 / 1.316 | 1.509 / 1.401 | 0.046 | 0.295 | yes |
| 6 newer +30 % wheel (1.615) | 0.36 | 1.472 / 1.450 | 1.639 / 1.513 (2.328) | 0.022 | 0.143 | yes |
| | **0.33** | 1.441 / 1.471 | 1.510 / 1.576 | 0.109 | 0.144 | **yes** |
| | 0.30 | 1.363 / 1.434 | 1.444 / 1.455 | 0.102 | 0.181 | yes |

Rows 1 to 4 clear at all three rates with 0.30 or more of room (row 1's third worst 1.353, 1.257, 1.232 at 0.36, 0.33,
0.30, for 1.653). The older rows 7 to 13 do not depend on the newer rate; on the third worst every one clears with room
over its scatter (the least room row 8's 0.359 over 0.155). Every row's worst is under its line by 0.6 or more. The
whole table, all thirteen rows, both sets, all three rates: `docs/handoffs/data/n1-ramp-rate-third-worst.txt`.

**Waiting on:** VER-G's high band at 0.33 at every one of the twenty blocks (under 3 dB with half a dB to spare; its
0.36 read +2.4 and +1.6). If it does not clear, the rule falls to 0.30, which clears here with more room.

### 14.3e Seeds, not only moments (30 Dec 13:5xZ; HEAT's method, `heat-seeds.md`; the lead's 13:08): 0.30 it is

Every run of a build draws from one random stream (`noise.rs`, 123456789 at init), so §14.3c and §14.3d's two sets of
moments were one seed. Rows 5 and 6 again at the same twenty moments (A), on four more seeds (1 + 1000003 k, k = 1 to
4, written after the reset and before the first block; the three renders of a moment, the engine left alone, the
engine it becomes and the moved one, on the same seed: A against B), the tip and the law at 0.30 and at 0.33. The third
worst of twenty, by seed (the default, then k = 1 to 4):

| Row | | default | 1 | 2 | 3 | 4 | Seed spread | Room (§14.3d) |
|---|---|---|---|---|---|---|---|---|
| 5 | tip | 1.074 | 1.013 | 1.003 | 1.132 | 1.042 | 0.129 | |
| | law 0.30 | 1.289 | 1.194 | 1.233 | 1.344 | 1.420 | 0.226 | 0.295 |
| | law 0.33 | 1.343 | 1.231 | 1.336 | 1.415 | 1.499 | **0.268** | **0.219** |
| 6 | tip | 1.077 | 1.056 | 0.993 | 1.010 | 1.014 | 0.084 | |
| | law 0.30 | 1.363 | 1.246 | 1.265 | 1.354 | 1.310 | 0.117 | 0.181 |
| | law 0.33 | 1.441 | 1.324 | 1.370 | 1.385 | 1.403 | 0.117 | 0.144 |

I predicted the seeds would move the rows less than the moments did (under 0.15): **wrong**, they move them 0.08 to
0.27. By the lead's test, at 0.30 the seeds move rows 5 and 6 by less than their room (0.226 for 0.295, 0.117 for
0.181): the rows stand as moments. At 0.33 they move row 5 by more than its room (0.268 for 0.219): 0.33 clears only by
its seed's draw. **So 0.30**, as the lead ruled at 13:08, and §14.3d's 0.33 falls.

**The click case on seeds** (`n1-click-against-control` cf07fbec, ten writes, a seed written into every run, the
control's and the drive's the same: the A against B pair it should be): green on all three, the most 1.31, 1.34 and
1.41 (the default 1.47), the bound 2.4; the control's own spread at most 1.17 to 1.27. Its margin (some 1.0) is many
times the seeds' spread (some 0.2): it stands as filed.

### 14.5 REFILED at 0.30 (30 Dec 15:1xZ; the lead's rulings of 11:48, 12:00 and 13:08). Its rows patch (47a2e195) REPLACED by §14.6

**The price, first:** the newer exhaust's pipes follow a +30 % bore in 0.87 s (0.61 s at the old 0.43; today's tip
2 s), a +12 % in 0.35 s, every change under some 7.5 % of the pipes at the least, 0.25 s; the cap, 2 s, from a 60 %
change of the pipes (a bore some +70 %). The older exhaust unchanged.

**Two files, over the window's order** (the tip, `n1-click-against-control` cf07fbec, the twelve; v2 has since landed on the tip, f278f3d4; then). Checked on 0258968 + click + the twelve + v2; at push the tip's sim is the same (`45adf5c7`) and both files go plainly over it, the click case and the twelve, to the same `sim` and the same exhaust and core tests to the byte:
- `docs/handoffs/patches/n1-pipes-ramp-law.patch`: the law with `kPipesRate` 0.30, its head comment restated (the rate's
  history, the price at 0.30, the cap at 60 %), and the arrival case's newer rate with it. One commit, `sim` `0a16b4c6`.
  sha256 `40d9d7c835ea66486fdee6fc9a12d66c2ca925455bb4f56f4e68d55e276ac978`. It replaces 19da62b5; the `sim/` part
  differs from it in the one constant and its comment.
- `docs/handoffs/patches/n1-pipes-ramp-law-rows.patch`: tests only, over the law: the nightly rows on distinct blocks,
  held by the third worst of twenty (1.5 times the tip's own third worst) and by the worst (twice the tip's own); the
  table from the tip's column on the window's tree, read first; the arrival case's way back; two stale names restated.
  sha256 `47a2e195a271b4f518889bc50e5bafbeb728c968aeb416595f79c50d0b6d544c`. It replaces the NOT-FILED diff 4ad75456.

**The checks, on the two over the window's order** (54adb2e, `sim` `0a16b4c6`, `git status` clean):

| Check | Result |
|---|---|
| exhaust `[engine][part-2]~[nightly]` | 12/12; the way back: newer -30 % 0.9067 s for the law's 0.9067 (the rate), older -15 % as before |
| G's case (v2) | 1.94 times the engine's own |
| intake size set back to 0 | 68/68 |
| exhaust `~[nightly]`, `--order decl` and `--order rand --rng-seed 1224` | 47/47 both |
| census (the window's base `a892f255` against the law) | 0 of 310 lines differ |
| `[guard]` | 11/11 |
| the 13 nightly rows | 13/13 (below) |
| default tier | 1058/1059; the one red `host.sim.bakes`, red on the window's base too (its keys) |
| the six nightly fuzz cases | 6/6 |

The rows (the third worst of twenty and its bound; the worst and its line): 1: 1.232 (1.653), 1.271 (2.244); 2: 1.137
(1.660), 1.170; 3: 1.127 (1.665), 1.207; 4: 1.320 (1.856), 1.393; 5: 1.289 (1.611), 1.509 (2.340); 6: 1.363 (1.615),
1.444 (2.328); 7: 1.237 (1.656), 1.367; 8: 1.428 (1.787), 1.641; 9: 1.168 (1.669), 1.199; 10: 1.160 (1.707), 1.185;
11: 1.551 (2.326), 1.735; 12: 1.307 (1.953), 1.491; 13: 1.323 (2.035), 1.602. The same to the digit as the scratch
runs of §14.3d and §14.3e on the same moments and seed.

**For the reviewers:** VER-F and VER-G the constant's hunk (`engine.fm`: `kPipesRate` and its comment; the arrival case's
`rate`); the rest of the law stands on their GO. S1's large size measured again on it; P's keys-only check again.

### 14.6 The rows REFILED as five seeds by four moments (30 Dec 15:5xZ; the lead's ruling of 14:07, VER-F's §64): `n1-pipes-ramp-law-rows.patch` 9303d706

§14.5's rows patch (47a2e195) was in the superseded form, twenty moments on one seed: VER-F found twenty moments of one
run worth some two draws, a whole run sitting high or low with its seed. It is replaced. The law (40d9d7c8, `kPipesRate`
0.30) stands as filed.

**The form.** Each row's twenty renders are five seeds (`noise.rs` = 1 + 1000003 k, k = 1 to 5, written after the reset
and before the first block, the same seeds in the tip's column and the law's) by four moments (blocks 375 + 16 i, i = 0
to 3). The third worst of the twenty within 1.5 times the tip's own third worst; the worst within twice the tip's own
worst. **Scatter**, as I state it here: the spread over the five seeds of each seed's worst of its four moments (a run's
seed-to-seed swing, which VER-F found is where the chance lies). **Room**: the bound less the law's third worst. The cost:
the same twenty renders a row as before.

The tip's column read first (window's base, `sim` `a892f255`); then the law (`sim` `0a16b4c6`); then the law at four
times its pace (both rates x4, both leasts and the cap /4: every length a quarter). The whole table:
`docs/handoffs/data/n1-ramp-rows-seeded.txt`.

| Row | Tip: third / worst | Bound / line | Law: third / worst | Scatter | Room | Room over scatter | x4 pace: third worst |
|---|---|---|---|---|---|---|---|
| 1 newer +12 % typed | 1.108 / 1.124 | 1.662 / 2.248 | 1.213 / 1.273 | 0.177 | 0.449 | yes | 3.434 red |
| 2 dragged | 1.009 / 1.039 | 1.513 / 2.078 | 1.253 / 1.291 | 0.195 | 0.260 | yes | 2.693 red |
| 3 wheel | 1.066 / 1.099 | 1.599 / 2.198 | 1.213 / 1.262 | 0.189 | 0.386 | yes | 2.990 red |
| 4 newer +30 % typed | 1.137 / 1.243 | 1.706 / 2.486 | 1.284 / 1.339 | 0.104 | 0.421 | yes | 3.855 red |
| 5 dragged | 1.034 / 1.158 | 1.551 / 2.316 | 1.217 / 1.354 | 0.209 | 0.334 | yes | 3.840 red |
| **6 wheel** | 0.993 / 1.009 | 1.490 / 2.018 | 1.283 / 1.366 | 0.222 | **0.207** | **NO, by 0.015** | 3.326 red |
| 7 older +6 % typed | 1.043 / 1.084 | 1.564 / 2.168 | 1.048 / 1.161 | 0.308 | 0.516 | yes | **1.513: not red by the third worst; red by the worst, 2.705 for its line 2.168** |
| 8 older +12 % typed | 1.151 / 1.207 | 1.727 / 2.414 | 1.202 / 1.297 | 0.196 | 0.525 | yes | 2.287 red |
| 9 dragged | 1.130 / 1.176 | 1.695 / 2.352 | 1.167 / 1.199 | 0.206 | 0.528 | yes | **1.700 red, by 0.005** |
| 10 wheel | 1.214 / 1.391 | 1.821 / 2.782 | 1.169 / 1.193 | 0.219 | 0.652 | yes | 2.504 red |
| 11 older +30 % typed | 1.491 / 1.521 | 2.237 / 3.042 | 1.491 / 1.521 | 0.135 | 0.746 | yes | 2.935 red |
| 12 dragged | 1.273 / 1.298 | 1.909 / 2.596 | 1.294 / 1.362 | 0.146 | 0.615 | yes | 2.505 red |
| 13 wheel | 1.296 / 1.378 | 1.944 / 2.756 | 1.312 / 1.400 | 0.168 | 0.632 | yes | 2.518 red |

**Said plainly, as the lead asked:**
- **Row 6 (the newer +30 % by the wheel) has less room than scatter:** 0.207 for 0.222. It is green, but a row the next
  tree or seed set can turn red. (Row 11 reads the same on the law as on the tip: its change asks more than 2 s, so the
  cap governs both.)
- **The break, four times the pace, over five seeds:** every row goes red, but **row 7 only by its second line** (its
  third worst 1.513 under the bound 1.564; its worst 2.705 over its line 2.168), and **row 9 by 0.005** on the third
  worst. On one stream VER-F found rows 7 and 10 the thinnest; over seeds it is rows 7 and 9.

**The checks on the refiled pair** (the tip, cf07fbec, the twelve, the law 40d9d7c8, these rows 9303d706; `sim`
`0a16b4c6`, clean): the 13 rows 13/13 on the committed tree, the figures above to the digit; part-2 12/12; G's case
1.94; `~[nightly]` declared 47/47. The tier, census, the second order, `[guard]` and the fuzz of §14.5 were on the same
`sim` and a tests tree that differs only in the nightly rows and the drive's seed parameter (0 by default: every other
caller as it was).

### 14.7 On the window's tree the newer rows no longer hear the rate: g-junction-step's bc07e8f6 (30 Dec 17:1xZ). NOT FILED, for the lead

**The tree.** b8aa4a4 and the lead's 23 by plain `git am` (each sum read from its file): `sim` `42261eba`, `tests`
`4d2df582`, P's to the hash. The law (40d9d7c8) and the rows (9303d706) go plainly over it: `sim` `abcf154b`.

**The rows there**, five seeds by four moments, the third worst of twenty (tip / the law at 0.30 / the law at 0.43 /
the law at four times its pace; the bound 1.5 times the tip's):

| Row | Tip | 0.30 | 0.43 | x4 pace | Bound | x4 red? |
|---|---|---|---|---|---|---|
| 1 newer +12 % typed | 1.049 | 1.099 | | 1.104 | 1.573 | no |
| 2 dragged | 1.017 | 1.013 | 1.013 | 1.040 | 1.525 | no |
| 3 wheel | 1.057 | 1.039 | | 1.092 | 1.585 | no |
| 4 newer +30 % typed | 1.145 | 1.173 | | 1.177 | 1.718 | no |
| 5 dragged | 1.099 | 1.103 | 1.116 | 1.119 | 1.648 | no |
| 6 wheel | 1.063 | 1.106 | 1.092 | 1.101 | 1.595 | no |
| 7 older +6 % typed | 1.065 | 1.107 | | 1.497 | 1.597 | by its worst only (2.568 for 2.242) |
| 8 older +12 % typed | 1.137 | 1.237 | | 3.083 | 1.706 | yes |
| 9 dragged | 1.153 | 1.157 | | 1.659 | 1.730 | **no** |
| 10 wheel | 1.120 | 1.191 | | 2.163 | 1.680 | yes |
| 11 older +30 % typed | 1.425 | 1.425 | | 3.060 | 2.138 | yes |
| 12 dragged | 1.326 | 1.286 | | 3.094 | 1.989 | yes |
| 13 wheel | 1.296 | 1.272 | | 2.889 | 1.944 | yes |

Rows 2, 5 and 6 over ten seeds (k = 1 to 10), every choice of five (252), both columns from the same choice: red at 0.30
in 0, **green at 0.43 in all 252** (the least room at 0.30 0.37 to 0.41). The newer rows hear neither rate nor four
times it.

**The cut.** The law at four times its pace, rows 2 and 6, at each cut of the window's commits with the law's `sim` part
over it: after heat-slow-states 2.636 / 3.567; after the exhaust walls and the Scope's case (c2a8b8d9) 2.577 / 3.633;
**with bc07e8f6** ("a size gliding moves what a junction and the open end see a sample", `g-junction-step`'s first)
**1.040 / 1.101**; and the same to the digit after every later commit to the window's end. So G's junction step takes
the newer exhaust's pipe moves out of what is heard at idle, and with it the reason the newer rate was slowed from 0.43
to 0.30 this morning (measured before bc07e8f6).

**For the lead:** (i) keep 0.30 as filed, the rows saying plainly that the newer ones hold nothing of the rate on this
tree; (ii) the owner's faster pipes back, the newer at 0.43 or faster, measured on this tree by the same rule; (iii)
rows 1 to 6 restated to hold something here. The older rows still catch the break but row 9.

### 14.8 What bc07e8f6 does, and what a person hears on the window's tree (30 Dec 17:2xZ; the lead's 16:56)

**By reading.** bc07e8f6 does not replace the ramp: the pipes' area still moves on the law's ramp each control step.
While an area moves, the junctions' impedance (`Duct::zJ`) and the open end's reflection and exit losses (`XEnd::design`)
were redesigned once a control step (16 samples) and stepped there; each now reaches that step's value over its 16
samples, a sample at a time. That staircase's corner is what the newer rows heard. So the size still reaches the
sound and the rate still sets how long; only the stair is gone. The older exhaust is untouched (the reference's own),
so its rows still hear the break.

**Measured on the window's tree with the law** (`sim` `abcf154b`, the arrival case, default tier, green): the newer's
pipes reach +30 % in 0.8727 s (the law's 0.8728), +6 % in 0.25 s (the least), +120 % at the 2 s cap, the way back from
30 % in 0.9067 s; the older's +15 % in 1.2148 s. Without the law every change takes 2 s: the pipes follow the hand
faster than today, as the owner ruled. The click case (drive against control, the corner, bound 2.4): worst 1.48 on the
law's tree, 1.35 on the window's base, the control's spread at most 1.17: the step is clean.

**The seeds and the engines (the lead's 16:22, 16:29, 16:31).** Every seeded figure of mine today (the rows' seeds, rows
5 and 6's four, the click case's three) was written after the reset and before the first block: another engine off the
line. The rows' unseeded "default" goes by `RadiateTest`'s `reset()`, `applyBuild`, `reset(rate, true)`: not the played
engine either. A drag of the bore on a running engine goes in place (`shapeInPlaceOk`): it does not configure, so it
redraws no cylinder; the rows' drags stay one engine.

### 14.9 The lead's ruling of 17:12 on §14.7: the newer rate chosen again, upward, on the 23

The hold on the window is lifted: bc07e8f6 took out the once-in-16-samples step the newer rows heard, by design. Not (i)
but (ii) and (iii) together: on the 23 a ladder for the newer exhaust, 0.43, 0.86, 1.7, 3.4 a second and at once (one
control step), each by VER-G's band on rows 5 and 6, the rows' statistic and the click case, on the played engine
(`reset(rate)` then `applyBuild`, heat free) and four of its moments, engines off the line beside; the fastest rung
under VER-G's line with its room is the rate; rows 1 to 6 restated to hold something on this tree; the older exhaust's
rate chosen separately on what still hears it, and a card for G's junction step on it. The law's sum 40d9d7c8 and the
rows' 9303d706 are then both replaced, on the 23, in the window after the tables'. Measuring now (§14.10, to come).

### 14.10 The ladder on the 23 (30 Dec 18:1xZ; the lead's 17:12): silent to 3.4 a second, a click at once

On the window's tree (the 23) with the law, the newer exhaust's rate at each rung (the least 0.25 s and the cap 2 s
as filed; "at once" the least one control step, 1/6000 s, and the rate unbounded). **The engine is the played one:**
`reset(48000)` then `applyBuild` (the application's order), the warm values written once before the first block and
then **free**; its five draws are the played engine itself and four other moments of it (the seed written after the
first block, the cylinders' biases kept). A scratch probe, not filed. The rows' statistic, the third worst of twenty,
the bound 1.5 times the tip's own (the tip: today's 2 s, the window's base):

| Row | Tip | 0.30 | 0.43 | 0.86 | 1.7 | 3.4 | at once | Bound |
|---|---|---|---|---|---|---|---|---|
| 1 newer +12 % typed | 1.087 | 1.091 | 1.082 | 1.082 | 1.082 | 1.082 | **111.5** | 1.631 |
| 2 dragged | 1.111 | 1.112 | 1.112 | 1.112 | 1.112 | 1.112 | **65.3** | 1.667 |
| 3 wheel | 1.103 | 1.144 | 1.144 | 1.144 | 1.144 | 1.144 | **71.9** | 1.655 |
| 4 newer +30 % typed | 1.165 | 1.165 | 1.294 | 1.256 | 1.284 | 1.284 | **351.0** | 1.748 |
| 5 dragged | 1.079 | 1.107 | 1.183 | 1.126 | 1.126 | 1.126 | **141.8** | 1.619 |
| 6 wheel | 1.092 | 1.112 | 1.092 | 1.120 | 1.120 | 1.120 | **172.6** | 1.638 |

The click case (ten writes, its own engine, drive against control, bound 2.4), its worst at each rung: the tip 1.35,
0.30 to 3.4 all 1.26 to 1.48; **at once 102.8** (`first`), 98.8 (the turbo four), 9.4 (the roadster's bore).

**What it says.** From 0.86 up, every change of these rows (up to a +30 % bore, the pipes 26 %) asks less than 0.25 s
and the least governs: so 1.7 and 3.4 are the least's figures, and the ladder shows that **a ramp of 0.25 s is not
heard and one control step is heard at once**. The newer exhaust's rate can go to 3.4 a second and beyond with nothing
heard here; what sets the pace now is the least. Not yet measured: VER-G's band on these rungs (asked of it by the
lead); the least between 0.25 s and one step (a ladder of its own: 0.125, 0.06, 0.03, 0.015 s), which is what says what
the least is for; and whether a ramp that short breaks anything else (the solve, the delay lines: the arrival case and
the default tier at the chosen least).

### 14.11 The least's ladder on the 23 (30 Dec 18:4xZ): silent at 0.125 s; a +30 % typed change first heard at 0.06 s

The same tree, engine and draws as §14.10 (the played engine, free, and four of its moments); the rate unbounded, so
every change takes exactly the least. The rows' third worst of twenty (bound 1.5 times the tip's own):

| Row | Tip | least 0.25 (3.4/s) | 0.125 | 0.06 | 0.03 | 0.015 | at once | Bound |
|---|---|---|---|---|---|---|---|---|
| 1 newer +12 % typed | 1.087 | 1.082 | 1.086 | 1.200 | **1.890** | **3.372** | **111.5** | 1.631 |
| 2 dragged | 1.111 | 1.112 | 1.136 | 1.146 | 1.295 | **1.962** | **65.3** | 1.667 |
| 3 wheel | 1.103 | 1.144 | 1.142 | 1.146 | 1.404 | **2.162** | **71.9** | 1.655 |
| 4 newer +30 % typed | 1.165 | 1.284 | 1.256 | **2.232** | **4.267** | **7.897** | **351.0** | 1.748 |
| 5 dragged | 1.079 | 1.126 | 1.147 | 1.363 | **2.344** | **4.211** | **141.8** | 1.619 |
| 6 wheel | 1.092 | 1.120 | 1.131 | 1.525 | **2.723** | **4.707** | **172.6** | 1.638 |

The click case (an 11 % bore at idle, its own engine, bound 2.4), its worst: 0.125 s 1.49; 0.06 s 1.36; 0.03 s 1.53;
0.015 s **2.44** (the turbo four), 2.36 (`first`).

**So:** every row and the click case are silent at a least of 0.125 s, with room (the least room row 4's, 1.256 for
1.748); a +30 % typed change is first heard at 0.06 s (row 4: 2.232), most rows at 0.03 s, the click case's 11 % only
at 0.015 s. The least is what keeps a large typed change from a tick now that the stair is gone. **What I would
propose** (for the lead): the newer exhaust's least 0.125 s, half of today's, and its rate fast enough that the least
governs every change up to some 25 % of the pipes (2 a second), the rate lengthening only larger ones; the rows held
against the law at twice its pace (the least 0.0625 s), where row 4 is red (2.2 for 1.75) and rows 5 and 6 near; VER-G's
band on the same rungs to say the room. Not yet measured: larger changes than +30 % at 0.125 s (the arrival case's
+120 % lands on the cap), and the default tier at the chosen least.

### 14.12 The ladder's proposal, first checks (30 Dec 19:0xZ). NOT FILED: the choice waits on VER-G's 0.125 rung

The proposal is the newer exhaust at least 0.125 s, 2 a second, cap 2 s; the older is unchanged at 1.0 / 0.107. Tree: the 23
+ the law + the rows + one scratch commit c8f62594. `sim` c8a93964, tests 8b77fd97, `git status` clean.

- **The arrival case: green.** My prediction for the newer's cap row was wrong. A 25 mm bore never runs, so the pipes
  jumped at rest, as the rest mend means them to. On first.json the newer's pipes move at most some +182 %: they follow
  the swept volume's 0.45th power, floored at the layout's own, and swept is capped at 5 L a cylinder. That is 0.91 s at
  2 a second, so **the 2 s cap governs no change first.json can take**. It bounds only layouts under some 0.2 L a cylinder
  (by the formula, not run); the lead's ruling of 19:08 keeps it. The newer's rows:
  - +6 %: the least, 0.1250 s;
  - +60 % (pipes +52.1 %): the rate, 0.2606 s;
  - 50 to 250 mm (+170.3 %): the rate, 0.8513 s;
  - -30 %: the rate, 0.1360 s.
- **Rows 1 to 6**: the played engine, as a draw (k=0, the fresh-open order) and four of its moments, FREE heat. Third worst
  1.086 / 1.136 / 1.142 / 1.256 / 1.147 / 1.131, the least's ladder at 0.125 to three figures (predicted: a +30 % change
  asks 0.131 s, at the least). Worst row 4 at 1.453, against its line of 2.588. Green.

### 14.13 A CARD, not chased (the lead's ruling of 19:08): the bore written in one step

**The largest bore typed on first.json stalls it.** The bore goes 82.5 to 250 mm and back, four writes, seed 0 (the
application's engine). The scratch case is not filed (data: `data/n1-largest-bore-stall.txt`). On all three sims the
engine stalls within 0.5 s of the up-write: speed 106 at 1.0 s, 0 at 1.5 s. The sims are the window's own 42261eba, the
law abcf154b and the proposal c8a93964. The same engine started fresh at 250 mm runs at 104.5. Over the louder of the
engine left alone and the engine it becomes:
- window's own: up 1.61, then 11.9 / 23.8 / 15.4;
- the law: the same (it asks 5.7 s, the cap);
- the proposal: 1.61, then 13.2 / 23.2 / 14.2.

The ramp's share is nil: the first write is the same to three figures on all three. **On `main` (b8aa4a4, `sim`
45adf5c7; run 19:16Z) it stalls the same way**: speed 106 at 1.0 s, 0 at 1.5 s; 1.84 up, then 16.8 / 32.2 / 23.3. So it
joins the list of what is known and not mended.

`engine.state` stays 2 while the speed is 0. That follows the code, not a second fault: ecu.fm declares a stall
(state 3) only when driven (drive != 0, ecu.fm:357-370), and on the bench nothing does.

**Beside it, VER-G's card of the same hour:** the bore +30 % typed in one write gives +6.6 dB in the high band for 15 to
30 ms, 17 to 60 ms after the write, at every pipe rate and at 2 s (7 of 20 blocks over 2.5). At +12 % and +6 % nothing.
They are two faces of one thing, the bore written in one step. Mine as geometry in place's owner, after the ladder's
filing: what makes it, whether a drag is silent, and what a ramp of the bore itself would cost.

**Another card, of geometry in place (S1, 31 Dec 04:26, measured; it predates both of S1's patches and the law): THE
EXHAUST's COPY OF THE BORE GOES STALE when only a listed engine's bore over stroke is typed and its volume is not.**
The exhaust builder's copy (`exh.b.eng.bore`) stays the old bore, so the four port ducts keep 0.46 of it
(slots.fm:932 and 1072). By the bore's cube-root law that is some 29 % of area at x0.6 (worked out, not read). Out and
back leaves nothing. **STRUCK (S1, 31 Dec 04:59, measured):** the running exhaust always has the new bore. On the newer exhaust a ratio
typed alone lands a fresh start's to the bit (x0.6 and x1.4). `control16` calls Engine::pipes() every 16 samples,
right after exh.heatUp (engine.fm:1880). I missed that caller, and my 04:32 reading was wrong. What stays old is only
the builder's idle copy while the OLDER exhaust runs, and nothing plays it. No patch.

### 14.17 The older exhaust's ladder (31 Dec 00:2xZ). NOT FILED: for VER-G's band

Rows 7 to 13, the application's engine and four moments, FREE heat. The newer is at the filed 0.25 s / 0.65; the sim
is v2's with only the older's two constants moved. Third worst; the bound is 1.5 times the tip's third worst. Data:
`data/n1-older-ladder.txt`.

| older | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|
| bound | 1.670 | 1.644 | 1.638 | 1.625 | 2.298 | 2.001 | 1.968 |
| today (1 s, 0.107) | 1.106 | 1.337 | 1.154 | 1.091 | 1.532 | 1.402 | 1.372 |
| least 0.5 s, rate unbounded | 1.190 | **1.889** | 1.230 | 1.272 | **2.969** | 1.884 | **2.233** |
| least 0.25 s, rate unbounded | 1.632 | **2.336** | **1.792** | **2.286** | **5.223** | **3.507** | **3.997** |
| least 1 s, rate 0.2 | 1.106 | 1.337 | 1.154 | 1.091 | 1.859 | 1.511 | 1.572 |
| least 1 s, rate 0.43 | 1.106 | 1.337 | 1.154 | 1.091 | 2.089 | 1.511 | 1.572 |
| the newer's 0.25 s, 0.65 | 1.632 | **2.336** | **1.792** | **2.286** | **3.456** | **3.507** | **4.013** |

The older's least is what the rows hear: halved, it is red on three rows. Its rate can rise to 0.43 with nothing red
here: a typed +30 % then takes the 1 s least, where it takes the 2 s cap today. The candidate is least 1 s, rate
0.43, for VER-G's band, since the older keeps the junction's stair. My predictions were wrong on three counts and
right on two (`pred` in my scratch).

**VER-G's band (31 Dec 00:58, ver-g.md section 44): LEAVE THE OLDER AT 1 s / 0.107. 0.43 fails.** On first.json at
model 0, 40 blocks a cell, the band's most in dB (blocks over 2.5), at 2 s / 0.107 / 0.2 / 0.43:

| cell | 2 s | 0.107 | 0.2 | 0.43 |
|---|---|---|---|---|
| +30 % typed | 3.3 (5) | 3.3 (5) | 3.3 (8) | 3.8 (14) |
| +70 % dragged | 3.3 (2) | the same | 2.6 (1) | 4.6 (39) |
| +70 % wheel, 10 a second | 3.0 (2) | the same | 2.5 (1) | 5.2 (40) |
| +70 % wheel, 20 a second | 4.3 (38) | the same | the same | 6.2 (40) |

- 0.107 is as quiet as 2 s in every cell.
- 0.2 misses only the typed cell. VER-G judges it not worth a refile.
- The older is over the band's line at 2 s already on a big fast change. VER-G's reading, not shown: its junctions'
  step once in 16 samples, which g-junction-step left alone there on purpose, would need mending before any faster
  rate.
- **My rows were green at 0.43 where the band is red: they rank; the band chooses.**

### 14.16 v2 30 Dec 23:4xZ: the arrival case's day cut (the lead's ruling of 23:28): `n1-pipes-ramp-law-v2.patch` **89dc251f**, rows over it **44dadf0c**

**Why:** VER-G timed the arrival case at 30.6 s alone, where a day's case must stay under 30 s on the slowest runner
class (some 70 s there).

**What moved:**
- The law commit is now 425c662a. The law's code is the same to the byte: `sim` c31c91d7, the diff of sim/ against
  f66512c3 is empty.
- Only the arrival case moved. It is now one helper with two entries:
  - **by day**, the newer exhaust's least (+6 %) and rate (+60 %), and with the rows over it the way back (-30 %),
    played to 5.5 s;
  - **by night**, "nightly: after a typed bore the pipes arrive at the law's length, the cap's and the older
    exhaust's": the newer's cap (50 to 250 mm) and the older's four.
- The rows over it are commit 427408a3, tests 86db4fa6. Same rows, new base.

**Measured on 427408a3:**
- The day case: **12 s alone** here (was 25 s), green. It is red under each of VER-G's three breaks: the rate 0.86,
  the rate 0.43, and a least of 0.18 s.
- The night entry: 17 s, green.
- The default tier keeps its count; the nightly gains one entry (with the train's, two over 9303d706).

**The floor, measured (my fit's "9.1 s fixed" is STRUCK):**
- Making the player alone (test::enginePlayer) takes **5.8 s**.
- An arrival row costs some 2.0 to 2.2 s. Of that, some 0.8 s is its build and resets and some 1.4 s is the engine
  running 5.5 s in control steps (about 0.26 s of wall time a simulated second once it fires).
- **Its reads and writes by name each control step cost 0.07 s a row** (1.48 s of play with them, 1.41 s without).
  So resolving the names once is NOT the cheaper cut. The cheaper cut is the 4 s each row plays before its write.
- My first scratch, "play 4 s for 0.3 s", never turned the ignition on: the engine was not running.
- The lead's ruling of 23:49: v2 stands as filed, the three rows by day. Some 34 s on the slowest class is accepted as
  a seventh over section 3's 30, because each row holds a break of its own.

**Cards, for K and me after the windows:**
- **(a) 5.8 s a case to make a player.** Of the exhaust binary's 52 day cases, timed alone one by one (328 s in all),
  30 take 5.8 s or more. So at most 30 pay it, some 174 s if all do. Which of them make a player is not traced case
  by case. Data: `data/n1-exhaust-day-case-times.txt`.
- **(b) A row's play.** Its warm lead-in of 4 s before the write is some 1 s of each arrival row.

### 14.15 THE ROWS REFILED 30 Dec 23:1xZ on the application's engine (the lead's question of 22:26): `n1-pipes-ramp-law-rows.patch` **a879db33** (replaces 4cd1909a); the law's bccb5976 stands

The lead asked whether the fresh-open engine was among the rows' five seeds. It was not.
- **The first filing (4cd1909a) was five other engines.** Its harness built p.reset(), applyBuild, p.reset(48000, true),
  then wrote each seed before the first block, with the warm values held at every block (HELD heat). Nothing in the
  harness needed that; the form is older than HEAT's rule.
- **Now the rows run the application's engine and four of its moments.** The fresh-open order (reset(rate), then the
  build, no seed); four draws written after its first block; the warm values written once, at the open (FREE heat).
  It is a parameter only the rows set; the other cases keep their form, and the default exhaust tier (52 cases) is
  green.
- **The tip's own column was measured again in this form** before the law's (commit 5aee07c2, tests aaaf4bd6, sim
  c31c91d7). Every run below is on that commit.

Third worst / worst, all green:

| row | tip (this form) | the law |
|---|---|---|
| 1 | 1.087 / 1.148 | 1.082 / 1.144 |
| 2 | 1.111 / 1.181 | 1.112 / 1.149 |
| 3 | 1.103 / 1.162 | 1.144 / 1.231 |
| 4 | 1.165 / 1.294 | 1.256 / 1.380 |
| 5 | 1.079 / 1.235 | 1.126 / 1.284 |
| 6 | 1.092 / 1.109 | 1.135 / 1.230 |
| 7 (older) | 1.113 / 1.123 | 1.106 / 1.260 |
| 8 | 1.096 / 1.177 | 1.337 / 1.469 |
| 9 | 1.092 / 1.167 | 1.154 / 1.174 |
| 10 | 1.083 / 1.127 | 1.091 / 1.225 |
| 11 | 1.532 / 1.711 | 1.532 / 1.711 (the older's cap: the same ramp) |
| 12 | 1.334 / 1.374 | 1.402 / 1.452 |
| 13 | 1.312 / 1.324 | 1.372 / 1.495 |
| the train | 0.999 / 1.048 | 1.141 / 1.155 |

**False reds (S1's question, the lead's ruling of 07:01, 31 Dec): no single healthy draw is at or over its row's bound, 0 of
40 on every row** (the tip's 20 and the law's 20 above). The worst draw stands at most 0.89 of its bound (row 8: 1.469
against 1.644); rows 4 and 5 at 0.79, every other 0.69 to 0.77. So the rows keep the third worst.

**The breaks in this form**, third worst at a least of a quarter / an eighth / a sixteenth of 0.25 s, the rate
unbounded:

| row | a quarter | an eighth | a sixteenth | bound (1.5x tip) |
|---|---|---|---|---|
| 1 | 1.200 | **1.890** | **3.372** | 1.631 |
| 2 | 1.146 | 1.295 | **1.962** | 1.667 |
| 3 | 1.146 | 1.404 | **2.162** | 1.655 |
| 4 | **2.232** | **4.267** | **7.897** | 1.748 |
| 5 | 1.363 | **2.344** | **4.211** | 1.619 |
| 6 | 1.525 | **2.723** | **4.707** | 1.638 |
| the train | **2.445** | **5.300** | **10.675** | 1.499 |

The same holds as in the other form: row 4 and the train hold "not a quarter"; rows 1, 4, 5 and 6 and the train "not
an eighth"; all seven "not a sixteenth". **Section 14.14's row figures are of five other engines with the heat held:
read these.**

**The whole default tier.** VER-G ran it over the 23 with the law and 4cd1909a (ver-g.md section 43): 25 minutes, two
red, `host.sim.bakes` and `ui.build`, both the shipped tables found stale before a bake. My own run on 5aee07c2 (ctest -j3, the
default tier, 1359 s): 1098 of 1100, the same two red, `host.sim.bakes` and `ui.build`. VER-G: GO on bccb5976 and on
a879db33.

LOW, for the next change to engine.fm (VER-G): the comment's "a pipe's size changed at full pedal swells the treble"
should say it is the BORE that was changed.

### 14.14 FILED 30 Dec 22:2xZ: the newer exhaust at least 0.25 s, 0.65 a second (the lead's ruling of 20:55)

`n1-pipes-ramp-law.patch` **bccb5976** (replaces 40d9d7c8) and `n1-pipes-ramp-law-rows.patch` **4cd1909a** (replaces
9303d706), on the window's 23 (8aeed047). The law commit is f66512c3 (`sim` c31c91d7); the rows commit is 01d92c0c
(`sim` c31c91d7, tests c55592be). `git status` was clean; every run below is on 01d92c0c. Lint ok.

**The constant** was chosen by VER-G's high band (ver-g.md section 42). 0.65 a second is the fastest rate with nothing
over VER-G's 2.5 dB line that today's 2 s is free of. The least is 0.25 s, because 0.18 s fails the wheel at 20 a second.
The cap stays at 2 s. A +30 % bore takes 0.40 s, a +12 % one the least's 0.25 s; `main` takes 2 s for both. The
older exhaust is unchanged (1.0 s, 0.107 a second); its rate is measured separately.

**The arrival case:** green. The newer exhaust's rows:
- +6 %: the least, 0.2500 s.
- +60 %: the rate, 0.8017 s.
- 50 to 250 mm (pipes +170 %): THE CAP, 2.0000 s. At 0.65 the cap governs the largest change again.
- -30 %: the rate, 0.4185 s.

**The rows**, in the filed form (five seeds written before the first block: five engines off the line, four moments
each). Third worst / worst:

| row | 0.65 | bound (1.5x tip third / 2x tip worst) |
|---|---|---|
| 1 +12 % typed | 1.091 / 1.215 | 1.662 / 2.248 |
| 2 +12 % dragged | 1.013 / 1.033 | 1.514 / 2.078 |
| 3 +12 % wheel | 1.039 / 1.056 | 1.599 / 2.198 |
| 4 +30 % typed | 1.195 / 1.260 | 1.706 / 2.486 |
| 5 +30 % dragged | 1.119 / 1.135 | 1.551 / 2.316 |
| 6 +30 % wheel | 1.078 / 1.099 | 1.490 / 2.018 |
| the train, +70 % wheel | 1.206 / 1.213 | 1.568 / 2.168 (the tip's 1.045 / 1.084) |

**Each row's own break.** The least is cut to a quarter, an eighth and a sixteenth of 0.25 s (0.06, 0.03 and 0.015 s),
with the rate unbounded. Third worst:

| row | a quarter | an eighth | a sixteenth |
|---|---|---|---|
| 1 | 1.127 | **1.799** | **3.437** |
| 2 | 1.069 | 1.154 | **2.037** |
| 3 | 1.086 | 1.271 | **2.228** |
| 4 | **2.238** | **4.311** | **9.567** |
| 5 | 1.341 | **2.325** | **4.410** |
| 6 | 1.444 (bound 1.490) | **2.547** | **4.799** |
| the train | **2.734** | **4.526** | **10.071** |

What the rows hold:
- "not a quarter": row 4 and the train;
- "not an eighth": rows 1, 4, 5 and 6 and the train;
- "not a sixteenth": all seven.
No more is claimed. **The rows rank; they do not choose.** They put the rungs in the band's order at 5 and 10 a second
but cannot hear the 20 a second cells, and a least of 0.125 s reads 1.22 on the played engine where the band fails it by
5.1 dB.

**The band on other builds and off idle** (played engine, FREE heat, 40 blocks a cell; most dB over the louder
reference, blocks over 2.5). The probe is `probes/n1-band-probe.cpp.txt` and the script `probes/n1-band-cells.py.txt`,
VER-G's made general. On first.json +70 % by the wheel it reads +2.06 where VER-G's reads +1.8. My "engine it
becomes" is set at load, VER-G's from the build's values; the two ways were not checked against each other.

| cell | 0.65 | 2 s |
|---|---|---|
| first, +30 % wheel | +1.11 (0) | +1.21 (0) |
| first, +30 % dragged | +1.77 (0) | +1.14 (0) |
| roadster, +70 % wheel | +2.19 (0) | +2.15 (0) |
| turbo four, +70 % wheel | +2.06 (0) | +1.08 (0) |
| big-bore V8, +70 % wheel | +0.89 (0) | +0.87 (0) |
| first at a cruise (dyno 2500 rpm, throttle 0.3), +70 % wheel | +2.41 (0) | +2.41 (0) |
| first at full pedal (dyno 3000 rpm, 1.0), +70 % wheel | +10.74 (40) | +11.97 (40) |

**A CARD, the full pedal: a swell of treble at full pedal, on `main` today, half as long at 0.65 (VER-G's words).**
- Against the same engine grown into +70 % over 30 s (`probes/n1-band-probe.py.txt`, kind 5), it still reads:
  - 2 s: most +12.47, median +11.2;
  - 0.65: most +10.63, median +9.1.
- The grown reference and the engine started at the size agree within -0.7 to +1.3 dB. So my reading that the
  reference was unfair is STRUCK, and my prediction ("within 2.5 of the grown") was wrong.
- VER-G finds it no tick: the loudest 2 ms stands no higher over the mean than in the engine left alone. It is over
  2 dB for some 1 s at 0.65 and 2 s at 2 s.
- VER-G's reading, not shown: the bigger engine blows through the old pipes until theirs arrive.
- It belongs to geometry in place, beside the bore's own tick and the largest-bore stall (section 14.13), not to the
  law.

Data: `data/n1-law065.txt`.

### 14.4 The checks on the final file's tree (71ee79e, `sim` `f3a509ba`, `git status` clean)

| Check | Result |
|---|---|
| exhaust `[engine][part-2]~[nightly]` | 12/12 |
| G's case (v2) | 1.94 times the engine's own |
| intake size set back to 0 | 68/68 assertions |
| exhaust `~[nightly]`, `--order decl` and `--order rand --rng-seed 1224` | 47/47 both |
| census (`[.simhash]` parts, the window's base `a892f255` against the law) | 0 of 310 lines differ |
| `[guard]` (s1-guard-bounds is in the window) | 11/11 |
| the 13 nightly sound rows, the window's column in the table | 13/13, the figures of §14.3 |
| default tier (`ctest -LE nightly`) | 1058/1059; the one red `host.sim.bakes`, red on the window's base `sim` too (its keys) |
| the six nightly fuzz cases | 6/6 |

**Not yet on the final tree:** X's judge (cold and warm) on rows 5 and 6. X's warm pass of 24 Dec 19:24Z was on the
plain tip.

## The red night entry of 31 Dec 23:59 (`first.json`, the muffler's length typed, 0.659 for 0.5): not `n1-pipes-ramp-law-v2` (1 Jan, 00:01)

- **Read:** the law ramps `lay.pipeD` and `lay.tailD` alone, and only when the sizes in place ask for others. A muffler's length is `ExhaustSpec::mufLen`, glided by `Slots::glide()`, which the file does not touch.
- **Run:** `first` idling, `exhaust.mufLen` typed to 0.40 and 0.80 m (and the main pipe's bore, and nothing typed), at three moments; the file's `sim` hunks on 4426ef63 against 4426ef63: the same sound to the bit in the first 21 ms and over 2 s, 24 of 24.
- **Not run:** the entry's own case (its stated 0.40, moved to 0.80), nor the file together with the others of the window.
