# The long, quiet things a person meets and no case plays (HEAT, 24 Dec 2026; measured only, no patch)

**PAUSED, 25 Dec (00:32 UTC).** HEAT's state, what is filed and what is next: the head of `heat-float-steps.md`.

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
| 5 | the V12 dies as it is braked hard to a stop | lives in the script; dies in 2 of 2 short hard stops | dies in the script; lives in the 1 short one | **new:** the idle's (H2); traced at the page's end. Not an edge: it dies from 45 to 60 km/h |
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

**MENDED by D's `d-neutral-paddle.patch` (c8a511e3, filed): see the page's end.**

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

## The stops on D's mend (24 Dec, 16:12 to 16:48 UTC)

`d-neutral-paddle.patch` c8a511e3 over `s1-guard-bounds.patch` 04e6dd49, on the tip's `sim/` (`p-guard-bounds-bake` left out: it moves keys, no value). 147 runs on each tree, warm; speed 5 to 8 s after, or dies.

| died | tip | D's mend |
|---|---|---|
| first to neutral, standing | 10 of 23 | **0** |
| 50 km/h, 0.5 brake, neutral at the stop | 16 of 30 | 1: the V12 |
| 0.3 brake, neutral at the stop | 12 of 30 | **0** |
| 0.3 brake, neutral 3 s later | 11 of 30 | **0** |
| 0.5 brake, left in first | 1 of 30: the V12 | 1: the V12 |

**The mend cures all of it that was the box's.** Left in first, all 30 read the same rpm on both trees. The tip's counts are the morning's again; the simulator repeats itself, so that is no second reading.

**The V12 is the idle's, as predicted at 14:42, and no edge as I had called it:** left in first, 0.5 brake, it dies from 45, 50, 55 and 60 km/h, and lives from 40. Read each block, from 50 km/h on the mend:

| s | rpm | clutch | idle valve | its integral | manifold, kPa | torque, N m |
|---|---|---|---|---|---|---|
| 23.15 | 1246 | 1.00 | 0 | 0 | 52 | -19 |
| 23.32 | 976 | **0** | 0.10 | 0 | 48 | -56 |
| 23.57 | 780 | 0 | 0.11 | 0.00 | 59 | -43 |
| 23.83 | 628 | 0 | 0.12 | 0.03 | 69 | -37 |
| 24.17 | 565 | 0 | 0.16 | 0.08 | 86 | -4 |
| 24.34 | 399 | 0 | 0.44 | 0.11 | 98 | -53 |
| 24.77 | 0 | 0 | 0.79 | 0.26 | 101 | -53 |

- **The clutch is fully open from 976 rpm down:** nothing drags the engine but itself. The box is out of it.
- **The valve's integral is at 0** after the braking on the overrun, and a settled idle wants some 0.18. The proportional part opens the valve to only 0.10 to 0.16 while the speed falls from 980 to 550, so the manifold takes a second to fill.
- **From 40 km/h it falls to 469 rpm and is only just caught:** the same fault, survived.
- **Not explained:** from 24.2 s the manifold is full and the torque still falls. Why it does not fire well there I have not traced.
- H2's, for the new form of the idle's law: this stop is a hard row for it.

| build (tip / D's mend) | first to neutral, standing | 0.5 brake, neutral | 0.3 brake, neutral | 0.3, 3 s, neutral | 0.5, left in first |
|---|---|---|---|---|---|
| air-cooled-flat-six-36 | **dies** / 842 | **dies** / 857 | **dies** / 854 | **dies** / 849 | 848 / 848 |
| big-block-74-pushrod-v8 | - / - | 651 / 651 | 641 / 641 | 653 / 653 | 649 / 649 |
| big-bore-70-pushrod-v8 | **dies** / 751 | **dies** / 746 | **dies** / 753 | **dies** / 750 | 750 / 750 |
| boxer-four-turbo-unequal | **dies** / 790 | **dies** / 803 | **dies** / 800 | **dies** / 791 | 805 / 805 |
| diesel-20-common-rail | 806 / 797 | 803 / 799 | 812 / 813 | 813 / 811 | 812 / 812 |
| economy-four-15 | - / - | 751 / 751 | 750 / 750 | 741 / 741 | 742 / 742 |
| flat-plane-v8-39-twin-turbo | 901 / 901 | 899 / 899 | 902 / 902 | 898 / 898 | 900 / 900 |
| flat-plane-v8-45 | 1001 / 1001 | 998 / 998 | 1004 / 1004 | 997 / 997 | 1004 / 1004 |
| four-cam-v8-50 | **dies** / 703 | **dies** / 702 | **dies** / 704 | **dies** / 697 | 702 / 702 |
| hot-hatch-16-16v | 844 / 845 | **dies** / 841 | 840 / 842 | 851 / 852 | 853 / 853 |
| inline-five-turbo-rally | 998 / 998 | 992 / 992 | 1007 / 1007 | 999 / 999 | 1004 / 1004 |
| kei-660-triple-turbo | 832 / 832 | **dies** / 860 | **dies** / 857 | **dies** / 856 | 860 / 860 |
| pickup-diesel-67-inline-six | - / - | 747 / 747 | 752 / 752 | 759 / 759 | 758 / 758 |
| pushrod-v6-38 | - / - | 657 / 657 | 650 / 650 | 639 / 639 | 649 / 649 |
| rotary-twin-13 | **dies** / 803 | **dies** / 795 | **dies** / 805 | **dies** / 807 | 807 / 807 |
| rotary-twin-na-side-port | **dies** / 807 | **dies** / 789 | **dies** / 802 | **dies** / 792 | 795 / 795 |
| small-block-57-carb | **dies** / 704 | **dies** / 701 | **dies** / 701 | **dies** / 697 | 697 / 697 |
| straight-six-32-high-rev | 852 / 852 | **dies** / 854 | **dies** / 850 | 845 / 845 | 852 / 852 |
| straight-six-twin-turbo-30 | 654 / 654 | 656 / 656 | 645 / 645 | 642 / 642 | 643 / 643 |
| supercharged-v8-62 | **dies** / 699 | **dies** / 692 | **dies** / 705 | **dies** / 697 | 706 / 706 |
| three-cylinder-10-turbo | **dies** / 809 | **dies** / 807 | **dies** / 787 | **dies** / 788 | 809 / 809 |
| turbo-four-20-gdi | 758 / 758 | 748 / 748 | 756 / 756 | 755 / 755 | 738 / 738 |
| twin-cam-roadster-18 | 845 / 845 | **dies** / 852 | 842 / 840 | 853 / 855 | 856 / 856 |
| twin-turbo-hot-vee-v8-40 | - / - | 647 / 647 | 650 / 650 | 648 / 648 | 653 / 653 |
| two-stage-cam-20 | 898 / 898 | **dies** / 902 | 889 / 891 | 901 / 903 | 905 / 905 |
| v10-52 | 900 / 900 | 900 / 900 | 898 / 898 | 899 / 899 | 899 / 899 |
| v12-65 | 898 / 898 | **dies** / **dies** | 903 / 903 | 899 / 899 | **dies** / **dies** |
| v6-35-na | - / - | 703 / 703 | 700 / 700 | 708 / 708 | 706 / 706 |
| v6-35-twin-turbo-pickup | - / - | 650 / 650 | 653 / 653 | 642 / 642 | 658 / 658 |
| vr6-28 | **dies** / 754 | **dies** / 751 | **dies** / 749 | **dies** / 744 | 747 / 747 |

## H2's idle law as filed (86e949b1), alone and with everything (24 Dec, 19:43 to 21:32 UTC)

"Stack": `s1-guard-bounds`, `heat-coolant` 755552d3, `d-neutral-paddle` and `h2-idle-law` 86e949b1, applied without a conflict. **It replaces every "stack" figure above that rested on 9d4a4305.** One run a cell.

| | tip | D's mend alone | H2's law alone | stack |
|---|---|---|---|---|
| first to neutral, standing: died | 10 of 23 | 0 | 10 | **0** |
| 50 km/h, 0.5 brake, neutral: died | 16 of 30 | 1 | 10 | **0** |
| 0.3 brake, neutral: died | 12 of 30 | 0 | 11 | **0** |
| 0.3 brake, 3 s, neutral: died | 11 of 30 | 0 | 10 | **0** |
| 0.5 brake, left in first: died | 1 of 30 | 1 | 0 | **0** |
| the V12, that stop from 40, 45, 50, 55, 60 km/h: died | 4 of 5 | 4 | 0 | **0** |
| a restart that idles high | 16 of 31 | not run | **0** | **0** |
| dead at the end of the short script's stop | 15 of 31 | not run | 10 | **0** |

- **The stops want both patches:** the box's stalls are D's, the V12's and the rest H2's.
- **The short script** is the long one with its long phases at a tenth (90 s of idle, 30 s of cruise, 24 s of full pedal; key off 30 s; 48 s after the restart). The tip latches on 16 in it as in the 26 minutes, 15 of them the same: here the 1.0 three in place of the 3.5 V6. So which builds latch moves with the drive before.
- **H2's law does not touch the warm-up:** small-block 145 s, high-rev six 142, 2.0 diesel 175 with it alone, the tip's figures; 284, 291 and 468 in the stack, the coolant's.
- **The V12's full manifold that would not fire** (not explained above) is explained by H2: too much spent gas in the cylinder below 1000 rpm, then the cam's map swinging the intake cam early (H2's trace, `h2.md` 13b).
- No guard trip and no clipped block in the 93 runs.

| build (tip / H2's alone / stack) | idle after the restart, rpm | its level, dB(A) | after the stop |
|---|---|---|---|
| air-cooled-flat-six-36 | 850 / 850 / 850 | -61.0 / -61.1 / -61.1 | dead / dead / runs |
| big-block-74-pushrod-v8 | 650 / 650 / 650 | -55.4 / -55.4 / -55.3 | runs / runs / runs |
| big-bore-70-pushrod-v8 | 750 / 750 / 750 | -37.8 / -37.8 / -37.8 | dead / dead / runs |
| boxer-four-turbo-unequal | 1416 / 800 / 800 | -58.4 / -64.2 / -64.2 | dead / dead / runs |
| diesel-20-common-rail | 800 / 800 / 800 | -57.8 / -57.8 / -57.7 | runs / runs / runs |
| economy-four-15 | 1396 / 750 / 750 | -60.2 / -67.7 / -67.9 | runs / runs / runs |
| flat-plane-v8-39-twin-turbo | 1516 / 900 / 900 | -36.1 / -41.2 / -41.3 | runs / runs / runs |
| flat-plane-v8-45 | 1615 / 1000 / 1000 | -34.1 / -38.3 / -38.3 | runs / runs / runs |
| four-cam-v8-50 | 700 / 700 / 700 | -58.5 / -58.5 / -58.5 | dead / dead / runs |
| hot-hatch-16-16v | 1450 / 850 / 850 | -58.1 / -68.9 / -68.7 | dead / runs / runs |
| inline-five-turbo-rally | 1656 / 1000 / 1000 | -38.5 / -45.5 / -45.3 | runs / runs / runs |
| kei-660-triple-turbo | 850 / 850 / 850 | -67.0 / -67.2 / -67.1 | dead / runs / runs |
| pickup-diesel-67-inline-six | 750 / 750 / 750 | -55.2 / -55.2 / -55.1 | runs / runs / runs |
| pushrod-v6-38 | 650 / 650 / 650 | -64.2 / -64.2 / -64.4 | runs / runs / runs |
| rotary-twin-13 | 1436 / 800 / 800 | -58.3 / -62.7 / -62.6 | dead / dead / runs |
| rotary-twin-na-side-port | 800 / 800 / 800 | -43.5 / -43.1 / -42.9 | dead / dead / runs |
| small-block-57-carb | 700 / 700 / 700 | -58.9 / -58.9 / -58.9 | dead / dead / runs |
| straight-six-32-high-rev | 850 / 850 / 850 | -42.5 / -42.4 / -42.4 | dead / runs / runs |
| straight-six-twin-turbo-30 | 1268 / 650 / 650 | -56.7 / -70.6 / -70.6 | runs / runs / runs |
| supercharged-v8-62 | 700 / 700 / 700 | -56.0 / -56.0 / -56.0 | dead / dead / runs |
| three-cylinder-10-turbo | 1325 / 800 / 800 | -68.2 / -76.1 / -76.2 | dead / dead / runs |
| tractor-15-inline-six | 700 / 700 / 700 | -53.8 / -53.8 / -53.4 | runs / runs / runs |
| turbo-four-20-gdi | 1363 / 750 / 750 | -61.6 / -68.2 / -68.3 | runs / runs / runs |
| twin-cam-roadster-18 | 1446 / 850 / 850 | -57.9 / -68.9 / -69.0 | dead / runs / runs |
| twin-turbo-hot-vee-v8-40 | 1273 / 650 / 650 | -55.9 / -61.9 / -62.0 | runs / runs / runs |
| two-stage-cam-20 | 1490 / 900 / 900 | -41.0 / -47.9 / -48.0 | dead / runs / runs |
| v10-52 | 1573 / 900 / 900 | -45.2 / -50.1 / -50.2 | runs / runs / runs |
| v12-65 | 1528 / 900 / 900 | -29.2 / -37.0 / -36.9 | runs / runs / runs |
| v6-35-na | 700 / 700 / 700 | -62.8 / -62.8 / -63.0 | runs / runs / runs |
| v6-35-twin-turbo-pickup | 1291 / 650 / 650 | -58.4 / -66.4 / -66.6 | runs / runs / runs |
| vr6-28 | 750 / 750 / 750 | -62.0 / -62.0 / -62.0 | dead / dead / runs |
