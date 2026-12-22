# IE-1: the interface under the handles (22 Dec 2026)

*Package IE-1 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), sections 3, 5 and 6): `ui/kit/bind`,
`ui/app` and their tests. Patches only; no code pushed.*

## State (22 Dec, 10:48 UTC)

| Patch (`patches/`) | State |
|---|---|
| `ie1-fielddoc-gesture.patch` (base `a9f28d6`; `afb208d` in my tree) | Filed. Built with no warning, lint ok, its two tests pass, every break fails. **The whole default tier is running: no count yet.** |
| The "before" curve | Written, not compiled |
| The keys at a handle: cases only | Written, not compiled |
| Undo and redo ignored while a gesture is open | Written, not compiled |
| `ie1-page-held.patch`: **not to land before the simulator's cure for the stall** | Written, not compiled |

### The gesture patch: its cures, each broken once

`fielddoc.abandon` (`tests/ui/BindTests.inc`) and `build.gesture` (`tests/ui/build/GestureTests.cpp`, the real Spec).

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
