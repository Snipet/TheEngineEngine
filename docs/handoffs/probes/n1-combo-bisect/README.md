# n1-combo-bisect: a combo row judged by the nightly's own judge at any tree's sim and content

Build `tee-tests-combo` once, at the window's head. For each point, extract its `sim/` and `content/` with
`git archive <commit> sim content | tar -x -C <dir>`. Then run the hidden case:

    TEE_SIM_DIR=<dir>/sim TEE_CONTENT_DIR=<dir>/content BOUNDPROOF="<archetype> <tour|pull> <a.model+b.model+...>" \
      bin/tee-tests-combo "the nightly bound's proof: one case judged against its reference's lowest copy"

For a shipped build as built: `BOUNDPROOF="corpus <stem> <scenario>"`.

It prints:
- the reference's five copies and its bound, max(2 x lowest, highest copy);
- the row's excess against that bound (`combo | ... | excess A of B`), or per window (`window | dT | event | excess | at | over | bound`).

`one.sh <point> <row>` runs one row of `rows.txt` against `$B/<point>`. `parse.py` prints the grid: excess/bound=ratio a
row, for each point, with the flat-plane read at its shift 2-3 window. 18 to 30 s a row; four in parallel.

Checked: at 1d41b0ad it reproduces K's soak to the digit on all twelve rows; at 2ad8e81 all twelve are under.

## How to run it (for the next window's gate)

1. A scratch worktree at the window's head; build `tee-tests-combo` there (`cmake --build build-dev --target tee-tests-combo`).
   That is `BIN`. Nothing in the scratch tree is pushed.
2. The points: `B=<scratch>/bis`; for each commit, `mkdir -p $B/pNN-<sha> && git archive <sha> sim content | tar -x -C $B/pNN-<sha>`. List the point names, one a line, in `$B/points.txt` (parse.py reads it).
3. The grid: `B=... BIN=... ./one.sh <point> <row>` for each point and each row of `rows.txt` (four in parallel is
   safe), then `B=... python3 parse.py`.
4. Read only medians: a played draw names nothing (the lead's 06:23). A row is bisected by its median over 20 or more
   draws, and only once it is shown to have grown.

## The ear probe (one gear change: its measures and its audio)

`ear-probe.cpp.txt` is a hidden Catch2 case. Paste it at the end of the scratch tree's `tests/sim/combo/ComboTest.cpp`,
build `tee-tests-combo`, then `B=... BIN=... ./ear.sh <point>` (`EAR_DT` sets the nudges; `EAR_STEM`, `EAR_KIND`,
`EAR_FROM` and `EAR_TO` set the build, the scenario and the gear change). It prints, a line each nudge:
- `EAR`: the change, the clutch's closing, shaft and engine torque, speed, rms and the largest sample step at the
  change, at the closing and before;
- `SPARK`: the knock table in force, live knock retard, advance;
- `PRE`: the largest step 0.55 to 0.30 s before the change, and engine.flags, ecu.flags, speed, throttle, advance,
  knock retard and torque within 20 ms of it.

It writes `<point>_<dT>.raw` audio (float32 stereo, 48 kHz). **Rendered audio is never committed**: hand it to the
owner as session files.

For a table variant, copy the point's content/ and overlay the variant's files over it before running.
