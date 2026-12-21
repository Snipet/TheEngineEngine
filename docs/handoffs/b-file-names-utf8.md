# B: a file's name is UTF-8 text at every crossing (the lead, 18 Dec, on A's diagnosis; resumed 21 Dec)

**A FINDING CHANGED (21 Dec, 11:3x; the lead's read):** the first version of this page said Settings' `fromEnvironment`
(getenv) was safe. It is NOT. On Windows `getenv`'s text is already the code page's reading of the profile's path, so
a profile name outside the code page is wrong there before any conversion: the settings, the user's builds and the
cache. The cures are `_wgetenv` or the manifest. It is not in this patch: it is listed below with C's `Bake.cpp:1453`,
as the same person's problem.

**THE LEAD'S RULING (21 Dec, 12:00) on the one conflict, keeping both:** A's X-063 stands. A whole build whose file
name is not text is listed by the assistant with U+FFFD and a note, and load_build says why it cannot load it.
- BuildLibrary::wholeBuilds KEEPS such a file, named so that nothing throws. On Linux and macOS that is its own bytes,
  which the assistant marks with U+FFFD itself, as before. On Windows it is made by hand, U+FFFD for each lone
  surrogate (files::utf16ToUtf8).
- GARAGE's scan and the library's list() leave it out, said once on the console: a card is opened by its id, and that
  name is none.
- **KNOWN LIMIT: a person does not see that file in GARAGE, and is told only on the console** ("builds: a file in
  <folder> whose name is not text (UTF-8) is not listed: rename it to list it").

**The second version (the lead, 21 Dec): the helpers never throw.** On Windows `fs::path(std::u8string)` throws on text
that is not UTF-8, and `path::u8string()` on a name that is not UTF-16 (NTFS allows a lone surrogate). So the first
version's helpers could still end the app at start, by a rarer file: a remembered build or a recent file written by the
old code in the code page ("Jos\xE9" as byte 0xE9), or a file so named in the builds folder. See "None of the helpers
throws" below.

`docs/handoffs/patches/b-file-names-utf8.patch`: two commits on f713e9c2 (the tip with A's Inbox mend and A's
a-badstem-utf8 commit). The size and sha256 are at the foot.

1. **host:** a build file's name as UTF-8 in Build::loadFile, Build::saveFile and Presets::list. This is C's tree,
   opened to B by the lead by name for this change only. It is its own commit, for C to read.
2. **shell, app:** a file's name is UTF-8 text at every crossing (files::utf8, files::pathOf), with the case. Its
   message ends with `[soak]` on a line of its own: the patch touches host/.

## The fault

On Windows, `path::string()` and `generic_string()` are the ANSI code page. They THROW (`system_error`) on a
character the code page cannot map: a Greek letter under code page 1252, a zero-width space (U+200B), an emoji.
`fs::path(std::string)` reads UTF-8 bytes in that code page, so a UTF-8 name becomes another file's name.

**What a person saw before, by reading (not run: there is no Windows here):**
- **GARAGE, and the whole app, at start.** GarageLibrary is made in makePanel at every launch. Its constructor scans
  the owner's folder, and its summary took `e.file.string()` for each card's id. Nothing catches the throw (there is
  no try in app/Main.cpp), so on Windows the app ended at start, on every launch, while such a file was in the owner's
  builds folder.
- **The remembered build.** If such a file was the remembered build, the launch's own line,
  `launch.file.string()` (app/Main.cpp:426), threw before that.
- **list_builds through Claude Desktop.** BuildLibrary::wholeBuilds threw inside McpLink's last guard, which answered
  "the app could not answer this request".
- **Save As and save_build_as to such a name.** The host's `file.string() + ".writing"` threw.
- **(On the trial branch FG2b's UTF-8 manifest hides all of it on Windows 10 1903 and later; `main` has no
  manifest.)**

## The fix

Three functions in shell/files/BuildFiles.h, on C++20's u8string:
- `files::utf8(path)`: a path as UTF-8, with the system's separators;
- `files::utf8Generic(path)`: the same with '/' between folders;
- `files::pathOf(text)`: UTF-8 text as a path.

Every crossing goes through them. In place of `std::fopen(paths.front().c_str(), "wb")` (WindowCommands::saveText:
a narrow path is the ANSI code page on Windows), the patch uses `std::ofstream(files::pathOf(path), std::ios::binary)`:
the stream takes the path itself, wide on Windows.

### Each `.string()` in shell/files, read: all thirteen changed

| line (before) | what | now |
|---|---|---|
| BuildFiles.cpp:56 | RecentFiles::save, the recent files as text for the settings | `utf8(f)` |
| :64 (not a .string()) | RecentFiles::load, text back to a path (`fs::path(*it)`) | `pathOf(*it)` |
| :103 | BuildFile::open, a nameless build's name from its file | `utf8(file.stem())` |
| :141 | BuildFile::title, from the file's stem | `utf8(file_.stem())` |
| :157 | readSummary, the card's name | `utf8(file.stem())` |
| :237 (`first->string()`) | isFixture, a folder's name | `utf8(*first)` |
| :265 (`generic_string`) | wholeBuilds, a shipped build's folder-qualified name | `utf8Generic(stem)` |
| :270 | wholeBuilds, the owner's build's name | `utf8(e.path().stem())` |
| :303, :318 to :327 (not .string()) | find: `rel /= part`, `user_ / (name + ".json")`, text to a path | `pathOf(...)` |
| :372, :391 (not .string()) | save, duplicate: a name to a file | `pathOf(...)` |
| :404, :413, :436, :449, :457, :481, :563, :573 | error words | `utf8(...)` |

Elsewhere in B's paths:
- **app/GarageLibrary.cpp:** the cards' ids (`e.file.string()`, compared back in find), their names, a new build's
  file (`fileName(name) + ".json"`), a duplicate's id, the words.
- **app/WindowCommands.cpp:** the chooser's results (open, save as, a part loaded or saved) through `pathOf`; Open
  recent's text and label; the remembered build (`lastBuild`) as `utf8`; saveText's `fopen` as above.
- **app/Launch.cpp:** the remembered build from the settings through `pathOf`, and its words.
- **app/Main.cpp:** the launch's lines, the settings file's line, the build kept at close and the remembered build at
  close, as `utf8`.
- **shell/settings/Settings.cpp:** four error words (a local `utf8Of`: the settings library does not link the files
  library).

**Not changed (said here, not hidden):**
- The recordings' folder (app/Main.cpp:299 `.../recordings").string()`, WindowCommands.cpp's record file) is a
  folder's name under the owner's home, not a build's. It throws only if the home folder's own path holds such a
  character. It is a separate item, B's to take on the lead's word.
- Settings.cpp's `fromEnvironment` (getenv): NOT safe, contrary to this page's first version. See the top, and the
  list for C below.

## None of the helpers throws

| helper | on what it cannot convert | callers then |
|---|---|---|
| `files::pathOf(text)` | text that is not well-formed UTF-8 (`files::isUtf8`: no overlong form, surrogate, code over U+10FFFF, or cut short): the EMPTY path, never a throw | "not found" in each caller's words: a load "cannot be read"; `BuildFile::saveAs` refuses the empty path ("no file is named") rather than write `.json`; `BuildLibrary::validName` asks for UTF-8, which gates find, load, save and duplicate; GARAGE's file names fall back to "Untitled"; a recent file is dropped; a remembered build opens the first build, which says why |
| `files::nameText(path, out)` | a name that cannot be UTF-8 (Windows: not UTF-16; Linux and macOS: bytes that are not UTF-8): false | GARAGE's scan and list() do not offer that file as a build; said once a run on the console. wholeBuilds keeps it for the assistant (the ruling above), and readSummary names it the same way, never throwing |
| `files::utf16ToUtf8`, `files::bytesToUtf8` | the conversions WRITTEN OUT: a lone surrogate, or bytes that are not UTF-8, become U+FFFD and the answer is false | nameText on Windows (its native UTF-16 name), and wholeBuilds' name there. They are tested on every platform: Windows' half is shown on Linux through char16_t, as C's c-path-text does for its helper |
| `files::utf8(path)`, `utf8Generic` | the same: the stand-in `kNotText`, "(a name that is not text)" | words only (a message), never a name to look up |
| `files::utf8OrEmpty(path)` | the same: "" | the remembered build and the recent files keep nothing rather than a name that names no file |

## The case (tests/shell/BuildFilesTest.cpp)

"shell: builds named outside the ANSI code page: listed, loaded, saved and listed again" ([shell][files][library]
[sharedsim], in shell.sim.cases):
1. Two copies of a build are made with names a file manager would give: `Δέλτα V8` and `zero<U+200B>width`, the
   file system's own bytes, written through C++20's u8 paths, not the code under test.
2. Both are listed by their names, in wholeBuilds (GARAGE's, list_builds') and in list().
3. One is summed up and loaded by name. The recent files keep it as text, and give the same path back.
4. Saved to `zero<U+200B>width 2` and to `Δέλτα V8 2`: each is exactly that file, and the folder holds no other
   spelling of it (its count checked). Each is listed and loaded again, and its title is right.
5. Deleted by its name, and gone from the folder and the lists.

**ONLY THE WINDOWS RUNNER PROVES IT.** On Linux and macOS a path's narrow string is UTF-8 already, so the case passes
there before and after. B ran it on Linux both ways: without the two commits' code it passes (34 assertions), and with
them it passes (34 assertions). On Windows, before, it throws at the
first listing (readSummary's and wholeBuilds' `.string()`); with the shell fix alone it would throw at the save
(Build::saveFile's temporary), which is why the host commit is in.

### Two more cases (the second version)

**"shell: names that are not text: no path, no build, nothing thrown"** (BuildFilesTest.cpp):
- isUtf8 on text that is well-formed and on five kinds that are not.
- pathOf of "Jos\xE9.json" is empty, and of its UTF-8 spelling is not.
- validName refuses it. summary, load and save by it fail, and nothing is written anywhere (the folder stays empty).
- The recent files drop an old entry in the code page and keep the rest.
- The written-out conversions: a surrogate pair, a high alone and a low alone (char16_t), bytes well-formed and not.
- A file in the builds folder named with bytes that are not UTF-8 (on Windows, a lone surrogate made through a wide
  path): wholeBuilds keeps it with the name above, list() leaves it out, and nothing throws. On macOS's APFS, which
  refuses such a name, that half warns and stops.

**"shell: GARAGE made over a file whose name is not text: made, that file not offered, the rest offered"**
(frame/GarageLibraryTest.cpp). This is THE CASE FOR THE APP'S START: GarageLibrary is made over an owner's folder
holding such a file (a lone surrogate on Windows), nothing throws, every card's id and name is text, that file is not
offered, and the owner's other build and the shipped ones are. With GARAGE's skip removed it fails at :396.

**In LaunchTest.cpp:** a remembered build "…/Jos\xE9.json" opens the first build, and says "not text".

Breaks, each run and then restored:
- pathOf without its check: the not-text case fails at :343, :360 and :368, and LaunchTest at :61. (On Linux that run
  wrote a file "Jos\xE9.json" in the working folder: the very fault, a name read as another. It was removed.)
- nameText without its UTF-8 check: it fails at :384, :385, :386, :390, :395, :398 and :399 (lines of the second
  version before the ruling; the ruling moved the case's listing part).
- GARAGE's skip removed: the GARAGE case fails at :396.

WHAT ONLY WINDOWS SHOWS: the standard functions THROWING (fs::path(std::u8string) on text that is not UTF-8,
path::u8string() on a lone surrogate). The case makes the lone-surrogate file there; Linux shows the same rule through
its own kind of name that is not text.

It turns A's two cases green on Windows: tests/assistant/ToolsTest.cpp:1715 (R's probes: tags and an override in a
file's name) and :1753 (two names that read the same once filtered, one with U+200B).

## For C, in the sources window: the same conversion elsewhere under host/, tools/ and sim/, NOT changed

**The same person's problem, first:** a Windows profile whose name is outside the code page.
- Settings.cpp's `fromEnvironment` (B's, shell/settings) takes `getenv`, already the code page's reading: the
  settings, the user's builds and the cache are wrong before any conversion. The cures are `_wgetenv` or the manifest.
- `host/src/Bake.cpp:1453`: the bake cache's temporary, `file.string() + ".part"`, under the cache folder.

The host commit's `utf8Name` is left as it is, as the lead asked: C's helper takes it over in its window, non-throwing.

The lead's condition (2): listed with file and line, unchanged. Most are words in an error, or names of files the
project ships; they throw only on a path the owner gave holding such a character. The two that run in the app on the
owner's own paths are first:
- `host/src/Bake.cpp:1453`: the bake cache's temporary, `file.string() + ".part"`, under the owner's cache folder. It
  throws if the home folder's path holds such a character.
- `host/src/EnginePlayer.cpp:566`: the build loader's file name.

The whole list (54), as `grep -rn '\.string()\|generic_string()' host/src host/include tools sim` printed it
after this patch:

- `host/src/Wav.cpp:41`: `error = file.generic_string() + ": the two channels differ in length";`
- `host/src/Wav.cpp:47`: `error = file.generic_string() + ": too long for a WAV file (4 GB)";`
- `host/src/Wav.cpp:73`: `error = file.generic_string() + ": cannot be written";`
- `host/src/Wav.cpp:87`: `error = file.generic_string() + ": could not be written whole";`
- `host/src/Wav.cpp:97`: `error = file.generic_string() + ": the two channels differ in length";`
- `host/src/Wav.cpp:103`: `error = file.generic_string() + ": too long for a WAV file (4 GB)";`
- `host/src/Wav.cpp:143`: `error = file.generic_string() + ": cannot be written";`
- `host/src/Wav.cpp:154`: `error = file.generic_string() + ": cannot be read";`
- `host/src/Wav.cpp:162`: `error = file.generic_string() + ": is not a WAV file";`
- `host/src/Wav.cpp:185`: `error = file.generic_string() + ": is not a WAV of 32-bit floats, mono or stereo";`
- `host/src/Wav.cpp:203`: `error = file.generic_string() + ": has no samples";`
- `host/src/Reload.cpp:84`: `out[it->path().generic_string()] = {it->last_write_time(ec), it->file_size(ec)};`
- `host/src/Replay.cpp:133`: `error = file.generic_string() + ": cannot be written";`
- `host/src/Replay.cpp:146`: `error = file.generic_string() + ": cannot be read";`
- `host/src/Sim.cpp:46`: `files[std::filesystem::relative(it->path(), directory, ec).generic_string()] = text.str();`
- `host/src/Scenario.cpp:26`: `error = file.generic_string() + ": cannot be read";`
- `host/src/Scenario.cpp:145`: `if (!parsePreset(text, file.filename().generic_string(), preset, error))`
- `host/src/Scenario.cpp:148`: `preset.name = file.stem().generic_string();`
- `host/src/Scenario.cpp:331`: `if (!parseScenario(text, file.filename().generic_string(), scenario, error))`
- `host/src/Scenario.cpp:334`: `scenario.name = file.stem().generic_string();`
- `host/src/Validation.cpp:98`: `error = file.generic_string() + ": cannot be read";`
- `host/src/Validation.cpp:103`: `return parse(text.str(), file.generic_string(), v, error);`
- `host/src/EnginePlayer.cpp:563`: `error = file.generic_string() + ": cannot be read";`
- `host/src/EnginePlayer.cpp:566`: `return parseBuild(player, *text, file.filename().generic_string(), build, error, warnings, strict);`
- `host/src/EnginePlayer.cpp:687`: `scenario.name = std::filesystem::path(file).stem().generic_string();`
- `host/src/EnginePlayer.cpp:821`: `error = file.generic_string() + ": cannot be read";`
- `host/src/EnginePlayer.cpp:824`: `return parseEngineScenario(*text, file.filename().generic_string(), scenario, error);`
- `host/src/Program.cpp:33`: `return clean.generic_string();`
- `host/src/Program.cpp:129`: `errors = directory.generic_string() + ": error: no such directory\n";`
- `host/src/Timeline.cpp:167`: `t.name = root.value("name", std::string(std::filesystem::path(std::string(fileName)).stem().generic_string()))`
- `host/src/Timeline.cpp:324`: `error = file.generic_string() + ": cannot be read";`
- `host/src/Timeline.cpp:329`: `return parseTimeline(text.str(), file.generic_string(), timeline, error);`
- `host/src/Bake.cpp:1417`: `const std::string name = it->path().filename().string();`
- `host/src/Bake.cpp:1453`: `const std::filesystem::path temp = file.string() + ".part";`
- `tools/common/Paths.h:54`: `names.push_back(entry.path().stem().generic_string());`
- `tools/tee-render/main.cpp:187`: `std::printf("presets (%s):\n", (content / "presets").generic_string().c_str());`
- `tools/tee-render/main.cpp:190`: `std::printf("scenarios (%s):\n", (content / "scenarios").generic_string().c_str());`
- `tools/tee-render/main.cpp:213`: `return fail("the program in " + sim.generic_string() + " does not compile");`
- `tools/tee-render/main.cpp:255`: `const std::string stem = std::filesystem::path(presetName).stem().generic_string() + "-"`
- `tools/tee-render/main.cpp:256`: `+ std::filesystem::path(scenarioName).stem().generic_string();`
- `tools/tee-render/main.cpp:260`: `csvName = outName == "-" ? "-" : std::filesystem::path(outName).replace_extension(".csv").generic_string();`
- `tools/tee-render/host.cpp:160`: `: std::filesystem::path(buildName).stem().generic_string())`
- `tools/tee-render/host.cpp:161`: `+ "-" + std::filesystem::path(scenarioName).stem().generic_string();`
- `tools/tee-render/host.cpp:165`: `csvName = outName == "-" ? "-" : std::filesystem::path(outName).replace_extension(".csv").generic_string();`
- `tools/tee-render/host.cpp:178`: `return failHost("the simulator in " + sim.generic_string() + " does not compile");`
- `tools/tee-render/engine.cpp:163`: `std::printf("builds (%s):\n", builds.generic_string().c_str());`
- `tools/tee-render/engine.cpp:166`: `std::printf("scenarios (%s):\n", scenarios.generic_string().c_str());`
- `tools/tee-render/engine.cpp:189`: `return failEngine("the simulator in " + sim.generic_string() + " does not compile");`
- `tools/tee-render/engine.cpp:236`: `: std::filesystem::path(buildName).stem().generic_string())`
- `tools/tee-render/engine.cpp:237`: `+ "-" + std::filesystem::path(scenarioName).stem().generic_string();`
- `tools/tee-render/engine.cpp:241`: `csvName = outName == "-" ? "-" : std::filesystem::path(outName).replace_extension(".csv").generic_string();`
- `tools/tee-validate/main.cpp:130`: `const std::string title = file.stem().generic_string() + " (" + validation.build + ")";`
- `tools/tee-dyno/main.cpp:305`: `const std::string stem = buildFile.empty() ? "defaults" : std::filesystem::path(buildFile).stem().generic_stri`
- `tools/tee-bench/main.cpp:321`: `sim.generic_string().c_str());`

C's `c-sources.patch` touches host/src/Build.cpp in eight places. It applies with a plain `git am` over this
patch's two commits, and c-sources-shell-mark.patch applies after it (B ran both).

## Found by A's and C's reads, for later (not this patch)

- **`ec.message()` in the errors** is the system's text, in the ANSI code page on Windows, not UTF-8. It reaches the
  owner's status line. It does not throw (it is a std::string already), but its bytes are not text there.
- **app/'s other `.string()` on paths under the user's folder:** WindowCommands.cpp:528 and Main.cpp:299 (the
  recordings) and Offline.cpp:718 (a screenshot's name). They are safe under C's app/windows/utf8.manifest, and throw
  without it, or before Windows 10 1903, for a profile outside the code page.
- **BuildFile::open** (shell/files, about :95) leaves the old file and name when the load throws after replacing the
  build (A's read of what a throwing job leaves half done). Mine, for later.
- **The `.writing` temporary** a failed save leaves behind is the host's (C's).
- **tee::pathText** (host/include/tee/PathText.h, C's c-path-text) is files::utf8Generic's twin. Once both land, the
  shell's may call it. The host commit's `utf8Name` is C's to fold onto it in a later host window.

## Read for Windows and macOS

- The point of the patch is Windows. Nothing here is platform code: `u8string` and the `char8_t` constructor of path
  are C++20, in MSVC's STL and libc++ alike.
- No pointer kept across a tick; no statics; no M_PI.

## The patch and its tier (the second version)

`docs/handoffs/patches/b-file-names-utf8.patch`: 61871 bytes, sha256 `b2f836d2245caf2a53b285c3d6499b65f3a3208840256e500e5f51dad4b77520`. Two commits on f713e9c2: 17e9d597, 7a06cf1c.
The second carries `[soak]` on a line of its own. `git apply --check` passes on f713e9c2.

Tier, first run, on exactly f713e9c2 + the two (21 Dec, Linux x64, this container). Both trees were built whole before
any test. Lint clean (591 sources).
- Plain tree, `ctest --preset dev -j4`: 643 of 643. assistant.sim is whole: A's X-063 passes.
- App tree:
  - the window line: 6 of 6;
  - `ctest -R '^shell\.' -LE '^nightly$'`: 12 of 12.

The first version (adccc8b5) is superseded.
