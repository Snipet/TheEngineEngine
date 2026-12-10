# Items 3 and 11: the gate loop on the limiter, the vanes past the reversal (N2, 10 Dec; reads, scratch only)

Line numbers are on the branch's sim/boost/machine.fm at 9424af3d. Every experiment below was made on a scratch tree
(the step A worktree, which is identical to the tip when nothing is baked) and reverted. The case:
tests/sim/calibration/boost/LimiterMeasure.cpp (hidden), the rally five on the bench on its spark-cut limiter, 2 s of
block rows after 3 s.

## Item 3: the rally five's boost on its limiter

### What it is not (each a prediction, measured, wrong)

| change (scratch) | predicted | Burned swing, bar | period |
|---|---|---|---|
| none (today) | | 0.844-1.834 (0.99) | 0.48 s |
| none, spring alone (no target) | | 0.713-1.157 (0.44) | 0.35 s |
| the poppet's push and the feed-forward from a 0.1 s mean of the housing's pressure (1340, 1372) | most of the cycle gone | loop 0.932-1.819 (0.89); spring alone 0.656-1.295 (0.64, larger) | 0.45 / 0.38 s |
| the gate's span doubled, 30 → 60 kPa (723) | spring-alone swing halved | loop 0.958-1.904 (0.95); spring alone 0.835-1.315 (0.48) | 0.49 / 0.38 s |
| the integral's gain halved, 1 → 0.5 a second (1343) | swing −30 % or more | 0.858-1.971 (1.11, larger) | 0.49 s |
| the proportional gain doubled, 0.15 → 0.3 (1346) | less effect than the integral | 0.866-1.856 (0.99) | 0.44 s |
| the gate's diameter 30 mm / 40 mm (boost.gateDiameter; matched today) | swing halved | 0.950-1.730 (0.78) / 0.799-1.795 (1.00) | 0.59 / 0.39 s |

So it is not the push's pulsation, not the gate's own gain, not the loop's gains, and not the gate's size.

### What it is, as far as read

1. **It is driven, not self-sustained.** Off the limiter, at a steady 6800 rpm on the engine dyno, Burned, the same
   build and loop hold 128.3-131.8 kPa (±1.4 %), the gate 0.37-0.40, with a ripple on about 0.45 s. The loop has a
   lightly damped mode there; on the limiter something excites it to ±40 %. This corrects my 26 Nov page
   (docs/measurements/calibration/boost/rally-five-limiter.md), which called it a self-sustained limit cycle of the
   gate and loop.
2. **The burns' heat moves with the cycle.** In 0.1 s means:
   - the heat is high while the boost climbs and the gate opens (500-1300 kW);
   - it is near zero as the boost falls (0, 169, 124, 0 kW at 5.38, 5.86, 6.34 and 6.73 s);
   - the limiter's cut share (0.56-0.89) and the rpm show no 0.45 s rhythm.
   At every peak the gate is already full open (0.98-1.00) while the boost still rises. Suspected, not shown: a
   boost → charge → cut charge's heat in the pipe → turbine → boost path, a feedback outside the loop's reach, through
   G's burns.
3. **The feed-forward's push term is a part of it.** `ff = 1 − (spring − push0)/target` (1340-1341) cancels the
   poppet's own opening by the exhaust, so a rise in housing pressure raises the duty and shuts the gate.
   - Without the push term (ff = 1 − spring/target, scratch): Burned 0.868-1.754 (0.89, −10 %); Carved 1.126-1.319
     (0.19 against 0.34, −45 %), its period 0.17 s.
   - Measured, the only change of the six that helped both.

### Design (to the lead; none of it ruled obvious by its own measures, so no patch)

- **(a), first:** take the exhaust's push out of the feed-forward (1340-1341). The feed-forward then states the
  bled signal's share alone, and the poppet's push keeps its own damping. Measured above: −10 % Burned, −45 % Carved
  on the limiter. Before a patch, to be measured on every wastegate build:
  - the steady state at its target, which moves by the push the feed-forward no longer cancels (the integral's
    authority, −0.6 to +0.2, must take it up);
  - first.json's tip-in at 3500 rpm, the case the feed-forward was built for (187 kPa → 133).
- **(b), the read before any cure for the rest:** an open-loop measure of the plant on the limiter. Hold the duty
  fixed (the ECU's own command path, `cmdVanes`'s twin for a gate, does not exist; a scratch hold will do), with
  Burned and Carved, to show whether the 0.45 s mode lives in the boost → burn → turbine path (G's heat) or in the
  shaft and the gate.

## Item 11: the vanes on the spring law past the gain's reversal (N2-38)

**The cause, file and line:**
- **machine.fm:1385, the spring law** (no target): `v = vaneMin + (1 − vaneMin) · clamp((signal − 0.8·spring) / (0.2·spring + span))`.
  It is a fixed schedule. Below 0.8 of the spring it shuts the vanes toward their minimum, whatever shutting does to
  the boost.
- **machine.fm:1394-1395, the back-pressure limit**, the only thing that stops it: it opens the vanes by an integral
  of the excess while the turbine inlet runs over 1.4 × the boost's absolute pressure.
- **The truck at 1300 rpm**, measured 26 Nov:
  - vanes 0.52 at the 1.4 limit (365 against 264 kPa abs): 165 kPa, 2551 N m;
  - the fixed nozzle (`boost.vanes` 0): 208 kPa, 2708 N m. Not the same as the vanes wide open: see the curve
    below, where vanes held at 1.0 never spool from 800 rpm.
- **Bisected:** the vane surge guard's removal (971a339e) on top of rule (b)'s stronger fixed nozzle (7e05b42d).

**The target loop** (machine.fm:1306-1325) does not reach this. Its vanes are `1 − u`, its integral is held while the
back-pressure limit holds the vanes (`vanesHeld`, 1409), and every shipped variable-vane build states a target.

**Design:** a floor on the vanes, from the turbine's own law, not from a new number.
- Each control step, at the present gas state, evaluate the turbine's work at the vanes' position v and at v − δ
  (`turb[t].work`, the same call the nozzle solve makes; δ = one control step's travel).
- Shut further only while that raises the work, so the vanes stop at the reversal.
- The same floor sits under the target loop's `1 − u`, so neither law can shut past the point where shutting still
  pays.
- δ is a derivative's step, not a tuned number.

**Predictions** (none measured):
1. The truck at 1300 on the spring law reads within 3 % of the fixed nozzle's 208 kPa, and the two N2-38 checks
   pass.
2. The shipped variable-vane builds (target loop) at their low cells move by under 1 %. Their vanes regulate above
   the reversal today: 2.0 0.38, pickup 0.49, tractor 0.44 at the 1.4 limit. To be measured: whether the floor or the
   limit binds first.
3. The null is unchanged (no variable vanes in model 0).

## Item 11's curve, measured (10 Dec 22:51 UTC)

The truck at 1300 rpm on the spring law, from 800 rpm, 15 s + 5 s, heat-settled. The vanes cannot be held from the
harness (`--hold boost.mach.cmdVanes` has no effect: the ECU rewrites it each step). So the back-pressure limit, the
law that sets them in this state, is moved instead. I predicted boost rising toward the fixed nozzle's 208 kPa as the
vanes open to 1.

| limit (× boost abs) | vanes | boost kPa | N m | turbine inlet kPa abs |
|---|---|---|---|---|
| 1.0 | 1.00 | 36.8 | 1559 | 138.9 |
| 1.1 | 0.72 | 188.0 | 2720 | 318.2 |
| 1.2 | 0.63 | 202.1 | 2690 | 363.1 |
| 1.3 | 0.57 | 184.0 | 2641 | 369.7 |
| 1.4 (today) | 0.52 | 162.9 | 2553 | 365.0 |

- **Wrong in part.** The boost peaks near vanes 0.63 (202 kPa) and falls on both sides. Wide open (1.0) the engine
  never spools from 800: a second, low state (37 kPa), so the vanes at 1.0 are not the fixed nozzle.
- **The reversal is between 0.57 and 0.63:** shutting from 0.63 to 0.52 loses 39 kPa while the turbine's inlet
  pressure barely changes (363 → 365 kPa abs).
- **Torque peaks nearer 0.72** (2720 N m, over the fixed nozzle's 2708): the pumping across the turbine costs more
  than the boost gains past it.
- **For the design:** a floor at the reversal holds about vanes 0.63, 202 kPa (0.972 of the fixed nozzle's 208:
  N2-38's 0.97 met, by a hair) and 2690 N m (0.993: its 0.95 met). Prediction 1 above is therefore "met at the
  reversal, by a margin of 0.2 %". A floor on torque (work against pumping) would sit nearer 0.72 and pass both with
  room, but needs the engine's pumping term, which the turbine's own law does not see. That is the choice for the
  lead: the floor on the turbine's work (no new number, boost-optimal), or on the engine's torque (better, but the
  machine would need the engine's pumping).
