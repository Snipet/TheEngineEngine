# d-car-speed: the reference's car reaches its top speed (card D, 24 Dec)

`docs/handoffs/patches/d-car-speed.patch`: one commit (08e3bc7), sha256 6210875e0ee49047…: the refile of 00:10
25 Dec, which replaces 327995a / 85b4f8d0. Its sim/ tree is the same (883d01e); only the null's reference became a
list of stated patches (below). It goes over the guard stack
(e97ac65b + s1-guard-bounds + p-guard-bounds-bake). The sim tree with it is 883d01e. It lands in a simulator window
with P's bake (keys), on the owner's word in my session.

## The fault (FP's road case; the lead's read)

The reference's car (`car.model` 0: 159 of the 216 whole builds, the default `v8` among them) stepped its speed and its
wheels' as floats every sample (`sim/vehicle/car.fm`). At 73 m/s a float's step is 7.6e-6 m/s, and 1,000 N on 4,048 kg
adds 2.6e-6 in a sample: under half a step, so it added nothing. FP's rows (the `v8` in sixth, the speed put in) moved
0.000 m/s in 4 s at 250 to 325 km/h. Coasting, the car moved in fixed amounts whatever the force.

## The mend

- **`car.fm`: `v` and `wW` doubles.** The forces stay float and only the sums are double. Every float read narrows
  them. The slip's difference (wW·r − v) is taken in double before it is narrowed. Six reads in `sim/engine.fm` take
  `(float)car.v` / `(float)car.wW`. Model 1 and the bike are untouched.
- **The other per-sample states of `car.fm`,** each against its step at the top of its range:
  - **`wW` (to about 260 rad/s):** needed. A probe with `v` double and `wW` still float left the coasts 0.2 and 0.1 %
    off; with both doubles, 0.01 %.
  - **`wG` (to about 700 rad/s):** when locked it is the crank's own speed; slipping, its steps are large (jG small).
    Left.
  - **`twist` (a few hundredths of a radian):** a step of about 1e-9, far under any increment. Left.
- **`vehicle.fm` (VER's sweep):** `double wo` was stepped through `float won`, so the double did no good (a lag of
  about a step, some 1 to 3 N m of bias). `won`, `wo0` and the wheels' mean `wcn` are doubles now, as the bike's
  already is.

## The null test: the reference with one stated departure (the lead's ruling (c))

`sim/ref` is the owner's original, copied byte for byte and never edited (`docs/plan/01-rules.md` rule 1). It has the
same float `v` and `wW`. With only the simulator's car mended, the null's car rows fell to about 0 dB on every preset
(the engine is chaotic: any change of rounding re-rolls it).

- **The null's reference is now `sim/ref` with its stated departures, a list** (`tests/support/Ref.h`,
  `refStatedPatches()`), applied in order, each on the text the ones before left, each strict. The first is
  `tests/sim/ref-car-speed.patch` (sha256 29bf704f00726e48…): the same mend in the original's `car.fm` and its three
  reads in `engine.fm`, 10 hunks.
- **To add a departure:** put its file in `tests/sim/` with its header in that file's form, and append its name to
  `refStatedPatches()`. No other place names them. HEAT's exhaust walls (`ref-exhaust-walls.patch`) are the second.
- It is built in the build tree by `tests/support/Ref.h` (`refPlayerMended`). Every hunk must match its file exactly
  once, or the reference is not built and the test fails naming the hunk.
- **`sim/ref` is not touched by a byte.** A new case checks every one of its files against `SEED.tsv`'s sha256.
- **Every row of the null passes** against it: its 10 test cases (11 ctest entries, 242 assertions by VER's count).
- **The record** (`tests/sim/RefCarTest.cpp`): the original's car coasting from 250 km/h at 4,048 kg loses −2.9375
  m/s where its forces say −2.4179, an EXPECTED difference and the departure's reason, not a failure to mend. The copy
  with the stated mend loses −2.4240.
- Whether to mend the reference itself is the owner's to say (the lead puts it to them).

## The cases

- **`tests/sim/vehicle/RoadSpeedTest.cpp`, coasting** from 250 and 300 km/h for 4 s against the drag and rolling (an
  RK4 ODE in double, the wheels' inertia included), within 2 %:
  - before: −2.9297 m/s both, against −2.418 and −3.248;
  - after: −2.4176 and −3.2474.
  - Coasting, not a flat-out residual, because its force is known independently of the engine.
- **The same file, nightly: the `v8` flat out from rest,** the paddles up at 95 % of the redline, 480 s simulated
  (some 6 minutes on four busy cores). Stated first: it settles (under 0.5 km/h in 10 s) within 310 to 330 km/h (FP
  reckons 321).
  - After: 319.6 km/h, 0.1 km/h in 10 s.
  - Before: 274.6 at 480 s.
  - My time's prediction missed: I said settled within 200 s. A 4-tonne car is at 313 at 240 s and still climbing.

## What a person has been driving

The `v8` flat out from rest, the same driver, before and after:

| | before | after |
|---|---|---|
| 100 km/h | 9.39 s | 9.39 s |
| 100 to 200 km/h | 28.29 s | 28.27 s |
| the standing kilometre | 30.26 s | 30.24 s |
| 260 km/h | 101 s | 75 s |
| 270 km/h | 167 s | 86 s |
| settled | 274.6 km/h, never past 280 | 319.6 km/h |

- **Up to about 250 km/h a flat-out pull was right.** The milestones differ by up to ±4 % either way (the shifts'
  timing, chaos, not a bias).
- **From about 250 to 260 km/h the error is one-sided and grows.**
- A part-throttle cruise at 200 km/h in sixth was already 12 % short (FP's row: a small net force).

## What moves (an intended change of a golden; its measured reason is this page)

- The census: 0 of 306 differ (its window drives no car).
- The null: against the mended copy, its 10 test cases (11 ctest entries); against `sim/ref` as it is, the car's rows #11 and #13 would fall to
  about 0 dB. That is why the departure is stated.
- Combo and fuzz rows that drive the vehicle model move in trajectory by `won`'s step. Their verdicts: the six nightly
  fuzz entries 6 of 6.

## Checks (24 Dec, dev RelWithDebInfo, 327995a; predictions written before each run)

- The census ([.simhash], TEE_SIMHASH_PARTS=1, the base's sim against the patch's, 21:41-21:59): **0 of 306 differ**,
  a lower bound (the hash's 3 s drive).
- [guard]: 11 of 11, 1661 assertions.
- The six nightly fuzz entries #220-#225: 6 of 6.
- The vehicle group's default tests: 37 of 37.
- The null, every row: 11 ctest entries, its 10 test cases (21:36-21:40).
- **The whole default tier** of 327995a (`ctest -LE nightly -j4`, 22:14-22:54 UTC, built with 0 warnings): **1055 passed, 1 failed, 0 skipped of 1056**. The one failure is `host.sim.bakes`, the 5 stale-key cases at EngineTest.cpp:1422, as with any change under sim/; it goes green with the window's bake.

**The refile (08e3bc7, the list):** the null's 11 ctest entries (10 test cases) and [seed], [record] green on it (00:05-00:10 25 Dec). Its own
whole tier (`ctest -LE nightly -j4`, 01:03-01:36 UTC 25 Dec, built with 0 warnings): **1055 passed, 1 failed, 0
skipped of 1056**, the one failure `host.sim.bakes`'s 5 stale-key cases. Its sim/ tree is 327995a's, so the census,
[guard] and the fuzz carry.

**VER's read (30 Dec): GO WITH 1 LOW.** The LOW: the applier reads sim/ref's top level only and skips a hunk line that is
wholly empty, so a stated patch whose context line lost its one space to an editor fails to match: a red naming the
hunk, never a silent pass. The comment saying so rides in HEAT's walls' commit, which edits Ref.h's list anyway (the
words sent to HEAT 30 Dec); 6210875e is not refiled for it. And a count put right by VER: the null has 10 TEST_CASEs;
my "11" was ctest's entries.
