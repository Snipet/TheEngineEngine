# B: a build re-baked after an update reads as the owner's unsaved edits (the lead's question, 21 Dec, 22:03)

The lead found it on the simulator stack: "GARAGE's card of the current build is DYNO's predicted curve" fails at
GarageCurveTest.cpp:151, because the shipped first.json, just loaded, reads "predicted, to 6,500 rpm, of the unsaved
edits". The lead proved it is the bake's key alone: the base's simulator with one comment line added fails it the same
way. For the window that is an expected red until P's bake, beside host.sim.bakes.

**THE ANSWER: YES.** It happens to a person's own saved build after any update that moves the simulator's source.
Nobody changed anything, yet the build reads as unsaved. Closing does NOT ask: it quietly keeps a copy as "Unsaved
changes", and the next launch opens that copy instead of the person's own file. This is answered by reading the code
on the tip (9258f6f2); nothing was run for this page.

## What the code does today

1. **The load is clean.** BuildFile::open (shell/files/BuildFiles.cpp, open) loads the file and marks it clean
   (markClean: the hash, the name, the notes, the sources).
2. **The first frame sets the stale tables aside.** ServiceBake::tick (ui/app/host/HostSources.cpp:266) considers a
   new build. Its tables' keys are another program's, so they are stale, and this service never saw them current ("not
   seen current here", host/src/Bake.cpp, the judge in the bake's consider). So each stale table is set aside: its
   Auto switch is written to 1 by `build.setValuesOutside(...)` (Bake.cpp:1760). It is outside the undo journal, but it
   IS a write to the build's values, so the build's hash moves.
3. **The bake writes its tables.** When the bake finishes, takeAndApply writes the new tables and keys, again by
   `setValuesOutside` (Bake.cpp:1353). The hash moves again.
4. **So the build reads dirty.** BuildFile::dirty (BuildFiles.cpp:256) compares the hash with the clean mark taken at
   load. Neither write moves the mark, so the build reads unsaved:
   - the window's title says "name *" (BuildFile::title, BuildFiles.cpp:325; app/WindowState.h's windowTitle);
   - GARAGE's current card says "CURRENT  * UNSAVED" (ui/views/garage/Listing.cpp:145), and its source line "predicted,
     to N rpm, of the unsaved edits" (GarageWorkspace.cpp, garage::curveSource);
   - GARAGE's LOAD of another build ASKS over "unsaved changes" (GarageWorkspace.cpp:307), and so does the assistant's
     load_build, which asks the owner through the frame.
5. **On closing, it does not ask.** The close guard (app/Main.cpp:672 and :686, app/WindowState.h's CloseGuard and
   keepUnsaved) sees the build dirty and KEEPS it at once, writing the build to the owner's folder as "Unsaved changes".
   It asks only when that write fails. The end of the run does the same if nothing did (Main.cpp:1844). `lastBuild`
   is then set to the kept copy (Main.cpp:681), so:
   - the person's own file is NOT written over (good);
   - but the next launch opens "Unsaved changes", not the build they had open, and lists a build "Unsaved changes" they
     never made. Their own file still holds the stale tables, so it is re-baked again on every open, and reads unsaved
     again every time.

## What it should say

The bake's own writes are not the owner's edits. A build whose only change since load (or since save) is the bake's
should read CLEAN: no star, no "of the unsaved edits", no question on GARAGE's LOAD, and nothing kept on closing. Its
tables, re-baked, are written when the owner next saves, and lost harmlessly otherwise, since the next open re-bakes
them.

That is exactly the lead's ruling of 30 Nov, and my **b-bake-clean** (docs/handoffs/b-bake-clean.md, "AT REST"; the
patch is docs/handoffs/patches/b-bake-clean.patch). The rule: ServiceBake hands out the hash before and after each of
the bake's two writes, the set-aside and the tables (`ServiceBake::wrote`). files::BuildFile::absorbBake moves the
clean mark to the after-hash when the mark equalled the before-hash, and the name and notes are unchanged. An edit of
the owner's plus a bake stays dirty. Its cases (GarageLoadTest.cpp) cover a re-bake reading clean, an edit plus a bake
staying dirty and saving the baked tables, and an edit undone before the bake reading clean.

## Whose half

- **B's (the shell's).** The clean mark is BuildFile's, and the hook is one line in ServiceBake::tick
  (ui/app/host/HostSources.cpp: U1's file, opened to B by the lead for that change in November). The patch was parked
  to land AFTER C's host change, which moved the bake's writes out of the undo journal (setValuesOutside). That change
  has landed. What it needs now:
  - rebased on the merged line;
  - the clean mark's fourth part honoured: absorbBake must also require the sources unchanged (`clean_.sources ==
    build.sourcesText()`), since the mark now carries them (c-sources-shell-mark, on main);
  - its cases re-run there, and the first.json case of GarageCurveTest.cpp:151 should then pass on the simulator stack
    WITHOUT P's bake (worth checking: that is the proof by this very finding).
- **Not C's,** as far as I read it: the host writes the tables outside the undo journal by design, and the set-aside
  on load is the bake's right behaviour (a stale table is not played on an unseen build). Whether the shell counts
  those writes as edits is the shell's question.

Nothing is pushed as code. On the lead's word I refresh b-bake-clean on the tip as above, with its sum and tier.
