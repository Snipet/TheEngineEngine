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

## 9. THE JOINT SOLVE, WRITTEN AND MEASURED (31 Dec, 10:48 to 12:00 UTC, on the owner's word in N1's session)

**SUPERSEDED BY SECTION 10 in its switch, and so in every figure of the three bare rotaries and in their idles.** The law, the
two archetypes' tables and the road there stand.

`docs/handoffs/patches/n1-shared-port.patch`, sha256 `15410c8ff0b3158d146bf1f931c27d01e022dedb6617b31c8edd8acc134cdf1a`,
over the branch at 40a341b6 (`sim` 4426ef63, 1d41b0ad's). With it: `sim` a9719a8f, `tests` fe893288, the tree fd4a8871. **NOT
LANDED: the owner sees the table first, and it goes in a `sim` window, with P's re-bake of the two rotary archetypes.**

**In short:**
- The gas made at the port is gone (26.3 to 1.16 on the four-field build).
- **The two rotaries a person meets keep their torque (within 0.6 %), which already sits on the real engines'.** Lifted at
  speed they made gas too, up to 15 times what the throttle passed: that is gone as well.
- **Left alone at idle for 60 s, two of the five rotaries stop today; none does with it.**
- The three bare reference rotaries move by -36 to +39 % in torque. They run the simple intake, which makes gas of its
  own on any engine, the V8 included: a separate fault, not mended here.

### The law

A port has one pressure: the arriving wave's `b`, and the wave its faces' summed flow Q makes, `rest + z G(Q) Q` (G the simple
wave's gain, on the sum the pipe is given). Each face passes what its valve lets through at that pressure. Every face's
flow falls as the pressure rises, so `Q - sum(q(Q))` rises with Q and has one root, between 0 and the sum at rest: a secant
from the last sample's, kept in its bracket. The half-shift's 0.5 is right algebra; its fault is being applied once,
to flows guessed alone. The switch is section 8's, as named.

Two things go with it, both only on a shared port:
- **The intake's floor is 1 kPa, not 8.** The valve's solve never lets the runner's pressure read under 8 kPa. Over a
  runner that has less, a face draws gas at 8 kPa that the runner does not hold. The passes keep their 8 kPa on every
  other engine.
- **A face's flow is held at what brings it to the port's pressure within the sample,** stricter than `holdTo`'s bound, which
  leans on the pipe's answer to one face alone. It is not counted in `valveHeld` (G agrees), which stays 0 on rotaries.

### The two shipped rotaries beside the real ones

Held at full pedal 8 s, warm, the mean of the next 1 s; one run a cell; on today's tables, not re-baked. The real
figures and where each was read: `n1-rotary-sources.md`.

| build | rpm | today | with the patch | the real engine |
|---|---|---|---|---|
| `rotary-twin-13` | 5000 | 296.9 N m | 296.7 | 13B-REW: 294 N m at 5000 |
| | 6500 | 182.4 kW | 183.0 | 178 to 195 kW at 6500, by market |
| `rotary-twin-na-side-port` | 5500 | 221.1 N m | 221.0 | RENESIS, lower tune: 211 N m at 5500 |
| | 7500 | 223.8 N m | 223.1 | 216 N m at 7500 |
| | 8500 | 199.6 kW | 199.4 | 250 hp (some 186 kW) at 8500 |

Over all ten speeds held the most either moves is 0.6 %, and its level 0.4 dB.

**Lifted from full pedal, the gas in, g/s** (the mean of 2 s, 9 s after the lift):

| build | rpm | through the throttle | in at the valves, today | with the patch |
|---|---|---|---|---|
| `rotary-twin-13` | 2000; 3500 | 0.31 | 0.31; 0.30 | 0.29; 0.33 |
| | 5500; 7500 | 0.31 | **1.25; 3.78** | 0.30; 0.30 |
| `rotary-twin-na-side-port` | 2000; 3500 | 0.31 | 0.29; **1.52** | 0.29; 0.27 |
| | 5500; 7500 | 0.31 | **2.74; 4.65** | 0.32; 0.33 |

### Idle, 60 s left alone (the lead's 11:23, for H2)

| build | today | with the patch |
|---|---|---|
| `rotary-twin-13` | 920 to 1057 rpm | 916 to 1058 |
| `rotary-twin-na-side-port` | 907 to 1057 | 906 to 1057 |
| `ref-16-rotary-2` | 58 to 2317, **stops after 52.1 s** | 848 to 2164, runs |
| `rotary-3` | 319 to 1468, sd 95 | 1111 to 1212, sd 26 |
| `rotary-4` | 68 to 1998, **stops after 10.5 s** | 858 to 1622, sd 128, runs |

So the shared port fed that swing. `ref-16` still hunts by some 1300 rpm, and `rotary-4` by some 760: H2's to read on this tree. One
run a cell.

### The three bare reference rotaries

Default fields, and chambers of 2880 cc, over four times a real one's: only torque a litre (one chamber a rotor) can
stand beside an engine, and loosely.

| build | rpm | today | with the patch | a litre | loosely beside |
|---|---|---|---|---|---|
| `ref-16-rotary-2` | 2500; 4000; 5500 | 863; 906; 1042 N m | 1003; 860; 1255 | | |
| | 7500 | 1231 | 1168 | 214 to 203 | RENESIS 165 at 7500 |
| | 8500 | 1425 | **919 (-36 %)** | 247 to 159 | |
| `rotary-3` | 3000; 5000 | 1429; 1570 | 1725; **2186 (+39 %)** | 182 to 253 at 5000 | (the 20B is turbocharged) |
| `rotary-4` | 3000; 5000 | 2155; 2058 | 2467; **2827 (+37 %)** | 179 to 245 at 5000 | R26B 232 at 6500, a race engine |

- **At 5000 rpm two of them now make more a litre than a race engine. I do not call that right.**
- From 6500 rpm `rotary-3` and `rotary-4` are past their limiter, today and with the patch, so neither can be read at the R26B's
  own speeds.

**N3's lift row is not cured on them, and the simple intake is why.** The pedal up at 1100 rpm:

| build | today | with the patch | with the patch, walls and `intake.model` 1 |
|---|---|---|---|
| `ref-16-rotary-2` | 950 N m, 180 kPa | 465, 101 | -31, 41 |
| `rotary-3` | -128, 19 | **402, 87: worse** | -113, 21 |
| `rotary-4` | -208, 8 | **412, 90: worse** | -142, 22 |

- With the patch 0.21 g/s comes in by the throttle of `ref-16` and 81 goes in at its valves. **The plain `v8` does it with no
  shared port: 9.8 and 34.8.**
- With `engine.wallHeat` 1 and `intake.model` 1 the books close within 4 % on the four of them (`v8`: 13.6 and 13.7). With the walls alone they do
  not. So it is the simple intake (`intake.model` 0, the reference's). I have not traced which of its lines.
- Sections 6 and 7 were wrong to give the whole of N3's rise to the port.

### The checks

- **The census** (`[.simhash]` with the parts, 305 files): exactly the nine that hold a rotary move, section 8's list. The other 296 are the
  same to the bit.
- **The null:** `tee-tests "[null]"`, 10 of 10.
- **The suites, without the nightlies:** intake (5 cases), valvetrain (46), core (126) and its idle's (18) green. Exhaust: 49 of
  50, the one red being the case restated below; its `[valve]` cases green after. **The whole default tier has not been run.**
- **The cost** (processor time, 20 s at full load, three runs, a busy machine): `rotary-twin-13` +10 to +15 %, `rotary-4` +30 to +55 %
  between two sets, other engines none; no instruction count was made. 5.6 to 8.6 evaluations a solve; none ran out in any run.

**The cases:**
- `tests/sim/core/SharedPortTest.cpp`, four, all red on today's `sim`: the four-field build cranked (26.3, for under 2); an unblown rotary's manifold
  after a lift (177 kPa, for under 111); a shipped rotary lifted at speed (2.74 g/s, for 0.31); and the switch, red
  there only because the counters it reads do not exist.
- `ValveTest.cpp`, G's case on the hold's cycles, restated with G's agreement: from the rotary twin, where the hold no longer
  acts, to the twin-turbo six at 3500 rpm (9 samples in 8 cycles; 8 in 8 at 3400 and 3600). G's first choice, the
  V8's top point, read 0 held, on the plain V8 and on the flat-plane 4.5.

### Predictions against results (`data/n1-shared-port/predictions.txt`, each written before its run)

- **Right:** the four-field build under 2; the reference's rotary to the bit; no manifold over the ambient; the cost's
  range; the 1 kPa floor closing the books; all five idles running.
- **Wrong:** the torque near the factor-0 figures (499 N m for 642; 943 for 1165); the lift's fall to 70 to 140 N m on the
  bare builds; the bare builds "0 to 15 % up"; the walls alone closing the books; and twice the hold as the cause.

**The road there, so nobody walks it again.** The first form kept the 8 kPa floor and passed every case I had. Its lift had
been read at 1100 rpm only. At speed it made four to over forty times the gas today's code does, on the shipped rotaries.
G's case, red for another reason, led there.

**Not done:** P's re-bake; the default tier; the fuzz's corner 133 whole (its four fields only); anyone's ears; a second hand.

**For the lead:** (1) a reader; (2) whether the three bare builds take `intake.model` 1 (content: they would sound different);
(3) who takes the simple intake's made gas, off the reference's path; (4) the 8 kPa floor on every other engine: a
piston engine lifted at speed may do the same, not measured.

## 10. (superseded by 12) REFILED: ONLY WITH THE FULLER INTAKE (31 Dec, 12:05 to 12:30 UTC; the lead's ruling of 12:05)

**`docs/handoffs/patches/n1-shared-port-2.patch`**, sha256 `535fb2d8fa0a5bf557db1015ffb2727310f9318a107677e041ecd9a42d0222b8`,
replaces 15410c8f (and 7656c3dc, the same but for one line of a test). **It waits for H2's
rotaries' idle (the lead, 12:30).** Over the same base (`sim` 4426ef63): `sim` 852d0395, `tests` ab14a4a9, the tree 8db1d844. **NOT LANDED.** The law is
section 9's, line for line. Only the switch changed: `np < lay.n && modelUse[1] != 0`, `intake.model` 1 and nothing else.

### The lead's question: is the simple intake's gas the original's own? YES

- **By reading:** the plenum's lines in `sim/ref/engine.fm` (2024 to 2049) are ours in `intake.fm` (293 to 317), but for the outside's
  pressure written as a number. The null holds our V8 to the original's to the bit.
- **By measure,** on a scratch copy of `sim/ref` with two counters, the speed pinned and the plate shut (`sim/ref` itself is untouched;
  `probes/n1-shared-port/ref-counters.diff.txt`), the mean of 2 s, 6 s after the lift:

| the original's | rpm | the manifold | through the throttle | in at the valves |
|---|---|---|---|---|
| preset V8 | 1100 | 92.9 kPa | 35.8 g/s | **55.1** |
| preset V8 | 3000 | 34.8 | 21.2 | **52.8** |
| layout 12 and 5, defaults | 3000 | 16.7; 16.6 | 18.0 | 21.9; 22.2 |
| **layout 16, its rotary** | 1100 | **175.9** | -1.6 | **146** |
| | 3000 | **390** | -124 | **941** |

So N3's rise on `ref-16-rotary-2` (180 kPa) is the original's own behaviour, and `intake.model` 0 stays as it is.
(Its idle valve stood elsewhere than ours at 1100, so the V8's figures are not to be set against ours one to one.)

### The nine, before and after

| file | what it is | torque, today and with it | idle, 60 s alone |
|---|---|---|---|
| `archetypes/rotary-twin-13` | Rotary twin | 296.9 and 296.7 N m at 5000; all within 0.6 % | 920 to 1057 and 916 to 1058 rpm |
| `archetypes/rotary-twin-na-side-port` | Rotary twin, side ports | 223.8 and 223.1 at 7500; within 0.4 % | 907 to 1057 and 906 to 1057 |
| `parts/engines/rotary-twin-13` | its engine alone | 285.1 and 285.7 at 3000; 271.7 and 271.8 at 5000 | 1045 to 1182 and 1044 to 1179 |
| `parts/engines/rotary-twin-na-side-port` | its engine alone | 181.9 and 182.3; 201.7 and 201.8 | 914 to 1089 and 910 to 1087 |
| `engines/ref-16-rotary-2`, `rotary-3`, `rotary-4` | two, three, four bare rotors | **the same to the bit** | the same: two of them still stop |
| `combo/findings/x025`, `x029` | the fuzz's reduced finds | **the same to the bit** | the same |

- The real engines beside the first two: section 9. Both lifted at speed take in what their throttle passes, as there.
- `x025` and `x029` are why the switch is the intake's alone and not "any package on": with that form they rose 13 to 24 % in torque (`x025` 447 to 553
  N m at 5000, 192 a litre over the RENESIS's 165).

### What the narrow switch gives up, and what it costs

- **`rotary-4` and `ref-16` still stop by themselves at idle.** The first filing cured that. It is H2's card again.
- **The fuzz's corner 133 on the simple intake is as it was** (26.3). On `intake.model` 1 it reads 24.7 today and is under 2 with the patch.
- **A REGRESSION, on no shipped file: `rotary-4` given `intake.model` 1 and the walls idles roughly today and STALLS with the patch,** some 5 s after
  the start. Today it hunts between 744 and 1056 rpm (355 to 1396 over 60 s), its chambers some three quarters burned gas; with the patch the swing
  grows (407 to 1234) until it stops. `rotary-3` the same way runs the 60 s, wider (sd 130 for 26); on `intake.model` 1 alone both run the
  60 s today (540 to 1002; 184 to 1746 rpm), and with the patch `rotary-3` stops after 32 s and `rotary-4` within its first seconds. A person can build these.

### So `rotary-3` and `rotary-4` are NOT offered `intake.model` 1 yet

Their torque becomes one to believe, but not their idle. With the patch, at 5000 rpm (R26B 232 a litre, a race engine; RENESIS 165):

| build | today, as shipped | with `intake.model` 1 | with the walls too |
|---|---|---|---|
| `rotary-3` | 1570 N m, 182 a litre | 1442, 167; **stops after 32 s** | 1169, 135; idles, 433 to 1247 rpm |
| `rotary-4` | 2058, 179 | 1701, 148; **stalls** | 1470, 128; **stalls** |

It wants the idle first (H2), on this tree.

### The checks

- **The census** (305 files with the parts): the two archetypes and their two engine parts move; the other 301 are the same to the bit.
- **The null:** 10 of 10. **The suites, without the nightlies:** intake 5, valvetrain 46, core 125 and its idle's 18, exhaust 50: all green.
- **The whole default tier** (`ctest -LE nightly -j4`, 12:35 to 12:54 UTC, built without errors): 1102 of 1104. The two red are the shipped tables found
  stale, as predicted: `host.sim.bakes` (five cases at `knockLimitCurrent`) and `ui.build` (its two bake checks, waiting for a bake). They wait for P's.
- **Economy's rate** (48 kHz inside; VER-S's ask of 13:41, where the hold is tighter), against today's code at the same rate, one run a cell,
  `data/n1-shared-port/economy.txt`: torque 299.4 and 300.7 N m (`rotary-twin-13`, 5000), 221.1 and 221.4 (the side-port, 5500). Lifted at 2000, 5500 and
  7500 the two take in 0.22 to 0.32 g/s for 0.31 through the throttle, where today they take 0.28 to 4.71. `rotary-twin-13` idles as today over 60 s;
  the side-port's idle was not run there. No solve ran out.
- **Read by a second hand:** VER-S, GO as code (13:41, `ver-s.md`, a probe of its own); G, GO on the `ValveTest.cpp` hunk.
- **The nightlies** (`ctest -L nightly -j4`, 12:58 to 14:48 UTC, tree 8db1d844): 246 of 270 green, 24 red. **None of the red is this patch's:**
  - **21 combination entries** (the 16 shards of the triples, and five more), 53 failed rows, all on piston engines. Run again on today's `sim`
    (4426ef63, bound over the tree's in a mount of its own; 14:52 to 15:27): the same 21 red, and all 2002 rows the same to the last printed digit, the
    53 with them (`data/n1-shared-port/nightly-combo-rows.txt`). What makes them red is the old judge: the table below.
  - **`ui.build.overprint.near.pictures`** (`rotary-twin-13`, one frame with a point on the map and no name) and **`ui.frame.text.over.1.pictures`**
    (the pickup's V6): the same words on today's `sim`. These programs do not read `TEE_SIM_DIR`: a first run by it was the patch again, and was thrown away.
  - **`ui.build.reverse`**: three checks, all in `BakeTablesTests.cpp`, of tables waiting for a bake, as in `ui.build`. It waits for P's. Not run on today's `sim`.
- **What lies beneath the patch, and why its night has 24 red where the round's has 1** (the lead's three questions, 15:28):

| question | answer |
|---|---|
| the base | commit 40a341b6 of the branch: 1d41b0ad (the last window, baked) and pages only after it. `sim` 4426ef63, `tests` b22709b0, `ui` 16b249c7. **No patch of the next window is under it**: the list is empty |
| `x-judge-copies` (v4, 35986ce1) and `x-combo-lock` | **not under it.** The old judge: one draw of a row, against five copies of the reference |
| the 53 failed rows | **none new.** 1d41b0ad's own soak printed the same count on the same `sim`: 21 entries, 2002 rows, 53 failed (`integration-queue.md`, "THE REDS"). That soak was red, not green; what was green on this `sim` is X's night under v4 |
| the 53 under v4, `sim` 4426ef63 (X's window night) | **53 of 53 pass.** 8 are NEAR rows; 31 are inside v4's bound on the first draw; the other 22 are over it there and pass (over the copies, or held by a record, as the flat-plane's by X-055). Row by row: `data/n1-shared-port/nightly-rows-under-v4.txt` |
| `overprint.near` (`rotary-twin-13`) and `text.over.1` (the pickup's V6) | no patch beneath makes them: both are in 1d41b0ad's soak. The round MENDS them: **`iex-air-named` bda796a9** (db61c864) and **`fp-tune-notice` 27469fce** (e8dcd81b). Those two alone laid on this tree, built: both entries green (27.0 and 88.1 s) |

  With v4 under it the patch's night is not run. By the rows it should be X's: the patch moves no row of these 21 entries.
- **Not run:** the fuzz outside the nightlies. P's bake not made. Nobody has listened. The cost is section 9's, on the two twins.

**The cases:** the lift on `ref-16` is taken out of `SharedPortTest.cpp` (it is not cured, and is the original's); the three left are all red on today's `sim`
(24.7 for under 2; 2.74 g/s for 0.31; the switch by its missing counters). 
G's `ValveTest.cpp` case now stands on the unblown V12 at 4450 rpm, on G's word that the turbo window will move the six: 8 samples in 8
cycles (7 in 7 at 4350, 13 in 12 at 4550). **Red on the first filing's counter, run:** 1 cycle at 4450. At 4350 and 4550 that counter reads 2 and 4, which
the old bound of a quarter would let pass, so the bound is a half: run again
under it, the first counter is red at all three. At least 4 samples must be held for it to judge (G's ask; G: GO on the hunk).

## 11. The bare rotaries' idle on `intake.model` 1: the misfire's edge (31 Dec, H2's question of 16:35)

**H2 asked** whether the second form makes `rotary-4` swing at idle, or whether it is the engine's own. **The patch brings it about, on that switch alone, and it is not a fault found in the solve:**
the exhaust port solved with its faces (11.1) leaves 0.09 to 0.15 more burned gas in the charge at the same air (700 to 1100 rpm), and that stands on the edge where the simulator's charges stop burning
(`Combustion`'s dilution toll: half burns at 0.62 for a rotary, a width of 0.035). As the builds ship (`intake.model` 0) nothing of this is read.

`rotary-4`, `intake.model` 1, valve and spark pinned, one run a row; the share is of the charge at intake closing:

| held by the dyno | air, valve; throttle | burned share, today | with the patch | of the charge burns, today | with the patch |
|---|---|---|---|---|---|
| 700 rpm, valve 0.4 | 19.7 g/s | 0.467 | 0.589 | 0.99 | 0.70 (sd 0.11) |
| 700, 0.6 | 29.3 | 0.413 | 0.547 | 1.00 | 0.89 |
| 900, 0.4 | 19.7 | 0.456 | 0.582 (sd 0.10) | 0.99 | 0.65; **22 % of the charges hardly burn** |
| 900, 0.6 | 29.3 | 0.390 | 0.537 | 1.00 | 0.80; 8 % hardly burn |

- **Not gas made or lost:** air in at the valves is the throttle's within 3 % at every speed, on both. **Not the step:** 48 kHz inside reads the same within 0.006.
- **It does not want more valve for its torque:** at 700 rpm and 0.4 it makes 27 N m, today's 3. It wants 0.6 only to keep off the edge.
- **Let go from 700 rpm at a pinned valve**, 20 s: at 0.3 to 0.5 it stops (today's lives, 0.4 to 0.7); at 0.55 it swings 561 to 1506.
- **Two things swing it, by a switch each:** *the misfires:* with the toll out of reach it stands at 991 to 1087 at 0.5, where it stopped (at 0.4 it still swings, 148 to 1658: not explained).
  *The overrun's fuel cut:* at 0.6 and over the pinned valve carries it past idle + 700, where the cut comes in (33 to 60 % of the time). So H2's swings at 0.60 and 0.70 are partly the cut's.
  With the cut held off, 1.0 stands at 1763 to 1801; 0.6 still swings, 1023 to 1338.
- **`rotary-3`** the same, less: 0.555 for 0.412 at 700 and 0.4; free at 0.4 it swings 635 to 1116, at 0.5 it is steady.

**Not known:** whether a real four-rotor with such ports holds 0.55 to 0.6 at 700 rpm. No measured figure is in hand. One thing in the model bears on it: gas a face pushes back into
the port waits for THAT face, where a real port gives it to the next face to open. That and the toll's 0.62 want a source before either is touched; neither is touched here.

**So:** `rotary-3` and `rotary-4` stay on `intake.model` 0, as section 10 has it, and the patch does not wait on this for what ships.
**Predictions:** wrong on five (that today's makes gas at idle; that torque rises with speed; that a wide valve is steadier; that with the cut off 0.7 stands still; that with the toll away 0.4 and 0.6 do); right on the burned share, the step and the cut. `data/n1-shared-port/idle-by-firing.txt`, `predictions.txt`; `probes/n1-shared-port/turns*`.
**Seen beside it, not new:** `rotary-4` on `intake.model` 0 held at 700 rpm with the valve pinned at 0.4 makes 2869 N m: the original's intake making gas (section 10).

### 11.1 It is the EXHAUST's half of the solve, and the intake's half alone does the work (17:20 to 17:32; a proposal, nothing refiled)

H2's new cases are red on this patch in every `intake.model` 1 row (`rotary-3`, `rotary-4`, `ref-16`; all `intake.model` 0 rows green). So each side was solved alone (`data/n1-shared-port/sides.txt`):

| | today | both sides (as filed) | the intake alone | the exhaust alone |
|---|---|---|---|---|
| `rotary-4`, 700 rpm, valve 0.4: burned share | 0.467 | 0.589 | **0.475** | 0.583 |
| 900 rpm, 0.4 | 0.456 | 0.582 | **0.458** | 0.572 |
| lifted at speed, in at the valves for the throttle's, g/s: `rotary-twin-13` at 7500 | 3.78 for 0.31 | 0.30 | **0.30** | 4.05 |
| the side-port twin at 7500 | 4.65 for 0.31 | 0.33 | **0.33** | 4.66 |
| `rotary-4` at 5000, `intake.model` 1 | 63.7 for 0.63 | 11.31 for 11.27 | **0.66 for 0.63** | 29.9 for 0.63 |
| full load, N m: `ref-16`; `rotary-3`; `rotary-4` at 5000, the same | 850; 1316; 1551 | 906; 1443; 1701 | **906; 1443; 1709** | 853; 1318; 1551 |
| free idle 60 s there, `rotary-3` | 540 to 1002 | stops, 32 s | **577 to 976** | |
| `rotary-4` | 184 to 1746 | stops at once | stops, 35 s | |
| `ref-16` | 161 to 2073 | stops, 4 s | stops, 35 s | |
| **the cranked layout whose exhaust stays open across its intake** (`SharedPortTest`'s first case): most gas a face, under 2 | 24.7 | 1.15, green | **24.7, RED** | not run |

- **For the intake alone:** every cure on every shipped file, the same torque, and an idle nearly today's. The two shipped twins idle 60 s, 919 to 1058 and 905 to 1057. The null is green.
- **Against it:** that cranked layout goes on making gas, as today; no shipped build is it, a person can build it. And at the exhaust the half-shift stays, a guess where the filed form solves: the higher burned share may be the TRUER one. No measured share is in hand to say.
- `rotary-4` and `ref-16` on that switch still stop in the free run (today's hunt and live, 184 to 1746 and 161 to 2073). That is without H2's law; with it is H2's to run.
- **Section 11's words corrected by this:** "the port solved with its faces" there is the exhaust port. The store of pushed-back gas by port and not by face changes the mean share by 0.014 at the most: it is not the cause.
- **A first run of the two sides was wrong and is thrown away** (the old guesses overwrote the flow the solve had handed over); the table is the second.

**Proposal:** if H2's rows are green on the intake alone, refile with it, the exhaust's half and its case held back as a card until a source for the burned share is found. `probes/n1-shared-port/intake-alone-over-2.diff.txt`, over the filed patch, is a scratch form to try, not for landing. Not done: the census, the tiers, Economy's rate, the V12 case.

### 11.2 The lead's two roads (ruled 17:20, before 11.1 reached the lead)

- **(b) one store of pushed-back gas for the port, not for each face:** tried on the filed form, in scratch. The mean burned share moves by 0.014 at the most (700 rpm, valve 0.4: 0.588 for 0.589). It scatters less at 900 rpm
  (6 % of the charges hardly burn for 22) and still does not stand clear of the edge. **Not the cure.** Reckoned so before the run: what is pushed back comes back either way.
- **(a) a source for a real rotary's burned share at idle: NOT FOUND.** Four searches, titles and abstracts, read as the search gave them; no full text. What they say, in words and not figures:
  - at idle a rotary's residual fraction is high and its burning poor (the hydrogen and butanol idle studies: Int. J. Hydrogen Energy 2017, S0360319917329920; Fuel 2020, S0016236120326107);
  - the overlap of a side intake with a PERIPHERAL exhaust made the older Mazdas burn unsteadily at idle, and the RENESIS's side exhaust took the overlap out for that (Mazda, SAE 2004-01-1790 and SAE 950454, abstracts);
  - a peripheral intake overlaps more, and its dilution at idle can misfire (US 4513707, 4423711).
  - The paper most likely to hold a figure (Turner, SAE 2020-01-0280) refused the download (403). Yamamoto's book was not read.
- **What that allows:** a bare rotary with much overlap idling roughly is the right KIND of thing. It says nothing of 0.47 against 0.59, so neither the misfire's 0.62 nor the exhaust's half can be judged by it.
- **So the road left is 11.1's:** the intake alone, if H2's rows are green on it.

## 12. (superseded by 13) `n1-shared-port-3`: the intake alone (filed 31 Dec, 17:42; its runs below are going)

**`patches/n1-shared-port-3.patch`, sha256 `172216f1d99702b283279ad29dc98f4a4bdb106516b183da0a4866cf1e0f6ca6`** (18:04; first filed as 2d90b42a, f1f79c3d: `sim` the same, one check more in a test). It takes the place of `-2` (535fb2d8, commit 8a922993), whose file is removed.
Base `sim` 4426ef63; with it `sim` 94b2cc6f, `tests` b8f0ed79, tree e1517da0. It applies clean on the branch (`sim` d872f13f), where nothing was run.

**THE ORDER: it lands WITH H2's rotary file or AFTER it, never before.** Without H2's law `rotary-4` and `ref-16`, given `intake.model` 1, still stop after some 35 s (11.1).

**The ground** (the lead's test, 17:32: H2's rows green, both intakes, H2's law over it). H2's run, 17:41, on the scratch form, which this file matches to the bit on the 13 rotary builds of the census:

| `intake.model` 1, 30 s at 273 and 300 K | on `-2` | on this form |
|---|---|---|
| `ref-16` (900 asked) | 448 to 1418 | 850 to 982; 832 to 981 |
| `rotary-3` (700) | 518 to 880 | 655 to 765; 648 to 767 |
| `rotary-4` (700) | 256 to 1408 | 644 to 791; 630 to 790 |
| the key let go as it catches | `rotary-4` stops at 6 of 12 | none of 72 |

**What changed from `-2`:** the exhaust's faces keep the half-shift, on every intake. So `duct.fm`'s new function serves intakes only, and G's `ValveTest.cpp` case stays as it was (the rotary's holds are there again): that hunk is gone.

**What it leaves, said:** the cranked layout with its exhaust open across its intake makes gas as today, 24.7 times a face's swept volume for a bound of 2; no shipped build is it.
`SharedPortTest`'s first case holds that figure, KEPT IN THE TREE and marked `[!mayfail]`, with the reason beside it (as H6 and H7 are).

**CARD: the exhaust's half.** The code is in `-2` (8a922993). With it that case reads 1.15, and a bare rotary's idle on `intake.model` 1 holds 0.09 to 0.15 more burned gas and stalls. It waits for a measured burned share of a rotary
with port overlap at idle (Yamamoto's book; Turner, SAE 2020-01-0280, unread): that says whether the misfire's 0.62 is wrong, or the solve's exhaust.

**Runs** (on 2d90b42a, whose `sim` this is):
- **The default tier** (17:36 to 18:03): 1102 of 1104, no warning. The two red are the stale tables: `host.sim.bakes` (5, `knockLimitCurrent`) and `ui.build` (3, `BakeTablesTests.cpp`). They wait for P's bake.
- **The census:** 305 files; the two rotary archetypes and their two engine parts move, 301 to the bit.
- **Read again: G: GO** (18:04; `flowAt` is `flowConv`'s law; the rotary's hold case green, 46 samples in 40 cycles for 49 in 43). **VER-S: GO as code, with one check moved** (18:03): `nPortOut == 0` stood only in the case that may fail.
  Done in this refile: it stands in the lifted twin's too, green; with the solve cut to two steps that check is red.
- **Going since 18:04:** Economy's rate, then the nights. 
- **H2, on this `sim` put over its own stack** (18:05; `intake.model` 1, 253, 288 and 300 K, 25 s, one run each): `rotary-3`, `rotary-4`, `ref-16` and the two rotary cars, on the bench, in neutral, the air conditioner on, two blips: 75 runs, none stops.
  Idle: `rotary-3` 648 to 770, `rotary-4` 629 to 798 (700 asked), `ref-16` 833 to 1001 (900), the cars 784 to 814 (800). Its cases green on both intakes.
- **Economy's rate** (18:05): torque 300.7 N m (`rotary-twin-13`, 5000) and 221.0 (the side-port, 5500), today 299.4 and 221.1. Lifted at 2000, 5500 and 7500 the two take in 0.22 to 0.32 g/s for 0.31
  (today up to 4.71). 60 s of idle, both, within 3 rpm of today's at each end. No solve ran out.
- **`intake.model` 1 WITH THE WALLS, H2's law** (H2, 18:47; four airs, bench and drive, 60 s; with the key let go at the catch): 0 of 48 and 0 of 144 stop. `rotary-3` 666 to 745 (656 to 745 without this file), `ref-16` 889 to 912 (831 to 971).
  **`rotary-4` HUNTS WIDER: 277 to 1316 rpm, for 506 to 924 without this file.** (CORRECTED: "no shipped build has that pair" stood here and was wrong. The bare engines ship without it; the two rotary cars HAVE it, with the Maps ECU, and hold 784 to 814.)
  Measured here, valve and spark pinned: at 700 and 900 rpm it is as sound as today's (burned share 0.429 for 0.407 at 700, all of it burns). But the pair has pockets where charges die: at 600 rpm on a wide valve on both (35 % of them, 32 % today),
  and with this file one more at 1100 on a small valve (7 %; today none). So today's hunts already; with this file the swing has one more pocket to fall into. Read from held points: the swing itself was not traced.
- **Not run by anyone:** in gear; the whole tier with both files.

## 13. `n1-shared-port-4`: only over an emptied plenum (31 Dec, 18:50 to 20:06; the lead's ruling of 18:47)

**`patches/n1-shared-port-4.patch`, sha256 `2f02c89fa3a4ec9f54abdf9e33bdedc7982e05bed1805f90ad4023d5c5d0cf65`,** (21:05; filed before as 5384cbd2, 63c0e338, and b02f548f, 464e5996: the same engine to the bit on all 305 files) in the place of `-3` (172216f1, commit 9be35568, its file removed).
Base `sim` 4426ef63; with it `sim` cc5d0008, `tests` bfe834f4, tree 2442a1ff.

**One condition more than `-3`:** the joint solve acts with `intake.model` 1 AND LESS THAN 8 kPa IN THE PLENUM. The step's floor says that no runner has less than 8 kPa; over a plenum that has less it draws gas that is not there.
That was the fault; everywhere else there was none to cure, and there the half-shift stays, to the bit.

### Why `rotary-4` hunted wider: MY HALF'S OWN FAULT, not today's made visible

The lead's four figures, burned share at 700 rpm, valve 0.35: walls off 0.497 today, 0.504 with `-3`; walls on 0.407, 0.429. **So it is not the burned share at idle,** and not the walls' heat moving it.

- **What dies, and where:** near 1000 to 1300 rpm on a small valve, the plenum near 14 kPa (up to 40 % of the charges at 0.25 and 1200 rpm; today none). **The faces on one port rob each other:** 234 to 608 mg of gas a charge, where today's hold an even 408 to 412;
  up to 265 mg is pushed back by one face as the next takes it. The starved ones, filled up with burned gas (a share of 0.6 to 0.8), do not burn.
- **It is the solve itself:** not its floor (at 8 kPa the same), not the hold, not the step (the same at 48 kHz inside), not the store of pushed-back gas (one a port halves it).
- **(b) of the ruling is REFUTED:** with all burning stopped for 0.3 s at 20 points, today's tree burns evenly again at every one; `-3` falls back. Nor is today's idle held up by gas it makes (+0.1 % in 30 s).
- **Whether a real four-rotor's faces rob each other so, I do not know.** So this is no proof that the half-shift is right there; it is today's, and nobody has shown it wrong.

### How the condition was found

| the joint solve acts | lifts on all five rotaries | free idle under H2's law, both switches, 16 starts, 253 to 300 K: width in rpm, median; worst |
|---|---|---|
| never (today) | up to 63.7 g/s for 0.63 | 328; 448 |
| always (`-3`) | closed | 224; 945 |
| the port under 8, 3, 1.5 kPa with its faces' guessed flow | closed at each | 268; 783. 276; 652. 256; 589 |
| the port at rest under 3 kPa | the 13 at 7500: 1.14 for 0.31 | (300 K alone: 613 at the worst) |
| **the plenum under 8 kPa (`-4`)** | **closed** | **327; 422** |

A trigger at the port fires at idle too: the runner's own waves take the port under 3 kPa for 13 % of the time. The plenum came no lower than 19 kPa there (13.6 with `-3`).

### What it does

- **Lifts,** g/s in at the valves for the throttle's: the two twins at 2000 to 7500 rpm 0.30 to 0.38 for 0.31 (today up to 4.65; `-3` 0.29 to 0.33); the three bare ones on `intake.model` 1 at 5000, walls off and on, 0.58 to 0.71 for 0.63 (today up to 63.7).
  At the worst a fifth over, where `-3` had a tenth: at the plenum's edge the two methods take turns.
- **Full load:** today's within 0.4 % on all five, so `rotary-4`'s 1551 N m stays (`-3`: 1709).
- **A throttle a runner:** untouched, to the bit; its books close today. **`-3` BROKE THEM** (0.27 g/s in for 1.04 at 7500 rpm), which nobody had seen.
- **No tick as it comes and goes:** the sharpest corner in the 6 s after a lift, over its window's rms, 7.0 to 20.3 on nine lifts, today 7.2 to 23.6.
- **It never fires at idle:** some 0.17 s at the very start, then not again (16 starts of 60 s, 253 to 300 K). H2's rows on `rotary-3` and `ref-16` are H2's to run.

**The 8 kPa, by what law** (the lead, 20:06): it is the floor's own number and no choice of mine. It is now ONE constant, `kPipeFloor` (`duct.fm`), read by the valves' passes, the step, a throttle a runner's outside and reading, and the condition:
the floor cannot move without the place where it is false moving with it. Its values are the old ones, so nothing moves by it.
**What a shut throttle at speed really has** (the lifts above, 2000 to 7500 rpm, at 11 s): with this file 5.6 to 7.5 kPa in the plenum; today 0.0 to 0.1 at 5000 rpm and over, for the floor drew on it. So the solve is at work where the fault was, and holds the plenum at the condition's edge.

**The cases** (`SharedPortTest.cpp`, five): the cranked corner, marked `[!mayfail]`; the lifted twin; the lifted `rotary-4`, and never on the reference's intake, a throttle a runner or a V8; `rotary-4` held at 700 rpm never solved;
and THE POCKET, 1200 rpm on little air: each charge as large as the last, 378 to 385 mg. **With the condition out the last three are red** (the pocket's 220 to 614 mg).
**Runs of `-4`** (on its first filing, 5384cbd2, the same engine to the bit on 305 files; `-3`'s nights were stopped at 234 of 270, its code being gone):
- **The default tier** (20:06 to 20:38): 1102 of 1104, no warning. The two red are the stale tables (`host.sim.bakes` 5, `ui.build` 3), and wait for P's bake.
- **The census:** the two rotary cars and their two engine parts move, 301 of 305 to the bit. The null green.
- **Economy's rate** (20:44): torque 299.4 and 221.1 N m, today's to the digit; 60 s of idle on both cars today's to the digit; lifts at 2000, 5500 and 7500 rpm 0.28 to 0.35 g/s for 0.31; no solve ran out.
- **On the sum as filed** (b02f548f, tree 0a4081ee): built without a warning, its five cases as they should be.
- **The nights** on it, 20:45 to 22:50, under the old judge as `-2`'s were: **247 of 270 green (14 of them skipped: switches that do not exist yet), 23 red, none of them this patch's.** Stopped by its two hours' limit with one entry left, which was run after it by itself.
  - The same 21 combination entries as in section 10, **the same 53 failed rows** (53 expected), all on piston engines: the old judge's reds, 53 of 53 green under v4.
  - `ui.frame.text.over.1.pictures` (the V6 pickup, mended in the round) and `ui.build.reverse` (P's bake).
  - `ui.build.overprint.near.pictures`, red in `-2`'s night, was green here. It judges a point on `rotary-twin-13`'s own map, and that engine moves with this patch; its mend is IE-X's `iex-air-named` (bda796a9), on `main` since the round (db61c864), as the V6's is (`fp-tune-notice`, e8dcd81b).
  - **Of 2746 combination and fuzz rows 73 moved from `-2`'s night, all still ok:** the two rotary cars' tours (3) and 70 fuzz seeds. By their fields each of the 70 is on `intake.model` 1 and is a rotary by its rotors or its layout. `data/n1-shared-port/nightly-rows-moved.txt`.
    **Why the prediction (none) missed:** I compared with `-2`'s night, and thought of the 53 red rows, which are piston engines. The fuzz makes rotaries too: there `-2` solved both sides of the port at every sample, and `-4` the intake alone, under 8 kPa. So those rows had to move.
- **Read: G: GO on b02f548f** (20:19), for `duct.fm` and the exhaust; G's window goes over this file.
- **VER-S: GO on b02f548f with one check to put back** (20:57): that no solve runs out of steps stood only in the marked corner, where this form makes none. I had dropped it, building this file from a copy older than VER-S's first ask. Back in the lifted twin's case; with the solve cut to two steps it is red.
  Two LOWs mended with it: the floor's constant out of the orifice table's comment; the two-stroke's step and the exhaust's reading take it too. VER-S's own: 1154 switches in 6 s after a lift, nothing stale; bare `rotary-4` without H2's law stops after 81 s today, 45 on `-3`, 84 here.

**THE ORDER** (with or after H2's rotary file) is kept.
Data: `data/n1-shared-port/pocket.txt`, `predictions.txt` (most of the guesses at the cause were wrong).

### 13.1 The count at idle, a case of its own (the lead's ask of 20:07)

**`patches/n1-shared-port-idle-count.patch`, sha256 `2f96c9e1cf28bcfde95425decaf6a92dd8aff3d179892c3599de98205224c810`,** tests only, one nightly case, over `-4`. **IT GOES IN AFTER H2's ROTARY FILE:** without that law it is red (a bare rotary's hunt empties the plenum, or it stops).
A warm minute on each of the five shipped rotaries, both intakes, walls off and on (20 rows): **0 solves in every row** with H2's law of 19:17, the plenum never under 15 kPa (`data/n1-shared-port/idle-count.txt`). On the two rotary cars 0 with today's law too.
With `-4`'s condition out, red in all ten rows on `intake.model` 1. It takes 174 s of one core here, in "core: the engine's cases' full forms". To be run again on H2's law as centred.
- **G: GO on `-4` for the exhaust** (20:12, on 5384cbd2; its case 49 samples in 43 cycles, today's to the digit). The sum b02f548f touches two of G's lines since: asked again.

## 14. HEAT's `heat-switch-keeps` (a320bb6f), its intake's part read and run: GO (31 Dec, 20:47)

- **Read:** `Intake::takeModel()` and `Engine::remodel()`'s use of it. The model is taken before `pipes()` sizes the runners; the plenum keeps its pressure in either size; what model 1 alone follows starts afresh, `pEnds` from the plenum; another kind of throttle clears the runners, both ways.
- **Run with `-4` beneath** (its `sim` hunks apply over it by offsets alone): `intake.model` 1 to 0 and back on the two rotary cars, two bikes with a throttle a runner and the V8, at idle and at full load at 4500 rpm. No engine made (2 before);
  the plenum and the speed after each flip are those of the engine made again, and at load the speed stays within 50 rpm of what is held, for 275 when the engine is made again. `data/n1-shared-port/heat-switch-keeps.txt`.
- **LOW, no change asked:** the charge's heating (`heatRise`) stays where it was last followed, so on 0 to 1 it climbs over half a second, and on 1 to 0 the air is some 20 to 35 K colder at once and the plenum's pressure steps with it, a tenth at the most. It falls in the fade's quiet, and is today's too.
- **Not run:** in gear; by ear; with H2's law.

### 13.2 The comparison that rules: H2's re-centred law with and without `-4` (H2, 22:06)

**TO BE DONE AGAIN (the lead, 23:18):** H2's law has changed since (one rotor keeps the old law; the valve opened ahead of a blip's end is out) and is not filed. What follows was on the form before. On the final form: H2's rows with and without `-4`, the count's case,
the whole tier with both files, H2's night entry. Planned for the window after the next, with the air conditioner's, P's bake and the owner's table.

- **Idle: the same.** `rotary-3`, `rotary-4` and `ref-16`, four switch pairs, 253, 273 and 300 K, bench and drive: every row the same to the rpm but one (`rotary-4` with both switches, 615 to 877 for 608 to 878). With the air conditioner and two blips 288 runs, 0 stop; the key let go at the catch, 0 of 576.
- **The count at idle (13.1): green** over the new law.
- **In first gear**, a pull and 4 s of overrun: the top speeds the same to 0.1 km/h, all six idle after it. The plenum's least on the overrun 1.9 to 5.0 kPa with this file on `rotary-3` and `rotary-4` (19 Pa without). **`ref-16` read 19 to 21 Pa on both:** looked into here.
  It is a moment's: lifted from 9100 rpm in first with the walls on, under 1 kPa for 1 % of the 4 s, in the first half second; with them off, never. The books close over the overrun: 29.43 g in at the valves for 29.08 (walls on), 26.07 for 27.77.
  On the dyno, lifted at 3500, 6500 and 8000 rpm: 0.62 to 0.67 g/s for 0.63 (today 1.44 to 88). `rotary-3` and `rotary-4` at 7000 and 8500: 0.51 to 0.78. `data/n1-shared-port/lifts-more.txt`.
- **Read:** G: GO (21:07) and VER-S: GO (21:32) on the sum as it stands, 2f02c89f.
- **KNOWN (the lead, 22:11):** `ref-16` with both switches, lifted from some 9100 rpm in first: the plenum falls to 20 Pa for a moment in the first half second, with this file and without. The books close over the overrun; nothing is held for it.
- **THE ORDER, ruled (22:11):** H2's rotary file (with the air conditioner's), `n1-shared-port-4`, `n1-shared-port-idle-count`; with P's bake; the owner's table before anything lands. The whole tier with both files, and H2's new night entry, are N1's to run once H2's file is filed.
- **Left:** the whole tier with both files; the two rotary cars on `-4` under the new law (H2 ran them on `-3`; the count's case holds them on `-4`).

### 13.2b DONE AGAIN over H2's filed pair (1 Jan, 05:55 to 06:42): green

**The base:** `main` 0e841ee6, the window's order to `sim` faccf7a1, `h2-opened-parts-v2`, `heat-switch-keeps-v2`,
`h2-air-conditioner-v3` 486bb492, `h2-rotary-idle` 13979ab4 (`sim` 60f4ffdd, H2's figure at each step). `-4` goes on plain:
**`sim` 1323653f**, as P reads it. In this lay, not in the 32: P's row 25 and B's files, which touch no `sim`.

| what | with `-4` | without |
|---|---|---|
| idle, 20 s from 9 s after the key: five rotaries, both intakes, walls off and on, 253, 273 and 300 K, bench and neutral (120 rows) | 0 stop | 0 stop |
| the two beside each other | 109 rows alike to the rpm; 11 move, by 3 to 19 rpm at an edge, all `rotary-3` and `rotary-4` with the waves on | |
| the key let go 0 to 11 blocks after the catch, three bare rotaries, four pairs, 253 and 300 K (288) | 0 stop | 0 stop |
| H2's night case | green | green |
| the count's case (13.1), a warm minute each | **0 solves in every row** | |

- **The whole day tier, both files and the two bench files on top: 1153 of 1154,** no warning. The one red is
  `host.sim.bakes`, the tables' stamp: P's bake.
- **The two rotary cars on `-4` under the new law** are in the rows above: 789 to 814 on `intake.model` 1, alike with and without.
- **The prediction** (alike within 10 rpm): **missed**, 19 rpm once (`rotary-4`, both switches, 273 K, neutral: 616 to 870 for 624 to 851). My first run of the key's rows was worth 24 and not 288:
  I had moved the wait before the key, where nothing turns. Run again with the release moved.

**`v6-35-na` made a four-rotor (IE-3's sight): `-4` changes nothing.** Picked while it idles it stops, 4 of 4, to the digit
the same with and without; 0 solves, the plenum never under 16 kPa. Picked at rest and then started, 4 of 4 live here,
where IE-3 saw 4 of 4 stop: all four of mine are one moment, warm. It is not the port.
The trace: 880 rpm at 0.3 s with the valve closed to 0.07, 367 at 0.7 s, 0 at 1.3 s with the valve at 0.69.
`first` and `default` made the same live, 8 of 8 each.

**`n1-shared-port-idle-count-v2.patch`, sha256 `21912ff4919323d849f1fe78de7992c7d14fbc8e97140f11f784ef068db43b8f`,** takes the
place of 2f96c9e1 (removed). One word more, the tag `[rotaries]`: the case, 135 s here, now runs in H2's entry "core: the
idle's rotaries" (113 s and a limit of 1800) and not in "the full forms", which stands at 1005 s against 1800. **It needs
`h2-rotary-idle` beneath it, as before.**

### 13.2d OVER `h2-size-alone` (09c7f21a) TOO (1 Jan, 09:19 to 10:00): nothing above moves

Base: the branch's a2c92d63 (the keys window pushed, `sim` faccf7a1), H2's and HEAT's five to `sim` f788f36e, `-4`: **`sim`
89f9ded1**, then the count's v2 and the two bench files. With and without `-4`:

- The 120 idle rows: as in 13.2b to the digit. Full load: as in 13.2c to the digit. The key let go: 0 of 288 stop.
- **The five rotaries each opened over the four others, over `first` and over `v6-35-na` as it idles** (4 moments, bench and
  neutral, 240): **0 stop either way**, the two columns the same to the digit, 0 solves. The two rotary cars come in between
  703 and 1042 rpm.
- **`v6-35-na` made a four-rotor while it idles: 4 of 4 live** (616 rpm at the least); they all stopped before. `first` and `default` too.
- The rotaries' night entry green, 3 cases, 0 solves in the count's.
- **The day tier 1170 of 1171,** no warning; the one red is `host.sim.bakes`, the stamp.

### 13.2c THE OWNER'S TABLE: today and the window's engine beside the real ones

Full throttle on the dyno, N m, 3 s read after 6. "Today" is `main` (`sim` d872f13f); "then" has H2's law and `-4`.

| build | rpm | today | then | the real engine beside it |
|---|---|---|---|---|
| Rotary twin (turbo) | 3000 | 316.2 | 316.2 | |
| | 5000 | 299.7 | 299.7 | 13B-REW: 294 at 5000 |
| | 6500 | 265.6 | 265.6 | 255 hp, 279 N m, at 6500 |
| Rotary twin, side ports | 5500 | 226.9 | 226.9 | RENESIS: 211 at 5500 |
| | 7500 | 225.3 | 225.3 | 216 at 7500 |
| | 8500 | 222.0 | 222.0 | 250 hp, 210 N m, at 8500 |
| three bare rotors | 5000 | 1571.5 | 1572.9 | no fair one: see below |
| four bare rotors | 5000 | 2059.1 | 2059.1 | |
| two bare rotors | 7500 | 1231.0 | 1232.0 | |

(The real engines' torque at the rated power is worked out from it. The bare ones have no stated size: the dial gives them
far larger rotors than any real engine, so their torque stands beside none. On `intake.model` 1 they move by 0.2 % at the most.)

A warm minute's idle from 7 s after the key, rpm least to most, on the bench:

| build | today | then |
|---|---|---|
| Rotary twin (turbo) | 922 to 1052 | 922 to 1052 |
| Rotary twin, side ports | 911 to 1050 | 911 to 1050 |
| two bare rotors | 846 to 947 | 834 to 1044 |
| three bare rotors | **stops after 38 s** | 649 to 808 |
| four bare rotors | **stops within 7 s** | 641 to 824 |

The idle's cure is H2's law; `-4`'s is the lift: air in at the valves for the throttle's, 0.30 to 0.38 g/s for 0.31 on the two
cars (today up to 4.65), 0.58 to 0.71 for 0.63 on the bare ones with the waves on (today up to 63.7), measured on 4426ef63.
Two bare rotors idle a little wider than today, here on their shipped switches.

Data: `data/n1-shared-port/over-h2-rotary/`; the probes: `probes/n1-shared-port/over-h2-rotary.diff.txt`.

### 13.3 For P's bake: where `-4` acts at a held point (31 Dec, 22:56)

The two rotary cars held on the dyno, five pedals (0.05 to 1) by six speeds (1000 to 8000 rpm), against today's `sim`, one run a point (`data/n1-shared-port/cells.txt`):
- **56 of 60 points: never solved**, and the torque today's to 0.01 N m. That is every point at a pedal of 0.2 or more, and all of `rotary-twin-13`'s.
- **4 points it acts at, all on the side-port car and all below zero torque:** pedal 0.05 at 5000, 6500 and 8000 rpm (-15.4, -24.1, -32.4 N m for -14.9, -23.5, -31.9) and 0.1 at 8000 (-24.3 for -24.1). The plenum there is 5 to 7 kPa.
- **So no cell of a table measured under load should move by this file.** One that does is the scatter of another start, or of a bake that passes through an overrun on its way to the cell. No nudge ranges were measured for the rotaries' cells.
