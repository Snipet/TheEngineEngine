# Can a check see a text that runs past its own card? (FP, 24 Dec, 18:05 UTC; the lead's question of 17:38)

**Yes, and cheaply, from the frame's drawing alone; the layout need not be asked.** `tests/ui/TextInk.h` already reads each word's ink from the recorded frame, and the cards are in the same record as rounded rectangles, in the order drawn. For each word: the smallest card drawn before it that holds most of its letters; the word must end inside it. Card F did this by hand for AIR (`inkOffCard`, `AirTests.cpp`); this is the same for every page.

**Cost, MEASURED (Linux, a scratch case, not committed):** 0.17 ms a frame. All eleven pages at 21 widths from 1100 to 1920, 231 frames: 0.5 s before a start and 0.5 s with the engine running. Some 90 lines of test, no change to the program.

**What it finds today, one build** (the twin-turbo six), **by how small a box counts as a card:**
| Boxes from | Before a start | Running | True, by the pictures |
|---|---|---|---|
| 180 x 60 (cards) | 2 | 0 | both: TUNE's knock card, 13.8 px at 1100 (mended in my v3); CAR's grip plot, "NO WHEEL'S SLIP IN THIS PROGRAM YET", 1.2 px at 1100 |
| 20 x 12 (every box) | 6 | 4 | two of the seven: the knock card, and CAR's "DUAL CLUTCH", 1.5 px past its block at 1100. The other five are LISTEN's labels over the car seen from above, as they are meant to be |

So at the cards' size: no false finding, and both of the kind it is for; both only BEFORE A START, which no text case looks at.

**What it would not see:** a word past a small block (CAR's "DUAL CLUTCH": the smaller size finds it, with LISTEN's plan named as meant); a word cut by a clip, or dropped for want of room (the note of `fp-cam-refused.md`: only a case that reads what was drawn asks that); a card drawn without a rounded rectangle; other builds, whose names are longer: not tried.

**Proposal:** one default case at the cards' size, all pages, 21 widths, before a start and running, one second; the smaller size in the nightly `frame.text.over` runs, which have every build started. The scratch code is kept in `patches/wip-fp-text-past-its-card-NOT-FILED.cpp.txt`. CAR's two are its owner's, a pixel each, or mine with the case.
