# d-clutch-hold: a dry clutch holds the engine it is fitted to (card D, 30 Dec)

**NOT FILED: it waits on the lead's ruling on `engine.launch`** (below).
`docs/handoffs/patches/d-clutch-hold.NOT-FILED.patch` is commit 3b665b7 over the guard stack (e97ac65b +
s1-guard-bounds + p-guard-bounds-bake); its sim tree is d400344. The lead's GO on the law, 30 Dec 09:29.

## The fault and the mend

The dry clutch's capacity was 1.35 × the engine's own estimate of its peak (`vehicle.fm`, configure and apply). The
estimate is a four-stroke's torque from its displacement (`engine.fm:2201`: 0.6 MPa × vTotal / 4π; `peakTorque()` is
1.6 times that). A rotary fires each chamber once a turn of its shaft, and a two-stroke once a turn, so for them the
estimate is about half the real torque, and the clutch slipped for good at full pedal (VER-E's find:
`rotary-twin-13` in fifth at 7,925 rpm with the wheels at 6,406).

- **The mend:** `dryCap()` = 1.35 × max(peakTq, tqSeen) where `car.clutchTorque` is not set. This is the launch helper's
  own law since P's NA rotary, now one helper for both. A hand-set clutch, and the automatic's lock-up (`lockCap`),
  are left as they were.
- **The lead's condition:** `tqSeen` is updated before the capacity is read in the same 16 samples, and never falls
  under that call's own mean. So the capacity is never under 1.35 × what the engine makes at that moment, however long
  the torque seen has faded. The fade case shows it.

## The cases (tests/sim/vehicle/ClutchHoldTest.cpp)

- **Flat out up the gears,** the clutch's slip 20 to 30 s after the last upshift, under 1 rad/s:
  - `rotary-twin-13`: 0.000 at 260.5 km/h (before 400.7 at 162.9: red);
  - the two-stroke rotary: 0.000 at 298.8 km/h (before 0.49 in top, but it slipped in its lower gears: 206 km/h in
    the same window).
- **The torque seen faded, then floored** (70 s at 15 % pedal in top): 0.000 after the floor (before 430.6: red).

## Read beside them (not cases)

- **The supercharged V8** (a manual on the vehicle model): 301.4 km/h before and after.
- **The `v8.json`** (the reference's car, `car.fm`'s clutch, not reached by the mend): 230.0 km/h both.
- **The five eighteen-speeds,** driven as the combo's truck driver does (clutch floored, lever to the L slot, clutch
  up, full pedal), to their governed speed: locked, 0.000, both ways.
- **`x007-heavy-piston`** is an automatic (kind 3): its converter, no dry clutch, not reached. In D its engine stalls
  when driven (0 rpm), both ways: a finding build whose engine will not run.
- **`x036-random103`** is X-036's reduced build on `env.grade` −0.277, a 27.7 % downhill. Its engine never starts and
  the car rolls downhill in first, the robot clutch open: 2.44 m/s² against g·sin θ's 2.6 less drag. No fault.
- **A correction to my sweep of 25 Dec:** read 20 to 30 s after the last upshift, only `rotary-twin-13` slips in top.
  The two-stroke rotary's 28 and the high-rev six's 8.4 were their last upshifts inside the sweep's 50 to 60 s window
  (the six: 0.108 before, 0.000 after).

## THE RULING NEEDED: engine.launch (tests/sim/vehicle/EngineTest.cpp:97)

The reference's 6.2 L V8 in the rwd-v8-coupe on street tyres, a full-pedal launch on the paddles. The case wants a
spin in first and "hooked up in third": no spin over third's last 1.5 s. With the mend it spins for all 1.51 s of it.

- **The v8's real torque (533 N m peak) passes its estimate** (otherwise dryCap() would equal the old capacity and
  nothing would change). The old capacity held in steady gears but slipped as each shift closed: 31.3 rad/s mean over
  third's 7.8 to 10 s, before. The case's hook-up rode on that slip.
- With a clutch that holds, the spin carries through the shifts. A spinning street tyre's sliding grip (about 0.7 of
  its peak) is under third's wheel force, so it does not recover.
- **A probe:** closing the shifts on the old capacity and holding on the new cut third's spin to 0.21 s, but did not
  remove it: the launch from rest closes on the new capacity too. Half a law, not filed.
- **Options:**
  - (a) The case's third-gear line changed to what the physics now gives, with this reason. A real 533 N m rear-drive
    coupe flat out on street tyres can keep spinning into third. My recommendation.
  - (b) A softer law for the robot clutch's closing (a closing-rate limit): new design, wanting the lead's word and a
    source.
  - (c) What the lead names.

## Checks (30 Dec, dev RelWithDebInfo, 3b665b7; predictions written 09:51 UTC before the runs)

- **The census** ([.simhash], TEE_SIMHASH_PARTS=1, the guard stack's sim against 3b665b7's, 09:51-09:59): **0 of 306
  differ**, a lower bound (the hash's 3 s drive).
- **[guard]:** 11 of 11, 1661 assertions.
- **The six nightly fuzz entries #220-#225:** 6 of 6.
- **The vehicle group:** 37 of 38. The one red is `vehicle.engine`, at EngineTest.cpp:97 alone (8 of its 9 cases
  pass).
- **The whole default tier** (`ctest -LE nightly -j4`, 10:15-10:36 UTC, built with 0 warnings): **1053 passed, 2
  failed, 0 skipped of 1055**. The failures are `host.sim.bakes`'s 5 stale-key cases, and `vehicle.engine` at :97.
- **An error of mine:** my first tier run (from 10:09) overlapped my probes' edits to this worktree's sim/, which the
  tests compile from at run time. I stopped it and ran the tier again on the clean tree. The line above is that run.
  The vehicle group's line comes from before the first probe (it ended at 10:09:45), and I reproduced its failure on
  the committed tree.
