# FunkGui 0.29.0 in TheEngineEngine: the cards (FG0 to FG6, and phase 2's UI-P1)

*The lead, 17 Dec 2026. The owner asked for it that day ("I want TheEngineEngine to start using the large update
FunkGui has just received"), in phases: 0, move the pin and change nothing else; 1, the host-level gains with the
interface as it is; 2, the UI layer, which is NOT started before the owner has answered a proposal (FG6). Read
[01-rules.md](01-rules.md) sections 1 to 6 first: it stands as written.*

## What is true of every FG card

- **THE BRANCH RULE BELOW ENDED ON 21 DEC (the lead, 18:28 UTC).** FunkGui's pull request 39 merged on 21 Dec; the
  trial was re-pinned to FunkGui's `main` (517c1de) and the lead merged it back: since 15:19 UTC `main`, the working
  branch `claude/awesome-gates-ntdb58` and `claude/funkgui-029` were one commit (4da3ea64), and `claude/funkgui-029`
  now rests as the trial's record. **From then an FG or UI-P1 package's branch is the working branch, like every
  other package's: it pushes there, on the lead's word for each push, never to `main`, no pull request.** The
  reason the old rule gave (a pin on a pull request's branch must not reach `main`) no longer holds. Everything
  else in this section stands.
- **The branch is `claude/funkgui-029`** (the trial branch, cut from the integration branch on 17 Dec). Push there and
  nowhere else: never to `main`, never to `claude/awesome-gates-ntdb58`, no pull request. Before every push:
  `git fetch origin claude/funkgui-029 && git merge --no-edit FETCH_HEAD`, then build, then push. The trial pin must
  never reach `main`: the commit it names is on a pull request's branch and would stop being reachable if that pull
  request were squashed. The lead merges the trial branch back when FunkGui's pull request 39 is merged and the pin
  names a commit of FunkGui's `main`.
- **FunkGui is read-only** (rule 1). Its source at the pin is `${TEE_DEPS_DIR}/src/funkgui-<version>/` after a
  configure: read `CHANGELOG.md` (the v0.29.0 entry, "Changes for a consumer" first), `README.md` ("The UI layer",
  "Windows", "Testing an application", "Using FunkGui from CMake", "What was run where"), `examples/app/`, and the
  headers you use: their comments are the reference.
- **A finding is a message to the lead at once**, never a local patch of FunkGui: FunkGui's commit, the platform, the
  smallest program or test that shows it, what you expected, the workaround you took here and where it sits so that
  it can be removed. Say its kind: **R** a regression against 0.28.0 (a golden that moved, a signature that no longer
  compiles); **D** a defect in something new; **M** a missing piece that made you keep or write code of our own. The
  lead keeps `docs/handoffs/funkgui-0.29-findings.md`.
- **No golden is re-blessed to make a test pass.** A golden that moves because of the pin is a finding: stop and
  report it. A golden that moves because of an intended change of ours (FG5's face) is regenerated with one line of
  reason per group in the handoff.
- **Landing means green**: your package's tests and the whole default tier on a freshly merged tree
  (`ctest --preset dev`), `scripts/lint.sh` clean; then CI on the three platforms judges the push, and a red job is
  fixed forward at once by whoever's push it was (never skipped, never re-run to get green). Push at steps that
  stand alone, not every commit: each push cancels the run before it.
- **Say what ran where.** Frames by the software rasteriser; the window on Xvfb with Mesa's software Vulkan
  (`scripts/xvfb-run.sh`); macOS and Windows only on CI's runners. CI's "Run the application" step may fail on
  macOS and Windows without failing the job: read what it printed, not its colour.
- **Handoff**: at most 40 lines to the lead and the same in `docs/handoffs/<card>.md` (rule 6), with the findings
  and every workaround by file and line.

## FG0 (phase 0): move the pin, change nothing else

**OWNS:** the `funkgui` pin in `cmake/TeePins.cmake`; the stand-alone pin in `ui/CMakeLists.txt` (lines 39 to 53);
the three switches in `ui/kit/gui/GuiItems.cpp` (lines 711, 859, 1472: nothing else in that file); the test rigs
under `tests/ui/**`, `tests/shell/**` and `tests/assistant/**` for the `rejected` check; the licence lines of
`.github/workflows/build.yml`'s pack step only if item 6 shows them wanting; `docs/handoffs/fg0-pin.md`.
`cmake/TeeShaders.cmake`, `shell/cmake/TeeGpu.cmake` and `TeeSdl.cmake` are yours only if item 3 proves a change is
needed, and then you say so before making it.

**The goal:** this repository builds and passes exactly as it does now, on FunkGui at
`b9690f44d192bc17934d5cf3368b8760b49552a1` (pull request 39's head on 17 Dec; if the head moves, the lead says when to
follow). What the lead saw in a scratch tree (Linux, clang, `--preset dev`, 17 Dec): the configure passes; ONE file
fails, `ui/kit/gui/GuiItems.cpp`, on `-Wswitch` at its three exhaustive switches over `funkgui::Key`; with a
`default:` in each, everything builds and `tee-ui-tests all` (0 of 76 failed) and `tee-view-tests all` (0 of 176)
pass with no golden touched. Start from there; do not take the lead's word for it.

1. **The pin.** `COMMIT b9690f44...`, `VERSION 0.29.0-b9690f4` (the version names the clone's folder in the cache, so
   0.28.0's stays), and a comment that says what the present one says of itself plus: a TRIAL pin, pull request 39's
   head, not on FunkGui's `main`; on `claude/funkgui-029` only; re-pinned to the commit of FunkGui's `main` when the
   pull request is merged. `ui/CMakeLists.txt`'s own pin (still `b7bc1cd`, version 0.27.0: it "must be moved with"
   the root's and was not at 0.28.0) moves to the same commit; say whether `ui/` configured alone still builds, and
   if that route is long dead say so rather than mend it.
2. **The three switches** get `default: return false;` (the lead's ruling: FunkGui appends keys from now on, and a
   key a widget does not use is not that widget's business). Nothing else in the file.
3. **Check the briefing's claims against FunkGui's files**, each with the command and its output in your handoff:
   `git diff 19d06ab b9690f4 -- cmake/FunkGuiDeps.cmake` (comments only: same bgfx.cmake, submodules, SDL 3.4.20);
   the shader rules `cmake/TeeShaders.cmake` repeats are unchanged between the pins (the compile command, the
   profiles, the prelude and the varying files byte for byte); no shader of ours declares a sampler named
   `u_gradRect` ... `u_gradCol` (FunkGui reserves seven exact names, `src/gpu/ShaderLibrary.cpp`).
4. **The proof is our own goldens.** `tee-ui-tests all`, `tee-view-tests all`, `tee-ui-build-tests all`, then
   `ctest --preset dev` whole: the same count as on the base, 0 failed, and `git status` showing no file under
   `tests/ui/**/golden` changed. A golden that moves is a FunkGui regression or one of its two behaviour changes
   (a non-finite number or text at 0 px now records nothing): find out which and report it; adopt nothing.
5. **`rejected == 0` on every frame.** Wherever a rig records or fingerprints a frame (the three UI test programs,
   the shell's frame tests, the assistant's view test), it also requires `PrimList::rejected == 0`, in the rig, so
   that every present and future case has it. One case of its own shows it bites: a widget that hands the Canvas a
   NaN is counted, draws nothing, and fails the rig's check. If a present frame has `rejected > 0`, that is a fault
   of OURS that 0.28.0 drew as garbage: name the widget and the call; do not hide it.
6. **The application tree** (`-DTEE_BUILD_APP=ON`, as `.github/workflows/build.yml`'s "Build the application"
   configures it; the bgfx and SDL clones and the prebuilt shaderc are in the deps cache): it builds; list the
   warnings that come from FunkGui's and the vendored sources by file and count (they are not errors here:
   `app/CMakeLists.txt`'s `tee_app_gui` appends `-Wno-error` to each of FunkGui's sources; check that the new
   sources are in that list and none is a generator expression) and say that none is in our code. Then the window:
   `ctest -R '^shell\.(window|probe)\.' -LE nightly` (six tests) and the nightly window tests, on Xvfb. The new host
   waits up to 100 ms on X11 after a resize it asked for, and `shell.window.edits` is a known flake (the queue,
   11 Dec: three modes): run it six times at the old pin and six at the new and give both counts with the failing
   lines. Build the package as CI's pack step does and list `licences/`: `stb-LICENSE.txt` and
   `nanosvg-LICENSE.txt` should be there through `funkgui_add_font` with no change of ours; if they are not, the
   pack step's lines are yours.
7. **Build time and size.** With the compiler cache off (`CCACHE_DISABLE=1`), `-j3`: a clean build of
   `tee_ui_test_funkgui` and of `TheEngineEngine` at the old pin and at the new, wall and CPU seconds; the size of
   the `TheEngineEngine` binary at both.
8. **CI.** Push the pin, the switches and the rigs when item 4 is green. Read the run on `claude/funkgui-029` job by
   job; on macOS and Windows quote what "Run the application" printed. When the fast tier is green on the three, one
   commit with `[soak]` on a line of its own (the handoff page will do) for the nightly window tests, and read it.
9. **Then FG1**, in the same session.

## FG0b (phase 0, split from FG0 on 17 Dec so that the proof finishes sooner): the application tree's measurements

**OWNS:** `docs/handoffs/fg0b-app-tree.md` only. It changes no code. (FG0's items 6 and 7 are this card's; FG0
keeps items 1, 3, 4, 5 and 8.)

On the trial branch's tip (the pin is `cbda3525`) and on the commit before the pin (`2fb44b2f`'s code, FunkGui
0.28.0), each in its own build tree:

1. **The application tree** (`-DTEE_BUILD_APP=ON`, as `.github/workflows/build.yml`'s "Configure the application"
   does): it builds at both; at the new pin list every warning by file and count and say whether any is in our code
   (the lead's scratch build log had none at all: say whether warnings are simply not shown for those sources, and
   by which flag); check that every source FunkGui's three libraries carry is in `tee_app_gui`'s "not an error" list
   (`app/CMakeLists.txt`) and that none is a generator expression.
2. **The window on Xvfb:** `ctest -R '^shell\.(window|probe)\.' -LE nightly` (six) and the nightly window tests
   (six) at both pins; then `shell.window.edits` six times at the old pin and six at the new, with every failing
   line (the known flake: `docs/plan/integration-queue.md`, 11 Dec; FG2 saw 1 of 6 at the new pin, line 28).
3. **Build time and size**, compiler cache off (`CCACHE_DISABLE=1`), `-j3`, nothing else running: a clean build of
   `tee_ui_test_funkgui` (the dev tree) and of `TheEngineEngine` (the application tree) at each pin: wall and CPU
   seconds, the number of compile steps, and the size of the `TheEngineEngine` binary (and stripped) at each.
4. **The package's licences:** build the package as CI's pack step does and list `licences/` at both pins (expected
   at the new one: `stb-LICENSE.txt` and `nanosvg-LICENSE.txt` added, nothing else changed).

Message the lead as each item is done, with the commands; the handoff page at the end.

## FG1 (phase 1; its own session since 17 Dec 13:00): the tests use what the new host gives

**OWNS:** the test rigs and cases under `tests/ui/**`, `tests/shell/**`, `tests/assistant/**`.

**Corrected by FG1 on 17 Dec (the lead checked it):** the tests already press keys through the host: about 212 lines
call `HeadlessHost::keys()`, 80 directly and the rest through two copies of a helper `typeKeys`; 16 lines build
`KeyEvent`s by hand. What is true is that nothing reads `log.keysIgnored`, so a key a test mis-names is caught by
nothing. Give the rigs one way to press keys from a string (`keys()`, with FunkGui's documented grammar) and one
to type text (`type(utf8)`), each requiring `log.keysIgnored == 0` after it, and move the hand-built key sequences
onto them where the meaning is the same (leave a case that needs a field `keys()` cannot set). Add one case that
types non-ASCII text (`"é°→"`) into the frame's text fields and reads it back whole, or names where it is lost (FG5
needs the answer). Each new requirement is shown failing once.

## FG2 (phase 1): the application on `funkgui::desktop::App` and `Window`

**OWNS:** `app/**`, `tests/shell/**`, the window's parts of `shell/**`, `docs/manual/` for what an owner sees
changed; the artifact lines of `.github/workflows/build.yml` for step (d), said to the lead before the change.

Read `docs/handoffs/b-window-ticking.md`, `b-run-wake-ci.md`, `b-owner-mac-wake.md`, `k-window-fast.md` and
`w1-b-shell.md` first: when the window ticks, wakes and rests was hard-won, and every step below keeps it. Today:
one `DesktopHost` (`app/Main.cpp`, its options and its `rawEvent` and `beforeTick` hooks), `host.run()` or
`host.pump()` loops in scripted runs; the compile worker's result polled once a frame (`app/Engine.h`); the
assistant waking the main thread with an SDL user event (`app/AssistantWake.h`). Four steps, each landing alone:

- **(a) The same application on `App` and one `Window`**, nothing else changed: the six window tests and the
  nightly ones pass unchanged, a scripted run gives the same lines. Compare `DesktopHost::Options` with `AppOptions`
  and `WindowOptions` field by field first; anything `App` cannot do that we use is a finding (M), and that part
  stays as it is.
- **(b) `post()`**: the compile worker's result and the assistant's wake reach the interface thread by `App::post`
  where that is simpler than what we have, keeping the order of a tick that the tests rely on. A case: a result
  posted from a worker reaches a resting window without waiting for an unrelated event. An idle window still draws
  nothing (the wake tests).
- **(c) The window as a desktop window**: its title names the build and marks unsaved changes
  (`HostServices::setWindowTitle`); closing with unsaved changes asks (a close veto and the frame's own dialog; say
  first what happens today); a build file dropped on the window opens as File, Open does; `App::preferencesPath()`
  beside our own preferences path (never move an owner's file: report the difference). Each with a case.
- **(d) What the GPU drew**: `Window::writePng` behind a `--screenshot <file>` option, kept by CI as an artifact from
  each platform's "Run the application" (the first pictures of this application from a real Metal and a real
  Direct3D device: until now every picture is software); and a resize sweep as the examples' `--resize-sweep` does,
  as a window test on Linux, with FunkGui's resize trace (`FUNKGUI_RESIZE_TRACE` under our `TEE_` prefix) kept from
  the macOS run. A picture that shakes or stretches while resizing on a real Mac is the owner's to see: say what to
  look at.

## FG3 (phase 1, after FG2 (a)): a detached window

**OWNS:** `ui/app/**` (the action), `ui/views/scope/**`, `app/**` for the second window; cases under `tests/`.

SCOPE in a window of its own beside the main one, over the same engine and document (the second monitor while
driving). A short design to the lead first (`docs/handoffs/fg3-detached.md`): what Panel hosts one workspace outside
the frame, what it shares (the live telemetry, the selection, units, the theme and zoom) and what happens to it when
the build changes, when the engine is recompiled, and when the main window closes; how it is opened and closed (an
action in the frame, a key); what a test of two windows looks like on Xvfb and headless; and what it costs a frame
when both windows show. **Started 17 Dec 13:00 for the design alone: nothing is built before FG2's step (a) is on
the branch and the lead has answered the page.** Read FG2's messages in its handoff (`docs/handoffs/fg2-*.md` when
it exists) for what `App` and `Window` turned out to be: findings D-3 and M-2 of
`docs/handoffs/funkgui-0.29-findings.md` are from it.

## FG4 (phase 1): keys

**OWNS:** `ui/kit/gui/GuiItems.cpp`, `ui/kit/gui/GuiPanel.*`, `ui/kit/widgets/Basic.cpp`, key handling in
`ui/app/**`; cases under `tests/ui/**`. Base on FG0's commit (it touches three lines of `GuiItems.cpp`).

- **Key releases.** `GuiItems.cpp`'s momentary press holds a key down by a timer (`kKeyHold`: "FunkGui sends no
  key's release"). 0.29.0 sends it (`Panel::keyUp`): the press ends at the release. Keep the timer only for a host
  that sends none, and say which do. If `HeadlessHost` cannot send a release, that is a finding (M) and the case
  says how it stands in.
- **`KeyEvent::repeat`.** A toggle or a button acts once on a held key; a stepper may repeat. Say what each kit
  widget does today under a held key and what changes.
- **F1 to F12, Insert.** F1 opens the help of what has the focus (the hover help's text); F11 is full screen once
  FG2 (a) has landed (the Window's own call). Nothing else is bound without the lead's word.
- `HostServices::dpi()`: say whether anything here wants the number (the Canvas already draws at the display's
  scale); bind nothing for its own sake.

## FG5 (phase 1): a proportional face and UTF-8 for prose

**OWNS:** `assistant/view/**`, `tests/assistant/**`, the kit's text styles (`ui/kit/gui/Style.h`, `Looks.*`) for a
prose style, `app/Window.cmake` (the font and its licence in the package), the goldens of the screens that adopt
the face (regenerated, each group with its reason).

A page to the lead BEFORE building (`docs/handoffs/fg5-fonts.md`, its first section): which texts go proportional
(the assistant's chat first: it is prose from a model and from a person, and may hold any Unicode; then help texts
and a build's notes) and which keep the bundled monospaced face (every figure, every gauge, every table: their
pixels do not move, and their goldens prove it); the face (`funkgui_add_font(TheEngineEngine INTER)` ships Inter's
Latin subset and its OFL file: say what happens to a character outside it, and what FunkGui's fallbacks need); how a
headless test loads the face; what `TextStyle::font` costs a frame. Then build it: the chat and the helps in the
prose style, text from the model shown whole or replaced by a named mark and never dropped silently, the licence in
the package, and the cases.

## FG6: the phase 2 proposal (a study: no code in this repository)

**OWNS:** `docs/plan/fg-phase2-proposal.md`.

The owner decides phase 2 from this page, so it answers section 5 of the owner's brief on the code as it is, which
the brief's first reading got partly wrong: there are three `.gui` files here (`sim/ref/panel.gui`,
`shaders/fx/fx.gui`, `tests/ui/panels/kinds.gui`); no file under `ui/views/` (82 files, 23,484 lines) uses
`GuiPanel` or `GuiLayout`; the screens are C++ `Workspace`s that lay themselves out by hand and draw on the Canvas
with the kit's widgets (`ui/kit/widgets`, 3,751 lines) and `look::`; `ui/kit/gui` (11,785 lines, 36 files seeded
from TestingPlayground) serves the reference panel, and lends `Items.h`, `Style.h`, `Tooltip`, `Scroll` to the
frame, the widgets and the assistant's view. Check those figures, then answer:

**Corrected by FG6 the same day (the lead checked it):** `.gui` is not only those three files. It is the
inspector's run-time data format: seven workspaces' `inspectorPage()` return `.gui` text, `pageGui`
(`ui/kit/bind/Binding.cpp`) generates it for every other page, and the frame parses each into a `FieldPage` (a
`GuiPanel`) whose outline `RowsPage` and `FieldInspector` (`ui/kit/inspect`, 3,077 lines) show. `ui/kit/gui` is 34
files; `SEED.tsv`'s 36 rows are 29 there and 7 under `ui/kit/shaders`. So each option below also says what becomes of
that run-time use.

1. **The pilot**: which screen (mostly layout and controls, not a shader panel), with the candidates ranked and the
   reason; what would be compared with the present one and how (lines, a frame's cost, the tests, the look at the
   same size and narrow). Do NOT write the pilot: the owner said phase 2 does not start before the answer. Base the
   estimates on something measured: FunkGui's own Notes example (`examples/app/`), built from the deps source in a
   scratch folder, its frames timed and its lines counted against a screen of ours of like content.
2. **What `ui/kit/gui/` becomes** under the three options the owner named, restated on the code as it is: (a) it
   stays and only new screens use `funkgui::ui`; (b) the `.gui` reader stays as this application's data format but
   builds `funkgui::ui` elements, which deletes most of the seeded kit; (c) screens are written in C++ on
   `funkgui::ui` and `.gui` is kept only for the simulator's own panels. For each: what is deleted and what is
   written (by file, with lines), the risk, what the accessibility work (`docs/plan/accessibility.md`: the kit's
   named tree; FunkGui states "no desktop accessibility" among its limits) and the generated inspector pages
   (`ui/kit/inspect`) need from it, and what a hand-laid-out `Workspace` gains or loses as a `ui::View` with its
   drawing inside `canvas(...)`.
3. **The look**: `ui/app/Look.h` and the kit's `Style.h` and `Looks.*` as one FunkGui style sheet with tokens: the
   token table drafted from the present constants, what the frame, the dialogs and the generated pages would share,
   and what cannot be said as a token.

End with what you would recommend and what it would cost in packages, and the questions only the owner can answer.

## UI-P1 (phase 2, its first step): the GARAGE pilot on `funkgui::ui`

**The owner's word (17 Dec, read by the lead at 19:44 UTC):** "Start GARAGE pilot", in answer to the lead's "Start
phase 2 with the GARAGE pilot as the proposal recommends?". That answers the first half of the proposal's question
4 and NOTHING ELSE: questions 1 (`.gui`, and `INSP-1`), 2 (the components' look), 3 (one face or two), the second
half of 4 (may GARAGE's goldens be regenerated) and 5 (the duplicates) are still the owner's. So the pilot is built
so that each of them stays open, as written under "What stays the owner's" below.

**OWNS:** `ui/views/garage/GarageView.*` (new), the adapter that hosts a `ui::View` as a workspace (new, in
`ui/app/`), the first shared sheet (new, in `ui/app/` or `ui/kit/`: say where and why), the one clause of
`keysToTextIn` in `ui/app/AppFrame.cpp` and the slot that chooses between the two GARAGEs, the pilot's tests
(`tests/ui/views/GarageViewTests.cpp` and what the shell's garage tests need), a contact-sheet and timing tool
(under `tests/` or `tools/`: built only with the tests), the one option of `app/Options.cpp` that turns the pilot
on, `docs/handoffs/ui-p1-garage.md`. It may READ everything. It changes nothing else of `ui/views/garage/` (the
present GARAGE stays as it is and stays the default), nothing under `ui/kit/gui/`, no `.gui` file, nothing of the
inspector.

**The work** is section 9, item 1 of `docs/plan/fg-phase2-proposal.md`, by its sections 4 (the pilot and how it is
compared), 7 (what a View hosted as a workspace needs), 3.5 (cards packed into virtual rows), 6.1 (the first shared
sheet) and 8 (FunkGui's limits that bear on it). In steps that each land green:

1. **The adapter and the two gaps of ours.** A `Workspace` whose `inner()` is a `ui::View` (proposal 7.1), with the
   accessibility ids remapped into 28 bits for `Panes` (7.3, finding M-6) and `keysToTextIn` asking a View
   `wantsTextInput()` (7.2); cases: a letter typed in the View's field reaches the field and never the driver; Undo in
   the field undoes the field; a press through `AppFrame::a11yAction` acts; 300 idle ticks in the frame draw nothing.
2. **`GarageView`**, the whole of today's behaviour (4.2's list: search, sort, filter, choose, load and its question,
   engine/car/tune, compare and back, duplicate, delete and its confirmation, save, revert, notes, Tab order, wheel
   and trackpad, hover help), the cards packed into `virtualList` rows, a live drawing repainted by `requestFrame()`
   and never by a rebuild a frame; its fields keep UTF-8 (FG1's `"é°→"` reads back whole). Every case of the ten
   `garage.*` view tests and `frame.garage` has its twin on the View, by `view.bounds(id)`; the shell's four garage
   tests pass with the pilot on as they do with it off.
3. **The first shared sheet** (6.1's tokens and class rules, installed once by the frame), dressing FunkGui's
   components as today's kit widgets, so the two GARAGEs are compared like for like.
4. **The comparison** (4.2's table, every row): the lines, counted apart (view, adapter, sheet); a frame's cost by
   appendix B's method on both, alone and inside `AppFrame`, with the real library (about 170 builds) and with 400;
   the contact sheet, old beside new, at 1100 x 700 and 1600 x 1000, densities 1 and 2, graphite and paper, and the
   narrow 696-px stage. Written as files under `out/` by a tool the lead can run; never committed.

**What stays the owner's, and how the pilot keeps it open.**
- *The goldens (question 4).* The fifteen `garage*` fingerprint files and `frame.garage*` are NOT touched: the
  present GARAGE is the default in the slot and every present test runs against it unchanged. The pilot is turned on
  by an option (the application's command line and a test's rig), off by default. The View gets NO fingerprint golden
  yet: its tests assert behaviour, geometry, names, `rejected == 0`, `keysIgnored == 0`; its look is the contact
  sheet's, for the owner's eye.
- *The components' look (question 2).* The contact sheet shows the View twice more: with the shared sheet (ours) and
  with FunkGui's default component look (the sheet off).
- *One face or two (question 3).* Labels and buttons stay in the bundled face, as today; ONE rule of the sheet moves
  them to Inter, and the contact sheet shows that too.
- *The duplicates (question 5).* Today's values where GARAGE uses them, each a named token (the error red, the
  control's face, the body text, the control height), so the owner's pick is one line; the handoff lists the pairs.
- *`.gui` and the inspector (question 1).* Untouched. `INSP-1` is not started.

**Nothing is deleted.** `GarageWorkspace` stays whole until the owner chooses.

**Proof, the lead's rules as they stand after phase 1:** "it builds" is a FRESH directory built with CI's own lines
(`docs/handoffs/fg-lead-handoff.md`, "What went wrong"); a new test that CI must run is counted where CI counts
(`.github/workflows/build.yml`); every new behaviour has a test that fails when its line is broken, and the handoff
names the line; the frames a test draws go through `TEE_DRAW` (`tests/ui/Frames.h`) and keys through
`tests/ui/HostKeys.h`. A finding about FunkGui is a message to the lead at once, with its kind (the common rules
above); the pin is `4195214` and may move again: the lead moves it.

### UI-P1 is three sessions (the lead, 17 Dec 19:48 UTC)

The owner, at 19:46 UTC: "I have pretty much unlimited usage until 7PM when my usage resets, so feel free (I
encourage it) to use as many agents as you need." So the card above is worked by three sessions at once, each with
files of its own, meeting at three contracts. Each pushes the HEADER of its contract first (within its first half
hour, compiled and used by one small test), tells the lead, and the lead tells the others.

- **UI-P1a, the host** (step 1 above). OWNS: the adapter (`ui/app/ViewWorkspace.*`: a `Workspace` whose `inner()`
  is a `ui::View`, the stage given to the View, `drawKey()` from `needsDraw()`, the 28-bit id table), the clause in
  `keysToTextIn`, the pilot's switch (a registry of pilot factories by workspace id; `--pilot ID` on the application's
  command line, off by default; a test's rig sets the slot's `make`), and their tests with a small stand-in View
  (`tests/ui/views/ViewHostTests.cpp`). **Contract A:** the adapter's header: how a View is handed to the frame and
  told its stage, and how a factory is registered as the pilot of an id.
- **UI-P1b, the view** (step 2). OWNS: `ui/views/garage/GarageView.*` and `tests/ui/views/GarageViewTests.cpp` (and
  the pilot-on runs of the shell's garage tests). It starts alone on a `HeadlessHost` (no frame needed), takes
  contract A when it lands, and uses contract B's names from its first line (a class with no rule yet draws by
  FunkGui's default, which is fine until the sheet lands). **Contract C:** `makeGarageViewWorkspace(ctx, slot)`,
  registered as the pilot of `garage`, and the ids of its elements that a test or the tool finds by
  (`search`, `sort`, `card:<build id>`, ...: listed in its header).
- **UI-P1c, the sheet and the comparison** (steps 3 and 4). OWNS: the shared sheet (`ui/app/Sheet.*`: the group
  `tee` in `StyleSheet::global()`, installed once by the frame; 6.1's tokens by exactly those names, the class rules
  `.num-l .num-m .num-s .unit .caps .title .body`, FunkGui's component tokens set from ours; two switches for the
  owner's questions: ours or FunkGui's default look, labels in the bundled face or in Inter) with a test that each
  token equals today's constant in both themes, and the tool that makes the contact sheet and the timings
  (`tests/ui/pilot/` or `tools/`: built only with the tests; old beside new by contract A's switch; files under
  `out/pilot/`, never committed). **Contract B:** the sheet's header: the token and class names. Installing the sheet
  changes NO present frame: the kit's palettes stay as they are (the proposal's 6.2, Boards reading the tokens, is
  not this card), and every present golden holds.

The view session (b) does the last join: the tool run on both GARAGEs, the figures and the handoff
`docs/handoffs/ui-p1-garage.md`, with a and c each adding their part (at most 40 lines in all).
