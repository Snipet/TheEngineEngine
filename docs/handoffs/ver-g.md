# VER-G: an independent reading of the pilot stages (22 Dec 2026)

*Reviewer's page: verdicts and findings, no code. Each patch is taken at the sha256 its section gives, applied with `git am`, built in both trees, run, and broken on purpose in ways its author did
not list. MEASURED: run here. READ: in the code. JUDGEMENT: mine. Linux container, 4 cores. No macOS, no Windows, no person's hand, nobody has listened.*

| Patch | Verdict |
|---|---|
| `iec-valves-pilot.patch` | **GO WITH** `ie1-shift-tab.patch` landed before a person is given the pilot; four cases that may follow |
| `iec-valves-band.patch` | **GO WITH** `ie1-shift-tab.patch` landed before a person is given the pilot; three cases asked for (MEDIUM), which may follow |
| `ie3-engine-pilot.patch` | **GO WITH** `ie1-shift-tab.patch` landed before a person is given the pilot; two cases asked for (MEDIUM), which may follow |
| `ieh-head-below.patch` | Not judged here: none of the three stages calls it (READ). It comes with `iec-valves-head.patch` |

## The two stacks

| | First | Second |
|---|---|---|
| Base | `246e663d` | `358deb78` |
| Under the stages | IE-1's seven, IE-2's four | IE-1's twelve (the eight, then `ie1-bursts-chat-window`, `ie1-frame-cases`, `ie1-gesture-closed`, `ie1-shift-tab`), IE-2's five and `ie2-tab-case` |
| The stages | `iec-valves-pilot` `d8512991`, `iec-valves-band` `cf63fdb1`, `ie3-engine-pilot` `8e7d5f6f` | the same three |
| Builds, both trees | no warning from our code | dev: no warning; the application's: **building** |
| Lint | ok (659 sources) | ok (663 sources) |
| Whole default tier | **851 of 851** | **running, no count yet** |
| Window tests | **17 of 17**, and see below | **not run yet** |
| Nightly | 6 of 6: `shell.workspace.engine`, `.valves`, `ui.build.reverse`, `ui.frame.pictures`, `ui.build.inspect.pictures`, `ui.stages.help.pictures` | **not run yet** |

All MEASURED. The three stages were built together, not each alone. Every hash is on its author's page.

**The window tests' first run was 16 of 17, my own mistake:** I had not built `tee-mcp`, and `shell.window.wake` said so ("bin/tee-mcp: No such file or directory"). With it built all seventeen were run again
as a set.

**Which build compiled them** (READ from the targets): every file of the three patches is compiled by the dev tree. None is the application's alone.

**No nightly case opens a pilot** (READ): `shell.workspace.engine` and `.valves` open today's stages. What covers the pilots in the application is the authors' scripted runs, by hand.

## The finding that holds them: Escape after a Tab in a drag

MEASURED on the first stack, in the frame, on all six cam handles and all four cylinder handles, with Tab and with Shift+Tab: a handle dragged, Tab, then Escape, and the value stays where the hand left it. The plan's
rule is that Escape always reaches the handle. MEDIUM. It is VER-E's finding, on the real stages. **On the second stack, with `ie1-shift-tab`, all ten go back,** with no step and no gesture left. The lead's ruling (14:27):
both pilots GO WITH that patch landed before a person is given them.

## The authors' runs in the application, repeated (first stack, `tee-headless`)

| Run | Checks | Faults | Rpm in the drag | The sound differs from no hand at |
|---|---|---|---|---|
| `--pilot valves`, the intake's peak | 9, none failed | 0 | 726 to 774 (no hand: 744 to 774) | 4.214 s |
| `--pilot valves`, past the band, the roadster | 5, none failed: 187 and 151 | 0 | 827 to 894 | not compared |
| `--pilot engine`, the compression, ten seconds | 10, none failed | 0 | 736 to 770 (no hand: 743 to 770) | 5.259 s |
| the two with no hand | 2 and 4, none failed | 0 | | |

Seen in two pictures: the hatched stop with its reason in amber, the ghost, "was 240.0 deg"; in ENGINE the dashed old deck, "was 9.6", and no card over the drawing.

## My probes

- **The band:** 1751 stops, from 30 pairs of lift and fatness and ramps of 4 to 90 degrees. None lands on a lobe the simulator makes otherwise, and the two stops never cross. By the drawing's own `Lobe::build`, not by the running simulator.
- **Random hands:** 88 sequences a stage on the first stack and 35 on the second (press, move, wheel over a grip, keys, undo and redo, F6, another workspace; the second also presses anywhere on the stage and turns the wheel anywhere over the
  panel). At rest no gesture was open, and undo gave every value back exactly.
- **They would not have found the lost undo that `ie1-table-left` cures.** The first 88 never turned the wheel over the panel. The 35 did, and changed something 14 times in VALVES and 5 in ENGINE, but over the demo's document and with that patch
  in; I did not record which rows. `build.row.remade` is what holds it.
- **A free valve's peak at the cycle's end** (VER-E's LOW): today's stage and the pilot stop at the same place, 0 and 720. No difference; the pilot also says why.

## 1. `iec-valves-pilot.patch`

- **Read:** without the handle set today's lines run as they did; the two differences I found there are the draw key, which mixes two more numbers (the band's), and the piston's room moved into one function. VER-E's three points are kept in this filing.

| My break (`ValvesWorkspace.cpp`) | Result |
|---|---|
| 893, the room's doubt without the phaser | `valves.edit.stage` 1145, 1149; `.look` |
| 841, the number at the inner marks | `valves.edit.look`, `.band` (goldens) |
| 337, `closeGestures` not passed on | `valves.handles.closed` 441; `valves.edit.undo` 1180 |
| 163, the handles left out of the draw key | `valves.edit.rest` 1286 |
| 750, Delete on a free valve's peak goes to another middle | **NO TEST FAILS** |
| 942, a free valve's ghost with its ends swapped | **NO TEST FAILS** |
| 948, the ghost with the new ramps, not the old | **NO TEST FAILS** |
| 1254, the ghost in the other cam's ink | **NO TEST FAILS** |

LOW, all four: the code is right today. They may follow the landing.

## 2. `iec-valves-band.patch`

| My break | Result |
|---|---|
| `ValvesModel.h:169`, no margin at the soft end | `valves.band` 982, 991; `.handles.corners`; `.edit.limits` |
| `ValvesModel.h:150`, "made otherwise" at ten times the tolerance | `valves.band` 968 |
| `ValvesWorkspace.cpp:866`, the exhaust's float from the intake's speed | `valves.edit.band` 1076 |
| 1199, "+N MORE" one too few | `valves.edit.band` (golden) |
| 703, the exhaust's marks stopped by the intake's lobe | `valves.handles.range` 533 |
| 703, **stage B's marks stopped by stage A's lobe** | **NO TEST FAILS** |
| 672, **the band kept by the lift alone, so a new fatness gets the old band** | **NO TEST FAILS** |
| 875, **stage B's lobes never said to be made otherwise** | **NO TEST FAILS** |
| 862, a float said only 10 % under the redline | **NO TEST FAILS** |
| 159, the redline and the exhaust's float out of the draw key | **NO TEST FAILS** |
| 897, "made otherwise" lost beside the piston's doubt | **NO TEST FAILS** |
| 711, the stop's sentence with a wrong 1 mm figure | **NO TEST FAILS** |
| 1202, the page's amber lines in grey | **NO TEST FAILS** |

MEDIUM: the three in bold on the left. Each would give a person a wrong stop, or a silent wrong cam, on a build with two stages or another fatness. The code is right today. **Asked for:** a drag of a stage B mark whose lobe differs from stage
A's; the fatness changed and the mark dragged again; `INTAKE B RUNS ...`. The other four words and figures are LOW.

## 3. `ie3-engine-pilot.patch`

- **Read:** `CylinderEdit` writes a listed engine's two fields in one gesture and reads them back; the stops are the simulator's. A drag of the bore, the stroke or the rod can stop a running engine: the simulator's fault, said on its page, not measured here.

| My break | Result |
|---|---|
| `CylinderEdit.cpp:134`, bore over stroke not written when undersquare | five cases, `engine.edit.arithmetic` 708 among them |
| `CylinderEdit.cpp:219`, a stop's own value typed back refused | `engine.edit.limits` 824 |
| `EngineWorkspace.cpp:1181`, the stroke drifting in a bore's drag | `engine.edit.hold` 272, `.drag`, `.keys`, `.a11y` |
| 1201, 1342, "Size" one cylinder's (the words; the figure) | `engine.edit.hold`; `.stage`, `.said` |
| 1216, the stroke's doubt another's | `engine.edit.said` 639 |
| 1308, the ghost following the hand | `engine.edit.hold` (golden) |
| 1186, **an unset stroke of your own engine shows the bore** | **NO TEST FAILS** |
| 1346, **the piston speed in ft/min under "m/s"** | **NO TEST FAILS** |
| 168, the hold left out of the draw key | **NO TEST FAILS** |
| 1343, 1345, 1347, B/S, ROD / S or PISTON SPEED never amber (each) | **NO TEST FAILS** |

MEDIUM: the first two in bold on the left; each would print a wrong number. The code is right today. **Asked for:** an unset engine whose dials give a bore unlike its stroke, its number read; the figures read once in imperial units. The rest LOW.

## 4. The inks no case holds (MEASURED, each broken)

The lead's rule: an amber, or a strong against a faint, that a person relies on is held by a fact in a case. These are not, on either stage:

| Ink | Where | Who |
|---|---|---|
| Every doubt, and every stop's words and hatched edge | `Handles.cpp:41`, `amberOn`: grey passes all 142 handle, frame, VALVES and ENGINE cases | IE-2 |
| The page's lines: float, and a lobe made otherwise | `ValvesWorkspace.cpp:1202` | IE-C |
| The ghost of the lobe in its own cam's ink | `ValvesWorkspace.cpp:1254` | IE-C |
| B / S, ROD / S, PISTON SPEED in amber | `EngineWorkspace.cpp:1343`, `:1345`, `:1347` | IE-3 |

What **is** held is the words (`doubted()`, `said()`, `valvesWarnings()`). The three ENGINE figures have no words of their own beside them, only the ink. A derived size is dim **and** says "derived". I did not break the inks of the dimension lines at rest,
of the parked lobe, or of STAGE B's reason (`EngineWorkspace.cpp`, the cam's `stg.why`).

## 5. Not shown

macOS and Windows; a real window with a real pointer dragging a pilot's handle (no window test does); a person's eye or ear; the bore, the stroke or the rod dragged with the engine running; each of the three without the others.

*How the breaks were run:* on the first stack, each alone, rebuilt, over the `ui.valves.*`, `ui.engine.*` and `ui.frame.*` cases without the pictures; the shared handle's own nineteen were not built in that tree, so they are not in these results, except for `amberOn`, run over all 142.
The same cases pass unbroken. Three breaks that the compiler refused were made again another way.
