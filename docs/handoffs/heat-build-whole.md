# A build is pushed whole or not at all, and a switch is never lost (HEAT; the lead's card of 1 Jan, 03:33 and 04:15 UTC)

Two faults VER3 found, both older than the flips, the duck and the glide. **Measured in section 4; a mend is written, its tier to come.**

## 1. First: a switch lost for good (VER3)

`engine.wallHeat` flipped, and the bore moved in the next block of 256: the engine keeps the old wall model, the document says the new one, until that section is written with the switch again. Two blocks on it is taken.

**Why, by reading (`Engine::holdModel`):** while a flip waits for the fade, the old value is put back in the field. The next write of ANY field of that section moves its rev; holdModel then reads the old value in the field and takes it for a switch asked back. From the field alone it cannot tell the two.
- **The window** is from the flip to the fade's quiet: 6 ms down, taken at the next 16 samples. At 48 kHz and a block of 480, at most the next block; of 256, one or two.

## 2. Second: a build split between two blocks (VER3)

`Build` sends a build field by field into `SimHost`'s queue; the audio thread takes what is there. `parts/cars/tractor` over `cams/continuous-lift` in neutral: whole 0 of 8 stop; the exhaust's fields one block late, 8 of 8.

**The two are one fault where a load is split:** a section's switch in the first half, any other field of that section in the second, and the switch is lost: the engine plays another model than the file says.

**What the duck (`heat-open-duck-v2`) already changes, by reading:** it tells the host before the first field, and the audio thread then takes no field for the 20 ms the sound goes down. A load whose pushes take less is whole. Left: a second opening inside the first one's silence; a tune's or a car's load, which is not ducked; an engine stopped or stopping; a load longer than 20 ms.

## 3. PREDICTIONS, before any run (1 Jan, 04:40 UTC)

1. **The span of a load's pushes:** a file opened 0.2 to 1 ms (some 450 fields); a GARAGE pick and an undo across it the same; a pick of a layout under 0.05 ms; the assistant's write as a file's. So a block of 10.67 ms falls inside a file's load 2 to 10 times in 100.
2. **With the duck, over an engine that runs: 0 of them split.** A tune's or a car's load as often as before.
3. **Which shipped pairs are harmed by a split:** few stop (under 1 in 20 of openings one over the next), but where a build's models differ from the last one's, most split loads leave at least one switch lost.
4. **The lost switch by hand:** it needs a flip and another field of the same section within some 10 ms in two blocks: near never with one mouse; a wheel or a controller held while a switch is clicked can.

**The mend as I see it now (judgement, to be tried):** (a) the host marks a whole: begin and end, and the audio thread takes nothing between them: one counter each, no wait on either side; `Build` marks its gestures, loads, undo and redo, where `opening()` is called already. (b) The switch held where the next write cannot reach it: either the engine keeps reading what was asked beside what is used, or the host sends a section's switch again with every write into that section.

## 4. MEASURED (1 Jan, 09:02 UTC; one machine, the VR6 unless it says otherwise, over window (B)'s `sim` 8b6f1d82)

**The lost switch.** Each of the eleven switches flipped on an idling engine, and another field of its section written g blocks later; the switch in use read 2 s on.

| block | gaps that lose it | the latest |
|---|---|---|
| 64 (1.3 ms) | 1, 2, 3, 4 blocks | 5.3 ms |
| 256 (5.3 ms; four switches tried) | 1 block | 5.3 ms |
| 480 (10 ms) | none | - |
| 1024 (four switches tried) | none | - |

Ten of the eleven alike (at 64 and 480 all of them); `engine.cycle` never, for it is under the silence, which holds the fields back. Prediction 4 stands, and stronger: **a hand all but never meets it,** and at a block of 10 ms not at all. What a person sees when it does: the page says the new model, the engine plays the old, until that section is written again with the switch.

**A load split between two blocks of 480,** its fields sent a quarter, a half or three quarters, one block, the rest; NO silence over it (as a tune's or a car's load is): 102 shipped builds, each over the one before it in the list, 306 splits: **0 stop, 0 lose a switch.** One reading. VER3's pair (`parts/cars/tractor` over `cams/continuous-lift`, 8 of 8) is not among them. So prediction 3's first half stands (few), its second is wrong at this block: 10 ms is longer than the fade.

**How long a load's pushes take** (measured again, the machine quiet, 41 of each, four runs; seen from a thread in the audio's place, no silence over them), and with the mend:

| | fields | span, the middle | a 10 ms block falls inside | with the mend |
|---|---|---|---|---|
| a file opened | 82 | 0.83 to 1.03 ms | 8 to 10 in 100 | one block, every time |
| undone, redone across it | 82 | 0.65 to 0.85 ms | 7 to 9 | the same |
| a tune | 10 | 0.08 to 0.10 ms | 1 | the same |
| a car | 16 | 0.08 to 0.10 ms | 1 | the same |

Prediction 1 stands for a file (2 to 10 in 100). Over an engine that runs, the silence already makes a whole build whole.

**What it costs the audio thread:** nothing that can be told: blocks of 64 of an idling VR6, a field written before each, in four sections, the largest copied 9.6 KB: 188 to 189 us by the middle against 187 to 188 with no edit, in the one run the machine's clock held still; in the others the clock moves every row by a third, edit or none.

## 5. FILED: `patches/heat-build-whole.patch`, for window (C) behind `heat-one-road-v4` (1 Jan)

sha256 `5b10d997618833092beba9295b0b5a56ec920ba1b7880b06adb9e24ec6eb90e5`, tree d5a89a41, `sim` c32be379; over window (B) with `heat-duck-stopped` e8a40b6a (without L's trim), `heat-same-engine-v4` a503baca, `heat-spread-in-place` 3ea0cc4d, `heat-predict-start` 9ca729a7, `heat-one-road-v4` ec21f979. **The whole default tier on that tree: 1188 passed, 1 failed, 0 skipped of 1189:** `host.sim.bakes`, the stale keys. 11:33 to 12:00 UTC, free disk 18 GB. Its nights (flips, drags, openings) run as this is filed: their line follows below.

| part | files | owner's word | reader |
|---|---|---|---|
| what one call writes reaches the engine in one block | `host/` Commands, SimHost, Build (`Build::whole()`) | C's ground | VER-S |
| a part picked in GARAGE | `shell/files/BuildFiles.cpp`, `applyFields()`, one line | B: yes | VER3 (its pair) |
| the assistant's batch | `assistant/src/Tools.cpp`, `set_fields`, one line | A: yes | A |
| a switch is not lost | `SimHost.cpp` (the Spec as asked); `sim/engine.fm`, `holdModel` | | VER-G (one switch heard), VER3 |
| a build opened over a stopped engine | a case, `OpenDuckTest.cpp` | | VER-S |

- **Whole:** the queue's producer holds its head back while one call writes, and publishes once: a load, a new document, undo, redo, an attach, a retry, GARAGE's part, the assistant's batch. The audio thread waits for nothing.
- **Never lost:** the host keeps the Spec as asked beside the instance's, and lays a written section in whole, so the switch is there again; the engine knows a switch that waits already and does not take it for another engine's making.
- **Red with its part out:** the held queue, for each of Build's roads; GARAGE's line (three arrivals in one pick); the assistant's line; the section laid in whole, ten switches of ten; `holdModel`'s lines, ten of ten made again in place of flipped.
- **Held by reading, no case:** that the assistant's line stands before the gesture's guard, so that a fault's taking back is held with what it takes back. Nothing runs between the two to play a block (A agrees).
- **The assistant's span, measured after I had called it longer than a file's: it is far shorter,** 0.005 ms for 3 fields, 0.016 for 10, 0.08 for 20.
- **Not covered, small:** the interface's own steps of two to a handful of fields that make no other engine (the sizes said the other way, TUNE's table with its switch, the inspector's actions). A gesture can be a drag and stay open for seconds, so it must not hold the queue; each would take `Build::whole()` by name.
- **VER3's pair itself was not played here again.**
- **The nights on d5a89a41, all green** (12:00 to 12:18 UTC): the flips' two cases, the drags' one, the openings' three.
- **Readers:** A, 12:01 UTC: GO by reading for its line and its case; not run (owed, if the lead wants the run: window (B)'s `git am` list with sums, from P's page). P, 12:02: plain in (C) over (B) as it stands, tree ab31bc6b.
