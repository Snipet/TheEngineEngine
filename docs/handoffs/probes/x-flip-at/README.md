# Where a flip row's worst step falls after its flip (HEAT's question)

X's local probe of 31 Dec, 22:01:49 to 22:15:49 by `date -u`, on v5's tree (main's `sim`). The 22 flip rows are 11
switches on the V8 and the turbo six, each judged over its copies as the night judges it, against its flip
reference. Every copy's every `flip` window is printed in `flip-windows.txt`: its step's time, the time after the
nearest flip (5.0, 6.5, 8.0, 9.5 s), and its figure of the bound. The copies are those the judge took: 5, 15 or 40.

- **All 700 flip windows**, by their step's time after the flip:

  | after the flip | 0 to 0.02 s | 0.02 to 0.06 | 0.06 to 0.11 | 0.11 to 0.15 | 0.15 to 0.3 |
  |---|---|---|---|---|---|
  | windows | 12 | 322 | 101 | 92 | 173 |

- **Each copy's worst window**, by row, as the median over its copies:
  - The turbo six: 0.027 to 0.040 s on 9 of 11 rows. Its rows over their bound (exhaust, fuel, voices, intake,
    wallHeat) all fall there. car.model is at 0.266 s and engine.custom at 0.191 s.
  - The V8: 0.053 to 0.260 s, its rows all under their bound (0.71 to 0.99).
- **HEAT's band, 0.11 to 0.15 s:** 1 row of 22 by that median (the V8's exhaust.model, 0.115 s). So the flip rows'
  worst steps do NOT fall 0.11 to 0.15 s after the flip. On the turbo six, where the reds are, they fall some 0.03 s
  after it.
- **The prediction** (written before the run): most windows at 0.02 to 0.06 s was a miss, 46 %, a plurality only.
  Under a quarter of the rows in HEAT's band was a hit (1 of 22).
