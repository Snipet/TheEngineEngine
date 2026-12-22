# Two faults in dragging a value, and two smaller things (session V, 22 Dec 2026)

*Found while measuring for [the plan on interactive editing](../plan/interactive-editing.md). Documents only: nothing is
mended here. Linux, `tee-headless` and `tee-render`, a dev build; no window, no sound card, nobody listened. Build:
`archetypes/twin-cam-roadster-18` unless said.*

**Both are old.** They behave the same on `main` (`1dbaddde`) and on the branch's tip with the simulator window in it.
**Fault 2 is not to be mended before fault 1:** it hides fault 1 on bore and stroke.

## 1. Dragging a value that remakes the engine stalls it (the simulator's)

**In the application** (measured, identical on both trees): the engine idles at 886 rpm; ROD LENGTH's value in ENGINE's
panel is dragged at 60 moves a second, 1.25 mm a move.

| Drag | At release | 7.5 s into the run |
|---|---|---|
| 0.25 s | 1150 rpm | 847, running |
| 0.5 s | 436 rpm | 853, running |
| 1.0 s | stopped (state 0) | stopped |
| 1.5 s | stopped (state 0) | stopped |

Half a second is the edge. On the tip before its bake landed (`1e9cef3`) the same half second went from 891 rpm to 191 at
release and stopped.

**In a bench render** (measured), 1.5 s of writes, the engine held near 2500 rpm by its throttle:

| Written | Result |
|---|---|
| bore, stroke, rod, piston mass, flywheel inertia, 60 a second | each stalls; silent from the first tenths of a second on |
| bore, 10 a second | stalls |
| bore, 4 a second | survives; 1628 to 3287 rpm |
| bore, 2 a second | survives; 2026 to 2795 rpm |
| compression, the bore/stroke dial, cams, valve, runner, header, main pipe | no change to the running |
| a two-stroke's exhaust port or belly, 60 a second | does not stall; the sound 18 and 21 dB down for the whole drag |

At idle six writes in a tenth of a second stall the roadster, the economy four and the V12 (rod, up to 10 % longer).

**One single change is not clean either.** Bore changed once by 3 % (roadster 3.6 %) on ten engines at idle: all ten keep
running. The roadster falls from 860 to 405 rpm and is quieter than before for 55 ms. On nine of them the sound dips by 5 to 18 dB and takes 0.1 s to over a second to settle; the small single idles too unevenly to read.

**Cause (read).** `sim/engine.fm:967` (948 on `main`), every 16 samples: `geoSig != geoUsed` asks for the remake at once.
Displacement, on the same line, waits until it has rested 0.15 s (`sizeRest > 0.15f`). The remake (`configure()`) comes at a
fade's quiet, starts each cylinder's charge and the pipes afresh, and fades back over 80 ms. At 60 writes a second the engine
is made again before it has fired. `geometry()` (line 633) sums 18 fields: cylinders, rotors, bank angles, banks, pins,
firing revolutions, places, bore, stroke, rod, piston mass, rod mass, rod share, flywheel inertia and a rotary's four port
angles. A two-stroke's own fields do the same through `two.signature()`, further down in `control16()`.

**Why it stalls rather than stutters (N1's reading, the simulator's owner; the lines read by the lead and by me).** `configure()`
sets each cylinder up again in mid-cycle, puts its charge to the plenum's or the outside's air, and runs `exh.clear()` and
`intk.clear()` (lines 525 and 526): about a cycle's torque and the manifold's state lost each time.

**Two cures.** *N1's, in place ([n1-geometry-in-place.md](n1-geometry-in-place.md); designed, not built or measured):* geometry that keeps the layout (rod, bore, stroke, masses, inertia)
changes in the running engine, smoothed, as compression (`smCR`, line 980) and the bore/stroke dial (`smBs`, line 988) do;
`configure()` stays for a new layout, count, fuel or aspiration, with a rest. Its test: the drags below, the idle held within a stated dip, never state 0.
It is the only one of the two that also removes the single change's dip.

*Mine, the rest displacement has,* for `geoSig` and for the two-stroke's signature: remake once the
value has stood still for 0.15 s. A drag that keeps moving then remakes nothing; one that steps slower than that remakes at every step.
It spaces the blows and does not soften them. A discrete change (a layout, a kind) stays immediate. The proof: each of these fields
written 60 times a second for 1.5 s, at idle and at 2500 rpm, and the engine running after it; the null test unchanged.

**Meanwhile in the interface:** the plan's pilot would hold these values back from the simulator until the drag ends (its section 3).

## 2. Dragging Bore or Stroke stops after 3 px (the frame's, `ui/app`)

**Measured, on both trees:** BORE's value dragged 45 px to the right over 0.75 s, the engine idling. The bore goes from
83.0 to 86.125 mm at the first write, 3 px in, and stays there. Stroke does the same (85.0 to 88.125). Compression, dragged the
same way, follows: 10.5, 11.0, 11.9, 12.9, 13.6.

**Cause (read).** `ui/app/AppFrame.cpp:2104` makes the page again when `inspectorKey()` has moved, unless
`gestures()->dragging()`. ENGINE's key holds the bore, the stroke and the displacement (`sidebarKey`,
`ui/views/engine/EngineSidebar.cpp`). The rows' drag opens its gesture on the document
(`ui/kit/inspect/FieldInspector.cpp`, `pointerDrag`) and never tells that controller, so the page, and the drag with it, is
thrown away. The check three lines above it, for a change of units, has the same gap.

**The cure I would ask for.** `FieldDoc` says whether a gesture is open (`Build::gestureOpen()` exists; the interface
cannot reach it), and the frame waits for it to close. The proof: the drag above ends at the range's own answer for 45 px, as
one undo step. After fault 1.

## 3. A two-stroke's silencer cannot be fitted by hand (the interface's)

**Measured:** on `engines/two-stroke-mx125` the frame's pages, with nothing selected, show no row for `engine.tsSilencer`, `tsSilencerLen`,
`tsSilencerDiam` or `tsSilencerPack`, and no "absent" line either. On builds that are not two-strokes the same four are said to be
absent, with a reason. **Read:** the four are EXHAUST's page for the selection `engine.tsSilencer`
(`ui/views/exhaust/ExhaustWorkspace.cpp:307`), and the part that gives that selection is on the stage only when a silencer is fitted
(line 438, `if (t.silencer)`). So a silencer can be changed or taken off by hand, but not put on. ENGINE's `liveFields`
counts them as live, so its page and that list disagree. The assistant's `set_fields` should reach the field (not tried).
**Asked for:** the choice (None, Packed) on the stinger's page, or a row in ENGINE's.

## 4. `unfitBy()` does not know that a stroke moves a derived redline (the host's; read only)

`host/src/Bake.cpp:1618` decides whether a baked table may play on after an edit. Where the redline is the program's own
(`engine.redlineSpeed` 0), it sets the table aside when `engine.displacement` or `engine.boreStroke` moved (line 1627), "a redline the program
derives from the stroke". A custom engine's redline follows its own stroke too: `redBase` is 25 m/s, a diesel's 13.5, over
`stroke` (`sim/engine.fm:837`), and that stroke can come from `engine.stroke`, which the list lacks. So such a table would play on under a
moved redline. **Not run:** I have not made a build that shows it, and do not know that it matters: the table plays only until the new one lands.
Its owner should say whether the omission is meant.

## The scripts

In the application (positions are for this build at 1600 x 1000):

```sh
python3 - <<'PY'
for d in (0.25, 0.5, 1.0, 1.5):
    n = int(d * 60)
    s = "0.20 key return down\n0.50 key return up\n3.50 pointer click 760 560\n3.9 print\n4.00 pointer down 1500 483\n"
    for i in range(1, n + 1):
        s += "%.3f pointer move %.1f 483\n" % (4 + i / 60, 1500 + i * 0.5)
    s += "%.2f pointer up %.1f 483\n%.2f print\n7.5 print\n7.6 end\n" % (4 + d + 0.05, 1500 + n * 0.5, 4 + d + 0.1)
    open("/tmp/rod%.2f.txt" % d, "w").write(s)
s = "0.20 key return down\n0.50 key return up\n3.50 pointer click 760 560\n4.00 pointer down 1500 232\n"
for i in range(1, 46):
    s += "%.3f pointer move %.1f 232\n" % (4 + i / 60, 1500 + i)
for t in (4.1, 4.2, 4.4, 4.6, 4.8):
    s += "%.2f expect sent engine.bore == 999\n" % t     # never true: the failure prints the value
s += "4.9 pointer up 1545 232\n5.2 print\n5.3 end\n"
open("/tmp/bore.txt", "w").write(s)
PY
for f in rod0.25 rod0.50 rod1.00 rod1.50 bore; do
  build-dev/bin/tee-headless --workspace engine --preset content/builds/archetypes/twin-cam-roadster-18.json \
    --size 1600x1000 --scale 1 --script /tmp/$f.txt
done
```

In the renderer (the speed is in the CSV; the level is the WAV's):

```sh
python3 - <<'PY'
import json
def scene(name, build, field, a, b, hz=60, seconds=1.5, rpm=2500, once=False):
    n = 1 if once else int(seconds * hz)
    ev = [{"t": 0, "spec": {"env.temperature": 300, field: a}, "ctl": {"mode": 0, "ignition": 1}},
          {"t": 0.1, "ctl": {"ignition": 2}},
          {"t": 1.2, "ctl": {"ignition": 1, "holdSpeed": rpm * 3.14159265 / 30}}]
    ev += [{"t": round(4.5 + (0 if once else i / hz), 5), "spec": {field: a + (b - a) * i / n}} for i in range(1, n + 1)]
    json.dump({"format": "tee-scenario", "version": 1, "name": name, "description": "", "build": build, "rate": 48000,
               "block": 256, "seconds": 8.5, "warm": True, "events": ev, "assertions": [{"audio": "finite"}]},
              open("/tmp/" + name + ".json", "w"))
R = "archetypes/twin-cam-roadster-18"
for hz in (60, 10, 4, 2):
    scene("bore-%d" % hz, R, "engine.bore", 0.083, 0.086, hz)
scene("bore-once", R, "engine.bore", 0.083, 0.086, once=True)
scene("bore-once-idle", R, "engine.bore", 0.083, 0.086, once=True, rpm=0)
scene("stroke", R, "engine.stroke", 0.085, 0.090)
scene("rod", R, "engine.rodLength", 0.133, 0.145)
scene("piston", R, "engine.pistonMass", 0.35, 0.45)
scene("flywheel", R, "engine.flywheelInertia", 0.12, 0.20)
scene("two-stroke-port", "engines/two-stroke-mx125", "engine.tsExhaustDur", 185, 200)
scene("two-stroke-belly", "engines/two-stroke-mx125", "engine.tsBellyLen", 0.10, 0.16)
PY
b=content/builds/archetypes/twin-cam-roadster-18.json    # for the two-strokes: content/builds/engines/two-stroke-mx125.json
build-dev/bin/tee-render --build $b --scenario /tmp/bore-60.json --out /tmp/bore-60.wav --csv /tmp/bore-60.csv --tel engine.speed
```
