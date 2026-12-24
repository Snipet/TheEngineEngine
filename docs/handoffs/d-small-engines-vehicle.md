# The small engines' vehicle in DRIVE (card D, the vehicle's owner; 24 Dec, for the lead's ruling)

Asked by the lead at 01:51 UTC, from H2's tracing of the two-strokes' idle (`h2.md` §10 and §11). In DRIVE, in neutral,
H2 measured the default car's gearbox dragging the small engines well under their idle: the kart 1626 rpm, the mx125
1433 and the utility 1199, on an idle of 2100; no stall. DRIVE is the mode the application opens in. This page is a
reading of the code and the content, plus a proposal. No patch, and nothing measured here beyond the reading: H2's
figures are H2's.

## What is there now (read)

**1. Which vehicle the small engines carry.**
- The 18 engine files (`content/builds/engines/two-stroke-*` ×5, `bike-*` ×13) have no `car` section: their `spec`
  holds only engine, env, intake, valve (and ecu for the utility).
- So they open on the Spec's defaults: `car.kind` 0 (Car) and `car.model` 0, the reference car (`sim/spec/car.fm:20`,
  `:25`).
- The six whole bike builds (`content/builds/bike-*.json`) are different: they say `car.kind` "Motorcycle" and
  `car.model` "Vehicle", and so run the motorcycle (`Bike b1`, `sim/vehicle/bike.fm`).

**2. What the reference car does with a small engine.**
- The layout's bike flag (`sim/core/layouts.fm:103`) is 1 for the single, the three twins and the X-plane four, and 0
  for the rest. The two-strokes' "Single" and the bike twins have it.
- In `Car::configure` (`sim/vehicle/car.fm:221-224`) the flag changes only the wheel: radius 0.31 m against 0.33,
  and wheel inertia 1.2 kg m² against 4.4. Everything else stays a car's:
  - the gearbox: six gears (`:202`);
  - its input inertia, `jG` 0.015 kg m² (`:223`), which sits on the crank whenever the clutch is closed;
  - its neutral drag, `ts = 0.002 * wG` N m (`:571`, "in neutral only the gearbox's oil drags it"): about 0.44 N m at
    2100 rpm.
- These are one figure for every engine from a 100 cc kart to a 7 L V8. On a 2 L car the 0.44 N m is lost in its
  friction. On a 100 cc single it is a large share of what holds the idle up. Judgement: I haven't measured the share;
  H2's figures say it's enough to pull 500 to 900 rpm off the idle.

**3. What the motorcycle does instead** (`sim/vehicle/bike.fm`).
- Its clutch is in unit with the engine. Open, it passes only its oil's drag: 0.6 % of its capacity for a wet clutch
  (`:619`), none for a dry one.
- Its gearbox input is the bike's own (`bspec.fm`).
- So a small engine on the motorcycle in neutral is dragged by its own clutch's oil, scaled to that clutch, not by a
  car's box.

## Answers to the lead's three questions

**(a) What vehicle do the five two-strokes and the thirteen bike engines carry by default?** The reference car
(kind Car, model 0), because their files carry no vehicle. It is a car's box with a bike's wheel. Only the six whole
bike builds carry the motorcycle.

**(b) Should a kart engine open behind a car's five-speed (six-speed, here) box at all?** No (judgement). A kart is
direct drive through a centrifugal clutch: open at idle, so nothing drags the engine but the clutch's own small drag,
and it closes on speed. A road bike's box is in unit with its engine, and its neutral drag is small. Neither is a
car's box. There is no kart model in `sim/vehicle/`, so a kart has no honest vehicle today.

**(c) Should the gearbox's neutral drag scale with the box and its oil?** Yes (judgement). A spin loss is the box's
own: its gears' size, their number, its oil and its temperature. A single figure for all boxes is right for one box
only, the car's. The truck's 18-speed with its twin-plate clutch has the same 0.002 as the car's, which is likely low
for it; the bike-flagged car has it too, which is high.

## Proposal (for the ruling; nothing here is measured)

1. **Content, first and smallest.** The 18 engine files open on a vehicle that fits them, not on the defaults:
   - the thirteen `bike-*` engines and the four road two-strokes (mx125, road twin, triple, utility): `car.kind`
     "Motorcycle", `car.model` "Vehicle", with the motorcycle's defaults, as the whole bike builds do;
   - the kart: there's no kart model. Until one exists, open it on the motorcycle in neutral with a dry clutch (no oil
     drag), as the nearest honest thing: no car's box. Or on the bench, with no vehicle, if the lead prefers to show
     nothing rather than something near. My preference is the bench, since the motorcycle's box isn't a kart's either.
   - This is P's (content) and the generator's. **A question I can't answer from here:** whether the application loads
     an engine file whole (car from the file) or as an engine part over the open build (car kept). If it's the latter,
     a `car` section in the file does nothing, and the mend must be in how the part is opened. H2 reads it as whole
     ("in a car's default"), and the lead or IE should confirm it.
2. **The vehicle, second (mine, `sim/vehicle/car.fm`, a bake).** Scale the reference car's neutral drag and input
   inertia with the box it stands for, not one figure:
   - `ts = cBox * jG * wG`, with `cBox` set so that today's car is unchanged (0.002 / 0.015 = 0.133 per second). The
     truck's box (jG 0.06) then drags 0.008 N m s, four times the car's.
   - For a bike-flagged reference car, a bike's box: `jG` of the order of 0.003 (judgement: a motorcycle's input shaft
     and gears), and so a fifth of the car's drag.
   - Today's car is unchanged to the bit by construction (the null). The truck and the bike-flagged builds move, so
     this is a bake-moving change, for the steady bake's window or after. A source for a real box's spin loss is owed
     before the figures are fixed: I have none in hand, and these are judgement.
3. **What is owed before either lands:** H2's DRIVE figures (kart, mx125, road twin, utility) re-measured (i) on the
   motorcycle, (ii) on the reference car with the scaled drag, against the free engine's idle. Plus the census and the
   bake's proof, for (2).

The order I'd take: (1) first, since it is content, moves no simulator value and takes the misfit out of what a
person opens; (2) later, with a source, in a window with a bake.
