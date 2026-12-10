# Item 19 as a patch file: a governed engine's redline is its governed high idle (the steward)

Written 10 Dec 2026, about 22:39 UTC by date -u. The patch is docs/handoffs/patches/k-item19.patch (sha256
2b29f77aaef2c06f...). It is three
commits on 3605efe7 plus item 15's ten (docs/handoffs/patches/d-item15-stage1.patch, sha256 00ec13bc84e22824...,
applied with git am first). Item 19 lands WITH X-059 (N2's, from D2's sources), not alone.

## How to apply

```sh
git checkout --detach 3605efe7
git am docs/handoffs/patches/d-item15-stage1.patch   # item 15: ten commits
git am docs/handoffs/patches/k-item19.patch          # item 19: three commits
```

Both applied clean on a scratch tree, twice. The second time, from the patch file, gave the same tree
(7d28f1c4) as the tree the tests ran on. Item 15 touches ecu.fm's barometer (the ambient, at about :317); item 19
touches redlineFor (about :125). They do not overlap.

## The three commits

1. `sim: ecu: a stated governor caps the redline at its high idle (X-057, item 19)`: 75d67996, unchanged.
2. `sim: ecu: item 19's cap gated on a diesel's governor (the integrator's review)`: b75413e8, unchanged. The cap
   applies only with fuel kind != 0 and governor != 0.
3. `tests/core: X-057's case passes with item 19's cap, and its null`: new. GearsTest's X-057 case loses its
   [!shouldfail]. It now also checks its null: a governed diesel whose redline already sits under its high idle
   keeps that redline. Those are truck-15l-six, truck-15l-six-bobtail and diesel-pickup-tuned. The pickup's stated
   limiter (ecu.model 1) sits 0.3 rpm under its own high idle, so the null is a strict "<", not a margin.

## What ran on the scratch tree (release preset, tee-tests-core)

X-057's case passed (49 assertions):

| build | governed high idle | ecu.redRpm |
|---|---|---|
| diesel-v8-truck | 2014.3 rpm | 2014.3 |
| diesel-mechanical-classic | 2267.9 | 2267.9 |
| diesel-marine-v12 | 1890.0 | 1890.0 |
| truck-15l-six (null) | 2225.9 | 2187.4 |
| truck-15l-six-bobtail (null) | 2225.9 | 2187.4 |
| diesel-pickup-tuned (null) | 3074.1 | 3073.8 |

The three capped values are the same as the integrator's review on 8d2e60f0.

The rest of tee-tests-core without [nightly] (`tee-tests-core "~[nightly]"`) passed: 60 test cases, 642183
assertions, 92 s.

## What item 19 moves on the three governed diesels without X-059

This is the integrator's table from docs/handoffs/d-mechanics.md (the item 19 section, "Item 19 left the window").
It was measured on 8d2e60f0 with 75d67996 applied by hand, not on this base. The redRpm figures reproduce here.

The reader the cap moves is boost.applyMachine, which sizes the machine from ecu.redRpm (machine.fm:464, designShare
x redRpm). A governed diesel's design speed is its rated speed (engine.fm:526). Without X-059:

- **diesel-v8-truck:** engine.redline 245.02 -> 210.94 rad/s; boost.mach.redRpm 2343.33 -> 2014.33. The dyno at full
  pedal: 1200 rpm 2751.79 -> 3076.95 N m (+11.8 %, boost 108299 -> 134970 Pa); 1600 and 1900 rpm within 0.5 %.
- **diesel-mechanical-classic:** 247.65 -> 237.49 rad/s; 2364.92 -> 2267.88. At 1200 rpm 2016.16 -> 2056.33 N m
  (+2.0 %); 1600 and 1900 rpm within 0.3 %.
- **diesel-marine-v12:** 247.29 -> 197.92 rad/s; 2361.48 -> 1890.04. At 1200 rpm 2677.17 -> 3208.46 N m (+19.8 %);
  at 1600 rpm 3334.74 -> 3538.54 (+6.1 %); 1900 rpm is over its high idle.
- Free rev at full pedal and sound level: within 0.35 dB, as d-mechanics.md records.

So the cap alone makes the truck and the marine V12 pull 12 % and 20 % harder at 1200 rpm, by a bigger boost
machine. That is not a stated change, which is why the two are judged together: X-059 decides what those builds
should make at low speed, from D2's sources.

## Not run, and not known

- D2's tests/sim/diesel/RedlineTest.cpp (its [!mayfail] full form) was not run here. It reads the files, which
  still state nothing, so it should stay failing for the three. Per the lead's 12:55 ruling, it is either restated
  on the ECU's value or dropped, when item 19 and X-059 land.
- The [nightly] cases, the combo soak and every other test binary were not run on this tree.
- The table above was not re-measured on 3605efe7 + item 15. Only the redRpm figures were.
