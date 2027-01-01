# ENGINE's layout and its cylinder count: what the page does today (IE-C, 31 Dec 2026, 09:54 UTC)

*The owner, 31 Dec: "the engine layout (V6, I6, V8, etc) is confusing with the cylinder count selector." This is the reading the proposal starts from; the proposal, with pictures for the owner, is IE-3's. No file is written before the owner has chosen.*

## In plain words

**On nearly every engine the Layout list does not set the layout.** All 83 shipped whole engines are "My own engine". On those, the cylinders come from the rows under CYLINDERS (how many, each bank's angle, each cylinder's bank, crank pin and turn), and the list above them, titled BASED ON, sets only what is left over: the headers' shape, the idle, the redline's base, the inertia. So the page shows two answers to "what engine is this", and nothing keeps them together.

## Measured: the 3.5 L V6 (`v6-35-na`), one control moved at a time

| What a person does | What the page and the engine do |
|---|---|
| Picks **Inline 6** in the Layout list | **The engine stays a V6:** the drawing, the banks and the firing do not move. The line under the name at the top now says "Inline 6, 3.5 L". |
| Moves **Cylinders** from 6 to **8** | **Refused.** The row says 8; the drawing, the title and the engine are the list's V6 with 6. In amber: "CUSTOM LAYOUT REFUSED: THE DIAL'S RUNS. TWO OF ITS CYLINDERS FIRE TOGETHER". |
| Moves it to **5** | A V6 with its last cylinder gone: 2.88 L, firing 120-120-120-120-240. The line at the top still says "V6, 3.5 L". |

**More cylinders are nearly always refused,** because the new ones have no crank pin of their own yet, so they fire with another. Every count from 1 to 16, by `engine.layoutRefused`:

| Engine | Runs | Refused |
|---|---|---|
| `v6-35-na` | 1 to 7 | 8 to 16 |
| `twin-cam-roadster-18` (inline 4) | 1 to 4 | 5 to 16 |
| `flat-plane-v8-45` | 1 to 9 | 10 to 16 |

*(Tried on the round's stack with tee-headless, stopped engine. What a listed engine, one not "My own", does: there is no count on the page, and the list is the layout. Read, not tried.)*

## What is there to build on (read)

- `ui/views/engine/EngineSidebar.cpp`: `sidebar()` makes the rows; `toCustomWrites()` already writes a listed layout as one's own engine, with every bank, pin and turn right, keeping the bore and stroke; `kPresetCount` is 17: single, three twins or so, inline 3 to 6, flat 4 and 6, V6, two V8s, V10, V12, the rotary and the others of `sim/core/layouts.fm`.
- So **one choice** (the arrangement and the count as one thing) can write both the cylinders and the list's dial in one step, one undo, and they cannot disagree again. No line of the simulator.

## What the proposal has to answer

1. **One choice**, by arrangement (inline, vee, flat, rotary), each with the counts it can have. Counts we have no crank for: not offered, or made even-firing by rule? (A V4, a V16 and a W stand among the builds or in a person's wish and not in the list of 17.)
2. **The size when the count changes:** keep each cylinder (a V6 made a V8 grows by a third) or keep the litres?
3. **The angles, pins and turns by hand:** still there, further down, for who wants them; and what the choice says then ("Your own, from a V6").
4. **A build already open that matches no choice** (`vr6-28` is based on Inline 6; `bike-triple` is 3 cylinders based on a crossplane four): nothing in it may change by opening the page.
5. **The rest that hangs on the count:** headers, the cams' cylinders, the individual throttles, the ECU's maps gone stale: what is kept, what is said.
