# IE-3: the cylinder in ENGINE, taken by hand (22 Dec 2026)

*Package IE-3 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), section 4's row "Cylinder size", section 6).
Patches only; no code pushed. The handle it calls: [ie2-handle.md](ie2-handle.md).*

## State (22 Dec, 21:17 UTC)

| Patch (`patches/`) | What | State |
|---|---|---|
| `ie3-derived-redline.patch` | Today's stage: the piston speed follows the redline the engine runs to | **ON THE BRANCH**, `687322d1` (13:29, on the lead's word). Alone: 768 of 768, nightly 5 of 5 |
| `ie3-engine-overprints.patch` | No text over text: VER-G's T1, T6, T7, T8, T12, below | **ON THE BRANCH**, `8b0b37a8` (21:13, on the lead's word) |
| `ie3-text-split.patch` | The overprints' case split: a quick one for each day, the whole sweep nightly (the lead's word, 18:41) | **ON THE BRANCH**, `918df76b` (21:13, on the lead's word) |
| `ie3-engine-pilot.patch` | The four handles, behind `--pilot engine` | **Refiled**, sha256 `8e7d5f6f8f0aa11c6437343cc718baa9278ac42d306cabf88eb2416b96e96fff`. It replaces `590ca05c` |
| `ie3-engine-inks.patch` (on the pilot; tests only; **VER-G: GO**, as for the next two) | Each amber figure and each dim size held by its ink, on graphite and on paper (VER-G's finding) | Filed, sha256 `8250e34fdc7b4b086039910ec531b7230fd2bf06c894abba29f7580903c3df68` |
| `ie3-gesture-watch.patch` (on the inks; tests only) | No script leaves a gesture open; Escape after a Tab in a drag; the wheel in the frame. **Needs `ie1-gesture-closed` and `ie1-shift-tab`** | Filed, sha256 `8e8e3c5f2f93ab4507404889dc896337f6a09b9a08c010c6a08db5684c0c54d0` |
| `ie3-reviewer-cases.patch` (on the watch; tests only) | VER-G's three other breaks: the unset stroke's own number, the piston speed in ft/min, the held picture let go of | Filed, sha256 `113bbf5a51316866f70083d9a632ac7632114272284301b0149292234ee19ade` |
| `ie3-shift-tab-back.patch` (on the reviewer's cases; tests only) | F6 and then Shift+Tab goes back through the handles from the last. **Needs `ie2-shift-tab-in`**, whose mend it holds; no line of ENGINE's changes | Filed, sha256 `38b4996280bc09ada59f4cbe1aacbc56367ad3fac50a5cb5e86bdcb047952561` |
| `ie3-section-valves.patch` (last, after IE-H's three) | Both stages: the section draws the build's own valves, below | Filed, sha256 `79496e3f6ec6d4b2d0bd078bd04c14b7fbea72452edb1adf10f1e1d9f221ae1c`. Whole tier 879 of 879, nightly 5 of 5 |
| `ie3-section-plug.patch` (on the valves) | The section's spark plug stands in the gap between its two valves (VER-G's finding) | **Refiled** on the overprints, sha256 `ad5b52884099f4f33f4acab74d0b541f53076689e76c68e1a0d6891994ef9ba6`; it replaces `c2196532`: every added and removed line is the same, its context alone moved. The 138 quick cases below pass; whole tiers with it below. Its second remake of the pilot's eleven goldens is the lead's ruling (15:43) |
| `ie3-section-cases.patch` (on the plug; tests only) | VER-G's six breaks of the two above that failed no case | Filed, sha256 `4bc0df6672fe6b0096a83fd46901db79b60089efaef6430dd72edb6de2354681`. Whole tier 889 of 889, below |
| `ie3-pilot-overprint.patch` (after the section's cases) | The pilot: GAS clear of EXHAUST over a narrow bore; the overprints' case looks at the pilot's stage too | Filed, sha256 `f08403833754f20042a4ceb9fbb78913c6ba310aafb89049b9dd1fe2cc8471ed`. Its case passes; Whole tier with it: 894 of 894, below |
| `ie3-pilot-numbers.patch` | The pilot: the handles' numbers inside the panel; none over the gas's figure (VER-G saw both) | Filed, sha256 `8d4d2f97e5c413e1fcc42dce9660d107f79f2d9515daba949fe4987f6f998e29`. Whole tier with it: 894 of 894, below |
| `ie3-pilot-revision.patch` | Both stages ask for the document's revision once a frame, once more to draw (the lead's word, 18:41) | Filed, sha256 `d2de1d82cdcefa604a705e8da167487ef67c96a3468e6ec3818a071a91b67c92`. The 433 quick `ui.` cases pass |
| `ie3-text-cases.patch` (tests only) | VER-G's five breaks of the overprints' mends that failed no case | Filed, sha256 `ffea4920797516a1cb3895b22ca7350ea99b96aa5834c3d1bd6393836533e803`. Each fails now; both text cases pass; whole tier with it below |
| `ie3-framedoc-cases.patch` (tests only) | VER-G's three breaks of the revision's wrapper that failed no case | Filed, sha256 `6056003869fc68f4ff7a211d20296ab1352ce9f8b5ba32c5b891a7a079b21d36`. Whole tier with it below |
| `ie3-listen-case.patch` (last; tests only; **after N1's `n1-pipes-glide`**) | A size written into the running engine, listened to sample by sample, nightly (the lead's rule, 20:46) | Filed, sha256 `59c1f9004349d269b0083643709f5365e2ca00ff26913f33a7185d121f05d469`. Red without the glide, green with it |

`ie3-pilot-overprint` and `ie3-pilot-numbers` are **refiled over the split** (they were `90ef8e8f` and `7dcbcaa8`): their test file's lines moved with it, no line of `ui/` differs.

**Verdicts** ([ver-g.md](ver-g.md)): GO for every one. The pilot's condition, `ie1-shift-tab` landed first, is met. **The valves go in the same push as the plug, the split in the same push as the overprints.**

**Order of what is left** (plain `git am`; all 17 tried so on `38e5304e`, the first push in it): the pilot, the inks, the watch, the
reviewer's cases, Shift+Tab; IE-H's three; `iec-valves-head`; the valves, the plug, the section's cases; the pilot's overprint, its numbers, its revision; the text cases, the wrapper's; and after N1's glide, the listening case.

| Whole combinations, Linux, dev tree | Default tier | Nightly |
|---|---|---|
| 23 patches: to the inks and the watch, IE-2's first six | **862 of 862** (1475 s) | **5 of 5** |
| The reviewer's cases, IE-H's three and the valves too, IE-2's first six | **879 of 879** (1198 s) | **5 of 5** |
| To the valves, IE-2's nine, on `456fa9c` | **874 of 874** (1125 s) | **5 of 5** |
| The same with the plug | **874 of 874** (1321 s) | **5 of 5** |
| The whole order, IE-1's four with it, on `8bdd06b3` | **889 of 889** (1227 s) | **5 of 5** |
| The same on the later tip `58f50dbc` (IE-C's second lobe and bench words landed) | the 428 quick `ui.` cases only: **428 of 428**, no warning, lint ok (675 sources) | not run |
| **The 20 that are left, on `4b708a1a` (IE-1's twelve landed)** | **890 of 890** (1179 s) | **5 of 5** |
| **The whole order of 21, on the tip fetched at 17:41** (the numbers' patch as `8de07bb8`: a comment has changed since) | **894 of 894** (1220 s) | **5 of 5** |
| **The first push's two alone**, on `7264f083` | **874 of 874** (1131 s) | **6 of 6** |
| **All 19, on `128f5a7c`**, before the simulator window | **934 of 934** (1150 s) | **6 of 6** |
| The first 17 of the order, on the tip fetched at 18:45 | **901 of 901** (1426 s) | **6 of 6**, the whole text sweep among them |
| All 19, on `56f5bc32`: the new simulator, before its bake | 970 of 971: `host.sim.bakes`, the shipped tables not yet baked (`EngineTest.cpp:1399`, five times). **No case and no golden of ENGINE's moved** | **6 of 6** |
| All 19, on the baked tip | running; ENGINE's 33 quick cases pass, no golden of its moved | not yet |

The five nightly cases are those named below. Lint ok on the whole order. No golden of the branch moved in the first; of the second, the 137 quick view cases of ENGINE, the frame, the stages, FLOW and VALVES pass. What follows is the pilot's own filing.

**Run, Linux, dev tree:**

- Full build with no warning; lint ok (658 sources). **The whole default tier: 845 of 845** (1099 s).
- **Nightly cases that open or drive ENGINE, 5 of 5:** `shell.workspace.engine`, `ui.build.reverse`, `ui.frame.pictures`, `ui.build.inspect.pictures`, `ui.stages.help.pictures`.
- **After that tier, tests only:** one check added to `engine.edit.drag` (a break had slipped through). ENGINE's 26 cases then pass, and the application's two runs below were made after it.
- **What it stood on:** IE-1's seven (`a1ce298b` and `527815e7` for the two refiled last), IE-2's four (`5132f1ad`), `iec-valves-corners` (since landed), IE-C's pilot `d8512991` and band `5b931fbe`.
- **Since then** the exhaust's three, two host commits and a new `iec-valves-band` (`cf63fdb1`) have come. Mine applies over them all (`git am`, tried just before this filing); that tree is **not built**.
- **Compiled by the dev tree** (the lead's rule of 12:42): every file it changes, `app/Options.cpp` among them (read in its `compile_commands.json`).

**Not run:** macOS, Windows, a real window, a person's hand.

## A bore, a stroke or a rod dragged with the engine running

**It stopped the engine until 22 Dec 20:17; it does not now.** N1's change in place is on the branch. MEASURED in the application on the pilot's drawing, `twin-cam-roadster-18` idling, each dragged in half a second:

| | Before (`128f5a7c`'s simulator) | Since (`56f5bc32`) |
|---|---|---|
| No hand | 838 to 862 rpm | 838 to 862 |
| Rod, 133 to 170 mm | **stopped at 5.75 s** | 839 to 862 |
| Bore | 680 to 1185 | 828 to 862 |
| Stroke | 671 to 1192 | 841 to 862 |

**It clicked instead**, and a person met it in today's row too: a bore made some 6 % larger or more, by any road, gave a sample near full scale half a second later (0.49 to 0.62 on four builds). The cause is a line of `sizesInPlace`: the tailpipe's diameter set in one step. N1's `n1-pipes-glide` lets the pipes glide. **Until it lands, the click is on the branch.**

**Listened to** (`ie3-listen-case`, `ui.build.enginenightly.listen`, 38 s): the simulator plays in the test, with no sound device. Bore, stroke, rod and compression dragged by the pointer, and the bore written at once, on the roadster and `first.json`; every sample of five seconds against the same engine left alone.
A tick is a step between two samples over three times the idle's own, or, in an idle as smooth as `first.json`'s, over a tenth of its loudest sample. Without the glide the steps are 0.09 to 0.44 and six of the ten fail; with it 0.0030 at the most. The bound was moved once, from three times alone, when `first.json` asked for less than can be heard: 0.0015 is left there, at the instant of the sizes.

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

## The valves in the section (`ie3-section-valves.patch`)

The section drew every engine's valves at 0.40 and 0.34 of the bore. Both stages, today's and the pilot's, now draw the build's own, with a line that says them:

| The line | When |
|---|---|
| VALVES 33.8 / 28.0 mm | stated |
| the same, dim, with DERIVED, or DIM: DERIVED where only one is | the build says 0: the simulator's own share of the bore |
| HELD AT THE BORE, amber | one stated wider than the bore: drawn at the bore, as the simulator runs it |
| OVERLAPPING, amber | the head's valves cannot all stand in it, by the head from below's own rule |
| NO VALVE SIZES UNDER THE CAM DIAL, dim | the engine uses none there; the drawing keeps its usual 0.40 and 0.34 |

- **Sizes, places and the overlap are IE-H's** (`headOf`, `planOf` in `HeadBelow.h`), so the two drawings agree. The simulator knows no valve's place.
- **The section is a cut and may differ from the head's plan.** Two valves that stand clear of each other in the head can cross in one flat cut; there the section spreads them evenly. And four valves can overlap in
  the head yet stand clear in the cut: the line still says OVERLAPPING.
- **The plug** stood on the bore's axis, and the wider intake crosses it, so the plug was drawn over the intake's edge. `ie3-section-plug` puts it, and its spark, midway between the two heads. The gap is often no wider
  than the plug, which then touches both. With no size known it stays on the axis. The pilot's eleven goldens move once more for that alone; none on the branch.
- **Against the running simulator:** `ui.build.engine.valves` reads the diameters the simulator uses: 130 shipped builds with the lab, 46 of them with a size of the simulator's own, all to a micron; the other 162 are
  under the cam dial. The engine is on the starter when they are read: a build that turns the lab on without changing the engine's size has no head in the simulator until the crank turns (it reads 0 until then).
- **Goldens:** the pilot's eleven are remade twice. The second time the plug alone moved. The first time, for one reason: their document has the valve sizes at 0, so the section draws the simulator's own, with the line. Today's on the branch do not move: their documents say
  nothing of valves. The new cases hold the change on both stages.

| Broken | At (`SV` = `SectionValves.cpp`) | Fails |
|---|---|---|
| The intake at the old share; the exhaust at the intake's size | SV 16; 17 | `sizes`, `drawn` |
| The kinds swapped; a size at 0 at the old share | SV 16 | `ui.build.engine.valves` |
| The intake, the exhaust at the old place; the exhaust at the last intake's | SV 24; 25 | `sizes` |
| The overlap not said; judged by this cut alone | SV 26 | `sizes`, `drawn`; `sizes` |
| Two that cross never moved apart; spread through the wall | SV 29; 31 | `sizes` |
| A size of the simulator's own as if stated | SV 43 | `drawn` |
| Held at the bore not said; not amber | SV 45; 46 | `sizes` |
| Overlapping not amber | SV 48 | `sizes`, `drawn` |
| The cam dial not said; not dim | SV 38; 39 | `sizes` |
| The stage draws the old intake, the old exhaust | EW 973; 974 | `drawn` |
| The line over another line; the drawing not lowered for it | EW 896; 1133 | `drawn` |
| The simulator's own size plain on the stage; the doubt not amber | EW 897 | `drawn` |
| The person's unit not followed | EW 398 | `drawn` |
| SPARK left on the axis | EW 997 | `drawn` |
| A spread by half the room, not a third | SV 31 | `sizes` |
| Held at the bore said for an intake alone | SV 45 | `sizes` |
| The cam dial's words for a document that names no valves | SV 38 | `sizes` |
| INTAKE's, EXHAUST's room by the old widths | EW 976; 977 | `drawn` |
| A two-stroke under the cam dial spoken of | EW 1138 | `drawn` |
| The plug on the axis, or as far to the wrong side | SV 42 | `sizes`, `drawn` |
| The stage draws the plug on the axis; its spark there (two breaks) | EW 984; 993, 994 | the eleven goldens; `drawn` |

Compiled by the dev tree: every file it changes. Linux only; nobody but me has looked at its picture.

## No text over text (`ie3-engine-overprints.patch`, today's stage)

VER-G's five ([ver-g.md](ver-g.md), section 10), each seen here in a picture before and after. **No golden moves.** T1 is older than `ie3-derived-redline`: VER-G measured it on the code before; it is the third column at 1920 wide.

| | Mended by |
|---|---|
| T1 the piston speed's words over the next figure's | each figure's words are the longest of its wordings that its column holds: "at 6800 rpm (redline)" for "2 S N, at 6800 rpm (redline)" |
| T7, T8 the banks' names and degrees | rows too close are parted; where the panel has no room for that, a line each: "A -52.5" |
| T6 "1" over "2" on the pins | they are two throws at one place along the crank, each with its own pin: their circles lay over one another too. Side by side now, about that place |
| T12 INTAKE over EXHAUST | above a bore narrower than the two, each from the middle out |

**VER-G's probe, with the engines really running** (all 306 builds, five sizes, 1,816 frames): the five are gone from today's stage and nothing new came.

**The pilot's stage** (`ie3-pilot-overprint`) had one more on `x007-heavy-piston`: GAS on EXHAUST's end, 1.8 px. By hand GAS is level with the valves' names, and EXHAUST now reaches past so narrow a bore's wall. GAS begins after it. Taken out, the case fails at
the pilot's stage; the two names' mend taken out, at both.

**Seen by VER-G, and by no check of text over text** (`ie3-pilot-numbers`): "77.1 mm derived" stood over the panel's border, on 37 of the 155 engines (MEASURED by the case before the mend); and on `x007-heavy-piston` the compression's number covered
the gas's figure. The numbers stand inside the panel, the bore's under its line where it would hide the line's end; GAS is written on one line there. The case looks for all three, and each fails with its mend out.

A row is parted by one rule, moved as little as parts it, and left to the bit when nothing in it meets. `ui.build.engine.text` looks at every shipped build's engine (155 different ones in 306 files) at five window sizes, at each tab, metric and
imperial: no glyph shares more than a texel with another, by VER-G's rule and within a word too. It also checks that nothing was left out to make room. The simulator does not run in it: the redline is set to 10,500 rpm and the crank is the stand-in's.

| Broken (`EngineWorkspace.cpp`) | At | Fails (`EngineTextTests.cpp`) |
|---|---|---|
| The long words whatever the column; no shorter ones | 889; 859 | 104; 129 |
| Pins at one place; the pair as large as the others | 645; 638 | 104; 119 |
| The rows not parted; no line each; the room not kept to | 811; 812; 82 | 104; 113; 104 |
| Parted from the first on, not about the middle | 94 | 123 |
| The two names as they were | 1003 | 104 |

## What asking a build for its revision costs, and how seldom ENGINE asks now (`ie3-pilot-revision.patch`)

`BuildDoc::revision()` is `Build::hash()`, which prints every value of the build and hashes the text: about 0.5 ms here. A counter in `Build` is C's, for the next host window; `hash()` stays, as the dyno's curves are keyed by it.
ENGINE looked at its model, and so asked, at every turn. It sees the document through `FrameDoc.h` now, which asks again only after a step, as a drawing or a page of words begins, and after a write of the stage's own.

| MEASURED, `v10-52`, this container | Before | After (a tier running beside it) |
|---|---|---|
| Today's stage: a tick; a drawing | 0.5 to 0.6; 5.4 to 5.6 ms | 0.9; **1.0 to 1.1 ms** |
| The pilot's: a tick; a drawing | 2.5 to 2.7; 6.5 to 7.3 ms | 1.1 to 1.5; **1.3 to 2.0 ms** |
| Asked a frame, today's stage: at rest; drawn (the pointer moving) | 6; 18 | **1; 2** |

**Twice on a frame that is drawn, not once.** Two cases on the branch hold that a drawing shows the document as it is that moment, with no step between (`build.engine.boreline`'s typed bore, `engine.warnings`). Asked only at the step, both failed. So a drawing asks once itself.

`ui.engine.edit.asks` counts the asks on both stages, at rest, drawn and in a drag. **VER-G looked for a stale picture and found none** (a real build, a random script with and without the patch, 4,800 steps twice over, today's stage and the pilot's): the same picture at every step. Where another writer's change and a press fall in one frame, a drag may end elsewhere, as it goes by
the drawing the person still saw (4 steps of 4,800; judged no fault). Broken: the model asking the document itself, no look at a step, none at a drawing, the handles on the document itself, their writes past the wrapper: each fails it. **Held by reading alone:** the wrapper is a
base of the stage before `Workspace`, so that it outlives the handles, which may close a gesture as they go.

## The text case, split (`ie3-text-split.patch`)

| Case | Looks at | Time here, alone, with the pilot's stage and the asks mended |
|---|---|---|
| `ui.build.engine.text`, default tier | 12 engines: each fault's and one of each kind; 3 sizes, each tab, both units | 10.3 s, of it some 6.6 the simulator compiled, which its group shares |
| `ui.build.enginenightly.text`, nightly | all 155, 5 sizes, each tab, both units | 24.5 s |

The nightly reverse run leaves the second out, as TUNE's.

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

**The four tests-only patches**, each check broken once:

| Broken | Fails |
|---|---|
| Bore over stroke, rod over stroke, the piston speed never amber (three breaks); one always amber; one in the accent and not amber | `inks` |
| A listed engine's rod as strong as a stated one; a stated bore dim; the selected section's title not in the accent | `inks` |
| The stage opens a gesture and never closes it | `frame`, `drag`, and the watch itself in `keys` |
| Tab in a drag moves the focus on (`ie1-shift-tab` out) | `frame`, on the handles |
| The set does not begin at its last handle; the board does not say which way (`Handles.cpp`, `Board.cpp`) | `frame`, on the compression |
| The frame does not close a burst before an undo | `frame`, the wheel then an undo at once |
| The unset stroke shows the bore's size | `keys` |
| "m/s" beside a figure in ft/min; the figure in m/s beside "ft/min" | `units` |
| The hold left out of the draw key | `hold` |

Not broken: "nothing takes the driver's keys in a drag" is IE-2's code; `drag` and `frame` check it here.
