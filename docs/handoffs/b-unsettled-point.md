# B: GARAGE's unsettled points: the mark and the cursor's words (a page first; nothing drawn yet)

*31 Dec 2026, 22:27 UTC by `date -u` (22:27:48). The lead's card, with N4's direction test held: GARAGE's two
compare plots get the mark DYNO and the ribbon have for a point the predictor did not settle, and the cursor's
words say which way it was still going, never how far. On N4's names as filed and final:
`n4-predict-settled.patch` (sha256 40c09cd3, its second form; C's read closed, VER-F's GO at 19:03). Words first,
for the owner's pictures. **Nothing here shows until N4's file lands**, with P's bake in the turbo window, never
alone. Until then no curve carries the direction, and GARAGE says what it says today.*

## What the data is (N4's file, read)

- `PredictPoint::boostDrift` (`host/include/tee/Predict.h`): +1, -1 or 0. It is the way a turbo's boost was still
  going when its point was given up unsettled. It is the last of the point's windows against the one before it, so
  it is a direction only. 0 on a settled point, on a point with no turbo, and on one whose boost had stopped.
- `DynoTrace::pointFlags` (`ui/app/Workspace.h`) gains `kRising` (16) and `kFalling` (32), beside `kNotSettled` (1).
  They are set from `boostDrift` in `ServiceDyno::traceOf` (`ui/app/host/HostSources.cpp`). N4's comment: "the
  engine makes more there than drawn, or less. The way only, never how far."

## How it reaches GARAGE (read): no change of mine is needed

GARAGE's cards and its compare plots draw `BuildSummary::curve`, a whole `DynoTrace`, flags included:
- the current build's is DYNO's own curve (`app/GarageLibrary.cpp`, `current_.curve`);
- every other build's is made by `ServiceDyno::traceOf(curve, "predicted")` (`GarageLibrary.cpp:389`), the
  function N4's file changes.

So once N4's file lands, every curve GARAGE draws carries `kNotSettled`, `kRising` and `kFalling` as DYNO's does.
Nothing in `app/` changes. What is left is the drawing in `ui/views/garage/GarageWorkspace.cpp`. That is not one
of my paths (`docs/plan/fg-funkgui-029.md` names its owners): see "Who draws it" below.

## The mark

The same as DYNO's for a point the program itself distrusts (`DynoTrace::distrustAt`; `DynoWorkspace.cpp:94`): a
hollow dashed ring at the point, on both compare plots (torque and power), on this build's curve (solid) and on the
compared build's (dashed). A limiter's point is apart already, and gets no ring (`flagsAt` gives it no flags). The
direction is not drawn: no arrow, no shading, no band. Any of those would read as an amount, and N4's test says the
way only.

## The cursor's words

When the cursor is at a point with the ring, the words after the point's figures:

| flags at the point | the words |
|---|---|
| `kNotSettled` and `kRising` | `not settled: still rising` |
| `kNotSettled` and `kFalling` | `not settled: still falling` |
| `kNotSettled` alone (no turbo, or its boost had stopped) | `not settled` |
| `kForced` / `kSpooling` | DYNO's own words for them (`distrustText`), unchanged |

Nothing more is said: no figure, no "about", no "would reach", no "wait". N4 measured on today's tree that an
unsettled point can be slow, still moving toward one value. It can also be one of two states of the engine: the
turbo four at 1733 rpm makes 274 N m from below, and 383 on its gate with hot pipes, for minutes. The mark and the
direction are right for both. Words that promised the settled figure with time would be wrong for the second.

Two things for the owner to choose, shown in the pictures to come:
- whether the words say what is rising ("torque still rising") or only "still rising". The flag is the boost's way,
  and the torque follows it. I'd keep "still rising": the plot under the cursor says which line it is.
- whether DYNO's cursor takes the same words in place of its "not settled within its cycles". That is DYNO's owner's
  to change, not this card's. Saying it two ways in two workspaces would be worse than either.

## Who draws it

`ui/views/garage/GarageWorkspace.cpp` (its compare plots and the cursor) is not in my paths. Two roads, the lead's
to choose:
1. GARAGE's owner draws it from this page. The words above are the whole of what is asked.
2. I write it as a patch for that owner to read and take, and the cases go in `tests/ui/` (theirs) or
   `tests/shell/app/` (mine). For mine: a GARAGE frame over a made-up curve, the cursor at a point flagged each way,
   the words read through the frame's accessibility, as `FullRateCurveTest` reads GARAGE now.

Either way, it lands after N4's file, with P's bake in the turbo window.

## The owner's pictures (to come, on the lead's word)

On the tree with N4's file: the turbo four's card in GARAGE beside its compare, the ring on the unsettled point, and
the cursor there reading "not settled: still rising". Then the same build at the point given up falling. They are
made with `tee-headless --screenshot` at 1100 wide, as the other GARAGE pictures are.

## Written (31 Dec, 23:42 UTC by `date -u` 23:42:46): one commit, over N4's file; not yet filed

The lead's rulings of 22:28 and 22:47:
- "still rising" alone, not naming torque;
- DYNO's cursor to take the same phrase: a card for DYNO's owner (U4, `session_01LFAGgPYn8yFr9MJ2vQvgRd` by
  `docs/plan/STATUS.md`). The lead names who writes it when the turbo window is laid.
- I write GARAGE's drawing, by a grant of `ui/views/garage/GarageWorkspace.cpp` for it alone.

**The commit** is 0355a1ff (tree 472290ef), on `b-unsettled`, over N4's `n4-predict-settled.patch` applied by a plain
`git am` on fd9b542a.
- **Outside my paths:** only `ui/views/garage/GarageWorkspace.cpp`. Everything is in its own anonymous namespace
  (`unsettledWords`, `dashedRing`, `unsettledAtCursor`), the compare plot's two overlays and the workspace's
  accessibility. No header changed.
- **The ring:** DYNO's, the same radius and dashes, on each build's torque curve at a point flagged `kNotSettled`.
- **The words:** at the cursor, "<name>: not settled: still rising", "...: still falling" or "...: not settled", for
  each build's nearest point within 0.6 of a step, as DYNO's cursor finds it. They are shown where the legend is
  (the plot's own readout keeps the figures) and given as a static text in the accessibility. Nothing at a settled
  point.

**The cases** are `tests/shell/app/GarageUnsettledTest.cpp`, `[garage][unsettled]`, so they run in `shell.app.garage`.
They draw over a made-up library on `DemoRig`, with no simulator, and every frame goes through `TEE_DRAW`.
- The cursor swept across the compare meets the three phrases and nothing else, with no digit.
- The rings, counted by drawing with and without flags: one a point, the same on either build's curve, none for a
  ripple.
- A hidden case, `[.pictures]`, run by name only, writes the pictures.

**Breaks**, each red at its case: the direction dropped; no ring; a figure in the words.

**U5's own:** the garage's 40 entries are green and its goldens are unchanged (the demo library's curves carry no
flags). U5's session did not read this. It has been idle since 17 Dec and disconnected, on an older model, and the
lead does not wake it. VER-F reads the code and this page instead, with those 40 entries and their goldens standing
for the owner's guard.

**The pictures**, made-up curves from the test, not an engine. A reader makes them from the case; the repository
carries none. On a tree with N4's file and this commit, in an app build tree (`TEE_BUILD_APP=ON`, the
`tee-shell-app-tests` target):

    tier-app/bin/tee-shell-app-tests "[.pictures]"

The hidden case "app: GARAGE's compare, pictures of its unsettled points (made-up curves, not an engine)" writes them
under the source tree's `out/shell/garage-unsettled/` (`TEE_SOURCE_DIR`), 1100 x 700 at density 2, rasterised by
FunkGui's software rasteriser:
- `rest.png`: the compare, three rings (This at 2,500 and 5,500 rpm, That at 4,000);
- `cursor-1.png` to `cursor-3.png`: the cursor at each of the three phrases. The case names each file and its words
  in its output.

**A mistake, mended:** commit b9538d7e carried those four pictures into `docs/handoffs/pictures/b-unsettled/`. Pictures
are never committed. The next commit took them out; they stay in the branch's history (some 0.5 MB), which is never
rewritten.

The real pictures come on N4's tree once P's bake has the turbo four's unsettled point, in the turbo window, before
the owner is shown anything.

**The tier**, so far:
- The first run, 22:47, was lost to a full disk (a Bus error at the link). My own stale build trees were cleared:
  0 MB free before, 43 GB after.
- The second run, 23:00 to 23:39, on 90098fe5, was RED in the dev tree, 2 of 1122:
  - `ui.frames.checked`: MINE. The case drew with `host->draw()` and not `TEE_DRAW`. Mended in 0355a1ff, and that
    entry is green on it.
  - `host.sim.bakes`: N4's file alone. `EngineTest.cpp:1660`, `REQUIRE(knockLimitCurrent(build, *sim))` false. N4's
    file raises the knock bake's version, so the shipped tables read stale until P's bake. That is why it lands with
    P's bake, never alone.
  - The window step passed 21 of 21; the app shell 43 of 43. Free space after it: 32 GB.
- There is no P's bake file yet (the lead, 23:43): the turbo window's bake is not made. So this tier stands as it is,
  with that one red named as N4's and the bake's, as every file over N4's is tiered today. The clean tier is run when
  P's bake exists, by whoever lays the turbo window's application half.

## FILED (1 Jan, 00:59 UTC by `date -u` 00:59:47): `patches/b-garage-unsettled.patch`, for VER-F

The file is `patches/b-garage-unsettled.patch` (sha256 a4809740), one commit, 0355a1ff (tree 472290ef). It goes over N4's
`n4-predict-settled.patch` (40c09cd3; its commit here 63a25a48, laid by a plain `git am` on fd9b542a). A plain
`git am` of this file over N4's gives tree 472290ef, with no `-3`. It rides the turbo window's application half,
behind N4's file and P's bake.

**The tier on 0355a1ff** (N4's file under it), every tree from empty, 00:20 to 00:59 UTC:
- lint ok (779 sources);
- the `dev` tree with no warning of ours: passed 1121, failed 1, skipped 0 of 1122.
  - The one red is `host.sim.bakes`, N4's and the bake's, not this file's: `EngineTest.cpp:1660`,
    `REQUIRE(knockLimitCurrent(build, *sim))`, five times and nothing else. N4's file raises the knock bake's version,
    so the shipped tables read stale until P's bake, which is not made yet.
  - As the lead ruled (23:43), this tier stands with that red named. The clean tier is run when P's bake exists, by
    whoever lays the turbo window's application half.
- `ui.frames.checked`, red on 90098fe5, is green here.
- the app tree with no warning of ours: the window step passed 21, failed 0, skipped 0 of 21; its other `shell.`
  entries passed 43, failed 0, skipped 0 of 43;
- free space after it: 24 GB.

VER-F reads the file, `GarageWorkspace.cpp` included, with the pictures VER-F makes from the case (above).

## v2 FILED (1 Jan, 02:18 UTC by `date -u` 02:18:58): `patches/b-garage-unsettled-v2.patch`, for VER-F; v1 is replaced

VER-F's find on v1 (a4809740): the cursor's words ran out of the plot. The panel behind them was held to the plot's
width, the text was not. With shipped names ("2.0 L turbo four, direct injection" and "Kei 660 cc triple turbo",
both flagged at one speed) the line ran across WHAT DIFFERS and over its headings. My cases used "This" and "That",
which hid it.

The file is `patches/b-garage-unsettled-v2.patch` (sha256 f3c6da96), one commit, 445fbba6 (tree e5d7442a), over N4's
commit 63a25a48, as v1 was. A plain `git am` over N4's gives tree e5d7442a.

- **The mend:**
  - a line a build, each inside the plot;
  - the name cut with the file's own `fit()` to what the phrase leaves, and the phrase never cut;
  - the panel sized to the lines and held to the plot;
  - the accessibility keeps the whole words.
- **VER-F's question**, whether `kForced` alone (DYNO rings it) drawing nothing in GARAGE is meant: yes. The lead's grant
  was `kNotSettled`'s ring and three phrases. A forced or a spooling point stays DYNO's: GARAGE draws and says nothing
  of it, as before this file.
- **The new case,** with VER-F's two shipped names flagged at one speed, at 1100 x 700 and 1440 x 900: the cursor at
  that speed, and every text it brings below the plot's title line ends inside the plot. The title line is left out
  because ScopePlot's own readout of the figures is there, and it runs 0.85 px past the plot's right at both sizes.
  That is ScopePlot's own, not this file's: a LOW for VER-F.
- **Breaks**, each red at the new case: the name not cut; the old one-line drawing.
- **U5's own:** the garage's 40 entries are green and its goldens unchanged.
- **The tier on 445fbba6** (N4's file under it), every tree from empty, 01:40 to 02:18 UTC:
  - lint ok (779 sources);
  - the `dev` tree with no warning of ours: passed 1121, failed 1, skipped 0 of 1122. The one red is
    `host.sim.bakes`, N4's and the bake's: `EngineTest.cpp:1660`, five times and nothing else, as the lead ruled it
    stands.
  - the app tree with no warning of ours: the window step passed 21, failed 0, skipped 0 of 21; its other `shell.`
    entries passed 43, failed 0, skipped 0 of 43;
  - 24 GB free after it.

## v3 FILED (1 Jan, 04:38 UTC by `date -u` 04:38:16): `patches/b-garage-unsettled-v3.patch`, for VER-F; v2 is replaced

VER-F's GO on v2 (section 97 of `ver-f.md`) came with a MEDIUM for the cases, the lead's to do next: no test failed
when the words were not drawn at all, when both lines lay on each other, when the ring was on the power curve or at
the next point, when a limiter's point was marked, or with the cursor's reach at 3 steps. What a person sees was held
by the pictures alone. v3 adds the cases; the drawing is v2's, unchanged.

The file is `patches/b-garage-unsettled-v3.patch` (sha256 3e8c76d9), one commit, c86931d1 (tree c01e6081), over N4's
commit 63a25a48, as v1 and v2. A plain `git am` over N4's gives tree c01e6081.

**Four new cases on the drawn frame** (`GarageUnsettledTest.cpp`, `[garage][unsettled]`, 7 in all, green twice):
- APART: both builds flagged at one speed. The text the cursor brings inside the plot falls in exactly two rows, and
  the first ends before the second begins. It reads below the title line (the plot's own readout) and above the
  plot's bottom (the hover help under it, which the cursor also brings).
- ON: three points flagged on one torque curve, at the 2nd, 6th and 9th points. Their rings' heights keep the
  torque's proportions there: 0.889, against power's -4.2 and the next points' 0.333. The places keep the points'
  spacing.
- LIMITER: a point the limiter cut, flagged, draws the same prims as with no flag, and the cursor says nothing there.
- REACH: two points flagged, the first at the curve's start (1000 rpm, the axis from 0). Inside the curve the words
  hold where that point is the nearest, some one step round it. Past the curve's start they begin no further out
  than 0.65 of a step before the point. Inside the curve the reach cannot show, since the nearest point always lies
  within half a step.

**Breaks**, each red at its own case (MEASURED):
- the words not drawn: APART;
- both lines at one height: APART;
- the ring on the power curve: ON;
- the ring at the next point: ON;
- a limiter's point marked (the flags read without `flagsAt`): LIMITER;
- the cursor's reach at 3 steps: REACH, "the first run begins 2 steps before its point".

**Not in it:** VER-F's LOW, a build beside its own copy reading the same in both lines at 1100 (each line in its
curve's ink would tell them apart). It is for the next touch.

**The tier on c86931d1** (N4's file under it), every tree from empty, 04:01 to 04:37 UTC:
- lint ok (779 sources);
- the `dev` tree with no warning of ours: passed 1121, failed 1, skipped 0 of 1122. The one red is
  `host.sim.bakes`, N4's and the bake's: `EngineTest.cpp:1660`, five times and nothing else, as ruled.
- the app tree with no warning of ours: the window step passed 21, failed 0, skipped 0 of 21; its other `shell.`
  entries passed 43, failed 0, skipped 0 of 43.

## v4 FILED (1 Jan, 06:06 UTC by `date -u` 06:06:30): `patches/b-garage-unsettled-v4.patch`, for VER-F and IE-C; v3 is replaced

v4 is v3 laid again over the next window's 32 (tree 9870ef29), so that it goes in the turbo window after N4's file.
**Only `n4-predict-settled` (`patches/n4-predict-settled.patch`, sha256 40c09cd3) is laid beneath it**, plain, over
0e841ee6 with the 32 (tree 9870ef29), giving 52da0d17 (tree 9c7a2d53).

The file is `patches/b-garage-unsettled-v4.patch` (sha256 d2faf7c6), one commit, 5708c880 (tree 3348562a). A plain
`git am` over 52da0d17 gives tree 3348562a (checked in a fresh worktree: no file needs -3).

**What is the same as v3, to the byte:** `ui/views/garage/GarageWorkspace.cpp` (blob c0da2935) and
`tests/shell/app/GarageUnsettledTest.cpp` (blob dae381dd). **The one change is in `tests/shell/CMakeLists.txt`:** the
new case file is added to the app program's list on the same line as `FullRateCurveTest.cpp`, which came in with the 32.
Both names are kept; the cherry-pick's one conflict was that line.

**The tier on 5708c880** (N4's file under it), every tree from empty, 04:57 to 05:57 UTC:
- lint ok (804 sources);
- the `dev` tree with no warning of ours: passed 1170, failed 1, skipped 0 of 1171. The one red is `host.sim.bakes`:
  `EngineTest.cpp:1698` (`REQUIRE(knockLimitCurrent(build, *sim))`, the shipped V12), five times and nothing else. It
  is N4's and the bake's, as on v3: N4's file raises `kKnockBakeVersion` 7 to 8 and `kCamBakeVersion` 5 to 9, so the
  shipped tables are stale until the window's values bake. MEASURED: the same entry alone on 9870ef29 (no N4 file)
  passed all 27 cases; alone again on 5708c880's build it failed the same five.
- the app tree with no warning of ours: the window step passed 22, failed 0, skipped 0 of 22; its other `shell.`
  entries passed 47, failed 0, skipped 0 of 47.
- All together: passed 1239, failed 1, skipped 0 of 1240.

VER-F's LOW (each line in its curve's ink) is still for the next touch.
