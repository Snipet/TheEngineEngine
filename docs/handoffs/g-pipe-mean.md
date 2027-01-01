# A pipe that stands at another mean pressure than the outside's takes its own (G, for the turbo window)

**The card (the lead, 11:08),** from N3 (`n3-turbine-loss.md` section 7). Every pipe's impedance and density are reckoned at the outside pressure (`duct.fm`, `Duct::set`: `z = 1.4 outside() / (c a)`, `rho = 1.35 outside() / c^2`). Before a turbine the gas stands at 228 to 283 kPa, so the wave a mass pulse makes is born too weak. Ruled: a file of mine for the turbo window. The order: the gate's shard 1 first when B's tree comes, then this, then the hiss.

> **PROVISIONAL (12:20Z, the lead's condition (4) for `g-steepening-high`):** the turbine's loss in sections 3, 6 and 7 (12.9 and 7.7 on 1d41b0ad's turbine; 9.0 and 7.0 on N4's stack) and the torque (320 N m) were measured on a wave whose shock floor in `Duct::write` binds 10 to 19 % of the primaries' samples (3 to 5 % on 1d41b0ad). The steepening's x is never at its clamps there (at most 0.01 %). Until `g-steepening-high`'s case (1) shows that the floor keeps what the wave carries, these figures are provisional. The count is in `g-steepening-high.md` section 0.

## 0. What the code does, and what a whole mend needs (11:14Z; READ, nothing run)

**N3 is right.**
- The valve solve (`duct.fm`, `Valve::flowPasses` / `flowConv`) hands the pipe q, the gas's volume at the pipe's own pressure (`q pp = kd A pc sqrt(R Tc) psi`).
- The wave it makes is `z g q`, with z = gamma p_out / (c A).
- The true wave is rho_m c q / A = (p_m / p_out) times that. At a mean of 250 kPa the model's wave is 0.4 of its due, -8 dB; at 1 bar it is right.

**Why the comment says "the outside's":** item 15 stage 2, mine. The outside's pressure became a dial (altitude), and every pipe was set at it because an unblown exhaust's mean stands near it. `Valve::gkOf`, the finite-wave gain, was then written `0.59 z / (1.4 outside())`, right only while z is at the outside's.

**The plumbing a whole mend must follow (READ):**
1. **The builder's pipes:** `Duct::set` takes a mean the builder gives each pipe (0: the outside's, as today).
   - Before a turbine: the housing's smoothed mean (`slots.fm` already keeps `pTurb`, the collectors' mean over the outside).
   - After it: its section's mean (`pConv`, `pMuf`).
   - Model 0's pipes are not touched: they are the reference's (`ref.null`).
2. **The valve's side:** `exhaust.fm` gives the cylinders the builder's port as `prim[i].z = b.net.portZ(i)`, which `sim/engine.fm` hands to the cylinder's `vE.flow(..., z, ...)` (`sim/core/cylinder.fm`).
   - So the port's new z reaches the valve solve by itself: its back pressure, `pp = pq + z g q`, comes right.
   - **But `gkOf(z)` then grows by p_m / p_out as well,** which is wrong: the finite-wave gain wants z over gamma p_m.
   - `Valve` is in my `duct.fm`, but it is the cylinder's member, and only the engine hands it its outside (`vE.pAmb`, item 15).
   - **So a whole mend needs one lent line in `sim/engine.fm`:** each cylinder's `vE` given its port pipe's mean (a new `Valve` field, 0: the outside's) where `pAmb` is handed. Without it the valve's gain is wrong by the same factor the wave is mended by.
3. **What else reads the pipe's rho** (each to be measured, not assumed):
   - the walls' loss shelves (`Duct::wall`, keyed on `outside()`: keyed on the pipe's own quantised mean, so a moving mean does not redesign them each sample);
   - the joints' loss coefficients (`lossKap`);
   - the flow noise (rho u^2: before the turbine it under-reads today by the same factor, so the hiss card's figures move).
4. **The switch:** by the build having a turbo or a blower (the housing junctions), not by the mean itself. So an unblown engine is the same to the bit, by construction and then by the census.
5. **The intake under boost:** its runners are `Duct`s in N1's `intake.fm`. A figure from me (what it is wrong by), no change.

**Asked of the lead before I write it:** the one lent line in `sim/engine.fm` (2 above), or a ruling that the valve's gain stays as it is for now, said as a known error.

## 1. The builder's half, in scratch on 1d41b0ad (11:16Z; MEASURED, Linux; not filed)

**The change:**
- `Duct` gains `pMean` (Pa absolute; 0, the outside's), and `set()` takes z and rho at it.
- In `XBuild::shape()` (every 16 samples), where a housing stands in the exhaust:
  - the primaries, the steps, the collectors and the log chambers take outside + `pTurb` (the collectors' mean, already smoothed over 0.2 s);
  - each turbo side's main pipe to its resonator's link takes outside + `pConv[s]`;
  - the muffler's pipes, the bypass and the inlet tube take outside + `pMuf[s]`;
  - the tail and the tips stay at the outside's.
- An engine with no housing sets 0 everywhere.
- **The valve's gain (`gkOf`) is not mended in this half.**

**first.json floored on the dyno, warm, 8 s; the output's left ear by octave (dB), the probe of `g-turbo-hiss.md`:**

| | 125 Hz | 250 | 500 | 1 k | 2 k | 4 k | torque |
|---|---|---|---|---|---|---|---|
| 3000 turbo, 1d41b0ad | -30.02 | -40.11 | -42.87 | -41.09 | -39.61 | -43.21 | 353 N m |
| 3000 turbo, the builder's half | **-26.56** | **-31.83** | -43.79 | -39.56 | -41.08 | -45.45 | 351 N m |
| 6000 turbo, 1d41b0ad | -57.05 | -37.83 | -38.96 | -35.63 | -31.61 | -32.55 | 287 N m |
| 6000 turbo, the builder's half | -54.88 | **-29.15** | **-29.50** | -32.69 | -30.66 | -32.61 | 291 N m |
| unblown, 3000 and 6000 | the same to the digit in every octave and the torque |

- **The firing band comes back:** +3.5 dB at 125 Hz at 3000 (100 Hz is the firing tone); +8 to +9 dB in the 250 and 500 Hz octaves.
- **The highs move little:** 2 kHz -1.5 dB at 3000, +1 at 6000. Before the turbine the flow noise now reads at the gas's density, and the housing takes most of what is made there.
- **The torque moves under 1.5 %.** N3's trial gave 335 to 323 on the stack; this is the builder's half alone, on 1d41b0ad.
- **The switch holds:** an unblown engine is the same to the digit here. The census is owed.

*Not yet:* the valve's gain (the lent line asked); the census; the cases; the turbine's loss at the firing tone by N3's measure; the stack.

## 2. The whole mend, and its census (11:24Z; scratch on 1d41b0ad, not filed)

**The lead's rulings (11:13, 11:15, 11:22):**
- the seven points as put in section 0;
- the one lent line in `sim/engine.fm` given;
- the intake's valves (`vI`) not touched: the intake's half is N1's, later;
- the level's fixed gain is not touched to hide what moves.

**The change, all of it:**
1. `Duct::pMean` and `Duct::set` (section 1).
2. `XBuild::shape` gives each pipe its mean where a housing stands (section 1).
3. `Valve::pMean`, and `Valve::gkOf` takes the finite-wave gain at it: `0.59 z / (1.4 pm)`, pm = `pMean` or the outside's. So the gain and the port's z are at one mean and cannot be changed apart.
4. `Exhaust::portMean[]`, the builder's port pipes' means each sample (`XNet::portMean`), and 0 under model 0.
5. **The one lent line, `sim/engine.fm`,** in the engine's sample, just before the cylinders' valves are solved (before the `if (np < lay.n)` pass of shared ports):
   `for (int c = 0; c < lay.n; ++c) cyl[c].vE.pMean = exh.portMean[lay.port[c]];   // (G's lent line: g-pipe-mean)`
   - Not beside where `pAmb` is handed (`airToParts`): that runs only when the outside's pressure is handed, and the port's mean moves every 16 samples as boost builds.
   - An unblown engine hands 0 there (the builder sets no mean without a housing; model 0 sets 0), so its valve is as it was.
   - **The intake's would want the same line for `vI` from its runners' mean** (`intk.run[pi]`), once N1's `intake.fm` takes a mean. Not in this file.

**first.json floored, the output's left ear (dB), the probe of `g-turbo-hiss.md`:**

| | 125 Hz | 250 | 500 | 1 k | 2 k | torque |
|---|---|---|---|---|---|---|
| 3000 turbo, 1d41b0ad | -30.02 | -40.11 | -42.87 | -41.09 | -39.61 | 353 N m |
| 3000 turbo, the whole mend | **-27.10** | **-33.73** | -43.86 | -39.42 | -40.50 | 354 N m |
| 6000 turbo, 1d41b0ad | -57.05 | -37.83 | -38.96 | -35.63 | -31.61 | 287 N m |
| 6000 turbo, the whole mend | -55.01 | **-29.10** | **-31.63** | -33.05 | -31.94 | 292 N m |
| unblown | the same to the digit | | | | | |

**The census** (`[.simhash]` with parts, 305 builds, against 1d41b0ad, the same content): **50 of 305 move, every one with a turbine on the builder's exhaust.** None is unblown, none supercharged (`boost/roots-v8` and the supercharged V8 do not move), none of exhaust model 0. The 50:

archetypes/boxer-four-turbo-unequal archetypes/diesel-20-common-rail archetypes/flat-plane-v8-39-twin-turbo archetypes/inline-five-turbo-rally archetypes/kei-660-triple-turbo archetypes/pickup-diesel-67-inline-six archetypes/rotary-twin-13 archetypes/straight-six-twin-turbo-30 archetypes/three-cylinder-10-turbo archetypes/tractor-15-inline-six archetypes/turbo-four-20-gdi archetypes/twin-turbo-hot-vee-v8-40 archetypes/v6-35-twin-turbo-pickup boost/turbo-four boost/twin-turbo-v8 combo/findings/x004-six-launch combo/findings/x021-diesel-boost-vehicle combo/findings/x024-tiny-engine-huge-inducer combo/findings/x036-random103 combo/pack/large-diesel-all combo/pack/turbo-six-all combo/pack/turbo-six-boost combo/pack/turbo-v8-dual-all first parts/engines/boxer-four-turbo-unequal parts/engines/diesel-20-common-rail parts/engines/flat-plane-v8-39-twin-turbo parts/engines/inline-five-turbo-rally parts/engines/kei-660-triple-turbo parts/engines/pickup-diesel-67-inline-six parts/engines/rotary-twin-13 parts/engines/straight-six-twin-turbo-30 parts/engines/three-cylinder-10-turbo parts/engines/tractor-15-inline-six parts/engines/turbo-four-20-gdi parts/engines/twin-turbo-hot-vee-v8-40 parts/engines/v6-35-twin-turbo-pickup parts/turbos/boxer-four-turbo-unequal parts/turbos/diesel-20-common-rail parts/turbos/flat-plane-v8-39-twin-turbo parts/turbos/inline-five-turbo-rally parts/turbos/kei-660-triple-turbo parts/turbos/pickup-diesel-67-inline-six parts/turbos/rotary-twin-13 parts/turbos/straight-six-twin-turbo-30 parts/turbos/three-cylinder-10-turbo parts/turbos/tractor-15-inline-six parts/turbos/turbo-four-20-gdi parts/turbos/twin-turbo-hot-vee-v8-40 parts/turbos/v6-35-twin-turbo-pickup 

**From N3 (the lead's 11:22):**
- In the driver's seat this half raises the exhaust itself 4 to 9 dB(A) on a boosted build, so every one of the 50 moves its level by about that.
- "An unblown engine the same to the bit" is a choice, not physics: the unblown first.json stands at 116 to 136 kPa in its manifold, and the fault moves its tone at the tail by up to 2.6 dB. Kept so for this window; figure (4) below says what it costs.

*Still owed:* the cases (a known pulse at 100 and 250 kPa against c m / A; the valve's gain and z together; the drift with waves in flight; the turbine's loss at the tone inside 6 to 13 dB on the four); the housing's two sides read (e); the stack; each moved build's measured reason and the pinned figures that move; figure (4); the tier.

## 3. The turbine's loss at the firing tone (11:26Z; MEASURED, scratch, no prediction written before it: said)

A per-sample probe of my own (`[.gloss]`, scratch; N3's is not filed). `first.json` warm, floored on the dyno, 8 s, then 1 s stepped one sample at a time. The collector's wave arriving at the housing (`exh.b.net.d[32].far`) is set against the wave leaving into the downpipe (`nearIn[48]`), each as p / sqrt(z) with its own pipe's z, and the energy within 8 Hz of the firing tone compared.

| | 3000 rpm (100 Hz) | 6000 rpm (200 Hz) | the sources |
|---|---|---|---|
| 1d41b0ad | 16.90 dB | 13.57 dB | 6 to 13 |
| N3's measure on 1d41b0ad | 16.5 | 13.6 | |
| **the whole mend** | **12.93** | **7.67** | **inside** |
| N3's trial of the pressure | 13.0 | 8.3 | |

- The pipe before the turbine has z 2.45e5 at 3000 and 2.86e5 at 6000 on the mend, for 1.05e5 and 1.0e5 today: its gas at 236 and 290 kPa absolute (`pTurb` 136 and 189 kPa over).
- The downpipe's z rises 18 % and 38 %: its side's mean.
- **This becomes the case** "the turbine's loss at the firing tone inside 6 to 13 dB on the four", red with the line put back (1d41b0ad's 16.9).

## 4. The first two cases (11:28Z; scratch, `tests/sim/exhaust/PipeMeanTest.cpp`, `[exhaust][pipe-mean]`)

The harness gains `XTest::pulseWave` (the probe pipe at a mean, sized, at rest; the lone valve solved into it once from a blowdown at 6 bar and 1300 K through 10 mm^2, the pipe's gas at 900 K) and two readers.

1. **"a pipe at 250 kPa makes the wave a mass pulse makes, c m over A, as a pipe at the outside's does".** The wave against c m / A times the valve's own finite-wave gain, m the volume let through at the pipe's own density.
   - On the mend: equal to 1 part in 10^4 at the outside's (3987.1 Pa) and at 250 kPa (4039.8 Pa). rho is the pipe's own: 0.3783 and 0.9333 kg/m^3.
   - **Red with the line put back** (z and rho at the outside's): at 250 kPa the wave is 1646.3 Pa for its due 4062.0, i.e. 0.405 of it = 101325 / 250000.
2. **"the valve's finite-wave gain is taken at the pipe's mean as its impedance is".** The gain against 1 + (gamma + 1) / (4 gamma) z q / p_m.
   - On the mend: 1.01632 at the outside's, 1.00676 at 250 kPa, each as wanted.
   - The same case also runs the gain taken at the outside's with the pipe at 250 kPa (the two changed apart): 1.01669, its excess 2.47 times. The case holds that it sees the difference.
   - **Red with `gkOf` put back at the outside's.**

Both are green on the mend: 38 of 38 assertions.

*Still owed:* the drift case (z moved with waves in flight: nothing stored left over, no click); the engine case (the turbine's loss at the tone inside 6 to 13 dB on the four); the housing's two sides; the stack; figure (4); each moved build's reason; the tier.

## 5. The drift, the housing's two sides, and figure (4) (11:31Z; MEASURED, scratch; no prediction was written before these: my slip, said)

**(c) The drift: the mean moving as boost builds.** `first.json` warm, idling, then floored on the dyno at 3000 for 3 s (`pTurb` from -0.4 to 137 kPa over the rise). The output's sharpest corner, one sample each side:

| | the rise | the idle before it | its thump (48) | the rise's peak |
|---|---|---|---|---|
| 1d41b0ad | 0.0158 | 0.00014 | 0.135 | 0.059 |
| the mend | **0.0126** | 0.00015 | **0.107** | 0.098 |

The moving mean adds no corner: the rise is sharper on 1d41b0ad than on the mend, and half as sharp on the mend relative to its louder peak. `zJ`'s 16-sample ramp serves an area's step. The mean comes in through `pTurb` (smoothed over 0.2 s) and `shape()` every 16 samples, so it moves too slowly to need it. *To make it a case:* the same rise, its corner held under the 1d41b0ad tree's; not yet written.

**(e) The housing's two sides agree, by READING.** The housing junction (`XNet::prepare` and `solveHouse`) works in Pa over the outside, as the pipes' waves do (`jPx`, `jP`, `pTurb`: "Pa over the air outside"). Each pipe's own `zJ` takes the mend's z there, and the machine reads the downpipe through `downWave` with the downpipe's own z, and hands back `setHouse` / `setDown` in Pa over the outside. Nothing there holds the outside's density.

**(4) What an unblown engine's exhaust would move by if its pipes took their own mean too (a figure, NO CHANGE).** A scratch trial never to be filed: model 0's headers (`prim`, `sec`) at outside + the ports' mean (`pPortMean`), handed to the valves too, and the builder's switch off so its unblown builds take theirs. Floored on the dyno, 6 s, then 1 s:

| unblown, floored | the ports' mean over the outside | torque: as now, at its own mean | A level | the octave that moves most |
|---|---|---|---|---|
| **the Default** (model 0), 3000 | 15.5 kPa | 484.0, 486.1 N m (+0.4 %) | -14.09, -14.13 | 250 Hz -0.7 dB |
| the Default, 5000 | 28.9 kPa | 439.8, 442.7 (+0.7 %) | -11.23, -11.70 | 63 Hz +1.6, 4 k -1.4 |
| **the V8** (model 0), 3000 | 11.3 kPa | 589.1, 593.2 (+0.7 %) | -13.01, -12.65 | 1 k +0.9 |
| the V8, 5000 | 22.6 kPa | 486.3, 501.8 (**+3.2 %**) | -11.76, -10.54 | 125 Hz +2.8, 1 k +2.4 |
| the small block (model 1), 3000 | 34.3 kPa | 460.7, 458.2 (-0.5 %) | -20.68, -21.24 | 63 Hz +3.1 |
| the small block, 5000 | 55.9 kPa | 370.8, 364.8 (-1.6 %) | -17.23, -17.88 | 63 Hz +4.5 |
| the V6 3.5 (model 1), 3000 | 14.0 kPa | 354.8, 356.0 (+0.3 %) | -28.03, -27.18 | 500 Hz +1.7 |
| the V6 3.5, 5000 | 23.3 kPa | 323.5, 324.4 (+0.3 %) | -23.78, -22.38 | 1 k +3.8 |

So the choice the owner makes by keeping unblown engines as they are costs, at full load:
- the Default under 1 % torque and under 0.5 dB;
- the V8 up to 3 % torque and 1.2 dB at 5000;
- the builder's unblown engines up to 1.6 % and 1.4 dB, an octave up to 4.5 dB.

The cheap engines' small differences are what N3 named, up to 2.6 dB in a tone at the tail.

## 6. The engine case (11:33Z; scratch)

**"the turbo four's turbine takes 6 to 13 dB of the firing tone"**, `[exhaust][engine][pipe-mean][part-2]`, 10.8 s. `first.json` warm, floored on the engine dyno at 3000 and 6000 rpm, 8 s, then 1 s stepped one sample at a time. The collector's wave arriving at the housing (`d[32].far`) against the wave sent into the downpipe (`nearIn[48]`), each as p / sqrt(z), the energy within 8 Hz of the firing tone.

| | 3000 rpm (100 Hz) | 6000 rpm (200 Hz) | the case |
|---|---|---|---|
| the mend | 12.96 dB | 7.61 dB | green, 18 of 18 |
| **1d41b0ad's `sim`** (by `SCRATCH_SIM`, the case's own binary) | 16.91 | 13.35 | **red**, 16 of 18 |

**Said plainly:** at 3000 the mend stands 0.04 dB under the sources' top (13). The sources' range is the bound the lead gave; I have not widened it. Run twice, it gives the same 12.96 and 7.61 to the printed digit. On another tree (the stack), the margin there decides whether this is a case or a figure. Read next.

## 7. On N4's stack (11:34Z; scratch; no prediction written before it: said)

The mend's five `sim` files apply over N4's stack as I rebuilt it (`sim` 5cba88a8, the 11 files through `n4-turbo-builds-2`, content 4fedbeb9) by plain `git apply`: the stack touches only `sim/boost` and `sim/spec`. The stack's own `first.json`, floored on the dyno:

| | 3000 rpm | 6000 rpm |
|---|---|---|
| the turbine's loss at the tone: the stack | 12.8 (N3) | 12.6 (N3) |
| **the stack and the mend** | **8.97 dB** | **6.99 dB** |
| N3's trial on the stack | 9.4 | 8.3 |
| torque: the stack, the stack and the mend | 335, **320** N m (-4.5 %) | 285, 280 (-1.8 %) |
| the 125 Hz octave at the output: the stack, with the mend | -26.47, **-23.41** | -59.49, -57.22 |
| the 250 Hz octave | -35.70, **-31.52** | -34.02, **-26.51** |
| 2 kHz, turbo over unblown | +7.8, **+5.2** dB | +4.6, +3.3 |
| the tail's speed | 132, 124 m/s | 220, 206 |
| unblown | the same to the digit as the stack's | |

- **On the stack the loss stands in the sources' range with room** (9.0 and 7.0 against 6 to 13), so the case's thin margin on 1d41b0ad (12.96) is the old turbine's: the stack mends its second scroll.
- **The hiss shrinks a little** (2 kHz +5.2 dB over the unblown for +7.8). The firing band and its next octave come up 3 to 8 dB.
- **The torque falls 4.5 % at 3000 on the four** (N3's trial: 323). N4 tries the owner's sizes again on it.
- **Why N3's trial moved the stack's four (335 to 323) and mine on 1d41b0ad did not (353 to 354), the lead's question:** the tree, not the form. On the stack my mend moves it as N3's does (320). On 1d41b0ad the twin scroll fed by one collector still drives the downpipe by the mean of its two houses (HEAT's fault), so a stronger wave into the housing is half thrown away there, and the back pressure the cylinders feel hardly moves. `gkOf` and the smoothing do not make the difference: they are the same on both trees.

## 8. The default tier, and a fault it found in this mend (12:10Z; MEASURED; no prediction written for the tier: said)

**The tier:** a clean tree (1d41b0ad, the five `sim` files, `PipeMeanTest.cpp` and the harness's helper): **1100 passed, 4 failed, 0 skipped of 1104** (build 330 s, tests 21 min).
- `host.sim.bakes` (`knockLimitCurrent` only) and `ui.build` (bake state): the tables' `sim` key, every `sim` step's until its bake.
- **`calibration.boost.rest`** (`GateTest.cpp:81`, the back pressure against boost on a matched turbo; Watson and Janota's 1.0 to 1.5, bound 1.7). The turbo four's exhaust port over its intake port:

  | rpm | 1d41b0ad | the mend |
  |---|---|---|
  | 3500 | 1.14 (252 / 221 kPa) | 1.18 (262 / 222) |
  | 5000 | 1.39 (293 / 211) | 1.44 (307 / 213) |
  | 6500 | **1.65** (299 / 181) | **1.76** (315 / 180) |

  The ports' mean pressure rises 10 to 16 kPa, which a wave born stronger into the same turbine should do. Whether the bound or the four's housing (N4's sizes) answers it is for the window's sizes. This is also N4's "1.68 for 1.70" on the stack.
- **`diesel.brakes`** (`BrakeTest.cpp:247`, 262, 263): the variable-vane brake on High at 2000 rpm:

  | | 1d41b0ad | the mend |
  |---|---|---|
  | the manifold, matched wheel | 270 kPa | **130** (the case wants 250 or more) |
  | the settled power | 365 kW | **196** |
  | the small wheel's shaft | 1.050 of its limit | 0.981 (the case wants the cut reached) |

  **THIS IS A FAULT OF THE MEND'S, NOT PHYSICS AS FOUND:** a truer impedance before a shut-vane turbine should not halve the manifold's pressure. By cuts in scratch (the matched wheel's manifold, kW):

  | | manifold | kW |
  |---|---|---|
  | the whole mend | 130 | 196 |
  | V1: without the lent line (the valve's gain at the outside's) | 117 | 178 |
  | V2: without the builder's means | 270 | 365 |
  | V3: the means in z, rho at the outside's | 130 | 194 |
  | V4: the means after the turbine only | 269 | 364 |
  | **V5: the means before the turbine only** | **127** | **191** |

  **So it is the pipes before the turbine at their mean, through z.** It is not rho, not the pipes after the turbine, not the valve's gain. Why: not traced. My guess, not shown: `pTurb`, the collectors' mean, feeds the z of the very pipes whose waves make it, so with the vanes shut there may be a second, lower state the loop settles in. The next reading is whether the brake's engagement from an already high `pTurb` lands at 270.

**So the file is not ready.** The diesel brake's fault is to be found and mended first. I will not loosen the brake's case.

### 8b. The brake's collapse, second by second (12:12Z; scratch probe `[.gbrake]`, the case's fixture: truck-15l-six, a variable-vane turbo on the builder, brake stage 3, 2000 rpm)

| | fired, floored | brake 1 s | 2 s | 6 s | 12 s |
|---|---|---|---|---|---|
| 1d41b0ad: shaft (of its limit) | 0.940 | 0.926 | 0.913 | 0.876 | 0.870 |
| 1d41b0ad: pTurb (Pa over the outside) | 287,787 | 324,899 | 324,755 | 291,084 | 285,841 |
| 1d41b0ad: the boost (engine.manifold, Pa abs) | 304,156 | 290,982 | 293,944 | 273,254 | 268,120 |
| **the mend: shaft** | 0.942 | **0.402** | 0.527 | 0.359 | 0.355 |
| **the mend: pTurb** | 286,257 | **55,289** | 101,909 | 47,837 | 35,885 |
| the mend: the boost | 301,584 | 125,093 | 148,347 | 117,584 | 118,918 |
| the mend: the primary's z | 3.02e5 | 1.30e5 | 1.71e5 | 1.27e5 | 1.17e5 |

- **Fired, the two trees agree** (shaft 0.94, `pTurb` 286 to 288 kPa over, boost 302 to 304 kPa).
- **The collapse is in the brake's first second:** the shaft falls 0.94 to 0.40 and `pTurb` 286 to 55 kPa, where on 1d41b0ad `pTurb` rises to 325. So the turbine's power from the compression releases fails at once when the firing stops. It is not a slow drift of the mean.
- **Not the vane command:** `heavy.fm`'s `vaneCommand` reads engine speed and the shaft only, no pressure.
- **What is left:** how the compression release's pulses (cold air from about 30 to 40 bar near top centre) are solved into a pipe whose z was set for the fired gas's mean a moment before. The valve solve, the exhaust hold (`heldFlowE`) and the steepening are each the next to cut. Not done.

**The first cut that answers (12:13Z): the primaries not steepening (`steep` 0, scratch, on the mend).** The brake holds again: shaft 0.622 at 1 s, 0.811 at 2, 0.848 at 3, 0.886 at 12; `pTurb` 293 kPa over at 12 s (1d41b0ad: 0.870 and 286). **So the collapse is where the mend meets the steepening.**
- `Duct::write`'s steepening takes the arrival's speed from x = steep (p - mean) 101325 / (outside + 2 mean), clamped to -0.6 and +1. It was fitted "within 4 % of exact to 0.7 bar".
- Under the mend the primaries' waves are born at their true height at a mean of up to 3.9 bar.
- **My reading, not shown:** a compression release's pulse and the rarefaction behind it now reach the clamps and the shock floor (section 1 of `g-typed-primaries.md`: the floor binds thousands of times at idle already), and the line loses or delays what it carries.
- *Next, before any file:* the steepening's own terms read at the pipe's mean (its pressure reference is the outside's plus twice its running mean, which should now be the pipe's mean), and the clamps' hits counted with and without the mend.

**Counted (12:15Z; scratch counters in `Duct::write`, summed over the six primaries, the brake's first 2 s = 576,000 pipe-samples):**

| | x at its +1 clamp | x at its -0.6 clamp | the shock floor binding |
|---|---|---|---|
| 1d41b0ad | 0 | 0 | 35,529 (6 %) |
| **the mend** | **7,184** | **4,497** | **462,959 (80 %)** |

**So under the mend the brake's release pulses drive the primaries' steepening outside the range it was fitted on.** The clamps are hit, and the floor (an arrival no more than half a sample before the one before: "a shock's front, as steep as the sampling allows") holds four samples in five. The line then no longer passes the pulse's energy to the turbine, the shaft falls, and the brake loses its air.
- This is a limit of the steepening's model, which the mend reaches by making the waves as strong as they are. It is not a fault of the mean as such.
- A file of this mend therefore needs the steepening to carry true-height waves at a high mean: its law beyond 0.7 bar, or a shock that conserves what it carries. That is a model change of its own, with its own sources and cases.
- I have not written it, and I will not file the mend over a broken brake, nor loosen the brake's case.

**The lead's test of my guess (12:16Z): the mean frozen at its fired value as the brake comes on** (scratch: `shape()` leaves every pipe's mean as it stands).

| the mend, the mean frozen | brake 1 s | 2 s | 6 s | 12 s |
|---|---|---|---|---|
| shaft | 0.177 | 0.041 | 0.006 | 0.003 |
| pTurb (Pa over) | -26,039 | -28,354 | -28,596 | -34,115 |

**Worse, not held: my guess of a loop is REFUTED.** A higher z held through the brake's release pulses is the worst case. That fits the steepening's finding above: it is the waves' height in the steepening, not the mean's motion. The cure is in the steepening's law, not in the mean's smoothing.

## 9. The form for the turbo window: the steepening off under the same key (14:39 to 14:49Z; ruled by the lead at 14:46)

**The file, as ruled:** `g-pipe-mean` as one file:
- the pipes' mean, and the steepening off, under one key: the exhaust is the builder's (model 1, or implied by boost model 1) and a turbine is fitted;
- everything else to the bit.

`g-steepening-high`'s law is not in the window. It becomes a card: the curve resolved between samples, and the rarefaction's speed under a high mean.

**Why off (g-steepening-high (iii), its prediction first):**
- The brake under the mend is lost to its rarefactions being slowed. With the compressions alone steepened it holds (0.844 of the shaft's limit at 12 s); with the rarefactions alone it collapses (0.409).
- At pi -0.69 the exact simple wave runs at 0.08 a0, so a trough all but stalls.
- *My reading, not shown:* under the mend the pipe's own mean stands up to 3 bar, so a braking engine's waves read as deep rarefactions.

**Measured on the off tree (predictions in `g-predictions-24dec.md`, 14:39Z):**
- **To the bit where off:** Item 15's null (`[.simhash]`), 142 of 166 the same. The 24 that move all have a turbine on the builder (`probes/g-steep-law-simhash.txt`, on the law's tree; the key is the same).
- **`diesel.brakes`: GREEN, 12 of 12, unloosened.** The matched wheel at 2000 rpm: 324 kPa and 462 kW (1d41b0ad: 270 / 365). At 2400 rpm: 247 / 438. The small wheel: 260 kPa and 334 kW, five cylinders at the fewest.
- **The sound** (`probes/g-iv-levels.txt`): against today the turbo engines lose at most 2.3 dB above 2 kHz. Against the law they lose nothing a level shows except the V8 floored at its redline, where off is the brighter by 4.2 dB above 2 kHz.
- **The 34 turbo nightlies:** running on the off tree. Read when whole.

**The brake's +27 %, against its source:**
- The case's source (`tests/sim/diesel/BrakeTest.cpp:49`): Jacobs' brakes on 15 L engines, the Cummins ISX15 and the Detroit DD15. They are rated some 450 kW (600 hp) at 2100 rpm, from makers' brochures ("up to 600 bhp"), not a paper.
- 462 kW at 2000 rpm is over that rating by 3 %, and at 100 rpm less. A compression brake's power rises with speed, so at 2000 the published figure would be somewhat under 450.
- **So 462 kW stands at or a little over the top of what a 15 L brake is rated to do.** It is not inside the published figure with room.
- The case's upper bound on power is there: `CHECK(high.kw < 550.0)`, judgement around the 450. 462 is inside it.
- **Its manifold has no upper bound.** `high.man >= 250000.0` alone; its source is N2's "2.5 to 4 bar at 2000 rpm, recalled from makers' figures, not cited". 324 kPa is inside that.
- **Owed in the same file, as ruled:** `CHECK(high.man <= 400000.0)`, from the same recalled range. And, if the lead keeps the 450 as the figure, a tighter upper bound on power than 550 is the lead's to set.
- `BrakeTest.cpp` is D2's file: I edit it only when that line is lent.

**The owner's report** ("when I use a turbo, the engine sound is much quieter and overpowered by an air sound"), read beside L's air figures (`l-one-intake-voice.md`, the level table). The mend's whole level on the builder's twin-turbo six (archetypes/straight-six-twin-turbo-30, the bench's left channel, 1 s after 4 s settled, not L's seat), off against today:

| | 0.3, 2500 | 0.3, redline | floored, 2500 | floored, redline |
|---|---|---|---|---|
| whole level | +0.5 dB | +5.0 | +3.1 | +4.4 |

- The law reads within 0.3 dB of off in these rows, so the rise is the mean's, not the steepening's.
- L's figures for the same engine (the straight six, in the seat) move -0.2 to -4.1 by the intake's one voice. So the two files together raise the engine and lower the air.
- The two measures differ, the bench's channel and the seat's loudness, and are read side by side, not added.

**For VER-G's ear (ruled: VER-G renders them itself; no audio sent or committed):**
- The scratch difference: `probes/g-iv-off-scratch.diff.txt` (git apply in a 1d41b0ad worktree: sim/ and the `[.gsound]` probe). The law's sim alone: `probes/g-iv-law-sim.diff.txt` (patch -p1 in a pristine copy of 1d41b0ad's sim/).
- The commands are in section 9a below.

### 9a. VER-G's two renders: the commands

```
git worktree add --detach ../ver-off 1d41b0ad && cd ../ver-off
tail -n +2 <branch>/docs/handoffs/probes/g-iv-off-scratch.diff.txt | git apply -
cmake --preset dev -DTEE_DEPS_DIR=<deps> && cmake --build build-dev --target tee-tests-core
git -C <branch> archive 1d41b0ad sim | tar -x -C ../today            # today's sim/
cp -r ../today ../law && (cd ../law && tail -n +2 <branch>/docs/handoffs/probes/g-iv-law-sim.diff.txt | patch -p1)
mkdir -p out/today out/off out/law
# 1: the builder six floored at its redline, today against off
TEE_CORE_SIM=$PWD/../today/sim G_SOUND_BUILDS=archetypes/straight-six-twin-turbo-30 G_SOUND_DIR=$PWD/out/today build-dev/bin/tee-tests-core "[.gsound]"
TEE_CORE_SIM=$PWD/sim          G_SOUND_BUILDS=archetypes/straight-six-twin-turbo-30 G_SOUND_DIR=$PWD/out/off   build-dev/bin/tee-tests-core "[.gsound]"
# 2: the V8 floored at its redline, the law against off
TEE_CORE_SIM=$PWD/../law/sim   G_SOUND_BUILDS=boost/twin-turbo-v8 G_SOUND_DIR=$PWD/out/law build-dev/bin/tee-tests-core "[.gsound]"
TEE_CORE_SIM=$PWD/sim          G_SOUND_BUILDS=boost/twin-turbo-v8 G_SOUND_DIR=$PWD/out/off build-dev/bin/tee-tests-core "[.gsound]"
```

- The files to hear: `*-p100-red.f32`. Each is 1 s of the left channel, raw 32-bit float, mono, 48 kHz, after 4 s settled on the dyno at 0.97 of the redline.
- The probe writes all four rows of each build; the other three are the 0.3 and 2500 rows.
- These are the trees my levels were read on, except today's: my reading used 1d41b0ad's sim with scratch counters (no change of sound), and VER-G's uses the pristine 1d41b0ad.

### 9b. Condition (1): the 34 nightlies, against pristine (15:17Z; the reads in `g-predictions-24dec.md`)

On the off tree: 27 passed, 4 failed, 3 skipped of 34. The same four, and the brake's nightly, run on pristine 1d41b0ad, on the mend with today's floor, and on the mend with the law:
- **combo.switch 10 and 6** (the reference's turbo six, off the key): red on pristine too. OLD. Told to X.
- **X-051, no valve chatter** (`ValveTest.cpp:476`, the valve solve's floor, to be 0): pristine 0; red on all three of the mend's forms. **THE MEAN'S OWN, owed before the file lands.** The bound does not move.
- **combo.targets, the new turbo's click at the 2-3 shift:** red on off alone (3.03 of 2.35). Pristine 2.01 of 2.35, the floor 2.27 of 2.76, the law 2.59 of 2.77. Not yet called the form's: to be played over the shift's timings on pristine and on off (the lead, 15:16).

**For the brake's card, not this file: the brake falls with speed past 2000 rpm, and it is OLD.**
- Pristine 1d41b0ad: 289 / 361 / 326 kW at 1500 / 2000 / 2400.
- The off form: 462 kW at 2000, 438 at 2400.
- The source's shape (`BrakeTest.cpp:49`, Jacobs on the ISX15 and DD15, makers' brochures): a compression brake GAINS with speed, its rating ~450 kW at 2100 rpm, and the published curves give 250 to 300 kW at 1500.
- So the rise from 1500 to 2000 is in the source's shape. The fall from 2000 to 2400 is not; it is on 1d41b0ad already.
- 25 Nov's figures on the diesel package were 288 / 359 / 331, the same shape. The vane command holding the shaft under its limit at 2400 (0.713 of it then) is my guess at why, not shown.
- **combo.switch 10 and 6, X's word (15:18Z):** under X's judge v4 both rows are green: no record is owed. Copy 0 is mine to the digit (2.66 and 2.52, `probes/x-coin-model/v4-window-night-rows.txt`, lines 7132–7140 and 7793–7800); the five copies' medians are 0.915 and 0.768 of v4's bound (2.4439). The red was the old judge reading copy 0 alone.

## 10. WITHDRAWN FROM THE TURBO WINDOW (the lead's ruling, 00:25Z 1 Jan; written 00:25Z)

**`g-pipe-mean` is withdrawn from the turbo window. The window is pristine for the turbos: nothing of this file ships in it.** That means not the pipes' mean before the turbine, not the pipes after it at their side's mean, not the valve's gain, not the steepening off under the key. The reason is this evening's three tables, all in `g-predictions-24dec.md`:

1. **The valve floor (X-051) is red on every form of the mean** (00:14Z): mine, the law, both cuts, N3's, and with N4's gate stroke. At 0.85 of the redline the valve's face reaches its 1 kPa floor on the turbo four, the rally five and the hot vee, where pristine never goes under 150 kPa.
2. **No form of the mean holds the face's lowest at 0.55 of its mean while open** (00:20Z). Pristine holds 0.55 to 0.73 at load; every form of the mean reads 0.003 to 0.15. So the depth comes from z at the mean itself, with nothing in the linear line to bound a rarefaction as a gas does. N3's two measured sources give 0.58 to 0.82: Venkataraman, Stenlåås and Cronhjort, SAE Int. J. Engines 16(7), 2023, fig. 4; and Raimbault's thesis, fig. 66. They support my judgement that the model's trough is the linear line's; they do not prove it.
3. **Road (ii), a guard at the valve's face no lower than 0.55 of the port's mean, is refused by its own bar** (00:24Z). It acts on 24 to 37 % of open samples floored and 4.5 to 14 % at a cruise, where the limit was 5 %. It also leaves two builds under 0.55 (0.534, 0.541).

**Pristine's own lowest AT A CRUISE is 0.43 to 0.59 of its mean (the rally five the lowest): N3's 0.55 is a figure at load, and no bound for the whole map.**

- X-097 stays a watch on pristine, as X has it.
- The owner is told plainly that this road to a louder turbo engine is not ready.
- What follows is a study for a later window, a page and no file:
  - (a) which part of the mend gave the builder's six its +3 to 5 dB, each part alone on pristine, with its bars;
  - (b) road (i), the rarefaction bounded where the gas reverses, as a card;
  - (c) the superbike's pop.

## 11. RESTATED, 1 Jan: the pipes' mean with N4's face law, the valves converged under the same key (a DRAFT; not filed)

**THE DRAFT (06:37:23Z):** `docs/handoffs/patches/g-pipe-mean-v2-DRAFT.patch`, sha256 `fb28c71d68a880260fd18ac024889ca0f9084e4fd77ee18775807c993b2f8fe9`.
- One commit (599e2d8a). It goes by `git am` on the window's head 22c1b6ed, with or without `g-rebuild-row-hold` under it.
- Its sim tree is a16c10cd.
- Its default tier: 1149 of 1152, 0 skipped. The reds are `host.sim.bakes` (known), `calibration.boost.rest` (the four's gate case, mended by N4's file) and `ui.build` (a bake timeout under my probes' load: green alone, 159 s).
- It is not filed until its readers have read it: D, VER-F, VER-G, X's night, N4.

Section 10's figures fell on one reading, **and that reading was not the port's pressure.** My probe, X-051's floored count and the refused guard all took `faceP(outside + 2b)`: the pipe with nothing flowing, which is where the valve's solve *starts*. What the solve returns, and what a transducer in the port reads, is `faceP(pl + z g q)`, with the flow's own wave in it. N4 found this (its page, section 60). I confirmed it in the code and measured it by my own hand (`probes/g-port-pressure.txt`). All figures here were predicted first, in `g-predictions-24dec.md`, 1 Jan 04:38Z to 06:06Z, and the misses are said there.

### 11a. The port's pressure, with the flow

The worst cylinder's lowest face pressure over that cylinder's own mean, floored at 0.85 of the redline, converged. It is read at every solve, and on one tree it is the same, within 0.01, as read at the output rate.

| build | my form, at rest (section 10's reading) | my form, with the flow | with N4's law | the window as it is |
|---|---|---|---|---|
| turbo four | 0.004 to 0.016 | 0.452 | 0.515 / 0.533 (the final form) | 0.73 |
| twin-turbo six | 0.15 to 0.17 | 0.653 | 0.678 / 0.697 | 0.90 |
| rally five | 0.04 to 0.07 | 0.661 | 0.653 / 0.640 | 0.83 |
| flat-plane V8 | 0.14 to 0.19 | 0.596 | 0.628 / 0.605 | 0.81 |
| hot vee | 0.004 to 0.01 | 0.424 | 0.480 / 0.470 | 0.81 |

### 11b. The form (the window's sim `faccf7a1`; 94 changed lines)

- **The mean** (section 2's mend, unchanged):
  - a pipe before a turbine takes `z` and `rho` at the collectors' mean, and after it at its side's;
  - `Valve::gkOf` at the same mean;
  - each cylinder's valve is handed its port's mean by my lent line at `engine.fm:2187`.
- **N4's face law, `Valve::faceP`:** below a pipe's own mean P, the gas's simple wave, p = P(1 + 0.1296 (p_l − P)/P)^7.714. It meets the linear pressure and its slope at P, with no fitted figure and no guard. I take it on its physics: it is the isentropic simple wave's exact relation, where the old tail was a stopgap. Without it the form is red on X-051 on 6 of 27 drives; with it none.
- **`XBuild::vLaw` handed each port's mean** in the back-pressure book (N4's note). It moves the sound 0.2 dB at most.
- **The valves converge under the same key, by a second lent line (the lead's ruling (a), its grant):** `engine.fm:2639`, where `convE` is also 1 wherever the builder's pipes carry a turbine (`XBuild::turbined`, set at every build).
  - On the passes the form made the valves chatter: 1 to 184 times on 14 of the 27 drives.
  - The line's owner: it came in 8ff5a275 (my X-060 form K, under a lend), in D's file. D reads it.
- **The steepening is kept as today.** Section 9's "off under the key" is dropped.
  - With the law and the converged solve, the brakes hold with it on: their three cases are green.
  - The switch alone made four reds, all green without it: `ExhaustTest.cpp:355`, `host.sim.cases`, and `listen.sim`'s two.
  - The cost of keeping it (N4): under 1 dB at 60 to 250 Hz on four builds; 3 dB on the flat-plane near 7000 rpm, the dip N4 could not place.
- **X's count (X, 1 Jan):**
  - The converged floor is counted at the root's guard. It is a fault at any count.
  - Roots under the knee get a count of their own (`nKnee`), said and never a fault.
  - The passes' count is unchanged.

### 11c. What it does (converged, floored at 0.85 of the redline; against the window as it is)

- **60 to 250 Hz:** four +10.5, six +6.3, five +5.7, flat-plane +4.7, vee +8.4 dB.
- **1 to 8 kHz:** −1.1 to +1.1 dB.
- **Torque:** within 1.5 %.
- **The turbine's loss at the firing tone on the turbo four:** 12.90 dB at 3000 rpm and 7.56 at 6000. The sources give 6 to 13 (N3).

### 11d. The cases (in the file)

- `PipeMeanTest.cpp`: section 4's three, plus two nightly cases:
  - **the key's census:** every shipped build. The key is on for 50, off for 255, and none is as it should not be. Off means no pipe's mean, no valve's mean, and `conv` as `exhaust.model` and `valveSolve` say and nothing else. Eleven builds boosted by the machine have no turbine: the superchargers, their key off.
  - **the port row, said:** X's lines (his page, section 3a). Three cylinders into one turbine entry are red under 0.55, the only measured line, and the six is inside it. Every other layout is said against N3's model and red on no build.
- `ValveTest.cpp`, X-051: its shipped arm is now judged. Both arms read chatter 0, unfinished 0 and floored 0 on all 27 drives. So the one block a build runs on the passes before its key is read (`readSpec` comes before the build's configure) makes no chatter.

### 11e. The key off, to the bit (measured)

305 shipped builds were played for 2 s at the bench from the key and their left channel hashed, on the window's sim and on the form. **All 255 with the key off hash the same; all 50 with it on differ** (`probes/g-pipe-mean-trough-census.txt`).

### 11f. An engine that differs only by a turbo (the lead's ask)

With this file such an engine's exhaust valves are also solved another way. On three unblown builds, with the same engine converged less the passes:
- **torque:** under 1 % floored (−0.5 to −0.7 %) and at a cruise (±0.2 %);
- **every band:** under 0.6 dB (the largest +0.53, the flat-plane V8 4.5 at a cruise).

So nobody should take a torque or tone difference of that size between a turbo and an unblown build for the turbo's doing.

### 11g. Open, and owed

- **The four's port row (0.53) against N3's even-pulse band (0.79 to 0.92 by N3's model, "doubtful under 0.6").**
  - N4 reads 0.78 on its tree. On mine both ways of reading agree, so the trees differ, and N4 runs my probe on its tree.
  - The four's bore does not lift the row: 0.524 at 57 mm and 0.525 at 62, against 0.529 derived. So the pipes are not N3's cause on this form.
- **N3's outlet tripwire:** every trough sits over its own turbine outlet, with the law by 0.13 to 0.31 of the mean and without it by 0.04 to 0.30. So the line bites on nothing I can show, without the law either. It is X's and N3's to judge.
- **`GateTest.cpp:81` (N4's case, which stands as written).** The four's exhaust port over its intake port must stay under 1.7.
  - It reads 1.17 / 1.43 / 1.76 at 3500 / 5000 / 6500 rpm, where the window reads 1.14 / 1.39 / 1.65.
  - **This is no finding against the form.** N3's measured trace (Raimbault's thesis, fig. 97, a 1.2 L petrol three with its turbo, manifold over manifold) reads 1.74 at its rated 5500 rpm, and 1.63 at 5000.
  - The red is the four's PIPE (N4, the case's owner). Its 52 and 50 mm stand where the real car has some 62 inside (N3's page). N4's file gives the four 62 mm main and tail with its gate at 24.5 mm: 1.63 at 6500, both cases green, no bound moved. That file is N4's, not mine: the lead dropped my second commit.
  - **At N4's values on the final form:** the port row reads 0.671, not 0.529. The pipe alone had left it at 0.525; the gate with it is what lifts it. Torque 307.9 against 302.4 N m; 60 to 250 Hz +4.75 dB; 1 to 8 kHz −4.50 dB (`probes/g-pipe-mean-lug-n4values.txt`).
  - N4's file lies before mine or straight behind it, as N4 finds it green alone or not.
- **The four's figures above were read on an exhaust that is not the real car's, in two ways that partly cancel** (N3, `n3-pipe-bores.md` section 7):
  - its pipes are too narrow: 52 / 50 mm, where the real car has 62;
  - its downpipe and converter are too free: 17.6 kPa, where the real car's two catalysts take some 36 to 50. The turbine's outlet stands at 55 kPa, where the real car has 54 to 70 at full power.
  - The form itself is untouched by this. The four is read again on N4's whole exhaust (the pipe, the downpipe's loss and the gate as that whole needs) when it exists.
  - A build cannot state its own converter's loss today. The rule (`slots.fm:1280`, 60 Pa s/m × (T/700)^0.7 over A) is every build's, and a stated field is a line of mine, for card (A)'s file.
- **N3's outlet line at the lug (X's ask):** 1500 rpm floored. The two forms are within 0.008, and every trough sits on its outlet within 0.06. So the line tells nothing there either, and stays said.
- **N4's room, with the steepening ON (N4, 06:00Z):** of the 10.67 ms block, the flat-plane 4.06 ms mean and 4.84 worst (today 3.50 and 3.99); the hot vee 3.79 and 4.74.
- **What moves in combo when it lands (X's count):** 54 of Known.h's 170 records and 16 of N1's 53 rows. X's night runs on the draft before it is filed.
- **The whole default tier on the final form:** running.
- **Readers:** D (the lent line), VER-F (the code and the claims), VER-G (by ear: the owner's complaint), X (its night), N4 (the 13 builds' held points; `GateTest`).

## 12. v2 (1 Jan, the lead's word at 06:48Z): D's form of the lend, VER-F's flap line, and every downstream read listed

v2 is one commit over `g-wall-design-check` (86471205, on `g-rebuild-row-hold` 6bac5b2e): 26605fb7 in my window tree. It replaces the draft (599e2d8a, `fb28c71d…`), which readers should not read further. The patch and its sha come in 12e.

### 12a. What v2 carries over the draft

1. **D's condition on the lend** (`d-lend-valve-laws.md`). The key reads `exh.b.turbined`, which `configure()` makes, while the draft asked for it only in `readSpec()`, which runs before `configure()`. So a start's first call ran on the passes for one host block, and the sound depended on the block size: the rally five was 0.71 apart on a peak of 0.65 from 16 ms on, which I measured on the draft as D did. v2 takes D's `valveLaws()` as written, called at the end of `readSpec()` and of `configure()` (`engine.fm:2556`, calls at `:847` and `:2656`). The comment that the key had made untrue is restated, in D's words.
2. **VER-F's flap line** (`slots.fm:1330`). The flap's loss carried the main pipe's density from the outside's pressure to the flap's. Under the mean, that density already stands at the pipe's mean, so the pressure was counted twice. The line now carries it from the pipe's own mean.
3. **Three mends of my own from the list (12b).** Each is a read of the same kind as the flap's, and none was seen by any case before v2:
   - (a) **`Duct::wall`'s viscosity is now taken at the pipe's mean** (`duct.fm:331, 340`), and the wall is remade when the mean moves 2 % (`:384`). My page (section 0, item 3) said this was done. The draft left it at the outside's, which made the walls' loss √(P/p_out) too deep before a turbine. **This was a miss of mine, and VER-F found it.**
   - (b) **The main pipe behind a fitted flap stands at the pressure after the flap** (`pFa`, `slots.fm:1130`), not before it. VER-F measured the draft's way at under 2 % of torque.
   - (c) **A primary and a collector stand at the collectors' mean only where their chain of collectors ends at a side with a turbine** (`slots.fm:1100`). An open stack, or a side with no turbine, stays at the outside's. **The H pipe stands at its two sides' mean** (`slots.fm:1145`). The draft left the H pipe at the outside's, between two pipes at their means. I found that while writing 12b.
   - None of the three changes a key-off build (12c).

### 12b. Every read of a pipe's pressure or density behind the mean (line numbers in v2's tree)

| where | what it reads | verdict |
|---|---|---|
| `duct.fm:367, 380` (`Duct::set`) | z and rho at the pipe's mean | the definition: **once** |
| `duct.fm:331, 340, 384` (`Duct::wall`) | viscosity over density | **MENDED** (12a 3a) |
| `duct.fm:649` (the steepening) | `outside() + 2 mInF`: the local absolute pressure. The waves are gauge over the outside and carry the mean (the housing's and the downpipe's handshake, `boost/machine.fm:725`: "the pressure above the outside") | **right** |
| `duct.fm:752` (`Valve::faceP`), `:764` (`gkOf`) | the port's mean, handed | **once** |
| `engine.fm:2191`; `exhaust.fm:1146` | each valve, and the backflow book's `vLaw`, handed its port's mean | **once** (D: lent) |
| `slots.fm:932, 933` (`areaLoss`), and `lossKap` at 1188, 1203–1204, 1245–1246, 1355–1359, 1396, 1493–1510, 1534–1541, 1589–1611, 1654–1655, 1700 | K ½ ρ u² on each joint's own pipe's density (collectors, primaries' steps, mid joints, the muffler's inlets, outlets and chambers, the bypass, the tail's joints, the H pipe's) | **once**: each on the volume flow of its own pipe, at its own mean |
| `slots.fm:1330` (the flap) | `mp->rho × pB / p` | **MENDED** (VER-F) |
| `slots.fm:1130` (the main pipe behind a flap) | its mean | **MENDED** (12a 3b) |
| `slots.fm:1308` (`rCat`) | a linear resistance on the volume flow, 60 Pa s/m³ × (T/700)^0.7 over A: viscous, so it reads the temperature and no density or pressure | **right** |
| `slots.fm:1486` (`rPerf`) | a share of the muffler gas's ρc, at the muffler's mean | **once** |
| `slots.fm:1212` (an open primary's end) | its exit loss on its pipe's rho | **right after 3c** (an open stack is at the outside's; before 3c a turbined engine's open stack would have been at the collectors' mean; no shipped build has one) |
| `slots.fm:1668, 1672` (the tails' ends), `:1686` (the external gate's end) | the pipes open to the air, at the outside's | **right** |
| `slots.fm:1699` (the H pipe's joint) | the collector's or the main pipe's rho | **once** |
| `slots.fm:1100, 1145` (where the means stand) | the primaries, collectors and H pipe | **MENDED** (12a 3c) |
| `network.fm:529, 578` (flow noise) | ½ ρ u² on its pipe's own density | **once**: before a turbine it reads the gas's real density now, so the hiss moves with the key |
| the turbine (`boost/machine.fm:725`, `housing`, `downpipe`) | the pipes' drive 2a/z and admittance 1/z, at their own z, returning a gauge pressure | **once**: it reads z, which the mean sets, and adds nothing of its own |
| `exhaust.fm:923` (the wall heat's Reynolds number) | the port's measured mean (`pPortMean`), not the pipe's field | **right**: its own measure |

### 12c. Measured on v2 (predicted at 06:56:23Z in `g-predictions-24dec.md`; reads there)

- **The key-off census:** 255 of 255 the same to the bit as the window's sim (faccf7a1), 2 s of each build's key start hashed. All 50 keyed builds differ, as they must. The key census case: 50 on, 255 off, 0 wrong.
- **D's case** (new, `PipeMeanTest.cpp`): a turbined build's cold start in calls of 64, 512 and 4096 samples, for the rally five, the hot vee and `first`. It is the same to the bit on v2, and RED on the draft (0.71, 0.19 and 0.074 apart, from 16 ms on).
- **VER-F's case** (new, `PipeMeanTest.cpp`): the flap shut at 1000 rpm, no fuel, the turbine modelled.

  | build | kPa before the flap, with the key off (window, faccf7a1) | draft | v2 | braking N m, key off | draft | v2 |
  |---|---|---|---|---|---|---|
  | pickup 6.7 | 120.0 | 350.4 | 120.0 | −175 | −295 | −171 |
  | tractor 15 | 123.6 | 268.2 | 128.6 | −694 | −777 | −696 |

  The case holds each within 10 % of the key-off figure. It is RED on the draft.
- **The wall case** (new, `WallDesignTest.cpp`): `first` at full load at 6000 rpm, 9 pipes at their own mean, up to 339 kPa, every wall made at it. It is RED on the draft: 9 pipes' walls sat at the outside's.
  - `WallDesignTest`'s check (b) now allows a pipe's own mean: within 4 % (the 2 % remake and 2 % of drift).
  - `harness.fm`'s `wallShelf` zeroes the probe's mean.
  - So v2 lays BEHIND `g-wall-design-check`.
- **X-051's two arms:** 0 on every drive (its 6 cases green). `[pipe-mean]`: 8 cases green. `[wall]`: 3 green.
- **v2 against the draft on the 50 keyed builds** (`probes/g-pipe-mean-v2-move.txt`). My prediction was under 1 dB in any band and under 1 % in torque. **MISSED as written:**
  - 30 of 100 rows moved over 1 dB, most in 31.5–63 Hz, up to 3.66 dB. Above 63 Hz, 13 rows moved over 1 dB, at most 1.44.
  - One torque row moved over 1 %: the turbo four at cruise, +1.21 %.
  - The rms level moved within 0.5 dB everywhere.
  - **The measure cannot resolve this.** D's change alone acts only in the first ~16 ms, yet it moves the same rows by as much: 31 rows over 1 dB, up to 3.66 below 63 Hz, and 1.96 above. So a one-second window's octave bands carry about 2 dB of trajectory spread, and what the rest of v2 moves (at most 1.61 dB above 63 Hz, 1.13 % torque) is not told apart from that spread by this probe.
  - The wall mend should lift the highs before a turbine by a fraction of a dB. It is not resolved here either.
- **The default tier on v2:** running (12e).

### 12d. Not done, said

- The intake under boost (section 0, item 5): unchanged, as before.
- VER-F measures the wall by ear. I have not measured it by ear.
- **The readers' reads wait for v2's sha:** X's night, N4's 13 held points, VER-G's ear, VER-F's code read, and D on its lend (D's own form is taken as written).

### 12e. v2 over window (B) (the lead's rulings at 07:06Z and 07:36Z; D's `d-switch-blocks.md`)

v2's filed sum is cut over (B), not over the window's head.
- **The lay:** the window plus the row hold; then (B)'s `h2-opened-parts-v2`, `heat-switch-keeps-v2`, `heat-open-duck-v2` and `heat-angle-glide`, whose `sim` hashes come out 15af241d, 283084f0 and b4435b58, as in P's table; then `g-wall-design-check` with VER-S's two mends; then v2.
- **The valve key:** v2 takes D's `d-valve-laws-b` form, so `valveLaws()` is also `remodel()`'s last line. HEAT's road makes a switch without `configure()`.
- **The new case** (part-1): `boost.model` and `exhaust.model` turned on at 2.048 s in a running truck-15l-six and diesel-v8-truck, played in calls of 64 and of 4096. The same to the bit; RED with two calls (0.131 and 0.168 apart from 2.065 s), as D found.
- **The key-off census over (B):** 255 of 255 the same to the bit against b4435b58.
- **The tier on the window's head** (before the (B) lay): 1148 of 1152, 0 skipped. The reds:
  - `host.sim.bakes`: known.
  - `calibration.boost.rest`: known.
  - `host.sim.cases`: **new**. `first` held at 1503 rpm reads 229.5 N m against N1's 224.7 ± 2 %. It is the torque move at the foot of the boost, N1's pin, not loosened.
  - `exhaust.engine-all`: mine, v2's untagged cases; tagged on the (B) lay.
- **The tier over (B):** running.

### 12f. Open on v2 (owed before it is filed)

- **X's red (the turbo-six-mild pull, shift 2-3's click, +50 % on X's 40 copies).** Reproduced on (B), eight copies: the median excess is 2.41 on (B)'s sim and 2.85 on v2, and the worst step moves from 8.561 to 8.584 s.
  - With the valves on the passes it reads 2.16; with no pipe's mean, 2.61. So it takes both together.
  - It is not the wall's remake by the mean (3.41 without it), nor z's unramped moves (3.58 ramped, the step still at 8.585 s).
  - One copy's trace shows one isolated sample step, 13.6 times its local level, on a signal quieter than (B)'s.
  - **Cause not yet found.** Next: the valve's own counts (ran out, floored, held) at the step.
- **The torque claim "within 1.5 %" DOES NOT HOLD** (VER-F's section 105 and N4's section 67): it was read at one speed, 0.85 of the redline.
  - The flat-plane, floored: +4.6 % at 5000 rpm, +5.8 % at 5900, +2.3 % at 6800, at the same boost.
  - Ten of N4's 13 builds move over 2 % somewhere, mostly at the foot of the boost.
  - `first` at 1503 rpm: +2.1 % (the host case above).
  - **Owed:** the table by build over the whole range, N4's twenty speeds for the 13; and the flat-plane's +5.8 % in a paragraph of its own, with a trace of the port's pressure over the overlap and the trapped residual. True gas, or a second thing counted twice.
- **The surge edge (N4, the lead at 07:38Z): the form moves two builds' surge edges up.** The hot vee goes to 2840 rpm from 2540, and from 2040 to 2584 rpm loses 3.5 to 4.7 %. The flat-plane goes to about 2910 from 2850.
  - Owed with N4: the compressor's flow and pressure ratio over a cycle on the vee at 2600 rpm, with and without the form. Does the mean point move toward the line (through the shaft's speed, or the air the cylinders ask), or does a deeper pulse cross it at the same mean?
  - The owner is asked about the two builds' turbo sizes only after the edge is read again on v2's sum.
- **Sound, by what measure (the lead at 07:33Z).** The form against none (+4.7 to +10.5 dB at 60 to 250 Hz) stands on the one-second window, because it is far over that window's spread.
  - Any move of 1 to 4 dB is claimed only from a window of ten seconds or more held, or from eight starts' mean with the spread beside it.
  - 12c's one-second table claims nothing under about 2 dB.
- **KNOWN, and not mended by the form (VER-F's question, 07:43Z).** The network's joints carry the volume flow on (linear acoustics), not the mass.
  - Where a joint's two pipes differ in density, the mass is not conserved across it. That was already so at every temperature step, and the pipes' means make it so at the pressure steps too.
  - VER-F's figures on the turbo four at full load at 6000 rpm: 0.290 m³/s in the main pipe at 1027 K and 1.38 bar, and 0.290 m³/s in the tail at 727 K and the outside's. That is 0.136 and 0.141 kg/s where the compressor draws 0.185.
  - So a tail's K ½ ρ u² has its right density on a flow about a quarter short: about half the loss. On the window's sim the shape is the same (0.28 and 0.28).

### 12g. Why the form moves two surge edges up (N4 `n4.md` sections 67–68; N3 `n3-surge-pulses.md`; the lead at 08:14Z)

**The form moves two builds' surge edges up: the hot vee's to 2840 rpm from 2540, and the flat-plane's to about 2910 from 2850.** It does so through the pulse and the shaft, not the compressor's mean point.

- **N4 measured it** on the hot vee at 2900 rpm, held floored, read every 64 samples for 2 s:
  - The compressor's mean flow over its knee barely moves: 1.448 without the form, 1.433 with it.
  - Its spread grows: the sd from 0.111 to 0.196, the lowest from 1.23 to 1.05.
  - The pressure before the turbine: sd 31 to 53 kPa.
  - The shaft's ripple: 60 to 103 rad/s.
  - So the pulse crosses the line while the mean does not move. At 3100 rpm the same. The flat-plane at 2960 already stands at the knee on its mean.
- **N3's sources:**
  - A real compressor rides through a dip of a few ms (surge runs at 3 to 30 Hz), and ours does too: the vee stands quiet with dips to 0.86 to 0.89 of the knee.
  - The effect comes by the shaft's ripple from the stronger exhaust pulses. On my clean diff, a shaft four times as heavy puts the vee's edge at 2250 to 2400 rpm.
  - Pulses at a compressor's outlet move the line slightly left (Valencia 2009; a 2023 paper).
  - A simulation of two turbos on a cross-plane V8 (Linköping 2015) has the uneven firing move the edge from about 1000 to 1250 rpm: "such engines require larger margin".
  - N3: "The edge on G's form is believable for the hot vee as built."
- **What follows.** Nothing in the form changes for it. N4 checks the shaft's inertia against real turbos of that size and costs a twin-scroll road on the vee. The owner is asked about the vee's and the flat-plane's sizes only after the edge is read again on v2's sum.
- **Still open, mine (N4's question):** whether the 1.7 times taller pulse before the turbine is the right height. It needs a measured trace of a V8 bank's turbine inlet; asked of N3.

### 12h. THE SUM, cut and NOT FILED (held on the lead's ruling on X's click, 12f)

- **`docs/handoffs/patches/g-wall-design-check-v2.patch`**, sha256 `e0bf0a53a379d8cb1967a3b751bdaee31f3c278bb05d834ef516f8f1b5c44598`: tests only.
  - It carries VER-S's two mends: the bore and the rate beside the length, and the day case tagged part-1.
  - It applies alone on the window's head and on (B).
- **`docs/handoffs/patches/g-pipe-mean-v2.patch`**, sha256 `515d674e518ecc7d0700091bb9841c1ad8ddec6cf666ce9981bfc57053ba08ff`, patch-id `f800050f`.
  - It lays behind the wall check's v2, over (B) (b4435b58): the tree comes out 63426269, `sim` 6e46e0ad.
  - Its tier and censuses are in 12c and 12e.
- **X's click, answered in part** (my message to the lead, sent before 09:18:30Z; read in `g-predictions-24dec.md`): the one-sample front is the form's taller pulse steepening as the simple wave asks. It is not a second count.
  - On turbo-six-mild at full load, the wave into the first primary stands 2.1 to 2.2 times taller over its mean than on (B), at the same P: 140 against 68 kPa at 3000 rpm, 133 against 60 at 4500.
  - The steepening's argument doubles with it: at most 0.62 against 0.29.
  - It is the form's stated aim (c ṁ / A at any pipe pressure) and N4's "1.7 times taller pulse".
  - Open: whether a front that sharp should pass the turbine's node to the tail.

### 12i. v3's candidate, and the pulse's height against a real engine (for the card after v3)

- **v3's candidate:** the pipes' mean followed by a one-pole over one engine cycle. Diff: `probes/g-pipe-mean-v3-cycle-mean.diff.txt`. Its reads, and its misses, are in `g-predictions-24dec.md` (11:22Z to 11:43Z). Its tier over (B) is running.
- **N3's read** (`n3-surge-pulses.md` section 15; `n3-v8-exhaust-pulse.md` section 8): at Ford's own point (2000 rpm, 17 bar), our pulse height accounts for about 14 % of the turbine's work that is still missing against the real engine.
  - Our swing is 0.30 to 0.33 bar (sd) where Ford's is 0.56.
  - Our steepest 15 degrees rise 0.33 bar where Ford's rise 0.76.
  - So the form is on the right side and not yet there. This is not for v3; it is for the card after it.
- **D's look is asked** (through the lead): the block-size and switch cases are the same to the bit at 64, 512 and 4096 calls under v3, whose meter's time moves with rpm.

## 13. PAUSED (12:12:30Z, 1 Jan, by the owner's word through the lead at 12:02): where G stands

**Done and measured (pushed):**
- g-converter-stated v2, the brick's own a and b: `patches/g-converter-stated-v2.patch`, c4e1a0d9. Its null is 305 of 305, and its cases and docs.parameters are green. Its tier is NOT run. v1 (413e5d48) is superseded.
- g-wall-design-check v2: `patches/g-wall-design-check-v2.patch`, e0bf0a53. VER-S: GO.
- g-pipe-mean v2 over (B): `patches/g-pipe-mean-v2.patch`, 515d674e. It is the record, NOT filed; its tier was 1155 of 1158.
- v3's candidate: the pipes' mean by a one-pole over one engine cycle, `probes/g-pipe-mean-v3-cycle-mean.diff.txt`; in my tree at wtB, branch v2cyc, commit 00d4a5c8.
  - Its reads are in `g-predictions-24dec.md`, 11:22Z to 11:43Z.
  - N4: the diesel's shift is mended outright and its lift by half.
  - D: no route that hangs on the block size.

**Stopped, not ended:**
- v3's default tier over (B): stopped at 112 of 1158 on the owner's word.
  - Reds so far: calibration.boost.rest, host.sim.cases and host.sim.bakes (the three known), **listen.sim (NEW, not yet read)** and ui.build (a timeout before, under load).
  - The partial log is kept in my scratch (law/tierV3-partial.txt).

**Written, not built or run:** v3's vacuum case (`PipeMeanTest.cpp` in wtB v2cyc, uncommitted). It floors the rally five and first onto their limiters and holds every collector at or over nought. Predicted at 12:02:32Z: red on v2 and on the candidate, green on (B).

**The exact next step:**
1. Build wtB; run the vacuum case on v2, on the candidate and on (B).
2. Read listen.sim's red on the candidate.
3. Seek the vacuum's cure in the form, not by a clamp.
4. Then the two-cycle meter (predicted at 11:43:58Z), the candidate's tier again, and the converter v2's tier.

**Owed to others:**
- N4: an answer on the told gas temperature (773 to 783 K 160 ms after the fuel stops: read heat.tUse and its smoothing), and v3's sum when it is cut.
- D: the LOW in engine.fm: the "Spec into the Dials" comment now stands over valveLaws(); to move back over readSpec() in v3.
- X: one night on v3's sum.
- VER-G: the thirteen on v3 (the lead passed the diff).
- L: the four builds on v3 when cut.
- N3: a run at its exact Ford point (section 8 of its page).
- (12:13:31Z) The converter's files set right, during the pause: g-converter-stated-v2.patch is f9f0d6cf again (the lead's and N1's); the two-field form is g-converter-stated-v2b-two-fields.patch (c4e1a0d9), the record. See that page's section 10. L's loudness finding (l-gain-census.md) and N3's turbo air balance (n3-turbo-air-balance.md) are read, not acted on.
