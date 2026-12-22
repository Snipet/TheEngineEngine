# IE-3: the cylinder in ENGINE, taken by hand (22 Dec 2026)

*Package IE-3 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), section 4's row "Cylinder size", section 6).
Patches only; no code pushed. The handle it calls: [ie2-handle.md](ie2-handle.md).*

## State (22 Dec, 12:58 UTC)

| Patch (`patches/`) | What | sha256 |
|---|---|---|
| `ie3-derived-redline.patch` (on the branch alone) | Today's stage: the piston speed follows the redline the engine runs to | `83793c55231b9208bf5aaacfb1fe1063f509e5b45eac5ca8c521f420b3c45f97` |
| `ie3-engine-pilot.patch` (last in the order below) | The four handles, behind `--pilot engine` | `590ca05cc42dc4ca237c8cc9124b5be5a4430ef60f144a7dcdfe1eba6caf9b7f` |

`ie3-engine-pilot-stage.patch` (dimensions, no handles; whole tier 766 of 766) is folded into the second and gone.

**Order** (`git am`): `ie3-derived-redline`, `ie1-fielddoc-gesture`, `ie2-handle`, `ie2-handle-2`, IE-C's four (its pilot last), `ie3-engine-pilot`.

**Run, Linux, on that whole stack** (IE-C's pilot as `705136ae`):

- No warning; lint ok (650 sources). **The whole default tier: 817 of 817.**
- **Two lines changed after that tier and the breaks:** the compression's ": 1" is left off where a held bore leaves it no room (it was cut). After it: full build with no warning, lint ok, the
  362 of 362 `ui.` cases of the default tier. The pilot's own goldens were made again; no other moved. **The whole tier on this code, the patch as filed: 817 of 817, and the five nightly cases below 5 of 5.**
- **Correction.** The filing before this one (`be056f11`) said all 362 passed. That was false: `engine.edit.stage` failed, a listed engine at the small size having lost its ": 1". Do not use it.
- **Nightly cases that open or drive ENGINE, 5 of 5:** `shell.workspace.engine`, `ui.build.reverse`, `ui.frame.pictures`, `ui.build.inspect.pictures`, `ui.stages.help.pictures`.
- **The redline patch alone, refiled** on the reviewer's four survivors (VER-F): no warning, lint ok, ENGINE's eleven cases pass. **Its own whole tier and the nightly cases are running: no count yet.**
  The pilot's counts above were made on its first filing (`68774a10`), whose code is the same but for a counter the test reads.
- **Compiled by the dev tree** (the lead's rule of 12:42): every file both patches change, `app/Options.cpp` among them (read in its `compile_commands.json`).
- **IE-C has refiled its four since.** Mine still applies on them and on the branch at 12:26; that newer stack is **not built or run**. IE-C's pilot now also needs IE-1's
  `ie1-f6` and `ie1-card-on-handle`, which I have not tried with mine.

**Not run:** macOS, Windows, a real window, a person's hand, **and a drag with the engine running**. A size still remakes the engine, so a drag can stall it until
N1's change in place lands. The window test waits for the lead's word.

## What a hand can do

| | Grip | Goes with it |
|---|---|---|
| Bore | the right wall | both walls: a millimetre of wall is two of bore |
| Stroke | the bottom mark | the crank |
| Rod | the crank's centre | the crank |
| Compression | the deck's mark, right of the head | the deck, a quarter of the hand's way: the clearance is some 9 mm |

- Whole millimetres (0.1 of compression); Shift gives a tenth of that. "86", "86.0 mm", "3.386 in" typed at each, "86 x 86" at the bore. The keyboard alone does all of it.
- One drag is one undo step; Escape leaves none and keeps redo. A mouse drag never takes the driver's keys.
- While a part is held the scale and top dead centre stand still and the old outline is a ghost. A part longer than the room is cut at its edge, its grip kept inside.
- **A press on a handle selects nothing.** A new selection would open the card of its first fields over the drawing. A press on the drawing itself opens it as today.
- **Your own engine with no bore or stroke stated** shows the dials' size, dim. The first take states both; Delete gives both back.
- **A listed engine's rod** is dim and nothing takes it. Resting the pointer on it says: "A listed engine's rod is the layout's: 3.3 times the crank's radius. Make it your own engine
  to change it." Delete does nothing to a listed engine's bore or stroke: there is no other size to give back.
- A rotary, a two-stroke and the default stage draw what they drew.

## How 86.0 is read on a listed engine

Taking the bore writes displacement = cylinders x pi/4 B^2 S, and bore over stroke = B / S. Those two fields hold floats, so the bore worked back out of them can be off by
some nanometres. `sizeNow()` rounds bore and stroke to a tenth of a micron, works out the two fields from the round pair, and answers the round pair only if they are the very numbers the
document holds. Otherwise it answers the size as worked out, never a neighbour. The grid holds every 0.0001 mm and every thousandth of an inch.

`ui.build.engine.edit` (10 s, in `ui.build.engine`; a new file, `tests/ui/build/EngineEditTests.cpp`): 174 of 174 shipped listed builds and 118 of 118 of one's own read back 0.086 x 0.086, also
after a save and a load. It also runs a listed four with a 200 mm rod stated, and the simulator keeps 3.3 crank radii.

## The stops

Each is where the simulator holds the size silently. `engine.edit.limits` proves both sides of the bore's and the stroke's; `engine.edit.said` drags to them.

| | A listed engine | Your own |
|---|---|---|
| A cylinder | 30 cc to 5 L, and the displacement's own 50 cc to 30 L | 30 cc to 5 L |
| Bore over stroke | 0.5 to 2 | 0.3 to 3 |
| Rod | not read | 1.1 to 3 strokes; a stated rod also stops the stroke |

Amber, stopping nothing: the inspector's own warnings (piston speed over 30 m/s, stroke over bore, a short rod).

## Today's piston speed (`ie3-derived-redline.patch`)

DERIVED read telemetry's redline only when the document moved, and the engine answers a new stroke some blocks later. `ui.engine.redline.followed` fails on the unmended code. No golden moves.

The first filing's case only ever raised the redline, and a longer stroke lowers it (VER-F's finding). It now goes up, down, away and back, counts how often the numbers are worked out
(`engineModelsMade`, for tests), and holds a document with a limiter of its own. Each broken once (`EngineWorkspace.cpp`, `EngineTests.cpp`):

| Broken | At | Fails |
|---|---|---|
| Never followed | 349 | 795, 800, 804 |
| Only a higher redline followed | 349 | 800, 804 |
| The drawing not asked for | 142 | 796, 800 |
| Telemetry that arrives late not taken | 389 | 805 |
| The numbers worked out at every look | 349 | 813 |
| The same, while there is no redline | 345 | 813 |
| A limiter of the document's own: worked out again for telemetry | 349 | 822 |
| The same: drawn again for telemetry | 142 | 822 |

Its case is in `tests/ui/views/EngineTests.cpp`, and the pilot's build case in a new file under `tests/ui/build`: outside the paths I was given, confirmed by the lead (12:33).

## Left alone

Today's section writes INTAKE under the cam's nose when the lobe points up; so does the pilot.

## New goldens (no existing one moves)

| File `engine.edit.*` | Why |
|---|---|
| `today.{own,listed}.{small,large}` | the default stage, made from the code before the pilot |
| `{own,listed}.{small,large}` | the pilot at rest, at the frame's two sizes |
| `held.bore`, `held.stroke` | a part held, with its ghost |
| `held.stop` | a limit reached and said |

## Each behaviour broken once, on the code as filed

Lines are the unbroken files' (`EW` = `EngineWorkspace.cpp`, `CE` = `CylinderEdit.cpp`); failures are `engine.edit.*` cases, with their line or "golden".

| Broken | At | Fails |
|---|---|---|
| The scale refitted while held | EW 899 | `hold` golden |
| Top dead centre moves with the head | EW 903 | `hold` golden |
| No ghost | EW 1009 | `hold` golden |
| The scale let go in a wheel burst | EW 327 | `hold` 314 |
| Never let go | EW 328 | `hold` 277 |
| One wall moves | EW 1257 | `hold` 268 |
| The stroke by the radius | EW 1266 | `hold` 284 |
| Compression not geared | EW 1224 | `hold` 303 |
| The grip runs off the drawing | EW 1249 | `said` 540 |
| A press on a handle selects | EW 185 | `drag` 363, `frame` 500 |
| The section stays hovered under a handle | EW 196 | `frame` 519 |
| A press elsewhere leaves the typing | EW 184 | `type` 419 |
| A listed rod can be taken | EW 1277 | `drag` 368, `keys`, `a11y` |
| Nothing says why it cannot | EW 1170 | `drag` 372 |
| A pair judged one by one | EW 1202 | `type` 411 |
| A pair written one by one | EW 1203 | `type` 407 |
| Delete does nothing (size; rod) | EW 1183; 1190 | `keys` 451; 446 |
| No stops | EW 1148 | `said` 537 |
| No doubt (rod; bore) | EW 1216; 1204 | `said` 598; 602 |
| The piston speed at telemetry's redline | EW 436 | `stage` goldens |
| A two-stroke gets handles | EW 1122 | `stage` 204 |
| The default stage dimensioned | EW 1122 | `today` crashes (it has no handles) |
| No round reading | CE 119 | `arithmetic` 682, `ui.build.engine.edit` 51 |
| The ratio not written | CE 134 | `arithmetic` 682 |
| An unset engine of one's own given one field | CE 139 | `arithmetic` 723 |
| A stated rod does not stop the stroke | CE 190 | `limits` 795 |
| A listed ratio as one's own | CE 44 | `limits` 796 |
| No 5 L stop; the displacement's range no stop | CE 34; 54 | `limits` 795 |
| The redline's fallback answered | CE 258 | `figures` 839 |

Not broken: "nothing takes the driver's keys in a drag" is IE-2's code; `drag` and `frame` check it here.
