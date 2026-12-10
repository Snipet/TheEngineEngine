# From a spec sheet to a build: `apply_spec`, `fit_to_targets`, and each field's source

The owner's desktop report (docs/handoffs/owner-desktop-link-report.md, section 6, P2) asks for "build me car X" in
one step. Two tools would do it: `apply_spec` (a published sheet onto a build) and `fit_to_targets` (the free fields
searched until the predicted curve meets the published peaks). A third asks for a source and a confidence on each
field. Card A builds the tools. This page is the method, measured over the tools as they are (`tee-dyno`, a build
file), by P (the archetypes' author). It covers: part 1, the mapping; part 2, the fit, measured; part 3, a proposal
for each field's source. The prototypes are two scripts, in `docs/handoffs/patches/p-spec-to-build.patch`:
`scripts/apply-spec.py` and `scripts/fit-to-targets.py`. `sim/`, `host/` and `tools/` are untouched, and no call
leaves the machine.

**The thing that already exists.** The archetypes' generator (`content/builds/archetypes/generate.py`, `build()`) is
`apply_spec` for 31 published engines. Each `arch(...)` entry is a sheet: the layout; bore, stroke and rod in mm; the
compression ratio; the valves and their diameters; the cams as a card (seat and 1 mm durations, lift, centreline); the
phasers; the redline and idle in rpm; boost in bar; a car class. Its rules turn that sheet into fields. The tool
should reuse those rules rather than write new ones, and the cases below are taken from them.

## Part 1. The mapping

### The four sheets

| | The report's Fit (2010, L15A7) | Turbo four (Mk7 Golf GTI, EA888 gen 3) | V10 (5.2 L, 2008 on) | Diesel (2.0 TDI, Mk7 Golf Estate) |
|---|---|---|---|---|
| archetype | (none: built from the sheet) | `turbo-four-20-gdi` | `v10-52` | `diesel-20-common-rail` |
| sheet's source | the report's spec and appendix | Audi SSP 920243; VW's press presentation | makers' figures | volkswagen-newsroom.com; makers' figures |
| engine | I4, 73 x 89.4 mm, rod 149, 10.4:1, SOHC roller, VTEC intake at 4400, redline 6800 | I4, 82.5 x 92.8 mm, 9.6:1, DI and port, both cams phased, two-stage exhaust lift, IS20 turbo | V10 90 deg, 84.5 x 92.8 mm, 12.5:1, DI and port, 8700 rpm | I4, 81 x 95.5 mm, 16.5:1, common rail, variable-vane turbo, balance shafts |
| figures | 117 hp at 6600, 106 lb ft at 4800 | 162 kW at 4500 to 6200, 350 N m 1500 to 4400 | 386 to 470 kW at 8000 to 8700, 530 to 565 N m at 6500 | 110 kW; 320 N m 1750 to 3000 |
| car | 2489 lb, 62 % front, wb 98.4 in, track 58.7 in, 175/65R15, FWD, 5MT with its ratios and final | (the class's: 1450 kg, FWD, DSG6) | (the class's: 1650 kg, AWD, DCT7) | (the class's: 1500 kg, FWD, 6MT) |

The three archetypes' car figures are their class's (`CARS` in the generator), not one model's sheet. So the car rows
below are proved on the Fit's sheet, the one sheet that states them all.

### Each published quantity and the field it sets

Every value is written in its stored unit, as in docs/manual/build-files.md ("Units"), and the two pages must agree on
that. *rad/s* is rpm x 2 pi / 60 (6800 rpm is 712.09). Engine sheets give mm and rpm. US sheets give in, lb and lb ft.

| Sheet quantity | Field (path under `spec`) | Stored unit and conversion |
|---|---|---|
| layout ("I4", "V10", "flat six", "rotary") | `engine.layout` | a choice by its name: a table of the sheet's words to the layouts (`Inline 4`, `V10`, `Flat 6`, `Rotary`...). A V8 says whether it is a crossplane or a flat-plane crank, or else it is a crossplane |
| bore, stroke | `engine.custom` true; `engine.bore`, `engine.stroke`; `engine.displacement` = n pi/4 b^2 s; `engine.boreStroke` = b / s | m: mm / 1000. The displacement and the ratio are written too, so the reference's dials agree |
| displacement only | `engine.displacement` | m^3: cc / 10^6, L / 1000 |
| rod length | `engine.rodLength` | m |
| compression ratio | `engine.compression` | a ratio |
| redline (rpm) | `engine.redlineSpeed`; `ecu.limiter.speed` the same unless a limiter is stated | rad/s |
| limiter (rpm), its kind | `ecu.limiter.speed`, `ecu.limiter.kind` | rad/s; `Fuel cut`, `Spark cut`, `Soft`, `Throttle` |
| idle (rpm) | `ecu.idle.speed` | rad/s |
| valves a cylinder; valve diameters | `valve.valves`; `valve.dIn`, `valve.dEx` | count; m |
| "SOHC", "DOHC", "roller", "pushrod" | `valve.train` (`Rocker`, `Bucket`, `Finger`, `Pushrod`) and `engine.frictionValvetrain` (`Roller`, `Flat tappet`, `Finger follower`) | choices. The number of camshafts sets no field |
| a cam card (duration, lift, centreline) | `valve.inDurSeat`, `inDur1mm`, `inLift`, `inCentre` (and `ex...`) | degrees and m. A card gives one duration: the generator's rule (`card()`, the judgement sources' section 8) supplies the other: the train's flank, seat = 1 mm + 2 x 18 to 19 deg |
| phasers (deg of authority) | `valve.inPhaseRange`, `valve.exPhaseRange` | degrees |
| "VTEC", "VVL", two-stage lift | `valve.stages` `On`; `valve.stageSpeed` (the switch); `valve.stageHyst`; the B profile `valve.inDurSeatB` ... `exCentreB` | rad/s for the speeds. An intake-only stage (the Fit's) sets exhaust B = exhaust A. The B profile is rarely published: estimated |
| runner length (seldom stated) | `intake.runnerLength` (and a switched second: `runnerLength2`, `runnerSwitch`) | m; rad/s |
| aspiration | `boost.kind` (`Natural`, `Turbo`, `Twin turbos`, `Supercharger`), `boost.model` `Machine` | a choice |
| boost (bar) | `boost.target`; `boost.level` = (bar - 0.35) / 1.05 for a turbo, (bar - 0.25) / 0.75 for a supercharger (the generator's rule) | Pa, gauge: bar x 10^5 |
| variable vanes, twin scroll, sequential | `boost.vanes`, `boost.scrolls`, `boost.layout` | choices |
| fuel ("87", "95 RON", "diesel", "E85") | `fuel.kind`; `fuel.grade` | choices. An AKI figure maps by name (87 is `Regular (87)`). A RON figure maps to its AKI grade (95 RON is `Premium (91)`) |
| direct injection | `fuel.direct` 1 | a fraction |
| a diesel's rated speed; its torque ceiling | `ecu.governor` `Electronic`, `ecu.ratedSpeed`; `ecu.torqueMax` | rad/s; N m (the archetype's 320 N m is VW's, and is held, not checked) |
| mass | `car.mass` | kg; lb x 0.45359. The field is with the driver and the fuel: a kerb mass needs about 75 kg added (the tool must say which it took) |
| weight distribution | `car.frontWeight` | a fraction: % / 100 |
| wheelbase, track | `car.wheelbase`, `car.track` | m: in x 0.0254 |
| drag (Cd and frontal area, or CdA) | `car.cdA` | m^2: Cd x A |
| driven wheels | `car.drive` (`Front`, `Rear`, `All`) | a choice |
| tyre size ("175/65R15") | `car.tyreRadius` | m: (rim x 0.0254 / 2 + width / 1000 x aspect / 100) x 0.97. The 0.97 is the loaded tyre's rolling radius against its unloaded one (judgement, within about 1 %). 175/65R15 gives 0.2951 m (11.62 in), against the report's 11.75 in by hand (0.298: 1 % apart) |
| gearbox type | `car.gearbox` (`Manual`, `Sequential`, `Dual clutch`, `Automatic`, `CVT`) | a choice |
| gear ratios; reverse; final drive | `car.ratio` (first gear first), `car.gears` its count, `car.autoGearing` false; `car.reverseRatio`; `car.finalDrive` | ratios |

### What a sheet states that no field takes

- **The results.** These are peak power and torque and their speeds, 0 to 100 km/h, top speed, and fuel economy.
  They are targets, never fields. Peak power and torque are `fit_to_targets`' input. Top speed and 0 to 100 are
  checks, since the validation tables already compare them.
- **The number of camshafts and the head's material.** No field takes them. The profiles and the train do the work.
- **Emissions equipment, the model year and the trim name.** These go in the notes only.
- **A plateau's speeds** ("350 N m from 1500 to 4400"). A field takes no band, so the fit reads it as a figure at no
  one speed (part 2).
- **The kind of mass.** A kerb mass is not the field's mass (above).

### What a build needs that no sheet states, and where it comes from

| Needed, not stated | From |
|---|---|
| the cam profiles (a sheet's cams are seldom more than "DOHC 16v"); the second stage's profile | the starting build, scaled by the class's rule (the generator's card and flank rules) |
| valve diameters | the starting build's, scaled by the bore. The prototype takes them in proportion: the F20C's 34 mm intake on a 73 mm bore becomes 28.5 mm. A real tool should use the class's ratio to the bore |
| the runner length; the plenum | the class of manifold (the generator's `RUNNER`: carburettor 0.20 m, long runners 0.45, modern 0.38, sports 0.30), chosen by era and kind |
| the exhaust's headers and pipes | the class (`HEADER`: log manifold, short tubular, long primaries) |
| the turbo's wheels, the wastegate's spring, the intercooler | the starting build. For a boosted engine with no wheel sizes, the fit frees them |
| the car's centre of gravity, drag, tyre grade, brakes, inertias | the car class (`CARS`) nearest by body and drive |
| the tune: spark, fuel, knock limit, cam maps | none: the knock and cam tables are baked by the application on load (build-files.md, "The baked tables") |
| the sound: the listener and the voices | the starting build's |

**The starting build** is the shipped archetype nearest the sheet, chosen in this order:
1. the same fuel (petrol or diesel);
2. the same aspiration (natural or boosted);
3. the same number of cylinders;
4. a two-stage cam, only when the sheet states one;
5. the same layout's name (the C++ library's, docs/handoffs/p-specsheet.md);
6. the nearest displacement (by its logarithm).

The prototype scores every archetype that way (`apply-spec.py`, `choose_start`). For the Fit it chose
`two-stage-cam-20` (petrol, naturally aspirated, 4 cylinders, two-stage cam; 2.0 L, the nearest with a two-stage cam).
Then the archetype's baked tables and keys are removed, and its `knockLimitAuto` and `camInAuto` set on, so the
application bakes the new build's own (build-files.md: a copied key would only be set aside).

### The input the tool would take, and its answer

One JSON object. Each key carries its unit in its name, so no number's unit is guessed:

```json
{"name": "2010 Fit", "layout": "I4", "bore_mm": 73, "stroke_mm": 89.4, "rod_mm": 149, "cr": 10.4,
 "redline_rpm": 6800, "limiter_rpm": 7000, "valvetrain": "SOHC roller",
 "vtec": {"side": "intake", "switch_rpm": 4400},
 "gearbox": {"type": "manual", "ratios": [3.308, 1.870, 1.303, 0.949, 0.727], "reverse": 3.308, "final": 4.62},
 "tire": "175/65R15", "mass_lb": 2489, "front_weight_pct": 62, "wheelbase_in": 98.4, "track_in": 58.7,
 "drive": "fwd", "fuel": "87",
 "peak_power_hp": 117, "peak_power_rpm": 6600, "peak_torque_lbft": 106, "peak_torque_rpm": 4800}
```

- **Accepted keys:**
  - lengths: `_mm` or `_in`;
  - masses: `_kg` or `_lb`;
  - speeds: `_rpm`;
  - boost: `_bar` (gauge);
  - power: `_kw` or `_hp` (SAE net, hp x 0.7457);
  - torque: `_nm` or `_lbft` (x 1.3558);
  - shares: `_pct`;
  - plus names (layout, fuel, gearbox type, drive, tyre size).
- **A key with no unit in its name and no table of names** is never guessed. It is answered as unplaced.
- **The answer** has four parts:
  - `placed`: every key with the path, the stored value and the conversion it took;
  - `unplaced`: every key with why ("no field takes it", "a result, not a field: a target for fit_to_targets", "not
    a size of the form 175/65R15");
  - `estimated`: each field a build needs that the sheet did not state, with its value and where it came from;
  - `start`: the starting build and why it was chosen.
  Nothing is applied that is not listed. The build is one undo step (as `set_fields` is) and is not saved.

The prototype's answer for the report's sheet:
- **Placed:** 28 field writes from 14 keys.
- **Unplaced:** one, `valvetrain`'s camshaft count (its "roller" was placed).
- **Estimated:** 13, including the B intake profile, the runner, the headers, the inlet valve, the drag, the centre of
  gravity, the tyre grade and the idle.

### Where this page and docs/manual/build-files.md must agree

- **Units:** stored SI, angles in degrees, and a field given a unit in that unit. This is the tools' own
  `kUnitsConvention`.
- **Names:** every choice by its name exactly as [Every setting](../manual/parameters.md) lists it.
- **Baked tables:** a built build carries no baked tables or keys. They are baked by the application.
- **Hand-written values:** one outside its range is clamped with a warning, so the tool must report a clamp as
  `estimated` or refuse the key, never pass it on silently.
- **Notes:** the starting build's notes are replaced, never kept. They describe another engine.

A change to the file's format changes both pages.

### Accepted (the lead, 10 Dec 21:48), and the acceptance

Part 1 is `apply_spec`'s specification, and its rules are the generator's. **The acceptance:** for each of the 31
archetypes, the tool given that archetype's sheet (its `arch(...)` entry, as keys) answers the fields the generator
writes for it. Every field the sheet states must come back as placed with the generator's value, and every other field
the build carries must be named as estimated. **Mass:** `mass_kg` and `mass_lb` are the field's mass, with the driver
and the fuel. A kerb mass has a key of its own (`mass_kerb_kg`, `mass_kerb_lb`), to which the tool adds 75 kg. The
answer always says which mass it took. The two prototype scripts do not land: the tool is C++ in the application. They
stay in the patch file as the reference, and what lands from them, when the tool is built, is the 31 sheets and their
expected answers as fixtures.

## Part 2. The fit, measured

**The prototype.** `scripts/fit-to-targets.py` (in the patch) takes:
- a build;
- the published peak torque and its speed, and the peak power and its speed;
- the free fields, each as `path=least:most`.
It searches inside those bounds. The error is the root mean square of the four relative misses, with the speeds
weighted half. A curve's peak speed is read on its grid of points about 400 rpm apart, and `--speed-weight 0` is for
a plateau's figure. It reports:
- the closest it reached;
- the fields it moved, against where they started;
- every field that ended on a bound ("valve.stageSpeed at its least").
It never writes a value outside the bounds given.

**One evaluation** is one `tee-dyno --predict` (the DYNO ribbon's curve, `tee::PredictService`: 16 steady points on 3
threads, warm). It is deterministic: the same build twice gives the same curve, to the digit.
- **Through the command line:** about 13 s for the Fit's four, 14 s for the V10 and 19 s for the turbo four (its
  boost settles longer). About 8 s of that is compiling the simulator, paid again on each call.
- **Through the application:** a tool would ask the app's own `PredictService`, with the program already compiled. The
  refined curve takes 1.9 s on the hot hatch, and the first 7 points 0.6 s.
- **So a 40-evaluation fit costs** 9 to 13 min by the command line, and some 1.5 to 7 min in the application
  (the curve's own share).

### The runs

All runs used 40 evaluations or fewer, the starting build as given, and the bounds listed. Errors are root mean squares
of relative misses.

| Case | Free fields (bounds) | Method | Evals, wall | Error: start, end | Reached (target) | Where the fields went |
|---|---|---|---|---|---|---|
| The Fit (the report's appendix on `two-stage-cam-20`) | runner 0.15 to 0.6 m; B lift 7 to 12.5 mm; switch 300 to 700 rad/s | one at a time | 40, 524 s | 0.099, 0.029 | 142.1 N m at 4800 (143.7 at 4800); 92.2 kW at 6700 (87.2 at 6600) | runner 0.38 to 0.21 m; **B lift on its least, 7 mm, under the A lobe's 9.3** (no real VTEC); switch 4400 to 5470 rpm |
| the same | the same | simplex | 41, 545 s | 0.099, 0.083 | 150.3 N m at 5560; 99.3 kW at 6700 | hardly moved (runner 0.34, lift 9.5 mm, switch 4500) |
| the same, sane bounds | runner 0.30 to 0.50; B lift 9.3 to 12.5 mm (at least A's); switch 400 to 650 rad/s; B duration at 1 mm 200 to 240 deg | one at a time | 40, 522 s | 0.101, 0.067 | 147.2 N m at 5560; 96.4 kW at 6700 | runner 0.34, lift 9.9 mm, switch 4270 rpm, B duration 234 deg: all a real engine's |
| the same, a target out of reach (150 kW) | runner, B lift, switch (sane) | one at a time | 25, 330 s | 0.156 | 104.4 kW at 6700, the closest | **said: valve.stageSpeed at its least** |
| `v10-52` (tables removed, auto on) | runner 0.15 to 0.6; intake duration at 1 mm 200 to 280; intake lift 8 to 14 mm | simplex | 41, 583 s | 0.048, 0.037 | 499 N m at 6920 (530 at 6500); 395 kW at 8400 (386 at 8000) | runner 0.30 to 0.27, duration 240 to 244, lift 11.8 to 11.9 mm: a real engine's |
| `turbo-four-20-gdi` (tables and its boost taper removed) | boost target 0.8 to 1.6 bar; turbo size 0.6 to 1.5; runner 0.15 to 0.6 | simplex, speeds weight 0 | 43, 816 s | 0.190, 0.073 | 308 N m (350, a plateau); 175.5 kW (162) | target 1.2 to 1.07 bar; **size on its least**; **runner 0.55 m, not a turbo engine's** |

### What the runs say

1. **The objective has steps, and a simplex stalls on them.** A peak's speed and value move only when the peak hops to
   another grid point. So the error is piecewise flat, and the simplex's small steps see nothing (the Fit: 0.083
   against 0.029). One field at a time, starting at a quarter of each range and halving, did better on every case
   tried. A tool should use that, or a simplex started large (half the ranges) with the grid refined near the peaks
   (`--points`) once it is close.
2. **The fit goes where the bounds let it, real or not.** With the field's own range as the bound, the Fit's best
   answer put the VTEC lobe's lift under the base lobe's: a "two-stage" cam whose second stage lifts less. The bounds
   must be the class's, and must be relative where a real engine's are: B at least A, the switch between idle and the
   redline. With them, every field ended where a real engine's is, but the error stayed at 0.067. That cost is the
   honest one: these three fields cannot pull the Fit's top-end power down to 87 kW.
3. **What the curve cannot do is the real limit.** On this build, the Fit's predicted power is highest at the curve's
   last point (6700 rpm, under the 7000 limiter) for every trial. So no field moved here makes the peak fall at 6600.
   The report's author reached it on a run of the DYNO (cold), not on the prediction. That is item 5 of the report:
   one figure for a build's power. **The fit must target the figure the app shows as the build's.** Which figure that
   is waits on B's power-figures patch (the lead's ruling), so `fit_to_targets` waits on it and `apply_spec` does not.
   On a boosted build the prediction and the validation's dyno differ in how far up they reach (below).
4. **A target out of reach says so.** At 150 kW the search returned the closest (104.4 kW) and the bound that stopped
   it (the switch at its least). It never returned an engine outside the bounds. A tool's answer should carry the same
   three things: the closest figures, the fields at a bound, and the error left.
5. **A plateau needs a shape, not one number.** The turbo four's published 350 N m from 1500 to 4400 and 162 kW from
   4500 to 6200 is made by its boost taper (1.2 bar to 4500, 0.7 by 7000), not by one target. With the taper removed
   and one target free, the search pushed the turbo to its smallest and the runner to 0.55 m, and still missed both by
   10 %. For a boosted engine the free fields must include the taper's two ends.

### A finding on the predictor: the shipped turbo four, predicted and on the validation's dyno

| | Peak torque | Peak power | How it was run |
|---|---|---|---|
| Validation, Table P2 (`docs/manual/validation.md`; trees sim f23337cc, host 2e7c1bec) | 392 N m | 199 kW at 6663 rpm | the full engine dyno, nine steps held 5 s and measured 1 s (a boosted build is not read on the prediction) |
| Prediction (`tee-dyno --predict`, 16 points, warm; sim c9681433, host ef1715f6) | 391.5 N m at 2467 rpm | 190.8 kW at 6500 rpm, the curve's last point | steady points, 11.4 s to the refined curve, 113 s of engine time |

The torque agrees within 0.5 N m. The power is 4 % under, because the prediction's grid ends at 6500 rpm, below the
dyno's peak at 6663. The prediction flags boost as **hunting** (its figure "a mean over windows") at 1000 to 2100 rpm
and 5033 to 6500 rpm. Two of those points, 1367 and 1733 rpm, did not settle in their 93 and 117 cycles. Table P2's
note that the prediction reads a boosted engine "some 10 % high" does not hold here, at this peak, on these trees. This
is for C (the predictor's owner): the curve's top point, and the hunting's size inside its mean.

### The fields to free by default

These come from the calibration tables: what the archetypes fitted, and what moved their rows.

| Engine | Free by default (bounds) | Never free |
|---|---|---|
| petrol, naturally aspirated | `intake.runnerLength` (the manifold class's length, -30 % to +30 %); `valve.inDur1mm` (+-15 deg, the seat following by the train's flank); `valve.inLift` (+-15 %); with stages: `valve.stageSpeed` (40 % to 85 % of the redline), `valve.inLiftB` (at least `inLift`, at most +40 %), `valve.inDur1mmB` (at least `inDur1mm`, +40 deg) | bore, stroke, compression, redline, valves: published |
| petrol, boosted | the boost taper: its low-speed target and its high-speed target (`ecu.maps.boost`, two points, 0.5 to 1.6 bar); `boost.size` (0.8 to 1.25); `boost.gateSpring` (at most the low target) | the runner (the class's: it is not what a turbo engine's curve is fitted by); bore, stroke, compression |
| diesel | `ecu.torqueMax` (a diesel's torque is a fuel quantity, set rather than fitted: the archetypes' 2.0 holds VW's 320 N m this way), or the full-load fuel curve's plateau (`ecu.fuelCurveMg`, as the tractor's); `boost.target` (+-0.3 bar) | the rated speed (`ecu.ratedSpeed`: published); the compression |

Every bound is the class's, and every relative bound is kept (B at least A, a switch under the redline). The answer
names each fitted field, so that part 3's sources can mark it `fitted`.

## Part 3. Each field's source: a proposal

*Accepted in principle (the lead, 10 Dec 21:48). The format is the host's, so the design and its patch are C's, for the next host
window: who removes an entry on an edit, what Undo does with it, what a part's file carries. P reads it.*

The report asks for a source and a confidence on each field ("honda spec", "estimate"). Today the notes are the only
place: the archetypes write theirs in prose ("cited", "recalled", "JUDGEMENT", the bases of docs/manual/validation.md).
The format is the host's and closed, so this is a proposal only. What the loader does today decides where it can go:

- **A top-level key the loader does not know** (beside `name` and `notes`) is not read and not warned about, and
  `Build::save` writes only `format`, `version`, `part`, `name`, `notes` and `spec`. So it is lost at the first save.
- **A key under `spec` that no field has** is kept and written back, and it is outside the hash (`Build::hash` is of
  the Spec's known values). But every load warns "1 field this program does not know", and a later program could give
  that path a real field.

**The proposal.** Add a top-level `"sources"` object beside `"notes"`, read and written by the host like `notes`: kept
whole, outside the Spec, outside the hash and the keys, with no warning. It is keyed by the field's path, as
`set_fields` names it:

```json
"sources": {
  "engine.bore":         {"source": "Honda's spec sheet", "confidence": "published"},
  "valve.inLiftB":       {"source": "fit_to_targets, 117 hp at 6600", "confidence": "fitted"},
  "intake.runnerLength": {"source": "the modern manifold's class (0.38 m)", "confidence": "class"},
  "car.tyreRadius":      {"source": "175/65R15 x 0.97", "confidence": "derived"}
}
```

- **The confidences** are one closed list, in the order of trust:
  - `published`: a maker's figure, cited;
  - `derived`: worked from published figures by a stated rule;
  - `recalled`: from memory, uncited;
  - `class`: the class's or the starting build's value, judgement;
  - `fitted`: moved by a search to meet a target;
  - `estimate`: a guess.
  These are the archetypes' bases with the fit's added.
- **Who writes an entry:**
  - `apply_spec` writes one for each placed and estimated field;
  - `fit_to_targets` marks what it moved as `fitted`;
  - a person's edit of a field removes that field's entry: the owner has decided it, and the tool says nothing.
- **What the loader checks:** a path that is no field is kept as written, like an unknown field, and an entry is never
  applied to a value. So the loader stays as strict as it is, and no hash or bake key moves.
- **What it costs:** in the host, about 20 lines in `Build` (a member beside `notes`, read in `load`, written in
  `save`), one test, and the format's paragraph in docs/formats.md and docs/manual/build-files.md. A part's file
  carries only its sections' entries.
