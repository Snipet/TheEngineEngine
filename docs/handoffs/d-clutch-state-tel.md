# d-clutch-state-tel: the clutch in a word for the frame, and why a shift was refused (card D, 31 Dec)

**FOR THE NEXT `sim` WINDOW**, by the lead's rulings of 10:18 and 10:56. Card FP draws the owner's clutch-slip light on
it; card IE-1's words at a refused gear read it.

**The patch (FOURTH FILING, 31 Dec):** `docs/handoffs/patches/d-clutch-state-tel-v4.patch`, sha256
b9163b473aa96bd91026fbf3df43b29161542f74217670128665220811063b21, commit da943d9f.
- It goes over `d-clutch-closing-v3` (0e4e66fa) and its LOWs (d074bc44), sim d872f13f, tests ae16e98b.
- It gives sim 2fd31a1f, tests d3939cdd. No content, no ctest entry: nine cases in `vehicle.clutch`, two in
  `vehicle.clutch.nightly`, one light one in `GearboxTest.cpp` (0.4 s).
- **It replaces the third** (62ffc926, 082bb069), the second (e05d7a33) and the first (94b86441). The fields, their numbers and
  their meaning to a frame are the same; what is said "slipping" differs, below.

## What the fourth changes (VER-E's reading of the third, the lead's ruling of 12:32)

- **A clutch not shut in 2.25 s is slipping, whatever its slip does.** The third never said it of the V12 6.5 on the
  reference's car, whose slip loses just over 5 % each 0.3 s for seconds. VER-E's clock, at 2.0 s, also had the high-rev
  six say it for 0.04 s in my sweep: its longest closing is 2.04 s. At 2.25 s it does not, and the V12 (up to 2.64 s) does.
- **Who says it, counted** (MEASURED: 38 climbs on the reference's car, 30 on the vehicle model, floored from rest to sixth, 20 s):

| the rule | the vehicle model | the reference's car |
|---|---|---|
| 5 %, or 2.0 s | rotary-twin-13, rotary-4, four-cam V8, high-rev six (0.04 s) | rotary-twin-13, the side-port rotary, rotary-4, the V12 (0.68 s) |
| **5 %, or 2.25 s (filed)** | rotary-twin-13 (2.73 s), rotary-4 (1.03), four-cam V8 (0.91) | the same four, the V12 0.39 s |
| 7 %, or 2.25 s | and the high-rev six (1.75 s) | the same |
| 9 %, or 2.25 s | and the two-stage four (1.00 s) | the same |

  No loss tells the V12 from an everyday closing (7 and 9 % take in two everyday cars and give the V12 nothing), so
  the time does. **Cold, the light is short on that V12:** 0.39 s
  in my twenty, from a cold engine. Warm, as the application starts one, VER-E MEASURED 4.90 s in twenty (0.15, 1.26 and 3.49
  after the shifts into third, fourth and fifth). My sweeps all start cold; a warm night sweep is the stricter half of both
  lists, and goes in a tests-only file on top of this window's.
- **A rider who slips the clutch for the rear tyre's grip is not slipping.** The third left out only the front's angle; the
  superbike, uphill in first with the wheelie control on the clutch, was called slipping for 1.16 s. Found by the case for VER-E's LOW.
- **The night lists** are who MUST, who MAY (the four-cam V8, the high-rev six, the flat six: on the line) and nobody else.
- **The pull-aways are held:** on the vehicle model none; on the reference's car rotary-twin-13 (0.85 s) and the side-port one
  (0.50 s) must. The plain V8 is on the line and may: it said 0.73 s on my earlier sweep and says nothing now, its slip over 5
  rad/s for 1.8 s.
- **ALL OF THE COUNTS ON THIS PAGE ARE OF COLD ENGINES. Warm, as the application starts them** (`d-window-cases.md`): the V8 on the reference's car is no longer on
  the line: it slips some 5 s as it pulls away floored, and says so for 4.8. On main the same: the original's clutch.
- **VER-E's breaks, each now red on a case** (MEASURED, a copy of the sim each): the slip's sign, on either car; the helper's
  launch (the two-stage four says it 2.46 s); the rider's clutch (1.16 s); the reason by a manual's lever; the word left
  when nothing is driven; the 2.25 s taken out. The 5 rad/s has a case of the word itself (`GearboxTest.cpp`: levels of 6,
  20 and 45 are said at 0.3 s); VER-E ran its break: red. VER-E's word on this filing: GO (13:22). The automatic's and the reference's car's "reverse" are held by
  `d-reverse-stays`, last in this window.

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

## Every build, by night (the THIRD's, 9 s; the fourth's is 12 s, above)

The default car, the plain V8, the four-rotor, every archetype and every car, floored from rest, up at 95 % of the
redline to fifth, 9 s; the default engine of each. The case names who may say slipping in an upshift, so a change either
way is red.

| | climbs | say slipping in an upshift |
|---|---|---|
| the vehicle model | 29 | the four-cam V8 (0.91 s, spinning its tyres), rotary-twin-13 (2.73), rotary-4 (0.65) |
| the reference's car | 37 | rotary-twin-13 (3.59), the side-port rotary (5.99), rotary-4 (5.48) |

- The converters' boxes climb too, and never say it; the eighteen-speeds do not shift by the paddles and are not in it.
- The pull-aways: held since the fourth.
- The two cases took 105 and 106 s, run two at a time; the fourth's 12 s make them longer: their time follows with the tier.

## Nothing in the simulator reads them (MEASURED on the first filing, 11:36 UTC; the refile changes only what is said)

- Eight builds driven for 8 s through their gears and down again, both channels hashed sample by sample, with and
  without the patch: **8 of 8 the same to the bit.** The default engine, the rotary, the two-stage cam, the six on the
  reference's car, the pickup, the superbike, the 15 L truck, the combo's large diesel.
- The shipped builds' census (free, not driven, both channels hashed), on the fourth against sim d872f13f: MEASURED, 13:33 UTC:
  **305 of 305 the same to the bit.**

## The tier

`ctest -LE nightly -j4`, nothing else on the machine, 13:05:22 to 13:23:55 UTC: **1103 passed, 2 failed, 0 skipped of 1105.** The two
are the stale tables every tier over this base has: `host.sim.bakes` and `ui.build`. `vehicle.clutch` 152 s in it (128 s alone),
limit 900. No line exists for the first three filings. Lint exit 0.

## Driven, the four files of this window against d872f13f (MEASURED, 31 Dec 15:12 UTC)

The combination's six archetypes, the pull and the launch, with every switch off, with car.model on, and with car.model, boost.model and fuel.model:
36 runs, both channels hashed whole. This file, `d-starter-own-clutch`, `d-truck-sounds-v2` and `d-reverse-stays` over it: **36 of 36 the same to the
bit on each of the four.** So none of them moves a forward shift, and the lift's coin is not drawn again by them. No truck with an eighteen-speed
is among the six: a truck's own sounds differ, as meant.
