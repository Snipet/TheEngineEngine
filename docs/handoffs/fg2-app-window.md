# FG2: the application on funkgui::desktop::App and Window (branch claude/funkgui-029)

*17 Dec 2026. Run here: Linux x64 container, 4 cores, no GPU; the window on Xvfb with Mesa's software Vulkan
(scripts/xvfb-run.sh). macOS and Windows: only what CI's runners show. Nobody here has a real GPU.*

**Done, by test** (app tree as build.yml configures it; FunkGui b9690f4, FG0's pin cbda352):
- (a) `app/Main.cpp` on `App` + one `Window`. Landed as f47b47f. Six default window tests 6/6; nightly ref, plain,
  last, stage.cold and twostage 5/5; a scripted run prints the same lines as on DesktopHost (times aside).
- (b) `shell.window.post` (tests/shell/app/WindowPostTest.cpp, 3 cases, 7 s): a worker's post reaches a resting
  window at once (median 0.4 ms against the 83 ms idle cadence); the drain runs before the turn's beforeTick and tick
  ("dbt"); posts draw nothing (13 frames/s at rest, 12 or 13 while posting); minimised: 41 drains, 0 ticks, 0
  beforeTick runs. The wake stays our SDL event (D2); the compile result stays polled (a hook in shell/player, not mine).
- (c) The title "<BuildFile::title()> - TheEngineEngine" (a star while unsaved); a close over unsaved changes asks in
  the frame's dialog (Close keeps "Unsaved changes" as before, Cancel keeps the window); a .json dropped, or given by
  macOS "Open With", opens as File, Open does; --info names FunkGui's preferences file. `tee-shell-app-tests
  "[window-state]"` (4 cases, 62 assertions); shell.window.first's and shell.window.info's patterns.
- (d) `--screenshot FILE` (Window::writePng: at a machine run's end, or when a person closes the window) and
  `--resize-sweep DIR` (52 sizes; `TEE_RESIZE_TRACE=1` turns on FunkGui's trace). `shell.window.resize`: 52 of 52
  sizes reached, 26 s.

**Flake count, shell.window.edits, 12 runs each at b9690f4:** DesktopHost failed 2 (line 28 = 1.17; line 62 = 0).
App failed 3 (lines 62, 22, 37). All are checks read at a fixed time after an edit, the 11 Dec class.

**FunkGui findings** (each sent to the lead):
- D-3 (D1 here): App's beforeTick runs while a minimised window does not tick. Workaround: `windowTicks()`
  returns at the top of beforeTick (app/Main.cpp, options.beforeTick). Without it, shell.window.wake fails
  ("ticked between the call and the answer (49, then 55)").
- D2: App::post nudges every window to full rate, one frame per post (13 frames/s at rest becomes 41). Workaround:
  app/AssistantWake.h stays an SDL event taken in rawEvent. The post() form is written and kept aside.
- M-2: a Window opens centred; there is no "system places it". Accepted.
- App windows deliver F1..F12 and Insert to the Panel; nothing binds them yet (FG4).

**Outside my paths, wanted:** build.yml:646 counts 6 default window tests; post and resize are labelled nightly until
the count is 8 (then default). The
macOS resize-sweep block and --screenshot in "Run the application" were proposed to the lead, not made.

**For a person** (a Mac, then a Windows PC, from the artefact): close with an unsaved edit (the question; Cancel;
Close keeps "Unsaved changes"); drag a build onto the window; the title's star; `TheEngineEngine --screenshot
~/Desktop/tee.png`, close, and send the picture (the first frame from a real Metal or Direct3D device); drag the
window's corner slowly, then fast: does the picture shake, stretch or lag the edge? Once with `TEE_RESIZE_TRACE=1`
from a terminal, keeping what it prints.
