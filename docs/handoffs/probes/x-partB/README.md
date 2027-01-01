# X: part B of the window's final night (combo's entries), predictions

Tree 90d2c8d6 (sim faccf7a1, content/builds 8b7ab8f3), laid in scratch from P's 26 patches over ce7e9cf2. Started
01:27:46 UTC, 1 Jan. It stands for combo although the window is now 5f447ae6: the files after it are in ui/, tests/ui/
and the shell; the report says by what combo links none of them.

## Before the run (written 01:27:23 UTC)

- New judge (v5), the 150 combo night entries from the tree's own ctest -N (they match K's part-1 and part-2 combo
  lines exactly), -j3 in the parts' order: 150 of 150 pass; wall 7.5 to 9.5 h.
- Lane 4, the judge in force on main (0429792f's tests/sim/combo) on the same sim, for N1's 53 rows: "45 +- 8 of 53 red
  again". WITHDRAWN at 02:00:27 UTC as the wrong question: that judge is the v4-era judge, which N1's own file says
  passed all 53 on 4426ef63; the judge that made them red came before v4.

## The corrected prediction (written 02:30:49 UTC, after 15 of lane 4's 49 play() rows were read: those 15 are not predicted)

The 15 read: 15 of 15 ok under the v4-era judge (one X-048 known-silent; the rest clear by their copies, some by
time-fallback windows).

- Of the 38 rows not yet read (34 by play(), one process a row; 4 by their own old entries: 2 turbo-six flip rows,
  the v8 limiter-1 row, the flat-plane V8 as built on the pull): **37 or 38 ok** under the v4-era judge (point: 38).
- Rows of the 53 where the v4-era judge and v5 DISAGREE (one ok and the other red): **0** (my range 0 to 2). If one
  comes, the likeliest cause is a nudged row near its bound, where the two judges play different upshift copies.

The report will show the 53 rows in three columns (v4-era, v5, same or not) and name every row that differs, with its
figures. X-048 and the time-fallback rows will be marked as what they are.
