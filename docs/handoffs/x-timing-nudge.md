# A nudge of timing among a row's copies (X's card: the span ruled; coded on a local tree; in the file after the round)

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

- **Each copy gets its own timing, named by the copy itself.** A copy is named by its k = lround(dT / kNudgeStep) and
  its seed family (`copySeed`), and a row's copy k and its reference's copy k already share a seed. The nudge is a
  function of that name, `shiftNudgeFor(dT)`: the copy's upshifts after the pull-away (the ones `scenario`'s
  `shiftPhase` already moves) are moved by it, beside the temperature the copy already has.
  - Copy 0 (k 0, family 0) is never moved. The night's own play, the first block, the default tier (the 293.15 K copy
    alone) and every figure a gate reads at copy 0 are unchanged.
  - The night's copies 1 to 4 (kBoundNudges, k = -14, -6, +6, +14) stand at -A, +A, -A/2, +A/2: the first five copies
    are A/2 apart over the span.
  - Every other copy stands at A (2 frac(m g) - 1), with g = 0.618... and m = k + 1000 x family. Every timing in the
    span lies within 0.10 A of one of the night's first 15 copies, within 0.06 A of one of its 40, and within 0.04 A
    of one of a combination reference's 81 (k = -40 to 40).
- **A function of the copy alone**, not of the clock or the machine: the night stays the same on every machine, and
  its coin is still tossed per change of `sim` only.
- **The reference is nudged alike.** Its copy k plays the same timing as the row's copy k. The bound is 1.76 x the
  median of the reference's copies, so with both nudged the ratio compares like with like. The flip references'
  by-time bound (v3: 40 copies) is drawn the same way.
- **Where it is set:** `ShiftNudgeScope` is set around each copy's make(dT, ...) at the five places a copy is played:
  the night's copies 1 to 4, playTo, the confirming draws, the reference's copies, and its by-time copies.
  `scenarioOn` adds the scope's offset to every upshift after the pull-away. Scenarios built by hand outside
  `scenario()` (SwitchTest's flips) are not moved.
- **The kept store's key adds A** (beside the exe, `sim` and content hashes), so no reference drawn without the nudge
  is read with it.

## The span: A = 0.15 s, and why

The lead's question (15:34:20): is +-0.075 s the right span? A real change between two `sim`s moves a shift's lock
by D's 25 ms, and N3's sweep's cluster runs 12 to 190 ms. The span should pool the timings a real change can reach,
and no wider, or a row's verdict becomes an average over clicks nobody would meet. Measured on the nine
timing-hung rows of the phase probe (the eight NEAR row-events and the flat-plane V8's shift 2-3) and X-097 (D's
sweep), with v4's stages simulated by drawing copies over the span about a centre c, the timing a `sim` would move the
shift to (`probes/x-phase-near/span.txt`, `span.py`; 4000 nights a cell, w = 0.04):

| span | cells (row x centre -0.075, 0, +0.075) with a red at 20 % or more | copies a timing-hung row takes (mean of 10) |
|---|---|---|
| none (today) | 10 of 30 | 22.9 (11.7 to 32.8) |
| +-0.075 s | 0 of 30 | 21.5 (11.6 to 37.6) |
| +-0.15 s | 0 of 30 | 16.9 (9.1 to 38.6) |
| +-0.225 s | 0 of 30 | 14.0 (6.9 to 39.1) |

- **What each span judges as it should.** "As it should" is the verdict the row's timings within a real change's reach
  give pooled: under its bound for all ten (pooled over +-0.225: 0.59 to 1.00). Every span judges all ten as it
  should at all three centres: 30 of 30 cells each. Without the nudge 10 of 30 cells are red one night in four or
  five, and which centre is red turns on where the shift falls.
- **What separates them is steadiness.** D's sweep is at 4.2 ms steps, so X-097 can be read at every centre within
  +-0.075 s. The pooled median then ranges, over 35 centres:

  | span | without D's file | with it |
  |---|---|---|
  | none | 0.44 to 1.44 | 0.42 to 1.79 |
  | +-0.075 s | 0.54 to 0.78 | 0.76 to 0.84 |
  | +-0.15 s | 0.64 to 0.70 | 0.76 to 0.81 |
  | +-0.225 s | 0.62 to 0.71 | 0.72 to 0.80 |

  At +-0.075 a move of the lock within its own span still moves the pooled figure by up to 0.23. At +-0.15 that is
  0.06. +-0.225 is no steadier, and it reaches past the 190 ms a real change has been seen to reach.
- **So A = 0.15 s:** the narrowest span that is steady under a real change's move, and inside that change's reach. It
  also costs fewer copies than +-0.075: a click at a few timings pools lower, and more often stops at 5.
- **How far to trust the table:** without the nudge, each of the nine probe rows is drawn from its 5 plays at the one
  timing, and X-097 from D's single draw at each timing, so its one red cell (1.00) is that draw's. The judge's own
  40 copies at the script's timing read 1.18 and were red at the gate, so the cell is right in kind.
- **Not measured:** steadiness on the nine probe rows below the probe's 75 ms step, and the 20 rows that sit on their
  bound (flat over timing, so the span should not move them). The first nudged night prints both stage counts.

## The pooling

The arithmetic is v4's, unchanged: 5 copies, then 15, then 40; red when the interval's low end (the 4th of 15, the
14th of 40) is over 1 + width. What changes is what the copies are: draws over timings AND temperatures together. So:

- A row over at most timings is red at any window *once it takes its copies*, where today it is red only at the
  windows whose timing is over. Copy 0 is unmoved, and it still opens the gate: a row takes copies only when copy 0
  is over 0.80 of a bound, or has a click or a dc fault, or the row is bimodal, held or filed. On a window whose shift lands where copy 0 is quiet, the row
  takes no copies and is green. VER-S (31 Dec 18:48) counted this in the phase probe: of the 17 row-events pooled at
  0.95 or over within the span, 103 of 765 single plays are at or under 0.80 (13 %). A held or filed row always takes
  its copies.
- A row over at one timing in four or five (X-097's case: 24 to 30 % of D's timings) pools under its bound, and is
  green at every window, where today it is red at some and green at others. The probe's seven such rows pool at 0.57
  to 0.74 of their bound over all 9 timings.
- **The gate is copy 0's, and it is unmoved** (VER-S, 18:48; the lead's question: what it leaves, and whether 0.80 can
  come down). A row takes copies when copy 0's worst event is over 0.80 of its bound (or it has a click, a dc fault,
  or a record). On the phase probe's 17 row-events pooled at 0.95 or over within +-0.15 s (425 plays), the share of
  plays the gate would let pass with no copies:

  | gate | by the event at its bound | by the row's worst event (as the judge reads it) | rows more a night (window night) | runs more |
  |---|---|---|---|---|
  | 0.80 (today) | 12.2 % | 4.5 % | 0 | 0 |
  | 0.75 | 6.8 % | 1.6 % | 203 (120 pull or launch) | 812 |
  | 0.70 | 3.1 % | 0 of 425 | 553 (317) | 2212 |

  So a row at its bound is judged without copies about one night in twenty-two (VER-S's 13 %, one in eight, reads by
  the event alone). At about 10 s a run, 0.75 costs some 2.3 core-hours a night and 0.70 some 6. Both counts are 4
  runs a row (to 5 copies); rows that then go to 15 or 40 cost more. RULED (the lead, 19:28, revised at
  19:29 after K's reckoning): THE VALUE IS SET AT THE PUSH, by K's final reckoning, not now. With 0.75 the night's two
  parts come to some 228 min each on the middling runner, within 5 of the 233 at which a part must be split, before
  the filed rows' 40 copies are counted. `kCopyGate` in Combo.h is one number in one place with the three figures
  beside it, and the file keeps 0.80. It lands at 0.75 if every part then stays under 233 min (in two parts, or three
  if the owner says yes), and at 0.70 only in three parts and only if it fits. Case: copy 0 just over kCopyGate takes
  the row's copies, and just under does not (HeldTest); a gate of 0.90 makes the case red.
- **That second case is a real click that pooling does not show.** Only a filed row says it: its record's line
  prints, every night, NEAR or not, its median, how many of its copies are over the bound, and copy 0 (`filedSaid`;
  X-097 as a watch). A row with no record prints only its copies' figures (the `copies |` lines) and any NEAR line,
  with no worst timing named. So a record is not needed to keep such a click out of red; it is needed to keep it in
  view, and the card for its source stays open on its owner's page. (The draft said every nudged row prints its worst
  timing's figure and its share over 1: the file does that for filed rows alone. VER-S, 18:48.)

## What a record's ceiling then means

A record's median and ceiling become the row's pooled median over timings and temperatures (40 copies, the judge's
own), and its ceiling 1.085 x that, as x-known-ceiling rules. Every record judged over copies is measured anew under
the nudge where the nudge reaches it. **It reaches only the pull and the launch.** The tour plays no upshift (start,
idle, free revs to the limiter, a lift, a blip, off: `steps()`), so a tour row's copies are the same runs with the
nudge as without it, and its reference too:

| record | row | today (median, ceiling, floor; in excess) | under the nudge |
|---|---|---|---|
| X-092 | boost+exhaust+voices, boost+sound+voices, boost+exhaust+sound / turbo-six-mild / tour / cut | 2.68 / 3.33 / 1.68; 2.43 / 3.47 / 1.62; 2.37 / 3.49 / 1.62 | the same: a tour, not moved |
| X-096 | as built / pickup-diesel-67-inline-six / tour / cut | 5.00 / 6.17 / 1.02 | the same: a tour, not moved |
| X-097 | boost+fuel+car / turbo-six-mild / pull / lift | 2.920 / 3.382 / 1.21 | 2.030 / 2.416 (a watch's red ceiling) / 1.19: the median of 40 nudged copies, 0.882 of the nudged bound 2.302; 17 of 40 over; its 14th of 40 0.662: green by its copies, held and said |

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
- **X-097 under the nudge** (`probes/x-known-x097/nudged-0.15.txt`; on d872f13f, 15:47 to 15:55): the nudged
  reference's lift bound is 2.302, 7 % under the unnudged 2.477. The median of the 40 nudged copies is 2.030 in excess,
  0.882 of that bound; 17 of 40 are over, and the 14th of 40 is 0.662. So the row is green by its copies. Copy 0 is
  unmoved and reads 4.43, as at the gate. The record is set right with these figures: the median is the median over
  timings and temperatures, the ceiling a red one at 1.19 x that median (2.416; first 2.203, by 8.5 %, before the
  lead's ruling of 18:48), and the floor is the
  lowest median of five neighbouring timings in D's sweep (1.19). It is held and said each night. If `g-pipe-mean`
  lands and the row falls under 1.19 and its bound, it is stale, and said.
- **What a watch lets through, measured by VER-S (18:48), and the red ceiling that closes it:** X-097's lift raised
  1.5 times read NEAR and green (median 1.32 of the bound, its 14th of 40 0.993): a watch that cannot go red is a note.
  RULED (the lead, 18:48:57): the watch keeps a red ceiling no looser than the round's record. X-097's is 1.19 x its
  median over 40, 2.416 (`"watch"` in Filed.h). The row is RED when its median over 40 is over it AND the 80 pooled
  with 40 fresh draws are too (judgeCopies' `watchPooled`; the same confirming as x-known-ceiling's).
  - The law, by resampling the 40 measured nudged copies, 3 x 50,000: a false red 0.91 to 0.98 % of the times nothing
    moved (under 1 in 100, with a thin margin). The 40 alone would give 6.5 %, and 2.203 (my 8.5 %) 29 %.
  - Its power, every copy scaled: a click grown 1.19, 1.3 and 1.5 x is red on 34, 70 and 88 % of nights.
  - **SUPERSEDED (the lead, 20:57, on VER-S's read):** the 0.91 to 0.98 % takes the 40 filed copies as the whole
    truth. The record is itself a draw: allowing for it, VER-S gets 7.7 % on average at 2.416, and over 26 % in one
    draw of ten. So X-097 is filed again from 200 nudged copies (21:19 to 21:28; `probes/x-known-x097/nudged-200.txt`:
    median 1.966, 82 of 200 over). Resampling the 200 for the record AND for the night's 40 and 80, no N gives 1.19 x
    under 1 in 100: it is 1.5 % with the record exact and 1.8 % from 200. The least ceiling that does, by that law, is
    **1.24 x, 2.438**: a false red on 0.5 to 0.7 % of nights nothing moved, and red on 23, 58 and 93 % of nights for a
    click grown 1.19, 1.3 and 1.5 x.
  - **What that makes it (the lead, 19:28):** at 1.19 x the watch sees one night in three. It is a watch for a click that
    GROWS, not a tripwire: a growth of a fifth will be found within some three nights, not on the first.
  - The false-red figure is an estimate of a re-drawn night by resampling, not a measured night.
  - Cases: FiledWordTest (over at 40 and confirmed: ROSE; over at 40 and not confirmed: said, "not by the 80 pooled";
    under: said) and HeldTest (a watch over its ceiling draws its 40 fresh copies, and only then). Mutations: the red
    never given, and no confirming: each case red.
- **The prediction (15:47:14) missed twice:** the bound was within 3 % (it is 7.1 % under), and the median was 0.55 to
  0.85 of it (it is 0.882). The excess (1.36 to 2.11) and "not red" were hit.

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

## The file after the round (X's tree, local, not pushed)

At the lead's ruling of 15:50:04, the push after the round carries `x-known-ceiling` v3 with the nudge, the stale
check's change and X-097's text. The commits, over v3's 240e0081:

- **6eea2c34, the nudge:** `kShiftNudge` (0.15 s), `shiftNudgeFor`, `ShiftNudgeScope` at the five places a copy is
  played, the kept store's key holding A, and `NudgeTest.cpp` (two fast-1 cases).
- **2b579532, X-097 as filed** (6f93cb68's record, unchanged).
- **21bd6104, the rest:**
  - A filed record's row plays its 40 copies at once (`filedEventsFor`, judgeCopies' `forty`): VER-S's first road
    to a false red, closed. Its case is nightly: 5 copies without a record, 40 with.
  - The floor's stale check prints "STALE ... said, not red: take the record out", with no FAIL_CHECK. The count's
    and the bimodal records' stale checks are unchanged: they are red as before, and the ruling named the floor's.
  - X-097 set right: N4 as owner, N3's trace named, the figures over timings and temperatures (2.030; a watch, its red ceiling 2.416), and
    the floor from medians of five neighbouring timings (1.19): VER-S's second road, closed.

Its whole tier first, then the sum to VER-S. The first nudged night is to be printed in full on the page by a hand
not X's when the push after the round is assembled: the stage counts of the 20 flat rows, and steadiness under the
probe's 75 ms step.
