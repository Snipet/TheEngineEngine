# The review of phase 1 (REV): findings and what became of each

*Kept by the lead. REV is a read-only session that read everything phase 1 of the FunkGui 0.29.0 adoption changed
on `claude/funkgui-029` (17 Dec), for faults with a concrete scenario, before the owner runs it on a Mac and on
Windows. CONFIRMED: REV made it happen. PLAUSIBLE: the path was read end to end and not made to happen (most need
macOS or Windows). A mend is its owner's push; REV then checks that the scenario is gone and that the new test
fails when its line is broken. Started 19:51 UTC; this page as of 20:01 UTC.*

| # | What | Where | Kind | Owner | State |
|---|---|---|---|---|---|
| 1 | `shell.window.detached` and `.detached.minimised` can pass with a crash at close: "ok" is printed before the two windows close, and a PASS expression makes ctest ignore the exit code | `tests/shell/CMakeLists.txt`, `app/Main.cpp` about 1482 | CONFIRMED (a stand-in) | FG3 | MENDED `ae32cce` (20:13): no PASS expression, the exit code judged; an abort in the workspace's destructor and a SIGSEGV after the device closes each fail both; REV checks it |
| 2 | `raise()` never restores a minimised window on macOS or Windows: SHOW does nothing for a minimised SCOPE window; a command key from SCOPE opens a dialog in a minimised main window | `app/Main.cpp` about 733, 1046, 1154 | PLAUSIBLE (SDL's and FunkGui's source) | FG3 | sent 19:59 |
| 3 | "a field has the keyboard" is the main frame's focus applied to keys from SCOPE's window: the car cannot be driven from SCOPE while a field in the main window is focused; undo there goes to the hidden field | `app/WindowEvents.h` about 54, 116; `app/Main.cpp` about 740 | PLAUSIBLE | FG3 | sent 19:59 |
| 4 | frames FunkGui draws from its event watch (a live resize) run without our `beforeTick` under `App`: during a drag on Windows the dials stand still and the driver's keys are not read. `DesktopHost` ran it there | `app/Main.cpp` about 778; FunkGui `HostWindow.cpp` 225 to 237, 1097; `App.cpp` 315 | PLAUSIBLE; FunkGui's if so (kind D) | FG2 | sent 20:00, after its measurement |
| 5 | a dropped file or "Open With" opens over unsaved changes with no question; several dropped files open one over the other | `app/WindowCommands.cpp` about 187 to 202 | PLAUSIBLE (deterministic by reading) | FG2 | sent 20:00, after its measurement |
| 6 | "Open With" cannot reach the application: no document type in the macOS bundle's plist; on Windows and Linux the path arrives as an argument and is refused as an unknown option | `app/Window.cmake` about 39 to 44; `app/Options.cpp` about 289 | PLAUSIBLE (macOS); the argument to be confirmed | FG2b | started 20:00 |
| 7 | Windows: a non-ASCII path from a drop or "Open With" is read in the ANSI code page and not opened (the file chooser's route too, older than this branch) | the path's conversion at `BuildDocument::open` | PLAUSIBLE (needs Windows) | FG2b | started 20:00 |
| 8 | `--screenshot` can exit 0 having written nothing (the window closed first, or the write failed) | `app/Main.cpp` about 678 to 680, 1169 to 1176 | PLAUSIBLE | FG2 | sent 20:00, after its measurement |
| - | options that do nothing silently (`--detached-shot` without `--detach`, `--info --screenshot`, `--resize-quick` without `--resize-sweep`) | `app/Options.cpp` | small | FG2b | started 20:00 |

**Found on the way, by FG3 while mending 1, ours and mostly older than phase 1 (20:15 UTC):** the same shape in
every other window test with a PASS expression (`shell.window.gpu`, `ref`, `plain`, `first`, `last`, `edits`,
`stage.cold`, `twostage`, `wake`, `info`; and today's `fullscreen`, `resize`, `resize.edge`, `resize.notrun`,
`resize.full`, `post`): ctest ignores the exit code, and the last good line is printed before the window, the host
and the frame are destroyed. The older ten are on `main`: FLK closes them on the integration branch in its patch
(the runner prints the exit status after the program has ended; every PASS expression ends on it). Today's six are
FG2's on the trial branch, after its measurement.

**Found on the way, by the pilot's host session (UI-P1a), ours and older than phase 1:** a press through
`AppFrame::a11yAction` never reaches a stage or the inspector: `Panes` tags its panes' ids at bit 28 and up, and
`Board::a11yAction` treats any id at or over 2^24 as one of the frame's own items and drops it. On `main` too; no
test pressed through the frame. The lead read both functions and agrees. Mend: a commit of its own on the trial
branch with cases on a present workspace and on the inspector; the lead carries it to the integration branch.
