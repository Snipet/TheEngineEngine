# B: a dropped file's name and the resize run's picture as UTF-8, the trial's own four lines (21 Dec)

**The second version (21 Dec, 14:2x UTC), on the merged trial tip dc68fc63**, after the lead's merge and the lead's
correction (13:57) from FG2's read: the trial's programs carry app/windows/utf8.manifest (TheEngineEngine,
tee-headless, tee-shell-app-tests). Under it, on Windows 10 1903 and later, these four lines are SOUND; they are
unsound only where the manifest is not in effect (Windows before 1903, a program without it). The mend takes that
dependence away, and GATES NOTHING. It lands on the lead's word in the first round after the working branch has taken
the trial's tip, rebased on that line. Not on the trial now.

`docs/handoffs/patches/b-trial-drop-utf8.patch`: 14321 bytes, sha256 `8c96a314a04b3618a815a8ff73ba68d4213a42a7eb45609e4f4571a11b0b26b0`. Two commits on dc68fc63
(b3b9bd45, db5211b4); `git apply --check` passes there.
1. app: the four lines, by files::pathOf and files::utf8, with the case.
2. tests/shell: the window's eight cases (title, close, drop) as an entry of their own, shell.app.window: the lead
   measured shell.app.cases at 89.7 s under -j4 on the merged line.

THE CASE IS A GUARD, NOT A PROOF. No runner we have fails it before: on Linux and macOS a path's narrow string is
UTF-8, and on Windows tee-shell-app-tests carries the manifest. It keeps the names said exactly. What does fail
before is the helpers' rule, which BuildFilesTest's "names that are not text" proves on every platform. (The first
version of this page said "threw inside the drop" and "only the Windows runner proves it": both were written before
FG2's correction, and neither holds on this line.)

## Runs on dc68fc63 + the two (Linux x64, this container; seconds under -j4)

- lint ok (623 sources).
- The app tree, built as CI builds it (no warning from our code):
  - the window step: 16 of 16;
  - `ctest -R '^shell\.' -LE '^nightly$' -j4`: 27 of 27. The entries: shell.app.cases 53.6 s, shell.app.window 58.1 s,
    shell.app.assistant 65.0 s, shell.app.garage 36.7 s, shell.app.pilot 52.0 s;
  - the eight [window-state] cases: 8 of 8, the new one 5.9 s.
- Each case is in one entry: 13 + 8 + 10 + 3 + 1 nightly, plus the pilot's 7 + 1, make 43.

## 719 against the lead's 725 on the rehearsal, named

By `ctest --preset dev -N`, counted by each name's first word, against the lead's app-off tree:
- `assistant`: 46 here, against 52 there. Those are the 6. They are TransportTest.cpp's real-transport cases, built
  only where libcurl is found (`TEE_TEST_CURL`, tests/assistant/CMakeLists.txt:24). This container has no libcurl
  (CURL_INCLUDE_DIR-NOTFOUND):
  - "the transport hands on a stream as it arrives";
  - "a stream cut mid-body is an error, and says nothing of the request";
  - "a cancel stops the transport mid-stream at once";
  - "a redirect is refused: not followed, its body and its place not handed on";
  - "an error status is an answer: its body and its retry-after handed on";
  - "a plain http address off this machine is refused before any connection".
- `shell`: 46 against 50 at dc68fc63: the 4 are today's (FLK's and B's), which the rehearsal did not hold.
- Every other group is equal. A configuration, not a lost test.

## The four lines (the first version's words follow; the restated ones are in the commit and above)

- `app/WindowCommands.cpp:194`, `:203` and `:241` (openDropped): `std::filesystem::path(p).filename().string()` and
  `.extension().string()` on a dropped file's name, which SDL hands over as UTF-8. On Windows that is read in the
  ANSI code page, and `.string()` throws on a character the page cannot map: a UTF-8 name with a byte the page does
  not define ("Á" is C3 81, and 0x81 is not defined in 1252), or a Greek letter, threw INSIDE THE DROP.
- `app/Main.cpp:231` (the resize run): `writePng((dir / file).string())`.

Now each name crosses by `files::pathOf` and `files::utf8`, which arrive with the merge and never throw. A name
that is not UTF-8 is said as SDL gave it. The menu's callback, which said the dismissal, now captures `nameOf`.

## The case (tests/shell/app/WindowStateTest.cpp, beside the drop's; app trees only, TEE_TEST_WINDOW_COMMANDS)

"app: files dropped with names outside the ANSI code page: the build opens, each name said as it is": a build named
"Á Δέλτα.json" and a text file named "Ánother.txt" are dropped as SDL hands them (UTF-8).
- The build opens, and the other file is named exactly.
- Over unsaved changes, the question names the build exactly; dismissed, that is said with the name; asked again,
  "Discard them and open Á Δέλτα.json" opens it.
- While the close question is open, the refusal names the file exactly.

ONLY THE WINDOWS RUNNER PROVES IT. On Linux it passes before and after (both run: 20 assertions each).

## Runs on the rehearsal tree + the commit (Linux x64, this container; trees configured fresh)

- lint ok (623 sources).
- The dev tree, `ctest --preset dev -j4`: 719 of 719. (The lead's count on the rehearsal was 725: the six it has more
  are not explained here; this tree has TEE_BUILD_APP off.)
- The app tree, built as CI builds it (no warning from our code; 71 from bgfx's third-party shader tools):
  `ctest -R '^shell\.' -LE '^nightly$'`: 24 of 24.
- The new case and the drop's own case: both pass.

## The lead's resolution in app/Main.cpp, read

The trial's `keepUnsaved` keeps `keptIn` (the file under the owner's folder, BuildLibrary::save), stores it as
`files::utf8OrEmpty(keptIn)` and says it with `files::utf8(keptIn)`; the end of the run stores
`files::utf8OrEmpty(document->file())`. Right: neither can throw, and a name that is not text is not remembered.

## More of the same family in the trial's code (listed, not in this patch)

B's own (shell/, app/), for a later item on the lead's word:
- `shell/files/Png.cpp:118`: `std::fopen(path.c_str(), "wb")`. A narrow path is the ANSI code page on Windows. It
  writes screenshots; the paths come from options and the console.
- `shell/audio/Wav.cpp:66`: `std::fopen(path.c_str(), "wb")`, the recorder's file.
- `app/Main.cpp:468` (the recordings folder, `.string()`) and `app/WindowCommands.cpp:585` (the recording's file,
  `.string()`): under the owner's folder; they throw for a profile outside the code page (as on the working branch).
- `app/Offline.cpp:796`: a screenshot's name, `base.stem().string()`.

Safe as it is: `app/Script.cpp:162` opens `--script`'s path from the command line, whose narrow text on Windows IS the
code page's; the same holds for `app/Engine.cpp`'s and `Launch.cpp`'s paths from options and getenv.

FunkGui's (class: FunkGui's, for its lead): `funkgui::Window::writePng(const std::string&)` (src/desktop/App.cpp:75 in
0.29.0) hands `path.c_str()` to a narrow write. Our UTF-8 text through it names another file on Windows when the folder
is not ASCII (no throw). Nothing else SDL hands over as UTF-8 reaches a path in the trial's ui/: the Sheet holds no
file; DYNO's CSV goes through WindowCommands::saveText, which the working branch already writes through files::pathOf.

## The sources window's shell mark on the merged line (21 Dec, 14:4x UTC; the lead's 14:23)

`docs/handoffs/patches/c-sources-shell-mark-029.patch`: 4070 bytes, sha256 `6e9ec8fec89912f1feab8bddc43d3e5b2b100c4acabbaec7bccff1899ac5ddf3`. One commit (2c6624f2 here), the
mark of c-sources-shell-mark.patch unchanged: BuildFile::Mark carries Build::sourcesText, and dirty() compares it.

- **Where it sits:** on c-sources-029's top. I built it on dc68fc63, then this page's two commits (b-trial-drop-utf8,
  which land in the round before the window), then c-sources-029.patch (4). It does not meet those two (they touch
  app/ and tests/shell/CMakeLists.txt; the mark touches shell/files and BuildFilesTest.cpp), so it also applies on
  dc68fc63 + c-sources-029 alone (`git apply --check`, both). I chose c-sources-029's top, not the stack's tip, because
  the mark needs only Build::sourcesText, and the rest of C's stack does not touch shell/.
- **Conflicts:** none. A plain `git am` applies it, giving the same tree as `-3`.
- **Runs** (Linux x64, this container, on that tree):
  - lint ok (625 sources);
  - the mark's case, "a field's source alone makes the build unsaved; its undo and a save make it clean": 13 assertions;
  - `[files]`: 8 cases, 281 assertions;
  - `ctest --preset dev -j4`: 739 of 739 (app off; libcurl absent here, so TransportTest's six are not built);
  - the window step: 16 of 16.

## b-power-source (99caaf66, the fifth version) on the merged line: NOT CLEAN

Over dc68fc63 + the two above + c-sources-029 + the mark + c-dyno-limited-029 + u4-dyno-limiter-restated-029, both of
which apply plainly:
- Commit 2 (the labels): plain `git am` fails at tests/ui/views/DynoTests.cpp:625; `-3` merges it.
- Commit 3 (GarageCurveTest): tests/shell/CMakeLists.txt conflicts in tee-shell-app-tests' list of files (the trial's
  WindowStateTest.cpp and DetachedKeysTest.cpp, and this GarageCurveTest.cpp: keep all).
- Commit 4 (the click-through hint): THE TRIAL ALREADY HAS IT (app/Main.cpp:1354 sets
  SDL_HINT_MOUSE_FOCUS_CLICKTHROUGH, and :1513 prints it), and tests/shell/CMakeLists.txt conflicts in the window
  tests. The commit becomes the test's line alone, or nothing.
- And a rule no conflict shows: the trial's ui.frames.checked refuses a plain `rig.host->draw()` in the view tests
  (it wants TEE_DRAW, as the lead found in FxTests.cpp). The patch draws that way in dyno.stage and dyno.fuel's cursor
  checks, and GarageTests.
- **So it needs a sixth version made on the merged line**, not a rebase: the hint commit reshaped, the draws through
  TEE_DRAW, the goldens regenerated there (the trial's frame may draw them differently), and its tier there. The
  verifier's re-read is still owed, and would then read the sixth.
