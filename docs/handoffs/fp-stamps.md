# A result that meets the wrong request: the audit after "Settled" (FP, 23 Dec)

Asked by the lead at 22:44 UTC. `fp-settled.md`'s fault was a mark taken when work began and given to the result when it ended, with two requests in one busy stretch.
Read for the same mistake: `ui/app`, `app`, `shell`, and what they lean on (GARAGE and TUNE in `ui/views`, `host`'s bake, predictor and dyno services, the assistant's tools).
Each row is READ unless marked. **MADE** means the sequence was run and seen to go wrong, on Linux, Release, 09fb971 with `fp-settled`. The audit mended nothing; the mends came after, below.

**Result: eleven can cross, and all eleven were made.** Rows 1 and 2 happen every time their sequence does, with nobody but the person at work. Rows 3, 5 and 8 need a narrow moment.
Rows 4, 6 and 7 need Claude to act while a question or a chooser is open. Rows 9 to 11 were made only with something broken or slowed on purpose. None changes the engine or its sound; row 7 writes a wrong file, row 11 a wrong start of one.

## The state now (24 Dec, 05:09 UTC): fifteen patches, in this order

The readers' findings are in. The sections below tell each patch's story; where a "v2" is named here, it stands in place of the one there.

| Order | Patch | Trees | sha256 | |
|---|---|---|---|---|
| 1 | `fp-settled-v2` | `ui`, `app`, `tests` | `5933b166...` | VER-S: GO |
| 2 | `fp-stamps-tables` | `ui`, `tests` | `d9aef05c...` | **VER-E: GO** |
| 3 | **`fp-stamps-asked-v2`** | `ui`, `app`, `shell`, `tests` | `292b22565aa664263aa16f543bb6a65eb1302d34da953f28dd5d9413b0d40996` | VER-E's finding **VER-E: GO** **VER-S: GO** |
| 4 | `fp-stamps-given-up` | `host`, `tests` | `32c8f022...` | **VER-S: GO** **C: GO** |
| 5 | **`fp-stamps-run-fails-v2`** | `ui`, `app`, `tests` | `ad1fe8ba9d746ffb1f37a13d1e3ca4f20d3ff48f9d008d3e806fa559b2e4df90` | VER-E's finding **VER-E: GO** **VER-S: GO** |
| 6 | **`fp-document-file`** | `host`, `shell`, `app`, `tests` | `2f40080ee000a4cf222a2d772e4138b0f0e472d5319d5e398584de54481e5fab` | new, after 3; row 7 is in it, in place of `fp-stamps-save-as` **VER-S: GO** **C: GO** |
| 7 | `fp-stamps-card-curve` | `app`, `tests` | `6ee206b7...` | **VER-S: GO** |
| 8 | `fp-stamps-quality` | `shell`, `tests` | `c005aa0b...` | **VER-S: GO** |
| 9 | **`fp-stamps-errors-v3`** | `host`, `tests` | `5d3ff62ca8fe46ddd31309ec1d330afe8b93528c991d4dadb77cd5b2713f576e` | VER-S's finding; v3 is v2 with fewer tries in one case **VER-S: GO** **C: GO** |
| 10 | **`fp-stamps-recorder-v2`** | `shell`, `tests` | `412626caa8f6db51abf7ef2a396cc65a3c4332b5d0f8948127ec4323d4270aa2` | VER-S: GO (24 Dec, 05:51 UTC) |
| 11 | `fp-stamps-one-run-v2` | `ui`, `tests` | `bf1dfc5e37576feb3986c511f560fd7f05ffba05959fd7bfd8afab75b3d8cf82` | the same code, on 5's v2 **VER-E: GO** |
| 12 | **`fp-stamps-assistant`** | `assistant`, `tests` | `11ba978ef21ad8759507061f68b6333f24175d7274ea1dde5fe0ef9013a267b1` | new, after 6; VER-S **VER-S: GO** |
| 13 | **`fp-stamps-seen-case`** | `tests` | `483a8168b157980316b3e09da82575be27d2fdfcb8282bdbeaae3e0dda393326` | VER-E's LOW: a case, no code **VER-E: GO** |
| 14 | **`fp-stamps-cells-kept`** | `host`, `ui`, `tests` | `0d78bf510b4c4dffff80015d559bd7a4b23706664048609da0fafb20a5d71a9a` | VER-E's LOW **VER-E: GO** **C: GO** for `host` |
| 15 | **`fp-stamps-after-ver-s-v2`** | `shell`, `tests` | `a120393e0fddf51a4040c4478920aea916e38171235d49147e8164819a40d77c` | VER-S: GO (24 Dec, 05:51 UTC) |

**C's read of the `host` parts of 4, 6, 9 and 14 (24 Dec, 06:05 UTC; by the code, no new case run): GO, all four.** A LOW of C's on 14: the tables whose cells still knock (`Build::knocking_`) are never dropped, one more a bake, and TUNE compares with every one each frame.
**Filed (24 Dec, 06:15 UTC): `fp-cells-bound.patch`, sha256 `c089c4d55c43224454c9222d97690a5e510d406fed420c30edc0192f49c842b6`, over `fp-load-warnings-v6`** (`host`, `tests`; C reads). The last 32 are kept, counted by TABLES and not by builds: two bakes of one build are two, and a table told of again moves to the end and is no more.
A build brought back by Undo over a table older than that says nothing of its cells; a file saved while it was kept has them. *Cases:* `BuildTest.cpp` (the thirty-third drops the first and it alone; a table told of again outlives its turn) and `build.bake.cells` (TUNE says the open build's cells through forty tables). Broken three ways, each red. Run: the host's `[build]` tag, `build.bake.cells`, lint; the whole tier is running on it. **C: GO** (06:16 UTC). A nit on 4: `onPoint` still counts for a bake given up, which nothing shows.

**`asked-v2`.** VER-E: a value turned by the wheel, Ctrl+N within half a second, "Discard them": refused, "the build changed", and it had not. The wheel's burst is a gesture still open at the question, and its step gets its number when it rests.
The question no longer looks at steps. `files::BuildFile::see` keeps what the build holds, moved on with the bake's own writes as the clean mark is; `still` compares. *Case:* the application's own panel, a value wheeled,
New and the drop each asked before the burst rests, a bake's write between. By steps it is red at both (`WindowStateTest.cpp:434, 441`). GARAGE's question uses the same.

**`run-fails-v2`.** VER-E: `LateDyno::runError`, by which the application hears of a failure, could be taken out and no test failed. *Case:* `DynoFailTest.cpp`, DYNO's page over `LateDyno` itself; red with that line gone. It takes a
run's plan as an argument, for the case.

**`errors-v3`.** VER-S: a request answered from the cache left an older run going, which could still say its error. It is dropped now. *Case:* 15 tries more; red on v1, 4 runs of 4. (v2 had 40, and took 13.5 s of an entry that has none to spare.) **What the case's 30 tries still catch, where v2 had 100:** both of its breaks, an older run's error given to the newer request and an older run left going behind a cached one, each red 4 runs of 4.

**`seen-case`.** VER-E: the bake's write could carry a question over an edit made since, and no test failed. *Cases:* `BuildFilesTest.cpp`, and the assistant's load over an edit and then its bake: refused, the edit kept. Red with the
comparison taken out, 240, 244 and `AskChainTest.cpp`.

**`cells-kept`.** VER-E: the application started again on a build with cells that still knock said none. **They were not in the file:** only the bake's service knew them, until it closed. The build keeps them now beside its table (`tee::Build::stillKnocking`), says
them only of that very table in use, and writes them in its file (`"stillKnocking"`, `docs/formats.md`) when there are any. *By real bakes (MEASURED):* `first` 1, `straight-six-twin-turbo-30` 2, `v12-65` 2, each saved, opened by a service that had baked nothing: 1, 2, 2. *Cases:*
`BuildTest.cpp`, `build.bake.cells`. *Breaks:* seven, red. **What it does not reach:** a shipped build's file has none, so the five of `fp-stamps-tables` that keep cells say nothing until they are baked and written again. `tee-dyno --bake-spark --save` writes them now;
`generate.py`, which writes the shipped files from `bake-maps.json`, does not carry them: P's, at the next bake.

**`recorder-v2`.** VER-S: with the block taken out of `push()` row 11's fault was back and every case green; the lead wants it held before it lands. *Case:* `push()` itself, its samples on a page that answers only when the case lets it, so the audio thread stands still
inside the copy with nothing in the recorder for it (VER-S's way). Red with the block out of `push()`, 5 of 5, and with `stop()` not waiting; green 20 of 20. Linux and macOS. **Windows is a platform this case does not cover**: it has no such signal, and the case is not built there. And writing into the ring is `Block`'s alone now, so `push()` has no other way in. 150 quick
takes under the thread and the address sanitizer: clean.

**`after-ver-s-v2`.** Two more LOWs of VER-S's, neither holding a patch. (1) A file opened, another build, the file again: the second was not the first's document again, though this page says so; it is. (2) GARAGE's yes loads the card asked about, not
the one chosen since, and its words after a refusal: cases, both views. *Breaks:* four, red. *Seen on the way, LOW, open:* a screen reader is not told what the present GARAGE says of a load (its message is in no accessible text); the pilot's is.

### A document and its file: `fp-document-file.patch`

VER-S's finding, on `main` too by reading: change A; open B; Undo; Save writes A into B's file, with no question anywhere. **Made red first by all three ways:** File, Open; GARAGE's LOAD (both views); the assistant's `load_build`.

**The rule is the lead's:** whatever brings a document back brings its file and its saved-or-not state with it. It held on reading the code, and was wider than the file: **the name, the notes and the fields this program does not know stayed
the other build's too**, so the file written would have had B's name in it. *The mend:* the undo step of a whole load carries all of these, and a number for the document (`Build::document`). `BuildFile` keeps, by that number, each document's file and what the file
holds. Every way of undoing goes through `Build::undo`, so all have it.

**Open asks** over unsaved changes, by one function for File, Open; a recent file; the library's builds; and a drop. New has the same words. "Load a part" does not ask: it changes the build there is, as an edit does.

**Row 7's gap: a name given that is the file of the build opened meanwhile.** Word and Excel refuse the name of a file open in another window. I did not do that: there the first document is still open in its own window, and here nothing on the screen holds
it any more, so a refusal would lose what the person had just named. Marking the open one changed is not enough either: its next Save would write over the first without a word. **So the file is the first's, and the open build has no file and is unsaved:** Save asks for its name, and
neither is lost. The same for a document an undo away. A file opened again is the same document at another time and keeps it.

**Where the rule does not reach, said:** a load whose every value was already so makes no undo step (as before), so there is nothing to take back, and the document is the new one.

### The assistant's load over unsaved changes, by measure

Asked by the lead, 24 Dec. **The person is asked, and the call waits for the answer.** All through the application's own panel, the tool called on a thread of its own as Claude's are (MEASURED, Linux):

| What the person does | What comes of it |
|---|---|
| Load | Loaded. The reply names the undo step, and Undo brings the build back with its file |
| Keep | Nothing loaded. The call fails: "the owner said no; nothing was loaded" |
| Nothing | The call ends by itself after 40.0 s: "the owner has not answered, and the question has been taken off their screen: nothing was loaded. Do not ask again until the owner says they are ready." The question is gone from the screen |
| Closes the window | The call ends with a no, nothing loaded |
| The build is edited meanwhile, then Load | Refused: "the build changed while the owner was asked; nothing was loaded". The edit is kept |
| Nothing but the bake's own write meanwhile, then Load | **It was refused in the same words, falsely.** Mended in `fp-stamps-assistant`: loaded |

So it neither hangs nor discards without a trace. Load, Keep and the window had a case already; the last two rows have one now, and nobody answering has one in the soak's cases, for its 40 s.

*Cases:* `BuildTest.cpp`, `BuildFilesTest.cpp`, `WindowStateTest.cpp` two, `GarageLoadTest.cpp` two, `AskChainTest.cpp`. *Breaks:* the undo without its document, the redo without it, a step for an empty load, a file kept by two, what a reopened file holds, a reopened file a stranger, Open
unasked, a recent one unasked, and Save as's three: each red. The library's own builds asking has a case and no break of its own.

**Run:** each patch's cases; lint. The eleven as filed at 00:32: the whole tier 1067 of 1067, `asan` 485 of 485 (01:14 UTC). **The fifteen together, on 9f2523f (24 Dec, ended 05:43 UTC; MEASURED, Linux): the whole default tier 1078 of 1078 in 1870 s (other builds beside it), `asan` 494 of 494.** The fourteen before them, on 9c9f973 (24 Dec, 04:39 UTC): the whole default tier 1077 of 1077 in 1188 s, `asan` 494 of 494. The twelve before them (02:02 UTC): the whole default tier 1077 of 1077 in 1465 s, `asan` 494 of 494. After it `errors-v3` cut the tries of its own case, nothing else; that case was run again. Not run: nightly but the one case, tsan, macOS, Windows, a real window.

## The mends (23 Dec, 23:50 UTC): four patches

On the lead's order of 22:55. Base 37ec7d1 each, alone; all four and `fp-settled-v2` apply together, in this order or the reverse. Every case fails on the old code. None is for the fourth simulator
window: they go in a round of their own after it.

| Patch | Rows | Trees | sha256 |
|---|---|---|---|
| `fp-stamps-tables.patch` | 1, 2 | `ui`, `tests` | `d9aef05ce939284e5aad30353335a1689e2b95194f1e7377f23e8ebdac09bc50` |
| `fp-stamps-asked.patch` | 4, 5, 6 | `ui`, `app`, `tests` | `6862afac3fc870ebd52d7a9ab665d790a6eaa275cb3da718dfbd6fb9fb53a171` |
| `fp-stamps-given-up.patch` | 3, **for C to read** | `host`, `tests` | `32c8f02285db2ff47a612ad6e7cf435e1bb14a59bd2c9b41b9c526cb7ac444fb` |
| `fp-stamps-run-fails.patch` | the run that never ends | `ui`, `app`, `tests` | `f36ce0511b5585b694e66a01bf25bdb05486605b394e44aa6f137147c106868b` |

**Rows 1 and 2, seen first.** Each of the 29 shipped builds with a baked table was baked again on the old code (its key made stale; Linux, 12 minutes). **Five keep cells that still knock:** `first`,
`turbo-four-20-gdi` and `flat-plane-v8-39-twin-turbo` one, `straight-six-twin-turbo-30` and `v12-65` two. After each, `big-block-74-pushrod-v8` was opened, its own table current: TUNE said the
former's count every time. The picture of `first` then the big-block: "Knock limit: baked; 1 still knock", and the amber ring and its hatch on the cell at 1000 rpm and load 0.43, in a table that is 0.0
everywhere. The ring is the turbo four's, from 1000 rpm and load 0.79, 13.1 deg. `first` is the build a first launch opens, so after any update that bakes it a person meets this.
*The mend:* `ServiceBake` says its last bake's cells, and "checked", only while the build has the very tables it applied. Open the first again and its cells are back; set a cell by hand and they go.
*Cases:* `build.bake.cells`, TUNE's words among it, and `build.bake.checked`.

**Rows 4, 5 and 6.** A question over unsaved changes keeps the build's last edit (its undo step), and its yes does nothing over another: "This build changed while you were asked: nothing was loaded." The bake's
writes make no step, so they refuse nobody. GARAGE takes its answer as it is left, and one still open then loads nothing. One header serves the workspace and its pilot. *Cases:* two in `GarageLoadTest.cpp`,
each for both views; one in `WindowStateTest.cpp` for New and the drop. *Breaks:* ten, each red: the edit not looked at; taken by the build's hash (the bake then refuses); not told; leaving not told; the answer
not taken; the question not forgotten; the pilot not told; New's; the drop's; both by hash.

**Row 3.** The worker says its state, its stage, its plan and what it kept under the lock, and only while its bake is wanted. *Cases:* `BakeGivenUpTest.cpp`, three. **They no longer need luck:** the cache's file is a
pipe, so the worker waits inside its reading until the case has given the bake up; red every time on the old code. Not on Windows, which has no such pipes. The stage's and the plan's guards have no case: neither can be read once the state is Current.

**The run that fails.** `ServiceDyno` ends it and keeps why; DYNO says "Engine 1 gave no curve: ..." and can start another. *Case:* `build.dyno.fails`. Two lines hold no case: the runner made anew after a failure, and the
page's own forgetting at a new start.

**Run:** each patch's cases on its own base, lint, and rows 4 to 6 with GARAGE's older cases, 8 of 8. On the five together, on 37ec7d1 (24 Dec, 00:18 UTC): the whole default tier 1056 of 1056 in 1249 s, the `asan` preset 485 of 485. Not run: nightly, tsan, macOS, Windows, a real window.

## The rest of the mends (24 Dec, 00:32 UTC): six patches

On the lead's order of 00:18. Base 83f630d, each alone, but `one-run`, which goes after `run-fails`. All eleven, with `fp-settled-v2`, apply together. **Every row of the audit now has its mend and its case**, so
`fp-stamps-cases.patch` has nothing left of its own: it is to be deleted when the last of these lands.

| Patch | Row | Trees | Reader | sha256 |
|---|---|---|---|---|
| `fp-stamps-save-as.patch` | 7 | `shell`, `app`, `tests` | VER-S | `efd2ac3a75c92be42bd941ff6226e95de7133db9b7428ff35c81357c30f8da48` |
| `fp-stamps-card-curve.patch` | 8 | `app`, `tests` | VER-S | `6ee206b70ac35cef911cdc08b0e16c474b2d68be1fd304fbd58ca33c76558fae` |
| `fp-stamps-quality.patch` | 9 | `shell`, `tests` | VER-S | `c005aa0b50963253bce927a6942e2795fbf80457a02c759ba30c4ff54c71a74f` |
| `fp-stamps-errors.patch` | 10 | `host`, `tests` | **C**, VER-S | `e1799f80a7a2f874fff35904b2958cbbeefac216268413cea06e4aced5c577ff` |
| `fp-stamps-recorder.patch` | 11 | `shell`, `tests` | VER-S | `5099e147d5cf782abc1954b784d84967c0334c7904ac4199173c12e9e884814d` |
| `fp-stamps-one-run.patch` | the cached run | `ui`, `tests` | VER-E | `93a8e92589870562879da506fc504526a74af3faa8fe993a355c447f480a3242` |

**Row 7: the build is taken as the chooser OPENS.** Of the other choosers, the run's CSV already took its text then; "Save a part" had the same fault and has the same mend. The two that open a file, Open and "Load a
part", act on the build there is when the file is chosen. That is what opening means and one Undo takes it back, so they are left. When the name is given: nothing changed but by the bake, as before; edited since, the file has it as
it was, becomes the document's, and what came since is unsaved; another build open, the one asked for is written, and the other keeps its own file. The status line says which. *Case:* one in `WindowStateTest.cpp`, all of these, an untitled build
among them. *Breaks:* seven, each red.

**Row 8.** GARAGE makes no curve of a file whose values are not its card's. It is passed over until the folder is read again, then asked for. *Case:* `GarageLibraryTest.cpp`, which waits for no curve. *Break:* red.

**Row 9.** The error is kept with the quality it was of, and said while that one is wanted. *Case:* `QualityErrorTest.cpp`, on a copy of `sim/` broken at the economy's rate, 1.3 s. *Breaks:* two, red.

**Row 10.** The predictor clears its error at a request. **The dyno's service had the same, and one more:** a run already replaced could give the newer one its error. *Cases:* `ServiceErrorTest.cpp`, two. *Breaks:* three, red. The last is met by
chance, over 60 tries; it was red the one time it was broken.

**Row 11: yes, there is a seam, with no sleep in the recorder.** `Recorder::Block` is `push()` in two halves, begun and written. The case holds one open while another thread stops: `stop()` does not return, the block is in its own
file, and the next file starts clean. It is also the mend: `stop()` slept 20 ms on trust and now waits for the block's end. The audio thread gains two atomic stores and a load, no wait and no lock. *Breaks:* two, red. Beside it, not filed: 150 quick takes against a
thread that never rests, clean under the thread and the address sanitizer, no file with another's sample.

**The cached run.** `ServiceDyno` refuses a run over one being made. *Case:* `build.dyno.one`.

**Run:** each patch's cases, breaks, lint. The whole tier and `asan` on the eleven together: running at the time of writing.

## Can cross

Cases: `tests/shell/app/StampsTest.cpp` in `fp-stamps-cases.patch`. Order: by what I judge a person would mind.

| # | Where | The sequence | What comes of it | How likely (JUDGEMENT but for the counts) | Whose |
|---|---|---|---|---|---|
| 1 | **TUNE's cells that still knock.** `ServiceBake::stillKnocking` hands out the last table *applied*, whatever build is open | Build A is baked with cells still knocking. Build B is opened, its tables current | **MADE, every time:** A's 64 cells are given for B. TUNE draws rings on B's table and says "N still knock" (READ, `TuneWorkspace.cpp:1404, 1475`) | Whenever a bake here left such cells and another current build is opened after it. How often a bake leaves any was not measured | `ui/app/host` |
| 2 | **The same, for the words.** `lastWasChecked()` is the last apply's | A's cached table is checked on this program. B is opened, current | **MADE, every time:** "calibration checked" said of B, which nobody checked | After an update with a cache. Words only | `ui/app/host` or C |
| 3 | **The bake's worker still speaks after it is given up.** `doing(Checking)`, `at()` and `keep()` write with no look at whether this bake is still wanted (`host/src/Bake.cpp`, `coordinator`) | The wait after an edit runs out and the worker starts. In its first moments the edit is undone, or a current build is opened: state Current. The worker then says Checking and stops | **MADE, 7 and 8 of 200:** the state stays Checking with nothing running, for 0.3 s watched, and READ until the next change of the build. **So the status never says Settled: `fp-settled`'s symptom from another cause** | Rare: a window of about 0.4 ms after the wait, 3 ms with a full cache of 256 (6 of 200). It needs a cached table for the same fields | **C** |
| 4 | **GARAGE's LOAD question, and its pilot's.** The yes is not tied to the build it was asked about | LOAD over unsaved changes asks. While it is open Claude changes a field. The person says LOAD | **MADE, both views:** Claude's change goes too. One Undo brings it back (MEASURED). The assistant's own `load_build` refuses here: it keeps the build's hash (`Tools.cpp:1048, 1079`) | Only with Claude at work while the question is open | `ui/views/garage` |
| 5 | **The answer waits for GARAGE to be shown.** It is read in GARAGE's own step, which runs only while GARAGE shows | LOAD is answered, and another workspace is shown before GARAGE's next frame | **MADE, both views:** nothing loads. Later, on going back to GARAGE, the build is replaced with no question, changes since then with it | One frame wide: the dialog holds the keys until it is answered. A stalled frame widens it | `ui/views/garage` |
| 6 | **The window's New, and a dropped file.** As 4 | "Discard them" is chosen after another change was made with the menu open | **MADE for New** (the drop is READ, the same code). Undo brings it back (MEASURED) | As 4 | `app` |
| 7 | **Save as.** The chooser's answer saves whatever is open by then | Save as for A. While the chooser is open another build is loaded. A name is given | **MADE:** the file named for A holds the other build | Only with Claude: a load over a clean build asks nobody | `app` |
| 8 | **GARAGE's card curves.** The curve is kept under the values read at the scan, but made of the file as it is when asked | A user's build is saved over between the two. Another file still holds the old values | **MADE:** the V6's curve shown on the V8's card, until the application closes | Rare: it needs an untouched copy, and a save GARAGE is not told of | `app` |
| 9 | **The engine's quality.** The error is not tied to the quality it was for | Economy is asked, then full again before it is made, and economy fails | **MADE** with a program broken on purpose: "quality not changed" is said while the quality asked for plays | Only if economy fails to compile, which would be a fault of its own | `shell/player` |
| 10 | **The predictor's error.** `PredictService::error()` is documented as the newest request's, and `request()` does not clear it | A build is refused; it is put right and asked again | **MADE in the service:** the new request carries the old error until its curve is in. The frame would take it as "no curve is coming" for the one idle frame | Not met today: the one refusal a build can cause is under `brake = "host"`, and the application uses "auto" | **C** |
| 11 | **The sound recorder.** A block copied before Stop can land after the next Start | The audio thread stalls inside `push()` for longer than Stop's 20 ms, and Start follows at once | **MADE, only with a sleep put into a copy of `push()`:** 256 frames of the old recording begin the new file. No case can hold it as the code stands | Needs a stall and two presses inside it | `shell/audio` |

**Can in the class, not in the application:** `ServiceDyno::startRun` with a run already being made and the asked one in the cache: the first run lands under the second's name. **MADE.** The DYNO page, the only
caller, refuses while a run is made (`DynoWorkspace.cpp:642`). The case is in the file too.

## Cannot cross

| Where | Where the mark is taken, and why it holds |
|---|---|
| `ServiceDyno`'s curve (`predictedFor`) | Taken at the request with its number, and a curve with another number is dropped. Coarse and refined curves carry the same number |
| "Before" the last edit (`BeforeCurve`) | Told at the request, and told of arrivals only after that check |
| DYNO's current card in GARAGE | Shown only while `predictedFor()` is the document's hash |
| GARAGE's card curves, one request against another | One is out at a time, with its number. A card given up early sets a new one |
| The bake's result | Applied only if its key is the build's key now, cam and spark each. The worker drops a result asked over or set aside |
| The bake's stale and set-aside words | Worked out again at every change of the build, never carried |
| The document's clean mark over a bake | Moves only if the mark is the hash just before that write |
| The assistant's status and `wait_seconds` | One look at one frame: the build, `waitingOn` and the answer are of that frame. It says what `waitingOn` says, so row 3 reaches it |
| The assistant's `load_build`, curves and runs | The hash is checked after the answer. A curve or run is made of a copy inside the call that asked |
| The frame's questions | Each carries its own answer. A second waits its turn, and a withdrawn one is answered no |
| The close question | It is about the window, not the build |
| The dyno page's pending run | One at a time by the page's own rule, and its limit is given only to the run of its name |
| The dyno service (`DynoService`) | The key is checked at the end, and an untaken curve is dropped at a new request |
| Undo's bursts across a page made again | Each gesture's scope ends its own numbered level only |
| The inspector's action remade on the next tick | One tick, found again by name, and nothing if it is gone |
| The frame-time recorder | The renderer's stamps are matched to a frame by time, inside that frame's own span |
| The quality itself, and the scope's copies | The one wanted is compared again at each frame. The newest block replaces, nothing is attributed |
| Driving input (a gear asked by key) | The gear is compared with the one engaged at every tick, and any other shift ends it |

## Found beside it, not the same mistake

**A dyno run that fails never ends.** `ServiceDyno` never reads its runner's error, so `running()` stays true: MEASURED 15 s with a run made to fail by asking for a value the program lacks. DYNO would say
RUN IN PROGRESS and refuse another until Stop. In the application a run fails if the engine trips the host's guard on the dyno (READ, `Dyno.cpp:437, 619`). No case is filed; `ui/app/host`.

## The patch

`fp-stamps-cases.patch`, sha256 `82886e3053a2d5705ead8ded6463155239f1b9028b8751ba633a392399c08da5`: tests only, twelve cases, **every one red on today's code, by design**. It must not land as it is: each case goes in with its row's mend, and
the file's tags then need a place in the test groups. It applies to the tip alone and over `fp-settled`. Lint ok. Row 3's case takes about 20 s and catches the fault by chance, some 7 times in 200 tries; the
mend's owner should want a surer one.
