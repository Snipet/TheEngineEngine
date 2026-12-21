# B: a build dirty only from the bake is clean (the lead's ruling, 30 Nov): LANDED; the name and notes case filed (21 Dec, 23:37 UTC)

## Landed, and what VER's read left (21 Dec, 23:37 UTC)

b-bake-clean-029 is pushed (`c77b0162..e22b5cff`, commits e9384799 and e22b5cff), and on `main` as 1dbaddde. The
lead read run 50919152954 on e22b5cff as green on all three platforms. VER's read was GO, with nothing to mend. One
gap it named: no failing test held the name and notes parts of absorbBake's condition.

**`docs/handoffs/patches/b-absorb-name-notes-029.patch`: 4593 bytes, sha256
`4a1dafd35d028ce4ee38ef7df1cdce95b5b88a12ffd5db363b67e77c5ff3077e`.** One commit (9fd7cfea) on 2e6d40f5, tests
only: tests/shell/BuildFilesTest.cpp. It is filed for the host window and is not pushed as code.

The case is "shell: the bake's write keeps a build clean only when nothing was unsaved before it". It does not run
the bake: it sets a value as the bake sets its tables, then calls absorbBake. It has five sections:

- Clean before the write: clean after it.
- One of the four parts unsaved before the write (the name, the notes, a field's source, or the owner's own value):
  unsaved after it. For the name, the notes and the source, the build is still unsaved once that change is taken back.

Each part of the condition taken out fails its own line:

| Part taken out | Failing line |
|---|---|
| name | BuildFilesTest.cpp:187 |
| notes | :197 |
| sources | :206 |
| hash | :215 |

Restored, the case passes. The case takes 6 s and runs in shell.sim.cases (41.7 s with it). It adds no window test
and no app entry, and shell.app.bake is unchanged. Lint is ok (628 sources).

CI timed shell.app.bake at 121 s on Linux, 136 s on Windows and 79 s on macOS, over the 90 s mark. That is the
cost of three real bakes, and this patch does not change it.

## The refresh as filed at 22:46 (kept)


**`docs/handoffs/patches/b-bake-clean-029.patch`: 22181 bytes, sha256 `075f96f752b9aaeacd2414c5c660a475a3394a5a7d0cbc607dc5fb744cf081e8`.** Two commits on fc2618ce (the
working branch's tip, code 26fc1e55): 696a34e0, b0745614. Plain `git am` applies it there, giving the tree
the tier ran on. Not pushed as code: on the lead's word, after VER's read.

Why now: the lead's question of 21 Dec (docs/handoffs/b-rebake-unsaved.md). After any update that moves the
simulator's source, a person's own saved build is re-baked on open, and today it then reads as unsaved edits though
nobody changed it. Closing quietly keeps it as "Unsaved changes", and the next launch opens that copy, not the person's
file. The simulator window is that very event, so the lead wants this before it, or inside it before P's bake.

## What changed from the parked version (8094e851, on 043a8af2)

- **Rebased on the merged line.** One conflict: app/Offline.cpp, where the bake's hook and GARAGE's current-curve
  wiring (b-power-source) both enter Kept's constructor body. Both are kept.
- **The new condition:** absorbBake also asks the fields' sources unchanged since the mark (`build_.sourcesText() ==
  clean_.sources`), since the clean mark carries them (c-sources-shell-mark).
- **The cases** (tests/shell/app/GarageLoadTest.cpp), each opening a build whose knock table is stale for this program,
  as every saved build is after an update, and each waiting out a real bake (some 17 s):
  - re-baked, it reads clean: no star, GARAGE's card not unsaved and its words not "of the unsaved edits", GARAGE's
    LOAD asks nothing; and THE CLOSE (the lead's (2)): CloseGuard with app::keepUnsaved, as app/Main.cpp makes it,
    keeps nothing (no "Unsaved changes" file), and the document is still the person's own file (what Main.cpp then
    remembers as lastBuild);
  - the owner's edit plus the bake: unsaved, LOAD asks, and a save writes the baked tables;
  - a field's source changed alone (no value moved): unsaved through the bake's write, and STILL unsaved when the
    source is taken back. The bake wrote while the build was unsaved, so its tables are not the file's; they ride with
    the next save, as with any edit of the owner's. (As first written, this case passed with the condition taken out,
    because dirty() compares the sources by itself; its last step is what the condition decides.)
  - [nightly] an edit undone before the bake writes: clean after it.
- **The entry:** the three by-day cases are shell.app.bake ("[garage][bake]~[undo]~[nightly]~[pilot]"); shell.app.garage
  leaves them out, since three bakes in it would pass its 90 s. All 53 app cases are each in one entry.
- The load_build half is read, not run: the assistant asks over the same document's dirty(), which these cases show
  false.

## The proofs (the lead's (1) to (3))

1. **The proof by the finding.** On the tip, with one comment line appended to sim/engine.fm (the key moves, no value):
   GarageCurveTest.cpp:151, "GARAGE's card of the current build is DYNO's predicted curve", FAILS without the patch
   ("predicted, to 6,500 rpm, of the unsaved edits") and PASSES with it. With the line taken away, it passes both ways.
   (Run from the build tree: the library finds content/ beside the program.)
2. **The close:** the re-baked case's close, above.
3. **The breaks**, each run and restored:
   - absorbBake taken out: (1) fails at GarageCurveTest.cpp:151, and the re-baked case at GarageLoadTest.cpp :273,
     :274, :275 (dirty, the star, unsaved), :298, :299, :300 (a copy kept as "Unsaved changes", the document no longer
     the person's file) and :309, :310 (LOAD asks);
   - the sources condition taken out: the source case fails at :377.

## The tier (the lead's (4)): first run on exactly fc2618ce + the two, on FRESH directories, the CI way

Linux x64, this container: no libcurl, so TransportTest's six are not built. Lint clean (628 sources).
- Dev tree configured from empty (`cmake --preset dev -B fresh-dev`), no warning from our code;
  `ctest -LE nightly -j4`: 748 of 748.
- App tree configured from empty with CI's lines (release preset, app on, tools off, tests on): no warning from our
  code (71, all bgfx's third-party shader tools).
  - The window step: 17 of 17.
  - `ctest -R '^shell\.' -LE '^nightly$' -j4`: 29 of 29. The entries: cases 50.8 s, window 58.0 s, assistant 73.3 s,
    bake 64.1 s, garage 72.5 s, pilot 67.5 s.
  - shell.app.cases.nightly: 1 of 1.

## Read for Windows and macOS

- No platform code. The cases hold no pointer across a tick beyond the rig's own document.
- No statics; no M_PI.

---

# The parked version (superseded)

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
