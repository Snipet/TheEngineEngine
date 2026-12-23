# N2: the boosted click at the cut on turbo-six-mild / tour: what makes it (a first trace)

23 Dec, from 14:21 UTC (`date -u`). The owner's task through the lead (14:19). Measure and page only; no code.

**Tree.** The tip (sim 5a71fa80). Meter: X's (combo's judge(), tests/sim/combo/Combo.cpp). Reference and row: X's.
"Boost alone" is the combo mask with boost.model on and every other switch off. The copies are kBoundNudges (dT 0,
−0.07, −0.03, +0.03, +0.07 K on 293.15).

**Probe.** A local probe case in tests/sim/combo/ComboTest.cpp (never pushed). It takes X's reference bound and the
same scenario, and prints every window's excess and time. At the cut it also prints the mix's largest one-sample step
and the telemetry about it, at the scenario's blocks (10.7 ms) or 16-sample blocks (0.33 ms). Scratch copies of
sim/, each with one line changed, were run through TEE_SIM_DIR. None of them is a proposal.

## 1. What and where (measured)

**The event.** In tour, "cut" means ecu.flags 2|4|8 or engine.flags 2 (Combo.cpp:705). The window that reads high is
the **overrun fuel cut after the lift**. The ECU (model 0) sets it 0.12 s after the pedal falls under 0.02
(sim/ecu/ecu.fm:262-266), whatever the boost. It is not a shift. The tour has no gearchange.

**The number.** With boost alone, the worst cut window is at **9.7684 s on four of five copies**: excess 2.66, 3.48,
3.44, 2.94. The fifth copy (+0.03 K) has none there; its worst is 1.76 at 10.21 s. With every switch off, the same cut
starts in the same block (engine.flags 2 by 9.778 s), but its worst windows lie elsewhere (9.27 to 9.51 s and 10.3 to
10.8 s) at 1.29 to 1.83. **So the step at 9.768 s belongs to the boost model.**

**The step.** A true one-sample discontinuity. At 9.76835 s (±0.1 ms by copy) the mix jumps from about −0.15 to
+0.5 to 0.8 between two consecutive samples: 0.53, 0.72, 0.64, 0.61 by copy. Every firing pulse in the same window
steps 0.05 to 0.14.

**At that moment, with boost alone** (16-sample blocks), all smooth through the step:
- throttle 0.005, closing;
- charge pipe 94.6 kPa g, blow-off valve fully open (opened at 9.64 s);
- manifold 70 kPa a (39 kPa a with every switch off);
- turbine collector 185 to 188 kPa above the outside (tel.exhaust.pTurbine, a smoothed mean over the air);
- gate 0.80, rising;
- shaft 16,300 rad/s;
- spark about 20°, no knock;
- exhaust bang energy and flame both 0.

engine.flags turns to 2 (fuel cut) in the block ending 9.7700 s, so the step falls within about 1 ms of the cut's
onset.

## 2. What it is not (each a scratch sim or a dial, one at a time, five copies)

| changed | the 9.768 s window, by copy | read |
|---|---|---|
| `sound.intake` 0 | identical (2.66, 3.48, 3.44, 2.94) | not the intake mouth |
| `sound.mechanical` 0 | identical | not the valvetrain, block or combustion noise |
| `ecu.pops` 0 | identical (ECU model 0 fixes pops at 0.3, engine.fm:349, so this dial does nothing here) | (no test) |
| the machine's own voice silenced (`turbo = 0`, boost.fm:205) | 2.67, 3.46, 3.44, 2.94 | **not the turbo's sounds** (blow-off, whistle, rush, bang) |
| the injector tick silenced (engine.fm:1931) | identical | not the injectors stopping |
| the header walls silenced (listen.mix's shells) | identical | not the walls |
| **the tailpipe signal silenced** (listen.mix's exh.outL/R) | **gone: worst cut 1.22 to 1.59 on every copy** | **it is in the exhaust's tail signal** |
| the overrun cut disabled (ecu.fm:264) | no cut windows; one copy steps 2.28 at 9.7699 s in the lift's window | the cut makes it likely, but it is not only the cut |
| the orifice law made smooth (analytic ψ, gas.fm boostPsiT) | 1.65, 1.38, 2.07, and **3.73 at 9.7685** on +0.03 K | inconclusive: the law moves the whole trajectory |

## 2b. The exhaust network's own switches and the turbine's housing (measured, 15:2x to 15:5x UTC)

On G's list (15:20):
- **Wall switches and filter-order turns.** IE-X's counters (iex-click-counter.diff and -order.diff, in scratch sims)
  read in tel.engine.latched and .hysteresis. Neither moves from 9.7660 to 9.7703 s on any copy (6 and 8; 6000 and 0
  throughout). So it is **not a wall switching, nor a filter's order turning**.
- **The turbine's housing** (exported in a scratch sim at 16-sample blocks): temperature 604.6 to 608.9 K, pressure
  244 → 231 → 238 kPa, nozzle flow 0.434 → 0.412 → 0.424 kg/s, gate 0.794 to 0.804. All smooth through the step.
  The downpipe's end runs forward (q > 0), so its reverse branch is not reached.
- **The pipes' steepening** (duct.fm:453 and :538, `steep > 0`: each written sample of an outgoing wave given its own
  delay by its pressure, so a strong pulse's front steepens) turned off in a scratch sim. The 9.768 s windows by copy:

  | copy | as is | steepening off |
  |---|---|---|
  | 0 | 2.66 | none at 9.77 s (worst 1.48) |
  | −0.07 | 3.48 | 2.26 |
  | −0.03 | 3.44 | 2.15 |
  | +0.03 | (no window) | (none) |
  | +0.07 | 2.94 | none at 9.77 s (worst 1.47) |

  What remains, 2.15 to 2.26, sits inside the all-off reference's own range (2.02 to 2.54).

**Which pipe** (15:3x UTC; steepening off by group, slots.fm: the headers :1104/:1108/:1118, the collectors' pipes
:1163, the main pipe after the turbine :1206). The 9.77 s windows by copy (0, −0.07, −0.03, +0.03, +0.07 K); as is:
2.66 / 3.48 / 3.44 / none / 2.94.

| steepening off in | the 9.77 s windows |
|---|---|
| the headers | none / none / 3.02 / none / 1.76 |
| the collectors' pipes | none / 2.03 / 3.32 / none / 3.36 |
| the main pipe (after the turbine) | 3.11 / 2.35 / 2.83 / 2.12 / 3.12 |
| all three | none / 2.26 / 2.15 / none / none |

**Read:** the front is made in the pipes **before the turbine**, mostly the headers and in part the collectors' pipes.
The main pipe after it does not carry it: with it off the step stays, and appears on a copy that had none. No single
group removes it on every copy. Each change also moves the trajectory, so a figure by copy is one draw, not a law.
G (15:26): Duct::write caps each sample's delay at `fmaxf(dPrevF - 0.5f, 2)`, so a front "as steep as the sampling
allows without folding" is one sample wide. That is the design's limit, and the boosted pulse at the cut reaches it.

## 3. Read so far

- **What it is.** The step is in the **tailpipe's radiated signal**, only with the boost model on, at the overrun cut's
  onset. None of the turbo's own voices makes it, and nothing in the charge path steps.
- **Is it a sound a boosted engine makes?** A blow-off valve venting does have one, but that is the vent's voice,
  ruled out above. A one-sample jump in the tail's signal is a **corner**: a decision or a non-smooth law taking
  effect in one sample. It is the same family as the week's wall switch and open end.
- **Named, in large part (measured):** the boost model's excess at the cut is a **steepened front in the exhaust's
  steepening pipes**. With steepening off it falls to the engine's own level on every copy. With the boost model on,
  the pulses at the cut's onset are stronger: the manifold stands at 70 kPa against 39 kPa unboosted, and the housing
  at 230 to 240 kPa. The pipes' law steepens such a pulse into a near-shock, whose front arrives at the tail as a step
  within one sample. Which pipe (the headers before the turbine, or the downpipe and the main pipe after it) is not yet
  split. Earlier suspects, kept for the record:
  - (a) the first unfired cylinder's cold, dense gas reaching the turbine's housing, whose nozzle flow (∝ 1/√T) or
    the pipes' impedance from the gas's temperature then changes at once;
  - (b) a kink in a flow law (the nozzle's or gate's ψ table, or the exhaust network's), reached at that pressure
    ratio, which a tail radiating dq/dt turns into a step.

  §2b rules out the housing's side for (a). The steepening measure answers most of it.
- **Is it a sound?** A finite-amplitude pulse does steepen in a real pipe, and a blowdown's crack is real. But a front
  sharp to one sample at the tail, after a muffler and a converter, is the law's limit, not the pipe's: a real front
  is broadened by dissipation and spreads through the silencer's volumes. That is a judgement, to be sourced before
  any mend. The law that decides overtaking arrivals (duct.fm:111-114: "none may arrive ... between the last two
  arrivals") is where a front becomes a step.

## 4. Breadth, and the limiter's figure (partly measured)

- The limiter on X's boost-alone reference: **4.62 is its bound**, copyBound = 2 × its lowest, 2.31. It is not a
  reading. The readings are 2.31 to 2.61.
- **The combo harness's four boosted builds** (15:4x UTC, sim 5a71fa80, X's meter). Boost alone against every switch
  off, tour, five copies each. Each figure is a copy's worst window, copies in the order +0.00, +0.03, +0.07, −0.03,
  −0.07 K:

  | build | cut, boost alone | cut, all off | limiter, boost alone | limiter, all off |
  |---|---|---|---|---|
  | turbo-six-mild | 2.66 1.76 2.94 3.44 3.48 | 1.83 1.68 1.63 1.36 1.59 | 2.43 2.61 2.31 2.50 2.48 | 2.40 2.77 2.54 2.58 2.43 |
  | turbo-six | 2.01 1.97 1.56 1.78 1.56 | 1.54 1.58 1.57 1.90 1.65 | 2.01 1.94 1.89 2.32 1.90 | 2.20 2.24 2.09 2.04 2.15 |
  | turbo-v8-dual | 1.83 1.95 2.11 1.56 2.13 | 1.56 1.46 1.75 1.70 1.91 | 2.42 2.20 2.16 1.94 2.35 | 3.02 2.94 2.41 2.87 2.64 |
  | large-diesel | 1.75 1.38 1.49 1.48 1.68 | 1.58 1.74 1.37 1.49 1.50 | 1.96 1.37 1.71 1.69 1.68 | 1.22 1.78 1.91 1.50 1.51 |

  **Read:**
  - **The excess at the cut is turbo-six-mild's**, about +1.5 over its own all-off. The other three are within about
    0.3 of theirs.
  - **At the limiter the boost model adds nothing on any of the four**, and lowers it on the twin-turbo V8.
  - **Why that build (measured, 15:4x UTC):** one run per size, turbo-six-mild, boost alone, five copies, with
    `boost.size` moved. Collector, manifold and boost are read at 9.765 s, just before the cut; the excess is the cut's
    worst window by copy.

    | boost.size | collector (above outside) | manifold | boost | the cut's worst windows |
    |---|---|---|---|---|
    | 0.5 (as built) | 185 to 188 kPa | 76 to 78 kPa a | 87 to 88 kPa | 2.66 1.76 2.94 3.44 3.48 |
    | 0.75 | 109 to 110 | 57 to 58 | 71 | 1.39 1.79 1.55 1.87 1.34 |
    | 1.0 | 55 to 57 | 40 | 35 to 37 | 1.60 1.81 1.62 1.50 1.35 |
    | 1.5 | 18 to 20 | 31 to 32 | 10 to 11 | 1.68 1.37 1.69 1.63 1.75 |

    The click is the undersized turbo's. At size 0.5 the collectors stand at 185 kPa over the air as the cut comes, so
    the headers' pulses run into that and steepen to the limit. At 0.75 (110 kPa) it is already gone, back inside the
    all-off spread. The threshold lies between 110 and 185 kPa of collector pressure on this build; not narrowed.
- **The 14 boosted archetypes** (16:xx UTC; the lead's ask). Each build is run as built and with `boost.model` 0,
  tour and pull, five copies (kBoundNudges). The excess is X's meter (judge(), against the corpus reference). A scratch
  sim counts the exhaust pipes' samples at the one-sample limit: duct.fm's `df` held at `dPrevF − 0.5`, summed over
  the builder network into tel.engine.hysteresis. Probe: scratchpad/cut/n2corpus-probe.patch; the run's lines are in
  scratchpad/cut/census/all.txt.

  | build | tour cut, boost on | tour cut, off | pull cut, on | pull cut, off | pull worst (any event), on | off | samples at the limit a second, tour, on / off | at the worst cut (±50 ms), on / off |
  |---|---|---|---|---|---|---|---|---|
  | boxer-four-turbo-unequal | 1.12-1.49 | 1.14-1.44 | 1.35-1.61 | 1.46-1.73 | 1.47-1.61 | 1.68-2.04 | 20k / 42k | 7106 / 7179 |
  | diesel-20-common-rail | 1.20-1.51 | 1.42-1.88 | 1.29-1.46 | 1.32-1.53 | 1.43-1.55 | 2.82-3.88 | 10k / 51k | 2130 / 8229 |
  | flat-plane-v8-39-twin-turbo | 1.30-2.25 | 1.32-1.68 | 1.11-1.29 | 1.32-1.68 | 3.07-3.18 | 2.01-2.28 | 39k / 137k | 11072 / 17623 |
  | inline-five-turbo-rally | 1.51-1.87 | 1.13-1.63 | 1.71-2.60 | 1.41-1.74 | 2.24-3.33 | 1.66-1.92 | 41k / 94k | 6778 / 12717 |
  | kei-660-triple-turbo | 1.13-1.35 | 1.57-1.75 | 1.52-1.98 | 1.26-1.43 | 1.82-2.19 | 1.66-2.34 | 24k / 52k | 5996 / 8326 |
  | pickup-diesel-67-inline-six | 1.24-5.67 | 1.37-1.46 | 1.07-1.40 | 1.25-1.44 | 1.63-2.00 | 1.71-2.26 | 13k / 51k | 601 / 6264 |
  | rotary-twin-13 | 1.13-1.51 | 1.15-1.45 | 1.60-1.85 | 1.42-1.72 | 1.70-1.88 | 1.52-1.76 | 80k / 123k | 15987 / 22643 |
  | straight-six-twin-turbo-30 | 1.28-1.70 | 1.44-1.52 | 1.29-1.71 | 1.21-1.48 | 1.53-2.14 | 2.09-2.33 | 27k / 99k | 9528 / 25201 |
  | supercharged-v8-62 | 1.44-1.75 | 1.44-1.74 | 1.18-1.81 | 1.46-2.03 | 2.55-3.66 | 2.03-2.70 | 137k / 146k | 21118 / 16324 |
  | three-cylinder-10-turbo | 1.42-1.78 | 1.25-1.79 | 1.41-1.66 | 1.38-1.66 | 1.52-2.31 | 1.79-2.13 | 17k / 41k | 5142 / 6164 |
  | tractor-15-inline-six | 1.21-1.48 | 1.23-2.05 | 1.29-1.78 | 1.10-1.15 | 1.29-1.78 | 1.56-1.98 | 9k / 56k | 205 / 9345 |
  | turbo-four-20-gdi | 1.39-1.65 | 1.35-1.69 | 1.44-1.72 | 1.25-1.62 | 1.55-1.72 | 1.55-2.67 | 21k / 50k | 4964 / 10874 |
  | twin-turbo-hot-vee-v8-40 | 1.29-2.11 | 1.55-1.76 | 1.16-1.40 | 1.29-1.52 | 3.01-4.17 | 1.93-2.13 | 41k / 117k | 14749 / 15148 |
  | v6-35-twin-turbo-pickup | 1.32-1.72 | 1.38-1.90 | 1.50-1.81 | 1.46-1.64 | 3.45-3.88 | 1.86-2.13 | 27k / 83k | 10362 / 19836 |

  **Read (measured):**
  - **The cut's excess with boost is not a fleet trait.** On 12 of the 14 the boosted cut lies within or under its
    unboosted spread. The exceptions:
    - the **pickup diesel's tour cut**, 5.54 and 5.67 at 10.96 s on two copies and 1.98 to 2.11 on two more, against
      1.37 to 1.46 unboosted;
    - the **twin-turbo V8s'**, up to 2.25 and 2.11 against 1.68 and 1.76.

    The pickup's is not traced. Its pipes are seldom at the limit at that cut (601 samples within ±50 ms, against
    6,264 unboosted), so it may be another mechanism: its VGT, or the idle surge's family (n2-idle-surge.md).
  - **Other boosted rises the census shows**, not the owner's question and recorded for the lead. In the pull, the
    hot-vee V8 and the V6 pickup read 3.0 to 4.2 at their **start** on every copy (1.9 to 2.1 unboosted). The
    flat-plane twin-turbo V8 reads 3.07 to 3.18 at its **limiter** (2.0 to 2.3). The rally five is mixed (2.2 to 3.3,
    against 1.7 to 1.9).
  - **For G's mend: the limit is reached all the time, on every build, more without boost than with it.** In a tour
    the pipes spend 9,000 to 137,000 samples a second at the limit as built, and 41,000 to 146,000 with boost off.
    The turbine smooths the pulses it passes, so the boosted builds have fewer; the supercharged V8, which has no
    turbine, is the same either way. Summed over some 10 to 30 pipes, that is a few per cent of every pipe's samples.
    So a least rise at the limit changes every exhaust's sound, not only the clicks. Its effect on the clicks can be
    predicted only from the few fronts that arrive at a tail as a step; this count does not single those out.

## 5. The mend

The line is in G's file (sim/exhaust/duct.fm, the steepening at :453 and :538), so the mend is G's to write, and mine
to measure on the boosted builds. Candidates, none measured:
- give a steepened front a physical thickness, a few samples, so a shock arrives as a fast ramp, not a step;
- or limit the steepening a pipe applies past a silencer.

Next, before any mend: split the pipes (the headers, the downpipe and the main pipe), and the breadth (§4) on the
shipped boosted builds. The rule it will follow is the lead's: keep the event's sound if it is one;
give a decision a physical opening time; make a law smooth where it has a corner. It is a simulator change for a
window after the fourth, with its census, the nightly entries that build the simulator, the window's listening check,
and X's like-for-like references drawn again after it.

## 6. (a) Is the collector's pressure at the cut right? (the lead, 16:00; measured 16:0x to 16:2x UTC)

**The 185 kPa is a meter, not the instant.** tel.exhaust.pTurbine is the collectors' mean smoothed over some 0.2 s
(slots.fm:167, :2032). The housing itself, exported per block in a scratch sim (turbo-six-mild, boost alone, copy
−0.07 K):

| t (s) | throttle | engine (rad/s) | housing (kPa abs) | nozzle + gate out (kg/s) | gate | charge pipe (kPa g) | collector mean (kPa g) |
|---|---|---|---|---|---|---|---|
| 9.500 | 0.49 | 313 | 205 | 0.11 | 0 | 6 | 19 |
| 9.600 | 0.50 | 515 | 364 | 0.19 | 0 | 31 | 85 |
| 9.640 | 0.34 (the lift) | 575 | 389 | 0.21 | 0 | 53 | 118 |
| 9.700 | 0.04 | 554 | **400** | 0.30 | 0.17 | 79 | 171 |
| 9.765 (the cut) | 0.005 | 490 | 240 | 0.43 | 0.80 | 95 | 186 |
| 9.800 | 0.002 | 458 | 134 | 0.20 | 0.79 | 88 | 172 |
| 9.850 | 0 | 411 | 89 | ~0 | 0.32 | 59 | 131 |

**Read:**
- In the tour's free rev at half throttle (to 5500 rpm), the half-size turbine (`boost.size` 0.5) holds its housing at
  **4.0 bar absolute, 3 bar over the air**, with the gate shut. The boost is still under its target, so the loop keeps
  the gate shut.
- The gate opens only after the lift (0.17 at 9.70 s, 0.80 at the cut). The headers then fire their last pulses into a
  housing still at 2.4 to 4 bar as it empties. Those are the pulses that steepen to the limit (§2b).
- **What holds the gate shut against 3 bar** is the actuator's force balance (machine.fm:1369-1376). The exhaust's push
  on the poppet counts as `kFace` = **0.03** of the housing's gauge pressure: 9 kPa against the spring's 70 kPa at
  3 bar. The file calls 0.03 "judgement"; it is not sourced.
- A real swing-valve gate's push is the valve's face area over the actuator diaphragm's effective area, with their
  levers. **Recalled, not sourced:** some 0.1 to 0.3, not 0.03. A source is being looked for (a background reader, sources
  opened and read).

**The test, scratch sims with `kFace` moved** (five copies each; the cut's worst window by copy):

| kFace | cut, worst by copy | housing's peak (kPa abs) | gate at 9.66 s | charge pipe's peak (kPa g) |
|---|---|---|---|---|
| 0.03 (as shipped) | 2.66 1.76 2.94 3.44 3.48 | 408 | 0.00 | 94 |
| 0.1 | 1.71 2.09 2.15 2.44 1.72 | 431 | 0.25 | 81 |
| 0.2 | 1.66 1.53 1.71 1.61 1.50 | 386 | 0.67 | 64 |

**Answer to (a), measured as far as it goes:**
- The pressure is an undersized turbine's, held up by a gate that its own exhaust cannot push open: a judgement of 0.03
  where geometry suggests several times more.
- With a poppet push of 0.2 the gate cracks during the free rev, and the click is gone (1.50 to 1.71, inside the
  all-off spread) with the steepening left alone.
- The housing's peak hardly moves (386 against 408 kPa). What changes is that the gate is open as the cut comes, not
  opening through it.

**So the mend is likely mine and small:** `kFace` from a sourced geometry, sim/boost/machine.fm:647. It is not a
blanket change to the steepening. Before it is proposed:
- the source for the area ratio;
- the census on every wastegated build, since the push holds or lets go boost everywhere (gate creep, boost at high
  speed);
- the gate-loop page's held swings read again;
- the bake check.

It is a window after the fourth. **Not measured:** what 0.2 does to the other builds' boost and torque.

**The source looked for** (a reader, sources opened and read, 16:1x UTC; texts in scratchpad/dl4/):
- **No published k for an OEM internal gate was found.** No source gives the seat, the diaphragm's effective area and
  both levers for one turbo.
- **The force balance's form is sourced:** GM, US 9,835,094 B2, eqs. 72 to 76. The drop across the valve,
  (p_em − p_turbine-out) × A_wg, "tends to push it open", scaled by the levers r_valve / r_actuator, against
  (p_act − p_baro) × A_act. So k = (A_seat / A_diaphragm) × (r_valve / r_act), on the drop across the valve. The
  model's `house.p − pOut` is close to that drop.
- **Dimensions read:**
  - BorgWarner EFR training guide pp. 25-26: internal gate ports of 31 and 36 mm. P. 30: a soft spring's gate "will
    blow open when exposed to turbine inlet pressures prior to when it is commanded".
  - A Scania gate assumed at 20 mm with a 1:1 lever: Edling Huvén, KTH MSc 2010:81, pp. 21-22.
  - Aftermarket internal actuators of 57 and 76 mm outer diameter: Turbosmart vIWG sheet.
- **The bracket, as the reader's arithmetic, not a published figure:** at a 1:1 lever, k = (seat / diaphragm)² is about
  0.07 to 0.40. A 2.0 L-class gate (25 mm seat, 60 mm effective diaphragm) gives about 0.17.
- **So the model's 0.03 lies under the whole bracket,** and 0.2 sits inside it. The value to ship still wants one OEM
  gate's measured geometry, or the build's own seat and actuator sizes as fields (a spec change, the lead's to place).

## 7. (b) The pickup diesel's tour cut, 5.54 and 5.67 (measured 16:2x to 16:4x UTC)

Corpus route, pickup-diesel-67-inline-six, tour, as built. A local probe case (n2 corpus trace) prints each cut window
with the mix's largest one-sample step in it.

- **The event:** the key-off's fuel cut at the tour's end, at idle (10.96 to 10.99 s, 84 rad/s). Not an overrun cut.
- **The step is small:** 0.0028 to 0.0041 of full scale, against 0.53 to 0.72 on the mild six. The idle before it is
  very quiet: rms 0.016 and peak 0.04 over the 0.25 s before. The excess is a ratio to the step's neighbouring firing
  periods, so a quiet idle makes a small step read large.

| changed (scratch sim or dial) | the key-off window, copies −0.03 / +0.03 K |
|---|---|
| as built | 5.67 / 5.54 |
| the tailpipe signal silenced | 8.52 (+0.03): not the tail |
| the machine's voice silenced (turbo = 0) | 5.27 / 5.27: not the turbo's sounds |
| `sound.intake` 0 | 5.58 / 5.49: not the intake |
| `sound.mechanical` 0 | 5.13 / 5.15; the step halves (0.0014) |
| steepening off | 3.12 (−0.03) |
| vanes fixed (`boost.vanes` 0) | 2.97 / 2.75; 2.91 and 2.96 on two more copies |
| **the combustion's source silenced** (listen.mix's ex.comb) | **gone**: worst cut windows 1.30 to 1.75 |
| boost.model 0 | no window over 1.5 (1.37 to 1.46, §4) |

**Read (measured):**
- The 5.6 is the **diesel's combustion clatter** (ex.comb: sim/sound/extras.fm's modes, triggered at engine.fm:1460-1466)
  at the key-off. Its last clicks stand alone as the fuel stops.
- They stand out with boost because the boosted idle's exhaust is 22 dB quieter (the shut vanes, diesel-idle.md §7):
  with the vanes fixed, the same clicks read 2.75 to 2.97.
- So the figure is not a corner of the boost model. It is a real source's last click over an idle the vanes make too
  quiet.
- **The mend that touches it is the idle vane floor** (mine, diesel-idle.md §7, candidate (a)), which raises the
  idle's own level. Whether the clatter's click is too sharp at its onset is the sound owner's to read; it is not
  traced here.

## 8. (c) The boosted starts, and the flat-plane twin-turbo V8's limiter (measured 16:4x to 17:0x UTC)

Corpus route, pull, copies −0.03 and +0.03 K. Probe: scratchpad/cut/n2ctrace-probe.patch.

**The starts: the hot-vee V8 and the V6 pickup, 3.0 to 4.2 on every copy.**
- **The window is the same on every copy:** 3.0408 s (hot-vee) and 3.0431 s (V6). That is 40 ms after the pull's
  paddle shift into first, whose own clutch pulls away (Combo.cpp:217-219). So it is scripted, not a coin.
- **The step is tiny:** 0.0007 to 0.0009 of full scale. It reads large over a boosted idle with rms 0.018 to 0.020.
  With `boost.model` 0 the idle's rms is 0.077 to 0.088, and that start's worst window is another moment, at 1.80 to
  1.97.
- **Elimination on the hot-vee:**
  - the combustion, the turbo's voices, the mechanical dial, the intake dial, the walls, the starter and the crank
    torque's input all leave it at 3.62 to 3.64;
  - the tailpipe's signal silenced raises it to 39 (the masking goes);
  - **the road source silenced (listen.mix's `rd`) removes it: 1.30.**
- **Read (measured):** it is the **tyres' onset as the car pulls away**, a small step, standing alone because the
  boosted idle is four times quieter than the same build's on the reference boost. Not a boost-model corner. Why the
  boosted idle is that quiet on these petrol twin-turbos is not traced. The fixed-gate turbines muffle 0.5 to 5 dB
  (diesel-idle.md §7), less than this; the comparison here is against boost model 0, not against no turbo at all.

**The flat-plane twin-turbo V8's limiter: 3.07 to 3.18 against 2.0 to 2.3 unboosted.**

| changed | the limiter's worst window by copy |
|---|---|
| as built | 3.16 at 6.307 s (step 0.17) |
| boost.model 0 | 2.28 (step 0.15 to 0.20) |
| the tailpipe's signal silenced | 1.78 to 1.80 |
| steepening off | 2.78 to 3.05 |
| the turbo's voices silenced | 3.21 |
| the combustion source silenced | 3.16 |

**Read:** it is in the tailpipe's signal, at the limiter's own fuel cuts. The steps are large (0.16 to 0.23 of full
scale), but **it is not the steepening, the turbo's voices or the combustion source.** Not named yet: what makes a
limiter's cut a sharper corner with the turbines in the exhaust. A rev limiter's cutting is a sound such an engine
makes, so this may be its sound, a little sharper. Time-boxed, as the lead allows; it is the next trace if it is
wanted.


## 9. The boosted idle's level (the lead, 16:17; measured 16:2x to 16:4x UTC)

**A correction first.** §8's "rms 0.019 against 0.08" compared the boosted start's idle with the unboosted run's level
before ITS worst window: 3.8 to 4.0 s, pulling away under load. That is not the same moment. At the same stretch
(2.60 to 2.95 s, the pull's idle before the paddle shift, copy −0.03 K):

| build | as built | boost.model 0 | difference |
|---|---|---|---|
| twin-turbo-hot-vee-v8-40 | −34.4 dB (0.0190) | −32.0 dB (0.0252) | 2.4 dB |
| v6-35-twin-turbo-pickup | −34.3 dB (0.0194) | −33.0 dB (0.0224) | 1.3 dB |
| pickup-diesel-67-inline-six | −47.3 dB (0.0043) | −32.6 dB (0.0235) | **14.7 dB** |

So **the petrol twin-turbos do not idle "four times, 12 dB" quieter**: 1.3 to 2.4 dB. That figure was mine and it was
wrong. The starts' figure of §8 still stands: a step of 0.0008 is small against any of these levels. The diesel's is
the real one.

**Breadth, a warm idle** (p-idle-warm, 8 to 14 s, tee-validate). The machine as built, against the same build with
`boost.model` Reference (the "as built" column of a content copy with only that field moved). Mix rms and the
tailpipe source, in dB:

| build | mix rms, machine (dB) | mix rms, reference boost (dB) | Δ (dB) | tail, machine | tail, reference | Δ tail |
|---|---|---|---|---|---|---|
| boxer-four-turbo-unequal | -35.1 | -34.4 | -0.7 | -21.5 | -20.4 | -1.2 |
| diesel-20-common-rail | -43.5 | -36.4 | -7.1 | -42.3 | -22.7 | -19.5 |
| flat-plane-v8-39-twin-turbo | -27.7 | -25.8 | -1.9 | -13.0 | -10.1 | -2.9 |
| inline-five-turbo-rally | -30.7 | -30.3 | -0.5 | -13.5 | -12.9 | -0.5 |
| kei-660-triple-turbo | -44.8 | -43.2 | -1.6 | -34.1 | -32.5 | -1.6 |
| pickup-diesel-67-inline-six | -42.7 | -31.2 | -11.5 | -47.6 | -13.6 | -34.0 |
| rotary-twin-13 | -42.3 | -39.8 | -2.5 | -31.4 | -27.2 | -4.2 |
| straight-six-twin-turbo-30 | -36.4 | -33.4 | -3.0 | -26.5 | -21.4 | -5.1 |
| supercharged-v8-62 | -30.7 | -32.4 | +1.7 | -17.0 | -17.0 | -0.0 |
| three-cylinder-10-turbo | -40.4 | -39.5 | -0.9 | -30.3 | -28.8 | -1.5 |
| tractor-15-inline-six | -44.3 | -26.0 | -18.3 | -35.2 | -5.8 | -29.4 |
| turbo-four-20-gdi | -36.8 | -34.3 | -2.5 | -23.6 | -19.4 | -4.2 |
| twin-turbo-hot-vee-v8-40 | -35.6 | -33.1 | -2.5 | -24.2 | -19.7 | -4.5 |
| v6-35-twin-turbo-pickup | -35.0 | -33.9 | -1.1 | -23.2 | -21.5 | -1.7 |

**Read (measured):**
- **On every petrol turbo build the machine idles 0.5 to 3.0 dB under the reference boost in the mix**, 0.5 to 5.1 dB
  at the tailpipe. The supercharged V8 is 1.7 dB louder (no turbine).
- **The diesels are the outliers, all three of them, every one with variable vanes:**
  - the 2.0 CR: 7.1 dB in the mix, 19.5 at the tail;
  - the tractor: 18.3 and 29.4;
  - **the pickup: 11.5 and 34.0.** In the pull's start it is 14.7 dB.

**Where the level goes (measured before, diesel-idle.md §7, now in this light):**
- The diesels' vanes stand at their floor at idle: 0.195, which is the spec's `vaneMin` 0.3 times 0.65,
  machine.fm:600, my commit 7b69e964 of 25 Nov.
- With the vanes fixed open, the tailpipe gets back 12.5 to 22.5 dB.
- The fixed turbine takes the remaining 5 to 11.5 dB; the petrols' take 0.5 to 5. The pipes after the turbine are the
  same in every case.
- So the element that takes the level is **the shut vanes**.

**What a real one does (sourced, read in full; Tiikoja, TalTech PhD 2014 with SAE 2011-01-1525, diesel-idle.md §7):**
a turbine's downstream transmission loss at 100 to 400 Hz is
- 1 to 3 dB with no flow;
- 5 to 8 dB with the vanes half to fully open, at 0.05 kg/s;
- 11 to 13 dB with them shut, at 0.021 kg/s and about 100,000 rpm.

Nothing was measured under 100 Hz or at a true idle.
- The petrols' 0.5 to 5 dB lies inside the measured range.
- The diesels' 19.5 to 34 dB at the tail lies above anything measured, even with shut vanes.

**What would mend it, and whose:** the vanes' position at idle, which is mine.
- Today the boost loop shuts them to the floor whenever the boost is under its target, and at idle it always is.
- Candidates:
  - a target of no boost at idle, so the loop asks for nothing and the vanes stand open by their actuator's rest;
  - or a vane floor scheduled by load.
- Whether real VGT calibrations hold the vanes shut at idle, and how far, is **unsourced**. Some do for EGR and
  warm-up. It wants a source before the floor's value is chosen.
- It moves the diesels' boost at idle and their spool from idle. A baked value: the boost at the bake's low points.
- **It is the same family as the gate's push (§6) and the gate loop (n2-boost-hunt.md): one page, "the gate"**, which
  carries all three, with one census, in or after P's "bake made steady" window, as ruled for §6.

**As the owner would hear it, today:** the pickup diesel, as shipped with its boost machine, idles at −42.7 dB rms on
a warm idle. The same engine on the reference boost reads −31.2 dB, and with its vanes fixed open −38.0 dB. The other
diesels as built read −43.5 (the 2.0 CR) and −44.3 (the tractor). Since when: the floor's value since 7b69e964
(25 Nov); the diesels on the machine since their archetypes took boost.model Machine (not traced to its commit here).
