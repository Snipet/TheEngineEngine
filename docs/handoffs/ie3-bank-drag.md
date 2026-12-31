# A bank's angle dragged: two cylinders fire together that should not (IE-3, 31 Dec 2026)

*The lead's question of 19:34 UTC, from [HEAT's glide](heat-open-duck.md), 13. A page, no code. **Worked out** below is arithmetic on the shipped cranks by the simulator's own rule; **read** is read. Nothing here was heard or run in the simulator by me.*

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

**What a real engine does:** pins fixed, one bank moved by 5, a V8 fires at 85 and 95 in turn. Uneven, true, and worth hearing. It is what the good direction gives today.

**A pin dragged does the same**, by the same sum.

## 3. Proposed

**The rule.** An angle written by hand (a bank's or a pin's) that carries a cylinder over the turn flips that cylinder's revolution, in the same gesture and the same undo step. Nothing else is written.

- It never overrules a person: a revolution they set stays, and flips only as the crank itself would carry it.
- Worked out for all 18 layouts, every bank and every pin, 60 degrees each way and back: 39,840 steps, none wrong.
- **The glide:** the firing angles then move by the drag's own step and no more. **For HEAT to answer:** the simulator still sees a `fireRev` move at that step, which its list ducks and remakes. If it compared where the cylinder fires, not the two fields, there would be no other engine and no silence there.

**Said on the page.** The intervals on the line over the fold when a crank is by hand and uneven: "By hand, from V8 crossplane; fires 85 and 95 apart". And in amber where two fire within 20 degrees: "CYLINDERS 1 AND 6 FIRE 5 DEGREES APART". **20 is judgement:** the least gap of any shipped engine that runs is 45 (the V16s). Real racing engines have fired pairs nearly together on purpose, so it is a word and never a refusal.

**Where it is written, three ways:**

| | Covers | Costs |
|---|---|---|
| **(a) The inspector asks the page** what goes along with a value, and writes both. **My pick** | dragged, wheeled, typed, stepped by the keys or a controller, set to default | a seam in `ui/kit/inspect` and `ui/app`; the assistant's edits are not covered, the amber word is |
| (b) `Build` does it at each write | the assistant too | a field written changes another, for every writer: one who sets the revolution first and the angle after gets it flipped. C's file |
| (c) The simulator reads the angle otherwise | everything | another meaning for builds already saved: no |

## 4. What it changes in `ie3-layout-5`

Nothing. A file of its own after it, with a case over the 18 layouts as worked out here, and one that a revolution set by a person stays.

**To be ruled:** (a) or (b); the 20 degrees; the grant for the seam.
