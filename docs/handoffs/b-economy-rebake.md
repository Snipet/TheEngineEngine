# B: picking ECONOMY re-bakes every shipped table; the words of a bake begun by a new program

## (b) FILED AGAIN (31 Dec, 14:12 UTC by `date -u`): `patches/b-full-rate-cards-v2.patch`, sha256 7cf83cd5

**What it is.** One commit (60811294), over A's final tree eb08c432 (IE-C's rows 1 to 39 on 1d41b0ad, laid from the
files, each sum checked, plain). It replaces 5588cbb5, which VER-S's read stopped: with the ribbon folded, CAR and AIR
never got the curve.

**VER-S:** GO once its tier ran on A's final tree (13:22). Its low, a reader in a window of its own, is taken.

**K's placing:** the switch case by day keeps only the checks no bake can disturb (19.3 s here; about 28 s on Windows
at K's floor factors, so CI's first run decides). Its curve to the bit and never dropped is nightly.

**Its tier from empty on 60811294** (13:26 to 14:12):
- lint ok (777 sources);
- passed 1126, failed 0, skipped 0 of 1126;
- window: passed 21, failed 0, skipped 0 of 21;
- app shell: passed 47, failed 0, skipped 0 of 47.

**Where it lands:** after the round, with or directly behind C's threads file. It touches no line of host/ (told to C).

**The census of readers**, made by reading `app/` and `ui/` for every use of the dyno source (its `predicted()`, and
every file that holds a DynoSource):
- **The ribbon:** `DynoRibbon` in ui/app/Cockpit.cpp: its drawing, its peaks, its knock text.
- **DYNO:** ui/views/dyno/DynoWorkspace.cpp.
- **GARAGE:** the current build's card, ui/views/garage/ServicesLibrary.cpp.
- **CAR:** its top speed, CarWorkspace.cpp:1148 and :1255.
- **AIR:** its predicted peak, AirWorkspace.cpp:304 and :952.
- **Outside the pages:** tee-headless's `--dyno-wait` (app/FrameSources.cpp's waitForCurve) and the tests' read
  (`Shown::dynoPredicted`).
- **What reads the dyno's state but no figure:** AppFrame's waitingOn (busy, current, revision).
- **Not readers:** Demo.h and Placeholders.h are other DynoSources; Workspace.h only carries the context.

**The rule now** (the lead's ruling, 10:28): the five readers are the needs, at both qualities, in the main window or
in a window of its own (VER-S's low; FrameServices::detached). A wait for the curve
asks at once (`LateDyno::askNow`). Not asked yet, the dyno says "No curve yet: it is made once the ribbon, DYNO,
GARAGE, CAR or AIR is open" (FP's words to settle), not "the engine is being compiled".

**The cases.** By day, `shell.app.fullrate`, 4 shards:
- a switch FULL to ECONOMY keeps the cards on the full-rate program, the card's curve never dropped nor made again,
  and compiles nothing: 22.0 to 23.9 s here;
- at ECONOMY no program is asked while the card is not wanted: 17.3 s;
- with the ribbon folded at FULL, CAR, AIR, DYNO and GARAGE each get the curve, and so does a wait for it: a case
  each, about 7 s.

Nightly, `shell.app.fullrate.nightly`: the same pages folded at ECONOMY, the curves across two launches to the bit, a
reload, and the first need's whole walk.

**Found on the way** (VER-S's low (a)): the switch case's "never dropped" watch was red 3 of 3. The launch build's own
bake at FULL landed its knock-limit table during the switch (the case had waited only for the curve), so the build
changed and the card rightly predicted it again. The case now settles the launch bake first, as its premise, by the
bake's progress. That costs it some 3 s.

**The breaks**, each red where it should be:
- the old three readers: CAR red at :463 and AIR at :467;
- no askNow: the wait red at :484;
- the card thrown away at every QUALITY change (VER-S's): red at :245 and :246;
- (earlier) the card on the playing program, GARAGE on the playing program, and the need ignored.

All 39 app entries, by day and nightly, passed on it.

## What a person waits for at ECONOMY: before the round, the round (A), and A with (b) (31 Dec, 12:26 UTC by `date -u`)

The lead's three columns (10:31). first.json at ECONOMY, the machine to itself, one run each; the 1- and 2-core card
and launch figures for A and A + (b) are three runs each, from the run before (10:19). The harness is
`measures/b-FullRateCostTest.cpp`, now with an edit mode: settled, then compression +0.5, then the seconds to the new
curve (coarse, then whole) and to the bake's tables. The figures are in `measures/b-three-columns-31dec.txt` and
`measures/b-full-rate-price-on-A-31dec.txt`. Trees: 1d41b0ad; A = fc80bd60 (IE-C's 35, laid from the files); A + (b)
5588cbb5, plain.

| 4 / 2 / 1 cores | before the round | A alone | A + (b) |
|---|---|---|---|
| after an edit: tables in | 96 / 140 / 238 s | 410 / 406 / 449 s | 406 / 406 / 441 s |
| after an edit: whole curve | 6.8 / 12.2 / 21.4 s | 7.0 / 10.0 / 18.4 s | 15.5 / 18.4 / 34.3 s |
| after an edit: coarse curve | 2.9 / 5.9 / 8.4 s | 2.9 / 5.5 / 8.6 s | 6.2 / 10.2 / 15.9 s |
| card mode (ECONOMY playing, the card asks first): whole curve | 7.2 / 13.4 / 23.0 s | 6.7 / 10.7-11.2 / 19.6-19.8 s | 21.9 / 27.1-27.9 / 46.0-46.5 s |
| launch order: the curve at ECONOMY | 8.0 / 9.8 / 13.4 s | 8.3 / 9.2-10.6 / 13.3-13.8 s | 8.7 / 9.5-9.9 / 13.3-13.4 s |
| late audio blocks | 0 | 0 | 0 |

- **The round costs a person at ECONOMY the bake's tables after an edit.** They come in after about 7 minutes,
  where they came in 1.6 to 4. On the round it is about the same at 4 cores and at 2, at about one core's CPU over
  the wait: the round's bake is made at the full rate on one lowered worker (Bake.cpp: "the bake then runs on one
  worker"). Before the round it shrank with more cores. The curves, the launch and the audio are not slowed by the
  round.
- **(b) adds nothing to that bake** (406 s against 410). It slows the page's new curve after an edit (the whole curve
  in 15.5 s against 7.0 on 4 cores, 34.3 against 18.4 on 1) and the first curve when the card first asks at ECONOMY.
  It gives back the same curves at every QUALITY, and costs nothing at launch. Memory on A: 289 MB against 305 MB.

## (b) FILED (31 Dec, 10:08 UTC by `date -u`): `patches/b-full-rate-cards.patch`, sha256 5588cbb5

One commit (30c0fff7), on 2ad8e81 by plain `git am` after: C's c-economy-keys-classes-v2 37a1ee07, the six, FP's
five, b-simulator-changed-v2 b68f920c, b-headless-not-lowered-v3 8bd3e6a0, b-bake-waits-by-progress-v2 a723d38b.

- **The rule:** the DYNO card and GARAGE's cards make their curves on the playing program's full-rate program, the
  same across a QUALITY change. A program compiled anew from sim/ makes them again. The dyno asks only while its
  curve is wanted (the ribbon open, or DYNO or GARAGE shown); GARAGE only once shown.
- **By day** (`shell.app.fullrate`, 2 shards), alone here with the bakes and compile lowered as shipped:
  - a switch FULL to ECONOMY keeps the cards on the full-rate program and compiles nothing: 19.5 to 20.7 s;
  - at ECONOMY no program is asked while the card is not wanted: 17.3 s.
- **Nightly** (`shell.app.fullrate.nightly`):
  - curves started on ECONOMY against FULL, to the bit (the DYNO card, GARAGE's);
  - a switch keeps GARAGE's card and a reloaded sim/ makes it again;
  - the first need's whole walk, its lowered compile waited for by progress: 27.2 s.
- **Nightly** (`shell.app.cases.nightly`):
  - the ribbon-open bake's tables equal the folded road's, to the bit;
  - VER-S's ribbon-open roadster;
  - (iv) and the folded roadster fold the ribbon.
- **(ii) stays nightly.** Under (b) it is 23.7 to 23.9 s alone, over K's ~20 s for its return.
- **Breaks, by day:** the card on the playing program red at :209, :210, :215 and :217; GARAGE on the playing
  program red at :211; the need ignored red at :367 and :369.
- **Its tier from empty on 30c0fff7** (09:34 to 10:08): lint ok (761 sources); passed 1100, failed 0, skipped 0 of
  1100; window: passed 21, failed 0, skipped 0 of 21; app shell: passed 45, failed 0, skipped 0 of 45.
- **Words not yet settled:** "Preparing the curve: the engine at its full rate, a few seconds", then "no curve yet"
  for the second wait. They are FP's to give (the lead, 12:07); I put them in when given, in a patch of their own.

## What a person sees differently with (b), the cards at the full rate (30 Dec, 12:05 UTC)

- The DYNO card's curve and GARAGE's cards are the same at every QUALITY, to the bit, and a QUALITY change keeps them.
  Today the card started on ECONOMY differs: torque at point 0 is 233.436208 against 233.547009.
- With the ribbon open, a bake at ECONOMY says no "Preparing to bake": its program is already there. Its tables are
  the folded road's, to the bit.
- At launch nothing changes: in the application's order there is no full-rate compile at all.
- Where ECONOMY already plays when the card first asks (the ribbon opened after a folded launch, or sim/ compiled
  anew), the first curve takes longer, on first.json:
  - Today: "no curve yet" until the coarse curve at 3.5 s (two cores) or 5.2 s (one core); the whole curve at 6.3 s
    or 12.1 s.
  - With (b): "Preparing the curve: the engine at its full rate, a few seconds" for the first 5 to 6 s (the compile),
    then "no curve yet"; the coarse curve at 12.0 s or 16.4 s; the whole curve at 18.1 s or 32.2 s.
  - Most of the added time is the prediction on the full-rate program, slower than on Economy's, not the compile.
    "A few seconds" undersells it; that is for FP's words.
- Memory: about 64 MB more resident while ECONOMY plays (225 MB against 289 MB), the same on first.json, v12-65 and
  the 27 L marine V12 (one more program).
- The audio: 0 late blocks in every run.

## REFILED (30 Dec, 16:47 UTC by `date -u`), after VER-S's read: the headless and progress patches

- **v2 b68f920c: GO** (VER-S, 16:11).
- **`patches/b-headless-not-lowered-v3.patch`, sha256 8bd3e6a0** (one commit, 4bb5c1ee, over v2). It replaces e31173bd
  and d86f6f7c. VER-S found that the case did not hold the half that matters: with the option not passed on, or with
  runOffline not setting noAudio, it stayed green. Now:
  - A real bake each way (the mild six opened and edited, a key of its own), with
    `backgroundCount(Background::Bake).asked`: one more with a device, none more without. 17.0 s.
  - runOffline's panel options are made by `app::offlinePanelOptions`, which the case holds.
  - VER-S's two breaks are red: :116, and :107 with :116.
  - Over FP's fp-gears-async-v2, Kept takes both, `bool pictures, bool lowered`.
- **`patches/b-bake-waits-by-progress-v2.patch`, sha256 a723d38b** (one commit, ef163fd4, over the headless one). It
  replaces 010c16c1. settleByProgress prints the words it stopped on when it gives up (VER-S's ask). Under the break:
  "the rest before the bake begins", then BakeUndoTest.cpp:148.
- **The order**, on 2ad8e81 by plain `git am`: C's c-economy-keys-classes-v2 37a1ee07, the six, FP's five
  (preparing, text-past-v2, gears-chart, gears-road 554dac96, gears-async-v2 d375a58a), b-simulator-changed-v2
  b68f920c, b-headless-not-lowered-v3, b-bake-waits-by-progress-v2.
- **The tier** from empty on the top (ef163fd4, 16:18 to 16:47): lint ok (760 sources); passed 1098, failed 0,
  skipped 0 of 1098; window: passed 21, failed 0, skipped 0 of 21; app shell: passed 43, failed 0, skipped 0 of 43.

## v2 FILED (30 Dec, 14:53 UTC by `date -u`): `patches/b-simulator-changed-v2.patch`, sha256 b68f920c

**Base and order.** Over 2ad8e81, by plain `git am`, in this order: C's `c-economy-keys-classes-v2` (37a1ee07: two
commits), the six (a-fault-stop-cases-v3, a-fault-stop-unread-v3, fp-followup, fp-true-stop-v2, fp-own-keys,
k-app-cases-shards), fp-preparing, fp-text-past-v2, fp-gears-chart, then this file. One commit, 1fe94b2d. It touches
app/FrameSources.{h,cpp}, tests/shell/app/QualityBakeTest.cpp and tests/shell/CMakeLists.txt. No host hunk.

**Its tier**, a clean first run from empty trees on 1fe94b2d (14:14 to 14:53):
- lint ok (757 sources)
- dev: passed 1097, failed 0, skipped 0 of 1097 (947 s)
- window: passed 21, failed 0, skipped 0 of 21
- app shell: passed 42, failed 0, skipped 0 of 42
`b-simulator-changed.patch` (b46637a4) stays WITHDRAWN: do not land it.

**The rule.** A program keyed otherwise than the last one (`Sim::bakeHash` differs: a compile of sim/ played anew)
says "restarted: the simulator changed", in every phase of its bake. A QUALITY change (keyed the same: the rate is
left out of the keys, C's c-economy-keys) bakes nothing. A bake under way when QUALITY changes carries its reason
across and never changes it (the lead, 21:27, 24 Dec). LateBake keeps the reason in `carried_`, and clears it when
the bake it named is done.

**The cases** (QualityBakeTest, `[app][bake][quality]`):
- By day, in `shell.app.quality` (2 shards): (i) a QUALITY change bakes nothing; (iii) a program compiled anew from a
  changed sim/ says the simulator changed in every phase.
- Nightly, in `shell.app.cases.nightly`, each said in its name:
  - (ii) an edit at ECONOMY never names the simulator (K, 12:42). The night is its only guard until (b).
  - (iv) an edit's bake that a QUALITY change interrupts (the lead, 12:07).
  - The roadster: (v) and (vi), the reason carried across a QUALITY change mid-bake.
- Every bake wait goes by the bake's own progress (C's rule and number, the lead's ruling): `Rig::byProgress` is red
  when the bake's words have not moved for 300 s. The QUALITY switches keep bounded waits, since their compile is
  not lowered.
- Each switch's premise is REQUIREd. The sim/ copies are named by the case (FP's CaseName.h) and make out/shell/ first
  (C's find).

**The breaks**, each red where it should be. The five rule breaks ran on v2's cases before the waits went by progress
and before (ii) went nightly, over the same code; by the lines they failed at:
- nocarry and versline: red on the roadster.
- everynew (b46637a4's rule): red on (ii), (iv) and the roadster.
- nevercleared: red on (iii).
- neverset: red on (iii) and the roadster.
After the progress waits, the stall span at 1 s: red at the first settle.
The rule's code did not change since.

**Its readers:** VER-S on the application's side (the form as ruled). There is no host side for VER2.

**Still not filed, in this order after v2:**
1. (Replaced at 16:47 by b-headless-not-lowered-v3; see above.) Was: `patches/b-headless-not-lowered-v2.patch`, sha256 e31173bd. It
   replaces d86f6f7c (15:27), which and FP's fp-gears-async-v2 refused each other at app/Offline.cpp:188 (IE-C's find).
   The round's order (the lead, 16:01): C's two, the six, FP's five (preparing, text-past-v2, gears-chart, gears-road
   554dac96, gears-async-v2 d375a58a), then v2 b68f920c (plain: its sum stands), this, then the progress patch
   010c16c1 (plain over this: its sum stands). Kept's constructor takes both: `bool pictures, bool lowered`. Its call
   passes `pictures, !o.noAudio`. `shown.bakeLowered` sits above FP's `shown.frame`. Nothing else moved. One commit
   (cd9f8fb6) over v2.
   A bake where no audio device plays is not lowered: tee-headless and --no-audio (C's item (1); its own patch, the
   lead, 12:41). LateBake takes `lowered`, makePanel gives `!noAudio`, and runOffline sets noAudio on its copy.
   BakeLoweredTest (7.9 s, in shell.app.cases) reads the wiring at the panel (`Shown::bakeLowered`), with a device
   and without. A break (the flag always true) is red at :43. That the flag reaches the bake's threads is C's case.
   Its tier from empty on b0e2c11b (15:00 to 15:27): lint ok (758 sources); passed 1097, failed 0, skipped 0 of 1097;
   window: passed 21, failed 0, skipped 0 of 21; app shell: passed 42, failed 0, skipped 0 of 42.
2. (Replaced at 16:47 by b-bake-waits-by-progress-v2; see above.) Was: `patches/b-bake-waits-by-progress.patch`, sha256 010c16c1. Tests only; one
   commit (8489d287) over the headless patch. The landed app-road cases' waits on a bake go by its own progress.
   `tests/shell/app/BakeProgress.h` has `settleByProgress`: red only when `AppFrame::waitingOn()` (the bake's phase and
   its points done and asked, or the dyno's prediction) has not moved for 300 s (C's number).
   Case by case, against C's list:

| file | its old wait | stands behind a real bake? | ever red by starvation (the pages) | now |
|---|---|---|---|---|
| GarageLoadTest `settle` | 600 s by default; calls at 240 s and 900 s | yes | no record (M3's item 11 was a frame, not a time, and mended) | by progress |
| BakeUndoTest `settle` (not on C's list; the same kind) | 900 s | yes | no record (b-bakeundo-seconds was a budget split) | by progress |
| AskChainTest `tickUntil`, `waitAsked` | 120 s hang guard | no: its bakes' writes are told by hand (`absorbBake`); the waits are on a question or a call | no | unchanged |
| WindowStateTest:111 `tickUntil` | 30 s | no: the waits are on the close question; bakes told by hand | no | unchanged |
| BuildFilesTest's bake-write cases | none | no: `absorbBake` by hand, no bake service | no | unchanged |

   The break (the span at 1 s) is red on shell.app.undo. GarageLoad's three shards stayed green at 1 s: their waited
   words keep moving, or nothing waits long; both files use the one helper.
   Its tier from empty on 8489d287 (15:31 to 15:56): lint ok (759 sources); passed 1097, failed 0, skipped 0 of 1097;
   window: passed 21, failed 0, skipped 0 of 21; app shell: passed 42, failed 0, skipped 0 of 42.
3. `patches/wip-b-full-rate-cards-NOT-FILED.patch`: (b).
4. The kept-engine patch, after v2 and (b).

Leg 6 landed: b-quality-reason-v4 is on the branch (17e72b2..ca3a2bc).

## PAUSED, 25 Dec (00:11 UTC, by `date -u`)

**Filed:**
- `b-quality-reason-v4.patch` 9959adb7: in the application's round (VER-S GO; taken by the lead).
- `b-simulator-changed.patch` b46637a4: **WITHDRAWN, DO NOT LAND.** VER-S found it naming "the simulator" when only
  QUALITY changed, if an edit left a bake to do. v2 replaces it.

**Half done: `b-simulator-changed` v2, NOT FILED:**
- Where it lies: `docs/handoffs/patches/wip-b-simulator-changed-v2-NOT-FILED.patch` (two commits, the second a WIP).
- Its base: the 48 of the lead's 19:35 entry (`g-solve-open-older-held-v2` as the 40th), then C's `c-economy-keys`
  00839d19, FP's `fp-preparing`, `fp-text-past-v2` and `fp-gears-chart`: 52, all applied clean by `git am -3`.
- **The code is done** (`app/FrameSources.*`; patch-id 2dcf4285ff56). LateBake carries the reason a new program's bake
  is said to have:
  - a program keyed otherwise (`Sim::bakeHash`): "the simulator";
  - a QUALITY change while the old bake worked: the reason the old one showed, carried and never changed (the lead's
    rule, 21:27);
  - otherwise none.
- On the two-case layout of commit eceb8c5, all five breaks were red and the restored code green, 72 assertions. VER-S:
  GO on those `app/` files, with fifteen runs of the words right.
- **The cases are mid-split, by K's word of 23:37** (cases of some 40 s or less; the roadster's nightly). In the WIP
  commit:
  - Three by-day cases on the mild six, in `shell.app.quality` (3 shards), `[quality]` taken out of `shell.app.cases`:
    - (i)+(ii): green, 42 s;
    - (iii): green, 27 s;
    - (iv): **RED at `QualityBakeTest.cpp:322`**: after the switch the new program shows no bake words within 60 s.
      By reading only, not measured: the six's edit bake (some 3 s) ends on the old program during the switch's
      compile (some 10 s), so the new one has nothing to bake. (iv) passed in the two-case form, where it came after
      (iii) on a program already at ECONOMY. Its new form starts at FULL, and the bake at ECONOMY prepares first.
  - The roadster's case, (v)+(vi): `[nightly]` and so named; green, 62 s.
  - None of this split form has had its breaks or a tier.

**Next, when the pause ends:**
1. Make (iv) meet the fault by day. Either make the edit while the switch's compile runs (the person who switches and
   goes on dragging; VER-S's own form), or start the case at ECONOMY. Then confirm b46637a4's rule is red on it.
2. The five breaks on the split form, the whole tier from empty, `scripts/test-budget.sh` on the app shards for K.
3. File as `b-simulator-changed-v2` with its sum. Remove the two wip files.
4. Then the card-and-GARAGE patch over C's `tee::FullRateProgram` (not begun), its price measured as ruled. Then "the
   engine is not starting".

**FOR THE LEAD:**
- K reports that `c-economy-keys` 00839d19 does not apply on its stack of the round after. On mine it does: the 48,
  then the six, then it, all by `git am -3`, on the branch's tip of 23:2x. K may be applying without `-3`, or on another
  base: worth one look by K and C together before the next round.
- Owed by C, not mine: an edit during a changed simulator's FIRST rest restarts the bake with no field named
  (`host/src/Bake.cpp` ~:1807 to :1820, `askedBuild_` empty then). C has taken it for its next pass.


The lead asked (04:42) for a measurement of C's reading: `LateBake` bakes on the player's live program, the bake's keys hold
`Sim::sourceHash`, which hashes the compile defines, and ECONOMY compiles with `TEE_ENGINE_RATE_48000`. So every shipped
table should read stale the moment a person picks ECONOMY. **C's reading is right.** This page only measures; nothing in the
code is changed.

**How it was run.**
- The tip 5365ef41, in the application's real window under Xvfb (`scripts/xvfb-run.sh`), on 4 cores, with SDL's dummy audio
  driver. That driver pulls the simulator as a device does; `--no-audio` does not, and the engine then never runs.
- A fresh `TEE_CACHE_DIR` and `TEE_SETTINGS_DIR` for each build, and one build at a time so the timings are not shared.
- A window `--script` for each build: open it, then QUALITY economy, full, economy again, each awaited. `print` every 5 s.
- The bake's words were read by a print added to `LateBake::tick` for these runs only (not committed). The words are the
  status line's own, `ui::bakeLine`.
- A second run of the first build had no engine running, for the bake's time alone.

The times below are seconds of real time from the new program to "baked". A bake slows when the engine runs beside it.

| Build | (1) Open at full | (2) ECONOMY | (3) Back to full | (4) ECONOMY again |
|---|---|---|---|---|
| `first.json`, 2.0 L turbo four (the build opened at launch; intake phaser 60°) | "baked" at once: the shipped tables are taken as they are | **re-bakes the whole chain: 114 s** (77 s with no engine running): spark map 72 points 43 s, cam 56 points 49 s, spark map again 21 s | **re-bakes the whole chain again: 252 s.** It checks the cache's spark map (8 points, 21 s) and bakes it (72); checks the cam (10) and bakes it (56); then the spark map again | from the cache: "baked" 1.5 s after the program, all three stages kept |
| `archetypes/v6-35-twin-turbo-pickup.json`, the V6 pickup (phaser 50°) | "baked" at once | **re-bakes: 123 s**: spark 59 s, cam 48 points 45 s, spark again 19 s (engine off then) | **re-bakes: 248 s**: check and bake spark (106 s), check and bake cam (103 s), spark again 38 s (engine running) | from the cache: 1.5 s |
| `combo/turbo-six-mild.json`, the mild six: a fixture (no shipped GARAGE build is a six with no moving cam); no phaser, no spark table of its own | bakes its spark map at launch: 72 points in 3.7 s | the spark alone: checks, then bakes, 3.1 s in all | from the cache: 1.5 s | from the cache: 1.5 s |

**What the status line says.** It says, for example, "Baking the spark map N of 72", "Baking the cam N of 56", "Baking
the spark map again N of 72" and "Checking the calibration N of 8". Nothing says that QUALITY caused it. To a person it
reads as if their build changed.

**Coming back to full does not restore the first tables.**
- The bake wrote ECONOMY's tables into the document.
- Launch took the shipped tables without putting them in the cache.
- So full quality finds no table of its own. It checks what the cache has, which fails, and bakes everything again. This is
  longer than ECONOMY's bake: 248 to 252 s.
- After one round trip each rate's tables are in the cache, and ECONOMY's second time takes 1.5 s. Full's second time is
  not measured; it should be the same.

**What the engine plays meanwhile** (the first build, a separate run with START pressed at several delays):
- It runs on through the switch and through the bake.
- **CORRECTED (24 Dec, 06:55 UTC). It does NOT play on the tables it had, as this page first said.** At the switch the new
  program's service has never seen the build's tables current, so it sets both aside: `host/src/Bake.cpp`'s judge, about
  :1745 to :1765, writes `ecu.maps.knockLimitAuto` and `ecu.maps.camInAuto` to 1 by `setValuesOutside`. Until the bake
  writes, the engine plays on its knock control and its automatic cam. This shows as the build's hash moving at the switch,
  before any bake (1184893026099303762 to 12114827914522873050).
- **CORRECTED AGAIN (24 Dec, 07:10 UTC): the ~1,420 rpm idle is NOT ECONOMY's. It is a RESTART's, at either rate.** This
  page first said that at ECONOMY the first build idles at about 1,410 to 1,435 rpm, against 740 to 765 at full. Every one
  of those readings came after a restart, so the comparison was a first start at full against restarts at ECONOMY: my
  error. N3 could not reproduce it (750 rpm at 48 kHz below the window).
  - Its control, in the window, with START held 1.5 s to stop the engine and pressed again: at full with no switch, the
    first start idles at 739 to 756 and every restart at 1,335 to 1,456. With ECONOMY from launch: 741 to 772, then
    1,410 to 1,431.
  - Below the window, `tee-headless --engine sim --preset first [--quality economy]` with the same keys: first start 749
    to 770, restart 1,411 to 1,426 (full), 1,413 to 1,424 (ECONOMY), for 45 s and more.
  - The input sends the same `ctl.ignition` for a first start and a restart (2 while held, then 1). The switch-off sends 2
    for the hold on the running engine, then 0. The cause is N3's to read.

**Does the QUALITY bake leave the build unsaved? No** (the lead's (3), measured 24 Dec, 06:50 UTC).
- Measured on `first.json` as shipped, and on a person's own copy of it opened from outside `content/`. Each had a fresh
  cache. The sequence: ECONOMY, then full, the engine off.
- A print (not committed) read `BuildFile::dirty()`, the window's title, the build's hash and the bake's state at every
  change.
- **The build reads clean throughout, on both files:** no star, `dirty()` never true. That covers the set-aside at each
  switch and both bakes' writes (b-bake-clean's absorbBake takes each write, as on a clean build it should). The person's
  file on disk is unchanged: the same sha256 after as before.
- **Full's bake from scratch gives back the file's own tables exactly.** After the round trip the build's hash is the
  original again (1184893026099303762, on both files). So caching at launch the tables a file arrives with, as the lead's
  (2)(a) asks, would take nothing a bake would not have made.

**A slip of mine.** In the first runs START was pressed again 3 s after each switch, and held for 1.5 s. That switches a
running engine off. Those runs' "engine off in ECONOMY" is my own press, not the switch; the separate START run above
settles it.

**Not measured:** whether the build reads unsaved after these bakes, the bakes' tables against each other (C's measure),
and a real machine's times.

## (2)(b) filed: the words name QUALITY (24 Dec, 07:29 UTC)

**`docs/handoffs/patches/b-quality-reason.patch`: 14367 bytes, sha256
`5add3224b1d74659b3fce05564fea8ac0c4411e2f9b7c92a5728d9ba1c9b6970`.** One commit (90b5b389) on 8bb36acf. It is not
pushed as code: it lands over FP's stack, on the lead's word.

- **What it does.** `LateBake` (`app/FrameSources.*`) marks a service it made because the player's quality differs from
  the last service's; a compile of `sim/` at the same quality is not marked. While that bake works, `status()` carries
  `restartedBy = "QUALITY"`, by today's route, so `bakeLine` says "restarted: QUALITY changed". The mark clears when the
  bake ends (baked, checked or failed). It adds no `ui/` change; FP's second-line part carries the reason at narrow
  widths.
- **A test hook.** `app::Shown::bakeWords` (`app/Offline.*`) gives a test the status line's words, `ui::bakeLine` of the
  same status.
- **The case.** `tests/shell/app/QualityBakeTest.cpp`, tagged `[app][bake][quality]`, runs in `shell.app.cases`. It opens
  the mild six, whose spark-only bake takes seconds. Its launch bake names no QUALITY. At ECONOMY the words name QUALITY
  while the bake works. An edit's bake after that never names QUALITY. It takes 27 s.
- **Breaks:** the mark never set fails `QualityBakeTest.cpp:136`; the mark never cleared fails `:150`.
- **Runs:** lint ok (731 sources); the app tree built with no warning of ours; every day-time `shell.app.` entry, 24 of 24.
- **NOT in it: what the assistant is given.** `AppFrame::waitingOn()` (`ui/`) says "the bake (…)" through `bakeState`,
  which reads no `restartedBy` for any reason. That needs one line, by the lead's choice: opened to me, or FP's.
- **Seen on the way.** While the bake rests the line reads "Bakes once your edits rest   restarted: QUALITY changed",
  though nobody edited anything. That doing-word is U1's and FP's, the same one the lead named for "restarted"/"baking
  again".

## (2)(b) v2, over FP's stack (24 Dec, 07:47 UTC): this one is to land; v1 is replaced

**`docs/handoffs/patches/b-quality-reason-v2.patch`: 17688 bytes, sha256
`a632aa4485d9a48f38aef61abf8aa7cadb7e6c3f04681d5b45c920b01947b7cb`.** One commit (c2afe502). It goes over the tip FP
named: the working branch with FP's twenty applied in `fp-stamps.md`'s order, through `fp-reason-line` (each sum as filed;
FP's top commit here 7114e776). The code is v1's. The case is longer:

- ECONOMY at 1100 wide: "Restarted: QUALITY changed" on the line under the bake, never beside the count.
- FULL again at 1400: on the bake's own line, after the count.
- At both widths, `AppFrame::waitingOn()` carries it while the bake bakes or checks.
- The case reads the window's visible text, as FP's own case does.
- During a QUALITY bake the tables are set aside, so "old tables in use" never claims the second line, and FP's six
  seconds do not come into it.
- It takes 44 s. The mark never set fails `:187`, `:188` and `:190` at both widths; the mark never cleared fails `:208`.
- Lint is ok (743 sources). The app tree builds with no warning of ours. Every day-time `shell.app.` entry passes, 27 of 27.

**For FP, measured here: two phases tell the assistant no reason, for any cause.** `waitingOn()` says "an edit resting
before its bake" while the bake rests, and "the bake's tables being taken in" while its tables are taken in. For a
QUALITY bake the first is also untrue: no edit was made. The case checks only the baking and checking phases, and prints
the other two.

## (2)(b) v3, over `fp-rest-words` (24 Dec, 08:40 UTC): this one is to land; v2 is replaced

**`docs/handoffs/patches/b-quality-reason-v3.patch`: 17973 bytes, sha256
`404154db6abf5f327409abfb1aa9343a4119e1fd39f7b99df85c412232ba1617`.** One commit (12dd303d). It goes over FP's twenty,
then `fp-rest-words` (001002b7, FP's 032476cc here).

- The code is v2's, unchanged. Only the case grows.
- `waitingOn()` must carry "restarted: QUALITY changed" in EVERY phase of the bake: resting, baking or checking, and
  taking in its tables. The case checks that each phase was seen.
- No phase, on the line or in `waitingOn()`, may speak of an edit.
- It passes in 33 s, with 39 assertions.
- The mark never set fails `:189`, `:190`, `:191` and `:194` at both widths; the mark never cleared fails `:212`.

**The tier on v2's commit (c2afe502), green, from empty trees, 07:49 to 08:35 UTC:**
- Lint is ok (743 sources).
- The `dev` tree builds with no warning of ours, and its whole `ctest -LE nightly` passes: 1068 of 1068.
- The app tree, on CI's lines, builds with no warning of ours. Its window step passes 20 of 20, and its other `shell.`
  entries 35 of 35.

**The tier on v3's commit (12dd303d), green, from empty trees, 08:40 to 09:07 UTC:** lint ok (743 sources); the `dev` tree with no warning of ours, 1068 of 1068; the app tree on CI's lines with no warning of ours, its window step 20 of 20 and its other `shell.` entries 35 of 35.

## (2)(b) v4, the file the round names (24 Dec, 10:13 UTC): over FP's 26 and A's `a-fault-stop-bound`; v3 is replaced

**`docs/handoffs/patches/b-quality-reason-v4.patch`: 17803 bytes, sha256
`9959adb747627de904f347d43e1877d3e580d00cd7bb8993f626086d6b3d0b07`.** One commit (be3cd479). It goes over FP's 26 (through
`fp-draw-checked` 987be65a, every sum as filed) and then A's `a-fault-stop-bound` d8bd3abb, which applied clean. It
replaces v3 (`404154db6abf5f327409abfb1aa9343a4119e1fd39f7b99df85c412232ba1617`). VER-S's GO was given on v3.

- **The code is unchanged.** `git patch-id --stable` of `app/` is 2150f32f11d9, the same in v3 and v4. The case
  (`tests/shell/app/QualityBakeTest.cpp`) is the same too: 70412883f047.
- **What changed: the one list line in `tests/shell/CMakeLists.txt`.** It now keeps FP's `FaultStopTest.cpp` and adds
  `QualityBakeTest.cpp` beside it. A's patch adds no line there.
- **Runs on v4's tree:** lint ok (744 sources); the app tree built with no warning of ours; the window step 21 of 21;
  the other `shell.` entries 35 of 35. v3's tier, on the same code, stands for the rest.

## The QUALITY mark out: "restarted: the simulator changed" (24 Dec, 20:35 UTC): filed

**`docs/handoffs/patches/b-simulator-changed.patch`: 17694 bytes, sha256
`b46637a4c3901986ebb6315aa79d7a97f7b237527faba42a3c6567fc067243f7`.** One commit (685a2cd), `app/` and its case only. It goes over the lead's 19:35 order:
the 42 (`g-solve-open-older-held-v2` 005a3ebd as the 40th), the six, C's `c-economy-keys` df780aca, FP's `fp-preparing`
701e2e26 and `fp-text-past-v2` 26a90c00. All 51 apply clean; the trees at their head are `sim` 45adf5c and `content`
b257829. It shares no file with FP's two. It goes after them, because its step (ii) reads FP's "Preparing to bake" line.

- **Why.** With C's keys a QUALITY change bakes nothing, so a mark naming QUALITY would name a bake that never happens
  (the lead's ruling; the words settled with C).
- **What it does.** `LateBake`'s mark is now a service made for any program after the first. While that bake works
  its status says "restarted: the simulator changed"; it clears when the bake ends, or at once when there is none.
- **The case.** `QualityBakeTest`, renamed, takes the file whole; C's lent step (2) is replaced by these three.
  - (i) ECONOMY at 1100: five seconds of frames with no words, and the build's hash and `knockLimitAuto` unmoved.
  - (ii) An edit at ECONOMY, its bake preparing the full-rate program first: never "the simulator", on the line or in
    `waitingOn()`.
  - (iii) A `sim/` copy with one comment line added, compiled with the playing options and played by `host().reload`:
    its bake says it on the line under the bake at 1100 and in `waitingOn()` in every phase. An edit's bake after it
    names no simulator.
  - It takes 80 s.
- **Breaks:** the mark never set, or set for QUALITY alone (v4's rule), fails `:234`, `:235`, `:236` and `:238`; never
  cleared fails `:197` and `:248`.
- **The tier on 685a2cd**, every tree from empty, 19:37 to 20:34 UTC:
  - lint ok (746 sources);
  - the `dev` tree with no warning of ours, `ctest -LE nightly` 1093 of 1093;
  - the app tree on CI's lines with no warning of ours, the window step 21 of 21, its other `shell.` entries 40 of 40.

## (b) The DYNO card and GARAGE at the full rate whatever QUALITY plays (30 Dec, 10:55 UTC): NOT FILED, work in progress

The lead's order of 30 Dec 09:29, (b), over C's `tee::FullRateProgram`. The patch is
`patches/wip-b-full-rate-cards-NOT-FILED.patch` (sha256 76368855), one commit over the v2 wip (d0559d8), on the
round's 52. **Do not land.** It waits for v2 to be filed, for the price below, and for FP's words.

What it does:
- `LateDyno` makes its `ServiceDyno` on the playing program's full-rate program. At FULL that is the program itself; at
  ECONOMY it is one compile, shared with the bake. It is made again only when that program changes.
- GARAGE's library gets the same program (Offline.cpp's `Kept::garageProgram`). A QUALITY change finds the same
  program, so the cards keep their curves and nothing compiles. A program compiled anew from sim/ is another program,
  so the cards are made again.
- The first need (ruling (a)): the dyno asks for the program only while its curve is wanted (the ribbon open, or DYNO
  or GARAGE shown). It asks a function at each tick, so the order of the frame's calls does not matter. GARAGE's
  library asks only once GARAGE has been shown.
- A finding on the way: the ribbon's fold is not kept in settings, so the application starts with the ribbon open.
  At ECONOMY the full-rate compile therefore begins at launch. The rule saves something only for a person who folds
  the ribbon before the compile.

The cases: `FullRateCurveTest`, five of them in `shell.app.fullrate`, a shard each (16 to 44 s here):
1. The DYNO card's curve started on ECONOMY is the one started on FULL, to the bit. Today's code differs: torque at
   point 0 is 233.436208 against 233.547009.
2. A switch from FULL to ECONOMY keeps the card's curve and compiles nothing.
3. GARAGE's card started on ECONOMY is the one started on FULL, to the bit.
4. A switch keeps GARAGE's card; a program compiled anew from sim/ drops it and makes it again (the same to the bit:
   no value moved).
5. At ECONOMY the card's program is compiled on first need, not before.

The breaks, each red where it should be:
- The card on the playing program: 1 and 2 red.
- GARAGE on the playing program: 3 and 4 red, and GarageCurveTest's nightly case red.
- The need ignored: 5 red.

Changes to cases already filed:
- GarageCurveTest's nightly "a QUALITY change drops the curves" said the old rule. It now says the new one: the
  9,000 rpm card's curve is kept and is not asked again.
- QualityBakeTest (iv) and the roadster fold the ribbon before their first frame. With the card's program held, the
  edit's bake finds the program ready and never says "Preparing". On the mild six the spark map was then baked before
  the switch ended: the premise REQUIRE failed 3 of 3. Folded, (iv) is green 3 of 3 and the roadster 2 of 2.
- v2 alone does not change: it is green on K's stack, 12 of 12.

Still to do: the owner's price as ruled (the ribbon's time to a curve at ECONOMY today and with the patch, on one core
and on two; the audio's late blocks against a control), FP's words, and the whole tier from empty on the filed commit.

### (b)'s price, measured (30 Dec, 11:21 UTC)

The lead's terms: the ribbon's time to a curve at ECONOMY, today and with the patch, on one core and on two (`taskset
-c 0` and `-c 0,1`), and the audio's late blocks against a control. C's lowered threads are under it, as filed: the
full-rate compile and the bake run below the audio.

The harness is `measures/b-FullRateCostTest.cpp`, a hidden case run by name, one run a process with fresh settings.
- The audio is the player's `process()` on a thread paced to real time (256 frames at 48 kHz). A late block is
  SimHost's `lateCallbacks` (the block's work outlasted its buffer). A late wake is the thread waking a whole block
  past its time.
- The frames run at 60 a second.
- "Today" is d0559d8 with only the two reads the patch adds (`Shown::dynoBusy`, `dynoCurrent`). "Patch" is (b).
- Under `taskset`, `hardware_concurrency()` still says 4, so the code's thread counts are a 4-core machine's.
- The figures are in `measures/b-full-rate-price-*.txt`.

**At launch, in the application's own order (Main.cpp: the engine loaded, ECONOMY asked at once, the panel made):
the patch costs nothing.** Twelve runs, and no full-rate compile in either tree (`fullRateCompiles=0`). The card
takes the FULL program while it plays, before the switch, and C's registry makes that program the Economy twin's
full-rate program. The ribbon's curve is there when ECONOMY is:

| launch to the curve at ECONOMY | 1 core | 2 cores |
|---|---|---|
| today | 8.70, 9.22, 8.75 s | 6.29, 6.30, 6.49 s |
| patch | 9.97, 9.35, 8.79 s | 6.59, 6.55, 6.39 s |

Late blocks: 0 in every run. Late wakes: 0 in every run. A caveat on "today": today's card is remade on the
Economy program, and this harness may read before that remake, so today's figure may be low. The patch's figure is
whole, because there the curve is kept.

**Where the patch pays: the full-rate program not held.** This happens when ECONOMY already plays and the card
first asks: the ribbon opened after a folded launch, or a program compiled anew from sim/. The harness switches to
ECONOMY before the panel exists, then opens the build. Three runs each:

| to the curve, ECONOMY already playing | 1 core | 2 cores | CPU seconds |
|---|---|---|---|
| first.json, today | 12.09, 12.05, 11.72 s | 6.20, 6.42, 5.95 s | 11.6 to 12.4 |
| first.json, patch | 33.94, 29.90, 28.42 s | 18.35, 18.49, 18.12 s | 28.4 to 33.9 |
| v12-65, today | 8.42, 8.45, 8.15 s | 4.87, 4.90, 4.89 s | 8.2 to 8.5 |
| v12-65, patch | 22.54, 22.50, 22.02 s | 15.00, 14.65, 14.92 s | 21.7 to 22.5 |

- The compile costs about 14 to 18 CPU seconds once. That is 16 to 22 s more wall time on one core, and 10 to 12 s
  more on two.
- Late blocks: 0 in all 24 runs and in all six controls (the engine and the audio alone, 20 s each: 0 late, 3,750 or
  3,751 blocks).
- Late wakes: 0, except one each in three of today's runs (none in the patch's).
- So in these runs the compile below the audio cost the audio nothing, on one core as on two.

**What a person sees differently** (the lead asked for this in the page's first lines; it will open the filed page):
- The DYNO card and GARAGE's cards are the same at every QUALITY, to the bit, and a QUALITY change keeps them.
- With the ribbon open, a bake at ECONOMY says no "Preparing to bake": its program is already there.
- When ECONOMY is chosen while the ribbon is folded, opening the ribbon later waits for the compile, about 10 to
  20 s more than today, before the curve shows.
- Memory: while ECONOMY plays, the full-rate program is held beside it, for the cards.

### (b)'s two more figures: the memory, and what a person sees (30 Dec, 12:05 UTC)

The harness's card mode (`measures/b-FullRateCostTest.cpp`) samples the frame's visible text once a second during the
wait: every line that names the curve, the prediction or a preparing. It also reads the process's resident memory
(VmRSS) once the curve is in. The figures are in `measures/b-full-rate-price-seen-and-memory.txt`.

- **Memory, ECONOMY playing, the curve in:** today 225.1 to 226.0 MB; with (b) 289.2 to 290.0 MB, so about 64 MB
  more. It is the same on first.json, v12-65 and diesel-marine-v12. That is the full-rate program held beside the
  Economy one, and it does not depend on the build.
- **What a person reads while the card waits:**
  - Today: "Predicted torque and power" and "no curve yet".
  - With (b): the same, plus "Preparing the curve: the engine at its full rate, a few seconds" during the compile.
- **When, on first.json:**

| | coarse curve at | whole curve at | "Preparing" last seen at |
|---|---|---|---|
| today, 1 core | 5.19 s | 12.07 s | never |
| today, 2 cores | 3.49 s | 6.25 s | never |
| (b), 1 core | 16.41 s | 32.17 s | 6.07 s |
| (b), 2 cores | 11.97 s | 18.10 s | 5.05 s |

The compile is the first 5 to 6 s. The rest is the predictor on the full-rate program. Between the compile's end and
the coarse curve, a person reads "no curve yet" for 7 to 10 s.

### (b), the cases after K's word on the time (30 Dec, 12:05 UTC)

The rule (docs/plan/01-rules.md section 3): a by-day case should run about 20 s or less here, and the full form goes
to `[nightly]`.

By day, in `shell.app.fullrate` (2 shards) and `shell.app.quality` (4 shards):

| case | here |
|---|---|
| a switch FULL to ECONOMY keeps the cards on the full-rate program and compiles nothing | 14.3 s |
| at ECONOMY the card's program is compiled on first need, not before | 19.1 s |
| (i) a QUALITY change bakes nothing | 16.8 s |
| (ii) an edit at ECONOMY never names the simulator (in (b): with the ribbon open, no "Preparing") | 18.0 s |
| (iii) a program compiled anew says the simulator changed in every phase | 20.2 s |
| (iv) an edit's bake that a QUALITY change interrupts | 25.8 s: nightly, no by-day form (the lead, 12:07) |

The first of those is the application's own order. FULL first, the card and GARAGE's library on the program. Then
ECONOMY: the card's curve is kept to the bit, its program is the FULL one (no rate define), GARAGE's library holds
the same program, `FullRateProgram::of(playing)` gives it, and nothing compiles.

Nightly, `shell.app.fullrate.nightly`, an entry of its own, kept out of `shell.app.cases.nightly`:
- The DYNO card started on ECONOMY against FULL, to the bit (27 s).
- GARAGE's card likewise (37 s).
- A switch keeps GARAGE's card, and a reloaded sim/ makes it again (41 s).

Nightly, `shell.app.cases.nightly`:
- The lead's case: an edit's bake with the ribbon open makes the folded road's tables, to the bit (43 s). It compares
  2,330 values of spec.ecu.maps. A break (host/ for the run only: the open road baking on the Economy program) made it
  red, 7 of 2,330 differing.
- VER-S's case: with the ribbon open, an edit's bake across a QUALITY change never names the simulator, read only
  after the switch and two frames (the roadster, 23 s).

The breaks, by day:
- The card on the playing program: red at :207, :208, :213, :215.
- GARAGE on the playing program: red at :209.
- The need ignored: red at :356, :358.

v2's five breaks over its own four by-day cases and the roadster: all red, as before. everynew is now red on the new
(ii) as well.

v2 itself (amended): (i) and (ii) are cases of their own, the quiet watch is 2 s, and changedProgram makes out/shell/
first (C's find: a fresh tree had none).

### A card: a kept engine a process for the application's cases (not in v2 or (b); K to say whether it is wanted)

The lead's (3), 30 Dec 12:07: the right cure for the whole family, and a patch of its own.

Today every case in `tee-shell-app-tests` makes its own Rig: `app::loadEngine`, which compiles sim/ (some 5 s here),
then waits for it, then makes the panel. In QualityBakeTest's three by-day cases that launch was 5.61, 5.75 and
5.83 s here, about a quarter of each case.

By file, about 80 of the 86 by-day app cases launch an engine (AskChain 6, AssistantWake 8, BakeUndo 1, DetachedKeys
4, EngineChat 1, FaultStop 8, FullRateCurve 2, GarageCurve 4, GarageLoad 23, KeysTyping 12, QualityBake 3,
WindowState 14; a few of those are pure cases that make no engine). At some 5 s of compile each:
- About 400 s of the by-day app cases here, about 600 CPU-s on CI's runner by K's ratio, against the fast tier's
  2,400.
- The cases near the line come under it: (iv) from about 26 s to about 20 s, so it could come back by day; (ii)
  from 18 to about 13.

The cure, as the rule (docs/plan/01-rules.md section 3, "one compile a process") has it for the host and the shell:
- One compiled program a process, kept: the FULL program and, compiled once on first ask, the Economy twin.
- Each Rig gets a fresh SimAdapter and host over the kept program, reset to a fresh one's state.
- The proof is the cases run in reverse order.

What it must not keep: anything that owns a `tee::Program` in a static with a destructor (macOS). The registry's
leaked-new pattern (C's FullRateProgram) is the model.

The risk: a case that passes because the one before left the program warm (its full-rate twin held, a cache filled).
The reverse-order run is the guard.

K's answer (30 Dec, 12:09): wanted. The largest single cut in the shell package: shell's test time is 730 s against
its budget of 80. K's conditions, all from section 3 or from what the cases test:
1. Reset to a fresh one's state between cases. Prove it once in the commit: the cases reversed, green both ways.
2. The cases that test a launch keep their own engine: the fault stops, a true start, an instance that cannot be
   made, a reload of sim/, a QUALITY switch (a new program). Tag them (e.g. `[launch]`) and leave them out of the kept
   rig.
3. One kept engine a process is one a shard: each shard still pays one launch. Re-time and re-count the shards after
   (K will).
4. No leak across cases: the asan job runs only the interface's entries, so run the kept rig under the asan preset
   once and say so.

Not built: it waits for the lead's word on when (code is frozen to the round's relay).

The lead's ruling (30 Dec, 12:09): a patch of its own, after v2 and (b) are filed, not before and not inside either
(it touches the Rig under every application case). When it comes, its page says first what a kept program could
hide: a state that leaks from one case into the next is what a fresh launch caught for free. So its proofs are:
- the cases reversed, green;
- every case run alone gives the same result as in its shard, once, as the patch's own proof;
- the saving measured by K on CI's own runner class, not from here.

(Stamp note, by `date -u` at 12:10:20: my messages to the lead stamped 12:08, 12:20 and 12:23 were written without
reading the clock; the lead's clock read 12:07, 12:09 and 12:09 as they arrived. The page's 12:05 stamps were read.)

## `b-quality-hold.patch`: (iv) and (vi) hold the old bake open by their own hand (31 Dec, 18:52 UTC): FILED

The lead's order of 31 Dec 14:38 and its (vi) of 16:47. It lands first in the push after the round. File
`patches/b-quality-hold.patch` (sha256 9be72439), one commit, f3f8ae69 (tree 93acfb61), over the branch at
7a06c818. Plain `git am` applies it with no `-3`. It also applies plain on 1eed1351, where neither
`QualityBakeTest.cpp` nor `app/FrameSources.cpp` has changed. Tests only: `tests/shell/app/QualityBakeTest.cpp`, +48 -7.

- **Why.** (iv)'s premise, the edit's bake still under way when the QUALITY switch ends, was a race between the mild
  six's bake and the switch's compile. IE-1 saw it missed 11 of 12 times. On this machine the count on A's commit
  missed 0 of 40 quiet and 0 of 35 beside four busy loops, where I had predicted 2 of 40. Here the compile is the
  shorter of the two. So counts on one machine can't show the miss, and the mend meets the premise by construction.
- **What it does.** Once the switch has begun, the case edits `spec.engine.compression` at once and then every half
  second until the switch ends. Each edit starts the old service's bake again, and its debounce is at least 1.5 s. So
  the bake is under way when the switch ends on any machine, and the new program has the last edit's bake to do. The
  premise stays a REQUIRE, and `REQUIRE(edits >= 1)` is added: a miss still says FAILED.
  - (iv) takes the hold.
  - (vi) takes it too (`switchToEconomyReading(preparing, true)`): the reason it checks is its own edit's, so the hold
    costs it nothing.
  - (v) can't take it: an edit would replace the simulator's reason, which is what (v) checks. Its comment now says it
    holds by margin only (the roadster's bake of a minute and more against a switch of some 6 s), and what to read if
    it ever says FAILED there.
- **Breaks.** The break is v1's rule, the mark set for every new program (`if (made_ != nullptr)` in `LateBake::tick`).
  - (iv) under it: red 3 of 3 at the rule's own check, `CHECK_FALSE(sawSimulator)`, never at the premise. Green 3 of 3
    restored.
  - (v) and (vi) under it: red at (vi)'s rule checks, "restarted: compression changed" missing and the simulator named
    ("Preparing to bake   restarted: the simulator changed"). Green 2 of 2 restored, about 62 s.
- **The tier on f3f8ae69**, every tree from empty, 16:52 to 17:37 UTC:
  - lint ok (777 sources);
  - the `dev` tree with no warning of ours, `ctest -LE nightly` passed 1122, failed 0, skipped 0 of 1122;
  - the app tree with no warning of ours, the window step passed 21, failed 0, skipped 0 of 21, its other `shell.`
    entries passed 43, failed 0, skipped 0 of 43.
- **The count on that build**, (iv) by name, 17:37 to 18:52 UTC:
  - quiet: passed 20 of 20, 35 to 45 s;
  - beside four busy loops: passed 20 of 20, 71 to 115 s.

## `b-full-rate-shards.patch`: the full-rate cards' nightly entry in two shards (31 Dec, 21:24 UTC): FILED

The lead's ruling of 20:39, on K's rule for night entries. The file is `patches/b-full-rate-shards.patch` (sha256
8158130b), one commit, 8b4db027 (tree 4067a1cb), over `b-full-rate-cards-v2`'s own commit 60811294. A plain
`git am` applies it with no `-3`. It lands straight after that file, which stays as VER-S read it.

- **What it does.** One line of `tests/shell/CMakeLists.txt`: `shell.app.fullrate.nightly`'s shard count goes from 1
  to 2 (and a comment). The night's names become `shell.app.fullrate.nightly.1` and `shell.app.fullrate.nightly.2`
  (K has them). Each has its own settings folder (`-fullrate-nightly-1`, `-2`).
- **Why.** The whole entry is 319.8 s here, alone, on 4 cores. That is past two thirds of its 600 s on the soak's
  runner (K's factor). It is six cases; I said seven once, which was my miscount.
- **K's `shell.app.cases.nightly` split** (the same change, laid by K) is 13 lines below. The hunks do not meet.
- **The tier on 8b4db027**, every tree from empty, 20:40 to 21:18 UTC:
  - lint ok (777 sources);
  - the `dev` tree with no warning of ours: passed 1126, failed 0, skipped 0 of 1126;
  - the app tree with no warning of ours: the window step passed 21, failed 0, skipped 0 of 21; its other `shell.`
    entries passed 47, failed 0, skipped 0 of 47.
- **Then each shard alone**, nothing beside it:
  - `.1` passed in 118.93 s (the DYNO card across launches, the DYNO switch kept to the bit, GARAGE across launches);
  - `.2` passed in 196.97 s (GARAGE across a switch and a reload, the first need's walk, the folded pages at ECONOMY).
