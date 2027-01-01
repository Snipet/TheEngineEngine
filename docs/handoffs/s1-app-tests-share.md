# The application's tests: one compiled simulator a process (S1 for B, 1 Jan 2027)

A page, no patch. Read and measured on the window's tree 5f447ae6 (with `s1-one-player` on top, which touches nothing here), four entries at once, on my machine.

**In short.** Yes, they may share. `tee-shell-app-tests` by day compiles `sim/` 85 times; with one program kept a process, 49, and **502 CPU-s of compiling become 287**. All 36 entries are green both ways, and each makes the same number of assertions. The tool is there already (`test::sharedSim`, `tests/shell/support/SharedSim.h`); what is missing is a way to give it to `app::loadEngine`.

## Why they do not share today

`test::sharedAdapter` takes a program already compiled (`SimAdapter::Options::sim`). The application's rigs do not use it: they call `app::loadEngine(options, 48000.0)`, which fills `SimAdapter::Options` from `app::Options` (`app/Engine.cpp`, `so.directory` and on), and `app::Options` has no field for a program. So each rig compiles. Only `DynoFailTest` uses `sharedAdapter` there.

**The smallest change (judgement):** one field in `app::Options`, a `std::shared_ptr<tee::Sim>` no command line sets, copied to `so.sim`; the rigs set it from `test::sharedSim(errors)`. `SharedSimListener`, registered in this program already, lets the program go before `main` returns (the macOS rule). Each case keeps its own adapter, host, document and panel: only the machine code is shared, and `Sim` is read-only once made but for its claim, which is for programs with the checks.

## Who must have its own, and who has it by habit

| cases | own compile | why |
|---|---|---|
| `GarageLoadTest`, `GarageCurveTest`, `KeysTypingTest`, `BakeUndoTest`, `WindowStateTest`, `AskChainTest`, `EngineChatTest`, `BakeLoweredTest`, the first program of `FullRateCurveTest` and `QualityBakeTest` | **habit** | the shipped `sim/` at the default options, waited for before the panel is made |
| `FaultStopTest`, the case "no instance to run" | must | compiled with the checks: such a program has one host |
| `FaultStopTest`, the rest | habit in part | an edited `sim/`, but the same edit in each, in a folder named after the case. One edited program a process would do: by day three, three and one lie in three processes, so 4 compiles more, some 28 CPU-s (not tried) |
| `AssistantWakeTest`, the three with `adopted` false | must | they read an engine compiled and not yet adopted; a program given is adopted at once |
| `AssistantWakeTest`, the three with `adopted` true | habit, as I read it | `background` is set, but the compile is waited for and adopted before the panel (not tried) |
| `QualityBakeTest`, `FullRateCurveTest`: a changed `sim/` | must | the change is what they test |
| the same: a change of QUALITY | must, as it stands | `SimHost::setQuality` compiles for itself (3 by day, 18 CPU-s; at night 18, 108 CPU-s). To share those is a change in `host/`: I do not propose it |

None needs its own for a device opened or a folder of its own: those are the entry's environment.

## Measured

The trial was scratch, taken out again: `loadEngine` kept one program where neither the checks nor `background` were asked and the directory was the tree's `sim/`. Predicted before it: 35 to 45 compiles fewer, 250 to 320 CPU-s, nothing red. The compiles came as said (36); the seconds were fewer than I said (215).

| | compiles | their CPU-s | entries' time, summed | wall, four at once | result |
|---|---|---|---|---|---|
| day, as it is | 85 | 502 | 818 s | 206 s | 36 of 36 |
| day, shared | 49 | 287 | 598 s | 153 s | 36 of 36 |
| night, as it is | 59 | 366 | 714 s | 194 s | 5 of 5 |
| night, shared | 41 | 248 | 602 s | 168 s | 5 of 5 |

One run each. `shell.app.cases.nightly.2` made 2491 assertions shared for 2492 as it is; I did not look for which.

The entries that gain most, in seconds:

| entry | as it is | shared |
|---|---|---|
| `shell.app.commands` | 43 | 9 |
| `shell.app.garage.1` / `.2` / `.3` | 36 / 42 / 24 | 8 / 16 / 14 |
| `shell.app.pilot.1` / `.2` / `.3` / `.4` | 32 / 29 / 22 / 22 | 11 / 13 / 10 / 11 |
| `shell.app.cases.2` / `.3` | 23 / 21 | 10 / 8 |
| `shell.app.assistant.4` | 18 | 9 |
| `shell.app.fullrate.2` / `.3` / `.4` | 19 / 16 / 15 | 12 / 9 / 9 |

The bake's, the undo's, the settled's and `cases.5` to `.8` gain nothing: one rig a process already, or the faults' own programs.

## Two things behind it

- **Fewer shards, after the sharing.** Every shard still compiles once, some 7 s. GARAGE's three then sum to 39 s and the pilot's four to 44 s: as one entry each they would be under the 90 s a CI runner is allowed, and save 5 compiles more. K's to weigh.
- **`tee-shell-frame-tests` shares already, and gains nothing by it:** ctest runs each of its nine day cases in a process of its own (`catch_discover_tests`), so each compiles. As one entry, as `shell.sim.cases` is, 10 compiles become 2 (the second is the library case's own, which needs another program): some 55 CPU-s, by count, not tried. Two of the nine are tagged `[sharedsim]`, but no entry of this program collects the tag.

## What this does not say

Not run on Windows, macOS or under asan, nor in a shuffled order inside a shard. I did not break the sharing with a case made to fail: a file should show that a case which leaves its engine at ECONOMY, or stopped, does not reach the next.
