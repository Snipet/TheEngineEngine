# X-051 under g-pipe-mean: what the row counts, and the 27 Nov gate (X, by reading)

Written by X after a `date -u` read of 05:27:32, 1 Jan. It answers the lead's 04:54 and 05:06 and G's 05:08. This is
a reading only: no run of mine stands behind it. The figures are G's, from docs/handoffs/probes/g-face-law-on-my-form.txt
(3b05942b), and from docs/plan/x051-valve-solve.md on main.

## 1. What X-051 was opened for, and whether a count at rest measured it

- **The fault it was named for.** It was filed from combo's click rows (STATUS, 26 Nov): "the exhaust valve's flow
  solve does not converge on a first pulse into emptied pipes: the click after a cut".
  - The three fixed passes oscillate across the choke ratio, so the returned flow jumps between the open branch and
    the choked one from sample to sample: 29 jumps of more than 0.2 m^3/s in 10 ms.
  - The rows it cures are X-043 and X-049. It was widened on 26 Nov to the same chatter in steady running (the turbo
    six's 1st gear under load).
  - **Its instrument is the chatter counter**: a returned flow q g reversing twice running by more than a quarter of
    its size and 0.15 m^3/s.
- **The floored count was never X-051's fault.** G's design page added it as a separate question: "a counter of
  floored solves goes beside the chatter counter, so its rate is known before anyone designs for it".
  - The question it guards is the linear wave beyond its range: 101325 + 2 b under zero.
  - G's page says so outright: "the chatter is the solve's, not the floor's" (2 of 9 jumps on a floored sample).
- **So the count at rest measured something near the fault, not the fault.** It reads `faceP(outside + 2b)`: the
  pipe with nothing flowing, which is the solve's start.
  - The concern that count was meant to flag ("a converged root there is converged to the clamp, not to the gas")
    lives at the root, not at the start.
  - A start under the floor says nothing about where the root lands. G's PORT lines under the law show this: at rest
    the ports read 0.30 to 0.52 of their mean; with the flow, 0.48 to 0.72.

**My word on G's question (1): yes.** What X-051 means to count is a root the gas does not make. Read it at the root,
`faceP(pl + z g q)`, at the point the solve returns (each sample's converged root; into the cylinder, pl - z g qi).
Two kinds must be told apart:
- **A root at the 1000 Pa guard** is the clamp's, not the gas's. It is red at any count above 0.
  - Under N4's law G says this is 0 by construction. If so, it is a tripwire on the law's code, not a test of the gas.
  - It is kept, but it is not the row's test.
- **A root under the knee (pl < 0.5 pOut)** was, under form K, a numerical tail. Under N4's law it is the simple
  wave's own relation: the gas in its deep-rarefaction regime, not a fault.
  - It is counted and said, never red by itself.

## 2. The row restated, so that it tests the gas and is not green by construction

- **What it reads:** the face pressure at the converged root, `faceP(pl + z g q)`, over each cylinder's exhaust-open
  period.
  - The worst cylinder's lowest over that cylinder's cycle mean, in steady running at the builds' full-load points
    (G's PORT lines: peak-torque speed, converged).
  - It is read with the flow, as a transducer at the port sees it. It is never read at rest.
- **The bound: from real engines, not from our forms.** N3's measured troughs are 0.58 to 0.82 of mean, from N3's
  two sources (g-predictions-24dec.md).
  - Three cautions on using them. First: main's own form (pristine) already reads 0.55 to 0.73 at load
    (g-card-rarefaction-bound.md), so 0.58 as a red line would turn main itself red.
    Second, they are transducer traces; a transducer's band shallows a trough, so a real trough is at or below what
    was measured. Third, they are of particular engines, not of every layout we build.
  - My ruling on the bound:
    - **Red** where a build's reading is under the measured trough of a real engine of its own kind (layout,
      cylinders into a turbine) by more than N3's stated uncertainty for that trace.
    - **Said, not red** where N3 has no engine of the build's kind: the lowest of N3's set, 0.58, is then the line
      the reading is said against.
  - N3 is asked for the troughs by layout and their uncertainty. Until N3 answers, no row is red on 0.58 alone.
    That would be a bound borrowed from another engine.
- **The two tripwires stay beside it:** chatter 0 and unfinished 0 on the converged solve (today's X-051 case),
  and roots at the guard 0.

## 3. What the restated row says of g-pipe-mean, with and without the law (by G's figures, not mine)

Each build's worst cylinder, lowest over mean with the flow. Under 0.58 would be red if N3 has an engine of that kind.

| build | G's form without the law | with N4's law |
|---|---|---|
| turbo-four-20-gdi | 0.452 (under 0.58) | 0.515 (under 0.58) |
| straight-six-twin-turbo-30 | 0.653 | 0.678 |
| inline-five-turbo-rally | 0.661 | 0.653 |
| flat-plane-v8-39-twin-turbo | 0.596 | 0.628 |
| twin-turbo-hot-vee-v8-40 | 0.424 (under 0.58) | 0.480 (under 0.58) |

- **Without the law, the restated row would be red on the four and the vee**, if N3's sources include engines of
  their kind (two sources make that unlikely for both). By 0.58 it catches the form withdrawn at the port, which the
  floored count only caught by reading at rest. But by the same 0.58, main's pristine form (0.55 at its lowest) is
  red too. So 0.58 cannot be the test without the sources by layout.
- **With the law, it is still under 0.58 on the same two: the four at 0.515, the vee at 0.480.** G says the vee is
  open, and the four is in the same place.
  - I do not rule either green or red here. It turns on N3's troughs for a turbo four and a hot-vee V8, and their
    uncertainty.
  - If N3's like engines read near 0.58, both are red under the law too. The law then cures the floored count and
    not the port.
- **The X-051 tripwires under the law: all green.** 27 of 27 drives converged, chatter 0, unfinished 0, floored 0.
  Those are G's lines. Without the law the floored count is red on 6 drives, again by the count at rest's own
  reading.

## 3a. N3's troughs by layout (docs/handoffs/n3-port-troughs.md section 4; N3's word at 05:58), and the row's lines now

- **Measured for one kind only:** three cylinders into one turbine entry, 0.67 to 0.82, with a sensor uncertainty of
  0.1. That kind's line is measurement: **red under 0.55** (0.67 less 0.1).
  - The straight six reads 0.678 with the law: inside.
- **Every other kind has no trace, only N3's gas model.** By my rule in section 2 these lines are SAID, never red:
  - four, one entry: doubtful under 0.6. The turbo four reads 0.515: outside, **said**.
  - flat-plane bank, one entry: doubtful under 0.6. The flat-plane reads 0.628: at the edge, said.
  - five, one entry: doubtful under 0.6. The five reads 0.653: inside.
  - cross-plane bank, one entry (the hot vee): doubtful under 0.4. The vee reads 0.480: inside.
- **So the restated row, with N4's law, is red on no build.** The only red line, the six's, holds. The four is the
  one outside its said line.
- **Before the four is read at all:** N4 reads 0.78 and G reads 0.515 on the same form, with the law, at nearly the
  same speed (N3, section 5). One instrument or one run is wrong. The split comes first, by N4 and G, and the four's
  line is said only after it.
- **N3's tripwire, RED (the lead's ruling, 05:57:43).** Where the gap between pulses into an entry is long, the
  trough comes down to about the turbine outlet's pressure over the port's mean, and hardly goes under. Both figures
  are the simulator's own, so this line needs no outside measurement. A port whose trough sits clearly under its own
  turbine's outlet pressure is gas that cannot exist, and it is red.
  - **Its allowance is not set yet.** G and I set it from G's readings on the five builds: each build's lowest port
    pressure and its own turbine outlet pressure, both over the port's mean, at the same point.
  - **G's figures (06:02:52; probes/g-pipe-mean-trough-census.txt).** Final form, converged, at 0.85 of the redline,
    over the trough cylinder's own mean, with the law / without it:

    | build | trough | outlet at the trough | outlet's lowest | outlet's mean |
    |---|---|---|---|---|
    | four | 0.537 / 0.487 | 0.379 / 0.401 | 0.360 / 0.364 | 0.411 / 0.414 |
    | six | 0.687 / 0.673 | 0.380, 0.400 / 0.378, 0.398 | 0.355 / 0.356 | 0.383 / 0.382 |
    | five | 0.649 / 0.662 | 0.393 / 0.399 | 0.345 / 0.352 | 0.379 / 0.381 |
    | flat-plane | 0.609 / 0.592 | 0.298, 0.296 / 0.297, 0.295 | 0.284 / 0.287 | 0.301 / 0.302 |
    | vee | 0.476 / 0.401 | 0.346, 0.310 / 0.360, 0.319 | 0.269 / 0.280 | 0.327 / 0.331 |

  - **Every trough is over its outlet.** With the law the margin is 0.13 to 0.31 of the mean; without it, 0.04 to
    0.30. The nearest is the vee without the law: 0.401 against 0.360.
  - **So the check fails: the line does not turn the form without the law red at full load.** On these points it
    would bite on nothing anyone can show, and a red line must be shown to bite before it is one.
  - **Why, by reading:** N3 gave the floor for a long gap between pulses into an entry. At 0.85 of the redline the
    gaps are at their shortest: the next pulse arrives before the trough can fall to the outlet. So these points are
    outside the line's own condition, and they neither test it nor refute it.
  - **My ruling on it:**
    - Computed and SAID on every build: the margin, trough less the outlet at the trough.
    - **Not red** until a read shows it biting. G reads the same five at a long-gap point (the lug: low speed, full
      pedal) on both forms.
    - If the form without the law falls under its outlet there and the law's form does not, the line is red at that
      kind of point. Its allowance is then set from those figures and written here.
    - If nothing falls under at the lug either, the line stays said, and the row's red rests on the six's measured
      0.55 alone.
  - **N3's answer on the point (06:09):**
    - The lug is the point: full pedal at the lowest speed where the turbine is already on boost. What counts is the
      gap's time against the time the pipes take to empty through the turbine.
    - Order of interest: the hot vee first (270 degrees between pulses into an entry), then three into one (240).
      A four into one entry (180) hardly reaches the floor at any speed.
    - Compare each trough with its own outlet at that same point, never with a line from 0.85 of the redline.
    - **Allowance: about 0.05 of the mean.** In N3's runs the trough went under its outlet by a few hundredths at
      most. So red is a trough more than 0.05 under its own outlet at the trough.
    - Caution: N3's engines ran 2500 to 7000 rpm, so at 1500 to 2000 this floor is the gas reckoned beyond where N3
      ran it, not a result.
    - The line bites only if the form without the law crosses it at the lug and the law's form does not. If nothing
      crosses there, N3 agrees: said, not red.
  - **G's lug read (06:10:08; probes/g-pipe-mean-lug-n4values.txt).** The five builds at 1500 rpm, full pedal, 10 s
    settled. Figures are over the trough cylinder's own mean, with the law / without it.
    - Troughs: four 0.831 / 0.823, six 0.833 / 0.825, five 0.869 / 0.864, flat-plane 0.886 / 0.888, vee 0.840 / 0.838.
    - Outlet at the trough: four 0.778 / 0.778; six 0.772 and 0.760 / 0.771 and 0.758; five 0.873 / 0.874;
      flat-plane 0.881 and 0.899 / 0.882 and 0.900; vee 0.854 and 0.799 / 0.853 and 0.799.
    - Every trough sits on its outlet, and none is more than 0.05 under it (the five is 0.004 under). The two forms
      agree within 0.008, because at 6 to 22 kPa of boost the law hardly acts.
  - **G's boosted lug (06:13:27).** The 1500 rpm lug had only 6 to 22 kPa of boost, so G read on boost too. Both
    forms; the trough over its own mean, with the law / without it, and the outlet at the trough (both sides):
    - vee, 2485 rpm (122 kPa): 0.745 / 0.720; outlet 0.487, 0.448 / 0.488, 0.449
    - vee, 1981 rpm (31 kPa): 0.790 / 0.781; outlet 0.703, 0.742 / 0.697, 0.734
    - six, 2020 rpm (100 kPa): 0.772 / 0.752; outlet 0.517, 0.497 / 0.521, 0.500
    - six, 2532 rpm (100 kPa): 0.754 / 0.735; outlet 0.476, 0.510 / 0.505, 0.473

    No trough is under its outlet on either form. At 100 to 122 kPa of boost the margin is 0.23 to 0.26 (my reckoning
    from G's figures against the higher side; G's message says 0.23 to 0.30). At 31 kPa, the vee at 1981 rpm, it is
    0.047 to 0.048. N3's caution on 2000 to 2500 rpm applies.
  - **RULED: the outlet tripwire stays SAID, not red.** The form without the law crosses it nowhere, at full load or
    at the lug, so the line cannot be shown to bite. The row prints each build's margin, and its one red line is the
    six's measured 0.55. N3 agreed to this branch at 06:09.
  - **The four's split, found by G (06:10):** a difference of build values, not of the form. At N4's values
    (62/62 mm pipes, gate 24.5) the final form reads 0.671; at G's the same form reads 0.515 to 0.537. The gate and
    the pipe together make the difference; the pipe alone gives 0.525.
    - By N3's said band for a four into one entry (0.6), 0.671 is inside and 0.537 is outside. Neither is red.
    - Which values the shipped build carries decides which figure the row prints. That is G's and N4's to name, from
      the build file.
- **The row prints, for every build:** the build, its kind, its reading, and N3's band for that kind. A build outside
  its band is a line in the night's summary (the lead's ruling).
- **Not yet, the turbo four:** G reads 0.515 to 0.533 and N4 reads 0.78 on what should be the same form. G splits it,
  with both probes on one tree, before anyone judges the four.
- **My night on G's draft** runs before it is filed, once G says the draft is on the branch.
- **On my transducer caution:** N3 says it is right for the cooled kind behind a passage, and that an optical sensor
  errs the other way. The 0.1 stands as the measured kind's uncertainty either way.

## 4. Whether combo's judge leans on the at-rest reading anywhere

**No.** combo's judge reads the sound (the step, the clicks, dc, idle, revs, core). It reads no valve telemetry:
valveFloored, valveChatter and faceP appear nowhere in tests/sim/combo. Its only "floored" is the pedal's, in the
truck's pull-away and the targets' cases.

## 5. The 27 Nov gate (sim/engine.fm, convE), and G's key with a turbine

- **What the note protected: the null, not a fault.**
  - Item 17's gate is exhaust.model's own, so with the exhaust model off each valve runs today's code to the bit.
    G's design says it: "the combo's every-switch-off references and every nightly bound stay as they are".
  - G's own prediction of 10 Dec was the test of that gate: 223 builds identical, among them the 31 with a boost
    model and the exhaust model off.
  - It kept the boost-only builds and the records filed on them bit-identical. It did not keep a fault away.
- **The fault X-051 was opened for is present on those builds under the passes.** G's "as shipped" lines show
  chatter on the passes: up to 213 on the straight six's lug, 98 on the three-cylinder's pull, 74 on the flat-plane's
  pull. Converged, every one reads 0.
- **My word on G's question (2): the note does not hold for a build with a turbine under G's key. convE may be 1
  there.**
  - The converged solve on those builds removes X-051's fault; it does not bring it back.
  - And the note's purpose, the null, cannot be kept for them anyway, since G's key moves them already. Passes that
    chatter, under a mean they were never solved with, would keep neither the null nor the gas.
- **What moves in combo under (a), so no one reads it as a fault.**
  - combo's every-switch-off references have boost off, so no builder exhaust is implied and the key is off. They
    are unmoved, and so are the bounds drawn from them.
  - Rows with boost.model on and exhaust.model off move: 17 of N1's 53 rows, and 62 of the 170 records in Known.h
    (X-048 40 of them, X-069 13, X-074 3, X-071 2, one each of X-041, X-042, X-044, X-045). By build: 39 on
    turbo-six-mild, 12 on turbo-six, 6 v8, 2 turbo-v8-dual, 1 each large-diesel, default, small-four.
  - **Narrowed by G's answer (05:29:47, read from the fixtures' files; G will confirm by each build's pipe means):**
    v8, small-four and default have no turbine (boost kind Natural), so the key is off and they do not move;
    large-diesel has twin turbos and moves. So what moves is **54 of the 170 records** (X-048 38, X-069 8, X-074 3,
    X-071 2, and one each of X-041, X-042, X-044) and **16 of N1's 53 rows** (9 turbo-six-mild, 4 turbo-six,
    3 large-diesel). The counts above, 62 and 17, were the upper bound before the fixtures were read.
  - The first night after (a) reads those records anew: a Stale line is expected on some and is said, not red.
    Any of them turning red is a finding.
- **What X-051 should read on them after (a):** the same as on every build under the key. Chatter 0, unfinished 0
  and roots at the guard 0 on the converged solve, and the restated port row of section 2.
