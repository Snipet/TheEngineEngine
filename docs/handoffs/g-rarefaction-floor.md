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

## 7. The counts (10 Dec, run 21:37 to 22:09 UTC by date -u, pushed 22:10; scratch trees only, nothing under sim/ touched)

**Trees.** "The tip" is sim c9681433, unchanged. "Item 17" is 7f7219ea cherry-picked onto the tip, clean (local
9c21bfec). P and K are item 17 plus the face law, made by a script (scratchpad x060/mkface.py) on the exhaust side
only:
- the converged solve's `pq`, both branches' `pp` and `r`;
- cylinder.fm's `ppE`, exhaust.fm:1136.

The tip and item 17 reproduced 27 Nov's figures exactly (396.50 N m, 6 of 51; 392.28 N m, 16 of 51), so the
rebase moved nothing.

**The counter** (the V8's top point, a point's converged exhaust solves, about 453,000 to 504,000):

| condition (the pipe at rest) | count | share |
|---|---|---|
| under the outside (where P acts) | 314,000 to 349,000 | about 70 % |
| under the knee, half the outside (where K acts) | 27,000 to 30,000 | about 6 % |
| under today's 8000 Pa floor | 458 to 484 | about 0.1 % |

Prediction 4 held (knee far above 458).

**Bracket faults, a finding against item 17 itself, not the law.** Solves whose starting top leaves F below zero
by more than the solve's own tolerance: 2 to 8 a point, the same on item 17 alone (today's linear face) as on P and
K. Counted without the tolerance it was about 1000 a point on all three. The cause is the cold top
`C Psi(r0) / pq`: it assumes Psi falls with the ratio, but `psiOf` is the table's `t(r) sqrt(1 - r)`,
interpolated, and not monotone between its nodes in the choked range. Such a solve closes on the top, a hair under
the root, and is counted finished. It has to be mended before item 17's patch (a top a little above Psi's table
maximum, or Psi clamped to psi* under rc). The X-051 cases cannot see it.

**X-060, by the rule of §6.1:**

| tree | at 51: over 0.005 | at 153 | V8 top torque (mean, 153) | verdict |
|---|---|---|---|---|
| the tip | 6 | 19 | 396.48 N m | (reference) |
| item 17 | 16 | 36 | 392.27 | no cure (34 or over); within the "not decided" band 27 to 39 |
| item 17 + P | 6 (predicted 3 to 9: held) | 18 | 391.96 | cure |
| item 17 + K | 8 (predicted 11 to 18: **wrong**) | 24 | 392.08 | cure |

K's 8 of 51 sat in the undecided 8 to 14, so all three trees took 102 more nudges (item 17 beside them). P beats K
only by 6 at 153, under the 11 the rule asks, so the two forms are the same number. **By the page, K is the form I
propose: the null-keeping one.** And by §5, **my mechanism was wrong**: the settle tail comes from the clamp's flat
spot, not from how deep the floored pressure is. Item 17's torque correction (-1.1 %) stays under both forms.

**What they move** (the predictor's 5-point curve, 17 nudges a tree; torque in N m, mean +- sd, change against
item 17):

| build | rpm | the tip | item 17 | + P | + K |
|---|---|---|---|---|---|
| default V8 (exhaust.model 0) | all five | identical | identical | identical | identical to the printed 0.01 N m |
| economy four | 1000 | 104.35 (+0.12 %) | 104.23 | +0.07 % | +0.00 % |
| | 2325 | +0.03 % | 131.46 | +0.05 % | +0.03 % |
| | 3650 | +0.10 % | 135.87 | +0.02 % | -0.02 % |
| | 4975 | +0.24 % | 139.64 | +0.01 % | +0.01 % |
| | 6300 | +0.55 % | 133.46 | +0.08 % | -0.05 % |
| twin-turbo six (archetype) | 1000 | +0.04 % | 294.60 | +0.01 % | 0.00 % |
| | 2425 | -0.88 % | 558.72 +- 8.67 | -0.66 % | 0.00 % |
| | 3850 | -0.25 % | 507.34 +- 2.82 | -0.20 % | -0.08 % |
| | 5275 | +0.01 % | 462.86 | +0.01 % | 0.00 % |
| | 6700 | +0.04 % | 438.45 | -0.01 % | 0.00 % |

Power moves in proportion. The predictions held: P within 2 %, K within 0.3 %, the default V8 a null. The
largest move, -0.66 % under P on the six at 2425 rpm, is inside that point's own spread (+- 7.7 N m). K is
identical to item 17 at every point that never reaches the knee.

**The X-051 cases on both forms** (`tee-tests-exhaust "*X-051*"` on the tip tree with each form's files in
place): all 4 cases pass, 266 assertions on each. Chatter 0 and unfinished 0 on all nine boosted builds' start, pull
and lug. The turbo six's pull reads 228 on the passes and 0 converged. The hazard's root is kept; with the model
off, the switch is not heard. So by §6.2, P's law with the valve open shows nothing wrong (and the bracket faults
above are item 17's, equal on all three).

**The sound** (the flat-plane V8 held on the engine dyno at full load, 3 s settling then 2 s; the listener's default
output; one render a tree; renders in out/g-x060, not committed). The level in dBFS, then each octave band's change
against item 17 in dB:

| rpm | tree | level | 63 | 125 | 250 | 500 | 1k | 2k | 4k | 8k | 16k |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 3000 | the tip | -14.82 | +0.71 | +0.16 | -0.01 | -0.03 | -0.10 | +0.11 | +0.08 | -0.08 | +0.12 |
| 3000 | item 17 | -14.81 | | | | | | | | | |
| 3000 | + P | -14.61 | **+11.77** | +1.50 | -0.02 | -1.16 | -0.96 | +1.20 | +1.11 | +1.02 | +1.07 |
| 3000 | + K | -14.81 | +0.30 | +0.05 | +0.11 | +0.19 | -0.26 | +0.05 | -0.05 | +0.02 | +0.20 |
| 7000 | the tip | -15.01 | +0.04 | -0.12 | -0.21 | -0.17 | +0.05 | -0.04 | +0.01 | -0.22 | -0.31 |
| 7000 | item 17 | -14.95 | | | | | | | | | |
| 7000 | + P | -14.90 | -0.11 | -0.20 | +0.03 | +0.04 | -0.05 | -0.14 | +0.05 | -0.01 | +0.04 |
| 7000 | + K | -14.97 | -0.11 | -0.42 | -0.12 | -0.07 | -0.11 | -0.04 | -0.19 | -0.11 | -0.12 |

**P at 3000 rpm is a change the owner would hear.** The 63 Hz band rises from 35.0 to 23.5 dB under the render's
total (still 21 dB under the 250 Hz band, the firing's). The engine's half order (25 Hz) rises 9.5 dB and its
first order (50 Hz) 3.2 dB: a sub-firing beat, a lope. The 500 Hz to 1 kHz bands fall about 1 dB, and those from
2 kHz up rise about 1 dB. My prediction for P (no band over 1.5 dB) was wrong at 3000 rpm and held at 7000. K held:
level within 0.02 dB, every band within 0.42 dB; that is a little over the 0.3 I predicted, at 125 Hz, 7000 rpm.
One render a tree, so a band's change under about 0.5 dB is not a finding.

**The cost** (`tee-fuzz --play <v8|turbo-six> pull exhaust.model`, % of a core, 7 rounds in both orders, serial;
P and K without the scratch check):
- **The V8:** medians tip 27.3, item 17 29.4, P 28.2, K 27.1.
  - Item 17 against the tip: +3.3 % in the pairs' median (-1.6 to +7.6).
  - P and K against item 17: -2.4 % and -7.8 %.
- **The turbo six:** medians 21.5, 21.5, 21.3, 22.6.
  - Item 17 against the tip: +2.3 % (-1.4 to +2.2).
  - P and K against item 17: +0.5 % and +0.9 %.

K cannot be cheaper than item 17 (it adds work), so the host's noise on one pair is about +-5 %. **P's and K's
cost is not resolvable from item 17's here; under 1 % of R by the operation count (§6.4) stands as a reading, not a
measurement.**
**A correction to 27 Nov:** item 17's "+0.7 %, within the noise" in docs/plan/x051-valve-solve.md was played with
switches `none`. With every model off, item 17's gate keeps it from running, so that figure compared two identical
programs and measured nothing. Measured with exhaust.model on, item 17 costs about +2 to +3 % of the program (in
the noise's range, both builds the same sign). On Q's figures that is about +0.03 to +0.05 R on builds at 1.40 to
1.49 R, with no margin under the card's 1.6 R. Q's own host and method should give the figure of record.

**Summary for the lead's ruling.**
- K (the knee and its tail) cures X-060 as well as P does at 153 nudges (24 and 18 against item 17's 36 and the
  tip's 19; the same number by the rule).
- K keeps the null above the knee (94 % of the V8's top-point solves), moves torque under 0.1 % and the sound under
  0.5 dB, and passes the X-051 cases.
- P moves 70 % of solves, and the V8 at 3000 rpm by an audible low-order beat: a change for the owner's ears and a
  re-bake.
- Before any patch, item 17's cold-top bracket fault (2 to 8 solves a point) needs mending, and its five item-15
  lines become `faceP` calls under K.

## 8. Ruled (the lead, 22:16 UTC): form K lands; P is off the table (recorded 22:20 UTC by date -u)

**P, the physical law not taken.** The simple wave's law for rarefactions, (1 + s/7)^7, is the gas's own. On
X-060 it cured no better than K: 18 of 153 against K's 24, the same number by §6.1's rule. It moves about 70 % of
the converged exhaust solves on the V8's top point, against K's 6 %. And it puts a half-order lope on the flat-plane
V8 at 3000 rpm: the 63 Hz band +11.8 dB, the half order +9.5 dB, the first +3.2 dB, the 500 Hz to 1 kHz bands
about 1 dB down and 2 kHz up about 1 dB up. So it changes every builder build's sound and needs a bake-day, for a
cure K gives as well. Its figures stay in §7. No renders go to the owner, and nothing of P is kept in the patch.

**The two-stroke stays on today's law** at cylinder2.fm:424 (`fmaxf(outside + 2 bE + zE qEa, 8000)`, the floor
and all). Its Valve has no converged solve and no face law. The comment there goes through the integrator.

**Next** (the lead's order):
1. item 17's bracket mend, with a case that fails today;
2. the patch file: item 17, the mend and form K, on item 15's ten-commit file with D2's X-085 over it; the 70 kPa
   case, the X-051 cases, ref.null and test 2; X-060's count at 153 on the patch as built.

## 9. The patch file: item 17, its bracket mend and form K (written 23:04 UTC by date -u; scratch, nothing landed)

**docs/handoffs/patches/g-item17-x060.patch** (sha256 1d86aeaf..., three commits). Apply it with `git am` on 3605efe7,
after d-item15-stage1.patch (ten commits, 00ec13bc...; tree 779c2716) and d2-x085.patch (8bff9bc5...). The result
is tree 44b5c933, identical to the tree built and tested.
1. **aa2a0a4b, item 17 on item 15.** The converged solve (X-051) as it stood on 27 Nov, plus: its pipe at rest
   and its floor counter take `outside()`; gk is shared by both solves as `Valve::gkOf(float z)`, keeping
   lint-air.allow's line verbatim (no allow change: the integrator's read).
2. **4fa3b29a, the bracket mend.** The converged solve's Psi is psi* below rc and never over it (the table's t,
   interpolated, rose between nodes by up to 1.1e-4 of psi*, so a top could lie under its root). I took the clamp,
   not a raised top. The clamp makes the solve's premise true: Psi never rises with the ratio, so both tops
   bracket. A raised top would have left F non-monotone, with roots ambiguous by 1e-4. Nothing moves with the
   models off: the passes keep the table. With item 17 on, answers move up to 1.1e-4 in the choked range (the
   hazard's root 0.0377287 to 0.0377276). **The case that failed before:** "the valve's converged solve starts
   from a top that brackets its root": 4098 of 16000 tops under their root (worst -1.11e-4 of C psi* at r0 0.539)
   before, 0 after. The hazard's input was found under the old law; it is not re-searched for an exact float hit
   under the clamp.
3. **5e9b5917, form K.** `Valve::faceP` (the linear pressure at and over half the outside, `0.5 pOut exp(2 (pl/pOut -
   0.5))` under it, C1 at the knee, a 1000 Pa guard counted in valveFloored).
   - Where: both branches of the converged solve, the cylinder's exhaust mass (`ppE`) and the backflow's
     (exhaust.fm:1136, `faceK`), all gated by one expression, `convE` (the integrator's read).
   - What keeps the clamp: the passes and the two-stroke (cylinder2.fm, a comment says so), and builds that run
     the builder's pipes under boost.model alone (item 17's per-side gate, as ruled 27 Nov).
   - The counters: summed over lay.n, cleared at Cylinder::reset (per configure).
   - Cases:
     - the face's law: its own at and over the knee, C1, rising, over the guard at the deepest measured;
     - the solve under a stated 70 kPa, on the linear side and on the tail, against the double root at 70 kPa
       (it fails by 26 % with the solve at sea level);
     - the V8's top point floored 0 (501 at commit 2);
     - the model-off null at 70 kPa as well as at 101325;
     - the nightly's floored asserted 0 on the nine boosted builds.

**As built:**
- All X-051 and X-060 cases pass: 8 cases, 4337 assertions.
- ref.null (all 11) and exhaust.engine-1 and -2 (test 2) pass.
- **The whole default tier on the final tree: 621 of 622 in 10 min 57 s, -j4, 22:51 to 23:02 UTC.** The one red
  is host.sim.bakes, the window's known red for any sim change: the knock key holds the program's source hash
  until P bakes. assistant.sim passed on this worktree's path.
- **X-060 at 153 nudges, the base (item 15 + X-085, sim 3a46cb77) against the patch:**

  | tree | over 0.005 | V8 top torque | floored, chatter, unfinished |
  |---|---|---|---|
  | the base | 19 | 396.48 N m | n/a |
  | the patch | 18 | 392.16 N m | 0, 0, 0 on all 153 |

  The base reproduces the tip (item 15 is a null at 101325 here). The final tree gives the 153 lines identical
  to the run before the integrator's read.
- **The cost:** "+2 to +3 %, this host, pair noise +-5 %" (item 17 against the tip, model on). The figure of record
  is Q's, on its host and method.
- **The integrator's read** (22:58 UTC): all five of G's places in its files. cylinder.fm's reset and ppE,
  engine.fm's gate and telemetry sums, cylinder2.fm's comment.

## 10. Which shipped builds the patch moves: G's prediction, before Q's run (written 23:11 UTC by date -u)

For Q's list of builds not identical to the bit with g-item17-x060.patch, against the same tree without it (the
ten + X-085). By reading the gate, not by any run:
- **Expected to move: exactly the 83 build files with exhaust.model on** (77 "Builder", 6 "1"), all four-strokes,
  valveSolve at its default 1. On them every exhaust valve's flow is the converged root, not the passes, so every
  one moves, whether or not it ever reaches the knee.
- **Expected identical to the bit: the other 223.** That includes the 31 with exhaust.model off and a boost model
  on (boost/roots-v8, boost/turbo-four, boost/twin-turbo-v8, 28 combo findings and the like). They keep the passes
  and the clamp even where the builder's pipes run under boost alone (builderImplied): item 17's gate is
  exhaust.model's own. The default V8 (content/builds/default.json) is among them.
- **No two-stroke** has exhaust.model on, so none is in the 83 (their Valve never converges in any case).

Any of the 223 moving, or any of the 83 identical, is a fault of the gate, and I would read it before anything else.
The 83 by name:
- archetypes/air-cooled-flat-six-36.json
- archetypes/big-block-74-pushrod-v8.json
- archetypes/big-bore-70-pushrod-v8.json
- archetypes/boxer-four-turbo-unequal.json
- archetypes/diesel-20-common-rail.json
- archetypes/economy-four-15.json
- archetypes/flat-plane-v8-39-twin-turbo.json
- archetypes/flat-plane-v8-45.json
- archetypes/four-cam-v8-50.json
- archetypes/hot-hatch-16-16v.json
- archetypes/inline-five-turbo-rally.json
- archetypes/kei-660-triple-turbo.json
- archetypes/pickup-diesel-67-inline-six.json
- archetypes/pushrod-v6-38.json
- archetypes/rotary-twin-13.json
- archetypes/rotary-twin-na-side-port.json
- archetypes/small-block-57-carb.json
- archetypes/straight-six-32-high-rev.json
- archetypes/straight-six-twin-turbo-30.json
- archetypes/supercharged-v8-62.json
- archetypes/three-cylinder-10-turbo.json
- archetypes/tractor-15-inline-six.json
- archetypes/turbo-four-20-gdi.json
- archetypes/twin-cam-roadster-18.json
- archetypes/twin-turbo-hot-vee-v8-40.json
- archetypes/two-stage-cam-20.json
- archetypes/v10-52.json
- archetypes/v12-65.json
- archetypes/v6-35-na.json
- archetypes/v6-35-twin-turbo-pickup.json
- archetypes/vr6-28.json
- combo/findings/x029-rotary-tiny-primary.json
- combo/pack/large-diesel-all.json
- combo/pack/small-four-all.json
- combo/pack/turbo-six-all.json
- combo/pack/turbo-v8-dual-all.json
- combo/pack/v8-all.json
- exhausts/dual-x-resonated-valved.json
- exhausts/four-4-2-1.json
- exhausts/glasspack-straight-through.json
- exhausts/log-manifold.json
- exhausts/reference-topology.json
- exhausts/straight-pipes.json
- exhausts/v8-180-degree.json
- exhausts/zoomies.json
- first.json
- parts/engines/air-cooled-flat-six-36.json
- parts/engines/big-block-74-pushrod-v8.json
- parts/engines/big-bore-70-pushrod-v8.json
- parts/engines/boxer-four-turbo-unequal.json
- parts/engines/diesel-20-common-rail.json
- parts/engines/economy-four-15.json
- parts/engines/flat-plane-v8-39-twin-turbo.json
- parts/engines/flat-plane-v8-45.json
- parts/engines/four-cam-v8-50.json
- parts/engines/hot-hatch-16-16v.json
- parts/engines/inline-five-turbo-rally.json
- parts/engines/kei-660-triple-turbo.json
- parts/engines/pickup-diesel-67-inline-six.json
- parts/engines/pushrod-v6-38.json
- parts/engines/rotary-twin-13.json
- parts/engines/rotary-twin-na-side-port.json
- parts/engines/small-block-57-carb.json
- parts/engines/straight-six-32-high-rev.json
- parts/engines/straight-six-twin-turbo-30.json
- parts/engines/supercharged-v8-62.json
- parts/engines/three-cylinder-10-turbo.json
- parts/engines/tractor-15-inline-six.json
- parts/engines/turbo-four-20-gdi.json
- parts/engines/twin-cam-roadster-18.json
- parts/engines/twin-turbo-hot-vee-v8-40.json
- parts/engines/two-stage-cam-20.json
- parts/engines/v10-52.json
- parts/engines/v12-65.json
- parts/engines/v6-35-na.json
- parts/engines/v6-35-twin-turbo-pickup.json
- parts/engines/vr6-28.json
- parts/exhausts/h-pipe-dual.json
- parts/exhausts/long-tube-x-pipe.json
- parts/exhausts/open-race.json
- parts/exhausts/sport-cat-back.json
- parts/exhausts/stock-quiet.json
- parts/exhausts/truck-stack.json

## 11. Item 17 refreshed on item 15 stage 2 (21 Dec, 18:07 UTC by date -u): g-item17-x060-029.patch

The lead's ruling of 17:24: stage 2 early, item 17 refreshed on it.

**docs/handoffs/patches/g-item17-x060-029.patch** (sha256 87c5e84539cad41bb9b28350162c428fdfe745e401b2aa9f8a79e3b75fc9e75a,
3 commits; replaces g-item17-x060.patch in the stack). Apply it with `git am` after:
694da7ce, i-bore-cap.patch, item15-stage2-029.patch, the integrator's lint-air.allow commit, n1-overrun-mends.patch
(fc0da041) and g-n1-mend-iii.patch (50b812f2).
- Built and tested on the cap's first version (ff215ef7; tree 3af9b925), with a stand-in for the integrator's allow
  commit (its wording of 10 Dec).
- It applies as well on the cap's second version (31bb2acf); the result is tree bea7a31d, differing only by the cap's
  own lines.
- Items 19, 20, M and D2, which come between in the stack, were not on my tree.

**What changed against 1d86aeaf:**
- gkOf's body is the passes' line as stage 2 left it: `1.4f * outside()`, no literal, no allow line.
- ValveTest's double reference takes gk at p0.
- The harness keeps (iii)'s slugBurn beside item 17's functions.
- faceP now sits above gkOf's comment, not between it and gkOf.
- Commit 1's message is reworded for gk.

**On its tree:**
- tier 746/747 in 15 min 48 s at -j4 (host.sim.bakes only);
- the X-051, X-060 and (iii) cases, 9 cases, 4344 assertions;
- lint ok;
- the V8's top point floored 0, the turbo six 228 to 0, the bracket 0 of 16000, the 70 kPa root kept.

Stage 2 is a null at 101325 on all 306 builds, so item 17's figures measured without it stand: X-060 at 153,
Q's cost, and the table of the 83 (docs/handoffs/item17-impact-83.csv: valveSolve 0 and 1 per build, one binary on 694da7ce + the cap + item 17; sent to the lead 17:45).

**Filed 21 Dec for the ruled order** (18:41 UTC by date -u):
- (iii) for the new order: docs/handoffs/patches/g-n1-mend-iii-029.patch (sha256 31d8af03e7c30b9915644a8b0f2413d6f6fd83b23585441bc6dfb8300942362a). Apply with `git am` on the
  cap + item15-stage2-029 + the integrator's allow commit + n1-overrun-mends (fc0da041). It ran in that stack's tier
  with item 17 above it; it was not tested alone.
- The table of the 83: docs/handoffs/item17-impact-83.csv (sha256 8a9e43e4703d07fd3295eee0a9727d068c222e7c8af20f2c93b2b2373c861380).
- Its page, with the cited figures: docs/handoffs/item17-impact.md.

**Item 17 with the exhaust hold** (the lead's ruling of 21 Dec 20:05; filed 21:18 UTC by date -u):
- docs/handoffs/patches/g-item17-hold-029.patch (sha256 44bd746fe3f7e76b21fc6c69d7ddc84705be3be4a3f1ae59db1bec3666d3c5b5): one commit, after g-item17-x060-029 and N1's
  n1-x089-bound-029 and n1-itb-books-029.
- The pair's table: docs/handoffs/item17-hold-impact-83.csv (sha256 108a0e771fcad56c068892f58cb32b5e2633183dfd200c146dc97dfeb9f7f89c), with its page docs/handoffs/item17-hold-impact.md.
