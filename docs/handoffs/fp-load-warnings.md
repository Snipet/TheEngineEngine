# What a load warns of, said where the person looks (FP, 24 Dec): MEASURED; A PROPOSAL; NO CODE CHANGED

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
