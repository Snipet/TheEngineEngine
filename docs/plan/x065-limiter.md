# X-065: the output limiter under true levels (package L)

The lead's ruling on X-065 (27 Nov, 19:01 UTC): the cure is an attack that does not cut the fronts. It is designed
now and built in the next window. Nothing in sim/ changes before then. This page records the evidence, the design,
its sources, and the predictions, written before any code.

> **The measure (restated 28 Nov):** the counts and medians below are the judge's own, from `scripts/combo-spread.sh`
> at 383a96a6 (`[.boundproof]`: each named event's worst window; 17 nudges, 293.15 ± 0.15 K, the nominal among them).
> The 27 Nov figures were spread.sh's excess at the run's single largest step, which reads at or below the judge's;
> they are withdrawn from this page. The predictions were written before the rerun and are listed right or wrong.

## What was found (frozen copies of sim/: old = efec3052, the tree just before 2f6bbbeb; new = 3ba103f4)

- **The nine rows, old against new** (count over of 17, median, the nominal draw):

  | row | event | old | new | bound | the script's word |
  |---|---|---|---|---|---|
  | 1 valve+boost+sound, turbo-six pull | shift 3-2 | 2, 2.18 (2.18) | 2, 2.32 (3.39) | 2.67 | same rate |
  | 2 intake+boost+sound, turbo-six pull | shift 2-3 | 1, 2.02 (1.49) | 3, 2.07 (2.71) | 2.67 | same rate |
  | 3 wallHeat+sound+voices, turbo-six tour | limiter | 0, 2.38 (2.29) | 7, 2.91 (3.16) | 2.97 | moved (p 0.007) |
  | 4 custom+exhaust+sound, turbo-six tour | limiter | 0, 2.25 (2.18) | 1, 2.65 (3.07) | 2.97 | moved (median) |
  | 5 fuel+ecu+sound, turbo-six tour | limiter | 0, 2.27 (2.79) | 1, 2.57 (3.18) | 2.97 | moved (median) |
  | 6 intake+exhaust+sound, turbo-six tour | limiter | 0, 2.22 (2.46) | 1, 2.63 (3.00) | 2.97 | moved (median) |
  | 7 boost+fuel+sound, turbo-six-mild pull | shift 3-2 | 1, 2.13 (1.69) | 5, 2.43 (3.12) | 3.04 | same rate |
  | rotary twin as built, tour | limiter | 0, 1.79 (1.74) | 15, 2.61 (2.62) | 2.35 | moved |
  | supercharged V8 as built, tour | limiter | 0, 2.15 (2.56) | 4, 3.09 (3.55) | 3.35 | moved |

  - Rows 1, 2 and 7 (the shift's click) are the same rate on both trees: not item 20's.
  - Rows 3 to 6 (the limiter's events on the turbo six's tour) MOVED with item 20: every median rose by 0.10 to 0.18
    of the bound, and row 3 went from 0 to 7 of 17. On 27 Nov, in the weaker measure, I had them as alike; that was
    wrong. They are item 20's too, by another part (below).
  - Predictions (17:35Z): triples "same rate", each 1 to 8 of 17 on both trees: right for rows 1, 2 and 7, WRONG for
    3 to 6 (moved; 0 of 17 on old). Rotary old 0 to 2, new 12 to 17: right. V8 old 0 to 2 (right), new 6 to 15
    (WRONG: 4).
- **Item 20's parts, each turned back alone** (count over of 17, median):

  | tree | rotary | V8 | rows 3, 4, 5, 6 |
  |---|---|---|---|
  | old | 0, 1.79 | 0, 2.15 | 0 0 0 0; 2.38 2.25 2.27 2.22 |
  | new | 15, 2.61 | 4, 3.09 | 7 1 1 1; 2.91 2.65 2.57 2.63 |
  | true levels back to Auto (noTL) | 0, 2.07 | 0, 2.63 | 8 1 1 1; 2.90 2.61 2.41 2.62 |
  | the Tailpipe camera at its old spot (noSpot) | 7, 2.34 | 0, 2.28 | 0 0 0 0; 2.41 2.19 2.41 2.24 |
  | no fold (noFold) | 16, 2.63 | 0, 3.01 | 5 0 1 0; 2.86 2.46 2.51 2.45 |
  | PROBE "quiet": new, staging × 0.125 (limiter out of play) | 0, 1.89 | 0, 2.63 | 8 1 1 1; 2.90 2.61 2.44 2.62 |

  - Predictions: noTL rotary 0 to 4, V8 0 to 3 (right); noSpot rotary 6 to 15, V8 0 to 5 (right); noFold as new
    (right within Fisher; the V8's 0 against 4 is p 0.10); quiet rotary 0 to 4, V8 0 to 3 (right). Rows 3 to 6 on
    noTL and quiet: predicted back to old (WRONG: as new); on noSpot back to old (right); on noFold as new (partly
    wrong: rows 4 and 6 fell halfway).
  - **The two archetype rows: the output limiter.** With the limiter out of play (quiet), and with true levels turned
    back (noTL), both pass at 0 of 17, the new spot and fold kept. The design below stands for them.
  - **Rows 3 to 6 (X-065b): the near spot, not the limiter.** The limiter does act on the turbo six's tour (a render of
    row 3, tour.json: −19.7 dB median at the rev limiter on new, −14.4 with the old spot, idle on old). But taking it
    out of play changes nothing: noTL and quiet read the same as each other, the nominal draws to the hundredth, and
    within the spread of new. (My message of 28 Nov said the limiter "does not act" there; that was an inference
    from the counts and it was wrong: it acts, and does not matter to these rows.) The Tailpipe camera at its old spot
    takes all four back to old; removing the fold takes part of the way on rows 4 and 6. The look-ahead limiter will
    not touch them. What they are is the lead's to rule after the owner has heard the clips (below).

- **The limiter's depth on the tour while the rev limiter acts** (deepest / median):

  | tree | rotary | V8 |
  |---|---|---|
  | old | −1.3 / −0.2 dB | 0 / 0 |
  | new | −19.6 / −18.6 dB | −13.7 / −11.9 dB |

  The old auto level had ducked these builds 7 to 12 dB before the limiter. On first.json's tour the limiter does
  not act on either tree (deepest 0.0 dB).
- **The mechanism.** My first prediction was a gain step at each cut onset. It was wrong: at telemetry rate the
  limiter's gain is flat to within 1.1 dB.
  - Sample by sample, the judge's worst steps are the rotary's port-opening fronts, which rise from 0.5 to 6–8
    times the local RMS within two samples.
  - On new, each front meets the limiter's sample-instant attack (`lim *= 0.7 / pk`) and is flattened at 0.70.
  - 40 % of the new rotary's steps over 6 sit on clamped samples, against 4 % on old.
  - The worst step from 6.5 to 7.6 s: rotary 13.4 old, 17.8 new; V8 13.4 old, 17.3 new.
  - The hard knee adds the edge. It is a real change in the sound, not a judge artefact (the lead's ruling), so
    nothing is restated.

## The design: a look-ahead limiter in finish1 (model 1 only)

- **Delay.** Delay the signal after the compressor and staging by D = 2 ms (192 samples at the engine's 96 kHz) in a
  stereo ring.
- **Target.** On the undelayed signal, take the target gain t[n] = min(1, 0.7 / max|x| over the next D samples). A
  sliding-window maximum (a monotonic deque) does this in O(1) amortised per sample.
- **Attack.** The gain falls along a box average, over D, of the held minimum of t. Because of the delay, the gain
  has reached the needed value when the peak arrives at the output: no sample leaves above 0.7, as now, but the
  gain falls along a 2 ms ramp ahead of the front instead of at the front's own sample. This is the look-ahead
  limiter of Zölzer and of Giannoulis et al., cited below.
- **Unchanged.** The release (one pole up, 250 ms), the 0.75 soft ceiling and the staging of 1.531 stay as they are.
  Model 0's limiter is untouched and stays bit-exact.
- **Why 2 ms.**
  - The ramp's energy then lies below about 500 Hz (1 / 2 ms). The front's own content is far above that, so the
    front keeps its shape; the judge's step is a sample difference over a ±10 ms level.
  - Under about 0.5 ms the ramp moves into the band the step lives in.
  - Over about 5 ms a ramp starts to be heard as a duck before each pulse.
  - The build scans 1, 2 and 4 ms and keeps the shortest that meets prediction 1. If none of the three meets it, the
    build keeps none: the window stops, the scan's counts and medians go to the lead as a failed prediction, and the
    design is reopened. A longer delay is not tried, and no bound is touched to let one pass.

## Predictions (written before any code)

1. **The two rows, in the judge's measure (scripts/combo-spread.sh, the 17 nudges).**
   - Rotary: 0 or 1 of 17, median 1.8 to 2.1 (quiet: 0, 1.89).
   - V8: 0 or 1 of 17, median 2.5 to 2.8 (quiet: 0, 2.63).
   - Two or more of 17 on either row means the design is wrong.
   - Why 0 to 1 on the rotary although the old spot alone leaves it at 7 of 17 (median 2.34): the old-spot tree keeps
     true levels, and there the limiter is still 11 dB deep (median, on the rev limiter); the rotary's 7 of 17 is the
     limiter's knee at a smaller depth. With the limiter out of play at the NEW spot (quiet: 0 of 17, 1.89; noTL:
     0, 2.07) the near fronts alone pass. So on the rotary the spot acts through the limiter, by how hot it drives
     it, not by a click of its own. The look-ahead is predicted to leave what quiet leaves on the condition that a
     2 ms gain ramp is invisible to the step measure (a sample difference over a ±10 ms level). If the rotary reads 2
     or more with the look-ahead in, it is that condition that failed: 18 dB of gain riding on 2 ms ramps still
     reaches the measure, and the design is wrong.
   - Rows 1 to 7 unchanged against new (the script's "same rate"): the limiter does not act on rows 3 to 6, so the
     look-ahead neither cures nor worsens them.
2. **The limiter's depth is unchanged within 1 dB.** Rotary about −18.6 dB median on the rev limiter, V8 about −12 dB.
   Look-ahead changes when the gain falls, not how far.
   - What a person should hear, comparing against the clips below (level-matched):
     - The hard, papery edge on each pulse goes. The pulses' attacks should sound like the quiet PROBE clip, not like
       the new tree's.
     - What stays is the density. On the limiter the rotary and the V8 are as loud as on the new tree now (RMS over
       the old tree: rotary +2.5 dB, V8 +6.7 dB, unmatched).
     - The pulses stand less far above the gaps than on the old tree. Crest factor: rotary 17.6 dB against 19.7 old;
       V8 13.3 dB against 17.5 old.
     - The fuel cut's stutter is flatter: more a wall than a stutter.
     - Bringing the stutter back is a question of level, not of this cure (the lead's ruling: that is the owner's
       question).
   - Wrong by ear: if the owner still hears a click on the look-ahead clip where the quiet PROBE has none, the design
     is wrong even at 0 of 17. What I would measure next, in this order:
     - the gain trace at full rate, not telemetry rate, at the heard instant: a ramp that still lands on the front
       means the hold or the delay is misaligned by a sample or more;
     - the soft ceiling's bends at that instant, since look-ahead leaves the 0.75 guard as the only knee;
     - the release's rise between pulses (250 ms over the cut's gaps), heard as a step at the next pulse.
3. **first.json and the level match.**
   - The limiter does not act on first.json's tour (measured: 0.0 dB). Where no sample exceeds 0.7, the look-ahead
     limiter is a pure delay.
   - first.json's output is therefore new's delayed by 2 ms. The true-levels case (first.json against its reference
     within 2 dB at idle, mid load and rise) moves by 0.0 dB. The staging stays at 1.531.
4. **The delay.**
   - 2 ms in finish1, the last stage of model 1, so every camera has it, the Driver camera included, and the cameras
     stay in step with each other.
   - The reference (model 0) needs no matching delay. A change of sound.model starts the other listener from rest
     (listen.fm, `mWant`), and the two never sound together.
   - Against the picture, 2 ms is under one host block (10.7 ms at 512 / 48 kHz). It is far under the threshold of
     detectability for sound against picture (ITU-R BT.1359: about 45 ms with sound ahead, 125 ms with sound behind).
   - tel.sound.limiter will lead what is heard by 2 ms. This is documented in docs/models/listen.md.
5. **Effects on bakes and tests.**
   - Model 1's output moves on every build (by the delay, and where the limiter acts), so host.sim.bakes is red until
     the re-bake, as with any sim change.
   - Model 0 stays bit-exact.
   - The listen.sim tests that time events (the start case from 3 s) move by 2 ms and keep their margins.
6. **Cost.** A 192-sample stereo ring plus a deque: under 1 % of a core at 96 kHz, measured as the case's R.

## The output limiter's depth under true levels, four builds and two cameras (the lead's ask, 28 Nov; numbers only)

Renders of the branch's sim (identical to 3ba103f4's), Places on (`sound.model` 1), everything else as each build
has it. Each cell gives the limiter's median and deepest gain reduction, in dB:
- **Rev limiter:** the tour (tour.json) while engine.flags or ecu.flags bit 1 is set (1.9 to 3.0 s of it).
- **Mid load:** on the dyno at 0.45 of the redline, throttle 0.3, from 5 to 8 s.

| build | Tailpipe, rev limiter | Tailpipe, mid load | Driver, rev limiter | Driver, mid load |
|---|---|---|---|---|
| first.json | 0.0 / 0.0 | 0.0 / 0.0 | 0.0 / 0.0 | 0.0 / 0.0 |
| turbo six (content/builds/combo; its level dial +2.8 dB) | −19.4 / −20.3 | −11.4 / −12.1 | −0.4 / −0.5 | 0.0 / 0.0 |
| rotary twin, side ports | −18.6 / −19.6 | −11.3 / −11.7 | 0.0 / 0.0 | 0.0 / 0.0 |
| supercharged V8 6.2 | −11.9 / −13.7 | −1.5 / −2.6 | 0.0 / 0.0 | 0.0 / 0.0 |

Predictions (written before the renders): right on all four Tailpipe rev-limiter cells, on first.json everywhere, on
the V8 at mid load and on the Driver camera at mid load. Wrong on the turbo six and the rotary at the Tailpipe at mid
load (predicted 0 to −3 and −3 to −8 dB; they are 11 dB deep) and on the same two at the Driver camera on the rev
limiter (predicted −5 to −10 dB; they are 0 to −0.5).

At the Tailpipe camera with the fixed staging, three of the four builds sit 12 to 19 dB inside the limiter at the
rev limiter, and two of them 11 dB inside it at a third of throttle. first.json, on which the staging was matched,
never touches it. At the Driver camera none of them does.

## What the judge's bound for a Places row is set against (the lead's ask, 28 Nov; a statement, not a proposal)

- **The bound.** Twice the lowest excess, over five copies (dT 0, −0.07, −0.03, +0.03, +0.07 K), of the row's
  reference play (tests/sim/combo/Combo.cpp, `reference()`; ComboTest.cpp's corpus loop for an as-built build).
- **The reference play.** The same build and scenario with no switch set:
  - A combo build (content/builds/combo/, e.g. turbo-six.json) is played from its own file with no switch spec'd
    (`referenceScenario`, mask 0). Its file sets no `sound.model`, so the reference is `sound.model` 0.
  - A corpus build as built (the archetypes) is played with every switch spec'd to 0, `sound.model` among them.
  - So the reference of every Places row is the other listener: model 0, the reference's five views.
- **Where its microphone stands.** Model 0 has no geometry. It is the build's view (turbo-six.json: Exhaust; the
  archetypes name none, so the default, Exhaust) at the build's distance dial. turbo-six.json's 0.2994 (the
  archetypes' default 0.3) maps to 0.5 · e^(4.094 · 0.2994) ≈ 1.70 m, which sets the level, the highs and the room's
  share. No position is there to stand at.
- **Where the case's microphone stands.** `sound.model` 1 at camera 0, Tailpipe:
  - before item 20: 1.71 m behind the pipe and 0.7 m up, placed to stand where the reference's Exhaust view at 0.3
    "stands";
  - since item 20: the boundary microphone, 0.4 m to the side (0.55 with two pipes), max(0.25, 0.293 · 1.71) ≈ 0.50 m
    back and 1 cm above the ground.
  - The reference did not move. So since item 20 a Places row is judged against a listener about 1.2 m further back
    and 0.7 m higher, with no ground, and moving the spot moves the row without the engine changing. This is what
    X-065b's four rows show: the old spot takes them back to old.
- **A second difference, in the measure itself.** The reference's copies are taken with `stepExcess` (Combo.cpp
  `reference()`, ComboTest.cpp: `excess.push_back(stepExcess(...))`): the excess at the run's single largest step.
  The case is judged on each named event's worst window. So the bound is set in the measure that reads at or below
  the one it is compared with: the same difference as my spread.sh table of 27 Nov, here inside the judge.
- **Can "twice the reference at the same listening position" be computed?** Not from model 0: it has no position. The
  only listener at the same position is Places itself, so a same-position reference would be the build with
  `sound.model` 1 kept on, every other switch off, at the same camera. The harness has every piece for it (a
  reference scenario with one spec set). What it would measure: the engine's switches as heard by Places, with
  Places held fixed on both sides. A change in Places itself (a spot, a fold, a limiter) would then move case and
  bound together, so it could not be seen by that bound. What today's bound measures: the row as heard by Places
  against the reference engine as heard by the reference listener, so a change in Places is seen, and so is the
  distance between the two listeners. Which of the two the rows should judge is not mine to propose.

## The question for the owner (not in this design)

A per-build ceiling that only falls would take the hot builds out of the limiter's depth. It is levelling by another
name and would change the owner's ruling ("true levels with a fixed gain"). It goes to the owner as a question with
the clips. It is not part of this cure.

## Clips (scratch-tree renders; 5.5 to 8.5 s of the rotary's tour, 5.5 to 9.0 s of the V8's)

They are in the scratchpad of session 01LFAGgSygRoYnUE3ciPH5pw, `clips7/`, in two forms:
- **Unmatched:** as rendered.
- **Matched:** RMS matched to the old tree's clip, peak kept under 0.98.

| clip | rotary | V8 |
|---|---|---|
| `1-old-tree` | Auto level, old spot: limiter at most −1.3 dB | Limiter idle |
| `2-new-tree` (item 20 as pushed) | Limiter −18.6 dB median, fronts clamped at 0.70 | Limiter −11.9 dB |
| `3-PROBE-quiet` (new with the staging × 0.125) | Limiter at most −1.6 dB | Limiter idle |

The quiet probe sounds like new without the limiter's knee, so it is the sound the cure aims at on the pulses'
attacks.

## Clips for X-065b (row 3, engine.wallHeat + sound.model + voices.model on the turbo six; the tour at the rev limiter)

In the same scratchpad, `clips8/`, 4.9 to 6.9 s of tour.json (render of row 3's build), unmatched and matched (RMS to
the old tree's clip): `x065b-turbo-six-tour-limiter-{1-old-tree, 2-new-tree, 3-PROBE-new-tree-old-tailpipe-spot}`.

- The instants: the judge's worst limiter windows on the nominal draw are at 5.898 s on new (3.16, then 5.936 s,
  2.61) and 5.902 s on old (2.29): 1.00 and 1.04 s into each clip.
- 1, old tree: auto level, old spot; the output limiter idle on the rev limiter; crest 18.5 dB.
- 2, new tree: true levels, boundary microphone; the limiter −19.7 dB median there; crest 13.6 dB; unmatched 7.4 dB
  louder than old.
- 3, PROBE (new tree with the Tailpipe camera at its old spot): the limiter −14.4 dB; crest 14.5 dB; unmatched
  6.6 dB louder than old. The judge reads it as old (0 of 17 on all four rows).
- The question for the owner's ear: do the cuts at the limiter have an edge in 2 that 3 does not have?

## Sources

- U. Zölzer (ed.), *DAFX: Digital Audio Effects*, 2nd ed., Wiley 2011, chapter 4 (nonlinear processing: the limiter
  with a look-ahead delay; peak measurement and the attack and release smoothing).
- D. Giannoulis, M. Massberg, J. D. Reiss, "Digital Dynamic Range Compressor Design—A Tutorial and Analysis",
  J. Audio Eng. Soc. 60(6), 2012, pp. 399–408 (an instant attack as a cause of distortion; smoothing the gain, not
  the signal).
- ITU-R BT.1359-1 (1998), relative timing of sound and vision for broadcasting (the detectability thresholds).
