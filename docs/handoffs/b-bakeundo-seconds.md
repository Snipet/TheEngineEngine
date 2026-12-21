# B: the owner's Undo past a bake, quick; the app's cases in three ctest entries (the lead's (c) and (d), 18 Dec)

`docs/handoffs/patches/b-bakeundo-seconds.patch`: 5760 bytes, sha256
`6a0e0c49bd2a7c975dc49b65066ce64f156228f8f4c474d593aa00a08e883910`. One commit, 9e2cd1ed, on 14659934. It applies on
today's tip (3314433c, `git apply --check`). It touches tests/shell/app/BakeUndoTest.cpp and tests/shell/CMakeLists.txt
only, and goes in a gap on the lead's word.

## (c) The bake's Undo case, split

- **Default tier, quick:** "GARAGE: the owner's Undo past a bake takes back the edit (one edit, its bake, one Undo)",
  18.3 s. The break, Bake.cpp's apply written as an undo step (setValuesOutside made setValues), fails it at :113
  (undoStep moved) and :115 (the Undo took back the tables, not the edit).
- **[nightly], whole:** the walk as it was, 35.0 s.
- **A coverage change (K's read):** the whole walk ran in the default tier on all three platforms. It now runs only in
  shell.app.cases.nightly, on the Linux soak. The quick case stays in every platform's default tier.

## (d) shell.app.cases in three entries by tag (K: right; names and cut fine)

| entry | filter | cases | seconds (dev tree, ctest -j4) | seconds (app tree, alone) |
|---|---|---|---|---|
| shell.app.cases | `~[garage]~[assistant]~[nightly]` | 6 | 27.5 | 22.3 |
| shell.app.assistant | `[assistant]~[nightly]` | 10 | 54.7 | 57.0 |
| shell.app.garage | `[garage]~[nightly]` | 3 | 35.0 | 30.7 |
| shell.app.cases.nightly (label nightly) | `[nightly]` | 1 | — | 35.1 |

- 6 + 10 + 3 + 1 = 20: every case is in exactly one entry.
- Two entries ([garage] and the rest) left the rest at 88.8 to 89.6 s, too close to 90.
- shell.app.garage becomes about 65 s when b-power-source's four cases land on it.
- Each entry has its own TEE_SETTINGS_DIR and TEE_USER_DIR, so ctest -j may run them side by side. Nothing in
  tests/shell/app opens the assistant's link (K).
- Nothing in .github/, scripts/ or CMakePresets.json names shell.app.*. The nightly window step's filter,
  `^shell\.(window|probe)\.`, does not catch the new names (K).

## Tier, first run on exactly 14659934 + the commit (Linux x64, this container)

Both trees were built whole before any test. Lint clean (588 sources).
- Plain tree, `ctest --preset dev -j4`: 642 of 642.
- App tree:
  - the window line: 6 of 6;
  - `ctest -R '^shell\.' -LE '^nightly$'`: 14 of 14;
  - shell.app.cases.nightly: 1 of 1;
  - tee-shell-app-tests whole: 20 cases, 379 assertions.

The commit's message was then reworded for K's point 2; its tree is byte-identical to the tree tested.

## Read for Windows and macOS

- No platform code.
- The quick case holds no pointer across a tick: `b` is the document's build, owned by the rig for the whole case.
- No statics; no M_PI.
