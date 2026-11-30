# B: the owner's Undo past a bake — the measurement and its case, AT REST (for C's host window)

STOPPED at the owner's word (the lead, 02:22). The cure is C's, local only (docs/handoffs/c-host-window-undo.md):
both of the bake service's writes, applyFields (Bake.cpp:1304-1311, a gesture) and the set-aside (Bake.cpp:1717),
become `setValuesOutside`, a write that records no step, never joins an open gesture and keeps the redo. Today both
are steps, and Build::change clears the redo (Build.cpp:392).

`docs/handoffs/patches/b-bake-undo-case.patch`: one commit on 043a8af2, tests only, new file
tests/shell/app/BakeUndoTest.cpp plus its line in tests/shell/CMakeLists.txt. 7446 bytes, sha256
`780e3134d3266f28c1482f8f6d093964f19e9cc5193424ab9f7cb7fe8fc673b4`. For C to `git am` under the cure. It is a file of
its own, so it does not conflict with b-bake-clean.patch.

The case, agreed with C: the default build, compression 10.00 → 10.50, then wait for the bake.
- An apply moves no undo step.
- Undo once: 10.00, and redo holds the edit. After the next apply: still 10.00, redo kept, the table back, clean.
- Redo: 10.50 and its bake.
- After that apply, Undo still goes to 10.00.
- Pressing on ends within 10 presses: no trap.
On today's code it FAILS (run once): BakeUndoTest.cpp
- :108 (undoStep 3, not 2: the apply made a step);
- :113 and :116 (compression still 10.5 after the Undo);
- :117 (no redo);
- :118 (the edit's table key 101562112, not 568720887);
- :119 (dirty);
- :122 (REQUIRE redo: nothing to redo; the case ends there).

The measurement (app frame over the sim, the bake ~6 s here):
- Edit, then wait for the bake: compression 10.50, knockLimitKey 568720887 → 101562112, dirty.
- Ctrl+Z after waiting: compression stays 10.50 and the table goes back ("on the old tables until baked"). About 6 s
  later the bake writes it again; canRedo is false.
- Every later press: the same. The edit is never undone.
- Two presses inside the bake's ~6 s: the edit is undone (10.00, clean, redo 1). A third press undoes the OPENING's
  bake write (key 0), and it is written again: the same trap one step down.
