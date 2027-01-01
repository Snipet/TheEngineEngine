# The knock at light load, by cell (HEAT, 24 Dec 2026, 13:43 to 14:10 UTC; for C and N2; measured only, no patch)

From `long-quiet.md` item 4: the twin-turbo straight-six holds 9.8 degrees back through a whole 100 km/h cruise. The tip's simulator (0b024f94's), warm and HELD so (coolant 368 K, oil 378, walls 455 written throughout), dyno holds of 4 + 12 s, one run each. The cruise's own 9.8 degrees is from the car, its heat free. Knock control's retard is over and above the table's.

## The answer

1. **The six's shipped table is short beside the cruise.** It holds 0 at 1814 rpm where a clean bake writes 7.1. This looks like P's known fault (`p-bake-steady.md` 3q: `cams.py` bakes the second table with the first still on), whose mend `p-cams-spark-again.patch` waits for the steady bake. I did not rerun the chain.
2. **A clean bake helps and does not finish it:** at the cruise 8.0 degrees become 2.7. The table's load axis cannot hold this pocket: from 0.05 to 0.25 pedal the manifold moves only 0.94 to 1.05 atm, less than half the distance between two of its loads (0.26), while the retard needed goes 0, 14, 0.
3. **The bake's step-down does stop above the pocket on the turbo four**, and passes on the six by a hair.
4. **At 1000 rpm, 0.10 to 0.14 pedal, spark does not cure the six at all** (N2): 25 to 29 degrees off by the table, and knock control is still at or near its 15 degree stop.

**Withdrawn:** my first reading, "the bake never sees it, the table reads 0 there". I took the table's rows for loads; they are speeds.

## The cells around each point

| point | load, atm | shipped cells: lower speed (its two loads) | upper speed | clean bake: lower | upper |
|---|---|---|---|---|---|
| six, 1675 rpm, 0.14 pedal | 0.965 | 1000 rpm: 3.4 at 0.71, **26.5** at 0.97 | 1814: **0, 0** | 3.0, 27.0 (still knocking) | 5.4, **7.1** |
| GDI four, 1675, 0.14 | 0.965 | 1000 rpm: 12.4 at 0.78, 5.8 at 1.07 | 1786: 0, 0 | 13.1, 8.8 | 0, 0 |

So all the six's table gives at its cruise, some 5 degrees, leaks in from the 1000 rpm row.

## Knock control's retard, degrees: no table / shipped / clean bake

| pedal | six 1000 | six 1675 | six 1814 | GDI 1000 | GDI 1675 | GDI 1786 | GDI 1940 |
|---|---|---|---|---|---|---|---|
| 0.05 | 0 / 0 / 0 | 0.1 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| 0.08 | 0 / 0 / 0 | 2.7 / 1.0 / 0 | 1.7 / 1.6 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| 0.10 | 15.0 / 14.9 / 14.9 | 10.0 / 4.8 / 0.6 | 6.4 / 6.3 / 0.6 | 0 / 0 / 0 | 0.1 / 0 / 0.1 | 0.1 / 0.1 / 0 | 0 / 0 / 0 |
| 0.12 | 15.0 / 15.0 / 14.9 | 14.3 / 10.5 / 4.3 | 11.6 / 11.5 / 4.8 | 14.8 / 8.9 / 7.0 | 3.9 / 3.3 / 2.7 | 2.7 / 2.6 / 2.5 | 0.9 / 0.6 / 0.6 |
| **0.14** | 15.0 / 13.8 / 13.9 | **12.6 / 8.0 / 2.7** | 10.9 / 11.0 / 3.6 | 14.7 / 8.5 / 5.8 | **3.8 / 2.3 / 2.4** | 2.6 / 2.4 / 2.3 | 0.9 / 0.9 / 0.5 |
| 0.17 | 15.0 / 0 / 0 | 8.2 / 3.7 / 0 | 7.2 / 7.4 / 0.5 | 12.1 / 4.8 / 2.1 | 1.1 / 0.2 / 0 | 0.6 / 0.5 / 0.4 | 0 / 0 / 0 |
| 0.20 | 12.1 / 0 / 0 | 4.3 / 0.2 / 0 | 3.7 / 3.5 / 0.1 | 9.0 / 2.3 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| 0.25 | 6.6 / 0 / 0 | 0.1 / 0 / 0 | 0.5 / 0.4 / 0 | 6.9 / 0.7 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 |
| 0.30 | 6.1 / 0 / 0 | 0.2 / 0 / 0 | 0.3 / 0.1 / 0 | 6.2 / 0.5 / 0 | 0.2 / 0 / 0 | 0.4 / 0.3 / 0 | 0.1 / 0.2 / 0 |
| 0.50 | 6.7 / 0 / 0 | 3.1 / 1.0 / 0 | 4.1 / 3.0 / 0 | 6.6 / 0.9 / 0 | 1.9 / 1.1 / 0 | 3.1 / 3.2 / 0 | 6.9 / 5.4 / 0.9 |

At 1814 and 1786 rpm the shipped table is 0 at these loads up to 0.3 pedal, so "none" and "shipped" are the same engine twice: within 0.2 degrees.

## For C: the bake

`tee-dyno --bake-spark` on both builds with `knockLimitAuto` set on first. (On the builds as they are it measures over the old table: my first run did, and gave 1000 rpm a row of 0. The tool does not switch it on; anyone baking by hand meets this.)

- **The six, 1814 rpm:** 0.50 pedal 7.5, 0.25 pedal **1.0**, 0.15 pedal **9.6**, 0.08 pedal 3.4. It went down only because 1.0 is over the 0.5 bound. My holds at 0.25 read 0.4 and 0.5: on another day it stops there and writes 0.
- **The GDI, 1786 rpm:** 0.50 pedal 8.1, 0.25 pedal **0.3: stops**. 0.15 is never run; a hold at 0.14 reads 2.6. At 1000 rpm it goes on and finds 14.3.
- **So "no knock here, none below" is false on both builds:** there are two regions with a quiet one between. Measuring the light pedals whatever the one above says would see it.
- **Seeing it is not enough:** see 2 above. In the clean table the 1814 row takes 7 degrees at 0.2 to 0.3 pedal, where 0.3 to 3.7 are needed. It cost no torque there (149 to 152, 293 to 308 N m).
- The clean tables also hold 5 to 13 degrees at full boost where the shipped hold 0, as P's 3q says.

## For N2: the six

- **The spark asked, with no table, at 1675 rpm:** 37 degrees before the top at 0.05 pedal, 31 at 0.12, 27 at 0.14, 15 at 0.2, 10 at 0.3. The manifold hardly moves over that span (0.94 to 1.10 atm), so what moves the formula there is not the manifold's pressure. I have not traced which term does.
- **At 1675 and 1814 rpm the early spark buys nothing:** at 0.14 pedal, 27 degrees asked or 16, the torque is 78 N m.
- **At 1000 rpm retard costs torque and does not stop the knock:** at 0.14 pedal, asked 22 degrees or 7 after the top, 78 N m or 53, with control still 14 to 15 back. At 0.17 it is cured. The GDI four has the same corner (0.12 to 0.14), milder. The end gas, or what the detector counts there, is the question; not looked at.

## Limits

One simulator, one run a cell; the coolant's patch was not in (in the car it moved the cruise's 9.8 to 9.6). The clean bakes kept the shipped cam maps. The clean table was not driven in the car.
