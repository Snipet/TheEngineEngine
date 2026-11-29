# Known.h for L's X-065 B (29 Nov): the patch for the lead's word

`x-known-x065b.patch` changes `tests/sim/combo/Known.h` only. It lands after L's push and before the soak, on the
lead's word.

## What it does, from the steward's 17 copies on two trees

The steward's read (18:17 and 18:22 UTC, scripts/combo-spread.sh): main's sim 22314cde against L's patch, 17 copies
a side, with Fisher two-sided p. L's second patch reads the same window lines to the digit on the null row (L3).

**Leave, cured (0 of 17 on L's tree):**
- X-065a, the rotary as built / tour, the limiter: 4 of 17 before, 0 after. At nominal it went from 2.62 to 1.60.
- X-074, exhaust+fuel+sound / large-diesel / tour, the cut: 1 of 17 before, 0 after.
- X-077, exhaust+sound+voices / turbo-v8-dual / pull, the lift: 3 of 17 before, 0 after. It was numbered this morning.

**Stays:** X-030's family record (`+fuel.model+ecu.model / * / pull`). It is cured on all / turbo-v8-dual / pull
(3 of 17 before, 0 after) but holds other rows. A note says so.

**Join, as sometimes-rows:** each reads the same rate on both trees (rules 2 and 3), so none is made by L's change.

| row | event, basis | nominal on L's patch | before, after (of 17) | p | number |
|---|---|---|---|---|---|
| ecu+car+sound / turbo-v8-dual / pull | shift 2-3, by name | 2.69 of 2.58 | 5, 7 | 0.72 | X-030 |
| engine.custom+fuel+sound / turbo-v8-dual / pull | shift 2-3, by name | 2.78 of 2.58 | 1, 2 | 1.00 | X-073 |
| engine.wallHeat+boost+sound / turbo-six-mild / pull | shift 3-2, by name | 2.62 of 2.53 | 6, 9 | 0.49 | X-048 |

The numbers follow the 28 Nov rule:
- X-030: the ECU's shift cut, whose turbo-v8-dual pull records already hold ecu+car rows.
- X-073: an upshift with none of boost, ecu and car.
- X-048: boost.model is in the set.

**No record for the sound.model flip** (flip sound.model / v8 / flip):
- On L's first patch it read 3.68 of 2.24, 2 of 17 before and 8 after.
- L's second patch, with the switch's fade, reads 2.16 of 2.24 at nominal, 2 against 2.
- It is under at nominal, so it gets no record.

**Not called:** the other 7 records that fell silent on L's first patch read not cured (1 to 15 of 17 still over).
They stay as they are. X-036's dc check was not read.

## Checked

- **The whole nightly at nominal on L's first patch** (X, 17:14 to 18:05; dev build, fresh store):
  - 4 rows over that Known.h lacks, and 148 of 251 records silent;
  - 120 rows moved, all with sound.model, "all", a corpus build as built or a fuzz spec;
  - no row without the sound model moved.
- **The four cases holding those rows, on L's second patch with this Known.h** (18:26 to 18:36): all pass.
  - The flip reads 2.16 of 2.24, ok.
  - The three new rows read "ok (known findings only)", at 2.69, 2.78 and 2.62.
- **combo.fast-1, -2 and -3** pass with it.

## The soak's prediction (L's second patch, this Known.h)

- Rows over that Known.h lacks: 0.
- Silent records: 145 of 251. That is 148 of 251, less the three cured records that leave (all silent), with the
  three new records added (all holding). The fade touches only the switch, and the null row reads the same.
- Wall, scaled by the gauge (reference 4860 s at host.sim.nightly 620.57 s): 4860 to 5000 s.
  - The look-ahead limiter adds a little to model 1's listener on the rows with sound.model.
  - My play on L's patch took 50 min 17 s at 4 jobs, against 47.6 min for night2 on the same container. That puts the
    combo cases at no more than about 6 % slower, and most of the soak is not combo.
