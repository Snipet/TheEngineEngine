# What a person is told when the engine stops (FP, 24 Dec)

Two parts. The first is today's own fault, and lands without anyone. The second goes over C's restart policy (`c-restart-policy.md`) once that is filed.

## 1. FILED: `patches/fp-status.patch`, sha256 `9400701e21ee7f98fb8ef66ca55c46332c33559145b10bed7725d79254b2c109`

**The fault, SHOWN BY A RUN** (MEASURED, Linux, the real window; `sim/` with one line added, a sample past the host's guard while the pedal is on the floor). The guard restarted the engine 7 times while the pedal was down. Eight seconds after the last, with the engine running at 691 rpm, the status line said:

    error: the program was stopped

It would have said so until the application was closed, in place of the file, health and load words. **Why:** the host keeps the words of a restart (`stopReason`), the application took them for a stop, and it read them only while it had none.

**How often a person meets it: seldom** (READ). The simulator silences a sample that is not finite and tells the host itself (`FLAG_FAULT`), which this never touched. It takes the host's own guard, its bounds check or its loop budget; the last two are in a development build only.

**The mend.** A restart's words are a stop's only when the fresh instance failed too (`SimAdapter::why`). The application reads the stop each frame, and it goes when it is over. The restart is said for five seconds, "the engine faulted and was restarted", as the simulator's own is.
`tee-headless` still fails a run in which the guard tripped, now in words of its own. The window's machine run prints its status line at the end.

*Cases:* `SimAdapterTest.cpp` (the host's stand-in, a level that is not a number), and `shell.window.faulted`, the run above in the real window. Both red with the words taken for a stop again; the window's red on the old program too. Lint clean. NOT RUN on it: the whole tier, `asan`, macOS, Windows.
Its base is `fp-bake-reason` (the top of my stack); it touches none of the same lines.

## 2. TO WRITE, over C's patch

C's words are "stopped: the engine faulted 3 times in a row (...): press start". READ, what the application would do with them today:

1. **The words would not be on the screen.** The status shows the first line, "error: the program was stopped". At 1100 wide it has no room at all, and where the load is too high its place is the Quality advice's.
2. **The engine would read as running.** The host keeps the last telemetry frame, so `engine.state` stays 2: START stays lit, the revs stand still, and START held past 1.4 s would switch the engine off rather than start it (`Driver.cpp`, `startOnRunning_`).
3. **The assistant could not start it:** `engine` answers "already running: nothing was pressed".

So: the stop has the status line's place as a load's sentence has, in forms that end whole with "press start"; `SimAdapter` answers state and speed 0 while `faultStopped`; the assistant is told the stop and its reason, and a start it presses says what came of it.

**Who writes to the engine with no hand on it** (the lead's question: any write zeroes C's count). MEASURED, the real window, the first build, the engine started and left 60 s: the 452 fields as the program is attached, and **nothing after**. Still to measure: a bake that lands (the machine was too busy for one to finish in 150 s).
