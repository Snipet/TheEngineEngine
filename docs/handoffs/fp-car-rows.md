# CAR's page without the rows that do nothing (FP, 24 Dec)

**`fp-car-rows.patch`, sha256 09dcf6c03947a60233a72c728dbd786c8743984efc7cf97304e48f1943aa3e0f, over `fp-gears-road` (the round after's order, C's keys 40fb587d under it). IT LANDS ONLY AFTER THE OWNER HAS SEEN THE PICTURES (the lead, 21:03).** No line of `sim/`, `host/` or FunkGui.

## Why

MEASURED on `v8`: of CAR's fields only `mass`, `kind` and `model` move the drive. 159 of the 216 shipped builds play the reference's car.

## What changes

- **The reference's car:** the page has its kind, mass, model and a truck's air system (that one is heard on either model). Every other row is left out, and the search answers: "Not read by
  the reference's car. Set Vehicle model to Vehicle." The same for DRIVE's road (surface, grade).
- **The head**, in plain words, not a warning: "The reference's car: it has its own gears, tyres, brakes and drag. Only its mass is set.", and a button, **USE THE VEHICLE MODEL**: one press, one
  step of undo.
- **The vehicle model:** the ratios, the reverse and the final drive are left out while "Gear it for the engine" chooses them; the eighteen-speed's gears and ratios; a CVT's gears; the
  converter's rows without a converter, the belt's without a CVT; a motorcycle's on a car and a car's on a motorcycle (this last pair is mine, by the same rule: the lead's list did not name it).
- **The drawings** on the reference's car: its own tyre and drag; no wheelbase, centre of mass or axle loads; the grip curve its own law; the driveline engine, clutch, gearbox, final drive, tyres.
- The side view's DRAG is the drag the car meets (its air's density, a rider's tuck), on both models. It was reckoned at 1.2 kg/m3 always.

## What a person gets at that press, on the default `v8` (MEASURED, Linux, driven flat out from rest, 8 minutes)

| | the reference's car | the vehicle model |
|---|---|---|
| mass | 4,048 kg (the file's) | the same |
| gears | the reference's six, geared for the engine | the same six, geared for the engine: overall 8.95 to 2.45, for 8.43 to 2.30 |
| tyres, body, brakes, gearbox | its own | the Spec's defaults: street tyres of 330 mm, 0.70 m2, rear drive, manual. The file says none of them |
| 0 to 100 km/h | 9.42 s | 9.49 s |
| 0 to 200 km/h | 37.8 s | 41.1 s |
| the fastest it went | 275 km/h, stuck there (D's fault in hand; D measures 319.6 with it mended) | 292 km/h, still gaining 0.5 a minute |

It drives, and to 100 km/h it is the same car. Past that it is slower than the reference's will be when mended, for one reason I can name: the file's air is at -40 C, and the vehicle model meets it
(drag 0.530 N per (m/s)^2) where the reference's car always meets 1.2 kg/m3 (0.420). JUDGEMENT: no worse a car, and a truer one; its settings are a road car's defaults on a mass of four tonnes. One
build only: the other 158 are not measured.
Pressed while the car is under way, it is put at rest in neutral (READ, `car.fm`, drive16).

## The cases

- `build.car.rows`: what each kind's page has and leaves out, the head, the button, undo, the reasons. A truck of the vehicle model put on the reference's car, saved from the short page and read back: every value it had.
- `build.car.unread` (16 s) and nightly `build.carnightly.unread`: every row left out, moved: the sound and the telemetry of a drive (reverse, first, a shift, the brakes) the same, bit for bit; 512 rows over ten builds and settings.
- **The breaks, each red:** the mass left out; the air system left out; a wheel's inertia left out on the bike; the final drive left out though it is the build's own; no head; the button setting nothing; no reasons; the own pages showing all; the page not following the model (green at first: the case now looks before the model moves).
- NOT asked by any case: whether every row that IS shown does something (a differential's on an axle that does not drive, a gear's ratio above the number of gears).

**Run (Linux):** `ui.` passed 496, failed 0 of 496 by day. Lint: nothing on my files; RED on one line of C's keys 40fb587d under it (`FullRateProgram.h:60`), told to C. Not the whole tier, `asan`, nightly, macOS or Windows: they run when it is called.

## The pictures

`v8` and `truck-15l-six`, before and after, at 1100 x 700 and 1920 x 1080: eight, in FP's session, not committed (the rule).
