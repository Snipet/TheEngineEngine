# G: the junction family: a size gliding steps what a junction and an end see once a control step

Card G, 24 Dec 05:55Z. Predictions, before any code (the lead's ruling of 04:58: one section for the family). Nothing
is coded; what was measured is in scratch (G's `duct/predictions.md`, `duct/tail-summary2.txt`).

## What was measured (23 Dec, 21:21Z to 22:35Z; 24 Dec, 04:55Z to 05:01Z)

The typed tail bore (the residual `g-solve-open` entered the fourth window with): idle, the tail's bore typed to 4/3 at
4 s, 75 starts 80 samples apart, the sharpest corner from 4 s over the same start left alone; median.

| arm (scratch tree on the wall stack, `c83d4e0e`) | `first` | roadster | hot vee |
|---|---|---|---|
| A, as it is | 2.94 (30 of 75 at 3 or over) | 1.34 | 2.32 (2) |
| B, the tail's junction holding the tail's old area | 2.74 | 1.36 | 1.43 |
| C, the open end's design held at the old bore | 2.55 | 1.35 | 2.34 |
| D, both | **1.44** (highest 1.68) | 1.37 | **1.13** |

- Two sources, both stepping once a control step while the bore glides: the junction before the tail sees the tail's
  area (its impedance in `zs`, its area loss `bKf`/`bKr`) in steps; the open end's reflection biquad and exit losses
  (`XEnd::design`, `slots.fm:1561`) are redesigned from the bore in steps. The meter takes the sharpest corner, so holding
  either alone leaves the other as the peak. On the hot vee the junction is the larger. (Predicted B under 1.9 on all
  three and C under 1.6 on `first`: both missed on `first`; D under 1.6 on all three: held.)
- The older exhaust: its tail landed in one control step reads 1454 times the engine's own with `g-solve-open`'s older
  half and 5158 without (`g-solve-open.md`, the last section); the half takes three quarters; the rest, by my reading,
  the older exhaust's own junction before the tail, the same kind.
- The hot vee's figures were read with its turbines on one scroll each (`twin-scroll-feed`): the junction's step is
  downstream of the turbine, but the figure is a ratio to the engine's own corner and would move with a fed scroll.

## The mend, three parts (none coded)

1. **The builder's junctions:** a pipe's impedance and its junctions' area losses move every sample across a control
   step while its area is moving (from the last control step's value to this one's), instead of in one step; at rest,
   the arithmetic as now (nothing moves, nothing is taken). In `network.fm`'s pair and node solves; the area loss from
   `slots.fm`'s `areaLoss`, which `shape()` sets.
2. **The open end's design:** while the end pipe's area moves, the reflection biquad's coefficients move every sample
   between the last control step's design and this one's (the same "only while it moves" as `g-solve-open`'s read-again);
   at rest, none taken. `ends.fm` and `slots.fm:1561`.
3. **The older exhaust's junction before the tail** (`exhaust.fm`): the same as (1), for its pipe-to-tail pair.

## Predictions and bounds, stated now

- **The typed tail bore, builder, 75 starts on `first`, the roadster and the hot vee:** with (1) and (2), every start
  under 3 on all three (the aim recorded); predicted medians near arm D's (`first` 1.3 to 1.8, the hot vee 1.1 to 1.8,
  the roadster 1.3 to 1.5). With (1) alone, `first` over 2.3 (C's arm says the end stays); with (2) alone, the hot
  vee over 2 (B's arm says the junction stays). Each part's break fails a case.
- **The older exhaust:** the typed drive of the older-exhaust case (6.28 against 6 on the first tree) under 6 with (3),
  and joins the case at 6 as recorded. The one-step landing (the form kept in scratch): under 6 with (3) and the half;
  I am least sure of this one (1454 now): if it misses, it is said.
- **The dragged drives and the half's case** stay green: the older-exhaust dragged case under 6; the 8-times case
  under 6 (3.31 now).
- **The census, written before its run:** 0 of 306 move in the hash's 3 s (the parts act only while a size moves,
  and no shipped file moves a size in that drive): a lower bound only.
- **Cost:** work only while a size moves; at rest none. Predicted: no change at rest in the cost case.

## What it needs

- A scratch tree on the branch's tip (the fourth window is on it), the three parts as above, the cases: the typed tail
  bore over 75 starts on the three engines as a [nightly] case and a few of its starts as a default case; the older
  exhaust's typed drive judged at 6; the one-step landing as the half's second case after (3).
- VER's or VER-G's read; IE-X's ear on the rows.

## On the list after this (not before)

- HEAT's finding (24 Dec): on the reference's exhaust, `truck-15l-six` as shipped (engine dyno, 1200 rpm, full pedal,
  warm), the exhaust valve's flow chatters sample to sample (cylinder 1, 175 to 230 degrees after firing: 267 Pa rms in
  the pressure's second difference at 96 kHz, up to 2.5 kPa a step); with `exhaust.model` 1 it falls from 198 Pa to 3
  between `valveSolve` 0 and 1. One look: is it heard at the tail, and is it the reference's own behaviour (held by the
  null test, not changed) or something our build of it adds. X-051 may be its kin.
