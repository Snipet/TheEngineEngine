# A knock that no retard stops: the V12 at 1000 rpm, a quarter pedal (S1, for the lead, C and VER-F)

Asked 1 Jan 2027, 08:47 UTC. A study, no patch.

**In short** (09:04 UTC). **It is ours, and it is the cam, not the spark.** At light pedal and low speed the manifold stands near the outside's pressure, so the baked intake cam map takes the engine for fully loaded and asks the full pedal's advance, 50 degrees on the V12. The overlap then draws burned gas back: a fifth of the charge at a quarter pedal, two fifths at 0.15. That charge is 90 to 190 K hotter, and lights. Retard does reach the cylinder and does help, up to a point; the table's 40 degrees is past it: there the charge lights BEFORE the spark, at full strength. P found the cam at light pedal on `first` near idle (`p-bake-steady.md`, 3p) and N3 saw the knock across the fleet (`n3-fleet-census.md`); nothing was built. A trial of one bound in `ecu1.fm` gives back 40 to 70 % of the torque at 0.15 pedal and 1000 rpm on three engines and takes the jagged cells out of two rows and one of the two out of the V12's.

All on the window's `sim` faccf7a1, scratch probes, one run each.

## 1. Light pedal against full, at one speed and nearly one load

`v12-65`, 1000 rpm, no spark table, no retard, every cylinder's cycle read over 2 s:

| pedal | manifold, atm | charge, g | burned gas in it | its temperature at the valve's closing, K | the knock: share lit at once |
|---|---|---|---|---|---|
| full | 0.994 | 0.588 | 1.3 % | 345 | 0.31 |
| 0.25 | 0.965 | 0.452 | 19.5 % | 432 | 0.47 |
| 0.15 | 0.932 | 0.350 | 40.5 % | 531 | 0.64 |
| 0.25, the cam's 1000 rpm row halved (to 25 degrees) | 0.962 | 0.434 | 13.2 % | 427 | 0.25 |
| 0.25, that row at 0 | 0.970 | 0.374 | 9.9 % | 445 | 0.03 |
| 0.15, that row at 0 | 0.894 | 0.314 | 17.4 % | 484 | 0.02 (2 % of cycles) |

A few kPa between the pipe and the manifold are enough: with the valves open together for so long, at 1000 rpm the gas has time to come back. At full pedal the manifold holds it out. (With the cam at 0 the valve closes later, so the charge is squeezed less: that part of the cure is a lower true compression, not a cooler charge.)

## 2. Retard

The same, each cylinder held at one retard, no knock control:

| retard | full: cycles that knock | 0.25 | 0.25: torque, N m | 0.15 | 0.15: of those, before the spark |
|---|---|---|---|---|---|
| 0 | 100 % | 100 % | 341 | 100 % | 0 |
| 10 | 100 (light) | 100 | 348 | 100 | 0 |
| 15 | 0 | 100 | 342 | 100 | 0 |
| 20 | 0 | 94 (light) | 329 | 100 | 0 |
| 25 | 0 | 35 | 309 | 100 | 13 % |
| 30 | 0 | 10 | 285 | 100 | 100 |
| 40 | 0 | 8, a third before the spark | 233 | 100 | 100 |

- **The spark asked is the spark lit.** No floor, no clamp, no idle hold acts.
- At a quarter pedal the knock needs some 25 to 30 degrees to go, twice full pedal's. Past that the unlit charge waits hot at the top and lights itself: a thing real engines can do (auto-ignition before the spark), on a charge a real engine would not have here.
- At 0.15 no retard helps.

**VER-F's 301 knocks with the cell at 40 and 301 with it at 14 are two different things.** Mine, 12 s, knock control on, the row flat: at 14.2 18 % of cycles knock, at 0.03 of full strength: the control's own taps as it holds the rest of the retard; 299 N m. At 40.2 42 % knock, 95 in 100 of them before the spark, at 0.97 of full strength; **189 N m.** So at 1000 rpm itself the 40 degrees do harm, more than the count shows. **VER-F has since withdrawn its cap** (`ver-f.md`, 108), for a reason that stands beside this: the 1000 rpm row is read up to 2086, and from 1600 to 1800 the quarter pedal truly needs 8 to 10 degrees. So no cap, but a row measured between.

## 3. What the cam should do there

Torque against the cam's advance held flat, knock control on, no table, at 1000 rpm (as built; the best of 0 to its range in steps of 10):

| | full | 0.5 | 0.25 | 0.15 |
|---|---|---|---|---|
| V12 | 50 is best | 50 is best | 329; 354 at 30 | 139; **222 at 10 (+60 %)** |
| turbo four | 160; 160 | 162; 163 | 135; 141 at 40 | 78; **110 at 20 (+41 %)** |
| mild six | 298; 296 | 299; 297 | 233; 241 at 50 | 89; **150 at 10 (+69 %)** |
| high-rev six | 276; 276 | 276; 277 | 260; 261 at 60 | 188; 188 at 50 |

The high-rev six wants its advance: its cams overlap less. The full pedal's row is right everywhere.

**Whose:** the bake says it of itself (`Bake.h`: "What it leaves out: part load ... takes the full-load row from 0.95 of the air's pressure up"). The load that a manifold shows does not tell a quarter pedal from a full one at 1000 rpm. My `s1-cam-rest` mended the same mistake with the pedal shut; this is the pedal a little open.

## 4. The smallest mend, tried

In `Ecu1`, the cams' maps read at a load of no more than `0.6 + 1.2 x pedal` (one `fminf` on `camLoad`). Free from 0.3 of pedal up; no step anywhere. Six pedals, five speeds, four builds:

- **Full, 0.5 and 0.35 of pedal:** nothing moves by over 1 %.
- **0.15 of pedal,** torque at 1000, 1400, 1800, 2500 rpm: V12 +62, 0, +7, 0 %; turbo four +41, +28, +33, +31; mild six +69, +52, +49, +43; **high-rev six -8, -4, -3, -5.** Knock control leaves its stop on the first three; at 1400 rpm and up it has nothing to do there.
- **0.25 of pedal:** -3 to +22 %.
- **The 1000 rpm row of the knock bake** (with the cure B and D), limit at 0.25 and at 0.15 of pedal:

| | as it is | with the trial | full pedal's cell |
|---|---|---|---|
| V12 | 40.2 and 46.7, both still knocking | 26.6, still knocking, and 7.2 | 14.2 |
| turbo four | 9.1 and 28.8 (still knocking) | 8.5 and 0 | 9.1 |
| mild six | 8.3 and 28.4 (still knocking) | 7.7 and 0 | 9.2 |
| high-rev six | 12.6 and 4.6 | 12.1 and 3.2 | 11.8 |

The mild six's 11.9 at 1814 rpm, the cell that VER-F's nudge tossed, goes too.

**What it does not do:** the V12's quarter pedal keeps a cell above full pedal's (its cam wants some 30 degrees and its knock control 13 even then), so that cell is not cured by this alone. At 1800 rpm, no table, the control's retard at a quarter pedal falls from 9.0 to 5.8 degrees and at 0.15 from 4.0 to 0: the need that VER-F found there is in good part the cam's too. It costs the high-rev six up to 8 % at the lightest pedals.

**Not run:** the idle, a launch, a fall to idle (at a shut pedal the trial reads the cams at 0.6 at every speed, wider than `s1-cam-rest`), the other builds, any tier, the sound. The two numbers are mine, chosen before the trial ran and not tuned since.

**My predictions:** the first (the charge lights before the spark) right only past some 25 degrees of retard; the spark reaching the cylinder, right; the charge hotter by 10 to 30 K, far too small (90 to 190); a best retard, right. Of the trial: right at full and half pedal and on the gain at 0.15; wrong above 2500 rpm (the mild six moves at 2500 too) and on the V12's quarter pedal, which still knocks.

## Prediction, written at 08:49:14 UTC from reading alone, before any run

Read: `knock.fm` (EndGas), `combustion.fm` (charge1, sample), `ecu1.fm`, `cylinder.fm` in part.

1. **The end gas lights BEFORE the spark** (`gas[c].pre` 1): at 1000 rpm the charge is hot and squeezed for some 30 ms, and its integral reaches 1 on compression alone or at the top. Once the spark is set after that moment, more retard only moves it further behind. So past some retard every knock is of this kind and the count does not fall. With the table's 40 degrees the spark stands well after the top.
2. **The spark does reach the cylinder:** the clamp is at -40 degrees and no idle hold acts under a held pedal. I expect the lit angle to follow the table.
3. **Light pedal against full at one load:** the charge is hotter at its valve's closing by 10 to 30 K, by more burned gas left in the cylinder. Not the mixture, not the walls (both held warm), not the base map.
4. So an early retard helps a little, and there is a best retard, past which it makes the knock worse: a count against the retard with a least, then a rise to every cycle.

## The trial of a mend: prediction, written at 08:55:46 UTC

By now known to me: the cause (the baked cam's advance at light pedal; figures to follow here) and the torque against the cam's advance at 1000 and 1800 rpm on four builds. The trial, scratch: in `ecu1.fm` the cams' maps are read at a load of no more than 0.6 + 1.2 x the pedal (so free from 0.3 of pedal up; at 0.15, 0.78; at 0.25, 0.90), beside what `s1-cam-rest` does today.
- At a pedal of 0.5 and full: the same to the bit.
- At 0.15, 1000 rpm: the V12, the turbo four and the mild six gain 30 % of torque or more, and knock control leaves its stop; at 0.25 within 3 % of the best advance.
- Above 2500 rpm nothing moves by over 1 % at any pedal (the manifold is under 0.75 there at light pedal).
- The V12's row at 1000 rpm in the knock bake (the cure B and D): no cell still knocking after its correction; the quarter pedal's cell under 20 degrees.

## The bound chosen: the plan, and how it will be chosen, written at 09:06:49 UTC before any of its figures

The lead: a file, `s1-cam-light-pedal`, for window (C), under the values bake and beneath C's knock version 9. The bound is chosen on all the 15 builds with a baked cam map (`first` carries the turbo four's).

**Measured:** each build held at 1000, 1400, 1800, 2500 and 3500 rpm, at pedals 0.05 to 0.5 (eight), the cam's advance held flat from 0 to its range in six or seven steps and as built; knock control on, no spark table; torque, retard, the burned share of the charge.

**The rule, fixed now:** the form is a line in the pedal, `a + b x pedal`, free at 0.35 and up. Of the lines on a grid of `a` (0.5 to 0.8) and the pedal where it lets go (0.25 to 0.35), I take the one that (1) loses no build more than 5 % of today's torque at any point of pedal 0.1 to 0.3, if there is one, else the least worst loss; and among those (2) has the least mean shortfall from each point's best advance. N3's ceiling on the burned share, when it comes, is a bar over both.

**Predicted:** no line keeps the high-rev six within 5 %; the line chosen lets go near 0.3; the shortfall at 0.15 pedal falls from some 20 % in the mean over the blown builds to under 5; the unblown gain little, but for the V12.

## The hump from 1600 to 2300 rpm at a quarter pedal (the lead, 09:39): prediction, written at 09:42:45 UTC

Known to me: at 1800 rpm and a quarter pedal the V12 wants no retard at all with its cam held at 0, and 5 degrees with it at 20; the map has rows at 1000 (50 degrees) and 2086 (20) and nothing between. So: **the cam's map again, and its missing row.** At 1800 it asks some 28 degrees by the straight line between the two; at each speed from 1400 to 2400 the retard will follow the advance asked, and with the cam held at 0 there will be no knock and no dip in torque. A second build with a steep step between its first two rows (the high-rev six, 60 to 40) will show a smaller hump of the same kind. Not the runner's and not the exhaust's.
