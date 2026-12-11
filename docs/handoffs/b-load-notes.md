# B: what loading a build says reaches the person (P's find; the lead's ruling, 10 Dec) — PARKED

PARKED at the lead's stop (00:22, 11 Dec): pushed only so that the work is not lost with the container. NOT run on
this base: no tier has run on these two commits as restacked here. The next session runs its first tier.

A build that loads with a field the program does not know, or a value outside its range, said nothing to the person.

Where the loader's warnings were dropped:
- GARAGE's LOAD (app/GarageLibrary.cpp, `load`) and Revert;
- the File menu's library (app/WindowCommands.cpp);
- the launch file (app/Main.cpp);
- the library's scan.
Ctrl+O counted them "in the console".

The shape the lead approved:
- the words go in the line that says what happened;
- GARAGE's card shows a count from the scan before the load;
- no question, because the load has loaded and Undo takes it back;
- Revert the same as a load.
`ui/views/garage` was opened to B by name for this.

`docs/handoffs/patches/b-load-notes.patch`: two commits stacked on b-power-source.patch's third version (apply that
one first), 39241 bytes, sha256 `4db6ee1324ff69586283b3e8794a73b6ff40a18f8b2780490bcda8b0ab59197b`. (Before the restack, on the power patch's first version, its tier was green:
plain tree 622 of 626, the four failing being that version's unblessed goldens; app-on shell 12 of 12;
tee-shell-app-tests 25 cases. That was another base, so it is not this patch's tier.)

## What it does

- **The words** (shell/files, `files::loadNotes`): each of the loader's lines in a person's words.
  - A value held to its range: its label and both figures, "Compression 19 in the file, held to 14". The figures
    are SI, in the field's unit, read from the file and from the build as loaded.
  - A field the program does not know: "an unknown field, engine.fluxCapacitor: kept and written back".
  - A value of the wrong kind: its label, "not a value of its kind in the file, its default used".
  - Anything else as the loader says it.
  - BuildFile keeps the last load's notes. A part loaded into the build sets its own.
- **The line**, the same everywhere (`files::notesLine`, `app::withLoadNotes`): at most two notes in words, then
  "and N more".
  - GARAGE's message: "Loaded Notes test build, with 2 notes: Compression 19 in the file, held to 14; an unknown
    field, ...". Revert says it the same way.
  - The status line: Ctrl+O and the recent files (`app::openSaying`, WindowCommands::openFile's body), the File
    menu's library, the launch file (`app::openLaunchBuild`, Main's), and a script's `open`.
  - Ctrl+O's "N notes in the console" is gone. The loader's own lines still go to the console.
- **The whole list**, where a person reaches it without the console:
  - GARAGE's detail of the current build, "ON LOADING", in up to half the room above the actions;
  - each card's accessibility text ("Loading it says: ..."), which a screen reader and Claude read.
  - The card shows the count from the scan, "2 NOTES", in the warning ink at the right of its tag line.
- **Claude's load_build:** A's, in 0.2.6, which A has written. The answer carries the loader's own lines, at most
  ten, with none that names a path.

## The cases (tests/shell/app/LoadNotesTest.cpp) and their breaks, each run

A copy of first.json, its compression set 5 over its top and a field `engine.fluxCapacitor` added, written in the
user's folder. The case refuses to run without TEE_USER_DIR (ctest sets it), so it never writes in a person's own.

- **GARAGE:** the card has its 2 notes from the scan, and its accessibility text holds them. LOAD THIS BUILD
  clicked: the message starts "Loaded", says "with 2 notes", and names both. The current card then holds them.
  - The scan's notes dropped: fails at :130, :135 and :140.
  - GARAGE's message silent: fails at :157 and :158.
- **The File menu and the launch:**
  - Ctrl+O and the recent files (`app::openSaying`): the line says both.
  - The File menu's library (`files::BuildLibrary::load`, then `app::withLoadNotes`): both.
  - The launch (`app::openLaunchBuild`): both.
  - `withLoadNotes` silent: fails at :173, :181 and :190.
- **The words:** exactly "Compression <file's> in the file, held to <top>" and "an unknown field,
  engine.fluxCapacitor: kept and written back". notesLine and GARAGE's loadNotesLine give "a; b; and N more".

On today's code each road's line has no notes at all, which is what each break puts back.

## Read for Windows and macOS

- No platform code. Paths go through std::filesystem.
- The case removes its file when it ends.
- No pointer kept across a tick: cards are asked anew each time.
- GARAGE's goldens: the demo library's cards have no load notes, so no picture moves for this.
