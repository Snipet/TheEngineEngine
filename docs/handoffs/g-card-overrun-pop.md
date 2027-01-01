# Card (c): the inline four's pop on a fall, and the lift census (HEAT's control)

**Written 01:08Z, 1 Jan 2027, by G. A page: nothing filed.** The predictions and reads are in `g-predictions-24dec.md` (00:55 to 01:08Z).

## The engine and HEAT's measure

- The fixture (HEAT, 01:04Z, `probes/heat-pick-pop.cpp.txt`): `bike-superbike` written in one gesture as a flat-plane inline four (`engine.layout` 5, `pin` [0, 180, 180, 0], `fireRev` [0, 1, 0, 1]). It idles at 839 to 860 rpm.
- The superbike itself idles at 1352. So "the superbike let fall to 860" was the wording's, not an engine (the lead, 00:57Z).
- HEAT's 12.6 is a TICK: the sharpest one-sample second difference |x[i] - 2x[i-1] + x[i-2]| over the idle's own. Over 1 ms (48 samples), a thump, the same pop is 7.5. It is not a loudness.

## Measured: the inline four's fall, on pristine 1d41b0ad, 24 falls

- The falls (HEAT's control): pedal 0.1 until the crank is 1.5 times its idle (1258 to 1297 rpm), then pedal up, free, 1.5 s listened.
- **12 of 24 falls pop.**
- Where one pops: the tick 10.9 to 39.4 times the idle's (HEAT's 12.6 inside); the thump 7.3 to 8.1 (HEAT's 7.5); **the loudest 20 ms only 0.92 to 1.65 times the idle's (at most +4.3 dB)**.
- **Every pop is a POOR BURN** (`Combustion::charge`'s first kind: the last cycle burned under 0.75 of its charge, 20 kPa x (0.75 - cBurn) x 0.5..1): 3.3 to 8.0 kPa at the collector. None is the overrun's fuel cut: at 1300 rpm there is none.
- HEAT's reading by code (the overrun cut) and my prediction (the same) MISSED.

**So what the simulator means by that pop:**
- a diluted cycle, which burns badly as the engine falls to a lean idle;
- its unburned charge lit in the hot header;
- as the reference's carved pulse: a half-sine of 0.25 to 0.85 ms, then a crackle.

Its edge is sharp (the tick); its energy is small (20 ms barely moves). As a level it is not "22 dB over the idle": that figure is the tick's 12.6 read as if it were a loudness.

## What sources say

- NOT FOUND: no measured level of a road bike's decel pop (one search: dealers' and riders' pages only).
- What they agree on is the mechanism: unburned fuel reaching a hot exhaust and lighting there, often with a lean closed-throttle mixture or an air leak. They disagree on lean against rich.
- The nearest better-sourced piece (RevZilla's "decel pop vs backfires") calls decel pop "a milder, sustained crackle" against a backfire's single gunshot.
- So no figure to bound it by.

## The lift census: which shipped builds pop as hard on a lift (`probes/g-pop-lift-census.txt`)

Every shipped build (166, parts/ left out), floored at half its redline, pedal up, freed, 3 s; over its own idle's:
- **Tick at 12.6 or more: 84 of 166.** Thump at 7.5 or more: 92. **Loudest 20 ms at 3 times or more: 74.**
- **The overrun cut's pops (kind 2, 23 to 30 kPa) fire in 86 builds.** The poor burn's in 7.
- The hardest by tick:
  - engines/rotary-4: tick 1079, loudest 20 ms 435. Its idle's own sound is near silence, I believe: the ratio is not the pop's; NOT CHECKED.
  - two combo findings (x026-redline, x026-tiny-engine-supercharger): loudest 12.0 and 12.6.
  - x024: 9.9.
  - boost/turbo-four: tick 107, loudest 3.0.
  - engines/bike-i4-screamer and bike-i4-600: tick 98 and 79, loudest 3.9 and 4.7.
  - boost/twin-turbo-v8: tick 93.
  - the v16 and w16: tick 56 and 45.
- **Several loud ones count 0 pops of either kind** (inline-five-turbo-rally tick 94, the boxer four turbo 71, first and turbo-four-20-gdi 63, the hot vee 44, small-block-57-carb 39). My counters sit in the reference's charge() only. These run another path (the fuel or ECU model 1: the pulse account), or tick from something else on the lift (a gate, a shift). NOT READ.
- **So on a lift from speed, half the shipped builds tick as hard as the inline four's fall, or harder, by the overrun cut's pops,** and three or four are 10 times their idle's loudness or more. My prediction of a dozen or more at 10 times in loudness MISSED: three or four.

## For whoever takes the bound

- A tick's figure over the idle's is a fair guard against a click the simulator makes by mistake. It is not a measure of how loud a pop is, and it does not separate a pop from a click.
- A pop's loudness read over 20 ms (or a seat's LU) is the figure to bound. The inline four's fall reads +4.3 dB at most.
- The rotary-4's 435 and the zero-count loud builds want reading before any bound is set over the fleet.
