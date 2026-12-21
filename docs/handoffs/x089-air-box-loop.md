# X-089: the air box and the trumpets' plates in a loop (and X-090: a fault the guard can't clear) (D; 17 Dec, 22:5x-23:1x UTC)

The lead's ruling of 22:49 stands. This fault is on `main` already. Item 15 made the corner's 110 kPa real, and that
pushed the nightly's one drive of it over. X-089 goes into Known.h (X's), sim/ stays as it is, and there is no bake.
This page is the design for the next sim window. Nothing under sim/ is pushed. Everything here was measured with
`tee-fuzz` and hidden run-only probes on frozen sim trees: `main`'s c9681433 (ec02aafe) and the tip's 1ff0fce0
(3d7bf573).


> **CORRECTION, 21 Dec (N1's measurement, 17:1x UTC): the box-and-plates loop described here is NOT the mechanism.**
> - N1 measured the eight-field reduction with `intake.trumpets` 1, so there is no box in the loop: it still fails (1079
>   restarts, at rest at 2.70 s, pre-cap tree).
> - During cranking with the plates shut, the runners' far-end mean climbs from 101 to 830 kPa in 0.6 s: a slow pump into
>   closed runners.
> - N1's lead hypothesis, not yet measured: the ITB path's missing books. It has no mStiff-like closure, and the cylinder's
>   hot backflow is taken as volume.
> - The box's swing that I read as first (section 1's table) is real in the telemetry, but it is a symptom of that pump,
>   not its cause.
> - Section 2's cures follow from the wrong mechanism and are withdrawn as cures. N1's is owed for the real one.
>
> **THE MECHANISM, measured by N1 (21 Dec, 17:4x UTC):** neither the box nor the ITB books. It is **the cylinder's explicit
> step at the intake valve.**
> - The reduced build runs 8 cylinders of 30 cc (bore 33.7 mm) with an 80 mm valve at 20 mm lift. Its fill time V / (Cd A c)
>   is about 4.5 µs against a sample of 20.8 µs.
> - One cylinder's intake moves up to 3.56 times its own mass in one sample; it rings and diverges. With wall heat off:
>   0.63, and it passes.
> - The bore cap holds this build (dIn 0.0337, `heldAtBore` 1, `boreRaised` 4) and brings the ratio to about 0.8, which is
>   why it passes. The shipped builds' worst ratio is 0.063 (306 scanned).
> - The cure belongs in cylinder.fm's valve step (the integrator's file) and duct.fm's Valve (G's): a step bounded by the
>   fill time, or the valve's flow solved with the cylinder. The lead rules whose it is.

## 0. N1's correction, in my own words (21 Dec, written 17:2x UTC by `date -u`)

I named the wrong mechanism twice today before measuring the right one. My two messages reached the lead at 17:01 and
17:13 UTC; the stamps I put on them ("17:1x", "17:4x") were guesses, not the clock, and they are wrong. All of this was
measured on the pre-cap tree (36f32848, `tee-fuzz` and hidden run-only probes built there, scratch tallies in
cylinder.fm, nothing kept) and on the same tree with i-bore-cap.patch.

**What the reduction is.** It is not a 50 cc single at 32 mm, as section 1 below says. Its eight fields leave the
layout at its default: **eight cylinders of 30 cc each** (the swept volume's floor), **bore 33.7 mm**, with an 80 mm
intake valve at 20 mm lift. (Corner 200's whole build is the 32 mm single; the reduction is not.)

**What it is not.**
- Not the air box and the plates: with `intake.trumpets` 1 (no box in the plates' loop) it still fails, 1079 restarts,
  at rest at 2.70 s. On paper that loop's gain per sample is about 0.01: a plate's flow slope is at most 1 / z at zero
  difference (the runner's impedance is in itb.fm's quadratic), times the box's trapezoidal step at 2 L.
- Not the ITB path's books (my second guess): through the first 0.43 s of cranking the intake valves of the cylinders
  I first looked at passed no flow at all while the runners' mean rose. The rise was the other cylinders' runners.

**What it is: the cylinder's own explicit step at the intake valve.**
- Measured: the largest share of its own mass a cylinder's intake moves in one sample. In the reduction while cranking:
  0.0085 at 11 ms, 0.086 at 43 ms, **1.43 at 75 ms**, then 3.56 and more (one cylinder held 0.5 mg at 2411 K while its
  valve passed 0.67 m^3/s). Past 1, the flow overshoots equilibrium within a sample, the cylinder rings sample to
  sample and diverges; the runners and the box only follow.
- Arithmetic: clearance volume about 3.3 cc against Cd A about 2e-3 m^2 at c about 350 m/s gives a fill time
  V / (Cd A c) of about 4.5 µs against a sample of 20.8 µs, 4.6 times over.
- The cap cures it by area: held at the 33.7 mm bore the valve's area falls to 0.18 of the stated, about 0.8 of a sample.
  Not by anything about the runner.
- **What tips it past 1 is the backflow-conserving cylinder, not Woschni's walls.** Wall heat 1 switches both on
  (`Engine::physicalCylinder`). Separated by hand: wall heat 1 with `conserve` forced 0, the largest share 0.646, passes;
  wall heat 0 with `conserve` forced 1, 43.3, diverges; as built, 1 and 1, 36.2; 0 and 0, 0.632.
- **The shipped builds:** over all 306 (start, 0.7 s at full throttle, the lift), the largest intake share is 0.063
  (bike-v4-screamer; flat-plane-v8-45 0.062; v12-65 0.052), the median 0.016: sixteen times under the line.
- **The exhaust valve** (solveE, the same explicit form): a variant of the reduction with a 70 mm exhaust valve at 20 mm
  lift instead (the intake left at its default) passes drives 200 to 203; its exhaust share is 0.014 cranking and 0.024
  firing. Over the 306 shipped builds (the same drive) the largest exhaust share is 0.172, the rotaries' ports
  (engines/rotary-4; rotary-3 0.164; ref-16-rotary-2 0.160), the median 0.0135: six times under the line at the least.
  The exhaust has the same explicit form, so the bound goes on both valves; no shipped or fuzzed exhaust crosses it today.

**The cure** (the lead's ruling, 17:15): a per-sample bound on the valve's flow at the flow that brings the cylinder to
the pipe's pressure within the step, either way: a physical limit with no fitted number, which binds on no shipped build.
It goes on top of item 17 (the integrator ran the reduction with item 17 and no cap: it still fails, 1085 restarts at
2.64 s; item 17's converged solve is the exhaust's only). Its case: one cylinder whose valve's fill time is shorter than
a sample, against a runner, the difference across the valve never changing sign in one sample nor growing, failing
before the bound with or without the cap; and a fuzz regression of this family that the cap cannot rescue. The implicit
cylinder (one Newton step on the cylinder's pressure in the valve's solve) stays here as the alternative.

## 1. The mechanism, as measured

**The build** (`tee-fuzz --seed 200 --corners --dump`; the lead's reduce leaves eight fields):
- engine.displacement 5e-05: a 50 cc single, bore about 32 mm at its corner's bore/stroke of 0.5;
- valve.model 1, valve.dIn 0.08, valve.inLift 0.02: an 80 mm intake valve at 20 mm lift;
- intake.model 1, intake.throttleKind 1 (ITBs, a plate in each runner), intake.runnerBore 0.08;
- engine.wallHeat 1.

It coasts down with the plates shut and never fires.

**The sequence, per 10.7 ms block** (intake.box is the air box's gauge pressure, Pa):

| tree, drive, air | before | the first jump | then |
|---|---|---|---|
| `main` c9681433, drive 203, 101325 Pa | +3.8, +2.7, +1.1, −2.3, −7.7, −12.9, −84.9 | **−1617 at 11.375 s** | −957, −48531; the manifold 1.0e5 → 1.96e5 → 1.1e6 → 2.5e11; non-finite at 11.43 s |
| the tip 1ff0fce0, drive 200, 110000 Pa | +12 to +20 (5.55 to 5.64 s), −0.9 | **−2364 at 5.657 s** | −392, −431, +4.9e5; the manifold 1.10e5 → 1.57e6 → 4.0e9; non-finite at 5.73 s |
| the tip, drive 200, 101325 Pa | within ±40 Pa throughout | — | sound |

**What goes first is the box.** The manifold follows it, and the port (exhaust.portPressure) follows the manifold. The
cylinder is not first.

**What is explicit** (intake.fm `plenum1`, `itbs == 1`):
- Each plate is an orifice solved against its own runner (itb.fm `tick`, the quadratic in sqrt|x|).
- But the plates draw from the air box explicitly: `box.tick(-q)`, intake.fm:324.
- And the plates read the box's pressure back in the next sample: `pOut = pBox + box.p − outside()`, intake.fm:310.
- So the box and the plates form a closed loop with a one-sample delay and no implicit step. The plenum has one for its
  own throttle (intake.fm:401-405).

**Why the gain passes 1 here:**
- The orifice's flow is K sgn(dp) sqrt|dp|. Its slope dq/dp = K / (2 sqrt|dp|) grows without bound as the plates' pressure
  difference goes to 0. That is exactly the state of shut plates on a coasting engine.
- The runner and the valve are 80 mm on a 50 cc cylinder, so the runner's impedance z (rho c / area) is small and the
  plates' flow for a given box pressure is large. The box's compliance is its default 2 x displacement floored at 2 L.
- So a few Pa in the box gives the plates a flow change that moves the box by more than it started with, and the loop
  rings up.
- The box's own comment (X-022, behind a boost machine's charge pipe) names the same family.
- A real engine has no such geometry: an 80 mm valve can't sit in a 32 mm bore.

## 2. The cures, for N1 (intake.model 1): either one, with what it must show

- **(A) One step for the box and the plates.** Solve the box's pressure with the plates' flow at the step's end, by one
  Newton step on q(p_box), as the plenum's throttle does (intake.fm:401-405). This removes the explicit loop.
- **(B) A finite slope at zero.** Below a small |dp| (a few Pa, judgement, to be measured), the orifice's flow is linear in
  dp, matched to the sqrt law's value and slope at the knee: q = K dp / sqrt(dp0) under dp0. A real plate's leak is
  laminar there.
  - This is the smaller change, and it bounds the loop's gain everywhere.
- **What either must show, before it lands:**
  - **The null at the default:** every shipped build bit-identical (`[.simhash]`, 167 builds and 139 parts), the bake's
    tables unchanged, `ref.null`.
    - (A) changes only the ITB path. (B) changes it only under dp0. Any build that never has its plates shut against a
      box stays bit-identical; the ITB builds that do need a measured statement.
  - **Corner 200 at 101325 under drives 203, 204 and 215** (the lead's three: 65 restarts at 11.44 s on both trees today):
    ok.
  - **Corner 200 at 110 kPa under drive 200:** ok.
  - **The lead's eight-field reduction** under seed 200 (1085 restarts at 2.64 s on both trees today): ok.
  - **X-039's corner 205** (the 50 cc single known since 25 Nov): re-run. It's the same family, so say whether it clears.
  - **The nightly's four fuzz tests**, 100 to 299, corners and random: no seed newly failing.

## 3. Stage 1 without stage 2: why drive 200 tipped, and the next window's order

- **The gap at 110 kPa:** stage 1 hands the stated air to the cylinder and its valves. The runners' impedance, density and
  viscosity (Duct::set, duct.fm:321, :347, :348) are still taken at 101325 / 1.204 kg/m^3. That is 8.6 % between the
  valve's gas and its runner's.
- **Withholding the pressure from one part at a time** (the rest at 110 kPa, drive 200, on the tip):

  | part handed 0 (its guard reads 101325) | result |
  |---|---|
  | the cylinder's own `pAmb` | **ok** |
  | the intake valve's `vI.pAmb` | **ok** |
  | the exhaust valve's `vE.pAmb` | FAILED (571) |
  | `boost.applyMachine`'s pressure (101325) | **ok** |
  | wall, intake, exhaust (+ builder, vLaw), ecu | FAILED (728, 991, 728, 728) |
  | hd, comb, air | FAILED (728) |

- With G's stage 2 (g-item15-stage2.patch on item 17) the corner passes at 105, 108 and 110 kPa. Withholding only
  `intk.run[i].pAmb` from it fails again (780). Item 17 alone fails (781).
- **What that says (read):**
  - The gap doesn't make this fault, which exists at 101325 under other drives. But it moves the coasting engine's
    operating point; three unrelated single changes each cure drive 200.
  - So drive 200's cure by stage 2 is not a mend: at 101325 it is bit-identical and can't touch drive 203. My prototype
    of it (local d8416c16, never pushed) is withdrawn as a mend.
- **The order of the next window:**
  - Stage 2 (G's pipes and T's chamber) early: the twelve ship a known inconsistency between a valve's gas and its pipe's of
    (p / 101325 − 1): 8.6 % at 110 kPa, −31 % at 70 kPa. Every off-default pressure's fuzz verdict carries it.
  - X-089's cure (section 2) beside it or before it, so the fuzz at the corners reads the cure, not the gap.

## 4. X-090 (mine): after one fault the engine doesn't come back

**What a person sees today, measured.** On the tip, after the first fault at 5.73 s the engine sits at rest with
FLAG_FAULT on, every block to 12 s. That's 728 restarts in the remaining 4.3 s. It stays like that after any of these
writes at 8.0 s (the hidden probe `[.x090]`, the same drive):
- `env.temperature` 300;
- `env.pressure` 101325 (the manifold follows to 101320, so the write is taken);
- `exhaust.model` 0;
- `intake.model` 0.

`exhaust.portPressure` stays NaN throughout. **So changing the build doesn't bring it back. Only a reload of the program
does,** as far as measured. (Writes to `*.model` were made without a rev bump; I didn't check whether each was taken.)

**What survives `recover()`** (engine.fm, `recover`: it zeroes the crank and calls configure()):
1. **`exh.pPortMean`, `pPortSum`, `pPortN`** (exhaust.fm:144; zeroed only at setup, :216-218, not in `clear()`, :342).
   - It feeds the port's density (exhaust.fm:915, `bead`) as well as the telemetry.
   - Clearing it in `clear()` (scratch copy): `exhaust.portPressure` is finite again.
2. **HeavyDiesel's state** (`hd`; heavy.fm `reset()` :129, called only from setup).
   - `pressureHf`'s `hfSum` / `hfNow` stay inf.
   - Adding `hd.reset()` to `recover()` (scratch copy): `ecu.pressureHf` is finite again.
3. **A third state, NOT FOUND tonight.** With 1 and 2 cleared, the telemetry is finite, but the guard still trips every
   block (728 restarts, FLAG_FAULT to the end). Some state that feeds the crank survives both configure() and recover().
   - Candidates, unread: the custom engine's mass model `mm`, `shake`, the machine's housings, Heat.
   - The way to find it: walk the program's fields after the first recover and list the non-finite ones.
     `tee::test::Run` doesn't keep fields, so this is a Bench rig of its own.

**What `recover()` should clear:** everything `setup()` zeroes that a run can poison, not only what configure() rebuilds.
- Either a `clear()` per part that recover() calls in full (exh's port books, hd's reset, the third state), or a test
  that walks every float after a recover() and fails on a non-finite.
- The test is what keeps the next one from hiding.
- Owner's view: a build that faults is dead until the program is reloaded. That's worse than the fault itself.

## 5. The ranges: a valve or runner wider than the bore

The fields (sim/spec/):
- `valve.dIn` range 0 to 0.08 m (valve.fm:26), and dEx likewise;
- `valve.inLift` 0.002 to 0.02 m (:45);
- `intake.runnerBore` 0 to 0.08 m (intake.fm:30);
- `engine.displacement` 5e-05 to 0.03 m^3 (engine.fm:43).

Each range is right alone. Together they allow an 80 mm valve and runner on a 32 mm bore.

**Proposal, for the lead to rule with X and C** (no code):
- Cap as the bores' 10 mm floor does, in the model, stated and reported: the stated value kept in the Spec, the one used
  capped, and a telemetry bit (as `boreRaised`).
  - Intake valve at most 0.55 x the bore: a two-valve head's practical largest. A four-valve head's two intakes are
    about 0.4 x the bore each; judgement, a source to be found.
  - Exhaust valve at most 0.45 x the bore.
  - Lift at most 0.35 x the valve's diameter: past about d/4 the curtain no longer limits.
  - Runner bore at most the bore.
- This doesn't replace section 2's cure: a legal geometry near the caps can still have shut plates and a small z.

## The nightly 100 to 299, the tip against `main`'s tree

`tee-fuzz --seeds 100-299 --seconds 10`, corners and random, on each tree (800 runs; ended 23:08 UTC):
- **No seed fails on the tip and passes on `main`, except corners 200.**
- Corners 205 (X-039: 1319 restarts at 0.27 s) and random 104 (the cost check, 4.6 R on `main`, 4.2 R on the tip) fail on
  both trees.
