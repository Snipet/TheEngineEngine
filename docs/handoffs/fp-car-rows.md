# CAR's page without the rows that do nothing, and one press that gives the same car (FP, 30 Dec)

**THE OWNER ACCEPTED IT, 31 Dec, in FP's session, word for word: "Accept the CAR page"**, in answer to "Should the CAR page go in as the nine pictures show it?". It lands on the lead's word, after D's `d-clutch-closing`; then `fp-page-top` and `fp-car-clutch`.

**`fp-car-rows-v5.patch`, sha256 b2488aa1918401ba25a4f628d2d4e06e792bbbeb6d465b2fed1853f392128c14, over `fp-gears-async-v2`. HELD: it lands only after the owner has seen it.** The round after's order, all plain on the round's head: `c-economy-keys-classes-v2` 37a1ee07 (C's two), then my five, then this.
In place of v4 (6ece9f40; VER-E: nothing in it to change). v4 was in place of v3
(6468b3e0): one more row that did nothing, found by myself: **Shift time** with a Manual, a Sequential or the Eighteen-speed (READ, `gearbox.fm:131`: its only readers are the Dual clutch's, the Automatic's and the CVT's; SHOWN: moved, the drive the same bit for bit). v3 was in place of v2 (d90f0db5): VER-E's five points as the lead ruled them on 30 Dec. No line of `sim/`, `host/` or FunkGui.

## What v5 changed

By the lead's rulings of 30 Dec, 12:28 to 12:31, on what VER-E found:

- **Where the press would give another vehicle there is no button:** a motorcycle, or a gearbox of the build's own with another number of gears. A sentence stands in its place. Nothing is left to press or to remember.
- **The search names the button only where the page has it** (CAR's whole page, a part's, and DRIVE's road).
- **A truck's one difference is said,** in the hover and under the button: "A truck shifts quicker with it: some 6 % sooner to 100 km/h, at most 15 %."
- "Nothing yet: the engine is still being made ready." goes when the build it was said of changes.
- An action's help may be 480 characters (400): a truck's hover is seven lines, all in sight at 1100 x 700.
- Its nine breaks are red. One was green at first: no case looked at a part's page or DRIVE's; now one does.
- **Five holes VER-E found in the daily cases are closed,** each of its breaks now red: the press not writing the brakes, the wheels' inertia or the efficiency; writing the gears into a gearbox of the build's own; the service calling a late answer current; the hover left
  out of the page's key; the reference's grip curve drawn by another law. The last by a new case, `build.car.tyre`: the push the simulated tyres give, from how fast the car gathers speed, is the curve's within 3 % of its peak at 42 moments of two cars.

**VER-E on v5: GO, no fault** (30 Dec); before the owner since 15:06 UTC. Two LOWs, both mended on 31 Dec by `fp-page-top` and `fp-car-clutch`: (7) at 1100 px, after the press and an undo, the button comes back just above what is in sight; (8) two comments: "the kit draws none that
cannot be pressed" (it does: `Button::setEnabled`), and `Outline.h:55` says 240 characters where the bound is 480.

## A card for the kit: a dimmed button on a page (after this patch, a patch of its own; the lead, 12:31)

`Button::setEnabled` exists (`ui/kit/widgets/Basic.h:30-33`: dim, no press, hold or key), but a page's button is an outline `action`, which carries `lit` alone (`Outline.h:30`, `:55`). Wanted: `enabled` on the outline's action and the `.gui` one. Its cases: dimmed it draws dim,
takes no press, hold or key, **and still shows its hover** (nobody has looked whether a disabled button does). First user: this button beside its sentence; then the rows that wait on a switch, but a plain ROW has no dimmed state at all: more than this card.

## What v3 changed

1. **The press, kind by kind** (the bound, a tenth of the time to 100 km/h, set before): offered for a **car** and a **truck**; **not offered for a motorcycle**, nor for a build whose own gearbox has another number of gears than the car plays
   (or is a CVT). The hover says why, the page says it too when pressed, and nothing is written. Figures below.
2. **The model set back by its row:** the hover says "Sets the model alone: the build's own settings are kept."
3. **The search names the button** for a row the reference's car does not read; for a motorcycle, which has no press, it names the Vehicle model row.
4. **More rows that did nothing are gone** from the vehicle model's page: ratios past the last gear; the centre and front differentials of a rear-driven car, the centre and rear ones and the live axle of a front-driven one. The search says what brings each back.
5. **A value held at its field's limit is said** in the hover ("Reverse 20 (3.3), its limit"). Only trucks geared for a fast engine have one: 9 of the 159 made trucks.

## What it does

- **The reference's car** (159 of the 216 shipped whole builds): the page has its kind, mass, model and a truck's air system, the only rows that do anything. The search answers for each of the others: "Not read by the reference's car. USE THE VEHICLE MODEL, at the
  head of CAR's page, gives the same car with it." The same for DRIVE's road.
- **The head**, in plain words: "The reference's car: it has its own gears, tyres, brakes and drag. Only its mass is set.", and **USE THE VEHICLE MODEL**.
- **The press gives THE SAME CAR, WITH ITS CONTROLS** (the lead, 24 Dec): asked of the simulator, it writes in what the reference's car plays: all wheels driven and the three differentials locked (its tyres push as one), the tyres (Semi-slick; a truck's
  Truck), their radius and inertia, the drag (the same force in the build's own air), the brakes, the efficiency, its gears, reverse and final drive (a truck's eighteen). One step of undo. Before the simulator has answered for the build as it is, it
  writes nothing and says so.
- **What is the build's own is kept:** a value that is not the Spec's default; and a gearbox with one such value is kept whole. (A saved file names every field, so naming tells nothing. A default typed in counts as untouched: the lead, 24 Dec.)
- **The hover** names every field, the value it gets and the one it has. That took 400 characters for an action's help, for 240 (`kMaxGuiHelp`, our kit's own bound).
- **The vehicle model's page** leaves out what its box does not read: the ratios, reverse and final drive while "Gear it for the engine" chooses them; the eighteen-speed's gears; a CVT's; the converter's and the belt's rows without them; a bike's rows
  on a car and a car's on a bike (this pair is mine, by the same rule).
- **The drawings** on the reference's car are of that car. DRAG is in the car's own air.

## The press, on all 159 (`fp-car-rows-159.md`)

MEASURED, Linux; the bound, a tenth, set before:

| | after the press, against before |
|---|---|
| 0 to 100 km/h (147 get there) | **144 within a tenth, 142 within 5 %**; the median 1.005 times |
| the top speed (155 that start; the chart's reckoning, one curve for both) | **155 within a tenth**; the median 0.996, 0.951 to 1.070 |
| stalls, refused gears | none |

The three over, each with its reason:

- `combo/turbo-v8-dual`, 2.86 to 3.65 s, and `engines/ref-16-rotary-2`, 3.99 to 4.48: SHOWN: all four tyres turn at a slip of up to 1.0. A real tyre lets go past its peak; the reference's never does. (The first keeps its file's own Sport tyres.)
- `combo/pack/v8-custom`, 4.43 to 5.12: no slip (0.03). READ (`engine.fm:1981`): the vehicle model turns a custom engine's own crank, the reference's car the flywheel dial's; `combo/v8`, the same car without the custom engine, is at 1.03.

**What I had wrong before:** the six strong engines were not on cold tyres. SHOWN: held at 365 K they won back less than half of the gap (`w16` 0.12 of 0.42 s). One wheel spun alone on open differentials; locked, `w16` takes 3.33 s for 3.33. And `v10`'s "17 s for 25" was my
driver, shifting too late on both cars: 12.33 s for 12.45.

**The price:** the press writes gears, so "Gear it for the engine" is off after it: an engine changed later keeps those gears, where the reference's car would have geared itself anew. Switching it on again gives that back (its ratios some 1 to 6 % from the reference's).
The four locked wheels are right for this car; for a real one a person would unlock them.

## The press by kind

MEASURED, Linux, seconds from rest to 100 km/h, before and after the press:

| build | as a car | as a truck | as a motorcycle (tried, not offered) |
|---|---|---|---|
| `v8` | 9.35, 9.38 | 20.78, 19.82 | 9.35, **16.31** |
| `default` | 4.09, 4.11 | 17.02, 15.88 | 4.09, **9.37** |
| `engines/vtwin-90` | 5.59, 5.71 | 20.37, 19.41 | 5.59, **8.39** |
| `engines/w16` | 3.31, 3.30 | 16.59, 15.45 | 3.31, **9.49** |
| `diesel-marine-v12` | 41.23, 39.00 | 36.60, 34.77 | within a tenth |
| `large-diesel` | 9.06, 8.40 | 19.27, **17.22** | 9.06, **18.66** |
| `combo/turbo-six` | 4.09, 4.04 | not offered (its own 6 gears against 18; tried, 16.99, **3.97**) | 4.09, **9.85** |
| `engines/bike-i4-600` | 17.47, 17.82 | never: 80, 81 km/h at most | 17.47, 16.78 |
| `engines/bike-single` | 55.00, 56.26 | never: 51, 54 | within a tenth |
| `engines/bike-v4-screamer` | 11.09, 11.24 | never: 91, 92 | within a tenth |

- The motorcycle was tried with every field the motorcycle reads. The reference pushes with its whole weight; a motorcycle has one driven wheel and lifts its front. Only weak engines come out the same.
- **"The reference's `large-diesel` truck does not move off" was my test's driver, not the truck.** It cranked for 8.00 s; that engine, as a truck, starts at 8.24 s, its plugs still heating. Cranked until it runs it reaches 100 km/h in 19.27 s, by the paddles
  or by the lever with the clutch floored first (19.38). The driver now waits 20 s.
- **Every shipped build of the reference's car made a truck** (MEASURED, 60 s each, the 159 of the table): 124 reach 100 km/h before and after: **122 within a tenth**, the median 0.942 times. Two over it, both quicker: `combo/large-diesel` 17.87 to 15.96 s, `large-diesel`
  19.27 to 17.22. 28 reach it neither before nor after, three only after, four are not offered. In the rest of the folder (files that are parts of builds) two more: `rotary-twin-13` 0.853, `tractor-15-inline-six` 0.882. *(On 30 Dec this line said 170 files, 132 and 128: I had read the
  run before it ended. The files over the bound and the median were right.)*
- Why quicker, as a JUDGEMENT: the reference's truck takes 0.53 s over each paddle shift (READ, `car.fm`: two and a half times the car's), the vehicle model's Manual 0.21 s whatever it drives (READ, `gearbox.fm`), and a truck makes some fifteen. No field sets it.
- Of the 159 made trucks, 4 have a gearbox of their own and are not offered the press.

## Again on the tables' window (31 Dec; `1d41b0ad` and the round over it)

MEASURED, Linux, the same 159 (158: `cams/compression-brake` has left the folder), by the case's own driver:

| | as a car | as a truck |
|---|---|---|
| reach 100 km/h before and after | 146 | 126 |
| within a tenth | **141** (136 within 5 %) | **123** |
| the median | 1.004 | 0.940 |
| over it, slower | `turbo-v8-dual` 2.86 to 3.68 s, `v8-custom` 4.42 to 5.12, `v16-45` 3.31 to 3.65 (1.103) | none |
| over it, quicker | **`engines/rotary-4` 5.87 to 3.65, `engines/rotary-3` 5.79 to 3.64** | `bike-v4-bigbang` 57.42 to 49.70, `large-diesel` 18.95 to 16.82, `combo/large-diesel` 17.86 to 15.96 |

- **The two rotaries are new, and the reason is SHOWN: the reference's car's clutch slips on them.** `rotary-4` holds 6,300 to 6,650 rpm through the whole pull while the car gathers speed at one rate in every gear. Its clutch passes 1.35 times an estimate of the torque made for a four-stroke
  (`car.fm:201`). The vehicle model's had the same fault, and the two times agreed (5.55, 5.35); D's `d-clutch-hold` mended the vehicle model's, landed in this window. Among the files of parts it is worst: `rotary-twin-na-side-port` 18.49 to 6.11 s.
- So on a rotary the press gives a car whose clutch holds: quicker, and right. The page says so: `fp-car-clutch`, below.
- **On that window `build.carnightly.press` was red on `engines/w16`:** 3.31 s, pressed 3.64, 1.102 for a bound of 1.1: the pull-away's clutch had been sized down with `d-clutch-hold`. D's `d-clutch-closing` brings it back: 3.31 and 3.31.
- "At most 15 %" for a truck stands on shipped builds (the most: 13).

## On D's `d-clutch-closing` (4f703d30, `sim` 45684c2d), and the two small patches after v5 (31 Dec)

MEASURED, Linux, the 158 again, 60 s each:

| | as a car | as a truck |
|---|---|---|
| reach 100 km/h before and after | 146 | 126 |
| within a tenth | **142** (138 within 5 %) | **123** |
| the median | 1.005 | 0.941 |
| over it | slower: `turbo-v8-dual` 2.86 to 3.62 s, `v8-custom` 4.42 to 5.11; quicker: **`rotary-4` 5.87 to 3.88, `rotary-3` 5.79 to 3.87: a third** | quicker: `bike-v4-bigbang` 0.866, `large-diesel` 0.888, `combo/large-diesel` 0.894 |

`build.carnightly.press` is green there (`w16` 3.31, 3.31), `build.gearsnightly.road` not run on it.

**1. `patches/fp-page-top.patch`, sha256 14f336441145c48c9a5618c0763556734d68cd998925e782afa6b8aa8fc44f22.** A page's list at its very top, with no hand on it (the pointer elsewhere, nothing focused, nothing searched), stays at its top when lines come in above its rows. Before, the rows stood and what was new went
out of sight. It mends VER-E's (7): after the press and an undo the button came back 83 px up. And the next patch needs it: its line comes with the predicted curve, a moment after the page is shown. IE-1's rule stands: with a hand on a row the row stands. `ui/app/AppFrame.cpp` (keepPage), `FieldInspector`'s `Stand::atTop`.
Case `build.page.stands.top`; five breaks red; the other page cases as they were.

**2. `patches/fp-car-clutch-v3.patch`, sha256 ccb3b2357afd20e3f4aff11681d677debf9138de961519e9c64fef6c4bfcfafd, after it** (in place of 0b652504 and d9159ce7). Under the button and in the hover:
**"The reference's clutch slips on this engine; the vehicle model's takes hold in 1 to 2 s."** By the build's own figures and no list: its predicted torque over the upper half of its speeds, on the average over 1.1 times what the reference's clutch passes (`PlayedCar::clutch`, asked of the simulator).

**Why v3: "holds, so it is quicker" is FALSE on D's `d-clutch-closing-v2`** (32d32ae3, `sim` d8d468db: a shift puts the guard's seconds to nought). MEASURED, Linux, the same five of 220 picked:

| | torque over the clutch | shifted at the redline: 0 to 100, before and after the press | a gear held: slips after each shift, the vehicle model's; the reference's |
|---|---|---|---|
| `engines/rotary-4` | 3.47 | 5.87, 4.68 s (slips 4.62 of 4.74 s) | 0.9 to 1.2 s; from rest never in 25 s |
| `engines/rotary-3` | 2.64 | 5.79, 4.77 | 0.9 to 1.2; 1.4 to over 15 |
| `engines/ref-16-rotary-2` | 1.94 | **4.01, 4.03** | 1.0 to 1.2; 1.3 to over 12 |
| `parts/engines/rotary-twin-na-side-port` | 1.50 | 18.49, 9.46 | 1.4 to 1.7; never |
| `parts/engines/rotary-twin-13` | 1.20 | **7.67, 7.77** | 0.8 to 1.4; 2.6 to over 17 |
| the next, `parts/engines/tractor-15-inline-six` | 1.00 | 3.65, 3.82 | |

So the sentence names no speed, and what it says of the clutch is held nightly: a second gear held, `rotary-4` 1.44 s and pressed 0.97, `ref-16-rotary-2` 1.41 and 1.05.
The W16 on it: 3.31, 3.31. The 158 as cars: 142 of 146 within a tenth, the median 1.005; the two large rotaries a fifth quicker.

**A clutch the build states itself** (`car.clutchTorque`; no shipped build of the reference's car does). VER-E: with 150 N m on `rotary-4` the first form said "quicker" of a car that took 48.39 s for 5.87. The press keeps what is the build's own, so the pressed car has that clutch. Where it slips by the same measure the page
says, in place of the other sentence: **"This build's own clutch slips on this engine, and the vehicle model keeps it."**; where it holds, nothing. MEASURED, 0 to 100 before and after the press:

| build, its own clutch | what the engine asks | said | |
|---|---|---|---|
| `rotary-4`, 150 N m | 2060 | slips | 5.87, 48.39 s |
| `rotary-4`, 1000; 1750 | 2060 | slips | 5.87, 3.72; 5.87, 3.52 |
| `rotary-4`, 2400 | 2060 | nothing | 5.87, 3.63 |
| `default`, 300 | 431 | slips | 4.09, 17.29 |
| `v8`, 300 | 615 | slips | 9.36, not in 60 s |
| `v8`, 560; 700 | 615 | nothing | 9.36, 9.75; 9.36, 9.39 |

It makes no claim of speed, for either may come. And VER-E's two LOWs: the word is of the engine in view (it stood some 0.8 s over another engine loaded; now it is judged on a curve and a car of the build as it is, and meanwhile stands for the same engine alone, so that no line comes and goes as the mass is dragged); and a
point the limiter cut is not counted, by a case.

No figure stands in the sentence: it would be a tenth on one of them and two thirds on another. On a truck with such an engine it stands in place of the truck's sentence (there: 16.17 to 14.84 s, `rotary-4`). Cases: by day in `build.car.press`, nightly by real curves and drives in `build.carnightly.press`; seven breaks red, and six of v2's. On v2 (Linux, 31 Dec): `ui.` and `docs.` by day 504 of 504, the nightly press green, lint clean; the whole tier was run on the first form.
The fullest hover is 470 characters of 480. VER-E's (8), the two comments, are put right here.

**On `d-clutch-closing-v2`, with v5, `fp-page-top` and `fp-car-clutch-v3`** (31 Dec, Linux, ended 10:47 UTC): the tier passed 1142, failed 1, skipped 0 of 1143; `asan` passed 503, failed 0 of 503. The same red: `host.sim.bakes`, five cases at `EngineTest.cpp:1621`, the shipped keys.

**The whole tier and `asan`** of all of it (`1d41b0ad`, IE-C's 31 with `d-clutch-closing`, v5, the two; 31 Dec, Linux): the tier passed 1142, failed 1, skipped 0 of 1143; `asan` passed 503, failed 0 of 503. The red: `host.sim.bakes`, five cases at `EngineTest.cpp:1621`, the shipped V12's keys, which P's keys bake, the round's last, puts right. Not run again.

## The cases

- `build.car.rows`: what each page has and leaves out, the reasons, the head, the press, undo, the hover; a build saved from the short page has every value.
- `build.car.press`: the press on seven builds is the same car, asked of the simulator, with nothing of the build's own written over; none before the answer; a motorcycle, a truck with a six-speed of its own and a CVT refused, with why; the model set
  back; the limit said. Nightly `build.carnightly.press` (109 s): every shipped build, its hover whole as a car and as a truck; eight driven, and four as trucks.
- `build.car.unread` (29 s) and nightly `build.carnightly.unread` (90 s): **197 and 545 rows left out**, moved: the drive the same bit for bit, on a road with snow under the left wheels, with front, rear and all wheels driven, in the last gear.
- **The breaks, each red:** v2's; and v3's fifteen and v4's three (the shift time kept, on the search and on the page, or left out on the Dual clutch; the motorcycle offered; another gear count offered; the eighteen-speed counted by Forward gears; each limit not said; the button not named, or named to a motorcycle; the model alone called more; the
  refusal not on the page; a ratio too many or too few; a driven differential left out; the live axle kept; the page not following the drive, or the gears). Four were green at first: the cases were mended until each was red.

**Whether every row that IS shown does something** (looked at once, not a case): on seven vehicles each shown row was moved alone, 30 to 48 a vehicle. Those that left my drive the same, each READ to its reader:

- The drive does not reach what they set: the upper ratios, the pro tree (the strip), the lock-up, a truck's air, the kind (READ `engine.fm:2548`).
- **They wait on a switch or a value beside them:** Track (read with the live axle alone), Downforce on the front (without downforce, 0 by default), a bike's slipper torque, quickshift cut and wheelie angle (their switches off). Not hidden: not in the ruling, and Track was
  ruled not dead. The lead's to say.
- Clutch torque on the Automatic and the CVT: the same in my drive; not proven unread. D has that field in hand.

**Run (Linux):** the cases above, day and night; lint clean. On v3: `asan` passed 496, failed 0 of 496; the tier passed 1105, failed 1, skipped 0 of 1106: `host.sim.bakes`, `EngineTest.cpp:2447` (a bake that did not go on within 60 s beside the other tests; C's lowered bake, another case than v2's :2811). Not run again. On v4 with C's classes refile (6548f314) over it: **`asan` passed 496, failed 0 of 496; the tier passed 1106, failed 0, skipped 0 of 1106, `host.sim.bakes` (:2447 and all) green.** **On v5, over the round's head with C's refile 3ad1947b: the tier passed 1113, failed 0, skipped 0 of 1113; `asan` passed 499, failed 0 of 499.** C's last form (`c-economy-keys-classes-v2` 37a1ee07) differs from it by two of its test files: with it the four `host` entries are green, `host.sim.bakes` in 87 s.

## The pictures

Made on v5 (30 Dec), nine, 1100 or 1920 wide: `default` at both; its hover; `truck-15l-six`; `default` as a motorcycle; `engines/bike-i4-600` as a truck, its hover with values at their limit, and its gearbox after the press; `archetypes/economy-four-15`, front-driven, its
differentials; `combo/turbo-six` as a truck, whose own gearbox leaves no button.
