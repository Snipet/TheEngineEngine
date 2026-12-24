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

## (7) The results (22 Dec, on G's item-17 stack on 8ea7ca74; the patch `n1-geometry-in-place-029`)

**How measured:**
- V's renderer scenarios (`v-drag-defects.md`, generated as V's script gives them) with `tee-render`, on the twin-cam
  roadster, on the bench held at 2500 rpm and at idle.
- Each drive was run on the base (G's stack, sim 4e98a1f8) and on the patch. Each has a **null drive**: the same
  writes with the value unchanged, so the bench's and the idle's own ripple is read alongside.
- Speeds come from the CSV, the level from the WAV, against the 1 s before the first write.

**V's drives** (lowest speed, against the speed before):

| drive | base | patch | patch's null |
|---|---|---|---|
| bench: bore at 60, 10 a second; stroke, rod, piston, flywheel at 60 | 0 rpm (stalled) | −1.6 to −2.4 % | −1.9 % |
| bench: bore at 4, 2 a second | −37 %, −36 % | −2.2 %, −2.3 % | −1.9 % |
| bench: bore once, +3.6 % | −37 % (2509 → 1573) | −2.3 % | −1.9 % |
| idle: bore once, +3.6 % | −52 % (856 → 408) | −3.7 % | −2.4 % |
| idle: rod 133 → 170 mm in 0.5 s (V's application drive) | 0 rpm (stalled) | −4.6 % | −2.4 % |
| idle: bore +10 % over 1.5 s | 0 rpm (stalled) | −5.7 % | −2.4 % |
| two-stroke: exhaust port 185 → 200°, belly 0.10 → 0.16 m, at 60 | level −33, −30 dB | level −8.0, −8.2 dB | level −7.8 dB |

No drive reaches state 0. The two-stroke bench does not hold its speed in either tree; its null reads the same swing.

**Against the predictions of (4):**
- **State 0: never.** Met.
- **Idle's lowest:** rod, masses, flywheel within 5 %: rod −4.6 %, met. Bore ±10 % within 10 %: −5.7 %, met.
- **Bench within 3 %:** −1.6 to −2.4 %, met.
- **The level, "within 3 dB in 1 s windows", as stated:** every four-stroke drive within 0.5 dB (the null 0.3).
  Met.
  - **A correction of my own report of 11:08:** I first measured in 0.1 s windows, not the 1 s the page states, and
    reported a 3.2 dB "miss" (bore at 60, stroke) against 3 dB. That was the wrong window, not a miss of the stated
    measure.
  - **In 0.1 s windows the null itself swings −2.8 to +2.6 dB on the bench.** Stated against the null, as it should
    have been (the lead's 11:13): each drive's 0.1 s level lies within 0.6 dB of the null's range in the same windows
    (bore at 60 −3.2 against −2.8; stroke +3.2 against +2.6). At idle, within 1.1 dB (the null −0.5 to +0.1).
- **No tone at rate/16:** the 2.8 to 3.2 kHz and 5.8 to 6.2 kHz bands during the drags are within 1 dB of the null's.
  Met.
- **A single bore change at idle:** within 5 % (−3.7 %), level within 3 dB (+0.9 at most), settled under 1 s. Met.
  On the roadster only; V's other nine engines are not yet run.
- **A layout stream of 20 writes a second for 2 s:** 4 remakes during it, 4 in all, never state 0. The lowest was
  616 rpm, the dip each remake costs. Met.
  - My first drive of this case alternated the pin between 190 and 180, the configured value, and read 0 remakes:
    a stream that returns to the configured layout between writes owes none.
  - The drive is restated as a monotone stream (181, 182, … 220); the bounds are unchanged.
- **The two-stroke's pipe remade alone:** the drives sit on their null (−8.0 and −8.2 dB against −7.8), with no
  remake of the engine (`nMade` unchanged). There was no prediction (new).
- **The single change on ten engines** (12:10 UTC).
  - V's page does not name its ten, so I chose ten custom four-strokes across the range: the roadster, the economy
    four, the V12, the flat-plane V8, the common-rail diesel, the high-rev six, the turbo five, the carburetted small
    block, the air-cooled flat six, the three-cylinder turbo.
  - Each idles, then takes one bore write of +3 % at 4.5 s. It is run on the base and on the patch, each against its
    own null (the same write with the bore unchanged).
  - The lowest and the highest speed are taken after the write, against the idle before. The level is in the
    stated 1 s windows. Settled means each 0.1 s mean within 3 % of the new idle.

| engine | base: lowest | patch: lowest / highest | null: lowest / highest | patch: level | settled after |
|---|---|---|---|---|---|
| air-cooled flat six | −49.8 % | −5.6 / +7.6 % | −0.8 / +2.1 % | +0.0 dB | 1.2 s |
| common-rail diesel | −51.0 % | −3.5 / +6.8 % | −2.4 / +6.8 % | +0.3 dB | 0.5 s |
| economy four | −44.0 % | −6.7 / +5.8 % | −2.8 / +0.6 % | −0.3 dB | 1.2 s |
| flat-plane V8 | −42.6 % | −3.9 / +6.5 % | −0.1 / +1.3 % | −0.1 dB | 1.0 s |
| turbo five | −44.9 % | −4.7 / +1.0 % | −3.7 / −0.2 % | −0.0 dB | 0.0 s |
| carburetted small block | −58.4 % | −2.0 / +6.1 % | −0.0 / +2.0 % | +0.0 dB | 0.4 s |
| high-rev six | −48.5 % | −0.8 / +5.4 % | +0.1 / +3.2 % | +0.3 dB | 0.0 s |
| three-cylinder turbo | −57.3 % | −10.1 / +1.2 % | −8.0 / −1.3 % | −0.2 dB | 0.5 s |
| roadster | −52.4 % | −3.8 / +3.7 % | −2.3 / +0.5 % | −0.2 dB | 0.4 s |
| V12 | −44.4 % | −7.8 / +8.8 % | −0.2 / +1.3 % | −0.4 dB | 1.2 s |

  - **The level: met** on all ten (within 0.4 dB; prediction 3 dB).
  - **The lowest within 5 %: MISSED on four of ten:** the V12 −7.8 %, the economy four −6.7 %, the flat six
    −5.6 %, the three-cylinder turbo −10.1 % (its null −8.0 %).
  - **Settled under 1 s: MISSED on three** (1.2 s) even at 3 %, so at the stated 1 % too.
  - **The cause, read from the traces:** the idle loop answering a real step in the engine. A bore 3 % larger
    draws some 6 % more air a cycle, so the idle first rises (the V12 897 → 970 rpm), then the idle controller
    takes it back past its target (827) and settles. The rise, the "highest" column, comes first in every one;
    nothing of the in-place path dips the speed (the bench, where the speed is held, moves within its null).
  - So the miss is the controller's step response to a 6 % change of the engine, not a defect of this item. The
    base's −42 to −58 % on the same engines was the remake's. I state the prediction as missed, and do not widen it.
  - Whether the idle loop should take a sudden 6 % without an 8 % undershoot is the ECU's question, its damping
    (my 7.0 idle loop page of November), not this item's.
  - **Ruled by the lead (12:12): its own item for a later window,** not added to this patch. The traces (patch,
    single bore +3 % at 4.5 s, rpm every 0.1 s), to start it from:
    - V12: 897 → 918, 961, 970 (+8.8 %), 952, 917, 886, 859, 839, 827 (−7.8 %), 836, 855, 880, 905, 921, then 901.
    - Economy four: 760 → 779, 797 (+5.8 %), 784, 745, 737, 729, 717 (−6.7 %), then ±20 rpm about 750.
    - Flat six: 846 → 869, 900 (+7.6 %), 887, 876, 850, 824, 802 (−5.6 %), 814, then about 849.
    - Three-cylinder turbo: its null alone swings −8.0 %; the step adds 2.1 points.
    - The renders and scenarios are in my scratch (`vd/ten`); I will hand them over with the item.
- **Which figure the owner meets.** In a hand's drag the size arrives smoothed at the dials' rate, so what a user
  hears is the drag's figure, not the single step's:
  - **a drag** (the ten-second bore drag at idle below): lowest −2.5 %, highest +3.8 %, back within about 2 s;
  - **a single step** of +3 % bore written at once (a typed value, or the assistant's one write): up to −7.8 % /
    +8.8 % on the V12, back within 1.2 s, as tabled above.

  Quote each for its own case.
- **The energy account over a drag: NOT measured. An estimate, labelled as one.**
  - There is no telemetry of it. The work the glide leaves unbooked is the gas's p dV over the geometry's own
    change of volume.
  - For a bore +3.6 % on the roadster that is under 40 cc a cylinder over about a second, at a mean cylinder
    pressure near an atmosphere: a few joules a cylinder. Against some 4 kJ a second of fuel at idle, under 0.5 %.
  - D's books case on a drag would measure it. I would ask D for that rather than build a new account.

**The lead's ten-second drag at idle** (the pilot's point of done): bore 83 → 86 mm over 5 s and back over 5 s, 60
writes a second.
- Base: the roadster stalls and stays stopped.
- Patch:
  - lowest −2.5 % (the null −2.4 %), highest +3.8 % (the null +0.4 %): the idle rises a little with the bore and the
    loop takes it back;
  - after release, by the second: 832 rpm (sd 13.1), 840 (8.3), 850 (6.5), 851 (6.4), 850 (6.4); the null is 850
    (sd 6.4) throughout.
  - So it is back on the null in about 2 s, monotone, with no hunting.

**The remake's guarantee: equal to the bit.** After a change has landed, 42 fields made by `configure()` equal a fresh
start's of the changed build:
- the cylinders' `vd`, `vc`, `rr` and valves;
- bore, stroke, `boreSq`, `smBs`, `rodRatio`;
- the bases;
- the masses, `jFly`, the dyno's inertia;
- the pipes' sizes, the runners', the throttle's, the plenum's;
- `gearTq`, `clatSize`, `mech.jBase`.

Tested for bore, stroke, rod, piston mass and flywheel on the roadster, and for the displacement dial on a listed engine
(`combo/small-four`, 1.6 → 1.8 L). On a two-stroke, after V's port and belly drags, its port tables and chamber sections
equal a fresh start's.
- One field I first listed, the header's impedance `exh.prim[0].z`, differed even after a flywheel change. It follows
  the gas's temperature, so it is running state, not a size; it was replaced by the header's diameter.
- **A rotary's port edges** land on every rotor within a second, with no remake.

**Two faults of my own, found by the drives and mended, each measured before and after:**
1. **`massesInPlace()` took the crank's inertia from `mm.setup()`, without the bench's load term.** The crank's step
   puts that term into `mm.j0` every 16 samples (`engine.fm`, `mm.j0 = jFly · (1 + 5 · load) + …`). The step then
   saw a J 2.4 times larger, conserved the energy across it, and the speed fell to 0.64 of itself at each call, a
   stall of my own making (bisected: without `mm.setup()` the drive was clean). The load term is now set before the
   inertia is taken.
2. **A float glide stalls short of its target.** Its step falls under half the last digit at about 1e-4 of the
   target, so the shape never landed and the equality failed by 1e-4. It now lands when within 1e-4 or when a step no
   longer moves it.

**What it moves: nothing shipped.**
- `[.simhash]` with the parts over the 306: 0 moved with the custom part. The final tree, with the dial, the rotary
  and the two-stroke, is stated in the patch's message when its run is in.
- The break: on the base, the new rod-drag case reads lowest 0 rpm.
- **The time:** custom fields and equality about 1.5 h; the dial, the rest rules, the rotary and the two-stroke
  under 1 h together. That is inside the estimate; the two-stroke was smaller than feared (`twostroke.fm`'s
  `cy[c].setup()` leaves the gas, and `ch[c].build()` clears only its own pipe).

## (8) VER's five, answered (`ver-n1-geometry-in-place.md`; the refile, 22 Dec afternoon)

1. **The `combo.fast-1` red (`nMade`).**
   - Mended: the counter now counts only remakes under the fade (the `cutWant` branch), what a running engine pays
     for. A configure while stopped is not one, and nothing of it is heard: a stopped engine has no fade, so there is
     no second fade.
   - Why my tier did not show it first: I filed at 11:45 on the fast core tier, the geometry cases and the hash, with
     the whole tier still running. The whole tier then showed it, and I mended and refiled (6c7d2fce) before VER's
     page reached me. `combo.fast-1` passes on the refile.
2. **The slow rates' dip, and its cause.**
   - Reproduced on VER's bench: engine dyno at 2500 rpm, throttle 0.4. Bore, stroke and rod at 4 and 2 writes a
     second dipped −4.3 to −5.0 %, against the null's −1.6 %.
   - **VER's judgement on the cause, the sizes stepped at rest, is not it.** Cutting each part of the sizing in turn
     (the boost machine, the plenum's mass, `pipes()`, `work`, the ECU's bases, the masses) left the dip unchanged at
     −4.3 % on the rod. The rod moves no size at all.
   - **The cause, bisected: `valves()`.** Without it the slow rod drag sat on its null.
     - `Valvetrain::events()` sets each cylinder's `sparkAt` and `burnDur` to the reference's 20° and 50°.
     - Combustion sets them once a cycle (`combustion.fm:191`, `:479`).
     - Called mid-cycle in the running engine, a cylinder whose spark was already set fires late or not at all: a
       one-cycle dip.
     - Slow steps showed it because each large step's glide calls `valves()` many times over its course.
   - **Mended:**
     - `valvesInPlace()` keeps each cylinder's spark and burn across `valves()`. The valves' areas still follow the
       bore; the event angles stay the cam dial's and the Lab's own.
     - A rod alone no longer calls `valves()`.
   - **After, VER's bench:** every drive within 0.2 points of its null. Bore, stroke and rod at 60, 10, 4 and 2
     writes a second read −1.5 to −1.8 %, against −1.6 %.
   - **The sizes do not need to glide.** They never caused the dip, and they step once at landing.
   - **Still missed: the rod at idle,** 133 → 170 mm over 1.5 s, −6.0 % at 60 a second and −5.5 % at 2, against "within
     5 %" (null −2.4 %).
     - It does not depend on the rate.
     - It ends where a fresh start with that rod idles: 846 rpm at 8 s, still settling, against a fresh start's 849.
     - Its cause is not established: a transition while a 28 % longer rod glides in. My guess is the idle loop
       answering the change of torque, but that is not measured. Stated as missed.
   - **Not mine, named for the lead:** the existing BORE/STROKE dial (`smBs`) and cam dial (`smCam`) call `valves()`
     the same way. Their slow drags would reset a cylinder's spark mid-cycle too. That is a pre-existing defect of
     those dials, not changed here.
3. **The whole instance, not 42 fields.**
   - The equality case now compares every field of the Engine, in place against a fresh start. Fields that move in
     either run over 0.5 s are left out (the custom-against-table null's method).
   - **Mended:**
     - VER's (a): on exhaust model 0, the builder's network is built again at landing (`needBuild`).
     - VER's (b): every runner wall keyed on its bore is remade at landing (`lWall`).
     - Found by the whole diff: `massesInPlace()` set the moving masses' inertia on a listed engine, whose crank never
       reads it. It now does so only on a custom engine.
   - **Named, each with its reason in the case:**
     - the Spec's revision counts and the boost machine's;
     - counts since the configure: the floors, the hold;
     - the start's records;
     - the ECU's records and its slow target;
     - the Scope's idle filters;
     - what is made from the gas's temperature when made: the pipes' delays, the wall losses, the builder network's
       temperature terms;
     - the compressor's choke flow (VER's (c)).
   - **Result:**

     | case | fields apart | moving | named | unexplained |
     |---|---|---|---|---|
     | roadster, bore 0.086 (exhaust model 1) | 1464 | 1403 | 61 | **0** |
     | small four, dial 1.8 L (model 0) | 1309 | 1262 | 47 | **0** |

     The stroke, rod, masses and flywheel run nightly on the same comparison.
4. **The two mutations.**
   - **M3 (the rotary's guard):** a new case. A rotary's intake duration is moved 40° and back at 20 writes a second
     for 3 s, landing at every phase, and each rotor's intake closings (`nIvc`) must stay in step with its cycles
     (`work.w[k].cycles`).
     - With the guard: every rotor within its sampling's ±1.
     - With M3: rotor faces drift by 2, one to −1. The case fails, as it should.
   - **M5 (the two-stroke's `exhaustEdge`):** confirmed equivalent in effect. `TwoStroke::control16` calls
     `exhaustEdge(exDur)` on every cylinder every 16 samples, so without my call the edge is wrong for at most one
     block. Kept, since it closes that one block.
5. **Test time.** Every geometry case now shares one player per process (no `fresh`): one compile, not one a case.
   The fast cases took 29 s in all on this box, against VER's 90 s.

## (9) The lead's two more (13:37)

**(a) The same spark reset on today's paths, as its own patch, `n1-valves-keeps-spark.patch`** (on the refile).
- **The mend:** `valves()` now keeps each cylinder's `sparkAt` and `burnDur` whoever calls it: the cam dial's glide
  (`smCam`), the BORE/STROKE dial's (`smBs`), the shape in place. `configure()` calls `valvesMade()`, which still
  gives fresh cylinders the reference's first spark and burn.
- **A correction to the premise:** the Lab's cam handles (`valve.inDurSeat`, `inCentre`, …) do not go through
  `valves()`. They reach `lab.apply()` through `vt.apply()`, which never touches the spark. What reset it is the
  reference cam dial `valve.cam` and the BORE/STROKE dial, on any engine. A Lab handle drag reads the same before and
  after (−4.5 % at idle).
- **Measured, the refile without the keep (before) and with it (after),** cam dial 0.35 → 0.65, against nulls:

  | drive | before | after | null |
  |---|---|---|---|
  | roadster, bench 2500 rpm, throttle 0.4, 4 writes/s | −5.2 % | −1.6 % | −1.7 % |
  | roadster, bench, 20 writes/s | −1.6 % | −1.7 % | −1.7 % |
  | roadster, idle, 4 and 20 writes/s | −2.7, −2.5 % | −2.3, −2.4 % | −2.4 % |
  | small four (reference cam), bench, 4 and 20 | −4.4 % | −4.4, −4.5 % | −4.4 % |
  | small four, idle, 4 and 20 | −4.7, −4.2 % | −4.7, −4.4 % | −5.8 % |

  The small four's bench and idle swing as much in their nulls as any one-cycle dip, so it shows there in neither
  tree.
- **The case** (`ValvesKeepSparkTest.cpp`): the cam dial dragged at 20 writes a second on the roadster. No cylinder
  may hold the reference's pair, spark exactly 20° before the top with a 50° burn; Combustion's own spark carries the
  roughness's noise.
  - Without the keep: **784 of 800** cylinder readings sat at the reset pair. During a cam drag today, nearly every
    cycle fired on the reference's fixed spark.
  - With it: 0.

**(b) The rod at idle: one try at its cause (bounded, done).** The trace, the null against the drag (133 → 170 mm in
1.5 s at 60 writes a second), each 0.2 s:
- While the rod glides in, the gas torque rises (22.5 and 23.5 N m at 4.4 to 4.8 s, the null 20.4 to 20.8). The speed
  climbs 89.6 → 92.5 rad/s (+3.3 %), and the idle controller closes its valve (0.089 → 0.073).
- When the drag ends, that extra torque ends with it. The valve is still nearly shut, the engine falls below its idle
  (85.7 rad/s at 6.6 s, −4.3 %), and the valve reopens (0.086 by 6.6 s, 0.088 by 7.4 s).
- At the end the engine asks for the air a fresh start with that rod does: idle valve 0.0888 against the fresh start's
  0.0888 (before, 0.0891). So it is no new friction or pumping work.

**So:**
- **The undershoot is the idle loop's damping**, answering a transient as it answers a step of load. It belongs to that
  item, already on the list.
- **But the transient itself is this item's:** the gas torque rises while the rod moves. My reading, not measured
  apart: the geometry's own change of volume near the top at firing pressure. That is the `p·dV` the glide gives the
  gas without booking it to the crank, as (2) states.
- **It also makes my estimate of the energy account (under 0.5 %) suspect for the rod,** whose jump falls near the
  top, where the pressure is high. That estimate stays labelled an estimate, and the integrator's books case on a drag
  is the measure I ask for. If the books show it, the cure is to book the jump's work to the crank, not a slower glide.

## (10) The rod at idle, measured apart (the lead's 14:02): not the books; the walls

**My prediction, written before the runs:** with the rod taken only at the dead centres (B), or with the jump's work
booked to the crank (C), the gas torque does not rise and no extra work is done. **That was wrong.** Every tree below is
the refile with the keep (`af6b8510`), and every drive is the roadster with the rod 133 → 170 mm in 1.5 s at 60
writes a second. The gas work is ∫ gas torque · ω over 4.5–6.5 s, minus the same tree's null:

| tree | idle: lowest (null) | idle: gas work beyond the null | idle: peak gas torque, 0.2 s (null) | bench 2500 rpm, throttle 0.4: lowest (null) |
|---|---|---|---|---|
| A, as filed | −6.0 % (−2.4 %) | +15.8 J | 26.2 (22.1) N m | −1.6 % (−1.6 %) |
| B, the rod taken per cylinder only near its dead centres | −5.9 % | +14.7 J | 26.2 | −1.6 % |
| C, the jump's work booked to the crank (`tqGeom`) | −6.1 % | +18.9 J | 26.1 | −1.6 % |
| **W, the walls' state kept** | **−2.4 %** | **−0.5 J** | **22.1** | −1.6 % |

- **The jump's work is not it.** B gives the gas no jump where the pressure is high, and C pays for it; both leave
  the rise as it was. C's speed matches A's to 0.1 rad/s, so the work booked is negligible. **I have not filed the
  books patch** (`n1-geometry-books.patch`): it would cure nothing measured. My diff is kept, should the integrator's
  books case on a drag show otherwise: `patches/n1-geometry-books-unfiled.diff`, on the keep, not a filing.
- **The cause: `massesInPlace()` called `wall.setup()`.** A rod write passes through the masses (the inertia goes with
  the rod), so at every step of the drag `WallHeat::setup` put each cylinder's state at its intake's closing (`pr`,
  `vr`, `tr`) back to the outside's 101325 Pa and the swept volume, mid-cycle. Woschni's motored pressure,
  `pr·(vr/v)^1.32`, then stood far above the cylinder's own at idle (its closing pressure is 40 kPa), so the
  combustion's term `max(p − pm, 0)` fell to nothing until the next closing. The walls took too little heat, and the
  gas torque rose about 3–6 N m within 20 ms of the first write (4.54 s). At throttle 0.4 the closing pressure is
  near the outside's, which is why the bench did not show it. Each later write reset it again, so the rise lasted as
  long as the drag. A mass or flywheel write did the same once.
- **The mend** (`n1-geometry-walls.patch`, one commit on the keep):
  - `WallHeat::size(bore, swept, nUsed)` sets the sizes alone. The slots past the cylinders in use are set as a fresh
    start sets them, so a landed shape is still the fresh start's to the bit.
  - `setup()` calls it for every slot, so a fresh start is unchanged.
  - `massesInPlace()` calls `size()`.
- **The case, written to fail without the mend:** a mass write and a rod step on the roadster at idle. Each cylinder
  that has not closed its intake in the 10 ms since must hold `wall.pr`, `vr` and `tr` to the bit.
  - Without the mend: 24 failures (`pr` 40.5 kPa → 101325 on all four, both writes).
  - With it: passes.
- **The undershoot after the drag goes with it** (−2.4 %, the null's). So (9b)'s undershoot was this item's after all,
  not the idle loop's.

**Checked on W:**
- The geometry cases, 10 of 10 (the nightly ones included): pass.
- The fast core tier, 85 cases: pass.
- **Filed (16:03, 22 Dec), on the keep (`af6b8510`), applied with `git am` in this order:**
  - `patches/n1-geometry-walls.patch`: sha256 `9339479b1b79f2a104eca740d0a501f02565f8860dd77a43f523a5425d283b9f`
  - `patches/n1-geometry-headers-gas.patch` ((11)): sha256 `eea3b3788e80d4e737df891efa434f68995230f4e1eb929731517a366c1a5c76`
  - Result: sim `723ff233`, tests `fa662dfe`.
- **Run on that tree:**
  - The whole default tier: 763 of 766. The three reds are the base's own, all named before: `host.sim.bakes` (the
    keys), `host.sim.cases` (the turbo four's `boostHunting`, `EngineTest.cpp:611`), `ui.build`
    (`build.dyno.limiter`).
  - The hash census `[.simhash]` with its parts, against the keep tree: 0 of 306 differ.
  - After the dial case was restated to VER's drive: geometry 11 of 11, fast core 86 of 86.

## (11) VER's finding on the refile: the landing's build reset the headers' gas (mended)

- **The fault (VER, measured and bisected):** at a dial's landing on exhaust model 0, the refile asks for the
  builder's network to be built again (`exh.needBuild = 1`), as a fresh start builds it. That build also set
  `exh.tUse[0]` to the builder's cold reference. On model 0, `tUse[0]` is the running reference's headers' gas, by
  which every pipe is timed. It fell about 200 K at the landing (507 → 295–308 K on the small four) and came back over
  about a second. That is a mid-run reset of a running pipe's state: the thing this item exists to avoid.
- **The mend (VER's first way):** the build stays, but `tUse[0]` is kept across it and put back.
- **Measured, on VER's drive** (a fresh small four, the dial 1.6 → 1.8 L at idle from 4 s after the start; lowest over
  the drag and 2 s after, against the second before):

  | tree | 60/s | 2/s | after a 9 s settle | null | `tUse[0]`'s lowest |
  |---|---|---|---|---|---|
  | the refile + keep (and + the walls) | −25.6 % | −26.8 % | −28.2 % | −13.6 % | 295 K |
  | mended | −12.7 % | −12.7 % | −13.3 % | −13.6 % | 499 K |

- **Why my first drive missed the dip, and why the speed alone is a poor witness:** the small four's idle hunts about
  ±13 % by itself. The cold header deepens the hunt only when it lands at some phases of it. On the unmended tree:
  - my drive (a 0.5 s drag from 3 s after the start): −13.0 %, on the null;
  - the same drag one second later: −32.0 %;
  - a 1.5 s drag from 3 s: −24.1 %.

  In every variant, `tUse[0]` fell about 200 K (VER checked the same seven). So the fault's audible size runs from
  nothing to some 19 points past the null, by phase alone. A case on the speed's dip passes or fails by where the
  landing falls. A case on `tUse[0]` itself does not.
- **The case:** VER's drive. It holds `tUse[0]` above 450 K over the drag and 2 s after, which does not depend on the
  phase, and the drive's lowest within 5 % of its null's.
  - Unmended: 295 K, and −30.6 % against −13.6 %.
  - Mended: passes.
- **VER's nit (iii), done:** `exh.b.eng.` is no longer excused whole. Only its running fields are (`tPort`,
  `mdotSlow`, `rpm`, `load`, `vAir`, `tAmb`, `ecuValve`); its sizes are compared. All geometry cases still read 0
  unexplained.
- **The rise's cause (10) and VER's books agree:** the jump does no work that matters (VER: under 0.04 % of the crank's
  at idle). The cause was the walls.

## (12) The click at the sizes (IE-3's finding, 22 Dec evening; the mend `n1-pipes-glide.patch`)

- **The fact (IE-3):** the roadster at idle, one write of its bore 0.083 → 0.0925. At 5.504 s, half a second after
  the write, the output jumps to 0.616 for 3 samples; the idle's own peak is 0.035. The old simulator makes no click.
- **The commit, bisected by each stage's `sim/` under `--sim`** (the largest sample after the write):

  | stage | largest sample |
  |---|---|
  | old | 0.079 |
  | the pair alone | 0.089 |
  | `266e96c8` (geometry in place) | 0.124 at 5.5043 s |
  | `a10cda87` (the walls) | 0.616 |
  | `7888cc8c` | 0.616 |
  | 56f5bc32's sim | 0.166 |

  It is born in `266e96c8`. Why the walls commit makes it louder is not separated. My reading, not measured: the
  same step lands on a different flow in the pipe.
- **The cause, by ablation:** `sizesInPlace` set `lay.pipeD` and `lay.tailD` (their reference × the swept scale^0.45)
  in one sample. It runs at rest, or at the 0.5 s cap while the shape still glides; an 11 % bore step takes ~0.55 s to
  land, so the cap fired. Without that resize: 0.037 on `7888cc8c` and 0.040 on `266e96c8`. Without the
  throttle/plenum resize, or without `massesInPlace`: 0.616, unchanged. IE-3, one line at a time: the tail's
  diameter carries most of it (0.090 with that line alone out).
  - **A smaller bore: corrected by VER-G.** "A smaller bore never moves them" holds only at scale 1 (first, the
    roadster). On an engine bigger than its layout's, above the floor, a smaller bore steps them too and clicks (VER-G's
    second-difference meter: the big block 0.108 → 0.093 ×374, the V10 0.0845 → 0.0695 ×75). The glide cures those
    (×4.5 and ×4.4), and a nightly case writes the big block's bore down.
  - The old simulator made the same change under the remake's fade, which hid it.
- **The mend:** `sizesInPlace` sets the targets, and `pipesGlide()` glides both diameters there at the dials' rate each
  control step, landing exactly. The builder network's landing rebuild (with `tUse[0]` kept, (11)) waits until the
  pipes have landed, so the landing is still the fresh start's to the bit.
  - IE-3's script: 0.037.
  - IE-3's slow drags, over 2 s and 4 s: 0.037 and 0.036, against the head's 0.047 and 0.184.
- **The listener:** every geometry case that writes now hears the output. The largest sample after the write must
  stay within 1.5 times the largest of the second before. The click case writes the bore and the stroke 11 % up:
  - fast: on the roadster, `first` and the turbo four;
  - nightly: on the V10 and the big-bore V8.

  On the head it fails (the roadster ×20, the V10 0.642 against 0.047). With the mend, all 13 geometry cases pass.
- **Two running fields met once the cases listened a second before the write** (the same on the head and on
  `7888cc8c`), named with their reasons:
  - `exh.b.net.d[].pgLast`, the pass gain cached with `pgIn`;
  - `comb.gas[].ticks`, the end gas's tick count over its last cycle.
- **A finding of its own, not mended:** the layout stream's remakes (under the fade, not this path) read 0.109 against
  0.032 before, on the head and with the mend alike. That case prints its listener rather than bounding it. Whether
  the old simulator did the same is not measured.
- **Ruled low, the next window's (VER, 22 Dec): the V10's zipper.**
  - **What:** with the glide, one bore write on `v10-52` leaves 7.35× in the high band (VER's measure: the first
    difference's energy in 10 ms frames) for some tens of milliseconds, with no rise in the peak.
  - **Cause:** the 80 ms glide sets the ducts again every 16 samples, so each re-set is a small step in a pipe's size.
  - **Next:** a per-sample or slower change of the ducts' sizes, with VER's high-band measure as its case. The click
    case now also prints the largest sample-to-sample step, before and after (see the case's output).
- **Left on the mend (VER-G, a measure, not a verdict):** first.json at idle, the bore 0.0825 → 0.0975 in one write
  reads ×56 on the second difference (×14 by hand), and the stroke 0.0928 → 0.1078 reads ×27. It is small in level on a
  very smooth idle, so the peak listener may pass it. Whether a person hears it is not known. Open, with the V10's
  zipper: both are the glide's re-sets every 16 samples, or another size still made in one step (my reading, not
  separated).
- **Not done here:** the throttle's area and the plenum stay one-step. On the roadster they do not click. The 29-build
  table (bore ±5/10/20 %, stroke −10/+10/+20 %, head against mend) answers it for the rest, and follows.
- **The patch:** `patches/n1-pipes-glide.patch` on the branch head `b0141095`. It is under `sim/`, so every bake
  key moves.
  - **First filing** (sha256 `ca84c5c3…`, sim `c1029b6e`): **withdrawn, on VER's read.** `configure` set the targets
    before its own scaling, so every engine bigger than its layout's glided its pipes down to the layout's own at rest,
    with no write:
    - the 6.7 L diesel's 86.08 mm → 60.00, its output at rest 0.0016 → 0.0053;
    - the big-bore V8's 69.92 → 64.00;
    - the census caught it too: 84 of the 302 builds it reached moved.

    I had predicted 0 of 306 and was wrong. The roadster, at scale 1, could not show it, and none of my cases ran an
    engine bigger than its layout's at rest.
  - **Refiled:** the targets are set after the scaling, and a case holds the 6.7 L diesel's pipes at rest to the bit
    (it fails on the first filing, passes refiled). sha256 `3dc0b05b…`, sim `e206eb4d`, tests `05fd091c`.
  - **Third version, tests only; the sim is unchanged** (`e206eb4d`). sha256
    `261a0c4cc8ede05097ceb44f7b4cfb0fa92a2054386893e1d434a664433d3ddb`, tests `6e74575f`:
    - **The landing cases' timing:** they listen over the start's own last second (start(0.5) + 0.997 s = 94 + 187
      blocks = start(1.5)'s 281), so the drive's time is the one they had. The extra second I had added first pulled
      running residues apart (`pgLast` and the end gas's ticks on my machine, `comb.one.outAir` 7e-12 on VER's); those
      names are taken out again.
    - **The rest case** compares the 6.7 diesel's, the big-bore V8's and the V10's pipes with the tip's 86.08, 69.92
      and 61.09 mm, written as numbers (VER's caution).
    - **The big block's bore written down** (nightly, VER-G).
    - **The sample-to-sample step is printed, not bounded.** My prediction (under 1.5× on the roadster, first and the
      turbo four) was wrong. The ratio after against before reads:

      | case | mend | head |
      |---|---|---|
      | roadster, bore | ×2.1 | ×311 |
      | roadster, stroke | ×1.2 | ×89 |
      | first, bore | ×5.7 | ×253 |
      | turbo four, bore | ×5.5 | ×195 |
      | V10, bore | ×2.4 | ×80 |
      | big-bore V8, bore | ×0.97 | ×9.5 |
      | big block, bore down | ×2.7 | ×187 |

      The mend's residue on first and the turbo four is VER-G's: small in level (0.0014) on a very smooth idle
      (0.00024 before).
  - **Fourth version, tests only; the sim is unchanged** (`e206eb4d`). sha256
    `6bdb86c9df80dab62bdd65c02181704bc30aaa195a767b8fd78e3e52c4ac2ac4`, tests `d6435d4a`. VER's machine read version 3's
    nightly stroke/rod landing apart on `comb.gas[2].ticks` (488 against 489) and `comb.one.mix.coolCyl`/`coolPort`.
    VER's own print shows those one ulp apart (8.5714283 against 8.57142925), with the same lambda asked (1.0), the
    same oxygen share and ECU state; the last charges differ by about 0.4 % of air, the snapshot's phase. The case's
    message had printed the fresh value as "8.", read as 8.00. Changes:
    - those four fields, and `outAir`, are named by kind: the last charge's quantities, recomputed every charge;
    - the case's message prints full digits.

    Nothing else changed. Named by kind rather than compared within a few ulp, because a tolerance would loosen every
    field of the instance. Geometry 14 of 14 on this tree (0 unexplained on every landing).
    - **Census on this sim:** 0 of 306 differ from the head (found, not expected). All 14 geometry cases pass. On the
      head, the click cases fail.

## (13) For the next window (the lead's ruling of 21:49: the third version stands; these wait)

**ONE item, three parts, ONE test.** The test is VER's: the high band and the sample-to-sample step after a write,
against a NULL drive of the same build, not against the second before. On `first` the second before still carries the
start's transient. All three parts are measured on `first`, the bore up in one write, the refile's sim; the largest
step is 0.0037 at 5.5043 s against the idle's 0.00033.
1. **The pipes made twice in one control step.** `sizesInPlace` calls `pipesGlide()` right after `pipes()`. Without
   that call (the glide starting at the next control step) the step is 0.0018.
2. **The 80 ms glide re-setting the ducts every 16 samples.** The V10's zipper: ×7.35 in VER's high band for tens of
   ms. `first` at +18 %. Cure: a per-sample or slower change of the ducts' sizes.
3. **0.0016 that is NOT the pipes**, at 5.5126 s. With the pipes held altogether it remains. Out one at a time, none
   of these clears it: the throttle/plenum, the masses, the work integral, the boost machine, the clatter's size,
   jBase, the idle's speed, the gears' torque. Not separated further.

**Beside it, a layout remake's loudness ((12)'s finding (ii), older than today), read against S1's section 9:**
- **Measured:** after one pin write on the roadster at idle, the loud blocks run for about 100 ms from the remake's
  end, up to ×3.9 the idle's peak (0.120 against 0.031), and the speed flares from 72 to 125 rad/s against an idle near
  90. On the mend this is 0.11–0.20 s after the write (the layout rests 0.15 s); on the old simulator 0.03–0.12 s (it
  remade at once), ×3.7 there.
- **So it is S1's "second thing, louder, that is not a step":** the remade engine's first firings, a fresh charge and
  the pipes at rest, here with a flare of speed.
- **It is not S1's tick** (the fade's gain before the reflections and the limiter's delay, which `resetPaths()`
  empties; `listen.fm:391`, `:393`, `:1098`). That tick is a single corner, small in level, and could not raise the
  peak 3.9× for 100 ms.
- **Both are older than today.** A remake should carry neither: S1's cure for the tick (leave `plc` and the limiter's
  delay while the engine runs), and for the flare, a look at what `configure()` gives the cylinders and the pipes
  while running.
- The layout-stream case keeps printing its listener.
- **S1's cause for the fire-up, mine to mend next window (S1, 22:12, measured in a scratch copy):**
  - **The fault:** at every remake of a custom engine the crank loses 35 % of its speed in one sample (the big block
    898 → 579 rpm, `first` 1003 → 642). `mechanicsSetup()`, which `configure()` runs, does not set the bench's load
    on the turning inertia (`mm.j0`) and take the inertia at this angle (`mm.torque`) before the crank's next step, as
    `massesInPlace()` does (`engine.fm`, its lines on the load term). On the big block `jNow` is left at 0.301 while
    the next step takes 0.721, and the root of their ratio is 0.646. With those lines in `mechanicsSetup()` while the
    engine runs, the drop ends.
  - **Age:** older than this item (128f5a7c does the same).
  - **The other causes S1 names:** the cylinders given cold clean air; the intake runners set to the outside's
    pressure. They are in S1's page, section 10.
  - **S1's tick** (the remake emptying the reflections and the limiter's look-ahead) is S1's `s1-reset-paths.patch`.

## (14) `n1-pipes-smooth.patch` (the next window's second item, filed 23 Dec)

sha256 `e1048d307e214c82bbcfb2d91934c104727d09827d6fcef324ade9344426767b`. It applies on the branch head (`2e71c0b0`)
with `git am`: sim `f66ac8fc`, tests `54678dc6` (VER's read, 23 Dec 00:59: the `fe29f0b1` first stated here was my
build tree's, on `b0141095`, whose other tests differ; the two files the patch changes are the same blobs on both bases,
`7cad7691` and `c747cc17`). Files: `sim/engine.fm` and `tests/sim/core/GeometryInPlaceTest.cpp`.

- **What it cures:**
  - **The glide's staircase.** The pipes' diameters glided at the dials' 80 ms, re-sizing every duct, junction and the
    open end each control step. Its first steps are its largest. On first.json one write of the bore +18 % read 24 to
    30 dB over its null in 4–16 kHz (VER-G).
  - **The turbo re-sized in one step** at the sizes' 0.5 s cap (`boost.applyMachine`): the 0.0016 that was not the
    pipes.
  - **IE-1's corner:** 0.55 s after a Bore row drag begins, growing with the size reached; on the baked tip up to 23×
    the idle's. It is that same cap.
- **The design:**
  - Each move of the targets starts a smoothstep ramp over 4 s from where the pipes stand, made once each control step
    and landing exactly.
  - The boost machine's sizing volume rides the same ramp.
  - The pipes are made once in a control step.
- **The cost:** a person changing the bore hears the exhaust's note and the turbo arrive over four seconds, not at once.
  The engine's own shape still glides at 80 ms.
- **Measured** against a NULL drive (the 4–16 kHz band in 10 ms frames; the largest sample-to-sample step):
  - **first.json:** +18 % +24.1/+28.3 dB ×9.8 → +3.9/+2.7 ×1.2.
  - **Every cell:** the roadster, the V10, the twin-turbo V8; +11 % and +18 %, 0.3 s and 4 s drags. Each is within 4 dB
    of its null, every step ×1.3 or under.
  - **IE-1's drag**, emulated by 45 bore writes over 0.75 s on the roadster: the baked tip 0.00647 at 4.5504 s (×6.0,
    +18/+19 dB) → nothing at 4.55 s (×1.2, −0.2/+2.0 dB).
  - **IE-1's own drag, run to its script** (the Bore row through the program with `ie1-page-held`, 1600×1000; IE-1's
    meter, the greatest second difference of the left channel over 4.0–8.9 s against the run with no hand):

    | drag | baked tip | `n1-pipes-smooth` |
    |---|---|---|
    | 45 px | 0.0270, ×22.9, at 4.554 s | 0.0014, ×1.2 |
    | 15 px | 0.0085, ×7.2, at 4.554 s | 0.0014, ×1.2 |
    | slow 45 px | 0.0052, ×4.4 | 0.0013, ×1.2 |

    The tip's figures are IE-1's own, to the digit.
- **The case:** one listener against a null, with the bound stated before the run (within 5 dB; the step within 1.5×).
  - On the filed glide it fails: first +15.6 dB ×11.9; the roadster +11.8 dB ×3.5.
  - On the design it passes everywhere. The one exception, the twin-turbo V8's one write, is held by the band (+3.5 dB),
    its step (×1.66, the shape's own glide 0.05–0.09 s after the write) named with its reason. No bound moved.
- **Checks on the final tree:**
  - The census, on the same binary as the head's: 0 of 306.
  - The geometry cases: 16 of 16, every landing 0 unexplained after the 5.5 s wait. `pgLast` is named with `pgIn`
    (the builder's landing rebuild now comes after the ramp).
  - At rest, three big engines' pipes stay at the tip's figures to the bit.
  - The whole default tier: 936 of 937 (`host.sim.bakes`, the keys).
- **Kept out, on measurement:** the open end's `z` slid per sample (IE-X's diagnosis) makes no consistent difference
  under the ramp. It and the duct wall switch (`duct.fm:329`) are G's, for the next window.
- **Still mine:**
  - `mechanicsSetup()`'s speed drop at a remake (S1, (13));
  - the shape's own 80 ms glide (a page first: what a 0.2, 0.5 and 1 s ramp does to the step, and to the delay a
    person hears between the hand and the engine).

## (15) `pgLast` named (`n1-landing-pglast`, pushed as 4875bcd7, tests only)

- **The red:** CI's long run on ba279ff6 (an AMD EPYC 7763) failed the nightly masses landing on
  `exh.b.net.d[55].pgLast`, a last digit apart (0.990068 both to six). This machine and the lead's read it equal.
- **Why it is named, by the code:** `XBuild::filterFirst` (`slots.fm`) makes `pgLast = passGain(p)` in the same step
  as `pgIn[k] = in[k]`, and keeps both while every input stays within 1e-4 of `pgIn`. It is a cache of the same kind
  as `pgIn`, already named, and it is apart wherever `pgIn` is. It is not a state the landing carries.
- **Why only that machine: a READING, not tested.** This machine is an Intel Xeon with AVX-512 and FMA; the EPYC has
  AVX2 and FMA but not AVX-512. The JIT compiles for its host, so `passGain`'s sums may vectorize at another width and
  round in another order.
- **What is not yet known:** the nightly geometry cases have only ever run on CI's kind of runner in a long run, so the
  next long run tells whether any other field of the whole-instance diff splits there.

## (16) `n1-shape-returned.patch` (VER-G's find of 23 Dec 01:45; the lead's ruling of 02:51: the third window's second commit if fully checked first, else first in the fourth)

sha256 `ed969728915a42d00b52a3feafbc720894c6cee90e983b23c8a8d3b30cefa6be`. It applies with `git am` on the tip
(`82655363`, the commit that filed it; sim and tests as `d6cbdc21`) after `g-valvesolve-default-0.patch`: sim
`5a71fa80`, tests `5d436b6a` (VER's read, 03:47: on G's own base `966c1896` the tests tree is `394018f7`).
Files: `sim/engine.fm` (7 lines) and `tests/sim/core/GeometryInPlaceTest.cpp`.

- **The fault:** `sizesInPlace(0)`, made at the 0.5 s cap for a shape still on its way, left `shapeUsed` as it was.
  A shape given back its own value to the bit before any rest found nothing owed at the signature it began from, and
  the engine stayed at the sizes it passed through. In since geometry in place.
- **The mend (VER-G's line):** `else shapeUsed = -1.0e30f;` after the landing's block: made short of the target, the
  sizes are owed, and are made again at the next rest.
- **Its cases, MEASURED on this machine:**
  - the roadster's bore +9 % over 1 s (60 writes) and back to the bit, against a fresh start, whole instance: 0 fields
    apart unnamed; 338 without the mend;
  - out over 1 s and back, 3 s at idle, then the dyno at 3000 rpm, full throttle (VER-G's drive; means of 0.1 s),
    against the engine left alone through the same blocks:

| Build (the drag) | Sizes with the mend | Most boost with / without the mend |
|---|---|---|
| `first` (+12 %) | the pipes', tail's, machine's, plenum's equal to the bit | -0.3 % / -33 % |
| `twin-cam-roadster-18` (+12 %) | equal | (no machine) |
| `twin-turbo-hot-vee-v8-40` (+12 %) | equal | +0.3 % / -54 % |
| `three-cylinder-10-turbo` (+25 %) | equal | +0.4 % / -67 % |

  - Without the mend the sizes stand off: `first`'s pipes 56.18 mm for 52.00, the three-cylinder's machine
    1.43 L for 1.00. The bound on the boost, stated before the run: within 3 %.
- **One field named, with its reason:** `exh.b.net.d[].dWall`, beside `cWall`. It is the bore the wall's loss was
  last made at. The gas's moves remake it (`Duct::set`: a sound speed 1.5 m/s off), not the bore's on a plain duct
  (duct.fm:357-358), so on the way back the last making can fall a few um short: 0.0520081 for 0.052.
- **Run on that tree, one binary:**
  - the whole default tier: 988 of 990; the two reds are the base's, `host.sim.bakes` and `host.sim.cases`, both at
    `EngineTest.cpp:1399` (the bakes' key and its stale tables);
  - the hash census `[.simhash]` with its parts, the head's sim against the patch's: 0 of 306 differ;
  - geometry 16 of 16.
- **Read by VER-G (03:03):** the sizes and the flat-out figures come back on all four builds; the return is quiet on
  `first`, the roadster and the hot-vee at twelve moments (a tick at most 0.075 of the idle's loudest). On
  `three-cylinder-10-turbo` the return clicks, 34 ms after, up to 6.7 times the idle's loudest. That is not this line:
  it is the wall filter switching as the pipe's loss crosses half a dB, which the branch does without the mend too when
  the bore has rested before it is given back. It is G's duct mend (1), for the fourth window.
- **The prediction for P's rehearsal:** its values stay `main`'s. The line runs only while a shape is on its way, and
  a rehearsal moves none.

## (17) `n1-pipes-smooth-v2.patch` (the fourth window, after `n1-shape-returned`; it replaces (14)'s `n1-pipes-smooth.patch`)

sha256 `cdffd11cf6b3fc4facd80af19d8df23ef4c13fccd92520aac0c7d8e21395928b`. It applies with `git am` on the tip
(`26d90c80`; sim and tests as `d6cbdc21`) after `g-valvesolve-default-0.patch` and `n1-shape-returned.patch`: sim
`49354aa6`, tests `5939fc43`. Files: `sim/engine.fm` and `tests/sim/core/GeometryInPlaceTest.cpp`. Version 1
(`e1048d30`, (14)) is withdrawn: VER's GO of 02:52 was a reading of it, and VER-G found that it lagged a long drag.

- **What changes from version 1:**
  - **The ramp is carried on when the size moves again.** A single write is v1's smoothstep of 4 s exactly. When the
    target moves before the ramp ends, a new cubic begins from where the pipes stand at the rate they have (Hermite;
    the rate clipped to [0, 3 d / 4 s] toward the target, so it never passes a target that holds still). v1 began
    again from rest at each write, and lagged a long drag. **CORRECTED (VER-G's read, 23 Dec 04:59): the lag does
    NOT meet the bound stated for it, at least 70 % of the way at a 5 s drag's end.** On `first`, +12 % in 300 writes,
    one write every 800 samples, read at the last write: the pipes 55 % of the way (VER-G reads 44 % on its tree), the
    size asked at that moment 94 % (the sizes come at the 0.5 s cap), so 58 % of what the hand has asked; 71 % a second
    later; landed some 4 s after. v1 read 17 to 31 %. The 75 % first stated here was read 0.2 s after a drag of 4.8 s,
    against the landed size: a wrong reading. Options measured for the lead's choice in (18).
  - **The boost machine ramps after the engine's own swept volume as it glides** (`machineVd()`, configure's
    volume: twice vTotal on a rotary or a custom two-stroke), on a ramp of the same 4 s, and is sized again after the
    sizes (`machOwed`: the redline and the design speeds move with them). v1 ramped it to the sizes' stepped targets.
  - Each ramp (module `Ramp`) lands on its target exactly, its state as a fresh start's.
  - A first try, a critically damped follower, was dropped: at the same nominal 4 s its peak rate is some 2.3 times
    the smoothstep's, and `first`'s step against the null read 1.88 and 2.25 times (bound 1.5).
- **The machine's ramp, chosen by VER-G's bound (23 Dec 02:28), stated before the runs:** on the dyno at 3000 rpm,
  full throttle, the bore +12 % in a second, every 0.1 s mean of the boost from the drag's start to 6 s after within
  0.95 of the lowest and 1.05 of the highest of the engine left alone. The hot-vee, lowest and highest over its own:

| Tree | Lowest | Highest | |
|---|---|---|---|
| the glide alone (the tip) | 0.908 | 1.058 | out |
| v1 | 0.990 | 1.021 | within |
| v2, the machine on 0.5 s | 0.988 | 1.013 | within |
| v2, the machine on 1 s | 0.984 | 1.014 | within |
| v2, the machine on the pipes' 4 s | 0.993 | 1.018 | within |

  `three-cylinder-10-turbo` was within on every tree (0.998 to 1.012): it does not part them on this drive. My
  prediction, that 0.5 s would fail on the hot-vee, was wrong. All three within, the machine takes the pipes' own ramp
  (VER-G's suggestion): one constant fewer. VER-G's first bound on the boost (726/1055/830) is withdrawn by VER-G: it
  was 3 mbar on a closed throttle.
- **Its cases:** the landings wait 5.5 s (the ramp's 4 s after the sizes); a stroke dragged out and brought back to
  the bit lands on the fresh start's engine (VER-G's LOW of 03:36); the boost through a drag at full throttle within
  VER-G's bound (the hot-vee: 0.993, 1.018; it fails on the glide); `n1-shape-returned`'s cases wait out the ramp.
- **Run on that tree, one binary:**
  - the whole default tier: 991 of 993; the reds are the base's, `host.sim.bakes` and `host.sim.cases`;
  - the census `[.simhash]` with its parts, `n1-shape-returned`'s sim against this one: 0 of 306 differ;
  - geometry 20 of 20;
  - ENGINE's listening case (`build.enginenightly.listen`, IE-3's meter) at VER-G's twelve moments (the starter
    held 0 to 5600 samples longer), the window to 10.3 s; the tick over the engine left alone at the same moment,
    the prediction within 1.5:

| Build, the hand | Tick, over twelve moments | Thump, most |
|---|---|---|
| `first`, the bore written at once | 1.16 to 1.41 | 1.17 |
| `first`, the bore dragged | 1.19 to 1.39 | 1.21 |
| `first`, the stroke dragged | 1.14 to 1.29 | 1.11 |
| the roadster, the bore written at once | 0.98 to 1.11 | 1.06 |
| the roadster, the bore dragged | 0.97 to 1.04 | 1.05 |
| the roadster, the stroke dragged | 1.30 to 1.34 | 1.03 |

  (the glide alone, VER-G's twelve on `first`: 15 to 38.)
- **Not covered here:** IE-C's landed case; `three-cylinder-10-turbo`'s click at a return, which is the wall
  filter's switch (G's duct mend (1)), expected on this ramp too until that mend is under it.

## (18) The lag's options (for the lead's ruling; nothing moved in the filed v2)

Measured on one binary. The drive is VER-G's: `first`, +12 % in 300 writes, one every 800 samples, read at the last
write. The listening is ENGINE's case (IE-3's meter) at VER-G's twelve moments, the tick over the engine left alone.
The bounds were stated before the runs: the lag at least 70 % at the drag's end, the tick at most 1.5.

| Ramp | The pipes' target | Lag at the end / 1 s after | Geometry | Tick, `first`, twelve moments |
|---|---|---|---|---|
| 4 s (as filed) | the sizes, at the cap or at rest | 55 / 71 % (fails) | 20 of 20 | 1.16 to 1.41 |
| 4 s | the gliding size, each step | 55 / 71 % (fails) | 20 of 20 | not run |
| 3 s | either | 66 / 82 % (fails) | 20 of 20 | not run |
| 2 s | the sizes | 77 / 92 % | 20 of 20 | 1.61 to 1.80 (fails) |
| 2 s | the gliding size | 77 / 92 % | 20 of 20 | not run |

- Where the target comes from changes nothing: the ramp's own length decides the lag.
- No length of this ramp meets both bounds. The choice is which bound gives, and the lead has it; no length between
  2 and 4 s is to be found to fit both.
- The glide alone reads 15 to 38 on the same listening drive; v1 reads 17 to 31 % on the lag.

## (19) `n1-pipes-smooth-v2-2s.patch`: the 2 s form (the lead's ruling of 23 Dec 05:15, unless the owner says otherwise)

**The choice between 4 s and 2 s was the owner's, on 23 Dec ("Follow the hand faster"; the lead, 08:55), with the
figures they were shown: 55 % against 77 % of the way at a long drag's last write; a tick of 1.2 to 1.4 against 1.6 to
1.8 times the idle's own.** The fourth window takes `n1-pipes-smooth-v2` with this commit on top; `n1-pipes-smooth-v2`
alone is not taken, and its file stays as the base this one sits on.

sha256 `257acbd7187ad3de1fb447d00f31742197faa07f9f7c3999e33325b229069add`. One commit ON TOP OF
`n1-pipes-smooth-v2.patch` ((17), the 4 s form, kept as filed so that either can be taken on the owner's word). With
`git am` on the tip (`8cdc8867`; sim and tests as `d6cbdc21`) after `g-valvesolve-default-0`, `n1-shape-returned` and
`n1-pipes-smooth-v2`: sim `a339947a`, tests `e510d965`. Files: `sim/engine.fm` and
`tests/sim/core/GeometryInPlaceTest.cpp`.

- **What changes from the 4 s form:**
  - the pipes' ramp over 2 s (`kPipesSettle`);
  - the boost machine sized straight at the engine's gliding volume each control step it moves: no ramp of its own,
    and no `machOwed` (the lead's rule of 06:02: no code stays that nothing measured needs and no case can hold);
  - the long comment put back above `pipesGlide` and `sizesInPlace` (VER-G's nit).
- **Its new cases** (bounds stated before the runs):
  - *a long drag's pipes follow the hand*: `first`, +12 % over 5 s, one write every 800 samples; at the last write the
    pipes at least 70 % of the way to the size that write asks. 77 % here (92 % a second later); the 4 s form 55 %;
    with the ramp's rate not carried (VER-G's break), 54 %: it fails;
  - *a size given back turns the pipes home*: `first`, +25 % over 1 s and given back; from the moment the sizes ask
    for the size given back the pipes move only toward it, never short of it, and land on it exactly. With the rate
    not clipped toward its target (VER-G's break) a step goes back out 5.3e-5 m after the turn: it fails. (A first
    form, "never further out than at the return", was wrong: the sizes turn only at the next rest or cap, and until
    then the pipes rightly go on toward the last size asked.)
- **Run on that tree, one binary:**
  - the whole default tier: 993 of 995; the reds are the base's, `host.sim.bakes` and `host.sim.cases`;
  - the census `[.simhash]` with its parts against `n1-shape-returned`'s sim: 0 of 306 differ;
  - geometry 22 of 22;
  - VER-G's dyno bound on the hot-vee: 0.993 to 1.003 of the engine left alone's (the 4 s form 0.993 to 1.018; the glide
    0.908 to 1.058).
- **Listening over a whole cycle of the idle** (ENGINE's case, IE-3's meter; the starter held 0 to 8800 samples longer
  in steps of 80, 111 moments; the window to 10.3 s; the lead's bounds: the tick 3, the thump 1.7, over the engine left
  alone at the same moment):

| Build | Tick, the bore dragged / written / the stroke | Thump, most |
|---|---|---|
| `first` | 1.56-1.80 / 1.53-1.77 / 1.17-1.55 | 1.25 |
| `twin-turbo-hot-vee-v8-40` | 0.74-1.30 / 0.72-1.10 / 0.94-1.52 | 1.15 |
| the roadster (the 2 s form with the machine's ramp: it has no machine) | 0.95-1.11 / 0.98-1.14 / 1.21-1.36 | 1.11 |
| the 3 s ramp, `first`, for the table | 1.33-1.59 / 1.29-1.56 / 1.12-1.34 | 1.22 |

  - `three-cylinder-10-turbo` clicks at 5.30 s, some 1.3 s after the write, up to 44.9 times the idle's corner and a
    thump of 3.2. It is the same with the machine's ramp kept (43.8 at 5.305 s), so it is the pipes crossing the wall
    filter's switch (`wallOn` in duct.fm, half a dB): G's duct mend (1), not this patch. Its rows are apart until that
    mend is under it.
  - The hot-vee run's one red is the harness's hand-travel check on the compression drag (the hand came to 12.9 on that
    build's drawing), not the sound: IE-3's, who agrees (23 Dec 06:17).
- **The machine stepped at the 0.5 s cap** (VER's mutation of 22 Dec, the thing heard) is held by the existing cases:
  the hot-vee's step 5.12 times the null's and `first`'s 1.86 (bound 1.5), the dyno bound 0.912 to 1.067: they fail.
- **Named, as VER-G judges them:** `x = to` at a ramp's end is its exact landing (the landing cases compare to the bit);
  `machOwed` is gone, since nothing the sizes set at rest (the redline, the design and peak speeds) moves with a bore or
  a stroke: without it all 22 cases passed, against my prediction that a landing case would fail.

## (20) `n1-remake-speed.patch`: a remake keeps the crank's speed (S1's section 10.1; the fourth window, after S1's three)

**REFILED 23 Dec, second time, tests only** (VER-S's 11:27 finding on the dyno case; the sim is unchanged): sha256
`72e4fb01fe7bdb92af6a39df12ef8694ede73da2fff625a484001d19c6a00157`. It replaces `1ca970df…` (the refile after the
integrator's finding (4) and VER-S's NO on the first filing, `396dedbe`). With `git am` on the tip (`2912b014`; its sim
`5a71fa80`) after `n1-pipes-smooth-v2`, `n1-pipes-smooth-v2-2s` and S1's three in S1's order (`s1-listen-notanumber`,
`s1-guard-carriers`, `s1-reset-paths`): sim `f3fde9d4`, tests `978aa88b`. (Third refile, tests only, 23 Dec afternoon: the idle case's two bounds restated from
their distribution, the lead's ruling of 14:04; `1cf97da2…` before it.) Files: `sim/engine.fm`
and `tests/sim/core/GeometryInPlaceTest.cpp`.

- **The fault (S1, measured):** `mechanicsSetup()`, which a remake runs, makes the moving masses again (`mm.setup`)
  and leaves their inertia at its mean with the bench's load off it. The crank is stepped by its energy, so it keeps
  the root of the two inertias' ratio of its speed in one sample. The in-place path had the lines; the remake had not.
- **The mend:** those lines in one function, `crankInertiaHeld(dyno)`, called by both paths; in `mechanicsSetup` only
  for a running crank (`crank.omega >= 2`, where `MovingMasses::advance` steps the energy: called at configure too, it
  moved two two-strokes' starts, 2 of 306, against my prediction of 0).
- **The dyno (the integrator, VER-S):** the remake also set `dynoOn = 0` for the rest of its block, so the 16 samples'
  step put the bench's load on `j0` and the next block's took it off; the crank moved by their ratio's root a block
  after the remake. `set.load` is `spec.engine.benchLoad` (engine.fm:2338), set by 103 shipped files (69 at 0.3), so
  shipped builds on the dyno hit it: VER-S 1.5 times the speed at 3000 rpm. Now `dynoOn = dynoNow()`, the expression
  `readControls` uses, in one function (the integrator's option (b)). A first try that passed the state to the
  inertia while leaving `dynoOn = 0` was wrong (the step put the load back: 0.517 in the block).
- **Its cases, restated 23 Dec afternoon (VER-S's finding: the core bench plays whole blocks of 512 and rounds what
  it is asked to, so `play(256/48000)` played 512; my cases' "blocks of 256" were 512, "calls of 512" were 1024, and
  "0.1 s", "0.5 s", "the second after" were twice that).** Every case now plays `Bench::kBlock` and counts its windows
  in it. No bound was moved; one new check has a bound stated from a measured spread (the 5000 rpm next block, below).

| Case (blocks of 512) | Without the mend | With it | Bound |
|---|---|---|---|
| idle, a layout: the block after (`first`, roadster, big block, V10) | 0.633 to 0.638 | 0.9846 to 1.0058 over ten starts | at least 0.95 (was 0.98) |
| idle, at the lowest in the second after | 0.537 to 0.575 | 0.876 to 0.977 over ten starts | at least 0.75 (was 0.85) |
| the dyno, 3000 rpm, pedal 0.5, the builds' bench load; roadster and `first`; a layout and `valve.model`: `mm.j0` the same to the bit for 0.1 s (9 blocks) | apart in 1 | apart in 0 | 0 |
| the dyno, 5000 rpm floored, the roadster: `mm.j0` | apart in 1 | apart in 0 | 0 |
| the same, the remake's block, ten starts | 0.993 to 1.002 | 0.9845 to 1.0059 | 0.97 to 1.03 |
| the same, the next block, ten starts | 1.216 to 1.223 | 1.013 to 1.0225 | 0.90 to 1.10 (new; stated from these) |

- **The idle's two bounds restated from their distribution (the lead's ruling of 14:04; VER-S's 60 points):** the
  first bounds had no room (VER-S: the block after 0.9836 on the big block, against 0.98). Ten starts (1.5 to 2.4 s) on
  each build, mended: the block after, the builds' means 0.9943 to 0.9982, sd at most 0.0077; the lowest in the second
  after, the lowest build's (the big block) mean 0.9285, sd 0.0259 (VER-S: lowest 0.873). 0.95 is 5.8 sd under the
  lowest build's mean, 0.75 is 6.9 (0.85 was 3.0); the fault reads 0.633 to 0.638 and 0.537 to 0.575, still failing
  both. The idle case passes on `f3fde9d4` and fails on the sim before the mend; geometry 26 of 26 on `3d2ee69c` and 25
  of 26 on `f3fde9d4` (the dyno's entry, `n1-dyno-inertia`'s own); the tier 997 of 999 (the base's two reds).
- **No speed bound at 3000 rpm, on either build (VER-S's 11:27 and 12:16; the lead's 11:27):** there the fault shows only
  in `mm.j0`. The filed version's remake block read 0.992 to 0.997 on the roadster and 1.019 to 1.020 on `first`, so it
  passed any speed bound. The remade block's own spread on VER-S's machine, in blocks of 512 at 60 points: `first` 0.949
  to 1.034 (30 of 60 outside 0.97 to 1.03; with no remake, 2 of 60); the roadster 0.971 to 1.016, within 0.001 of the
  bound. So a speed bound there catches nothing and can turn a machine red; `mm.j0` to the bit decides. VER-S reads that
  spread, there before this patch too, as the absorber made again with no torque plus the engine's own lost firings
  (its judgement; not separated).
- **At 5000 rpm floored the speed decides, but in the next block, not the remake's** (my prediction was the remake's
  block, about 1.2: wrong, it read 0.9936). So the remake's block keeps 0.97 to 1.03 (VER-S 0.983 to 1.008 at 60
  points), and the next block is checked within 0.90 to 1.10. That bound is stated from the ten starts, between the mend's
  1.013 to 1.0225 (where the absorber's rise begins) and the fault's 1.216 to 1.223, with room on both sides for
  another machine. The no-remake swing there, block to block over 40 blocks after each of ten starts: 0.9945 to 1.0044
  (VER-S 0.9944 to 1.0045); at 3000 the roadster 0.994 to 1.007 (VER-S 0.9954 to 1.0072). On the same probe `first` at
  3000 read 0.990 to 1.015 here and 0.9717 to 1.0267 on VER-S's machine: the machines differ on `first`.
- **`dynoNow`'s `ecu.state == 2` now held (VER-S's sixth break; the lead's 11:27):** the case "the engine dyno lets go of
  an engine switched off and remade as it coasts". The roadster and `first` on the dyno at 3000 rpm; the key off;
  valve.model switched (a remake) or a layout written (in place) 0.05 s after. Bounds stated before the run, over the
  0.5 s (47 blocks) after the write: every block at most 1.01 of the write's speed, at 0.5 s below 0.95 of it, `mm.j0`
  the same to the bit, the state not 2.

| On `n1-remake-speed` alone (blocks of 512, 0.5 s) | highest | at 0.5 s | `mm.j0` apart |
|---|---|---|---|
| as filed (passes) | 0.987 to 0.9995 | 0.65 to 0.69 | 0 |
| the check out of both calls | 1.052 to 1.081 | 1.04 to 1.08 (the dyno holds the dead crank) | 0 |
| out of `readControls` only | 1.24 to 1.28 | 1.04 to 1.08 | 1 |
| out of the remake's call only | 1.09 to 1.19 | 0.46 to 0.50 | 1 |

  With `n1-dyno-inertia` on top it passes too (at 0.5 s 0.73 to 0.77 there: the key off takes the dyno away, the
  bench's load comes onto the inertia, and that mend carries it).
- **Not this patch's, measured before it too:** some 40 ms after a remake on the dyno the crank rises 5 to 12 %
  (`first` 1.123 with the mend, 1.125 before it; the roadster 1.057 and 1.058): the dyno's absorber is made again at a
  remake (`dyno.setup` zeroes its integral). My 0.1 s window bound (0.90 to 1.10) is withdrawn from this patch for that
  reason. It is `n1-dyno-absorber`'s, to come.
- **Run, one binary:** the census `[.simhash]` with its parts, the head's sim and this one: 0 of 306 (on `f3fde9d4`,
  which this refile does not touch); the whole default tier on the restated tests, with `n1-dyno-inertia` on top, 997 of
  999 (the base's two reds, `host.sim.bakes`, `host.sim.cases`; 999 entries, as each geometry case is one, two new);
  geometry 26 of 26 on my sim and on `3d2ee69c` (S1's three under it); on `f3fde9d4` 25 of 26, the one red being
  `n1-dyno-inertia`'s own case (1.215), as it should without that mend.
- **The order with S1's three:** they touch other lines (`s1-reset-paths` one call in configure), and `recover()`
  needs nothing from this (it puts the engine back at rest). So this sits last.
- **The loud firing after a remake (VER-S's question), with S1's three under both:** my peak meter (the 0.4 s after
  over the idle's peak) 1.85, 3.44, 3.48, 3.64 to 1.61, 3.04, 2.55, 3.32 (`first`, roadster, big block, V10); VER-S's
  corner 15 to 30 % lower. Lowered, not ended: S1's (2) and (3), the runners at the outside's pressure and the cylinders'
  cold, clean air, are not touched.
- **To come, each its own patch (the lead's ruling of 10:39):** `n1-dyno-inertia`, VER-S's mend in `mechanics16`
  (entering the dyno from idle throws the crank 1.215 times its speed today; mended 0.987), with its own census (VER-S:
  it moves one hash, x025) and P's check five on the bake; `n1-dyno-absorber`, the absorber's state kept across a remake.

## (21) `n1-dyno-inertia.patch`: DRAFT, not filed for any window (VER-S's mend; the lead's ruling of 23 Dec 10:39)

sha256 `a9659b91c1f817c996290ff38037b02d22a1548979465db00b36002e52a66f3b` (regenerated on the refiled (20); the
change itself the same as `e56de370…`'s). On top of `n1-remake-speed` ((20)): sim `f3fde9d4` to `3d2ee69c`, tests
`02fb9694` on the tip. **Its census, one binary, both sides passed:** 1 of 306 moved, as
VER-S and I predicted: `combo/findings/x025-two-stroke-rotary-silent`, its hash `5f88a387fc404c8e` at 107.35 rad/s to
`51027cacf6773948` at 164.05 rad/s (a two-stroke rotary's silent finding: wants a look at what it holds before this
goes in). **P's check five (P, 12:04; head `f3fde9d4` against `3d2ee69c`, one binary):** the bake MOVES. Gates "31 archetypes
idle within their bands" on all four; keys 44 of 44 and values 43 of 44 moved (only `four-cam-v8-50`'s camIn not);
every knock table's load axis moves (the NA engines' in the 4th digit, the turbos' more: `twin-turbo-hot-vee` 2.19 to
2.24); the largest cells camIn 10 deg (three builds), knockLimit 7.21 deg (`first` and `turbo-four-20-gdi`, a cell 12.36
to 5.15). P's reading: the bake enters the dyno and moves the bench load at every point, so it sees the changed inertia
at every step; the census's 1 of 306 counts no baked table. The held turbo step (`first.json` 1796 rpm, EngineTest.cpp:993)
385.16 to 390.05, +4.90, 64 % of its bound 7.68 (inside, 1.83 to spare; the knock limit alone +4.39): FLAGGED by P. If
this goes in a window, the bake goes with it, and its message carries that hold. Whether that is fit is the lead's.
**Waiting on:** its tier, and the lead's ruling on the bake's move. It does not go in the fourth window unless that check is clean and both readers pass it in time.

- **The fault (VER-S, measured; on `main` today):** the 16 samples' step set the turning inertia (`mm.j0`: the bench's
  load on it, or not on the dyno) without carrying the change into the inertia the crank's energy step last held
  (`mm.jNow`), so the crank moved by their ratio's root whenever the load came on or off: entering the engine dyno from
  idle, and the load dial.
- **The mend (VER-S's, as VER-S wrote it):** in `mechanics16`, `mm.jNow += j - mm.j0; mm.j0 = j;`.
- **Its case** (bound stated before the run): the roadster at its bench load of 0.3, the dyno entered from idle and held
  at the speed the crank turns; each block of the 0.05 s after within 0.85 to 1.15. Without: 0.915 to 1.215; with:
  0.987 to 1.014. Geometry 25 of 25.

## (22) `n1-dyno-absorber`: written, NOT FILED (the lead's ruling of 13:33; measured 23 Dec afternoon)

- **The mend as ruled:** `Dyno::retake(J)` (core/dyno.fm) keeps the absorber's state and scales its integral by the old
  inertia over the new (the term J wn^2 integ, the torque, unchanged). `mechanicsSetup` calls it in place of
  `dyno.setup` while the dyno holds the crank (`dynoOn` now computed before it); the in-place path's `dyno.j = …`
  becomes `retake` too. On `n1-remake-speed` alone: it shares no line with `n1-dyno-inertia`, so it stands without it
  (measured only without it). Kept as a local draft, not in `patches/`.
- **The case's bound, stated before the run:** in every block (of 512) of the 0.1 s after a remake on the dyno, the
  speed within 0.90 to 1.10 of the block before; the roadster and `first` at 3000 rpm (a layout and `valve.model`), the
  roadster at 5000 floored. My predictions were wrong twice: that the layout write (I took it as in place) would not
  rise (it is a full remake through `configure` too, and rose); and that the mend would hold within 0.98 to 1.02.
- **Measured, ten starts (1.5 to 2.4 s) each:**

| | without the mend | with it |
|---|---|---|
| `first` 3000, a layout: the 0.1 s window | 0.9496 to 1.1269 | 0.9037 to 1.0484 |
| `first` 3000, `valve.model` | 0.9489 to 1.1197 | 0.9148 to 1.0525 |
| the roadster 3000, `valve.model` | 0.9714 to 1.0648 | 0.9546 to 1.0282 |
| the roadster 5000, a layout: the window | 0.9845 to 1.0342 | 0.9758 to 1.0094 |
| the same, the remake's own block ((20)'s bound 0.97 to 1.03) | 0.9845 to 1.0059 | 0.9758 to 0.9973 |

- **So it ends the rise and deepens the dip:** `first`'s worst comes from 1.127 to 0.904, 0.004 from the bound; and
  (20)'s 5000 rpm remake-block check keeps 0.006 of room. By the night's rule that is no pass, and I do not file it.
- **Why (measured, `first` at 3000, one start):** in the remake's block the engine's own gas torque falls. Its 20 ms
  mean (`crank.tqMean`, which a remake does not reset; only `recover()` does) goes from 430 to 269 N m in that one block,
  the same on both sims, so for about a block the remade engine gives little or no torque. Without the mend the absorber
  is made again at the same moment, starts at -121 N m, and the crank falls only to 0.951, then overshoots to 1.083
  (3294 rpm). With the mend the absorber keeps pulling some 400 N m against an engine that gives little: the crank falls
  to 0.923, then recovers with no overshoot. So the absorber's restart was half-hiding a lost block of the engine's
  own torque at every remake. Which part of the remade engine loses it (its charge, its firing; S1's (2) and (3), the
  runners at the outside's pressure and the cylinders' cold, clean air, are the candidates I know) is not measured.
- **The order this asks for:** the engine's lost block at a remake first; then the absorber, its case at 0.90 to 1.10
  with room. Census not run (not filed; my prediction for it would be 0 of 306, since the census does not run the dyno).

## (23) The remake's transient: what a running engine loses at a remake (a page before code; the lead's ruling of 13:49)

> **VOID (23 Dec, 16:2x): the figures of (23) and (24) below.** Their probes ran today's simulator against OLDER BUILDS:
> the probe binary's tree (builds `53b1c02e`) is not the tip's (builds `1c0dab3f`), and `TEE_CORE_SIM` swaps the
> simulator in, not `content/builds`. Every spread of the carry and its controls there is of a pairing that ships nowhere.
> They are re-measured on the carry tree's own binary (simulator `f3fde9d4` the head, `1444e941` the carry; builds
> `1c0dab3f`); the new figures replace them when filed. From now each probe's figures are quoted with the simulator's and
> the builds' hashes (the lead's rule of 16:23).


One fault with three faces: the crank's speed after a remake, the loud first firing (S1's section 10, VER-S's corner) and
the lost block of torque on the dyno ((22)). Starting from S1's section 10 and its scratch undoings
(`probes/s1-remake-undone.diff.txt`, with S1's thanks). All measured on `n1-remake-speed`'s sim (`f3fde9d4`, S1's three
under it), one binary, scratch sims only. Nothing here is a patch yet.

### (a) The trace: each store before the remake, just after, and over the cycles after

`valve.model` switched (a full remake through `configure`); 16-sample steps around the remake; "cycle" is the mean of
the cylinders' gas torque over 720 degrees (the cycle before the write, the first cycle from the remake, the next).
Runners: the mean over ports of the arriving wave at the plenum's end, over the outside (a cleared runner reads 0, the
outside's pressure); cylinders: by mass.

| `first` / roadster | crank rpm | gas torque, cycle (N m) | plenum (kPa) | runners (kPa over the outside) | cylinders' gas (K) | burned share | cylinders' mean p (kPa) |
|---|---|---|---|---|---|---|---|
| idle, before | 1021 / 1131 | 28.4 / 26.5 | 37 / 28 | -33 / -36 | 812 / 807 | 0.66 / 0.62 | 93 / 91 |
| idle, just after | 1016 / 1127 | | 40 / 34 | 0 / 0 | 291 / 291 | 0 / 0 | 71 / 68 |
| idle, the cycle after | 1164 / 1268 | **69.3 / 67.3** | 38 / 41 | -32 / -29 | 793 / 840 | 0.47 / 0.50 | 205 / 205 |
| idle, the next | 1172 / 1289 | 31.5 / 33.7 | | | | | |
| dyno 3000, before | 2966 / 3011 | 372 / 204 | 226 / 99 | +61 / -2 | 1444 / 1289 | 0.26 / 0.15 | 2468 / 694 |
| dyno 3000, just after | 3023 / 2993 | | 190 / 99 | 0 / 0 | 296 / 296 | 0 / 0 | 165 / 104 |
| dyno 3000, the cycle after | 3277 / 3141 | **292 / 153** | 182 / 98 | +39 / -2 | 951 / 837 | 0.37 / 0.33 | 750 / 627 |
| dyno 3000, the next | 3115 / 3040 | 383 / 199 | | | | | |
| control, no write: the cycles | | 372, 394, 384 / 204, 203, 204 | | | | | |

So a remake gives every cylinder cold, unburned gas at the plenum's (or the outside's) pressure, the burn under way
included. At idle that is a dense, undiluted charge: the cycle after gives 2.4 times the idle's torque, the loud firing.
On the dyno, the cylinders firing at that moment lose their charge: the cycle after gives 22 to 25 % less. The runners go
to the outside's pressure and come back within a cycle. A third store I did not expect: `configure` calls `valvesMade()`
directly, which gives every cylinder the default spark (20 degrees) and burn (50 degrees) until the ECU sets them again a
cycle on. The in-place path keeps them (`valves()`, whose comment names this very dip: card N1, found on VER's drags).

### (b) Each store undone (S1's undoings: G the cylinders' gas kept whole when the count, the swept volume and the cycle are the same; R the runners filled at the plenum's pressure; S the spark and the burn kept, `valves()` in place of `valvesMade()` when running; A `n1-dyno-absorber`)

| The cycle after (N m) | now | G | R | G R | G R S | G R S A | control |
|---|---|---|---|---|---|---|---|
| `first`, idle | 69.3 | 57.1 | 46.3 | 35.0 | 35.0 | 35.0 | 28.4 before |
| roadster, idle | 67.3 | 61.0 | 33.7 | 27.3 | 27.1 | 27.1 | 26.5 before |
| `first`, dyno 3000 | 292 | 357 | 343 | 410 | 409 | 412 | 372 to 394 |
| roadster, dyno 3000 | 153 | 148 | 153 | 148 | **200.5** | **202.2** | 203 to 204 |

S alone changes nothing (the cylinders are made afresh anyway); with G it ends the roadster's lost block. My predictions:
G alone would end most of the lost block on the dyno (wrong: 148, it was the spark); S alone the same (wrong: no change).
Keeping the exhaust's waves too changes no face (measured; S1's judgement that the exhaust made at rest is the rest of
the loud firing does not hold here).

### The three faces with the cure (G R S), measured

| | now | with G R S | control (no write) |
|---|---|---|---|
| **the loud firing**: the output's peak over the 0.4 s after over the 0.4 s before, idle; a layout / `valve.model` | | | |
| `first` | 1.46 / 1.52 | 0.98 / 0.89 | 0.89 to 1.20 |
| roadster | 2.90 / 3.74 | 0.99 / 1.00 | 0.94 to 0.97 |
| big block | 2.53 / 3.82 | **1.47 / 1.81** | 0.98 to 1.00 |
| V10 | 4.13 / 5.73 | **2.31 / 1.85** | 0.99 to 1.03 |
| **the speed on the dyno**: the 0.1 s window, ten starts; with A on top | | (G R S A) | |
| roadster 3000, a layout / `valve.model` | 0.972-1.064 / 0.971-1.065 | 0.987-1.014 / 0.983-1.016 | |
| `first` 3000 | 0.950-1.127 / 0.949-1.120 | 0.952-1.056 / 0.952-1.050 | |
| roadster 5000: the window; the remake's block; the next | 0.985-1.034; 0.985-1.006; 1.013-1.023 | 0.994-1.007; 0.995-1.003; 0.995-1.005 | |
| **the torque**: the cycle after on the dyno | 153 / 292 | 202 / 412 | 203 / 372-394 |

Without A the rise stays (G R S: `first` 1.000 to 1.133): the absorber's restart is its own. With the cure under it,
`n1-dyno-absorber` holds its case (0.90 to 1.10) with 0.044 of room at the worst (`first`, 0.952), and `n1-remake-speed`'s
5000 rpm checks with 0.025 and more. My prediction for G R S A (0.95 to 1.05) was wrong on `first` by 0.006.

**Not found: the big block's and the V10's loud firing is halved, not ended** (1.47 to 2.31 against a control of 0.98 to
1.03), with their torque back within some 15 % of the cycle before and their speed held. Ruled out by measurement,
each kept on top of G R S A: the exhaust's waves (1.45 to 2.28), the listener's paths (1.47 to 2.31), the block's walls
(`wall.setup`; 1.42 to 2.33), S1's `s1-listen` patch (the cure on the sim without S1's three: 1.47 to 2.28). Not yet
tried: the runners' end filters and the ITBs (S1's fill leaves them), the engine bay's sounds, and whether these two
builds' cylinders are kept whole (their gas was: 1061 K just after).

### (c) What a remake may carry across, and what must start anew (the proposal, for the lead and the integrator)

- **A cylinder of the same engine** (the same count and cycle): its shape made again (`Cylinder::setup`: the swept and
  clearance volumes, the rod, the rotary), its gas and all its state kept (no `reset`): p, m, t, the residual and the
  burned gas, the runner's and the header's stores, the burn under way, its spark and burn, its valves' solve, its
  bias. Where the edit moved its volume at that angle (a new swept volume or compression), it keeps its pressure,
  temperature and burned share, and its masses scale to the new volume. S1's undoing copied the whole cylinder back, the
  old rod and compression too: right for a model's switch, wrong for a new compression; the proposal takes the new shape.
- **A cylinder of another engine** (another count or cycle): made new, as now, but at the old cylinders' mean
  temperature and burned share, its pressure from where it stands (its exhaust open: the outside's; else the plenum's).
  This is a choice (S1's (3)); none of it is measured here, as no case changes the count while running.
- **The spark and the burn** across the valves' making: `valves()` in place of `valvesMade()` while running, as the
  in-place path does.
- **The runners**: while running, filled at the plenum's pressure (S1's fill: the waves at half the gauge each way), whatever
  their shape; their ripple of a kPa or two is not kept. The end filters and the ITBs are to be filled likewise (not in
  S1's; not measured).
- **The exhaust**: as now (measured: keeping it changes no face).
- **The absorber**: `n1-dyno-absorber`, over this.
- **What must start anew**: anything whose count changes (cylinders, ports), and everything at a fresh start
  (`ecu.state == 0`), exactly as now.

### The order proposed

1. `n1-remake-carry` (`sim/engine.fm`, `sim/core/cylinder.fm` for the shape-kept step, `sim/intake/` for the fill): for a
   window after the fourth. Its cases, bounds to be stated before the runs: the loud firing on the four builds; the
   cycle's torque after a remake on the dyno; `n1-remake-speed`'s cases unchanged. Its census: my prediction 0 of 306
   (no census build is remade while it runs), to be measured; the window's listening check.
2. `n1-dyno-absorber` over it, its case at 0.90 to 1.10.
3. The big block's and the V10's residue: found first, or named as open in the window.

## (24) The carry over ten starts: (23) corrected (23 Dec, afternoon; a page, the code a local draft)

> **VOID (23 Dec, 16:2x): the figures of (23) and (24) below.** Their probes ran today's simulator against OLDER BUILDS:
> the probe binary's tree (builds `53b1c02e`) is not the tip's (builds `1c0dab3f`), and `TEE_CORE_SIM` swaps the
> simulator in, not `content/builds`. Every spread of the carry and its controls there is of a pairing that ships nowhere.
> They are re-measured on the carry tree's own binary (simulator `f3fde9d4` the head, `1444e941` the carry; builds
> `1c0dab3f`); the new figures replace them when filed. From now each probe's figures are quoted with the simulator's and
> the builds' hashes (the lead's rule of 16:23).


**(23)'s cure figures were one start each. Over ten starts (1.5 to 2.4 s) they did not hold**, and the faces left were
the edits I had used, not lost stores. So the carry is measured here under a **pure remake**: `car.model` switched, which
remakes the engine through `configure` and changes nothing on the bench or the dyno. The no-write control is the same
hold with nothing written. All on `f3fde9d4` (S1's three under it), ten starts each, one binary.

### What the carry now carries (the draft, `sim/engine.fm` and `sim/intake/intake.fm`)

- **The cylinders of the same engine**: the same count, cycle, kind, fuel, and each one's firing angle (D's point (1):
  a kept cylinder keeps its place in its cycle, so a moved firing angle makes it another engine's). Their shape is made
  again; their gas and all they hold are kept. Where the volume at that angle moved: the pressure, temperature and burned
  share kept, the charge and its burn's books (`qTot`, `burnCharged`, `burnReleased`, `burnOut`) by the new volume; the
  runner's and the header's stores as they are (D's (4)). The valves' solve's memo and warm start dropped (D's (3)). The
  bias kept. The old engine is noted before `lay.load` (D's (2)).
- **Their spark and burn** across the valves' making (the third store, (23)).
- **The runners** filled at the plenum's pressure (S1's fill); the end filters and the ITBs need nothing (fed the wave less
  half that, their emptied state is the steady one); the ends' smoothed pressure at the plenum's.
- **The exhaust, kept** while running with the same cylinders, ports and exhaust model (a fourth store: cleared, the turbo
  `first`'s boost fell from 1.26 to 1.04 bar in two cycles and its torque swung 7 % over and 15 % under; kept, 1.20 bar
  and 381 to 393 N m against 372 to 394 before). (23) said keeping the exhaust changed no face: that was the naturally
  aspirated builds' peaks only.
- **The walls' state** from each cylinder's intake closing kept when every cylinder is (D's (5): `wall.size` as the
  in-place path does).
- **Another engine's cylinders**: made new and cold, as today. Made at the old ones' mean temperature and burned share
  they were no better (the lead's condition (2), measured: pin and count writes on the four builds; the first firing
  louder on half, the idle's lowest speed lower on every change of count: the big block 0.946 to 0.891): not taken.
- **`recover()`**: restores the engine as first made (`ecu.state` 0) before its `configure`, so nothing is carried there
  and a fault's gas cannot be (the lead's condition (3)).

### The faces under a pure remake, ten starts

| | today | the carry | the control |
|---|---|---|---|
| **lost block** (the cycle after over the cycle before, dyno 3000): roadster | 0.754 to 0.955 | 0.982 to 1.020 | 0.984 to 1.029 |
| `first` | 0.454 to 0.818 | 0.967 to 1.036 | 0.986 to 1.059 |
| **loud firing** (peak over the 0.4 s after over the 0.4 s before, idle): roadster | 3.13 to 3.56 | 0.975 to 1.048 | 0.953 to 1.034 |
| big block | 2.41 to 3.82 | 0.995 to 1.019 | 0.984 to 1.014 |
| V10 | 3.28 to 4.55 | 0.970 to 1.132 | 0.960 to 1.032 |
| `first` | 0.98 to 1.83 | 0.770 to 1.176 | 0.743 to 1.196 |

Open, by start: the V10 at 1.9 s reads 1.132 and at 1.6 s 1.036, the other eight within its control; `first`'s lost
block reads 0.967 at its lowest, 0.019 under its control's lowest. **The V10 over thirty starts** (1.50 to 2.95 s): the
carry 0.914 to 1.132 (mean 1.006, sd 0.046), 4 of 30 over 1.05 and 2 over 1.10; the control 0.959 to 1.032 (mean 0.989,
sd 0.028), none over 1.05. So a rare residue, real. A trace stepped in calls of 16 at the start of 1.9 s does not
reproduce it (each cylinder's peak within 5 % of before, the output's per-cycle peak 0.042 to 0.046 against 0.047
before): the stepping moves the remake's moment. Not found. `first`'s peak cannot be bounded: its
control alone spreads 0.74 to 1.20.

### What (23) got wrong, and the residue list withdrawn

- The big block's and the V10's "residue" (1.5 to 2.3) was the edits' own: under a pure remake it is gone (above). The four
  stores ruled out there (the exhaust's waves, the listener's paths, the block's walls, S1's listen patch) were ruled out
  against the wrong write; three of them turned out to matter or be needed after all for other builds (the exhaust for a
  turbo, the walls by D's reading). Do not take that list as "tried and harmless".
- (23)'s faces table and its G R S A figures are single starts: superseded by this section.

### Two open faults: the edits' own (the lead's ruling of 15:30)

After the carry these are the whole of what a person hears at a remake.

1. **A valve model's switch moves the cam's events in mid-cycle.** At the switch every cylinder takes the new model's events
   at once: a cylinder past the new intake closing and short of the old one misfires (the roadster on the dyno at start
   2.1: cylinder 2 at 598 degrees, the closing 610 to 595; its cycle's torque -1.5 N m against some 50; the cycle's whole
   loss, 145 against 203). Measured with the carry, ten starts: the roadster's lost block 0.738 to 1.019, its loud firing
   1.01 to 1.87; the big block 1.51 to 1.95, the V10 1.46 to 2.49. A person meets it by switching the valvetrain's model
   (the valve section's model row), and a drag that crosses it writes it once. Proposal, NOT MEASURED: a moved cam takes
   effect for each cylinder at its own next intake opening, so no cylinder is caught between an old closing and a new
   one. The lead asks this measured first, as the commoner edit.
   **The cause, found:** a cylinder's events are crossings (`Cylinder::stepAreas`, `passed(before, a, ivc)`), and its
   burn's heat is charged at its intake's closing. A closing moved from 610 to 595 degrees while the cylinder stood at 598
   is never crossed: that cycle has no heat (`qTot` 0 at the spark) and misfires, with its charge in it (588 mg, the most
   of the four).
   **The proposal, MEASURED, and it is worse** (a scratch sim: a kept cylinder's new events held until it stands shut
   under both its old and its new events, after the later intake closing and before the earlier exhaust opening; ten
   starts, `valve.model` switched): the roadster's lost block 0.737 to 1.022 becomes 0.929 to 0.986 (the misfire gone),
   but `first`'s 0.997 to 1.076 becomes 0.848 to 0.970, and the loud firing grows: the roadster 1.08 to 1.85 to 2.13 to
   2.50, the big block 1.58 to 2.03 to 2.55 to 3.79, the V10 1.45 to 2.24 to 3.72 to 4.41. My reading, not measured: the
   valvetrain's model switches its lift law for every cylinder at once (`vt.model`), so old events held against the new
   lift law make an engine that is neither. So the cam cannot move by its events alone; it would need the lift law
   per cylinder too, which the valvetrain does not have. Not proposed further.
   **Its own settled level (a control):** 3 s after the switch, the 0.4 s peak over the one before: the roadster 0.99 to
   1.11, the big block 0.76 to 0.79, the V10 0.81 to 0.86. So the new model is no louder settled: the switch's 1.5 to 2.2
   on the big block and the V10 is a transient, a fault, and open.
   **What would end the misfire alone** (not measured): at the remake, a kept cylinder whose intake closing moved back past
   where it stands is given the closing it would have crossed (its charge's heat taken then), as `stepAreas` does at a
   crossing.
2. **A layout write that moves a cylinder's firing angle** (a crank pin's, a firing order's) makes that cylinder new and
   cold, as today: the roadster's lost block with the pin written 0.67 to 1.04, the V10's loud firing 2.64 to 2.97. A person
   meets it by writing a crank pin or the firing in the layout's rows; a drag writes many in a second. Proposal, not
   measured: the gas carried by the cylinder's place even when its firing angle moved, or the new angle taken at that
   cylinder's next cycle.

### Next

The V10's start at 1.9 and `first`'s 0.967 traced; then the cam proposal measured; then the cases (the pure remake, bounds
from these ten starts with room; `first`'s peak not bounded, said so), the census, the nightly entries and the window's
listening check, and `n1-dyno-absorber` over it.

## (25) `n1-remake-carry.patch`: FILED (24 Dec; REFILED in (26)): a remake while the engine runs carries what the engine holds

sha256 `2056b02eb7e326cb7bfb3d37100d8b568350e2a672ae894d6f5d7adcbabf9fea`. One commit over 8dceadbc (`git am` checked on the tip 904ad939, the same sim tree): `sim/engine.fm`, `sim/intake/intake.fm` and
`tests/sim/core/GeometryInPlaceTest.cpp`. Its trees: sim `3d0715ee`, tests `93604be0`, builds `bc7f18e0` (the tip's).
Every figure below was played on that tree's own binary, so the sim and the builds are the ones quoted.
For D (`engine.fm`, `cylinder.fm`, `intake.fm`) to read, for VER-S to measure by its corner, and for the simulator window
after "the tables' faults" (the lead's ruling, 04:42). **CORRECTED (24 Dec, from VER-S's measure): its window needs P's bake.** The shipped tables' keys hold the simulator's source text, so any change under `sim/` stales them, whether or not a hash moves. With the tip's sim `host.sim.bakes` passes; with this one it fails five cases at `EngineTest.cpp:1422` (`knockLimitCurrent` on `v12-65`). The census of 0 of 306 says the engine's 3 s do not move; it does not speak for the bake's tables, measured at full load over many seconds. The bake is expected to change keys only, and the bake shows it.

### What it carries (a remake while running, of the same engine: same count, cycle, kind, fuel, firing angles)

1. **The cylinders.** Their gas, their burn under way, and their spark and burn, kept across `valvesMade()`. Their
   shape is made again, and where that moved a volume at its angle, the charge's books are scaled by it. The valve
   solve's memo and warm start are dropped. The noise bias is kept but still drawn.
2. **The runners**, filled at the plenum's pressure (`Intake::filled`), not the outside's.
3. **The exhaust**, kept when the same ducts exist (same ports, topology, model and builder signature).
4. **The walls' state**, by `wall.size` instead of `wall.setup`, **only under the same walls' decision**
   (`woschniWalls()` noted before `applyModels`). This condition is new since (24); see below.
5. **The fade's return**: a remake that kept every cylinder comes back over `kKeptReturn` = 0.16 s, not 80 ms. This is
   also new since (24).

Another engine's cylinders are made new and cold, as before. `recover()` carries nothing (`ecu.state` 0). The notes
of the engine remade are forgotten at configure's end (`remakeForgotten`), so an engine made over another holds what one
made afresh holds.

### The nightly's two reds on the first form, and their mends (the lead's ruling (i), 03:48)

On the first form (2ceb270b), the V8's flips of `boost.model` and `exhaust.model` passed on the head and failed under
the carry. They failed only at the first flip, 5.023 s, in 2 of 5 copies (2.72 to 3.05, against 2.33).
- **The cause:** the fade. A remake goes down over 6 ms, configures, and comes back over 80 ms, which is sized for an
  engine filling its pipes from nothing. Under the carry, the engine fires at full strength through that ramp, and the
  judge sees a step 17 ms in. A faster return is worse (12 ms: 3.6 to 8.1; 30 ms: 2.6 to 6.1). No fade at all clicks at
  every flip (3.1 to 6.9): a model's switch is a change of sound.
- **The value, swept** (five copies each, every window, switches 4 and 5):
  - 0.10 s is still over at the first flip (2.35 and 2.53).
  - From 0.12 s nothing is over.
  - `kKeptReturn` = 0.16 s is 0.12 s plus a third. At 0.16 s the worst windows are 2.13 and 2.42.
- **Switch 1's "rest", 6.229 s, at 3.10 against 3.00**, was the same at every return, so the return was not its cause.
  The fifth store was: the wall-heat flip switches the walls' own model, and the carry kept a state the new walls never
  made. Under the head, its five copies read 1.85 to 2.40. With the walls kept only under the same decision, all 25 of
  switch 1's windows are under: the rest at 1.80 to 2.50, and the flip at 6.502 falls to 1.60, under X-053's border.

### Measured on the final form (tree above, one binary)

- **Flips, five copies, every window:**
  - switch 1 (wallHeat): 0 over in 50; flip worst 2.26, rest worst 2.50;
  - switch 4 (boost.model): 0 over in 50; flip worst 2.13;
  - switch 5 (exhaust.model): 0 over in 50; flip worst 2.42.
- **IE-1's long drags** (`build.listen.held` with `ie1-long-drags` 33fb552f applied; 45 px at three moments, 25 and
  10 px): identical to the bit on the tip and on the carry, in every tick, thump, peak and rpm. A bore drag goes through
  geometry in place, not a remake, so the return does not reach it.
- **Geometry in place:** 27 of 27 cases.
- **Census against the tip's sim (108c8099):** 0 of 306 move.
- **Default tier:** 1048 of 1049. The one red is `host.sim.bakes`, and it is **this patch's**: the shipped tables' keys stale under any `sim/` change (corrected above). It is not the base's.
- **Nightly:** 249 of 251. The two reds are the fuzz entries 100-149 and 200-249, whose rows are S1's guard's six seeds (corners 133, 202, 247 and 248, random 227 and 248, each FLAG_FAULT). They are not this patch's: they fail the same way on the head, and S1's `s1-guard-bounds` 04e6dd49 lands first. X-051 passes. Switches 11 to 14 are skipped, by design.

### The carry's figures (from (24), re-measured there on the tip's builds; the cases hold them)

Pure remake (`car.model` switched), ten starts, carry against control:
- the roadster's lost block 0.976 to 1.036 (control 0.986 to 1.028);
- `first`'s 0.991 to 1.130 (control 0.986 to 1.113);
- under the head, they were 0.755 to 0.933 and 0.543 to 0.983;
- the idle's loud firing: the roadster 0.984 to 1.039, the big block 0.995 to 1.019.
The cases are "a remake on the dyno keeps the engine's torque" and "a remake at idle does not fire loud". They pass on
the carry and fail on the head.

**Open, named in the cases' head:**
- the V10 is over 1.05 in 7 of 30 starts (control none);
- `first`'s idle peak is unbounded (its control reads 0.746 to 1.410);
- two edit faults: a valve model's switch (a closing moved back past the crank is never crossed: S1's
  `s1-cam-events`) and a moved firing angle.

## (26) `n1-remake-carry.patch` REFILED (24 Dec): the joint case, the carry's decisions held, its price bounded

sha256 `5b120ecb987c14dbaf425c9487009bbfc3264cac5bc13dc1161492f6420844d5`. The simulator is unchanged from (25). Only `tests/sim/core/GeometryInPlaceTest.cpp` grows, by three
cases. The commit now sits where it lands: over the tip 6003a490 (`git am -3` checked again on a85295e4: the same sim tree), then `s1-guard-bounds` 04e6dd49, then `s1-cam-events`
b80186d3. S1's word: it applies over its three in their landing order, the refile of `s1-cam-maps-smoothed` included,
and touches none of their lines.

On that stack: sim `450981ca`, tests `456b4bc5`, builds `bc7f18e0`. Every figure below was played on that tree's own
binary, unless it names a break's sim (one line undone, swapped in by `TEE_CORE_SIM`).

### The tree under it

- **[guard] and the fuzz, with `s1-guard-bounds` under the carry** (the lead's rule): `[guard]` 11 of 11. All eight
  fuzz entries pass, including the two that were red only for the missing mend.
- **Census, the carry against the same stack without it:** 0 of 306 move.
- **Geometry in place:** 30 of 30, the three new cases included.

### The joint closing case, with `s1-cam-events` (the second to land carries it)

`first.json` on the dyno at 1500 rpm and a 0.4 pedal. The reference's valves at cam 0.8 close the intake at 609.6°;
the switch is to the Lab's free intake closing at 595° (`valve.model` 0 to 1). The remake comes 58.4° after the write
(the fade's quiet), and is aimed from that.

- **The closing moved back past the cylinder.** The remake lands at 600.6° and 603.7°, so cylinder 0 stands between
  the two closings. Its work over the cycle after is 472 and 461 J with the events. Without them it is −12 J: never
  crossing the new closing, it misfires. Landing before both closings (555°) or after both (641°): 466 and 460 J.
  The case is held to 0.75 to 1.25 of the "before both" figure.
- **The closing moved on past the cylinder** (the Lab's 535° to the reference's 609.6°, cylinder 0 at 598°): 733 J
  with the events, 719 J without, against 673 to 742 J wherever the remake lands. A second crossing sets the charge
  again rather than adding to it, so work cannot tell "twice" from "once". The count is S1's events cases'. Here the
  case holds the work to 0.75 to 1.25 of "after both".
- **Red without the events** (the carry plus the guard alone): −11.8 J, against 0.75 of 466.4.

### D's LOW: a cam switched while the cylinders keep a burn under way

`sameCylinder` does not compare the cam's events, so a `valve.model` switch keeps a cylinder whose events move under
its burn. The in-place cam dial (`valve.cam`, through `valves()`) has always done the same. Measured on the v8 idling,
ten starts each: the largest step after over the step before, and the loudest sample.

| | step | peak |
|---|---|---|
| cam dial 0.9999 to 0.5, in place, carry | 0.75 to 1.09 | 0.96 to 1.00 |
| `valve.model` 0 to 1 (a remake), tip | 1.42 to 2.64 | 0.99 to 1.02 |
| `valve.model` 0 to 1 (a remake), carry | 0.91 to 1.16 | 0.95 to 1.00 |

So the carried switch is heard as the in-place cam is. One more term in `sameCylinder` would make those cylinders cold
and bring back the tip's 1.42 to 2.64. **No term is added.** It stays named as open: events moving under a burn are
`s1-cam-events`' to handle, and they do.

### What a remake carries, held where the carry decides it (VER-S's 14 breaks)

VER-S's cases caught 3 of its 14 breaks: the cylinders made new, the runners not filled, the exhaust cleared.

**A new case**, "a remake carries its cylinders' spark and walls and carries nothing to another engine". The v8 idles;
each write remakes, and the case reads the state right after the configure:
- After a pure remake: 0 of 8 cylinders at the valvetrain's default spark and burn exactly, and the walls' state kept.
- After each switch of `engine.wallHeat` (on, off, on): the walls made fresh (330 K at the outside's pressure).
- After the flat-plane's firing angles (`engine.layout` 13), or petrol to diesel: nothing carried (`keptMade` 0).

Measured with each part undone:

| break | the carry | the break |
|---|---|---|
| c1, spark and burn not put back | 0 of 8 at the default | 8 of 8 |
| c4, walls kept under any decision | 330 K each time | 272, 454 and 273 K |
| c8, firing angles not compared | nothing kept | all kept |
| c9, fuel not compared | nothing kept | all kept |

Each break is **red** in the case. My comment's "148 against 203 N m" for c1 was one start at an unlucky phase. The
put-back matters only to a cylinder caught between Combustion's setting of its spark and the spark itself, so three
random starts miss it, as VER-S found. The case reads it directly.

**Not held, named:**
- **c6** (the books not scaled by a moved volume): no write I found remakes a kept cylinder into another volume at its
  angle. A listed engine's size goes in place; `engine.custom` switched on keeps the volume.
- **c5** (the return's length): held by the nightly's V8 flips, as VER-S says.
- **c7, c10 to c12** (forgetting the notes, the memo's resets, the topology's and the signature's tests): not held.
  **Corrected:** VER-S judged only which four deserved a case (c4, c6, c8, c9); it did not judge these, and the reason
  to leave them is mine. Each is a condition that no remake of a shipped build reaches with a different answer.
- **c13** (walls always afresh) **is held** by the new case: after a pure remake the walls are not at 330 K. My first
  line here counted it as not held, which was wrong (VER-S, 11:46).

### Refiled again (24 Dec, after VER-S's 11:46): the exhaust's store held

**c3, the exhaust cleared at every remake, was held by nothing on this stack.** (25)'s form caught it only through one
of `first`'s starts, and with `s1-cam-events` under it that start no longer goes over.
- **A new case:** "a remake keeps the exhaust, the manifold no further than 6 % from the engine left alone". It is a
  pure remake on the dyno at 3500 rpm with a 0.6 pedal: `intk.pPlenum` each 10 ms over the 0.3 s after, against the
  same engine left alone, with the remake at 2.5, 2.6, 2.7, 2.8 and 2.9 s.
- **Measured:** the carry 0.967 to 1.039 on `first` and 0.981 to 1.023 on the hot vee. With c3, 0.895 to 0.926 at its
  least, and up to 1.092.
- **The bound** was stated from those runs before the case's own: 0.94 to 1.06. VER-S's 0.96 to 1.04 is on its own
  20 ms rms, and on my reading of the pressure at an instant it left the carry no room (1.039).
- Green on the carry, red with c3.
- **The refile:** sha256 `790a7a485ee14dabfe88ce2293d0743ef8ea3e2523ddf280d64fd04f300b2dec`, commit c076a783. Its
  whole default tier on this commit was measured by VER-S (14:54, sim 450981ca, tests 3260e2f2): 1057 of 1058. The
  one red is `host.sim.bakes`, by its keys. The new case is green on the carry and red with c3 (0.895 to 1.092). Of the
  14 breaks, 8 are caught: c1, c2, c3, c4, c8, c9, c13, c14. VER-S: GO WITH P's re-bake, told to the lead.

### The price: a deeper quiet (VER-S's (1))

A remake that kept every cylinder fades down to nothing and comes back over `kKeptReturn`, so its quiet is deeper and
longer than a cold remake's. Measured on the dyno at 3500 rpm, a 0.5 pedal, a pure remake, ten starts each; the level
is the rms over 10 ms windows, against the mean over 0.5 s before.

| | least level | under a quarter | under a tenth |
|---|---|---|---|
| carry, `first` | 0.037 to 0.050 | 50 ms | 30 ms |
| carry, hot vee | 0.040 to 0.061 | 40 to 60 ms | 30 ms |
| tip, `first` | 0.086 to 0.246 | 10 ms | 10 ms |
| tip, hot vee | 0.110 to 0.193 | 10 ms | 0 ms |

VER-S's own measure, against the engine left alone in the same 20 ms window, reads 0.07 to 0.08 at 20 to 40 ms on
the carry. Its first window is the same on both sides, and the tip's 1.27 to 2.02 swing after it is the fault the
carry mends.

**What makes it:** the fade, 6 ms down to nothing, then the 0.16 s return. It is not waves arriving late.

**Made shallower and measured:** a kept remake fading only to a floor instead of to nothing.

| floor | least level | V8 flips (switches 4, 5) |
|---|---|---|
| 0.3 | 0.20 to 0.36 | 12 of 20 windows over, worst 4.62 |
| 0.5 | 0.43 to 0.78 | 17 and 18 of 20 over, worst 6.4 |

Either floor gives the corner back. The fade to nothing is what covers the switch's own change of sound (with no fade,
the flips clicked at 3.1 to 6.9). **In a person's words:** a switch of that kind (a model, a pipe, a size, on a running engine) now leaves a hole of about a thirtieth of a second, where before it gave a click and a wobble. Whether a person hears the hole is for IE-X's ear when the window is listened to.

**So it is the price, stated:** about 30 ms under a tenth of the level, where the tip
swings to twice it.

**The case** "the quiet of a remake that kept its engine is no deeper than its fade" (nightly; 20 runs, 3 min):
the least level at 0.025 or more, and no more than 50 ms under a tenth. Bounds were stated before its run, from the
ten starts.

## (6) Order

The integrator reads this page at its step. After the lead's word on it, the patch goes on G's item-17 stack on
8ea7ca74, with nothing pushed. It is shown by the null over 306, V's drags against the table above, and the equality
case. Nothing is fitted: the rate is the dials' own and the rest is the size dial's.
