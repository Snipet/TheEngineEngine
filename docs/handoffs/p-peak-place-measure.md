# How validation reads "speed at peak" on a flat top: a proposal (P, 21 Dec 23:59 UTC by `date -u`)

The lead asked for this at 23:33 on 21 Dec. It is documents only: no code and no new bake. The ruling is the lead's, for
the host window, and C reads it for the predictor's side.

**The data:**
- **The NA rows.** All 17 naturally aspirated archetypes (34 rows: a speed at peak power and one at peak torque each)
  are read on the validation's own steady points (`tee-dyno --predict --points N --from F --to T`, as
  `Validation.cpp` asks it). There are three grids: the validation's (V), and its top end moved by -0.8 rad/s (G) and
  +0.8 rad/s (H), N1's three. Each runs before the window's bake (base 9258f6f2) and after it (the rehearsal's tree,
  sim 9be9960e with the baked tables): 102 curves in all.
- **The boosted rows.** The 14 boosted and diesel archetypes read their speeds on nine fixed dyno steps, not on this
  grid. They are not measured here (see (3)).

## (1) The fault in today's measure

Two readings of the same points exist today:
- `tee-validate`'s row is the **highest point** (M0);
- the validation page (`report.py`, the lead's ruling of 18:13) re-reads it as the **highest three-point mean** (M1).

Both pick one point. On a top that is flat to within the points' own scatter, which point that is depends on the
grid. The predictor settles each point to its tolerance (0.01, about ±1 %), so a top flatter than that has no
measurable highest point.

**The six (straight-six-32-high-rev), speed at peak power, band 7600 to 8000 rpm, after the bake, on grids V / G / H:**

| Measure | V | G | H | Spread | Its side |
|---|---|---|---|---|---|
| M0, the highest point | 7081 | 7840 | 7241 | 759 rpm | out, in, out |
| M1, the highest 3-point mean (today's page) | 6928 | 7687 | 7088 | 759 rpm | out, in, out |

Before the bake it read 7847 / 7840 / 7855 (M0), because the last band was then about 1.3 % the highest, as N1 shows.
The power within 2 % of its peak runs from 6622 to 7847 rpm on grid V. The top is 1200 rpm wide, and the band asks
where on it one point falls.

**The fault is not the six's alone.** Rows whose side changes with an 8 rpm move of the grid (of 34; before and after
counted apart):
- M0: 9;
- M1: 8, including four-cam-v8-50's power and v12-65's power;
- every other build reads the same before and after (the bake moved only the six's tables).

## (2) The candidates, and what each costs

| | Measure | What it reads | Rows unstable across the 3 grids (of 68: 34 before, 34 after) | Misses after (of 34) | Run time |
|---|---|---|---|---|---|
| M1 | today's: the highest 3-point mean | one speed | 8 | 19 | none added |
| M2 | N1's first: the centre of the speeds within 1 % of the peak (and their width) | one speed, a width | 8 | 18 | none added: the same points |
| M2s | the same on the 3-point mean | one speed | 7 | 19 | none added |
| M3 | the plateau within 2 % of the peak **reaches into the band** (its span reported) | a span, a yes or no | **4** (two builds: four-cam-v8-50's power, two-stage-cam-20's power) | 11 | none added |
| M4 | N1's second: tighter settling (tolerance 0.003, at most 40 cycles) | one speed, as today | measured on three builds; see below | as today | 1 to 2 s more a curve (on 10 to 12 s, most of it the compile); some 10 to 20 % of the predicted curve's own time |

**M3 at other widths:**
- at 1 %: 10 unstable, 11 misses;
- at 2 %: 4 unstable, 11 misses;
- at 3 %: 4 unstable, 7 misses.

1 % is the scatter itself. 2 % is twice it. 3 % begins to pass rows by width alone.

**M4, measured** (after the bake, grids V / G / H, power's speed; torque's where it moved):

| Build | Tolerance 0.01 (today) | Tolerance 0.003 |
|---|---|---|
| straight-six-32-high-rev, power | 7081 / 7840 / 7241 | 7847 / 7228 / 7241 |
| vr6-28, power | 5485 / 5479 / 5637 | 5485 / 5479 / 5491: steadied |
| big-bore-70-pushrod-v8, torque | 5124 / 5118 / 4985 | 4979 / 4974 / 5129: still flips |

Tighter settling steadies a top whose roughness was the predictor's. It cannot place a peak on a top that is really flat
(the six's: within 0.3 % at 0.003). That is C's side: the scatter, and the tolerance's cost, are the predictor's.

## (3) What each reads, row by row (grid V; before / after where they differ)

Every row reads the same before and after the bake except the six's (its tables are the only ones the bake moved). The
last column is M3's side on the three grids, after.

| build | speed at peak | band (rpm) | M1 today (3-point mean), before / after | M2 1 % centre [width], after | M3 2 % plateau span, after, and side | M3 side on the three grids, after |
|---|---|---|---|---|---|---|
| air-cooled-flat-six-36 | power | 5800 to 6300 | 6412 **out** / 6412 **out** | 6556 [0] **out** | 6412 to 6556, **out** | out/out/out |
| air-cooled-flat-six-36 | torque | 4500 to 5000 | 5405 **out** / 5405 **out** | 5405 [0] **out** | 5405 to 5405, **out** | out/out/out |
| big-block-74-pushrod-v8 | power | 4000 to 4400 | 5312 **out** / 5312 **out** | 5240 [431] **out** | 4882 to 5456, **out** | out/out/out |
| big-block-74-pushrod-v8 | torque | 2800 to 3200 | 2871 in / 2871 in | 2871 [574] in | 2296 to 3445, in | in/in/in |
| big-bore-70-pushrod-v8 | power | 6200 to 6400 | 6567 **out** / 6567 **out** | 6566 [577] **out** | 6278 to 6855, in | in/in/in |
| big-bore-70-pushrod-v8 | torque | 4600 to 5000 | 5124 **out** / 5124 **out** | 4186 [1876] **out** | 3103 to 5268, in | in/in/in |
| economy-four-15 | power | 6000 to 6600 | 6309 in / 6309 in | 6454 [0] in | 6309 to 6454, in | in/in/in |
| economy-four-15 | torque | 4000 to 4800 | 5294 **out** / 5294 **out** | 4278 [2032] in | 3262 to 5294, in | in/in/in |
| flat-plane-v8-45 | power | 8000 to 9000 | 8656 in / 8656 in | 8828 [0] in | 7449 to 8828, in | in/in/in |
| flat-plane-v8-45 | torque | 5500 to 6500 | 5381 **out** / 5381 **out** | 5380 [345] **out** | 5208 to 5553, in | in/in/in |
| four-cam-v8-50 | power | 6500 to 7200 | 7206 **out** / 7206 **out** | 7353 [0] **out** | 7206 to 7353, **out** | out/in/out |
| four-cam-v8-50 | torque | 4200 to 4800 | 6325 **out** / 6325 **out** | 6325 [0] **out** | 6179 to 6472, **out** | out/out/out |
| hot-hatch-16-16v | power | 6600 to 7200 | 6618 in / 6618 in | 6691 [146] in | 6473 to 6764, in | in/in/in |
| hot-hatch-16-16v | torque | 5200 to 6000 | 6473 **out** / 6473 **out** | 5528 [2181] in | 4437 to 6618, in | in/in/in |
| pushrod-v6-38 | power | 5000 to 5400 | 4680 **out** / 4680 **out** | 4826 [583] **out** | 4388 to 5263, in | in/in/in |
| pushrod-v6-38 | torque | 3800 to 4200 | 2494 **out** / 2494 **out** | 2494 [292] **out** | 2348 to 2640, **out** | out/out/out |
| rotary-twin-na-side-port | power | 8000 to 8800 | 8649 in / 8649 in | 8737 [176] in | 8649 to 8825, in | in/in/in |
| rotary-twin-na-side-port | torque | 5000 to 6000 | 5138 in / 5138 in | 5314 [0] in | 5314 to 5314, in | in/in/in |
| small-block-57-carb | power | 4000 to 5200 | 5212 **out** / 5212 **out** | 5212 [288] **out** | 5068 to 5356, in | in/in/in |
| small-block-57-carb | torque | 2400 to 3600 | 2618 in / 2618 in | 2546 [1009] in | 1753 to 3194, in | in/in/in |
| straight-six-32-high-rev | power | 7600 to 8000 | 7694 in / 6928 **out** | 7311 [1072] **out** | 6622 to 7847, in | in/in/in |
| straight-six-32-high-rev | torque | 4600 to 5200 | 6468 **out** / 6315 **out** | 6392 [460] **out** | 5702 to 6775, **out** | out/out/out |
| twin-cam-roadster-18 | power | 6300 to 7000 | 6564 in / 6564 in | 6564 [291] in | 6418 to 6709, in | in/in/in |
| twin-cam-roadster-18 | torque | 4500 to 5500 | 4529 in / 4529 in | 4456 [146] **out** | 4383 to 4529, in | in/in/in |
| two-stage-cam-20 | power | 8000 to 8600 | 8653 **out** / 8653 **out** | 8827 [0] **out** | 8653 to 8827, **out** | out/out/in |
| two-stage-cam-20 | torque | 7000 to 8000 | 6399 **out** / 6399 **out** | 6312 [173] **out** | 6226 to 6572, **out** | out/out/out |
| v10-52 | power | 8000 to 8700 | 8032 in / 8032 in | 8116 [501] in | 7698 to 8533, in | in/in/in |
| v10-52 | torque | 6000 to 7000 | 6195 in / 6195 in | 6278 [167] in | 6028 to 6362, in | in/in/in |
| v12-65 | power | 8250 to 8900 | 8557 in / 8557 in | 8643 [172] in | 7872 to 8729, in | in/in/in |
| v12-65 | torque | 5500 to 7000 | 6159 in / 6159 in | 6245 [172] in | 6159 to 6331, in | in/in/in |
| v6-35-na | power | 6000 to 6700 | 6409 in / 6409 in | 6555 [0] in | 6409 to 6555, in | in/in/in |
| v6-35-na | torque | 4500 to 5000 | 2633 **out** / 2633 **out** | 2778 [0] **out** | 2488 to 3069, **out** | out/out/out |
| vr6-28 | power | 5600 to 6000 | 5630 in / 5630 in | 5630 [290] in | 5340 to 6065, in | in/in/in |
| vr6-28 | torque | 4000 to 4400 | 2585 **out** / 2585 **out** | 2875 [290] **out** | 2440 to 3020, **out** | out/out/out |

**Rows that change side under each measure, before to after the bake** (grid V): only the six's power row, under every
point measure (M0, M1, M2, M2s: in, then out). **Under M3 none changes:** the six's power plateau, 6622 to 7847 rpm,
reaches into 7600 to 8000 both before and after, on all three grids.

**The boosted and diesel rows** (14 archetypes, 28 rows) are read on nine fixed speeds (`dyno.steps`). No grid moves
under them, so M0's instability does not arise in the same way. A plateau between two steps is a tie the same proposal
handles (M3 over the steps within 2 % of the best). I did not measure them tonight: their readings and tables are
unchanged by the window (its null on them, and the bake), so "before" and "after" are one reading.

## (4) What changes in the validation file's meaning

- **A band on M1 means** "the highest point of the curve lies between these speeds". **A band on M3 means** "the
  curve's top, within 2 % of its peak, reaches into these speeds". The second is weaker for a peaked curve and right
  for a flat one, and it is how a maker's single "kW at 7900 rpm" reads against a dyno sheet.
- **Every NA band** in these 34 rows is "published figures of its kind": the range of the speeds that makers state
  for the kind's peak, across its variants, looked up (the six's 7600 to 8000 rpm from the S54 kind). None is a
  tolerance around one engine's single figure. Under M3 such a band means "the top reaches the speeds the kind's makers
  state", which is how a maker's "kW at 7900 rpm" reads against a flat dyno sheet. So their sources stand as written.
- **Re-read: the narrow bands, 400 rpm or less.** On these, a wide plateau passes under M3 where a point might miss, so
  say whether the source meant the peak's own place:
  - power: big-bore-70-pushrod-v8 (6200 to 6400), big-block-74-pushrod-v8 (4000 to 4400), pushrod-v6-38 (5000 to
    5400), vr6-28 (5600 to 6000), straight-six-32-high-rev (7600 to 8000);
  - torque: the same test on their torque rows.
- **The 14 boosted rows' bands** are class ranges too, often wide (a plateau's whole span). M3 changes little for them.
- **The page** would print the span (6622 to 7847 rpm) where it prints one speed today. A row's miss would then say
  "the top (from, to) does not reach (band)".
- **The torque rows need the same rule.** A flat torque plateau is the common case (the boosted builds' are by design).

## (5) The recommendation

1. **M3 for both speeds at peak:** the plateau within 2 % of the peak must reach into the band. Its span is printed,
   and today's single point (M1) is kept beside it for information. It costs no run time. It is the most stable of
   those measured (4 unstable rows of 68, against 8 today), and it turns the six's power row from a grid-made miss into
   a steady pass.
2. **Keep the predictor's tolerance at 0.01** for the validation, unless C finds the scatter is the predictor's on
   more builds than vr6-28. Tighter settling costs 10 to 20 % and cannot place a peak on a really flat top.
3. **Re-read the narrow bands' sources** before the change lands (the list in (4)). Where a source meant the peak's
   own place, leave that row on M1 with a note.
4. **For the window now: no change.** The six's new miss is the measure's, as N1 showed. The baked commit stands. This
   proposal is for the host window, with C and the lead's ruling.

The data: `tee-dyno --predict` on the 17 NA archetypes, three grids, before and after (102 curves, kept by P, not in
the repository). The analysis is a short script over those points. C or the lead can have both.

## (6) The lead's question (22 Dec 00:02): M3 is also a looser test, so what keeps it able to fail?

**The 8 rows that miss under M1 and pass under M3 at 2 %** (after the bake, grid V):

| Build | Speed at peak | Band, its width | Plateau within 2 %, its width | Plateau / band width | M1's point, and how far outside |
|---|---|---|---|---|---|
| big-bore-70-pushrod-v8 | power | 6200 to 6400, 200 | 6278 to 6855, 577 | 2.9 | 6567, 167 rpm over |
| big-bore-70-pushrod-v8 | torque | 4600 to 5000, 400 | 3103 to 5268, 2165 | 5.4 | 5124, 124 rpm over |
| economy-four-15 | torque | 4000 to 4800, 800 | 3262 to 5294, 2032 | 2.5 | 5294, 494 rpm over |
| flat-plane-v8-45 | torque | 5500 to 6500, 1000 | 5208 to 5553, 345 | 0.3 | 5381, 119 rpm under |
| hot-hatch-16-16v | torque | 5200 to 6000, 800 | 4437 to 6618, 2181 | 2.7 | 6473, 473 rpm over |
| pushrod-v6-38 | power | 5000 to 5400, 400 | 4388 to 5263, 875 | 2.2 | 4680, 320 rpm under |
| small-block-57-carb | power | 4000 to 5200, 1199 | 5068 to 5356, 288 | 0.2 | 5212, 12 rpm over |
| straight-six-32-high-rev | power | 7600 to 8000, 400 | 6622 to 7847, 1225 | 3.1 | 6928, 672 rpm under |

**Six of the eight have plateaus wider than their band** (2.2 to 5.4 times), so M3 alone passes them partly by width.
That is the lead's objection, and it holds.

**The guard as worded ("the centre within the band widened by half the plateau") is M3 itself.** A plateau of width w
whose centre lies within w/2 of the band is a plateau that overlaps the band. On the 34 rows it gives M3's counts
exactly: 11 misses, 4 unstable. It adds nothing.

**Guards measured** (misses after, of 34; rows unstable across the three grids, of 68):

| Guard | Misses | Unstable |
|---|---|---|
| M3 alone (overlap) | 11 | 4 |
| the centre within the band +- half the PLATEAU (= M3) | 11 | 4 |
| the centre within the band +- half the BAND'S width, alone | 11 | 0 |
| the centre within the band +- 5 % of the band's centre, alone | 9 | 0 |
| the overlap is at least half the plateau | 21 | 2 |
| overlap, and the plateau no wider than twice the band | 18 | 4 |
| **overlap AND the centre within the band +- half the band's width** | **14** | **4** |

**The centre-only guards are not stricter than M3.** They pass rows whose plateau does not reach the band at all:
air-cooled-flat-six-36's power, four-cam-v8-50's power and two-stage-cam-20's power, each with its centre just over
its band. So they are a different test, not a guard.

**The guard proposed: the plateau must reach into the band, AND its centre must lie within the band widened by half the
band's own width.** The band, not the plateau, sets how far off-centre a plateau may sit. So a plateau wider than its
band cannot pass by width alone.
- **On the 34 rows:** 14 misses (M1 today: 19; M3 alone: 11). 4 unstable rows, the same two builds as M3
  (four-cam-v8-50's power and two-stage-cam-20's power, both with a plateau's edge at the band's edge). Today's M1 has
  8.
- **The eight above:**
  - **3 fail:** big-bore-70's power and torque, and the six's power. Their centres lie outside the widened band (the
    six's 7234 against 7400 to 8200). Their plateaus are 2.9, 5.4 and 3.1 times the band.
  - **5 pass:** economy-four-15's torque (its centre 4278 inside the band), flat-plane-v8-45's torque, hot-hatch-16-16v's
    torque, pushrod-v6-38's power and small-block-57-carb's power. Each has its centre in the band or within half the
    band's width of it.
- **No row that passes under M1 fails under it.**
- **The six's power row is a miss on all three grids under this guard, before and after.** Its top is centred 366 rpm
  under the widened band. That is a miss the grid does not make, so it is a real one for N1's plan, not the measure's.
  Under M1 it was a pass before the bake and a miss after; under this guard it was a miss before too, unseen.

**The recommendation of (5) becomes:** M3 at 2 % WITH this guard. The plateau's span and its centre are printed, and
M1's point is kept beside them for information. It is stable on 64 of 68 rows (M1: 60). It can fail: 14 misses. And it
signs no row whose plateau passes by width alone.

## (7) After the ruling (22 Dec 00:25): (a) the narrow bands' sources re-read, and the span's shape

**The rule as ruled:** a speed at peak passes when the plateau within 2 % of the peak reaches into the band AND its
centre lies within the band widened by half the band's own width. The tolerance stays 0.01.

**(a) The five narrow bands (400 rpm or less), power and torque, sources re-read.** Every one is a single maker's rated
speed, or two close variants, with a margin of 100 to 300 rpm:
- big-bore-70's LS7: "377 kW at 6300, 637 N m at 4800" (SAE J2723) gives 6200 to 6400 and 4600 to 5000;
- big-block-74's LS5 and LS4: 4000 and 4000 to 4400, 3200 and 2800;
- pushrod-v6-38's GM 3800: 5200 and 4000;
- vr6-28's VR6: 5800 and 4200;
- the six's S54: 7900 and 4900.
**So yes: each source meant the peak's own place.** A maker's rating names the speed where its peak was read.

How these 10 rows read on the three grids (V / G / H, before and after the bake), under the point (M1) and under the
rule:

| Row | Band | Under the point (M1) | Under the rule |
|---|---|---|---|
| big-bore-70, power | 6200 to 6400 | out on all | out on all |
| big-bore-70, torque | 4600 to 5000 | out on all | out on all on "every point"; **in on all, at the band's edge**, bridging two (see (9)) |
| big-block-74, power | 4000 to 4400 | out on all | out on all |
| **big-block-74, torque** | 2800 to 3200 | **in / in / out** (both states) | in on all |
| **pushrod-v6-38, power** | 5000 to 5400 | **out on all** (4680, 320 rpm under) | **in on all**: plateau 4388 to 5263, 2.2 x the band, centre 4826 |
| pushrod-v6-38, torque | 3800 to 4200 | out on all | out on all |
| vr6-28, power | 5600 to 6000 | in on all | in on all |
| vr6-28, torque | 4000 to 4400 | out on all | out on all |
| **straight-six-32-high-rev, power** | 7600 to 8000 | **in / out / in before, out / in / out after** | out on all |
| straight-six-32-high-rev, torque | 4600 to 5200 | out on all | out on all |

- **The rule's centre test is itself a test of the peak's place,** at the band's own tolerance.
- **Moving these rows back to the point would give back two grid-made flips** (big-block-74's torque, the six's
  power) and gain nothing on the other seven, which read the same either way.
- **My reading:** the narrow rows stay on the rule, with a note that their sources name the peak's place. The one
  exception is **pushrod-v6-38's power**, which passes under the rule only by a plateau 2.2 times its band, centre
  174 rpm under it. By the lead's own test that is a pass by width, so it **stays on the point (a steady miss), with
  a note.**
- **A finding in my own content:** every NA archetype's torque row carries "(a turbocharged engine's plateau: its
  whole span)" in its source, generator text meant for the boosted builds. It is wrong on all 17 NA rows. It goes in the
  next content push (the validation targets' generator), and changes no band.

**The span's shape: C's `peakPlace` takes the CONTIGUOUS points around the highest.** On the 34 NA rows (misses after,
of 34; unstable, of 68):

| Span | Misses | Unstable |
|---|---|---|
| every point within 2 % (what the lead ruled on) | 14 | 4 |
| contiguous only | 15 | **6** |
| contiguous, bridging a gap of one point | 15 | 5 |
| contiguous, bridging gaps of up to two points | 15 | 4 |

- **Contiguous only brings back the six's flip:** one rough point splits its top, and on grid G the span is 7840 to
  7840.
- **Bridging two** is as steady as "every point", and still stops at a separate lower hump.
- Sent to C at 00:31; the lead rules which.

## (8) (b) The 28 boosted and diesel rows under the rule

Read on the step dyno as each row's plan asks it (nine fixed speeds, its settle and measure: `tee-dyno --steps`), on
the working branch's tip (sim 1ff0fce0). The window moves none of these builds' tables or curves, so this one reading
is "before" and "after". The span is contiguous, bridging two; on nine steps it equals "every point" on all 28 rows.

| build | speed at peak | band (rpm) | today's point, side | plateau within 2 % (every point) | plateau (contiguous, bridging two) | centre | rule's side |
|---|---|---|---|---|---|---|---|
| boxer-four-turbo-unequal | power | 5800 to 6400 | 6860, **out** | 6860 to 6860 | 6860 to 6860 | 6860 | **out** |
| boxer-four-turbo-unequal | torque | 3600 to 4400 | 3511, **out** | 3511 to 4179 | 3511 to 4179 | 3845 | in |
| diesel-20-common-rail | power | 3500 to 4200 | 3823, in | 3823 to 3823 | 3823 to 3823 | 3823 | in |
| diesel-20-common-rail | torque | 1700 to 3000 | 2494, in | 2164 to 3823 | 2164 to 3823 | 2993 | in |
| flat-plane-v8-39-twin-turbo | power | 7500 to 8000 | 7840, in | 7840 to 7840 | 7840 to 7840 | 7840 | in |
| flat-plane-v8-39-twin-turbo | torque | 3000 to 5750 | 3878, in | 3878 to 3878 | 3878 to 3878 | 3878 | in |
| inline-five-turbo-rally | power | 5500 to 7000 | 6862, in | 6862 to 6862 | 6862 to 6862 | 6862 | in |
| inline-five-turbo-rally | torque | 3500 to 5500 | 2839, **out** | 2839 to 4181 | 2839 to 4181 | 3510 | in |
| kei-660-triple-turbo | power | 6000 to 7000 | 7840, **out** | 7840 to 7840 | 7840 to 7840 | 7840 | **out** |
| kei-660-triple-turbo | torque | 3000 to 4000 | 3880, in | 3880 to 3880 | 3880 to 3880 | 3880 | in |
| pickup-diesel-67-inline-six | power | 2700 to 3074 | 2823, in | 2823 to 2823 | 2823 to 2823 | 2823 | in |
| pickup-diesel-67-inline-six | torque | 1500 to 1900 | 2635, **out** | 2067 to 2823 | 2067 to 2823 | 2445 | **out** |
| rotary-twin-13 | power | 6300 to 7000 | 7840, **out** | 7840 to 7840 | 7840 to 7840 | 7840 | **out** |
| rotary-twin-13 | torque | 4500 to 5500 | 2293, **out** | 2293 to 3878 | 2293 to 3878 | 3085 | **out** |
| straight-six-twin-turbo-30 | power | 5000 to 6800 | 6860, **out** | 6860 to 6860 | 6860 to 6860 | 6860 | **out** |
| straight-six-twin-turbo-30 | torque | 1500 to 5200 | 2168, in | 2168 to 2168 | 2168 to 2168 | 2168 | in |
| supercharged-v8-62 | power | 5800 to 6200 | 5504, **out** | 5504 to 5504 | 5504 to 5504 | 5504 | **out** |
| supercharged-v8-62 | torque | 3500 to 4200 | 3788, in | 2644 to 4360 | 2644 to 4360 | 3502 | in |
| three-cylinder-10-turbo | power | 5000 to 6000 | 6371, **out** | 6371 to 6371 | 6371 to 6371 | 6371 | **out** |
| three-cylinder-10-turbo | torque | 1500 to 4500 | 2718, in | 2718 to 3940 | 2718 to 3940 | 3329 | in |
| tractor-15-inline-six | power | 1600 to 2000 | 1856, in | 1796 to 1914 | 1796 to 1914 | 1855 | in |
| tractor-15-inline-six | torque | 900 to 1300 | 1500, **out** | 1500 to 1500 | 1500 to 1500 | 1500 | **out** |
| turbo-four-20-gdi | power | 4500 to 6200 | 6665, **out** | 6665 to 6665 | 6665 to 6665 | 6665 | **out** |
| turbo-four-20-gdi | torque | 1500 to 4400 | 2147, in | 2147 to 2798 | 2147 to 2798 | 2472 | in |
| twin-turbo-hot-vee-v8-40 | power | 5500 to 6600 | 6664, **out** | 6664 to 6664 | 6664 to 6664 | 6664 | **out** |
| twin-turbo-hot-vee-v8-40 | torque | 2000 to 4500 | 3438, in | 3438 to 3438 | 3438 to 3438 | 3438 | in |
| v6-35-twin-turbo-pickup | power | 5000 to 6000 | 5881, in | 5881 to 5881 | 5881 to 5881 | 5881 | in |
| v6-35-twin-turbo-pickup | torque | 3000 to 4000 | 2595, **out** | 2595 to 2595 | 2595 to 2595 | 2595 | **out** |

- **Misses:** today's point 14 of 28, the rule 12 of 28.
- **Two rows change side, both out to in:**
  - boxer-four-turbo-unequal's torque: the plateau 3511 to 4179 rpm, 668 wide on a band of 800, centre 3845 in it;
  - inline-five-turbo-rally's torque: 2839 to 4181, 1342 wide on a band of 2000, centre 3510 in it.
  Neither plateau is wider than its band, so neither passes by width.
- **No row that passes today fails.**
- **On nine steps 600 to 700 rpm apart**, most power plateaus are one step wide. There the rule reads exactly as the
  point does. The steps are too far apart to read a top's width, which is the predictor grid's question, not this one.

## (9) The lead's amendment (22 Dec 00:40): bridging two, and where it differs from "every point"

**Ruled:** the span is the points within 2 % of the peak that run on from the highest point, bridging gaps of up to two
points (C's parameter, default two). pushrod-v6-38's power carries its own mark, "place: point", and stays on the
point; no other row carries it.

**The rows that change between "every point" and bridging two** (grid after the bake, recomputed for this section).
The net is one more miss, as in (7), but three rows move, not one. All three are torque curves with **two humps**,
whose points reach within 2 % of the peak at both ends with a trough between them:

| Row | Band | Every point within 2 % | Bridging two | V / G / H |
|---|---|---|---|---|
| economy-four-15, torque | 4000 to 4800 | 3262 to 5294, centre 4278: **in** | 5148 to 5294: **out** | the same on all three |
| hot-hatch-16-16v, torque | 5200 to 6000 | 4437 to 6618, centre 5528: **in** | 6037 to 6618: **out** (on H, 4441 to 4587: out) | out on all three |
| big-bore-70-pushrod-v8, torque | 4600 to 5000 | 3103 to 5268, centre 4185: **out** | 4979 to 5268, centre 5123: **in** | the same on all three |

**Why:** "every point" joins the two humps into one span, about 2000 rpm wide. Its centre is the mean of the two humps
and lands in the trough between them, where the curve is more than 2 % below its peak.
- On economy-four-15 and hot-hatch-16-16v that centre falls in the band, so **"every point" passes them on a speed
  where neither engine makes its peak torque.** That is a pass by width, which the ruling forbids. Bridging two stops
  at the trough (ten or more points below 2 %) and reads only the hump that holds the highest point. Both humps miss
  the band.
- On big-bore-70 the same averaging pulls the centre below the widened band (4400 to 5200), so "every point" **fails**
  the hump that sits on the band. Bridging two reads that hump and passes it.

**One thing to watch:** on hot-hatch-16-16v the two humps are within a grid's noise of each other. On grids V and G
the highest point is in the upper hump; on H it is in the lower one. So bridging two reads a different hump on H. The
row is out on all three either way, so it is stable for the gate. But its printed span moves by 1600 rpm between
grids, and the row's text should not be read as a change in the engine.

**After the lead's reading (00:42).** Under the rule as ruled (bridging two), the rows to watch on the 34 NA rows:

| Row | Band | Bridging two, V / G / H (both states the same) | Note |
|---|---|---|---|
| four-cam-v8-50, power | 6500 to 7200 | out (7206 to 7353) / in (7199 to 7346) / out (7214 to 7361) | unstable: the span starts 1 to 14 rpm either side of the band's top |
| two-stage-cam-20, power | 8000 to 8600 | out (8653 to 8827) / out (8819) / in (8487 to 8834) | unstable |
| big-bore-70-pushrod-v8, torque | 4600 to 5000 | in (4979 to 5268) / in (4974 to 5118) / in (4985 to 5129) | **at the band's edge:** 15 to 26 rpm of overlap. On V the span is 289 rpm, 0.7 of the band, so it does not pass by width. It stays on the rule |

The two unstable rows, counted before and after, are the four in (7)'s count.

**Two tops within the share** (hot-hatch-16-16v's torque): C's `peakPlace` returns every span within the share, the
highest point's span first. The row judges the first span and prints the others as "two tops: ...". A span that moves
1600 rpm between grids then reads as a second top changing places, not as a change in the engine.

## (10) (c) filed: tee-validate's row on C's peakPlace, and the page end to end (22 Dec, 01:53 UTC)

**docs/handoffs/patches/p-peak-place-row.patch**, sha256 `17b88bcbc7c4aaa6cf291a10d35f7c12e0e965edff6fde82b0300bdf39b2d89d`. Two commits.

**The tree:** 91c9ca88, then with `git am`, in this order:
- c-dyno-cut-approach (40405db6…), c-build-journal-first (96731b8b…), c-endgesture-reserve (b7d59567…);
- c-peak-place (e1b347d6…);
- p-validation-generator (ba10c55b…);
- p-peak-place-page (005523cf…);
- this patch.

**What it changes.**
- **host (Validation.h, Validation.cpp):**
  - `placePasses(span, low, high)`: the ruled test.
  - `readPlace(target, speeds, values, row)`: measured is the first span's centre. `how` reads "place: A to B rpm, centre C (highest point D)", then "; two tops: ..." for any other span.
  - `ValidationTarget::placePoint`, from the file's `"place": "point"`: the highest point against the range, as before. Any other "place" value is refused.
  - speedAtMaxTorque and speedAtMaxPower go through readPlace on both the steady points and the stepped dyno.
- **tests/host/ValidationTest.cpp** ([validation], no simulator):
  - a plateau wider than its band fails by its centre, though its highest point is in the band (read at the point, it passes);
  - a narrow plateau passes by its centre, though its highest point is out (read at the point, it misses);
  - a span short of the band fails, though its centre is near;
  - two tops; no point; the file's "place";
  - through the stand-in's stepped dyno: 300 and 400 rad/s, centre 350, a pass that the point (300) would miss.
- **report.py:** a stepped row is judged again by the span tee-validate printed (PLACE_TEXT), not by its range.

**Broken by hand:**
- no centre test: fails ValidationTest.cpp:101;
- the highest point read as before: fails :51, :52, :100, :101, :117, :118, :133;
- no reach test: fails :134;
- restored: all pass.

**Measured:**
- build clean, 0 warnings; lint ok (628 sources);
- **the whole default tier: "100% tests passed, 0 tests failed out of 755"**, 12m56s;
- **report.py end to end** (`--bin build/bin`, into a scratch directory): "31 archetypes, 878 targets, 108 missed", in 20m19s.

**The page's speed rows**, as predicted:
- **NA rows: 16 misses of 34.** That is the rule's 15 (section 7, bridging two) plus pushrod-v6-38's power, held to the point (4680 rpm).
  - The two-hump rows read as in (9). economy-four-15's torque: 5148 to 5294, centre 5221, two tops: 3262. hot-hatch-16-16v's torque: 6037 to 6618, two tops: 4437 to 4582.
  - big-bore-70's torque passes, at its band's edge.
- **The 28 stepped rows: 11 misses counted**, against (8)'s 12. The twelfth is tractor-15-inline-six's torque (1500 rpm, out). Its rows have basis "set" (set by its fuel curve), so the page shows them but does not count them.
  - Every stepped row reads as in (8)'s table, span for span.
  - boxer-four-turbo-unequal's and inline-five-turbo-rally's torque pass.

**Against the shipped page:** the shipped page was run at d586682c: 110 of 847 missed. This run has 31 more targets, which are the limiter guard rows put back by p-validation-generator.
- Speed rows that leave the misses: big-bore-70's torque, boxer-four-turbo-unequal's torque, small-block-57-carb's power, flat-plane-v8-45's torque.
- Speed row that joins: straight-six-32-high-rev's power.
- The three quarter-mile rows that also differ are the tree's movement since d586682c, not this patch. The 7.0's time leaves the misses; the roadster's and the rally five's trap speeds join them.

The page itself is not committed. It is generated, and belongs with the window that ships these patches.

**Refiled (22 Dec, 02:15 UTC; sha256 `a474487ac40229560eb868d5ea69ec47ff040138f7f4441c259ffd86fa34b5cd`) on the lead's break at 01:58.** The lead widened the slack to a whole band (`low - 2.0 * half`, `high + 2.0 * half`), and every case still passed: no line held the slack's size.
- **Added:** "the slack is half the band's width on each side". On the band 500 to 540, with a span that reaches into the band:
  - centre 480 or 560, on the slack's edge: passes;
  - centre 479 or 561, just past it: fails.
- **Broken by hand, on the refiled patch:**
  - the lead's whole band fails ValidationTest.cpp:148 and :150;
  - a slack of 0.55 of the band fails :148 and :150;
  - a slack of 0.4 of the band fails :147 and :149;
  - no centre test fails :101, :148 and :150;
  - the highest point read as before fails :51, :52, :100, :101, :117, :118 and :133;
  - no reach test fails :134;
  - restored: all pass (41 assertions).
- **M_PI:** Validation.cpp now uses a local `kPi`, as Dyno.cpp and Measures.cpp have it, so no file under host/src uses M_PI.
- **Measured:** build clean, 0 warnings; lint ok; **the whole default tier "100% tests passed, 0 tests failed out of 755", 12m33s.**
- The report.py commit is unchanged, so the page's run above stands.

## (11) Limiter-marked points left out of the dyno measures: p-place-skips-limited.patch (22 Dec, 13:23 UTC)

**It changes no shipped row.** Measured on 76ce2081's code, the host window as pushed:
- **Fine grids:** every one has a single limiter point, at the top of the curve. Each reads the cut's negative torque (-39 to -235 N m), far outside 2 % of its peak.
- **Stepped plans:** all 14 were run in full with `tee-dyno --steps`, with a LIMITED column added to the CSV in a scratch tree only, then reverted.
  - Marked steps appear on four: diesel-20 (its top step, 25 % of peak power), the pickup diesel (top, 35 %), supercharged-v8-62 (top, 82 %) and the tractor (1895 and 1975 rpm).
  - **None is within 2 % of its peak.**
  - The nearest is the tractor's 1895 rpm step: 469.0 kW, **97.0 %** of its 483.6 kW peak at 1883 rpm, just under the floor of 473.9. Its rows are basis "set": shown, not counted.
- **The maximum rows:** no marked step is the highest, so maxTorque and maxPower are unchanged too.

**docs/handoffs/patches/p-place-skips-limited.patch**, sha256 `872d9b3cd6afb766e8b86a5f283f617e9907b9536094dcca60c86e8d9bf65245`. One commit on c8e3df5b, for the next host window, on C's read of readPlace and the lead's word of 12:56.
- **`steadyPoint(PredictPoint)`:** the steady points now carry `PredictPoint::limited` into the validation's DynoCurve. They dropped it before.
  - **Who else reads that mark:** nothing. The steady points' DynoCurve is local to runValidation, and in it only bestPoint and placeSeries read the mark.
  - The DYNO view and the others that read `limited` (DynoWorkspace, HostSources, Bake.cpp, Predict.cpp) read their own curves, not this one.
- **`bestPoint(points, power)`:** maxTorque and maxPower leave out marked points. When every point is marked, the row is "not measurable".
- **`placeSeries(points, power, speeds, values)`:** a marked point's value is NaN, which peakPlace reads as no point. speedAtMaxTorque and speedAtMaxPower read through it.
- **torqueAt** is as before, and does not read the mark. Its rows are single steps far below their cuts: the turbo four's at 1500 to 6200 rpm, the diesel's at 1750.

**Cases** ([validation], no simulator):
- A marked point inside the share, at 520, would widen the span from 480–510 to 480–520 and pass the band 515 to 545. Marked, the span stops at 510 and fails. Unmarked, the same curve passes.
- The highest point leaves out a higher marked one, by torque and by power. With every point marked, there is none.
- The steady point keeps the predictor's mark.

**Broken by hand:**
- placeSeries ignoring the mark fails ValidationTest.cpp:183, :188, :189;
- bestPoint ignoring it fails :209, :210, :213;
- steadyPoint dropping it fails :222;
- restored: all pass (56 assertions).

**Measured:** build clean, 0 warnings; lint ok (637 sources); **the whole default tier "100% tests passed, 0 tests failed out of 774"**, 22m18s.
