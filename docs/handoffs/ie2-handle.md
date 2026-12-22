# IE-2: the shared handle, its header (session V, 22 Dec 2026)

*`ui/kit/handles/`, for the cams' package, IE-3 and IE-1. The plan is [interactive-editing.md](../plan/interactive-editing.md), section 3.*

## State (22 Dec, 17:33 UTC)

**1 to 4 ARE ON THE BRANCH since 15:26 UTC**, push `cd42999d..22535b7a`: `eff01f1e`, `7f9fb020`, `afba026f`, `6e7b2ef0`. The rest is filed, a commit each for `git am`, and waits for the
lead's word. IE-1's twelve are on the branch, so they go straight on the tip: all seven applied in order on `4b708a1a`.
**5 and 11 land together, in one push, 5 first** (the lead, 17:08): 5 alone would throw away a small change made with Shift.

| # | Patch (`patches/`) | What | sha256 |
|---|---|---|---|
| 1 | `ie2-handle.patch` | The handle; unchanged since it was filed | `1d43eec2a38a2a5e35999fb2cbf4f86cddf1d028875b2e109a83685d21072d00` |
| 2 | `ie2-handle-2.patch` | The gesture opens at the press; the place let go of is written; what IE-C and IE-3 asked for | `7afa67c2b45c53cd179c9019c40c4d423a610426a5e01ebd13b6416afd4df1e9` |
| 3 | `ie2-rows-press.patch` | The inspector's rows open theirs at the press too; Shift in mid-scrub gears what follows; the place let go of is written | `094b1322be51be44c616835b7868ed415a0499a544844c12aeb7f7b975fcc392` |
| 4 | `ie2-burst.patch` | A burst is no held drag; a trackpad's small events add up; back where it began; the reviewer's gaps | `5132f1ad2b38c3ee856a18901db8e6f1844ee3f28e253273b77407093fb25085` |
| 5 | `ie2-burst-owner.patch` | Whoever opened a gesture closes it when it is destroyed; a drag back to its start is taken back whole | `7408d238c180f292f4c35261098bfc33bdada941a6e5c146b76953d69971babe` |
| | *IE-1's four* | | |
| 6 | `ie2-tab-case.patch` | One case, tests only: drag, Tab, Escape | `3852d01711eed10a0b59ec566438158e8904b5e6c161e125126041473cade4bb` |
| 7 | `ie2-gesture-watch.patch` | Tests only: no script of mine leaves a gesture open | `aaa445d820be62b0c5e8c6ea5ef2c130b271fb1790b6e388da0242012caaa85d` |
| 8 | `ie2-handle-inks.patch` | Tests only: what the handle's inks say, on both themes | `0f2546c0c156353d00436a5dcd1aa49910e09adcd11584f83d79f1898916c16c` |
| 9 | `ie2-shift-tab-in.patch` | Shift+Tab into a stage's handles begins at the last | `fba483dbdbb4df430742cf0c339d9d000a00e4f6698d59a8f784c72ff24950f0` |
| 10 | `ie2-wheel-cases.patch` | Tests only: the reviewer's two gaps in the rows' wheel | `37abbf6f97e4c7021894307ed84973915da9ae306f7385938ad774946e40484b` |
| 11 | `ie2-scrub-back.patch` | **Mends 5:** a small change made with Shift is no return to the start. It also applies right after 5 | `de2a8c96c291e2e82f8e130414a9ffe1e4763393ca5a93091607b31fe4574d8a` |

| Built and run (Linux dev, no warning, no golden moved, lint ok) | The whole default tier | Nightly |
|---|---|---|
| 1 to 3, on IE-1's mended first patch | 783 of 783 | 6 of 6 |
| 1 to 4, on IE-1's seven of 12:33 | 814 of 814, 1321 s | 7 of 7 |
| **1 to 5, on IE-1's eight as they landed**, at `e8efd614` | **825 of 825** | **7 of 7** |
| **1 to 9, on IE-1's twelve**, at `f47c2a0f` | **844 of 844** | **7 of 7** |
| 10 | `inspect.wheel` passes; both its breaks fail it (`FieldInspector.cpp` 1220, 1230) | not run |
| 5 to 10, on `4b708a1a` | 382 of 382 interface cases, without `ui.build.tune` | not run |
| **5 to 11, on `4b708a1a`** | **845 of 845** | **7 of 7** |

The seven nightly cases: `ui.build.inspect.pictures`, `.rows.pictures`, `.rows.focus.pictures`, `.tunenightly`, `.reverse`; `shell.app.cases.nightly`; `ui.frame.pictures`.

- Every file of these patches is compiled by the dev tree; none is the application's alone.
- **Not run:** the first two patches without the third; macOS, Windows, a real window, a person's hand. The keyboard is tested alone (`handle.keys`: "86 x 86", arrows, Shift, Delete, both values, the next
  handle, Escape).
- The pictures of `handle.picture` go to `out/ui/handles.png`; look at them, they are no golden.

## The second patch

Everything is additive: a stage written against the first builds unchanged.

- **The gesture opens at the press** (the lead's ruling, 11:16), so a Shift pressed before the first move is already the drag's. A press that never
  moves closes it empty, before the typing opens: no undo step, and the redo steps stay. `held()` still begins at the third pixel.
- **A fault of the first patch, mended:** press, then Shift, then move made the value jump, because the travel up to the first move was not geared.
- **Escape between the press and the first move** lets go: nothing opens on the release.
- **Where the hand lets go is written**, in the same step, though no move reported it; let go 3 px or more from the press with no move between, it is a
  drag and not a press that types. When the window takes the pointer away (`closeGestures`), the last real move's value stays and nothing opens.
- **Shift let go of in mid-drag** no longer rounds the tenth just found: it stays until the hand has moved half a whole step.
- **`busy()`:** `held()`, else the handle whose wheel or arrow burst is still open. Keep the scale while it is not -1.
- **`doubted(handle)`:** the doubt as it is said now, for a test.
- **`HandleDef::pairRefused` and `setPair`:** a typed pair judged together, before anything is written, and written at once. With `pairRefused` this
  also ends the moment in which the simulator could see half of a refused pair.
- **`HandlePlace::fixed`:** the dimension and number are drawn and nothing takes them: no press, wheel, Tab or key. A screen reader gets text.

**The rows** (`ie2-rows-press.patch`): the press on a number opens the gesture, the release closes it before the typing. Shift pressed or let go
in mid-scrub gears what follows, and the value there stays. Where the hand lets go is
written, as a handle does; a press the window takes away keeps the last real move's value.

## The fourth patch (`ie2-burst.patch`)

- **An undo, a redo or F6 within the half second after a step** acts on that step; it was swallowed. The frame closes the burst (IE-1's `closeBursts()`,
  through `closeGestures()` and `keysLost()`); `edit(undo)` and `edit(redo)` close it too. With no pointer held, `keysLost()` keeps the focus, the keys and the typing.
- **A wheel step and a drag right after it** are two steps, and Escape takes back the drag alone: on one stage, in the rows, and between the two.
- **The wheel: a notch a step** (`ui/kit/inspect/WheelSteps.h`, for handles and rows). A notched wheel's event is one step, as before. A trackpad's small events add up
  to FunkGui's `scroll::kWheelNotch`, 100 points; what is left over goes when the burst rests.
- **A swipe that began by scrolling the rows goes on scrolling them** until it has rested half a second. Measured before, and the same text is on `main`: 300
  points over the values' column scrolled the rows 30 px and then took Bore/stroke from 1.0 to 0.6. Now: 300 px, and no value moves.
- **A drag brought back to where it began** leaves what was stored, to the bit: past a stop, and a derived size stays derived.
- **Tab to the first handle takes its part** (`HandleDef::taken`), as Tab on to the next did. Found while writing the reviewer's cases.
- **Tab in a drag** is the frame's to stop: `Board::key` takes Tab before it asks an item that does not claim every key.

## The fifth patch (`ie2-burst-owner.patch`)

- **The fault (VER-E's, in today's application):** one notch of the wheel over a row that remakes its page left the document's gesture open for good. My four did not cure
  it. `ie1-table-left` cures it from the frame; this is the owners' own last line.
- **Destroyed with a burst or a drag open, each ends what it began:** `HandleSet`, `FieldInspector`, and the tables and curves a page makes (`FieldMapEdit`, `FieldArrayEdit`, `FieldCurveEdit`). The step is made, and
  undo takes it back. Told that the keys are lost, the rows and every `MapEdit` close their burst too.
- **Does the document outlive them (read)?** Yes: the frame has it by reference, and a page's table holds its source as a base. **TUNE's tables do not:** their sources are members of
  the workspace and go before its items, so `~MapEdit` itself must not touch the source and does not. Those tables go only with the frame.
- **A page's curve (`FieldCurveEdit`) too, a belt:** its only open gesture is a point's drag, and IE-1 reads no way that leaves one open today, since
  `makeInspector` closes every page's gestures first.
- **WHAT THE NEXT CHANGE MUST NOT DO:** end a gesture from `~MapEdit` or `~CurveEdit`, or from any item's destructor through an object its workspace owns. TUNE's sources are
  freed before its tables. Call `closeEdits()` from the class that holds the source, as `Binding.cpp`'s do.
- **The first form of these cases caught nothing:** the test's host closed everything before it went. They now destroy the panel under a host that lives on, as the frame does.
- **A drag brought back to its start** (H2's question). The first patch wrote its exact starting value, or for a derived size the size in use; the fourth, the stored value exactly.
  Neither was enough: the first write had already removed the field's source. Now the gesture is taken back (`abandonGesture()`) and the source is there again, on a handle and
  on a row, with or without `h2-empty-gesture`. A handle of two values does so when both are back; with one back, that one is written exactly. A press that never moves writes nothing.
- **Outside my paths**, on the lead's word for the table: `ui/kit/widgets/Tables.{h,cpp}`, and three lines in `ui/kit/bind/Binding.cpp` (IE-1's, which has no objection), where a page's tables are made.

## The four small ones (6 to 9)

- **`ie2-tab-case`** passes on `ie1-shift-tab`; it failed without it.
- **`ie2-gesture-watch`:** IE-1's `GestureWatch` in the rigs of `HandleTests.inc`, `InspectTests.inc` and `HandleFrameTests.cpp`. No case of mine left a gesture open. Shown to
  bite: a release that forgets to end the drag fails `handle.drag` by name of the press.
- **`ie2-handle-inks`:** the doubt's and the stop's words and the hatched edge are amber on graphite and on paper, and nothing else is; a refusal is the error's; a derived size is dim.
- **`ie2-shift-tab-in`:** a set gave any focus to its first handle, so Shift+Tab from the button after it passed all the others. An item is not told which way a Tab came, so the
  board now says it: `Item::focusCame(step)`, nothing by default. A stage with an order of its own passes the step: `focusByKey(item, -1)`.
- **Outside my paths, confirmed by the lead (15:07):** `ui/kit/gui/Items.h` (the new call), `ui/kit/widgets/Board.{h,cpp}` (who makes it), and one more include in `tests/ui/Tests.cpp`.

## A fault of the fifth patch, and its mend (`ie2-scrub-back.patch`)

A row's scrub is taken back whole when it is within half a px of where it began. While Shift is down that is half a px of the **fine** travel, which is right: one px of the hand is
already a change. But as soon as Shift was let go of, it was judged by the **plain** step, ten times wider. So a change of up to four px made with Shift was thrown away when
Shift was let go of before the mouse. Found by VER-E's reading, then reproduced. Now it is judged finely once Shift has left a value of its own. **A handle never had it**, and a case
holds that now.

| Broken | Line | Fails |
|---|---|---|
| Judged by the plain step after Shift | `FieldInspector.cpp` 1155 | `inspect.scrub` |
| Judged by the plain step under Shift | `FieldInspector.cpp` 1155 | `inspect.scrub` |
| Ten times too wide always | `FieldInspector.cpp` 1156 | `inspect.scrub` |
| Out again after it was back, it forgets that it has written | `FieldInspector.cpp` 1162 | `inspect.scrub` |
| A handle pressed, not yet moved, then destroyed stays open | `Handles.cpp` 100 | `handle.owner` |
| The handle takes such a change back | `Handles.cpp` 464 | `handle.release` |

## In short

- One `HandleSet` a stage, an `Item` the workspace makes, lying over the whole stage. It takes a press only on a grip or a
  number. Every other press is the workspace's, as today.
- The view says **what** a handle changes (once) and **where** it is (every `step()`). The view keeps drawing the part, and
  the part as it was. The set does everything else.
- Undo steps, Escape, Shift, steps, stops, typing, keys, wheel and accessibility need no code in a view.

## For the cams (`ui/views/valves/**`)

Today's `handleAt`, `dragTo`, `drag_` and their pointer overrides go; `handlePoint` becomes the `grip` given to `place()`.

```cpp
// the peak: across the centreline, up and down the lift; typed "110 x 8.6"
peak = handles->add({ .name = "Intake cam", .x = centre, .y = lift, .grip = GripShape::ring, .taken = [this] { select("valve.intake"); } });
// each step():
handles->place(peak, { .grip = handlePoint(inPeak), .xPerPx = degreesPerPx, .yPerPx = -metresPerPx, .number = above });
```

- **A value that writes two fields** (the seat duration with the 1 mm duration, whose ramp is kept at the range's ends by its `stops`; a port's duration from either mark; a free valve's
  peak, which moves both its ends) is a `HandleValue` of the view's own: `info` says how it reads, `get` and `set` do the work. `set` is
  called inside the open gesture, so both writes are one undo step.
- **Stage A or B:** `get` and `set` ask which stage is engaged each time. Do not change stage under a held handle: ask `held()`.
- **The lift axis** stays still while `held() >= 0`, as it does today while `drag_ >= 0`.
- **Two grips close together** (the exhaust's closing and the intake's opening seat): the nearest takes the press, as today.
- **The room to the piston** is a `doubt`, not a stop.

## For the cylinder (`ui/views/engine/**`)

```cpp
bore = handles->add({ .name = "Bore", .x = boreValue, .pair = strokeValue,          // "86 x 86"
                      .doubt = [this] { return warningsOf(EF::bore); }, .readout = [this] { return sizes(); } });
handles->place(bore, { .grip = { wallX, y }, .xPerPx = 2.0 / k, .number = below,     // both walls move: 2 / k
                       .a = left, .b = right, .fromA = leftWall, .fromB = rightWall });
```

- **An engine of your own:** `fieldValue(doc, "engine.bore")`. **A listed engine** keeps its place in the list (the owner's answer 3):
  a `HandleValue` whose `get` works the bore out of the displacement and the ratio, and whose `set` writes those two.
- **Compression** uses `read`: the clearance is some 9 mm, so the view gears the pointer to it.
- **The scale** `k` is kept while `held() >= 0`, and refitted after.
- **Dimensions always drawn, thin** (answer 4): give `a` and `b`; the set draws the line, its arrows and the number at rest.
- **The simulator's own size:** `fieldValue` treats 0 as a value. A field where 0 means derived gets `derived` from the view, which knows the
  size in use (`cylinderOf`).
- **The sound on release**, if N1's cure is late, is not the handle's: it writes as the hand moves, always.

## For IE-1 (`ui/kit/bind/**`, `ui/app/**`)

1. **`FieldDoc`, the names I build on:** `virtual bool abandonGesture()` and `virtual bool gestureOpen() const`, meaning what
   `tee::Build`'s do. After an abandon in an open gesture the gesture stays open and still owes its `endGesture()`. `MemoryDoc` needs both, with the redo steps
   put back: my tests run on it.
2. **The keys: agreed with IE-1, 22 Dec.** The handle is an `Item` on a `Board`, never an element of a `funkgui::ui::View`. It holds the
   keys (`takesAllKeys()`) while it types and while the focus came by Tab, never because of a drag. `key()` takes Tab while there is another
   handle to go to and leaves it past the last. IE-1 tests that Escape reaches the stage's item while a drag is held.
3. **Undo while a gesture is open** (read, not run): `Build::undo()` has no guard for it (`host/src/Build.cpp:567`), where
   `MemoryDoc::undo()` does nothing (`Fields.cpp:168`). Cmd+Z in mid-drag would take back the step before, and the open drag would then
   record values from under it. I would have the frame ignore undo and redo while `gestureOpen()`.
4. Fault 2's cure and the "before" curve as in the plan; nothing in the handle depends on them.

## Outside my paths, in my patch

- `ui/CMakeLists.txt`: the one line that globs `kit/handles/` (the lead's word, 22 Dec 10:31).
- `tests/ui/Tests.cpp`: one `#include "kit/handles/Handles.h"`, because the test files are included inside its namespace.
- `tests/ui/CMakeLists.txt`: the tests' names and the new test file's.

## Decided

- **A press on a handle does not take the driver's keys; a Tab to it does.** So a person can drag the bore and rev the engine, and a
  person without a mouse can still edit. Escape gives the keys back.
- **Steps are round in the unit shown:** 1 mm, 0.05 in. With Shift a tenth of that.
- **A drag is relative.** The grip does not jump to the pointer.
- **Two values at most on a handle**, one along each axis, plus one paired by typing.
- **At most 31 handles a stage**, two accessibility ids each of an item's 64.

## To show the owner and ask to try, at the pilot's look

Each is a choice a person could want the other way.

- A mouse drag leaves the pedals and gears to the keyboard, so you can rev while you drag. Only Tab to a handle, or typing, takes them.
- After a click on a handle, Tab leaves the drawing's handles instead of going to the next one.
- A plain drag lands on whole millimetres; Shift gives tenths. A size that was 83.3 stays 83.3 until you have moved half a step.
- With Shift the hand travels ten times as far.
- A click without moving opens the number for typing.
- A typed number past a limit is refused with the reason; a dragged one stops at the limit.
- A refused number is dropped if you click elsewhere.
- Escape in a drag puts everything back, and the rest of that drag does nothing.
- The wheel over a handle or its number changes it.
- The wheel changes a handle that merely lies under the pointer. A trackpad moves it a step for each 100 points of a swipe. On the Mac a plain
  mouse wheel is reported like a trackpad and may need several clicks a step (read in FunkGui, not tried).
- On an engine from the list the rod's length is dim and cannot be taken. Resting on it says: "A listed engine's rod is the layout's: 3.3 times the crank's
  radius. Make it your own engine to change it." (IE-3)
- Delete gives the default, or the simulator's own size where there is one.
- The words while you drag stand beside the handle, over the drawing.
- A size the simulator works out is written dim, with the word "derived".
- The cams' lift moves in steps of 0.1 mm, and 0.01 mm with Shift, not the 1 mm other lengths use: a cam card quotes lift in tenths. (IE-C)
- Keyboard alone: F6 between the panel and the drawing. (IE-1)
- Shift held in a drag is the fine step, and does not dip the clutch. (IE-1, the lead's ruling)
- The head from below is drawn evenly spaced; the simulator knows sizes, not places. (IE-H)
- The head seen from below gets a fourth tab beside Bench, Phasers and Springs on the small stage, and on the large one the space above a
  shorter flow bench. (IE-C; a plan, not built)
- A mark is taken from up to 11 pixels outside its edge, about 16 from a ring's middle; today's cam marks take a press up to 11 from the
  middle. Where two marks stand close, the nearer one is taken: on the first engine, in the smallest window, the intake's opening and the
  exhaust's closing stand 12 pixels apart, and a press between them takes whichever is nearer; pull one away, or Tab to the other. (IE-C)
- An engine whose power has two equal tops says both, the highest first: "6200 or 5160 rpm", with no "at", on every card, in DYNO and on the
  ribbon. The other forms were "at 6200 or 5160 rpm" and "at 6200 / 5160 rpm". Widths: 94, 112 and 106 px; the narrowest GARAGE card has
  100. (W, the lead's ruling)

## Left out of the first build

- The ring on a part the assistant has changed: the document does not say who wrote a value.
- A screen reader's "press" opens the typing without moving the keyboard to it (the inspector's rows do the same). The cure is in `Board` (`ui/kit/gui/GuiPanel.cpp`, `a11yAction`): it needs the
  board to give the focus; nothing on the desktop calls it yet.
- "86 x 900", without `pairRefused`: the pair is judged with both values in place, so the simulator may see the first for a moment before both are taken back.
- Numbers along a vertical line, and dashed ghosts: FunkGui's M-15 and M-16.

## Each behaviour broken once (line in the unbroken file, and the test that fails)

| Broken | Line | Fails at (`HandleTests.inc`, before its last nine lines were added) |
|---|---|---|
| Taking hold moves the value | `Handles.cpp` 435 | `handle.drag` 114 |
| No round steps | 435 | `handle.drag` 109, and five more |
| Shift does not gear | 414 | `handle.shift` 135 |
| Shift pressed in mid-drag jumps | 423 | `handle.shift` 145 |
| Escape keeps the values | 472 | `handle.escape` 165 |
| Escape lets the press go on | 474 | `handle.escape` 168 |
| A stop is passed | 217 | `handle.stops` 283 |
| A stop takes a typed value | 618 | `handle.type` 219 |
| Half of a refused pair is written | 630 | `handle.type` 220 |
| An untouched press and Enter writes | 579 | `handle.type` 192 |
| A press takes the driver's keys | 380 | `handle.keys` 235, `handle.derived` 322 |
| Tab round to the pressed handle gives no keys | 533 | `handle.derived` 325 |
| Tab skips the second value | 715 | `handle.keys` 264 |
| The wheel's and the arrows' burst never ends | 29 | `handle.keys` 262, `handle.ways` 376 |
| 0 is not shown as derived | 141 | `handle.derived` 309, `handle.a11y` 414 |
| A derived size dragged down to 0 | 189 | `handle.derived` 320 |
| The last grip in reach, not the nearest | 311 | `handle.ways` 362 |
| A handle hidden while held leaves its gesture open | 538 | `handle.rest` 493 |
| Placing it again each frame draws a frame | 1053 | `handle.rest` 479 |
| Typing does not begin all selected | `ValueEdit.cpp` 164 | `handle.type` 192, `handle.keys` 246 |
| A typed value out of range is taken | `ValueEdit.cpp` 146 | `handle.type` 216 |

### The second and third patches

| Broken | Line | Fails at (`HandleTests.inc`; the rows in `InspectTests.inc`) |
|---|---|---|
| The gesture opens at the first move | `Handles.cpp` 396 | `handle.drag` 106, `handle.press` 163, `handle.escape` 318 |
| Typing opens before the gesture ends | `Handles.cpp` 465 | `handle.press` 165, `handle.pair` 236, `handle.type` 357 |
| A Shift before the first move does not gear all the travel | `Handles.cpp` 417 | `handle.press` 182 |
| Escape before the 1st move ignored | `Handles.cpp` 709 | `handle.press` 170 |
| A handle hidden while pressed leaves its gesture open | `Handles.cpp` 550 | `handle.press` 191 |
| `busy()` forgets the burst | `Handles.cpp` 237 | `handle.busy` 208 |
| Pair judged by the lone stops | `Handles.cpp` 630 | `handle.pair` 252 |
| Pair written one by one | `Handles.cpp` 639 | `handle.pair` 252 |
| Fixed number takes the press | `Handles.cpp` 327 | `handle.fixed` 281 |
| Fixed grip there | `Handles.cpp` 272 | `handle.fixed` 280 |
| Tab stops on a fixed one | `Handles.cpp` 688 | `handle.fixed` 288 |
| Fixed read as a slider | `Handles.cpp` 1015 | `handle.fixed` 291 |
| Reader steps a fixed one | `Handles.cpp` 1044 | `handle.fixed` 293 |
| Fixed keeps the keys | `Handles.cpp` 661 | `handle.fixed` 302 |
| Fixed keeps its burst | `Handles.cpp` 555 | `handle.fixed` 302 |
| Rows: gesture not at the press | `FieldInspector.cpp` 1110 | `inspect.scrub` 135 |
| Rows: never closed at release | `FieldInspector.cpp` 1146 | `inspect.scrub` 135 |
| `doubted()` empty | `Handles.cpp` 255 | `handle.busy` 212 |

Broken after the refiling (line numbers of the refiled patches; those above are some lines earlier):

| Broken | Line | Fails at |
|---|---|---|
| The place let go of is not written | `Handles.cpp` 470 | `handle.release` 219 |
| `closeGestures`' (0, 0) is written as a place | `Handles.cpp` 715 | `handle.release` 232 |
| A press the window takes away types | `Handles.cpp` 475 | `handle.release` 238 |
| Shift let go of rounds what is there | `Handles.cpp` 452 | `handle.shift` 151, `handle.release` 248 |
| Rows: the place let go of is not written | `FieldInspector.cpp` 1157 | `inspect.scrub` 206 |
| Rows: (0, 0) is written as a place | `FieldInspector.cpp` 1143 | `inspect.scrub` 214 |
| Rows: Shift in mid-scrub jumps | `FieldInspector.cpp` 1137 | `inspect.scrub` 173 |
| Rows: Shift gears nothing | `FieldInspector.cpp` 1133 | `inspect.scrub` 173 |
| Rows: an early Shift is late | `FieldInspector.cpp` 1131 | `inspect.scrub` 184 |

### The fourth patch

The first nine were broken before the last cases were added, so their test lines are earlier than in the file filed. The last nineteen are the reviewer's gaps.

| Broken | Line | Fails at |
|---|---|---|
| Undo leaves the burst open | `Handles.cpp` 808 | `handle.busy` 275 |
| Rows: a press leaves the wheel's burst open | `FieldInspector.cpp` 1016 | `inspect.scrub` 229 |
| Every smooth event is a step | `WheelSteps.h` 23 | `handle.busy` 297, `inspect.wheel` 335 |
| Ten tenths are not one | `WheelSteps.h` 26 | `handle.busy` 303 |
| The remainder outlives the burst (handle) | `Handles.cpp` 544 | `handle.busy` 308 |
| The remainder outlives the burst (rows) | `FieldInspector.cpp` 1001 | `inspect.wheel` 343 |
| Rows: a swipe changes what slides under it | `FieldInspector.cpp` 1201 | `inspect.wheel` 359 |
| Back where it began, a stop moves it | `Handles.cpp` 456 | `handle.release` 248 |
| Back where it began, a derived size is stated | `Handles.cpp` 460 | `handle.release` 259 |
| The Down arrow goes up | `Handles.cpp` 797 | `handle.inputs` 332 |
| The Down arrow is dead | `Handles.cpp` 797 | `handle.inputs` 332 |
| The wheel turned down goes up | `Handles.cpp` 523 | `handle.inputs` 284, `handle.busy` 417 |
| A right press takes a handle | `Handles.cpp` 392 | `handle.inputs` 295 |
| A menu's press takes a handle | `Handles.cpp` 392 | `handle.inputs` 295 |
| The document's refusal ignored | `Handles.cpp` 225 | `handle.refused` 380 |
| Delete leaves the second value | `Handles.cpp` 808 | `handle.inputs` 353 |
| A press on the second number types the first | `Handles.cpp` 496 | `handle.inputs` 305 |
| A press leaves a burst open | `Handles.cpp` 371 | `handle.busy` 470 |
| Lost keys leave a burst open | `Handles.cpp` 735 | `handle.busy` 454 |
| A lost focus leaves a burst open | `Handles.cpp` 729 | `handle.inputs` 342 |
| Tab on to a handle does not take the part | `Handles.cpp` 703 | `handle.inputs` 329 |
| Tab to the first does not take the part | `Handles.cpp` 573 | `handle.inputs` 325 |
| The reach is 14 px | `Handles.h` 147 | `handle.inputs` 280 |
| A controller's coarse step is a plain one | `Handles.cpp` 852 | `handle.inputs` 337 |
| A controller's coarse step down is a plain one | `Handles.cpp` 853 | `handle.inputs` 339 |
| A press never let go of (handle) | `Handles.cpp` 372 | `handle.inputs` 317 |
| A press never let go of (rows) | `FieldInspector.cpp` 1014 | `inspect.scrub` 228 |
| Cmd with a digit types | `Handles.cpp` 815 | `handle.inputs` 334 |

### The fifth patch

| Broken | Line | Fails at |
|---|---|---|
| The set gone, its burst stays open | `Handles.cpp` 98 | `handle.owner` 418 |
| The set gone, its drag stays open | `Handles.cpp` 100 | `handle.owner` 418 |
| The rows gone, their burst stays open | `FieldInspector.cpp` 1001 | `inspect.owner` 407 |
| The rows gone, their scrub stays open | `FieldInspector.cpp` 1001 | `inspect.owner` 407 |
| The rows' keys lost, the burst stays open | `FieldInspector.cpp` 1166 | `inspect.owner` 404 |
| A table's keys lost, the burst stays open | `Tables.cpp` 271 | `inspect.owner` 444 |
| A table gone, its burst stays open | `Tables.cpp` 276 | `inspect.owner` 447 |
| A table gone, its drag stays open | `Tables.cpp` 276 | `inspect.owner` 447 |
| A map's table does not close | `Binding.cpp` 153 | `inspect.owner` 447 |
| An array's table does not close | `Binding.cpp` 125 | `inspect.owner` 447 |
| A handle's drag back is only written back | `Handles.cpp` 485 | `build.dragback` 65 |
| A row's scrub back is only written back | `FieldInspector.cpp` 1156 | `build.dragback` 64 |
| A curve's drag is not closed | `Tables.cpp` 173 | `inspect.owner` 471 |
| A page's curve does not close | `Binding.cpp` 144 | `inspect.owner` 471 |

The last two came with the refiling; the lines in `Tables.cpp` and `Binding.cpp` above them are some lines earlier than in the file filed.

### The inks and Shift+Tab

| Broken | Line | Fails |
|---|---|---|
| A doubt in the error's ink | `Handles.cpp` 1003 | `handle.inks` |
| A doubt in the label's ink | `Handles.cpp` 1003 | `handle.inks` |
| A stop's words in the error's ink | `Handles.cpp` 1000 | `handle.inks` |
| A refusal's words amber | `Handles.cpp` 1000 | `handle.inks` |
| The hatched edge in the accent | `Handles.cpp` 958 | `handle.inks` |
| No edge under the hatching | `Handles.cpp` 970 | `handle.inks` |
| Paper takes graphite's amber | `Handles.cpp` 43 | `handle.inks` |
| Graphite takes paper's amber | `Handles.cpp` 43 | `handle.inks` |
| A derived size as strong as a stated one | `Handles.cpp` 937 | `handle.inks` |
| The word derived as strong | `Handles.cpp` 939 | `handle.inks` |
| The number in doubt or held not the value's | `Handles.cpp` 937 | `handle.inks` |
| The name in the value's ink | `Handles.cpp` 1043 | `handle.inks` |
| The refused box's edge in the accent | `Handles.cpp` 929 | `handle.inks` |
| Shift+Tab enters at the first | `Handles.cpp` 749 | `handle.tabways` |
| At one not shown or fixed | `Handles.cpp` 752 | `handle.tabways` |
| The board does not say which way | `Board.cpp` 136 | `handle.tabways` |
| Tab enters at the last too | `Handles.cpp` 749 | `handle.tabways` |
| A stage's own order does not say which way | `Board.cpp` 256 | `handle.tabways` |

## The headers

`ui/kit/handles/Handles.h`:

```cpp
// ui/kit/handles/Handles.h: the handles on a drawing (package IE-2; docs/plan/interactive-editing.md section 3): a part
// is changed by taking hold of it, its number beside it.
//
// One HandleSet a stage: an Item (kit/gui/Items.h) the workspace makes and that lies over its whole stage, holding every
// handle the stage has. It takes a press only on a grip or a number; anywhere else the press is the workspace's, as before.
//
//   In the constructor:  handles_ = &make<HandleSet>(ctx_.doc, ctx_.units);
//                        boreH_ = handles_->add({ .name = "Bore", .x = fieldValue(ctx_.doc, bore) , .pair = strokeH });
//   In layout():         handles_->setPlace(stage, true);
//   Each step():         handles_->place(boreH_, { .grip = { wallX, y }, .xPerPx = 2.0 / k, .number = {...}, ... });
//   While drawing:       if (handles_->held() == boreH_)  the scale is kept, and before(boreH_) is the old outline
//
// WHAT A VIEW SAYS   what a handle changes (one value, or one along x and another along y), and each frame where it is
//                    and how much a pixel is worth there. The view draws the part, and the part as it was (the ghost).
// WHAT THE SET DOES  hit test (the nearest grip), hover, cursor, drag, steps, Shift, limits, the wheel, typing, keys, focus,
//                    undo steps, Escape, Delete, the number and dimension line, words while it moves, accessibility.
//
// THE POINTER. A drag is relative: the value moves by the pointer's travel times what a pixel is worth, so taking hold never
// moves the part. Its gesture opens at the press (so that a Shift pressed before the first move is already the drag's, not
// the driver's clutch; a press that changes nothing leaves no undo step). It lands on round steps of the unit shown (whole
// millimetres; 0.05 in); with Shift the travel is geared ten to one and lands on a tenth of the step. The place where the hand
// lets go counts, whether a move reported it or not. One drag is one step of undo. Escape puts everything back, leaves no step, and
// the rest of that press does nothing. A press that does not move 3 px types the value, as does a press on the number. The wheel
// over a grip or its number steps it, a notch a step (WheelSteps.h: a trackpad's small events add up); a burst is one undo
// step until it rests half a second. A drag brought back to where it began leaves what was there, to the bit.
//
// THE KEYBOARD. Tab goes through the shown handles in the order they were added, and on; Shift+Tab back, entering at the last. Reached by Tab a handle takes the
// keys as a text field does (Item::takesAllKeys), because the arrows and digits are the driver's pedals and gears; Escape
// gives them back. A handle focused by a press does not take them: the engine can still be driven. Left and Right step x, Up and
// Down step y (either pair a handle of one value); Shift: a tenth. Enter types, a digit begins typing with itself; Tab in
// the typing keeps it and goes to the handle's second value, then to the next handle; Delete puts the default back.
//
// TYPING is the inspector's (kit/inspect/ValueEdit.h): in the unit shown or one it names, refused in words and never
// clamped. "86 x 86" (or "86x86", "86 mm x 3.386 in") sets a handle's value and its pair in one step, both or neither.
//
// 0 MEANS THE SIMULATOR'S OWN, where a value says so (HandleValue::derived): the number shown is the size in use, dim, with
// the word DERIVED; a drag starts from it and states it; Delete gives it back.
//
// LIMITS. A stop (Stops) is never passed by a drag, a step or the wheel: the handle stays there, its edge hatched, its reason
// said. A typed value past a stop is refused with the same reason. A doubt is amber words and stops nothing.
//
// Nothing moves that a hand does not move: at rest the set is settled and its draw key stands still. UI thread only.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"
#include "kit/inspect/ValueEdit.h"
#include "kit/inspect/WheelSteps.h"
#include "kit/widgets/Widget.h"

#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace tee::ui
{
    // What a value may not pass now, SI, and why ("a valve is used at the bore at most"): beside its field's own range,
    // which always holds. It is asked at every use, so it may follow other fields.
    struct Stops
    {
        double lo = -std::numeric_limits<double>::infinity(), hi = std::numeric_limits<double>::infinity();
        std::string loWhy, hiWhy;
    };

    // One value a handle changes. Usually a field (fieldValue); or one the view works out and writes to several fields (a
    // listed engine's bore: its displacement and its bore over stroke; a cam's seat duration with its 1 mm duration): then
    // `info` says how it reads (label, quantity, range, default, decimals) and `set` writes what it must. `set` is called inside
    // the set's gesture and opens none of its own.
    struct HandleValue
    {
        FieldInfo info;
        std::function<double()> get;                      // SI, as stored (0 where that means derived)
        std::function<void(double si)> set;
        ValueRule accepts;                                // empty: every value in range
        std::function<Stops()> stops;                     // empty: the range alone
        std::function<double()> derived;                  // the size in use while the stored value is 0; empty: 0 is a value
        std::function<void()> toDefault;                  // Delete; empty: set(info.def)
        double step = 0.0;                                // SI, a plain step before it is made round in the unit shown; 0:
                                                          // by the quantity (length 1 mm, angle 1 deg, ratio 0.1, else a
                                                          // hundredth of the range)

        bool valid() const noexcept { return static_cast<bool>(get) && static_cast<bool>(set); }
    };
    // The field `path` of the document (its range, rule, default and label); not valid() when the document has none, and a
    // handle of it is never shown.
    HandleValue fieldValue(FieldDoc& doc, std::string_view path);

    enum class GripShape : std::uint8_t
    {
        bar,      // across the way it goes: a wall, a mark
        ring,     // both ways: a cam's peak
        tab,      // a small square: a seat mark
        none,     // the number alone (its press types, its drag moves)
    };

    struct HandleDef
    {
        std::string name;                                 // "Bore": said while it moves, and to a screen reader
        HandleValue x, y;                                 // along the screen's x and y; one may be left empty
        std::optional<HandleValue> pair;                  // the second number of "86 x 86"; empty: y, when both are there
        // For a typed pair whose limits hang on both numbers (a listed engine's bore over stroke), both optional. pairRefused:
        // "" when the two may stand together, else why not; it is asked before anything is written and takes the place of the
        // two values' own `stops` (their ranges and rules still hold). setPair: writes both at once, inside the set's gesture;
        // empty: the two `set`s in turn.
        std::function<std::string(double si, double pairSi)> pairRefused;
        std::function<void(double si, double pairSi)> setPair;
        GripShape grip = GripShape::bar;
        // Another way to read the pointer, for a round or a geared drag (a crank pin about its circle; compression by the
        // clearance): the value (SI) for the pointer now, from the value and the pointer when it was taken. It drives x (y when
        // x is empty), and xPerPx is not used. Shift, steps and limits hold as for the rest.
        std::function<double(double from, funkgui::Point taken, funkgui::Point now)> read;
        std::function<std::string()> doubt;               // amber words now; "" none
        std::function<void()> taken;                      // a press or a Tab took it (the view selects the part)
        // Lines under the name and value while it is held: what else follows ({ "Size", "2.00 L" }).
        std::function<std::vector<std::pair<std::string, std::string>>()> readout;
    };

    // Where a handle is now, in window px. What a pixel is worth is signed: the wall at the right of a bore that is drawn k px
    // a metre is 2 / k along x (both walls move), a stroke's bottom mark 1 / k along y.
    struct HandlePlace
    {
        funkgui::Point grip{};
        double xPerPx = 0.0, yPerPx = 0.0;                // SI a px
        bool shown = true;
        bool fixed = false;                               // its dimension and number are drawn and nothing takes it: no grip, no
                                                          // press, no key, no Tab; read aloud as text
        bool lit = false;                                 // drawn in the accent though not touched (a selected part's)
        // The number's place (its box's centre); its box is as wide as its text. No number: numberShown false.
        funkgui::Point number{};
        bool numberShown = true;
        // A dimension: a thin line with arrows between two points, always drawn; the number lies on it. a == b: none. The
        // witness lines run from `fromA` and `fromB` to its ends (equal to a and b: none).
        funkgui::Point a{}, b{}, fromA{}, fromB{};
        // Which way the words while it is held go from the grip: they keep to the stage.
        int wordsSide = 1;                                // 1 right, -1 left
    };

    class HandleSet final : public Widget
    {
    public:
        static constexpr int kMost = 31;                  // two accessibility ids each, of an item's 64
        static constexpr float kReach = 11.0f;            // px from a grip's edge a press still takes it
        static constexpr float kTakes = 3.0f;             // px the pointer moves before a press is a drag

        // `doc` outlives the set (a stage's document outlives the frame).
        HandleSet(uint32_t id, FieldDoc& doc, const Units& units);
        // Gone with a drag or a burst open (its page remade under it), it ends the gesture it began: what was done is a step.
        ~HandleSet() override;

        // A handle, its index (Tab's order). -1 past kMost, or when neither value is valid.
        int add(HandleDef def);
        void place(int handle, const HandlePlace& where); // every step(); a handle never placed is not shown
        int count() const noexcept;

        // ---- what a view draws by ------------------------------------------------------------------------------------------
        int held() const noexcept;                        // the handle a drag holds, -1: none. While there is one the view keeps
                                                          // its scale, whatever the values say
        int busy() const noexcept;                        // held(), else the handle a burst of the wheel or the arrows is open on
                                                          // (until its half second of rest), -1: none
        double before(int handle, bool y = false) const;  // the value (the size in use) when the drag began: the ghost's; NaN
                                                          // when it is not held
        int hot() const noexcept;                         // held, else under the pointer, else focused by the keyboard; -1

        // ---- for tests and probes --------------------------------------------------------------------------------------------
        int focused() const noexcept;
        bool typing() const noexcept;
        const std::string& typed() const noexcept;
        std::string said() const;                         // the refusal or limit as it is said now, "" none
        std::string doubted(int handle) const;            // its doubt as it is said now, "" none
        std::string numberText(int handle) const;         // "86.0 mm"; "33.0 mm" with derivedNow() when it is the simulator's
        bool derivedNow(int handle, bool y = false) const;
        funkgui::Rect gripRect(int handle) const;
        funkgui::Rect numberRect(int handle) const;
        // The plain and the fine step now, SI: round in the unit shown.
        double stepOf(int handle, bool fine, bool y = false) const;

        // Item
        bool contains(funkgui::Point p) const override;   // a grip or a number, never the drawing between
        funkgui::Point centre() const override;
        void draw(funkgui::Canvas& c, const funkgui::Theme& th, bool focusRing) const override;
        funkgui::Cursor cursorAt(funkgui::Point p) const override;
        void pointerMove(const funkgui::PointerEvent& e) override;
        void pointerExit() override;
        void pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController& g, funkgui::HostServices& h) override;
        void pointerDrag(const funkgui::PointerEvent& e, funkgui::GestureController& g) override;
        void pointerUp(const funkgui::PointerEvent& e, funkgui::GestureController& g) override;
        bool wheel(const funkgui::WheelEvent& e, funkgui::GestureController& g, double now) override;
        bool key(const funkgui::KeyEvent& e, funkgui::GestureController& g) override;
        bool takesAllKeys() const override;               // typing, or a handle reached by Tab
        void keysLost() override;                         // an open burst ends (the focus, the keys and the typing stay: the
                                                          // frame's undo counts on it); a press's end after it is no hand's
        void focusChanged(bool focused) override;
        void focusCame(int step) override;                // by Shift+Tab: at its last handle, and on back through them
        // A game controller's; and undo or redo, whoever has the focus: an open burst ends, so that its step is there for the
        // frame's undo to take (false: the undo itself is the frame's). A drag goes on.
        bool edit(EditCommand cmd, bool fine) override;
        void accessibility(std::vector<funkgui::A11yItem>& out) const override;
        bool a11yAction(uint32_t id, funkgui::A11yAction a, double v, funkgui::GestureController& g) override;
        bool help(std::string& title, std::string& body, funkgui::Rect& anchor) const override;
        int helpPart() const override;
        uint64_t drawKey() const override;
        bool settled() const override;

    protected:
        void step(float dt) override;
        const char* kind() const override { return "handles"; }

    private:
        struct Handle
        {
            HandleDef def;
            HandlePlace at;
            bool placed = false;
        };
        enum class Mode : std::uint8_t { rest, pressed, held, spent };   // spent: put back by Escape, the press not over

        const HandleValue& value(int handle, bool y) const;
        bool has(int handle, bool y) const;
        bool shownNow(int handle) const;
        bool takes(int handle) const;                     // shown, and not fixed
        int at(funkgui::Point p, bool& onNumber) const;
        double inUse(int handle, bool y) const;           // the stored value, or the derived one while it is 0
        // `to` kept off the stops and on the document's rule; false: nothing to write (said why).
        bool write(int handle, bool y, double to);
        double onStep(int handle, bool y, double si, bool fine) const;
        void nudge(int handle, bool y, int dir, bool fine);
        void openBurst(int handle);
        void closeBurst();
        void giveBack(int handle, bool y);                // Delete
        void takeBack();                                  // Escape in a drag
        void beginTyping(int handle, bool y);
        bool keep();                                      // the typed text written; false: refused, the typing stays
        void drawHandle(funkgui::Canvas& c, const Look& l, int i, bool hotNow) const;
        void drawWords(funkgui::Canvas& c, const Look& l, int i) const;
        bool move(int dir);                               // the focus to the next shown handle; false past the end

        FieldDoc& doc_;
        const Units& units_;
        std::vector<Handle> handles_;
        Mode mode_ = Mode::rest;
        int held_ = -1, focus_ = -1, over_ = -1;
        bool keyed_ = false;                              // the focus came by the keyboard
        bool pressNumber_ = false;
        bool tell_ = false;                               // the focus has just come: by Tab (the ring says so) it takes the part
        funkgui::Point taken_{};
        double from_[2]{};                                // what the drag began with, the size in use
        bool moved_ = false;                              // the drag has written something
        double stored_[2]{};                              // and as it was stored (0 where that means derived)
        double rest_[2]{};                                // where it stays within half a step: from_, or what Shift found
        double base_[2]{}, perPx_[2]{};                   // where the gearing was last changed (Shift), and a pixel's worth then
        funkgui::Point anchor_{};
        bool fine_ = false;
        bool lost_ = false;                               // the pointer was taken away: the release to come has no place
        int burst_ = -1;
        float burstRest_ = 0.0f;
        WheelSteps wheel_;
        ValueEdit edit_;
        int typing_ = -1;
        bool typingY_ = false;
        std::string said_;
        int saidOf_ = -1, stopped_ = 0;                   // which handle; -1 at its low stop, 1 at its high one
        bool stoppedY_ = false;
    };
}
```

`ui/kit/inspect/ValueEdit.h` (taken out of `FieldInspector`, which uses it):

```cpp
// ui/kit/inspect/ValueEdit.h: a field's value typed (package IE-2, taken out of FieldInspector so that the inspector's
// rows and the handles on a drawing (kit/handles/) type a value by one rule):
//
//   valueNumber, valueUnit, valueRange   the figure as shown ("86.0"), its unit ("mm"), its range ("0.0 to 250.0 mm")
//   storedNumber                         the shortest text of at most nine figures that reads back to the stored number:
//                                        what typing begins with, so that Enter on it untouched writes nothing
//   readValue                            typed text to SI: in the shown unit or one it names ("86", "86 mm", "3.386 in"), a
//                                        choice by its name or number; refused in words when it is no value of the
//                                        field's, out of its range, or one `accepts` does not take; never clamped
//   ValueEdit                            the line being typed: begun with the stored figure all selected, its keys, read
//
// Nothing here writes: its owner does, inside its own gesture. UI thread only.
#pragma once

#include "kit/bind/Fields.h"
#include "kit/bind/Units.h"

#include <funkgui/text/LineEdit.h>

#include <functional>
#include <string>
#include <string_view>

namespace tee::ui
{
    std::string valueNumber(const FieldInfo& f, double si, const Units& units);
    std::string valueUnit(const FieldInfo& f, const Units& units);
    std::string valueRange(const FieldInfo& f, const Units& units);
    std::string storedNumber(const FieldInfo& f, double si, const Units& units);

    // The document's own rule beyond the range (FieldDoc::accepts); empty: every value in range is taken.
    using ValueRule = std::function<bool(double si, std::string* why)>;
    // False, `si` untouched, with a sentence in `refusal`.
    bool readValue(const FieldInfo& f, std::string_view text, const Units& units, const ValueRule& rule, double& si,
                   std::string& refusal);

    class ValueEdit
    {
    public:
        static constexpr int kMaxChars = 24;

        void begin(std::string stored);                  // all of it selected
        void end() noexcept { open_ = false; }
        bool open() const noexcept { return open_; }
        // Left as it began: its owner writes nothing.
        bool untouched() const noexcept { return line_.buffer == from_; }
        const std::string& text() const noexcept { return line_.buffer; }
        const funkgui::text::LineEdit& line() const noexcept { return line_; }
        void selectAll() noexcept;
        // A key that edits the line, Cmd or Ctrl + A among them. Enter, Escape and Tab are its owner's: false.
        bool key(const funkgui::KeyEvent& e);

    private:
        funkgui::text::LineEdit line_;
        std::string from_;
        bool open_ = false;
    };
}
```
