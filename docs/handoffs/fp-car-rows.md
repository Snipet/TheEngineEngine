# CAR's page without the rows that do nothing, and one press that gives the same car (FP, 30 Dec)

**`fp-car-rows-v2.patch`, sha256 d90f0db54edaf427d155bcaebc248f1d6dbbd76084380499e5f62b850d6ef2a2, over `fp-gears-async-v2` (the round after's order, C's keys 00839d19 under it). HELD: it lands only after the owner has seen it.** In place of 09dcf6c0, whose button landed in a
slower car. No line of `sim/`, `host/` or FunkGui.

## What it does

- **The reference's car** (159 of the 216 shipped whole builds): the page has its kind, mass, model and a truck's air system, the only rows that do anything. The search answers for each of the others: "Not read by the reference's car. Set Vehicle model to
  Vehicle." The same for DRIVE's road.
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

## The cases

- `build.car.rows`: what each page has and leaves out, the reasons, the head, the press, undo, the hover; a build saved from the short page has every value.
- `build.car.press`: the press on seven builds is the same car, asked of the simulator, with nothing of the build's own written over; none before the answer. Nightly `build.carnightly.press` (61 s): every shipped build; eight driven.
- `build.car.unread` (17 s) and nightly `build.carnightly.unread` (68 s): 512 rows left out, moved: the drive the same bit for bit.
- **The breaks, each red:** all wheels, or the locks, not written; the build's own written over; another final drive; the drag of another air; the hover short of a field, or without the old value; the press before the answer; and the first form's nine.
- NOT asked by any case: whether every row that IS shown does something.

**Run (Linux):** the cases above, day and night; lint clean. The whole tier and `asan`: RUNNING, the line follows here.

## The pictures

The eight before the owner (24 Dec) show this page: only the hover is new since.
