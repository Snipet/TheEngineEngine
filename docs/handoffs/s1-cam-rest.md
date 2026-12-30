# The intake cam at rest at a shut throttle near idle (S1, 24 Dec)

## REFILED, 30 Dec: it cures the first build's death under a thrown cam; a cam parked too late comes forward as far as it needs

`patches/s1-cam-rest.patch`, sha256 `6d2278b0f4cc6a4445eb42b1839b1dc6a7111422c0212de69b2907c4758bdd62`. It replaces b406207f, which **took something away** and must not land.

**VER3 read 38c20ea4: GO with three low points; this file answers them.** The exhaust cam's map now has its lines in the ECU case (a person may draw one; no shipped build has one), a comment moved up. **The simulator's code is 38c20ea4's, line for line but for that comment's place**, so what was measured on it holds.

**What it cures** (V's throws, `v-cam-write.md`): `first.json` and `archetypes/v6-35-na`, an intake centre thrown at the idle: **0 dead of 12 with the cam at rest** (b406207f. V has not run this form; a centre thrown to 60 closes early, far from the new term). `first`'s baked map adds 60 degrees, its whole phaser, as the manifold passes 80 kPa. That step is on all 14 baked maps (`Bake.cpp`: parked up to a load of 0.75, the full load's advance from 0.95); the smoothed maps keep it. And the V12 braked to a stand, further down.

**Its place:** by plain `git am` right after `h2-idle-law`, on top of the window's 23 (`sim` 42261eba, `tests` 4d2df582, built here and compared), and on those with the window's four tests patches; `v-cam-write` goes plainly over it. After the window has landed it goes on the landed tree. Its ECU case has a file of its own now, `CamRestEcuTest.cpp`: two filings had met in `EcuTest.cpp`.

### What b406207f took, and why

**An intake duration of 360 degrees, the end of the field's range,** on `twin-turbo-hot-vee-v8-40`: today it starts on it and idles, on every draw I ran. With b406207f it did not start, and died when thrown to it at idle. `three-cylinder-10-turbo` died of the throw too.

Traced on the hot vee: so long an intake closes some 130 degrees after bottom dead centre and pushes its charge back. The manifold fills by itself, 77 kPa 1.6 s after the write and 100 kPa from 2 s. Today the map takes that for load and advances the cam 30 degrees; the intake closes earlier, the engine falls to about 180 rpm, catches, and idles on a full manifold. b406207f held the cam at 0, and it died at 3.3 s.

### The change

**Near the idle with the pedal up, an intake that closes, its phaser parked, later than 115 degrees after bottom dead centre comes forward one degree for each degree past it, never further than its map asks** (`kShutsLatest`; three lines in `ecu1.fm`, the angle passed by `engine.fm`). On 360 degrees the hot vee gets 15 for its map's 30, the V12 11 for 50.

- **The gap to what ships:** the cams with a map park their closing at 71 to 89 degrees, 26 short of where the term begins. **The census on the 23: 15 of 305 move**, the 14 with a cam map and `first`, as with b406207f (what they do is below).
- **No step:** the cam is asked at most a degree for each degree the closing moves (a case, at every closing from 89 to 180). The angle is read as the cam now stands, which `v-cam-write` moves at its rate, not as written.

**The fourteen builds with a map, on the window's 23, with this patch and without** (V's throw limit in both). The application's engine (`reset(rate)`, then `applyBuild`; cylinders 1 and 2 at -2.28 and +0.67 %), its heat free from the warm start. "As opened" is one draw, no seed; "other draws" the same engine, one or two seeds written after the first block:

| | As opened: runs | Live today | **Live with this** | Median least rpm, today / this | Other draws: runs | Today | **This** |
|---|---|---|---|---|---|---|---|
| Started on a closing of 110 | 14 | 14 | **14** | 754 / 754 |  |  |  |
| Started on a closing of 118 | 14 | 13 | **14** | 702 / 754 |  |  |  |
| Started on a closing of 122 | 14 | 12 | **14** | 699 / 754 |  |  |  |
| Started on a closing of 126 | 13 | 13 | **13** | 724 / 747 | 13 | 12 | **13** |
| Started on a closing of 128 | 10 | 10 | **10** | 698 / 727 | 10 | 10 | **10** |
| Started on a closing of 130 | 7 | 6 | **6** | 631 / 684 | 7 | 6 | **6** |
| Started on a closing of 132 | 3 | 1 | **2** | 0 / 630 | 3 | 1 | **2** |
| Thrown to a closing of 110 | 14 | 14 | **14** | 651 / 714 |  |  |  |
| Thrown to a closing of 118 | 14 | 13 | **14** | 566 / 709 |  |  |  |
| Thrown to a closing of 122 | 14 | 12 | **14** | 545 / 682 |  |  |  |
| Thrown to a closing of 126 | 13 | 11 | **13** | 578 / 640 | 13 | 11 | **13** |
| Thrown to a closing of 128 | 10 | 8 | **10** | 538 / 623 | 10 | 8 | **10** |
| Thrown to a closing of 130 | 7 | 5 | **7** | 394 / 611 | 7 | 5 | **7** |
| Thrown to a closing of 132 | 3 | 2 | **3** | 575 / 622 | 3 | 2 | **3** |
| Written from 300 to 360 degrees of duration | 13 | 8 | **13** | 478 / 581 | 13 | 8 | **13** |
| Written from 330 to 360 degrees of duration | 13 | 13 | **13** | 579 / 610 | 13 | 12 | **13** |

- **As opened 174 runs of 176 live, 155 today; the other draws 90 of 92, 75 today. No run that lives today is lost.**
- **The only deaths with it:** the three-cylinder started on a closing of 130 and 132. It dies there without the patch as well. (Started on a duration of 360, which on `straight-six-twin-turbo-30` closes at 125 and so is not in the table, that one dies before its eighth second, with and without: VER3.)
- **It dips deeper than today, and lives,** on some engines written from 330 to 360, where today's map already has the cam forward: the 3.5 V6s 311 and 323 rpm for 430 and 478, the 5.0 V8 469 for 579, the hot vee 420 for 522.

**Why 115: the middle of what works.** The eight builds worst off, six scenes each (started on 360 and on a closing of 124, thrown to both, written across from 300 and from 330), as opened:

| | Scenes lost of 48 |
|---|---|
| The 23 alone | 11 |
| The cam forward to 105 | 3 |
| to 110 | 1 |
| **to 115** | **1** |
| to 120 | 1 |
| to 125 | the hot vee, 3 of its scenes (not all 48 run) |

The one lost at 110 to 120 is the three-cylinder started on 360. **115 is a judgement from this sweep, not a maker's figure.**

**What I had wrong on the way.** (1) A release, the map let in whole between 122 and 126 degrees, from three moments of one random stream on three engines. On seeds the V12, which I had said b406207f stopped, starts *better* with the cam at rest. (2) The release again, at 126 to 129. It lost nobody in 244 runs, all thrown from the file's own cam. Written from 330 to 360 it stopped both 3.5 V6s, 3 draws of 3, where they live today: the cam had to swing 40 degrees within 3 of closing, faster than its phaser moves. VER2's question, "no step while a duration is dragged across the release", found that.

### Shipped builds, driven

20 scenes on each of the 14 and `first`, on their own cams, the application's engine, one run each: stops in gear from 30, 50 and 60 km/h at half and full brake, a lift in third braked to a stand, the dyno let go at four speeds and off idle, blips, the key flicked off, the air conditioner. **300 scenes: the rest stops no engine that ran without it.** (b406207f. The new term does not act on a shipped cam.)

| | Stop without it | Stop with it |
|---|---|---|
| Today's simulator | 9 | 5: the V12 saved in 4 |
| With `h2-idle-law` and the window's first thirteen | 5 | 4: the straight six twin-turbo saved, let go 300 rpm under its idle |

The four left stop either way: the 1.5 four and the three-cylinder as the air conditioner comes on, the hot vee and the 3.5 V6 twin-turbo with the key off for 0.6 s.

### The checks

- **The tier, on this file**, over the 23 and the window's four tests patches (`sim` 27bb500b, `tests` adf1d922): 1100 passed, 2 failed, 0 skipped of 1102. Both fail only for want of the bake: `host.sim.bakes`, and two table cases of `ui.build` that open a shipped build and expect its table current. (Proved on an earlier form's tree: with that one build baked in a scratch copy both go green.) 38c20ea4 on the 23: 1099 and the same 2 of 1101.
- **The nightlies** of the valves, core, ECU, boost, geometry, the cams and the long fuzz, on the same tree: 29 of 29; the engine's full forms, run by themselves, 14 cases of 14. With `h2-idle-nights` in the window that entry takes 282 s by itself here, for its limit of 1800 (this file, the whole tree).
- **Its cases:** the V12 braked from 50 km/h; the pull; the hot vee started on 360; the ECU alone (the band crossed, then every closing from 89 to 180). Nightly: the V12 from 45, 55 and 60 km/h; the V12 started on 355 and dragged from 300 to 360 in a second, the hot vee and the 3.5 V6 from 330 to 360.
- **Breaks:** each caught. No term, or 125: the ECU's case and the hot vee's red. 105, or the map let in whole: both red. The band taken out (`low` held at 1, VER's): the ECU's. The pedal not asked: the ECU's and the pull. The exhaust cam's map read at the moment's load (VER3's): the ECU's. No rest at all: the ECU's and the hot vee's; **the V12's braked stop stays green then, because `h2-idle-law` saves it by itself on this tree.** The rest is the second net there.
- **The bake, on b406207f:** 31 of 31. The 14 with a cam map idle where the ECU asks, warm and cold; my gate reads only those 14. Against a control bake without the patch all 28 of their maps are the same to the last digit. P measured the same: keys only. P's check decides on this form.

### Thrown at V's rates (the lead's question)

`v-cam-write` 2420dec0 over this on the 23, at 15 and at 12 degrees a second; the application's engine, the first draw as opened. Seven throws (each centre to 60 and 160, each duration to 360, both lobes sooner) on `first`, `v6-35-na`, `straight-six-twin-turbo-30` and `straight-six-32-high-rev`:

| | With this: dead, of | The least of the living | Without: dead, of |
|---|---|---|---|
| 15 degrees a second | **0 of 96** | 409 rpm | 8 of 34 |
| 12 | **0 of 84** | 432 rpm | 7 of 34 |

**`first`, its intake centre to 60, at 15: 0 dead of 15 draws,** 601 to 631 rpm at the least; without it 1 of 3. Rows: `data/s1-late-intake-rows.txt`.

### The red: luck in the case, not the patch

*"geometry in place: one write of a larger bore at idle makes no click"*, on `first`, the bore x1.1145: 0.0523 after the write for 0.0312 before, where the case allows 1.5 times.

- **The patch does nothing after that write.** With it and without it, the cam is asked 0 degrees and stands at 0 in every block of the 3 s; the manifold is at most 0.40, where the patch acts only over 0.6. At the case's own moment the lowest speed is 957 rpm on both, the strongest firing 55 and 54 N m. My first guess, that the cam acts there, was wrong.
- **What differs is which firing is the loud one.** The runs part 0.05 s after the key, at 168 rpm with the manifold full: without the patch the maps ask for 10.5 degrees while the starter turns, with it 0.
- **The case goes red without the patch as well.** 40 writes, 2.03 s of idle apart:

| Loudest sample of the 3 s after over the loudest of the 1 s before | Median | Most | Over 1.5 |
|---|---|---|---|
| The write, without the patch | 1.27 | 1.62 | 4 of 40 |
| The write, with it | 1.19 | 1.68 | 2 of 40 |
| No write at all, without the patch | 1.13 | 1.41 | 0 of 40 |
| No write at all, with it | 1.05 | 1.35 | 0 of 40 |

- **A first set, put aside:** 40 moments only 0.032 s apart read 1 of 40 without the patch and 8 of 40 with it. They are not 40 readings. With no write, all 40 have the same loudest sample: they share one run of firings. (HEAT's rule since, `heat-seeds.md`: moments 2.03 s apart are other firings, but of one random stream. The table shows that the case can go red without the patch. It is no measure of how often.)
- **N1 has restated the case** at the lead's word (`n1-click-against-control`): the write against the same engine with no write, at twenty moments, by the sharpest corner. N1 reads 1.47 at the worst on this tree, for a bound of 3.
- The probe: `probes/s1-write-at-idle.cpp.txt`.

### The census: 15 of 306 move, and by how much

The 14 archetypes with a cam map, and `first`. One run each: a 1 s start, 14 s of idle, 2 s of full pedal, 9 s shut. With the patch against without it:

| | The difference, at most, over the 15 |
|---|---|
| Cranking | the cam stays at 0, where it moved 3 to 8 degrees; running at the same time to 0.01 s; the flare within 8 rpm |
| Idle | mean speed 0.3 rpm, mean torque 0.4 % |
| The pull | mean speed 0.25 %, mean torque 1 %, the most cam 0.3 degrees |
| 3 s after the lift | mean speed 1.2 %, the least 2 % |
| The 6 s after that | mean speed 0.7 rpm; the three-cylinder 6 rpm |

None stalls. Single loudest samples differ by up to 45 % either way; from one run each, I read nothing in that. **These runs do not reach where the patch does its work:** a car braked to a stop in gear, further down.

**The form as written** (it replaces the proposal's below): the cam is not forced to 0. With the pedal up (under 0.01, free from 0.03) and the speed falling from 1.6 to 1.2 times the idle the ECU asks for, **both cams' maps are read at a load of at most 0.6.** A drawn map is still obeyed. **The 0.6, the band and the pedal's bounds are my judgement: the source says only "most retarded while idling".**

- **At rest is the map's 0** on all 14 builds and `first`: the intake cam's parked, latest position; each map asks for it up to a load of 0.75. No shipped build has an exhaust cam map; that cam goes by our own schedule, at rest under 12 % of the redline.
- **No idle sits in the band:** the idle asked for holds the cold rise, so a fast idle stands at 1.0 of it, too.
- **No step:** the band crossed in 4 s with the manifold full, at most 0.008 degrees in a step of the ECU, where a phaser moves 0.033. **Three breaks, each caught:** a threshold for the blend (50 degrees), the pedal not asked, no rest at all.
- With this form the V12's least is 642, 540, 465 and 429 rpm, from 45, 50, 55 and 60 km/h. The table below is the first form's.


*For the lead, H2 and P. Measured and read; no patch yet. It goes on `s1-cam-maps-smoothed`, in the tables' window. `archetypes/v12-65`, warm, air 15 C, driven in first to the speed and braked at 0.5 to a stand with the pedal up (HEAT's row, H2's drive).*

**The answer.** The cam should stay at rest there, and that alone saves the V12: **4 of 4 live, where 4 of 4 died.** Real engines do it, by name. My smoothed maps do not cure it.

## Measured

| Lowest rpm, then its fate, braked from | 45 km/h | 50 | 55 | 60 | The cam under 1400 rpm |
|---|---|---|---|---|---|
| The tip | dies | dies | dies | dies | 46 to 50 deg |
| The tip, my smoothed maps on | dies | dies | dies | 296, lives | 46 to 50 deg |
| **The tip, the cam at rest** | **611, lives** | **550, lives** | **481, lives** | **469, lives** | **0** |
| H2's idle law | 867 | 848 | 822 | 811 | 0 |
| H2's idle law, the cam at rest | 867 | 847 | 816 | 819 | 0 |

- **What happens on the tip** (from 50 km/h): at 678 rpm the manifold has filled to 0.71 of the outside, at 560 to 0.84, and the map answers with 16, 33, 46 degrees. More overlap, more spent gas, no torque. I had predicted the cam came too late to matter, from H2's trace. **That was wrong.**
- **With H2's law** the engine never falls that far, so the rest changes nothing there. The two are not in each other's way. The rest is the second net, for an engine that is falling for another reason.

## What real engines do

- **Toyota, Technical Training**, a VVT service document as filed with the US road safety agency ([INRD-PE21005-17010](https://static.nhtsa.gov/odi/inv/2021/INRD-PE21005-17010.pdf)): *"The intake valve timing is set to the most retarded angle while the engine is idling."* And of moving it there by hand: *"when the valve timing is changed at idle with an active test, the engine will run rough or may die."* That is our V12.
- **Toyota's VVT-i modes**, as [a Toyota club's page](https://toyota-club.net/files/faq/16-01-01_faq_vvt_4_eng.htm) lists them (not the maker's own): idling, the latest intake opening, least overlap; starting and stopping, least overlap, *"prevention of exhaust gases by-pass to intake"*.
- **Looked for and not found:** the pedal and speed thresholds a maker uses (Bosch ME7's camshaft function by name). So the numbers below are judgement.
- **Our own formula does it already** (`valvetrain/phaser.fm`, `schedule`): nothing under 12 % of the redline. Only the map path lacks it.

## The proposal

In `Ecu1`, on both cams' map readings: **with the pedal up (under 0.01, free from 0.03) the cams go to rest as the speed falls from 1.6 to 1.2 times the idle asked for.** With the pedal down nothing changes, so a pull from idle keeps its 50 degrees, and the bake's full-load cell stays honest.

**It moves** (to be measured with the patch): idles whose map asks for something there; the 14 phased builds at most. **Its case:** H2's row, the V12 from 50 km/h: the cam at 0 through the fall, and the engine alive without H2's law.
