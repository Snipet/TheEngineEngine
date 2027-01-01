# Why a knock read moves by degrees for a change of one part in 100,000 (S1, for C; VER-F and P read)

Asked by the lead, 1 Jan 2027, 05:17 UTC. A study, no patch. The two points are VER-F's: `v6-35-na` at 3314 rpm, pedal 0.25; `v12-65` at 4257 rpm, full.

**In short** (05:35 UTC; more to come). **At both points the engine does not knock.** The read is the retard the point before left, given back at 2 degrees a second; the nudge only moves the moment the dwell ends. Where an engine does knock, today's window reads it within 0.1 degree. So the read wants its history taken away, not a longer window, not a count of knocks, not another quantity.

## What was found

All on the window's `sim` faccf7a1, by VER-F's nudge, with a scratch copy of `Predict.cpp` that logs each cycle. Nothing of it is filed.

**1. The two points, five bakes each.** Reckoned: each cylinder's retard at the point's first moment less 2 degrees a second, no knock, averaged as the bake averages it.

| | begins with, degrees | held, s | knocks in the dwell | read | reckoned |
|---|---|---|---|---|---|
| V6, 3314 rpm, pedal 0.25, 0 | 11.0 to 11.8 | 4.20 | 0 | 5.114 | 5.119 |
| +1e-5 | 11.0 to 11.8 | 5.50 | 0 | 2.515 | 2.525 |
| +2e-5 | 11.0 to 11.8 | 4.85 | 0 | 3.824 | 3.832 |
| -1e-5 | 11.0 to 11.8 | 5.90 | 0 | 1.744 | 1.751 |
| -2e-5 | 10.2 to 11.8 | 4.63 | 0 | 4.001 | 4.015 |
| V12, 4257 rpm, full, 0 | 11.3 to 13.2 | 5.86 | 0 | 2.488 | 2.496 |
| +1e-5 | 11.4 to 13.3 | 6.60 | 0 | 1.310 | 1.308 |
| +2e-5 | 11.3 to 13.3 | 6.68 | 0 | 1.120 | 1.126 |
| -1e-5 | 11.3 to 13.2 | 6.62 | 0 | 1.220 | 1.233 |
| -2e-5 | 11.3 to 13.3 | 6.60 | 0 | 1.253 | 1.250 |

**Where it comes from:** the curve's eight speeds are dealt to three instances; the one that runs these points has just run 1000 rpm, where the engine knocks hard and holds 11 to 15 degrees.

**Why the dwell ends early:** once `knockLimited` is set (the retard at 0.5 or more: the leftover sets it in the first cycle), `Rig::point` stops when two windows' TORQUES agree within 1 %. A retard falling 2 degrees between the windows can pass that. The other branch asks that the retard be steady; this one does not.

**The proof:** the retard put to 0 as each point begins: both points read 0.000, nudged and not; on the V6 every speed from 2543 rpm up, on the V12 from 3171 up.

**How common:** of the points called knock-limited in those five bakes, 69 of 114 on the V6 and 36 of 126 on the V12 had no knock in the dwell.

**2. Where the engine does knock the read is steady.** The V6 at 1771 rpm and the V12 at 2086, full pedal, the retard begun at 0, 41 runs each (20 nudges either way), 40 s:

| window, from 6 s on | V6 read (sd), degrees | V12 read (sd) |
|---|---|---|
| 2 s (the bake's own two windows) | 3.644 (0.071) | 2.201 (0.048) |
| 4 s | 3.660 (0.042) | 2.198 (0.032) |
| 8 s | 3.672 (0.033) | 2.204 (0.023) |
| 16 s | 3.667 (0.021) | 2.198 (0.015) |
| the first 10 knocks (1.2 s; 0.6 s) | 3.644 (0.083) | 2.180 (0.062) |
| the first 40 (5.0 s; 2.6 s) | 3.665 (0.042) | 2.201 (0.046) |

All 41 lie within 0.2 degree of the mean at every window. A count of knocks does as well as the time that holds them, no better.

**3. The control.** Per cylinder; a knock takes 1.5 to 3 degrees, 2 a second are given back. Once settled a cylinder knocks every 0.77 s (sd 0.20): nearer a sawtooth than I had thought, with some scatter, the cylinders not in step. The mean over the retarded cylinders and over all are the same wherever all knock.

**4. The coin is there and does not matter.** The nudged runs part from the unnudged (a cylinder's retard by over 0.5 degree) after 2.4 to 5.9 s, and the mean does not care.

**5. Entering a point makes knocks of its own.** Started fresh, the V12 at 2086 rpm reads 3.58 over 2.1 to 4.1 s and 2.20 from 6 s on. So a cure is best judged against a long hold: below.

## The cures, against a long hold

The long hold: every cell of the spark stage, the retard begun at 0, held 40 s at least, the last 30 s read. Each form baked three times (unnudged, +1e-5, -1e-5).

- **A:** the retard to 0 as the point begins. **B:** to 0 at the first counted cycle, once the settling cycles are over. **C:** nothing zeroed; the dwell may not end while the two windows' mean retards differ by over 0.3. **D, with B:** no point ends before it has counted two windows.

| | worst error, degrees | false cells in three bakes | worst spread over the nudges | points a bake | engine time a bake, s |
|---|---|---|---|---|---|
| V6, today | 5.11 | 24 | 3.37 | 25 | 120 |
| A | 0.26 | 0 | 0.28 | 17 | 58 |
| B | 0.18 | 0 | 0.15 | 17 | 57 |
| C | 0.15 | 0 | 0.15 | 17 | 90 |
| B and D | 0.18 | 0 | 0.15 | 17 | 76 |
| V12, today | 7.34 | 33 | 2.06 | 35 | 177 |
| A | 0.19 | 0 | 0.30 | 24 | 108 |
| B | 0.35 | 1 | 0.54 | 24 to 25 | 102 |
| C | 0.67 | 3 | 0.17 | 25 | 138 |
| B and D | 0.35 | 1 | 0.50 | 24 to 25 | 124 |

(A false cell: 0.5 degree or more where the long hold reads less. The V12's one is 0.54 against 0.19.)

**The two turbos** (`turbo-four-20-gdi`, `rotary-twin-13`) have another thing in them, next section, so their worst errors say nothing of the form. Their false cells in three bakes: today 3 and 7; A 2 and 0; B 4 and 0; C 1 and 0; B and D 3 and 0. VER-F's rotary point, 4829 rpm at its top step: today 3.45, 4.27, 4.93; A 2.00 to 2.83; B 2.07 to 2.28; B and D 1.64 to 2.28; C 1.23 to 1.33; the long hold 0.93.

**What D is for.** Begun at 0, a cell that barely knocks (the four at 4143 rpm, 0.79 in the long hold) can settle in under a second before its first knock, and read 0. Today the leftover held it there for seconds.

**Judgement: B and D.** It is the shortest that does not need the leftover to keep a marginal point watched. A and C would do. C's ramp is still wanted for the marginal cells: they read 0 or 0.9 by the draw under every form.

## A second thing, on turbos near their spool: minutes, not history

The long hold reads 14.9 at the four's 1786 rpm and the rotary's 1957, full pedal, where every bake reads 5 to 11. One point alone, held 180 s, two runs each, the retard averaged over 2 s:

| s | 4 | 8 | 20 | 40 | 60 | 80 | 100 | 180 |
|---|---|---|---|---|---|---|---|---|
| rotary, 1957 rpm | 3.3 | 7.0 | 9.7 | 11.9 | 13.6 | 14.4 | 14.7 | 14.9 |
| turbo four, 1786 rpm | 4.0 | 5.7 | 6.5 | 7.5 | 8.9 | 11.6 | 14.9 | 14.9 |

The manifold climbs with it: the four from 1.49 to 2.18 atm, the rotary from 1.35 to 1.55. READ as: later spark, hotter exhaust, more boost, more knock. The cell is written at the load the point had, so 5.4 degrees at 1.49 atm is a fair pair for that load; the table does not have the load the held engine ends at. Whether a car would hold that for a minute and a half is not this page's. N2's and N4's ground: a card, not a part of this cure.

**N4's answer (06:37):** the four's climb is the engine's own loop, with no control to stop it: the gate shut, the target not reached; with knock control off it stops near 52 kPa. A real ECU would lower its target: a card. The rotary does not climb on N4's tree.

## The rotary at 4829 rpm: why a pull stands at 1.62 atm and the bake lower

Two states of its sequential turbos, not overshoot. Full pedal, no table:

| | the second turbo's shaft, rpm | boost, kPa | knock |
|---|---|---|---|
| held from fresh, to 40 s | 83,000 to 94,000 | 42 to 47 | none for 20 s, 13 knocks in 40 s |
| pulled at 1000 rpm/s, 4800 to 5200 | 9,000 to 15,000 | 56 to 65 | yes; 8.6 degrees at the most |
| pulled at 250 rpm/s, from 4900 | 84,000 to 92,000 | 43 to 45 | stops as the second joins |

The bake holds the engine after the changeover; a fast pull is still before it. **N4: not meant.** The second turbo waits for a shaft speed it never has or for 1 s past 4500 rpm; with 0.2 s it joins near 4900 and the retard there goes from 5 degrees to 0. N4 makes that file. So this is no ground for a rule of C's.

## All 29 builds with a baked table

The spark stage as today and with B and D, one bake each, unnudged; the full-load torque on each table, 16 speeds, one run each. Every cell: `probes/s1-knock-29-builds.txt`. VER-F's own count, by knocks, stands beside it: 94 of 487.

**77 of the 511 reads of 0.5 or more (15 %) are false:** under 0.5, or never reached, with the cure.

| build | reads of 0.5 or more | false | the most a false cell takes, its margin in it | engine time, s | most torque back |
|---|---|---|---|---|---|
| economy four | 20 | 11 | 6.7 at 3271 rpm | 116 to 74 | +0.9 % at 3120 |
| V12 | 20 | 11 | 9.5 at 2086 | 179 to 122 | +1.2 at 4547 |
| high-rev six 3.2 | 17 | 9 | 6.3 at 3871 | 120 to 71 | +1.3 at 3680 |
| 1.8 roadster | 17 | 9 | 3.3 at 3443 | 108 to 70 | +1.0 at 3280 |
| V6 3.5 | 17 | 8 | 7.1 at 3314 | 119 to 76 | +1.0 at 2440 |
| air-cooled six | 15 | 7 | 3.2 at 3314 | 97 to 69 | +0.2 |
| V10 | 11 | 6 | 2.9 at 4171 | 78 to 54 | +0.8 at 4453 |
| supercharged V8 | 16 | 6 | 3.0 at 3100 | 99 to 85 | +0.4 |
| four-cam V8 | 17 | 4 | 4.2 at 3657 | 115 to 96 | +0.8 at 3480 |
| mild six; rotary twin; flat-plane turbo; VR6 | 46; 22; 18; 6 | 2; 2; 1; 1 | 3.0; 3.5; 2.6; 2.5 | | under the noise |
| the other 16 | 269 | 0 | | | |

- The torque is a held point's. On builds with no false cell it moves by up to 0.8 % either way, and by 3.5 to 3.8 on the hot vee and the turbo four near their spool: that is the noise to read the table by. So some 1 % back, in the middle of the range, on five or six unblown engines.
- **Engine time in all: 4130 s to 3948.** A build with no knock pays for D: 10 to 28 s on the big-block.
- **A pull's load against the bake's** (1000 rpm/s, shipped tables, from 1700 rpm up): over it by 10 % on the rotary (4829), 7 on the flat-plane turbo (4829), 6 on the hot vee (4929), 5 on the turbo four (4143); every other build within 3. Under it by 18 to 47 % on most of the blown near their spool, which does no harm. Why the three others stand over was not looked into.

## The mild six (`straight-six-twin-turbo-30`), VER-F's four nudges

No form mends it or spoils it. Its quarter pedal at 1814 rpm truly reads 0.5 to 1.0 (every form), and the next pedal down 9.7. The bake goes on to the next pedal only if the read is 0.5 or more: with B one of five draws read 0.49, and a cell of 11.9 degrees was never measured. Today and with A and C no draw of mine fell under; VER-F's did with A. It is the cascade's bar: C's 0.25 mends it, as VER-F says.

## How my predictions did

1 in part (random gaps, but sd a quarter of the mean, not half). 2 missed (the spread is 0.05 to 0.07, not 0.4 to 1.5). 3 missed. 4 missed (it holds within 0.2 already). 5 right. 6 right, and it does not matter. 7 right, and it is nearly the whole. 8 not run: not needed.

## Predictions, written at 05:18:33 UTC from reading alone, before any run

What I read: `sim/ecu/knockctl.fm`, `sim/combustion/knock.fm`, `combustion.fm`; `Rig::point` and `knockRetard` in `host/src/Predict.cpp`; `bakeKnockLimitAt` in `host/src/Bake.cpp`.

1. **No limit cycle: a random process.** Each cylinder has its own retard: up 1.5 to 3 degrees at a knock, down 2 degrees a second. Each charge draws its own heat, spark and burn from the engine's random stream, so whether a cycle knocks is drawn each time. The knocks of a cylinder will come at irregular gaps (the spread of the gaps at least half their mean), about one a second a cylinder once it has settled, by the balance of 2 degrees a second.
2. **The window cuts it short.** The bake takes two windows of 1 s: some 10 to 15 knocks on the V6, twice that on the V12. The read's sd over nudges: 0.6 to 1.5 degrees on the V6, 0.4 to 1.0 on the V12.
3. **The read is a mean over the cylinders that are retarded at that moment, not over all** (`knockRetard`): a cylinder that reaches 0 leaves the mean and lifts it. I expect this to add to the spread where few cylinders knock, and a mean over all the cylinders to be steadier by a quarter or more.
4. **Longer windows:** the spread falls as one over the root of the time: at 8 times the window (16 s) still over 0.2 degree on the V6.
5. **A fixed count of knocks** does no better than the time that holds as many.
6. **A coin:** yes, at the single cycle. The same random numbers are drawn with and without the nudge, so the runs agree until one marginal cycle knocks in one and not in the other; from there the two retards part by a step and the later cycles are other cycles.
7. **The history:** the retard itself. A point starts with the retard the last one left, which sheds 2 degrees a second, so up to 7.5 s, while the read may be taken over the first 2 s, as soon as two windows' TORQUES agree within 1 %. I expect the start's retard to move the read by more than the walls or the manifold do.
8. **A continuous margin** (the end gas's integral at the burn's end, each cycle, with knock control off) will hold within the equal of 0.2 degree in the time the bake spends today.

## Why three blown builds outrun their bake's load in a pull (the lead, 06:55)

**Prediction, written at 06:56:08 UTC.** Known to me: the pulls' boost in the table above, on the window's `sim`, which swings above and below the bake's load with the gate's opening, every 400 to 600 rpm. Not run yet: anything on N4's stack, a slower pull, a hold.
- It is the gate's loop ringing after the spool, not heat and not the dwell: a hold of 12 s will stand within 2 % of the bake's load on all three, and a pull at 250 rpm/s will ring less over the same speeds.
- The ring dies: its first crest 10 to 15 % over the hold, and under 3 % from 2 s after it on.
- On N4's stack without the stroke file the crest is as high or higher; with `n4-gate-stroke` it is lower by a third or more.

**Read, 07:00 UTC. It is the gate's loop ringing after the spool: a transient, not heat and not the dwell.** Full pedal, no table, from 1500 rpm. `sim`: the window's faccf7a1; N4's 17 files, 5cba88a8; with `n4-gate-stroke`, f58b3404; with `n4-four-spring-45` and `n4-outlet-heat` too, 6cbeda86; each with its own builds. The manifold's crests over the same engine held 8 to 12 s at the speed in the first column, by the speed they fall at:

| build, held at | `sim` | pulled at 1000 rpm/s: crests | at 250 rpm/s: most |
|---|---|---|---|
| flat-plane turbo, 4829 (2.268 atm) | window | 4353 +9 %, 4853 +6, 5353 +4, 5853 +2, 6353 +1 | +2 % |
| | N4's 17 | 4553 +4, 4853 +3, 5253 +2, 5653 +1 | +1 |
| | with the stroke | 4553 +7, 4953 +4, 5453 +3, 5853 +1 | +2 |
| | with all | 4453 +6, 4953 +4, 5353 +2, 5853 +1 | +2 |
| hot vee, 4929 (2.169) | window | 3853 +8, 4453 +8, 4953 +6, 5553 +4, 6053 +3, 6553 +1 | +1 |
| | N4's 17 | 3353 +5, 3653 +4, 3953 +2, 4353 +2, then +1 | +1 |
| | with the stroke; with all | 3353 +8, 3753 +4, 4153 +3, 4553 +2, then 1 to 2 | +2 |
| turbo four, 4143 (2.179) | window | 3753 +7, 4153 +6, 4653 +5 | +1 |
| | N4's 17 | 3353 +5, 3853 +4, 4353 +3 | +2 |
| | with the stroke | 3453 +7, 3953 +5, 4353 +4 | +3 |
| | with all | 3453 +9, 4053 +5 | +3 |

- **The dwell is right:** held 8 to 12 s and 24 to 30 s the three stand at the same load within 0.1 %, and at the bake's own (within 1.5 %).
- **The boost swings both ways** in the window's pulls, as the gate opens and shuts (0.03 to 0.57 on the flat-plane), every 0.4 to 0.6 s: the troughs between lie 2 to 5 % under the hold, about half as deep as the crests are high. It dies over some four to six crests.
- **At 250 rpm/s it is 1 to 3 %.** The faster the engine comes through its spool, the harder it rings.
- **N4's 17 files lower the first crest** (9 to 4 %, 8 to 5, 7 to 5) and on the vee and the four bring the spool, and so the ringing, earlier. **The stroke file puts most of that back on the first crest** (7, 8, 7 %); the later ones stay under the window's.
- **On N4's whole stack the turbo four does not ring so much as stand high:** from 3350 to 4650 rpm, 1.3 s, its manifold stays 4 to 9 % over the hold with no trough under it.
- **For C:** the slope above a row's last load covers a real transient, of some 7 to 9 % for some two tenths of a second after a hard spool, and 2 to 6 % on the next crests; on N4's four some 4 % for over a second. It is not a fault with one owner. Whether a real gate rings so is N4's and N3's to judge: I know of no figure.
- **The rotary** stands over its hold by 15 to 19 % on the window and 12 to 13 on N4's, because its second turbo is late (above), not by ringing.

**My prediction:** right on the ringing, the hold and the slow pull. The crest was 7 to 9 %, not 10 to 15, and lasts longer than I said (+2 to 3 % two seconds after the first). **Wrong on N4's files, both ways:** the 17 lower the crest, and the stroke raises it.
