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

## FILED: `patches/fp-text-past-v2.patch`, sha256 `26a90c00d04e302bf2891c66f5b077639b0538751ccd93b20b90a947fa5ea692`, over `fp-preparing` (19:29 UTC)

It replaces `fp-text-past` 581b0806, by VER-E's four points and the lead's ruling of 19:03. **The rule is VER-E's now: a word that a card's edge cuts, sideways or up and down,** any card drawn before it. The first form asked only for the right and left of the card that held most of a word, and passed CAR's speeds, which climb out of the top of theirs.

- **`frame.text.past`** (in `ui.build`, 8 s): the cards, 180 x 60 and up. One build on every page at 21 widths, before a start and running; every shipped build at 1100 before a start, and its CAR page at 1280 and 1440 (4,440 frames).
- **`frame.text.over`** (four builds by day, 2 s; every build started, NIGHTLY, six parts of 71 to 78 s): the small boxes too, 20 x 12 and up, at five sizes, idling and at full throttle.
- **Meant, 26, each by its page and name; another is red:** LISTEN's names, levels and distances over the car seen from above (25), and ENGINE's SPARK, by its plug and over the piston's crown. VER-E's EXHAUST note was NOT meant: the port's edge ran through its words. Mended.

**What it found over all the builds, each mended:**
| Where | What | |
|---|---|---|
| CAR, the gearing's list of speeds (VER-E) | climbed out of the top of its card: 6 gears by 5 px, 18 by two lines | see below |
| TUNE, the knock card, before a start | "not in this program yet", 13.8 px past at 1100 | wrapped |
| CAR, the grip plot, before a start | "NO WHEEL'S SLIP IN THIS PROGRAM YET", 1.2 px at 1100 | a shorter form there |
| CAR, the gearbox's block | "DUAL CLUTCH" 1.5 px, "EIGHTEEN-SPEED" 7.4 px | smaller type; or GEARBOX, and under it "18 GEARS" until one is in (VER-E's LOW) |
| DYNO, the third trace, none chosen | "Choose a quantity recorded with the runs...", 14.0 px at 1100 | wrapped |
| VALVES, a two-stroke with no power valve | "NO POWER VALVE: ...", past its card at 1600 | two lines |
| EXHAUST, a two-stroke before a start | "no port pressure from the Scope yet", the port's opening edge through it | in the open span, where it has room |
| LISTEN, ten sources at one place | the ten names cut at both ends of the plan | as many as fit, and "3 MORE" |

**The gearing's list, the rule:** each gear's words by its line's end, a line of text apart, climbing from the first gear's as before; the whole column then comes down as far as it must to stay in the card. With more gears than lines, every second (or third) down from the top gear, with the one it is in, and at its top "EVERY 2ND OF 18". The lines of the chart are all drawn. By picture at 1100 with 18 gears running and with 6 before a start; by the check at 1100, 1280 and 1440, before a start for every build, and running for every build in the nightly.

*Breaks, each red:* every card 20 px narrower (10,468 finds) and 20 px shorter (3,792); the column never brought down (167); each of the other mends taken back, LISTEN's but for one: its find was red in both parts that have such a build before it was mended. **Not held by a case:** showing every gear of the eighteen: they still end inside the card, over the place of SHIFT POINT.
MEASURED, Linux: the `ui.` entries 494 of 494; the six nightly parts green; lint clean. The whole tier 1103 of 1103 and `asan` 494 of 494 on the round after (`fp-round2` ab525c5: the 28, B's v4, the six, C's keys df780aca, `fp-preparing`, this), 19:57 UTC, one run each. C refiles the keys once more: the run that counts comes after.

**NOT SEEN, and said in the test's head:** a word whose top or bottom a clip cuts (a list half scrolled); a word left out for want of room; a word altogether outside its card; a card that is no rounded rectangle.

**Found beside it, OLDER, NOT MENDED: CAR's GEARING chart is wrong for a truck's eighteen-speed.** The simulator gives that box eighteen gears and ratios of its own (`vehicle.fm`, `gearing()`); the chart draws `car.gears` and `car.ratio` of the file, which it does not read there: `diesel-v8-truck` shows six gears, every one 107 km/h at the limiter, and its top speed is reckoned from them. READ in the simulator, seen in a picture. Six files have the box. The same is to be asked of `car.autoGearing`, where the simulator chooses the ratios. The page's owner's, or mine on a word.
To read: VER-E.
