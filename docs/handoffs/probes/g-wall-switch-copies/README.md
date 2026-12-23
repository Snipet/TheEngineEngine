# G: the 13 combination rows' copies, the wall switch's seed on and off

These are the window lines of the hidden case "the nightly bound's proof: one case judged against its reference's lowest
copy" (`tests/sim/combo/ComboTest.cpp`, [.boundproof]), one file per combination and side. They were run on wtV
8ac0145d (= `g-wall-switch.patch` 41fe1bba, the seed alone, no off fade), 23 Dec.

- `BOUNDPROOF="<build> <drive> <switches>"`; `BOUNDPROOF_DT="0 0.01 -0.01 0.03 -0.03 0.05 -0.05 0.07 -0.07"` (the
  air's temperature, 293.15 + dT); `TEE_COMBO_REFERENCES=off`.
- `-on`: the seed as filed. `-off`: `BOUNDPROOF_SET="exhaust.wallSeed=0"`, written live through scenario.spec (so on
  this route the hidden field reaches the engine; its windows differ from `-on`).
- Each `window` line: `| dT | event | excess | at (s) | under/over | the event's bound | event | ...`.
- The summary (the nominal copy left out, because the rows were chosen for being red there): red on the row's own
  event 2 of 104 copies with the seed, 6 of 104 without; on any event 14 against 19; the mean worst window higher with
  the seed on 7 rows of 13, mean difference -0.004, sd 0.196. One distribution. The table is in
  `docs/handoffs/g-wall-switch.md`.
