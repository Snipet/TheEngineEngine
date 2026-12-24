# The runner's tally (`cyl[c].rvMass`): what it does, what it reaches, and what a cap would change

N1, 24 Dec. This answers the lead's question of 03:32, using S1's trace of 03:41. **Measures first. No patch.**

Every figure below was played on the tip 80bdd71f: sim tree 108c8099, builds tree bc7f18e0, the two hashes being
`git rev-parse 80bdd71f:sim` and `:content/builds`. One binary was built from that tree. The cap side swaps only the
sim (`TEE_CORE_SIM`); its builds are the same. The probes are scratch and not on the branch. They are a core case
`[.n1rv]` / `[.n1rvhand]`, and the cap, which is 45 lines over cylinder.fm and engine.fm, kept beside the probe.

## 1. Where it is read

The tally lives in `sim/core/cylinder.fm`, as `rvMass`, `rvInert` and `rvMT`. It came from N1's conserve change
(e8c65755, 24 Nov).

- **What adds to it.** Gas the cylinder pushes out through its intake valve (`mOutI >= 0`) adds to the tally, with
  its burned share and its temperature.
- **What draws on it.** Gas drawn in through the intake valve takes from the tally first, with its burned share
  (`di += take * fi`), before any fresh air. This holds under conserve 0 as under conserve 1.
- **What conserve 1 adds.** Under conserve 1 only (the physical walls' decision), the first gas drawn in is converted
  at the tally's own temperature, not the air's.
- **What resets it.** Only `Cylinder::reset`. No closing event empties it; the exhaust's store, by contrast, is
  emptied at every exhaust closing. Nothing caps it.

So a running engine keeps the tally small, because every intake stroke draws it down: about 28 to 57 µg per
cylinder at the default build's idle. An engine that stands or turns while gas leaks from exhaust to intake only
adds to it.

## 2. Does a large tally stop an engine starting? Yes, and a person's builds do not get there

| case | tally | what happened |
|---|---|---|
| v8, stopped, tally written by hand into every cylinder, all burned | 0.5 g each | started, 1640 rpm at the end |
| the same | 2 g each | 315 rpm at most, then dead (S1's figure, reproduced) |
| the same | 20 g each | 290 rpm at most, then dead |
| v8 (`valve.cam` 0.9999, the wildest), cams/race, default: warm, a blip, key off to a stall, 10 s standing, 3 s cranking | ≤ 0.3 g per cylinder, all **fresh** (burned share 0.000 while it stands), **no growth** while standing | all three ran again: 1620, 690 and 1400 rpm at the end |

So "it will not restart after a stall" is real once the tally passes a gram or two. On these three builds a hot
stall does not get there. The pressures settle within the first second, and the gas that moves is fresh. The stands
were 10 s and the cranks 3 s; longer ones were not measured.

## 3. Fuzz corner 133: the 187 kg is a symptom of mass being made, not of the tally alone

`tee-fuzz --seeds 133-133 --corners --dump` gives this build: a 30 L diesel, layout 16, six cylinders of 5 L,
wall heat on (so conserve is 1), 50 kPa outside, −40 °C, boost kind 4 at level 1, `valve.model` 1, and no starter.
(The dump writes dotted keys flat, `antiLag.high`, and the build loader refuses them. I nested them by hand. That is a
small defect in `--dump`, for its owner.)

It never fires on the head; a −40 °C diesel at 50 kPa is not expected to.

- **Standing, key on.** The tally grows about 7 g/s, and its burned share climbs from 0.41 to 0.89.
- **Cranking.** The tally grows about 1 kg/s per cylinder. **The cylinder's own mass jumps 35 to 350 times**:
  `cyl[0].m` runs 0.026 to 0.26 kg, against the 0.00075 kg that 5 L holds at 50 kPa and −40 °C.

That is mass being made at the port at this corner, and the tally only takes its share.

**Under the cap (section 4), it is worse.** The cylinder holds 0.15 kg while it stands, about 2 MPa in 5 L, and with
a starter given (`ecu.starter` 1) the crank cannot turn at all.

The mass being made is the larger fault, and a cap on the tally does not reach it. It needs finding before a cap. My
guess is the port's pressure (`ppI = outside + 2 bI + zI qIa`) at 50 kPa, which I have not traced.

## 4. What it should be: a cap at what the runner holds, measured

The probe caps the tally at the cylinder's share of its runner: `len × area / (cylinders on the port)`, filled at
the port's pressure and the tally's own temperature. For the default build that is 0.87 L (a 0.3 m runner of 29 cm²,
against a 0.72 L cylinder). The cap is applied every sample, and the excess is dropped, as gone on up the intake.

**What it fixes.** With the cap, 0.5 g, 2 g and 20 g written by hand all start exactly as 0.5 g does.

**What it changes, census:** 223 of 306 builds move (hash and end speed), on one binary:

| change in end speed | builds |
|---|---|
| 10 % or more | 39 |
| 2 to 10 % | 38 |
| 0.5 to 2 % | 41 |
| under 0.5 % | 105 |

The largest: x025-two-stroke-rotary-silent +80 %, parts/cams/pickup-diesel-67-inline-six +14.5 %, cams/dohc-vvt
+12.8 %, boost/roots-v8 +12.2 %. The default build and every parts/cars build on it move +10.8 % at idle. The
reference's engines move −5.2 to +3.3 %.

**Why it binds in normal running.** At idle, the gas pushed back during overlap is hot (1000 K and more) and the
manifold's pressure is low, so the runner holds only about 40 to 120 µg of it, against a tally of up to 57 µg. A
plain cap drops the overflow, so the cylinder draws fresh air instead. The residual falls and the idle rises. In a
real engine that overflow goes on into the plenum, where it is shared and largely drawn in again.

**So the plain cap is not a bookkeeping change. It changes the idle of most shipped builds,** and the physical
answer is in between.

## 5. What I would propose (judgement, for the lead's ruling; nothing filed)

1. **Find the mass made at corner 133 first** (section 3). It is the larger fault, the tally's 187 kg follows from it,
   and a cap makes that corner worse.
2. **Cap the tally at the runner's contents, but send the overflow to the plenum** as a burned-gas share, drawn by
   every cylinder in proportion to its draw. Do not drop it. Under that form, idle's hot overflow is drawn in again,
   so the census should move far less than the plain cap's 223. A standing or cranked leak spreads over the plenum
   and goes out with what the throttle passes. That is a model change, the plenum's composition, in a window of its
   own and with its census.
3. **Not the plain cap.** It would change most shipped builds' idle by up to 11 % (and one finding by 80 %) to cure a
   state that no person's build reached in section 2.

## 6. Where corner 133's mass is made: the rotary's shared port (the lead's (a) of 04:23; measured 24 Dec, no patch)

All on the tip, sim `108c8099`, builds `bc7f18e0`, one binary. Variants are scratch sims swapped in by `TEE_CORE_SIM`.
The figure is the most gas any face holds while cranking for 3 s, over what its swept volume holds at the outside's
pressure and temperature. A piston engine reads about 1.0 to 1.1.

**The smallest build that makes it.** The fuzz's own `tee-fuzz --seed 133 --corners --reduce` cuts 620 fields to four,
all else at its default:
- `engine.layout` 16, the two-rotor rotary;
- `valve.model` 1;
- `valve.exKind` 1;
- `valve.freeExClose` 0.

The cold, the altitude, the size, the diesel and conserve 1 are not needed (each put back alone still reads 23 to 130).
On the default build those four read **25.85**. `freeExClose` back at 370 reads 0.99; without free exhaust, 1.47. The
same timing on the V8 reads 1.11. S1: a legal timing ("closes at 0" is "closes next cycle", 130 to 720), so no clamp.

**What the timing makes of the rotary.** Each face's exhaust stands open from 195 to 1080 degrees of its 1080, and its
intake from 558 to 864. So the whole intake event sits inside the exhaust event: every face breathing in is an open
pipe from its intake straight to its exhaust. Faces 0 to 2 share port 0 and faces 3 to 5 port 1. The two rotors' ports
meet at the plenum and at the collector.

**The balance, face by face** (cranking, every 25 control steps). Each face's own books add up: `m` moves only by its
valves' flows (`Cylinder::stepAreas`, mNew = m − (mE + mI + mLk) dt). What does not add up is what the flows are drawn
from. Within 75 control steps (25 ms), faces 1 to 5 go from 0.1 MPa to between 0.6 and 2.8 MPa, and their gas from
0.0029 to 0.085 kg. Face 2 passes 24 kg/s out by its exhaust and 23 kg/s in by its intake; face 4 passes 19 kg/s the
other way. The ducts are acoustic: they keep waves, not mass. So gas drawn from a duct at an MPa wave is gas nobody
supplied.

**The line, by measure.** `Engine`'s per-sample solve, where faces share a port, around `engine.fm:2045`. Each face's
trial flow (`exhaustFlowArea`, `intakeFlowArea`) is taken from the port's wave as if the face were alone. Then each face
is solved with the wave shifted by half of the others' trial flows: `bE += 0.5 z (eShare - qE0)`, and the same for `bI`.
The factor decides the made mass:

| the shift's factor | the four fields | the plain rotary (layout 16) | `archetypes/rotary-twin-13` |
|---|---|---|---|
| 0 (each face alone) | 1.87 | 1.09 | 0.53 |
| 0.5 (today) | 25.85 | 1.47 | not measured |
| 1.0 (every other face's flow) | 99.48 | 4.50 | 0.50 |

So the explicit share estimate feeds back. Two faces open on one port in opposite directions each see the other's
first guess, and the more it is weighted, the more gas the waves are made to give. Even the plain rotary holds more
than its swept volume today (1.47 against 1.09). That fits S1's count: the largest tallies on any shipped build are on
the rotaries (2.9 g on x029, 2.8 g on engines/rotary-3).

**What it should be** (judgement, for the lead; nothing written). The faces on one port should be solved together, so
that the port's pressure and every face's flow agree within the sample. With the wave `b` and impedance `z`, the
port's pressure is `2b + z·Σq`, and each face's `q` is its valve's flow at that pressure. That is one equation in one
unknown per port, solved by a few steps of a bisection or a damped Newton on the port's pressure, in place of the
one-shot half-shift. Measure first, in its own window, with a census: every rotary's sound moves.
- The balance case the lead asks for: over a cycle, every face's gas in equals out plus held, to a stated share,
  standing, cranking and running, on the shipped rotaries and the four-field build.
- Then the tally's cap (section 4's (b)) over a solver that no longer makes gas.

**Not yet measured:** the joint solve itself; the census of the factor (which rotaries move, by how much); and whether
a piston engine's ports (one cylinder each) see anything of this. They take no share, so they should not.

## 7. The shared-port solve: the line and the predictions, before code (24 Dec, the lead's rulings of 12:07 and 12:27)

**Who runs a shared port:** only rotaries. Every piston layout has one port a cylinder (`layouts.fm`: `ports = n`;
a custom engine `lay.ports = geo.n`), so `np < lay.n` holds only for layout 16 and a custom rotary.

**The reference runs the same half-shift**, word for word (`sim/ref/engine.fm`, around line 1745). `ref.null` holds
ours to it to the bit on every layout, so the joint solve is taken only where our simulator leaves the reference's
path. The exact switch is named here before it is written. **For the owner:** the original's rotary makes this gas
too, and it is left as it is.

**N3's row** (`n3-air-conditioner.md`): the pedal lifted after full throttle at 1100 rpm on the dyno, the tip
(sim 108c8099) against the half-shift's factor set to 0 in scratch. Two of N3's builds, means over 0.5 s:

| build | full throttle: torque, plenum | lifted, 1 to 3 s after: torque, plenum |
|---|---|---|
| `engines/ref-16-rotary-2`, the tip | 459 N m, 101 kPa | 988 to 1024 N m, 183 to 188 kPa (no blower) |
| the same, factor 0 | 642 N m, 101 kPa | 68 to 81 N m, 47 kPa |
| `engines/rotary-4`, the tip | 915 N m, 101 kPa | 3107 to 3295 N m, 277 to 279 kPa |
| the same, factor 0 | 1165 N m, 100 kPa | 102 to 136 N m, 46 to 47 kPa |
| `v8` (no shared port) | 764 N m, 101 kPa | 602 N m, 93 kPa, the same to the bit on both |

So N3's rise **is the same fault**: the made gas lifts the manifold over the ambient with no blower. With the factor at
0 the rise is gone and the manifold falls under the ambient, as an unblown engine's does. The full-throttle torque
moves too, by 30 % on ref-16 and 27 % on rotary-4. N3 runs `ref-16-rotary-2` on its own geometry, so that build is on
our path, not the reference's. The by-file list for P comes with the switch.

**Predictions for the joint solve, recorded:**
- the four-field build: from 25.85 to under 2;
- the plain reference rotary: 1.47, unchanged to the bit;
- N3's row: no rise; the manifold at or under the ambient after the lift; the torque near the factor-0 figures and
  not above them;
- the shipped rotaries on our path: their idle, torque and level move by amounts not guessed, the barely-idling ones
  most (H2 holds their `idleTrim`);
- the cost: +20 to 60 % of instructions a sample on rotary-3 and rotary-4, and 0 % on every piston build, counted by
  cachegrind;
- P's tables: every shipped rotary on our path has values to re-bake, not only keys.

**Cases with it:**
- the balance: over a cycle, in = out + held, standing, cranking and running;
- N3's row as a default-tier row: an unblown rotary's manifold never over the ambient by more than a wave's swing, at
  the lift and at idle;
- `ref.*` whole.

## 8. The switch, and which shipped rotaries are on which path (24 Dec, from the source; tip sim `108c8099`, builds `bc7f18e0`)

**Where the half-shift runs.** `Engine::sampleTick`, `engine.fm`:2041 to 2074. It runs under `np < lay.n`, where
`np = lay.ports`. That holds only for:
- table layout 16 (`core/layouts.fm`:116 to 124: six faces on two ports);
- a custom rotary (`engine.fm`:1295: `lay.ports = geo.rotary`).

**The switch, named before it is written.** The joint solve is taken where the engine is off the reference's path:

    joint = customUse != 0 || any modelUse[0..10] != 0

`modelUse` is the 11 model switches as `applyModels()` (`engine.fm`:2514) applies them: `valve.model`,
`intake.model`, `boost.model`, `exhaust.model`, `fuel.model`, `ecu.model`, `car.model`, `voices.model`,
`engine.wallHeat`, `sound.model` and `engine.cycle`. With `joint` 0 the half-shift stays, word for word as
`sim/ref/engine.fm` has it.
- It is one flag, set in `applyModels()` beside `physicalCylinder()` and read by the solve. It is not a Spec field, and
  nothing is added for a test.
- Under `joint` 0 only table layout 16 shares a port: custom off, every model at the reference's. That is the path
  `null: every layout, a wild cam, free revs` holds to the bit, so the null cannot move.
- A model switched on while a table rotary runs changes the solve from that sample on, as the model's own fade
  already changes the engine.

**Which shipped files are on which path** (every `content/builds` file that is or carries a rotary):

| file | custom | models on | path |
|---|---|---|---|
| `archetypes/rotary-twin-13` | yes, 2 rotors | all 11 | joint |
| `archetypes/rotary-twin-na-side-port` | yes, 2 rotors | all 11 | joint |
| `engines/ref-16-rotary-2` | yes (its layout says 16; its geometry is custom) | none | joint |
| `engines/rotary-3` | yes, 3 rotors | none | joint |
| `engines/rotary-4` | yes, 4 rotors | none | joint |
| `combo/findings/x025-two-stroke-rotary-silent` | yes, 1 rotor | car, cycle | joint |
| `combo/findings/x029-rotary-tiny-primary` | yes, 1 rotor | exhaust | joint |
| `parts/engines/rotary-twin-13`, `parts/engines/rotary-twin-na-side-port` | yes, 2 rotors | 7 | joint |
| `parts/cars/light-coupe-rotary`, `parts/tunes/rotary-twin-*`, `parts/turbos/rotary-twin-13` | no engine of their own | | as the engine they join |

So **every shipped rotary moves**; none stays on the reference's path. On the reference's path are only the table
rotary the null builds (layout 16 over `default`) and fuzz corners reduced to layout 16 with every model 0. The
four-field corner (layout 16, `valve.model` 1, ...) is on the joint path through `valve.model`.

**For P:** `archetypes/data/bake-maps.json` holds tables for `rotary-twin-13` and `rotary-twin-na-side-port`. Both are
on the joint path, so their values re-bake, not only their keys. No piston build changes path: a piston engine has
one port per cylinder, so `np < lay.n` is false and the solve does not run.
