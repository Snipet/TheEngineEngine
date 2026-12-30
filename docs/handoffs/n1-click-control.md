# The click case restated against a no-write control (30 Dec; the lead's ruling of 09:47, S1's reading in `s1-cam-rest.md`)

## v2 ON TOP OF THE WINDOW, 30 Dec 19:15Z: `n1-click-day-night.patch` a3aefb07 (the lead's rulings of 19:00 and 19:03); replaces 9e51dc8e

One commit, tests only, one file, over the window's 23 (`sim` `42261eba`, unchanged; tests `d009e2bb`). Against
9e51dc8e (by `git range-diff`) two things moved, nothing else:
- **By day two writes** (up, back), not four: K timed four at some 40 s on the slowest runner class.
- **The comment says what the case holds of the ramp's length** since `g-junction-step` (VER3's read of 19:03):
  "not stepped" and "not shorter than some 10 ms"; the 2 s itself is held by no test on this tree.

The day case, two writes, first.json, the window's `sim` with `kPipesSettle` swapped, the bound 2.4 (the machine loaded
by a tier on three jobs: alone it is less):

| `kPipesSettle` | up | back | | time |
|---|---|---|---|---|
| 2 s (the window's) | 1.19 | 1.11 | green | 16 s |
| 80 ms | 1.12 | 1.17 | green | 15 s |
| 40 ms | 1.19 | 1.15 | green | 16 s |
| 20 ms | 1.51 | 1.14 | green | 17 s |
| 10 ms | 1.44 | **2.76** | red | 16 s |
| 5 ms | 1.04 | **5.45** | red | 17 s |
| 1 ms | 1.88 | **19.67** | red | 16 s |
| stepped (1e-4) | **19.43** | **75.21** | red | 16 s |

So the longest ramp red is 10 ms and the shortest green is 20 ms. At 10 and 5 ms it is the back write that is red; one write
would hold "stepped" alone, which is why there are two. The night's entries are as in 9e51dc8e.


## (SUPERSEDED by the v2 above) ON TOP OF THE WINDOW, 30 Dec 18:54Z: `n1-click-day-night.patch` 9e51dc8e (the lead's ruling of 18:10)

Tests only, one file, over the window's 23 (`sim` `42261eba`, unchanged by it). `n1-click-against-control` cf07fbec keeps
its place and its sum; this goes after the 23.

**Why:** VER3's tier on the 23 found the day's entry "one write of a larger bore at idle makes no click" at 160 s
(loaded, four jobs) where the case it replaced took 46 s; alone I measure 108 s. A day case is 30 s, a grouped entry 90.

**By day** (the same name): first.json's bore x1.1145 on the application's engine (`Bench(build, true)`: a fresh player,
whose making calls `begin(false)` as `reset(rate)` does, then its build: the census's order), the drive against its
control, four writes (up, back, up, back). **24 s alone.** Green on the window, at most 1.25 (the law's `sim` over it,
abcf154b: 1.27); **red with the pipes stepped** (`kPipesSettle` 1e-4), 28.6 to 75.2 times the control's corner at every
one of the four writes, the bound 2.4.

**By night**, by ctest, each its own entry:
- "..., twenty writes": every size (the roadster's bore and stroke, first, the turbo four) at twenty writes: 165 s,
  green, at most 1.35;
- "..., on engines off the line": first.json's bore on three other engines (the stream written before the first
  block, 1 + 1000003 k, k = 1 to 3), ten writes each: 94 s, green, at most 1.44;
- "... on the big engines" as before.

## REFILED 30 Dec 12:0xZ (VER-G's verdict and the lead's ruling of 11:08): sha256 `cf07fbec5f6d9c60da67f7b3e184b555fc6341294cd1a0bcce4dfdd64a8dd74e`

The file at `docs/handoffs/patches/n1-click-against-control.patch` is now this one; the first filing (9f8b3bfe) is
replaced. Tests only, one file, over the branch's tip. What changed:
- **The bound is 2.4**, set after the breaks were seen, by the reviewers' hand and by a rule that reads no break: 1.5
  times the highest green reading (1.60, the nightly big engines' case), the rule the law's rows have. The case says so.
  At 3 the ramp at the dials' 80 ms passed on most writes (4 and 2 of 20 over: red by luck).
- **The ramp's length, by name:** on the tip alone nothing in the default tier holds it but this case at 2.4 (at 80 ms
  the exhaust's 47 default cases, `ui.build.listen` and the nightly `ui.build.enginenightly` pass: VER-G and the lead).
  With the pipes' ramp's law, "after a typed bore the pipes arrive at the law's length, the least's, the rate's or the
  cap's" does. The case's comment now names that case and says this.
- **The time:** a build's drives share its control (the roadster's bore and stroke: one control, not two); ten writes
  by default, twenty in a nightly entry of its own ("..., twenty writes"); the big engines' nightly case at twenty.

Ten writes (the default entry), the worst write, up / back:

| Tree | `sim` | Roadster bore | Roadster stroke | `first` bore | Turbo four bore | Time |
|---|---|---|---|---|---|---|
| the tip | `45adf5c7` | 1.15 / 1.24 | 1.47 / 1.15 | 1.08 / 1.29 | 1.12 / 1.23 | 112 s |
| S1's cam at rest | `e1d91b46` | 1.15 / 1.24 | 1.47 / 1.15 | 1.10 / 1.29 | 1.12 / 1.28 | 115 s |
| the window's tree | `a892f255` | 1.13 / 1.14 | 1.32 / 1.09 | 1.18 / 1.45 | 1.22 / 1.30 | 109 s |
| the law over it | `f3a509ba` | 1.14 / 1.12 | 1.35 / 1.10 | 1.33 / 1.48 | 1.30 / 1.45 | 121 s |
| **break:** the ramp at 80 ms (on the tip) | | 1.17 / 1.19 | 1.47 / 1.15 | **3.16 / 2.85** (8 of 10 over) | **3.00 / 2.69** (8 of 10 over) | 108 s |
| **break:** the pipes stepped (on the tip) | | medians 8.6 to 416 times, every build red | | | | |

Twenty writes, nightly, on the tip: green, at most 1.47 (164 s). The big engines' nightly case at twenty: green, at most
1.60 (203 s, measured on the first filing's helper; the same runs).

**VER-G's breaks** (`ver-g.md` §37, for the record): the tail alone stepped, over 3 at every write on all four rows; a
tenth of the way taken at once, red on three rows and nothing on the roadster's stroke; a constant 0.25 s, green, 1.69
at most. VER-G's second control, sharing no firing with the first, reads 1.00 in the median against it (0.90 to 1.15):
the null is fair.

**The law over it:** `n1-pipes-ramp-law.patch` 19da62b5 still goes plainly over the tip, this patch, the twelve and v2
(`git am` clean, its diff the same, `sim` `f3a509ba`); the rows' NOT-FILED diff applies over it too.

## The other cases of the same shape: their no-write spread, measured (30 Dec 12:0xZ; the lead's (2) of 10:50)

Every writing case here carries `Ear` (the loudest sample after a write over the loudest of the second before, bound
1.5). The coin S1 found was in this measure on the click case's own builds (`first`, the turbo four). The Ear cases run
on four others. Each build's untouched idle, measured the same way (a scratch probe, not filed: from 3.5 s of idle,
twenty moments 286 blocks apart, the before over 0.5 s and 1 s, the after over 1, 2, 4 and 6.5 s, every pairing):

| Build | Its cases | No-write spread, most (tip / S1 / window) | Over 1.5 | Case's reading (tip / S1 / window) | A coin? |
|---|---|---|---|---|---|
| the roadster | bore and stroke land on a fresh start; V's rod dragged; a mass and a rod written; the layout stream | 1.04 / 1.04 / 1.03 | 0 of 160 | 0.97 to 1.03 | **no** |
| `combo/small-four` | a listed engine's displacement lands (1.16); `dialDrive`'s `drag.after < 1.5 drag.before` (unprinted) | 1.07 / 1.07 / 1.07 | 0 of 160 | 1.16 / 1.16 / 1.16 | **no** |
| `archetypes/rotary-twin-13` | the exhaust port edges (1.04); the intake port edges at every phase (1.17 / 1.17 / 1.21) | 1.06 / 1.06 / 1.08 | 0 of 160 | up to 1.21 | **no** |
| `engines/two-stroke-mx125` | its port and pipe drags | 1.01 / 1.01 / 1.01 | 0 of 160 | 1.00 to 1.01 | **no** |

So none is the coin: on these builds an untouched idle's loudest sample moves by 1 to 8 % from second to second, where
`first` and the turbo four moved by up to 41 % (S1). Their readings stand on that floor: the rotary's intake port edges'
1.21 is the write's own, some 0.13 over its build's 1.08, with 0.29 to its bound. They need no restating for the coin's
sake; whether to move them onto the corner's helper anyway (the step a click is, not a sample's height) is a question
for after the window, with its time said first, as the lead ruled.

## The first filing (9f8b3bfe, replaced): what follows is its page as it was

**Filed:** `docs/handoffs/patches/n1-click-against-control.patch`, sha256
`9f8b3bfea3c1f41bd17b3ac86a9938bba7046b47c33da94e7f10dde19c6d2ede`. Tests only, one file
(`tests/sim/core/GeometryInPlaceTest.cpp`), over the branch's tip (302cde8; 0258968 has nothing new under `sim/` or
`tests/`). It goes at the head of the tables' window.

## What was wrong

"geometry in place: one write of a larger bore at idle makes no click" read the loudest sample of the 3 s after one
write over the loudest of the second before, at one moment, bound 1.5. S1 measured it a coin: with no write at all that
ratio had a median of 1.13 and a most of 1.41 over 40 moments, and 4 of 40 writes were over 1.5. On one tree it gives
one answer every time (no seed), so any change to `sim/` tossed it again.

## What it is now

- **Two runs of each build:** a control with nothing written; a drive that writes the field times the factor and back
  again, in turn, every 286 blocks (3.05 s), twenty writes. 3.05 s is past the sizes' 0.5 s cap and the pipes' 2 s
  ramp, and far enough apart to be different runs of firings (S1: 0.032 s apart are one run, 2.03 s apart are not).
- **By the step:** each 3 s window's sharpest corner (the largest |x - 2 x1 + x2|, either channel), the drive's over the
  control's in the same window. Not the loudest sample.
- **The bound, stated before the run:** under 3 at every write. A click was 13 to 20 times the idle; the bigger engine
  is a little louder of itself. The control's own spread (each window over its second before) is printed beside.
- **Why not a fork at each moment** (my first design): the engine's ducts' waves, the hall and the resampler live in
  memory the program allocates (`calloc`), outside the instance. A copy of the instance played with nothing written
  read 0.656 against the control's 0.0016 in its first block. So two whole runs.

## The figures

The worst write's corner over the control's, up (the larger value) and back; the control's own spread beside.

| Tree | `sim` | Roadster bore | Roadster stroke | `first` bore | Turbo four bore | Control's spread, most |
|---|---|---|---|---|---|---|
| the tip | `45adf5c7` | 1.24 / 1.24 | 1.47 / 1.15 | 1.08 / 1.31 | 1.12 / 1.42 | 1.23 |
| S1's cam at rest (`s1-cam-rest-NOT-FILED` b406207f over `s1-cam-events`, `s1-cam-maps-smoothed`) | `e1d91b46` | 1.24 / 1.24 | 1.47 / 1.15 | 1.14 / 1.29 | 1.14 / 1.31 | 1.17 |
| the window's tree (the tip, the twelve, v2) | `a892f255` | 1.19 / 1.14 | 1.38 / 1.14 | 1.18 / 1.45 | 1.22 / 1.32 | 1.31 |
| the law over it (`n1-pipes-ramp-law.patch` 19da62b5) | `f3a509ba` | 1.14 / 1.12 | 1.35 / 1.13 | 1.42 / 1.55 | 1.33 / 1.53 | 1.31 |

Green on every tree, the worst 1.55 under 3.

**The break, what it was made for:** the pipes stepped (`kPipesSettle` 1e-4, the click IE-3 heard), on the tip: the
medians 53 (roadster bore), 8.6 (roadster stroke), 380 (`first`) and 416 (turbo four) times; red on every build.

**The other break, the ramp at the dials' 80 ms (`kPipesSettle` 0.08), said honestly:** it reads only 2.61 and 2.65
(most 3.16 and 3.00) on `first` and the turbo four, and nothing on the roadster (1.17 to 1.47). I predicted 5 or more
at every moment: **wrong.** So this case holds the step, not the ramp's length; the exhaust's radiate cases hold that.

**Time:** the default entry some 180 s (179 s measured on the tip, one process). The nightly big engines' case uses the
same helper: 203 s, the worst 1.60 (the big block's smaller bore).

## The other cases of the same shape in that file

Every case here that writes carries `Ear`: the loudest sample after over the loudest of the second before, bound 1.5,
at one moment. That is the same measure as the coin. Their readings on the tip, on S1's tree and on the window's tree:

| Case's write | Tip | S1 | Window |
|---|---|---|---|
| a rotary's intake port edges moved at every phase | 1.17 | 1.17 | 1.21 |
| a listed engine's displacement (1.8 l) | 1.16 | 1.16 | 1.16 |
| a rotary's exhaust port edges | 1.04 | 1.04 | 1.06 |
| V's rod dragged | 1.02 | 1.02 | 1.03 |
| a two-stroke's exhaust duration dragged | 1.01 | 1.01 | 1.01 |
| a two-stroke's belly length dragged | 1.00 | 1.00 | 1.00 |
| the stroke to 0.090, the bore to 0.0905 and 0.086, a mass and a rod written | 0.97 to 1.00 | | |

**Which are the coin:** all are its shape. None is near it today: the most is 1.21, under the 1.41 an untouched idle
reached in S1's count. The two nearest are the rotary's intake port edges and the displacement. I have not measured
their own no-write spread, so I do not call them safe. The same holds for `dialDrive`'s `drag.after < 1.5 *
drag.before` (a listed engine's dial dragged at idle), whose figure the case does not print. Each can be restated the
same way when it next moves.

## The law over it

`n1-pipes-ramp-law.patch` (19da62b5) goes plainly over the restated case: tip, this patch, the twelve and v2, then the
law (`git am`, clean). Its diff there equals the filed one, index and `@@` lines aside; its hunk in
`GeometryInPlaceTest.cpp` (the four comments on the 2 s ramp) does not touch the click case. **So the law needs no
refile.**
