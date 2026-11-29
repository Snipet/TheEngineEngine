# The next sim window's list, as the queue holds it (D, the integrator; 29 Nov, 15:56 UTC by `date -u`)

The lead asked for this at 15:53 (docs only; nobody woken, nothing started). It is read from
`docs/plan/integration-queue.md` on `main` f4788590 (the 26 Nov list, items 1 to 20; the 27 Nov window's close; the
28 Nov X-068 numbering at 20:23; the FREEZE STATE to 29 Nov 04:01), from `docs/handoffs/patches/`, from
`docs/handoffs/patches/x068-judge-ruled.md`, `docs/plan/STATUS.md`, and my own handoffs. Not from memory. Where a page
says nothing about a state, this page says "not recorded".

The four states: **patch on the branch** (a file under `docs/handoffs/patches/`); **designed and ruled, not built**;
**measured, not designed**; **only named**. Code that exists only in someone's container is not a patch on the
branch, and is said as "local".

## 1. The list

### The window's first item (has the go)

| item | owner | files under sim/, host/, tools/ | state today |
|---|---|---|---|
| X-065, the look-ahead limiter in the Places listener (the owner's choice B: the Tailpipe camera's fixed gain about 11 dB lower, with the limiter) | L | sim/listen/listen.fm (its last stage); tests/sim/listen | designed and ruled (docs/plan/x065-limiter.md, 7ae41c17; six predictions written first, to be restated in the judge's own measure per the 28 Nov 17:16 ruling) |

### The items the lead named

| item | owner | files | state today |
|---|---|---|---|
| Item 15 (X-046): the engine breathes the stated air | the integrator; each site's owner reads its own | stage 1 (12 files): sim/engine.fm, core/cylinder.fm, core/wallheat.fm, core/twostroke/cylinder2.fm and twostroke.fm (T), exhaust/duct.fm's Valve, exhaust.fm, slots.fm (G), intake/intake.fm (N1), ecu/ecu.fm (H), combustion/heavy.fm (D2), vehicle/truckair.fm (I). Stage 2: every Duct's impedance (duct.fm, slots.fm, the intake's runners), spec/boost.fm's target meaning (N2), the sound factor in sim/listen/ (L) | designed, NOT ruled: the staging and the deviation ("model 0 keeps 101325" cannot hold off the default, the core having no model switch) wait for the lead's ruling (docs/handoffs/d-air-pressure-design.md section 7). A stage-1 draft is local (item15-local, 7c955f5d, 12 files); its null was stopped after 4 builds; nothing else measured |
| Item 17 (X-051): the exhaust valve's flow solved to convergence, behind a hidden switch | G (the line handing the switch to the cylinder's valves: the integrator's, core/cylinder.fm) | sim/exhaust/duct.fm (Valve::flow), sim/core/cylinder.fm (one line) | designed and ruled (docs/plan/x051-valve-solve.md); G's scratch commits are local ("kept", docs/handoffs/g-exhaust.md), no patch file |
| X-060, with item 17: the V8's top point fails the predictor's settle floor | G | through item 17's files; the settle floor is the predictor's (host/) | measured, not designed: 6 of 51 nudges on the tip, 16 of 51 under item 17 (g-exhaust.md:251) |
| Item 19 (X-057's rule): a governed engine's redline is its governed high idle | the steward (ecu.fm) with the integrator (the vehicle's side, the cases) | sim/ecu/ecu.fm (redlineFor) | built, local only (the steward's 75d67996; not a patch file). Left the window 27 Nov 13:06 for X-059. The cases are on the branch: GearsTest's X-057 case, [!shouldfail] |
| X-059: boost.applyMachine sizes the turbo from ecu.redRpm (machine.fm:464) | N2, with D2 for what the three governed diesels should make at low speed | sim/boost/machine.fm (and boost.fm's applyMachine); lands with item 19 | measured, not designed: the cap moves diesel-v8-truck +11.8 %, diesel-marine-v12 +19.8 %, diesel-mechanical-classic +2.0 % at 1200 rpm full pedal (d-mechanics.md, the X-059 table). Needs sources first |
| X-058: an automatic put into D at rest, archetypes/v6-35-twin-turbo-pickup, the start window, 1 of 17 (3.57 over 3.22) 45 ms after the lever | the integrator | not known yet (no cause read) | measured, not designed: a sometimes row on one build, in no case's path |
| tee-fuzz's bound to the per-event reference | X | tools/tee-fuzz | only named: it keeps the whole-run bound because `tools/` was closed (queue, 28 Nov) |
| X-069: the lift on the pull | N2 (the mild six's boost rows) | not known yet | measured, not designed (X-068's mapping, 28 Nov 20:23; rows at 17 copies in x068-like-for-like-bound.md) |
| X-070: the start (two sometimes rows) | the integrator's list | not known yet | measured, not designed |
| X-071: "the rest" (eight rows) | the integrator's list | not known yet | measured, not designed |
| X-072: `car.model` with neither boost.model nor ecu.model on a pull: upshift, downshift, limiter (18 entries) | the steward | not known yet | measured, not designed |
| X-072's 10-of-17 row: engine.custom+car+sound / turbo-v8-dual / pull | the steward | not known yet | measured, not designed: a finding, 10 v 0 against its control (p 0.0003; the queue, 28 Nov 23:07), the only one with its median over the bound (1.02) |
| X-073: an upshift or the limiter with none of the three switches | the integrator's list | not known yet | measured, not designed |
| X-074: a cut without ecu.model, the mild six's tour with boost.model | N2 | not known yet | measured, not designed |
| X-077: exhaust+sound+voices / turbo-v8-dual / pull, the lift | no owner named in x068-judge-ruled.md | not known yet | measured, not designed: a finding, 5 v 0 (p 0.044) |
| the flip of intake.model on the turbo six, under X-053 | the integrator (X-053 is mine) | not known yet (the flip timeline: what switching intake.model mid-run does) | measured, not designed: a finding, 6 v 0 (p 0.018) |

**Corrections to the lead's names:**
- **X-078 is missing from the lead's list.** It's new in X's patch of 29 Nov: flip engine.custom / turbo-six's cut, a
  sometimes row; its family is a cut on the flip timeline. No owner named.
- **X-053's other flip rows** (valve.model, all at once, wallHeat on the V8, voices on the V8) are sometimes rows, not
  findings: on the list as records, not as work.
- **X-048 has three new sometimes rows** (the three boost+ecu tour lifts, N2's).
- None of the lead's names is closed. "X-072's 10-of-17 row" is the engine.custom+car+sound row (X-072's family by the
  mapping). The other 10-of-17 in the record is X-072's shift 2-3 row on turbo-v8-dual / pull (the steward's 17 copies:
  10, with X-048's at 4), entered under both click names by ruling 5 of 29 Nov 00:41.

### The older list (the 26 Nov list's items 1 to 14 as the queue still holds them; no later entry closes any but 13)

| item | owner | files | state today |
|---|---|---|---|
| 1. No wheel without a path: (ii) the guarantee, then (i) the split where a source shows it | N2 with the integrator | sim/boost/ (housingOf, feedOf), sim/exhaust/slots.fm (resolve, the builder's one call) | designed and ruled ((ii); docs/measurements/calibration/boost/dead-housing.md, d-no-wheel-without-path.md). "Both owners' pushes are refused: the item waits on the owner" (26 Nov); not recorded since |
| 3. The gate loop's limit cycle; X-041's pull row (the blow-off on a lift) | N2 | sim/boost/ | measured, not designed |
| 4. The sequential rotary's pair after its join (#17) | N2 | sim/boost/ | measured, not designed |
| 5. Step A of the turbine's match with the bake's stage (C's task #39) | N2 with C | sim/boost/, host/ (the bake's stage) | patch on the branch: docs/handoffs/patches/n2-match-a.patch (base 9c5067bc; "not for the branch until the stage lands with it") |
| 6. The running path's port heat mass-weighted (spec.exhaust.portMean) | G | sim/exhaust/exhaust.fm, the spec | patch on the branch: docs/handoffs/patches/g-port-mass-mean.patch (7e71f752; the nulls read). Lands with item 9 and before it, never alone |
| 7. X-045 (a stopped engine whose switches ask for another exhaust builds it at once); the dyno loop's overshoot; a custom engine's friction | the integrator | sim/engine.fm (dialsMoved, one line); the dyno loop (sim/engine.fm); friction (sim/core/) | X-045: built, local only (x045-local, c04ee2e7, +4/-1), no patch file, its null not run on today's tip. The overshoot and the friction: measured, not designed |
| 8. The fuel's re-entry after an overrun cut (sources first); X-036's cause; X-044's downshift under the custom engine; the first burn back after an upshift's cut (X-030) | the steward | sim/ecu/, sim/combustion/ | measured, not designed |
| 9. first.json's boost threshold (the suspect: the build's turbine) | N2 (with item 5) | sim/boost/, content | measured, not designed |
| 10. A torque ceiling that acts on a petrol build (ecu.torqueMax, powerMax) | the steward, a design first | sim/ecu/ | only named, with N1's proposed shape |
| 11. The variable vanes on the spring law past the gain's reversal; mark GateTest's two checks on the finding | N2, a design first | sim/boost/ | measured, not designed |
| 12. A held step measured only when the shaft has settled (rounds) | C | host/ (the stepped dyno) | built, local only (C's side branch 99d51cc4); no patch file |
| 14. N2-38: the rig's configuration; for item 9, the back-pressure limit and the vanes' torque, sourced | N2 | sim/boost/ | measured, not designed (a read, folded into item 9) |

### Also on the record for the next window (not on the lead's list)

| item | owner | files | state today |
|---|---|---|---|
| G's bang hot gas (a turbine housing books the burns' gas hot) | G | sim/exhaust/slots.fm | patch on the branch: docs/handoffs/patches/g-bang-hot-gas.patch; held "until L's exposure rule takes dense bangs" (26 Nov) |
| N1's latched flag and the predictor's let-down | N1 (one line of engine.fm: the integrator's), C for host/ | sim/engine.fm, sim/spec/telemetry.fm, valvetrain, host/src/Predict.cpp | patch on the branch: docs/handoffs/patches/n1-latched.diff (supersedes n1-predict-stage.patch); its landing not recorded |
| N1's pops seam | N1, G's review | sim/ecu/overrun.fm, combustion.fm | patch on the branch: docs/handoffs/patches/n1-pops-seam.patch; landing not recorded |
| The upshift's cut at a standstill with the clutch open (65 rpm dip) | item 16's owner (the steward) | sim/vehicle/gearbox.fm or launch.fm | only named (a question, 27 Nov) |
| A bound from the copies' median or from more copies, for a bang's windows | X | tests/sim/combo | only named (a measurement, not ruled; 29 Nov 04:01) |
| A lift matched across window ownership | X | tests/sim/combo | only named (to be measured; 29 Nov 00:41, ruling 3) |
| The targets' baseline: a truer twin that keeps the case's car | X, card H's rule read first | tests/sim/combo | only named (not ruled) |
| The integrator's own: cutRequest's name and meaning (X-047's tidy); viscK's calibration; the custom null for V engines | the integrator | sim/ecu/launch.fm, car.fm; sim/core/; tests | only named |

I have not checked whether n1-latched.diff, n1-pops-seam.patch, d-clutch-synced.patch and d-bike-synced.patch have
already landed. `synced` is in gearbox.fm today, so d-clutch-synced did land. The README doesn't mark landings.

## 2. Where they meet

- **L's files** (sim/listen/listen.fm): item 15's stage 2 (its sound factor) and G's bang hot gas (held until L's
  exposure rule). Item 15's stage 1 does not touch sim/listen/, and nothing else on the list does. **Nothing ready
  meets X-065.**
- **Item 15 meets item 17** on two files: duct.fm's Valve (stage 1 changes its pipe pressure, :678; item 17
  rewrites Valve::flow, which holds :678) and core/cylinder.fm (stage 1's ports and rings; item 17's one line).
  Whichever lands second rebases on the first, and its null is run again.
- **Item 15 meets item 19** on sim/ecu/ecu.fm (stage 1: the barometer, :317; item 19: redlineFor, :125), and **item
  19 meets X-059** by ruling (they land together).
- **Item 15 meets item 6** on sim/exhaust/exhaust.fm (stage 1: :911 and :1132, the port gas's density and the
  backflow's mass; item 6: the port heat's mean), and both read pPortMean.
- **Item 15 meets item 1, 3, 4, 9, 11 and X-059** only in stage 2 (the boost target's meaning). Stage 1 hands
  applyMachine its pressure argument and changes nothing inside sim/boost/.
- **Item 17 and X-060 meet host/** (the predictor's settle floor), which stays closed.
- **Item 7's X-045 meets nothing on the list:** engine.fm's dialsMoved, one line. engine.fm is also stage 1's file,
  but at other lines.
- **Items 5, 9 and 6 are chained by ruling** (6 with 9 and before it; 9 with 5; 5 with C's bake stage under host/).
- The findings X-058, X-069 to X-074, X-077, X-078 and the intake.model flip have no cause read, so where they meet
  is not known. Most are combo rows, and any change that moves combo rows is played across the nightly tier before
  it lands (the standing rule from last night).

## 3. My recommendation

**THIS window, beside X-065 and without holding its bake:** X-065 alone, or X-065 and X-045 at most.
- X-065 is designed, ruled, has the go, meets nothing ready, and moves the combo rows that read sound.model (first.json
  a pure 2 ms delay by its own prediction). The standing rule therefore costs it a nominal play of the nightly tier
  before it lands. That is a bake-day's worth of work for one item.
- X-045 is one line, local, mine. It can join only if, before L's tier starts, I put it on the branch as a patch file
  with its null across every shipped build (the [.simhash] probe on frozen copies of both trees). It must not cost the
  bake an hour. If either is not done by then, it waits. I'd rather it waited than delayed the bake.

**The NEXT window, everything else, in this order of readiness:**
1. Item 15 stage 1, after the lead's ruling on the deviation and each owner's read of their sites (the draft
   exists; the null and the predictions are its next work).
2. Item 17 with X-060, G's: designed and ruled, but X-060 is unexplained and item 17 doubles its rate (6 to 16 of
   51). It rebases on item 15 or item 15 on it.
3. Item 19 with X-059: needs N2's and D2's sources first; the steward's code exists.
4. Items 6 with 9 (and 5 with C's stage under host/): patches exist, but they are chained to work that is not
   designed.
5. The findings (X-058, X-069 to X-074, X-077, X-078, the intake.model flip) and items 3, 4, 8, 10, 11: each needs
   its cause read before a design. None is ready to build.
6. tee-fuzz's per-event bound, when `tools/` opens (X's; only named).

A small window that bakes: X-065, perhaps X-045, then FROZEN.

## 4. X-045, measured 29 Nov 15:58 to 16:04 UTC: it waits (the lead's ruling of 16:02)

- **The line** (sim/engine.fm, dialsMoved() `|| exh.wanted() != exh.model`) on today's tip (9e86351a), with X-045's two
  Known.h records taken out, was meant to make the default-tier case "decisions: each switch written while stopped
  reaches the engine initialised over the build: every field before the key" (tests/sim/combo/DecisionsTest.cpp) the
  case that bites. **Predicted:** green with the line, red without. **WRONG:** red both ways on keyfields-exhaust for
  boost.model and exhaust.model, 1205 fields apart with the line, 1256 without. What is left is the model-0 pipes
  (exh.prim[0].di 198 against 4, their coefficients and delay lines), inert while the builder runs. For the next
  window, first: DecisionsTest's exhaustBuilt() sets those pipes aside while the builder runs (as FieldDiff.h's
  inertKind does), in X's file with X's read, red on the tip and green with the line; then the line.
- **The null over every shipped build** (`[.simhash]`, frozen copies /home/user/x45/old and /new of 9e86351a's sim,
  one tee-tests-core binary): **NOT bit-identical.** 157 of 167 builds hash identically. All 31 archetypes and
  every engine, bike and car preset are among them. **Ten move**: all eight `exhausts/*` builds (dual-x-resonated-valved,
  four-4-2-1, glasspack-straight-through, log-manifold, reference-topology, straight-pipes, v8-180-degree, zoomies) and
  `combo/findings/x038-boost-tiny-primary` and `-tailpipe`. Their speed 3 s after start differs by up to 6 rad/s
  (dual-x 96.10 to 102.27). So the line also changes how a build that asks for the builder starts from its load, not
  only what a stopped engine reports. The two routes then disagree in the first second of running. My list's "meets
  nothing" was about files, and holds; "a null across every shipped build" does not.
  Which start is right (built at the load, or built at the first fade) is the next window's question, read before the
  line. Asked with it: whether the eight exhaust presets' references and the x038 findings move with it.
