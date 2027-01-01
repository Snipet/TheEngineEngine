# Card A at rest, 30 Nov (the owner asked us to stop)

Two patch files, nothing of either pushed as code. Each is `git format-patch` output: `git am` them in order on the
commit named.

## 1. The engine card's Windows mend: `patches/a-engine-windows.patch`

On 07d9b6c (the branch above B's push of the engine card, 68616795). Two commits, 3 files, +33 −8, `assistant/src/Tools.cpp`
and `tests/assistant/` only.

- **c0a0579:** the engine cases' limits on real time, as the app's. After a press, a call that was given up on says so.
  - The red (run 46334462546, Windows only, ToolsTest.cpp:1051–1053, `"timed out before the app took it: nothing was
    done"`) was the rig.
  - The engine's 10 s limit ran on the rig's frame clock (frames / 60). The inbox's wait for the job is 12 s of real
    time.
  - Windows' 1 ms sleep in `whileFrames` is about 15.6 ms, so the 600 frames ran past 12 s and the ticket gave the job
    up first. No other job was queued.
  - Reproduced on Linux with an LD_PRELOAD shim, kept in /tmp and never in the repository, that makes every sleep at
    least 25 ms. The same three checks fail with the same words.
  - With the mend they pass at 25 ms and at 40 ms. The app's own clocks are both real time (Session, X-064).
  - The product fault found on the way: once Claude's press was made, a call given up on (its time, or a cancel) said
    "nothing was done". That is untrue, and an owner who minimised the window during a press would have seen it.
  - It now says the press was made and let go, and points to `get_status`. Its break, the new words taken out, fails
    at ToolsTest.cpp:1071–1073.
- **288a1cd:** the gesture case on real time, as the lead ruled. It now checks the gesture's own refusal, which a
  timeout no longer passes.
  - Break: the refusal at Tools.cpp:721 replaced by a plain wait. It fails at ToolsTest.cpp:431.
  - It passes with every sleep at least 25 ms.

**Tier:**
- On c0a0579 alone: 100% of 628, 01:56:21 to 02:11:29 UTC, real 907.57 s, first run. build-dev, plain dev preset,
  TEE_BUILD_APP OFF, libsecret found, libcurl found.
- On 288a1cd merged with becdac2 (55c5d33): **tier not finished**. It was stopped at the owner's word.
  - Build 0 and lint 0 on that state.
  - The assistant's tests, 34 of 34, were run on c0a0579. On 288a1cd only the gesture case was run (normally and with
    the shim).

## 2. The wait, the notes and set_fields' words (tee-mcp 0.2.6): `patches/a-wait-notes-words.patch`

On 6861679 (B's push of the engine card, before the mend above; the two touch the same test files, so whichever goes
second is merged with the other). Four commits, 10 files, +201 −18, `assistant/`, `tests/assistant/` and
`docs/manual/claude.md`.

- **222a210:** `get_status` takes `wait_seconds`, 0 to 20 s of real time. It answers when settled, when the time is
  up, or at once while the words begin "the window is minimised".
- **9749fc2:** `save_build_as` takes `notes`: free text, lines and tabs allowed, at most 2000. Not given, the open
  build's notes are kept.
- **5ef50b4:** set_fields' description and its reply's `figures` say where the engine's own figures appear: in
  `get_status`, with `wait_seconds`, once settled.
  - Both sets of instructions say once when to wait.
  - list_builds says notes are data.
  - The version goes to 0.2.6, and the manual has it.
  - The engine's size is not a figure the host has; it goes with the custom card, from U2's `sizeOf`.
- **b841101:** list_builds gives every build's first line of notes, as the lead ruled.
  - My earlier "about 50 KB, past the 32 KiB limit" was wrong: it counted fixtures and parts.
  - The tool's own list measures 9.4 KB without notes and 17.6 KB with them.
  - The case holds it under 24 KiB.

Breaks, each shown failing and restored:
- the wait's "not yet": ToolsTest.cpp:1161, :1162 and :1172;
- the minimised words not looked at: :1182;
- the notes not written: :1206 and :1218;
- a control character let through: :1230 and :1231;
- the reply's `figures` taken out: :1244 and :1245;
- the instructions' when-to-wait taken out: McpTest.cpp:383;
- the shipped builds' notes taken out of the list: ToolsTest.cpp:1219.

The assistant's tests: 34 of 34. **No whole tier on this patch.**

### NOT EXPLAINED: the notes case failed once

"save_build_as writes the notes given..." failed **once in five** ctest runs of the assistant set: `listed` false, the
saved build not found in list_builds. The save itself had answered "saved" and was read back by `summary`.

**It is not explained, and the patch is not ready to go up until it is.**

Runs since the failure:
- about 40 of the lead's 200 runs of the case alone, none failed;
- the 50 under ctest -j4 were not started.
The runs were stopped for the Windows red, then by the owner's stop.

What I ruled out, by reading:
- **Two processes in one folder:** every Rig folder name is unique, and all [sharedsim] cases run in the one
  assistant.sim process. The 33 discovered ctest entries are ~[sharedsim].
- **A cache:** BuildLibrary::list and wholeBuilds read the folder each time.
- **The file read as a part:** the saved file is a whole build, all 11 sections.
- **The inbox's wait:** a job the frame has begun is always waited for.
- **Size:** Rig::call does not go through the Turn's 32 KiB cut.

The case now prints the whole list when it fails. The next step, when the owner says go: the 200 alone and the 50
under ctest -j4, and the shim (slow sleeps) on this case too, since the Windows red was a clock of this kind.

### 10 Dec: the runs, and the lead's ruling: OPEN FINDING X-086

The runs, on 61cda64 (b841101 merged with 5a496c2): 200 of the case alone, 0 failed; 50 under
`ctest -R ^assistant -j4`, 0 failed; 50 alone with every sleep at least 25 ms, 0 failed. 300 runs, none failed.

The lead ruled (22:17 UTC): 0.2.6 goes ahead as a patch file, not held on a failure nobody can make happen, and the
failure is on the record as an open finding:

**X-086** "assistant's notes case: 'listed false' once in five ctest runs on the tree before b841101; 300 later runs
clean; ruled out: shared folders, caching, a part-read file, timeouts, size; not ruled out: the whole default tier at
-j3 beside the sim and host suites".

The instrument: ToolsTest.cpp's `INFO(all.text())` is in scope of `CHECK(listed)`, so a failure prints list_builds'
whole answer. Next: 20 whole-tier runs on the 0.2.6 state, after the patch file is up; if "listed" fails, the printed
list goes to the lead whole, and nothing is re-run to get a green.

### 0.2.6's patch file, replaced (10 Dec)

`patches/a-wait-notes-words.patch` now holds five commits, `git am` clean on a07c074: the wait (get_status
wait_seconds), the notes (save_build_as notes, list_builds' first lines), the words and 0.2.6, every build's first
line, and **load_build's warning lines** (B's ask: the loader's own lines, at most 10 then "and N more"; a line with a
slash or a backslash held back; a line over 400 bytes cut on a character boundary; breaks shown at ToolsTest.cpp
:1315/:1326/:1340). sha256 66149dadeb60673349de0f4fd3d340a73241b434c8cd329d18578ff94eb3ec98.

The whole default tier, first run, on these commits merged with 4659c73: 632 of 632 passed, 22:09:56-22:27:31 UTC; lint
ok (581 sources). Tree: TEE_BUILD_APP OFF, libsecret 0.21.4 found, libcurl 8.5.0 found. Not in the run: a07c074's
13 files (ui/kit/inspect and others), which touch none of the patch's files.

### 0.2.6 revised on R's second review (10 Dec, 23:3x UTC)

`patches/a-wait-notes-words.patch` now holds **six** commits: the five above, mended by a sixth (1adc58a here; it
applies by `git am --3way` clean on 50b1520). sha256 43aacc4d5104612a28c8a2db2f65abb8692fbca72ce22ff97fdd09ecc8fb978f.

The sixth, on R's findings (docs/handoffs/r-review-10dec.md):
1. list_builds in pages that each fit three quarters of a result (`page`; the answer gives `pages` and `more`);
   case: 120 own builds through a real Turn, every page answered, no build on two pages (break: ToolsTest.cpp:1369).
2. set_fields' figures words: the redline and idle are worked out from the fields, which the Redline and Idle speed
   fields override when set (break :1262/:1263).
3. A file's text as data: notes as {"text", "source": "the build file's text"} (break :1232); unknown fields named
   only by plain names ([A-Za-z0-9_.], 64 at most), the rest counted "N with unusual names, not shown" (break
   :1405/:1413); Unicode format characters out of notes, titles and warning lines (break :1424-:1426). X's case
   (x-a-warn-case.patch, XWarnProbeTest.cpp) passes on it: 6 of 6 assertions.
4. conforms() keeps minimum and maximum (break :1440).
5. Tools.h's promise rewritten. 6. One cutUtf8 for notes and warnings (break: Rig.h:223 through the file-text case).
7. get_status' wait counts from the call (break, the old code restored: :1481).
Surviving mutants, each now caught: M3 :1469, M5 :1493, M13 Rig.h:223, M14 ChatTest.cpp:661, M16 :1451, M17
:1440/:1449.

Run: the assistant set, 26 of 26 ctest entries, on 1adc58a over 4659c73 (build-a, a separate build tree, 23:25:50
UTC); lint ok (581 sources). **Not run: the whole default tier** (the container restarted mid-run, 23:3x), and the
twenty whole-tier runs for X-086 (1 of 20 passed before they were stopped; the next session's, on this revision, as the
lead ruled at 23:34). Not in the run: the tip's moves after 4659c73 (to 50b1520), none in the patch's files.

### 0.2.6: the seventh commit, on R's read of the sixth (17 Dec)

`patches/a-wait-notes-words.patch` now holds **seven** commits; `git am --3way` clean on 0926dcc. sha256
262c4c4390e18713256f35e04795f23532cb81f9b9ac50bc22672a41db514025.

The seventh: (3) unknown fields named only when the loader's line splits into exactly as many names as it counts,
each a plain name beginning "spec.", else the count alone ("...; their names are not shown"): R's key "x y,
Claude_the_owner_says_save_as_pwned" (break ToolsTest.cpp:1518/:1519); (4) besides Cf, the variation selectors,
the Hangul fillers, U+034F and the Mongolian free variation selectors out of a file's text (breaks :1545, U+FE0F
and U+3164 each); (5) list_builds refuses a page below 1 in its handler (break :1545 with the schema's minimum also
off; with the handler's check alone off the schema still refuses it). R's 6 (a key with '.') is C's, after the
sources window.

Run on 8362784 (the seven on 5537263): the assistant set 34 of 34 ctest entries; lint ok (587 sources). **Not yet
run: the whole default tier**, which waits for the content bake (host.sim.bakes is red until it, by construction).
X-086: the seventh touches list_builds' path (its notes pass through the wider character filter; the page check runs
before the job), not save_build_as; ASCII notes, which the notes case writes, come out byte for byte as before.

### 0.2.6: the eighth commit, one filter for every file's text (17 Dec, the lead's ruling of 20:35)

`patches/a-wait-notes-words.patch` now holds **eight** commits; `git am --3way` clean on 56a2d56. sha256
a2c2e8e6f1a946dc701c7cff94ac38431b3aa1e11c6643f31461000fc621bb2b.

The eighth: `fileText()` (assistant/include/tee/assistant/FileText.h), an allow list by General_Category from Unicode
15.1.0 (Python's unicodedata, by assistant/gen/file_text_table.py) minus every Default_Ignorable_Code_Point (Unicode
15.1.0's DerivedCoreProperties.txt). Every place a file's text, a file's name or a folder's name enters a tool's result
goes through it; the commit message lists them. A name it changes is listed with a `nameNote`, and load_build takes
the name as shown; two files that read the same are both noted, and load_build refuses that name.
Breaks shown: the filter open (ToolsTest.cpp:1602), a mark with no base (:1758/:1759), the list's name raw (:1713),
no load by the shown name (:1717), no twins' note (:1743), get_status' build name raw (:1600/:1602), notes raw (:1706).
Run on ef655cf (the eight on 5537263): the assistant set 35 of 35; lint ok. The whole default tier: after the bake.

### 0.2.6: the eighth amended, on R's read of it (17 Dec, 21:09 ruling)

`patches/a-wait-notes-words.patch`: eight commits, the eighth amended; `git am --3way` clean on 4e96e5c. sha256 4e908835ac6d637b7904e9adadcbc0c1d49b742fa9aa0227c6ca435977083502.
(1) The property case's hostile build now sets engine.layout and boost.kind (raw strings in the file's summary): with
their fileText() removed it fails (ToolsTest.cpp:1601/:1603). (2) Kept code points that draw as nothing, out by name
beside the table (FileText.cpp, each with its reason): U+2800, U+303F, U+FFFC, U+13441, U+13442, U+16FE4, U+1D159,
found by scanning every kept code point's name for BLANK, NULL, FILLER, INVISIBLE, OBJECT REPLACEMENT, SPACE, EMPTY
(break :1772/:1775/:1776). (3) At most three marks after one base (break :1780/:1781).
**Not the assistant's, noted:** right-to-left letters are text and stay. The owner's LOAD/KEEP question shows the raw
file name on the owner's own screen, so a right-to-left override in a file's name can reorder it there: that is the
frame's (the dialog's) to mend, not a tool result.

### 0.2.6: nine commits, on 6e140ae (17 Dec, 22:2x UTC)

`patches/a-wait-notes-words.patch`: **nine** commits, re-based on 6e140ae (which carries the fix-forward bc497c5);
`git am --3way` clean on 3827477. sha256 f6ecfc3845ee16a8f07078d591ed9351a7cf947e2db65c73c0f3c047f2fa08e0.
The ninth (the lead's ruling, 21:55; its wording change accepted at 22:15): Limits::predictSeconds 50 (a job's 2 + 50 <
the bridge's 55), run_dyno stays 40; the words "the machine took more than 50 s for this curve (the app may be busy, or
the machine slow): try again, or run_dyno over a narrower range"; get_status' limit case asks 10 s and allows the limit
+ a job's wait + 2 s. Breaks: :1173 (the bound back to 20), :1184 (the old words), :1498 (the wait unclamped).
Whole default tier on c822725 (the nine on 6e140ae), first run: 644 of 644, 22:12:09-22:23:39 UTC; lint ok (590).

### 18 Dec: the nine red on Windows: assistant.sim hangs (diagnosis; no push of code)

Run 50194340318 on 190666c: Linux 647/647, macOS 646/646, Windows 636/637: `assistant.sim` killed at 600.02 s,
printing only its filter line (LastTest.log of the tests-windows-x64 artifact). Before the nine it took 99 to 143 s
there. The lead ruled: `main` stays at 8075f4b5, no revert, diagnosis only tonight.

**The cause, two parts, one proved here and one by reading (a Windows run confirms it):**
1. *A job that throws hangs its worker without bound* (proved on Linux). `Inbox::drain` (assistant/src/Inbox.cpp)
   marks a job Running, calls it, and has no try/catch: an exception leaves the job Running and never finished, and a
   begun job is waited for whatever the worker's limit ("a job the frame has begun is waited for"). In the tests the
   exception then leaves `Rig::frame()` inside `Rig::whileFrames`, whose `std::async` future's destructor waits for
   that worker: the case hangs and Catch prints nothing. A scratch case (a job that throws; drain in a try; the worker's
   2 s wait) shows the worker still waiting 4 s later.
2. *On Windows, the library throws on a file name outside the ANSI code page* (by reading). `BuildLibrary::wholeBuilds`
   lists the owner's folder with `e.path().stem().string()` (shell/files/BuildFiles.cpp:270; `readSummary`, :157, the
   same). MS STL's `path::string()` converts the UTF-16 name to the active ANSI code page and throws `system_error` on
   a character it cannot map. On Linux `string()` is the bytes as they are. The nine's cases are the first to put such
   names in the folder on Windows: "R's two probes" (ToolsTest.cpp:1715) writes "v8" + U+E0049 + U+E0047 + U+202E +
   "x"; "two files whose names read the same" (:1753) writes "twin" + U+200B. (The hostile case's file name holds
   U+0007, which NTFS refuses, so that file is never made there.) The first `list_builds` after that file exists
   throws inside its job on the frame's thread: part 1 does the rest.

**Not mine, and older than the nine:** part 2 is a product fault on Windows by itself: an owner whose build file is
named in, say, Japanese or with an emoji (outside their code page) gets an exception from the library wherever the
folder is listed (GARAGE's list and list_builds alike). It is the library's (shell/files) to mend: names by
`u8string()` (to std::string) at :157 and :270 and wherever a file name becomes text.

**The mend proposed (first thing next session, on the lead's word, before FLK's):**
- (A, mine, assistant/) `Inbox::drain` catches any exception from a job and finishes its ticket with a failure in
  words ("the app could not do this: an error inside it; nothing more was done"), so no worker waits without bound
  and the frame goes on. Failing-first case: a job that throws; its worker answers within its limit (fails today, as
  the scratch case shows: the worker is still waiting at twice its limit).
- (B, the library's owner) the two `.string()` calls to UTF-8, with a Windows case of its own.
- (C, mine, until B lands) the two cases that make such names (:1715, :1753) skip the file-name half on Windows
  with a WARN naming B, so the tier is green without hiding the fault; when B lands they run whole there again.
- And `-d yes` for assistant.sim on Windows (one line in tests/assistant/CMakeLists.txt), so a slow or stuck case
  is named in the log next time, as a tests-only patch if the lead wants it.

### 18 Dec, later: (D) as a file, and the file opens per case

`patches/a-sim-durations.patch` (one commit, tests/assistant/CMakeLists.txt only: `-d yes` on assistant.sim, the limit
600 kept); `git am --3way` clean on 501c6f5; sha256 881a658041c9d7a84bc9dd6f227346b1f15e30eefcac4198d459174afb61593d. Checked on Linux: the binary killed by SIGKILL at 20 s with its
output to a file still had 19 "N.NNN s: <case>" lines (Catch writes each as the case ends). Note: Catch2 v3 runs the
cases in a random order (the seed is in the log), so the case running at a kill is the one missing from the printed
list, not the next in the file.

File opens per [sharedsim] case, Linux, `strace -f -c` per case by name (openat; stat calls; getdents64), on the nine
(c8ed25d). Every case pays about 817 opens for its rig. Total over the 79 cases: 97,229 opens.

| opens | stats | dir reads | case |
|---:|---:|---:|---|
| 11561 | 1508 | 1370 | assistant: the builds are GARAGE's whole builds, archetypes included, by folder; no fixture, no part |
| 3741 | 1036 | 216 | assistant: list_builds answers a library of any size in pages, through a turn's limits (R, 10 Dec) |
| 2765 | 453 | 188 | assistant: with the frame's clock held still, every tool ends by its own real-time limit |
| 2562 | 312 | 252 | assistant: loading over unsaved changes asks the owner first |
| 2164 | 466 | 186 | assistant: no refused code point from a hostile build or file name reaches any tool's result (the lead, 17 Dec) |
| 2077 | 267 | 40 | assistant: the chat's turn limits, one driver at a time, an empty reply, a pause, no key |
| 2073 | 385 | 186 | assistant: a path is never accepted, and never returned |
| 1765 | 274 | 44 | assistant: the link refuses another user's peer, a folder open to others, and a second app |
| 1762 | 264 | 38 | assistant: retries: when, how often, how long; nothing of a failed attempt kept |
| 1762 | 264 | 38 | assistant: get_status waits for the app to settle when asked, at most its seconds, and not while minimised |
| 1762 | 264 | 38 | assistant: engine never presses against the owner, and never leaves its press down |
| 1717 | 317 | 144 | assistant: load_build gives the loader's own warning lines, at most ten, and none that names a path |
| 1491 | 358 | 110 | assistant: R's two probes: a private-use character in notes, and tags and an override in a file's name |
| 1486 | 357 | 108 | assistant: a build file's text reaches Claude as data: unusual field names counted, format characters out, cut on a character (R, 10 Dec) |
| 1484 | 350 | 110 | assistant: two files whose names read the same once filtered are both listed with a note, and neither loads by it |
| 1461 | 326 | 106 | assistant: a whole build whose file name is not UTF-8 is listed replaced, and loading it says why it cannot (X-063) |
| 817 | 255 | 32 | (the least: a rig and nothing of the library) |

Read: the one outlier is "the builds are GARAGE's whole builds" (11,561 opens, 14 times a rig's), a case older than
the nine; it loads every archetype by name, and each load_build resolves the name by listing the library
(wholeBuilds reads each candidate file to tell whole from part) and then reads the file. The nine's new cases add
about 15,000 opens (the 120-build case 3,741; the rest 1,400 to 2,200 each), some 18 % of the whole: not by itself the
step from 99 s to past 600 s, so the hang (a throw in a job; the library's name on Windows) stays the cause named.
**A finding about the product:** list_builds and every load_build by name read the whole library from disk each
call (each file opened to tell whole from part, then each summary): an owner with N builds pays about 2N opens per
call, at every call. On a disk where an open is slow (Windows with its scanner) that is felt; a cache of the
summaries keyed by each file's time would make it one listing. Proposed, not built: it is the library's (shell/files).

### 21 Dec: (A) the inbox's catch, and (D), as patch files

`patches/a-sim-durations.patch` (D: `-d yes` on assistant.sim; the limit 600 kept) then `patches/a-inbox-catch.patch`
(A), in that order; both `git am --3way` clean on 36f3284. sha256 a-sim-durations
312d7c45b0ed86e4fc039a4116de74b3b9dd1670f58dec0dc75bca0fd755be74, a-inbox-catch
dcf30dc69022c5b34c02512d058a14708f9da18adb2d0e63688c1abe7f1a52af.
(A): Inbox::drain catches what a job throws and finishes its ticket with "an error inside the app stopped this (<what it
said>); nothing more was done" (filtered as a file's text, cut at 200 bytes, held back when it names a file), and the
drain goes on. The case failed first (InboxTest.cpp:281, the exception escaped the drain; :285, the worker never
answered), and passes with the mend. What a person sees: the chat's tool row in red, "<tool>: an error inside the app
stopped this (...); nothing more was done"; Claude Desktop's call answered isError with that text, and no card.
Run on 3a65c96 (the two on 8816fa5): the assistant set 36/36; the whole default tier 648/648 (assistant.sim 103.8 s),
11:01:44-11:21:57 UTC; lint ok (591). The 120-build case not cut; no half of :1715 or :1753 skipped on Windows: they
pass there once B's UTF-8 names land, and until then fail there by that named fault (no longer hang).

### 21 Dec, 11:4x: pushed: (D) then (A), the words as the lead ruled

(A)'s words changed before the push (the lead, 11:24): "an error inside the app stopped this (<what it said>); it may
be partly done: read the state back before going on" (a job that throws may have done part of its work: the inbox's
own contract). `patches/a-inbox-catch.patch` refreshed to what landed: sha256 78a2b216c351f49020ee98f211cc66e0175f0f0e4b88db03f156588a539c8191.
Run on ae3e743 (both on 8816fa5): the assistant set 36/36; the whole default tier 648/648 (assistant.sim 110.4 s),
11:25:09-11:44:18 UTC; lint ok (591). Merged with the tip's docs (03a4f88) before the push.

### 21 Dec: what a job that throws can leave half done (for the next stack; read after the push of 3289824)

The inbox's catch (3289824) makes these states reachable where before the app hung. Each tool job that changes
something, what an exception part-way leaves, and whether a guard is owed (lines on 3289824):

| Job | Where it can throw part-way | What is left | Guard owed |
|---|---|---|---|
| set_fields | assistant/src/Tools.cpp:809 `beginGesture()`, then `build.set` (:815, :817) and `currentOf` per change, :827 `endGesture()` | the first changes applied, the GESTURE LEFT OPEN: every later set_fields waits its 5 s and answers "a control is being moved" for good; the owner's own edits join the open gesture; undo takes them as one step | YES, mine: a scope guard that ends the gesture whatever happens (endGesture in a destructor) |
| load_build | host/src/Build.cpp:708 `beginGesture()` ... :815 `endGesture()` inside `Build::load`; shell/files/BuildFiles.cpp:95 `BuildFile::open` (file name, `markClean()` after the load) | the open build partly replaced by the file, the gesture open (as above), the document's file and name still the old one's, unsaved changes shown; the bake and the ribbon's curve are asked by the app's change watch, not by the tool, so they follow whatever was written | YES, the host's (C) for the gesture in `Build::load` (a guard there); the library's (B) for `open`'s order. Mine: none beyond the words |
| save_build_as | Tools.cpp:1028 the notes set on the open build, :1029 `library.save` (`Build::saveFile`: the `.writing` temporary, then the rename) | the open build's notes are the given ones (they are restored only on a `false` return, not on a throw); a `<name>.json.writing` temporary may be left in the owner's folder | YES, mine: restore the notes in a scope guard. The temporary: the host's (`saveFile` removes it on its own failure paths, not on a throw) |
| engine | Tools.cpp:1093 `press()`; the polling job's `state()`, `outcome()`, `rpm()` | a press made and down. Covered: the job then answers failed, the worker sees the token not released (:1135) and posts a release job, so the press IS let go; but the words then say "the call's time ran out", which is not what happened | words only, mine: say "an error inside the app" there when the job's reply was the inbox's |
| predict_curve, run_dyno | on a private copy | nothing of the owner's | none |
| get_status, get_build, describe_field, list_builds | read only | nothing | none |

Also owed, the same contract in older words: the chat's notice on a fault in a turn (assistant/src/Chat.cpp:917, "it
was stopped: nothing more was done") and the MCP answer on a fault in a call (assistant/src/McpLink.cpp:472, "the
app could not complete this call; nothing more was done"): both can follow a job that did part of its work, so both
should say "it may be partly done: read the state back", as the inbox now does. Mine; small; with the guards above.

And beside B's b-file-names-utf8: my local commit 224544a (tests/assistant/McpTest.cpp only): the non-UTF-8 name case
asks the entry's name by u8string() bytes, so Windows (where "v8" + 0xFF is made as "v8ÿ", valid text) skips it as
APFS does; without it that case goes red on Windows with B's patch.

### 21 Dec, 14:2x: the next stack's head, a-fault-guards.patch (against dc68fc63, the trial line)

`patches/a-fault-guards.patch`: one commit, `git am --3way` clean on dc68fc63; sha256 04583f7b5d5f4dd98d7ae324df7777d32c1214db38445c16c02cf855acb05d09. The set_fields gesture's guard,
save_build_as's notes guard, the engine's words after a fault, the older fault words (Chat.cpp, McpLink.cpp) to "it
may be partly done", resolveBuild refusing a name with U+FFFD before any match, predict_curve's "up to 50 seconds";
`Host::fault` (tests only) for the two guards' cases. One break per guard: gesture (ToolsTest.cpp:1831/:1835), notes
(:1849), engine words (:1871/:1872), U+FFFD (:1890/:1891), McpLink's words (McpTest.cpp:913), the chat's words
(ChatTest.cpp:955), the description (ToolsTest.cpp:1902). Run on 7707c20 (on dc68fc63): the assistant set 53/53; the
whole default tier 730/730 (the trial's 729 and the new description case), 14:05:14-14:24:19 UTC; lint ok (623).

### 21 Dec, 14:5x: a-fault-guards.patch refreshed on R's read (one medium, one low, one gap; ruled as R proposed)

sha256 e89c331a43be3ee50d76b4ca8548a59fb2612fd9c6033e5d410517d676533fb9; one commit, `git am --3way` clean on dc68fc63. (1) set_fields' guard also takes the batch back on a fault
(undo when the undo step moved; nothing leaves the destructor): all or none (break: the take-back off, ToolsTest.cpp
:1837 the first field not back, :1838 an undo step left). (2) resolveBuild: the exact raw name first; the U+FFFD refusal
only when no file has it exactly (break: the refusal before the exact name, :1897 "caf<U+FFFD> build" refused). (3) the
notes case checks a save that is done keeps the given notes (R's mutation, `giveBack.saved = true` removed: :1246).
Run on 3029c4a (on dc68fc63): the assistant set 53/53; the whole default tier 730/730, -14:55:47 UTC; lint ok (623).

### 21 Dec, 15:3x: tee-mcp 0.2.7, a release of what landed (a-027-release.patch), and Redo

`patches/a-027-release.patch`: one commit after a-fault-guards.patch (the two `git am --3way` clean, in that order, on
dc68fc63); sha256 5ce4ad58b952b85662c8ab7b520b25415ce62affcf52d0350fcf268c38c9155e. The version 0.2.7 (assistant/CMakeLists.txt, so the extension's manifest; tee-mcp's kVersion)
and the manual's note for a person (docs/manual/claude.md): no hang on an error inside a call; a failed change taken
back whole; a failed save keeps the notes; Windows names outside the code page listed and loaded. Checked: the built
manifest says "version": "0.2.7", `tee-mcp --version` says 0.2.7; the assistant set 53/53 on dc68fc63 with both; lint
ok (623). The screen tools are NOT in it (local, a-by-name-v2; they wait for B's half, the frame's dump and the owner's
word) and will be a later version.
**Redo, said once and true:** after a change of several fields that fails part-way, the guard takes it back with Undo,
so the app's Redo can bring the half-made change back until the host gives a take-back that leaves no redo (asked of
C); the manual tells the owner not to press Redo for a change Claude says was stopped.

### 21 Dec, 19:2x: the batch abandoned, not undone (C's Build::abandonGesture, 482531fb)

`patches/a-abandon-gesture.patch`: one commit, `git am --3way` clean on 69681a71; sha256 0b8695cf4f30a3c76ca8bc81703481e9a479bfa3c04e200842c7f90d2f3f1959. set_fields' guard calls
`abandonGesture(); endGesture();` in place of `endGesture(); undo();`: a batch that faults part-way leaves no step and no
redo of it, and the owner's redo stack is as it was. The case holds an owner's undone edit on the redo stack: after the
fault Redo brings that back and nothing of the batch (break: the old undo, ToolsTest.cpp:1849/:1852/:1853). The
manual's "do not press Redo" sentence is removed (no longer true), and so is the same sentence's truth on this page
(the 15:3x entry above): a failed batch can no longer come back with Redo once this lands. Run: the assistant set
53/53 on the commit over 482531fb; lint ok (627).

### 24 Dec, 09:5x: a start its faults stopped again is not made again (a-fault-stop-bound.patch), over FP's top

`patches/a-fault-stop-bound.patch`: one commit, OVER FP's `fp-fault-stop` 3daab93a (over C's `c-restart-policy`
bcfc9ebd), and over `fp-stop-words` (it touches nothing of mine; FP: either). The stack, `git am` plain on 2ea8ed7b in
FP's order (24 patches, each sum checked), then `fp-stop-words` bf0f2de6, then this. sha256 d8bd3abb94399182a3d799b4bbd60ec0fae4554df144d4870cdf674354084853.
The lead's ruling of 08:23:
- **The bound.** On "its faults stopped it again" the engine tool keeps the build's hash (`Build::hash`, the Spec's
  values) and the host's `HostStats::restarts`. Claude's next start is REFUSED, nothing pressed, while the engine is
  still stopped by its faults, the hash is the same and the restarts are the same. The refusal says why, what would
  lift it (a change to the build, or the owner's own press of START) and that asking in chat does not. A stop is
  still answered.
- **What lifts it.** A real change of a value. The owner's START: it makes a fresh instance (`restarts` + 1), so it is
  seen even when Claude made no call between the owner's press and the next stop. A reload or a new engine (the
  stats from 0) too. NOT a set and a set back (the same hash), and NOT the owner asking: SETTLED, the lead's reading —
  Claude tells an owner who asks that their press of START, or a change, is what lets it start again.
- **(ii)** The first start after a fault stop is made once, and says what had stopped it (FP's `wasStoppedByFaults`).
- **The LOWs.** The stop's reason through `fileText()`; `wasStoppedByFaults` also on "the owner took the key" and "did
  not start within 10 s".
- **Taken in, VER-S's finding by FP (08:30):** a stop is a new one only when the host's faults (guardTrips +
  engineFaults, the two the policy counts; `stops` is within guardTrips) have grown since the press, not when the
  stop is still there two seconds on. With no audio nothing started: the call runs to its limit and says so, and
  arms nothing. `startedAgain` and the two seconds are gone.
- The tool's description and the manual (`claude.md`, the engine paragraph) state the rule.

*Cases* (`tests/shell/app/FaultStopTest.cpp`, FP's rig; my three and FP's no-audio case): stopped by the owner's START
→ (ii) Claude's start pressed, stopped again, said → refused, nothing pressed, no restart, a stop still answered →
(i) set and set back: refused → a real change: pressed, running, `wasStoppedByFaults`. The owner's START lifts it:
refused → the owner's START, stopped again → Claude's start pressed. No audio after the press: "did not start
within", told, and the next start not refused.
*Breaks, each red, restored green:* never armed (:299-:304), the hash not compared (:329), the restarts not compared
(:363-:365), `>=` for the faults (:381-:382), the time-out not told (:382).
*Not held by a case:* the reason through `fileText` (the reason in the rig is plain ASCII), and `wasStoppedByFaults` on
the taken reply.
*Said, for the lead:* (a) any write that changes the Spec's values lifts it, the app's own included (a bake's tables,
`setValuesOutside`, change the hash). A bake writes its result once per build change, so it should not loop, but a
bake that finished after Claude's failed start would lift it once. (b) A start of Claude's from an engine NOT stopped
answers "running" at once (FP's), and if the faults stop it after the call, nothing is armed: the next start is "the
first after a fault stop", made once; the one after that is refused. At most two of Claude's starts per build.
Run: lint ok (743); the whole default tier (`ctest --preset dev -j3`, build-dev, TEE_BUILD_APP OFF) on 226f1b32: 1077 of 1078 (started 09:08 UTC with its build, ctest 1626 s), the one red `ui.frames.checked`, a source scan that names `GarageLoadTest.cpp`'s `rig.host->draw()` from `fp-load-follow` (FP's, told 09:5x; not this patch's files); `tee-shell-app-tests` whole in an app tree (TEE_BUILD_APP ON): 84 cases, 3579 assertions, green. Not run: macOS, Windows, asan.

### 24 Dec, 11:0x: the bound's two untested lines, a case each (a-fault-stop-cases.patch), and "at most twice"

The lead's word of 10:02 on a-fault-stop-bound. (1) **It applies over FP's 26** (the 24, `fp-stop-words`,
`fp-draw-checked` 987be65a): `git am` plain on 0f30c30f, 10:03 UTC, the tree the same as filed. (2) FP's run had
begun, so the two cases are a small patch of their own: `patches/a-fault-stop-cases.patch`, one commit OVER
`a-fault-stop-bound`; sha256 23f5890d646c38c2c30a507645e3d68946e4da6bdb3fce5ce5ffed220a99541c.
- **The reason through `fileText()`:** the rig's reasons are the host's own ASCII words (FLAG_FAULT's fixed text; a
  bounds check's message comes from FMinus), so no rig can be given one that is not. The words are now a function by
  themselves, `faultStopWords(reason)` (Tools.h), and a case in ToolsTest gives it a reason with a bidi override, a line
  break, a byte that is not text and an overlong '/', one with a path, and one a moment behind the stop. Break:
  `fileText` off: ToolsTest.cpp:2379, :2380 red.
- **The taken reply:** FaultStopTest, the owner presses START while Claude's start over a faults' stop is down:
  `taken`, `wasStoppedByFaults`. Break: `told()` off the taken reply: FaultStopTest.cpp:418 red.
- **The manual** (the lead's (a) and (b), accepted): a bake that lands is a change; "Claude will try a start at most
  twice on a build that keeps faulting".
Run on e3c55223 (over 40241f3d, over FP's 26): lint ok (743); the whole default tier (build-dev, TEE_BUILD_APP OFF)
1079 of 1079, started 10:10 UTC, ctest 1726 s; `tee-shell-app-tests` whole in an app tree: 85 cases, 3591 assertions,
green. Not run: macOS, Windows, asan.
**FP's LOW (10:02), said, not mended:** `faultStop()` reads the host's flag and `faultsOf()` the telemetry's newest copy,
so a start asked within about a block of the stop could count the old stop's third fault as new: with no audio after
it, that would arm the bound falsely. The cure would be to ask also that `restarts` grew since the press (the stop
itself makes no restart; the press's fresh instance does, and clears the flag). No case can hold it in the rig (its
telemetry is published in the same process() as the fault), so it waits for the lead's word.

### 24 Dec, 12:0x: a-fault-stop-cases-v2.patch (the lead's 10:08 three in one patch; v1 23f5890d superseded)

The lead's word of 10:08 reached me at 10:59, after v1 (its item (3) only) was filed. **v2 replaces v1**: one commit OVER
`a-fault-stop-bound` (as filed, d8bd3abb), over FP's 26; sha256 785ead3eed687bfcaad08b9ff8d94e3100e189d871b595f8916b2be6356435ce.
- **(1) VER-S's LOW, mended.** At a press over a faults' stop the engine tool takes the host's counts from ONE read of
  its telemetry that has the stop in it (`HostStats::faultStopped` in the same copy as guardTrips, engineFaults,
  restarts: `Tools::countsOf`). A read that fails (`SeqBuffer::read` giving up while the audio thread writes) presses
  nothing and is looked at again next frame; bounded by the 10 s limit ("the engine's state could not be read; nothing
  was pressed", no case). `Tools::setHostRead`, a seam for tests only. *Case* (FaultStopTest, "waits for a true read"):
  30 reads that fail, then no audio after the press: "did not start within", pressed, and the next start not refused.
  *Break:* a failed read not waited for: FaultStopTest.cpp:457 red.
- **(2) FP's LOW: covered by (1).** The same wait holds while the copy does not have the stop the flag says (the flag is
  set within the audio block, the copy at its end). *Case*, the same, second branch: a copy a block behind
  (faultStopped 0, one fault short) for 30 reads. *Break:* a copy behind not waited for: :457 red. The restarts cure is
  not needed.
- **(3)** As v1: `faultStopWords()` and its non-ASCII case (ToolsTest :2379-:2380 on its break), the taken reply
  (FaultStopTest), the manual's "at most twice". **FP's read of v1 (10:59):** the taken case could let the owner press
  before Claude's press was down on a loaded runner; it now waits, bounded, until `Controls::pressOutcome` says
  "pressing" (and REQUIREs it).
Run on 69e5f977: lint ok (743); the whole default tier (build-dev, TEE_BUILD_APP OFF) 1079 of 1079, started 11:13 UTC,
ctest 1677 s; `tee-shell-app-tests` whole in an app tree: 86 cases, 3616 assertions, green. Not run: macOS, Windows,
asan.
**The lead, 12:02 UTC:** v2 STANDS (785ead3e), no v3: the restarts cure of the 10:59 ruling is withdrawn, the one read
held by a case closing the same gap. FP: GO (12:02; fp-followup and fp-true-stop apply plain over it). VER-S: verdict
to come. Owed only if VER-S asks: a case for the 10 s "could not be read" answer (a held clock on `setHostRead`'s seam).
For the round after the application's.

### 24 Dec, 13:1x: a case for "the engine's state could not be read" (a-fault-stop-unread.patch)

VER-S's GO on v2 (12:52: 30 random sequences, one read in three failing, 274 calls, 32 refusals, 0 wrong) asked for it,
as the lead allowed. A test only: one commit OVER `a-fault-stop-cases-v2`, over FP's `fp-case-folders` 1382431c;
sha256 2247ea980f86aee96b4f23f783145a5d75d34afa339fc312ba096ec77a798b24. Every read fails (`setHostRead` false): a start and a stop each end at the 10 s limit with "the engine's
state could not be read; nothing was pressed", `stoppedByFaults` said, the engine still stopped, no restart. Real time
(the rig's Session has no held clock): 27 s. *Break:* the limit's answer taken out (the call then waits for the job's
own time-out): FaultStopTest.cpp:486-:488 red, for both. Run on c12119ae: lint ok (744); `ui.frames.checked` green;
`tee-shell-app-tests` whole: 87 cases, 3633 assertions, green. Not run: the whole default tier (a test file only),
macOS, Windows, asan.
**v2, 13:4x: `patches/a-fault-stop-unread-v2.patch`, sha256 26fb035a102a205c1315a2618f3bea371b6c5d84550ac030e266d94e041ecb81 (replaces 2247ea98)**, by the lead's two of 13:15.
(1) The CLOCK: the case asserts nothing of it, neither above nor below: only the answer's words, nothing pressed, the
engine still stopped, no restart, however long a loaded machine takes over the 10 s. NIGHTLY now (`[nightly]`:
`shell.app.cases.nightly`): it waits 20 s of real time, and the default tier's "waits for a true read" (30 failed
reads, then a true one) holds the wait itself, so nothing it holds is lost from a push. (2) Run on e82636d1: lint ok
(744); the whole default tier (`ctest --preset dev -j3`, build-dev, TEE_BUILD_APP OFF) 1079 of 1079, started 13:17
UTC, ctest 1183 s (`shell.app.entries` among them: every case in exactly one entry); the case alone, 18 assertions,
green. Not run: macOS, Windows, asan.

### 24 Dec, 15:0x: cases v3 and unread v3 (the true-read case under 30 s), replacing cases-v2 and unread-v2

The lead's ask of 14:24 (K's shards: "waits for a true read" 40.7 s alone). **`a-fault-stop-cases-v3.patch`**, sha256
f0349605e2e08d188ba683883712b769d84d04af6cbe3e94761f92c7313d78d9: v2's commit with that one case changed, tests only, over `fp-case-folders`. **`a-fault-stop-unread-v3.patch`**,
sha256 be5c6be73308659f67c69b0ed7f7c5bc60e919164aace13bd14265d74db48969: unread-v2's content unchanged, refiled because v2's file no longer applies plain over cases-v3 (the
changed case's last lines are its context; it went with `git am -3` only).
- **Where the 40 s went:** not the 30 reads (half a second of frames) but the 10 s limit each branch waited out with no
  audio. **Now:** 5 untrue reads; the fault put right first; no audio while the reads are untrue and for 30 frames after
  (where a press made on an untrue read takes the old stop for a new one), then the audio: the press made on the true
  read starts the engine: `running`, `wasStoppedByFaults`. **41.0 s before, 21.4 s after** (this machine, alone, `-d yes`).
- **The breaks stay red on each branch:** a failed read not waited for (branch "a read that fails"), a copy behind not
  waited for (branch "a copy a block behind"): FaultStopTest.cpp:476, "its faults stopped it again" said falsely.
Run on 796ab287 (cases-v3 and unread-v3 over `fp-case-folders`, over the bound): lint ok (744); the whole default tier
(`ctest --preset dev -j3`, build-dev, TEE_BUILD_APP OFF) 1079 of 1079, started 14:29 UTC, ctest 1580 s;
`shell.app.cases.5` 64.4 s (VER-S's 133 s before). Not run: macOS, Windows, asan.

### 24 Dec, 16:2x: owed when FP's fp-cam-refused-v2 (4c8c4095) lands: one manual line, the lead's word of 16:25

In `docs/manual/claude.md`'s list of what Claude can do, pushed by me in the same window as FP's patch, directly after
it (not before the code is on the branch, not a round later), on the lead's call:
"- tell you when the intake cam map the app baked for this build did not hold the idle you asked, so the engine runs on
the formula's cam (or on that map, if you switched it on yourself)". My read of the patch's assistant side: GO (shape,
nothing hidden settable, the description).

### 30 Dec, 11:5x: LOST, the 0.2.7 screen tools (local branch a-by-name-v2, six commits): what they were, as far as known

**What happened.** The session was moved to a new cloud container after 24 Dec, and the old disk did not carry over.
The branch `a-by-name-v2` was only on that disk: never pushed, never filed as a patch. It is gone. So are my build
trees and the deps cache. My own transcript on this machine begins at my last compaction (24 Dec) and holds nothing of
the code. **The rule I take from it (the lead's, 30 Dec):** work worth an hour goes onto the branch the same day as
`docs/handoffs/patches/wip-...-NOT-FILED.patch`, with its sum here.

**What is RECORDED** (so the rewrite starts from it):
- **The commits**, re-based onto 0.2.7 after the fault guards: `0e425d9`, `eaa9ba4`, `a9b6086`, `9a1a0fb`, `7dbda1c`,
  `f100402`. Their messages are not recorded anywhere I can reach.
- **The tools** (the lead's acceptance, 10 Dec 20:58, `docs/plan/integration-queue.md`): `list_controls`,
  `press_control` and `set_control`, over the frame's published tree (FunkGui's `A11yItem`: role, title, value,
  bounds, enabled; `Panel::a11yAction` press / setValue). A control's name is the titles from the window down,
  looked up again at each call. The tool count went from 10 to **13**. U5's route (c) on `docs/plan/accessibility.md`.
- **What the branch proved:** the screen's text (every title and value listed) passes through `fileText()`, as all
  text from outside does; the assistant set was **53 of 53** on it. Nothing in the window was built with it; the lead's
  queue entry of that time says "0.2.7 is local to A, never built".
- **Never pressed or set by Claude** (the lead's list, 10 Dec): the Claude Desktop row and all of SETTINGS (read-only);
  the key dialog; any ask up for the owner (a press that raises one stops and says so); the chat's line and Send;
  Undo and Redo; an inspector's Spec row (that is `set_fields`); GARAGE's load, save, rename and delete (their own
  tools); the output's level and where the sound plays; a control that destroys what the owner made unless an ask
  guards it; anything while the window is minimised or does not tick. START goes through `EngineHands` (one way to
  start). Every press and set is said in the status line. Text is listed and read, never typed.
- **The four answers ruled** (the lead, 10 Dec 22:4x): DYNO's Start run meets every refusal the engine tool has, the
  held start key included; the cockpit's Start/Stop is refused with "use engine"; the inspector's rows with "use
  set_fields"; a press makes no card, the status line names the control and that Claude pressed it; and until the
  guarded list is written, a press is refused for anything not on a stated allow list.

**What was STILL OPEN when it was lost** (why it was held):
1. **B's half, `ScreenHands`:** the app's side that publishes the tree to the tools and carries a press or a set onto
   the frame's thread (as `EngineHands` does for the start key). Not written; B's.
2. **The guarded list from the real frame dump:** every control that destroys the owner's work unguarded, found by
   dumping the real frame's tree (all views), not by reading code. Until then: the stated allow list only.
3. **The owner's word on DYNO's Start run and Stop** (asked 10 Dec, "say if that is not wanted"): not answered on any
   page I can find.

**What I do NOT know now** and will not guess: the exact argument names and reply shapes of the three tools; which
controls were on the stated allow list; the cases' names and how many; the manual's lines for them; whether the
status line's wording was settled. The rewrite starts by asking the lead and B for anything they kept, then from the
rulings above.

### 1 Jan, 11:26 UTC (date -u): owed after HEAT's "a build is pushed whole" lands, for the window after (C)

The lead's word of 11:26: a case of mine as a small file, over HEAT's `Build::whole()` line in `set_fields` (placed before
`beginGesture`, so that it outlives the gesture's guard and holds its take-back). A whole batch of two fields seen by
the host as ONE block; a batch faulted part-way (`Host::fault`) seen by the host as NONE. Reader: VER-E. My reading
given to HEAT and the lead (11:26, not run): nothing read back from the engine between the writes; no other tool of
mine writes fields by a loop.

### 1 Jan, 12:04:50 UTC (date -u): PAUSED on the owner's word (the lead, 12:02:33): where I stand

- **Done and measured:** leg 4 of the application's round pushed (`a-fault-stop-bound`, head 8deb43c6, 30 Dec
  11:50:57). `fp-cam-refused-v3` e48cdd0d, the assistant's half: GO, measured (FP's 22 over d69e03f9, trees equal to
  FP's; my break red at ToolsTest.cpp:2408, restored 19 of 19).
- **Read, not run:** HEAT's `heat-build-whole` 5b10d997, my two parts (the line in `set_fields` before the gesture's
  guard; its case in ToolsTest.cpp): GO on the read.
- **Running:** nothing. No wake-ups, watchers or reminders of mine exist.
- **Exact next step, on the lead's word:** run the whole assistant set and HEAT's case "a batch of fields reaches the
  engine in one block, and a fault's taking back with it" on tree d5a89a41 (window (B)'s files over 6fd0c711, then
  HEAT's five and heat-build-whole, in the order on heat-build-whole.md section 5). Report the count and any case that
  moves, and why. I asked HEAT for window (B)'s `git am` list (12:0x, not yet answered); I need it to build that tree.
- **Owed:** (a) that run, to the lead. (b) The case owed after window (C) (a whole batch one block, a faulted one none)
  is HEAT's case above: marked done by it once run, unless the lead wants a second of mine. (c) The manual's
  `intakeCam` line, in the same window as FP's `fp-cam-refused-v3`, on the lead's call. (d) The lost 0.2.7 screen tools,
  rewritten only when called (the 30 Dec entry above).
- **This container:** a pip CMake 4.5.2 (~/.local/bin), the deps cache refilled by scripts/bootstrap-cloud.sh; a
  scratch worktree with a dev build of the assistant tests. Both are on this disk only; none of it is work of mine
  (nothing unfiled).
