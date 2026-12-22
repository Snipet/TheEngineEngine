# A custom engine's geometry changed in place, not remade (card N1, design; 22 Dec 10:14 UTC by `date -u`)

*Revised 22 Dec 10:20 UTC by `date -u`, on the lead's 10:19 points: the single change's predictions (4), the displacement dial's in-place path as an option with its cost (1), the rule under a continuous stream of writes (3), and an estimate labelled as one.*

The lead's ruling of 10:11: an item of the next simulator window, design first. This page is documents only. The
patch follows on G's item-17 stack on 8ea7ca74, and nothing is pushed. `sim/engine.fm` is the integrator's file: the
integrator reads this page at its step. Line numbers are 8ea7ca74's (1e9cef33's are the same; `main`'s, 1dbaddde, are
19 lower: `:948` for `:967`).

## The defect, as read

V's measurement (the editing study, on 1e9cef33, twin-cam-roadster-18 idling): a drag of ROD LENGTH from 133 to 170 mm
in 0.5 s takes the engine from 891 rpm to 191 at release and to state 0 two seconds later. On the bench at 2500 rpm,
writes at 60 a second stall it on bore, stroke, rod, piston mass and flywheel inertia, and so do bore writes at 10 a
second. At 4 and 2 a second it survives with dips. One change is clean.

- **The trigger (`engine.fm:967`):** `geoSig != geoUsed` sets `cutWant` with no rest, where the size dial waits
  0.15 s (`sizeRest`). `geometry()` (`:633`) is a weighted sum of every custom field, so each write is a new
  signature. Every 16 samples the fade is asked again, and `configure()` runs each time it reaches its quiet.
- **The harm (`configure()`, `:420`):**
  - every cylinder is set up again and `reset()` at its angle, so the burns under way are lost;
  - each charge is put to the outside's or the plenum's air at `tAmb + 30·warm`;
  - the exhaust and the intake are cleared (`exh.clear()`, `intk.clear()`).

  So each remake costs about a cycle's torque and the manifold's state. One remake is a dip; ten a second is a stall.
- **So the cure is not a longer wait.** A rest only spaces the remakes: a slow drag still lands one per rest, which
  is V's dipping regime. The cure is that a change which keeps the engine's layout does not remake it.

## (1) Which fields change in place

`geometry()` sums 13 scalars and five arrays: 18 fields, one more than the lead's count.

| field | side | what it reaches |
|---|---|---|
| `cylinders` | remake | the layout |
| `rotors` | remake | the layout |
| `bore` | **in place** | swept volume and clearance (at the stated compression), `boreStroke()`, `valves()` (areas go with the bore), the walls, the masses' geometry, friction; at rest also the derived sizes (below) |
| `stroke` | **in place** | as `bore`, and the redline and idle bases through `boreStroke()` |
| `rodLength` | **in place** | the cylinders' rod ratio (`Cylinder::rr`), the masses' geometry (`mm`, `shake`) |
| `pistonMass` | **in place** | `mm.setup`, `shake.setup` |
| `rodMass` | **in place** | as above |
| `rodRecip` | **in place** | as above |
| `flywheelInertia` | **in place** | `jFly`, `mm`'s mean inertia, the dyno's inertia |
| `portExOpen`, `portExDur` | **in place** | a rotary's exhaust port edges (`customPorts()`) |
| `portInOpen`, `portInDur` | **in place** | a rotary's intake port edges |
| `bankAngle[]` | remake | the firing angles (`layout.fm:67`, `fire = bankAngle − pin`) |
| `bank[]` | remake | which bank and port a cylinder is on |
| `pin[]` | remake | the firing angles |
| `fireRev[]` | remake | the firing angles |
| `place[]` | **in place** | the cylinders' places along the crank (`layout.fm:75`, `:98`): the shaking only |

**The two-stroke (`twostroke.fm`, `signature()`, compared at `engine.fm`'s `tsSig`):**
- **Its ports** (`tsExhaust*`, `tsTransfer*`, `tsPortCd`, `tsCrankcaseRatio`, the inlet and disc and piston
  durations) are **in place**: the port-area tables are rebuilt from the smoothed fields, as a rotary's edges are.
- **Its pipe** (`tsHeaderLen` … `tsSilencerPack`, `tsConeSteps`, `tsChamber`, `tsSilencer`) **stays a remake of the
  pipe alone**, after a rest. Its sections are a grid whose cells change with the lengths. The cylinders and the
  crankcase keep their state, and only the pipe's waves start at rest. That removes most of V's 20 dB drop, because
  the fade no longer takes the whole engine. Whether the pipe's own restart is audible is measured, not assumed (4).
- `tsCylinders` and `tsFiring` stay remakes.

**The displacement dial (`set.size`), an option designed now (the lead's 10:19, point 2).**
- **Why it matters:** an engine from the layout list is not custom. Its swept volume is the dial's litres over its
  cylinders (`configure()`, `:454`), its bore the cube root of that at the BORE/STROKE ratio (`boreSq`, `smBs`). So
  "dragging its bore on the stage" moves the dial. Today that is a remake after a 0.15 s rest (`:967`, `sizeRest`):
  a drag remakes once at its end, and each step slower than 0.15 s remakes once.
- **The option:** the dial takes the same in-place path as a custom bore. A smoothed `smSize` gives the swept volume
  (clamped as today to 30 cc to 5 L a cylinder), `boreSq` follows it, and `boreStroke()` and `valves()` run as for
  `smBs` today. The cylinders take `setup()` without a reset, and the derived sizes are made once at rest, exactly as
  in (2).
- **What it costs:**
  - one more smoothed value and one more case in the equality test (a listed engine at a new size against a fresh
    start at that size);
  - the drags of the dial at 60/10/4/2 in (4).
  - Code: a few lines beyond the custom path, since `swept`, `boreSq` and the derived sizes are the same functions.
  - It touches every listed engine's dial, so its null is the 306 builds unchanged, which they are: none drags the
    dial.
- **What it does not settle:** whether a listed engine stays a listed engine when its bore is taken, which is the
  owner's question. Either answer works with this path. If yes (the plan's default), the stage's bore writes the dial
  and the ratio; if no, it writes the custom fields and the engine becomes custom, a remake once.
- **Recommended:** build it in this item. It is the same mechanism, and the editing's "as the hand moves" needs it for
  every engine, not only custom ones.

## (2) What is smoothed, at what rate, and what a cylinder does when its volume moves under it

- **The rate:** the dials' own, `kDial = 1 − exp(−16 / (0.08 · rate))`, an 80 ms time constant applied every 16
  samples. That is what compression (`smCR`) and BORE/STROKE (`smBs`) use today (`:980` to `:993`). The patch adds
  smoothed `smBore`, `smStroke`, `smRod`, `smMass[3]`, `smJ` and the port edges, and applies them when they move past
  a resolution step, as `smCR` is applied.
- **A cylinder mid-cycle:**
  - `Cylinder::setup(swept, compression, rodRatio, …)` only sets `vd`, `vc = vd / (CR − 1)` and `rr`. Mass,
    temperature, pressure, burn and flows are untouched.
  - The next step's volume comes from the new geometry (`volumeSlope`), and the jump enters the energy equation as
    `−p·dv` (`cylinder.fm:612`). So **mass and energy are kept**, and the gas takes the jump adiabatically, as a
    piston's motion.
  - **The clearance follows the swept volume at the stated compression,** so a bigger bore is also a bigger
    clearance, as in a fresh start of that build.
- **What it leaves out:**
  - The `p·dv` of the jump is not booked to the crank (`tq = (p − outside)·slope` uses the slope). The work goes
    into the gas and comes back out of it over the cycle.
  - At 80 ms the largest jump is about 0.4 % of the change per 16 samples, about 0.05 % of a 10 % bore change in a
    sample. In the books' terms that is far inside D's 1 % energy account, and the test measures it (4).
- **No click, no torque step:**
  - The slope and the pressure move by at most that 0.4 % per block, as compression does today, which no one has
    heard.
  - But a staircase at rate/16 (3 kHz at 48 kHz) is a possible tone. The test measures the rendered level and the
    band around rate/16 through a drag. If it shows, the cure is per-sample interpolation of the smoothed values,
    not a slower rate.
- **The crank under a mass or inertia change:**
  - `crank.omega` is kept, as `configure()` keeps it today. A change in the moving masses or the flywheel is applied
    smoothed, so the speed carries over and no torque is invented.
  - `mechanicsSetup()` is split. Its mass and inertia part (`mm`, `shake`, `jFly`, the dyno's inertia) runs in place;
    its resets (`dynoOn`, `tqAbs`, `omMin`/`omMax`, `ripTh`) stay with a remake.
- **A rotary's port edges (and a two-stroke's port tables):**
  - A moving edge can pass the rotor's own angle and skip or double an event (`passed(before, a, edge)`).
  - So each cylinder takes the new edges at its own next intake closing, while its ports are shut, and never
    mid-event.
- **At rest (0.15 s after the last write, as the size dial's):**
  - The derived sizes that a fresh start computes from the new swept volume are made in place: the pipes' diameters
    (`kPipe`), the throttle's and bypass's areas, the plenum's volume, the gear torque, the flywheel's base, the
    clatter's size, the redline and idle bases.
  - The pipes and the plenum keep their state: a diameter is an impedance change in place, with no `clear()`.
  - This is done once, at rest, not per block. A drag does not re-size the pipes 60 times a second.

## (3) What stays a remake, and the rest it gets

- **Remakes:** a new layout, cylinder count, rotor count, bank, pin, firing revolution or bank angle; fuel and
  aspiration (as today); a two-stroke's cylinders and firing (the whole engine) and its pipe (the pipe alone).
- **The rest:** each waits until its signature has held still for 0.15 s, as the size dial does (`sizeRest`). A drag
  of any of them is one remake at its end, not sixty.
- **Under a continuous stream of writes (the lead's point 3):**
  - As written, the rest starts again at each change, so a stream with steps under 0.15 s apart remakes nothing until
    it stops. The engine keeps playing the old layout while the hand or the assistant goes on writing.
  - Steps more than 0.15 s apart remake once each, which is today's dip once per step.
  - These fields are discrete (counts, banks, pins, firing), so a "drag" of them is a few steps, not sixty. But an
    assistant can write a sequence fast.
- **The rule I propose:**
  - remake 0.15 s after the last change; and
  - remake at the latest 0.5 s after the first unremade change, even if the stream goes on.

  So the sound never lags a layout edit by more than half a second, and a stream costs at most two remakes a
  second. Each remake is a dip, so two a second is audible but does not stall: V's bench survives 2 a second with
  today's full remake, and 4 with dips.
- **For the in-place fields the stream is no problem:** they follow the smoothed value continuously, and only the
  derived sizes wait for the rest. Under an endless stream those also take the 0.5 s cap, so the pipes never lag by
  more.
- **A remake under a running engine** keeps today's `configure()`. Its cost, a dip, is the honest cost of a new
  firing order, and it happens once per edit.

## (4) The test, with predictions written before the runs

**Drives:** V's scripts (`docs/handoffs/v-drag-defects.md`, V files them) on twin-cam-roadster-18 idling and on the
bench at 2500 rpm. Each field is dragged at 60, 10, 4 and 2 writes a second: rod 133 to 170 mm, bore and stroke
±10 %, piston mass ±30 %, flywheel ±50 %. Then a rotary's ports, and a two-stroke's ports and pipe, over their
scripts' ranges.

**Predictions, stated now. If a run exceeds one, it is stated as a miss and the cause found; the bound is not
widened.**

| measure | prediction |
|---|---|
| state 0 reached | never, on any field at any rate |
| idle's lowest speed during a drag: rod, masses, flywheel, `place` | within 5 % of the idle before |
| idle's lowest speed: bore, stroke ±10 % | within 10 % (the air per cycle moves 20 %; the idle loop answers in its own time) |
| bench at 2500 rpm | within 3 % (the dyno holds the speed; the torque's dip is reported) |
| rendered level through a drag (1 s windows) | within 3 dB of the steady level before; today the fade takes about 20 dB |
| a tone at rate/16 | not above the steady spectrum's floor there by more than 6 dB |
| energy account over a drag | within D's 1 % |
| a two-stroke's pipe remake | one fade per drag, of the pipe alone; its dip and level reported, no prediction (new) |
| **a single change**, bore +3 % (V's ten engines at idle; today the roadster falls 860 → 405 rpm, and 9 of 10 dip 5 to 18 dB for 0.1 to over 1 s) | the idle's lowest within 5 % of before; the level within 3 dB throughout; settled (within 1 % of its new idle) in under 1 s |
| a single change of rod, masses or flywheel | the idle's lowest within 3 %; the level within 2 dB |
| the displacement dial (if built), dragged and single, on listed engines | as bore: within 10 % dragged ±10 %, within 5 % single +3 %; the level within 3 dB |
| a layout change (count, firing) under a stream of writes 20 a second for 2 s | at most one remake per 0.5 s (four in the 2 s) and one at its end; never state 0; each dip reported |

**The remake's guarantee, kept: a single change lands on exactly the engine that a fresh start of that build gives.**
After a change and its rest, every configured field is compared with a fresh `configure()` of the same Spec:
- the cylinders' `vd`, `vc` and `rr`;
- `bore`, `strokeUse`, `boreSq`, `smBs`;
- the valves' areas and the rotary's edges;
- `mm`'s masses, `jFly`, the dyno's inertia;
- the pipes' diameters, `intk.aThrottle`, `aBypass`, `vPlenum`;
- `gearTq`, `clatSize`, `redBase`, `idleBase`.

The prediction is **equal to the bit**, since both run the same functions on the same values once the smoothing has
landed. The smoothed values land on the targets exactly: they snap when within the resolution step, as `smCR` does.
The running state (the gas, the waves, the ECU) is not compared; it is the in-place path's to keep.

## (5) What it moves

- **The shipped builds: nothing.** A fresh start runs `configure()` as today; no scenario of `[.simhash]` or of the
  null test drags a custom field. Prediction: 0 of 306 by `[.simhash]`.
- **The reference (`sim/ref`):** not touched. A non-custom engine's `geometry()` is 0, so none of this runs.
- **The nightly bounds:** none reads a drag today. The new cases (4) are added at the fast tier for one field at 60 a
  second, the rest nightly.
- **The bake:** nothing; a bake configures fresh. It rides the next window's bake with item 17's pair, with no key
  moved by it beyond `sim/`'s text.

## An estimate (mine, labelled as one; not a measurement)

| part | estimate |
|---|---|
| the custom fields in place (bore, stroke, rod, masses, inertia, `place`), `configure()` split into its sizes and its state, `mechanicsSetup()` split, the derived sizes at rest, the equality case | the largest part, about a working session of mine, half of it the equality case and the drags measured against (4) |
| a rotary's port edges at each rotor's own intake closing | an hour or two |
| the displacement dial on the same path | an hour or two, mostly its tests |
| the rest rules and the 0.5 s cap for remakes | under an hour |
| a two-stroke's ports in place and its pipe remade alone | **the least certain**: it is inside `twostroke.fm`, whose pipe is a grid of sections. Half a session if the pipe can be remade without the crankcase; more if not. I would read it first and say so before building. |
| the null over 306, the bake unmoved, the tier | a few hours of machine time, mostly waiting |

The order I would build in: the custom fields with the equality case, then the dial, then the rest rules, then the
rotary, then the two-stroke last. The first two carry the editing's "as the hand moves" for nearly every engine.

## (6) Order

The integrator reads this page at its step. After the lead's word on it, the patch goes on G's item-17 stack on
8ea7ca74, with nothing pushed. It is shown by the null over 306, V's drags against the table above, and the equality
case. Nothing is fitted: the rate is the dials' own and the rest is the size dial's.
