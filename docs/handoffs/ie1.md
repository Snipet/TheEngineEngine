# IE-1: the interface under the handles (22 Dec 2026)

*Package IE-1 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), sections 3, 5 and 6): `ui/kit/bind`,
`ui/app` and their tests. Patches only; no code pushed.*

**State, 22 Dec 10:37 UTC: written, not yet compiled or tested.** The code and the tests named here are not on the branch; the
patches are filed under `patches/` once they are proved.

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
