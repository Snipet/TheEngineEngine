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
