# d-signed-speed: which way the car rolls, said by the simulator (card D, 31 Dec): A PAGE, NO FILE

The lead's card of 16:00. VER-G found that IE-1's hands for the eighteen-speed take a truck rolling BACK on a climb as rolling forward.
All below is BY READING (the window's stack, d9d4cb0e); nothing is written or run.

## What stands today

- `tel.car.speed` is a magnitude: `sim/engine.fm:2781`, `fabsf((float)car.v)`, m/s, 0 when nothing is driven.
- The simulator knows the sign everywhere: `Car::v`, `Vehicle::v`, `Bike::v`, forwards positive; `Car::speedNow()` gives it signed to the ECU and to the
  listener's road, which use it so already. **Nothing inside `sim/` reads the telemetry field,** so nothing there can break by either road below.

## Two roads

| | a sign on `car.speed` | **a field beside it (my word)** |
|---|---|---|
| in `sim/` | one line | one line, one field after the last in `CarTel` |
| the gauges (`ui/views/drive/Dash.cpp:156`, `DriveWorkspace.cpp:64` and `:356`, `ui/app/AppFrame.cpp:644`) | would read under nought in reverse; each needs a `fabs`; the scale (`Binding.cpp:611`) starts at 0 | untouched |
| the application's hands (`shell/input/Controls.cpp:259`) | takes `fabs` already: safe, and blind to the sign until changed | reads the new field |
| the older placeholder panel, the assistant's list (`assistant/src/Tools.cpp:295`), `tee-validate`'s scenarios | each to be looked at: a "top speed" or a threshold by `car.speed` | untouched |
| the null's row for the speed (`tests/sim/NullTest.cpp`, against the original's magnitude) | must take `fabs` | untouched |
| some twenty test files that compare `car.speed` with a bound | a car backing up reads under every bound | untouched |

**So: the field.** `tel.car.velocity`, float, m/s, forwards positive, "The car's speed, forwards over nought", filled where `speed` is:
`driven ? car.speedNow() : 0`. On a chassis dyno the car stands: 0, as `speed` is there (the rollers' speed is another field's).

## What it touches

1. `CarTel` (`sim/spec/telemetry.fm:250`; the vehicle's own at `sim/vehicle/vspec.fm:250`) (a field at the end), `sim/engine.fm` (one line). Every build's sound the same to the bit; the census proves it.
2. The contract's snapshot (`tests/host/schema.snapshot`) names `tel.car.speed`; whether an added field asks for a new line there is C's to say. The light's three
   fields went in without one, so I expect not.
3. `shell/include/tee/app/Sources.h`: a name beside `kCarSpeed`. `RefAdapter.cpp` serves a fixed list: the original has no such field, so a reader
   must take "not served" as "not known", not as 0.
4. IE-1's hands: rolling back where it is under -0.1 m/s, say.

**A doubt on the road the lead names:** `PlayedCar` answers what car the simulator plays for a build (its mass, ratios, tyres), asked when the build
changes. It carries nothing live. A speed that changes each block belongs with `car.speed`, by the telemetry's names (point 3). FP to say.

## The cases it would have

- A truck in neutral on a grade rolls back: `velocity` under nought, `speed` its magnitude. Forwards: both the same. Reverse, driven: under nought.
- On the vehicle model, the reference's car and a motorcycle. Nothing driven: 0.

## What I would add at the same cost, if IE-1 wants it

The gear that would mesh now is what its hands work out from the speed. Only the sign was asked for, and only the sign is proposed.
