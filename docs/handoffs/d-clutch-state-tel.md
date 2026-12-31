# d-clutch-state-tel: the clutch in a word for the frame, and why a shift was refused (card D, 31 Dec)

**FOR THE NEXT `sim` WINDOW**, by the lead's rulings of 10:18 and 10:56. Card FP draws the owner's clutch-slip light on
it; card IE-1's words at a refused gear read it.

**The patch (THIRD FILING, 31 Dec 12:21 UTC: the second's `sim` to the byte, with the every-build cases the lead asked for):**
`docs/handoffs/patches/d-clutch-state-tel-v3.patch`, sha256
62ffc926e00ba2f4586e750910b2eb9fcdab6e808fcca7c8bdba91304cb614d3, commit 082bb069.
- It goes over `d-clutch-closing-v3` (0e4e66fa) and its LOWs (d074bc44), sim d872f13f, tests ae16e98b.
- It gives sim 169cc911, tests dd378680. No content. One test file more (`ClutchWordTest.cpp`), no ctest entry: five
  cases in `vehicle.clutch`, two in `vehicle.clutch.nightly`.
- **It replaces the second** (e05d7a33, 93d80708, the same `sim`) **and the first** (94b86441, dd8fa01b), whose "slipping" was wrong; the fields, their numbers and their
  meaning to a frame are the same.

## What was wrong in the first filing (VER-E's finding and cure)

- It called a clutch slipping after 0.3 s over 5 rad/s. Many a floored upshift takes a second or two to shut, so by
  VER-E's count 23 of 38 builds on the vehicle model, and 16 of 38 on the reference's car, read "slipping" at every
  ordinary one. My case could not see it: the six's shifts are short.
- **The cure is VER-E's:** the slip must not be coming down. VER-E tried "lost less than 15 % over the 0.3 s". I set 5 %:
  - at 15 %, my sweep still had the hot hatch, the high-rev six and the two-stage slipping at an upshift. Traced, their
    slip runs straight down to shut in 1 to 2 s, having lost 7 to 13 % of it in the first 0.3 s: closings;
  - at 5 %, 4 of 58 climbs say it in a shift: the rotary-twin-13 on both cars and the side-port one on the reference's
    (their slip stays level, up to 8 s), and the four-cam V8, spinning its tyres, its clutch held level at some 417
    rad/s until the guard brings it in.
- The sweep: "first", `v8` and every archetype, floored from rest, up at 95 % of the redline to fifth, 12 s; 25 with a
  friction clutch on the vehicle model, 33 on the reference's car. Kind 1, the default engine of each; no seeds.

## The three values (tel.car, every 16 samples; all 0 when nothing is driven)

| field | what it says |
|---|---|
| `clutchState` | 0 open: neutral, the pedal down, the robot open. 1 closing: a shift, a pull-away, the pedal coming up; or applied and not yet shut. 2 shut: under 3 rad/s. 3 slipping: applied in full, over 5 rad/s for 0.3 s on end and not coming down (under 5 % of it lost over them), then until it is under 3 |
| `shiftWhy` | 0 not refused. 1 the speeds do not match (the dogs, the synchromesh). 2 it would over-rev. 3 reverse while moving |
| `clutchSlip` | rad/s at the ENGINE's side, positive with the engine the faster, on both cars and the bike. New: the reference's car (`car.model` 0) fills it; it stayed 0 |

- **The timing is in the simulator,** so the frame needs none of its own.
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
| up to fourth: the six on both cars, the hot hatch, the high-rev six | slipping 0.00 s on all; the reference's car says its slip, most 202 rad/s, not 0 | the 0.3 s alone; or 15 % for 5 | slipping is not 0, on the hatch and the high-rev six |
| the same | | the reference's fields not filled | closing and shut read 0 |
| the rotary up to fourth, on both cars | slipping 2.27 s; 4.10 on the reference's car | | |
| the pickup's converter | open throughout | the converter not told apart | not open |
| the superbike, two gears down at speed | the slipper gave way 1.86 s; slipping 0.00 | the slipper not told apart | slipping is not 0 |
| second at 85 % of the redline, down asked: the dual clutch, a manual, the reference's car, a bike | 2 for 0.05 to 0.9 s, 0 after 1.1 | the reason not held | 0 where 2 is due |
| the 15 L truck, a gear asked with the clutch up; reverse at speed | 1, then 0 once in; 3 | the eighteen-speed's reason out | 0 where 1 is due |

## Every build, by night (MEASURED, 31 Dec 12:16 UTC): the lead's condition

The default car, the plain V8, the four-rotor, every archetype and every car, floored from rest, up at 95 % of the
redline to fifth, 9 s; the default engine of each. The case names who may say slipping in an upshift, so a change either
way is red.

| | climbs | say slipping in an upshift |
|---|---|---|
| the vehicle model | 29 | the four-cam V8 (0.91 s, spinning its tyres), rotary-twin-13 (2.73), rotary-4 (0.65) |
| the reference's car | 37 | rotary-twin-13 (3.59), the side-port rotary (5.99), rotary-4 (5.48) |

- The converters' boxes climb too, and never say it; the eighteen-speeds do not shift by the paddles and are not in it.
- **Not held by a case:** what a pull-away from rest says. On my 12 s sweep three on the reference's car said slipping
  there before their first upshift: the two rotaries (0.85 and 0.50 s) and the plain V8 (0.73 s).
- The two cases take 105 and 106 s, run two at a time.

## Nothing in the simulator reads them (MEASURED on the first filing, 11:36 UTC; the refile changes only what is said)

- Eight builds driven for 8 s through their gears and down again, both channels hashed sample by sample, with and
  without the patch: **8 of 8 the same to the bit.** The default engine, the rotary, the two-stage cam, the six on the
  reference's car, the pickup, the superbike, the 15 L truck, the combo's large diesel.
- The shipped builds' census (free, not driven), on the refile: RUNNING, after the tier.

## The tier

The first filing's run is VOID: the disk filled at 11:56 UTC and the log stops at test 737 of 1104. The refile's is RUNNING
as this is written (from 12:10). Lint exit 0. The line follows here.
