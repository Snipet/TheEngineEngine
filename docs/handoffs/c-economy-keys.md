# PAUSED, 25 Dec (00:1x UTC, the owner's pause via the lead)

**Filed:** `patches/c-economy-keys.patch`: the file sha256 00839d19325258a646261e931540dfd5bf406241f21c09465aef19f171dda588
(commit 5f1e0cf), base 228d61c (the lead's 42 + the round after's six). Taken by the lead (23:12) and by VER (GO with
one MEDIUM, 00:03). Its tier: passed 1093, failed 0, skipped 0 of 1093; tsan 9250 / asan 9695 clean.

**Half done, NOT FILED:** `patches/c-economy-keys-classes.NOT-FILED.patch` (sha256 36e8c4ae82b707b0…), a diff over
5f1e0cf, the small refile owed (the lead's 23:12 and 00:03):
- the classes narrowed, from the platforms' own pages (cited in `ThreadPriority.h`): Linux nice +10 (not SCHED_IDLE),
  macOS QOS_CLASS_UTILITY (not BACKGROUND), Windows THREAD_PRIORITY_BELOW_NORMAL (not IDLE); checked here: per-thread
  nice +10 is granted unprivileged and passed to the threads it starts;
- the class read back by each lowered thread, counted by part (`backgroundCount`: compile, bake, worker);
- a new nightly case: GATES on the read-back (every one asked is held), REPORTS the player alone / beside 2 x nproc
  busy threads at our priority / beside them lowered, and the frame's worst wait on the bake's status and on
  FullRateProgram while a bake and a compile run on a saturated machine.
NOT built or run yet: that case, its break (VER's: the lowering recorded, not made), the bake's time alone lowered
against not, the page's macOS/Windows "what to measure". Measured on the nice +10 build before the pause (the
paced case, three runs, green by its rule): alone 0/0/0 late (worst 5.84/5.30/9.72 ms), beside 1/0/1 late of
8698/8035/8290 (worst 20.42/9.28/11.79 ms; 99.9th 5.86/4.89/4.92 ms).

**Next:** build that diff; run the new case, then with VER's break (red expected at its read-back CHECKs); time
host.sim.bakes alone lowered and not; the frame's locks: if the measured wait on `status()` is not small, make the
frame's side not wait (a try-lock keeping the last snapshot); the page's per-platform measures; lint on the patched
tree; refile; then the gate.

**FOR THE LEAD:** (1) nice +10 on Linux: the step size is mine (sched(7): a factor of 1.25 a step, about 9:1 at +10);
rule another if wanted. (2) Windows BELOW_NORMAL also yields to other programs' normal threads (the docs' strict
priority); the fetched pages say nothing of the system lifting a starved thread, so I claim nothing of it.

# Economy without a bake (C, 24 Dec): `patches/c-economy-keys.patch`, NOT LANDED

**Refiled 24 Dec (the commit 5f1e0cf; the file sha256 00839d19325258a6…) over the lead's whole stack** (its 42, then
the round after's six; base 228d61c): VER's reading mended by the lead's rulings of 19:38, 20:18 and 20:24 (a shared
full-rate program, FullRateProgram.h), and VER's interim of 21:54 (the compile and the bake below the audio,
ThreadPriority.h; the paced case against its own control; the hand-in's race closed), with FP's lint finding (a friend
named in full) and the lent QUALITY case (B's two lines). Lent lines besides: app/Main.cpp's two finishAll calls and
tests/shell/support/SharedSim.h's one (B's GO on both). Earlier: 40fb587d (commit b96a64b), df780aca (065c92d7).

The lead's ruling of 09:13 and form of 09:28, on N3's measures (`n3-economy.md`): a table is a function of the build,
not of the quality it is played at.

**For the owner:** choosing Economy no longer bakes anything. The first bake after an edit while on Economy starts 5 to
8 s later than on Full, while the bake prepares the engine's full-rate program, and the application takes about 65 MB
more while that bake runs. Both were measured on this container only, not on a slower machine.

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

Not held by a case: the full-rate program freed when idle (VER's 4b), and the one-worker rule at Economy (4c, held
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

