# IE-X: the exhaust drawn to scale (22 Dec 2026)

*Groundwork at risk for the phase after the editing pilot ([interactive-editing.md](../plan/interactive-editing.md)): `ui/views/exhaust`
and its tests. One patch filed, no code pushed.
State at 11:22 UTC. The sketch is a private page; the lead has its link.*

## In short

1. **Today nothing on the stage shares a scale.** On the 1.8 L four in the large window a metre is 109 px of main pipe and 368 px of tail.
   Every bore is a fixed width in pixels, whatever the build says.
2. **One scale for lengths and bores works for the whole system.** It gives 100 to 220 px a metre, so a 52 mm pipe is 5 to 11 px wide. That is
   enough to see and too little to pull. **I propose two drawings:** the whole system to one scale, and the header again, closer.
3. **Every size can be worked out in the interface.** My derivation was checked against the simulator's own pipes on all 300 four-stroke builds.
4. **Two faults in today's stage** came out of the check, and both matter more than the scale:
   - **28 of the 300 four-stroke builds are drawn as another engine's exhaust** (a V16 as a V8). The stage reads the layout dial and never `engine.custom`.
   - **An H-pipe is drawn that is as good as closed.** On 208 of the 211 builds with an H its bore is 1.4 to 3.8 mm (measured); the stage draws it 8 px thick.

## What is drawn today, and at what scale

Px a metre, measured by running `layoutExhaust()` on four builds; the small stage is 696 x 574 (a 1100 x 700 window), the large 1128 x 874.

| Part | Roadster 1.8, small / large | V8 (NA), small / large | 600 cc bike, small / large | Bore drawn |
|---|---|---|---|---|
| Primary, straight run | 171 / 337 | 163 / 320 | 263 / 517 | 6 px |
| Primary 1 with its bend | 344 / 535 | 303 / 508 | 527 / 820 | 6 px |
| Collector's pipe | 121 / 195 | 125 / 203 | 183 / 296 | 8 px |
| Main pipe | 56 / 109 | 31 / 63 | 465 / 911 | 10 px |
| Muffler | 79 / 128 | 69 / 112 | 133 / 215 | 28 to 36 px by kind |
| Tail | 188 / 368 | 147 / 302 | 752 / 1473 | 9 px |

- **To scale with each other only:** the primaries' straight runs. The bend after them adds a different length to each, so the whole primary is not.
- **Schematic, because each chain part has a column of fixed width** (`ExhaustStage.cpp`, "the chain's columns"): converter, crossover, resonator,
  muffler. Main and tail share what is left, 62 to 38, whatever their lengths. Both sides share the columns so that a crossover lies straight across.
- **Schematic, with nothing behind them to scale:** the heads, the ports' spacing, the turbine housings (the simulator gives a volume), the exits (a position
  word), the collector's cone and an X (joints without length).
- **A two-stroke's pipe is to scale already**, lengths and bores. Only its silencer is not wholly so: its length is, its can's width is a guess (2.2 times the
  core, 5 px at least), and a can's 80 mm outlet tube is not drawn.
- **The pressure trace is placed on a path with two wrong lengths** (read): after the main pipe it counts 0.4 m a part whatever `linkLen`, `postLen` and
  `resLen` say, and a muffler as twice its first chamber (1.0 m for a V8's chambered can, which happens to be right; 0.84 for the roadster's 0.87; 1.25 for a V8's three-pass).

## The sizes the simulator uses

Read in `sim/exhaust/slots.fm` (`shape()`) unless said. L is the layout's table (`sim/core/layouts.fm:93` on). "Stated" wins when above 0; a bore stated under
10 mm is raised to it (`slots.fm:50`, `2203`), and refused at a person's input.

| Size | When not stated | Where |
|---|---|---|
| Primary length | L's header x e^(0.98 (Headers - 0.5)), a flat four's second bank x 1.75 | 1090 |
| ...as built | every primary, stated or not, x (1 + spread x -1, -0.5, 0, 0.5 or 1): 600 mm stated is built 564 to 636 at the default 6 % | 1088 |
| Primary bore | 0.46 of the cylinder's bore; after a step x `primStepD` | 1072, 1100 |
| Collector's pipe | 0.38 m (a bike 0.25); the main pipe's area, x 0.85 with more than one collector | 1150, 1156 |
| ...under a turbo of the older boost model | narrowed again by the turbo's level and size: it stands for a turbine | 1141, 1154 |
| Main pipe | L's length x e^(1.39 (Pipe - 0.5)); L's bore | 1186, 1196 |
| Tail | 0.40 m (a bike 0.10); L's bore; two tips 0.15 m each at 0.71 of it | 1188, 1319, 1550 |
| L's bores | x (cylinder's volume / the layout's)^0.45, never under 1 | `engine.fm:462` |
| Chambered muffler | m, then a tube 0.20 m (a bike 0.12), then 0.6 m; bores: pipe x sqrt(1 + 15 mu), pipe, pipe x sqrt(1 + 9 mu). m: L's; mu: the Muffler dial | 1357 on |
| Straight-through | one tube 1.6 m + 0.20; **its shell has no size** | 1422 |
| Three-pass | 0.45 m, 0.8 m, 0.45 m, 0.8 m: 2.5 m of path; **how it folds in the can is not said** | 1455 on |
| With a bypass | the can gains a 0.25 m tube each side; the bypass is 0.5 m longer than the can | 1334, 1530 |
| H | `crossLen`, 0.25 m by default; bore: the pipe's x sqrt(Crossover dial, 0.001 at least) | 1577 |
| Quarter-wave stub, Helmholtz neck | from the note and **the speed of sound in the main pipe now**: they grow as the pipe warms | 1271, 1286 |
| Converter, flap, X, collectors, merges | **no length at all**: a resistance or a junction | 1207, 1225, 1251 |
| Two-stroke | all stated, never derived | `twostroke/chamber.fm`, `build()` |

**Measured:** the program run on every shipped build (306, of them 300 four-strokes; the builder switched on where a build has it off) and each pipe's length and
bore read out, against this table worked in a script. Within 0.2 % (primaries, collectors' pipes, main, tail, the muffler's path) on 283. The other 17: 12 have the older boost model's
narrowed collector pipe; three state a bore under 10 mm, which the loader refused in my probe; two are custom geometries the simulator refuses, so the
layout dial's engine runs. (Four builds agree only with the engine started: the dials' smoothing does not run while it is stopped.) Not checked: the stub, the neck, tips, steps, gate pipes.

**The range on shipped builds** (computed): port 1 to the tail 1.5 m (superbike) to 7.3 m (a truck's stack), the median 5.1 m; primaries 0.21 to 1.21 m;
main pipes 0.23 to 4.85 m and 45 to 124 mm.

## Two things a handle will meet

- **On 186 of the 300 four-stroke builds the builder is off** (`exhaust.model` 0 and `boost.model` 0). There the simulator reads only the four dials, and a stated primary length does
  nothing. So the first grab must also set the model to Builder. At its defaults that is the same sound to the bit (read, `docs/models/exhaust.md`).
- **Almost nothing is stated today:** no shipped build states a primary's or main pipe's length. Nearly every number will start dim, as derived.

## Two faults in today's stage

1. **The wrong engine.** `resolveExhaust()` takes the ports, banks and collectors from `engine.layout` alone. With `engine.custom` on, the simulator takes them from the
   custom geometry (`engine.fm:656`, `customLayout()`). 126 of the 300 are
   custom; on 28 the drawing is another engine's, among them `v16-45`, `w12`, `rotary-3`, `bike-triple` and the V-twins. Computed from both rules;
   seen in the application on `v16-45`, which shows eight primaries and "V8 crossplane, 8 into 2". It also reads `engine.cycle` without
   `engine.custom`, where the simulator needs both.
2. **The H-pipe.** `crossKind` is H by default and the Crossover dial is 0 by default, so the usual dual system has a tube of 2 mm. The stage draws it at 8 px, labelled H-PIPE.

## What a to-scale drawing has to solve, and what I would do

| Problem | Proposal (judgement) |
|---|---|
| **3 m beside 40 mm** | Not a problem to see, only to pull. In the whole system 1 px is 5 to 10 mm. In the closer header 1 px is 1 to 3.5 mm of length and 2 to 7 mm of bore |
| **Bends** | None. Each pipe lies straight along the gas's way: its length is its length, a ruler in metres is true, and its end can be pulled |
| **Joints without length** | A fixed gap of 16 px with thin lines; the ruler breaks there. A primary shorter than the longest reaches the joint by a dotted line |
| **Sixteen primaries** | They fit on the smallest stage (295 px a metre, 14 px a row). There a pixel of wall is 7 mm of bore: it is typed, or pulled with a geared drag |
| **Duals** | Two lanes. A crossover starts at the longer side's end; the shorter reaches it by a dotted line. An H's tube is drawn at its length between them, not stretched to the lanes |
| **4 into 2 into 1** | One more step along the same line; no rule of its own |
| **The car's length** | There is none in the Spec: only `car.wheelbase`, and an exit is a position word. I would draw no car, only the ruler |
| **Cans** | Chambers at their own bores. A straight-through's shell dashed, because it has no size. A three-pass unrolled, and said to be |
| **Stub, neck** | Laid beside the pipe, their length worked at the gas's temperature now, or at a stated 700 K when there is none |
| **Turbines** | A mark at the joint, as today. The narrowed pipe of the older boost model is drawn at its own bore, not the narrowed one |

**One drawing or two: two.** The whole system below, the header above it, both always there. One drawing alone fails the wall: at 150 px a metre a pixel is 13 mm of bore.
Pipes after the header are pulled for length in the whole system, and their bore by the number (`GripShape::none` in the shared handle: press to type, drag to change).

**Behind the switch.** As the cams' package: the same `ExhaustWorkspace`, a second factory named in `ui/views/exhaust/pilot.h`, and a new layout and drawing in files of
their own. The heat tints, temperatures, pressure traces, selection and pages are shared. Without the pilot no line that runs today changes.

## For the lead to rule

1. **The two drawings**, as sketched?
2. **Which number stands on a primary?** 600 stated is built 564 on cylinder 1. I would show the field's 600, so that it agrees with the panel, draw the pipe at 564, and say "built 564" beside it.
3. **The wrong engine (fault 1): mend it in today's stage too?** It changes what a person sees by default, so I will not do it unasked. The pilot would read the right one either way.
   I would file it as a small patch of its own; the demo's builds have no `engine.custom`, so I expect no golden to move (not tried).
4. **The H-pipe:** in the pilot I would draw it at its real bore with its number. Whether a new build's H should be open is a question for the content's or the simulator's owner.

## Not run, not known

No window, no macOS or Windows. The pictures of today's stage are `tee-headless`'s, the software rasteriser's. The sketch is not the application's drawing.

## The two-stroke's silencer, for today's stage

`patches/iex-silencer-by-hand.patch` ([v-drag-defects.md](v-drag-defects.md), item 3). The silencer's choice is now on the stinger's page and on the header's: a straight
pipe is all header and has no stinger to press. The sizes stay on the silencer's own page, which appears once it is fitted.

- **The test:** `ui.exhaust.twostroke.silencer`, new, presses only what the stage has, on a chamber and on a straight pipe. It failed before the cure.
- **Each line taken out once:** `ExhaustWorkspace.cpp:286` (the header's) and `:307` (the stinger's); each fails `ExhaustTests.cpp:762`.
- **In the application** (`tee-headless`, the mx125 with its silencer taken off in a scratch copy): the stinger pressed, the row turned to Packed by the wheel, and the
  simulator had `engine.tsSilencer` 1. The row's menu was not tried: the headless application does not show a host's menus.
- **What a person sees change:** one more row on those two pages and on their cards.
- **State:** builds with no warning, lint ok (636). **The whole default tier is running: no count yet.**
