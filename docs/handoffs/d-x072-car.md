# X-072: is six seconds of wheelspin what the turbo V8 should do? (D, the vehicle's owner; 10 Dec, 22:5x UTC)

## PAUSED, 25 Dec (card D, the integrator; date -u at the write: 02:37)

**Filed** (each with its checks on its own page):
- `patches/d-car-speed.patch`, sha256 6210875e0ee49047…, commit 08e3bc7 over the guard stack. The reference's car's
  speed and wheels in double, and the vehicle model's `won`. The null's reference is a list of stated patches
  (`tests/sim/ref-car-speed.patch`, 29bf704f…). Tier 1055 passed, 1 failed (the keys), 0 skipped of 1056. Page
  `d-car-speed.md`.
- `patches/d-paddle-pending.patch`, sha256 bc7e4df2fe987595…, commit 787d779 over d-neutral-paddle. Tier 1057
  passed, 1 failed (the keys), 0 skipped of 1058. Page `d-paddle-pending.md`.
- `patches/d-neutral-paddle.patch`, sha256 6e1060fe02757105…, commit 3cf8dbf. Page `d-neutral-paddle.md`.
- `patches/d-vehsound-level.patch`, sha256 954abc0482c863eb…, tests only. Page `d-vehsound-level.md`.
- **The guard's window** (s1-guard-bounds + p-guard-bounds-bake over e97ac65b): checked and ready, trees sim 45adf5c
  and content b257829. It waits on the owner's word in my session (asked 05:51 on the 24th).

**Half done:** nothing filed half. One thing was run after the pause, which was my error: the pause notice of 00:09 was
lost in my machine's restart at about 00:03. That is the rotary clutch sweep below. Its probe
(`tests/sim/vehicle/ClutchSweepProbe.cpp`) is an unfiled scratch file in my worktree, not on the branch.

**Next, on the resume:** the rotary's clutch (below), on the lead's word. Then the nightly listener-mix case at the
cruise (after M's stack is filed whole and after the guard's push).

### FOR THE LEAD

**The clutch sweep, measured** (the figures as sent at 02:34). Every whole build file (165 read, 2 data files left
out), flat out from rest, the paddles up at 95 %, 60 s, the clutch's slip read over 50 to 60 s, on the 787d779 tree:
- **Slipping for good in top gear at full pedal:**
  - `archetypes/rotary-twin-13`: slip 266, 7,925 rpm, 214 km/h in 5th (VER-E's, reproduced);
  - `combo/findings/x025-two-stroke-rotary-silent`: slip 28, 272 km/h in 6th;
  - `archetypes/straight-six-32-high-rev`, marginally: 8.4 at 262 km/h in 6th.
- `rotary-twin-na-side-port` holds, only because its file sets `car.clutchTorque` 350 by hand. All the others hold
  (slip at most 5).
- **NOT READ:** the five eighteen-speed trucks and `combo/findings/x007-heavy-piston` never left gear 0. My paddle
  driver cannot work those boxes: no reading, not a slip.
- **An oddity, not looked at:** `combo/findings/x036-random103` reads 0 rpm at 300 km/h in 1st.
- **Why** (read): the dry clutch's capacity is 1.35 × `peakTorque()` (vehicle.fm:315, :377, read at :638).
  `peakTorque()` = 1.6 × `mech.idleTq` × (1 + 0.8 b), and `mech.idleTq` = 0.6 MPa × vTotal / (4π) (engine.fm:2201),
  a four-stroke's torque from its displacement. A rotary fires each chamber once per eccentric-shaft turn (a two-stroke
  once per turn), so for those the estimate is about half the real torque. The launch helper (:767) already uses
  1.35 × max(peakTq, tqSeen); the dry clutch alone does not.
- **My proposal, for your word:**
  - The dry clutch's capacity becomes 1.35 × max(peakTq, tqSeen) where `car.clutchTorque` is not set, the launch
    helper's law. It is sim-only, follows the engine's real torque (N1's shared-port mend included), and leaves a
    hand-set clutch alone.
  - The other way, sizing from the predicted curve's peak, needs the host to put it in the Spec: a host change and a
    seam across owners.
  - The case: the two rotaries flat out lock in top within 20 s (red today), and the v8's top speed unmoved within
    0.5 %.
  - The estimate itself is not mended here: it feeds the gearing, the starter and the load. That is N1's, or yours to
    rule.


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

## X's judge night (jw3, 24 Dec): two questions from the lead. Readings, NOT measured yet

### (1) With boost.model on, whether the dual spins at all turns on which other switch is on

The rows (X's count of limiter windows on a spinning wheel; the reference car has 2):

| near none (0 or 1) | often |
|---|---|
| all; boost+fuel+car; wallHeat+boost+car; intake+boost+car; engine.custom+boost+car | valve+boost+car 33; boost+ecu+car 12; boost+car+sound 14; boost+exhaust+car 14; boost+car+voices 14 |

**What I read in it:** `sound` and `voices` change nothing the crank, the turbo or the tyre computes. They are the
listener's and the synthesis's switches. Yet boost+car+sound and boost+car+voices spin 14 times where the rows beside
them spin 0 or 1. A switch that moves no physics can change the outcome only by shifting where in its own variation the
pull lands: a different random stream, a different phase of the turbo's spool at the launch. So my reading is that
**this car stands on the edge of its grip in first with the boost model on**. The launch (`Vehicle::launch`, holding
the engine at 60 % of the redline while the clutch slips) meets the tyre near its peak, and a small difference in the
boost at that moment decides spin or not. That would make it a coin row of the family, not a fault in how the boost
meets the tyre.

**What would settle it** (the lead's "by how little"): on each of the ten rows, the driven wheels' torque in first
against their grip (`tyre[i]`'s peak force × radius) over the launch's first second, as a ratio. My prediction, written
before any run: the near-none rows peak at 0.95 to 1.0 of the grip, the often rows at 1.0 to 1.05, a few per cent
apart, and the sound and voices rows sit beside their non-sound twins within that spread on copies. If instead the often
rows sit well over the grip, say 1.2 or more, it is the boost's torque at launch, and N2 is wanted for the boost's side.
About an hour of runs; I'll do it if the lead wants the figures before X files the family.

### (2) supercharged-v8-62 as built: 1 limiter window against its reference's 84

**Reading:** the full vehicle (car.model on) shifts by its own law, upshifting at the shift points set from the redline
(`gearbox.fm`, the shift points and the launch from `redW`), and is geared by autoGearing. The reference car (model 0)
holds each gear to the limiter. A build that shifts before the limiter seldom touches it: 1 window is what a working
shift law does. On the reference's 84, every gear runs into the cut. So I'd expect the fall to be the shift's law, not
the power or the gearing.

**What would settle it:** the build's tour, engine speed at each upshift, against its redline. My prediction: the
upshifts at 0.92 to 0.98 of the redline, with the one window a kickdown or a short gear's overrun.

**ecu.model + car.model, the V8 with launch control, at the limiter, 14 against 62:** that is launch control holding its
own speed under the limiter (`wLaunch`, launchSet), not the limiter. It is H2's for the ECU's side to confirm. On the
vehicle's side nothing reaches the limiter while a launch holds.

### Measured (24 Dec, 10:09-10:34 UTC): the dual's grip, and the supercharged V8's upshifts

On i15, the tip + s1-guard-bounds + P's keys-only bake, build-dev. `tee-fuzz --play`, rear wheels 2 and 3. Predictions
were written to the scratchpad before each run. The shares are against the build's own tyre, which is **Sport**, not
Street as I first assumed: mu 1.10 with load sensitivity 0.12 per 4,000 N, so 1.075 at the launch's 4,760 N, and peak
slip 0.0998 from its Magic Formula row (`tyre.fm`, VEH_COMPOUND). The ten rows plus boost+car as the twin; three copies
(env.temperature 293.15 and ±0.02 K) of the twin, sound and voices.

**The tyre is honest at the limit.** In full spin (pull, 5.5 s) force/load is 0.760, and mu_eff × S(1) = 0.760.

**Pull** (throttle 0.5 from 3.3 s, full from 4.5 s: not "floored at 3.0 s", as I had it):
- 3.05-4.0 s, half throttle, peak force/load over grip: all 0.999, twin 1.003-1.005, custom 0.996, intake and ecu
  0.995, valve 1.003, boost+fuel 0.930, wallHeat 0.916. The valve row is already at slip 1.0 in that second.
- From full throttle, every row spins: slip 1.0 (the ceiling the tyre reports) in first and still in second at 17 m/s.
  The 'all' row reaches 0.81, eight times the peak slip.
- The twin's copies move its half-throttle slip share 0.827-0.884 for ±0.02 K.

**Launch** (brake released, full throttle at 5.0 s), 5.05-5.95 s:
- 8 of the 10 rows, and the twin, are at slip 1.0 inside the first second, at force/load 1.009-1.010 of grip.
- boost+fuel and wallHeat stay under the peak slip in that second (0.68 and 0.73 of it) at 1.005 and 1.003 of grip.
  Then wallHeat spins to 1.0 and boost+fuel to 0.84.
- The copies change nothing here.

**sound, voices and exhaust equal the twin to three decimals in every copy, in both scenarios.**

So my reading above is wrong in its mechanism. The sound and voices rows do not land on a different side of a coin
through the physics: their wheels compute the same numbers as their neighbours'. X's 14 against 0 or 1 must come from
the way the spin is counted (what it reads, and against which reference), not from the wheel. That is X's to say; I
have asked. My prediction (0.95-1.0 for the near-none rows, 1.0-1.05 for the often rows) held for the grip share:
every row is within 0.92-1.01. But the grip share does not separate the rows. The slip does: past the peak or not.

**For a person:** floored off the brake, eight of the ten rows light the rear tyres inside the first second and keep them
lit. The fuel and wall-heat rows hook up at the limit for that second and spin after it. A driver would feel that, and it
comes from those two models' torque early in the launch, not from chance. The tyre behaves as a real one does past its
peak. What it lacks is a launch or traction law: on every row, a full-throttle start in first is a burnout.

**supercharged-v8-62:** the tour has no gears: it is a free rev in neutral, 5.0-8.5 s. It peaks at 6,181 rpm against
the 6,200 rpm redline. The upshifts are in the pull, as timed presses at 6.5 and 8.5 s, not by a shift law. In the 20 ms
before each press, engine speed over the redline (649.262 rad/s, also the Soft limiter's speed) is 0.986-0.987 in first
and 0.982-0.985 in second. My prediction of 0.92-0.98 missed high. The car runs on to the soft limiter and waits for the
press, so my reading under (2), "the shift law upshifts before the limiter", is wrong for this scenario. Not measured,
a guess: the 1 window against the reference's 84 is the Soft limiter's kind (it trims, and seldom opens a window).
That is H2's to confirm. On a .json path, --play's "all" and "none" are bit-identical: the switches don't reach a build
file, so this is the build as shipped, on the Vehicle model.

**Correction (10:40 UTC), after X's answer.** X's counts are **limiter windows in the pull**, not spins, on the nominal
copy. sound, voices and exhaust carry 14 because that is boost+car's own figure. That agrees with the wheels above: there
is no sound-row anomaly, and my "it must come from the way the spin is counted" stands only in that sense. The zero-window
rows are fuel, wallHeat and intake. Engine speed in the pull, rad/s, the range over the 40 ms around each time (measured,
nominal copy):

| row | 5.0 s | 5.5 s | 6.0 s | 6.4 s |
|---|---|---|---|---|
| boost+car | 318-382 | 659-680 | 659-680 | 659-680 |
| boost+fuel+car | 180-188 | 192-204 | 245-259 | 299-309 |
| wallHeat+boost+car | 180-192 | 195-211 | 255-268 | 310-326 |
| intake+boost+car | 187-195 | 241-258 | 361-414 | 625-671 |

With the wheels spinning, boost+car runs up to 659-680 by 5.5 s and holds there until the 6.5 s press: those are its
windows. fuel and wallHeat are still at 1,700-3,100 rpm a second and a half after full throttle, so they never reach the
cut in first. intake gets there only at 6.4 s, just before the press. So the windows are decided by how much torque these
models make in the first second of full throttle on boost, not by the tyre. Whether 1,800 rpm 0.5 s after full throttle in
first is right for fuel.model and wallHeat on this build (a bog, while the tyre is at its peak) is a question for the boost
and fuel owners. I have not looked into why.

### The two rows left (24 Dec, 10:45-11:00 UTC): valve.model and ecu.model with boost and car

**Setup.** The pull, nominal copy, sampled at the 9 offsets (±20 ms) every 40 ms over 5.38-6.42 s (first gear, on the
cut) and 7.38-8.42 s (second gear). A cut is a rising edge of the limiter flag (engine.flags or ecu.flags bit 1) between
samples: a lower bound, and not X's merged windows. My prediction, written first: valve is the same spin with a faster
return to the cut, and ecu is the twin within a cut or two.

| row | cuts, 1st | cuts, 2nd | engine speed, 1st (rad/s) | rear F/L, 2nd |
|---|---|---|---|---|
| boost+car (twin) | 22 | 1 | 639-682 | 0.760 |
| valve+boost+car | 23 | 7 | 655-683 | 0.709-0.760 |
| boost+ecu+car | 19 | 2 | 590-682 | 0.760 |

Slip is 1.0 on every row in both spans.

**valve: the model's own kind, through the tyre's heat, not at the cut.**
- In first gear valve cuts as the twin does (23 against 22).
- Its extra cuts are in second gear, and so is its loss of force at the same full slip.
- Rear tread temperature, K (car.wheelTemp[2]):

  | row | 6.4 s | 7.6 s | 8.0 s | 8.4 s |
  |---|---|---|---|---|
  | valve | 342-343 | 369-371 | 379-381 | 387-389 |
  | twin | 319-320 | 345-347 | 355-357 | 364-366 |

- The Sport tyre's window ends at 370 K (335 ± 35).
- valve's tread passes it at 7.6 s and its force falls from about 3,390 N to 3,130-3,154 N by 8.4 s. Less force on a
  spinning wheel lets the engine back to the cut.
- The tread is hotter because valve's wheel was already spinning in the half-throttle second (slip 1.0 before 4.0 s,
  above). The valve model's extra low-speed torque starts the burnout earlier.
- My prediction was half right: it is the same spin, but the faster return comes from the tyre overheating, not the
  engine.

**ecu: the model's own kind, the ECU's cut.**
- The same full spin, and the same force, as the twin.
- In first gear the speed falls to 590 rad/s under ecu's cut, against the twin's 639: a deeper cut, so fewer
  re-entries (19 against 22). That matches X's 12 against 14.
- Why its cut runs deeper is the ECU owner's (H2) to say. Nothing at the wheel differs.

### X's four falling counts (24 Dec, 12:50-13:10 UTC): read against the flags

On the guard stack's build (sim 45adf5c), as built from the build file, read beside X's page (jw2, 12:46). The limiter
flag is ECU_FLAG_LIMITER = 1 (bit 0, value 1). X's cut mask 2|4|8 is the fuel cut, the spark cut and the overrun.

1. **supercharged-v8-62, tour, limiter, 1 against 84: the model's own kind.** Its limiter is Soft, and
   `limiter.fm` sets active = retard > 0 or a cut. So it holds the speed in its band with the flag steadily on, and
   never cuts and re-enters as the reference's fuel cut does. This is the 0.982-0.987 of the redline I measured at the
   pull's presses, and X's top of 6,181 rpm against the switched-off 6,619.
2. **tractor-15-inline-six, pull, limiter, 1 against 4: the model's own kind, with one finding (H2).**
   - A diesel's limiter does not cut here (`ecu.fm:255-257, :391`: fuelUse != 0). Its governor takes the fuel back
     near the redline instead (`combustion.fm` chargeDiesel: droop = (redRpm + 50 - rpm) / 250, about 0.25 at
     2,002 rpm). So it holds 209.5-209.8 rad/s at 7 and 9 s with 15-45 N·m and the flag steadily on.
   - The finding: ecu.flags reads 3 (limiter and FUEL CUT) the whole time while the engine burns fuel. The ECU module's
     own limiter latches (140 rpm of hysteresis, and the governor holds the speed inside it) and reports a cut the
     engine never applies to a diesel. engine.flags reads 1, no cut.
   - A telemetry fault: what the panel and the judge read says "fuel cut" on a running diesel. H2's, for the ECU's law.
3. **boxer-four-turbo-unequal, pull, cut, 1 against 4: the model's own kind on the flags. The judge's window count
   needs X's look.**
   - As built, the cut bits rise THREE times: ecu.flags 4 (a spark cut) at each timed shift, 6.55 and 8.55 s, and the
     overrun, 8 with engine.flags 2, from about 11 s to the stop.
   - That is the ECU's shift cut and its overrun, which is X's "3 episodes".
   - If the judge counts 1 window there, its rule for which windows own a sample drops two of three real rises: X's to
     check. No over-boost bit (2048) shows in my samples, so I'd name nothing for N2 from these.
4. **v8 + ecu.model + car.model, launch, limiter, 14 against 62: the model's own kind (the ECU's cut).**
   - Read on tee-fuzz's launch, not X's TargetsTest timeline, which I have not played.
   - On the brake neither row reaches the limiter: about 210-219 rad/s and no flags at 4.0-4.8 s.
   - Both reach it after the release, at 7.0 s. With ecu.model the flags read 3: the ECU's own fuel-cut limiter, and no
     launch-control bit (16).
   - The same as the dual's ecu row above: the ECU's cut runs deeper, so the engine re-enters fewer times. Why it is
     deeper is H2's.
