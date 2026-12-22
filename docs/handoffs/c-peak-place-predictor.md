# Where a predicted peak is: the predictor's side of P's proposal (C, 22 Dec, 00:22 UTC by `date -u`)

This answers the lead's three questions (00:02) on docs/handoffs/p-peak-place-measure.md. It is documents only. The ruling is the host window's.

**The measure.** The tree is the branch's host on cc23135f. It does **not** include the simulator window's bake, so the six's tables are the ones from before the bake. I did not measure P's "after".

On each build, nine points span its top: the six from 6400 to 8000 rpm, the V12 from 7400 to 8900 rpm. They are read twice with `tee-dyno --predict --points 9 --top-point 0`:
- once as the validation reads them, at the settle tolerance 0.01;
- once with `--hold 4`, which holds each point at least 4 s of engine time (some 230 to 270 cycles) as the reference.

The difference is the settled point's error at 0.01.

## (a) Is ±1 % the points' real scatter near the top?

Not as a symmetric scatter. Most points near the top sit much closer than 1 %, but one point in nine can be some 3 % off, always the same way for a given point. The error is a **bias of a point still moving**, which the rule lets through, not noise around the steady value.

| Six (straight-six-32-high-rev), rpm | 6400 | 6600 | 6800 | 7000 | 7200 | 7400 | 7600 | 7800 |
|---|---|---|---|---|---|---|---|---|
| at 0.01, N m | 309.4 | 317.8 | 306.4 | 305.2 | 300.5 | 294.8 | 290.5 | 285.7 |
| held 4 s, N m | 317.1 | 315.5 | 305.3 | 305.0 | 300.7 | 294.6 | 289.7 | 285.7 |
| difference | −2.43 % | +0.73 % | +0.36 % | +0.07 % | −0.07 % | +0.07 % | +0.28 % | 0.00 % |

| V12 (v12-65), rpm | 7400 | 7588 | 7775 | 7963 | 8150 | 8337 | 8525 | 8712 |
|---|---|---|---|---|---|---|---|---|
| at 0.01, N m | 688.6 | 703.3 | 710.9 | **697.6** | 678.1 | 663.1 | 650.9 | 640.3 |
| held 4 s, N m | 688.9 | 701.4 | 706.3 | **677.5** | 677.1 | 662.9 | 651.3 | 643.4 |
| difference | −0.04 % | +0.27 % | +0.65 % | **+2.97 %** | +0.15 % | +0.03 % | −0.06 % | −0.48 % |

(The ninth point of each, at the redline, is on the limiter in both: −99.9 and −206.1 N m, left out.)

- **Near the top:** 13 of the 16 points are within 0.7 % of their hold, most within 0.3 %. On a top that is flat within 1 % that is enough to flip the highest point, but it is not a scatter of ±1 %.
- **The V12 at 7963 rpm** reads 2.97 % high, and gives the power curve a false bump: 581.6 kW between 578.8 and 578.7.
  - Its cycles after the heat settle go 681.7, 690.9, 698.8, 701.3, 700.8, 698.2, 695.2: still falling toward the hold's 677.5.
  - Two cycles in a row within 1 % of each other is a bound on the cycle-to-cycle step, not on the distance from the steady value. A drift of a few tenths of a per cent a cycle passes it.
- **The sweep's first point** (the six at 6400) is 2.4 % low: the rig is still warming into the sweep.

**So:** the 1 % band is not the right width for the error on its own. The error is mostly much smaller, and occasionally three times larger, in one direction. That supports P's M3 at 2 % (twice the tolerance) as the measure over the points, and it shows where the predictor can do better cheaply, in (b).

## (b) A cheaper way to state a peak's place, the same for every reader

**(1) One place in the host where a peak's place is decided, with its span.**
- A function on the curve, say `peakPlace(curve, quantity, share)`, returns:
  - the highest point's speed, as today;
  - the span of contiguous points within `share` of the peak, defaulting to twice the settle tolerance (2 %).
- tee-validate's row (P's M3), GARAGE's card, DYNO's overlay and the cockpit all call it. A top that is flat is then said flat, in the same words, everywhere.
- **Cost:** no run time, a few lines, and one test (a curve with a flat top gives a span, not a point).
- This is the cure for the readers. It does not change a single number the predictor measures.

**(2) A drift test in the settle, for the points that are still moving.**
- Beside "two cycles within the tolerance", the predictor also asks that the last few settled cycles show no trend: the slope over, say, the last 6 cycles times 6 is under the tolerance. A point that fails holds on until the trend is gone, at most as today's most.
- Read from the histories only; the test itself has not been run. The V12's 7963 point would fail it: its last settled cycles fall from 701.3 to 695.2, about 0.9 % over four. Whether the six's top points pass it is not measured.
- **Cost:** only the drifting points run longer, some 1 in 9 near a top, by a second or two of engine time. That is much less than M4's 10 to 20 % on every point, and it takes out the bias, which M4 only shrinks.
- It changes predicted numbers, so it wants the bake keys' version raised and a null over the shipped builds. That belongs to a host window of its own.

Recommended: (1) now, with P's M3. (2) after it, measured on the 17 NA archetypes before it is ruled.

**What (2) cannot do:** place a peak on a top that is really flat. That is the six's after the bake by P's measure (within 0.3 % at 0.003). Only (1) says that honestly.

## (c) GARAGE's card has the same fault today

GarageView.cpp:530 and GarageWorkspace.cpp:713 print "at N rpm" from `peakTorque().speed` and `peakPower().speed`, the single highest point of the predicted curve: P's M0. The cockpit (Cockpit.cpp:342, :355) reads the same.

So on the six the card's "at … rpm" moves by as much as the validation row does (7081 / 7840 / 7241 on P's three grids).

**What the card should say:** the span from (b)(1), "at 6600–7850 rpm", when it is wider than one grid step. When it is not, the single speed, "at 7850 rpm". The peak's value stays as it is: within the span, all values are the peak to within its own error.

The card is U1's to word, and peakPlace is mine. It goes in the same host window.

## Ruled (the lead, 00:25): peakPlace, filed as a patch (22 Dec, 00:44 UTC)

**docs/handoffs/patches/c-peak-place.patch**, sha256 `e1b347d6c22dbaa0c11ddc2110571b9e3681d8d226553ecc81ecdde6f8adefb2`. One commit on c-endgesture-reserve, the fourth of the host window's. It needs [soak] (host). Areas: host (Predict.h, Predict.cpp), tests/host (PredictTest.cpp).

- `PeakPlace peakPlace(const PredictCurve&, PeakOf, double share = kPeakShare)`, and the same on plain speed and value lists. It returns:
  - `found` and `value`;
  - `speed`, the highest point's, which is today's single speed;
  - `from` and `to`, the contiguous points around it within `share` of its value;
  - `centre` and `points`;
  - `openBelow` and `openAbove`, set when the span reaches the curve's first or last point read.
- `kPeakShare` is 0.02.
- No number the predictor measures changes, and no reader is changed yet.
- **Cases:** a flat top, a peaked curve, a plateau cut by the curve's end (with the limiter's point and an invalid one not read), and no point.
- **Broken by hand:** ignoring the share fails PredictTest.cpp:79–:82, :108–:110, :120 and :122; never open above fails :110 and :122; reading the limiter's point fails :110.
- **Measured:** the whole default tier on the four commits: "100% tests passed, 0 tests failed out of 752", 14m49s. Lint ok, build clean.
- **P has the shape.** P's validation rule: the span reaches the band, and its centre lies within the band widened by half its width on each side.
- **The drift test** waits for the measure on the 17 NA archetypes, as a document, after the host window's patches are filed.

### Refiled on the lead's two amendments (22 Dec, 01:05 UTC)

These follow P's measures. Bridging is 1650cc52 and every span is b93eced5. The sum above is the refiled file's.

- **PeakPlace is now {found, value, speed, spans}.** Each span is a PeakSpan {from, to, centre, value, speed, points, openBelow, openAbove}.
- **How a span is made:** it holds the points within `share`, contiguous but for gaps of up to `bridge` points under the share. The default, kPeakBridge, is 2.
- **Order:** every span is returned. The highest point's span is spans[0]; the others follow by their own highest, the higher first.
- **New cases:**
  - a top split by one rough point reads as one span, and bridge 0 splits it;
  - a lower hump more than two points away is a span of its own, after the first;
  - two humps and a trough give two spans, the highest's first. With their heights swapped, the same two spans come the other way.
- **Broken by hand, each compiling:**
  - no bridge fails PredictTest.cpp:144;
  - one span only fails :150, :159 and :172;
  - no ordering fails :160–:164 and :180–:183;
  - ignoring the share fails fifteen lines.
- **Measured:** the whole default tier on the four commits: "100% tests passed, 0 tests failed out of 753", 16m46s. Lint ok, build clean.
