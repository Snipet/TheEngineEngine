# What a load warns of, said where the person looks (FP, 24 Dec): FILED, `patches/fp-load-warnings-v6.patch`; NOT LANDED

**The finding** (H2's): the build's loader makes warnings, for a value cut to its field's range and for what it kept unread, and the ways of loading drop or hide them. **The rule, the lead's:** a load that changed a value says so
where the person is looking: the status line gives the count and the first in words ("1 value was out of its range and was cut: Idle trim 1500 to 800"); the full list stands somewhere a person can open without a
console; every way of loading says the same; the assistant's load gives the list back as its result.

## What a person sees today

MEASURED, 24 Dec, 05:11 UTC, Linux, through the application's own panel, with the fifteen of `fp-stamps.md` under it. The file: the economy four with `engine.idleTrim` 1500 (its range: -400 to 800) and one field the program does not know.
The engine got 800 every time, and the build read as saved every time.

| The way | What is said, of the value cut to 800 |
|---|---|
| GARAGE's LOAD, the present one and the pilot | "Loaded Over". **Nothing**, on the screen or on the console |
| The File menu's Builds | "file: the build over opened". **Nothing**, on the screen or on the console |
| File, Open; a dropped file | "file: opened ... (2 notes in the console)": the count, of both kinds of note together, and no word of what. A person who started the application from an icon has no console |
| The assistant's load | On the screen, **nothing**. In its result, "outside their ranges, clamped: spec.engine.idleTrim": the field and not the numbers |

- **No way says 1500 or 800**, not the console either: the loader's line names the field alone.
- **Save then writes the cut value over the file's own:** 1500 became 800 in the file, with no word, on a build that read as saved. After that nothing anywhere remembers the 1500.
- READ, not run: GARAGE's load of a part and its revert, and `Launch.cpp`'s build of the last time, drop them too.
- **Two shipped builds are cut today:** `two-stroke-utility` (1500) and `two-stroke-kart`, both at `idleTrim`; H2 has the range. Of 306 build files read under `content/builds`, the others warn of nothing but four of the fuzzer's own, whose tiny bores are refused.

## Proposed

1. **One list, kept with the document.** The loader says each note as data: the field, what the file had, what the build has, and which kind (cut to its range; not a value of its kind, so its default; a bore under the least; a newer file; fields kept and not known).
   `BuildFile` keeps it with the document, so Undo across a load brings the right one back. The words are made in one place, with the field's label and its unit as the inspector shows them.
2. **The status line, the same from every way:** "1 value was out of its range and was cut: Idle trim 1500 to 800 rpm", or "3 values were ...: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE". Fields kept and not known changed nothing in the engine, so they are in the list and not in the line.
3. **The full list: in GARAGE, with the build open there,** under its notes, headed WHEN IT WAS LOADED, for as long as the document is open. It is where a build is described, it is one click away, and it needs no new window. A screen reader is given it, and GARAGE's own words after a load with it.
4. **The assistant:** the same lines, with the numbers, in its result.
5. **Save, for the lead to rule.** A build whose file was cut no longer holds what its file holds, and Save destroys the file's value. I would have **Save ask, once: "The file has Idle trim 1500; this build has 800. Save over it?"** I would not mark the build unsaved at the load: every such
   file would then ask on the next load and leave an "Unsaved changes" behind it at each close, with nothing the person did.

Trees: `host` (the loader), `shell`, `app`, `ui`, `assistant`, `tests`. A case for each way. Readers: VER-S; VER-E for `ui`; C for `host`.

## Ruled (the lead, 24 Dec, 05:12 UTC)

All four stand as written, and so does Save's question. GARAGE is the list's place. Three things to hold, a case for each: the asking is once for a document and its list (a yes ends it; after a no the file is as it was and the question stands for the next Save);
Save as another name never asks; and a field the person edits after the load is theirs: its line is spent, and Save does not ask about it. The present GARAGE's own words, given to no screen reader until now, go with it.

## The patch (24 Dec, 06:33 UTC): `fp-load-warnings-v6.patch`, sha256 `08e938c1f0d7c61e59f39d703ed922447c9ec0e38f9903ad302feb4b3ec216ea`

Its base is the fifteen of `fp-stamps.md`, applied in their order on 9f2523f. It lands after them.

**What it does**
- **The list** is `tee::Build::loadNotes`: the field, what the file had, what the build has, why. A whole load's list goes with the document through Undo and Redo; a part's load replaces the lines of its sections, in its own undo step. An edit of a field spends its line and Undo gives it back; the bake's writes do neither.
- **The words** are made in one place, `ui/kit/bind/host/LoadWords`, in the person's units.
- **The status line:** the sentence has the status line's place for 20 seconds after any load, over the bake's words, in two lines where one is too short. After that it is the last part of the window's own status, where there is room.
- **GARAGE, both views:** the list under the notes. A screen reader is given all of it, and the present view's own message.
- **The assistant:** `changedFromTheFile` in `load_build`'s answer, each value with both numbers, in the fields' stored units as every tool gives them; forty at most, then how many more.
- **Save asks** in GARAGE's SAVE, the File menu's Save and Ctrl+S. It also asks when SAVE AS or the chooser is given that same file, since that writes over it.

**Where it goes past the ruling (the lead, 05:50 UTC: yes to all four)**
1. **The list stands whichever card is chosen.** A file dropped from outside the builds' folders, and a build never saved, have no card in GARAGE, so "with the build open there" had no place for them. Then the heading is WHEN THE OPEN BUILD WAS LOADED.
2. **The question covers every value the load changed,** not only one cut to its range: a refused bore, a value of the wrong kind, a number that had to be whole. Save would destroy those as well.
3. **Two silent cuts are now said:** a list longer than its field, and a table of more than 16 points. READ: none of the 306 build files has either.
4. **A yes to a build that changed while it was asked saves nothing,** and says so, as the load's question does.

**At the smallest window (1100 wide): the lead's fault to mend, mended in v2.** The first patch cut the sentence for several values before "see GARAGE". The sentence now has forms, and the line shows the first that fits whole, never a part of one:
- several: "3 values were cut: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE"; then "3 cut: Idle trim 1500 to 800 rpm, and 2 more: see GARAGE"; then "3 values were cut: see GARAGE". Where one of them was not a cut (a refused bore, a wrong kind), "changed" stands for "were cut".
- one: "1 value was out of its range and was cut: Idle trim 1500 to 800 rpm"; then "1 value was cut: Idle trim 1500 to 800 rpm"; then "1 value was cut: see GARAGE".

MEASURED at 1100, each of 224 number fields at over three times its range's top, metric units: as the first of three, 216 show their numbers and 8 the count alone; alone, 223 show them. The case measures each line against its room on the screen, and goes red with the fitting left out and with the shorter forms left out (155 checks each).

**C's two, mended in v3** (`host/src/Build.cpp` and its cases; nothing else moved). (1) MEDIUM: a part loaded into a build with no lines yet, then undone, left the load's lines standing over the person's own value: an empty list was not journaled. It is now, and a load that changes nothing still makes no step.
(2) LOW: one element of a list moved and put back within a gesture had its line spent by the redo. *Cases:* C's own three, in two, red before the cure at `BuildTest.cpp:1622`, `1638` and `1662`.

**v6** is v5 with the rule in `docs/formats.md` (a table is taken whole or not at all; the lead's word) and a copy spared in the loader (C's nit); nothing else.

**The same mistake elsewhere** (the lead asked): the first form that fits is chosen at each frame, so that is right; what was fixed at the arrival was the room. GARAGE lays its list and message out as they are drawn. One other line had it, older than this patch: the bake's reason ("restarted: compression changed"), joining a bake already on the line, got no room and was dropped.
**Filed apart: `fp-bake-reason.patch`, sha256 `7d52b2e436e11c41761c08968b23fa52e16bf16bb16d33fe0035f6e455d594a5`, over `fp-cells-bound`** (`ui`, `tests`; VER-E to read). *Case:* `frame.bake.stale`, red before. NOT MENDED, said: once the 20 seconds are over, the window's own status keeps the sentence as the last thing that happened, as it keeps "file: opened ...", also after the load is undone.

**VER-E's MEDIUM, mended in v5** (`AppFrame.cpp`, its case). A sentence in the place of one that still stood kept that one's layout, so at some widths (1260, 1310) its second line was not on the screen for all 20 seconds: "... and 2 more: see". The line is laid out anew whenever the sentence is another.
*Case:* the smallest window's, at three more widths: one, then three, then an edit that takes a line, then its undo; red at 1260 and 1310 before. My first two writings of it were green on the fault: "GARAGE", the lost line, was found on the rail, and the step before had left two lines there. It now asks for the second line right under the first.

**VER-S's three, mended in v4** (`host`, one line of `BuildFiles.cpp`, two of `LoadWords.cpp`, and the cases).
1. **A table's point or cell that is not a number** was left out without a word, and every later point then stood one row off its cells. Such a table is now of the wrong kind, as a scalar is: its default, and said. So is one with a row or a cell missing, which was read as zeros, and a curve whose two lists differ in length. Rows or cells that no point stands for are "shortened". **This changes what such a file loads as**; none of the 311 builds in the repository (123 tables) is one.
2. **A line stayed spent after an undo,** when a cut field was edited and a build then loaded inside one held gesture: Save did not ask. The list the load put aside is given its line back as well.
3. **Save asked about the person's own value:** the file opened, the field edited, undone, the same file opened again (which makes no step), redone. A line now stands only while the build has what the load made of the value (`Build::stands`); GARAGE's list, the sentence and Save all go by it, so the list no longer shows such a line either.

*Cases:* three in `BuildTest.cpp`, one in `BuildFilesTest.cpp`. Eight breaks, each red.

**Cases:** `BuildTest.cpp` (nine), `BuildFilesTest.cpp`, `LoadWordsTest.cpp` (two), `GarageLoadTest.cpp` (every way of loading, and SAVE, each for both views; the smallest window), `WindowStateTest.cpp` (the menu's Save and the chooser), `ToolsTest.cpp`. READ, not run: the launch's opening of the last build is the same `BuildFile::open` as a script's, which is run. **26 breaks, one at a time, all red** (24 on the first patch, 2 of the smallest window on v2), C's three red before their cure, and 8 on v4. Lint clean.
**The whole default tier: 1091 of 1091 (2044 s). `asan`: 494 of 494.** MEASURED, Linux, ended 07:16 UTC, on the fifteen, v6, `fp-cells-bound` and `fp-bake-reason` (my local ae365dd). Not run: nightly, tsan, macOS, Windows, a real window; pictures from `tee-headless` were looked at in both views.
**Readers:** C for `host`: **GO** on v3 (24 Dec, 06:07 UTC) and v4 (06:29 UTC). VER-E for `ui/`: **GO** on v6, and on `fp-bake-reason` (24 Dec, 07:47 UTC). VER-S for the rest: **GO** on v6 (24 Dec, 08:29 UTC).

## A follow-up (24 Dec): `patches/fp-load-follow.patch`, sha256 `528ba15ff015e477806a66462f3d7b0c8e47f930f1389f62bfa25ec84d7e3a70`, over `fp-rest-words`

VER-E's, `ver-e.md` section 27; `ui` and `tests`, nothing already read is refiled.
- **Mended:** another load's list begins at its top, in both views; it stayed where the last was left, the new cuts perhaps out of sight above.
- **Of the eight breaks nothing caught, seven have a case now:** SAVE's question let go of, and its answer taken, as GARAGE is left; the sentence for twenty seconds, not two; the sentence over the "does not fit" advice; the list scrolled by the wheel; a part's sentence of its own load alone; the pilot's list with no card chosen.
- **One has not:** the notes giving way to the list. It is a matter of how it looks, which VER-E and I have both seen in pictures; a case would fix the numbers and not what they are for.

Eleven breaks, each red. Lint clean.
