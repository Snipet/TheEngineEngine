# d-clutch-state-tel: the clutch in a word for the frame, and why a shift was refused (card D, 31 Dec)

**FOR THE NEXT `sim` WINDOW**, by the lead's rulings of 10:18 and 10:56. Card FP draws the owner's clutch-slip light on
it; card IE-1's words at a refused gear read it.

**The patch:** `docs/handoffs/patches/d-clutch-state-tel.patch`, sha256
94b86441f1a6c771e08b515f10aa1e3051e2eab49747f99e8f24d819f243cdf3, commit dd8fa01b.
- It goes over `d-clutch-closing-v3` (0e4e66fa) and its LOWs (d074bc44), sim d872f13f, tests ae16e98b.
- It gives sim b1f1c885, tests b047e2b9. No content. One test file more (`ClutchWordTest.cpp`), no ctest entry: its five
  cases are in `vehicle.clutch`.

## The three values (tel.car, every 16 samples; all 0 when nothing is driven)

| field | what it says |
|---|---|
| `clutchState` | 0 open: neutral, the pedal down, the robot open. 1 closing: a shift, a pull-away, the pedal coming up; or applied and not yet shut. 2 shut: under 3 rad/s. 3 slipping: applied in full and over 5 rad/s for 0.3 s on end, then until it is under 3 |
| `shiftWhy` | 0 not refused. 1 the speeds do not match (the dogs, the synchromesh). 2 it would over-rev. 3 reverse while moving |
| `clutchSlip` | rad/s at the ENGINE's side, positive with the engine the faster, on both cars and the bike. New: the reference's car (`car.model` 0) fills it; it stayed 0 |

- **The 0.3 s is in the simulator,** so the frame needs no timer. An ordinary shift is applied some 0.21 s after its press
  and shut by 0.46.
- **A converter's gearbox is always 0** (open). Its `clutchSlip` is the converter's, as before.
- **A motorcycle's slipper giving way backwards is not 3:** it has its own flag (`bikeFlags` 8). Slipping forwards is.
- **A launch the helper holds to the tyres** (traction control on), and a wheelie control holding a bike's clutch, are 1,
  not 3: they slip on purpose.
- **A shut clutch torn loose** says 2 for up to 0.3 s before it says 3.
- **`shiftWhy` is held for a second,** or until a gear is taken. A paddle's refusal is over in 16 samples, under the
  frame's block. `car.shift` is as it was: its 3 does not show for an over-rev.
- "The starter in gear" is not a refused shift: it goes with the starter's file.

## The cases, each red on its break (a copy of the sim, 11:36 UTC)

| the case | on the patch | the break | red |
|---|---|---|---|
| the six up to fourth, on both cars | slipping 0.00 s; the reference's most slip 202 or 338 rad/s, not 0 | no 0.3 s hold | slipping is not 0 |
| the same | | the reference's fields not filled | closing and shut read 0 |
| the rotary up to fourth, on both cars | slipping 2.27 s; 4.39 on the reference's car | | |
| the pickup's converter | open throughout | the converter not told apart | not open |
| the superbike, two gears down at speed | the slipper gave way 1.86 s; slipping 0.00 | the slipper not told apart | slipping is not 0 |
| second at 85 % of the redline, down asked: the dual clutch, a manual, the reference's car, a bike | 2 for 0.05 to 0.9 s, 0 after 1.1 | the reason not held | 0 where 2 is due |
| the 15 L truck, a gear asked with the clutch up; reverse at speed | 1, then 0 once in; 3 | the eighteen-speed's reason out | 0 where 1 is due |

## Nothing in the simulator reads them (MEASURED, 11:36 UTC)

- Eight builds driven for 8 s through their gears and down again, both channels hashed sample by sample, with and
  without the patch: **8 of 8 the same to the bit.** The default engine, the rotary, the two-stage cam, the six on the
  reference's car, the pickup, the superbike, the 15 L truck, the combo's large diesel.
- The shipped builds' census (free, not driven): NOT YET RUN.

## The tier

RUNNING as this is written. Lint exit 0. The line follows here.
