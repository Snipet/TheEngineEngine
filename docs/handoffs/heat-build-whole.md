# A build is pushed whole or not at all, and a switch is never lost (HEAT; the lead's card of 1 Jan, 03:33 and 04:15 UTC)

Two faults VER3 found, both older than the flips, the duck and the glide. **Nothing here is measured or written yet but what says so.**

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
