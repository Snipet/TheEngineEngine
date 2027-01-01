# X: combo's night on G's DRAFT (g-pipe-mean-v2-DRAFT.patch, fb28c71d)

Written after a `date -u` read of 08:52:58, 1 Jan. **This night stands on the draft, which is superseded by G's
v2** (the lead, 07:52). A finding here is a question for v2 to answer; it is not v2's verdict.

- **The tree:** fb28c71d laid with git am on X's 90d2c8d6 tree; sim a16c10cd, as G's. Combo's 150 night entries by
  v5, on 4 lanes, in K's parts order, started 06:40:06. Stopped by X at 09:54 at 64 of 150 entries, once G said its reds decided the draft and the lead asked for (B)'s night.
- **Against part B** (the same judge on faccf7a1), row for row:
  - every row on a build with no turbine is identical to the digit;
  - the references are unmoved;
  - the turbine rows move;
  - **21 confirmed reds at the stop: 20 on turbo-six-mild / pull and 1 on turbo-six / pull (the cut at 13.286 s),
    all with boost.model and no exhaust.model.** They fall at the 2-3 upshift (8.43 to 8.74 s), the cut at the
    pull's end (13.29 to 13.74 s) and the 1-2 upshift (6.43 s).
  - **The scales tied (09:55):** G's v2 copy at dT -0.171 reads 3.692. Through this judge on the draft (BOUNDPROOF_DT,
    no shift nudge) the same copy reads 4.25 at 8.584 s, and dT 0 reads 3.22, against the bound 3.04. The bound is
    1.76 x the same build's reference median at that event; the reference keeps its Turbo (the reference turbo at
    boost.model 0) and runs on the reference pipes.
- **mild-six-reds.txt:** each red row's combo line, its copies per event (the judge's order; copy 0 unmoved), its
  failure text with the time of the largest step, and its NEAR and second lines, as printed.
- **The row's spec:** build content/builds/combo/turbo-six-mild.json; scenario pull (Combo.cpp, Kind::Pull); the
  row's switches at 1 on top of it. The copies add the judge's nudges: afterSeed(dT), loadSeed(dT), 293.15 K, and the
  shift nudge for dT.
