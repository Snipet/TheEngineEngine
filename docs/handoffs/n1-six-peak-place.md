# The high-rev six's speed at peak power after the window's bake (card N1, 21 Dec 22:52 UTC by `date -u`)

The lead asked for this at 22:44 (P's rehearsal bake, `docs/handoffs/p-sim-window-bake.md`). It is docs only and not a
gate on the window. On the window's tree, after the bake, straight-six-32-high-rev's speed at peak power reads
7081 rpm against the band 7600 to 8000 (7848 before).

**The answer in one line:** the six's top is flat. Over 6900 to 7850 rpm the predicted points lie within about ±1 %
of each other, which is the predictor's own settling tolerance (0.01), in every state. Where the highest point falls
on that top is set by that scatter, not by the engine. Moving the grid by 0.8 rad/s (each point by 8 rpm or less)
puts the baked engine's peak at 7840 rpm, inside the band, at 227.1 kW, more than "before" on the same grid. What
the books and the bake did change is smaller and real: the last 250 rpm before the limiter lose about 1 % (the
books) and about 1 % more (the bake's cam at 7700 rpm). The engine still pulls to its redline.

## How measured

- **Measure:** `tee-dyno --predict --points 48 --from 83.8 --to 837.8` on the archetype, which is
  `Validation.cpp`'s steady points for a dyno target: 48 points about 153 rpm apart, the highest valid point being the
  "speed at peak power". The 8000 rpm point is the limiter's and carries no measure. Each run repeats to the bit.
- **The states** (one change at a time; content fdbdae87, the base's, unless stated):
  - **A**, before: the base's sim (9258f6f2, sim 1ff0fce0), P's "before". It reproduces P's row exactly (227.9 kW
    at 7848 rpm; 320.0 N m at 6315).
  - **B**: the window without the books (sim 04ff1950). **Identical to A** at every point: nothing else in the window
    moves the six.
  - **C**: the window with the books (sim 9be9960e), the old maps.
  - **P**: C with the window's bake, which I baked for this archetype alone with `cams.py` on sim 9be9960e. It gives
    P's tables: cam rows 5 and 8 at 35 and 20; knock cells 2.233 and 3.089; load point 0.6546. It reproduces P's
    "after" exactly (224.8 kW at 7081 rpm; 321.4 N m at 6468).
  - **F**: P with only the 7700 rpm cam row put back to 25.
- **The grid check:** C, A and P again with `--to 837.0` and `--to 838.6` (grids G and H).

## (1) The curve from 6500 rpm to the redline, before and after (kW, the validation's grid)

| rpm | A before | C books, old maps | P books, baked | F baked, cam at 7700 back to 25 |
|---|---|---|---|---|
| 6468 | 216.4 | 216.4 | 217.7 | 217.7 |
| 6622 | 221.0 | 220.7 | 221.5 | 221.0 |
| 6775 | 222.0 | 222.5 | 224.1 | 223.4 |
| 6928 | 223.8 | 223.7 | 222.1 | 223.4 |
| 7081 | 224.5 | 223.3 | **224.8** | 224.7 |
| 7234 | 223.5 | 222.1 | 218.7 | 223.3 |
| 7388 | 214.7 | 224.6 | 220.6 | 222.3 |
| 7541 | 225.2 | **224.8** | 217.2 | **224.8** |
| 7694 | 225.8 | 220.3 | 218.7 | 219.6 |
| 7847 | **227.9** | 222.7 | 222.9 | 224.7 |

- **After the bake, 7848 rpm is 0.85 % under the peak** (222.9 against 224.8).
- **Before, 7081 rpm was 1.5 % under the peak** (224.5 against 227.9).
- **The points are rough at a few per cent:** A's 7388 rpm sits 4 % under both neighbours, and P's 7234 sits 2.7 %
  under 7081.

**The same states on three grids** (each point moved by 8 rpm or less):

| grid | A before | C books, old maps | P books, baked |
|---|---|---|---|
| the validation's (to 837.8) | 227.9 at 7847 | 224.8 at 7541 | 224.8 at **7081** |
| G (to 837.0) | 225.7 at 7840 | 226.3 at 7075 | 227.1 at **7840** |
| H (to 838.6) | 227.1 at 7855 | 226.2 at 7701 | 225.6 at **7241** |

**Averaged over the three grids** (kW):

| state | 6400–7000 | 7000–7600 | 7600–7860 |
|---|---|---|---|
| A before | 221.1 | 222.7 | 225.6 |
| C books, old maps | 220.9 | 223.6 | 223.5 |
| P books, baked | 220.9 | 221.0 | 222.0 |

- **The top was flat and stays flat; it does not fall away.** In no state does the band before the limiter read
  more than 0.1 kW under the band below it (C: 223.5 against 223.6), so the engine pulls to its redline.
- **What did change:**
  - Before, the last band was the highest by about 1.3 %, on all three grids. Its highest point was the last one
    every time, so 7848 was a stable reading.
  - After the books, the last two bands are equal within the scatter, so the highest point can land anywhere from
    7075 to 7855.
- **"A new miss" is therefore not a change of kind.** Inside or outside the band now depends on an 8 rpm move of the
  grid. The power at the top moved −0.9 % (the books) and about −0.7 % more (the bake), at the last band.

## (2) Why my table of the 22 did not show the place of the peak moving

- **The 1.6 % and 1.4 % for the six in my page are not power or torque.** They are the runners' phantom air as a
  share of the plates' air at crank and at closed-throttle idle (`n1-itb-books.md`, the first table).
- **My table of the 22 is G's probe:** the predictor at **12 points** (about 650 rpm apart), on the stack with item
  17 in. On that grid the six's points near the top are 6482 and 7700 rpm. It cannot resolve a peak moving between
  7081, 7541 and 7848. It read the six as 229.8 → 229.4 kW at 7700 (−0.2 %) and 322.0 → 319.7 N m at 6482. That is
  consistent with the averages above: under 1 % at the top. I did not print the six's peak speeds, and I said only
  that "the peak speeds move on flat curves" for the bikes.
- **The integrator's −0.18 %** is the value of peak power, which agrees with this page: the value hardly moves.
- **Who moved the place:**
  - **The books, on the old maps,** take it from 7847 to 7541 rpm (A → C), by levelling the top.
  - **The bake's cam row at 7700 rpm (25 → 20°)** takes it from 7541 to 7081 (C → P). With that row put back (F),
    the peak is 224.8 kW at 7541 again. The knock cells it also moved sit at 1000 and 3870 rpm and the cam's fifth
    row at 4830; none of them reaches the top.
  - Each move is an exchange of highest points on a flat top within its scatter. The grid check shows that either
    could have gone the other way.
- **The bake's 7700 row is a question for the bake, not the books.** Over 7000 to 7860 rpm, 20° reads about 1 %
  under 25° (P against F), the same size as the point scatter the bake itself measures through. That is in my bake
  rework (#15: the held-versus-applied gap and the map's smoothness), not in this window.

## (3) A plan for the six's four misses, done once, after item 17's pair

The six is in both sets: the books (this window) and item 17 with its exhaust hold (79 builds). (Corrected 22 Dec 10:07 UTC: I first
wrote "about 2 % at the top" here, from G's 12-point probe against this page's 48-point grid: two grids, which this
page shows cannot be compared. Measured on the same grids, on 8ea7ca74's baked content, item 17's pair moves the six's
peak power by −0.2 to −0.6 % and its peak torque under 0.3 %; the peak's place does not move on any of the three
grids. No row changes side.) So the plan below runs once, on the tree with the pair, after its bake.

The misses (P's table, after): peak power 224.8 kW (245 to 260), peak torque 321.4 N m (355 to 375), speed at peak
torque 6469 rpm (4600 to 5200), speed at peak power (7600 to 8000; this page).

1. **The measure first, before any lever.** On a top flat within the predictor's tolerance, "the highest point" is
   not a measurement. I'd put to the lead and to Validation's owner a ruling on how a peak's speed is read:
   - the centre and width of the speeds within 1 % of the peak on the 48-point curve, reported with the row; or
   - the predictor settled to a tighter tolerance at the points within 2 % of the peak.

   Either is a measure, not a fit. Until then, a "speed at peak" row on a flat curve is marked as within the scatter,
   not as a pass or a miss. The same holds for speed at peak torque, though 6469 against 4600 to 5200 is far outside
   any scatter.
2. **A ledger at the cited peaks, 4900 and 7900 rpm,** of where the torque goes, as for the V10 and V12:
   - VE (0.875 at its torque peak now);
   - trapped mass and backflow at intake closing;
   - the runner's wave at intake closing;
   - pumping;
   - friction.

   365 N m from 3.25 L is about 14.1 bar BMEP, so the six is some 10 % short in air or in conversion at 4900. The
   ledger says which.
3. **Only sourced levers, one at a time, each measured on its own:**
   - The six's torque peaking at 6300 to 6500 rpm against a cited 4900 points first at the runners' tuning: one 0.3 m
     runner per cylinder, a throttle body each.
   - Then the cams' timing: the S54 phases both cams, and this build has an exhaust phaser range (45°) but no baked
     exhaust map.
   - The S54's runner length and its cam timings are looked up and cited, not chosen to fit; a figure that cannot be
     sourced is not used. These are content (the archetype's generator), not `sim/`. Nothing is tuned to the band.
4. **The bake once more, then P's report once,** on that tree, with the measure of step 1. Any row still outside its
   band is then named as the simulator's to-do, as the lead ruled for this one.

The order is the measure first, because it decides whether one of the four is a miss at all.
