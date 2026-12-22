# IE-3: the cylinder in ENGINE, taken by hand (22 Dec 2026)

*Package IE-3 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), section 4's row "Cylinder size", section 6):
`ui/views/engine` and `tests/ui/views/EngineEditTests.cpp`. Patches only; no code pushed. The handle it will call:
[ie2-handle.md](ie2-handle.md).*

## State (22 Dec, 11:30 UTC)

| Patch (`patches/`) | State |
|---|---|
| `ie3-engine-pilot-stage.patch` (base `37e6520`, sha256 `d6f001e70d1080a1`...) | Filed. Built with no warning, lint ok, its six tests pass, 16 breaks each caught. **The whole default tier is running: no count yet.** Nothing can be dragged yet |
| The four handles on IE-2's patch | Next. IE-2's patch is filed; two additions agreed with it are not (below) |
| The window test | On the lead's word |

## What is there

- **`--pilot engine`**: ENGINE's own class with a flag, no second stage. Bore, stroke, rod and compression are always dimensioned, thin, their
  numbers level. The size, both ratios and the piston speed stand under the drawing. A rotary and a two-stroke draw exactly the default's stage (tested).
- **The hold.** While a hand is on a part the scale and top dead centre stand still, and the old outline is a ghost. A part that outgrows the room is cut at
  its edge until it is let go. Until the handle is wired only a test can start it (`engineHold`).
- **The default stage does not move.** `engine.edit.today.*` were made from the stage as it was before this change, and pass on it after.
- **`CylinderEdit.h`**: what a new size writes, and what stops it.

### A listed engine's bore

One write sets both fields: displacement = cylinders x pi/4 B^2 S, and bore over stroke = B / S. The stroke stands while the bore is pulled.

**86.0 x 86.0 is reached exactly, read back.** The two fields hold a displacement and a ratio, so 0.086 itself is nowhere in the file. Worked back out of floats it can
be off by some nanometres (86.0000017 mm). So the reading answers the round size, in tenths of a micron, that writes the very numbers the document
holds, when there is one. That covers every 0.0001 mm and every thousandth of an inch. Measured:

- All 16 listed piston layouts at five sizes, rounded to floats: exact.
- The real `Build` in a scratch program, not kept: 174 of 174 shipped listed builds read 0.086 x 0.086. The simulator's own bore for a listed four is then 0.085999995 m.
- The bore pulled out and back in 600 moves: the stroke has not drifted.

### The stops

Each is where the simulator holds the size silently, and says why (`engine.edit.limits` proves both sides of each).

| | A listed engine | Your own |
|---|---|---|
| A cylinder | 30 cc to 5 L, and the displacement's own 50 cc to 30 L | 30 cc to 5 L |
| Bore over stroke | 0.5 to 2 | 0.3 to 3 |
| Rod | not read | 1.1 to 3 strokes; a stated rod also stops the stroke |

## What the plan has wrong

1. **A listed engine has no rod to take (read, and run).** The simulator reads the rod's length only on an engine of your own (`sim/engine.fm:480`). A listed four with 0.2 m
   stated still ran at 3.3 crank radii. The plan promises the rod on both. I would show a listed engine's rod dim, with no handle, and say why.
   **The lead's to rule.**
2. **"The build holds exactly 0.086" (section 6, done 1)** can be true of your own engine only. For a listed one: the stage reads exactly 86.0, as above.
3. **Bore over stroke is clamped silently too** (the table above); the plan's row names only the volume and the rod.

## Found on the way, not mended

- **DERIVED's piston speed can be out of date in today's ENGINE (read, not run in the application).** It uses telemetry's redline, read only when the build changes
  (`EngineWorkspace.cpp:343` and `:381` before this patch), so after a new stroke it can keep the speed the engine had before. The pilot uses the build's own redline.
- **Today's section writes INTAKE under the cam's nose** when the lobe points up. The pilot does too; I left both alone.

## Agreed with IE-2 (22 Dec), in its second patch

- `pairRefused` and `setPair` on a handle: "103 x 52" typed at 100 x 50.5 is an engine, though 103 with the old stroke is not.
- `busy()`: the handle a drag, or an open burst of the wheel or arrows, holds. The scale is kept while there is one.
- `fixed` on a place: a dimension and number nobody can take, for a listed engine's rod.

## New goldens

| File | Why |
|---|---|
| `engine.edit.today.{own,listed}.{small,large}` | the default stage, held still through the pilot |
| `engine.edit.{own,listed}.{small,large}` | the pilot at rest, at the frame's two sizes |
| `engine.edit.held.bore` | a bore pulled from 86 to 100 mm at the scale held, with its ghost |

I looked at the pilot's own.small, own.large, listed.small and listed.large, and at held.bore before its last small change of margins.

## Each cure broken once (line in the unbroken file)

| Broken | Line | Fails (`EngineEditTests.cpp`, or a golden) |
|---|---|---|
| The scale refitted while held, in the drawing | `EngineWorkspace.cpp:852` | golden `held.bore` |
| The scale refitted while held, in the places | `:1200` | `hold` 209 |
| Top dead centre moves with the head | `:856` | golden `held.bore` |
| No ghost | `:962` | golden `held.bore` |
| A two-stroke dimensioned | `:1075` | `stage` 193, 194 |
| The default stage dimensioned | `:1075` | goldens `today.*` |
| The piston speed at telemetry's redline | `:389` | goldens `own.*`, `listed.*` |
| A number over the words | `:1101` | `stage` 167, 178 |
| No round reading | `CylinderEdit.cpp:119` | `arithmetic` 278 |
| The ratio not written | `:134` | `arithmetic` 278 |
| An unset engine of your own given one field | `:139` | `arithmetic` 319 |
| A stated rod does not stop the stroke | `:190` | `limits` 391 |
| A listed engine's ratio as your own's | `:44` | `limits` 392 |
| No 5 L stop | `:34` | `limits` 391 |
| The displacement's range not a stop | `:54` | `limits` 391 |
| `runsTo` answers the fallback | `:258` | `figures` 435 |

## Outside my paths, to come

`app/Options.cpp:364`: the help text of `--pilot` names GARAGE alone; ENGINE's name belongs there when this lands.
