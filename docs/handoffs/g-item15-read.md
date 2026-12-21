# Item 15 stage 1: G's read of its own sites (10 Dec, G)

Read on a scratch tree: the tip 47579943 (sim c9681433), d-item15-stage1.patch (sha256 793c37ac..., applied with
`git am`, four commits) and d-item15-stopped-air.patch on top. Line numbers are the patched tree's. Nothing was built
or run: sim/ is closed. Each line below is a reading of the code, not a measurement.

## The sites, one line each

| site | verdict | why |
|---|---|---|
| duct.fm:651-654, Valve's `pAmb` and `outside()` | right | Engine hands it to every core cylinder's vE and vI and to `exh.b.vLaw`. The guard (0 reads 101325) keeps a rig that builds the part alone, such as tests/sim/exhaust/harness.fm's `vt`, on the reference. |
| duct.fm:682, Valve::flow's `pq` | right | The pipe's pressure with nothing flowing is the outside's, on both sides: the exhaust pipe ends at the outside, and the intake measures its waves from it too (intake.fm's `pg = pPlenum - outside()`, `pEnds = outside()`). So vI's `outside() + 2 b` is the same reference. |
| exhaust.fm:53, Exhaust's `pAmb` | right | Handed as `exh.pAmb`. |
| exhaust.fm:915, the port gas's density (the thermocouple's Reynolds number) | right | An absolute pressure: the outside plus the port's mean wave. |
| exhaust.fm:1136, the backflow's mass | right | Must equal the cylinder's own reckoning of the same mass. cylinder.fm's `ppE` takes `outside() + 2 bE + zE qEa` in the same patch, so the two still agree at any pressure. |
| exhaust.fm:1789, `tel.exhaust.portPressure` | right | Absolute, as its name says. |
| slots.fm:87, XBuild's `pAmb` | right | Handed as `exh.b.pAmb`. |
| slots.fm:1226-1227, the flap's `pB` and its ratio `r` | right | Both are absolute pressures across the flap. Line 1229 then gives `mp->rho * pB / 101325`: the duct's density, held at 101325, rescaled to the flap's pressure. That is correct in stage 1 and is one half of a pair in stage 2 (below). |
| slots.fm:2303, `bangP()` | right | The bang's absolute pressure. It feeds the flame speed, whose reference pressure stays (below). |

**One Valve the patch does not reach (a finding, not my file):** the two-stroke cylinder's `vE`
(sim/core/twostroke/cylinder2.fm:42, called at :422 `vE.flow(p, t, bE, zE, aE, tPipe, 1)`) is never handed `pAmb`.
So at any stated pressure its solve takes `pq = 101325 + 2 bE`. The patched :424 beside it takes
`ppE = pAir + 2 bE + zE qEa` for the same flow's mass. Identical at 101325, so the null holds; at altitude the
two-stroke's exhaust port flow is solved against sea level while its mass is counted at the outside. The cure is one
line in cylinder2.fm's step, before :422: `vE.pAmb = pAir;`. It is the integrator's file (the core's); I name it, I
don't write it.

## 1. Stage 2: my literals, follow or stay

The rule I read them by: a literal that stands for **the pipe gas's mean pressure** follows the outside, because the
pipes' mean is the outside's. A literal that is **a correlation's or a calibration's reference** stays.

| site | follow or stay | why |
|---|---|---|
| duct.fm:347 `z = 1.4 x 101325 / (c a)` | **follow** | rho c / a = gamma p / (c a): the linear wave's impedance at the pipe's mean pressure. At 101325 a pipe at 70 kPa pushes back 1/0.69 too hard for a given flow, which is N1's "waves about 1/0.69 too strong against the mean". |
| duct.fm:348 `rho = 1.35 x 101325 / c^2` | **follow, with slots.fm:1229** | The gas's density at the mean pressure (its own comment already says "at the outside pressure"). slots.fm:1229 rescales this rho by `pB / 101325`, so the two move together: if :348 takes `outside()`, :1229's divisor takes `outside()` too, or the flap counts the outside twice. |
| duct.fm:321 `nu = mu / (101325 / (287 t))` | **follow** | Kinematic viscosity at the mean pressure (lower density, higher nu). It sets the wall's laminar loss. It is small, but it is physics, not a calibration. |
| duct.fm:596, the denominator `fmaxf(101325 + 2 mInF, 50000)` | **follow** (the 101325 only) | The gas's own pressure at that point, the outside plus twice the wave's mean. The 50000 floor stays: it is a guard. |
| duct.fm:596, the numerator `x 101325` with every `steep = 0.87 / 101325` (exhaust.fm:39-41, slots.fm's five) | **stay** | `steep` is used only as on/off elsewhere (duct.fm:447, :532). Its one value is here, where `steep x 101325 = 0.87`: the two literals cancel. The pressure dependence is all in the denominator. Changing one of the pair alone would be wrong. |
| duct.fm:691 `gk = 0.59 z / (1.4 x 101325)` | **follow, with :347** | (gamma + 1) / 4 over rho c^2, times z. With z proportional to the mean pressure, gk = 0.59 / (1.4 c a) does not depend on it. So :691 must take `outside()` exactly when :347 does. With only one of them, gk scales by 0.69 at 70 kPa. |
| slots.fm:2328 `(p / 101325)^be`, the flame's reference pressure | **stay** | The laminar flame speed's correlation (sl0 at 298 K and 1 atm, with exponents alpha and beta): its reference is a constant of the fit, as N1 keeps the spark's load reference and D2 the pump's stroke. The pressure dependence comes through `p = bangP()`, which already follows. |

So stage 2 for my pipes is one change of meaning: every Duct takes the outside as its mean pressure (:321, :347,
:348, :596's denominator, :691, and slots.fm:1229 with them). Two pieces stay: the steepening pair and the flame's
reference. A Duct has no `pAmb` today. `Duct::set` would take the pressure as an argument, and Engine's rebuild on a
changed pressure (`spec.env.pressure != airSeen`, in the patch) already re-runs every `set`.

**My prediction for N1's case** (the economy four, 5000 rpm, 70 kPa against sea level, with the ducts handed the
outside), written before any run: **0.67 to 0.70**. With the impedance and density following, the waves' ram scales
with the mean, so the volumetric efficiency's ratio should come back to about 1. The brake torque's ratio then sits
**under** the air's 0.69, by the friction's share: friction does not scale with the air. The walls' heat loss falls a
little with the pressure, which raises it slightly. Above 0.70 I would look for a site still at one atmosphere. N1's
0.69 to 0.71 and mine overlap; the difference between them is whether friction shows.

## 2. Where stage 1 meets item 17

**I agree with the order (item 15 first), but "one line" is five, and the lint finds every one.** Tried on a scratch
branch: item 17 (7f7219ea) cherry-picked onto the patched tree. The only textual conflict is the Valve's members (both
kept). Item 15's `pq` line then sits correctly inside `flowPasses` (:698), because item 17 renamed the old `flow`
verbatim. Item 17's own lines still read 101325, and rule 12 (`scripts/lint-air.py`) names all five:
- duct.fm:798, the converged solve's `pq`: must take `outside()`. **Left alone, the converged solve would solve
  against sea level at any stated pressure, silently** (the null at 101325 cannot see it).
- duct.fm:934, the floor counter's test `101325 + 2 b < 8000`: `outside()`.
- duct.fm:801, the solve's `gk`: stage 2's, as :691. It needs an allow line. The cleaner way, with no
  scripts/ edit: one `gkOf()` on the Valve, used by both solves, so :691's existing entry covers it.
- duct.fm:668 (a comment) and telemetry.fm:168 (`valveFloored`'s help): text reading "101325 + 2 b"; reworded
  "the outside's".

With those, rule 12 passes on the scratch branch (local commit 89493fa4, never pushed, not built). Item 17's null
holds at 101325 either way. At any other pressure, item 17 needs one case of its own: the converged solve under a
stated 70 kPa, with exhaust.model off, the switch not heard to the bit.

## 3. Item 17 and X-060, as they stand in my container

Item 17 is 7f7219ea (on dfd86fcd), item 6's rebase is 708e8f6a on it (its tests not yet run there), and now
89493fa4 (item 17 on item 15, lint clean, not built). X-060 stands as measured on 27 Nov: 6 of 51 on the tip,
16 of 51 under item 17, the tail from the converged root on the 8000 Pa pipe floor. **The rarefaction design that
would cure it is not written yet.** It is owed and is next on my list.

**What a patch file needs** (on 89493fa4, in a scratch tree; nothing under sim/ in the repo):
- the `gkOf()` change;
- a build and the X-051 cases (`tee-tests-exhaust "*X-051*"`, about 2 minutes);
- ref.null and test 2 to the bit;
- the new 70 kPa case;
- one whole tier (about 8 minutes at -j4).

About an hour. The patch would still carry X-060's 16 of 51: it lands with or after the floor's design, as ruled on
27 Nov.

## Stage 2, my sites, as a patch file (written 23:37 UTC by date -u; scratch, nothing landed)

**docs/handoffs/patches/g-item15-stage2.patch** (sha256 8288e93f..., one commit), on g-item17-x060.patch (item 17 first,
so gk is in `Valve::gkOf`). Result tree 57c50fac.
- **What follows the outside:**
  - Duct holds `pAmb` and `outside()` (T's seam, agreed 22:54); `Duct::set` reads it for nu (:321), z (:347) and
    rho (:348).
  - The steepening's denominator (:596) is the gas's own pressure over the outside; the 50000 floor and the x101325
    numerator stay (the pair with steep cancels).
  - gkOf follows z, so gk does not depend on the pressure.
  - slots.fm:1229's rho rescale divides by the outside.
- **Engine's airToParts** (the integrator's lines) hands every Duct: prim, run, sec, pipe, ch1, mid, ch2, tail, cross,
  b.net.d. The two-stroke's segments are T's. It is read at set() in configure, so a pressure written while running
  reaches z and rho at the next configure. Stated, not mended.
- **At 101325, a null:**
  - ref.null (11) and exhaust.engine-1 and -2 pass on the stage's sim;
  - the X-051 and X-060 cases pass (8 cases, 4337 assertions), once the 70 kPa case's double reference takes gk at
    the stated pressure: the law changed, the bound did not.
  - Not run: the whole tier and [.simhash] on this stage.
- **N1's case, measured** (the economy four, the predictor's 5-point curve, 17 nudges; torque at 70 kPa over 101325):

  | rpm | pipes at one atmosphere (item 17's tree) | stage 2 |
  |---|---|---|
  | 1000 | 0.640 | 0.655 |
  | 2325 | 0.642 | 0.650 |
  | 3650 | 0.625 | 0.644 |
  | 4975 | 0.681 | 0.626 |
  | 6300 | 0.631 | 0.618 |

  **My prediction (0.67 to 0.70 at 5000 rpm) was wrong**, and so was N1's (0.69 to 0.71): stage 2 reads 0.626 at 4975.
  N1's 0.726 with the pipes at one atmosphere was on another tree, at 5000 exactly; here it reads 0.681 at 4975. I
  have not explained why the ratio falls under the air's 0.69 by more than friction's share. That is open.
- **lint rule 12:** two lines for the integrator's allow file: the steepening line's new text (duct.fm:600), and
  duct.fm's second `outside()` guard line (Duct's, beside Valve's). Asked for its wording. Until then lint.sh fails
  on the stage's tree.

**Stage 2: a deviation, for the lead's ruling** (D's read, 23:40; written 23:38 UTC by date -u). Item 15's
commit 10 promises that a pressure written while running reaches every part within two blocks, with no configure. The
pipes' acoustics break that promise: z, rho and nu are taken in Duct::set, at configure, so a running change reaches them
only at the next configure. The commit-10 case reads only pAmb fields, so it stays green and cannot see this. Two ways:
- rule the exception: the pipes' gas is taken at configure;
- or move Duct::set's pressure terms to the 16-sample step.

The second is the honest one, but it costs per step: an unmeasured cost, and the delay lines' z read live. I have not
built it.

**The allow file is the integrator's** (and my brief keeps me out of scripts/), so stage 2's lint lines are D's commit,
in D's wording, tried here (lint-air passes with them, the file restored after):
- (a) the steepening line's new text replaces the old xf entry;
- (b) duct.fm's outside() guard line twice;
- out as stale, with the code that retires them: nu, z, rho, the old gk line (`gkOf`'s now reads outside()) and
  slots.fm's rho rescale.

**Item 17's cost of record (Q, docs/handoffs/q-window-costs.md §3):** +1.6 % and +1.4 % overall on the V8 (exhaust.model
1) and the twin-turbo six, both orders, quiet host. The V8's free-revs is +4.5 and +4.3 %; the rest are within +-2.3 %.

**Ruled (the lead, 23:46 UTC; recorded 23:46 by date -u), for the next session, not built tonight.** There is
no exception from commit 10, and nothing per step. Stage 2 takes a third way: when airToParts hands a Duct a pressure
different from the one it holds, the Duct recomputes z, rho and nu there and then. It is an event on a write: nothing
per step, a null when nothing is written. Commit 10's case is extended to read one of the three after a running write. If
the recompute cannot be done safely outside a configure (state to rebuild, a click), I say what breaks, and the lead
rules the exception in its words. The economy four's 0.626 at 70 kPa stays open under G's and N1's names; it does not
block stage 2's file. The lint-air lines are D's commit.

## Stage 2 refreshed on the cap, filed (21 Dec, 17:45 UTC by date -u)

**docs/handoffs/patches/item15-stage2-029.patch** (sha256 3ff1363dc4db665ae6a23cc152347d752ba45c8ac2fb6aba514d3ae2662ad89b,
7 commits: G's d628d618, T's five, G's wall mend 56bc32a5). Apply with `git am` on 694da7ce + i-bore-cap.patch;
the result is tree 0d8b315d. The lead ruled at 17:24 that it goes EARLY, before item 17, with the integrator's
lint-air.allow commit after it (2 lines in, the stale entries out).
- **A correction of my 10 Dec statement:** Duct::set already runs every 16 samples (Engine::control16 calls
  airToParts() and then pipes()), so z and rho follow a pressure written while running. The one real gap was the
  wall's viscosity, cached by geometry; its key now holds the outside (pWall).
- Commit 10's running-write case reads a header's and a runner's z, rho and pWall. It breaks without the pWall key
  (1 assertion) and with the pipes at one atmosphere (4 assertions).
- On its tree: the tier 746/747 (host.sim.bakes only), and [.simhash] 306/306 identical at 101325.
- lint.sh fails at exactly the integrator's two lines until its allow commit.
- **The economy four's 0.626 at 70 kPa** (open, N1's and G's) waits for one measurement on this file's tree: that
  build at 4975 rpm, 101325 against 70 kPa, the cycle split into indicated work, pumping and friction. That says
  whether the drop under the air's 0.69 is friction's fixed share, the gas exchange, or something wrong.
