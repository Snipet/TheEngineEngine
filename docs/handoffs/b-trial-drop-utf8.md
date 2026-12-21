# B: a dropped file's name and the resize run's picture as UTF-8, the trial's own four lines (21 Dec)

The lead's rehearsal of the merge of the working branch into the trial branch (`claude/funkgui-029`) found four
lines of the trial's own that the file-name mend (dd554601) never saw, because they are not on the working branch.
RULED: B writes the mend as the FIRST commit on the trial branch after the lead's merge lands there, before that line
reaches the working branch or `main`.

`docs/handoffs/patches/b-trial-drop-utf8.patch`: 9186 bytes, sha256 `1a14e9ee000356e51b49e3139eb5bdfcb0f957c92fad7cb30fca31deefbfe804`. One commit (829661e3 here), written on
the rehearsal's tree 94b01cff (94b01cff, made by the lead's recipe: `git checkout --detach ebf6e0ad`; `git merge
--no-commit --no-ff 37f165a9`; the five files checked out from ebf6e0ad; `lead-trial-merge-rehearsal.patch` applied).
`git apply --check` passes there. It goes onto the lead's real merge, whose tree should be the same.

## The four lines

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
