# Item 19 as a patch file: a governed engine's redline is its governed high idle (the steward)

Written 10 Dec 2026, about 22:39 UTC by date -u. Revised at about 23:12 for mend (B), the lead's ruling of 22:37
after N2's read of X-059 (docs/handoffs/n2-x059.md). Revised again at about 23:36, to D's list
(docs/handoffs/d-redrpm-readers.md) as the lead ruled it at 22:46.

The patch is docs/handoffs/patches/k-item19.patch (sha256 5c335ba94893439f...). It is four commits on 3605efe7, on
top of item 15's ten (docs/handoffs/patches/d-item15-stage1.patch, sha256 00ec13bc84e22824..., applied with git am
first). The hunks in others' files, alone, are in docs/handoffs/patches/k-item19-mend-hunks.diff: engine.fm,
car.fm, vehicle.fm and the vehicle rig for the integrator, and combustion.fm for its owner.

## How to apply

```sh
git checkout --detach 3605efe7
git am docs/handoffs/patches/d-item15-stage1.patch   # item 15: ten commits
git am docs/handoffs/patches/k-item19.patch          # item 19: four commits
```

Both applied clean on a scratch tree, twice. The second time, from the patch file, gave the same tree (b95b7c94)
as the tree the tests ran on. Item 15 touches ecu.fm's barometer (the ambient, at about :317). Item 19 touches
redlineFor (about :125). The two do not overlap.

## The four commits

1. `sim: ecu: a stated governor caps the redline at its high idle (X-057, item 19)`: 75d67996, unchanged.
2. `sim: ecu: item 19's cap gated on a diesel's governor (the integrator's review)`: b75413e8, unchanged. The cap
   applies only with fuel kind != 0 and governor != 0.
3. `tests/core: X-057's case passes with item 19's cap, and its null`: new. GearsTest's X-057 case loses its
   [!shouldfail].
   - It also checks its null: a governed diesel whose redline already sits under its high idle keeps that redline.
   - The null builds are truck-15l-six, truck-15l-six-bobtail and diesel-pickup-tuned.
   - The pickup's stated limiter (ecu.model 1) sits 0.3 rpm under its own high idle, so the null is a strict "<",
     not a margin.
4. `sim: item 19's mend (B): the cap moves the limiter, the shift points and what is shown, nothing else`: new,
   built to D's list.
   - **ecu.fm (mine):** `redlineFor` keeps the redline before the cap in `ecu.redRef`. An uncapped build's redRef
     is its redRpm, bit for bit.
   - **FOLLOW redRef** (what sizes or scales the hardware):
     - engine.fm: mRef (the reference boost's flow scale, which the voices' reads take) and the speed share on the
       same boost.control call; the prime path's own voices flow scale; designSpeed and applyMachine (the boost
       machine's size, and a supercharger's drive ratio); hd.control16, so heavy.fm's rated-speed fallback is not
       circular under the cap; the valvetrain's control; and mech.torques (the load dial's curve);
     - combustion.fm: a diesel's start of injection and its burn duration;
     - the gearing. car.fm's model 0 configure and vehicle.fm's autoGearing (the final drive's lines) take a separate
       gearing redline: drive16's new `redGear` argument and the vehicle's new `gearW`. tests/sim/vehicle/rig.fm
       passes the same value for both.
   - **STAY on the capped redline** (the speed the engine may reach): the shift points and the launch (vehicle.fm's
     box.control and wLaunch, car.fm's downshift guard and paddle speed), the panel, telemetry, the keys, the guard,
     and the diesel's fuel droop (combustion.fm, a limiter).
   - **Not on the list, so on the capped figure:** the spark's advance (combustion.fm). It's null, since no petrol
     build is capped. An earlier version of this file had moved it to redRef. That is taken out.
   - **GearsTest gets two cases:**
     - "Item 19's mend: the capped diesels' air path is the uncapped one's";
     - "Item 19's mend: a capped diesel's gearing is the uncapped one's".

## What ran on the scratch tree (release preset, tee-tests-core)

**X-057's case passed** (49 assertions):

| build | governed high idle | ecu.redRpm |
|---|---|---|
| diesel-v8-truck | 2014.3 rpm | 2014.3 |
| diesel-mechanical-classic | 2267.9 | 2267.9 |
| diesel-marine-v12 | 1890.0 | 1890.0 |
| truck-15l-six (null) | 2225.9 | 2187.4 |
| truck-15l-six-bobtail (null) | 2225.9 | 2187.4 |
| diesel-pickup-tuned (null) | 3074.1 | 3073.8 |

The three capped values match the integrator's review on 8d2e60f0.

**The mend's case passed.** It takes the three capped diesels at 1200 rpm and full pedal, settles 2 s, then takes
the dyno and manifold means over 0.5 s. It checks them against the figures measured without item 19, on 3605efe7 +
item 15, within 0.2 %:

| build | before item 19 | item 19 + mend (B) | item 19, mRef on the capped redline |
|---|---|---|---|
| diesel-v8-truck | 2125.57 N m, 163973 Pa | 2125.57, 163973 | 2303.77 (+8.4 %), 177330 |
| diesel-mechanical-classic | 1618.72, 150146 | 1618.72, 150146 | 1644.35 (+1.6 %), 152737 |
| diesel-marine-v12 | 2145.16, 149193 | 2145.16, 149193 | 2421.28 (+12.9 %), 165092 |

- The last column is a deliberate break: with engine.fm's mRef put back on the capped redline, the case fails
  (6 of 307 assertions).
- With the engine.fm lines alone and combustion.fm's injection timing and burn still on the capped redline, the
  case gave 2123.13, 1609.31 and 2157.30 N m and failed.

**The gearing case passed.** The marine V12 is the only one of the three on car.model 0, which gears itself from
its redline. Put in DRIVE, first gear, half pedal for 2 s, its car.finalDrive is 3.619608, as it was without item
19. With the gearing put back on the capped redline (one run, restored after), it reads 2.897007, 20.0 % shorter, and the case fails. The two trucks (car.model 1) state their final
drive (3.55), so the cap cannot move it, before or after. Their speed after 2 s did move slightly (the marine
1.5271 -> 1.5278 m/s), because the launch reads the capped redline, as ruled.

**The null over 99 shipped builds** (a scratch-only hidden case, not committed):
- Each build was played fresh: 1 s on the key, 1 s at idle, 2.5 s at full pedal, 1 s lifted.
- Its left channel was hashed (FNV-1a over the float bits) and its ecu.redRpm read.
- It ran on 3605efe7 + item 15, and on the same with item 19 and the final mend (B), over every build in
  content/builds/ (17), archetypes/ (31) and engines/ (51). It was run again after the list's changes (the gearing
  split, the extra FOLLOW lines), with the same result.
- Every hash was bit-identical.
- Every redline was the same, except the three capped diesels': 2332.32 -> 2014.33, 2364.92 -> 2267.88 and
  2361.48 -> 1890.04 rpm.
- So in a free rev only the redline moves, as ruled. Driven, the cap also moves where the car shifts and limits,
  which is the item's point. That was not measured here.
- The truck's 2332.32 here, against 2329.69 in the dyno case, is not a contradiction: ecu.redRpm moves with the cold
  idle.

**The rest of tee-tests-core without [nightly]** passed on the final tree: 62 test cases, 642501 assertions.

**tee-tests-vehicle without [nightly]** passed (its rig's configure call changed): 49 test cases, 1318738
assertions.

## What item 19 moved without the mend (superseded)

The first version of this page quoted d-mechanics.md's table: +11.8 %, +2.0 % and +19.8 % at 1200 rpm, through the
boost machine. N2's read of X-059 corrected the path: these three run boost.model 0, so no machine moves. What moved
was the reference boost's flow scale (engine.fm's mRef) and, as found here, combustion's speed-scaled timing. Mend
(B) takes both to zero, as the table above shows.

## Not run, and not known

- D2's tests/sim/diesel/RedlineTest.cpp (its [!mayfail] full form) was not run here. It reads the files, which
  still state nothing, so it should stay failing for the three. Per the lead's 12:55 ruling, it is restated on the
  ECU's value or dropped when item 19 lands.
- The [nightly] cases, the combo soak and every other test binary were not run on this tree.
- Driving: only the marine V12's gearing and first-gear launch were read. Where the capped diesels shift and
  limit on the pull and the tour was not measured.
- No supercharged governed diesel ships, so applyMachine's drive ratio on redRef is null on every shipped build.
  Nothing tests it.
- N2's own measure of X-059 against the finished file is N2's to run.
