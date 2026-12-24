# P: the rehearsal of "the tables' faults" window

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
