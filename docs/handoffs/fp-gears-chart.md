# CAR's GEARING chart against the gears the simulator plays (FP, 24 Dec)

**The chart is wrong on 179 of the 216 shipped whole builds. On 177 of them every gear is one and the same line. The mend is filed: section 2.**

MEASURED, Linux, 20:08 UTC, on the round after (ab525c5) with a scratch hook. Each file was opened
in the frame, its predicted curve waited for, and CAR's own functions asked for each gear's speed at the limiter and the top speed. The same Spec was given
to an instance in DRIVE and the gears read from its state after 4 blocks and again after 534: no build's gears moved between the two.

**The count.** 308 files; two are data (`archetypes/data`), 90 are parts or tunes, 216 are whole builds. My "218" of this afternoon counted the two
data files as builds.

| | builds | the chart |
|---|---|---|
| "Gear it for the engine" off, not CVT nor eighteen-speed, and all six motorcycles of the vehicle model | 37 | right: every gear's speed within 0.1 % |
| "Gear it for the engine" on (the default) | 173 | WRONG on all: the simulator chooses the ratios, the file says none, and the chart draws the field's default of 1 for each gear: six lines on one another |
| eighteen-speed, off | 5 | four show six gears on one line, the simulator plays eighteen; `tractor-15-inline-six` is right to about 1 % (its file has the eighteen) |
| CVT, off (`economy-four-15`) | 1 | one gear at ratio 1; the simulator's belt goes from 2.5 to 0.45 |

**The same fault by another count.** VER-E, from its own side: 208 of the 304 FILES that show two or more gears give every gear one road speed (parts and tunes
opened alone among them). 179 of 216 whole builds and 208 of 304 files are two populations of one fault, not two findings.

**What a person has been reading.** On `v8`: "221 km/h in 1, at the limiter", all six gears at 225 km/h at the limiter. The simulator plays 96, 139, 187, 236,
288 and 351; with those the chart's own reckoning says 321 in 6.

**The top speed** (the chart's own reckoning, once with its gears and once with the played ones; 165 of the 179 have both):

- Never too high (none by more than 1 %). Too low by more than 5 % on 153, by more than 10 % on 148, by more than 25 % on 61, by more than 50 % on 9. Median 23 % low, the worst 75 %
  (`combo/large-diesel`: 77 km/h, 300 with the played gears).
- It names the wrong gear on 164 of the 165: first, always.
- 8 of the other 14 show no top speed where the played gears give one; 6 have none either way.

**The heavy trucks:**

| build | chart | with the played gears | the limiter's speeds, chart | played, first to last |
|---|---|---|---|---|
| `diesel-v8-truck` | 91 km/h in 1 | 125 in 18 | 107, six times | 7 to 147 |
| `truck-15l-six`, `-bobtail` | 106 in 1 | 145 in 18 | 111, six times | 8 to 153 |
| `diesel-mechanical-classic` | 104 in 1 | 143 in 18 | 120, six times | 8 to 165 |
| `archetypes/tractor-15-inline-six` | 127 in 18 | 127 in 18 | 8 to 149 | 8 to 149 |
| `diesel-marine-v12` (the reference's truck) | 62 in 1 | 133 in 18 | 65, six times | 7 to 140 |
| `archetypes/economy-four-15` (CVT) | 67 in 1 | 149 at its highest ratio | 70 | 67 to 417 |

**What these figures do not say.** The "played" top speed keeps the chart's drag, mass and rolling: it is the error of the gears, not a speed driven.
159 of the 179 play the reference's car (`car.model` 0), which READ has its own tyre radius (0.33 m; 0.31 a bike; 0.52 a truck), drag area and rolling in the code.
Its radius differs from the file's on 37 builds and is counted in the speeds above; its drag is not. The gears were read from the
state; that the wheels turn at them on the road was not driven here.

## 2. The mend: `fp-gears-chart.patch`

sha256 5b0226e4984992321744590884a30ccd2176e830ef9cc1e28393463a6b0e7d9c, after `fp-text-past-v2` in the round after (base `fp-round2` ab525c5). No line of `sim/`, none of `host/`, none of FunkGui.

`FrameServices::playedCar` gives a `PlayedCar` (`ui/app/PlayedCar.h`): the overall ratios, the tyre's radius, the drag, the rolling, the efficiency. `ServiceCar`
(`ui/app/host/PlayedCar.cpp`) asks the simulator: a spare instance given the Spec, DRIVE, the starter on, 8 blocks of 64, its state read; 5 to 8 ms, once a build's
hash. The engine that plays is not touched. The reference's ratios are read too: each gear is put in the spare instance and the ratio it then plays taken. D: the seam is
sound, the gears after the first step are the lasting ones until a field that moves them changes. The chart, its shift points, the driveline's count of gears and
the top speed take all from it. Before there is a program: no gears, and a line that says so.

Copied from the simulator's code, not read from its state, three numbers: the reference's half density 0.6, the growth of a tyre's rolling with the speed 0.00005102,
and the belt's target of 0.9 of the redline with the pedal down. The road case holds the last two.

**After (v8):** 96, 139, 187, 236, 288, 351 km/h; "TOP SPEED 320 km/h IN 6".

**On the road** (`build.gearsnightly.road`: driven flat out from rest to a held speed; the bound, 5 %, set before the first run):

| build | the chart | driven | |
|---|---|---|---|
| `truck-15l-six` | 152.6 | 157.1 | -2.9 % |
| `economy-four-15` (CVT) | 203.5 | 196.9 | +3.4 % |
| `flat-plane-v8-45` | 339.1 | 328.7 | +3.2 % |
| `big-block-74-pushrod-v8` (automatic) | 195.3 | 191.7 | +1.8 % |
| `bike-naked-twin` | 182.7 | 175.5 | +4.1 % |
| `v8` (the reference's car) | 320.5 | 275.4 | +16.4 %, NOT JUDGED: waits for D's mend, below |

The first run had the truck at -7.5 % and the CVT at +4.9 %. Both were the reckoning's: the predicted curve stops some 5 % short of a governed diesel's limiter and the
chart called its end "the limiter" (now its last power is held to the limiter); and a belt does not play its best ratio but the one that holds 0.9 of the redline.

**The fault the road case found, in `sim/`: the reference's car's speed sticks.** `car.fm` holds it in a float and adds force / mass x dt every sample; at 73 m/s that is
under half a float's step. MEASURED on `v8`, the speed put in, 4 s flat out in sixth: at 250 km/h +1,031 N left over and it moved 0.000 m/s; at 300, -392 N, 0.000; at 325,
-1,116 N, 0.000; at 235 half of what it should. Until D's mend a build on the reference's car does not reach the chart's top speed on the road. The manual's CAR
page says so.

**The breaks, each made and seen red:** the chart from the document (109 checks); the answer kept over an edit; the reference's tyre another's; the belt as gears; a
gear short; the unknown car drawn; the live gear left out of a shortened list; "3ND"; the count under GEARBOX lost; WHEELBASE between its axles in the small window
(15.6 px past the card at 640); on the road the efficiency left out (CVT +7.2, bike +6.3 %), the rolling (+5.6 to +6.4 %), the drag a fifth less (+11.0 to +11.8 %). The truck
and the automatic hold their limiter, so none of those three moves them.

VER-E's lows on `fp-text-past`: (5) `build.gears.list`, whole, every second and every third, in seven gears; (6) the search ends at n; (7) `car.window.past`, CAR alone at 640 to
1000 wide. The text cases now draw CAR with the played gears, as the application does.

**Run (Linux):** the cases above and `ui.car.*` green, lint clean. (The `ui.` entries once before the last change: 494 of 495, the red one `ui.car.stage`: my loop had met the demo's curve at other points; the loop was put back to the curve's own, the golden untouched, and it is green.) On ab525c5 with this over it, 21:33 UTC: the default tier passed 1104, failed 0, skipped 0 of 1104; `asan` passed 495, failed 0, skipped 0 of 495. Not nightly whole, tsan, macOS, Windows.

**The bike's 4.1 %, understood** (the lead's condition for a gate). `fp-gears-road.patch`, sha256 554dac96a8c75cb312d0aa38411b6bfdc4b893b5438219959163978535681610, tests only, right after this one. My case stopped as soon as the speed held, with the engine's pipes
still warming; the chart's curve is of a warm engine. The heat is now settled once the speed first holds and the car driven on. Driven then: truck 157.1 (-2.9 %), CVT 197.1 (+3.3), flat-plane 329.7 (+2.8), automatic 191.7 (+1.9), bike 176.4 (+3.5).
What is left, MEASURED at the end of longer drives without that settling: the engine in the car makes 5 to 6 % less than the predicted curve says there (the bike 42.2 kW for 44.9 after 8 minutes, the CVT 85.1 for 89.6 and the flat-plane 333 for 355 after 5),
which is 2 % of speed; the rest is the tyres' slip and the CVT's converter. Why the engine makes less in the car than on the curve I have not looked into.
**The spread:** six runs of the case as first filed, three side by side under load: the same speeds to 0.1 km/h each time. The nearest to the bound is now the bike, 1.5 of the 5 %. Not measured on another machine or compiler, so the case judges on Linux and reports elsewhere (the lead, 22:02).

## 2b. The ask off the frame's thread: `fp-gears-async-v2.patch`

sha256 d375a58a864ea4ca924d0ae7795fdfc023a774a078dba659b3f87544289f6ce4, over `fp-gears-road` 554dac96, in place of 75aab08d (VER-E: NO-GO, one MEDIUM: a picture with no window did not wait). Plain, with the five before it, over C's keys 00839d19; lint clean on that stack.

- **The ask is on a thread of its own.** MEASURED, Linux, headless: a frame (tick and draw, 1440 x 900) while the mass is dragged with CAR open, 400 frames, three runs; medians, and the worst of all three:

| build | no simulator asked | the ask on its own thread | the ask waited for (as the chart was filed) |
|---|---|---|---|
| `v8` | 1.4 to 1.5 ms, 2.3 | 1.4, 2.1 | 6.1 to 6.6, 7.5 |
| `flat-plane-v8-45` | 1.5 to 1.6, 2.7 | 1.4 to 1.5, 2.4 | 6.7 to 7.0, 8.1 |
| `diesel-marine-v12` | 1.5 to 1.6, 2.4 | 1.4 to 1.5, 2.6 | 13.2 to 13.6, 19.5 |
| `v12-65` | 1.5 to 1.6, 2.7 | 1.4 to 1.5, 2.5 | 7.5, 9.0 |

  Mine is WITHOUT the predictor. VER-E's with it, at 60 Hz: 1.8 to 2.6 ms, 5.6 and 6.3 on two builds, the worst 9.7: that share is the predictor's workers', not the chart's. Neither is a real window, a GPU, a Mac or Windows.
- **Between the ask and the answer** the chart shows the car before the edit: one frame at 60 Hz, two on the marine V12 (VER-E), 17 to 33 ms. Not said on the page (the lead: within a frame or two). `build.gears.redrawn` holds that the answer itself draws the page again.
- **A picture waits.** `tee-headless`, and a window asked for `--shot`, `--screenshot`, `--detached-shot` or `--resize-sweep`, have the answer to the build as it is. `shell.headless.car` runs the real `tee-headless` three times and compares the charts: as shipped, final drive 5.5 from the launch, and set to 5.5 by a script at the moment of the shot. NOT covered: a picture taken by a script's `shot` line in a WINDOW is up to two frames behind an edit.
- **Two programs** (a change of QUALITY): an answer of the one before is never drawn; and the service lets go of a program when the player does, CAR shown or not (`build.gears.program`).
- **The thread's end:** `ServiceCar`'s destructor joins it after one ask at most (15 ms); it is a member of what the frame's owner keeps, gone before `main` returns, and holds a program only while it asks. READ, and run: below.
- **`tsan`** (Linux, on the round after with C's 00839d19): `build.gears.late`, `.redrawn`, `.program`, `.labels`, `.list`, and a stress of mine (not filed): a drag with CAR open, the predictor running and an engine playing on another thread, the page left and come back to, the frame and service destroyed with an ask in flight, twelve times; then 100 services destroyed at odd moments: 592 assertions, NO REPORT. With the lock taken out of `of()`: reported.
- **The labels:** TOP SPEED goes under its line where the limiter's words are in its way, and drops "(LIMITER)" where there is no room (`build.gears.labels`: ten builds, sixteen widths, a curve the limiter holds). A curve that runs past the limiter is read at the limiter. The reference's drag and rolling are held by `build.gears.kinds` against its code's numbers and its state.
- **The breaks, each red:** `of()` waiting; the drag's last build never asked; the late answer not drawing the page (green at first: an edit that moves no gear is now asked too); the program before drawn; the program held; no wait at a picture (the chart's ink 0); the drag from the file; the rolling a compound's; the label over the limiter's; the last point under the limiter; no short label.
- **The eight pictures before the owner** were made at 21:41 and 21:42 UTC, before any of this: their gears were waited for, and they stand.

**The engine in the car against the predicted curve: closed by P.** On the brake at the car's own coolant (420 K), oil and charge temperatures the flat-plane makes 335.9 kW, the car 332.2, the warm hold 352.0: the car's heat, not the chart.

## 3. What the page still shows and the car does not play

MEASURED: on `v8`, its engine and car driven for 5 s from rest with each `car.` field moved alone, the sound compared bit for bit: only `mass`, `kind` and `model` move anything. Every other field of
CAR's page (drive, wheelbase, drag area, tyres, brakes, differentials, gearbox, gears, ratios, final drive, ...) does nothing on the reference's car, and the
page offers each as if it did: 159 of the 216 builds. The side view, the grip curve and the driveline are drawn from them too.

**Proposed, as VALVES and TUNE do already** (`sectionOmits` and `omitReason`, the lead's rule of 26 Nov, "no row a person could touch to no effect"), a patch of its own:

1. The rows a build does not read are left out, and the search answers for each: "Not read by the reference's car. Set Vehicle model to Vehicle."
2. The page's first line, once: "The reference's car has its own gears, tyres and drag."
3. On the vehicle model the same by its box: with "Gear it for the engine" on, the ratios and the final drive are left out ("chosen for the engine: switch that off to set
   them"); on an eighteen-speed the gears and ratios ("this box has its own"); the converter's rows only with an automatic, the belt's only with a CVT.
4. The side view and the grip curve on the reference's car: its own tyre and drag, and its words say "THE REFERENCE'S CAR"; no compound's curve where no compound is played.

## 31 Dec: the reference's car is judged on the road (`patches/fp-gears-road-v8.patch`, 58d1d0a8, tests only)

The reference's car's speed is a double since the tables' window. `build.gearsnightly.road` judged five builds and drove `v8` unjudged; now six are judged. MEASURED, Linux, chart against road: truck-15l-six -2.8 %, economy-four-15 +2.3, flat-plane-v8-45 +1.6, big-block-74 +1.9, bike-naked-twin +3.6, **v8 320.5 km/h against 319.0, +0.5**. The bound is 5.
