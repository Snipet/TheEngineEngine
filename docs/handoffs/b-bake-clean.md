# B: a build dirty only from the bake is clean (the lead's ruling, 30 Nov) — AT REST

STOPPED at the owner's word (the lead, 02:22). It is not landed. It LANDS AFTER C's host change (the bake's writes
leave the undo journal alone: docs/handoffs/c-host-window-undo.md), and must be re-run on top of it, since both touch
what "unsaved" means.

`docs/handoffs/patches/b-bake-clean.patch`: two commits on 043a8af2. 13614 bytes, sha256
`8094e8518f6c4ec52cc0eecd8ff24e86ac54c15724f3e062cc60778f221db18a`.

1. 0838cf18 app: the rule.
   - ServiceBake::tick (ui/app/host/HostSources.cpp, opened to B by the lead for this one change; U1 told) hands out
     the build's hash before and after each of the bake's own writes (`ServiceBake::wrote`). There are TWO writes:
     the tables applied (takeAndApply), and a stale table set aside as the bake considers the build (consider(); the
     second was found by the case below failing without it).
   - LateBake (app/FrameSources) passes the hook on to whichever program's bake is made. Offline.cpp's Kept wires it
     to files::BuildFile::absorbBake.
   - The rule: if the clean mark equals the hash before the write, and the name and notes are as they were, the mark
     moves to the hash after. Otherwise nothing changes.
2. 2d3c4d92 tests (tests/shell/app/GarageLoadTest.cpp, [app][garage][bake]). Each case opens, as Ctrl+O does, a
   build file whose knock table is stale for this program (its key not this program's), as a shipped build is after
   a change under sim/.
   - (4) Re-baked, it reads clean: no star, and GARAGE's LOAD asks nothing.
   - The owner's edit plus the bake: dirty, LOAD asks, and (3) a save writes the baked tables (the file read back
     has the bake's key and the same hash).
   - (2) An edit undone before the bake writes: clean after it.

Breaks, each run:
- The wiring removed: GarageLoadTest :234, :235, :242, :243 and :286 fail.
- consider()'s write not handed out: the same five lines fail.
- The owner-edit case passes both ways; it pins behaviour.

Tier, on exactly 043a8af2 + the two (30 Nov, Linux x64); lint clean (579 sources):
- Plain tree (dev preset, TEE_BUILD_APP OFF, no libsecret, no libcurl), ctest -LE nightly: 621 of 622 on the first run.
  shell.app.cases failed because the tree was half-built: a link of libtee_ui_app.a was missing after a build I had
  stopped. After a clean rebuild, shell.app.cases passes, so 622 of 622 with that one re-run.
- App-on tree: ctest -R '^shell\.' (nightly included) 37 of 37; tee-shell-app-tests whole 21 cases, 401 assertions.

With C's change: the rule compares marks, not history, so it should read the same. C confirms the bake's writes still
move the hash (setValuesOutside sends the value like any write, and hash() reads every Spec value). ServiceBake::tick
stays the place, and both writes are still the bake's. Re-run the [bake] cases and the undo case on top of it.
