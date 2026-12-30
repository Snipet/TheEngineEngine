# The gate's fourth form (C, 30 Dec): `patches/c-idle-gate-v4.patch`, over the classes v2

**Filed:** `patches/c-idle-gate-v4.patch`, the file sha256 980bac95ed4e5315ade6e3103ec69e7e7fcd9db8acd2619de04f67cb2a74580f.
FIVE commits over **3bbe2b28** (c-economy-keys-classes-v2): fa4f6af7, 7e396438, 922ccc24, d1453528 (the third form's
four, unchanged) and **3f1c15bd** (VER2's read of the third form). It lands with FP's fp-cam-refused, in P's window,
with a values bake: kCamBakeVersion 7 (the second lobe) moves every shipped cam table. Its reader is VER3.

**3f1c15bd, VER2's read (its NO GO was on the cases; the code stands):**
- **One verdict function, each bound held.** `judgeIdle` (Bake.h) judges on the figures alone, with the bounds named:
  kIdleOffRpm 100, kIdleWarmSdRpm 25 and kIdleColdSdRpm 60; `IdleCheck::warmMeasured`. `checkIdle` calls it. The
  verified reuse's idle check now takes its warm half (`idleWarmHolds`). It used to write the two warm bounds a second
  time, with `<` for the sd where the gate had `>`, so at exactly 25 rpm the two disagreed. Now there is one bound.
- New default-tier case (milliseconds, no engine): "the idle gate's verdict on its figures: each of its four bounds,
  either side". Each bound silenced by hand turns it red:

  | Bound silenced | Red at IdleGateTest.cpp |
  |---|---|
  | warm mean | :46, :86 |
  | warm sd | :54, :56 |
  | warm idle measured | :62, :63 |
  | cold start running | :69, :86 |
  | cold sd | :78 |

  Before, of the four bounds only the warm sd was held by a case.
- **The two nightly cases ask 200 rpm, not 250.** The count by moments and by engines, 16 runs each (the economy
  four, idling at about 350 rpm warm; the gate's bound is 100 rpm off):

  | Seeds | Map | Asked 250: refused | Off (rpm) | Asked 230 | Asked 200: refused | Off (rpm) |
  |---|---|---|---|---|---|---|
  | kind 2: the same engine, moments (`afterFirst`) | own | 13 of 16 | 99.77 to 100.88 | 16 of 16 | 16 of 16, all by the mean | 149.77 to 150.88 |
  | kind 2 | shipped | 12 of 16 | 99.26 to 100.88 | 16 of 16 | 16 of 16, all by the mean | 149.26 to 150.88 |
  | kind 3: other engines (`initial`) | own | 10 of 16 | 99.76 to 101.23 | 16 of 16 | 16 of 16, all by the mean | 149.76 to 151.23 |
  | kind 3 | shipped | 13 of 16 | 99.29 to 100.87 | 16 of 16 | 16 of 16, all by the mean | 149.29 to 150.87 |

  - Asked 250, the verdict is a coin: the warm mean sits on the bound. Asked 200, every one of the 64 runs is refused
    by the mean, at least 49 rpm past the bound. Each case checks that it is more than 10 rpm past.
  - The warm sd (21.5 to 31.5) and the cold sd (at most 16.2) do not decide at 200. The cold start ran in all 64.
- **The Economy case gains a step:** the compression moves at 200. Each service then bakes a spark and a cam and judges
  the cam at once (`applyIntakeCamGated`, the first verdict). Before, it only judged again a map the chain had made.
  - Break: the first verdict on `sim_` for `m`. Red at EngineTest.cpp:4578 and :4584 to :4587; this was green before.
  - Break: the re-judging on `sim_`. Red at the same lines.
- Also, for VER2's read: `camRefusedIdle` is compared to the bit; `stopBusy()` comes before the read-back's last wait
  (the pool break with it is red in 115 s); `lowered = false` is set in the gate's kind-(a) cases.

**Its tier, run alone on 3f1c15bd:** passed 1089, failed 2, skipped 0 of 1091. Lint ok; no build warnings. The two
reds are the gate's by design, as on the third form: `host.sim.bakes` (the shipped V12 stale at EngineTest.cpp:1558)
and `ui.build` (`.bake.cells` :90; `.checked` :156, :157). Nightly: "both ways" green (5706 assertions, 183 s);
"Economy" green (9105 assertions, 230 s).

**Sanitizers** on the three changed cases: tsan clean (30, 7393 and 10728 assertions) and asan clean
(30, 6338 and 10388), in that order: the four bounds; the verdict both ways; the same at Economy as at full.

---


# The gate's third form (C, 30 Dec): `patches/c-idle-gate-v3.patch`, over the classes v2

**Filed:** `patches/c-idle-gate-v3.patch`, the file sha256 740417b870605eba98cbd3a55cb93a02c1f3df772973b3a766007f794526ce09.
FOUR commits over **3bbe2b28**, which is c-economy-keys-classes-v2 (37a1ee07, VER2's GO) over the round's head 2ad8e81:
fa4f6af7, 7e396438, 922ccc24 (the gate's three, rebased), and d1453528 (this form's own).
- By `git range-diff` against the earlier three (3e01e18a, 18268756, 31553d95 over 5f1e0cf): the second and third are
  "=". The first moved only in where its two tee-dyno cases are appended at EngineTest.cpp's end: the one conflict,
  with the classes' cases, kept both, the gate's after.
- `sim/` and every host hunk of the three are unchanged by that rebase.

**d1453528, this form's own:**
- **`tee-dyno --bake-calibration` bakes unlowered** (`lowered = false`): an offline tool has nothing of ours to yield
  to (the lead's 10:59). The gate's host cases that test what a bake computes say `lowered = false` too: the verdict
  both ways; the same from a service at Economy as at full; the empty-map row's service.
- **Is the 48 kHz break far enough from the pass? It is now: any difference is red.**
  - Measured unrounded: with the gate's idles judged on the 48 kHz program (the break: the cam stage given `sim_` for
    `m`), the economy four's refusal at 250 rpm differed from the full program's by 0.08 rpm in its warm mean (350.00
    against 350.08), 1.4 in its warm sd (24.01 against 25.43) and 0.2 in its cold mean (502.31 against 502.53).
  - The words round to the rpm, so they told the two apart only by the warm sd and by a cold mean that happened to
    straddle 502.5. The verdict (pass) was the same on both programs, at 250 and at 800.
  - So `BakeStatus::camRefusedIdle` (and `CalibrationBakeResult`'s) now carries the gate's measure behind the words,
    unrounded, with the same key. The case compares the four figures to the bit.
  - Pass: green (3380 assertions). The break: RED at EngineTest.cpp:4559 (the words) and at :4564, :4565, :4566,
    :4567 (each figure).
- **VER2's line in the read-back case:** `stopBusy()` once its 30 s are read. With the predictor pool's lowering taken
  out, the case is red in 115 s (`EngineTest.cpp:3819`, `0 >= 1`); without the line VER2 stopped it after more than
  seven minutes with no verdict.

**Its tier, run alone on d1453528:** passed 1088, failed 2, skipped 0 of 1090 (1591 s). Lint ok; no build warnings.
Both reds have the gate's one cause, by design: its two new Spec fields move the program's hash, so every shipped
table is stale until the window's bake.
- `host.sim.bakes`: the shipped V12 stale at EngineTest.cpp:1558 (as on 5f1e0cf, at :1550 then).
- `ui.build`: `ui.build.bake.cells` (BakeTablesTests.cpp:90) and `ui.build.bake.checked` (:156, :157). A shipped
  build opened is "waiting to bake", not "baked".
- Measured: four shipped builds' spark keys on the classes tree against the gate tree. On the classes tree all four
  are current; on the gate tree, none.

  | Build | Classes tree: key | Gate tree: key |
  |---|---|---|
  | big-block-74-pushrod-v8 | 1996315325 (current) | 1334209689 (stale) |
  | v12-65 | 342161606 (current) | 485650394 (stale) |
  | small-block-57-carb | 1455822904 (current) | 1474517276 (stale) |
  | economy-four-15 | 456480596 (current) | 1490021168 (stale) |

**Sanitizers** on the two changed cases (the verdict both ways; the same at Economy as at full): tsan clean (4329 and
5974 assertions) and asan clean (4319 and 5771).

---


**Filed:** nothing new of the gate since c-idle-gate 9aa3d7e0 (and the third form's NOT-FILED c-idle-gate-v2).

**Half done, NOT FILED:** `patches/c-idle-gate-v3.NOT-FILED.patch` (sha256 d0dbbed9a4a44b37…): the gate's three
commits (c-tee-dyno-options, c-cam-both-lobes, c-idle-gate's third form) rebased over c-economy-keys 5f1e0cf: the
seams mended (a verdict-only job at Economy silent, no "preparing"; the failed full-rate compile clears checkingIdle;
the gate's idles on the full-rate program `m`); VER's (7) case added: "the idle gate's verdict is the same from a
service at Economy as at full" (nightly, green: 5448 assertions, 185 s; the break, the idles judged on the 48 kHz
program: red at EngineTest.cpp:4170, the refusal's words sd 24 against 25, cold 502 against 503 rpm). Its tier on
5f1e0cf: passed 1092, failed 1 (host.sim.bakes: the shipped V12 stale at EngineTest.cpp:1550, the gate's red by
design: its two new Spec fields move the program's hash until the window's bake), skipped 0 of 1093 (the same five
regex-passed entries). Not run: sanitizers on its cases.

**Next:** rebase it over the classes refile; answer the lead's question: the break shows only in rounded words; measure
the unrounded idle figures from both programs, and if they are as close as the words, compare the gate's raw figures
(not words) or widen the case; sanitizers; refile; sums to the lead, VER, FP, P.

# The idle gate's verdict with a key of its own (C, 24 Dec): the table before code

The lead's rulings of 11:07, 11:43 and 11:47: a field of its own for the refusal; the verdict follows its own inputs,
both ways, and costs two idles, not a cam's bake; the refused candidate is kept; the service's words are tied to the
build they were measured on. This page is the table asked for before any code, and what the code says the verdict
reads. **Ruled 12:06 (two fields; the safe key) and BUILT: `patches/c-idle-gate.patch`, refiled; see "As built" at
the end.**

## What the gate's two idles read (from the code)

`checkIdle` (host/src/Bake.cpp:838-905) runs two scenarios, `p-idle-warm` and `p-cold-start`
(content/validation/scenarios). Each one runs **the whole build in the car** (`mode` 1, `lever` 0, in neutral, from a key
start, the warm one held at working temperatures by `warmEngine()`), on a copy of the build in which only the air is
reset (`atBakeAir`: `env.pressure`, `env.temperature`). It reads `engine.speed` and `engine.state` over 8-14 s (warm)
and 8-11.5 s (cold). The verdict is warm: a mean within 100 rpm of `ecu.idle.speed` and an sd under 25 rpm; cold: the
engine running throughout and an sd under 60 rpm.

So the verdict reads **every Spec field the simulator reads at idle and through a cold crank**, not only the idle's own.
The cam's key (`movesCam`, Bake.cpp:41-49) takes `valve.*`, `intake.*`, `exhaust.*`, `boost.*`, `engine.*` and the
fuel's kind, grade and octane. What reaches the idle and is **outside** it, by section:

- `ecu.*`: the idle's target (`idle.speed`), its cold rise (`idle.coldRise`), `timing`, `starter`, `model`, the
  governor's fields (diesels), and the maps with their Autos (spark, lambda, boost, cam, pedal, lift), the knock
  limit's table and control (`knock.*`). The limiter, launch, anti-lag, nitrous, traction and pit fields are read only
  above idle or on a button, but in a run nothing stops them being read.
- `fuel.*` beyond kind, grade and octane;
- `car.*`: the car the idle runs in (in neutral: what of the driveline and accessories is coupled to the crank);
- `limits.*`, `controls.*`;
- `sound.*`, `voices.*`, `scope.*`: by their names they make sound or pictures, but I have not read whether any feeds
  back into the engine's state. That is the sound owners' to say, not mine to guess.

I cannot narrow this by reading the code without reading the simulator's every package (not mine). So the form I
propose is the safe one: **the verdict's key is the cam's key, plus every non-hidden Spec field the cam's key does not
hold, the air excepted, plus a version of the gate's own (`kIdleGateVersion`)**. Its cost is that any edit outside the
cam's key (a sound's field included, until its owner says it reaches no arithmetic) runs the two idles again: 5.2 s on
the turbo four and 8.8 s on the hot vee (the gate's measured cost). No edit costs a cam's bake that did not before.

## The fields (two, not one)

- `ecu.maps.camInRefused` (int 0/1, hidden): 1 when the gate refused the map in `camIn`. Only the gate writes it.
- `ecu.maps.camInIdleKey` (int, hidden, beside it): the verdict's key when the gate last ruled (kept or refused); 0 when
  no verdict was ever run (no content folder; a build never gated).

**The verdict's key needs a field of its own to live in**, just as the cam's key does, so it is stored with the build and
a reopened file knows whether its verdict is stale. The line lent to me at `sim/spec/ecu.fm`:162 is one field. Two are
needed. Folding both into one int (a key with its sign as the refusal) is the "negative key" the lead ruled out at 09:52.
**Lead's ruling wanted: two hidden fields beside `camInKey`.** Both would go to H2 and S1 as one hunk.

## The table

C: the cam's key is the build's (`camInKey` = `intakeCamKey`). V: the verdict's key is the build's (`camInIdleKey` =
the verdict key). R: `camInRefused`. Au: `camInAuto`. M: `camIn` holds a map (not its empty default).

| # | C | V | R | Au | M | What the host does | What TUNE says (FP's words) |
|---|---|---|---|---|---|---|---|
| 1 | no | any | any | any | any | Bakes the cam (as today). Then the gate's two idles: kept, Au 0, R 0, V set; refused, the candidate kept in `camIn`, Au 1, R 1, V set | baking |
| 2 | yes | yes | 0 | 0 | yes | In use, current: nothing | baked |
| 3 | yes | no | 0 | 0 | yes | The map in use with its verdict stale: the two idles on it. Pass: V set. Fail: refused (Au 1, R 1, V set, the map kept). The map plays meanwhile, as a stale fit table does | checking the idle |
| 4 | yes | yes | 1 | 1 | yes | Refused, current: the formula plays, nothing runs | "automatic: its baked map did not hold the idle asked" (figures only from this service's own measure on this verdict key) |
| 5 | yes | no | 1 | 1 | yes | Refused, verdict stale (the idle edited): the two idles on the kept candidate. Pass: into use (Au 0, R 0, V set), the words gone. Fail: refused again, V set, the new figures | checking the idle |
| 6 | yes | yes | 1 | 0 | yes | **A person switched Auto off over a refused map** (their hands, allowed): the map plays; nothing runs; R stays | "this map did not hold the idle at N rpm" (N: the idle asked when it was refused; figures only if measured here) |
| 7 | yes | no | 1 | 0 | yes | The same with the verdict stale: the two idles run on the map in use. Pass: R 0, V set (it holds the idle now). Fail: R stays, V set, the words; Auto stays off (their hands) | checking the idle |
| 8 | yes | any | 0 | 1 | yes | **A person's formula over a kept map**: no verdict run for a map not in use; R stays 0. When they switch back, row 2 or 3 | today's words for a person's formula |
| 9 | yes | any | any | 0 | **no** | **Auto off over an empty map with a current key** (what today's chain would have shipped, VER's finding): **not current** (no map to be current); bakes (row 1) | baking |
| 10 | yes | 0 (never) | 0 | 0 | yes | No content folder, so no scenarios: the map applied unchecked, V left 0, `camIdleUnchecked` | "in use; not checked for idle" |

Row 9 is the host's own loader check that the lead asked for. **Today the engine on such a file plays the ECU's cam
formula as if it were a map.** `maps.read` falls back to `tune.formula` when the map has no points (sim/ecu/maps.fm:133),
and `camTarget` hands that value to the valvetrain as the target because Auto is off (sim/ecu/ecu.fm:469), where Auto
on would leave the valvetrain its own schedule (-1). `intakeCamCurrent` reads the file as current, so nothing bakes and
nothing says so. The cure in the refile: `intakeCamCurrent` wants a map when Auto is off. Such a file then bakes as stale.

## What the words are tied to (VER-E's medium)

The service keeps the gate's words with the verdict key of the build they were measured on, and gives them, with
`camIdleUnchecked`, only for a build whose verdict key equals it. A build refused by its file's mark (R 1) in an
earlier session gets the plain sentence without figures. Cases: VER-E's sequence (the four refused; another build
opened; the six refused by its mark: none of the four's figures); a build whose spark alone is baked; the twin for
"not checked for idle".

## What `tee-dyno --bake-cam --save` writes, and P's chain

For a refusal, the candidate map (`camIn`, its axes and cells), `camInAuto` true, `camInRefused` 1, `camInKey`, and
`camInIdleKey`. A map is always written, so no empty table object reaches a file from a refusal. `cams.py` carries all
five through and never turns Auto off over R 1 (P's patch, directly over the gate's).

## What it moves

The census's hashes: none, if two hidden fields at 0 reach no arithmetic (to be checked by the census run on the hunk).
The keys: all of them, as any change under `sim/` moves the program's hash. Its window has a bake. Every shipped build
also gets V stale (`camInIdleKey` 0), so its first open would run the two idles. The window's bake writes V, so a
shipped build opens without running them.

## Cases planned (real bakes)

- The economy four refused at 250 rpm, then the idle set to 800: two idles, the map into use, the words gone, and no
  cam bake (the count of scenarios run: 2).
- Kept at 800, then the idle set to 250: two idles, refused, the words; no cam bake.
- Row 6 (Auto off by hand over a refusal), row 8 (Auto on by hand over a kept map), row 9 (the empty map), row 10.
- VER-E's three for the words.
- The hole the lead named: the map reset to its default and Auto on over a current key reads current, NOT refused, with
  no words (R 0).
- tsan and asan on the final file.

## FP's words (`fp-cam-refused.md`), read as asked

The gate does not measure "would not idle". It measures whether the warm idle **held the speed asked** (within 100 rpm,
sd under 25) and whether the cold start kept running steadily. The economy four's refusal idles, at 350 rpm against 250
asked. "Would not idle" says the engine stalls, which it does not. "Did not hold the idle asked (warm 350 rpm against
250, ...)" says what was measured. With the verdict key, "the map baked for this build" also becomes "the map baked for
this build, at this idle". For FP to choose.

## As built (the refile)

**The fields.** `ecu.maps.camInRefused` (int 0/1, hidden, unit `mark`) and `ecu.maps.camInIdleKey` (int, hidden, unit
`hash`), at `sim/spec/ecu.fm`:162 beside `camInKey` (sent to H2 and S1 for their word). A hidden field is written to a
file only when its unit is `hash`; the refusal has no hash, so `Build`'s file rule (host/src/Build.cpp `inFile`) takes
unit `mark` too. Without that, the refusal was lost through a file, and the case caught it.

**The verdict's key, one structural exception.** The safe key, as ruled, LESS the knock limit's own table and its Auto.
The chain bakes the spark again after the gate. With the table in the key, that last stage would leave every verdict
stale the moment it was ruled: two idles more after every bake, for ever. The table's inputs are in the key already,
through the cam's key and the spark's base key. Also left out: the air (the idles run at the bake's air) and
`camInAuto` (the verdict is of the map, in use or not). Nothing else is left out.

**Why the knock limit's table cannot be in the verdict's key, and what VER measured (24 Dec).** The chain's spark-again
stage writes the knock table after the gate has ruled. With the table in the key, every verdict would be stale the
moment it was written: two idles more after every bake, for ever, and the last stage's write would never settle. So a
hand's edit to that table moves no key. The door exists: VER added +25, +45 and +80 degrees to every cell, and switched
its Auto: "cam: current, in use; verdict: current" each time. Does it reach the idle? On the economy four, no, measured
by the gate's own scenarios: kept, 750 rpm sd 6.2 warm and 994 sd 5.0 cold; at +80, 750 sd 5.8 and 986 sd 5.6. The table
bites elsewhere: 141.7 to 79.8 N m at 2900 rpm with +45. The idle's loop holds the speed with air, and the spark's clamp
there is at 6 degrees. It would matter on a build whose idle loop has little air authority, so that a retarded spark
at idle loads cells the loop cannot make up. VER rates it LOW, a judgement; such a build was not tried. The spark map
and its Auto are in a key (through the knock fields into the cam's key), so a spark map drawn by hand costs a cam's bake:
over-included, safe.

**The count (iv), from docs/parameters.md.** Of the 445 non-hidden Spec fields, the cam's key holds 248: engine 82,
valve 53, intake 12, boost 48, exhaust 50, and the fuel's kind, grade and octane. The verdict's key adds 192: fuel 8,
ecu 65, car 69, env 3, sound 17, voices 30. An edit of any of those 192 on a build with a phased cam reruns the two
idles. That includes the idle's speed (yes), a gear ratio or the final drive (yes), and a sound's or a voice's field
(yes, until a nightly case shows the two idles to the bit with it moved). A camera, a view, a unit or a preference is
not in the Spec, so it reruns nothing. The narrowing later goes by that list.

**The conditions (i) to (iii), held by the cases.**
- A re-check that confirms is silent: the state is `Current` at every look, no words, nothing set aside, and
  `BakeStatus::checkingIdle` true while it runs (for `get_status`).
- A kept map stays in use while its verdict runs, and a refused candidate stays out of use until it passes.
- The re-check waits for the edits to rest as a bake does. It is never asked beside a cam's bake of the same build: a
  bake asked clears it, and the bake carries the gate. It runs on the bake's one thread.

**A change of verdict moves the cam in use, and the spark follows.** The spark's key holds the cam's Auto. So a
refusal lifted, or a map newly refused, runs the spark map again in the same job (a spark bake, never a cam's bake). A
confirming re-check costs only the two idles. In the case, the bake count of the service does not move across all of
it.

**What FP reads.** `intakeCamRefused` (row 4), `intakeCamOverRefusal` (rows 6 and 7), `intakeCamVerdictCurrent`.
`BakeStatus::camRefused`, now "cam map not used: it did not hold the idle asked (warm 350 rpm against 250, sd 28; cold
502 rpm, sd 14)", and its `camRefusedKey`. `camIdleUnchecked`. `camRefusalLifted` ("the cam's map is in use again").
`checkingIdle`. Each word is given only for the build it was measured on: the verdict key for the refusal and the
lifted word, the cam's key for "not checked for idle". There is no `Checking` state for the idles: the lead's (i) makes
a confirming check silent, so the status line has nothing to say until the verdict moves.

**For P.** `tee-dyno --cam-state --build F` prints one line, `cam: <current|stale>, <in use|refused|the formula|a
person's switch over a refusal>; verdict: <current|stale>`, and exits 0. `--bake-cam --save` writes the candidate, Auto,
the field and both keys.

**Cases.**
- Default, 17 s: "the cam's state by its fields". The readers on made files: the hole (the map reset and Auto on: not
  refused), row 9 (an empty map, Auto off, a current key: stale, and the service bakes), a person's switch over a
  refusal, and the verdict key moving with the idle's speed and the final drive but not with the air, the cam's Auto or
  the knock limit's Auto. `--cam-state` twice.
- Nightly, 104 s: "the idle gate's verdict follows its own inputs both ways". The chain and the service on the four at
  250 (eight fields equal to the bit); a second launch runs nothing; the idle to 800 (2 scenario runs, in use, the words
  gone, no "cam" stage, the bake count unmoved); the final drive moved (2 runs, Current at every look); the idle back to
  250 (2 runs, refused, the words); VER-E's sequence; a person's switch off over a refusal (nothing runs; then with the
  idle moved, 2 runs and their switch stands); a person's formula over a kept map (nothing runs); "not checked for
  idle" of its own build alone.
- Breaks, each red:
  - an empty map current: :3268-3269;
  - the refusal inferred from the map again: :3241, :3242, :3261;
  - the verdict key reduced to the cam's: :3286, :3288;
  - the words unkeyed: :3494, :3499;
  - the re-check speaking (Waiting): :3468.
- A person's switch off over a refusal whose re-check FAILS: tried by VER (the final drive's efficiency moved, the
  idle still 250: two idles, their switch stands, refused 1, the words this build's, nothing more runs) and by FP with a
  real bake (the idle to 240). Five of the 107 ranged fields drawn at random by VER each moved the verdict's key and ran
  two idles, no stage, no bake; `sound.distance` among them, the over-inclusion chosen.
