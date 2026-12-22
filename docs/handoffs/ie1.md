# IE-1: the interface under the handles (22 Dec 2026)

**`patches/ie1-fielddoc-gesture.patch`: MENDED**, sha256 `e5a290f5a558c583f9d9c1db030e225cbff389f516f9ceb994bb9e4083ad7ed6`
(commit `1a29400` in my tree, base `a9f28d6`). It replaces the file pushed in `3a4db99`; only a test moved, no code under `ui/` changed.

**Whole default tier, Linux, dev, on that commit: 761 of 761, 982 s; `host.sim.bakes` passed; no golden moved; no warning; lint ok.** The file it
replaces: 759 of 760, the one red `ui.names` (last section). Not run: macOS, Windows.

*Package IE-1 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), sections 3, 5 and 6): `ui/kit/bind`,
`ui/app` and their tests. Patches only; no code pushed.*

## State (22 Dec, 11:26 UTC)

| Patch | State |
|---|---|
| The gesture, `ie1-fielddoc-gesture.patch` | Filed, mended; the count is above |
| The "before" curve (`before.rule`, `before.drag`, `build.dyno.before`) | Own tests pass, four breaks fail; no whole tier yet, not filed |
| The keys at a handle, cases only (`handle.keys.drag`, `.typing`, `.tab`) | Own tests pass, three breaks fail; no whole tier yet, not filed |
| Undo and redo ignored while a gesture is open (`frame.undo.gesture`) | Own test passes, two breaks fail; no whole tier yet, not filed |
| F6 between the inspector and the stage (`frame.f6`) | Own test passes, three breaks fail; no whole tier yet, not filed |
| A Shift pressed in a drag is the drag's, not the clutch's (`app/`, on the lead's word) | Written, not compiled |
| The held page (`build.page.held`): **not to land before the simulator's cure for the stall** | Own test passes, its break fails (Bore stops following at 6 px); no whole tier yet, not filed |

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

## For the next package that adds a test

`ui.names` wants every `TEST` of an `.inc` file listed in `tests/ui/CMakeLists.txt`, and fails by name when one is not. A `VIEW_TEST` in a file
under `tests/ui/views/`, or a `BUILD_TEST` under `tests/ui/build/`, registers itself.
