# The phase probe: the NEAR pull rows over shift timings (gate `sim` d872f13f)

X's measure of 31 Dec, 14:48:48 to 15:14:31 by `date -u`, at the lead's order. The tree is WN's with D's
`d-clutch-closing-v3` vehicle.fm (`sim` d872f13f, the gate's). The rows are the window night's NEAR pull rows
(`rows.tsv`: 23 rows, 31 row-events), all played on the gate's `sim`.

- **The play:** each row through the pull at 9 upshift timings, -0.3 to +0.3 s by 0.075 (`scenario()`'s
  `shiftPhase`, both upshifts after the pull-away), by the 5 nudges kBoundNudges each: 45 plays a row. Each play is
  judged against the row's kept reference, and each event's worst window is printed over its bound (`XP` lines).
- **The flat-plane V8 as built** ran on its own, against its corpus reference (`flat-plane-xp.txt`). The other 22
  rows are in `near-rows-xp.txt`.
- **`count.txt`** (`xphase-count.py`): per row-event, the median of 5 at the script's timing, the number of timings
  whose median of 5 is over 1 and over 1.1, the worst timing, and the medians pooled over +-0.075 s (15 plays) and over
  all 9 timings (45 plays).
- **`shuffle.txt`** (`xphase-null.py`, 2000 shuffles, seed 31): the same counts with the timing labels shuffled among
  the row's 45 plays, which is what copy scatter alone gives. "Spread" is the highest timing's median of 5 less the
  lowest's, and its p is the share of shuffles that spread as wide.

## What it shows

- **Most "over at some timing" is chance.** 25 of 28 row-events have some timing's median of 5 over 1, and 18 over
  1.1. But the shuffled labels give about as many on most rows, because the highest of nine medians of 5 is often
  over 1 for a row whose pooled median is 0.92 to 1.08. Those rows sit on their bound at every timing, and their
  verdict hangs on copy scatter, not on timing.
- **8 of 28 have a timing effect beyond copy scatter** (spread p < 0.05):
  - the mild six's lift on 5 rows (boost+fuel+ecu, engine.custom+boost+exhaust, engine.custom+boost+sound,
    engine.custom+valve+boost, engine.wallHeat+boost+ecu);
  - its shift 2-3 on 2 rows (boost+exhaust+sound, boost+sound+voices);
  - the small four's shift 1-2 on engine.custom+exhaust+ecu.

  Seven of the eight pool at 0.57 to 0.74 of their bound, and are over at 1 or 2 timings of 9: X-097's kind, a click
  at a few timings. Four of them are over by the median of 5 at the script's own timing (1.106 to 1.301).
- **Two rows are one.** boost+exhaust+fuel and engine.wallHeat+boost+fuel on the mild six's pull are the same to the
  bit, here and on the window night (all 40 copies): with boost and fuel on, exhaust.model and engine.wallHeat change
  nothing on that row. They count once: 27 row-events of 28.
- **The flat-plane V8** (by the median of 5, a coarse read): the limiter over at 3 of 9 timings, not in a cluster;
  shift 2-3 over at 2 of 9; shift 1-2 over at 8 of 9 (held by X-055). The judge's 40 copies at those five timings are
  running, to say whether each timing is over or its five draws were.
