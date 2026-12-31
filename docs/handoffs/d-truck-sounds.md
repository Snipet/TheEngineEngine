# d-truck-sounds: the grind, the brakes' valves and the purge heard by the older listener (card D, 31 Dec)

**FOR THE NEXT `sim` WINDOW**, the third of four (after `d-starter-own-clutch`). Reader: VER-E. M3's finding, the lead's rulings
of 10:26 and 11:10.

**The patch:** `patches/d-truck-sounds.patch`, sha256 cd7b628579200a87f2ba28774ab7437c03609849248710b4bb449a6614d34724, commit f764d98c.
It gives sim 69a29bfb, tests 6172cdbc.

## What was wrong, and the mend

- `Listen::extra`'s sources were dropped at `sound.model` 0, the default: a truck's refused gear made no sound at all, nor did its air
  brakes' valves or the dryer's purge.
- `listen.fm` adds them at model 0, by the view's gain for what is under the car, times one gain, 5.6; only on a sample where one sounds.

## MEASURED: each sound's loudest tenth of a second against the idle's, dB (kind 1, the default engine of each)

| | grind | valves | purge |
|---|---|---|---|
| truck-15l-six | -10.7 | -2.9 | +0.1 |
| its bobtail | -10.7 | -2.9 | +0.1 |
| diesel-v8-truck | -9.7 | -4.2 | -0.8 |
| diesel-mechanical-classic | -19.2 | -11.0 | -6.5 |
| the tractor archetype (it plays the newer listener: not changed) | -0.7 | +9.7 | +10.2 |

- Without the mend the first four read exactly nothing (-189 dB). The gain is one number judged on those four: within some 2 to 8 dB of
  the newer listener for the grind, about 5 for the others. Nobody has listened to it.
- The shipped builds' census (MEASURED, 13:33 UTC: 305 builds, free, both channels hashed, against sim d872f13f): **300 the same to the bit; the five that differ are the
  trucks:** truck-15l-six, its bobtail, diesel-v8-truck, diesel-mechanical-classic and parts/cars/tractor. They differ undriven too: their
  air system sounds at a stand.

## The tier

RUNNING as this is written: the line follows here, and the file counts as filed with it. Lint exit 0.
