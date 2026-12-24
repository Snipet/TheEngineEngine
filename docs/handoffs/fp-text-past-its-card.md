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

## FILED: `patches/fp-text-past.patch`, sha256 `581b08069844fe398a2f45767387073a881ea7fadaca583263e19ecd7a48f01c`, over `fp-preparing` (18:27 UTC)

The lead's ruling of 18:05: written as proposed. For the round after if it is ready when that is called.

- **`frame.text.past`** (in `ui.build`, 6 s): the cards, 180 x 60 and up, on every page: one build at 21 widths, before a start and running; and every shipped build at 1100 before a start (3,828 frames).
- **`frame.text.over`** (four builds by day, 2 s; every build started, NIGHTLY, six parts of 66 to 69 s): the small boxes too, 20 x 12 and up. LISTEN's names and levels over the car seen from above are meant to lie there: named one by one, 21 of them (the trial's five were one build's); another is a find.

**What it found over all the builds, six, each true by its picture or its code, each mended:**
| Where | What | Past by |
|---|---|---|
| TUNE, the knock card, before a start | "not in this program yet" | 13.8 px at 1100: wrapped |
| CAR, the grip plot, before a start | "NO WHEEL'S SLIP IN THIS PROGRAM YET" | 1.2 px at 1100: a shorter form there |
| CAR, the gearbox's block | "DUAL CLUTCH" 1.5 px at 1100; "EIGHTEEN-SPEED" 7.4 px at 1100 and 4 px to 1440 | a smaller type, or GEARBOX where that has no room either |
| DYNO, the third trace, none chosen | "Choose a quantity recorded with the runs..." | 14.0 px at 1100: wrapped |
| VALVES, a two-stroke with no power valve | "NO POWER VALVE: THE EXHAUST OPENS 182 DEG..." | 17.6 px at 1600: two lines |
| LISTEN, a free engine's ten sources at one place | the ten names joined, cut at BOTH ends of the plan | as many as fit, and "3 MORE" |

*Breaks, each red:* each of the first five as it was; every card drawn 20 px narrower (7,404 finds). LISTEN's was red in both parts that have such a build before its mend, and green after. MEASURED, Linux. The whole `ui.` tier 494 of 494, the six nightly parts green, lint clean.

**NOT SEEN, and said in the test's head:** a word cut by a clip or left out for want of room; a word most of which is outside; a card that is no rounded rectangle; one of LISTEN's named labels past the plan itself.
**The round after with it, a reading: the whole default tier 1103 of 1103 (1200 s), `asan` 494 of 494.** MEASURED, Linux, ended 18:48 UTC (my local bde30a4), without B's v4, B's shared program and C's refile of its keys.
To read: VER-E.
