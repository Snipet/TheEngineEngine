# The host window for Undo after a bake (card C, 30 Nov): where it stopped

The lead opened a host window to C on 30 Nov at 02:18 UTC for one fault. At the owner's request the lead stopped the
work at 02:22. This page is for whoever resumes it.

- Nothing is pushed under `host/`. It is untouched at ef1715f6.
- The window is still opened to C.
- B's app-level case for the same fault rests as B's patch file, docs/handoffs/patches/b-bake-undo-case.patch (B's
  page).

## The fault (B's measure in the app)

B measured this in the app's own frame over the sim: the default build, compression 10.00 to 10.50, a bake of about
6 s.

- **One Ctrl+Z.** The compression stays at 10.50 and the knock table goes back. Some 6 s later the bake writes it again,
  and redo is empty. This repeats at every later press, so the owner's edit is never undone.
- **Two presses inside the bake's few seconds.** The edit is undone. A third press then takes back the bake's write from
  the build's opening.

## The cause: two writes, both undo steps

`Build::change` (host/src/Build.cpp:383-409) is the only way to write a field. On every write it does two things:
- it clears the redo stack (:392);
- it either pushes a step of its own or joins an open gesture.

The calibration bake service writes to the owner's build in two places. Both go through `change`:

1. **takeAndApply → applyFields** (host/src/Bake.cpp:1302-1316). The applied table's fields are written inside a
   `beginGesture`/`endGesture`, so the apply is one undo step of its own and it empties redo. This is B's cause.
2. **consider()'s set-aside** (Bake.cpp:1717, in its `judge`), `build.set(autoField, 1.0)`. It fires when a stale table
   is set aside: one not seen current here (a build loaded or first seen stale), or one made unfit by the edit
   (`unfitBy`: cylinders, the redline's fields, the boost class and others).
   - This write is also an undo step, and it also clears redo.
   - B's case does not reach it: compression is a fit edit, so the table plays on stale and is not set aside.
   - Curing write 1 alone would leave Undo broken after an unfit edit, and after opening a build whose tables are stale.

**Why the apply was a gesture.** C wrote applyFields in 7f2ddfa1. The gesture was there only to make three field writes
(the map, its Auto switch, its key) one step instead of three. Nothing in that commit's message, the plans or the tests
asks for a bake to be undoable. There was no reason for it.

## The cure (agreed by the lead on 02:22 as what they would have ruled; not built on the branch)

### (a) The journal

- Add `Build::setValuesOutside(int field, std::vector<double> values)`. It is a write that is not the owner's.
  - It clamps the value and sends it as any change does.
  - It stays outside the journal: no step is made, it joins no open gesture, and redo is kept.
  - undoStep() does not move.
  - It is refused as setValues refuses: another count of values, or no such field.
- Both service writes use it: applyFields loses its gesture and calls setValuesOutside per field, and the set-aside
  calls `setValuesOutside(fieldOf(autoField), {1.0})`.
- tee-dyno's `applyKnockLimit` and `applyIntakeCam` write a file, not the owner's live build. They are left as they are,
  and no interface calls them.

**The hash still moves.** setValuesOutside changes the value as any write does, so `Build::hash()` (a hash of every Spec
value, tables included) moves with it. This answers B's first question. The stale and current logic and the app's
dirty mark read the hash or the values, not the journal, so they behave as before:
- ServiceBake::tick (ui/app/host/HostSources.cpp) considers the apply's own write;
- BuildFile::dirty compares hashes.

### (b) The count over its total

The owner's app showed "Baking the cam 58 of 40". The cause:
- `at(stage, total)` sets a stage's total once, from its grid (sparkPoints, camPoints).
- `onPoint` counts every point the predictor measures in that stage, including points of later phases that are not in
  that total:
  - the knock bake's corrections passes (cells over correctAbove measured again, at most two passes);
  - the cam bake's stage rows, rows between rows, half steps and acceptance (two curves at the map's speeds);
  - the check set that the service measures after each stage for the cache (`measureCheck`).
- `progress()` hid this by raising the total to the count (`max(done, total)`). `status()` did not.

The cure: the count and its total are made of the same points.
- `KnockBakeOptions::onPlan` and `CamBakeOptions::onPlan` (`std::function<void(int)>`, not in any key). Before each
  phase, the bake says how many points it will still measure as now known: at most that many before it says again.
  - The knock bake says every step at every speed; then a lower step's speeds still knocking times the steps left (that
    set only shrinks); then each corrections pass's cells; then 0.
  - The cam bake says the grid; then the stage rows, each pass of rows between rows, the half steps and the acceptance
    as each begins; then 0.
  - The service says the check set's speeds before measureCheck.
- The service sets the total to the points counted so far plus those said, under its mutex.
  - `onPlan` is called from the bake's own thread between curves, when no point runs. So the total is never below the
    count, and each phase's count fits its plan.
  - `progress()` returns the two as they are.
- What the owner sees: the total grows as later phases begin; the count is never over it. The stage names are unchanged
  ("spark map", "cam", "spark map again"), so U1 needs no change. A phase name for the status line could be added later
  if U1 wants one.

### Tables and keys

None is expected to move, and none should. Neither change touches a measure, a point's order, a value written or a key:
- the onPlan calls only report counts;
- setValuesOutside writes the same clamped values that `change` wrote.

So P's proof is "current at once", and P bakes nothing for this change.

Not yet shown by a run. On resuming, run the usual check: the old and the new tee-dyno each bake the three builds
(hot-hatch-16-16v, economy-four-15, rotary-twin-13, through cams.py's bake()) and the tables are compared byte for byte.
C started that run at the stop and killed it there.

## The journal, case by case (with setValuesOutside)

E is the owner's edit, T the table the bake writes, and S the step ids.

1. **An edit, then the bake's write.**
   - The edit makes step S1, and redo is cleared, as for any new edit.
   - The bake writes T1 outside the journal: undoStep() is still S1, and canRedo is unchanged.
2. **Undo after the write.**
   - S1 is taken back: the edit's fields get their before values (compression 10.00). T1 stays, because no step holds it.
   - Redo holds S1.
   - T1 is now stale for the undone build. consider() judges it fit and lets it play.
   - The bake writes T0 again outside the journal: taken from the cache by its key, or current at once if the kept
     table is the build's own. Redo still holds S1, and undoStep() is the step below S1.
3. **Redo.**
   - S1 comes back (compression 10.50), and T0 is stale again.
   - The bake writes T1 (from the cache by its key), again outside the journal. undoStep() is S1 again.
4. **A gesture open (a knob held) while the bake writes.** The write joins nothing. The gesture's step holds the knob's
   fields alone, so its undo takes back the knob and leaves the bake's table.
5. **The assistant's set_fields (one gesture, one step per batch), then a bake.**
   - undoStep() stays the batch's id, so the card keeps its Undo. Today an apply puts a step on top, and the card's Undo
     disappears (assistant/src/Cards.cpp:36 and :56 offer it only while its step is on top).
   - Undo takes back the batch.
6. **The set-aside (an unfit edit, or a loaded build "not seen current here").** It is the same as 1 to 3. The Auto
   switch is written outside the journal, so undo takes back the owner's edit or load.
   - After such an undo, the set-aside Auto switch stays at 1 until the bake writes the undone build's table (from the
     cache, Auto 0).
   - Today the set-aside is a step of its own, which the owner's first undo takes back instead of their edit.
7. **A step of the owner's that holds a table's own fields** (a build loaded, a part reset, a table edited by hand).
   Undone, it puts back that step's before values, tables included, over whatever the bake wrote since. That is the
   build as it was before the owner's step, and consider() then judges those tables by their keys as usual. Redo is the
   same with the after values.
8. **Two undos inside one frame (B's trap).**
   - Each takes back an owner's step: the edit, then what lies below it (the open's own load step, or nothing). Never a
     bake's write.
   - Every undone step is in redo.
   - A held-down Ctrl+Z ends when the owner's steps do.

## What was tested before the stop (local to C's session, not pushed)

C had written the cure and its tests on a local branch, `c-bake-undo`, before the stop reached C. It is not pushed and
lives only in C's container:
- 8fca32ce: the failing case alone;
- 041cef51: the cure, with two more tests.

What they showed:
- **"the bake's writes are no undo step: undo takes back the owner's edit and redo brings it back across the bake's
  applies; the bake's count is never over its total"** (tests/host/EngineTest.cpp, [engine][sim][bake]). It runs on the
  economy four, spark only, two speeds, a cache of its own, about 10 s.
  - On today's code nine checks fail: undoStep() moves (3 == 2, then 4 == 2), the first undo leaves compression at 11.5
    (expected 11.0), and redo is empty after the next apply.
  - Through status() the count read over its total on 162 of one run's reads ("spark map 3 of 2" and "4 of 2", the cache's
    check set). With the cure it passes.
- **"a write outside the undo journal is no step, keeps redo and joins no open gesture"** (BuildTest, no simulation).
  It covers cases 1 to 5 above on the stand-in build. It passes.
- **The fast cam sweep** ("the intake cam baked by a sweep of the fast dyno …", the default form) checks its count
  against its plan at every point, and checks that the plan ends at the count. It passes in about 14 s.
- **Each count check broken by hand.** With the half steps' plan dropped, the cam sweep fails. With the check set's plan
  dropped, the service case fails.
- Not run: the default tier, the nightly, the byte-identical bakes, and B's app case on the cure.

**The patch (posted on the lead's word, 02:31):** docs/handoffs/patches/c-bake-undo.patch, the two commits (8fca32ce,
then 041cef51) by `git format-patch`, on becdac27; `git am` it there or on a later tip (it touches host/ and
tests/host only). sha256 `5dcd66af9da815a28d6d7ba779b6c34096ee3d475a4b289e02b0c5385178bb34`.

tier, nightly and byte-identical bakes NOT run.
