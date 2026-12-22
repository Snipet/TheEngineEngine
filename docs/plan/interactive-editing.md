# Editing the engine on the engine: a plan

*Session V, 22 Dec 2026, on the owner's words of that day: "I'd like to transition away from the rightside parameter
editor as a means of editing the engine and move towards more intuitive and interactive editing." A design study:
nothing is built. The full list of values is in [interactive-editing-inventory.md](interactive-editing-inventory.md);
the pictures are on the study's page, whose link the lead has. Each figure says whether it was **measured** (run here), **read** (in the
code) or is **judgement**.*

## 1. The proposal in short

- **You take hold of the part.** The bore is changed by its wall, the stroke by its bottom mark, a header by its pipe.
  The number stands beside the part; press it and type "86", or "86 x 86".
- **The panel becomes a sheet.** All 445 values stay in one searchable list, for the values nothing can draw and for
  anyone who wants a list. It stops being the way in.
- **First: the cylinder in ENGINE** (bore, stroke, rod, compression), as a pilot behind `--pilot engine`. Today's
  ENGINE stays the default until you say otherwise.
- **It extends something the application already does.** Four places are dragged on the stage today; each lacks something
  the others have. The pilot makes the one handle all of them can use.
- **The sound should follow your hand.** For most values it does already. For bore, stroke and rod it needs a change to the
  simulator, designed but not built. Until then a new size is heard when you let go, with a stumble of up to about a second (section 3).
- **One repair comes first.** Dragging a rod's length today stalls the engine. The pilot's hold cures it for drags; the
  simulator's owner has the better cure.
- **Five questions are yours**, in section 8, each with the answer I would give.

## 2. What was found

### The values (measured)

445 values, an array counted once. The workspaces' pages show 440; the other five are the custom switch (ENGINE's
two buttons) and the four of a two-stroke's silencer. Those four have no row even on a two-stroke; they appear only when
a fitted silencer is clicked in EXHAUST (read), so one that is not fitted cannot be fitted by hand.

| Sorted by what suits it (judgement) | Groups | Values |
|---|---|---|
| **A** edited on the drawing itself | 19 | 165 |
| **B** edited in place, beside the drawn part | 23 | 168 |
| **C** honestly a list | 12 | 112 |

| Workspace | A | B | C |
|---|---|---|---|
| ENGINE (the voices with it) | 18 | 14 | 39 |
| VALVES (a two-stroke's ports with it) | 47 | 24 | 6 |
| AIR | 10 | 48 | 0 |
| EXHAUST (a two-stroke's pipe with it) | 39 | 18 | 6 |
| TUNE | 26 | 27 | 24 |
| CAR (the air and the road with it) | 20 | 32 | 21 |
| LISTEN | 5 | 5 | 6 |
| The ten "simulation model" switches | 0 | 0 | 10 |

GARAGE, DYNO and SCOPE edit none. This table puts a two-stroke's fields where they are drawn, so its counts differ from
the panel's pages, where ENGINE lists 107.

### What a change does to the sound (measured, each field changed once with the engine running)

| | Values | |
|---|---|---|
| At once, with no fade | 354 | cams, compression, runners, boost, maps, gearing |
| The exhaust rebuilt under a short fade | 27 | kinds and joins; 14 of them only when a size goes from the simulator's own to a stated one |
| The whole engine remade under a fade | 63 | layout, bore, stroke, rod, masses, a two-stroke's ports and pipe, the model switches |
| The same, once the value has rested 0.15 s | 1 | displacement |

(One of the 27, the number of tail tips, is from reading: the probe's step was too small to move it.) No field needs a
restart. 258 values make a baked calibration table stale; the old table plays on while the new one bakes, except after 17
of the changes, which set it aside at once.

### Two faults in today's application (measured, Linux, no window; both also on `main`)

In full, with the scripts: [v-drag-defects.md](../handoffs/v-drag-defects.md).

1. **Dragging the rod's length stalls the engine.** At idle on the 1.8 L roadster, a one-second drag took it
   from 886 rpm to a stop, and it stayed stopped; half a second is the edge. The simulator remakes the engine at every write of these
   fields (`sim/engine.fm:967`); only displacement waits. Each remake costs about
   a cycle's torque (N1's reading, section 3), so many in a row stop it. In a bench render, bore, stroke, rod, piston mass and flywheel
   inertia written 60 times a second each stall it; bore at 10 a second does too; at 4 a second it survives, unevenly. A two-stroke's ports and pipe do not stall it, but the sound falls by about 20 dB
   throughout the drag.
2. **Dragging Bore or Stroke in the panel stops after 3 px.** The page is rebuilt under the hand at the first change
   (`ui/app/AppFrame.cpp:2104`). This hides the first fault on those two. Mend the first before the second.

### What is already there (read)

Four places are edited on the stage today. They share the spine: the drawing is made from the build, a drag writes the
build as it goes, one drag is one undo step, and the panel follows. What each has and lacks:

| | VALVES' cams | Two-stroke's ports | TUNE's maps | LISTEN's listener |
|---|---|---|---|---|
| Dragged | peak and both seats | opening and closing | a cell, up and down | place, facing, windows |
| Typed where it is | no | no | **yes** | no |
| Steps | none | none | the map's own step on its buttons | **5 cm, 5 degrees, 5 %** |
| Limit drawn | room to the piston, as a number | no | no | no |
| Keyboard | no | no | **yes** | no |
| Escape takes a drag back | no | no | no (it drops typing) | no |

So the pattern is half there: TUNE has the typing and the keys, LISTEN the steps, VALVES the handle. This plan finishes it once, as
one shared handle, and gives it to every group. The pilot's handle is the one VALVES and LISTEN move onto.

Clicking a part also opens a card of its first six fields, which covers the drawing beside it.

### What only the panel can edit (counted from the code)

47 of the 445 values can be changed on a stage today: 20 of the cam lobes, 2 port durations, 16 of TUNE's maps and their
switches, 2 of the fuel, 7 of LISTEN's. **The other 398 can be reached by hand only through the panel** (the assistant can
set most of them). The 30 "voices" fields belong to no workspace: the frame puts them on a VOICES page of ENGINE's panel.

When every phase is done, 112 values still have no better home than a list: 29 mechanical voices, 21 of the gearbox's behaviour and
aids, 10 of friction and load, 10 model switches, 9 of knock and overrun, 8 of the brakes, 7 of injection, 6 sound levels, 5 of a two-stroke's burn, the
exhaust's four dials, 2 of port heat and bangs, and the cam dial. That is what the sheet must do well on the day the panel stops being the way in.
The inventory names each.

## 3. The rules every handle follows

| | |
|---|---|
| **Grab** | A handle sits on something still: a wall, a mark, an axis. Never on a part that moves with the crank. The cursor says which way it goes. |
| **Scale** | The drawing keeps its scale while a hand is on it, and refits on release. Today it refits at every change, so a wider bore looks the same width. |
| **Step** | A plain drag moves in round steps, Shift in fine ones. At 1440 x 900 the section shows 1.6 px a millimetre (measured), so one pixel of wall is 1.3 mm of bore. By hand: whole millimetres. With Shift: tenths. Exact: typed. |
| **Exact** | Press the number, or the handle without moving, and type: "86", "86.0 mm", "3.386 in". On the cylinder "86 x 86" sets both in one step. Out of range is refused with the range, as the panel does today; it is never rounded for you. |
| **While it moves** | The part, its number, the old outline as a ghost, and the figures worked out from it (litres, ratios, piston speed). |
| **The sound** | At once for the 354. For the values that remake the engine: when you let go, in the pilot; as the hand moves, once the simulator can (below). |
| **The curve** | Not during the movement. It is asked for 0.25 s after the hand rests. Coarse curves took 0.7 to 1.5 s on the 1.8 L (measured, first curve at launch); the 2.0 L turbo took 20 s on one thread. Until it arrives the old curve is shown, dashed, as "before this drag". Nothing is estimated in its place. |
| **A limit** | The handle stops and a hatched edge appears with the reason. A limit of the simulator is a stop ("a valve is used at the bore, 83.0 mm, at most"). A doubt is amber and never stops the hand ("mean piston speed over 30 m/s"). |
| **0 means "the simulator's own"** | The drawing shows the size in use, its number dim and marked "derived". The first grab states it; Delete gives it back. |
| **Undo** | One drag, one step. Escape during a drag puts everything back and leaves no step. |
| **Keyboard** | Tab goes from handle to handle. Up, Down and digits are the driver's pedals and gears, so a focused handle takes the keys as a text field does, and Escape gives them back. Arrows step, Shift-arrows step finely, Enter types, Delete clears. |
| **Screen reader** | Each handle is a slider with its name, value, unit and range. On the desktop nothing reads it yet: FunkGui has no accessibility there, so this is tested as data only. |
| **The assistant** | It writes through the same document, one undo step a call, and already waits while a control is held. New: a part it changes is ringed, with old and new values beside it, until you touch something. An edit by hand still clears a value's noted source; the handle shows the source before you take it. |

### The sound of a new bore, stroke or rod: three ways

In all three the drawing and the worked-out figures follow the hand, and the predicted curve answers a quarter-second after it pauses.

| | What you hear | What it needs | State |
|---|---|---|---|
| **1. As your hand moves** | The engine growing under your hand, with no gap | **N1's cure, in place:** a change that keeps the layout (bore, stroke, rod, masses, inertia) is made in the running engine, smoothed, as compression and the bore/stroke dial are. A simulator window | Designed ([n1-geometry-in-place.md](../handoffs/n1-geometry-in-place.md), 22 Dec), **not built or measured.** It predicts the idle within 10 % and never a stop |
| **2. When your hand pauses** | A stumble at each pause of 0.15 s, and at the end | **V's cure, the rest:** the wait displacement has. A small simulator change, also in a window | Not built. A slow drag in whole steps can pause at every step, and stumble at each |
| **3. When you let go** | The old engine throughout the drag, then one stumble | The host holds these values back until the drag ends. No simulator change | Not built |

**The stumble is real** (measured, bore changed once by about 3 % on ten engines at idle). None stalled. The roadster fell
from 860 to 405 rpm and was quieter than before for 55 ms. On nine, the sound dipped by 5 to 18 dB and took from 0.1 s to
over a second to settle; the tenth, a small single, idles too unevenly to read. Four pauses in one drag gave four stumbles.

**Why (read; N1, the simulator's owner).** Remaking a running engine sets up each cylinder again in mid-cycle, its charge put
to the plenum's or the outside's air, and empties the exhaust's and intake's pipes. About a cycle's torque is lost each time. Waiting
spaces these blows out and does not soften them; only the change in place does. A new layout, cylinder count, fuel or aspiration would still
remake the engine, after a rest.

That such a change can be clean is shown by a neighbour: the bore/stroke dial of a listed engine is smoothed in place today, and its
drag cannot be told from no drag (measured). It keeps the cylinder's volume, though, which a real change of bore does not.

**What N1's design leaves out (read):** the displacement dial. An engine from the layout list is sized by it, so taking such an engine's
bore would still be one remake, at rest, unless the dial follows in a later item or the engine becomes your own (question 3). Bank angles, pins
and firing are remade by nature, once per drag.

**I would pick 1 as the goal, and ship the pilot with 3.** 1 is the only one that lets you hear the engine change as you shape it,
which is the point of taking hold of it. Until the simulator has it, 3 gives one stumble a drag where 2 gives several, and needs no window. When the
in-place change lands, the hold is taken out for those fields and the same drag becomes live; nothing else in the interface changes.

## 4. Each group

Every group follows section 3; the tables give what is particular. "Hears" rests on section 2's measurement, and "on
release" is this plan's answer for what remakes the engine. Sort B opens a
small set of controls beside the part, clear of the drawing, in place of today's card.

### ENGINE

| Group | Sort | What you grab, and what moves | Limit shown | Hears |
|---|---|---|---|---|
| Cylinder size | A | The bore's wall (both walls move); the stroke's BDC mark (the crank follows); the crank's centre for the rod, on an engine of your own only; the deck for compression, geared four to one because the gap is 9 mm | 30 cc to 5 L a cylinder; bore over stroke 0.5 to 2 on a listed engine, 0.3 to 3 on your own; rod 1.1 to 3 strokes: all three clamped silently today; amber: piston speed, stroke / bore, short rod | on release; compression at once |
| Banks and crank | A | A bank swung about the crank; a pin turned round its circle, snapping to even firing; a cylinder dragged to another bank | Two cylinders firing together: the pin turns amber and says which | on release |
| Idle and redline | A | The edge of the red zone and an idle mark, on the rev bar in every workspace | The idle floor; a diesel's governor | at once |
| Rotary ports | A | The ends of each port's arc on a timing ring drawn for a rotary (new) | 1080 degrees | on release |
| Layout and count | B | Press the block: layouts as small drawings; plus and minus at its end add a cylinder | 16 cylinders | on release |
| Moving masses | B | Press the piston, rod or flywheel: its mass in grams, with "by the bore" as its default | amber: a piston twice a real one's | flywheel dial and balance shafts at once, others on release |
| Friction and load | C | The sheet | | at once |
| Mechanical voices | C | The sheet, as a mixer page in LISTEN | | at once |

**A listed engine's rod has no handle** (ruled 22 Dec, found by IE-3). The simulator reads a rod's length only on an engine of your own
(`sim/engine.fm:480`); a listed one always runs at 3.3 crank radii. Its rod is drawn dim, with its number and the reason.

### VALVES

| Group | Sort | What you grab, and what moves | Limit shown | Hears |
|---|---|---|---|---|
| Cam lobes | A | Today's rings and seat marks, plus the lobe's shoulder for fatness and the 1 mm marks; every one typed in place; a free valve's and the second event's ends | Room to the piston: amber under 1 mm | at once |
| Phasers | A | The end of the range's band over the lobe | 80 degrees | at once |
| Valves in the head | A | A new drawing, the head from below: a valve's rim, inside the bore | The bore is the stop; valves that touch are amber | at once |
| Two-stroke ports | A | The marks as today; plus each port's window in the wall, for width, corners and the power valve | 140 to 220 and 100 to 150 degrees | on release |
| Stages and lift control | B | The change speed as a mark on a speed axis | | at once |
| Springs, cylinder rest | B | The spring beside its float speed; press a cylinder's box to let it rest | amber within 500 rpm of float | at once |
| Crankcase and inlet | B | Beside the crankcase, by the inlet's kind | | mostly on release |
| Cam dial; scavenging and burn | C | The sheet | | at once |

### AIR

| Group | Sort | What you grab, and what moves | Limit shown | Hears |
|---|---|---|---|---|
| Runners | A | The trumpet's end for length (RAM NEAR moves with it), the wall for bore, a ghost end for the second length | The cylinder's bore; 8 mm at least | at once |
| Boost target and gate | A | The target mark on the boost bar; the gate's spring | The over-boost flag | at once |
| Arrangement | B | Press the turbo's place: natural, one, two, compound, supercharger, as small drawings | | remade |
| Wheels, shaft, blow-off, intercooler, blower, box, throttle, nitrous | B | Beside each part; a wheel's size redraws the map and its surge line as it changes | today's amber mismatch lines | at once |

### EXHAUST

| Group | Sort | What you grab, and what moves | Limit shown | Hears |
|---|---|---|---|---|
| Primaries and collectors | A | A pipe's end for length, its wall for bore; ALL FOUR or ONLY THIS ONE; a pipe's tip dropped on another collector | 10 mm bore at least | at once, after one short fade on the first grab |
| Pipes, tails, crossover | A | Each length by its joint, bore by its wall; the crossover slid to the head or behind the pipe; the exit dropped where it leaves the car | 10 mm | the same |
| Two-stroke pipe | A | Each cone's joints: length along, bore across | | on release |
| Converter, resonator, muffler, valve | B | Press the part: its kinds as shapes, then its sizes; a resonator by its note in Hz | | a short fade |
| The four dials, port heat, bangs | C | The sheet | | at once |

Main pipes, tails and mufflers are not drawn to scale today. Lengths can only be pulled honestly once they are.

### TUNE, CAR, LISTEN

| Group | Sort | What you grab, and what moves | Limit shown | Hears |
|---|---|---|---|---|
| Maps | A | As today, cell by cell; plus points on the slices under the map | the knock limit's cells | at once |
| Diesel fuel curve and governor | A | The curve's points; the droop as its falling edge | rated and high idle | at once |
| Limiter, launch, idle, traction, anti-lag, nitrous | B | Marks and bands on the map's speed axis, typed in place | the redline | at once |
| Fuel | B | As today | | the kind remakes, the grade at once |
| Knock, overrun, brakes, injection | C | The sheet | | at once |
| Body and weight | A | The centre of mass; an axle, for the wheelbase. Mass is typed | | not driven here |
| Gearing | A | A gear's line, pulled steeper or flatter; the final drive as the whole fan; "gear it for the engine" beside it | the limiter; the next gear | not driven here |
| Tyres, drive, aero, brakes | B | Beside the wheel, each differential, each arrow | | not driven here |
| Gearbox behaviour and aids | C | The sheet | | not driven here |
| Where you stand | A | As today, with the numbers typed | | at once |
| Place and camera; levels | B; C | Beside the plan; the sheet | | at once |

### The sheet

One list of every value: found by name, sorted by workspace, "changed" shown alone, each row with its value, range, default
and source. A row's SHOW goes to the part on its stage. The assistant's answers can name a row. It is opened by the search
key (`/`) or a button, over the right column's place. The dyno ribbon keeps its place.

## 5. What has to be written

**`ui/`.** One shared piece, `ui/kit/handles/`: a handle has a field (or two), an axis, a step, limits, a name; it does the
hit test, the drag, Shift, typing, focus, the tag and the ghost. The typing box is the panel's own (`FieldInspector`'s),
taken out so both use it. Each stage says where its handles are. VALVES and LISTEN move onto it later.

**The host and the frame.**
- The values that remake the engine are held back from the simulator while a gesture is open, and sent when it ends. This
  also ends fault 1 for the panel's own drags.
- `FieldDoc` gains "take this gesture back" and "is a gesture open". The build has both (`Build::abandonGesture`,
  `gestureOpen`); the interface cannot reach them.
- The frame does not rebuild the panel's page while a gesture is open (fault 2).
- The "before" curve is the one from when the drag began. Today a pause in mid-drag moves it.

**The simulator, in a later window, and nothing in the pilot waits for it.** Two cures are on the table:
- **N1's, in place** (its owner's): what keeps the layout is changed in the running engine, smoothed. You hear the engine
  change under your hand. Designed, not built or measured.
- **V's, the rest**: a remake only after 0.15 s of stillness. It stops a fast drag from stalling the engine, and each remake
  still stumbles. It remains right for what must be remade: a layout, a count, a two-stroke's ports until they too can change in place.

The test for either is the scripted drag of the defects page: the idle held within a stated dip, never stopped.

**FunkGui: nothing is needed for the pilot.** Pointer, cursors, relative drag, keys and shapes are there (read). Filed
as findings, "missing pieces":
- text cannot be drawn along a vertical dimension line (M-15); the plan keeps the numbers level;
- lines have no dashed form, only dots (M-16); the ghosts here are dotted or drawn as short segments;
- no accessibility on the desktop hosts, already known.

## 6. The pilot

| | Candidate | For | Against |
|---|---|---|---|
| **1** | **ENGINE: the cylinder** | Already to scale; has no handle today; the numbers an enthusiast knows; shows litres, ratios and piston speed answering at once | Its sound comes on release, with the stumble of section 3 |
| 2 | VALVES: the cam editor | Handles exist; all of it is heard at once; cheapest | Shows least that is new |
| 3 | AIR: the runners | Small; heard at once; RAM NEAR answers | Mostly "derived" today, so the first grab has more to explain |
| 4 | EXHAUST: the primaries | The most to gain | Sixteen of each; pipes after them are not to scale |
| 5 | CAR: the gearing | Clear on its own | Far from the engine |


**What it covers.** Bore, stroke, rod and compression on a four-stroke piston engine, whether your own or from the
layout list. An engine from the list has no bore or stroke fields in use: it has a displacement and a ratio, so taking its
wall writes those two in one step. Its rod is drawn dim with no handle, and says why (section 4): the rod's handle is for an engine of your own. Rotaries and two-strokes keep today's stage in the pilot.

**The packages** (paths do not overlap)

| | Owns | Work |
|---|---|---|
| IE-0 (not now: section 8's ruling) | `host/src/Build.cpp`, `host/include/tee/Build.h`, `tests/host/**` | The hold: which fields, held while a gesture is open, sent once at its end; a drag of each at 60 writes a second that must not stall |
| IE-1 | `ui/kit/bind/**`, `ui/app/**`, their tests | Gesture taken back; the page held; the "before" curve |
| IE-2 | `ui/kit/handles/**` (new), `ui/kit/inspect/**`, their tests | The handle, its tag, its typing |
| IE-3 | `ui/views/engine/**`, `tests/ui/views/EngineEditTests.cpp` (new), `tests/shell/**` | The stage behind `--pilot engine`, the window test |

**The estimate (judgement), two ways:**

| | Packages | Working days | You first see something |
|---|---|---|---|
| The cylinder alone | 4: IE-0 to IE-3 | 3 to 4 | at the end |
| The cams first, as groundwork, then the cylinder | 5: IE-1, IE-2, the cams (`ui/views/valves/**`), then IE-0, IE-3 | 4 to 5 | after about 2 days |

The second proves the shared handle where the drag, the drawing and the live sound already work, so the cylinder meets only
its own problem, the sound. It also does half of phase 1. **I would take the second** if you agree the cylinder is the goal. The basis
for both is one case: the GARAGE pilot took three sessions one day to build, 17 Dec, and was on `main` four days later.

**If the pilot waits for N1's cure instead of holding the values back:** IE-0 falls out of the host and becomes N1's package, in a
simulator window with the bake after it. The interface's packages stay as they are, less about half a day for the hold. The date is then the
window's, and N1's to estimate; I have no figure for it. So I would not make the pilot wait.

**Done means:**
1. 86.0 x 86.0 reached three ways (typed, dragged with Shift, keyboard only), and an engine of your own
   holds exactly 0.086. A listed engine holds a displacement and a ratio, so there the stage reads back exactly 86.0.
2. Each drag is one undo step; Escape leaves none and restores redo.
3. The engine runs through a ten-second drag of each of the four (the rod on an engine of your own), in the application, and is heard changed after it.
4. Every limit in section 4's row is reached and said.
5. The panel shows the same values during and after, and still edits them.
6. At rest the stage draws no frame.
7. Every handle is named and works through the accessibility calls.
8. No existing golden has moved. You have seen it, and tried it on your Mac.

**Old and new together.** The switch works as GARAGE's: `--pilot engine` puts the new stage in the slot. The panel stays in
its column through the pilot and after, until each workspace's groups are proved; then that workspace opens with the sheet
closed, and one press brings it back.

## 7. After the pilot

Beside these, in simulator windows and not in the days below: N1's change in place, and the rest for what must be remade.

Each package owns its workspace's directory and its own test file. Days are judgement, for one session each.

| Phase | Packages and paths | Days |
|---|---|---|
| 1 | VALVES (`ui/views/valves/**`): cams onto the shared handle, the head from below, phasers, ports | 2 |
| 2 | AIR (`ui/views/air/**`): runners, target, parts. EXHAUST (`ui/views/exhaust/**`): the pipes to scale, then pulled. Side by side | 2 and 3 |
| 3 | ENGINE's rest (`ui/views/engine/**`): banks, pins, layouts, masses. The rev bar's marks (`ui/app/Cockpit.*`) | 2 and 1 |
| 4 | CAR (`ui/views/car/**`): gearing, weight. TUNE (`ui/views/tune/**`): the speed axis, the fuel curve. LISTEN (`ui/views/listen/**`): the numbers typed | 2, 2 and 0.5 |
| 5 | The sheet (`ui/kit/inspect/**`, `ui/app/**`), on FunkGui's `ui` layer; the column folds | 2 to 3 |

You look after each phase, and any phase can be the last: nothing is left half done between them.

**Tests.** View tests drive each handle through `HeadlessHost` (drag, Shift, typing, Escape, keys, limits). One window test
drives a real pointer drag with the engine running: `shell.window.edit`. CI counts its window tests exactly, so that push
also changes 17 to 18 in `.github/workflows/build.yml`.

**Goldens.** A golden moves only for a change that was meant.

| When | What moves | Why |
|---|---|---|
| Pilot, behind the switch | none; new `engine.edit.*` files | the default stage is untouched |
| Pilot made the default | `engine.*` (15 files at most, the four two-stroke ones not), `frame.engine` (2), and each other `frame.*` with ENGINE behind it | dimension lines at rest |
| Phase 1 | `valves.*` (15), `frame.valves` (2) | the VALVES tab, numbers at the handles |
| Phase 2 | `air.*` (25), `exhaust.*` (23), `frame.air`, `frame.exhaust` (4) | handles; pipes to scale |
| Phase 3 | `engine.*` again; `frame.*` (45) if the rev bar draws marks at rest | the block's handles; the marks |
| Phase 4 | `car.*`, `tune.*` (5 each), `listen.*` (13), and their `frame.*` | handles |
| Phase 5 | `frame.*` (45) | the column folds |

These are the files each could move. A package lists the ones that did, one reason each, before it changes any.

## 8. Five questions only you can answer

> **DECIDED, 22 Dec 2026.** The lead asked: "Shall I start the editing pilot with the five recommended answers?" The owner:
> **"Yes"**. (Relayed by the lead at 10:27 UTC.) So:
> 1. The cylinder in ENGINE is the pilot's goal; the cams' handles come first, as its groundwork.
> 2. The sound of a size follows the hand (N1's cure, the next simulator window). If the cure is not there when the cylinder's
>    handles are, the pilot starts with the sound on release.
> 3. A listed engine stays a listed engine, at its new size.
> 4. Dimensions are always drawn, thin.
> 5. The right column's room goes to the drawing; the sheet is one press away; the dyno curve stays where it is.
>
> **The lead's ruling on IE-0 (22 Dec):** the host's hold is not built now. With answer 2, and N1's estimate of about a working
> session for the change in place, it would be thrown away. It is decided when the cylinder's handles exist: with N1's cure on the
> branch, no hold; without it, the hold then.

The questions as they were asked:

1. **Is the cylinder in ENGINE the right goal for the pilot?** I would say yes, with the cams' handles finished first as its
   groundwork: a day more in all, and you see something after about two.
2. **When you drag the bore, when should the sound change?** **As your hand moves** (my pick): it needs a simulator
   change that is designed and not built. **When your hand pauses**: a stumble each time, and a smaller simulator change. **Only when you let
   go**: one stumble, and no simulator change. If you choose the first, the pilot ships with the third and gains the live
   sound when the simulator has it.
3. **You take the bore of an engine from the layout list. Should it stay that engine?** I would keep it, with its new size.
   The other way is to turn it into MY OWN ENGINE at the first grab;
   the live sound of question 2 would then reach it sooner.
4. **Should dimensions always be drawn, or only when the pointer is near?** I would draw them always, thin, as on an
   engineering drawing: you see at once what can be taken hold of.
5. **What takes the right column's place when a workspace no longer needs it?** I would give the room to the drawing and
   keep the dyno curve where it is, with the sheet one press away.

### What this does to phase 2's five open questions

| Phase 2's question | After this |
|---|---|
| 1. Does the `.gui` language stay? | **Narrowed, still yours.** If the panel becomes a generated sheet, no page of it is laid out by hand in `.gui`, which favours option (c): `.gui` for the simulator's own panels only. Building the page without the text in between (`INSP-1`) is useful either way |
| 2. The look of FunkGui's components | Remains. It matters mostly for GARAGE and the sheet |
| 3. One face or two | Remains. Numbers on the drawings stay in the present face |
| 4. The GARAGE pilot | Built since, behind `--pilot garage`. Whether to adopt it, and its 15 goldens, remains yours. This plan does not depend on it |
| 5. The duplicated colours and heights | Remains. Handles use the one accent and add no new one |

The step phase 2 named after GARAGE, the panel's rows rebuilt on FunkGui's `ui` layer, is this plan's sheet. They should
be done once, as phase 5.

## 9. How it was measured, and what was not

- Tree: `1e9cef3`, a dev build (the two faults also on `main`, `1dbaddde`, and after the bake landed) on a 4-core Linux container, 22 Dec. `tee-schema`, `tee-render`, `tee-headless`
  (`--script` with a pointer), and scratch programs linked to the test libraries, none of them in the repository.
- The inventory: the frame's pages over 11 builds of every kind. The faults: `archetypes/twin-cam-roadster-18`.
- **Not run:** macOS, Windows, a real window, a GPU or a sound card. Nobody listened: "heard" means the simulator's own
  fades and the level of the rendered sound. The car was not driven.
- **Judgement:** the sorting into A, B and C, the ranking, every estimate, the steps a drag snaps to.
