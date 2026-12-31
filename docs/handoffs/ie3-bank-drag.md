# A bank's angle dragged: two cylinders fire together that should not (IE-3, 31 Dec 2026)

*The lead's question of 19:34 UTC, from [HEAT's glide](heat-open-duck.md), 13. Sections 1 to 4 are the page as proposed, before the code. **Worked out** below is arithmetic on the shipped cranks by the simulator's own rule; **read** is read. Nothing here was heard or run in the simulator by me.*

## 0. Written and filed: `patches/ie3-bank-drag.patch` `75d89375` (31 Dec, 22:00 UTC)

**Lay it after `ie3-layout-5`** and what that lies on. It is (a) of section 3, as the lead granted it.

**What a person gets**
- A bank's angle or a pin **moved** (dragged, wheeled, stepped by the keys or a controller) takes its cylinders' revolutions along, in one undo step.
- One **stated** (typed, or set to its default) means what it says: nothing else is written. This is narrower than section 3's table, which had typing in it.
- Under "By hand": "Fires: 85, 90 and 95 deg apart". In amber under 20 degrees: "CYLINDERS 1 AND 6 FIRE 5 DEG APART". Never a refusal.

**Lines outside my paths, each granted:** `ui/kit/inspect/FieldInspector.h`, `.cpp`, `RowsPage.h` (a call after a value is moved); `ui/app/Workspace.h`, `AppFrame.cpp` (it reaches the page); `tests/ui/InspectTests.inc`, `tests/ui/CMakeLists.txt`, `tests/ui/build/PageStandsTests.cpp`.

**A test's law changed, by ruling:** `stands.roll` held that a wheel's notch writes one field. It now holds: that field, and exactly what the page says goes along with it (`goesAlong`); any other write is red.

| Case | Holds |
|---|---|
| `build.bank.turn` | the rule over the choices, every bank and pin, there and back; the simulator's own precision at the turn |
| `build.bank.drag` | a drag through the page: the firing moves by the drag and no more; one undo step; a revolution set by a person stays; a typed value carries nothing |
| `build.bank.says` | the words, plain and amber |
| `inspect.moved` | the kit: told once a move, inside its gesture, with the value before; not for a value typed or set to its default |

**Measured, on the tip with H2's six and `ie3-layout-5` under it:** `ui`'s day tier 505 of 505, lint 0; its night 30 of 30, alone (21:10 to 21:28 UTC). No golden moved. Broken on purpose: 12 of 13 red; the thirteenth changed no behaviour. The new law of `stands.roll` broken five ways: 5 red, "a companion moved unasked" among them.

**Not in it:** the case over HEAT's glide (no engine made again by such a drag). It is red without the glide, so it goes in a file of its own beside it. The assistant's edits are not carried; the amber word covers them.

## In short

1. **It is the fields' doing, not an engine's.** A bank moved by 5 degrees leaves two cylinders 5 degrees apart; on the real crank they stay 85 apart (a V8).
2. **The cure is one rule:** when an angle carries a cylinder over the turn, its "fires on revolution" goes over with it, in the same step. Worked out over 39,840 steps of drag: the firing is the real crank's in every one, and the fields are back as they were when the drag comes back.
3. **It needs a small seam** in the inspector (`ui/kit/inspect`, `ui/app`): not mine today. `ie3-layout-5` does not change.

## 1. What happens today (read)

- **BY HAND is a heading, not a mode.** There is no "on": the bank's angle is a row under it, folded, and it writes whenever it is moved. So there is one case to answer, not two.
- A layout picked writes the count, bank angles, each cylinder's bank, pin, revolution and place. A drag of an angle writes **that angle alone**.
- At the first step the page stops naming the choice and says "By hand, from V8 crossplane". The FIRING drawing on the stage shows the intervals. Nothing is said unless two fire within half a degree: then the crank is refused.

## 2. Why, by the angles

A cylinder fires where its pin comes under its bank: angle less pin, **taken from 0 to 360**, and a turn later where its revolution says 1. A cylinder standing at 0 and moved by -1 is read as 359, on the same revolution. It has moved by +359 where the crank moved it by -1.

**Every layout with banks has such a cylinder** (cylinder 1 at least). Down past the turn it goes; up, never. That is why one way of the drag is wrong and the other is right.

| One bank moved by 5 degrees, the wrong way | Least gap told | On the real crank |
|---|---|---|
| V6 (60, 90 and 15), flat 6 | 5 | 115 |
| V8 crossplane | 5 | 85 |
| V10 | 5 | 67 |
| Flat 2; flat 4 | 5 | 355; 175 |
| W12; W16 | 5 | 55; 40 |
| V-twin 45, 60, 90 | 40, 55, 85 | 320, 305, 275 |
| V4 uneven | 85 | 95 |
| V4 even, V8 flat-plane, V12, V16 | right | two cylinders cross together and change places: the beat is the same, the order along the crank is not |

At 1 degree the gap told is 1, at 15 it is 15: always the drag itself. **24 of the 80 drags** (each bank, each way) tell a wrong gap.

**What a real engine does:** pins fixed, one bank moved by 5, a crossplane V8 fires 85, 90 and 95 apart (90 where one bank fires twice running). Uneven, true, and worth hearing. It is what the good direction gives today.

**A pin dragged does the same**, by the same sum.

## 3. Proposed

**The rule.** An angle written by hand (a bank's or a pin's) that carries a cylinder over the turn flips that cylinder's revolution, in the same gesture and the same undo step. Nothing else is written.

- It never overrules a person: a revolution they set stays, and flips only as the crank itself would carry it.
- Worked out for all 18 layouts, every bank and every pin, 60 degrees each way and back: 39,840 steps, none wrong.
- **The glide:** the firing angles then move by the drag's own step and no more. **For HEAT to answer:** the simulator still sees a `fireRev` move at that step, which its list ducks and remakes. If it compared where the cylinder fires, not the two fields, there would be no other engine and no silence there.

**Said on the page.** The intervals on the line over the fold when a crank is by hand and uneven: "By hand, from V8 crossplane", and under it "Fires: 85, 90 and 95 deg apart". And in amber where two fire within 20 degrees: "CYLINDERS 1 AND 6 FIRE 5 DEGREES APART". **20 is judgement:** the least gap of any shipped engine that runs is 45 (the V16s). Real racing engines have fired pairs nearly together on purpose, so it is a word and never a refusal.

**Where it is written, three ways:**

| | Covers | Costs |
|---|---|---|
| **(a) The inspector asks the page** what goes along with a value, and writes both. **My pick** | dragged, wheeled, typed, stepped by the keys or a controller, set to default | a seam in `ui/kit/inspect` and `ui/app`; the assistant's edits are not covered, the amber word is |
| (b) `Build` does it at each write | the assistant too | a field written changes another, for every writer: one who sets the revolution first and the angle after gets it flipped. C's file |
| (c) The simulator reads the angle otherwise | everything | another meaning for builds already saved: no |

## 4. What it changes in `ie3-layout-5`

Nothing. A file of its own after it, with a case over the 18 layouts as worked out here, and one that a revolution set by a person stays.

**Ruled (the lead, 31 Dec, 19:40 UTC):** the rule, yes; (a), by the gesture: a drag, the wheel, a step carry it; a value stated (typed, set to its default, a file, the assistant) means what it says. 20 degrees, with its ground beside it.

## 5. Written, not filed (31 Dec, 20:57 UTC)

Over H2's six and `ie3-layout-5`.

- **The rule** is one pure function, `ui/views/engine/CrankTurn.h`: it knows cranks, so it is not the kit's. The assistant writes values only (`set_fields`), so there is no nudge of its to give it to.
- **Outside my paths,** by the grant: `ui/kit/inspect/FieldInspector.h`, `.cpp` and `RowsPage.h` (`setOnMoved`: a value was moved from where it stood, inside the move's own gesture); `ui/app/Workspace.h` (`inspectorMoved`, nothing by default) and `ui/app/AppFrame.cpp` (two lines: the list and the card). No other page changes.
- **For HEAT:** the angle is written first, the revolutions straight after it, in one gesture and one undo, nothing between.
- **The page:** "Fires" under "By hand": `v4-65` 115, 180 and 245 deg apart, `ref-14-v10-72` evenly, 72. Amber where two fire within 20: no shipped engine outside `combo/`.
- **Cases:** `build.bank.turn` (18 layouts, 332 drags, 7304 uneven steps and back), `build.bank.drag` (through the frame; the simulator's own `lay.fire` read back), `build.bank.says`, and the kit's `inspect.moved`. Twelve breaks red. A thirteenth stays green and is no behaviour: the angle taken in double and not in the simulator's precision, which its own rounding at the turn makes the same.
- **Not done:** `build.page.stands.roll` is red, for it wants a notch to change one field and a bank's angle now takes two revolutions with it: asked. The night. A drag over HEAT's glide, when it is filed.
