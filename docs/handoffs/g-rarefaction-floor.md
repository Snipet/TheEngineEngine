# The pipes' rarefaction floor: X-060's cause, and what G would build (10 Dec, G; docs only)

Written 21:30-21:31 UTC by date -u (pushed 7ffde65a at 21:31), on the tip 2e17eec6 (sim c9681433) with item 15 stage 1 applied on a scratch
tree. Nothing was built or run for this page. The figures quoted were measured on 27 Nov (docs/plan/x051-valve-solve.md,
"the real code, as measured"); the predictions at the end were written before any run of what this page proposes.

## 1. What the floor is for

Every pipe in the simulator is a linear wave: a Duct carries the arriving wave `b` (Pa), and at a closed valve the
pressure is the outside's plus twice it, `pOut + 2 b`. A linear wave has no bottom. A strong exhaust pulse that
reflects off an open end returns as a rarefaction of the same size. At high speed, or into an emptied pipe, `2 b` goes
below `-pOut`, and the linear model hands the valve a **negative** pressure (measured: down to -38 kPa on the turbo
six's relight, 2 b = -1.375 pOut).

The floor keeps the valve's law defined there. psi(pp / pc) needs a positive pressure; the mass needs a positive
density. It is a clamp in seven places, all one meaning:

| where | the clamp |
|---|---|
| duct.fm Valve, both solves' `pq` (:698 passes, :798 item 17) | `fmaxf(pOut + 2 b, 8000)`: the pipe at rest |
| duct.fm Valve, into-branch (:759, :766, :883, :922) | `fmaxf(pq - z g qi, 1000)`: the face while the cylinder draws |
| exhaust.fm:1136, the backflow's mass | `fmaxf(pOut + 2 b + z q, 8000)` |
| cylinder.fm:420-421 (the integrator's), the valves' mass | the same, `ppE` and `ppI` |
| cylinder2.fm:424 (the core's), the two-stroke's | the same |

The floor is not physics. A real gas cannot be pulled below vacuum, and a real rarefaction weakens long before:
the simple wave's own law (Benson's superposition of the pressure-amplitude ratio X = (p / p0)^((gamma - 1) /
(2 gamma)), which superposes linearly where the pressure does not) gives, at a closed end, p / p0 = (1 + s / 7)^7
with s = 2 b / p0 and gamma 1.4. Against the linear 1 + s:

| s = 2 b / pOut | linear | the simple wave | today's floor |
|---|---|---|---|
| -0.25 | 76.0 kPa | 78.6 | 76.0 |
| -0.5 | 50.7 | 60.3 | 50.7 |
| -0.8 | 20.3 | 43.3 | 20.3 |
| -1.0 | 0.0 | 34.4 | 8.0 |
| -1.375 (turbo six, measured) | -38.0 | 21.9 | 8.0 |

So where the floor binds, the linear model is already wrong by a factor of 3 or more in the pressure. The clamp
hides a negative number; it does not give the gas's pressure.

## 2. Why the V8's top point fails the predictor's settle floor

X-060: "a default predicted curve ends clear of the rev limiter". The flat-plane V8 at 8700 rpm, its standard error
over 0.005 of its torque in 6 of 51 nudges on the tip.

- **The V8 lives on the floor at 8700 rpm.** The counter read 728 floored solves a point on the passes and 458
  converged. The total solves in a point were not counted, so the share is unknown (to measure first, §4). Its
  primaries are tuned for scavenging: the open end returns each pulse as a rarefaction at the next cylinder's
  overlap, and at this speed it is deep.
- **A floored sample's flow is set by the clamp, not by the gas.** At `pq = 8000 Pa` the valve sees an
  almost-empty pipe: the flow out is choked at its largest, and the mass in from the pipe is near zero. Whether a
  given sample of a given cycle lands under the floor depends on where the rarefaction's trough falls against the
  sample grid and against the valve's lift. That moves from cycle to cycle by small amounts, so the expelled mass,
  the residuals and the next cycle's torque move with it. That is the spread the settle floor reads.

## 3. What item 17 changes about it

The passes return three fixed iterations from zero. At a floored sample they under-solve, and they return a flow
well below the clamp's choked root. Item 17 returns the clamp's root exactly. So under item 17 every floored sample
expels the full choked flow into a pipe that is not really there, and the cycle-to-cycle spread grows (6 to 16 of
51).

The 27 Nov experiment is the evidence. Keeping the passes only where the floor binds brought the tail back to 7 of
51 and left item 17's torque correction (-1.1 %) in place. So **item 17 is right where the model is in range, and
it faithfully amplifies the floor where the model is out of range.** Item 17 is not the fault; the floor is. Keeping
the passes there is no cure either: the chatter came back on the turbo six (5) and the twin-turbo six (1), because
the passes chatter exactly where the floor binds.

## 4. What I would build

**One function on the Valve, the face pressure, used by every site in §1:**
`float faceP(float pOut, float x)`, where `x` is the linear excess at the face: `2 b`, or `2 b + z g q` out, or
`2 b - z g qi` in. All seven clamps call it, so the solves, the cylinders' masses and the backflow's mass keep
agreeing at any pressure (the same rule as item 15's `outside()`). It sits behind a gate on each side's model, as
item 17 does. With the gate off, the sites keep today's expressions, so the null holds to the bit.

**Two forms, to be measured against each other, because they predict different outcomes (§5):**

- **Form P (physics), the simple wave's law for rarefactions only.** x >= 0: `pOut + x`, today's expression,
  bitwise. x < 0: `pOut * powf(1 + x / (7 pOut), 7)`. It is C1 at x = 0 (value and slope both match the linear
  law), monotone, and positive to x = -7 pOut, so no floor is needed in range. The 8000 and 1000 Pa clamps stay
  as guards beyond it. Compressions are untouched: the valve's `g` already carries their finite-wave gain.
  **Cost:** every sample with a rarefaction at a valve moves, which is probably every build. So it is not a null
  under the gate: it needs a re-bake and the calibration's rows re-read (P2 and P's tables), like item 15's stage 2.
- **Form K (minimal), a C1 tail below a knee.** x >= -0.5 pOut: today's expression, bitwise. Below the knee:
  `0.5 pOut * expf(2 (x / pOut + 0.5))`, matching value and slope at the knee and positive everywhere. It is a null
  on every sample above the knee, so builds that never reach it are identical to the bit (a counter lists which).
  It removes the clamp's flat spot, but it keeps the linear model's too-deep pressures: 8.8 kPa at s = -1.375,
  where the simple wave gives 21.9.

**Measure first:** a counter of solves with x < 0, x < -0.5 pOut and today's floor, per point, on the V8's top
point and the nine boosted builds' start, pull and lug, with the total solves for the share. This is item 17's
existing instrument plus two thresholds.

**Files.** Mine: duct.fm (the function, both solves, the into-branch), exhaust.fm:1136, the switch in
sim/spec/exhaust.fm, the counters in tel.exhaust. The integrator's: cylinder.fm:420-421 (two calls) and
engine.fm's gate line beside item 17's. The core's: cylinder2.fm:424, only if the two-stroke takes it (its Valve
has no converged solve, so I would leave it on today's law and say so). With item 15: `pOut` is `outside()`, so
the law follows the stated air.

**Tests:**
- the gate off, to the bit (ref.null, test 2);
- the function C1 and monotone, with a bracket on the solve (unit, on harness.fm's `vt`);
- the X-051 cases (chatter 0, unfinished 0);
- X-060's 51 nudges, counted on both forms and the tip;
- for form K, the null on every build the counter shows never under the knee.

## 5. Predictions, written before any run (10 Dec, before 21:31 UTC by date -u)

My mechanism is that the noise comes from the magnitude of the floored flows (pressures far below the gas's),
not from the clamp's flatness. If that is right:

1. **Form P on item 17:** the V8's settle tail returns to the tip's rate or below: 3 to 9 of 51 over 0.005. Its
   torque moves from item 17's 392.3 N m by under 2 %, sign unknown: milder rarefactions weaken the scavenging pull
   at overlap and the backflow alike. Floored solves 0 (the law is positive to x = -7 pOut). Turbo six pull:
   chatter 0, unfinished 0.
2. **Form K on item 17:** the tail does **not** come back down: 11 to 18 of 51 (the flows at 8.8 kPa are close to
   the clamp's at 8.0). The torque is within 0.3 % of 392.3. Floored solves 0, chatter 0.
3. **Form P on the tip** (the passes): the tail at or under the tip's 6 of 51.
4. **The counter:** the V8's top point has x < -0.5 pOut on more solves than today's floored count (above 458 a
   point), since the knee sits above the floor.

If form K cures the tail (under 10 of 51), my mechanism is wrong (it is the flatness, not the magnitude), and form
K is the one to land, as the null-preserving one. If neither cures it, the cause is elsewhere in the rarefaction
regime, and I would look next at the into-branch's 1000 Pa face floor (the cylinder drawing from an emptied pipe),
which neither form's tail reaches unless x includes `- z g qi`. It does in §4 as written.

**The run** (on the scratch tree, once the sim window opens or the lead allows a scratch build): the counter
first, then the three trees (tip, item 17 + P, item 17 + K) at 51 nudges with the existing probe
(ScratchV8Top.cpp, PROBE_OFF 0 / 0.00625 / 0.0125), then the X-051 cases on whichever form wins. About an hour.
Item 17's patch file follows the winning form: its five item-15 lines (g-item15-read.md §2) become calls to
`faceP`.

## 6. Added before the run, on the lead's ruling of 21:33 (written 21:35 UTC by date -u, before any build)

**6.1 The gap: what decides.** The boundary is set between the two measured rates: the tip at 6 of 51 (0.118) and
item 17 at 16 of 51 (0.314). Their midpoint is 0.216, 11 of 51. One binomial sigma at these rates is 2.3 to 3.3
of 51.
- A form's count of **7 or under** at 51 is a cure, and **15 or over** is no cure.
- A count of **8 to 14** is undecided. Then all three trees (the tip, item 17 + P, item 17 + K) get **102 more
  nudges each**, the same probe at six more offsets (0.003125, 0.009375, 0.015625, -0.003125, -0.009375,
  -0.015625; 17 nudges each), for **153 a tree**.
- At 153 the decision is the midpoint, 33 of 153 (0.216): **33 or under** is a cure, **34 or over** is not. The tip's
  own count at 153 is reported beside it.
- No third round: if the 153 count lies within one sigma of 33 (27 to 39), I report it as **not decided** and say so.
- **"P beats K"** needs P's count under K's by more than two sigma of their difference at the same number of nudges
  (at 51: 6 or more; at 153: 11 or more). Otherwise the two forms are the same number, and the null-keeping form,
  K, is the one I would propose.

**6.2 What P's law means with the valve open.** (1 + s/7)^7 is the simple wave reflected at a closed end. With
the valve open, the face's linear excess is x = 2 b + z g q (out) or 2 b - z g qi (in): the arriving wave, plus
the valve's own outgoing wave as the linear model sizes it. Applying the law to the sum is Benson's superposition
in X: the two waves' pressure-amplitude ratios add as (X_in - 1) + (X_out - 1), and each wave's X - 1 is its
linear excess over 7 p0 to first order. Two approximations come with it:
- The valve's own wave is sized linearly, with item 17's `g` (a compression gain fitted for an outgoing pulse into
  a pipe at rest), inside a law fitted for rarefactions.
- A wave's X - 1 equals its linear excess over 7 p0 only to first order, not to all orders.

Neither changes the solve's shape: the law is monotone increasing in x, x is monotone in q, so F(q) stays
monotone and the bracket holds from any start.
**What would show it wrong:**
- item 17's unfinished counter above 0 on the X-051 cases or the nine builds;
- a new counter of bracket faults above 0, counting solves whose bracket's ends do not straddle the root (F(lo) > 0
  or F(hi) < 0 at the start);
- the chatter counter above 0.

Any one of these, on P, means the law is wrong with the valve open, and I would say so before any other figure.

**6.3 What P (or K) moves, measured with the counts.**
- **Which builds.** The face law sits behind item 17's gate (exhaust.model on, its switch set), and both forms
  touch only the exhaust side: vE, exhaust.fm:1136, cylinder.fm's `ppE`. The intake side (vI, `ppI`) waits for
  N1's switch, as item 17's half does. So of the 306 shipped build files, the **83 with exhaust.model on** (77
  "Builder", 6 "1") can move. The **223 without** are a null under the gate, the default V8 (content/builds/
  default.json, the reference's V8, exhaust.model 0) among them: it is checked to the bit, not assumed.
- **Torque and power at five speeds**, with item 17 against item 17 + P (and + K) and the tip beside them: the
  default V8 (the null), the economy four (archetypes/economy-four-15) and the turbo six
  (archetypes/straight-six-twin-turbo-30, the shipped one). The predictor's default curve at 5 points, 17 nudges
  each, mean and sd.
- **The two-stroke:** not taken. Its Valve (cylinder2.fm:42) has no converged solve and no `conv` and no face
  flag, so it stays on the passes and on today's clamp at :424, `fmaxf(pAir + 2 bE + zE qEa, 8000)`, in either
  form. The integrator's item 15 line before :422 (`vE.pAmb = pAir`) only hands it the outside: its solve's
  pq becomes `fmaxf(outside() + 2 b, 8000)`. That matches :424 again, and touches neither floor. Whether the
  two-stroke's floor binds is a count I can read with the same counter if the lead wants it. It is not part of this
  run.
- **The tailpipe's sound on the flat-plane V8** (X-060's V8; exhaust.model on), held at 3000 and 7000 rpm at full
  load on the engine dyno: the level (dBFS, rms over 2 s after 3 s settling) and the octave bands 63 Hz to 16 kHz,
  for item 17, item 17 + P and item 17 + K. Renders stay in out/, never committed.
- **Predictions:**
  - torque and power under P within 2 % of item 17's at every speed on the economy four and the turbo six, with
    the largest move at the top speed;
  - the default V8 identical to the bit;
  - the V8's level within 0.5 dB at 3000 rpm and within 1 dB at 7000 rpm, and no octave band moving more than
    1.5 dB;
  - K within 0.3 % and 0.3 dB everywhere.

**6.4 The cost.** The exponent is 7 (gamma 1.4, the same gamma as the pipes' impedance), an integer, so the law
is four multiplies (y^2, y^4, y^4 y^2 y), not a `powf`. K's tail is one `expf`, only below the knee. Both run only
on the exhaust side's open valves, inside the solve's evaluations.
- **Measured:** whole-program cost on the flat-plane V8 and the twin-turbo six (`tee-fuzz --play`, 9 alternated
  runs, % of a core), item 17 against item 17 + P and + K, stated in R against Q's budget (the card allows 1.6 R;
  Valve::flow is 24 % of R on Q's profile).
- **Prediction:** under 1 % of R for either form, within the run-to-run noise.
