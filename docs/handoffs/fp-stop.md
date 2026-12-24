# What a person is told when the engine stops (FP, 24 Dec)

Two parts. The first is today's own fault, and lands without anyone. The second goes over C's restart policy (`c-restart-policy.md`) once that is filed.

## 1. FILED: `patches/fp-status.patch`, sha256 `d8ac50c8ce08a38b5d7027458cc3081236ced866053743252a7fbc9f72b74168`

**The fault, SHOWN BY A RUN** (MEASURED, Linux, the real window; `sim/` with one line added, a sample past the host's guard while the pedal is on the floor). The guard restarted the engine 7 times while the pedal was down. Eight seconds after the last, with the engine running at 691 rpm, the status line said:

    error: the program was stopped

It would have said so until the application was closed, in place of the file, health and load words. **Why:** the host keeps the words of a restart (`stopReason`), the application took them for a stop, and it read them only while it had none.

**How often a person meets it: seldom** (READ). The simulator silences a sample that is not finite and tells the host itself (`FLAG_FAULT`), which this never touched. It takes the host's own guard, its bounds check or its loop budget; the last two are in a development build only.

**The mend.** A restart's words are a stop's only when the fresh instance failed too (`SimAdapter::why`). The application reads the stop each frame, and it goes when it is over. The restart is said for five seconds, "the engine faulted and was restarted", as the simulator's own is.
`tee-headless` still fails a run in which the guard tripped, now in words of its own. The window's machine run prints its status line at the end.

*Cases:* `SimAdapterTest.cpp` (the host's stand-in, a level that is not a number), and `shell.window.faulted`, the run above in the real window. Both red with the words taken for a stop again; the window's red on the old program too. Lint clean. The whole tier and `asan`: section 3's line. NOT RUN: macOS, Windows.
Its base is `fp-bake-reason` (the top of my stack); it touches none of the same lines.

(Refiled 24 Dec, 07:25 UTC: the window's case lets the pedal go at the first restart. With C's policy under it the first version met three faults in a row, and was rightly stopped.)

## 2. WRITTEN, over C's patch; waits for C's refile

C's words are "stopped: the engine faulted 3 times in a row (...): press start". What the application did with them, and where each cure belongs:

1. **The words were not on the screen.** The status shows a first line, "error: the program was stopped"; at 1100 wide it has no room at all, and where the load is too high its place is the Quality advice's. **The application's cure:** they have the status line's place while the stop lasts, over the load's and the bake's words, in the first form that fits whole: C's sentence; "stopped: the engine faulted 3 times in a row: press start"; "the engine stopped: press start".
2. **The engine read as running** (state 2 and its last speed), so START held past 1.4 s would have switched it off, and
3. **the assistant could not start it** ("already running"). **THE HOST'S CURE, settled with C (07:09 UTC):** a stopped engine's frame says off and 0 rpm. My own version of it, in `SimAdapter`, goes when C refiles; my case then proves C's.

**The assistant.** `get_status` gives `stoppedByFaults`, C's sentence, and says the gauges are the engine's last moment. A stop asked of it: "already stopped, by its own faults". **A start it presses after such a stop is pressed, and never silently:** the answer has `wasStoppedByFaults` and a note to tell the owner, and is given only when the engine has run two seconds.
If the faults stop it again the answer is an error with the reason, and says not to start it again until the build is changed or the owner asks.

**Found on the way, in C's patch as filed:** `shell.headless.fault.expected`, a nightly case, would have gone red: `tee-headless --expect-fault` took the new stop for a failure. Mended in mine.

*Cases:* `FaultStopTest.cpp` (the application's own panel at 1100, driver and assistant, over a `sim/` that says FLAG_FAULT at every start while one field is over a bound: stopped, said, still stopped after eight seconds with a bake's writes between; START held two seconds runs it), and `shell.window.faultstop` (the real window, nobody touching it: stopped, still so ten seconds on, START, stopped again). Nine breaks, each red.

**Who writes to the engine with no hand on it** (any write zeroes C's count). MEASURED, the real window: left alone for 60 s, the 452 fields as the program is attached and nothing after. With tables that are stale, for 150 s: the attach, then **one moment, 121 s in, as the bake landed: four fields** (the two tables' keys and switches; the tables came out as they were). So a landing bake clears the count once, and nothing in the application writes from frame to frame.

## 3. FILED: the bake's reason at every width: `patches/fp-reason-line.patch`, sha256 `b8a875989627017b275871fe665bf5d943e4a9c08b0e19007e708d9ce526243f`, over `fp-status`

The lead's ruling, 06:53 UTC. "restarted: compression changed" was dropped whole at 1100. Where it does not fit after the count it has **the line below, whole**, the longest field's name too ("Restarted: Friction: rings and skirts by piston speed changed" becomes "Friction: rings and skirts by piston speed changed").
**While old tables are in use** that line is theirs, and the two cannot both have it: the reason has it for its **first six seconds**, then the tables. JUDGEMENT: the reason is news, of an edit just made; the tables are a state that lasts for the whole bake.
And `waitingOn()`, which the assistant's `get_status` gives, now carries it: "the bake (baking the spark map 12 of 80, restarted: compression changed)" (B's find).
*Cases:* `frame.bake.stale` and `frame.settled`. Five breaks, each red. Lint clean. VER-E to read.

**The whole default tier: 1094 of 1094 (1254 s). `asan`: 494 of 494.** MEASURED, Linux, ended 07:50 UTC, on the fifteen, `fp-load-warnings-v6`, `fp-cells-bound`, `fp-bake-reason`, `fp-status` and `fp-reason-line` (my local 44822d6). Not run: nightly, tsan, macOS, Windows.

## 4. FILED: the resting words: `patches/fp-rest-words.patch`, sha256 `9bc453891ab9691fe9cb53787aa05dbfebd57ee8627e9a38f5891aa072a72f19`, over `fp-reason-line`

B's find, the lead's word of 07:30 UTC. "Bakes once your edits rest" was said of a bake begun by a change of QUALITY, with no edit made. It was as false of a build opened with stale tables, and the status cannot tell which began the bake (READ, `Bake.cpp`). So one form that is true of each: **"Bakes in a moment"** (the wait is 1.5 s, at the most 15 s; each change starts it again).
`waitingOn()` says "the rest before the bake begins", and "kept, unchanged by the edit" is "kept, still current".
*Case:* `frame.bake.stale` with B's reason, resting, no edit: neither line nor `waitingOn()` says "edit". Red with the old words. `ui`, `tests`; VER-E to read.
