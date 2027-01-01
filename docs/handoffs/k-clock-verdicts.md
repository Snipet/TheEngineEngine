# The tests that read a wall clock: WAIT or VERDICT (K, 1 Jan 2027)

Asked by the lead (10:50): the 36 test files that read a wall clock, each read marked WAIT or VERDICT, so that the next
red by a runner's speed is found by reading and not by a run.

- **WAIT**: a deadline that only ends a loop, or a generous hang guard. A slow runner meets it only when something
  really hangs.
- **VERDICT**: a check whose pass hangs on elapsed time, on a cost in time, or on how many things came late. A slow
  runner, a loaded one, or a fast one can turn it red with nothing wrong in the product.

Read on 6fd0c711 (the mend's tree: a2c92d63, the sim window, plus four files). Each check is quoted from the tree,
not from memory. I wrote no code. The owners mend theirs as FP mended `tests/ui/build/GearsTests.cpp` (the lateness
or the time made the test's to give), each on the lead's word.

## How it was read, and what it does not see

- The files were found by `grep -rlE 'steady_clock|high_resolution_clock|system_clock' tests`: 36 files, 209 lines.
- For every `now()` I read the checks in the 25 lines after it, and then each candidate in its own context.
- NOT SEEN by this method: a verdict that counts late events without reading a clock itself. This morning's gears
  case was one (`GearsTests.cpp:509`, `followed >= 2`: its clock is a sleep loop, with no `now()` in the file). Such
  cases need a second reading, by pattern (a count of things that "came late", or a `continue` when an answer was
  already in).
- The owner column names the area. This clone's history is shallow, so `git blame` stops at its first commit for
  most lines. Where a later commit or a page names the owner, I say so; the lead names the rest.

## VERDICTs, the likeliest first

| # | file:line | case (entry, day or night) | the check | what a runner does to it | owner (area) |
|---|---|---|---|---|---|
| 1 | `tests/host/EngineTest.cpp:3546` | "a bake asked at Economy measures at the full rate: ..." `[bake][nightly]`: **NIGHT, Linux soak** | ten times over: an Economy service dropped while it prepares returns in `< 0.1` s | **SLOW: red.** It is the same form as the check that went red on macOS on 31 Dec at 0.114 s. C mended that one at `:3443` (0e841ee6: "judged by its compile still running, not by a tenth of a second"), and this sibling still holds 0.1 s, ten times in a row. It runs in the night, on the Linux soak runner only, and will meet its first slow runner there. | the bake (3961b1faf, 24 Dec); C mended its twin |
| 2 | `tests/host/EngineTest.cpp:2766` | "a prediction asked while a calibration bake runs goes first: its time within a stated factor of its time alone" `[bake][predict]`: **day** | `during <= 2.5 * alone + 1.0` | LOADED: red. It is a ratio of two wall times taken one after the other; a neighbour's load between them moves it. | the bake and predictor |
| 3 | `tests/host/SimHostTest.cpp:571` | "nothing on the audio thread allocates, and the host's own work in a block is small" `[timing]`: **day, host.timing** (alone by its CMake comment) | `t.host.hostMicrosMean < 20.0` (µs a block) | SLOW: red. It is a budget in CPU time, run alone, which is right for it. A runner slow enough, or one under asan or tsan, breaks it. The tsan preset already leaves host.timing out. | the host ("card C's budget") |
| 4 | `tests/sim/valvetrain/ValvetrainLabTest.cpp:1058` | "cost: what the lab adds to a sample of a V8, against the reference's areas": **day, valvetrain.cost**, four abreast | `lab8 - ref8 < 170.0` ns ("a loose bound, the machine shared") | SLOW or LOADED: red. It is a difference of two best-of timings. A noisy neighbour on one side of it moves it. | valvetrain |
| 5 | `tests/sim/boost/SafetyTest.cpp:200` | "boost: what the machine costs a sample": **day, boost.rig.charger-map**, four abreast | `best[3] - best[0] < 2000.0` ns (least of five) | SLOW or LOADED: red, but least of five and a wide bound. | boost |
| 6 | `tests/shell/app/WindowPostTest.cpp:155` | "the wake over App: a worker's post reaches a resting window at once": **day, shell.window.post** (the Linux window step, serial) | the median post latency `< 20.0` ms (the idle cadence would give some 42) | LOADED: red. It is a latency median on a shared runner, with a margin of about two. | shell app |
| 7 | `tests/host/EngineTest.cpp:2184` | "edits a little apart start one bake; ...; the service may go while it waits" `[bake]`: **day** | the service reset while it waits returns in `< 2.0` s | SLOW: red only if a join takes seconds. | the bake |
| 8 | `tests/shell/app/AskChainTest.cpp:366-367` | "app: the assistant's load that nobody answers ends in words, ..." `[nightly]`: **NIGHT** | `took > 30.0` and `took < 60.0` (the product's 30 s ask) | SLOW: red if the ticks after the 30 s take another 30. FAST: cannot be early, since the product waits 30 s. | assistant (shell) |
| 9 | `tests/assistant/ToolsTest.cpp:747` | "assistant: a load's two jobs are given two jobs' waits and one gesture's at most": **day** | each tool call ends `< c.within + slack` | SLOW: red if a tool call runs past its own bound plus slack. It is a product bound, so this is close to its point, but it is still wall time. | assistant |
| 10 | `tests/assistant/ToolsTest.cpp:1520-1523` | "assistant: a prediction that runs past its bound is stopped, and says so (the 50 s, on no runner's speed)": **day** | with the bound set to 0.05 s: REQUIRE an error, and `took < 30.0` | FAST: red only if a whole curve took under 0.05 s ("far under any curve's seconds, on any runner"). SLOW: red past 30 s. Both margins are wide. | assistant |
| 11 | `tests/assistant/InboxTest.cpp:37`, `tests/assistant/McpTest.cpp:609`, `tests/assistant/TransportTest.cpp:256` | a full inbox refuses at once; shutting down cancels a waiting call at once; a cancel stops the transport at once: **day** | each `< 5` s, against a 10 s wait it must not sit out | SLOW: red only at five seconds. They are written wide on purpose ("a wide bound for a loaded runner"). | assistant |
| 12 | `tests/sim/combo/ReferenceCacheTest.cpp:137, 181` | "the reference lock: a killed holder's is cleared at once, ...": **day** | `< 1s` twice. (Lines 156 and 168, `>= 60ms` and `>= 20ms`, are lower bounds kept by its own sleeps, so they are safe either way.) | SLOW: red at one second. | combo |
| 13 | `tests/host/EngineTest.cpp:3443` | "the bake's keys do not hold the engine's rate: ..." `[bake]`: **day** | `seconds < 1.0`, a backstop beside C's real check (the compile still running) | SLOW: red only at a second. This is C's mended form. | the bake (C) |
| 14 | `tests/sim/core/EngineTest.cpp:296` | "X-007: a diverging model never hangs the call ...": **day** | 6 s played in `< 30.0` s of wall time | SLOW: red only at a fifth of real time. | core |
| 15 | `tests/host/EngineTest.cpp:4105` | "a quit within a compile: the process ends once the compile does" `[nightly]`: **NIGHT** | lingered `< 60.0` s | SLOW: red only if a compile takes a minute. | the bake |
| (m) | `tests/ui/build/GearsTests.cpp:509` | build.gears.redrawn | `followed >= 2` late answers | FAST: red. It went red on Windows this morning (run 53117266904). **Mended** by FP's `fp-gears-redrawn-sure` (0a568b8c, at the head of (B)), with VER-E reading. | FP |

**Files (B) touches.** Of these files, only `GearsTests.cpp` is named on (B)'s page (`docs/handoffs/p-next-sim-window.md`),
and its mend is already (B)'s head. I could not read (B)'s fourteen files by path: tree e215639d is not in this clone.
P confirms whether any of the files above is among them. If one is, its mend is a line, and it can ride in (B).

**The one to mend first: #1**, `tests/host/EngineTest.cpp:3546`.
- It is the same check that went red on 31 Dec, in a case that the 0e841ee6 mend did not reach.
- It runs ten times in a row.
- It runs in the night, where nobody sees it until a long run is red.
- Its form is already written, by C's `:3443`: the service dropped while it prepares is judged by its compile still
  running, with a backstop of a second.

## WAITs: a deadline that ends a loop, no verdict on time

Each of these waits for a state, with a generous deadline. A slow runner meets the deadline only on a real hang, and
then the state check after it is what turns it red.

| file | the waits, in the file's words |
|---|---|
| `tests/shell/app/AskChainTest.cpp` | a 120 s guard on a hang (`kGuard`); `wait_for(0)` polls |
| `tests/shell/app/AssistantWakeTest.cpp` | up to 50 rounds until the two asks come inside `kAgainMs - 5` (a round is let go when the thread was held up); the timer within 5000 ms "bounded generously: a loaded runner is late, X-067"; `ms >= 50` is a lower bound that a timer keeps by itself |
| `tests/shell/app/BakeLoweredTest.cpp`, `tests/shell/app/QualityBakeTest.cpp`, `tests/shell/app/BakeProgress.h` | waits by the bake's progress: 300 s of no progress (`kBakeStallSeconds`, C's number), not 300 s in all |
| `tests/shell/app/EngineChatTest.cpp`, `tests/shell/app/WindowStateTest.cpp` | `wait_for(0)` polls inside tick loops |
| `tests/shell/app/FullRateCurveTest.cpp`, `tests/shell/app/GarageCurveTest.cpp` | waits with a `most` deadline and a 300 s stall by progress; the COST lines only print |
| `tests/ui/build/DynoUnsteadyTests.cpp:96` | "no refined curve in two minutes" (120 s) |
| `tests/ui/build/DynoLimiterTests.cpp` | the dyno's run within 240 s |
| `tests/ui/build/BakeWatch.cpp`, `tests/ui/BuildTests.cpp` | a bake within 400 s and 600 s; "baked here in N s" only prints |
| `tests/host/PredictTest.cpp`, `tests/host/ReplayReloadTest.cpp`, `tests/host/DynoTest.cpp` | 30 s and 60 s deadlines; the predicted curve's wall time only prints (WARN) |
| `tests/host/EngineTest.cpp` (apart from rows 1, 2, 7, 13 and 15) | 60 s and 300 s waits for a state (`until`, `untilByProgress`, `waitFor`); `waitSeconds` 1.5 and 15 are the product's floor and ceiling picked by the test's own stand-in, not by the machine |
| `tests/assistant/ChatTest.cpp`, `tests/assistant/McpTest.cpp` (apart from :609) | polls with deadlines |
| `tests/sim/core/CostTest.cpp`, `tests/sim/combustion/KnockTest.cpp`, `tests/sim/twostroke/FeatureTest.cpp`, `tests/sim/exhaust/ExhaustTest.cpp`, `tests/sim/vehicle/SoakTest.cpp`, `tests/sim/twostroke/Bench.h`, `tests/sim/core/Engine.h`, `tests/ui/pilot/Pilot.cpp` | timings printed only (cost lines, a bench's busy seconds); no check on them (FeatureTest's `ns > 0` cannot fail by speed) |

## What this asks of whom

- **#1**: the bake's owner (C mended the twin), on the lead's word. It is a test change of a few lines after `:3443`'s
  form.
- **#2 to #6**: each owner judges whether its bound is the product's or the machine's.
  - A cost in CPU time, run alone (#3), is what the `[timing]` entry is for.
  - A ratio or a latency taken beside four parallel tests (#2, #4, #5, #6) is not.
- **#7 to #15**: wide by design. I would leave them, and name them here only so that a red at one of them is known at
  once for what it is.
- **The second reading** (counts of late things, with no clock in the file) is not done yet. It goes on my card after
  (B), unless the lead wants it first.
