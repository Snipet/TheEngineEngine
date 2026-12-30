# P: the rehearsal of "the tables' faults" window

## RESUMED, 30 Dec (09:36 UTC, `date -u`)

- The pause is lifted. The values bake still waits for S1's cam at rest and HEAT's walls, plus `g-rebuild-pack` if the
  owner chooses.
- `d-car-speed` refiled 6210875e: its `sim/` part is identical to 85b4f8d0's, so it stays keys only.
- `n1-pipes-ramp-law` final 19da62b5:
  - Its `sim/` part adds one line to c1a6a59c's (`len = 0.0f;`).
  - Measured again: keys only (the knock stage on the turbo four and the hot hatch, the cam stage on the turbo four).
  - It is plain over the window's tree with `g-solve-open-older-held-v2` 005a3ebd, which is test-only, under it.

## PAUSED, 25 Dec (00:10 UTC, `date -u`)

**Filed** (in `docs/handoffs/patches/`):
- `p-cams-spark-again.patch`, c712867c: the spark baked again from no table.
- `p-cams-still-knocking.patch`, 67cd8844: a mail patch; `stillKnocking` carried into the shipped files; inert until
  FP's writer.
- `p-cams-refusal.patch`, 75ce1726: over `c-idle-gate` 9aa3d7e0, with section (g) below.
  - Case (1) is green.
  - Case (2), the re-verdict, was red on the application's side. C's third gate form is to cure it, and is not yet run.
- `p-guard-bounds-bake.patch`, ea99a57e: the guard's mend bake, keys only, for the integrator.

**Half done, and where it lies:**
- **The window's values bake: NOT STARTED,** and it does not start during the pause.
- Its tree, rebuilt from the patch files on any tip by plain `git am` in this order (checked on baaff30, 00:11):
  1. s1-guard-bounds 04e6dd49
  2. s1-cam-events b80186d3
  3. s1-cam-maps-smoothed b02bee01
  4. c-cam-both-lobes bffe3159
  5. p-cams-spark-again c712867c
  6. c-spark-no-table bdc38969
  7. p-cams-still-knocking 67cd8844
  8. heat-coolant 755552d3
  9. heat-diesel-noise 6cb1631d
  10. v-compression-brake-out 2353d772
  11. h2-idle-law 86e949b1
  12. d-neutral-paddle 6e1060fe
  13. h2-continuous-lift 1cd44211
  14. d-car-speed 85b4f8d0
  15. heat-slow-states 45c99905
  16. g-junction-step 3af20f0a
  17. g-rebuild-glide 5a3935a4
- **It waits for** S1's cam at rest (over 3) and HEAT's walls (over 14).
- **`g-rebuild-pack` is HELD AGAIN** (the lead, 00:12: the packed three-pass is still 9 to 14 dB(A) over a chambered
  one at idle). It joins the tree only once the owner has chosen again, and if it joins, it re-tosses the hot vee's
  knock table. The bake starts on the lead's word, and not during the pause.
- **Measured keys only, at the knock stage and the cam stage:**
  - d-neutral-paddle; d-paddle-pending over it;
  - g-junction-step; g-rebuild-glide;
  - n1-pipes-ramp-law c1a6a59c (its `RadiateTest.cpp:72` hunk does not go over the window's order: N1 rebases);
  - d-car-speed;
  - heat-slow-states;
  - h2-continuous-lift (no sim at all).
- **Not keys only:** g-rebuild-pack re-tosses the hot vee's knock table: 19 cells, up to 3.8 deg, the size of its
  own coin.
- **The bake commit must carry** `docs/manual/builds.md`'s continuous-lift line regenerated from 1cd44211 (the
  lead's 23:15).
- **The plan, the case scripts and the manual line:** `docs/handoffs/probes/p-paused/`. That holds
  `confirm-stack.txt`; `case.sh`, the refusal case; `test_keep.py`, keep()'s seven cases; `mk_refusal.py`; and
  `h2-lift-manual-line.diff`.

**What I'd do next:**
1. When the three are filed: the four-minute check on each (knock and cam stages, two or more builds), then the tree
   in the order above.
2. The idle gates, warm and cold.
3. The values bake.
4. The three comparisons:
   - the faults against shipped;
   - HEAT's coolant alone (part 2's tree rebuilt: its bake-maps.json must hash 371dad54);
   - the idle law alone, against seven copies a build (rod ±1e-5 and +3e-6; coolant hold −0.2, −0.05, +0.05 and
     +0.2 K, HEAT's way).
5. Then the owner's table, with:
   - the twin-turbo six's cruise retard;
   - HEAT's cold-idle price;
   - the V12's 1000 rpm row;
   - the 7 still-knocking cells.
6. Then case (2) over C's third gate form, and whether p-cams-refusal still applies plain.

**FOR THE LEAD:** none.

24 Dec, 02:50 to 03:19 UTC (`date -u`). Asked by the lead at 02:42: today's bake form with four mends, each found,
measured and read: the chain (p-cams-spark-again), C's lobe (c-cam-both-lobes), and S1's two (s1-cam-events,
s1-cam-maps-smoothed). Scratch only; nothing filed or pushed but this page.

## The tree and the bake

- The tip 4695272c, plus in this order:
  - c-cam-both-lobes.patch (d4de746b);
  - s1-cam-events.patch (b80186d3);
  - s1-cam-maps-smoothed.patch (4df39a54);
  - p-cams-spark-again.patch (c712867c).
  All four apply cleanly: sim 96e080ce, host 36db384d.
- The dev preset (RelWithDebInfo). Then generate.py, cams.py --bin build-dev/bin --sim sim --jobs 4, generate.py.
- Both idle gates: 31 archetypes idle within their bands, warm and cold. Kept formula 0.
- **The bake's time: 778 s at 4 jobs** (13 min).
- bake-maps.json sha256 19e634152ee663eedfcbe32519fef4a37d9ac9ebadf1bc26d27df1ab0d207282.
- If C's two LOWs close with a refile of c-cam-both-lobes, this is to be run again (about 20 min).

## (a) The control

Not run again. The shipped tables are the fourth window's bake (a016acf6), on the sim and host the tip still has
(108c8099, 5ee0c2b2), equal to the byte on two machines (D's and mine, 23 Dec 23:25).

## (b) What moves

58 files changed. **30 move a value: exactly the 14 phased builds, first.json (the turbo four's tables), their 14 tune
parts and bake-maps.json.** The 17 unphased builds change their keys only (the sim moved): with the two key fields
dropped, every value is equal.

Per phased build, the knock table and the intake cam map: cells changed, cells over 2 deg, and the largest (shipped →
rehearsed). Every knock table's load axis also moved (the axis is still the sample's top, K3 not in this form), so
cells are compared by place.

```
build: knock limit (cells changed / over 2 deg / largest, at) | intake cam (changed / over 2 deg / largest, at)
boxer-four-turbo-unequal      2 /  2 /   4.5 deg (3443 rpm, load 1.98: 0.0 -> 4.5) axes moved |  8 /  8 /   8.0 deg (1000 rpm, load 3.00: 7.0 -> 15.0)
economy-four-15              18 / 12 /   8.0 deg (1000 rpm, load 1.01: 4.9 -> 12.9) axes moved |  4 /  4 /   5.0 deg (3271 rpm, load 3.00: 30.0 -> 35.0)
flat-plane-v8-39-twin-turbo  14 / 12 /  15.7 deg (2914 rpm, load 1.98: 0.0 -> 15.7) axes moved | 16 / 16 /  10.0 deg (4829 rpm, load 3.00: 30.0 -> 20.0)
flat-plane-v8-45              4 /  2 /   5.4 deg (2100 rpm, load 0.99: 0.0 -> 5.4) axes moved |  0 /  0 /   0.0 deg (8700 rpm, load 3.00: 40.0 -> 40.0)
four-cam-v8-50               14 /  7 /   6.7 deg (1886 rpm, load 1.00: 0.0 -> 6.7) axes moved |  0 /  0 /   0.0 deg (7200 rpm, load 3.00: 20.0 -> 20.0)
straight-six-32-high-rev      8 /  6 /   6.1 deg (3871 rpm, load 0.88: 0.0 -> 6.1) axes moved |  8 /  8 /   5.0 deg (4829 rpm, load 3.00: 35.0 -> 40.0)
straight-six-twin-turbo-30   34 / 24 /  13.1 deg (2629 rpm, load 1.99: 0.0 -> 13.1) axes moved |  6 /  6 /   5.0 deg (4257 rpm, load 3.00: 25.0 -> 20.0)
three-cylinder-10-turbo      33 / 29 /  13.5 deg (3229 rpm, load 1.98: 0.0 -> 13.5) axes moved |  4 /  4 /   5.0 deg (3229 rpm, load 3.00: 40.0 -> 45.0)
turbo-four-20-gdi            28 / 24 /  14.1 deg (2571 rpm, load 2.23: 0.0 -> 14.1) axes moved | 14 / 10 /  23.4 deg (3131 rpm, load 3.00: 33.4 -> 10.0)
twin-turbo-hot-vee-v8-40     35 / 30 /  17.5 deg (2571 rpm, load 1.91: 0.0 -> 17.5) axes moved | 10 / 10 /   5.0 deg (6500 rpm, load 3.00: 25.0 -> 20.0)
v10-52                        7 /  0 /   0.2 deg (4171 rpm, load 0.88: 1.9 -> 1.7) axes moved |  0 /  0 /   0.0 deg (8400 rpm, load 3.00: 25.0 -> 25.0)
v12-65                       17 /  7 /   6.7 deg (2086 rpm, load 0.88: 0.0 -> 6.7) axes moved |  0 /  0 /   0.0 deg (8600 rpm, load 3.00: 35.0 -> 35.0)
v6-35-na                     14 / 10 /   8.6 deg (1000 rpm, load 0.99: 4.2 -> 12.9) axes moved |  0 /  0 /   0.0 deg (6400 rpm, load 3.00: 30.0 -> 30.0)
v6-35-twin-turbo-pickup      41 / 36 /  17.7 deg (2343 rpm, load 1.99: 0.0 -> 17.7) axes moved |  4 /  4 /  10.0 deg (3014 rpm, load 3.00: 50.0 -> 40.0)
```

- **The knock tables gain back what the chain lost:** the largest are 0.0 at full boost becoming 13 to 17.7 deg (the V6
  pickup, the hot vee, the flat-plane twin turbo, the default engine, the three-cylinder, the straight-six twin turbo).
  The unboosted builds gain 5 to 8.6 deg near their low-speed full load.
- **The cam maps move by whole grid steps on eight builds.** The largest is the default engine's 3131 rpm: 33.4 →
  10.0 deg (C's lobe).

## (c) The running engine before and after, at each phased build's worst cells

Each build as shipped (the fourth window's tree) and as rehearsed (this tree), held on the dyno at the cell's speed,
full pedal, read from 8 to 14 s. Knocking share: knocks counted (ecu.knock) over firings (cylinders × rpm/120 ×
seconds).

```
build, the cell's speed (full pedal, held, 8 to 14 s): torque, knock control's retard, share of firings knocking; before -> after
  boxer-four-turbo-unequal     knock  3443 rpm: torque  403.7 ->  401.5 N m ( -0.6 %) | retard  3.43 ->  0.00 deg | knocking    5 % ->    0 %
  boxer-four-turbo-unequal     cam    1000 rpm: torque  152.7 ->  150.2 N m ( -1.6 %) | retard  0.00 ->  0.00 deg | knocking    0 % ->    0 %
  economy-four-15              knock  1000 rpm: torque  105.0 ->  104.6 N m ( -0.4 %) | retard  7.27 ->  0.00 deg | knocking   15 % ->    0 %
  economy-four-15              cam    3271 rpm: torque  146.3 ->  143.6 N m ( -1.8 %) | retard  0.00 ->  0.00 deg | knocking    0 % ->    0 %
  flat-plane-v8-39-twin-turbo  knock  2914 rpm: torque  671.3 ->  664.7 N m ( -1.0 %) | retard 14.41 ->  2.24 deg | knocking    6 % ->    5 %
  flat-plane-v8-39-twin-turbo  cam    4829 rpm: torque  715.1 ->  712.5 N m ( -0.4 %) | retard  8.19 ->  0.00 deg | knocking    3 % ->    0 %
  flat-plane-v8-45             knock  2100 rpm: torque  395.3 ->  397.5 N m ( +0.6 %) | retard  4.31 ->  0.00 deg | knocking    8 % ->    0 %
  four-cam-v8-50               knock  1886 rpm: torque  449.2 ->  445.1 N m ( -0.9 %) | retard  6.63 ->  0.00 deg | knocking    8 % ->    0 %
  straight-six-32-high-rev     knock  3871 rpm: torque  307.0 ->  301.9 N m ( -1.6 %) | retard  0.00 ->  0.00 deg | knocking    0 % ->    0 %
  straight-six-32-high-rev     cam    4829 rpm: torque  308.4 ->  310.3 N m ( +0.6 %) | retard  0.00 ->  0.00 deg | knocking    0 % ->    0 %
  straight-six-twin-turbo-30   knock  2629 rpm: torque  555.3 ->  561.4 N m ( +1.1 %) | retard 12.25 ->  0.00 deg | knocking    6 % ->    0 %
  straight-six-twin-turbo-30   cam    4257 rpm: torque  490.5 ->  491.5 N m ( +0.2 %) | retard  8.54 ->  0.00 deg | knocking    4 % ->    0 %
  three-cylinder-10-turbo      knock  3229 rpm: torque  175.7 ->  173.6 N m ( -1.2 %) | retard 11.88 ->  0.00 deg | knocking    5 % ->    0 %
  three-cylinder-10-turbo      cam    3229 rpm: torque  175.7 ->  173.6 N m ( -1.2 %) | retard 11.88 ->  0.00 deg | knocking    5 % ->    0 %
  turbo-four-20-gdi            knock  2571 rpm: torque  388.2 ->  384.5 N m ( -1.0 %) | retard 12.78 ->  0.00 deg | knocking    6 % ->    0 %
  turbo-four-20-gdi            cam    3131 rpm: torque  343.4 ->  353.9 N m ( +3.0 %) | retard 11.75 ->  0.00 deg | knocking    5 % ->    0 %
  twin-turbo-hot-vee-v8-40     knock  2571 rpm: torque  677.2 ->  658.6 N m ( -2.7 %) | retard 14.96 ->  1.83 deg | knocking   37 % ->    5 %
  twin-turbo-hot-vee-v8-40     cam    6500 rpm: torque  635.8 ->  635.0 N m ( -0.1 %) | retard  5.89 ->  0.00 deg | knocking    2 % ->    0 %
  v10-52                       knock  4171 rpm: torque  425.0 ->  424.9 N m ( -0.0 %) | retard  0.00 ->  0.00 deg | knocking    0 % ->    0 %
  v12-65                       knock  2086 rpm: torque  496.5 ->  493.4 N m ( -0.6 %) | retard  3.03 ->  0.00 deg | knocking    8 % ->    0 %
  v6-35-na                     knock  1000 rpm: torque  292.7 ->  289.8 N m ( -1.0 %) | retard  7.37 ->  0.00 deg | knocking   16 % ->    0 %
  v6-35-twin-turbo-pickup      knock  2343 rpm: torque  580.7 ->  575.0 N m ( -1.0 %) | retard 14.03 ->  0.07 deg | knocking   28 % ->    0 %
  v6-35-twin-turbo-pickup      cam    3014 rpm: torque  613.9 ->  612.6 N m ( -0.2 %) | retard 14.78 ->  0.00 deg | knocking    7 % ->    0 %
```

- **Knock control's retard falls from up to 15.0 deg (its stop) to 0.0 at every cell but two:** the hot vee 1.83 and
  the flat-plane twin turbo 2.24. The share of firings knocking falls from up to 37 % (the hot vee) and 28 % (the V6
  pickup) to 0 to 5 %.
- **Torque moves −2.7 % to +3.0 %, most about −1 %:** the table now takes the spark that knock control's single knocks
  used to take back. The default engine at 3131 rpm gains 3.0 % (the lobe). The hot vee at 2571 rpm loses 2.7 %, with
  knock control no longer sawing at its stop.
- What a person hears: far fewer knocks at full load on every phased engine, and most on the hot vee and the V6
  pickup. The torque figures change by about a per cent.

## (d) The cells that still knock after the faults are mended (04:52)

How they were counted:
- On the part-1 tree (tf5: the three faults' five patches), each of the 28 petrol builds' generated files was taken with
  its knock table off and `knockLimitAuto` on, which is the spark-again stage's input once `p-cams-spark-again` is in.
- `tee-dyno --bake-spark` was run on each, and the "!" cells of its printout were counted.
- All 28 printed tables equal the shipped tables of that bake to 0.05 deg, so these are that bake's own cells.

**7 cells in 5 builds**, all of them phased. The other 23 have none.

| build | cells | where (rpm / load atm) | what the bake measured there |
|---|---:|---|---|
| straight-six-twin-turbo-30 | 2 | 1000 / 0.71, 1000 / 0.97 | pedal 0.15: retard at its 14.9 stop, residual 1.5 deg |
| v12-65 | 2 | 1000 / 0.77, 1000 / 0.88 | pedals 0.15 and 0.25: residuals 14.9 and 11.8 deg |
| turbo-four-20-gdi | 1 | 1000 / 0.79 | pedal 0.15: residual 5.8 deg |
| twin-turbo-hot-vee-v8-40 | 1 | 2571 / 1.91 | full pedal, boost 120: residual 1.7 deg |
| flat-plane-v8-39-twin-turbo | 1 | 2914 / 1.99 | full pedal, boost 130: residual 1.9 deg |

- **Five cells are on the 1000 rpm row, at a light pedal.** The V12's two are large: 15 deg is still knocking after the
  table's two corrections.
- **Two are the boosted vees' crests,** where (c) still saw retard: 1.83 and 2.24 deg.

## (e) `stillKnocking` in the shipped files: `p-cams-still-knocking.patch`

- The patch is filed at `docs/handoffs/patches/p-cams-still-knocking.patch` and goes on `p-cams-spark-again`.
- **cams.py:**
  - Keeps the saved file's root `"stillKnocking"` in `bake-maps.json` only when its key is the kept `knockLimitKey`.
  - Drops it on a diesel.
  - Takes it off both stages' inputs, so a stale field never rides along.
- **generate.py:**
  - Writes the field at the root of the archetype file, of `first.json`, and of the tune part. FP's reader takes it
    in a whole build or a tune part, never in an engine part.
  - Writes it only when the key matches.

What was checked:
- **Inert today:** with today's `bake-maps.json`, which has no such field, generating writes every file byte-identical.
- **With the field:** a field injected for the turbo four lands in its three files. One given a stale key (the flat
  six) is dropped.
- **Today's application:** `host/src/Build.cpp` reads only its named root keys (`format`, `version`, `part`, `spec`,
  `sources`, `name`, `notes`), so an unknown root key is passed over without a warning. A `first.json` carrying the
  field loads on today's `tee-dyno` with no warning and the same CSV, byte for byte.

**So the patch can land before FP's.** It is inert until FP's `tee-dyno --save` writes the field. After that, the next
bake carries it through with no change of its own.

## (f) Part 2: HEAT's coolant patch added last (05:37 to 06:43)

**The tree** (tf6): part 1's stack (tf5), plus `heat-coolant.patch` 755552d3 (VER's GO) applied last.
- C's `c-spark-no-table` as refiled (bdc38969) gives tf5's code exactly. Applied outside the tests on its parent, it
  leaves no difference from 5df57b29, so part 1's tables stand.
- The bake was run in today's form: generate with the gate, then cams.py (828 s), then generate with the gate.
- The idle gates pass, warm and cold, on all 31.
- bake-maps.json sha256 371dad5440e1790f40f4364eadb7a584c2a305b51c5a3d700f51ceee5616621d.
- 58 files move a value; none moves its keys only. Every knock table's load axis moves, as the most load measured
  moves: by 0.055 atm at most (the turbo four, 2.257 to 2.202 atm), and under 0.005 on the unboosted builds.

**The control:** each build's own copies on the part-1 tree.
- Three copies of all 31, with the rod nudged by +1e-5, −1e-5 and +3e-6 (displacement on the rotaries): 93 chains,
  none failed.
- For the three builds that looked beyond them, four more each: −3e-6, ±1e-6 and +2e-5.

In the table below:
- "chg/>2/most": cells changed by more than 0.05 deg, cells changed by more than 2 deg, and the largest change.
- The last column: part 2's cells outside the range of part 1 and its copies, by more than 0.05.
- The three diesels have no tables.

| build | table | part 1 vs shipped | part 2 vs part 1 | each copy vs part 1 (+1e-5, −1e-5, +3e-6) | part 2 outside the copies |
|---|---|---|---|---|---|
| air-cooled-flat-six-36 | knock | 0/ 0 most 0.0 | 12/ 2 most 2.6 | 2/ 0/ 0.5 1/ 0/ 0.2 2/ 0/ 0.1 | 10 |
| big-block-74-pushrod-v8 | knock | 0/ 0 most 0.0 | 0/ 0 most 0.0 | 0/ 0/ 0.0 0/ 0/ 0.0 0/ 0/ 0.0 | 0 |
| big-bore-70-pushrod-v8 | knock | 0/ 0 most 0.0 | 2/ 0 most 0.2 | 1/ 0/ 0.1 2/ 0/ 0.2 1/ 0/ 0.2 | 0 |
| boxer-four-turbo-unequal | knock | 2/ 2 most 4.5 | 1/ 0 most 0.2 | 2/ 0/ 0.5 2/ 0/ 0.2 2/ 0/ 0.3 | 0 |
| boxer-four-turbo-unequal | cam | 8/ 8 most 8.0 | 8/ 8 most 5.0 | 6/ 6/ 5.0 6/ 6/10.0 4/ 4/ 5.0 | 2 |
| economy-four-15 | knock | 18/12 most 8.0 | 13/ 0 most 1.5 | 3/ 0/ 0.7 4/ 0/ 0.5 4/ 0/ 1.5 | 10 |
| economy-four-15 | cam | 4/ 4 most 5.0 | 8/ 8 most 5.0 | 2/ 2/ 5.0 4/ 4/ 5.0 2/ 2/ 5.0 | 4 |
| flat-plane-v8-39-twin-turbo | knock | 14/12 most 15.7 | 9/ 2 most 5.2 | 15/ 5/ 2.7 15/ 3/ 5.9 13/ 2/ 5.2 | 6 |
| flat-plane-v8-39-twin-turbo | cam | 16/16 most 10.0 | 6/ 6 most 10.0 | 4/ 4/ 5.0 4/ 4/ 5.0 4/ 4/ 5.0 | 4 |
| flat-plane-v8-45 | knock | 3/ 2 most 5.4 | 4/ 0 most 0.1 | 4/ 0/ 0.2 1/ 0/ 0.1 3/ 0/ 0.7 | 0 |
| flat-plane-v8-45 | cam | 0/ 0 most 0.0 | 2/ 2 most 5.0 | 2/ 2/10.0 4/ 4/ 5.0 6/ 6/10.0 | 0 |
| four-cam-v8-50 | knock | 13/ 7 most 6.7 | 11/ 0 most 0.3 | 6/ 0/ 0.2 2/ 0/ 0.2 8/ 0/ 1.9 | 5 |
| four-cam-v8-50 | cam | 0/ 0 most 0.0 | 0/ 0 most 0.0 | 4/ 4/ 5.0 0/ 0/ 0.0 0/ 0/ 0.0 | 0 |
| hot-hatch-16-16v | knock | 0/ 0 most 0.0 | 3/ 0 most 0.2 | 2/ 0/ 0.2 2/ 0/ 0.2 0/ 0/ 0.0 | 1 |
| inline-five-turbo-rally | knock | 0/ 0 most 0.0 | 5/ 0 most 0.2 | 4/ 0/ 1.9 3/ 0/ 1.8 3/ 0/ 1.7 | 2 |
| kei-660-triple-turbo | knock | 0/ 0 most 0.0 | 4/ 0 most 0.1 | 4/ 0/ 0.1 4/ 0/ 0.1 4/ 0/ 0.1 | 0 |
| pushrod-v6-38 | knock | 0/ 0 most 0.0 | 0/ 0 most 0.0 | 1/ 0/ 0.1 0/ 0/ 0.0 1/ 0/ 0.1 | 0 |
| rotary-twin-13 | knock | 0/ 0 most 0.0 | 28/11 most 4.6 | 21/15/ 5.5 28/17/ 7.1 28/15/ 5.2 | 11 |
| rotary-twin-na-side-port | knock | 0/ 0 most 0.0 | 1/ 0 most 0.1 | 1/ 1/ 3.0 1/ 0/ 0.2 1/ 0/ 0.4 | 0 |
| small-block-57-carb | knock | 0/ 0 most 0.0 | 0/ 0 most 0.0 | 0/ 0/ 0.0 1/ 0/ 0.1 0/ 0/ 0.0 | 0 |
| straight-six-32-high-rev | knock | 8/ 6 most 6.1 | 8/ 0 most 0.8 | 5/ 0/ 0.6 3/ 0/ 0.8 4/ 0/ 0.5 | 3 |
| straight-six-32-high-rev | cam | 8/ 8 most 5.0 | 0/ 0 most 0.0 | 4/ 4/ 5.0 2/ 2/ 5.0 0/ 0/ 0.0 | 0 |
| straight-six-twin-turbo-30 | knock | 34/24 most 13.1 | 25/ 2 most 3.1 | 36/ 6/ 4.8 31/ 2/ 2.2 22/ 0/ 0.7 | 9 |
| straight-six-twin-turbo-30 | cam | 6/ 6 most 5.0 | 6/ 6 most 5.0 | 8/ 8/10.0 6/ 6/ 5.0 6/ 6/ 5.0 | 4 |
| supercharged-v8-62 | knock | 0/ 0 most 0.0 | 14/ 2 most 2.7 | 4/ 0/ 0.2 4/ 0/ 0.1 9/ 0/ 0.2 | 9 |
| three-cylinder-10-turbo | knock | 33/29 most 13.5 | 19/ 0 most 0.6 | 28/ 0/ 0.7 25/ 0/ 0.4 27/ 0/ 0.5 | 3 |
| three-cylinder-10-turbo | cam | 4/ 4 most 5.0 | 8/ 8 most 5.0 | 10/10/ 5.0 8/ 8/ 5.0 2/ 2/ 5.0 | 0 |
| turbo-four-20-gdi | knock | 28/24 most 14.1 | 28/ 5 most 2.8 | 23/ 1/ 2.0 28/ 2/ 3.3 24/ 1/ 9.4 | 8 |
| turbo-four-20-gdi | cam | 14/10 most 23.4 | 4/ 4 most 5.0 | 10/10/15.0 12/12/10.0 12/12/10.0 | 0 |
| twin-cam-roadster-18 | knock | 0/ 0 most 0.0 | 4/ 0 most 0.3 | 3/ 0/ 0.3 6/ 0/ 0.6 9/ 1/ 2.2 | 1 |
| twin-turbo-hot-vee-v8-40 | knock | 35/30 most 17.5 | 33/ 1 most 2.1 | 26/ 1/ 2.1 33/ 3/ 3.5 36/ 3/ 3.1 | 3 |
| twin-turbo-hot-vee-v8-40 | cam | 10/10 most 5.0 | 14/14 most 5.0 | 12/12/ 5.0 14/14/ 5.0 10/10/ 5.0 | 0 |
| two-stage-cam-20 | knock | 0/ 0 most 0.0 | 3/ 0 most 0.2 | 1/ 0/ 0.1 2/ 0/ 0.1 1/ 1/ 2.8 | 3 |
| v10-52 | knock | 4/ 0 most 0.2 | 1/ 0 most 0.1 | 2/ 0/ 0.1 3/ 0/ 0.4 3/ 0/ 0.4 | 0 |
| v10-52 | cam | 0/ 0 most 0.0 | 0/ 0 most 0.0 | 0/ 0/ 0.0 0/ 0/ 0.0 0/ 0/ 0.0 | 0 |
| v12-65 | knock | 17/ 7 most 6.7 | 8/ 0 most 1.2 | 12/ 0/ 1.5 13/ 0/ 0.9 14/ 0/ 0.7 | 6 |
| v12-65 | cam | 0/ 0 most 0.0 | 2/ 2 most 5.0 | 2/ 2/ 5.0 2/ 2/10.0 4/ 4/ 5.0 | 0 |
| v6-35-na | knock | 14/10 most 8.6 | 10/ 0 most 1.1 | 6/ 0/ 0.8 6/ 0/ 0.8 7/ 0/ 1.4 | 6 |
| v6-35-na | cam | 0/ 0 most 0.0 | 2/ 2 most 5.0 | 0/ 0/ 0.0 0/ 0/ 0.0 6/ 6/ 5.0 | 0 |
| v6-35-twin-turbo-pickup | knock | 41/36 most 17.7 | 27/ 0 most 0.3 | 39/ 2/ 2.8 31/ 2/ 3.3 19/ 0/ 0.2 | 4 |
| v6-35-twin-turbo-pickup | cam | 4/ 4 most 10.0 | 0/ 0 most 0.0 | 6/ 6/10.0 4/ 4/10.0 2/ 2/ 5.0 | 0 |
| vr6-28 | knock | 0/ 0 most 0.0 | 2/ 1 most 2.6 | 2/ 0/ 0.1 1/ 0/ 0.1 3/ 1/ 2.6 | 0 |

**What the three faults move (part 1 against shipped):** the phased builds' knock tables gain back up to 13 to
17.7 deg at full boost. That is above anything the copies move: the most is 9.4 deg, on the turbo four's +3e-6 copy.

**What HEAT's patch moves (part 2 against part 1): on every build but one, no more than the bake moves its own copies.**
- The largest knock moves are the flat-plane twin turbo's 5.2 deg (a copy gives 5.9), the rotary's 4.6 (copies 7.1)
  and the straight-six twin turbo's 3.1 (copies 4.8).
- The cam maps move by whole 5 deg steps, and the copies make the same steps.
- **The supercharged V8**'s +2.7 deg patch at 1700 to 2400 rpm: two of its seven copies (±1e-6) give the same +2.7. It
  is a cell with two states, not the patch.
- **The economy four**'s −0.3 to −1.5 deg: the copies reach −1.5 and −1.4 at its worst cell.
- **The one build moved beyond its copies: the air-cooled flat six.** It moves by +0.3 to +2.6 deg at 2543 rpm (0.88 to
  0.99 atm) and 3314 rpm (0.54 to 0.88 atm). Its 10 cells are outside all eight of its tables, and no copy moves its
  worst cell at all. Its cause is not found.

**Where the heat enters the bake:**
- **The points are held warm.** Predict writes Warm.h's engine back (coolant 368 K, oil 378, walls 455, both "warm"
  shares 1) at the start and every 64 blocks of 32 samples at 96 kHz, which is every 21 ms. The heat model's slow
  temperatures step every 20 ms, so the patch can act on them for about one step before each re-hold.
- At a held step of the air-cooled six (3314 rpm, full pedal, no table) the coolant reads 368.03 K on part 1 and
  368.00 K with the patch. The torque reads 329.08 and 329.14 N m (+0.016 %), with the same knock count.
- So in the points, the patch is a perturbation of the size of the rod's 1e-5. That is HEAT's own control, and the
  copies above agree with it.
- **The idle check's cold start is not held** (`Bake.cpp:819-831`: only p-idle-warm holds the warm engine). There the
  patch acts in full: HEAT read the turbo four's at 1005 rpm against 995. It passes its gate on all 31, on both trees.

**After the guard's mend lands and S1 refiles:** one more run on the new base, expected to give the same tables with
new keys, to the cell.

**`p-cams-still-knocking.patch` refiled as a mail patch (10:14):**
- The old file, 479d6aa8, was not one `git am` takes. The new one is a single commit from `git format-patch`, on
  `p-cams-spark-again`: sha256 67cd8844a2d7263159ca013926ad7809aef2c6cd3d9d26f41de1334c1c85461b.
- It is the same change. On the same base, `git am` of the new file gives the tree that `git apply` of 479d6aa8 gives,
  equal by tree hash.

## (g) `p-cams-refusal.patch`: the idle gate's refusal carried by the chain (16:52, for the window after)

- The patch is one mail commit, sha256 75ce172668c8ebaac19bc72632e2fb3f4d11ef1a8de270a248ec662462c2b6f1.
- It lands directly over `c-idle-gate` 9aa3d7e0, with `p-cams-spark-again` and `p-cams-still-knocking` before it.
- The stack: d16e605, then c-tee-dyno-options c3733b6e, c-cam-both-lobes bffe3159, c-idle-gate 9aa3d7e0,
  p-cams-spark-again, p-cams-still-knocking, and this patch. `git am` takes all of them.
- **What it does:**
  - cams.py: `keep()` judges a table by its content (an empty one is no map) and carries the five fields of a refusal:
    the candidate in camIn, camInKey, camInAuto true, camInRefused 1 and camInIdleKey.
  - generate.py: never turns Auto off over a refusal.
- **The case** runs in scratch, on the economy four asked to idle at 250 rpm, through generate, cams.py and generate:
  - (1) **Green.** The shipped file carries the candidate (8x4), Auto on, refused 1 and both keys. `--cam-state` reads
    "cam: current, refused; verdict: current", and `--bake-calibration` reads "nothing to bake".
    - With today's chain the same file ships Auto off with no verdict ("in use; verdict: stale"), and the app bakes
      again: red.
  - (2) **Red, on the application's side.** The same build with its idle set back to 750 reads "verdict: stale", but
    `--bake-calibration` says "the build's tables are current: nothing to bake" and runs no idles. Sent to C.
- **The tier on that tree: 1052 of 1053.**
  - `host.sim.bakes` fails at EngineTest.cpp:1505 (`knockLimitCurrent`). C's patches move what the shipped keys
    cover, and the window's bake has not run: red by design until that bake.
  - This patch changes no generated file. Regenerating on that stack writes every file byte-identical.
- **When the window bakes,** every phased archetype gains its camInIdleKey (and camInRefused 0): keys only, no value.
