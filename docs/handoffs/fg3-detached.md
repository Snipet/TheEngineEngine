# FG3: SCOPE in a window of its own (the design, for the lead before anything is built)

*Card FG3 of [fg-funkgui-029.md](../plan/fg-funkgui-029.md), 17 Dec 2026, on `claude/funkgui-029` at `753c742`
(FunkGui at the pin `b9690f4`). No code here: it waits for FG2's step (a) on the branch and the lead's answer. Lines
cited are at `753c742` and, for FunkGui, at `b9690f4`. What I **measured** is marked so; the rest I **read**.*

**Status (13:04 UTC): ACCEPTED by the lead** as the short below gives it, with the answers to the five questions
(at the end) and three additions (section 8). Building starts when the lead writes that FG2's steps (a) and (b) are
on the branch.

## Handoff (rule 6): FG3 on `claude/funkgui-029`, 17 Dec

**Done** (SCOPE in a window of its own beside the main one, over the same engine and document):
- `ui/app/Detached.{h,cpp}`: `DetachedWorkspace`, a second SCOPE over the frame's own context, a header with the
  status line, its own `needsDraw` key, the frame's Cmd/Ctrl Z, Y, F handed back, titled `SCOPE - <build>* -
  TheEngineEngine`. `AppFrame::makeDetached`; while detached, the frame's SCOPE is a card (Show, Bring back) and its own
  instance is not ticked. `FrameServices` gains `detach`, `detached`, `bringBack`, `showMain` (appended). SCOPE's OWN
  WINDOW shows only where `detach` is served (the application's window; no rig, no golden moved).
- `app/`: `Main.cpp` opens it with `App::open` (placed by `app/DetachedWindow.h`: another display, else beside the
  main window, else centred: M-2), raises it, closes it with the main window, its close button is BRING BACK; the
  `beforeTick` gate (D-3) is "any of our windows ticks", `shown.frame` still gated on the main window's ticking; a
  command key pressed in it raises the main window where its menu is drawn. `--detach ID`, `--detached-shot FILE`,
  `--detach-close-after N`. `build.yml`'s window-test count to 9 (that line only).
- Cases: `ui.detached.open`, `.rest`, `.keys`, `.build` (headless, two HeadlessHosts over one demo); `shell.app.cases`'
  `[detached]` (the raw route with a second window's id; the placement); `shell.window.detached` (Xvfb, 11.8 s, the
  default run: two windows tick and draw, the detached frame read back and judged under its header, closed after 30
  engine frames, the main window ticking on).
- Shown failing once each: `needsDraw` left at Panel's default (`.rest`); a window-id filter in `WindowEvents` (both
  key cases); the workspace's draw taken out of `DetachedWorkspace::draw` (`shell.window.detached`: "1 colours").

**Green, on the tree merged at `e3dae40`**: a fresh application tree (`-DTEE_BUILD_APP=ON`) built with no warning in
our code; `ctest --preset dev` 663 of 663; the window tests 9 of 9 (`-LE nightly`); `shell.app.cases` passed;
`scripts/lint.sh` clean. Measured (headless): a detached SCOPE costs what SCOPE costs in the frame (0.80 against
0.79 ms of recording a frame, 1280 x 800); the GPU and a real display's vsync not measured.

**Not done, not run:** the nightly window tests were not run with this change; no case minimises the main window
while the detached one ticks (the gate's new half: a `--minimise-after` run with `--detach` would show it, about 25 s,
nightly; say if wanted); placement on two real displays, macOS and Windows are the owner's and CI's to see. Seen and
left (the lead's answer 5): SCOPE's speed map is kept across a build load. FunkGui: no finding of my own.

**To look at** (the owner): SCOPE on the second monitor while driving; the main window's smoothness with both open
(FunkGui's several-window vsync is unrun on real hardware); where the window opens with one display and with two.



A small new Panel, `DetachedWorkspace` (`ui/app/Detached.h`, about 150 lines), owns a second `ScopeWorkspace` made
by SCOPE's registered factory over **the frame's own `WorkspaceContext`, by reference**. `app/Main.cpp` opens it with
`App::open(std::unique_ptr<Panel>, ...)` beside the main window, not parented to it (a parent keeps a window above
its own, which is wrong for a second monitor). The main window's rail keeps SCOPE, whose stage then says that SCOPE
is in its own window, with SHOW and BRING BACK (recommended; the alternative is question 1). A button OWN WINDOW in
SCOPE's tool row opens it, shown only where the shell serves it. Closing the main window closes it; closing it
changes nothing else. Nothing is remembered between runs in the first step.

## 1. What Panel hosts one workspace outside the frame

**A workspace already lives alone.** A `Workspace` is a `Board`, i.e. a whole-window Panel that keeps its items and
drawing to its stage rect (`ui/app/Workspace.h:443`, `Workspace.cpp:24-45`); SCOPE's own tests host it on a
`HeadlessHost` with `place({0, 0, w, h})` and no frame (`tests/ui/views/ScopeTests.cpp`, `ScopeRig`). Its hover
help is its Board's own `Tooltip` (`Board.h:107`), drawn by itself. So the host Panel is thin. Three choices:

- **(chosen) a new small Panel around one Workspace.** `DetachedWorkspace(WorkspaceFactory, WorkspaceContext&)`:
  makes the workspace, gives it the window under a header of 28 px (the workspace's title, the build's name with
  `*` when unsaved, and the first line of `AppServices::status`, so a second monitor says why the plots stopped),
  calls `shownChanged(true)` when opened and `false` when closed (`Workspace.h:492`), turns Tab's wrap back on
  (`Workspace.cpp:22` turns it off for the frame; `Board::setTabWraps`, `Board.h:94`). It answers `needsDraw()` from
  a key, as the frame does (`AppFrame.cpp:2110`): the workspace's `drawKey()`, its shown items' keys, its tooltip's,
  the units' revision, the header's text and the size. This is required, not tidiness: `Panel::needsDraw()`
  answers true by default (FunkGui `include/funkgui/panel/Panel.h:88`), so a host Panel without it records a frame
  at every idle tick. `wantsFullRate()` is the frame's rule (`AppFrame.cpp:2068`): the workspace `moving()`, or the
  engine cranking or running.
- **A second `AppFrame`, cut down: no.** The frame ticks shared things (`dyno_->tick(dt)`, `AppFrame.cpp:1999`; the
  library; the assistant's question queue) and owns a `Selection` and a context of its own (`AppFrame.h:328`). A
  second one would tick the dyno twice a turn and split the selection.
- **The frame's own SCOPE moved into the window: no.** The frame's panes, `show()` and `shownChanged` assume it owns
  every workspace for its life (`AppFrame.cpp:719-739`); lending one out is the riskier change for nothing gained.

**Shared by reference** (the whole context, `frame.workspace(i).context()`, `Workspace.h:497`, which the frame owns,
`AppFrame.h:328`): the document (fields, undo), the telemetry and its `Live` handle cache, the Scope source
(`SimScope`, a snapshot read: `HostSources.cpp:207-226`; two readers take the same newest copy), the dyno, the units,
the selection (SCOPE selects nothing), `AppServices`, `FrameServices`, the library, `ask`. **Its own**: the second
SCOPE's view state (FREEZE, LOG P-V, the plots chosen), its spectrum and the speed map it has filled, its tooltip and
its keyboard focus. **The theme**: both windows follow `UiPreferences` (`WindowOptions::themeIndex = -1`, App.h:83);
SETTINGS' Graphite and Paper set that preference (`AppFrame.cpp:335`), so both change together; a `--theme` given
pins both alike (`Main.cpp:449`). **Zoom**: the application passes no zoom steps today, so neither window zooms.
**Keys**: the driving keys reach the car from either window, because `rawEvent` sees every SDL event before App
routes it (App.h:147-149; `Main.cpp:494`, `app/WindowEvents.h`): one can drive with the SCOPE window in front, which
is the point. SCOPE has no text field, so `keysToText` (the frame's) needs nothing new.
**M-6** (ids of a hosted Panel) does not bite: the window's Panel is the workspace alone, its kit ids below 2^28, with
no `Panes` tag (`Panes.h:60`), and App mirrors no accessibility (App.h:231-232).

## 2. What happens to it when ...

- **The build changes** (a load, File New, undo): the same document object; SCOPE reads the layout from it each
  frame (`ScopeWorkspace.cpp:403`) and follows. Its speed map is kept until CLEAR MAP, as the frame's SCOPE does
  today (nothing clears it on a load); clearing both on a load is a separate, small change (question 5).
- **The engine is recompiled** (QUALITY, or a load that compiles): the `SimHost` and the sources are the same objects;
  while it compiles the telemetry reads NaN and `SimScope::find` -1 (`HostSources.cpp:186-190`), so each plot draws
  empty with its line saying what is missing, as in the frame. Nothing to do. (Read, not run.)
- **The engine stops** (a check stopped the program): the plots stand still, the LIVE lamp says STILL
  (`ScopeWorkspace.cpp:953`), and the header shows the status line's first line, which begins `error:`.
- **The main window closes** (as built; the design said `Shown::panelGoing` would close the detached window, and
  the code does not: REV's finding 19c, corrected 17 Dec): the main window's `onCloseRequested`, once it closes,
  closes the detached window too (`app/Main.cpp`), as does the CLOSE ANYWAY path and the end of a machine's run. The
  detached Panel, which holds the frame's context, is then destroyed with the App, and `shown` (the frame) is declared
  before `app` in `run()`, so the App goes first. That order is pinned: the frame counts the Panels made on its
  context (`AppFrame::makeDetached`'s token) and its destructor aborts, saying why, if one is still alive; swap the two
  declarations and every run with a detached window ends in that abort (the window tests judge the exit code). Shown
  with the test rig's own order swapped (`TwoWindows`: the frame destroyed before the detached Panel).
- **It is closed itself**: `Window::close()`; the App destroys the Panel at the next turn's start (App.h:27-37);
  `shownChanged(false)` stops its Scope reads (a reader that stops asking lets the host stop copying after about half
  a second, `Workspace.h:106`); the main SCOPE's stage goes back to the workspace. A closed `Window*` is checked
  against `app.windows()` before use, as Notes does (`main.cpp:61-64`).
- **It is minimised**: FunkGui does not tick it (`HostWindow.cpp:90-92`), so it reads nothing.
- **Does the main window still show SCOPE?** Recommended: the rail's SCOPE stays, and while detached its stage is a
  card: "SCOPE is open in its own window", SHOW (`Window::raise()`, App.h:192) and BRING BACK (closes it and shows
  SCOPE here). One SCOPE at a time: no second FFT, no two FREEZE states to confuse. The other way is question 1.

## 3. How it is opened and closed, and where it opens

- **Opened** by OWN WINDOW in SCOPE's tool row (`ui/views/scope`, beside FREEZE, `ScopeWorkspace.cpp:97`), which calls
  a new `FrameServices::detach(id)` (`std::function<bool(const std::string&)>`; empty: the button is not shown, so
  `tee-headless`, the rigs and the reference's panel see nothing). Also `--detach scope` on the command line, for
  tests and for the owner. **No key** in the first step: card FG4 binds keys, and nothing is bound without the
  lead's word (question 2). No menu: the application's menus are drawn inside the main window (F2, F9) and the system
  menu bar is not FunkGui's (README line 794).
- **Closed** by its close button, by BRING BACK, and with the main window.
- **Where (finding M-2: App centres a window or puts it where told, App.h:93-98)**: with two displays or more
  (`SDL_GetDisplays`, and `SDL_GetDisplayForWindow(main->sdlWindow())`), centred on the first display that is not
  the main window's (`WindowOptions::display`); with one, to the right of the main window where it fits in that
  display's usable bounds (`positioned`, x and y), else centred. A Linux window manager may place it otherwise.
  Size 1280 x 800 logical px: SCOPE shows all six plots on a stage of 1000 x 640 or more and only three below
  (`ScopeWorkspace.cpp:830`), so the window is where the owner gets all six beside a frame that shows three.

## 4. Threads

Unchanged: one thread. App guarantees everything is the main thread's (the process's main thread on macOS and
Windows) except `App::post()` and `App::requestFrame()` (App.h:47-48). A turn calls `beforeTick` once if any window is
due, then ticks and draws each due window in the order they opened, then calls `bgfx::frame()` once
(`HostWindow.cpp:441-522`; App.h:19-25). So the detached Panel runs on the same thread as the frame, after it in the
same turn, after `engine.frame()` has made the newest block's telemetry current (`Engine.cpp:84`): no lock is
added, and the shared context stays single-threaded as `Sources.h` says.

**One change this forces in FG2's code (finding D-3):** FG2 (a) gates our `beforeTick` to return at once unless the
main window ticks. With two windows the engine's frame must run while either ticks (the SCOPE on the second monitor,
the main window minimised), so the gate becomes "any of our windows ticks". The frame's own work in that hook
(`shown.frame`: the bake's tick, the assistant) stays gated on the main window, so `AppFrame::waitingOn()`'s "the
window is minimised" (`AppFrame.h:426`) stays true. The wake test (main minimised, nothing detached) is unchanged.

## 5. Cost

**Measured** (a scratch case, not committed: the frame and a second `ScopeWorkspace` over the frame's context, each on
its own `HeadlessHost`; U1's demo engine running at t = 4.6 s; 1280 x 800; 240 frames; medians of `tick(1)` plus
`draw()`, the CPU's recording only; this container, Xeon 2.3 GHz, Linux, clang, `--preset dev`):

| | density 1 | density 2 |
|---|---|---|
| main window alone, on DRIVE | 0.062 ms | 0.064 ms |
| both: main on DRIVE + detached SCOPE | 0.085 + 0.804 = 0.89 ms | 0.082 + 0.792 = 0.87 ms |
| main window alone, showing SCOPE | 0.786 ms | 0.787 ms |

So a detached SCOPE costs what SCOPE costs in the frame (8,845 prims a frame against the frame's 5,745 on DRIVE),
and the frame on DRIVE does not get dearer. **Not measured**: the GPU's work for a second window (a framebuffer of its
own, App.h:5; no GPU here), and its rate on a real display.

**The rest rule with two windows.** Each window keeps its own cadence (full rate while its Panel wants it, 12 a second
otherwise, an unchanged frame not drawn: README "The loop"). An idle detached window is ticked at 12 Hz and draws
nothing if, and only if, its `needsDraw()` says so (section 1). **Measured**: with the demo's engine off, the detached
SCOPE answers `moving()` false and `wantsFullRate()` false; its draw key stayed the same over 60 ticks in one run and
moved in another after the pointer was moved off it, which I have not explained: the build's at-rest case pins it.
(In the same scratch rig the frame on DRIVE kept `needsDraw()` true at rest, with or without the second host ticking,
while `frame.idle` on its own rig passes: a difference of rigs I did not chase; nothing of the second window.)
While the engine runs, both windows run at full rate, as the main one does alone today.

**Vsync with two windows (read only):** vsync paces the primary window's swap chain; one `bgfx::frame()` serves both
(`HostWindow.cpp:60-68`); at full rate a window is due at once after a vsync-paced frame (`HostWindow.cpp:850-858`),
so both should fall into the same turns. FunkGui's README lists "vsync's pacing with several windows" among what waits
for a person at a real machine (line 797). The owner's to look at: the main window's smoothness while driving with
SCOPE open on the second monitor; the run prints both windows' `diagnostics()` at exit for it.

## 6. The tests

**Headless** (`tests/ui/views/DetachedTests.cpp`; two `HeadlessHost`s over one demo, as the scratch case did): the
detached SCOPE live off the frame's demo engine and showing all six plots at 1280 x 800; a units change in the
frame's settings moves the detached window's key; at rest its `needsDraw()` is false after a settle and stays false
for 60 ticks (shown failing once with the key left out); the frame's SCOPE shows the card while detached and the
workspace again after BRING BACK; a build loaded in the frame reaches the detached facts (cylinders, firing order).
(As built: the frame going first is refused by an abort, above, not survived.)

**On Xvfb** (`tests/shell`, beside the six window tests): `shell.window.detached`: the application with
`--detach scope --script window.txt --frames 60 --shot <main> --shot-detached <scope>`: both windows ticked at least
60 times (their `diagnostics()`), the script's checks passed, the detached picture written by `Window::writePng`
(App.h:207) and not of one colour; a script line closes the detached window halfway and the main window's ticks go on
rising. Run six times for flakes (the queue's `shell.window.edits` has three modes).

**What FunkGui's limits mean here:** no popup leaves its window (App.h:50-52), so a menu opened by F2 or F9 with SCOPE
in front opens in the main window (`WindowEvents` takes those keys for the whole application): accepted, said in the
manual. Xvfb has one display, so the second-display placement is not tested anywhere but by the owner. Several-window
vsync and window positions on macOS and Windows are not run on real hardware by FunkGui either (README line 797);
CI's macOS and Windows "Run the application" can print both windows' diagnostics but proves no pacing.

## 7. The smallest first step, and what waits

**First:** SCOPE only; OWN WINDOW and `--detach scope`; placed as in section 3; the card in the main SCOPE with SHOW
and BRING BACK; closes with the main window; not remembered; no key. In files: `ui/app/Detached.{h,cpp}` (new, about
150 lines), `FrameServices::detach` and the frame's card (about 40 lines in `ui/app`), the button (about 15 in
`ui/views/scope`), `app/Main.cpp` (the open, the placement, the close, the `beforeTick` gate, the two options, about
80), the cases above (about 200).

**Later:** DYNO detached (it needs the inspector for its run's plan, which is the frame's: a bigger step; any
workspace generally after that); the detached window's place, size and open state remembered (beside the units in our
settings file, `Main.cpp`'s `now`), F11 full screen in it (FG4); a key; the speed map cleared on a load (in both).

## 8. Added at the lead's asking (13:04 UTC)

**(i) Keys act whichever of our windows has the focus.** Two routes, each checked:

- *The raw route* (`Main.cpp:494`: `rawEvent`, then `app/WindowEvents.h`: the window's commands, the audio device,
  the driver). App calls `rawEvent` with every SDL event before it routes the event by its window id (App.h:147-149;
  `HostWindow.cpp:464` calls `rawEvent(e)` before `:486` asks `SDL_GetWindowFromEvent`). Nothing on this route reads the window
  id: `grep -rn windowID app/ shell/` finds none; `WindowCommands::event` (`WindowCommands.cpp:95-110`) and
  `input::SdlInput::handle` (`shell/input/SdlInput.cpp:112-113`) look at the key alone. So a driving key, F2, F9 and
  Cmd/Ctrl with N, O or S pressed while the SCOPE window has the focus act exactly as from the main window, with no
  change. The menus F2 and F9 open are drawn in the main window (FunkGui's menus never leave their window, and
  `commands.attach` names the main one): the build raises the main window when a command opens a menu from a key
  pressed in the detached one (`Window::raise()`), so the menu is seen.
- *The frame's own shortcuts* go by the Panel route, to the focused window's Panel only: `AppFrame::key`
  (`AppFrame.cpp:2174`) takes Cmd/Ctrl-Z (undo; Shift: redo), Cmd/Ctrl-Y (redo) and Cmd/Ctrl-F (the inspector's
  search), and Escape (the card on the picture). `DetachedWorkspace::key` gives a key to SCOPE first and does with
  what is left what the frame does: Z and Y call the same `FrameServices::undo` and `redo`; F raises the main window
  and opens its search (`AppFrame::openInspectorSearch`); Escape does nothing there (no card).
- *The cases*: in `tests/shell/app` (beside `KeysTypingTest.cpp`, which already sends real SDL events through
  `WindowEvents`): a key-down and key-up of the throttle, F9, and Cmd/Ctrl-S, each in an event naming a second
  window's id, act as with the main window's id (the throttle sent, the menu asked, the save asked), shown failing
  once with a window-id filter put in. In `tests/ui/views` (headless): Ctrl-Z and Ctrl-Y given to the detached Panel
  undo and redo the document's last step; Ctrl-F asks the main window's search. On Xvfb, the two-window test below
  focuses the SCOPE window, sends the throttle through SDL, and requires the engine to rev.

**(ii) The window itself.** Its close button is BRING BACK: `onCloseRequested` closes it with no question (SCOPE
holds nothing unsaved) and the frame's SCOPE is live again; the frame stays on whatever workspace it shows. Its title
is `SCOPE - <build name>* - TheEngineEngine`, matching FG2's `<build name>* - TheEngineEngine` for the main one: the
`*` while the build has unsaved changes (`FrameServices::unsaved`), set through `HostServices::setWindowTitle` when the
name or the mark changes (checked once a tick, written only on a change). The header inside the window then carries
only SCOPE and the status line's first line.

**(iii) The window test.** `shell.window.detached` (above, section 6), in the default run if it takes under about
15 s on this container (it is one launch with 60 frames of two windows; the six of today take about 35 s together:
`build.yml`'s comment above the window-tests step), else nightly and said so. In my push, the count line of
`build.yml`'s window-tests step moves to 8 (FG2 moves it from 6 to 7 for its own test): that line only, and the
"six" in its comment left to whoever owns the comment.

## Questions for the lead (answered 13:04 UTC)

The lead's answers: **1** the card, as recommended: SHOW raises the window, BRING BACK closes it and SCOPE is live
in the frame again; one live SCOPE at a time. **2** no key: an action on SCOPE's stage only; FG4 binds nothing for it.
**3** the `beforeTick` gate is mine, in my first commit after FG2's (a) and (b): "any of our windows ticks", with
`shown.frame` still gated on the main window, one predicate, D-3 still named in its comment; the lead tells FG2.
**4** yes: `detach(id)` and `detached(id)` appended to `FrameServices`, nothing renamed. **5** no: the speed map on a
load stays as it is; it is SCOPE's owner's question. I saw that it is kept across a load (nothing in
`ScopeWorkspace.cpp` clears it but CLEAR MAP, `:101`, `:322`) and leave it.

The questions as asked:

1. While detached, does the main window's SCOPE show the card (recommended: one SCOPE at a time), or a second live
   SCOPE of its own (about 0.8 ms of recording a frame more, measured, and two FREEZE states)?
2. A key to detach and bring back? (FG4's to bind; I bind none.)
3. `app/**` is FG2's and FG3's both. Who makes the `beforeTick` gate "any window ticks" (FG2's code from step (a))?
   I would make it, in FG3's first commit, after FG2 (a) and (b) have landed.
4. `FrameServices` gains `detach` (and the card needs to know it is detached: a second function `detached(id)`).
   It is in `ui/app/Workspace.h`, mine to change by the card; say if you would rather it went elsewhere.
5. The speed map on a load: kept as today (in both windows), or cleared (a separate small change to SCOPE)?

No FunkGui finding of my own so far: D-3 and M-2 above are FG2's and the lead's.
