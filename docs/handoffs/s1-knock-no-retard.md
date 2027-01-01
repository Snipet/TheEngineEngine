# A knock that no retard stops: the V12 at 1000 rpm, a quarter pedal (S1, for the lead, C and VER-F)

Asked 1 Jan 2027, 08:47 UTC. A study, no patch.

## Prediction, written at 08:49:14 UTC from reading alone, before any run

Read: `knock.fm` (EndGas), `combustion.fm` (charge1, sample), `ecu1.fm`, `cylinder.fm` in part.

1. **The end gas lights BEFORE the spark** (`gas[c].pre` 1): at 1000 rpm the charge is hot and squeezed for some 30 ms, and its integral reaches 1 on compression alone or at the top. Once the spark is set after that moment, more retard only moves it further behind. So past some retard every knock is of this kind and the count does not fall. With the table's 40 degrees the spark stands well after the top.
2. **The spark does reach the cylinder:** the clamp is at -40 degrees and no idle hold acts under a held pedal. I expect the lit angle to follow the table.
3. **Light pedal against full at one load:** the charge is hotter at its valve's closing by 10 to 30 K, by more burned gas left in the cylinder. Not the mixture, not the walls (both held warm), not the base map.
4. So an early retard helps a little, and there is a best retard, past which it makes the knock worse: a count against the retard with a least, then a rise to every cycle.
