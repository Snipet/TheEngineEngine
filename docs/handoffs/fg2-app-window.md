# FG2: the application on funkgui::desktop::App and Window (branch claude/funkgui-029)

*17 Dec 2026. Run here: Linux x64 container, 4 cores, no GPU; the window on Xvfb with Mesa's software Vulkan
(scripts/xvfb-run.sh). macOS and Windows: CI's runners only (Metal in a VM, Direct3D 11's WARP). No real GPU anywhere.*

**Done, by test** (app tree as build.yml configures it; FunkGui b9690f4):
- (a) app/Main.cpp on `App` and one `Window` (f47b47f; CI green on the three). Six default window tests; nightly ref,
  plain, last, stage.cold and twostage; a scripted run prints DesktopHost's lines (times aside).
- (b) `shell.window.post`, 7 s: a worker's post reaches a resting window at once (median 0.4 ms against the 83 ms
  idle cadence), drains before the turn's tick, draws nothing (13 frames/s, 12 or 13 posting); minimised, 41 drains
  and 0 ticks. The wake stays our SDL event (D-5): the post() form, kept aside, changes app/AssistantWake.h and
  app/Main.cpp. The compile result stays polled (a hook in shell/player, not worth it: the lead's ruling).
- (c) The title is "<name> - TheEngineEngine", with " *" while unsaved. A close keeps the unsaved changes as
  "Unsaved changes" AT the request and closes, with no question; only a keep that fails vetoes, in the frame's
  dialog ("could not be kept: <why>", Close anyway / Cancel). A .json dropped, or given by "Open With", goes to
  WindowCommands::openFile as File, Open (no unsaved question, as File, Open); rawEvent takes the drop, so the Panel's
  own delivery stays unused: the route is the application's, not the frame's. --info names FunkGui's preferences.
  `tee-shell-app-tests "[window-state]"`: 5 cases, 146 assertions (title, keep, failed keep, drop, F2..F10, F12 and
  Insert inert; F1 and F11 are FG4's); shell.window.first's and .info's patterns.
- (d) `--screenshot FILE` (Window::writePng at a machine's end or a person's close); `--resize-sweep DIR` (52 sizes,
  `--resize-quick` 16; TEE_RESIZE_TRACE=1 traces). `shell.window.resize` (16, 8 to 10 s) default,
  `shell.window.resize.full` (52, 13 s) nightly; a sweep alone does not wait for the compile. build.yml: the window
  step counts 8; "Run the application" adds --screenshot, and sweeps on macOS and Windows (trace, 4 frames kept).

**Flake, shell.window.edits, 12 runs each:** DesktopHost 2 failed (lines 28, 62), App 3 (62, 22, 37): the 11 Dec class.

**FunkGui findings** (docs/handoffs/funkgui-0.29-findings.md):
- D-3: App's beforeTick runs while a minimised window does not tick. Gate: `windowTicks()` at the top of
  options.beforeTick in app/Main.cpp. Without it shell.window.wake fails ("(49, then 55)").
- D-5: App::post nudges every window, one frame a post; our own wake kept. M: HeadlessHost::keys() names no F-keys.
- M-2: a Window opens centred (owners see it); the app remembers no window place (settings' size is unused).

**Keys (after FG4):** the window's frame and RefPanel take key releases; a release goes where its press went
(app/WindowEvents.h; FG4's case and mirror); F11 full screen through Window::setFullscreen (shell.window.fullscreen;
the window step counts 9).

**What a person should look at.** The first frame from a real GPU is yours to make: run `TheEngineEngine --screenshot
~/Desktop/tee.png`, then close the window and send us the picture. Drag the window's edge slowly and then fast, and
look for a picture that shakes, stretches or lags; if it does, run once with TEE_RESIZE_TRACE=1 from a terminal and
send what it printed.

## FG2b: a build file from outside (review findings 6 and 7, and the silent options)

- macOS: `app/macos/Info.plist.in` (CMake's template plus one CFBundleDocumentTypes entry: public.json, Editor, rank
  Alternate: offered under Open With and on the Dock icon, never .json's default). Windows and Linux: one bare path
  opens that build over the launch's (`Options::open`, app/Main.cpp after the launch build, through openDropped); a
  second is refused (exit 2), as is one beside --preset, --reference or --seconds; tee-headless refuses any. A path not
  `.json`: "is not a build" on the status line; a `.json` the loader refuses: "was not opened: <why>".
- Windows' code page: `app/windows/utf8.manifest` (activeCodePage UTF-8, a .manifest source in tee_app_gui), not a
  helper: argv itself comes through the ANSI code page (lossy: Greek becomes '?'), so no conversion after main() can
  mend it, and the settings' lastBuild, --preset FILE and path::string() are all mended by the one switch.
- `--detached-shot` without `--detach`, `--info` with `--screenshot`, `--resize-quick` without `--resize-sweep`: refused.
- Script verb `drop FILE` / `drop app FILE` pushes SDL's drop event (window / no window). Test `shell.window.open`
  (default; the window step counts 13); CI's "Run the application" prints `open:`, `plist:` and `manifest:` lines.

## Keys lost, and what is open (17 Dec, end of the night)

- Each window losing the keyboard (its FOCUS_LOST, MINIMIZED or HIDDEN, `WindowEvents::losesKeys`, in rawEvent) ends
  the holds its keys began: the main window through `Shown::keysLost`, SCOPE's window through
  `DetachedWorkspace::keysLost` (its workspace's items). The tee-app line counts them per window: `keys-lost=M+S`.
  Tests: KeysTyping's losesKeys case, `ui.detached.keyslost`.
- OPEN: a close-anyway answered inside a watch frame (during a resize sweep): deferred to the next beforeTick by the
  code, with no case that drives it.
- OPEN: the seven pattern tests are judged by their output (ending on `tee-app: ended, exit N`), not by ctest's exit
  code alone as FG3's are.
- OPEN: no real-window run minimises SCOPE's window: the detached wiring is proved headless only.
