# d-reverse-stays: once in, reverse stays until another gear is asked for, on every box (card D, 31 Dec)

**FOR THE NEXT `sim` WINDOW**, the last of four (after `d-truck-sounds`). Reader: VER-E. VER-G's and IE-1's findings, the lead's
rulings of 12:24 and 12:28.

**The patch:** `patches/d-reverse-stays.patch`, sha256 cb741302958357b291e4333e3943e2ecb1d87470842f0adc7f53ccd2cf1a8b24, commit f25d8576.
It gives sim 110eb221, tests b280dd5b, and a line of `docs/controls.md`.

## What was wrong, and the mend

- The 5 km/h that reverse is refused at was asked every 16 samples, not only as it goes in. So every box fell out of reverse at 5 to 11
  km/h; an eighteen-speed as soon as its clutch was let up. A manual by its lever did not.
- Now it is asked as reverse goes in, and only of a car that moves FORWARDS.
- **A car rolling backwards takes reverse** at a speed the engine can take in it: over 97 % of the redline it is refused as a
  downshift is, `shiftWhy` 2, on the boxes with paddles or a selector. A manual by its lever and an eighteen-speed go by their dogs and
  the driver's clutch, as in any gear.
- **The reference's car on its paddles too: a stated departure** (`tests/sim/ref-reverse-paddles.patch`); `sim/ref` is untouched. To take
  it out alone: the two conditions in `car.fm`'s paddles, that file and its name in `Ref.h`. By the shifter it has no bound, as the original.

## MEASURED: reverse, then the pedal floored for ten seconds

| | before | after |
|---|---|---|
| the V8 coupe, a manual on paddles / sequential / dual clutch | out; 5.7 km/h | 89.3 km/h |
| the same by the lever | 89.3 | 89.3 |
| the same, an automatic | out; 9.4 | 88.7 |
| the same, a CVT | out; 10.1 | 42.5 |
| the tuned diesel pickup's automatic | out; 8.6 | 39.9 |
| the plain V8 on the reference's car, paddles | out; 5.2 | 91.2 |
| the 15 L truck's bobtail | out; 2.1 | 10.4 |

- Each comes out when asked, goes in again rolling backwards, and is refused moving forwards over 5 km/h (13.6 to 44.5 in the cases),
  `shiftWhy` 3, before and after.
- Rolling backwards at 100 km/h in neutral a manual on paddles, a dual clutch and an automatic refuse it, `shiftWhy` 2. The reference's
  car knows no grade: its line is by reading.
- The null's new row (`reverse-paddles`) is the same to the bit with the departure stated. The record: after 4.5 s of throttle the
  untouched original in neutral at 3.4 km/h, ours in reverse at 47.4.
- The shipped builds' census (MEASURED, 13:33 UTC: 305 builds, free, both channels hashed, against sim d872f13f): **the same 305 hashes as `d-truck-sounds`.** The census
  is not driven: it says that nothing else moved, not what reverse sounds like.

## The tier

`ctest -LE nightly -j4`, 15:41:12 to 16:01:15 UTC, over the round's tree with `d-clutch-case-day-v2`, the light's v4, the starter and
`d-truck-sounds-v2` under it: **1128 passed, 1 failed, 0 skipped of 1129**; the one is `host.sim.bakes`, stale to a changed `sim`. `vehicle.clutch.nightly` green, 465 s
alone. `vehicle.clutch` 227 s in the tier, over the rule's 90: `d-window-cases` cuts it. The truck sounds' third form will stand under this file in place
of the second; the two touch no line in common, and it is tried again when that is filed. Lint exit 0.
