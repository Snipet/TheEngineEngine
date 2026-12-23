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
to FunkGui and a 40-line adapter; three gaps of ours showed up doing it (key routing, Undo in a field, accessibility
ids), all small. One limit of FunkGui's bears: a grid of hundreds of cards must be packed into virtual rows (3.5).
I recommend one pilot package, **GARAGE as a `ui::View`**, compared with the present GARAGE on the figures below,
then a decision on the rest; and, whatever is decided about `ui`, that the inspector stops writing `.gui` text to
read it back (option (c)'s first step, which needs no `ui` at all).

**The pilot itself is phase 2's first step and waits for the owner's decision on this page** (the owner's answer to the
card's open question, 17 Dec: "Estimate only"): it is named, ranked and planned here, and nothing of it is written.

Contents: 1 what was measured and how · 2 the code as it is · 3 the measurements · 4 the pilot · 5 `ui/kit/gui/`
under (a), (b), (c), and the inspector · 6 the look as a style sheet · 7 what a hosted View needs from `ui/app` · 8
FunkGui's limits that bear on the pilot · 9 recommendation and cost · 10 the owner's questions · appendix: the scratch
programs.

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
| lent out | `Tooltip.*`, `Ports.*`, `EditCommand.h` (ours) and `Scroll.*` (seeded) | 624 | `Board`, the chat, `bind/`, `app/` |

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
callbacks 165; `layout()` 142 (a wrapping bar computed by hand, the grid, the column built from the bottom up); drawing
224 (`drawStage` 57, `drawCard` 75, `drawDetail` 49, `drawDiffs` 43); hit-testing, the wheel, the eased scroll and
`cardRect` about 75; accessibility 22; the text helpers `fit` and `wrap` 51 (lines 48-98); and the logic that would stay
as it is (filtering, compare, load, act, the question's answer) about 230.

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
  (`src/ui/View.cpp:1332-1335`); `Panes` tags its panes' ids in bits 28 to 31 (`Panes.h:60`, `Panes.cpp:165, 186`). Of
  the View's 18 items, 15 had an id at or over 2^28; a press through the frame on "Big Block" (id `0x548a3a21`) reached
  no pane and changed nothing, while the same press on the View directly chose it. The adapter must remap ids into 28
  bits (a table rebuilt when `a11yRevision()` moves, about 20 lines). The lead filed it as **M-6**: nothing in FunkGui
  states an id width a host Panel may rely on or gives a child an id space.
- **gap 3 (ours, very likely gap 1's cause too)**: with the View's field focused and `ab` typed, Cmd+Z and Ctrl+Z
  inside the frame left the field at `ab` (and the document unchanged: the rig's frame has no undo service, so in the
  application the frame would most likely undo the document instead); the same View alone, on its own `HeadlessHost`,
  undid the field with Cmd+Z. The frame takes Undo before the View sees it; `keysToText()` true should hand it on, and
  the pilot has a case for it.
- holds: a card's `tooltip()` drew FunkGui's own box after the dwell (645 prims to 717), a second kind of hover help
  beside the Board's (`Tooltip`), so the sheet must dress it alike; at the host's zoom 125 % the frame and the View
  kept their logical size and a click on the search box still focused it (headless only: a real window's zoom not
  tried).
- cost: the frame with the View on its stage 0.032 ms a frame (p90 0.04), 0.076 ms with the View rebuilt every frame
  (60 elements); two runs, the second with a `-j3` build beside it, gave the same medians.

Also seen in its picture: FunkGui's default component look (underlined tabs, a dark field) is not ours; without a
sheet a `ui` screen does not look like the rest of the application (section 6).

### 3.4 Notes with its desktop preset

Configured from the deps source into a scratch folder (FunkGui at top level, desktop and bgfx on, bgfx.cmake and SDL
from `~/.tee-deps/src/` by `FETCHCONTENT_SOURCE_DIR_BGFX` and `_SDL3`, `FUNKGUI_DEPS_DIR` a scratch folder): configure
passed (25 s). There is no prebuilt shaderc in this deps cache (`ls ~/.tee-deps/tools`: no such folder; FunkGui looks
for `<deps>/tools/shaderc-v1.153.9385-561/shaderc` with its stamp, `cmake/FunkGuiDeps.cmake:171-182`), so
`cmake --build <scratch> -j3 --target funkgui_example_app` compiled bgfx's shader tool chain, bgfx, SDL and FunkGui
before the example: 1,253 steps, **11 min 2 s of wall, 31 min 20 s of CPU** (`time`), clang 18, no warning stopped it.
Run hidden on Xvfb as FunkGui's own `fg.examples.run.app` runs it:
`scripts/xvfb-run.sh ./funkgui_example_app --hidden --frames 30 --shot notes-gpu.png` printed
`wrote notes-gpu.png (1120 x 720, Vulkan)` and exited 0; the picture (Vulkan drawn by Mesa's software lavapipe, not a
GPU) shows the same window as the CPU rasteriser's, Inter and all. The example's `licences/` holds bgfx's, bx's, bimg's,
bgfx.cmake's, SDL's, stb's, nanosvg's and the bundled face's. The deps cache's folders were only read (`git status` in
each shows the bootstrap's own files and nothing else). Nothing in sections 3.1 to 3.3 depends on this build: it shows
that the example a pilot is measured against builds and runs on the real window path here. A frame on lavapipe says
little about a frame on a real GPU, so no GPU timing is given.

### 3.5 Many cards: a wrapping grid is never virtualised

GARAGE's demo library holds ten builds; the application ships many more (`find content/builds -name '*.json' | wc -l`:
308 files, not all of them builds GARAGE lists; the lead's count of what it lists is about 170), and the owner adds
their own. FunkGui's
`virtualList` (`include/funkgui/ui/Components.h:238-259`) is vertical only, full-width rows of one fixed height, and
the README says "No ... grid layout" (line 691): a `flexWrap` grid of cards is built whole at every rebuild. Measured
with a scratch View (appendix D: each card 16 elements, as GARAGE's card shows: name, badge, kind, description, two
readouts of three lines, a `canvas()` curve; 696 x 574 at density 2, same method as 3.2):

| ms, median (p90) | 170 cards, `flexWrap` | 170 cards, packed rows | 400 cards, `flexWrap` | 400 cards, packed rows |
|---|---|---|---|---|
| elements built | 2,725 | 271 | 6,405 | 271 |
| at rest, tick + draw | 0.017 | 0.016 | 0.018 | 0.029 |
| a full rebuild | 3.42 (3.63) | 0.18 (0.21) | 9.84 (11.2) | 0.31 (0.34) |
| a card chosen (rebuild) | 3.48 (3.69) | 0.21 (0.29) | 9.28 (10.2) | 0.32 (0.35) |
| a key in search (filter, rebuild) | 2.87 (3.47) | 0.20 (0.30) | 7.71 (10.6) | 0.21 (0.25) |
| a wheel step | 0.08 | 0.25 | 0.38 | 0.39 |
| hover | 0.024 | 0.022 | 0.032 | 0.037 |

"Packed rows" is a `virtualList` whose every row is a `flex()` of N cards, N computed from the width
(`(w + gap) / (232 + gap)`), the row 174 px tall. The plain grid costs a fifth of a 60 Hz frame on every key and click
at 170 cards and over half of one at 400; the packed rows cost what Notes does. **The pilot packs cards into virtual
rows**, which costs: rows keyed by index (a card's `appear()` replays as its row scrolls in, README:577), the column
count recomputed on resize, and a card cannot span rows. Reported to the lead as kind M ("no virtualised grid").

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
3. **The frame's dialogs and SETTINGS** (`AskDialog` 344, `KeyDialog` 366, each `.cpp` and `.h`; `TryFirst`, the
   units page): FunkGui's
   `dialog`/`modal` (focus trapped, Escape) fit them well; too small to judge the cost of a workspace, and they are
   the frame's (U1), not a stage.
4. **LISTEN** (1,090): a plan with drags and a column; mostly drawing with three buttons.

Not candidates: AIR, EXHAUST, ENGINE, VALVES, CAR, TUNE, SCOPE, DRIVE: their stages are drawings (0 or 1 kit widget
in AIR, CAR, EXHAUST, VALVES) or editors drawn by hand (the cam editor, the map). As Views they would be one
`canvas()` each with the present code inside it unchanged: nothing to learn from a pilot, little to gain.

**Why the inspector is not the pilot, but the step after it.** The inspector's Rows (`FieldInspector`, 2,560 lines with
its header) are the most layout-and-controls screen there is, and they fit FunkGui well (one fixed row height: a
`virtualList`), but every workspace's every field passes through them, the assistant edits through them, and every
`frame.inspector.*`, `a11y.help.inspector` and `ui.page.*` test reads them. A pilot there would put every workspace at
risk to learn what GARAGE can show alone. After GARAGE has settled the adapter, the keys, the ids and the sheet, the
Rows are the screen that gains most (section 5, "the inspector as a View").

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
| Typed text | FG1's `frame.keys.unicode` aimed at the View's fields (search, Save as, notes): `"é°→"` typed reads back whole. Today's kit `TextField` drops it (finding M-9: FunkGui's `text::LineEdit` keeps ASCII 32..126 only, `include/funkgui/text/LineEdit.h:9, 34`, `src/text/LineEdit.cpp:18, 57`); `ui::textInput` keeps UTF-8 | the View's fields keep it |
| Accessibility | every control named; a press through the frame (`AppFrame::a11yAction`) acts | a case |
| The look | goldens regenerated (all 15 `garage*` files move: the primitives differ by construction), one line of reason per group; a contact sheet of old and new side by side at 1100 x 700 and 1600 x 1000, densities 1 and 2, graphite and paper, and narrow (the smallest frame's 696-px stage, where today's bar wraps to two lines) | the owner looks |

### 4.3 The estimate (an estimate, from section 3.1)

Today's GARAGE view is 1,111 lines; of its `.cpp`'s 981, about 515 are what `ui` does (layout 142, drawing 224,
hit-testing, wheel and scroll 75, accessibility 22, text fitting 51), 165 make the items (they become `build()`), and
about 230 are logic that stays. Notes says a screen of like content and more features is about 1,000 lines of `build()`
and commands plus 220 of theme. So: **a `GarageView` of about 600 to 800 lines** (build and handlers about 350 to 450,
logic kept about 230, its rules about 80), **an adapter of about 60 lines** (`inner()`, size, attach, `drawKey` from
`needsDraw()`, the 28-bit id table) **plus one clause in `keysToTextIn`**, the packed rows of 3.5, and **a first shared
sheet of about 150 lines** (section 6) that later screens reuse. Test changes: mostly the locators. One package, one or
two sessions.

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
  states, transitions of paint and of entry (`appear()`; there are no exit transitions, and layout properties are
  tweened, not transitioned), dialogs and popovers, accessibility for free, and **text entry in any language**:
  `ui::textInput` and `textArea` keep UTF-8, while every text field of ours is built on FunkGui's `text::LineEdit`,
  which keeps printable ASCII only and drops a typed "é" or "λ" (FG1's finding M-9; the kit's `TextField` in GARAGE's
  Save as, notes and search, and the inspector's value box), which today's screens cannot mend without an editor of our
  own; keeps its drawing unchanged inside `canvas()`. Loses: the kit's widgets as they are (FunkGui's components look
  and size differently until the sheet says otherwise; there is no stepper, no gauge, no map or curve editor: those stay
  kit widgets drawn in a `canvas()`, or are rebuilt); hover help as the Board gives it (`Element::tooltip(text)` is
  FunkGui's, a different box); the exactness of placing every pixel by hand (edges snap to whole px; a test that pressed
  `x, y` computed from our constants presses `bounds(id)` instead).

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

- **Deleted**: from the application's path, the run-time `.gui` text: the seven `inspectorPage()`s return an
  `Outline` instead (`ui/kit/inspect/Outline.h`: headings, fields, tables, notes, results, actions, absent fields: it is
  already the format-free model of a page), `pageGui()` (`Binding.cpp:477-525`, 49 lines) goes from the inspector's
  path, and the inspector's `FieldPage` (`AppFrame.cpp:854-878`) and the `Outline` read from a `GuiPanel`
  (`Outline.cpp`, 125) go. A table alone (map, curve) is shown in a View (`canvas()` around the kit's `MapEdit` and
  `CurveEdit`) instead of a `GuiPanel`. `ui/kit/gui` then serves `RefPanel`, `fx` and `tests/ui/panels/kinds.gui`
  only: it can move under `ui/ref/` whole, its 11,785 lines unchanged and no longer on the application's path.
- **Written**: the Outline builders. What the seven do today (`inspectorPage()` sizes: exhaust 10, car 14, air 42,
  tune 13, listen 41 at `ListenWorkspace.cpp:221-261`, valves 89, ENGINE calling `sidebarPage()` at
  `ui/views/engine/EngineSidebar.cpp:643`, 171 lines): exhaust, car and air write no `.gui` themselves, they pick fields
  and call `pageGui()` (`ExhaustWorkspace.cpp:102`, `CarWorkspace.cpp:206`, `AirWorkspace.cpp:135`); listen and valves
  write through `pages::page()` (`ui/views/engine/PageText.h:80`); tune writes its text inline; ENGINE's sidebar writes
  results and actions. So three are a call changed, two are one helper rewritten, two are real work. The generated
  pages' builder exists only in part: `outlineOf(doc, fields)` (`Outline.cpp:84`) touches no `.gui`, but today it serves
  the inspector's search results (`FieldInspector.cpp:230`) and one test (`tests/ui/build/BoreFloorTests.cpp:48`), and
  it emits headings, fields and tables only. The generated pages also carry a section's notes (`withNotes`,
  `AppFrame.cpp:39`, 805), the `absent` lines the frame writes into the text (`AppFrame.cpp:795-799`) and the split at
  60 controls (`splitPages`, `AppFrame.cpp:801, 833`): the builder must add those three. Then the table page as a View,
  and the screens one by one as in (a).
- **Risk**: moderate and spread: each step stands alone. The `.gui` text is also the inspector's test vocabulary
  (`inspectorNotes()`, `ui.gui.*`, `ui.page.*`): those tests move to the Outline.
- **Accessibility**: as (a). **Inspector**: simpler (no text written to be parsed back); `RowsPage` and
  `FieldInspector` unchanged. **A hand-laid Workspace**: as in (a).

### The inspector under each option

The inspector is where `.gui` lives at run time, so here it is by file. Today: text (`pageGui()` or a workspace's) →
`FieldPage` (`ui/kit/bind`, a `GuiPanel` built, laid out and never shown) → `outlineOf(page)` reads the reader's tree
(`page.spec().gui.nodes`) → `RowsPage` and `FieldInspector` draw the rows; a table alone is the one `FieldPage` shown.

| `ui/kit/inspect` (3,077) and the `.gui` path | (a) | (b) | (c) |
|---|---|---|---|
| `Outline.*` 166: the page's model | stays | stays; reads the reader's `GuiSpec` tree directly, with no `GuiPanel` between | stays; built in C++ (above) |
| `FieldInspector.*` 2,560: the Rows | stays | stays, or becomes a View (below) | stays, or becomes a View (below) |
| `RowsPage.*` 192: the Rows as the frame's pane | stays | shrinks to the adapter if the Rows become a View | the same |
| `PartCard.*` 159: the card on the stage | stays | as the Rows (it is their `list` style) | the same |
| the `FieldPage` behind each page (`Binding.cpp:780-869`) | stays | for a table alone only, as the builder's map or curve element | gone; the table page a View around `MapEdit`/`CurveEdit` |
| `GuiSpec.*` 2,242 on the inspector's path | yes | yes: it is the format | no |
| `GuiPanel`, `GuiView`, `GuiLayout`, `GuiItems` on the inspector's path | yes (built, not shown) | no (option (b) deletes them) | no |

**The Rows as a View**, under (b) and (c) alike (they draw an `Outline`, wherever it came from): FunkGui has each part
they need. One row height (a `virtualList`, as Notes' list); the value typed in place (`textInput`, one line, with its
caret, selection and undo); a choice and the SECTIONS menu (`select`, the host's menu, anchored); the filter (a
`textInput` above the list); the heading pinned above the rows (a `div` outside the list); a group folded (state by
id); a scrub (`onDrag`), a nudge (`onWheel`), Delete for the default (`onKeyDown`); each row named for a screen reader
as a slider, a switch or a menu (`role`, `label`, `a11yValue`, `a11yRange`; set, increment and decrement through
`onA11yAction`); hover help (`tooltip`, a different box from the Board's). An estimate from GARAGE's share (3.1: about
half of a hand-laid view is what `ui` does): **a Rows View of 1,000 to 1,400 lines** in place of `FieldInspector`'s
2,560. It is the screen that gains most and risks most (section 4.1): the step after the pilot.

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

- `look::Palette` (`ui/app/Look.h:39`): the stages' and the frame's, 134 lines that name it
  (`grep -rn 'look::Palette\|Palette::of' ui`: 105 in `ui/views`, 29 in `ui/app`);
- `Look` (`ui/kit/widgets/Widget.h:27`): the widgets';
- `style::Palette` (`ui/kit/gui/Style.h:18`): the assistant's chat, from TestingPlayground;
- `looks::panelColor` (`Looks.cpp`): the named colours a `.gui` file may use, tuned per theme.

The only literal colours outside them: Look.h's ten (five meanings, two polarities), Widget.h's error red (two) and one
black in `FieldInspector.cpp:2019`. Colours mixed in place:
`grep -rnE 'funkgui::(premix|mix)\(' --include=*.cpp ui assistant` gives 96 calls, 76 of them in the seeded
`GuiItems.cpp` (58) and `Looks.cpp` (18), 20 in ours (`widgets/Basic.cpp` 12, `ref/Strip.cpp` 7, `widgets/Tables.cpp`
1).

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
| `gap` | 10 | `kGap` in three workspaces (GARAGE, LISTEN, SCOPE) and the chat (`ChatView.cpp:14`); others 6, 12, 30, 56 |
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
(11/0.4/0.03 at `Look.h:122`, which Widget.h repeats as `kWidgetText` at `Widget.h:58`; 12/0/0 at `Style.h:59`;
12/0.4/0.03 at `Tooltip.cpp:18`) and a 7-px `kPrint`
in the seeded VU face's figures (`Looks.cpp:21`), under ui-design.md's 10-px floor: the sheet is where to settle them.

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

## 7. What a View hosted as a workspace needs from `ui/app` (from the spike)

1. **The adapter**: a `Workspace` whose `inner()` is the View, sized to the window in `layout()` with the stage given
   to the View, the View attached in `attached()`, `drawKey()` moving when `needsDraw()` is true, `moving()` from
   `wantsFullRate()`, no ground of its own (the View's root is transparent outside the stage). The spike's is 40 lines.
2. **Keys** (ours, one line): `keysToTextIn` (`AppFrame.cpp:937`) asks a View `wantsTextInput()`; then Undo in a
   View's field goes to the field (3.3, gap 3), checked by a case.
3. **Accessibility ids** (M-6, about 20 lines): remapped into 28 bits for `Panes`, the table rebuilt when
   `a11yRevision()` moves (or `Panes` keeps the table), with a case that presses through the frame.
4. **The sheet** of section 6, or the screen does not look like the others.
5. **Live drawing** repaints by `requestFrame()` from `update()` when what it reads moved (today's `drawKey()`), never
   by rebuilding every frame.
6. **FG0's `rejected == 0`** holds in the rigs whatever the Panel is; FunkGui's `keysIgnored == 0` (FG1's) for typed
   input.
7. **Seen holding in the spike, no work**: a click focuses the View's field; typing reaches it; FunkGui's `tooltip()`
   shows (a second look of hover help, for the sheet); the host's zoom leaves the View's layout and its clicks right.
8. **Many items**: a grid of cards packed into `virtualList` rows (3.5), never a plain wrapping grid of hundreds.

## 8. FunkGui's stated limits that bear on the pilot

From `CHANGELOG.md`'s "Not in this release" (lines 230-233), the README's "What it is not" (685-691) and the headers.
One line each: does it bear on GARAGE, and what the pilot does.

| Limit | Bears? | The pilot |
|---|---|---|
| no grid layout; `virtualList` vertical only, rows of one fixed height (`Components.h:238-259`) | **yes** (3.5) | packs N cards a row in a `virtualList`, N from the width; reported as M |
| `appear()` replays when a virtual row scrolls in (README:577); rows keyed by index | yes, mildly | no `appear()` on cards; a new build's card is marked by colour, not motion |
| no exit transitions; layout properties do not transition | mildly | the compare mode switches at once (as today); a width that must move is a `cx.tween` |
| clips are rectangles; hit boxes ignore rounded corners; eight clips deep | mildly | cards keep 6-px corners drawn, the scroll container clips square (as today's stage does); a press in a corner's 2 px counts |
| no popups that leave the window (tooltips, popovers, `select`'s menu are drawn inside it) | no | GARAGE's menus and the load question are inside the window already (the frame's `ask`) |
| no group opacity (`opacity` multiplies into each descendant) | no | nothing in GARAGE is faded as a group |
| no text shaping (one code point one glyph, left to right) | no | the bundled face, ASCII names, as today; FG5's question for prose |
| no stepper among the components | no (GARAGE has none); yes for DYNO | DYNO's pilot would build one from `div`s and `onWheel`/`onDrag` |
| no desktop accessibility (no screen reader on the desktop hosts) | no more than today | the tree is listed and tested (`unnamedControls`); accessibility.md's route (a) serves both |
| an input method's composition | not a limit: `textInput` and `textArea` take it (README:454, 557) | nothing |

## 9. Recommendation and cost

1. **When the owner says so, one package, `UI-P1`: the GARAGE pilot** (section 4), with the adapter, the gaps mended
   (7.2, 7.3), the packed rows (3.5) and the first shared sheet (6.1), on the trial branch, comparing old and new by
   4.2. One package, one or two sessions; about 1,000 lines written (estimate, 4.3), none deleted until the owner
   chooses.
2. **Independently of `ui`, one small package `INSP-1`**: the inspector builds its `Outline` directly: the generated
   pages through `outlineOf(doc, fields)` given the notes, the `absent` lines and the split it lacks (section 5 (c)),
   the seven `inspectorPage()`s as Outline builders; the table page stays a `FieldPage` for now. It is (c)'s first step
   and harmless under (a). If the owner chooses (b), it is not done.
   **Where each can land.** `INSP-1` uses no FunkGui 0.29.0 at all: `Outline`, `outlineOf`, `RowsPage`,
   `FieldInspector` and `FieldPage` are all on today's pin (0.28.0) and it touches no `funkgui::ui`; it can go to the
   integration branch and to `main` on its own, today. `UI-P1` cannot: it needs `funkgui::ui`, which exists only at the
   trial pin, a commit on pull request 39's branch, so it lands on `claude/funkgui-029` and reaches `main` only when
   that pull request is merged and the pin is made again on FunkGui's `main`.
3. **Then, on the pilot's figures and the owner's look at the contact sheet**: if yes, option **(c)**, screen by screen
   where a screen is mostly layout and controls: DYNO's plan, the dialogs and SETTINGS, LISTEN's column; the frame's
   bars last (AppFrame is 2,456 lines and every test passes through it). The drawn stages stay `canvas()` around the
   present code, which costs one package for all of them if ever wanted, and buys nothing visible. `ui/kit/gui` moves
   under `ui/ref/` when nothing else includes it. A cost in packages, an estimate: **4 to 6 packages after the pilot**
   for the controls-heavy screens and the frame.
4. **Then the Rows as a View** (section 5, "The inspector under each option"): the screen that gains most, after the
   pilot has settled the adapter, the keys, the ids and the sheet. One package; an estimate of 1,000 to 1,400 lines in
   place of 2,560.
5. **Not (b)**: about 7,250 lines deleted for a builder of 1,200 to 2,000, and the gain lands on the reference panel, a
   developer's view; the Rows, which matter, are the same work under (b) and (c).

## 10. Questions only the owner can answer

> **QUESTION 1 DECIDED, 23 Dec 2026.** The lead asked, after laying out the three options and recommending (c): "Go with
> `.gui` for the simulator's panels only, starting with the parameter page change?" The owner: **"yes"** (about 11:56
> UTC, in the lead's session). So:
> - **Option (c).** `.gui` stays as the format of the simulator's own panels only. The application's screens are built
>   on FunkGui's `ui` layer, screen by screen. Not (b): `.gui` does not become the application's screen format.
> - **`INSP-1` starts now** (section 9, item 2): the inspector builds its `Outline` directly and stops writing `.gui`
>   text at run time.
> - **What the yes does NOT start,** as the lead told the owner when asking: any screen's conversion. That still waits
>   for the owner's look at the GARAGE pilot and for questions 2 to 5 below, which remain open. The drawn stages keep
>   their present code.

1. **`.gui`**: does it stay as the simulator's panels' format only (c), become the application's screen format (b),
   or stay as it is (a)? And may the inspector stop writing `.gui` text at run time (`INSP-1`), which every option but
   (b) allows?
2. **The look of FunkGui's components**: should `button`, `textInput`, `tabs`, `dialog` be dressed exactly as today's
   kit widgets (spaced capitals, our faces and heights), or is FunkGui's default component look acceptable where it
   differs? The pilot's contact sheet shows both.
3. **One face or two**: after phase 1, prose is already Inter (FG5 puts the chat, the help texts and GARAGE's notes in
   the upstream's variable face, pinned, Greek drawn); the bundled monospaced face keeps every figure, gauge and table.
   The question left is whether a `ui` screen's labels and buttons follow the prose into Inter or stay in the bundled
   face (whose sizes carry over exactly, section 6.1).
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
2^28, a press through `AppFrame::a11yAction` and one on the View directly; then the timed loops; then Undo (a gesture on
the document, `ab` typed, Cmd+Z and Ctrl+Z, and the same View alone on its own host), a card's `tooltip()` after 1.5 s
of hover (the primitives counted), and the host's zoom at 125 % with a click on the search box.

**D. The card grid.** In A's project, `grid.cpp` over `FunkGui::core`: a View of 696 x 574 with a search `textInput`
and N cards (16 elements each, one a `canvas()` drawing a 16-point polyline), either a `div().flex().flexWrap()` of all
of them in an `overflowYScroll()` container or a `virtualList` of rows 174 px tall, each a `flex()` of
`max(1, (w + 10) / 242)` cards; `HeadlessHost` at density 2; timed as A: 200 frames at rest, 200 full rebuilds
(`invalidate`), 200 hovers, 100 clicks on cards, 100 wheel steps, 60 search keys. `./grid_bench 170`,
`./grid_bench 170 virtual`, and the same at 400.

