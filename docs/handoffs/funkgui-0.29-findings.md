# FunkGui 0.29.0 as its first real consumer found it

*Kept by the lead; a package reports, the lead writes. Each finding: FunkGui's commit, the platform, the smallest
program or test that shows it, what was expected, the workaround taken here and where it sits so that it can be
removed. Nothing here edits FunkGui (rule 1 of `docs/plan/01-rules.md`).*

FunkGui under trial: pull request 39 of `Snipet/FunkGui`, head `b9690f44d192bc17934d5cf3368b8760b49552a1` (17 Dec
2026), against `19d06ab` (version 0.28.0). The pin lives on `claude/funkgui-029` only.

**The head moved the same day, and the pin followed.** At 12:26 UTC pull request 39's head became
`4195214fdea23a00636704f474797ace1d3a8481` (five commits: the resize and motion review's fixes in the desktop host,
the Metal layer's background, a transition an element loses, `RESIZE_COALESCE` and `RESIZE_QUEUED_MS`, two fields
more in `Window::Diagnostics`); the lead saw it at 16:59 UTC and re-pinned at 17:23 UTC (`5ab5274d`). Every finding
below was found at `b9690f4` and **read again at `4195214` by the lead (17 Dec, 17:10 UTC):** D-1 is mended there;
D-2 to D-6 and M-1 to M-10 stand, each because the file it sits in is byte for byte the same (`src/desktop/App.cpp`,
`src/canvas/Fingerprint.cpp`, everything under `cmake/`, every header under `include/` but `desktop/DesktopHost.h`
and `ui/Transition.h`, every source under `src/` but `desktop/HostWindow.*`, `gpu/BgfxContext.cpp`,
`gpu/MetalLayerSetup.*` and `ui/ViewMotion.cpp`) or because the lines it names are (the `keyUp` lines of
`HostWindow.cpp`, D-4; `CHANGELOG.md`'s `u_grad*` sentence, now line 117, D-2). No new finding came with the move.

**21 Dec: pull request 39 merged, and the pin is FunkGui's `main`.** The merge is `517c1de` (11:32 UTC); its tree is
the tree of `4195214`, so every finding below stands as read there. The pin moved to it the same day (`ebf6e0ad` on
`claude/funkgui-029`). D-10 was found that day, in the merged source.

## R: regressions against 0.28.0 (a golden that moved, a signature that no longer compiles)

None found so far. Seen holding (the lead's scratch tree, Linux x86-64, clang, `--preset dev`, 17 Dec): the 76 cases
of `tee-ui-tests` and the 176 of `tee-view-tests` pass on `b9690f4` with no golden touched (211 fingerprint files),
and the whole default tier passes, 640 of 640, with nothing changed but the three switches of R-0.
**On the three platforms (CI run 50056791470 on `cbda3525`, the pin and R-0's three lines alone, 17 Dec):** Linux,
macOS and Windows build, pass the fast tier and run the packed application ("FunkGui 0.29.0"; Metal on macOS,
Direct3D 11 on Windows; `tee-app: ok`, `faults=0` on both). The runners' Metal is a virtual machine's and their
Direct3D is WARP. One message on Windows ("ref/header.sc: the shader reads the uniform ORANGE, which FunkGui never
sets") is printed word for word by `main`'s run on 0.28.0: not a regression.

- **R-0 (expected, announced by FunkGui, not a regression of behaviour):** `funkgui::Key` gained thirteen
  enumerators, and a switch over it with no `default:` is an error under `-Wswitch -Werror`. Here: three switches,
  all in `ui/kit/gui/GuiItems.cpp` (lines 711, 859, 1472 at `cb2cfc5f`), written exhaustive on purpose. Remedy
  here: `default: return false;` in each (card FG0). FunkGui's changelog says so under "Changes for a consumer".

## D: defects in something new

- **D-1 (documentation, small; MENDED at `4195214`: `README.md` line 1615 there says "the 22 (24 with bgfx) new
  library sources", which is the count below):** `README.md` line 1605 at `b9690f4` says each existing target
  gains "20 (22 with bgfx) new library sources", measured on `3c34b41`. At `b9690f4` the count is 22 new `.cpp`
  files in the core modules (canvas 2, media 4, text 2, ui 14: `git diff --diff-filter=A --name-only 19d06ab b9690f4 -- src/<module>`)
  and 2 more with bgfx (`GradientGpu.cpp`, `TextGpu.cpp`), besides `MetalLayerSetup.mm` in the desktop target on
  Apple's platforms. No workaround needed.
- **D-2 (documentation, small):** `CHANGELOG.md` line 116 says `ShaderLibrary` "reserves the `u_grad*` uniform
  names". The code (`src/gpu/ShaderLibrary.cpp`, `kFunkGuiUniforms`) refuses seven exact names as a sampler's
  (`u_gradRect`, `u_gradRadii`, `u_gradGeom`, `u_gradParams`, `u_gradRange`, `u_gradPos`, `u_gradCol`); another name
  that begins `u_grad` is accepted. No shader here uses any. No workaround needed.

- **D-3 (`desktop::App`; read in the source by FG2 and by the lead, 17 Dec; CONFIRMED BY A RUN, FG2, 12:24 UTC:
  Linux x64, Xvfb with software Vulkan):**
  `AppOptions::beforeTick` runs in turns in which nothing is ticked or drawn. `App.h` line 151 says "Called once in
  every turn that draws a window, before any Panel is ticked". In `src/desktop/HostWindow.cpp` the turn calls
  `beforeFrames()` whenever any window is `due()`, and `due()` is `open_ && (pinned() || cadence.due(now, false))`:
  it does not look at a minimised window or a hidden one without `runHidden`, which `frame()` then declines to tick.
  So a minimised window keeps `beforeTick` running at the idle cadence (about 12 a second). `DesktopHost` passes its
  `Options::beforeTick` per window, after that return, so the same hook there does not run. All platforms.
  **Why it matters here:** the application's `beforeTick` runs the engine's frame and counts ticks, and "a minimised
  window is not ticked" is tested (`run-wake`). **Smallest test:** an `App` with one window and a counting
  `beforeTick`; `SDL_MinimizeWindow`; `pump()` for 2 s; the count rises while `diagnostics().ticks` stands still.
  **Expected:** the hook not called for a window that will not tick, or a per-window form
  (`WindowOptions::beforeTick`). **Workaround here (card FG2, step (a)):** one predicate in `app/Main.cpp`, shared
  with the `windowTicking` hook, makes our `beforeTick` return at once unless the window ticks by `DesktopHost`'s
  own rule; it names this finding and goes when the hook does.
  **The run:** the application on `App` with that gate taken out,
  `ctest --test-dir build-app -R '^shell\.window\.wake$' -V`: "run-wake: FAILED: the window ticked between the call
  and the answer (49, then 55)"; with the gate: "ticks 30 before the call, 30 after the answer", passed.

- **D-4 (the desktop host's key releases; read in the source by FG4 and by the lead, 17 Dec; a test is owed by
  FG4):** a key pressed before the host's menu shows, or before a modal child window opens, gets no release:
  `src/desktop/HostWindow.cpp` sends `panel.keyUp(ev)` only `if (!menu.showing())`, and a window with a modal child
  returns before any input. A Panel that holds state on a key (a momentary press, a crank held by Space) then never
  learns that the key was let go. **Expected:** the release delivered, or a notice that the keys were let go (as SDL
  turns a focus loss into key-ups). **Workaround here (card FG4):** a held key's press also ends at a pointer press,
  a loss of focus, hide, and when neither a repeat nor a release has come for 1.5 s (`ui/kit/gui/GuiItems.cpp`,
  `PointerSink`); the net goes when the release is guaranteed.

- **D-5 (`desktop::App::post`; measured by FG2 on Linux x64, Xvfb with software Vulkan, 17 Dec; the source read by
  the lead):** every `post()` draws a frame. `App.h` says of `post`: "`fn` runs on the main thread at the next
  turn", and gives the full-rate nudge to `requestFrame()` alone. In `src/desktop/App.cpp` `post()` ends in
  `detail::pushWake()`, and in `src/desktop/HostWindow.cpp` the wake event calls `woke()` on every open window,
  which begins with `nudge()`: the cadence goes to full rate, so each post ticks a frame and, on Linux, draws one.
  **Smallest test:** an `App` with one resting Panel (`wantsFullRate` false, `needsDraw` false);
  `Window::diagnostics().ticks` over 1 s with nothing posted, then over 1 s with a worker calling `app.post` every
  25 ms: 13 frames against 41. **Expected:** a post that wakes the loop and runs `fn`, with no frame of its own.
  **Why it matters here:** "an idle window draws nothing" is a rule of this application, and the assistant posts
  from a worker on every tool call. **Here:** `post()` is not adopted; the assistant's wake stays our own SDL user
  event taken in `rawEvent` (`app/AssistantWake.h`), which over the same `App` gives 13 frames against 12 or 13.
  The `post()` form is written and kept aside by FG2: a two-file switch when this is mended.

- **D-6 (the frame fingerprint and loaded faces; found and run by FG5 on Linux x86-64, 17 Dec; the source read by
  the lead):** a frame's text hash depends on the ORDER in which faces were loaded in the process. For a text run
  `src/canvas/Fingerprint.cpp` mixes the run's `font` and each glyph's `font` (lines 259 and 269 at `b9690f4`), which
  are face ids, and a face id is the count of loads so far. `Fingerprint.h` says "per glyph its face and glyph
  index", and takes care to leave out the atlas texels "(they depend on what the process drew before)"; the face id
  depends on what the process loaded before in the same way. **Smallest test:** load the same bytes twice
  (`fonts::load(bytes, "first")`, `fonts::load(bytes, "second")`: ids 1 and 2); record one frame of the same text
  with each face; the two `fingerprint(...).text` values differ (FG5: `293a9db1c004129e` and `343990fed63aa68d`).
  Two processes that load two faces in the two orders differ the same way. **Expected:** the face's identity in
  the hash (its registered name or its bytes' hash), not its id. **Why it matters here:** this repository's goldens
  are fingerprints, and eleven of them now hold prose in a loaded face. **Workaround here (card FG5):**
  `ui/kit/gui/ProseFace` is the only loader, so the prose and code faces are ids 1 and 2 in every process;
  `prose::loadedFirst()` says so, a case in the assistant's tests requires it, and the golden path of the view tests
  is to require it too. It goes when the hash names the face.

- **D-7 (the UI layer's text fields, small; from UI-P1b, 17 Dec 20:07 UTC; FunkGui `4195214`, Linux x86-64,
  `HeadlessHost` with `commandKeyIsMeta` false, the Linux default; the lead read both lines):** the two fields
  disagree on which modifier makes a shortcut. `ui::textInput` takes Cmd on any host
  (`src/ui/ComponentText.cpp` line 434: `chord = m.cmd || (!meta && m.ctrl)`); `ui::textArea` takes Cmd only on a
  Meta host and Ctrl elsewhere (`src/ui/TextArea.cpp` line 1269: `chord = meta ? m.cmd : m.ctrl`). Smallest
  program: a View with a `textArea` holding "abc", a click in it, `host.keys("cmd+a")`, then "x" typed: the text
  is "abcx" (nothing was selected); the same in a `textInput` gives "x". **Expected:** one rule for both. **Here:**
  `tests/ui/views/GarageViewTests.cpp`, case `garage.view.unicode`, sets `host.setCommandKeyIsMeta(true)` before
  `cmd+a` (a comment there).

- **D-8 (`desktop::App`; from REV's review, CONFIRMED BY A RUN at 20:39 UTC on 17 Dec; FunkGui `4195214`, Linux
  x64, Xvfb with software Vulkan; the lead read the lines):** `AppOptions::beforeTick` is documented as "Called once
  in every turn that draws a window, before any Panel is ticked" (`include/funkgui/desktop/App.h` lines 151 to 152),
  but a frame FunkGui draws from its EVENT WATCH (EXPOSED, RESIZED, PIXEL_SIZE_CHANGED: `HostWindow.cpp` line 237,
  `frameAlone` -> `frame`) ticks the Panel after calling only `spec.beforeTick` (`HostWindow.cpp` lines 1097 to
  1098), which `DesktopHost` sets (`DesktopHost.cpp` line 38) and `App` never does (`HostWindow.h` line 81: "App
  calls its own", and it does so only from `Group::turn`, `App.cpp` lines 313 to 317). So under `App` those frames
  tick the Panel with NO `beforeTick`. **Seen:** this application's quick resize sweep (`shell.window.resize`'s own
  command) reports `resizeFrames 16`: sixteen frames of 143 drawn and submitted from the watch, each without our
  per-frame work (the engine's frame, the driver's input, the title, the close's answer). **Counted by FG2
  (21:14 UTC, the same sweep, our own count of `beforeTick` printed beside FunkGui's ticks): "frames=143 ticks=143
  ... before-tick=111": 32 Panel ticks without the frame's work, two a resize step; a run with no resize reads
  332, 332, 332.** On Windows the system's
  modal size loop draws ONLY such frames, so for a whole drag of the window's edge the dials stand still and the
  driver's keys are not read; the first turn after it gets one large dt. Under `DesktopHost` the same frames ran
  `beforeTick`: for a consumer that moves from `DesktopHost` to `App` this is a regression of behaviour, and the
  opposite face of D-3 (there `beforeTick` runs when nothing ticks; here a Panel ticks and it does not run).
  **Expected:** `App` hands its `beforeTick` to the frames its windows draw alone (once a drawn frame, whichever
  path drew it). **Here:** being worked round by FG2 (one place that does a frame's work for every turn in which a
  Panel of ours ticks; its file and line go here when it lands).

- **D-9 (`desktop::Window`, documentation, with a missing piece behind it; from FG3 mending REV's finding 2, 17
  Dec 20:54 UTC; FunkGui `4195214`, SDL 3.4.20; the lead read FunkGui's two places):** `Window::raise()` does not
  bring back a minimised window, and its header does not say so. `include/funkgui/desktop/App.h` line 192:
  `void raise(); // above the others, with the focus where the system allows it`; `src/desktop/HostWindow.cpp`
  lines 2061 to 2065: `SDL_RaiseWindow(window)` alone. SDL leaves a minimised window down: on macOS
  `Cocoa_RaiseWindow` acts only on a window that is not miniaturised (`SDL_cocoawindow.m` line 2854); on Windows
  `WIN_RaiseWindow` restores only under `SDL_HINT_FORCE_RAISEWINDOW`, off by default; on X11 it activates the
  window, and FG3 MEASURED on Xvfb with openbox that both of our windows stayed minimised after a raise. Smallest
  program: an `App` with one window; `w->minimise()`; pump; `w->raise()`; pump: SDL's minimised flag is still set.
  **Expected:** `raise()` brings the window into view, or its comment says it does not and that `restore()` comes
  first. **The missing piece:** `Window` has no `isMinimised()`, so a consumer reads SDL's flags through
  `sdlWindow()`. **Here:** `bringForward()` in `app/Main.cpp` (beside `ticksOf`): `restore()` when SDL's flag says
  minimised (only then: SDL's restore also takes a window out of maximised), then `raise()`. It goes when `raise()`
  restores.

- **D-10 (`funkgui::writePng` and `desktop::Window::writePng`, new in 0.29.0; read in the source by B and by the
  lead, 21 Dec; FunkGui `517c1de`; NOT RUN on Windows by anyone):** the picture's path is a narrow string whose
  encoding the header does not state, and the file is made with the C library's narrow calls.
  `include/funkgui/desktop/App.h` line 207: `bool writePng(const std::string& path, std::string* why = nullptr);`
  `src/desktop/App.cpp` line 85 hands `path.c_str()` to `funkgui::writePng(const Image&, const char*)`, and
  `src/nojuce/WritePng.cpp` lines 161 to 174 use `std::remove`, `std::fopen` and `std::rename` on it. On Windows
  those read the path in the process's ANSI code page, so a UTF-8 path with a letter outside ASCII (the encoding
  FunkGui and SDL hand a consumer everywhere else: a drop, a chooser's answer, the preferences' folder) names another
  file, or none, unless the program's manifest sets `activeCodePage` to UTF-8. FunkGui's own
  `src/desktop/PrefsFile.cpp` (lines 20 to 31) does it the other way: a `std::filesystem::path` from a `char8_t`
  string, opened with `_wfopen`. Smallest program: an `App` window pumped until drawn; `w->writePng(u8"Δ/shot.png")`
  on Windows without that manifest. **Expected:** the header says the path is UTF-8 and `writePng` opens it as
  `PrefsFile.cpp` opens its file; or it takes a `std::filesystem::path`. **Here:** no workaround was needed: the
  application's programs carry `app/windows/utf8.manifest` (Windows 10 1903 and later), under which the narrow
  calls are UTF-8. `app/Main.cpp`'s resize run passes its path as UTF-8 text (B's `b-trial-drop-utf8.patch`).

- **D-11 (`desktop::App`, the full-rate pace on a display above some 78 Hz; from FP, 23 Dec; FunkGui `517c1de`; READ IN THE
  SOURCE, TO BE CONFIRMED BY THE OWNER'S TEST, no measure on a real display stands under it; whether 0.28.0's host did the
  same was not read):** a frame at full rate starts at the first turn 12.8 ms or more after the last one started
  (`include/funkgui/web/WebClock.h` lines 43 and 57; `src/desktop/HostWindow.cpp` line 892). The header reasons from frames that
  begin on a vsync, as a browser's do; `HostWindow.cpp` line 884 takes the wait to have been inside `bgfx::frame()`. With
  vsync on, that call waits only while the present queue is full (bgfx's `dxgi.cpp` line 571 and `renderer_mtl.cpp`), which it
  is at 60 and 75 Hz and is not when frames come slower than the display takes them. **Expected if so:** at 120 Hz pictures
  standing 8.3 and 16.7 ms by turns, about half each (a toy model, not a measure). **Also (23 Dec, CI's macOS
  runner, a virtual machine, one run):** the loop's wait ended a median 5.4 ms after its 12.8, so at 60 Hz too most frames
  missed the refresh they were for, and nothing in the present held the pace; on the Windows runner it ended on time.
  **Workaround here:** none. **Asked of
  FunkGui's owner:** nothing until a real display has been measured (`docs/handoffs/fp.md`).

- **D-12 (bgfx as FunkGui pins it, the Vulkan renderer, at a change of the window's size; from M3, 31 Dec; FunkGui
  `517c1de`, bgfx `c7684e2` (v1.153.9385-561); Linux x64, Xvfb with openbox and Mesa 25.2.8's software Vulkan;
  MEASURED, and the source read by M3; whether 0.28.0's pin had it was not read; Metal's and Direct3D's renderers READ
  at the same pin and not run: see the end of this finding):** while a window goes into or out of full screen, bgfx
  for one frame begins a render pass whose area is the size the application laid the frame out for (1920 x 1080) on a
  swap chain image of the size X gave at that moment (1280 x 800). In bgfx's `src/renderer_vk.cpp`, `createSwapChain`
  clamps the image, and line 9782 hands `m_view[view].m_clippedRect` to `vkCmdBeginRenderPass` with nothing holding it
  inside the framebuffer, which Vulkan forbids; lavapipe then writes past the image and the process dies (SIGSEGV or
  SIGILL) or its memory is spoilt. Upstream has the mend at that line
  (`renderArea.setIntersect(renderView->m_clippedRect, framebufferRect)`; bgfx commit `aa736d56`, 2 Aug 2026, three
  days after the pin). **Shown:** a Vulkan layer that compares the two sizes at every pass
  (`docs/handoffs/m3-fullscreen-crash.md`), under a script of 200 F11 presses a run: a mismatch on this repository's
  a806ea1a and on 1d41b0ad's CI binary, in the first five runs each followed at once by the crash; no run without a
  mismatch fell; over 20 runs, 8 with a mismatch and 7 crashed (one run met it twice and lived); a second hand (VER3,
  its own script, 20 runs a side) had a pass larger than its image in 4 runs, 3 of which died, and none with the
  workaround below; a core gives llvmpipe's thread clearing row 800 of an 800-row image, the scene 1920 x 1080, the
  main thread in `RendererContextVK::flip`. **Where it bit:** CI run 52969687987 (a806ea1a),
  `shell.window.fullscreen`, once: the first death by a signal in 60 runs; the entry alone never fell in 550 local
  runs. That the runner's crash is this one is very probable and not proven (no core was kept there). **The other
  renderers at the pin (read, not run):** neither holds the area. Direct3D 11: it is a viewport and a scissor there,
  cut at the target: no road to this fault was seen. Metal: the unheld area goes into `setScissorRect`, which Metal
  wants inside its target; bgfx sizes the layer itself to what was asked, and FunkGui reads the window's size, lays
  out and calls bgfx on the main thread, where SDL also sets the layer's size at the size event: by the order in the
  source no frame carries one size's scissor on the other's picture. The one link reading cannot tell: whether
  `nextDrawable` can still hand out a picture of the old size just after the size is set (Apple's page does not say),
  nor what Metal does with such a scissor with validation off. Upstream's master holds the area on Metal too (another
  commit, `e75ab293`), but to the size that was asked for and not to the picture's own, so in that one doubtful case
  it would change nothing: no road found on the Mac, one small doubt, no report of it known. **Workaround here, FILED
  AND NOT YET LANDED** (`docs/handoffs/patches/m3-bgfx-render-area.patch`): upstream's own lines laid over
  `renderer_vk.cpp` in the build tree, the clone left clean: `shell/cmake/patches/bgfx-render-area.patch` and one
  marked block in `shell/cmake/TeeGpu.cmake`; the configure stops on another bgfx file than the pinned one. Under the
  layer, with it: 0 of 32 runs crashed and no pass was larger than its image, the race still met in 7 of the last 16;
  read by VER3 (GO with three small findings, a second form to come); the application tree's 1142 day entries have
  each passed with it. To take it out: delete the patch file and the block. **Asked of FunkGui's owner:** for Vulkan,
  a pin of bgfx at or past `aa736d56`, or those lines carried with the pin. Metal only by the way: `e75ab293` is a
  different commit and not asked for by itself; a pin past both is the simplest.

## M: missing pieces that made us keep or write code of our own

- **M-1:** `funkgui_add_fragment_shader()` compiles the host platform's profile into one header. This repository's
  `cmake/TeeShaders.cmake` builds a table of each platform's binary with a generated loader (`tee-shadergen`) and an
  optional route when no shaderc is at hand, so it stays on its own copy of FunkGui's rules. Those rules are
  unchanged between the two pins (to be shown by FG0, item 3), so nothing had to be brought in step.

- **M-2 (`desktop::App`, small):** a `Window` opens centred on a display, or at a stated position
  (`WindowOptions::positioned`, `display`); there is no "let the system place it", which is what `DesktopHost` does.
  Moving the application onto `App` therefore changes where its window opens. Accepted here for FG2's step (a) and
  said to the owner as a visible change; no code of ours kept for it.

- **M-3 (fonts, from FG5's plan, 17 Dec; the second half to be confirmed by FG5):** there is no public way for a
  consumer to embed a face in its binary. `funkgui_add_font(<target> [INTER] [FONTS ...])` copies files beside an
  executable, which a headless test or a second executable then has to find at run time. Here the prose face is
  embedded in the kit so that the application, the headless tool and the tests read the same bytes, using
  `cmake/FunkGuiEmbed.cmake` by the command line its own header documents (FunkGui's internal script; the place is
  marked in `ui/CMakeLists.txt`). And `funkgui_add_font` seems to have no licence-only form: an application that
  embeds Inter wants its OFL file in the package without a `.ttf` nothing reads, so `app/Window.cmake` copies the
  licence itself. **Wanted:** the embedder offered as a function, and a way to ship a face's licence alone.

- **M-4 (testing, from FG4, 17 Dec; checked in the source by the lead):** `HeadlessHost` cannot send what 0.29.0
  added for keys: no key release (nothing calls `Panel::keyUp`), no repeat (`KeyEvent::repeat`), and no F1 to F12 or
  Insert (`keys("f1")` is counted in `log.keysIgnored`: `src/panel/HeadlessHost.cpp`'s name table stops at
  `pagedown`). So a consumer's tests cannot drive those through the host. **Here:** a rig helper under `tests/ui`
  calls `panel.keyUp(...)` and `panel.key(...)` with `repeat` or an F-key by hand. **Wanted:** `keys()` names for
  the new keys, and a way to say "release" and "repeat" in its grammar.
- **M-5 (from FG4, 17 Dec):** a Panel cannot ask whether its host sends key releases (nothing in `HostServices`):
  `HeadlessHost` and the browser host never do, the desktop hosts and `EditorHost` do. **Here:** an explicit option
  on our `GuiPanel` and `Board`, default off, which the application turns on for its window. **Wanted:** the
  question answered by the host.

- **M-6 (accessibility ids, from FG6's spike, 17 Dec; the id's width checked in the source by the lead):** a
  `ui::View`'s accessibility ids are 31-bit hashes (`src/ui/View.cpp`, `a11yId`: `(ident ^ ident >> 32) &
  0x7FFFFFFF`), and nothing states a width a Panel that hosts other Panels may rely on. Our frame composes panes by
  tagging each pane's ids in bits 28 to 31 (`ui/app/Panes.h`, `kShift = 28`), which the kit's small ids allowed. A
  View hosted as a workspace therefore has ids the tag collides with: in FG6's scratch program (a View of ten cards
  in the frame, Linux, clang, `HeadlessHost`) 15 of 18 items had an id of 2^28 or more, and
  `frame.a11yAction(0x548a3a21, press)` went to a pane that does not exist while the same call on the View selected
  the card. Clicks, typing and titles reached the View through the frame unchanged. **Expected:** a documented id
  width for a hosted Panel, or a way for a host Panel to give a child its own id space. **Workaround a phase 2 pilot
  would take:** the adapter remaps a View's ids into 28 bits with a table rebuilt on `a11yRevision()` (about twenty
  lines in `ui/app`). Nothing built yet.

  **Added 20:37 UTC (UI-P1a, building the adapter):** remapping the ids was needed and was NOT enough: our own
  `AppFrame::a11yAction` reached no pane at all (`Board::a11yAction` drops any id at or over 2^24 that is not one
  of its own items; `Panes` tags its ids at bit 28 and up), the inspector's panes too. That half is OURS and older
  than this work; mended on the trial branch in `4a99dc4` (`ViewHostTests.cpp:270`), owed to the integration branch.
- **M-7 (no virtualised grid; measured by FG6, 17 Dec, not re-measured by the lead; the README's "no grid layout"
  read by an independent check):** `virtualList` (`include/funkgui/ui/Components.h`) is vertical only, full-width
  rows of one fixed height; a `flexWrap` grid in an `overflowYScroll` container builds every child. FG6's scratch
  View (Linux x86-64, clang 18, `HeadlessHost` at density 2, 696 x 574; N cards of 16 elements each with one
  `canvas()`), medians: 170 cards (2,725 elements) a full rebuild 3.42 ms, a card's click 3.48 ms, a key in the
  search field 2.87 ms; 400 cards (6,405 elements) 9.84, 9.28 and 7.71 ms. **Expected:** a grid that builds only what
  is in view, as `virtualList` does for rows. **Workaround a GARAGE pilot would take:** a `virtualList` whose rows
  are a `flex()` of N cards, N computed from the width: 271 elements, 0.18 to 0.31 ms a rebuild at 170 and at 400
  cards alike; its cost is rows keyed by index (so `appear()` replays, a stated limit) and the columns recomputed on
  a resize. Nothing built in the repository.

- **M-8 (testing, small; from FG1, 17 Dec):** `HeadlessHost::keys()` and `type()` do not say whether the Panel
  took a key (they return nothing of `Panel::key`'s answer; `type` returns a count sent). A test that must assert
  "the frame took this key" or "the row did not take Tab" therefore builds the `KeyEvent` by hand and calls the
  Panel directly. **Here:** three such places stay hand-built (`tests/ui/views/FrameTests.cpp`, two;
  `tests/ui/InspectTests.inc`, one). **Wanted:** the answers kept in the host's log, or returned.

- **M-9 (text entry outside the UI layer; from FG1, 17 Dec; the source read by the lead):** 0.29.0 draws UTF-8
  (loadable faces) and its hosts deliver typed text a code point at a time, but the Canvas-level editor
  `funkgui::text::LineEdit` still keeps printable ASCII only (`include/funkgui/text/LineEdit.h`, "buffer holds
  printable ASCII (32..126...)"; `src/text/LineEdit.cpp`, `typed()`): any other code point is refused, `key()`
  answers false, and nothing counts it (`keysIgnored` stays 0, since the key was sent). UTF-8 entry exists only in
  the UI layer (`ui::textInput`, `ui::textArea`). It is documented, not a defect; it is a missing piece for a
  consumer whose fields are not `funkgui::ui` elements. **Here:** every field built on `LineEdit` drops the
  character silently: the kit's `TextField` (`ui/kit/widgets/Basic.h`: GARAGE's Save as, Notes and Search) and the
  inspector's value box (`ui/kit/inspect/FieldInspector.h`). The chat's composer keeps it (its own encoder,
  `assistant/view/ChatView.cpp`). **Smallest test:** `frame.keys.unicode` (FG1, `tests/ui/views/FrameTests.cpp`):
  "1é°→λ2" typed through `HeadlessHost::type()` into those fields leaves "12" in each; into the chat's line it is
  kept whole. **Expected:** a Canvas-level line editor that keeps the code points a face can draw, or a documented
  way to use `ui::textInput` from a hand-laid-out Panel. **Workaround here:** none in phase 1 (the case pins the
  loss as it stands); a build's name or notes with an accent cannot be typed until those fields are `ui` elements or
  the editor changes.

- **M-10 (documentation, small; from FG5 and the lead, 17 Dec, after a red CI of our own making):**
  `include/funkgui/text/BundledFont.h` includes `<FunkGuiFonts.h>`, a header that exists only once the
  `FunkGuiFonts` target has been built (it is generated), and neither the header nor the README tells a consumer
  that takes FunkGui's headers without linking its targets to depend on that target. This repository's libraries do
  exactly that (they see FunkGui through include directories; the executable links it once), so a fresh tree
  compiled `ui/kit/gui/ProseFace.cpp` before the header existed: "'FunkGuiFonts.h' file not found" on all three
  platforms. A tree that is not fresh hides it. **Here:** `add_dependencies(tee_ui_kit FunkGuiFonts)` in
  `ui/CMakeLists.txt` (b70bf23e). The fault was ours; **wanted** is one sentence in `BundledFont.h` or the README's
  CMake section.

- **M-11 (build, small; from the lead reading CI's Windows log, 17 Dec; run 50118125679 on `9d04273`, FunkGui
  `4195214`, clang-cl):** FunkGui's own targets compile its sources with `_CRT_SECURE_NO_WARNINGS`
  (`cmake/FunkGuiTargets.cmake` line 366, PRIVATE to them); `FunkGui::core` hands the same sources to a consumer's
  target without it. So in our targets clang-cl warns `-Wdeprecated-declarations` in four of FunkGui's files:
  `src/core/Env.cpp` (40, `getenv`), `src/nojuce/WritePng.cpp` (163, `fopen`) and `src/panel/HeadlessHost.cpp`
  (513, `fopen`), all three already at 0.28.0 (`main`'s run 48679469673 prints them), and one new with 0.29.0,
  `src/media/Decode.cpp` (502, `_wfopen`). A consumer that builds with warnings as errors fails on them. **Here:**
  nothing new: FunkGui's sources have compiled without `-Werror` in our targets since 0.28.0 (`/WX-` per source,
  `app/CMakeLists.txt` line 42), so they are four lines in the log. **Wanted:** the definition on the interface, or
  a sentence saying a consumer adds it.

- **M-12 (the UI layer's styles; from UI-P1c, 17 Dec 20:03 UTC; FunkGui `4195214`, Linux x86-64; the lead looked
  for it in `include/funkgui/ui/` and the README and found none):** `funkgui::ui::Style` has no text transform
  (CSS's `text-transform: uppercase`). Our kit draws every label and button title in capitals at draw time
  (`ui/kit/widgets/Basic.cpp` line 80, `upper(title_)`), which is the application's look; a style sheet cannot say
  it, so `sheet.rule("button")` cannot make `button("Load build")` read LOAD BUILD. Smallest case: that rule and
  that button. **Here:** each View gives its labels in capitals itself and names each control in natural case with
  `.label(...)` so the accessibility tree does not shout (said in `ui/app/Sheet.h`'s header; UI-P1b's `GarageView`).
  **Wanted:** `Style::textTransform(upper)`, applied at paint, the element's text and its accessibility name
  unchanged.

- **M-13 (the UI layer, small; from UI-P1b, 17 Dec 20:37 UTC; FunkGui `4195214`, Linux, `HeadlessHost`; the lead
  read the sentences):** any element handler that runs rebuilds the whole View (`README.md` line 292: "any handler
  that runs makes the View build again"; `include/funkgui/ui/View.h` lines 20 to 21: build() runs on "any element
  handler that ran"), and a handler cannot ask for a repaint only. A live drawing
  that follows the pointer (GARAGE's compare plot, the present `ScopePlot` in a `canvas()`, its cursor under the
  pointer) therefore costs a build a move: ten pointer moves over the plot are ten builds (`ViewStats::builds` +10).
  Smallest program: a View with one `canvas()` whose `onMouseMove` only stores the position in a member the paint
  callback reads; `host.moveTo()` ten times. **Expected:** a handler can say "repaint only" (a flag on the event, or
  `requestFrame()` inside a handler suppressing the rebuild). **Here:** no workaround needed yet: in compare mode
  the View builds no cards, so a build is the bar, the plot's panel and the list of differences
  (`ui/views/garage/GarageView.cpp`, `compareBody()`); it would matter for DYNO's chart or any stage that is mostly
  a live drawing.

- **M-14 (the UI layer's hover help, small; from UI-P1c, 17 Dec 22:01 UTC; FunkGui `4195214`, Linux; the lead
  read the function):** `Element::tooltip` takes one string, and the element FunkGui makes for it is one text in a
  box (`src/ui/ComponentStyles.cpp` lines 288 to 293: `div().type("tooltip")...child(ui::text(text))`), so a
  style sheet can dress the box and that one text and nothing more. This application's hover help is two lines in
  two styles: a title in spaced capitals ("POWER") over a sentence in the prose face. No rule can make that from
  one string. **Wanted:** a tooltip given an `Element` (or a title and a body). **Here:** GARAGE's pilot shows the
  sentence alone tonight, listed as a difference in `docs/handoffs/ui-p1-garage.md`; the other way is the View's
  own help on its overlay (about 40 lines a View), not taken.

- **M-15 (the Canvas's text, small; from session V, 22 Dec; FunkGui `517c1de`; read in the source, no program run):**
  text can only be drawn level. `Canvas::text` (`include/funkgui/canvas/Canvas.h` line 45) takes a point, a `TextStyle`
  and an `Align`, and neither it nor `TextStyle` (`include/funkgui/text/TextStyle.h` lines 10 to 19) has an angle;
  `Canvas::textRun`, which draws a loaded face, is private and has none either. `README.md` line 664 lists "vertical text"
  under "Not there": documented, not a defect. Smallest case: a dimension down the side of a cylinder, "86.0 mm" along its
  line. **Wanted:** a run drawn at a quarter turn. **Here:** nothing built; the plan for interactive editing
  (`docs/plan/interactive-editing.md`, section 5) keeps every number level beside its line.
- **M-16 (the Canvas's lines, small; from session V, 22 Dec; FunkGui `517c1de`; read in the source, no program run):**
  no line can be dashed. `Canvas::segment` (`include/funkgui/canvas/Canvas.h` line 42), `polyline` (line 66), `arc` (line
  136) and `cubic` (line 146) are solid; the broken forms are `dotted` (line 68: a level track of dots one device px wide)
  and `arcDotted` (line 143: round dots along an arc). Only an SVG picture's stroke has a dash pattern
  (`include/funkgui/media/Svg.h` line 64). Smallest case: the outline a part had before a drag, dashed behind the part as it is
  now, or a dyno curve "before" dashed under the new one. **Wanted:** a dash length and a gap for `polyline` (and so for
  `segment`). **Here:** nothing built; the plan would draw such ghosts as short segments of its own, or as dots.
- **M-17 (`desktop::App`, small; from FP, 23 Dec; FunkGui `517c1de`; read in the source):** an application cannot time a
  frame's parts. `Group::turn` (`src/desktop/HostWindow.cpp` lines 460 to 542) waits, handles events, submits and calls
  `bgfx::frame()` inside one `App::pump()`, and `Window::Diagnostics` carries counts and a rate, no times. **Wanted:** in
  `Diagnostics`, the last turn's wait, events, submission and `bgfx::frame()` in ms. **Here:** the recorder
  (`app/FrameTimes.h`, filed as `fp-frame-times.patch`) reads times round `pump()`, in `beforeTick` and in the Panel's forwarder, and splits the end by
  bgfx's own stamps (`bgfx::getStats`); the wait and the events stay one figure.

## Read in FunkGui's files and not in the owner's brief (for the packages, not findings)
- FG0's check of the owner's brief against FunkGui's files (17 Dec, a scratch clone at `b9690f4`): (a) the diff of
  `cmake/FunkGuiDeps.cmake` between the pins is comments only (six hunks; the bgfx.cmake tag, the submodule commits
  and SDL's tag untouched); (b) the shader rules `cmake/TeeShaders.cmake` repeats are unchanged
  (`shaders/fs_custom_prelude.sc` and `varying_custom.def.sc` byte for byte; the same shaderc arguments and
  profiles; `shaders/` gained four files and lost none); (c) nothing of ours names a reserved `u_grad...` sampler.
- An `App` window delivers F1 to F12 and Insert to its Panel as keys; `DesktopHost` does not.

- The desktop host waits up to 100 ms on X11 (`SDL_SyncWindow`) after a resize it asked for; it now delivers dropped
  files, key releases and `KeyEvent::repeat`; frames are recorded again after a glyph-atlas rebuild.
- `funkgui_add_font()` now copies licence files without bgfx too (it did nothing before), and refuses an unknown
  argument.
- Inter is not embedded in the library: it ships only when a target asks (`funkgui_add_font(<target> INTER)`).
