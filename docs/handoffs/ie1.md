# IE-1: the interface under the handles (22 Dec 2026)

**`patches/ie1-fielddoc-gesture.patch`: MENDED**, sha256 `e5a290f5a558c583f9d9c1db030e225cbff389f516f9ceb994bb9e4083ad7ed6`
(commit `1a29400` in my tree, base `a9f28d6`). It replaces the file pushed in `3a4db99`; only a test moved, no code under `ui/` changed.

**Whole default tier, Linux, dev, on that commit: 761 of 761, 982 s; `host.sim.bakes` passed; no golden moved; no warning; lint ok.** The file it
replaces: 759 of 760, the one red `ui.names` (last section). Not run: macOS, Windows.

*Package IE-1 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), sections 3, 5 and 6): `ui/kit/bind`,
`ui/app` and their tests. Patches only; no code pushed.*

## State (22 Dec, 12:08 UTC)

Apply in this order (`git am`), over `ie1-fielddoc-gesture.patch`; base `a9f28d6`. They applied in order on the tip `2782eb64`, step 1 first.

| Patch (`patches/`) | What | sha256 |
|---|---|---|
| `ie1-before-curve.patch` | The curve shown as "before" is the one from when a drag began | `9bb66ccaa6642a3c492bb522478cbc9f1f4e41ebd72dbfecb073193402862dd9` |
| `ie1-handle-keys.patch` | Test cases only: who has the keyboard at a handle | `ca012ac51e0b3a37b425a3d914173855903687a582b35428442c01361e380b76` |
| `ie1-undo-in-gesture.patch` | Undo and redo do nothing while a control is held | `5de35cab283b66f635616010acc817e7000935dfb16449a3362f60e7bfb5ea55` |
| `ie1-f6.patch` | F6 moves the keyboard between the inspector and the stage | `85efb1259ebce3c6007d328c0694e28f018ada3952de30e9be6038e7def4d0c8` |
| `ie1-shift-in-a-drag.patch` | A Shift pressed in a drag is the drag's, not the clutch's (`app/`, on the lead's word) | `382493f3cd33862f5ec565eeba8b67b63cf16eed595a69d1de5df00ed9f6a043` |
| `ie1-card-on-handle.patch` | A press that a handle takes opens no card (`Workspace::onHandle`) | `6dd0113104be7ae7ffca77a608c57b7ac4b44dfb4e190da15fcd553b953ef855` |

**Whole default tier of the six together, on step 1 (Linux, dev, `8f62832` in my tree): 770 of 770, 923 s; `host.sim.bakes` passed; no golden
moved; no warning; lint ok.** The run before it was 768 of 769: `shell.app.window` said that F6 is inert; F6 is bound now, and the case was
corrected on the lead's word, inside the F6 patch. **Not run:** a whole tier, or a build, of each patch without the ones after it; macOS, Windows, a real window.

The held page (`ie1-page-held.patch`, **not to land before the simulator's cure for the stall**): its own test passes and its break fails; its
whole tier is running, so it is not filed yet.

### Their cures, each broken once

| Broken | Fails |
|---|---|
| `BeforeCurve.h`: a build in a pause counts as at rest | `before.rule` |
| `BeforeCurve.h`: Escape does not bring back the "before" there was | `before.rule` |
| `Demo.cpp`, `HostSources.cpp`: the gesture is not told to the rule | `before.drag`; `build.dyno.before` |
| `AppFrame.cpp`, `keysToTextIn`: a focused item's keys do not count | `handle.keys.typing`, `handle.keys.tab` |
| `Board.cpp`: Escape keeps the focus; a focused item gets no key | `handle.keys.tab`; `handle.keys.drag` |
| `AppFrame::undoRedo`: not held back in a gesture; a wheel's burst not closed first | `frame.undo.gesture` (each) |
| `AppFrame::key`: F6 does nothing; moves in a drag; repeats while held; writes a value | `frame.f6` (each) |
| `AppFrame::dragOpen`: without the gesture; without the pointer | `frame.dragopen` (each) |
| `WindowEvents::handle`: without its Shift clause | "keys: a Shift pressed in a drag..." |
| `AppFrame::pointerDown`: the workspace is not asked | `frame.card.handle` |
| `AppFrame::tick`: the open gesture is not asked (the held page) | `build.page.held`: Bore stops following at 6 px |

### Shift in a drag, today (measured, Linux, the pedal as sent)

A 24 px drag, Left Shift pressed after 10 px: on an inspector row the value goes a tenth as far; on a VALVES cam Shift changes nothing; **on both the
clutch goes from 0.00 to 1.00.** The files concerned are the same on `main` at `1dbaddde`. What a car in gear does was not measured. On a row, a Shift between the
press and the first move is covered once `ie2-rows-press.patch` opens the row's gesture at the press.

### With IE-2's three patches

`ie2-handle`, `ie2-handle-2` (`7afa67c2`) and `ie2-rows-press` (`094b1322`) applied over my earlier stack, the held page included, before the F6 mend and the card patch: 130 of 130 of
the handle, inspector, frame, valves and engine cases, and the key cases with real SDL events. Not a whole tier.

### The gesture patch: its cures, each broken once

`fielddoc.abandon` (`tests/ui/views/FieldDocTests.cpp`) and `build.gesture` (`tests/ui/build/GestureTests.cpp`, the real Spec).

| Broken | Fails |
|---|---|
| `Fields.cpp:197`, the redo stack not put back | `fielddoc.abandon` |
| `Fields.cpp:188`, an open gesture's values not put back | `fielddoc.abandon` |
| `Fields.cpp:121`, a write outside a gesture can be abandoned | `fielddoc.abandon` |
| `Fields.h:139`, `MemoryDoc::gestureOpen()` false | `fielddoc.abandon` |
| `BuildDoc.h:46`, `gestureOpen()` false | `build.gesture` |
| `BuildDoc.h:47`, `abandonGesture()` not passed on | `build.gesture` |

Outside my paths, on the lead's word: the forwarding lines in the two wrappers of `tests/ui/InspectTests.inc`, and `false` for both in the
two read-only views (`ExhaustDemo.cpp`, `AirDemo.cpp`).

## The interface IE-2 builds on

`FieldDoc` (`ui/kit/bind/Fields.h`), both pure:

```cpp
virtual bool gestureOpen() const = 0;   // any writer's gesture is open
virtual bool abandonGesture() = 0;      // take it back as if it had never begun
```

The contract is `tee::Build::abandonGesture`'s (`host/include/tee/Build.h`):

- Every value goes back, no undo step is made, and the redo stack is as it was before the gesture.
- **An open gesture stays open.** Each `beginGesture` still owes its `endGesture`. A write after the abandon joins the
  gesture afresh and makes a step, so a handle ignores the rest of that press.
- It takes back from the outermost `beginGesture`, whoever opened it. Call it only for a drag you began.
- A gesture that has just ended, with nothing since, is taken back once.

A document that wraps another passes both on.

## Who has the keyboard (the lead's ruling, 22 Dec)

1. A pointer drag never takes the driver's keys, during it or after it.
2. Escape always reaches the handle in a drag.
3. A press without moving opens typing at the handle, which has the keys until Enter or Escape.
4. Focus that came by Tab has the keys (arrows step), and Escape gives them back.

How an `Item` on a `Board` keeps it, with what is there today: `takesAllKeys()` is true only while typing or focused by Tab;
`key()` answers false for Tab and for Cmd or Ctrl chords, and false for Escape when it has nothing to cancel (the board then drops the
focus). The board gives the focus **before** the press, so `focusChanged(true)` sets "by Tab" and `pointerDown()` clears it.
`tests/ui/views/HandleKeysTests.cpp` has a stand-in that does this, and a case for each rule.

The handle is an `Item` on a `Board` only (agreed with IE-2, 22 Dec; its header: [ie2-handle.md](ie2-handle.md)), so the frame needs no new hook.
One set holds many handles: its `key()` answers true for Tab while it has another handle to go to, and false past its last.

**F6** (the lead's ruling, 22 Dec): with nothing pressed, 400 Tabs and 400 Shift+Tabs never reached a handle on ENGINE's stage (measured, the
demo's frame, 1280 x 800). F6 gives the keys to the other of the inspector and the stage, Shift+F6 the other way; the next Tab is that pane's own.
Tab is unchanged.

**The card** (the lead's ruling; the name agreed with IE-2 and IE-C): `virtual bool onHandle(funkgui::Point p) const { return false; }` in
`ui/app/Workspace.h`, asked before a left press is passed on. A stage with handles answers `handles_->contains(p)`. Without it, today's card.

## For the next package that adds a test

`ui.names` wants every `TEST` of an `.inc` file listed in `tests/ui/CMakeLists.txt`, and fails by name when one is not. A `VIEW_TEST` in a file
under `tests/ui/views/`, or a `BUILD_TEST` under `tests/ui/build/`, registers itself.
