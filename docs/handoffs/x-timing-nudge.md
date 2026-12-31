# A nudge of timing among a row's copies (X's card, a DRAFT: the count in; the records' figures pending)

Written by X, 31 Dec, from after 14:57:04 by `date -u` (the read of the lead's word of 14:56:49). It goes with `x-known-ceiling` v3 in the
push after the round if it is ready and read; if not, v3 goes alone and this follows before the next `sim` window.
Nothing here changes B: its `sim` is the gate's, and the gate's verdicts are the same to the digit.

## Why

A pull row's verdict hangs on where its upshift lands, on more rows than one.

- **X-097** (boost+fuel+car / turbo-six-mild / pull / lift): 0.65 of its bound on the window's `sim`, 1.18 on the
  gate's, at the script's own timing, because D's file moved the 2-3 lock by some 25 ms. D's sweep over plus and minus
  0.3 s in 144 steps: over at 34 of 144 timings without the file and 43 with it, the figure running in waves some tens
  of ms long (`d-clutch-closing.md`).
- **The flat-plane V8 as built, pull** (the phase probe, d872f13f, 9 timings from -0.3 to +0.3 s by 0.075 s, 5
  nudges each, the median of 5 a coarse read): the limiter over at 3 of 9 timings, shift 2-3 at 2 of 9 (0.943 at the
  script's timing, held by no record), shift 1-2 at 8 of 9 (held by X-055).
- **The 22 NEAR pull rows** (the same probe, `probes/x-phase-near/`): 8 of 28 row-events have a timing effect beyond
  copy scatter, by a shuffle of the timing labels (spread p < 0.05). They are the mild six's lift on 5 rows, its
  shift 2-3 on 2, and the small four's shift 1-2 on one. Seven of the eight pool at 0.57 to 0.74 of their bound and
  are over at 1 or 2 timings of 9: X-097's kind. Four of them read over at the script's own timing by the median of
  5 (1.106 to 1.301). The other 20 sit on their bound at every timing (pooled 0.67 to 1.08): their verdict hangs on
  copy scatter, which the copies already judge, and not on timing.

So each `sim` window that moves a forward shift's lock by a few ms tosses each such row's coin afresh, and the night's
verdict says where one timing fell, not what the row does.

## The nudge

- **Each copy gets its own timing.** Copy j of a pull or tour row (j >= 1) plays its upshifts after the pull-away (the
  ones `scenario`'s `shiftPhase` already moves) by
  phi_j = A x (-1, +1, -1/2, +1/2) for j = 1 to 4, and A x (2 frac(j x 0.6180339887) - 1) from j = 5, with
  A = 0.075 s, beside the temperature it already has. Copy 0 stays at phi = 0: the night's own play, the first block and the default
  tier (the 293.15 K copy alone) are unchanged, and so is every figure a gate reads at copy 0.
- **A function of j alone**, not of the clock or the machine: the night stays deterministic across machines and its
  coin is still tossed per change of `sim` only. The first 5 copies stand A/2 apart over the whole span; the
  golden-ratio step then fills it: every timing in the span lies within 0.15 A of one of the first 15 copies and
  0.03 A of one of the first 40 (golden steps alone left the first 5 a gap of 0.47 A, so they are fixed).
- **A = 0.075 s** is two to four of D's waves, inside D's swept span, and the probe's own step: its timings 0.075 s
  apart do not cluster, so the span is wide enough for the median to read the row rather than one wave. (The count
  may move it; it is a constant in Combo.h, `kShiftNudge`.)
- **The reference plays the same phi_j at copy j.** The bound is 1.76 x the median of the reference's copies; with
  the row and its reference nudged alike, the ratio compares like with like. The flip references' by-time bound (v3:
  40 copies) is drawn the same way.
- **The kept store's key adds A** (beside the exe, `sim` and content hashes), so no reference drawn without the nudge
  is read with it.

## The pooling

The arithmetic is v4's, unchanged: 5 copies, then 15, then 40; red when the interval's low end (the 4th of 15, the
14th of 40) is over 1 + width. What changes is what the copies are: draws over timings AND temperatures together. So:

- A row over at most timings is red at any window, where today it is red only at the windows whose timing is over.
- A row over at one timing in four or five (X-097's case: 24 to 30 % of D's timings) pools under its bound, and is
  green at every window, where today it is red at some and green at others. The probe's seven such rows pool at 0.57
  to 0.74 of their bound over all 9 timings.
- **That second case is a real click that pooling does not show.** The second line carries it, printed and never
  red: each nudged row prints its worst timing's figure and the share of its copies over 1. A record is not needed to
  keep it out of red; it is needed to keep it in view: the card for its source stays open on its owner's page.

## What a record's ceiling then means

A record's median and ceiling become the row's pooled median over timings and temperatures (40 copies, the judge's
own), and its ceiling 1.085 x that, as x-known-ceiling rules. Every record judged over copies is measured anew under
the nudge, each named with its figure (FIGURES PENDING: 40 copies each, after the 22 rows):

| record | row | today (median, ceiling, floor; in excess) | under the nudge |
|---|---|---|---|
| X-092 | (tour / cut, 3 rows) | 2.68 / 3.33 / 1.68; 2.43 / 3.47 / 1.62; 2.37 / 3.49 / 1.62 | pending |
| X-096 | (tour / cut) | 5.00 / 6.17 / 1.02 | pending |
| X-097 | boost+fuel+car / turbo-six-mild / pull / lift | 2.920 / 3.382 / 1.21 | pending |

- The records without copies (X-094, X-095: kind "sound", median 0) hold by event and are not measured.
- The 170 records of `Known.h`, X-055 among them, hold by event; the held list is made again by the list mode, run
  WITH the nudge on B's final `sim` after the round, so a held row's ceiling is already a pooled one.
- **VER-S's two notes (15:09:48), both for the after-round file:**
  - A filed record's row plays to 40 copies and never stops at 15. A ceiling that is a median of 40's 8.5 % must
    meet a median of 40. At +0.09591 VER-S's first 15 have their 4th at 1.24, so the row would stop at 15 with a
    median of 3.508, over 3.382: ROSE, from a median of 15. The cost is 25 copies for one row a night.
  - The floor is taken from the lowest median of five neighbouring timings, not from single draws: 3 of D's 140 such
    medians are under 1.21, against 18 of 144 single draws. Under the nudge the pooled median replaces it, so a quiet
    timing can no longer make a record stale. In either case staleness is said, not red.
- X-097 under the nudge most likely pools between its floor and its bound: held, and said. If it pools under its
  floor (1.21) and the bound, it is stale, and comes out (said, not red: the after-round file's mend).

## Its cost in runs a night

- **Copies: none added.** The nudge rides on the copies the judge already takes (5, 15, 40); each copy is the same one
  run.
- **Stages: some rows go further, by a count these rows cannot give.** In v4 a row whose median of 5 is at
  kNearLow (0.85) or under stops at 5. With the nudge, a row quiet at the script's timing but loud at others can pass
  0.85 and go to 15. A row loud at the script's timing alone can fall under it and stop. The NEAR rows cannot measure this: they are NEAR because they went to 40 copies at the script's timing.
  It is measured by the first nudged night against the window night's stage counts (both printed), and it is
  bounded: a row going to 15 costs 10 copies, and to 40 costs 35.
- **References: drawn anew once** per change of the key, as now; the nudge adds no reference copies.
- **The list mode:** the same runs (about 140k before its stops); its stops are crossed as above.
- **The records' measure (once, now):** 5 rows x 40 copies, and their references.
