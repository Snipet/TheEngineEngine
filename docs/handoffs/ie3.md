# IE-3: the cylinder in ENGINE, taken by hand (22 Dec 2026)

*Package IE-3 of the editing pilot ([interactive-editing.md](../plan/interactive-editing.md), section 4's row "Cylinder size", section 6).
The handle it calls: [ie2-handle.md](ie2-handle.md).*

**PAUSED, 1 Jan, 12:05 UTC, at the owner's word. Where I stand and the next step: [ie3-pilot-on.md](ie3-pilot-on.md), its first section.**

## State (31 Dec, 10:10 UTC)

**1 Jan, 09:43 UTC: `ie3-listen-bound` `785fa044`, for the next window,** laid over `a2c92d63` (the window with N1's pipes, pushed 07:48) and `ie3-combo-filter`: plain; tree `b4780db2`. ENGINE's listening case holds a tick to VALVES' bound (three times the idle's own, or a fiftieth of its loudest sample; three tenths before). MEASURED: the tick at most 0.37 of it in the case's six turns and 0.40 over a whole cycle (25 moments a build), the thump 0.78 and 0.82. `ui`'s day tier 508 of 508, lint 0; its night 30 of 30, alone (09:02 to 09:43 UTC; 25,288 MB free before, 25,278 after).

**All of it but the listening case's lower bound is on the branch**: the thirteen in one push at 21:55, `82d3ab54..2855b76c`, on the lead's word. To try it: `--workspace engine --pilot engine`.

| Patch (`patches/`) | What | State |
|---|---|---|
| `ie3-layout-5.patch` | ENGINE's layout as rows, folded under LAYOUT (the owner's word), the kit's flag: [its page](ie3-engine-layout.md) | **FILED** (`2d357fcb`: v4, on which VER-G's GO stands, over H2's six files); the next `sim` window's, after HEAT's duck, on the lead's word |
| `ie3-derived-redline.patch` | Today's stage: the piston speed follows the redline the engine runs to | **ON THE BRANCH**, `687322d1` (13:29, on the lead's word). Alone: 768 of 768, nightly 5 of 5 |
| `ie3-engine-overprints.patch` | No text over text: VER-G's T1, T6, T7, T8, T12, below | **ON THE BRANCH**, `8b0b37a8` (21:13, on the lead's word) |
| `ie3-text-split.patch` | The overprints' case split: a quick one for each day, the whole sweep nightly (the lead's word, 18:41) | **ON THE BRANCH**, `918df76b` (21:13, on the lead's word) |
| `ie3-engine-pilot.patch` | The four handles, behind `--pilot engine` | **ON THE BRANCH**, `86318f71` |
| `ie3-engine-inks.patch` | Each amber figure and each dim size held by its ink, on graphite and on paper (VER-G's finding) | **ON THE BRANCH**, `27d28a01` |
| `ie3-gesture-watch.patch` | No script leaves a gesture open; Escape after a Tab in a drag; the wheel in the frame. **Needs `ie1-gesture-closed` and `ie1-shift-tab`** | **ON THE BRANCH**, `5a1b0134` |
| `ie3-reviewer-cases.patch` | VER-G's three other breaks: the unset stroke's own number, the piston speed in ft/min, the held picture let go of | **ON THE BRANCH**, `b12afc1b` |
| `ie3-shift-tab-back.patch` | F6 and then Shift+Tab goes back through the handles from the last. **Needs `ie2-shift-tab-in`**, whose mend it holds; no line of ENGINE's changes | **ON THE BRANCH**, `d5ee87d3` |
| `ie3-section-valves.patch` | Both stages: the section draws the build's own valves, below | **ON THE BRANCH**, `22bda9d6` |
| `ie3-section-plug.patch` | The section's spark plug stands in the gap between its two valves (VER-G's finding) | **ON THE BRANCH**, `68e03cfe` |
| `ie3-section-cases.patch` | VER-G's six breaks of the two above that failed no case | **ON THE BRANCH**, `298a4020` |
| `ie3-pilot-overprint.patch` | The pilot: GAS clear of EXHAUST over a narrow bore; the overprints' case looks at the pilot's stage too | **ON THE BRANCH**, `f934e8c8` |
| `ie3-pilot-numbers.patch` | The pilot: the handles' numbers inside the panel; none over the gas's figure (VER-G saw both) | **ON THE BRANCH**, `a8524906` |
| `ie3-pilot-revision.patch` | Both stages ask for the document's revision once a frame, once more to draw (the lead's word, 18:41) | **ON THE BRANCH**, `b1eee948` |
| `ie3-text-cases.patch` | VER-G's five breaks of the overprints' mends that failed no case | **ON THE BRANCH**, `1f1f4596` |
| `ie3-framedoc-cases.patch` | VER-G's three breaks of the revision's wrapper that failed no case | **ON THE BRANCH**, `2855b76c` |
| `ie3-listen-case.patch` (tests only; **after N1's `n1-pipes-glide`**) | A size written into the running engine, listened to sample by sample, nightly (the lead's rule, 20:46) | **ON THE BRANCH**, `82eed94c` (00:29, on the lead's word). VER-G: GO |
| `ie3-listen-moments.patch` (tests only) | The case on three moments of the idle's beat, its bound drawn from many (VER-G's find) | **ON THE BRANCH**, `77f6068e` (01:31 on 23 Dec, during the hold, on the lead's word). VER-G: GO |
| `ie3-listen-first-write.patch` (tests only) | One bump at one write, which the idle's beat hid (IE-X's find) | **ON THE BRANCH**, `3f2895cd` (10:39 on 23 Dec, on the lead's word). VER-G: GO |
| `ie3-listen-bound.patch` (tests only; **on IE-C's `iec-listen-header`, with N1's pipes, `n1-pipes-smooth-v2` and its `-2s`**) | The case's bound for a tick brought down to VALVES', and 6.3 s listened to | Refiled on the shared listener, sha256 `785fa044386ffe9063b023c0ebe5db017c6ec0a0fcd202c9368a08c2c128e0d0`. Twelve of 22 hands red without N1's pipes, green with them |
| `ie3-window-edit.patch`, with `ie3-window-count.diff` in the same push | `shell.window.edit`: the bore dragged in the real window; and the window's scripts move the pointer | **ON THE BRANCH**, `4503d610` and the count `2fad4ebf` (12:31 on 23 Dec, on the lead's word). VER-G, VER-F: GO; M3 read it |
| `ie3-held-edge.patch` | **CI's macOS and Windows red**: a stated stroke is itself on every machine; a golden's words said when they differ | **ON THE BRANCH**, `da63d7b7` (23:48 on 22 Dec, on the lead's word). The default tier 986 of 986 (Linux); CI's macOS and Windows are to say. Below. **Outside my paths:** `tests/ui/views/Main.cpp` (lent) |
| `ie3-golden-words.patch` (tests only; **after `ie3-held-edge`**) | The kit's goldens say their words too: one header for both | **ON THE BRANCH**, `8663917c` (10:39 on 23 Dec, on the lead's word). VER-G: GO |

**Verdicts** ([ver-g.md](ver-g.md)): GO for every one. The pilot's condition, `ie1-shift-tab` landed first, is met. **The valves go in the same push as the plug, the split in the same push as the overprints.**

**What is left:** `ie3-listen-bound`, with N1's pipes (VER-G: GO). **A proposal for the owner:** [ie3-engine-layout.md](ie3-engine-layout.md), one choice for the layout and the count.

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
| **All 19, on the baked tip `3395bd17`** | **971 of 971** (1996 s); no case and no golden of ENGINE's moved | **6 of 6** |
| **What was pushed, `2855b76c`, with IE-C's three** | **982 of 982** (2052 s) | **6 of 6** |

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
Both ears; each sound must differ from the engine left alone, or the hand was not heard. The meters are VER-G's, as VALVES' case has them: the sharpest corner over one sample (a tick) and over a millisecond (a thump).

**It stands on many moments, and at first it did not.** What a write leaves depends on where in the idle's beat it comes. I drew the first bound from one run, and with the starter held 0 to 117 ms longer nine moments of twelve failed it with nothing wrong (VER-G). The worst of each, sixteen moments of mine, 5 to 130 ms on, every hand:

| The worst | N1's glide (on the branch) | Allowed | `n1-pipes-smooth` | Allowed by `ie3-listen-bound` |
|---|---|---|---|---|
| Tick, roadster | 0.0061, 0.195 of the idle's loudest sample | 0.3 of it | 1.19 times the idle's own | 3 times |
| Tick, `first.json` | 0.0056, 0.146 of it | 0.3 of it | 1.43 times | 3 times, or a fiftieth of the loudest sample |
| Thump, either | 1.26 times the idle's own | 1.7 | 1.26 | 1.7 |
| Loudest sample, either | 1.26 times | 2 | 1.26 | 2 |

VER-G's 36 moments read 0.202 at the most with the glide. The case plays three: the one it began with, and the worst for each engine; 106 s alone. Broken: nothing sent, 0.3 in one ear, a 2 ms bump of 0.03, one sample of 0.007 at each write: 22 of 22 hands each; the glide taken out: all 18 of the bore's and the stroke's, ticks of 0.053 to 0.81.

**What the first write alone sets going** (`ie3-listen-first-write`). A thump is the greatest over the whole sound, and an idle thumps by itself: one bump at one write hid (IE-X's find), and so did a step at the first sample of the hand's first frame (VER-F's). The patch holds what follows the first new value by itself, less the same engine's left alone. Its first form, with bounds from one moment, would have failed at others; this one is drawn from 56:

| After the first new value | The worst of 56 moments, times the idle's own: tick; thump | Allowed |
|---|---|---|
| 10 ms: nothing has arrived | 0.10; 0.00 | 0.3; 0.1 |
| 50 ms: a cylinder has fired with the new size | 1.21; 0.82 | 1.8; 1.25 |

| Planted once | Hands of 22 that fail |
|---|---|
| A 2 ms bump of 0.001, or one sample of 0.001 in one ear, in the first 10 ms | 22 |
| A step of 0.003 from the hand's first frame on, in one ear | 22 |
| A 2 ms bump of 0.01, 14.6 ms on | 22 |
| The same of 0.003 | **0** |
| One of 0.006 at a later write of a drag | **0** (with the case as it was first; 0.02 there fails) |

**On the shared listener** (IE-C's `iec-listen-header`, `tests/ui/build/Listen.h`; read here, GO): the 22 sounds and their first writes print the figures they printed before, to the last digit; my nine breaks fail as many hands as before (22 each, 18 with the glide taken out); an engine given two moments fails. Its check of the hand asks for the right way and a least amount, so any build can be listened to: mine went red on the hot-vee's drawing, where 9 px are more of a ratio (N1's find).
With N1's pipes on a ramp of 2 s, `ie3-listen-bound` at seven moments over a cycle: the largest tick 1.74 times the idle's own, 3 allowed.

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

## In the real window (`ie3-window-edit.patch`)

The window's `--script` refuses `pointer`, `wheel` and `shot` lines by their numbers since `5cda3f81` (before it, it read them and did nothing, without a word). The patch gives it `pointer` (move, down, up, click), as SDL
delivers them, beside `windowkey` and `drop`. `wheel` and `shot` are still refused there; `await-minimised.txt`, whose example of a refused line was a pointer's, has a wheel's.

Where a `pointer` line still did nothing in silence, each now held:

| Case | Whose find | Now | Held by |
|---|---|---|---|
| A knob dragged: SDL's relative mode reads how far a move went, not where it is | M3 | It turns | `shell.window.ref` (nightly), its new script |
| A press and its moves in one frame, as on a slow machine: SDL drops the moves waiting behind a press that takes the pointer | Mine, in testing the first | A press has a frame to itself | The same |
| A press outside the window | M3 | Fails by its number | `shell.window.await.minimised` |
| A display at scale 2 | M3 | The point is in the Panel's px at any scale | **No test:** run by hand, 7 of 7 checks |

`shell.window.edit` (some 25 s): the application's window, the first build, the engine running; the bore's grip pressed, dragged six px, let go, and the pointer moved on without it. The size is at the simulator while the hand holds it, and stays after; the engine runs. It fails without the pointer's moves, without the letting go (VER-G's find) and without `--pilot engine`.
It holds the way from the hand to the engine, not the old stall: so short a drag did not stop the engine on the old simulator either (MEASURED). It is the eighteenth of the window's tests, which `build.yml` counts by number and by name.

## One digit on two machines (`ie3-held-edge.patch`)

`ui.engine.edit.hold` failed on CI's macOS and Windows (run 51181801691) and passed on Linux: "2 S N, at **7812** rpm (redline)" there, **7813** here, found by laying macOS's kept picture over mine.

- **Why.** The drag ended at 96 mm, and 25 m/s at 96 mm is 7812.5 rpm exactly. `sizeOf` made a volume of the stated bore and stroke and came back through `std::cbrt`, whose last bit is each C library's own: glibc's stroke is 0.09599999999999999.
- **The mend.** A stated size that the simulator does not hold to another is itself. With that alone, Linux draws macOS's and Windows' frame to the hash (`d0642f0c327d23f8`).
- **The case** ends at 97 mm, 7732 rpm. `engine.edit.held.stroke` is made again for that; no other golden moves.
- **The words.** `golden()` prints the frame's words with their places when the text's hash differs, and writes `<name>.words.txt` beside the picture on every run. The golden files are not a byte larger. With `ie3-golden-words` both suites do, and each word's line has its right edge, size, weight and its glyphs' own fingerprint, so whatever moves the hash moves a line.

**How the rest was looked for.** All 349 cases of `tee-view-tests` run four more times, each against a stand-in for another C library, loaded before the real one: every result of `cbrt`, `sin`, `exp`, `pow` and the like one last bit up; one down; every number printed a trillionth larger; smaller. What changes stands on an edge. **ENGINE's eleven pilot goldens: none, any of the four ways.** Outside the pilot (all pass on all three of CI's machines today, by that run):

| Where | What | How likely |
|---|---|---|
| `scope.*` | The demo's 0.25 and 0.75 printed to one figure: an exact half, which these three libraries all send to the even digit | Safe while all do so |
| `peak.dyno`, `peak.ribbon` | 497.5 Nm, the same | The same |
| `exhaust.*`, `dyno.*`, `garage.*.compare`, `scope.*` | A place near a 1/2048 px edge of the fingerprint: the geometry's hash, not a word | A library's new version could do it |
| `air.*`, `engine.twostroke.large` | An axis's decimals from `floor(log10(step))`: 0.10 reads 0.100 if `log10(0.1)` is a bit under -1 | Low: the libraries give powers of ten exactly. The kit's `Plot` guards it with 1e-9; these two do not |

The stand-in nudges exact results too, which no real library does: it finds more than can happen.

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
