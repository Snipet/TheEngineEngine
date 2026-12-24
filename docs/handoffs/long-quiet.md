# The long, quiet things a person meets and no case plays (HEAT, 24 Dec 2026; measured only, no patch)

The lead's card of 10:36 UTC. Each of the 31 archetypes, once, for some 26 minutes, through SimHost as the application plays it: cold start at 288 K, 15 minutes of idle, a blip, 5 minutes at 100 km/h, a minute of full pedal, a stop, idle, key off 30 s, start, 2 minutes of idle.
**Twice:** the tip as it is (0b024f94), and the stack about to land (it, with `s1-guard-bounds`, `heat-coolant` 755552d3 and `h2-idle-law` 9d4a4305). Table by build: `docs/measurements/2026-12-24-long-quiet.md`; every minute: `2026-12-24-long-quiet-minutes.csv`.

**The stack held H2's idle law in the file 9d4a4305** (rebuilt from the patches, 24 Dec 13:43: the same tree to the byte). **H2 has since withdrawn it.** Every "stack" figure here about the restart, the stops and the idle is that file's, not its successor's.

## The answer, by what a person would notice

| | what | tip | stack | whose |
|---|---|---|---|---|
| **1** | **Q from first to neutral at a stand kills the engine.** Manual boxes, on the keys | **10 of 16** manual cars that never moved (warm); 11 three seconds after a 50 km/h stop | the isolated press not run; the script's own stop kills 16 there for the tip's 15. Neither patch touches the lines | **new:** the gearbox's (D as integrator; card I's vehicle) |
| 2 | the idle 510 to 690 rpm high for good after a restart, 4 to 14 dB(A) louder | 16 of 31 | **0** | known; H2's patch **cures it** |
| 3 | the coolant on the 420 K stop in a minute of full pedal | 20 of 31 | **0**, hottest 373 K | known; mine **cures it** |
| 4 | **knock all the way through a steady cruise:** straight-six twin turbo, 9.8 degrees held back for five minutes at 100 km/h; turbo four, 2.1 | 2 | 2 | **new:** the shipped table (P's, C's bake) and the light-load spark (N2): `knock-light-load.md` |
| 5 | the V12 dies as it is braked hard to a stop | lives in the script; dies in 2 of 2 short hard stops | dies in the script; lives in the 1 short one | **new**, not traced: the idle's air (H2) first |
| 6 | the truck's dryer purges once, 105 s into its idle: a second some 25 dB over it | yes | yes | as written (D2's); is it as loud as wanted? |
| 7 | after a cold start the idle takes longer to come down | 2 to 4 minutes | **3 to 9** | mine: the larger heat capacity, meant |

**What did not happen:** no fault, no guard trip, no clipped block in 62 runs. **All 31 idle as steadily in the fifteenth minute as in the fifth** (sd within 1 rpm or so), so the utility's sag in its seventh minute has no fellow here. The level moves by 1.6 dB at most from the fifth minute to the fifteenth (the hot hatch, falling).

**The two patches together:** each does what it says with the other in, and the one thing that went wrong only there is the V12's stall (row 5), which the tip has too in the short stops. 17 cars end the full-pedal minute 2.6 to 6.7 km/h faster.

## 1. First to neutral, standing

**What a person does:** a manual car on the keyboard: E for first, wait, Q back to neutral. Or stops at a light in first and presses Q. The engine dies.

**Not my driver's fault, as I first feared:** the same stop LEFT IN GEAR stalls nobody at 0.3 brake (0 of 30 cars). It is the press.

| warm, tip | stalled |
|---|---|
| 50 km/h to a stop at 0.3 brake, left in first | 0 of 30 |
| the same, Q at the stop | 12 of 30 |
| the same, Q three seconds later | 11 of 30 |
| at 0.5 brake, Q at the stop | 16 of 30 |
| never moved: start, E, five seconds, Q | 10 of 23 (16 manual, 6 dual clutch, 1 sequential) |

All ten of the last row are manuals. No automatic in any row.

**Traced** (the 5.7 V8, every 11 ms): 700 rpm at the press; the car, standing, is pushed to 1.7 km/h while the engine is dragged to under 200 rpm in a fifth of a second. The clutch is closing on first gear.

**Why,** two lines that do not know of each other:
- `sim/vehicle/gearbox.fm`, the manual's paddle shift: `robot = (to != 0 ? launch : 1.0f) * open;`. For neutral the clutch is told to close fully: right if nothing is in gear.
- `sim/vehicle/vehicle.fm`, the couplings: `gIn = box.shifting ? box.ratioOf(box.from) : ...`. For the shift's whole 210 ms the clutch still turns the gear being left. `tel.car.gear` already says 0.

So from 60 to 210 ms the clutch closes, and into first. **It is X-056's fault on the other box:** the sequential was mended on 27 Nov ("a closed clutch here pulled a standing car through the dogs and stalled the engine").

**Shown by one change in a scratch copy** (`robot = launch * open`, whatever the shift goes to): 34 of 35 runs survive, standing and braked. The one left is the V12, a dual clutch: row 5. The kei car, which stalls after both 0.3 stops, was left out of these runs by oversight. Not proposed as the mend: its effect on a shift to neutral at speed was not looked at.

**It is not the restart's latch** (the lead's question, from D's reading that a latched idle half closes the automatic clutch): only 5 of the script's 15 are among the 16 that latch (boxer four, hot hatch, turbo rotary, twin cam, two-stage); the stop comes before the restart, with the idle where it belongs; and the stack, which has no latch, stalls the same 15.

## 4. Knock at a cruise

**Straight-six twin turbo, 1675 rpm, warm, held** (the coolant's patch changes nothing: 9.8 against 9.6 in the car):

| pedal | torque, N m | spark asked, degrees | retard, degrees | knocks counted |
|---|---|---|---|---|
| 0.05 | 8 | 33 | 0 | 1 |
| 0.10 | 37 | 29 | 4.8 | 118 |
| **0.14** (the cruise) | 79 | 22 | **7.9** | 119 |
| 0.17 | 118 | 16 | 3.7 | 103 |
| 0.20 | 161 | 11 | 0.2 | 66 |
| 0.30 | 309 | 7 | 0 | 0 |
| 0.50 | 376 | 8 | 1.0 | 63 |

- **It knocks at light load, stops, and knocks again at high load.** At light load the spark is asked 22 to 29 degrees early.
- **Why, measured since: `knock-light-load.md`.** The shipped table is short at 1814 rpm (P's known fault of `cams.py`, by the look of it); a clean bake brings 8.0 degrees down to 2.7; the rest the table's load axis cannot hold.
- **Withdrawn:** "the bake cannot see it, and the table reads 0 below". I read the table's rows as loads; they are speeds.

## 5. The V12

Braked at 0.5 from 50 km/h, its idle falls through 560 rpm as the car stands, hunts once and dies, in gear or out of it. At 0.3 brake it lives. The only one of 30 that dies in gear at 0.5 brake. Lives on one tree and dies on the other, each way round: an edge.

## 6. The truck's purge

**It is the dryer:** `air.purges` goes from 0 to 1 at that second, the tanks at 830 kPa; the same run with `car.truckAir` off has no burst (-52.5 dB(A), for -27.2). Peak 0.73 of full scale. The output then sits some 6 dB under the idle for about a second and comes back over two. Once in 15 minutes, since nothing uses the air.

## 7. Warming

**It is all the coolant patch's, none of the idle law's** (24 Dec, 13:43 to 14:05; each patch alone, `s1-guard-bounds` in both). Seconds from the cold start until the idle stays within 10 rpm of its last speed:

| | tip | coolant alone | idle law (9d4a4305) alone | both |
|---|---|---|---|---|
| small-block 5.7 | 145 | 284 | 145 | 284 |
| high-rev six | 142 | 291 | 142 | 291 |
| 2.0 diesel | 175 | 468 | 175 | 468 |

The coolant warms more slowly with the larger capacity, and the idle follows it. So I answer for those minutes.

**All 31, tip then stack (one run each):** the 28 petrol engines 1.3 to 2.9 minutes, then **2.1 to 5.4** (the middle one 2.3, then 4.6); the three diesels 2.7 to 2.9, then **7.6 to 7.8**.

**Who meets it: only a person who asked for a cold start.** The application starts warm unless told otherwise (`shell/settings/Settings.h`, `coldStart = false`; `SimAdapter.cpp`, `lo.initial = warmEngine()`). Who has chosen Cold and will not wait sets **ENGINE START to Warm** in the settings; it holds from the next launch. Read in the code, not clicked.

**The line for the owner's table:** "If you have chosen to start the engine cold, its idle now takes about two to five and a half minutes to settle on a petrol engine, and nearly eight on a diesel, where it took one and a half to three. The usual warm start is not touched; it is one setting (ENGINE START: Warm, from the next launch)."

- **The diesels do not finish warming at idle with the stack:** 347 to 349 K after 15 minutes, for 368 to 371 on the tip. Their idle comes down in the 8th or 9th minute for the 4th. It is the capacity's ruling (22 kJ/K a litre), and a diesel idling long to warm is not wrong in kind; no source here for these three.
- The petrol cars settle in the 3rd to 6th minute for the 2nd to 4th.

## Limits

- One run of each, so a coin (the V12, `n3`'s and H2's idles) shows as one face. My 16 latched restarts and N3's 20 come from different scripts.
- **The truck** cruised and pulled on the engine dyno (1300 and 1500 rpm): its box wants a foot no script has.
- Full pedal was held in top from 100 km/h, so it is a run to top speed; the cars on their rev limiter by then were not at full torque.
- "The worst step in the sound" was read each second (a sample's jump over the level around it): nothing stands out but the truck's purge and starts from silence, where the measure divides by nothing. It is not X's judge.
- The stored tables were stale under the stack's `sim/`; both rounds played them as they are.
- 48 kHz out, the engine at 96 inside. The rear and other cameras not read.
