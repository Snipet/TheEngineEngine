# A clutch-slip indicator: the proposal (FP, 31 Dec; the owner's words: "And I do want a clutch slip indicator.")

**Nothing is built.** Three forms, drawn by the application over a real run (`engines/rotary-4` in third, 6,320 rpm, 60 km/h; `default` for the clutch that holds), on a private page of the owner's: https://claude.ai/artifact/FeHU2FAEVD5DMYfeYQNL6v

- **A.** A square, hatched lamp beside the rev bar's shift lights, always there.
- **B, the one I would build.** The revs the clutch loses, hatched on the rev bar itself, from where the wheels would hold the engine to where it is, with the words; nothing when the clutch holds.
- **C.** A notice over the car on DRIVE: revs in, revs out. It can go with A or B. DRIVE's other three dashboards are not drawn.

**What the simulator says today** (READ, `sim/vehicle/car.fm`): `tel.car.clutchSlip` is filled in `vehicle16` and `bike16` alone: **on the reference's car (158 shipped builds, the rotaries that slip for the whole pull among them) it is 0.** The pictures reckon it in the application: the engine's speed less the road speed times
the gear's overall ratio (`PlayedCar`). That holds the tyres' slip too (`default` at 128 km/h in third: 7 %), so under 15 % it says nothing. One value in the reference's branch of `sim/` would make it exact.

**How long a clutch slips over 10 rad/s**, MEASURED, Linux, 25 s flat out from rest, on `d-clutch-closing`'s first form:

| | from rest | at a shift |
|---|---|---|
| `default`, the reference's car; pressed | 0.82; 0.85 s | 0.25 to 0.31; 0.31 to 0.42 |
| `v8` | 2.62 | 0.29 to 0.35 |
| `diesel-marine-v12` (18 gears) | 0.11 | up to 0.23 |
| `flat-plane-v8-45` (dual clutch) | 0.29 | 0.20 to 0.44; fourth 0.92, fifth 0.95 |
| `bike-naked-twin` | 0.38 | 0.22 to 0.39 |
| `rotary-4`, pressed | 1.20 | 1.37, 1.72 |
| `rotary-4`, the reference's car | the whole 25 s | |
| `default`, pressed, a clutch of 300 N m | the whole 25 s | |
| `big-block-74` (automatic), `economy-four-15` (CVT): converters | 10.06; 24.91 | |

**The rule proposed:** in gear, a friction clutch, the slip held for 1 s without a break, a pull-away from rest not counted. D is asked (09:58 UTC) what slipping should mean, how a long pull-away is told from a slip, and what the overrun and a motorcycle's slipper should do.
