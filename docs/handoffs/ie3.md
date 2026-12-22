# IE-3: the cylinder in ENGINE, taken by hand (22 Dec 2026)

*Package IE-3 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), section 4's row "Cylinder size", section 6).
Patches only; no code pushed. The handle it calls: [ie2-handle.md](ie2-handle.md).*

## State (22 Dec, 14:37 UTC)

| Patch (`patches/`) | What | State |
|---|---|---|
| `ie3-derived-redline.patch` | Today's stage: the piston speed follows the redline the engine runs to | **ON THE BRANCH**, `687322d1` (13:29, on the lead's word). Alone: 768 of 768, nightly 5 of 5 |
| `ie3-engine-pilot.patch` | The four handles, behind `--pilot engine` | **Refiled**, sha256 `8e7d5f6f8f0aa11c6437343cc718baa9278ac42d306cabf88eb2416b96e96fff`. It replaces `590ca05c` |
| `ie3-engine-inks.patch` (on the pilot; tests only) | Each amber figure and each dim size held by its ink, on graphite and on paper (VER-G's finding) | Filed, sha256 `8250e34fdc7b4b086039910ec531b7230fd2bf06c894abba29f7580903c3df68` |
| `ie3-gesture-watch.patch` (on the inks; tests only) | No script leaves a gesture open; Escape after a Tab in a drag; the wheel in the frame. **Needs `ie1-gesture-closed` and `ie1-shift-tab`** | Filed, sha256 `8e8e3c5f2f93ab4507404889dc896337f6a09b9a08c010c6a08db5684c0c54d0` |
| `ie3-reviewer-cases.patch` (on the watch; tests only) | VER-G's three other breaks: the unset stroke's own number, the piston speed in ft/min, the held picture let go of | Filed, sha256 `113bbf5a51316866f70083d9a632ac7632114272284301b0149292234ee19ade`. **After the tier named below had begun:** its cases (`keys`, `hold`, `units`) pass and four breaks each fail; it is in no whole tier yet |

**Order** (`git am`, on the branch's tip): IE-1's (eight, then its four); IE-2's six; `iec-valves-pilot`, `iec-valves-band`; the pilot, the inks, the watch, the reviewer's cases.

**The newest combination, all 23 patches** (the tip `456fa9c`'s code): the pilot applies unchanged; full build with no warning, lint ok (663 sources), ENGINE's cases pass, no golden moved. **Its whole tier and the nightly cases are running: no count yet.**
What follows is the pilot's own filing.

**Run, Linux, dev tree:**

- Full build with no warning; lint ok (658 sources). **The whole default tier: 845 of 845** (1099 s).
- **Nightly cases that open or drive ENGINE, 5 of 5:** `shell.workspace.engine`, `ui.build.reverse`, `ui.frame.pictures`, `ui.build.inspect.pictures`, `ui.stages.help.pictures`.
- **After that tier, tests only:** one check added to `engine.edit.drag` (a break had slipped through). ENGINE's 26 cases then pass, and the application's two runs below were made after it.
- **What it stood on:** IE-1's seven (`a1ce298b` and `527815e7` for the two refiled last), IE-2's four (`5132f1ad`), `iec-valves-corners` (since landed), IE-C's pilot `d8512991` and band `5b931fbe`.
- **Since then** the exhaust's three, two host commits and a new `iec-valves-band` (`cf63fdb1`) have come. Mine applies over them all (`git am`, tried just before this filing); that tree is **not built**.
- **Compiled by the dev tree** (the lead's rule of 12:42): every file it changes, `app/Options.cpp` among them (read in its `compile_commands.json`).

**Not run:** macOS, Windows, a real window, a person's hand.

## Before you drag a bore, a stroke or a rod: it can stop the engine today

**That is the simulator's fault and not the pilot's.** It makes the running engine anew at every change of these three, and each time costs about a cycle's torque
([v-drag-defects.md](v-drag-defects.md): on the 1.8 L at idle, a rod's length dragged for one second in the panel stopped it; half a second is the edge). The pilot sends the size as the hand
moves, so the same happens from the drawing. Start the engine again after it; the size is kept. N1's change in place ([n1-geometry-in-place.md](n1-geometry-in-place.md)) cures it and needs nothing here.
Compression has no such fault. A single step, a typed number or one press of an arrow, gives a stumble and no stop (V's ten engines, the bore changed once by about 3 %).

## In the application: the compression dragged for ten seconds, the engine idling

Two runs of 17.5 s side by side, one with no hand (four checks), one with the drag (ten): the grip taken at 4 s, down 12 px in 5 s, back up 6 px in 5 s, let go at 14.1 s.

| | No hand | The drag |
|---|---|---|
| Lowest and highest rpm, 4 to 14.1 s | 743 to 770 | 736 to 770 |
| Mean | 751 | 751 |
| Level, each half-second from 3.5 to 17 s | -37.1 to -36.6 dB | -36.9 to -36.0 dB |

All fourteen checks held; no fault. The compression sent was within 11.7 to 12.3 at the bottom (from 9.6) and 10.4 to 11.0 after; bore and stroke as they were. The two sounds are the same to the sample until 5.26 s, about when the hand passes
the 3 px at which a drag begins, and differ after. **Nobody has listened.** The column followed and no card opened (seen in the picture taken in mid-drag). The levels are from the run before the added test and a move of the words' box; the speeds and checks were read again after.

```sh
python3 - <<'PY'
base = "0.20 key return down\n0.50 key return up\n"
drag = [(4.0, "pointer down 769 309"), (14.1, "pointer up 769 315")]
for i in range(1, 601):
    y = 12 * i / 300 if i <= 300 else 12 - 6 * (i - 300) / 300
    drag.append((4 + i / 60, "pointer move 769 %.2f" % (309 + y)))
drag += [(8.9, "expect sent engine.compression >= 11.7"), (8.95, "expect sent engine.compression <= 12.3"),
         (14.4, "expect sent engine.compression >= 10.4"), (14.45, "expect sent engine.compression <= 11.0"),
         (14.5, "expect sent engine.bore >= 0.0824"), (14.55, "expect sent engine.stroke >= 0.0927"),
         (9.1, "shot /tmp/mid.png")]
both = [(t / 4, "print") for t in range(14, 70)] + [(t + 0.01, "expect engine.state == 2") for t in (4, 8, 12, 16.5)]
for name, lines in (("none", both), ("drag", both + drag)):
    open("/tmp/%s.txt" % name, "w").write(base + "".join("%.3f %s\n" % x for x in sorted(lines, key=lambda x: x[0])) + "17.5 end\n")
PY
for n in none drag; do
  build-dev/bin/tee-headless --workspace engine --pilot engine --preset content/builds/first.json --size 1600x1000 \
    --scale 1 --frames 1050 --script /tmp/$n.txt --wav /tmp/$n.wav
done
```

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
- **Taking a handle selects the section**, so the column shows its fields and follows the hand. No card opens over the drawing (`onHandle`, IE-1's). A press on the drawing itself opens it as today.
- **With no pointer:** F6 gives the stage the keys, Tab goes on to the bore; Escape gives them back to the driver.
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

## Today's piston speed (landed)

DERIVED read telemetry's redline only when the document moved, and the engine answers a new stroke some blocks later. `ui.engine.redline.followed` holds it: up, down, away and back, not worked out again at rest, and a document with a
limiter of its own (VER-F's four survivors). Eight breaks each fail it (`EngineTests.cpp` 795 to 822); the table is in this page's history, `37a2a3c`.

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

Lines are the unbroken files' (`EW` = `EngineWorkspace.cpp`, `CE` = `CylinderEdit.cpp`); failures are `engine.edit.*` cases, with their line in `EngineEditTests.cpp` or "golden". Most were run before the one check was added
to `drag`: lines of the test file after 335 are five more now. The hovered section was run after it.

| Broken | At | Fails |
|---|---|---|
| The scale refitted while held | EW 903 | `hold` golden |
| Top dead centre moves with the head | EW 907 | `hold` golden |
| No ghost | EW 1013 | `hold` golden |
| The scale let go in a wheel burst | EW 330 | `hold` 316 |
| Never let go | EW 331 | `hold` 279 |
| One wall moves | EW 1266 | `hold` 270 |
| The stroke by the radius | EW 1275 | `hold` 286 |
| Compression not geared | EW 1232 | `hold` 305 |
| The grip runs off the drawing | EW 1258 | `said` 561 |
| `onHandle` not answered | EW 176 | `frame` 503 |
| Taking a handle selects nothing | EW 1199 | `drag` 365 |
| The section looks hovered under a handle | EW 200 | `drag` 340 |
| A press elsewhere leaves the typing | EW 188 | `type` 422 |
| A listed rod can be taken | EW 1286 | `drag` 370, `keys` 469 |
| Nothing says why it cannot | EW 1174 | `drag` 374 |
| A pair judged one by one | EW 1207 | `type` 414 |
| A pair written one by one | EW 1208 | `type` 410 |
| Delete does nothing (size; rod) | EW 1187; 1194 | `keys` 454; 449 |
| No stops | EW 1152 | `said` 558 |
| No doubt (rod; bore) | EW 1223; 1209 | `said` 619; 623 |
| The piston speed at telemetry's redline | EW 440 | `stage` goldens |
| A two-stroke gets handles | EW 1126 | `stage` 206 |
| The default stage dimensioned | EW 1126 | `today` crashes (it has no handles) |
| No round reading | CE 119 | `arithmetic` 703, `ui.build.engine.edit` 51 |
| The ratio not written | CE 134 | `arithmetic` 703 |
| An unset engine of one's own given one field | CE 139 | `arithmetic` 744 |
| A stated rod does not stop the stroke | CE 190 | `limits` 816 |
| A listed ratio as one's own | CE 44 | `limits` 817 |
| No 5 L stop; the displacement's range no stop | CE 34; 54 | `limits` 816 |
| The redline's fallback answered | CE 258 | `figures` 860 |

**The three tests-only patches**, each check broken once:

| Broken | Fails |
|---|---|
| Bore over stroke, rod over stroke, the piston speed never amber (three breaks); one always amber; one in the accent and not amber | `inks` |
| A listed engine's rod as strong as a stated one; a stated bore dim; the selected section's title not in the accent | `inks` |
| The stage opens a gesture and never closes it | `frame`, `drag`, and the watch itself in `keys` |
| Tab in a drag moves the focus on (`ie1-shift-tab` out) | `frame`, on the handles |
| The frame does not close a burst before an undo | `frame`, the wheel then an undo at once |
| The unset stroke shows the bore's size | `keys` |
| "m/s" beside a figure in ft/min; the figure in m/s beside "ft/min" | `units` |
| The hold left out of the draw key | `hold` |

Not broken: "nothing takes the driver's keys in a drag" is IE-2's code; `drag` and `frame` check it here.
