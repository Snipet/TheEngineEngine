# What one event of a hand on ENGINE's and VALVES' stages writes (IE-3, 1 Jan 2027)

**`patches/ie3-stage-sides-2.patch` `97dab062`** (in place of `ie3-stage-sides.patch` `4ac1830d`; never both): one new test file, `tests/ui/build/StageSidesTests.cpp` (`build.stage.sides`), granted by the lead at 01:29 UTC. For the window after, beside H2's `h2-opened-parts-v2`, whose law rests on it. It lies plain on any tree, with or without that one. Reader: VER-G: GO on the first, with one LOW (a handle's default was not walked), met in the second.

**The law:** a step that moves both the intake's and the exhaust's cams, or one side's and what works them (`valve.cam`, `valve.model`, `valve.liftThrottle`), is another engine. So no one event of a hand on a drawing may write one. **A handle that must write both sides (a lobe separation's) goes to H2 first.**

**Walked, not listed:** every grip and number a `HandleSet` shows, on every engine; and places 14 by 20 px apart over the whole stage, for the hands that no `HandleSet` holds. Each handle's default (Delete) and one step of it, which have code of their own, each taken back by one undo. Five engines: two cams, the second stage running, free valves, a listed engine, a two-stroke. Both pages, with their pilots, which the application keeps off by default. The places are walked on every engine for VALVES, and on the first and the two-stroke for the other three stages: it is the long part. 20 s in all.

## What is written today (MEASURED)

| Hand | Fields in one event |
|---|---|
| A cam's peak (either stage's) | its lift and its centreline |
| A seat mark | its seat duration and its 1 mm duration |
| A free valve's peak | lift, opens, closes |
| A free valve's own mark; a valve's diameter; a two-stroke's port mark | one |
| The bore or the stroke: a listed engine | displacement and bore to stroke |
| The bore or the stroke: an own engine; the rod; the compression | one |

None over two frames, none at the let-go alone (READ). On a side's ROW a notch, a typed number, a step and a default write that row alone (READ).

## Tested

On the window to 20c (`102f1dec`) with this on top: its entry `ui.build` and the two entry checks 3 of 3, lint 0. Not the whole tier: it adds one file and touches no other line. **Broken five ways, 5 red:** a seat mark's default moving the other side (VER-G's); the older drag's peak writing the other side's centreline; a shared seat mark writing the other side; a handle added for the lobe separation, which no list in the test names; a peak writing the dial.
