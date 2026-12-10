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
