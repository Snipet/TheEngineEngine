# Item 15 stage 1: T's read of the two-stroke (10 Dec, 22:23 UTC by `date -u`)

The patch is docs/handoffs/patches/d-item15-stage1.patch (sha256 00ec13bc...). I applied all ten commits with `git am` on
3605efe7 in a scratch worktree, and changed nothing under sim/ in the repository. Line numbers are the patched tree's.
**Verdict: right as patched for the two-stroke.** There are two follow-ups for stage 2, both small: the pipes' gas
(G's) and one density literal of mine. No failures on the scratch tree: `tee-tests-core "[air]"` passed 6 cases of 6;
`tee-tests-twostroke "~[nightly]"` passed 18 of 18.

## 1. The sites

| Site | Verdict | Why |
|---|---|---|
| cylinder2.fm:422 `vE.pAmb = pAir;` (commit 5) | **right as patched** | See 2. |
| cylinder2.fm:425 `ppE = fmaxf(pAir + 2 bE + zE qEa, 8000)` | **right as patched** | The same pipe pressure as the Valve's `pq` (duct.fm:682), now the same outside on both sides. Before commit 5, they agreed at 101325 only. |
| twostroke.fm:39, :216 `pAirSeen` | **right as patched** | Set at the head of every step, so it follows a pressure written while running. |
| twostroke.fm:205 `rhoAir`, the delivery ratio's density | **right as patched** | The delivery ratio is defined against the ambient air's density (Blair), so the outside, at the outside's temperature. 0 (never stepped) falls back to 101325: a rig reading it before a step. |
| cylinder2.fm:272, :283 `reset`: `p = pAir`, `pc = pAir` | **follows the outside**; untouched, and needs nothing | `pAir` comes from `two.configure` (engine.fm:566, `spec.env.pressure` since commit 1; it was the literal at 3605efe7:540). A pressure written while stopped re-runs `configure` (`dialsMoved`, :846), so a stopped two-stroke's cylinder and crankcase rest at the new air at once. |
| cylinder2.fm:387 the reed's drive `(pAir - pc) / tsReedFull` | **follows**, untouched | It already read `pAir`. `tsReedFull` is the drop that fully opens the petal: a spring's stiffness, not an atmosphere. **It stays.** |
| cylinder2.fm:430 the inlet `orifice(pAir, tAir, pc, tc, ...)` | **follows**, untouched | Absolute both sides, with no literal. |
| cylinder2.fm:429 the transfers `orifice(pc, tc, p, t, ...)` | **needs nothing** | Crankcase to cylinder: two absolute pressures inside the engine. |
| Scavenging (cylinder2.fm:436-480), the burn, the dilution law | **needs nothing** | Masses and shares only; no pressure is read. |
| cylinder2.fm:263 `lastCap = 0.1 vd x 1.18` | **should follow (stage 2, mine)** | 1.18 kg/m^3 is the air's density at 1 atm. The cap is meant as a *volume*: a tenth of the swept volume, the column by the port that a returning wave pushes back first. At 70 kPa the cap holds 1/0.69 of that volume. The effect is small: it only orders which gas goes back first. The cure is to scale it by the outside's ratio in the step (setup is never handed the pressure). That puts a 101325 under rule 12, or the cap can take the step's `pAir / (287 tAir)`. The second changes the bits at the default unless `tAir` gives 1.18, so it is the first, with an allow line. |
| chamber.fm:80, :191 the pipe's `Duct::set` (header to stinger, the silencer) | **should follow, with G's stage 2** | Through duct.fm:347 (z), :348 (rho), :321 (nu), :691 (gk), every one still 101325 in stage 1 (G's read). When `Duct::set` takes the pressure, `ExpansionChamber::build` and `retune` hand it on. `retune` runs only when the pipe's sound speed moves 0.5 m/s (twostroke.fm:191), so a pressure change needs a retune of its own (`pAirSeen` against the last one). That is mine to write with G's change. |
| chamber.fm:218-219 the endless end, `aMean` | **stays** | Gauge waves; only the rig's anechoic baseline. |
| The pipe's open end, chamber.fm (`lossHold` with `kf`, `kr`) | **follows with :348** | `lossKap(..., seg[i].rho, ...)`: the density comes from the duct (above). |
| The walls' heat, cylinder2.fm `hA = hA0 (0.6 + rpm / 2500)` | **not a literal, a note** | A coefficient fixed in pressure, where Woschni's goes as p^0.8. At 70 kPa the walls take a larger share of a smaller charge. The cylinder's gas leaves cooler and the pipe runs cooler (measured below). A model choice, not item 15's. |
| engine.fm: `scopeTwo`'s `pipePressure`, `scPe`; `tsCrankcase`'s fallback (:2027) | **right as patched** | The outside plus the gauge waves; the outside when there is no two-stroke. |

## 2. `vE.pAmb = pAir;`: the value and the place

- **The value is right.** `pAir` is the step's own argument. Engine hands it as `spec.env.pressure` (engine.fm:1226), the
  same float `airToParts` gives the four-stroke's Valves. It is the outside that :425 counts the same flow's mass at.
- **The place is right.** It comes before the solve (:423) and runs every sample. `airToParts` does not reach `two.cy[].vE`, and
  the step's line covers a pressure written while running and while stopped, with no configure. The cost is one
  store a sample. A single line in `airToParts`, looping over `two.cy[c].vE`, would also do, but it would need the
  rebuild to run first.
- **No second holder.** `vE` is the two-stroke's only `Valve`. The transfers and the inlet are cylinder2.fm's own
  `orifice()`, absolute on both sides with no literal. The chamber holds no `pAmb`; its 101325s are in duct.fm (1 above,
  stage 2). In the patched tree, `grep 101325 sim/core/twostroke/` finds only twostroke.fm:205's fallback.

## 3. The rarefaction floor (cylinder2.fm:425, duct.fm:682)

**Leaving the two-stroke on today's law is right for this model.** Its Valve is the closed form with a fixed count of
passes: no converged root, no `conv`, nothing for a `faceP()` to sit in. Since commit 5 the floor is one law on both
sides: `max(outside + 2 bE, 8000)` in the Valve's `pq` and in `ppE`.

**What a deep rarefaction does there today:** the pipe's pressure at the port is held at 8 kPa. Down there the port
is choked (the cylinder at around 1 bar against 8 kPa), so the mass flow is set by the cylinder's state alone. The floor
only sets the density the volume flow is counted at, and `mE` uses the same floor, so the mass stays consistent.
The flat spot is in the wave the port sends back into the header (`z g q` counted from 8 kPa).

**Measured** (the mx125 in the engine, full throttle on the dyno, counting exhaust-open samples where
`pAir + 2 bE < 8000`; a scratch counter, never committed):

- **At 101325:** it never binds from 6500 to 12 000 rpm. The deepest `pAir + 2 bE` is 17.2 kPa, at the torque peak.
  A first sweep, settled a shorter time after the start, saw 13.3 kPa at 8500 rpm.
- **At 70 kPa:** it binds on up to 11 % of open samples, at 7500 to 7950 rpm and 9236 to 10 750 rpm (0 elsewhere).
  The linear wave asks for as low as -0.6 kPa absolute.

That depth is mostly stage 1's mismatch: the waves' impedance is still sea level's (duct.fm:347), so the same port
flow makes waves 1/0.69 too strong against the mean. With G's stage 2 the asks scale by about 0.69, to roughly 12 kPa
at the peak, above the floor. Even binding, the cycle's work did not show it: the indicated ratio at the peak is 0.687
against the air's 0.69 (below). After stage 2 I would count again with the same counter.

## 4. The prediction and the measurement

**Written before any run** (22:18:43 UTC by `date -u`). The mx125, full throttle at its torque peak, brake torque at
70 kPa over 101325: **0.62 to 0.68, centre 0.65.**
- Under the air's 0.69: friction does not scale with the air (-0.04 to -0.05 at a friction share near 15 %), and the
  walls take a larger share of a smaller charge (-0.01 to -0.02).
- Above it: the pipe's waves are too strong against the mean in stage 1, so a deeper suction and plug and better
  trapping (+0.02 to +0.05). The pump's delivered mass scales with the density.
- The floor binds more often at 70 kPa.

**Measured** (22:21 UTC, the scratch tree with the ten applied, the engine at 48 kHz, warm, each point held 1.5 s
then averaged 0.6 s, in 250 rpm steps from 6500 to 12 000; brake torque `engine.torque`, IMEP `engine.imep`):

| | Torque peak | Brake | IMEP | Delivery | Trapping | Pipe gas |
|---|---|---|---|---|---|---|
| 101325 Pa | 9948 rpm | 10.98 N m | 6.84 bar | 1.003 | 0.605 | 949 K |
| 70 kPa, the same speed (10 064) | | 6.97 N m | 4.70 bar | 1.013 | 0.603 | 884 K |
| 70 kPa, its own peak | 9442 rpm | 7.12 N m | 4.73 bar | 1.045 | 0.596 | 869 K |

- **Brake ratio:** 0.635 at the same speed, 0.648 peak to peak. **IMEP ratio:** 0.687 at the same speed, 0.692 peak to peak.
- **Friction:** 2.6 N m at 101325 (19 % of the indicated 13.6) and 2.4 at 70 kPa. The friction model reads the cylinder's
  peak pressure.

**Right on the number, partly wrong on why.**
- **Friction:** a larger share than I took (19 %, not 15 %). It alone accounts for the ratio being under 0.69.
- **The waves:** the gain I expected did not show. The indicated ratio is the air's to 0.003, and delivery and trapping
  barely move.
- **The band:** I missed that it moves down 5 % (9948 to 9442 rpm). The fixed wall coefficient leaves the gas cooler,
  the pipe runs 65 to 80 K cooler, and the tuned speed goes as sqrt(T): sqrt(869/949) = 0.957.
- **The floor:** it binds as predicted.

## What I would listen to

The mx125 at 70 kPa pulling through 8000 to 11 000 rpm: whether coming on the pipe lands about 500 rpm lower and
softer, and whether the over-strong waves of stage 1 (the floor binding) make the header's ring harsher than at sea
level. Nobody here can hear it.
