# Item 10, a design first: a torque ceiling that acts on a petrol build (the steward)

Written 10 Dec 2026, about 22:41 UTC by date -u. This is a design page, not a patch. Nothing is built or run. The
shape is N1's, as the queue records it (docs/plan/integration-queue.md, the next window's list, item 10). This page
says where each part of it would land in today's code, what it cannot do there, and the nulls and cases it would
need. Read on the branch at 0e7ec183.

## What there is today

- **The spec:** `ecu.torqueMax` and `ecu.powerMax` (sim/spec/ecu.fm:242-247). They are documented as "the
  electronic governor's" and default to 0, meaning none.
- **The one reader:** a diesel's Electronic governor (sim/combustion/heavy.fm:215-230). It holds a share
  `ceilK` (0.05 to 1) that only ever lowers the full-load fuel. The share moves by an integral on the engine's torque
  against min(torqueMax, powerMax / max(omega, 50)), at 2 a second over the error's share of the ceiling.
- **The torque it reads:** `tqEngine`, which Engine hands it. This is Engine's `tqBrake` (sim/engine.fm:217): the
  gas's torque less friction and drag, a one-pole mean over some 0.1 s (engine.fm:1211, :1454).
- **The petrol ECU:** nothing in sim/ecu reads either field. Its control call (engine.fm:960) carries no torque.
- **A petrol build's boost:** the target comes from the ECU only under ecu.model 1 with a stated boost map
  (ecu.fm:458-462). Otherwise `boostTarget()` is -1, and the boost section keeps its own level.
- **The plate:** under ecu.model 1, ecu1.fm:207-208 already takes the plate under two caps (the limiter's
  `plateMax` and traction's). A ceiling's plate cap would be a third term in that same min.

## The shape (N1's), placed

1. **The torque into the ECU.** Engine passes `tqBrake` to `ecu.control` as one more argument (engine.fm:960, one
   line, the integrator's file). `Ecu.control` hands it to ecu.model 1 through `EcuIn` (ecu1.fm:51) as
   `in->torque`. This is the same quantity heavy.fm's ceiling reads, for the same reason: it stands in for a
   torque-based ECU's own estimate.
2. **The integral.** This is a new part in sim/ecu/, beside limiter.fm and traction.fm (`ceiling.fm`, say),
   updated every 16 samples in `Ecu1.control`.
   - The limit is lim = min(torqueMax or none, powerMax / max(omega, 50)), as heavy.fm:223-225 computes it.
   - The share is k = clamp(k + 2 × (lim − torque) / lim × d16, 0, 1), heavy.fm's rate. It only ever lowers what
     the maps ask, and never raises it.
   - The floor is 0 here, not heavy.fm's 0.05, because a petrol plate at 0 is a closed throttle, not a stopped
     engine. That is my judgement and wants N1's word.
3. **The boost target first.** In ecu1.fm after line 203: `boost = boost × k_boost`, where k_boost runs from 1 down
   to 0 as k runs from 1 to the share where boost reaches none. The ceiling takes boost before the plate.
4. **The plate only at zero boost.** In ecu1.fm:208, a third cap `ceiling.plateMax`. It stays 1 until the boost
   target has reached none (or the build has no boost target at all, below), then follows k.
5. **The spark left alone.** No retard term on the ceiling, so the spark line (ecu1.fm:211) is unchanged.
6. **0 keeps the null.** With torqueMax and powerMax both 0, the part is never entered: k stays 1, nothing is
   multiplied, and the plate's min gains a constant 1. Only four files state either field today, all Electronic-governed diesels: truck-15l-six and its bobtail (2779 N m, 451 kW), and diesel-20-common-rail with its tune (320 N m). No petrol build states either. The
   null is bit-identity on every shipped build, as item 19's was.

## What it cannot do, and the questions for N1 or the lead

- **No ECU-owned boost, no boost step.** Under ecu.model 0, or with the boost map on its formula
  (`maps.boostAuto`), the boost section keeps its own level (ecu.fm:458-462). There the ceiling could only reach the
  plate, which would break "the boost target first". Options:
  - (a) the ceiling acts only under ecu.model 1 with a stated boost map, and is refused or ignored elsewhere (a
    build warning);
  - (b) `boostTarget()` returns the boost section's own level × k_boost when the ceiling is active.
  - I'd take (a) for the first landing. first.json, the build the item names, states `ecu.model` Maps, a boost map
    (`maps.boostAuto` false) and `boost.model` Machine, so (a) covers it.
- **Over-boost and the boost loop's own dynamics.** Lowering the target asks the gate loop to follow. N2's limit
  cycle (item 3) sits in that loop, and the ceiling's integral at 2 a second could beat against it. The cases below
  watch for that. The design does not cure it.
- **Which torque.** `tqBrake` lags about 0.1 s. Over a gear change it reads the clutch-open dip, and the integral
  then gives back torque it should not. heavy.fm has the same exposure; I haven't read whether it matters there.
  Should a shift (car.shiftCut, the robot open) freeze the integral? That's for N1.
- **Two ceilings on a diesel.** heavy.fm's ceiling stays the diesel's. The new part must not also act on a diesel
  (fuel kind != 0), or the two integrals would fight over the same torque. Gate it on a petrol fuel kind.

## What lands with it (as cases)

- **The null:** every shipped build bit-identical (audio hash and engine.redline, as item 19's null), and the soak's
  rows unchanged.
- **The ceiling holds:** first.json with `torqueMax` 350 on the stepped dyno at full pedal, 1500 to 4400 rpm, sits
  at 350 N m within a tolerance to agree. The boost target is under its map wherever the torque would pass 350, and
  the plate is wide open there.
- **The order:** a build whose boost alone cannot get under the ceiling (a torqueMax well under the naturally
  aspirated torque) closes the plate only once the boost target is none.
- **Never raises:** a torqueMax over the build's own peak moves nothing (bit-identical to 0).
- **powerMax:** above the speed where min() changes hands, the torque follows powerMax / omega.
- **P's rows:** with it, first.json may state the cited plateau (350 N m from 1500 to 4400 rpm) as a ceiling. P
  counts the rows it holds as held by a stated limit, not as predictions (the item's text). Without it, nobody
  shapes the boost map by speed to reach 350.

## Files it would touch

sim/spec/ecu.fm (the two fields' help text: no longer "the electronic governor's" only), sim/ecu/ceiling.fm (new),
sim/ecu/ecu1.fm (EcuIn's torque; the boost and plate lines), sim/ecu/ecu.fm (pass the torque through),
sim/engine.fm:960 (one argument: the integrator's), and tests (a new case file beside the ECU's own, plus the null).
