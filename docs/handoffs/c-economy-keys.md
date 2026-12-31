# The classes refile (C, 30 Dec): `patches/c-economy-keys-classes.patch`, over c-economy-keys

**VER2: GO on 37a1ee07 (14:58).** Its one LOW, for my next patch to that file: `stopBusy()` before the read-back's last wait, so a broken pool ends quickly. The race `tsan` found is filed apart: `c-prepare-lock.md`.

**THE FORM TO READ NOW (the lead's 13:14, with VER2's read taken in): `patches/c-economy-keys-classes-v2.patch`**,
the file sha256 37a1ee07a6667e959f67ffa9545f8d21dbd46ab9ef7ea58d2940276f2853dabc. BASE **2ad8e81**, two commits:
2c6acd90 (c-economy-keys, unchanged: `git range-diff` says "="), then **3bbe2b28** (the classes; by range-diff only
its message, `tests/host/EngineTest.cpp` and the new `tests/host/ThreadPriorityTest.cpp` moved). Its tier, run
alone on 3bbe2b28: passed 1090, failed 0, skipped 0 of 1090 (1497 s). Lint ok (752 sources); the build has no warnings.

VER2's read, taken in:
- **MEDIUM, the read-back did not hold the predictor's workers.** The counts are now taken after phase 3, whose
  spinners are lowered as Background::Worker too. Before, they met the workers' count by themselves. The wait for a
  worker also ends when the bake does, so a bake that ended with no worker asked is red at once.
  - Green: 13 assertions.
  - With the pool's lowering taken out (Predict.cpp:1116, the one line that lowers the workers on Windows): RED at
    EngineTest.cpp:3735 (`0 >= 1`).
  - With VER's break (the lowering recorded, not made): RED at :3735, :3736, :3737. With the coordinator's read-back
    failing, its pool is not lowered either.
- **LOW, the other-sessions case's children outlived it.** Each child now has `prctl(PR_SET_PDEATHSIG, SIGKILL)` and
  exits if its parent is already gone. Killed by `kill -9` with its 8 children up: none left. Still green, its table
  in 11.8 s.
- **LOW, nothing in the default tier held the lowering.** New `ThreadPriorityTest.cpp`, default tier, milliseconds:
  a thread lowered reads its class back and is counted as held; the asking thread is not lowered;
  `CalibrationBakeOptions{}.lowered` is true. VER's break: RED at ThreadPriorityTest.cpp:24, :25, :28.
- **Measured, the frame's wait in `FullRateProgram::of`.** `of()` joins an ended compile's thread under the
  registry's lock. That thread has freed its program and stored its end before, so the join waits for its exit alone.
  Measured on a stand-in program (400 joins each, a nice +10 thread, the joiner polling as fast as it can): worst
  0.104 ms alone, 0.020 ms beside 8 busy threads of ours. Bounded, so it is left as it is.

**Read for content only, superseded:** `patches/c-economy-keys-classes-2ad8e81.patch`, the file sha256
3ad1947ba6b6459b89572c5da1eac6712454e49afb609ae83b5e13d30711e0f0. TWO commits over the round's head **2ad8e81**, which
does not hold c-economy-keys: 2c6acd90 (c-economy-keys, unchanged) and 7497aca1 (the classes). Both apply plainly by
`git am`, and `git range-diff` shows each equal to 5f1e0cf and 8fee66b. Its build was warning-free and lint ok (751
sources). Its tier, run alone: passed 1089, failed 0, skipped 0 of 1089 (1441 s). Every line number below is the same
in this tree. The sanitizer runs below were on the 5f1e0cf form.

**The first filing, the same content over 5f1e0cf:** `patches/c-economy-keys-classes.patch`, the file sha256 6548f3140ca37839e6ec0212083241c7971615592d06caf747e46b3767c7c613 (commit 8fee66b), ONE commit over
c-economy-keys (the file 00839d19…, its commit 5f1e0cf; base 228d61c). The lead's rulings of 23:12 (24 Dec), 00:03,
09:29 and 10:59 (30 Dec). For VER to read; B's v2 goes over it. Its tier, alone: passed 1093, failed 0, skipped 0 of 1093 (1741 s; the duplicate `lowered = false` line in `slowToStart` and the lint guard were mended after it: neither changes what runs). Lint ok on the patched tree (750 sources). Sanitizers on the changed cases: asan (the preset's ASAN_OPTIONS) clean on six: the other-sessions case, the read-back, the BakeGivenUp three, the keys-and-rate case, the stale-tables case. tsan clean on five; on the read-back case ONE race, NOT this refile's: `SimHost::prepare` (SimHost.cpp:872, `rate_`) writes after `attach` while the host's own worker reads it in `service()` (SimHost.cpp:565, under `serviceMutex_`). The filed paced case and SimHostTest.cpp:282 call prepare after attach in the same way. Under the tsan preset's halt_on_error the read-back case stops there. The cure belongs in SimHost's threading contract (pause the worker across prepare, or hold `serviceMutex_` over prepare's body after its own `service()`): its own small patch and case, on the lead's window.

## What it does

- **The classes, one step below ours, not the lowest** (cited in `ThreadPriority.h`): Linux nice +10 per thread
  (setpriority on the thread id), not SCHED_IDLE; macOS QOS_CLASS_UTILITY, not BACKGROUND; Windows
  THREAD_PRIORITY_BELOW_NORMAL, not IDLE. macOS's and Windows' have never been run.
- **Read back, counted:** `lowerThisThread(Background::{Compile, Bake, Worker})` sets the class, reads it back on the
  thread, counts asked and held (`backgroundCount`).
- **The application's policy, not the bake's nature (10:59):** `CalibrationBakeOptions::lowered`, default TRUE; the
  coordinator and its full-rate compile take it (`FullRateProgram::of(sim, lowered)`; a compile already running keeps
  its first asker's class); `KnockBakeService`'s fourth argument.

## Every caller that says `lowered = false`, and why

- **The tools:** none in this tree makes a bake service (tee-dyno's bakes run on its own thread, not lowered). The
  gate's `tee-dyno --bake-calibration` (filed after this, #87) will say false: an offline tool has no audio or frame
  of ours to yield to.
- **tee-headless (app/FrameSources.cpp, LateBake, B's file):** where there is no audio device it should say false. Not
  done here: B's lines.
- **The host cases that test what a bake COMPUTES (kind a),** each marked at its options (`slowToStart`,
  BakeGivenUpTest's `options()`, or its own):

| Case | File:line of the case |
|---|---|
| the background bake: a stale table not seen current here set aside at once, … (KnockBakeService, 4th arg) | EngineTest.cpp:1373 |
| an edit keeps the stale tables playing and undone is current at once | EngineTest.cpp:1523 |
| an edit of a table's axes or meaning sets it aside, and says which field | EngineTest.cpp:1685 |
| (and every other user of `slowToStart`: the bore/stroke/redline and valves/cams staleness cases) | EngineTest.cpp:1479 |
| a loaded build plays on no table this service did not see current; a first launch as before | EngineTest.cpp:1806 |
| the wait for the edits to rest: the floor, a share of the expected bake …, the ceiling | EngineTest.cpp:1840 |
| edits a little apart start one bake; one undone during the wait starts none; … | EngineTest.cpp:1901 |
| the calibration baked in the background: the spark, the cam on that spark, the spark again; … | EngineTest.cpp:2277 |
| the calibration bake service survives an edit in every phase of a bake and bakes the next build | EngineTest.cpp:2339 |
| a prediction asked while a calibration bake runs goes first: its time within a stated factor … (at our priority, the stricter form: the yield is by the busy flag, not by class) | EngineTest.cpp:2437 |
| a diesel has no spark table to bake: the calibration reads current, and nothing is asked | EngineTest.cpp:2552 |
| the verified reuse: a table baked under another program is checked, not baked, … | EngineTest.cpp:2649 |
| the calibration bake's cache: a table baked once is taken by its key at a second launch … | EngineTest.cpp:2756 |
| the calibration bake's cache in a folder named outside the ANSI code page: written and taken (FP's) | EngineTest.cpp:2873 |
| the bake's writes are no undo step: … | EngineTest.cpp:2927 |
| the bake's keys do not hold the engine's rate: a quality change bakes nothing | EngineTest.cpp:3087 |
| a bake asked at Economy measures at the full rate: the full-rate service's tables to the bit | EngineTest.cpp:3189 |
| a bake given up while it reads the cache does not say Checking after it | BakeGivenUpTest.cpp:127 |
| a bake given up as it takes a table from the cache does not say it was kept | BakeGivenUpTest.cpp:145 |
| a bake still wanted says what it does, and what it took | BakeGivenUpTest.cpp:161 |

Their waits stay as they were (bounded, at our priority).

## The cases of the application's road (kind b): lowered as shipped, waiting by the bake's progress

**The rule:** `untilByProgress` (EngineTest.cpp:1497) is red when nothing the service shows (its state, its points
done and asked, its "Preparing") has moved for `kBakeStallSeconds`. ctest's TIMEOUT is the outer wall. **The number,
stated first: 300 s.** Its reason: the longest still span measured here is an Economy compile and the first point
together, 188.6 s (an economy-four bake at nice +10 beside 2 × nproc busy threads of ours in its session); 300 s is
that plus three fifths. Host cases now on it:

| Case | Kind | Its wait |
|---|---|---|
| an Economy player keeps its blocks beside a compile let go and a bake taking it [nightly] | b | "Preparing", then the apply, by progress (were 60 s and 900 s) |
| a quit within a compile: its process (run by the nightly case below it) | b | "Preparing" by progress (was 60 s) |
| the bake's threads read back below ours; a saturated machine's player and frame figures (reports) [nightly] | b | its 30 s measure, then the workers asked, by progress (was the 30 s alone) |
| a lowered bake finishes beside busy programs in other sessions [nightly, Linux] | c | the apply, by progress |

**Kind b cases not in my files** (they run the shipped ServiceBake, lowered; their waits are their owners' lines;
the rule and its 300 s are offered to them):
- B's: shell.app QUALITY case (`QualityBakeTest.cpp:178`, 60 s to the bake's words), AskChainTest,
  GarageLoadTest, WindowStateTest (`:111`, 30 s), BuildFilesTest's bake-write cases.
- U's: ui.build.bake.cells and .checked (`BakeTablesTests.cpp:81`, `:156`, about 60 s), ui.build.bake.pictures
  (`BakeWatch.cpp:62`, already a stall rule: 120 s unmoved, 1500 s cap), .jump.pictures (`:211`, 400 s), and
  `BuildTests.cpp:395` (600 s).

## (c): the shipped form finishes beside load in another session

Nice counts only within a session's autogroup (sched(7); autogroup on here, and on most desktops). So the case puts
2 × nproc busy processes each in a session of its own (setsid), and bakes the economy four's spark as shipped:
**its table in 8.9 s beside 8.** Broken by hand:

| Break | Result |
|---|---|
| the busy processes left in the bake's session | green, 35.6 s (the case sees the session) |
| the class SCHED_IDLE | green, 30.3 s (another session's load does not reach within ours) |
| SCHED_IDLE, with the processes in its session | RED at its progress CHECK (EngineTest.cpp:3825) after 300 s unmoved |

## The read-back and its figures

The read-back case GATES on the read-back alone. VER's break (the lowering recorded, not made: the setpriority call
taken out) is red at EngineTest.cpp:3725, :3726, :3727. It REPORTS (this run, 4 cores):

| | Late blocks | Worst |
|---|---|---|
| player alone | 0 of 938 | 3.49 ms |
| beside 8 busy threads at our priority | 0 of 938 | 5.57 ms |
| beside 8 busy threads, lowered | 0 of 938 | 6.06 ms |
| beside busy threads, a bake and a compile | 1 of 2826 | 10.94 ms |

The frame's waits, over 1800 frames: on the bake's lock worst 0.054 ms (99.9th 0.033); on the full-rate program's
worst 0.026 ms (99.9th 0.025). Bounded, so the frame still waits as it does (no try-lock).

**Measured bake time, alone:** host.sim.bakes takes 84.78 s lowered and 90.58 s not, so the lowering costs nothing
when the machine is quiet.

**K's red is not the lowering.** An Economy roadster bake beside 2 × nproc busy threads in its session goes from the
ask to "Preparing" in 0.056 s at nice +10 (0.053 s at SCHED_IDLE). K saw no "Preparing" within 60 s, so the gap is on
the app's side.


# Economy without a bake (C, 24 Dec): `patches/c-economy-keys.patch`, NOT LANDED

**Refiled 24 Dec (the commit 5f1e0cf; the file sha256 00839d19325258a6…) over the lead's whole stack** (its 42, then
the round after's six; base 228d61c): VER's reading mended by the lead's rulings of 19:38, 20:18 and 20:24 (a shared
full-rate program, FullRateProgram.h), and VER's interim of 21:54 (the compile and the bake below the audio,
ThreadPriority.h; the paced case against its own control; the hand-in's race closed), with FP's lint finding (a friend
named in full) and the lent QUALITY case (B's two lines). Lent lines besides: app/Main.cpp's two finishAll calls and
tests/shell/support/SharedSim.h's one (B's GO on both). Earlier: 40fb587d (commit b96a64b), df780aca (065c92d7).

The lead's ruling of 09:13 and form of 09:28, on N3's measures (`n3-economy.md`): a table is a function of the build,
not of the quality it is played at.

**For the owner:** choosing Economy no longer bakes anything. EVERY bake after an edit while on Economy (not only the
first) starts 5 to 9 s later than on Full, while the bake prepares the engine's full-rate program, and the application
keeps some 80 MB more from its first bake on. Both were measured on this container only, not on a slower machine.

*Corrected 31 Dec (C, the lead's 12:49), measured: one Economy service, two edits one after the other on the economy four,
4 cores, VmRSS. The full-rate program is NOT held between bakes: the service lets it go when idle (`Bake.cpp`: "idle: the
full-rate program a bake measured on is let go"), so each bake after an idle compiles it again: one compile each, its
"preparing" ending 8.9 s into both bakes (tables at 79.6 and 78.9 s). The memory does not come back when it is let go:
133 MB before the first bake, 213 at its end and 213 idle after it (2 s and 10 s), 215 at the second bake's peak, 187
when the whole service went: the allocator keeps the pages, so "freed when idle" is true of the program and not seen in
the process. B read 289 MB against 225 in the application. The words "65 MB more while that bake runs" said a cost that
ends with the bake; it does not. Ruled for the threads file (the first after the round): the program kept a while after
a bake (some two minutes), so that a person who edits again does not wait for the compile again.*

## What it does

- **Keys.** `Sim::bakeHash`: the program's hash (sources, entry, module, defines) with only the engine's rate's define
  (`TEE_ENGINE_RATE_<rate>`) left out. The bake keys hold it. With no rate define it is `sourceHash`, so no shipped key
  moves and no bake window is needed. Any other define still moves the keys (a case).
- **A bake at Economy measures at Full.** The service compiles the same program without the rate's define when a job
  starts (`BakeStatus::preparing` meanwhile), bakes on one worker, and frees the program when idle. If it does not
  compile, the bake fails with its words and never bakes at 48 kHz instead. The tables are equal to the bit to a Full
  service's (a nightly case).

## Measured (this container; the 48 kHz player paced as an audio device, 512 frames, 10.67 ms a block)

| Player | Cores | Bake | Late blocks | Worst block | Preparing |
|---|---|---|---|---|---|
| V12, 0.3 throttle, 8,224 rpm, 120 s | 1 | none | 0 | 2.86 ms | - |
| the same | 1 | its bake | 0 | 2.98 ms | 8.0 s |
| the same | 2 | its bake | 0 | 3.09 ms | 6.4 s |
| economy four at idle, 120 s | 1 | its first bake (ready at 54 s) | 0 | 6.28 ms | 6.9 s |

Memory: one compiled program is about 84 MB; the bake beside an Economy player took the process from 133 to 198 MB at
peak. Not measured: a machine on which the player's own block nears its period (here it is 18 % of it).

## Words

`preparing`: "Preparing to bake" (U1's line, after this lands; FP owns the status line's forms). The QUALITY reason:
B's patch takes it out; a service made for a new program says "restarted: the simulator changed".

## Proof of this refile

- Whole default tier on that stack, alone: **passed 1093, failed 0, skipped 0 of 1093** (2687 s). Five pass on a
  required regular expression in their output, not an exit code (combo.fast-tags, listen.sim-tags,
  shell.headless.short, shell.headless.says, shell.workspace.all), none skipped. No Catch case skipped inside an entry.
- The bake at SCHED_IDLE beside the tier's parallel cases: host.sim.bakes 213 s against 186 s on the refile before
  (host.sim.cases, which bakes nothing, 235 against 217: part of it the container's own).
- scripts/lint.sh on the patched tree: ok.
- The lent QUALITY case's break (the keys holding the rate): QualityBakeTest.cpp:160-164 red on both switches.
- tsan (the default keys case, the nightly Economy case, the quit case): 9250 assertions, no report; asan: 9695, no
  report. The paced player is not run under them (its timing does not hold at a sanitizer's speed).

## The refile of VER's reading (the lead's rulings of 19:38, 20:18 and 20:24)

**For the owner:** switching QUALITY no longer freezes the window. Before, a switch, or a quit, while Economy prepared
a bake waited for the full-rate compile: VER measured 9.05, 7.89 and 6.92 s. Now the service lets go at once (under
0.1 s), and the compile carries on alone and is reused. A quit within a compile closes the window and the sound at once;
the process itself ends when the compile does (10.5 s here).

- **One full-rate program per program** (`host/include/tee/FullRateProgram.h`, new). The key is the program less its
  rate, so a Full program and its Economy twin are one object (B's next readers, the DYNO card and GARAGE, hold the Full
  one and a switch to Economy compiles nothing; `program()` is the same `shared_ptr` for both). At most one compile is
  in flight per program, on its own thread, which reads copies of the directory and options only; a compile let go is
  taken by the next asker.
- **Worst case:** one compile on one core and one full-rate program (about 84 MB) per program. Toggling QUALITY never
  changes the program. Only an edit of `sim/` itself during a compile makes another, each saved version its own key.
- **The macOS rule:** the registry is never destroyed and owns no program: weak references, and while a compile runs
  the object it will fill. The compile's thread hands its program in under the lock, or frees it itself when no one
  holds the object.
- **The process's end:** `FullRateProgram::finishAll()` joins the compiles still running. `app/Main.cpp` calls it
  before `main`'s two returns, after the window and the device are closed (two lines lent, B's file). The host tests'
  listener and `tests/shell/support/SharedSim.h`'s (lent) call it at the run's end. The registry also registers it with
  `atexit` at its first ask, as a net for an exit that passes neither. That net relies on the order of `atexit` against
  the statics' destructors (FMinus's and LLVM's, made before the first ask), and it has **never been run on macOS or
  Windows**. With the explicit call in `main`, the net is only for abnormal ends. The quit case is Linux's (it runs the
  test program again through `/proc/self/exe`).

| Case | Tier | Result | Break: red at |
|---|---|---|---|
| A Full program and its Economy twin: one object, no compile | default | green | Full programs unregistered: EngineTest.cpp:3087-3090 |
| An Economy service dropped while it prepares | default | under 0.1 s | on df780aca 11.26 s; the wait ignoring cancel_: 10.13 s, :3120-3121 |
| Ten QUALITY toggles with an edit between, each let go mid-compile | nightly | one compile, each under 0.1 s | compiles never shared: 10, :3222 |
| A full-rate program that cannot be made (compiled from memory) | nightly | Failed, its words, no table written | the 48 kHz program in its place: :3186-3187 |
| A 48 kHz player paced as a device, beside a let-go compile and a second bake | nightly | 9489 blocks, worst 8.33 ms of 10.67, none late, one compile | (none) |
| A quit within a compile (Linux) | nightly | the process ends 10.5 s after its case, exit 0 | (none) |

Not held by a case: the full-rate program freed when idle (VER's 4b; each bake after an idle compiles it again, and the
pages are not given back: the correction above), and the one-worker rule at Economy (4c, held
only by the nightly case's three points being the full-rate service's to the bit).

## VER's interim (the lead's 21:54)

- **The audio first.** The compile's thread, the bake's coordinator and the predictor's workers it starts ran as the
  player's equals: nothing in the host lowered a thread. Now they run at the platform's lowest class
  (`host/include/tee/ThreadPriority.h`): Linux `SCHED_IDLE` (no privilege; granted here and passed to the threads it
  starts), macOS `QOS_CLASS_BACKGROUND`, Windows `THREAD_PRIORITY_IDLE` (not passed on: the predictor's pool lowers its
  own). macOS's and Windows' are not run here.
- **The paced case, against its own control.** The same player alone for 20 s, then beside the let-go compile and the
  second bake. The margin, stated first: beside may come late at most 2 blocks more than alone's rate over as many
  blocks, and its 99.9th-centile block within 2 ms of alone's. Three runs here, green:

| Run | Alone: blocks, late, worst, 99.9th | Beside: blocks, late, worst, 99.9th |
|---|---|---|
| 1 | 1875, 0, 8.34 ms, 6.35 ms | 10416, 0, 9.91 ms, 8.11 ms |
| 2 | 1875, 1, 11.27 ms, 8.77 ms | 9120, 1, 12.49 ms, 6.22 ms |
| 3 | 1875, 0, 10.63 ms, 7.96 ms | 9733, 0, 8.56 ms, 7.12 ms |

  The player alone came late once on this container: a late block here is not the bake's by itself, which is why the
  case judges beside against alone. **The audio's safety beside a compile is measured against a control, on Linux.**
- **The hand-in's race, closed.** The compile's thread finishes its object whatever holds it, so every object made for
  a compile is finished, once, by its own thread; an `of()` between the hand-in and the finish waits microseconds,
  never for good. Closed by construction; no case provokes it.

