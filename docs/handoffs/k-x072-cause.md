# X-072's cause read: car.model with neither boost.model nor ecu.model on a pull (the steward)

Written 10 Dec 2026, about 22:39 UTC by date -u. The tree was a scratch one: 3605efe7 plus item 15's ten commits and
item 19's three (docs/handoffs/k-item19.md). Neither touches the vehicle, the reference ECU's limiter or the shift
cut, and turbo-v8-dual is not a governed diesel.

The tools were tee-tests-combo's hidden "[.boundproof]" (BOUNDPROOF_REF=1, BOUNDPROOF_DT=0) and a scratch-only probe.
The probe was a hidden case that played the pull with car.model off and on and printed telemetry every 0.25 s. It
was not committed.

## The cause

**car.model's tyres spin through all three gears of the turbo V8's pull. The engine flares to its redline and sits
on the reference ECU's limiter for over six seconds. Both shift cuts and the limiter's windows then land on an
engine that is cutting and refuelling every few tens of milliseconds.**

- The spin, in sim/vehicle/vehicle.fm:809-810: VEH_FLAG_SPIN is set while a driven tyre's slip is over 1.5 × its
  curve's peak. In the probe, car.flags reads 1 from about 3.9 s, the pull-away, to 10.5 s, the lift.
  - The build is 1700 kg, rear drive, "Sport" tyres (content/builds/combo/turbo-v8-dual.json:93-104).
  - Its torque at full pedal is about 1000 N m in the reference (engine.torque in the probe).
- The limiter, in sim/ecu/ecu.fm:247-250 and :261: with boost.model and ecu.model both off, nothing takes torque off
  a spinning wheel.
  - No traction control (ecu.model 1's), no soft limiter, no boost cut.
  - The only thing holding the engine is the reference ECU's hard fuel cut at redRpm, with 140 rpm of hysteresis,
    decided every 16 samples.
- The shift cut, in sim/vehicle/gearbox.fm:234: the same 60 ms all-cylinder cut as the reference's own (ref/engine.fm:1665).
  - The cut is not what differs. What differs is the engine it lands on: at the limiter, not at 6000 rpm and rising.

## The figures (probe, engine.speed in rad/s; car.speed in m/s)

| t (s) | reference: engine / car / gear | car.model: engine / car / gear / car.flags |
|---|---|---|
| 4.0 | 213 / 4.6 / 1 | 683 / 2.1 / 1 / 1 (spin) |
| 5.0 | 615 / 14.9 / 1 | 683 / 6.0 / 1 / 1 |
| 6.5 | 643 / 29.8 / 1 | 668 / 11.8 / 1 / 1 |
| 7.0 | 489 / 33.0 / 2 | 671 / 13.7 / 2 / 1 |
| 8.5 | 632 / 43.6 / 2 | 656 / 19.0 / 2 / 1 |
| 9.0 | 495 / 45.7 / 3 | 663 / 20.6 / 3 / 1 |
| 10.5 | 576 / 53.5 / 3 | 658 / 24.8 / 3 / 1 |

The reference's car reaches 53.5 m/s by the lift; car.model's reaches 24.8. In the reference, the engine drops
about 150 rad/s at each upshift. Under car.model it does not drop at all: the wheels are already spinning, so the
new gear only changes how fast they spin.

## The windows (boundproof at the nominal copy, both sides)

| row | limiter windows (case / reference) | span of the case's limiter windows | over its bound |
|---|---|---|---|
| car.model / turbo-v8-dual / pull | 135 / 2 | 4.24 to 10.75 s | shift 2-3, 2.90 against 2.58 at 8.517 s (click-shift-cut) |
| engine.custom+car.model+sound.model / turbo-v8-dual / pull (the 10-of-17 row) | 45 / 2 | 4.74 to 10.72 s | shift 2-3, 2.85 against 2.58 at 8.583 s (click-shift-cut) |

In both, the case also counts each shift twice and plays a 3-2 downshift that the reference doesn't (two of each,
at about 6.7 and 7.0 s, 8.5 and 9.0 s, 11.1 and 11.5 s). The reference has one 1-2 and one 2-3. I read this only
from the window list and haven't followed it into the judge. It may be the judge's events reading car.model's
gearbox telemetry (car.flags 16 | 32) as well as the paddle's.

So the row's verdict is the shift 2-3's excess: at 8.5 s the shift cut lands within the limiter's own on-off
cutting. Its limiter windows each stay under their bound (3.25), but there are 20 to 70 times as many as the
reference has, so a by-time fallback or an unlucky copy can put one over. That fits X-072 being 8 upshifts, 1
downshift and 8 limiters across 9 rows (docs/plan/x068-like-for-like-bound.md:610).

## What it is not, and what was not done

- Not the shift cut's code: car.model's gearbox (gearbox.fm:226-241) is a line-for-line copy of the reference's
  paddle shift (ref/engine.fm:1655-1676).
- I did not read ecu.redRpm on the two sides. The reference touches its limiter twice, at 6.92 and 8.93 s, just
  before each upshift, so both sides have a limiter near the 656 to 683 rad/s (about 6300 to 6500 rpm) the
  car.model side sits at.
- Not proved: that traction (ecu.model 1's traction control) or a soft limiter clears it. X-072's family excludes
  both by definition, so whether X-072 is a finding against car.model's tyres, or an accepted outcome of a 1000 N m
  rear-drive car with no traction aid, is the owner's or the lead's to rule.
- Not run: the other seven X-072 rows, and any copy other than the nominal (dT 0).
