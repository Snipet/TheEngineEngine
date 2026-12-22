# IE-C: the cams on the shared handle (22 Dec 2026)

*Package IE-C of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), sections 3, 4 and 6): `ui/views/valves`
and its tests. Patches only; no code pushed. The handle it will call: [ie2-handle.md](ie2-handle.md).*

## State (22 Dec, 10:59 UTC)

| Patch (`patches/`) | State |
|---|---|
| `iec-valves-handles-pinned.patch` (base `3a4db99`; one new test file) | Filed. Builds with no warning, lint ok, its four cases pass, every break fails. **The whole default tier is running: no count yet.** |
| The cam lobes on the shared handle, behind `--pilot valves` | Waits for IE-2's patch |

## What today's handles do (`tests/ui/views/ValvesHandleTests.cpp`)

Six handles: a ring at each peak, a mark at each seat event. Dragged through `HeadlessHost`, on stage A, on stage B and on free valves.

| Handle | Moves |
|---|---|
| Peak, across | The centreline, a degree a degree (the exhaust's counts the other way) |
| Peak, up and down | The lift |
| Seat mark | The seat duration, two degrees a degree, about the centreline; the 1 mm duration by the same amount |
| A free valve's peak | Its opening and closing together, and the lift |
| A free valve's seat mark | That event alone |

No other field moves. The build is written at every move of the hand (so the sound follows; that a cam is heard at once is the plan's
own measurement, not repeated here). One drag is one undo step, and undo puts every value back.

`valves.handles.moves`, `.scale`, `.reach`, `.pedals`. Each runs over a list of stages: the new one joins the list and the checks stay as they are.
Amounts are held to half a step (0.5 degree, 0.05 mm), because the shared handle lands on round steps and today's writes whatever the pixel gives.

### Each check broken once in `ValvesWorkspace.cpp`

| Broken (line in the unbroken file) | Fails (line in the test) |
|---|---|
| 553, a value written 0.6 too far on one handle | `moves`, 154 |
| 601, the 1 mm duration not written | `moves`, 154 and 158 |
| 258, nothing written until the release | `moves`, 136 |
| 258, a gesture a move | `moves`, 137 |
| 370, the lift's axis refitted during a drag | `scale`, 183; `moves`, 143 |
| 535, a reach of 16 px | `reach`, 204 and 206 |
| 540, the last handle in reach and not the nearest | `reach`, 220 |
| the workspace takes keys while it is dragged (`key()` added) | `pedals`, 247 |

## Faults in today's handles (measured in a scratch case, 1100 x 700, not kept)

1. **A click changes the engine.** Pressing a ring 7 px off its centre and letting go moved the centreline from 108 to 115.6 degrees and the
   lift from 12.4 to 12.05 mm. Even a click dead on the ring leaves an undo step that changes nothing you can see (107.99998). The shared handle's relative drag ends both.
2. **Past the end of the range the ramps are lost.** A seat mark pulled out past 360 degrees and back to where it was taken
   leaves 268 and 248 degrees where it was 268 and 244; pulled in past 140 and back, 268 and 228. The two durations hit their limits separately.
3. **The stage can change under the hand.** If stage B engages during a drag, the drag goes on in stage B's fields: B's centreline
   jumped from 106 to 118.9 degrees and its lift from 13.8 to 12.4 mm.
4. **Escape does nothing in a drag** (the plan says so; confirmed).
5. **A free valve with stage B engaged is drawn wrongly, and its ring is dead up and down.** The stage draws B as a free valve. The simulator
   always runs B as a cam (`sim/valvetrain/lab.fm:170`). The ring stands at B's lift and writes A's.

## What the plan has slightly wrong about VALVES

- **"Steps: none" also means no fine control:** one pixel is 1.06 to 1.22 degrees of crank at the frame's two sizes, so 2.1 to 2.4 degrees of duration,
  and 0.03 to 0.11 mm of lift. Whole degrees suit a drag; a step of 1 mm of lift (the handle's default) does not. I will give the lift 0.1 mm, and 0.01 with Shift.
- **"The scale is refitted at every change"** is not so here: VALVES already keeps its lift axis during a drag.
- **The rings stand on the parked lobe, not on the one that runs.** With a phaser 40 degrees out the ring is 37 px from the peak of the solid
  curve. I would leave it: the parked lobe is what the fields say, and it does not move under the hand.

## How the new handles go behind `--pilot valves`

One class, two factories. `makeValvesWorkspace` stays as it is; `makeValvesPilotWorkspace`, named in a new one-line `ui/views/valves/pilot.h`,
makes the same `ValvesWorkspace` with a `HandleSet` in it.

- **Without the set** every line that runs today still runs, so the default's drawing is the same by construction, and today's 15 `valves.*` goldens
  and 2 `frame.valves` ones prove it.
- **With it** the editor's own rings and marks are not drawn and its hit test answers nothing on a four-stroke; the set does both. The curves, bands,
  numbers, ring, bench and lower panels are the same code.
- **The duplication** is the old hit test, drag and marks, about 90 lines, which go when the pilot becomes the default.
- **A handle for each thing it edits:** six for stage A, six for stage B, six for free valves, of which six show. Each then has its own fields, range and default,
  and fault 3 cannot happen: a held handle keeps its stage.
- **A two-stroke's ports** keep today's marks in the pilot (phase 1's remainder).
- **New goldens:** `valves.edit.*` files only, listed with a reason each when the patch is filed.

Nothing is needed outside my paths, except IE-2's own line in `ui/CMakeLists.txt`. The help text of `--pilot` in `app/Options.cpp:364` names GARAGE alone;
one word there would name VALVES.
