# X-072: is six seconds of wheelspin what the turbo V8 should do? (D, the vehicle's owner; 10 Dec, 22:5x UTC)

The lead asked at 22:42 UTC, on the steward's read (k-x072-cause.md): under car.model, with neither boost.model nor
ecu.model, the turbo V8's pull spins its tyres from 3.9 s to 10.5 s.

**My answer: yes, by the car's own figures, through first and second. Third is the heat's doing:**
- With cold tyres, third asks for about as much as the tyres hold.
- With tyres the spin has already heated, it asks for more.
- The spin's acceleration is the sliding friction's, measured to within 1 %.

The doubled shifts are the judge counting each one twice. The 3-2 is the scenario's own press at 11.0 s, honoured
because the car is slower. **X-072 is the car's nature, and should become a known record with that reason.** One judge
change (the doubled shifts) is proposed for X.

**What I measured:**
- Hidden, run-only probes on 240e41e8. Not committed.
- `[.x072]` (tee-tests-combo): `scenario(Kind::Pull, "combo/turbo-v8-dual", car.model)`, its telemetry every 0.25 s.
- `[.x072r]` (Bench): car.model's own gearing and tyre-curve fields.
- Run at 22:44-22:46 UTC.

## The figures the model uses

**The tyres (`Sport`, tyre.fm:49 row 2):**
- Peak `mu` 1.10, warm, at a nominal load of 4000 N, losing 12 % of `mu` per nominal load added.
- Working window 335 ± 35 K, losing up to 22 % of the grip 60 K above it.
- The curve's peak is at a slip of 0.0999.
- The curve's tail S(1) is 0.701 of the peak (`car.m1.curve.tail`), so a spinning tyre keeps 70 % of its peak.

**The gearing (autoGearing):**

| | 1st | 2nd | 3rd |
|---|---|---|---|
| gear ratio | 3.15 | 2.18 | 1.62 |
| overall ratio (final drive 2.283) | 7.19 | 4.98 | 3.70 |

The tyre radius is 0.34 m and the gear efficiency 0.97 (the Spec's default). The model's `peakTq` is 806 N m. The steward
read about 1000 N m in the reference.

**The force asked at the rear tyres** (T x overall x 0.97 / 0.34):

| gear | at 806 N m | at 1000 N m |
|---|---|---|
| 1st | 16.5 kN | 20.5 kN |
| 2nd | 11.5 kN | 14.2 kN |
| 3rd | 8.5 kN | 10.6 kN |

**What the rear tyres hold** (`d = fz x mu x grip x ls`, tyre.fm:227):
- At rest: 3836 N on each rear tyre, so a peak of 4240 N each, **8.5 kN** for the pair.
- Under the pull's weight transfer: 4476 N each (measured, 4.5 to 6.5 s), so a peak of 4853 N each, **9.7 kN**. Sliding
  at the curve's tail: **6.8 kN**.
- At 450 K, the spin's end, the grip is x 0.78: a peak of 7.6 kN and **5.1 kN sliding**.

So:
- **First and second ask for 1.7 to 2.1 and 1.2 to 1.5 times the peak.** Any car with these figures and a flat pedal
  spins there.
- **Third asks for 0.9 to 1.1 times the cold peak.** That is marginal: it would hold or just break away on cold tyres.
  By 8.75 s the tyres are at 407 K: grip x 0.86, a peak of 8.4 kN, and they are already sliding. A sliding tyre gets its
  grip back only if the force asked falls below what it holds sliding. Nothing in this family drops the torque:
  - no traction control (ecu.model's);
  - the engine on its limiter, held at the redline by the spinning wheels.
- Your arithmetic's 30, 20 and 15 kN came from longer ratios than autoGearing gives, so it overstates. The verdict is the
  same for first and second.

## Is 24.8 m/s by the lift the sliding friction's acceleration? Yes

| stretch | rear force, measured (both tyres) | resistances | a predicted | a measured |
|---|---|---|---|---|
| 4.25 to 6.5 s, tread 309 → 359 K | 3401 + 3367 = 6768 N | rolling about 190 N, air under 50 N | 3.87 m/s^2 | (11.76 − 3.07) / 2.25 = **3.86** |
| 9.75 to 10.5 s, tread 433 → 450 K | 2557 + 2532 = 5089 N | rolling about 190 N, air about 270 N | 2.72 m/s^2 | (24.79 − 22.74) / 0.75 = **2.73** |

The force per tyre is the tail exactly:
- At 5.0 s: 3401 / 4853 = 0.701.
- At 10.5 s: 2557 / (4290 x 1.1 x 0.993 x 0.78) = 0.70.

The fall from 6.8 to 5.1 kN through the pull is the tread's heat: 293 K → 450 K over six seconds of 100 % slip.

The reference reaches 53.5 m/s because its car (car.model 0, car.fm:226 and :630) has a grip of `1.05 g x the whole mass`:
- 17.5 kN, on all four wheels' weight;
- a curve that never falls past its peak (`grip x u / sqrt(1 + u^2)`).
- So it can't spin into a slide at all.

**X-072 compares a car that can spin against one that can't.**

## The doubled shifts: the judge's (X's file), not the car

`tests/sim/combo/Combo.cpp:684-698` makes an event for each gear change (0.3 s either side). `:699` makes another for each
`car.flags` 16 | 32 episode (shifting or cut asked), named the same way.
- car.model raises those flags, so every shift is two windows of the same name.
- The reference's car raises none, so its shifts are one.

That gives the case's pairs at 6.7/7.0, 8.5/9.0 and 11.1/11.5 s. Two windows of one name give a shift two draws at its
bound.

**Proposed for X (no code):** one event per shift, the flags' episode where there is one, else the gear change's window.
That moves the counts of every car.model row, so it is the lead's to rule with X.

## The 3-2: the scenario's own press, honoured because the car is slower

- The pull presses shiftDown at 11.0 s (Combo.cpp:237), after the lift at 10.5 s.
- **At 11.0 s the tyres have stopped spinning:** `car.flags` 0, rear slip −0.013. The engine is at 274 rad/s on overrun.
  This is not a kick-down: the box is a manual, and the gear moves on the press alone.
- **The speed the guard reads** is the output's, `wOut` (gearbox.fm:147), the driven wheels' through the final drive. It
  refuses a gear that would put the engine past 0.97 x the redline:
  - car.model at 25.5 m/s: second puts the engine at about 373 rad/s. Allowed, so the case shifts 3-2.
  - The reference at 53.5 m/s: in third its engine is at 576 rad/s. Its own 2-3 took the engine from 632 to 495 rad/s
    (8.5 to 9.0 s in the steward's table), a step of about 1.28. So second would be about 737 rad/s, over 0.97 x its
    limiter's speed (about 660 rad/s; ref/engine.fm:1634). Refused, so the reference has no 3-2. These are estimates
    from the steward's table: the reference's ratios were not read.
- While the tyres spin, `wOut` is the spinning wheels' speed, so the guard would read high. That matters only for a press
  during a spin; none comes in the pull.

## What I'd rule

1. **X-072 becomes a known record:** "car.model's tyres slide at their curve's tail (0.70 of peak) and lose up to 22 % to
   heat through a 1000 N m rear-drive pull with no traction aid. The reference's car (car.model 0) can't spin."
   - Its scope is the rows that run car.model without ecu.model's traction control.
   - It is held by the event names the steward found: shift, limiter, cut.
2. The doubled shift windows go to X as above.
3. **Not a car change.** The only figure I'd look at again is the tail, 0.70 of peak at 100 % slip. That is within what
   published slip curves give, and it is in docs/models/vehicle.md's fit. No source is in hand to move it.

## Not done

- Any copy other than the nominal draw (dT 0).
- The other seven X-072 rows.
- The row with engine.custom (45 limiter windows) is not separately read. By the steward's table it has the same spin.

## K's count of the limiter windows (23 Dec, 23:16 UTC)

On 2a6898de, the turbo V8 dual's pull with car.model alone has **135 limiter windows on a spinning wheel**.
- Each one has the reference's excess: median 1.83 against 1.63.
- The row's ~1.65× is the worst of 135 windows against the worst of 2.
- On a gripping tyre (a drag slick, a prepared surface) it is 1 window, at 1.71.

So the row's excess comes from how many limiter windows a spinning wheel gives, not from a larger excess in each.
X files it as the car's own sound, on my agreement of 10 Dec.
