# A knock that no retard stops: the V12 at 1000 rpm, a quarter pedal (S1, for the lead, C and VER-F)

Asked 1 Jan 2027, 08:47 UTC. A study, no patch.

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
