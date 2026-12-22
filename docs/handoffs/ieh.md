# IE-H: the head from below (22 Dec 2026)

*Package IE-H, groundwork at risk: the drawing in the row "Valves in the head" of
[interactive-editing.md](../plan/interactive-editing.md), section 4. The phases after the pilot are not approved, so
nothing here changes what a person sees. The sketch is on a private page; the lead has the link.*

## State (22 Dec, 14:21 UTC)

| Patch (`patches/`) | State |
|---|---|
| `ieh-head-below.patch` (base `c2aab05`; three new files and seven new goldens) | Filed. Builds with no warning, lint ok (639 sources), its six cases pass, every break fails. **The whole default tier: 766 of 766, no failure, no skip; no golden moved.** Four nightly cases: 4 of 4 |
| `ieh-head-cases.patch` (on the one above; `HeadBelowTests.cpp` only) | Filed. The five breaks [VER-F](ver-f.md) found that failed no test, each held now (below). Builds with no warning, lint ok (643 sources), the seven head cases pass, no golden changed. **The whole default tier on both: 794 of 794, no failure, no skip.** The four nightly cases: 4 of 4 |
| `ieh-head-derived.patch` (on the two above; the lead's word, 14:01) | Filed. A size the simulator chose itself is dim, and words say so. Builds with no warning, lint ok (643 sources), the seven head cases pass, every break fails. **The whole default tier on the three: 794 of 794, no failure, no skip.** The four nightly cases: 4 of 4 |

```
fed244b1b49df9333776a55822f61cb7d47cc35b0d28013efdc4451fd965f0cb  ieh-head-below.patch
fa3f7576ef3d06ed051382e7324e1c1e990e718e02314ad476e998e3f8736379  ieh-head-cases.patch
a1f609ced8e8e7e4a1f39a755be0a8df7c1e849a83472757869f886d492a41a5  ieh-head-derived.patch
```

The lead's rulings (11:15): the ring is the layout rule, and the drawing says it is a convention; the gap is never a number; amber says the ring cannot
keep the valves apart and that canted ones have more room; no plug.

**For the manual:** *the head is drawn evenly spaced. The simulator knows how many valves there are and how wide they are, not where they sit.*

### What was built

- `headOf`, `planOf`, `placesOf`, `drawHead`, as agreed below, and `diameterAt`. One more, `headWords`, gives the drawing's words as text, so a test can read them.
- **Nothing calls it yet.** No stage changes, so nothing a person sees does.
- **Words beside the bore:** the three sizes; "Drawn evenly spaced: the simulator knows sizes, not places."; in amber "Valves touch. Canted ones
  have more room than this flat view."; and for a valve over the bore "Intake stated 78.0 mm, used at the bore."
- **Two valves:** on one line the two grips would be about 4 px apart. The intake's stands on its rim up and to the right, the exhaust's down and
  to the left, more than 40 px apart. A drag is still read across only.
- **Past the bore** `diameterAt` goes on growing (2 m a metre), so the handle meets its stop and can say why.

### The goldens (`tests/ui/views/golden/`), all new

**Looked at by this session (IE-H, an agent), not by a person:** the software rasteriser's pictures, all seven as they are blessed, on 22 Dec at 11:27 UTC. All but
`none` also say "Drawn evenly spaced: the simulator knows sizes, not places."

| Golden | Why it is there | What the picture shows |
|---|---|---|
| `valves.head.four` | The usual head, at the least size it is made for | Bore 82.5 mm; two blue intakes of 33.8 mm at the left, two orange exhausts of 28.0 mm at the right, an even gap all round |
| `valves.head.two` | Two valves on one line, at the simulator's own sizes | Bore 86.0 mm; 41.3 mm beside 33.5 mm |
| `valves.head.five` | Three and two; density 1 | Bore 86.0 mm; three intakes of 27.5 mm round the left wall, two exhausts of 28.4 mm |
| `valves.head.touching` | Rims over one another, the doubt in words | Bore 86.0 mm; 2 x 41.0 and 2 x 35.0 mm, every rim amber and whole where they cross; "Valves touch..." in amber |
| `valves.head.paper` | The light theme; a valve stated over the bore | Bore 60.0 mm; the intake fills it, the 30.0 mm exhaust lies over it; "Intake stated 78.0 mm, used at the bore." |
| `valves.head.ghost` | The rims as they were when a hand took a valve | `four`, with thin grey rims where the valves stood when the intakes were 30.0 mm |
| `valves.head.none` | No head: the words alone | "The engine runs the cam dial, which uses no valve sizes." |

What looking found, and what it did not: the sentences over the sizes (below) were found by looking. The rim that went backwards was found by a script, before any code.

### The `[nightly]` cases

**None runs this drawing, because nothing calls it yet.** Four cover the VALVES stage or the programs it is built into: `shell.workspace.valves` (the application's
VALVES with the engine running), `ui.frame.pictures`, `ui.stages.help.pictures` and `ui.build.reverse`. Run after the tier: 4 of 4 pass.
When IE-C's stage calls the drawing, `shell.workspace.valves` still opens today's stage and not the pilot's, so it will not cover it either.

### A size the simulator chose itself (`ieh-head-derived.patch`)

With `dIn` or `dEx` at 0 the simulator chooses the size from the bore, and the drawing wrote it exactly as a stated one (IE-C's finding). Now it is in dim ink, and words say what dim means:

| The head | The words |
|---|---|
| Both sizes the simulator's | "Dim: the simulator's own sizes." |
| One of them | "Dim: the simulator's own size." |
| One, and the other stated over the bore | "Intake stated 78.0 mm, used at the bore; exhaust the simulator's own." One sentence, as the least rect has no room for two beside the doubt |

**Two goldens moved and were blessed anew, both this drawing's own and neither on the branch:** `valves.head.two` and `valves.head.five`. The reason is the same for both: they show the
simulator's own sizes, so each gains the sentence (and the dim ink, which a golden does not record). Looked at by this session, an agent, before blessing. No other golden moved.

**The words' case** now runs at four rects (300 x 180, and the pilot's 363 x 189, 304 x 180 and 300 x 254), for seven heads of two, four and five valves, in mm and inches: no word leaves the
rect, meets the bore or meets another.

| Broken in `HeadBelow.cpp` (line) | Fails (`HeadBelowTests.cpp`, line) |
|---|---|
| 325, a derived size in the plain ink; every size dim | `inks`, 405; 384 and 405 |
| 249, the intake's mark on the exhaust's line | `words`, 304; `inks`, 405 |
| 262, the sentence not said | `words`, 300, 301, 330; goldens `two`, `five` |
| 263, one size called both | `words`, 301 |
| 258, not said beside a held size | `words`, 302 and 303 |
| 260, a second sentence beside a held size | `words`, 343 (words over words) |
| 273, lines a pixel taller | `words`, 343 (no room left) |

### Each check broken once in `HeadBelow.cpp`

| Broken (line in the unbroken file) | Fails (`HeadBelowTests.cpp` as in the first patch, line) |
|---|---|
| 138, the bore cap dropped | `fields`, 115 |
| 125, 119, 121, 127: the cam dial, a rotary, a two-stroke, no bore not seen | `fields`, 128, 129, 130, 132 |
| 140, the wrong range | `fields`, 110 |
| 158, the gap always 0 | `ring`, 175 |
| 164, what is left over put on one side | `ring`, 171 |
| 55, three intakes not kept apart | `ring`, 171 |
| 175, a big valve drawn past the bore | `ring`, 159 |
| 33, a pair too big for any diameter taken as fitting | `ring`, 162; `packing`, 201 |
| 167, the sides swapped | `ring`, 171 |
| 185, an overlap not marked on both valves | pictures, 347 |
| 159, the places not taken from a pair that fits | `ring`, 159; `rim`, 235 |
| 199, the scale from the valves too | `rim`, 230 |
| 86, two valves' grips on one line | `rim`, 246 |
| 226, the grip read up and down | `rim`, 241 |
| 234, held at the bore past it | `rim`, 251 |
| 236, the field's range not kept | `rim`, 252 |
| 222, NaN let through | `rim`, 255 |
| 257, 255, 251: the convention, the doubt, the held size not said | `words`, 274, 277, 278 |
| 99, words not wrapped | `words`, 295 |
| 304, every rim amber when any valve touches | pictures, 367 |
| 292, a ghost of another head; no ghost | pictures, 334, 331 |
| 269, no words when there is no head | golden `none` |

### The breaks VER-F found that failed nothing (`ieh-head-cases.patch`)

A golden records shapes and text and no colour. So `valves.head.inks` reads the ink of each drawn letter, on both themes. That is stronger than having
`headWords` say which ink it means: the drawing could still use another.

| Broken in `HeadBelow.cpp` (line) | Fails now (`HeadBelowTests.cpp`, line) |
|---|---|
| 292, a ghost of another bore drawn | pictures, 389 |
| 86, a two-valve head's grips upside down | `rim`, 255 and 256 |
| 73, three intakes gripped by the first | `rim`, 259 |
| 315, INTAKE and EXHAUST in each other's ink | `inks`, 359 to 361 |
| 327, the doubt's sentence not amber | `inks`, 363 |
| 327, every sentence amber (mine) | `inks`, 363 |
| 304, the valves' rims in each other's ink (mine) | pictures, 422 |

**One fault the tests missed and the pictures showed:** with the most words there are, the sentences ran over the sizes. The words' check was too
loose; tightened, it failed on that drawing (line 306 as it then was), and the words were cut.

**Not tested:** any pointer or handle (IE-C's), the real GPU, macOS, Windows. Nobody has looked at it on a screen.

## Study: a valve's lift against its seat (22 Dec, 14:30 UTC; asked by the lead at 14:29)

*A study. No code. **Measured** means run on today's simulator (dev build, Linux) in a scratch test, not kept. **Read** means in the code. The rest is judgement. The sketch is
on a private page; the lead has the link.*

**In short**
- **ENGINE already draws it:** its section shows both valves from the side, opening as the crank turns, live or slowed (read).
- **It can be drawn today with no simulator change,** for cylinder 1.
- **Telemetry has no lift now.** `tel.valve.lift` is the continuous lift's *command*, a share, and not a valve's place.
- **In three cases the simulator's own lift record is wrong or silent:** a resting cylinder's exhaust, the second exhaust event, and a floating valve.
- **I would add a strip above the plan, not a second side view beside it.** I would not start before the head from below has been seen.

### Where a lift can be read today

| Source | What it gives | What it lacks |
|---|---|---|
| **The Scope:** `liftIntake`, `liftExhaust` (`sim/spec/scope.fm:21-22`) | Cylinder 1's last whole cycle, a value a degree, each a share of full lift. ENGINE uses it, slid to `valve.ivo` and `valve.evo` so that a phaser shows at once | Metres. An engine that stands still: it keeps the last cycle, so an edit does not show |
| **The cam editor's lobes:** `Lobe::liftAt` (`ui/views/valves/ValvesModel.cpp`) | Metres at any angle, from the build, by the simulator's own cam law; the second event and free valves too. The flow bench's discs use it with `engine.crank`, `valve.inPhase` and `valve.exPhase` | What happens as it runs: a resting cylinder, float, the continuous lift |
| **Telemetry:** `engine.crank`, `valve.inPhase`, `.exPhase`, `.stage`, `.active`, `.floating`, `.lift`, `.ivo`, `.ivc`, `.evo`, `.evc` | Everything the lobes need to stand where they run now | A lift |

**S1's three fields** (`s1-valve-telemetry.patch`, not landed) are not needed to draw the lift, but two things around it need them:
- `floatSpeedEx`: today only the intake's float speed is told, while `floating` is either's. So the drawing could not say which valve floats.
- `inDur1mm`, `exDur1mm`: the lobe as made. It is a check that the drawn lobe is the one that runs. By S1's page `Lobe::build` gives the same figure until `s1-short-ramp` lands, and must change with it.

### What goes wrong if the Scope is simply believed

| Case | What the Scope says | What is so | How known |
|---|---|---|---|
| **One cam stage** | The share is of the taller of stages A and B, **even with stages off** | Kei triple turbo: lift 7.5 mm, B's unused default 12 mm; the peak reads 0.625 and not 1. 96 of the 134 shipped builds on the lab valvetrain are like this | Measured; the count from the files. ENGINE allows for it (`EngineWorkspace.cpp:394-404`) |
| **A resting cylinder** | The intake shut, **the exhaust still opening**, peak 0.909 | Both shut: `areaEx` gives 0 while `offEx` is set | Measured, a V8 with all eight resting; `liftEx` (`valvetrain.fm:285`) lacks the intake's check |
| **The second exhaust event** | Nothing: 0 from 560 to 660 degrees with a 6 mm event there | The valve opens; its area is added in `areaEx` (`lab.fm:302`) | Measured |
| **Float** | The same shut angle as below the float speed | The valve lands 33 degrees later at 1.08 of the float speed | Measured: the tail is in the area table alone |
| **The cam dial** (`valve.model` 0) | A share only | There is no lift in metres. ENGINE says so in words | Read |

So ENGINE's section, today, moves a resting cylinder 1's exhaust valve, and shows neither the second event nor float. These are for the simulator's owner and ENGINE's; I changed nothing.

### How it was measured, for S1's cases

A scratch file in `tests/sim/valvetrain/` on the package's own `Rig` (`Engine.h`), run on 22 Dec at 14:29 UTC on the branch's simulator of that morning, not kept. `r.ctl().scopeOn = 1` before `start()`; then the whole of
`scope.liftIntake[d]` or `scope.liftExhaust[d]`, d from 0 to 719, read with `r.field(...)`: its greatest share, the degree it is at, and the first and last degree over 0. The
Scope is written when cylinder 1's cycle comes round, so play at least two cycles after a change.

```cpp
// 1. a resting cylinder's exhaust
Rig r("default", {{"valve.model", 1.0}, {"valve.deacMask", 255.0}});
r.ctl().scopeOn = 1;  r.start(0.5);  r.torqueAt(1800.0, 0.25, 2.0, 0.3);
// vt.lab.offIn[0] 1, vt.lab.offEx[0] 1, tel.valve.active 0
// 2. the second exhaust event
Rig r("default", {{"valve.model", 1.0}, {"valve.auxOn", 1.0}, {"valve.auxOpen", 560.0}, {"valve.auxDur", 100.0}, {"valve.auxLift", 0.006}});
r.ctl().scopeOn = 1;  r.start(1.0);
// 3. float
Rig r("engines/ref-05-inline-4", {{"valve.model", 1.0}, {"valve.train", 0.0}, {"valve.springRate", 30000.0}, {"valve.springPreload", 250.0},
                                  {"valve.valveMass", 0.10}, {"valve.inDurSeat", 270.0}, {"valve.inDur1mm", 238.0}});
r.ctl().scopeOn = 1;  r.start(0.3);  const double f = r.tel("valve.floatSpeed") * 30.0 / 3.14159265;
r.torqueAt(k * f, 1.0, 1.0, 0.3);    // k 0.90, then 1.08; the tail: vt.lab.tab[vt.lab.useIn[0]].tailDeg
```

| Run | The Scope read | Beside it |
|---|---|---|
| 1, intake | 0 throughout | `offIn[0]` 1 |
| 1, exhaust | peak 0.9091 at 250, over 0 from 125 to 375 | `offEx[0]` 1: the simulator's area is 0 |
| 2, exhaust | peak 0.9091 at 250, over 0 from 125 to 375; **0 from 560 to 660** | a 6 mm event asked there |
| 3, intake, k 0.90 | peak 0.8333 at 470, over 0 from 318 to 622 | intake tail 0 degrees; float speed 5446 rpm |
| 3, intake, k 1.08 | **the same to the degree** | intake tail 33.0 degrees |

- **What was not measured:** the areas themselves. That they are 0 in run 1 and hold the event in run 2 is read (`lab.fm:297-303`).
- **`floating` was 1 already at k 0.90:** on that build the exhaust floats first, and the flag is either valve's. A case for the intake must not lean on the flag.
- **0.9091 and 0.8333** are 10 mm over B's unused defaults, 11 and 12 mm. If the share's scale is ever changed, ENGINE's rule for it (`EngineWorkspace.cpp:394-404`) must change in the same step.
- **A second event may be taller than the main lobe, or overlap it.** What the Scope should then say is S1's to state: its area is the sum of the two.

### What I would draw

**A strip above the plan, at the same scale.** Each valve stands straight over its own circle, on its seat, and drops by its lift. A pair stands one behind the other, so two valves show as
one. In the plan an open valve's face is filled more strongly.

- **Why above and not beside:** a side view beside the plan needs 90 px or more of width, and IE-C's rects have none to spare beside the words.
- **What it costs is height:** about a third more than the bore's circle. In the 300 x 254 rect it fits as it is. At 180 px high the circle would shrink from 174 px to about 130, and
  10.7 mm of lift would be about 17 px. Enough to see; a grip on a rim gets harder.
- **From the lobes, not the Scope.** VALVES' curves come from the lobes, so the strip, the curve and the bench's disc could not disagree. It would hold a resting cylinder shut (`valve.active`),
  scale the intake by the continuous lift's command, and say FLOATING rather than draw a guess.
- **Slowed, or it is a strobe.** At 3000 rpm the crank turns 300 degrees between two frames at 60 a second. ENGINE's SLOW is the answer there; VALVES has none. The strip
  would need one, or show the lift at a mark the person drags along the curve.

### What is missing

| Missing | Needed for | Who |
|---|---|---|
| A slowed crank angle that VALVES can use | Any moving picture there | The interface; ENGINE has its own |
| The exhaust's resting check in `liftEx`, and the second event | ENGINE's section being right | The simulator's owner; two small changes, in a window |
| The late landing as a lift | Drawing float instead of saying it | The simulator's owner. Only its area is kept today, so this is new physics to state |
| Other cylinders | Any but cylinder 1 | Nothing in the simulator: the lobes shifted by `engine.firingAngle`, shut by `valve.active` |
| The valve's cant, the seat's width and angle, the stem | A true section, and valve to piston | No field exists. Upright plain shapes, and the drawing says so |

ENGINE's section also draws its valves at nominal sizes, 0.40 and 0.34 of the bore (`EngineWorkspace.cpp:910-911`), whatever the build states. Beside a head drawn to scale, that will be seen. `headOf` already gives the sizes.

### The lead's rulings (22 Dec, 14:40)

1. The Scope's three misreadings go to S1, for the next simulator window if ready and read in time.
2. ENGINE's section takes the build's own diameters: IE-3 writes it on its pilot, and names ENGINE's goldens that move first.
3. The strip, and a slowed angle for VALVES, wait for the owner's answer on the later phases.

### My recommendation

1. **First mend what is there:** the resting exhaust and the second event in the Scope, and ENGINE's section at the build's own diameters. Small, and right whether or not the strip is built.
2. **Then the strip,** if the owner takes the later phases, with a slowed angle, in VALVES.
3. **Not a second side view in ENGINE.** It has one.

## First report (22 Dec, 11:11 UTC): documents only, no code written

**In short**
- The simulator has a count and two diameters for the whole engine. It has no place for a valve, so any drawing needs a layout rule.
- One rule draws two to five valves: a ring against the bore's wall, with the widest equal gap. For two, three and four
  valves it accepts the same sizes as N1's packing. For five, N1's limit is stricter than the geometry.
- **Stop:** the bore. **Amber:** the ring has no room to keep the valves apart. All 84 shipped builds that state a valve fit.
- Three things to decide are at the end.

### What the fields say (read)

| Field | Range | What the simulator does with it |
|---|---|---|
| `valve.valves` | 2 to 5 | Splits into intake + exhaust: 1+1, 2+1, 2+2, 3+2 (`sim/valvetrain/area.fm:77-98`) |
| `valve.dIn`, `valve.dEx` | 0 to 80 mm, 0 to 70 mm | The flow area (`areaOf`), and the valve's mass for its float speed (`lab.fm:398-399`) |
| the same at 0 | | Chosen from the bore: intake 0.48, 0.37, 0.39, 0.32 of it for two to five valves; exhaust 0.39, 0.44, 0.33, 0.33 |
| the same over the bore | | **Used at the bore** (`fminf(dInSpec, bore)` in `Head::setup`); the field keeps what was stated; `tel.valve.heldAtBore` is 1 for the intake, 2 for the exhaust |
| `valve.portIn`, `valve.portEx` | 0.5 to 2 | A flow quality. It has no size to draw |

- **One head for the engine.** Every cylinder has the same valves, and cam stages A and B share them. All intakes are one size, all exhausts one size.
- **The bore cap is per valve.** Two intakes may each be as wide as the bore.
- **No field or line of `sim/valvetrain/` says where a valve sits, how it is canted, how wide its seat is, or where the plug is.**
- **The sizes are not used at all** with `valve.model` 0 (the cam dial), on a rotary, or on a two-stroke. The drawing must say so there.

### The layout rule (judgement; the geometry is exact)

Seen from below, intakes on the left and exhausts on the right, as the cam editor has them. The valves stand in a ring in
the order intakes, then exhausts. The gap between neighbours and to the wall is one number, as wide as it can be.

| Valves | What it gives |
|---|---|
| 2 | Side by side on a diameter |
| 3 | Two intakes as a pair, the exhaust opposite |
| 4 | Two pairs facing: a pent roof |
| 5 | Three intakes round the wall, two exhausts |

- **Too big to fit:** the valves take the places of the largest pair of the same ratio that fits, then stand against the wall at their full size,
  so they overlap. They are never drawn past the bore. (Changed at 11:13 UTC. My first way shared the overlap among the neighbours; there a
  paired valve wider than about half the bore could move its rim backwards as it grew.)
- **The plug is not drawn.** The simulator has none. The ring leaves the middle open with four or five valves, but a plug
  there would be a size nobody stated.

### Is it N1's packing? (measured)

`n1-packing.patch` (sha256 14cdafcf…, not landed, not ruled) was read for its geometry. I compared "fits" by both rules on 200,000
random pairs of diameters for each count, in a scratch script, not kept:

| Valves | Disagreements | Equal valves fit up to |
|---|---|---|
| 2 | 0 | 0.500 of the bore |
| 3 | 0 | 0.464 |
| 4 | 0 | 0.414 |
| 5 | 12,179, all of them pairs the ring fits and N1's limit refuses | 0.370 |

N1 holds each of five valves to 0.370 of the bore, a limit for equal valves, and says so. With exhausts of 0.32 the ring takes intakes of 0.400.
**If the packing is ever ruled in, the five-valve limit and the drawing should be made one**, or the simulator would hold a head that is drawn with room.

### Real heads (measured)

The same script read every build under `content/builds` that states a valve: 84, of which 69 have four valves and 15 have two. The bore is
worked out from each file as the simulator does; none was run.

| | Fit | The equal gap: least, median, most |
|---|---|---|
| Four valves | 69 of 69 | 1.8, 3.7, 8.8 mm |
| Two valves | 15 of 15 | 2.0, 3.0, 4.7 mm |

The widest are 0.534 of the bore (two valves) and 0.420 (four), the same as the bore cap's own scan. The simulator's own sizes
fit at every count, with a gap of 0.034 to 0.047 of the bore. So nothing shipped would open amber.

### Stop and amber

| | When | What the hand meets | Words |
|---|---|---|---|
| **Stop** | A valve reaches the bore | The handle stops | "A valve is used at the bore, 86.0 mm, at most" |
| **Stop** | The field's range: 80 mm intake, 70 mm exhaust | The handle stops; on a larger bore it comes first | The range |
| **Amber** | The ring cannot keep the valves apart | Nothing: the hand goes on, and the simulator runs what is stated | "Valves touch" |

- **"Valves that touch" means:** in this order, flat in the bore's plane, no placing keeps them apart. It does not mean that a
  given pair touches, because no place is known.
- **Why it is only a doubt:** canted valves have more room than the flat view gives them, so some real heads may be amber.
- **No amber for a thin gap.** A real head needs metal between its seats, but I have no figure for how much, and shipped builds go down to 1.8 mm.
- **A file may still state a valve over the bore.** It is drawn at the bore, with the stated size beside it.

### For the handle, later

- The valve's centre moves as it grows: 0.67 mm for each mm of diameter on the 2.0 turbo four's four valves, 0.17 mm on the 7.0 V8's two
  (measured in the script). The rim is therefore not worth a fixed amount a pixel. The handle uses `HandleDef::read` with
  `diameterAt`, below.
- The other valves shift a little as one grows. That is the rule keeping the gaps equal; it will be seen.
- Dragged to 0, a diameter would jump to the simulator's own size. The handle needs a lowest stop above 0.

### How a view calls it (agreed with IE-C by message, 22 Dec, 11:12 UTC; built as above)

```cpp
HeadSizes headOf(const FieldDoc& doc);                    // count, bore, sizes in use and as stated, derived or held; or the words for why there is no head
HeadPlan planOf(const HeadSizes& s);                      // each valve's centre and radius (m, from the bore's centre), and `touching`
HeadPlaces placesOf(const HeadSizes& s, Rect at);         // px a metre; for each kind the ONE valve that carries the grip: centre, rim point, the number's place
void drawHead(Canvas& c, Rect at, const HeadSizes& s, const Units& u, const Palette& p, const HeadSizes* before = nullptr);   // before: a thin ghost
```

- `drawHead` uses `placesOf`, so the grip and the drawing cannot disagree. The scale comes from the bore alone, so dragging a valve keeps it.
- The handles are IE-C's. This drawing has no grip, no number at the grip and no focus mark.
- It is designed for 300 x 180 px at the least: about 170 px of circle, the words beside it.
- **The rim follows the hand exactly** (IE-C's choice, 11:12): `double diameterAt(const HeadSizes& taken, Rect at, bool intake, Point grip)` solves for the
  diameter whose rim is at the grip, the other valve's size held, kept in the field's range and never NaN. Its test: `placesOf`'s rim at a diameter, put back
  through it, gives that diameter, for two to five valves.
- **The rim that carries the grip** is the side facing the other kind: right for the intake, left for the exhaust. The drag is read across only.
  Measured in the script (each count, both valves, 10 to 100 % of the bore against 18 sizes of the other): the rim always moves the way the valve grows,
  0.32 to 1.76 mm a mm. The paired valves' rims also drift up or down by at most 0.50 mm a mm.
- Where it goes on the stage is IE-C's plan, which it has not yet shown the lead. It would be a patch of its own after the cam lobes.

### Found on the way (read, not run; IE-C's file)

- `ui/views/valves/ValvesModel.cpp:207-208`, `benchOf`, does not apply the bore cap. The flow bench's "D/4" mark uses those diameters even when the
  curves are the simulator's (`ValvesWorkspace.cpp:1046-1047`), so a valve stated over the bore gets its mark in the wrong place. No shipped build does.
- `benchFlow` (`ValvesModel.cpp:186`) lacks the low-lift limit `areaOf` has. It shows only while the simulator's own bench is absent.

### To decide (ruled at 11:15: yes, no, and the word given)

1. **The layout rule above.** I would take it: one rule for every count, and it agrees with N1's.
2. **Whether to show the gap as a number** ("2.2 mm apart at best"). I would not: a person could take it for the engine's own. The sketch shows it for you to judge.
3. **The word for the drawing's code.** Nothing is written until you give it.

**Not done:** no code, no test, no lint run. The container's first build was at step 103 of 1,111 at 11:10.
