# The tables' window's combo reds, bisected (31 Dec; the lead's ruling of 05:54)

The soak on 1d41b0ad had 52 combo rows red against "excess over its firing periods". The judge is X's, unchanged
since 24 Dec. The same rows were 0 red on 2ad8e81, so the window's sim or content moved them. This page names which
commits moved which rows.

**Method.** One `tee-tests-combo` was built at 1d41b0ad. The hidden "nightly bound's proof" case is the nightly's own
judge; it was pointed at each point's own `sim/` and `content/`. There are 25 points: 2ad8e81, each of the window's
23 commits that touch sim/ or content/, and 1d41b0ad with its bake. Twelve rows: the eight over 1.25 and four thin
ones. The tool is `probes/n1-combo-bisect/`; the grid is `data/n1-combo-bisect-1d41b0ad.txt`.

**Checks.** At 1d41b0ad the grid reproduces K's soak to the digit on all twelve rows. At 2ad8e81 all twelve are under.
The flat-plane's shift 1-2 window prints over at both ends (3.12 / 2.30, then 3.55 / 2.33), so I follow its shift 2-3.
Whether the nightly holds shift 1-2 as known is passed to X.

## WITHDRAWN AS A NAMING (31 Dec 06:30; the lead's ruling of 06:23)

**No patch is named from this grid.** Every cell is ONE PLAYED DRAW (copy 0, no seed). VER-S's medians over 40 draws
show that draw to be a coin on these rows:
- the small four valve+fuel+ecu: median 2.58 to 2.25, NOT grown, where the played draw went 1.82 to 3.57;
- the V8 tour custom+fuel+ecu: median 2.38 to 2.45, NOT grown, where the played draw went 2.83 to 4.83;
- the flat-plane as built's 2-3: median 1.39 to 2.26, GROWN, so it is real. VER-S traces it by median.
A row is bisected by its median over 20 draws or more, and only once it is shown to have grown.

What the played grid can still say is the SHAPE:
- **Jumping about, coin-like:** rows 2 to 5 (the small four, the V8 tour, the dual-turbo V8, the mild six
  custom+boost+car).
- **One step that stays, worth a median:** rows 6 to 8 (the mild six's three pull triples, at c6c43146 by their
  bound, then at 82d6b6de) and rows 9 to 12 (one step at 82d6b6de).

The table below is kept as the data it is: played draws.

### The rows by their MEDIANS (VER-S, 40 seeded draws after the first block, 31 Dec 06:58 to 07:05)

Before the window, then on it:
- **Row 4** (intake+fuel+ecu, dual, pull): the cut's median is 2.68, then 2.85. The 10th to 90th percentiles are 2.02 to 3.32, then 2.00 to 3.55. **Not grown**; its bound fell.
- **Row 5:** not grown (the lift 2.62 to 2.56, the limiter 2.99 to 3.04).
- **Row 6** (wallHeat+boost+fuel, mild six, pull): every event within about 0.15, the largest move the 2-3 (2.23 to 2.38). **Not grown.**
- **Rows 7 and 8:** VER-S is drawing them.
- **The flat-plane:** it is P's bake, and by the median the CAM map: the new cam with the old knock table gives 1.95, the old cam with the new knock table 1.47, both new 2.26. D's clutch hold has no share in it.

So by the lead's rule (bisect only a row whose median has grown), none of rows 4 to 6 is bisected.

### (data: played draws) The commits that move a row's played excess over bound by more than a tenth

| commit (author) | what it says | rows moved over 0.1 (the change in excess/bound) |
|---|---|---|
| df5fde86 (S1) | each valve event once a cycle | flat-plane +0.20 (excess) |
| 1baca04f (S1) | the cams' maps by averaged speed | flat-plane -0.22 (excess) |
| 1332a0d4 (HEAT) | the coolant takes the engine's own heat | flat-plane +0.31 (excess); small four +0.14 (both); V8 tour -0.24 (BOUND 3.30 to 4.82) |
| db1088b0 (H2) | the idle valve's integral empties at a stand | small four +0.41 (excess 2.71 to 3.79); V8 tour +0.15; mild six custom+boost+car -0.26 (BOUND 2.89 to 4.80) |
| c6c43146 (D) | the car's speed and wheels in double | small four -0.36; dual-turbo V8 -0.29 (BOUND 2.58 to 4.92); the mild six's three pull triples +0.25 each (BOUND 2.53 to 2.09) |
| ab2d2670 (HEAT) | three slow states in double | flat-plane -0.29 (excess); mild six custom+boost+car +0.13 (both) |
| 82d6b6de (HEAT) | the exhaust pipes' walls in double | **eleven of twelve rows up**, +0.12 to +0.52 (excess, with the bounds moving); the flat-plane +0.12 |
| 9a23e953 (G) | a main pipe scatters only as a muffler's inlet | flat-plane +0.22 (excess) |
| 79a6e3fa (H2) | an engine cranks on no less than its last idle valve | V8 tour +0.65 (excess 2.61 to 4.83); dual-turbo V8 +0.51 (excess 2.23 to 3.65) |
| 92f1df3a (D) | a dry clutch holds its engine | flat-plane -0.26 (excess) |
| 1d41b0ad (P) | the calibration baked | **flat-plane +0.87** (excess 1.38 to 3.17) |

**Where each red row's played draw was last made red (not a naming):**
- 82d6b6de: the small four, the mild six's custom+boost+car, its three pull triples and the four thin rows;
- 79a6e3fa: the V8 tour and the dual-turbo V8;
- the bake 1d41b0ad: the flat-plane as built.

**The reading, as a reading.** The rows move both ways at many commits. The commits that change only precision move
them as much as those that change physics: 82d6b6de moves eleven rows up, c6c43146 moves rows by +-0.25 to 0.36, and
ab2d2670 by -0.29. The reference's own five copies spread by about +-30 % (the flat-plane's whole-run copies at
1d41b0ad: 1.17 to 1.78). So the combination row's excess behaves as one draw from that scatter, and a numerically
neutral change redraws it. That is a reading of the grid, not shown by a cut. Whether the judge reds a healthy
engine at this rate is X's T1. Where only the BOUND moved, the reference's copies moved:
- 1332a0d4 on the V8 tour;
- db1088b0 on the mild six's custom+boost+car;
- c6c43146 on the dual-turbo V8 and the three pull triples.

Next, (B): the flat-plane as built at its 2-3 shift, by ear and measure, the window against 2ad8e81.

## The large diesel's new "cut" event: one commit, and it stays (31 Dec 06:38)

Rows: engine.wallHeat+car.model+sound.model and engine.wallHeat+exhaust.model+car.model, large diesel, pull. One
played draw a point, the row's own windows (BOUNDPROOF_DT=0), at all 25 points (`data/n1-diesel-cut-bisect.txt`).
- No "cut" window at any of the 22 points up to 79a6e3fa.
- From **92f1df3a** (D: "a dry clutch holds the engine it is fitted to: 1.35 times") on, both rows have it: 1.17 at
  10.648 s and 1.21 at 10.691 s, under their bound 2.34.
- At the same commit the first row's first 2-3 shift goes 1.47 to 2.62 (bound 2.31, click-shift-cut), and its 1-2
  comes earlier, at 6.371 s instead of 6.499.
An event appearing at one commit is not a coin redrawn. The commit is named as the event's source, not as a fault;
what the cut is, is D's to read.
- X's measure (31 Dec, after 06:44): the "cut" is engine.flags bit 2, an **overrun fuel cut**, at 10.678 to 10.870 s
  after the lift. The old sim has none. X's reading: the pull runs about 3 % faster (2423 to 2499 rpm at the 2-3) and
  may cross the overrun cut's threshold. This is a reading, not a finding; the threshold is not yet shown.
- X's correction: the small four's 2.19 "before" was its START event. Its 3-2 read 1.82.

## (B) The flat-plane V8 as built, the pull, its 2-3: by measure (31 Dec 06:43). I cannot listen: the clips are here for a person to hear

Probe `probes/n1-combo-bisect/ear-probe.cpp.txt`. It plays the corpus build through the pull at seven start nudges
(dT 0, +-0.03, +-0.05, +-0.07 K), finds the 2-3 change and the clutch's closing (its slip under 2 % of the engine's
speed), and writes the audio from 0.5 s before to 1.0 s after. There are four points: before the window; before D's
clutch; after it; and the window with its bake. Medians of the seven:

| point | the shift (change to closed) | the shaft's most torque | largest sample step at the closing | rms 20 ms at the closing | 4-16 kHz: the shift's loudest 40 ms over the 0.4 s before |
|---|---|---|---|---|---|
| 2ad8e81 (before the window) | 0.021 s | 5048 N m | 0.123 | 0.0998 | +7.4 dB |
| 79a6e3fa (before D's clutch) | 0.021 s | 5056 | 0.107 | 0.1000 | +7.1 dB |
| 92f1df3a (D's clutch) | **0.011 s** | **5811** | 0.108 | 0.1015 | +8.0 dB |
| 1d41b0ad (the window, baked) | 0.011 s | 5832 | **0.090** | 0.1043 | **+4.8 dB** |

**Read, by measure:**
- D's clutch halves the shift and raises the driveline's peak torque by 15 %. That is a quicker, harder shift, as D
  measured.
- The audio does not get a louder click. The largest sample step at the closing falls over the window (0.123 to
  0.090), the level round the closing rises only 0.4 dB, and the shift stands out in the treble by less on the
  window (+4.8 against +7.4 dB). D's clutch adds under a dB of that; the bake takes some 3 dB off.
- So the row's excess over its firing periods grows while the shift's own step and treble do not. That fits the
  lead's alternative: a shorter, harder shift, and the engine's running around it changed by the bake.
- A listener's word is still wanted. Rendered audio is not committed (the project's rule), so the clips went to the
  owner in N1's session. To make them again: `probes/n1-combo-bisect/ear-probe.cpp.txt` and `ear.sh`, on
  tee-tests-combo built at 1d41b0ad, at the points' own sim/ and content/ (TEE_SIM_DIR, TEE_CONTENT_DIR), EAR_DT
  "0 -0.07 -0.05 -0.03 0.03 0.05 0.07". Each clip is 1.5 s, the change at 0.5 s. The measures are in
  `data/n1-flatplane-23/measures.txt`.

### (B) the third column: D's closing law (31 Dec 07:06; D's message stamped 07:09)

D's law, `probes/d-clutch-closing-b6bf806d-sim.diff`, applied over 1d41b0ad's sim (D checked that this gives
b6bf806d's sim exactly), with 1d41b0ad's content (the window's tables). The same seven nudges. Data:
`data/n1-flatplane-23/measures-d-law.txt`.

**Predicted (07:04):** the shift goes back to 0.021 s and the peak shaft torque to about 5050 N m (column b), and the
bake's part stays. **Both right.** Medians of seven:

| point | the shift | the shaft's most torque | step at the closing | rms 20 ms at the closing |
|---|---|---|---|---|
| 79a6e3fa (before D's clutch) | 0.021 s | 5056 N m | 0.107 | 0.1000 |
| 1d41b0ad (the window, baked) | 0.011 s | 5832 | 0.090 | 0.1043 |
| **D's law over 1d41b0ad** | **0.021 s** | **5059** | 0.090 | 0.1018 |

The treble, re-read for all columns by one script (`probes/n1-combo-bisect/ear-band.py`; `data/n1-flatplane-23/band-all.txt`).
Its windows are its own: the loudest 40 ms from the change to +0.1 s, and the mean of the half second after, each over
the 0.4 s before. So read its columns against each other, not against the table above:

| point | the shift over the 0.4 s before | the half second after over it |
|---|---|---|
| 2ad8e81 | +7.0 dB | +2.5 dB |
| 79a6e3fa | +6.8 | +2.9 |
| 92f1df3a | +6.5 | +2.5 |
| 1d41b0ad | +5.5 | +3.8 |
| window code, `main`'s tables | +6.5 | +2.5 |
| **D's law** | **+5.2** | **+3.5** |

**Read:** D's law takes back what D's clutch did to the shift: its length and its torque are column b's to the
digit. It keeps what the bake did: the shift stands out less, and the half second after is about 1 dB brighter. Spark
through the shift is unchanged: live retard about 1.9 deg, advance about 21 deg.

### (B) continued: the same code, only the tables differ (31 Dec 06:5xZ; the lead's 06:38)

**P's answer on the middle points:** a combo run uses a table as it stands, and no bake service runs. So the grid's
middle ran `main`'s tables in force beside each commit's sim. "The bake moved it last" means **the window's tables came
into force there**. VER-S's medians agree: the flat-plane's 2-3 grows with the tables, not the code.

The setup: P's one-build variants (`probes/p-variants-3.9/`) over 1d41b0ad's content, all on 1d41b0ad's sim; seven
nudges each; the probe now also reads `ecu.knockRetard`, `ecu.advance` and `ecu.knockTable` through +-0.5 s of the
change. Medians of seven (`data/n1-flatplane-23/tables.txt`):

| set | knock retard | advance | step at the shift | treble over the 0.4 s before | treble, half second after (abs.) |
|---|---|---|---|---|---|
| 2ad8e81 (old code, `main`'s tables) | 7.0 deg | 20.3 | 0.118 | +7.4 dB | 1.8 dB |
| window code, `main`'s tables (both-main) | 6.9 | 20.9 | 0.118 | +8.0 | 2.3 |
| window code, `main`'s knock (knock-main) | 6.8 | 20.4 | 0.103 | +4.8 | 3.6 |
| window code, `main`'s cam (cam-main) | 2.4 | 20.7 | 0.104 | +7.7 | 3.2 |
| 1d41b0ad (window code, window tables) | 1.9 | 21.1 | 0.095 | +4.8 | 4.1 |

**What it says:**
- **The total spark through the shift is the same** (advance some 20 to 21 deg in every set). My prediction ("the
  window's retard several degrees, `main`'s 0") was WRONG the other way round. With `main`'s all-0 knock table the
  live knock retard is about 7 deg, the knock controller reacting. With the window's table it is about 2 deg: the
  table now gives the retard ahead of time. So the window does not run later spark at the shift; it takes its retard
  from the table instead of the controller.
- **The code alone sounds like 2ad8e81** (both-main against 2ad8e81: a similar step, treble and half second).
- **The window's tables make the half second after the shift BRIGHTER**: +1.8 dB in 4-16 kHz absolute, each table
  about 1 dB. The shift stands out less against it (the cam rows carry most of that: +7.7 against +4.8).
- **Not a click at the shift:** its largest step is the smallest with the window's tables (0.095).
- ~~ONE THING STILL OPEN~~ **READ (31 Dec 06:53): it is the rev limiter, on every column.** 0.44 to 0.50 s before the
  change (about 8.2 s), the largest sample step is about 0.2, some 8 times the local median, with either of the
  window's tables. With `main`'s tables on either code it was about 0.14, 5 to 6 times. I said it was something just
  ahead of the shift, sharper with the window's tables. Read with the probe's PRE lines (`data/n1-flatplane-23/pre-limiter.txt`,
  five columns at dT 0, -0.05 and +0.05):
  - On every column the engine is at full throttle and on its limiter for the half second before the 2-3. Speed is
    822 to 839 rad/s against a redline of 837.76. engine.flags goes 0 to 3 (limiter and fuel cut) about every 10 ms,
    and ecu.flags goes 1024 to 1027. The largest step falls on one of those edges, 3 to 7 ms from it, every time.
  - The step at the edge, at the three nudges: 2ad8e81 0.218 / 0.205 / 0.146; 1d41b0ad 0.177 / 0.173 / 0.198; window
    code with `main`'s both tables 0.174 / 0.161 / 0.189; `main`'s cam 0.179 / 0.262 / 0.210; `main`'s knock 0.221 /
    0.169 / 0.212. The ranges overlap on every column, so three draws show no difference by table or by code. The
    "0.2 against 0.14" I gave above is withdrawn as a coin: the step is the limiter's edge, and which edge lands
    largest is a draw.
  - My prediction was wrong: I said a jump in spark advance, with no limiter. It is the limiter. One table difference
    can be seen in passing: with `main`'s cam table (2ad8e81, both-main, knock-main) ecu.advance jumps from about 20 to
    25 degrees for one 10 ms row at the cut's edge. With the window's cam table it holds at about 20.5. This is not
    yet shown to be heard.

Clips, given to the owner in N1's session, not committed: e (window code, `main`'s tables), f (`main`'s knock), g
(`main`'s cam), beside d (window) and a (2ad8e81). Each is 1.5 s, the change at 0.5 s; the clip's first half second is on the limiter (above). To make them again: as above, with TEE_CONTENT_DIR at 1d41b0ad's content overlaid with
`probes/p-variants-3.9/<variant>/`.
