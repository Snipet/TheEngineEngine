# FLK: the flaky window test `shell.window.edits` mended (17-18 Dec; not pushed: the lead's word)

**(1) Line 62 is not a lost edit: it is timing, the script runner's own.** In app/Main.cpp an `expect` was read
after the frame, but a later line in the same frame acted at once. When one slow frame spanned 40.00 and 40.10 s,
line 62 read the script's own `40.10 set valve.stages 0`. Lines 22, 28 and 37 are the same (each read at or after
the next `set`'s time). Shown: that `set` moved to 40.001 s fails line 62 2 of 2 on main's binary, 0 of 2 after.
`param` and `sent` read at six times between the QUALITY change and 40 s held in 7 runs at 3.8 to 10.4 fps. Lines
69 and 82 are a sleep too short for a loaded machine; line 46 is the Driver's clamp (below).

**(2) The mend.** `T await <what> <op> <v> within <s>` (app/Script.{h,cpp}, ScriptClock): the script's clock stands
still while it waits; past the bound the check fails with the value last read and the wait. In the window
(app/Main.cpp) a check is read before any later line acts, and `quality` is readable (-1 while one is made).
tee-headless refuses `await` (a failed check). Restated: valve-edits.txt, first-launch.txt (shell.window.first),
first-stage.txt (stage.cold), two-stage-cams.txt.in (twostage). window.txt has no checks: unchanged. Added to
valve-edits: after each QUALITY swap, a running engine, and the edits the file lacks (speed, range, stages 0), in
the document and the host. Its stop key is held 1.4 s as before: the hold is now counted in real time (below).
Tests: FilesTest.cpp, "a script's await waits for a state with a bound, and its clock stands meanwhile".

**(3) Measured** (4 cores, Xvfb, lavapipe; ctest as CI's window step runs it; loaded = four busy loops, one a core):

| shell.window.edits | unloaded | loaded |
|---|---|---|
| before (main ec02aafe) | 4 of 40 failed (lines 28, 22, 62, 62) | 14 of 20 (22 x5, 28 x4, 62 x3, 37 x2, 69 x2, 82) |
| after, on 86fff49 | 0 of 40 | 0 of 20 (5.6 to 16.3 fps) |
| after, merged with 1ab9963 (a5202243) | 0 of 40 | 0 of 20 (7.4 to 14.9 fps) |

On a5202243: `ctest --preset dev` 649 of 649; a fresh build-app (CI's lines) clean; the window step 6 and 6. Longest
waits (merged, loaded): engine states 1.17 s (bounds 3 to 6 s); param and sent 0.00 s (1 s); recompiles 22.6 s (120 s).

**Breaks: 38 mutated scripts, each failing the lines it names** (every await and every moved check). For example,
valve-edits line 31: the range left at 60. Line 49: the start key held 0.5 s. Lines 66/86: no QUALITY asked. Line 67:
the engine stopped before the swap. Application break: `Build::rebind` keeping no value fails lines 68 to 72 after
the swap. Line 49's rerun against the 1.4 s script (rebased) still fails as meant.

**Line 46, the application's (the lead's ruling (a), a commit of its own):** shell/input/Driver.cpp summed the start
key's hold from the pedals' dt, clamped at 0.25 s: across a frame stall a 1.4 s hold counted 0.91 s (offHold 1.0) and
the stop never came. Now each frame counts whole while the key is down (ControlsTest.cpp; B's GO, 01:34).
Apart and last: window tests judged by exit status too (scripts/xvfb-run.sh; patches/flk-exit-status.patch).

Ran in a Linux container only (software Vulkan); macOS and Windows not run.
