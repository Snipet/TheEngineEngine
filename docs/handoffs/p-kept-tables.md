# P: a kept table: the measure, and the fourth window's rehearsal by it

23 Dec, 19:48 to 21:35 UTC (`date -u`). Asked by the lead at 19:43 and 19:46. The ruling: a kept table exists. Its
field names both trees, it is written by a tool from a measurement, and the measure is the bake's own. FP builds the
host's side (session_01LFAGgSJQmderVEccUviyW4). Scratch only; nothing filed. The data is kept at
/tmp/claude-0/sp/nzm/ (pts.py records, judge.py judges; pts/ the spread, ptsA/ and ptsB/ the stacks).

## 1. The measure (as sent to FP at 19:50)

- **The points:** every point of the knock bake's first stage (each speed × each pedal or boost step it runs), with
  three quantities: load, mean retard and torque. And every cell of the cam bake's grid (each speed × each advance),
  with its torque. These are the bake's own readings, at the bake's own operating points.
- **The spread:** seven copies of the build on the OLD simulator, the rod length (rotary: displacement) scaled by 1 + n
  for n in 0, ±1e-6, ±3e-6, ±1e-5. For each point, the copies' mean m and standard deviation σ.
- **The test:** a point passes if |new − m| ≤ max(4σ, floor).
  - Floors: retard 0.1 deg; load 0.005 atm (0.01 here, the printout's resolution); torque 0.3 % (1 N·m here, again
    the printout's resolution).
  - 4σ because the 31 builds hold about 2700 such tests. At 3σ about 7 would fail by chance; at 4σ about 0.2.
- **The point sets must match.** A point measured on one tree and not the other fails, unless the copies themselves
  show it both ways.
- **The verdict, per build and table:** kept if every point passes; otherwise that table needs a real bake, which
  makes the window a value-moving one.
- **Sanity:** copy 0 judged against its own spread keeps all 45 tables (2723 points, 0 failing).
- **Cost:** the spread for all 31 builds took 19:48 → 21:11 at 4 jobs (about 83 min). A stack's rehearsal is one copy,
  about 10 min.

## 2. The rehearsal (the lead's 19:46; the bake's readings on each stack against today's)

On the tip 0987d357 (sim 5a71fa80), one binary (host b35bf138; the host between it and the tip changes only the
telemetry reader's handling of a failed read under audio-thread contention, which the offline dyno does not reach).

| stack | sim | knock first stage identical to today's | cam printout identical | the measure |
|---|---|---|---|---|
| (A): S1's three, n1-pipes-smooth-v2 + -2s, n1-remake-speed, g-solve-open | 108c8099 | **31 of 31** | **14 of 14** | **all kept** (0 of 2723 points fail) |
| (B): (A) + g-wall-switch | fcce5c28 | 10 of 31 | 0 of 14 | 8 builds not kept (15 points) |

- **(A) is bit-inert in the bake's own runs.** It meets the fourth window's condition as written, with no kept field
  needed. Its bake would ship identical values.
- **(B) is not inert.** g-wall-switch bears on what the bake measures. The failing points, the largest first:
  - pickup-diesel-67-inline-six, 2521 rpm, the 200 kPa step: load 3.33 atm against the copies' 2.98 ± 0.01;
  - v6-35-twin-turbo-pickup, 3014 rpm, the 87 kPa step: torque 567.0 against 582.6 ± 2.6 (−2.7 %, 6σ);
  - turbo-four-20-gdi, 2571 rpm, pedal 0.25: retard 1.30 against 1.11 ± 0.04;
  - boxer-four-turbo-unequal: cam 5071 rpm at 20 deg, torque 378.2 against 375.7 ± 0.2;
  - point sets changed: the economy four's cam at 1757 rpm, 35 deg, not measured on (B); the turbo four's cam at
    5714 rpm, 5 deg, measured only on (B);
  - four failures at the printout's resolution (a load of 0.96 to 1.96 against copies 0.01 higher with σ 0.00):
    boxer 3443 rpm, straight-six twin turbo 4257 rpm, two-stage cam 4300 rpm. A host tool reading full precision
    would judge these properly.
- **So with g-wall-switch the window carries a value-moving bake,** or g-wall-switch waits for the steady bake, as
  g-filter-order does.

## 3. What a kept table needs, and what could go wrong (the lead's 19:43)

- **In the host (FP):** the result structs already hold every point (KnockBakeResult::measured, CamBakeResult::torque).
  It needs:
  - a tool that bakes a build's seven copies once on the old tree and stores the points' m and σ with the table;
  - on a new tree, one bake of copy 0, judged point by point;
  - the field written only by that tool.
- **What could go wrong:**
  - **σ from 7 copies is rough** (±30 %). 4σ carries it, but a build whose copies happen to agree closely can fail on
    a change that is noise. That is the safe side: it only asks for a bake.
  - **The cam bake's points above about 3300 rpm on boosted engines are unsettled** (p-bake-steady.md §3h). They are
    biased the same way on both trees, so the comparison holds, but a change that moves the heat's settling would be
    read as a change of the engine.
  - **A mend that acts only after the bake's points** (a cold start, a long drive) passes the measure and is still
    not inert for a person. The measure says only that the tables are still what the bake would make. It is for the
    tables, not for the sound.
  - **The spread must be re-made at every steady bake** (new rules, new spreads).

## 4. My view (asked at 19:43)

Stack (A) needs no kept field: its bake reproduces today's tables bit for bit, so the window can bake and the
condition holds as written. For (B), I would rather g-wall-switch waited for the steady bake than build the kept
field for one mend. The kept field is worth building if more mends like it queue up before the steady bake lands. It
is FP's to judge the cost.

## 5. The spread's data, and FP's correction (21:37 to 21:38)

- **FP is right about my tolerance.** σ from seven copies gives t tails with 6 degrees of freedom, so one reading
  against 4s fails about 1 % of the time per point, not 0.006 %. Agreed rule (FP's, ruled by the lead at 20:58):
  - seven copies on each tree;
  - a point passes if the two means differ by no more than max(3 pooled s, floor);
  - a point whose pooled s is over a cap is NOT JUDGED (my caps: retard 0.25 deg, load 0.02 atm, torque 1.5 %), and
    the build is refused if more than 10 % of its points are not judged;
  - the rule is set on a null: X against X on seven other nudges (±2e-6, ±5e-6, ±8e-6, +1.5e-5), mine to run.
- Stack (A)'s verdict stands under any rule (bit-identical). Stack (B)'s is to be re-judged by the agreed rule, with
  seven copies of its own.
- **The data:** every point's reading for every copy, today's simulator 5a71fa80 and today's bake rules, at
  docs/handoffs/probes/p-bake-points-5a71fa80.csv. One row a reading: build, copy, kind (spark: the knock bake's
  first stage; cam: the cam bake's grid), speed, step (a pedal[/boost kPa], or the cam's advance), quantity (load,
  retard, torque), value. 19565 rows. Read from the bake's printout, so rounded: load 0.01 atm, retard 0.1 deg,
  torque 1 N·m.

## 6. FP's null (22:00 to 23:04, `date -u`)

Today's simulator against itself: the seven copies of §1 (n = 0, ±1e-6, ±3e-6, ±1e-5) against seven other nudges
(±2e-6, ±5e-6, ±8e-6, +1.5e-5), all 31 builds, judged by the agreed rule: means at max(3 pooled s, floor); NOT JUDGED
over the caps (retard 0.25 deg, load 0.02 atm, torque 1.5 %); a table refused if more than 10 % of its points are not
judged.
- **False failures: 1 of 2706 points.** FP reckoned 0.85 by chance. That one is the hot vee's cam at 1786 rpm,
  35 deg: 416.2 against 421.8 N·m, pooled s 1.83. So the rule holds on real readings, K1's and K2's shapes included.
- **But the caps refuse 8 knock tables on the null itself:** the two diesels, the economy four, the tractor, the
  rotary, the straight-six twin turbo, the three-cylinder and the turbo four. Too many of their points have spreads
  over a cap: 135 points in all (load 48, torque 55, retard 29). Those are today's bake's own coins (K1's threshold,
  K2's collapsed loads, the boost hunters).
- **So with today's bake, a kept table can't be judged for 8 of 31 builds,** and they would need a real bake at any
  simulator change. After the steady bake their spreads should fall under the caps; to be re-measured then.
- This is the right outcome for the caps: they refuse to call a coin equal.
