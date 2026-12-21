# FLK: the flaky window test `shell.window.edits` mended (17-18 Dec; not pushed: the lead's word)

**(1) Line 62 is not a lost edit: it is timing, the script runner's own.** In app/Main.cpp an `expect` was read
after the frame, but a later line in the same frame acted at once. When one slow frame spanned 40.00 and 40.10 s,
line 62 read the script's own `40.10 set valve.stages 0`. Lines 22, 28 and 37 are the same (each read at or after
the next `set`'s time). Shown: that `set` moved to 40.001 s fails line 62 2 of 2 on main's binary, 0 of 2 after.
`param` and `sent` held at six reads after the QUALITY change (7 runs, 3.8 to 10.4 fps). Lines 69 and 82: too short a
sleep; line 46: the Driver's clamp (below).

**(2) The mend.** `T await <what> <op> <v> within <s>` (app/Script.{h,cpp}, ScriptClock): the script's clock stands
still while it waits; past the bound the check fails with the value last read and the wait. In the window
(app/Main.cpp) a check is read before any later line acts, and `quality` is readable (-1 while one is made).
tee-headless refuses `await`. Restated: valve-edits.txt, first-launch.txt, first-stage.txt, two-stage-cams.txt.in
(window.txt has no checks). Added to valve-edits: after each QUALITY swap, a running engine and the edits the file
lacks, in the document and the host. Its stop key stays at 1.4 s (the hold now counted in real time, below).

**(3) Measured** (4 cores, Xvfb, lavapipe; ctest as CI's window step runs it; loaded = four busy loops, one a core):

| shell.window.edits | unloaded | loaded |
|---|---|---|
| before (main ec02aafe) | 4 of 40 failed (lines 28, 22, 62, 62) | 14 of 20 (22 x5, 28 x4, 62 x3, 37 x2, 69 x2, 82) |
| after, on 86fff49 | 0 of 40 | 0 of 20 (5.6 to 16.3 fps) |
| after, merged with 1ab9963 (a5202243) | 0 of 40 | 0 of 20 (7.4 to 14.9 fps) |

On a5202243: `ctest --preset dev` 649 of 649; a fresh build-app (CI's lines) clean; the window step 6 and 6. Longest
waits (merged, loaded): engine states 1.17 s (bounds 3 to 6 s); param and sent 0.00 s (1 s); recompiles 22.6 s (120 s).

**Breaks: 38 mutated scripts each fail the lines they name** (every await and moved check; e.g. line 31: the range
left at 60; 49: the key held 0.5 s, rerun on the 1.4 s script; 67: the engine stopped before the swap). Application
break: `Build::rebind` keeping no value fails lines 68 to 72 after the swap.

**Line 46 (ruling (a)):** Driver.cpp summed the start key's hold from the pedals' 0.25 s-clamped dt (1.4 s across a
stall counted 0.91 s); now each frame counts whole while the key is down (ControlsTest.cpp; B's GO). **Exit status,
apart:** xvfb-run.sh says it, the 10 window tests' patterns end on 0: gpu and first, GREEN over an abort after
"tee-app: ok", now fail. Still open: shell.probe.none and .virtual judge by pattern alone (no runner script).

**The code, as patches** (`git am` in this order on 288e664 rebuilds the tested tree; this page is not in them):
- flk-start-hold-realtime.patch 9308fc7a758054d923fd6289c4f40fad3a86cba69e3478ce40476e23c75d73a0
- flk-window-edits.patch 98e2dfcf86decc16fd11ab11eb54ed27b5267c7dacefe39cdd37b5b119bc33f1
- flk-exit-status.patch 5190801423b800b1ad3a3b3181d4b3d6bffe0f35c0039f35f23be91b6fbd1b88
