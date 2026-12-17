# Phase 2 (FunkGui's UI layer): a proposal for the owner

*Card FG6, 17 Dec 2026, on `claude/funkgui-029` (tip `a925cdf` when the figures were taken). A study: no code of this
repository was changed, and the pilot screen is named and planned here, not written: the owner said phase 2 does not
start before the answer. FunkGui under study: pull request 39's head `b9690f44d192bc17934d5cf3368b8760b49552a1`
(v0.29.0), read and built from `~/.tee-deps/src/funkgui-0.29.0-b9690f4/` after a local, uncommitted pin change.*

**In one paragraph.** The screens here are C++ `Workspace`s that place kit widgets by hand and draw on the Canvas;
`.gui` is not how they are laid out, but it is how the inspector describes its pages at run time. Measured on this
container, a `ui::View` costs about what our hand-laid screens cost a frame (tens of microseconds either way, a full
rebuild of 60 to 130 elements 0.08 to 0.3 ms), so frame cost will not decide phase 2: lines of code, tests, the look
and accessibility will. A `ui::View` already runs on the real frame's stage through `Board::inner()` with no change
to FunkGui and a 40-line adapter; two gaps of ours showed up doing it (key routing, accessibility ids), both small.
I recommend one pilot package, **GARAGE as a `ui::View`**, compared with the present GARAGE on the figures below,
then a decision on the rest; and, whatever is decided about `ui`, that the inspector stops writing `.gui` text to
read it back (option (c)'s first step, which needs no `ui` at all).

Contents: 1 what was measured and how · 2 the code as it is · 3 the measurements · 4 the pilot · 5 `ui/kit/gui/`
under (a), (b), (c) · 6 the look as a style sheet · 7 what any `ui` screen here must carry · 8 recommendation and
cost · 9 the owner's questions · appendix: the scratch programs.

## 1. What was measured, what was only read

| | How | Where |
|---|---|---|
| Line counts | `git ls-files <dir> \| xargs wc -l` (physical lines, comments included) | tree `a925cdf` |
| FunkGui's Notes example | built from the deps source with `FunkGui::core` only (JUCE, bgfx, desktop off) into a scratch folder; driven under `HeadlessHost` by a scratch program (appendix A) | this container |
| Our workspaces' frames | a scratch program (appendix B) compiled with `tee-view-tests`' own flags against `build-dev`'s `libtee_ui_app.a`, `libtee_ui_kit.a`, `libtee_ui_test_funkgui.a`, driven under the same `HeadlessHost` | this container |
| A `ui::View` on the real frame | a scratch spike (appendix C), same build | this container |
| Notes with its desktop preset | FunkGui top level, `-DFUNKGUI_WITH_DESKTOP=ON -DFUNKGUI_WITH_BGFX=ON`, bgfx and SDL from the deps cache by `FETCHCONTENT_SOURCE_DIR_*`, shaderc built from source; target `funkgui_example_app` | this container (section 3.4) |
| Everything about macOS, Windows, a GPU, a screen reader | not run | |

**The machine**: a cloud container, 4 cores, no GPU, clang 18.1.3, `RelWithDebInfo` (`-O2 -g`) for both programs,
FunkGui compiled with the same flags into each. **Timing**: `std::chrono::steady_clock` around the `HeadlessHost` calls,
as FunkGui's README ("Testing an application", "Timing") says to, since `View::stats()` counts and does not time. Each
figure is the median of 400 frames (100 or 120 for clicks and keys), with the 90th percentile beside it, taken twice for
the two screens compared (once for the others); those runs were made with no build running. A frame is `host.tick(1)`
then `host.draw()`: the Panel's tick and the recording of its `PrimList`; rasterising (`writePng`) is a test's cost, not
a frame's, and is listed apart. The build tree needed one local flag,
`cmake build-dev -DCMAKE_CXX_FLAGS=-Wno-error=switch`, for finding R-0 (the three `funkgui::Key` switches of
`ui/kit/gui/GuiItems.cpp`, card FG0's); no source was touched.

## 2. The code as it is (the card's figures checked)

| Claim (card FG6) | Checked | Command |
|---|---|---|
| three `.gui` files | **yes**: `sim/ref/panel.gui`, `shaders/fx/fx.gui`, `tests/ui/panels/kinds.gui` | `git ls-files '*.gui'` |
| `ui/views/`: 82 files, 23,484 lines | **yes** | `git ls-files ui/views \| xargs wc -l` |
| no file under `ui/views/` uses `GuiPanel` or `GuiLayout` | **yes** | `grep -rlE 'GuiPanel\|GuiLayout' ui/views` (nothing) |
| `ui/kit/widgets` 3,751 lines | **yes**, 11 files | |
| `ui/kit/gui` 11,785 lines, 36 files seeded from TestingPlayground | **11,785 yes; 34 files, not 36.** `SEED.tsv` has 36 rows: 29 in `ui/kit/gui`, 7 in `ui/kit/shaders`. Five files of `ui/kit/gui` are ours: `EditCommand.h`, `Ports.h/.cpp`, `Tooltip.h/.cpp` | `git ls-files ui/kit/gui \| wc -l`; `cut -f1 ui/kit/SEED.tsv` |
| `ui/kit/gui` lends `Items.h`, `Style.h`, `Tooltip`, `Scroll` to the frame, the widgets and the assistant | **yes, and more**: `Ports.h` and `GuiSpec.h` to `bind/`, `GuiLayout.h` to `widgets/Tables.cpp`, `EditCommand.h` to `app/WheelEdit.h` | `grep -rn '"kit/gui/' ui app assistant` |

**One correction of substance.** `.gui` is not only three files: it is the inspector's page format **at run time**.
Seven workspaces return `.gui` text from `inspectorPage()` (air, car, engine, exhaust, listen, tune, valves:
`grep -rln 'inspectorPage() const override' ui/views`), and `pageGui()` (`ui/kit/bind/Binding.cpp:477`) generates it for
every other page. `AppFrame::makeInspector` (`ui/app/AppFrame.cpp:752`, the pages at lines 830-925) parses each text
into a `FieldPage` (a `GuiPanel`), reads its `Outline` (`ui/kit/inspect/Outline.cpp:13`, from `page.spec().gui.nodes`)
and shows a `RowsPage` (`FieldInspector`, 2,295 lines) over it. The `GuiPanel` itself is shown only for a table alone (a
map or a curve: `AppFrame::inspectorPane`, line 1139; `RowsPage::over` gives none for it) and for `--ref-panel`. So the
owner's `.gui` decision reaches the inspector of every workspace, not just three files.

`ui/kit/gui` by what it does (lines; `wc -l`):

| Group | Files | Lines | Used by |
|---|---|---|---|
| the language's reader | `GuiSpec.*`, `PanelSpec.*`, `Sources.h` | 2,785 | `GuiPanel`, `bind/Binding.cpp`, `inspect/Outline` |
| its layout (its own flexbox) | `GuiLayout.*`, `DialLayout.*` | 1,457 | `GuiView`; `widgets/Tables.cpp` borrows one helper |
| the panel and its view | `GuiPanel.*`, `GuiView.*` | 1,775 | `FieldPage` (inspector), `RefPanel`, `fx` |
| its items | `GuiItems.*`, `DisplayItem.*`, `Dropdown.h`, `TabStrip.*`, `Controls.h`, `Meters.h` | 4,172 | `GuiView` |
| the item base | `Items.*` | 299 | everything: `Widget`, `Board`, `Look.h`, the assistant |
| the looks | `Looks.*` (knobs, faders, meters, VU), `Style.h` (the assistant's chat) | 673 | `GuiItems`, the assistant |
| ours, lent out | `Tooltip.*`, `Scroll.*`, `Ports.*`, `EditCommand.h` | 624 | `Board`, the chat, `bind/`, `app/` |

The screens: GARAGE 2,072 lines, DYNO 1,671, ENGINE 3,922 (`ui/views/<ws>`); the frame `ui/app` 7,744 (AppFrame.cpp
2,456); the kit's inspector `ui/kit/inspect` 3,077; binding `ui/kit/bind` 2,014; the assistant's view 1,478. Kit
widgets created per workspace (`grep -oE 'add<…>|make<…>'`): GARAGE 13 buttons (two of them arrays of 4 and 5), 3
text fields, 1 plot; DYNO 9 buttons, 6 steppers, 1 text field; TUNE 10 buttons, a map editor, 2 plots, a text field, a
toggle; AIR, CAR, EXHAUST, VALVES 0 or 1: their stages are drawings.

## 3. The measurements

### 3.1 Like content: Notes and GARAGE

Notes (`examples/app`: 1,901 lines of code in seven files, `wc -l *.h *.cpp`) is a toolbar with a search field, a
sidebar, a list of cards and an editor with a title field and a body. GARAGE is a bar with a search field and sort
and filter buttons that wraps, a scrolling grid of build cards with a small curve each, and a column with the chosen
build's facts, ten buttons and two text fields, plus a compare mode. Their view code, side by side:

| | Notes (FunkGui `ui`) | GARAGE (ours) |
|---|---|---|
| the view: build or layout, drawing, input | `NotesView.cpp` 389 + `NotesView.h` 173 + `NotesCommands.cpp` 444 = 1,006 | `GarageWorkspace.cpp` 981 + `.h` 130 = 1,111 |
| its look | `Theme.h` 220 (two token sets, 60 rules, the face, the icons) | in the drawing code, through `look::Palette` (`ui/app/Look.h`) |
| model and services | `Model.h` 407, `main.cpp` 213, `NoteWindow.cpp` 55 | `DemoLibrary` 449, `Describe` 282, `Library.h` 85, `ServicesLibrary` 144 |
| does beyond the other | sidebar that slides, tags with a popover, dialogs, menus, toast, files, drops, two windows, two themes switched live, 10,000 rows | load with a question, parts, compare with curves overlaid and a list of differences |

Where GARAGE's 981 lines go (`awk` over the function heads of `GarageWorkspace.cpp`): making its 24 items and their
callbacks 165; `layout()` 142 (a wrapping bar computed by hand, the grid, the column built from the bottom up);
drawing 224 (`drawStage` 57, `drawCard` 75, `drawDetail` 49, `drawDiffs` 43); hit-testing, the wheel, the eased
scroll and `cardRect` about 75; accessibility 22; the text helpers `fit` and `wrap` about 45; and the logic that would
stay as it is (filtering, compare, load, act, the question's answer) about 230.

### 3.2 A frame's cost (medians, ms; p90 in brackets)

Both under `HeadlessHost` at density 2, theme 0 (graphite). Notes at the window GARAGE's stage has in the smallest
frame (696 x 574: `AppFrame::stageFor(1100, 700)`), and at 1100 x 700; GARAGE alone in a 1100 x 700 window with that
stage; the whole `AppFrame` at 1100 x 700 showing GARAGE and DRIVE.

| Frame | Notes 696 x 574 (72 elements) | Notes 1100 x 700 (126 elements) | GARAGE alone (24 items, 658 prims) | AppFrame on GARAGE (1,143 prims) | AppFrame on DRIVE |
|---|---|---|---|---|---|
| tick + draw, nothing changed | 0.039 / 0.043 (0.05) | 0.076 (0.09) | 0.049 / 0.047 (0.05) | 0.061 (0.08) | 0.072 (0.09) |
| draw alone (record the frame) | 0.038 / 0.027 | 0.078 | 0.048 / 0.045 | 0.051 | 0.059 |
| a repaint asked, no rebuild (`requestFrame`) | 0.040 / 0.026 | 0.051 | | | |
| a full rebuild every frame (`invalidate`) | 0.093 / 0.115 (0.16) | 0.273 (0.31) | | | |
| hover moving between two rows or cards | 0.032 / 0.037 | 0.088 | 0.049 / 0.046 | 0.063 | 0.077 |
| a click that selects (handler, rebuild) | 0.132 / 0.128 (0.25) | 0.297 (0.36) | 0.044 / 0.039 | | |
| a key in the search field, or `setSearch` | 0.096 / 0.079 (0.20) | 0.269 (0.60) | 0.054 / 0.047 | | |
| `writePng`, supersample 1 (a test's cost) | | 256 | 196 | | |

(Two figures in a cell: the two runs. DRIVE alone 0.038, DYNO alone 0.024 tick+draw.) Notes' prims are few (13 to
17) because Inter's text is recorded as text runs beside them; ours is the bundled face, as prims.

What it says. Every frame of either kind costs well under a third of a millisecond on this container, under 2 % of a
60 Hz frame; a test's picture costs about 200 ms to rasterise (measured above); what the GPU costs was not measured
here. A `ui::View` that rebuilds on an input costs about three times (at 696 x 574) to seven times (at 1100 x 700, with
more elements) what the hand-laid GARAGE costs on a like input, still 0.1 to 0.3 ms. **Frame cost
is not a reason for or against phase 2.** Two things follow for the design: a live stage must repaint by
`requestFrame()` (measured: no rebuild, 0.03 to 0.05 ms) rather than `invalidate()` every frame; and an idle View draws
nothing (`needsDraw()` false), which keeps the application's 0 %-idle rule (ui-design.md section 4) as `drawKey()`
does today.

### 3.3 A `ui::View` on the real frame's stage today (the spike)

Appendix C: a `Workspace` whose `inner()` is a `ui::View` (Board already forwards tick, draw, input and accessibility
to an inner Panel: `ui/kit/widgets/Board.cpp:45-95, 140-230, 306`), given to the real `AppFrame` through
`WorkspaceSlot::make`, with a cut-down GARAGE inside: a search `textInput`, the sort `tabs`, ten cards in a wrapping
flex grid that scrolls, each card a `role(button)` with a `canvas()`. What it showed (one run):

- it draws on the stage inside the frame, and the frame's rail, inspector, ribbon and cockpit are untouched;
- a click on the search field focuses it (`focusedId() == "search"`), `host.type("Big")` reaches it (the View's model
  reads `Big`, `keysIgnored == 0`), and the grid filters (60 elements to 24); a click on a card runs its `onClick`;
- `host.accessibility()` through the frame lists each card by its label ("Big Block");
- **gap 1 (ours)**: `AppFrame::keysToText()` stays **false** while the View's field has the focus: `keysToTextIn`
  (`AppFrame.cpp:937`) knows `Board`, `GuiPanel` and `Panes`, not a View (whose `wantsTextInput()` is 1). In the
  application the driver's keys (`shell/input/Keys.cpp`) would act on the letters typed. One clause there.
- **gap 2 (ours, reported to the lead as M-or-ours)**: a View's accessibility ids are 31-bit hashes
  (`src/ui/View.cpp:1330`); `Panes` tags its panes' ids in bits 28 to 31 (`Panes.h:60`, `Panes.cpp:165, 186`). Of the
  View's 18 items, 15 had an id at or over 2^28; a press through the frame on "Big Block" (id `0x548a3a21`) reached no
  pane and changed nothing, while the same press on the View directly chose it. The adapter must remap ids into 28 bits
  (a table rebuilt when `a11yRevision()` moves, about 20 lines).
- cost: the frame with the View on its stage 0.032 ms a frame (p90 0.04), 0.076 ms with the View rebuilt every frame
  (60 elements); two runs, the second with a `-j3` build beside it, gave the same medians.

Also seen in its picture: FunkGui's default component look (underlined tabs, a dark field) is not ours; without a
sheet a `ui` screen does not look like the rest of the application (section 6).

### 3.4 Notes with its desktop preset

Configured from the deps source into a scratch folder (FunkGui at top level, desktop and bgfx on, bgfx.cmake and SDL
from `~/.tee-deps/src/` by `FETCHCONTENT_SOURCE_DIR_BGFX` and `_SDL3`, `FUNKGUI_DEPS_DIR` a scratch folder): configure
passed (25 s). There is no prebuilt shaderc in this deps cache, so
`cmake --build <scratch> -j3 --target funkgui_example_app` compiled bgfx's shader tool chain, bgfx, SDL and FunkGui
before the example: 1,253 steps, **11 min 2 s of wall, 31 min 20 s of CPU** (`time`), clang 18, no warning stopped it.
Run hidden on Xvfb as FunkGui's own `fg.examples.run.app` runs it:
`scripts/xvfb-run.sh ./funkgui_example_app --hidden --frames 30 --shot notes-gpu.png` printed
`wrote notes-gpu.png (1120 x 720, Vulkan)` and exited 0; the picture (Vulkan drawn by Mesa's software lavapipe, not a
GPU) shows the same window as the CPU rasteriser's, Inter and all. The example's `licences/` holds bgfx's, bx's, bimg's,
bgfx.cmake's, SDL's, stb's, nanosvg's and the bundled face's. The deps cache's folders were only read (`git status` in
each shows the bootstrap's own files and nothing else). Nothing in sections 3.1 to 3.3 depends on this build: it shows
that the example a pilot is measured against builds and runs on the real window path here.

## 4. The pilot

### 4.1 The candidates, ranked

1. **GARAGE** (`ui/views/garage`, 2,072 lines). Mostly layout and controls: the wrapping bar, the card grid that
   scrolls, the column of buttons and fields: exactly what flexbox, `overflowYScroll`, `textInput`, `tabs` (the
   segmented control) and `role`/`label` replace, and what its 142-line `layout()`, its hit-testing and its eased
   scroll do by hand. Its drawing is small and separable (a card's curve: one `canvas()`; the compare plot: the
   existing `ScopePlot` in a `canvas()`). It is the closest of ours to Notes, so the estimate below rests on something
   measured. Its tests are many and concrete (10 view tests, 15 golden files, `frame.garage`, and the shell's
   `GarageLoadTest`, `GarageLibraryTest`, `KeysTypingTest`, `BakeUndoTest`), so the comparison has teeth. It owns a
   question to the owner (load over unsaved changes), so the frame's `ask` crosses the seam. Risk: low; it is not the
   screen a person drives in.
2. **DYNO**, its run plan (`ui/views/dyno`, 1,671 lines: Engine/Chassis, From/To/Rate/Pedal steppers, Sweep/Steps,
   Start, Stop, the run's name, Copy CSV, overlays) with the chart as one `canvas()` that repaints while a run draws.
   Tests what GARAGE does not: a live drawing inside a View (`requestFrame` from `update()`), steppers (FunkGui has a
   `slider`, not a stepper: one to build). Second because its chart is half the screen and a run is live.
3. **The frame's dialogs and SETTINGS** (`AskDialog` 221, `KeyDialog` 284, `TryFirst`, the units page): FunkGui's
   `dialog`/`modal` (focus trapped, Escape) fit them well; too small to judge the cost of a workspace, and they are
   the frame's (U1), not a stage.
4. **LISTEN** (1,090): a plan with drags and a column; mostly drawing with three buttons.

Not candidates: AIR, EXHAUST, ENGINE, VALVES, CAR, TUNE, SCOPE, DRIVE: their stages are drawings (0 or 1 kit widget
in AIR, CAR, EXHAUST, VALVES) or editors drawn by hand (the cam editor, the map). As Views they would be one
`canvas()` each with the present code inside it unchanged: nothing to learn from a pilot, little to gain.

### 4.2 What would be compared, and how

The pilot keeps the present GARAGE beside the new one for the comparison (`GarageWorkspace` and a `GarageView` behind
the adapter, chosen by the slot), so every figure is taken on one tree.

| | Measure | Pass when |
|---|---|---|
| Lines | `wc -l` of the view code (build, sheet rules, logic kept), and of the adapter, apart; what moved into the shared sheet counted once | written down; the owner judges |
| A frame | appendix B's method on both: tick+draw at rest, hover, a card chosen, a key in search, a full rebuild, at 1100 x 700 and 1600 x 1000, density 2, alone and inside `AppFrame`; `ViewStats` (elements, builds per input, painted, culled) | under 1 ms a frame each; the figures in the handoff |
| At rest | frames drawn in 300 idle ticks inside the frame (`needsDraw`) | 0, as today (`frame.idle`) |
| Tests | the 10 `garage.*` view tests and `frame.garage` keep their meaning, re-aimed from `cardRect(k)` to `view.bounds(id)`; the shell's four pass unchanged; every rig: `keysIgnored == 0`, `PrimList::rejected == 0` (FG0's), `unnamedControls(host)` empty | all green; lines of test changed, counted |
| Behaviour | a list from today's: search, sort, filter, choose, load (and its question), its engine/car/tune, compare and back, duplicate, delete with its confirmation, save, revert, notes, Tab order, the wheel and a trackpad (`garage.trackpad`), hover help | each a case |
| Keys | a letter typed in the View's field reaches the field and never the driver (`keysToText()` true) | a case |
| Accessibility | every control named; a press through the frame (`AppFrame::a11yAction`) acts | a case |
| The look | goldens regenerated (all 15 `garage*` files move: the primitives differ by construction), one line of reason per group; a contact sheet of old and new side by side at 1100 x 700 and 1600 x 1000, densities 1 and 2, graphite and paper, and narrow (the smallest frame's 696-px stage, where today's bar wraps to two lines) | the owner looks |

### 4.3 The estimate (an estimate, from section 3.1)

Today's GARAGE view is 1,111 lines; of its `.cpp`'s 981, about 510 are what `ui` does (layout 142, drawing 224,
hit-testing, wheel and scroll 75, accessibility 22, text fitting 45), 165 make the items (they become `build()`), and
about 230 are logic that stays. Notes says a screen of like content and more
features is about 1,000 lines of `build()` and commands plus 220 of theme. So: **a `GarageView` of about 600 to 800
lines** (build and handlers about 350 to 450, logic kept about 230, its rules about 80), **an adapter of about 60
lines** (`inner()`, size, attach, `drawKey` from `needsDraw()`, the 28-bit id table) **plus one clause in
`keysToTextIn`**, and **a first shared sheet of about 150 lines** (section 6) that later screens reuse. Test changes:
mostly the locators. One package, one or two sessions.

## 5. What `ui/kit/gui/` becomes under the owner's three options

The owner's own words stand: no markup in FunkGui, and `.gui`'s fate is the owner's decision. Each option on the code
as it is:

### (a) `ui/kit/gui` stays; only new screens use `funkgui::ui`

- **Deleted**: nothing. **Written**: the adapter (about 60 lines, `ui/app`), the `keysToTextIn` clause, the shared
  sheet (about 150), then each new or rewritten screen.
- **Risk**: two ways of making a screen side by side for good, and two looks to keep alike (the kit's drawing and the
  components' sheet). Low risk to what exists.
- **Accessibility**: unchanged for the kit; a View's elements list themselves (`role`, `label`, and every `text()`
  outside a role is listed as static text, so a readout written as elements is read with no code). Both end in the
  same `A11yItem` list, so accessibility.md's route (a) (AccessKit in the desktop host) serves both; FunkGui's
  "no desktop accessibility" applies to both equally. The id clash of 3.3 must be mended in the adapter.
- **Generated inspector pages**: unchanged (`.gui` text, `FieldPage`, `Outline`, `RowsPage`).
- **A hand-laid `Workspace` as a View**: gains flexbox (the wrapping bars, the column built from the bottom), scrolling
  with bars, focus and Tab, text wrapping and ellipsis (GARAGE's `fit` and `wrap`), hit-testing, hover and pressed
  states, transitions, dialogs and popovers, accessibility for free; keeps its drawing unchanged inside `canvas()`.
  Loses: the kit's widgets as they are (FunkGui's components look and size differently until the sheet says otherwise;
  there is no stepper, no gauge, no map or curve editor: those stay kit widgets drawn in a `canvas()`, or are rebuilt);
  hover help as the Board gives it (`Element::tooltip(text)` is FunkGui's, a different box); the exactness of placing
  every pixel by hand (edges snap to whole px; a test that pressed `x, y` computed from our constants presses
  `bounds(id)` instead).

### (b) the `.gui` reader stays as this application's data format, and builds `funkgui::ui` elements

- **Deleted** (lines): the layout and the panel machinery the reader feeds: `GuiLayout.*` 990, `DialLayout.*` 467,
  `GuiPanel.*` 997, `GuiView.*` 778, `GuiItems.*` 2,923, `DisplayItem.*` 695, `Dropdown.h` 181, `TabStrip.*` 219:
  **7,250 of 11,785**. **Kept**: the reader `GuiSpec.*` 2,242, `Sources.h`, `PanelSpec.*` (its data types),
  `Controls.h`, `Meters.h`, `Looks.*` 486 (the knob, fader, switch, meter and VU drawings become `canvas()` callbacks),
  `Items.*`, `Style.h` and the four lent files while their users remain.
- **Written**: a builder from the reader's `GuiNode` tree to Elements (containers to `div` with the same flex
  properties, which `.gui` already speaks: `GuiSpec.h` says its containers lay out "as CSS's flexbox does"; labels to
  `text`; controls to `canvas()` elements with drag, wheel and key handlers over `FieldPort`; displays to `canvas()`;
  pages to `tabs`; shaders to `canvas()` calling `Canvas::shader`). An estimate from `GuiItems`' 2,923 lines, most of
  which is focus, hover, hit-testing and layout that `ui` does: **1,200 to 2,000 lines**.
- **Risk**: high for what it buys. Every `RefPanel` and `fx` golden moves; the reference panel is a developer's view
  (ui-design.md section 1, point 3), so most of the work serves a screen no owner uses; the `.gui` features made for the
  plugin (pads, envelopes, keyboards, MIDI learn) must be carried or dropped. The inspector would get `.gui` pages as
  Views, which it does not show today (it shows Rows).
- **Accessibility**: the builder sets `role`/`label`/`a11yValue` per control: one place, all pages. **Inspector**:
  could keep the `.gui` text and read the reader's tree, as now. **A hand-laid Workspace**: as in (a).

### (c) screens in C++ on `funkgui::ui`; `.gui` kept only for the simulator's own panels

- **Deleted**: from the application's path, the run-time `.gui` text: the seven `inspectorPage()` texts become C++
  that builds the page's `Outline` (`ui/kit/inspect/Outline.h`: headings, fields, tables, notes, results, actions,
  absent fields: it is already the format-free model of a page, and `outlineOf(doc, fields)` there already builds a
  generated page's outline with no `.gui` at all), `pageGui()` (`Binding.cpp:477-620`, about 145 lines) goes from the
  inspector's path, and the inspector's `FieldPage` (`AppFrame.cpp:854-878`) and the `Outline` read from a `GuiPanel`
  (`Outline.cpp`, 125) go. A table alone (map, curve) is shown in a View (`canvas()` around the kit's `MapEdit` and
  `CurveEdit`) instead of a `GuiPanel`. `ui/kit/gui` then serves `RefPanel`, `fx` and `tests/ui/panels/kinds.gui`
  only: it can move under `ui/ref/` whole, its 11,785 lines unchanged and no longer on the application's path.
- **Written**: the Outline builders (an estimate: six of the seven `inspectorPage()`s are 10 to 89 lines of
  string-building today: exhaust 10, listen 11, tune 13, car 14, air 42, valves 89; ENGINE's calls `sidebarPage()`,
  `ui/views/engine/EngineSidebar.cpp:643`, 171 lines; as C++ calls about the same), the table page as a View, and the
  screens one by one as in (a).
- **Risk**: moderate and spread: each step stands alone. The `.gui` text is also the inspector's test vocabulary
  (`inspectorNotes()`, `ui.gui.*`, `ui.page.*`): those tests move to the Outline.
- **Accessibility**: as (a). **Inspector**: simpler (no text written to be parsed back); `RowsPage` and
  `FieldInspector` unchanged. **A hand-laid Workspace**: as in (a).

**The detour can go whatever the owner decides about `ui`.** Generating `.gui` text so that a `GuiPanel` can parse it
so that `Outline` can read the parse is three steps where one would do; (c)'s first step removes it with no `ui` code
at all. Under (b) it stays by design.

| | (a) | (b) | (c) |
|---|---|---|---|
| lines deleted from `ui/kit/gui` | 0 | about 7,250 | 0 deleted; all 11,785 off the application's path |
| lines written (estimates) | adapter 60, sheet 150, then per screen | builder 1,200-2,000, then per screen | Outline builders about the size of the `.gui` texts they replace, then per screen |
| goldens that move | the screens rewritten | RefPanel, fx, kinds, the table pages, the screens rewritten | the table pages, the screens rewritten |
| two ways of making a screen | for good | until the hand-laid screens go | until the hand-laid screens go |
| the owner's `.gui` | untouched | the application's format | the simulator's panels' format |

## 6. The look as one style sheet with tokens

Today the look is three palettes and 37 text styles, all derived from FunkGui's `Theme` (ground, the ink ladder,
accent, accentDim, signal), which are already the names of `ui`'s theme tokens:

- `look::Palette` (`ui/app/Look.h:39`): the stages' and the frame's, 102 uses (`grep -rn 'look::Palette\|Palette::of'`);
- `Look` (`ui/kit/widgets/Widget.h:27`): the widgets';
- `style::Palette` (`ui/kit/gui/Style.h:18`): the assistant's chat, from TestingPlayground;
- `looks::panelColor` (`Looks.cpp`): the named colours a `.gui` file may use, tuned per theme.

The only literal colours outside them: Look.h's ten (five meanings, two polarities), Widget.h's error red (two) and one
black in `FieldInspector.cpp:2019`; 15 `premix`/`mix` calls in `.cpp` files mix their own.

### 6.1 The token table, drafted from the present constants

Colours (one token set per polarity, chosen by the theme as Notes' `palette(dark)` does; "derived" is computed once
per theme when the set is made, from the theme's tokens):

| Token | graphite (dark) | paper (light) | From |
|---|---|---|---|
| `ground`, `ink100` `ink70` `ink52` `ink32` `ink16`, `accent`, `accentDim`, `signal` | the theme's | the theme's | FunkGui's names, unchanged |
| `panel` | premix(ground, ink16, 0.35) | same rule | Look.h:56 |
| `raised` | premix(ground, ink16, 0.75) | same | Look.h:57 |
| `grid` | premix(ground, ink16, 0.6) | same | Look.h:59 |
| `edge`, `faint` | ink16 | ink16 | Look.h:58, 64 |
| `value`, `text`, `label`, `dim` | ink100, ink70, ink52, ink32 | same | Look.h:60-63 |
| `selected`, `selectedDim` | accent, accentDim | same | Look.h:65-66 |
| `cold` | #5AA9E6 | #1F6FB2 | Look.h:69, 77 |
| `hot` | #EE6B3B | #C8512A | Look.h:70, 78 |
| `hotter` | #E5484D | #B32D2E | Look.h:71, 79 |
| `ok` | #5BC27A | #2E8B4E | Look.h:72, 80 |
| `warning` | #F2B33D | #A86E05 | Look.h:73, 81 |
| `error` | #F25566 | #C4223A | Widget.h:49 (the chat's `danger` is `signal`: Style.h:54; one of the two to keep) |
| `face`, `faceHi` | premix(ground, ink16, 0.55), ink16 | same | Widget.h:38-39 (beside `panel` 0.35: one to keep?) |
| `card`, `cardEdge`, `bubble`, `code`, `codeEdge`, `composer`, `composerEdge`, `hover`, `onAccent` | the chat's mixes | the chat's mixes | Style.h:39-53 (FG5 owns the chat) |
| FunkGui's component tokens `surface`, `surfaceHover`, `border`, `inputBg`, `popoverBg`, `onAccent`, `danger` | set from `raised`, `panel`, `edge`, `error` | same | so that `button`, `textInput`, `tabs`, `dialog` look like ours |

Numbers and lengths:

| Token | Value | From |
|---|---|---|
| `radius` | 6 (FunkGui's default is also 6) | Look.h `kRadius` |
| `pad` | 12 | Look.h `kPad`; three files define 12, one 9, 10 and 18 each |
| `gap` | 10 | `kGap` in four workspaces (others 6, 12, 30, 56) |
| `controlHeight` | 26 (FunkGui's default 28) | `kButtonH` in GARAGE and LISTEN; the ask dialog uses 30 |
| `hair`, `trace`, `needle` | 1, 1.75, 2 | Look.h `kHair`, `kTrace`, `kNeedle` |
| `gauge.arc`, `gauge.major`, `gauge.minor`, `gauge.hub` | 2, 9, 4.5, 5 | Look.h `GaugeStyle` |
| `plot.ghost`, `plot.ghostAlpha`, `plot.areaAlpha` | 1.25, 0.35, 0.14 | Look.h `PlotStyle` |
| `diagram.wall`, `diagram.pipe`, `diagram.joint`, `diagram.ring` | 2, 10, 3, 2 | Look.h `DiagramStyle` |
| the frame's `topH`, `railW`, `railNarrowW`, `cockpitH`, `inspectorW` | 48, 112, 64, 78, 340 | AppFrame.h:79-80 (lengths, if the frame becomes a View) |

Text styles are class rules, not tokens (a token is one colour, number or length; a style is four numbers): `.num-l`
(24, tabular: `type::kValueP`), `.num-m` (18, tabular), `.num-s` (13, tabular), `.unit` (10: `kMicro`), `.caps` (10
spaced: `kCaption`), `.title` (13 spaced: `kLatch`), `.body` (11, tracking 0.4, weight 0.03). With the bundled face,
`ui`'s `textSize` means what `TextStyle::px` means (FunkGui README, "Fonts", Sizes), so the sizes carry over exactly;
`TextStyle`'s tracking and weight are `ui`'s `tracking()` and `fontWeight()`. There are three different `kBody`s today
(11/0.4/0.03 in Look.h and Widget.h, 12/0/0 in Style.h, 12/0.4/0.03 in `ui/kit/gui/Tooltip.cpp:18`) and a 7-px `kPrint`
in the seeded knob drawing, under ui-design.md's 10-px floor: the sheet is where to settle them.

### 6.2 What the frame, the dialogs and the generated pages would share

All of 6.1: one `StyleSheet::global()` group (`StyleSheet::group("tee")`) installed by the frame, so a View on a stage,
a dialog and the table page read the same tokens; the kit's Boards read the same values through a
`look::Palette::of(tokens)` made from the merged tokens instead of from the `Theme`, so a token changed once changes
both kinds of screen. The inspector's Rows keep their own drawing (they are a kit widget) but take their colours from
the same palette, as today.

### 6.3 What cannot be said as a token

- **Functions of a value**: `Palette::heat(kelvin)` and `pressure(pa)` (Look.h:92-111) map a number to a colour
  through `cold`, `text`, `hot`, `hotter`. The stops are tokens; the mapping stays C++.
- **Premixing**: every stroke is opaque by rule (`Palette::over`: a colour at an alpha over the ground). A fixed pair
  can be a derived token; the many ad-hoc `over(c, a)` in the drawing stay code.
- **Anything a `canvas()` draws**: its callback gets `PaintInfo` (theme, computed style, box, states, scale), not the
  tokens; it must capture what it needs in `build()` (`cx.tokens()`). So the gauge, plot and diagram numbers are tokens
  only as far as the code that captures them reads them.
- **Shapes**: the pictograms, the car's and the bike's profiles, the gauge's geometry, the RPM scale (`rpmScale`,
  `shiftLightBefore`) are geometry and logic.
- **Choosing the polarity**: today each palette tests the ground its own way (a luminance under 128 at Look.h:51-54, a
  sum of the channels at Widget.h:48, the red channel at Style.h:36); with tokens the choice is which set the theme
  installs, which is the same rule moved once.

## 7. What any `ui` screen here must carry (from the spike)

1. **The adapter**: a `Workspace` whose `inner()` is the View, sized to the window in `layout()` with the stage given
   to the View, the View attached in `attached()`, `drawKey()` moving when `needsDraw()` is true, `moving()` from
   `wantsFullRate()`, no ground of its own (the View's root is transparent outside the stage). The spike's is 40 lines.
2. **Keys**: `keysToTextIn` asks a View `wantsTextInput()`.
3. **Accessibility ids**: remapped into 28 bits for `Panes` (or `Panes` keeps a table), with a case that presses
   through the frame.
4. **The sheet** of section 6, or the screen does not look like the others.
5. **Live drawing** repaints by `requestFrame()` from `update()` when what it reads moved (today's `drawKey()`), never
   by rebuilding every frame.
6. **FG0's `rejected == 0`** holds in the rigs whatever the Panel is; FunkGui's `keysIgnored == 0` (FG1's) for typed
   input.

## 8. Recommendation and cost

1. **Now, one package, `UI-P1`: the GARAGE pilot** (section 4), with the adapter, the two gaps mended (7.2, 7.3), and
   the first shared sheet (6.1), on the trial branch, comparing old and new by 4.2. One package, one or two sessions;
   about 1,000 lines written (estimate, 4.3), none deleted until the owner chooses.
2. **Independently of `ui`, one small package `INSP-1`**: the inspector builds its `Outline` directly: the generated
   pages through the `outlineOf(doc, fields)` that exists, the seven `inspectorPage()` texts as Outline builders; the
   table page is shown without a `GuiPanel`. It is
   (c)'s first step and harmless under (a). If the owner chooses (b), it is not done.
3. **Then, on the pilot's figures and the owner's look at the contact sheet**: if yes, option **(c)**, screen by screen
   where a screen is mostly layout and controls: DYNO's plan, the dialogs and SETTINGS, LISTEN's column; the frame's
   bars last (AppFrame is 2,456 lines and every test passes through it). The drawn stages stay `canvas()` around the
   present code, which costs one package for all of them if ever wanted, and buys nothing visible. `ui/kit/gui` moves
   under `ui/ref/` when nothing else includes it. A cost in packages, an estimate: **4 to 6 packages after the pilot**
   for the controls-heavy screens and the frame.
4. **Not (b)**: about 7,250 lines deleted for a builder of 1,200 to 2,000, and the gain lands on the reference panel, a
   developer's view.

## 9. Questions only the owner can answer

1. **`.gui`**: does it stay as the simulator's panels' format only (c), become the application's screen format (b),
   or stay as it is (a)? And may the inspector stop writing `.gui` text at run time (`INSP-1`), which every option but
   (b) allows?
2. **The look of FunkGui's components**: should `button`, `textInput`, `tabs`, `dialog` be dressed exactly as today's
   kit widgets (spaced capitals, our faces and heights), or is FunkGui's default component look acceptable where it
   differs? The pilot's contact sheet shows both.
3. **One face or two**: the bundled monospaced face everywhere (sizes carry over exactly), or Inter for prose (FG5's
   question) in `ui` screens too?
4. **The pilot**: GARAGE, as recommended, or another of section 4.1? And may its goldens be regenerated (all 15 move)
   once you have looked at the sheet?
5. **The settled duplicates**: one error red (`error` or `signal`), one control face (`panel` 0.35 or `face` 0.55), one
   body text, one button height (26 or 28): yours to pick when the sheet is drawn.

## Appendix: the scratch programs (not in any repository)

Kept here so that every figure above can be made again; they live in the session's scratch folder only.

**A. Notes under `HeadlessHost`.** A CMake project with `add_subdirectory(<funkgui source> fg)` and
`FUNKGUI_WITH_JUCE`, `_PRESETS`, `_BGFX`, `_DESKTOP`, `_BUILD_TESTS`, `_BUILD_TOOLS`, `_BUILD_EXAMPLES` OFF, an
executable of `examples/app/NotesView.cpp`, `NotesCommands.cpp`, `NoteWindow.cpp` and `bench.cpp` linking
`FunkGui::core`, `RelWithDebInfo`, clang 18. `bench.cpp`: a `NotesView` over `notes::addSampleNotes`, Inter loaded
(`notes::loadInter`), `HeadlessHost host(view, 0, 2.0f); host.resize(W, H); host.settle();` then, each timed by
`steady_clock` and reported as median and p90: `host.tick(1); host.draw();` (400); `view.requestFrame(); tick; draw`;
`host.draw()` alone; `view.invalidate(); tick; draw`; `host.move()` between two rows 68 px apart; `host.click()` on
rows; a key into the search field (`host.type`, `host.keys("backspace, ...")`). `./notes_bench 696 574` and
`./notes_bench 1100 700`.

**B. Our workspaces under `HeadlessHost`.** `bench.cpp` compiled with the compile command `compile_commands.json`
gives `tests/ui/views/GarageTests.cpp` (its `-D`, `-I`, `-isystem` and flags), linked as `bin/tee-view-tests` is
(`lib/libtee_ui_app.a lib/libtee_ui_kit.a lib/libtee_ui_test_funkgui.a _deps/funkgui/libFunkGuiFonts.a`, lld). It makes
a `DemoRig(4.6, true)` and a workspace from its factory (`makeGarageWorkspace`, `makeDriveWorkspace`,
`makeDynoWorkspace`), a `HeadlessHost(ws, 0, 2.0f)`, `resize(1100, 700)`, `ws->place(AppFrame::stageFor(1100, 700))`,
`tick(90)`; or an `AppFrame` over the same rig at 1100 x 700 with `show(find(id))`; then the same timed loops as A
(GARAGE: a card chosen by `click` at `cardRect(k)`, the search by `setSearch`).

**C. The spike.** The same build as B. `GarageView : funkgui::ui::View` (a `textInput` "search", `tabs` "sort", a
`flexWrap` grid of cards from `garage::DemoLibrary`, each `role(button).label(name)` with a `canvas()`, inside a
`div().absolute()` at the stage); `ViewWorkspace : Workspace` with `inner()` returning it, `layout()` resizing it to the
window and giving it the stage, `attached()` attaching it; given to `AppFrame` by `WorkspaceSlot::make` for "garage".
Checks printed: the focused id after a click, `wantsTextInput()`, `keysToText()`, the text after `host.type`,
`keysIgnored`, the chosen card after a click, the accessibility titles through the frame, the View's ids at or over
2^28, a press through `AppFrame::a11yAction` and one on the View directly; then the timed loops.

