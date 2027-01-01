# A bank's angle dragged: two cylinders fire together that should not (IE-3, 31 Dec 2026)

*The lead's question of 19:34 UTC, from [HEAT's glide](heat-open-duck.md), 13. Sections 1 to 4 are the page as proposed, before the code. **Worked out** below is arithmetic on the shipped cranks by the simulator's own rule; **read** is read. Nothing here was heard or run in the simulator by me.*

## 0. Written: two files over `ie3-layout-6` (1 Jan 2027)

| File (`patches/`), in this order | What |
|---|---|
| **`ie3-bank-drag-2.patch` `9ef4ccc1`** | a row moved by hand carries the revolution |
| **`ie3-pin-table-carry.patch` `bbd9a367`** | the same for a pin in the CRANK PIN table |
| `ie3-bank-drag.patch` `75d89375` | v1, over `ie3-layout-5`: kept to compare |

Both are `git am` files, touch no `sim`, and lie at 20b and 20c of [P's order](p-next-sim-window.md).

**What a person gets**
- A bank's angle or a pin moved on its row (dragged, wheeled, **typed**, stepped by the keys, a controller or the accessibility) takes its cylinders' revolutions along, in one undo step.
- A V8's bank dragged from 45 to 30 and 45 typed back is the V8 again: the saved bytes, and the simulator's own firing, 90 apart.
- Three things state both fields as they are written: a value set to its default, a file opened, the assistant.
- Under "By hand": "Fires: 85, 90 and 95 deg apart". In amber under 20 degrees: "CYLINDERS 1 AND 6 FIRE 5 DEG APART". Never a refusal.

**The cost, accepted:** someone who types a revolution first, and then an angle that crosses the turn, finds the revolution flipped; the "Fires" line shows it.

**KNOWN, with the first file alone:** a pin moved in the CRANK PIN **table** carries nothing. The second file mends it.

**KNOWN, in both:** "Fires" and the amber show when the hand lets go, not during the drag (the page is made again then); the FIRING drawing follows all along. The assistant's edits are not carried; the amber covers them.

**Readers, both files:** VER-G: GO, the page ([ver-g.md](ver-g.md), 63). VER-F: GO, the kit ([ver-f.md](ver-f.md), 95). Nothing open.

### Over HEAT's glide: `patches/ie3-bank-glide.patch` `1ef8f363` (1 Jan, 03:10 UTC)

**Never without the glide:** red without it, by design. Tests only, one case, `build.bank.glide`, in `BankDragTests.cpp`; it lies plain after `ie3-pin-table-carry`.

The crossplane V8 of `ref-12` idles in the host. The host is played on the test's own thread, block by block, and its count of engines made (`nMade`) is read between two blocks, so nothing races.

| | Engines made | Silence |
|---|---|---|
| A bank dragged through the page, 12 degrees over the turn, back to where it began and out again, in one hand | **0** | none |
| The angle alone over the turn, as a page without the rule writes it | **1** | one |

**MEASURED** on the duck stack (`37c299c1`) with `wip-heat-glide-NOT-FILED.patch` and both bank files: green; lint 0; the other six bank cases green there. Broken: the revolution not carried, red; the glide taken out of `sim` and host, red. No tier and no night on that stack.

**Over the glide as FILED** (`heat-angle-glide` `e0ea07d6`; 1 Jan, 05:16 UTC; on the window's 32 with `h2-opened-parts-v2`, `heat-switch-keeps-v2` and `heat-open-duck-v2`, `sim` `b4435b58`): green, and the same two breaks red.

**Found there, HEAT's to mend:** the layout **V6 15 degrees picked is never silenced**, over any of four engines (3 of 3 moments each; the switch up to 5.1 times an idle, 1.25 allowed); the other 29 choices are. MEASURED: without `host_->openingNot()` in `Build::openingBy` it is silent, 0.73. READ: that line takes back the silence the layout or the count had asked for in the same pick.

### Lines outside my paths, each granted

| File | What | Patch |
|---|---|---|
| `ui/kit/inspect/FieldInspector.h`, `.cpp`, `RowsPage.h` | a value moved on a row is told, with the value it had | first |
| `ui/app/Workspace.h`, `AppFrame.cpp` (2 lines) | it reaches the page | first |
| `tests/ui/InspectTests.inc`, `CMakeLists.txt`, `build/PageStandsTests.cpp` | the cases; the law of `stands.roll` | first |
| `ui/kit/bind/Binding.h`, `.cpp` | a cell written is told, with the value it had | second |
| `ui/app/AppFrame.cpp` (1 line) | the frame gives the table the page's word | second |
| `tests/ui/BindTests.inc`, `CMakeLists.txt` | the kit's case | second |

**The kit's public shape (`Binding.h`), READ:** `fieldWidget()` has one new argument, last and with a default. It is called in five places (`Binding.cpp`, `AppFrame.cpp`, `RowsTests.cpp` twice, `BoreFloorTests.cpp`), each by its five arguments as before but the frame's. `GuiPanel::Options` has no new member. `ArraySource` is private to `Binding.cpp` and made in one place. So no initialiser shifts.

**The law of `stands.roll`, by ruling:** that field, and exactly what the page says goes along with it (`goesAlong`); any other write is red. It holds a typed number too now.

### The cases

| Case | Holds |
|---|---|
| `build.bank.turn` | the rule over the 18 layouts, every bank and pin, there and back; the simulator's own precision at the turn |
| `build.bank.drag` | through the page: wheeled, dragged, typed; one undo step; 45 to 30 and 45 typed back; a revolution set by a person stays |
| `build.bank.typed` | every bank and pin of the 18, both ways, dragged by the pointer, then the first number typed back: the revolutions as before (332 drags, 60 over the turn) |
| `build.bank.card` | the card over the drawing: its pin carries |
| `build.bank.says` | the words; the amber at 19 and not at 21; the last to fire and the first |
| `inspect.moved` | the kit's rows: told once a move, inside its gesture; not for a default, nor a move that moved nothing |
| `build.bank.table` (second file) | the table's pin dragged, typed, stepped by a controller |
| `page.array.moved` (second file) | the kit's table: told once a cell, in its one undo step; not for a cell that did not change; the same hand leaves the same values with no word given |

### Measured (1 Jan, 00:21 to 01:02 UTC, Linux; on the window without the wall and with `ie3-layout-6`, `sim` `9ed65767`)

| | The first file alone | Both |
|---|---|---|
| `ui`'s day tier | 507 of 507 | 508 of 508 |
| Lint | 0 | 0 |
| After one case was mended (`build.bank.card`), its entry and six near it | 7 of 7 | 8 of 8 |
| Tree, as filed | `4a390381` | `102f1dec` |

No golden moved. The simulator's and the host's own tests were not run: no line of theirs is touched. **The night, over both: 30 of 30** (1 Jan, 01:02 to 01:53 UTC, alone; tree `102f1dec` before and after; 15,372 MB free before, 15,371 after).

**Broken on purpose, 18: 17 red.** In the first file: a typed number not told; the move without its gesture; a default told; a move of nothing told; the accessibility not told; the drag not told; the card not wired; the rows not wired; the amber at 10; the amber blind to the last and the first; a pin carrying nothing; the revolution never carried; a companion too many. In the second: the frame giving the table no word; the table not telling; telling before it writes; telling every cell. Green, with no behaviour changed that a case could find: the angle and the pin taken from each other in double and then made a float. The card not wired was green at first: its case stood on a cylinder whose pin crossed no turn; the case was mended and it is red.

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
