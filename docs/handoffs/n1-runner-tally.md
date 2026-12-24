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
