# b-shared-sim: the app program's rigs play one compiled simulator, and nothing a case leaves reaches the next

Card B's. For VER-E. It goes beside `s1-one-player-v2` in the push after the window (the lead's word).

## FILED (1 Jan, 09:12 UTC by `date -u` 09:12:11): `patches/b-shared-sim.patch`, for VER-E

The file is `patches/b-shared-sim.patch` (sha256 fc9c0998), one commit, 256a0b6c (tree a1c2d49e), over the window's
32 (0e841ee6 with them: tree 9870ef29). A plain `git am` over 9870ef29 gives tree a1c2d49e (checked in a fresh
worktree: no file needs -3). 16 files, 195 lines added, none taken away: `app/Options.h` and `app/Engine.cpp` (the
field and its one line), `tests/shell/support/SharedSim.h`, eleven case files, the new `SharedSimTest.cpp`, and its
line in `tests/shell/CMakeLists.txt` (placed after `AskChainTest.cpp`, away from the line GARAGE v4 changes).

## What it is

- **`app::Options::program`** (`app/Options.h`): `std::shared_ptr<tee::Sim>`, **an application field set by tests
  alone**. It is a program of `sim` compiled already (`Sim::compile` with the default options: optimisation 2, no
  checks, no defines, the adapter's own), played in place of a compile of the engine's own
  (`SimAdapter::Options::sim`, which was there already). `app/Engine.cpp` passes it on, one line beside `so.warm`.
  **It defaults to empty, and the application always leaves it empty: the engine compiles its own, as it did.** No
  option, flag, setting or file sets it.
- **The rigs.** Thirteen rigs in eleven case files of `tee-shell-app-tests` take `test::sharedSim()` (a no-argument
  form added to `tests/shell/support/SharedSim.h`, the executable's one compile, let go by its listener before main
  returns): AskChain, AssistantWake's window case, BakeLowered, BakeUndo, EngineChat, FullRateCurve (both rigs),
  GarageCurve (both), GarageLoad, KeysTyping, QualityBake, and WindowState when its engine is the simulator.
- **Kept with their own compile:** FaultStopTest (its holds and checks), and AssistantWake's background rig
  (`Minimised`): a given program is ready at once, so `background` does not apply to it. A program compiled with
  checks cannot be shared (`Sim::claim`, one instance at a time); no shared rig asks for checks. QUALITY's and the
  full rate's own compiles are theirs, as before.
- **A new case, `SharedSimTest.cpp`** (`[shared-sim]`, in `shell.app.cases`): an engine over the shared program, after
  another that edited its build (displacement ×1.2), was started, revved with the pedal down and left with its key at
  start, has every parameter, and its sound to the sample (ten blocks before any controls are given, then a start and
  the pedal at 0.4: 100 blocks of 800), as an engine of its own compile. Its premises are REQUIREs: both engines play
  the shared program (`host().sim()` the same pointer), the third does not.

## THE PROOF THAT SHARING LEAKS NOTHING (MEASURED)

Old is tree 9870ef29 (the window's 32), new is the card over it; each built from the same `release` app preset. Every
run with fresh settings, user and cache folders, as ctest's entries run them; the 92 day cases (`~[nightly]`).

**Verdicts and figures.**
- Whole, in declared order, and in Catch2's random order with seeds 11, 2027 and 90210: old and new, 92 of 92 passed
  in all eight runs, 0 failed, 0 skipped.
- Each case alone, old and new: 92 of 92 passed each way.
- Per case (from the alone runs, where a file's count is one case's): 54 cases have exactly one assertion more in new
  (the rig's `REQUIRE(options.program != nullptr)`), 38 the same; no case moved otherwise. Totals alone: old 3660,
  new 3714.
- Whole-run totals move by order in both, by the hold cases' per-edit REQUIREs (as found for S1's 2491 against 2492):
  old 3663, 3662, 3662, 3661; new 3714, 3716, 3716, 3715.
- The time of the 92 whole: old 843 s, new 341 s (the sum of the cases' own durations; the seeds' runs alike).

**A case that leaves the controls and the settings set, and the next starting fresh:** `SharedSimTest.cpp`, above:
21 assertions, green. **Its breaks, each red:**
- BREAK 1, the parameters carried: `SimAdapter`'s destructor keeps its values and `create` over a given program sets
  them: red at `differ == 0` ("engine.displacement: 0.006912 after the engine before, 0.00576 of its own compile") and
  at the sound (`memcmp`).
- BREAK 2, the controls carried: the last frame given kept and set at `create` over a given program: red at the sound.
  (It stayed green at first: the case set its controls before its first block, which hid any carried frame, and the
  first engine's last frame was key on, pedal down, on a stopped engine, which sounds as no controls. The case now plays
  ten blocks with no controls given and leaves the first engine with its key at start.)

**Three app breaks, red old and new, at the same check:**
- B1: `offlinePanelOptions` no longer sets `noAudio`: `BakeLoweredTest.cpp`, `CHECK(offline.noAudio)`.
- B2: Save as over another open build says it saved the open one (the `Saved::other` branch skipped): WindowState's
  "app: Save as writes the build it was asked for, whatever is open when the name is given",
  `CHECK(settings.lastBuild == files::utf8(dir / "earlier.json"))`.
- B3: GARAGE's curve options not warm: `GarageCurveTest.cpp`, 2 of 7 red, `CHECK(made->warm == dyno.warm)`.

**The shipped road unchanged (MEASURED, old against new builds):**
- `tee-headless --engine sim --script tests/shell/scripts/sim-start-rev-stop.txt --wav`: the WAV the same to the
  byte (sha256 e9713564…, 5,376,058 bytes); 6 of 6 checks, peak 0.85065, rms 0.11070 both.
- The window program, `TheEngineEngine --engine sim --seconds 5 --wav`: the same to the byte (sha256 5afc9fcf…,
  1,920,058 bytes).
- The script's two pictures: the same below the top strip (y 50 to 800, no pixel differs). The top strip holds the live
  machine load, its "heavy for this machine" words and the bake's progress line, and it differs between two runs of
  the old build itself. (The pictures are made in the scratchpad and not committed.)

## The tier on 256a0b6c, every tree from empty, 08:17 to 09:11 UTC

- lint ok (804 sources);
- the `dev` tree with no warning of ours: passed 1171, failed 0, skipped 0 of 1171;
- the app tree with no warning of ours: the window step passed 22, failed 0, skipped 0 of 22; its other `shell.`
  entries passed 47, failed 0, skipped 0 of 47 (the new case ran in `shell.app.cases.1`, green in 10.2 s);
- all together: passed 1240, failed 0, skipped 0 of 1240.
- The app tree's `shell.` entries took 260.0 s against 335.0 s in GARAGE v4's tier on 5708c880 (the same machine,
  -j4; a reading, not a measurement of the card alone).
