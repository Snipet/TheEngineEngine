# The click case restated against a no-write control (30 Dec; the lead's ruling of 09:47, S1's reading in `s1-cam-rest.md`)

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
