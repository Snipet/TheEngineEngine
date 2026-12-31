# N3: the second hand on `h2-idle-law.patch`

## Where this stands, 30 Dec (09:39 UTC)
- **Verdicts given:** H2's idle law, 86e949b1: agree, with the three rows of section 3 against it. The air conditioner's cause:
  `n3-air-conditioner.md`, done.
- **Finished since the pause:** the V12's row on the other 27 petrol archetypes: 0 of 162 dead (section 3, row 1).
- **The lead's answers (30 Dec):** the law does not wait for `h2-idle-start`, which is a patch of its own over it. The bench's unseen
  stall is not meant, and H2's `h2-stall` answers it in the application; the simulator's state is left.
- **`h2-idle-cold-start.patch`, 768b081d: my agreement of 13:43 is WITHDRAWN.** It held at 60 to 160 s of idle and does not at
  600 (sections 8 and 9). The lead has ruled it out of the window.
- **H2's F14, filed as `h2-idle-cold-start.patch` 701f00ce (`sim` c28f1300, the same): AGREE** (30 Dec, 23:13 UTC; section 10).
- **Next, when they are filed:** the V12's half of `h2-idle-start`, on section 3's grid; the compressor's patch on my 18 builds at four instants.

24 Dec, 19:45 to 23:55 UTC. Asked by the lead. Measuring only: no code is proposed and no file but this page is changed.
MEASURED unless marked READ, one run a row unless said.

**The file:** 86e949b17bfb…, as H2 filed it at 19:42 UTC (b7c42321). **The tree:** sim 108c8099 with `s1-guard-bounds`
(04e6dd49) under it; `ecu.fm`, `ecu1.fm` and `idle.fm` are the patch's own blobs. "Today" is the same tree without the patch. Content
58040c4a, SimHost, engine at 96 kHz, 288 K and warm unless said. The sequence is mine, not H2's.

## 1. The verdict
**I agree: no latch in any piston engine's row, and nothing that lives today dies, but for the three rows in section 3.** The settled
idles do not move. There is one price a person can feel (section 4).

## 2. What holds
| Row | Today | The law |
|---|---|---|
| **Restarts, driving, 31 archetypes:** off 1, 5, 60 s, a key-on stall; 120 s each (124) | 25 of 31 builds high for good at each | **0 high;** within 3 rpm of the first idle at 10, 40 and 120 s; back within 100 rpm in 3 s |
| **Holds, 10 archetypes:** the dyno at −100, −30, 0, +30, +100, +300 rpm for 60 s, let go (60) | 9 of 9 petrol builds latch after −100 and −30 | **60 of 60 back in 2 s;** least 518 on 650 (the V6 pickup, after −100) |
| **Road, 4 builds:** a minute up a grade, a minute down 15 %, a minute in D on the brake | all return | all return within 5 s of the clutch or N |
| **Edits, 6 builds:** displacement × 1.5 and back, a race cam and back, idle asked 1500 and back | latches on all six | none |
| **Cold at 253 K, restarted, then warmed, 6 builds** | latches on all six | none |
| **Restarts in gear (roadster), in N and rolling (V6 pickup)** | +583 to +604 | none |
| **A foot at 0.02 to 0.08 for 6 s, then lifted, all 31, drive and bench (248)** | the big-block 7.4 and the supercharged 6.2 stop; deepest dip 900 | **no stop; deepest dip 86** |
| **Settled idles, 31 archetypes, 40 s** | | **the mean moves by less than 0.01 rpm;** the scatter does not grow |

**The dip after a blip** (0.6 for 0.5 s driving; 0.3 for 1.5 s; 0.05 for 5 s; 0.6 for 0.5 s on the bench), rpm under the idle:

| | today | the law |
|---|---|---|
| big-block 7.4 | 240, 174, **stops**, – | 52, 58, 65, 73 |
| economy four | 147, 148, 146, 150 | 23, 21, 20, 35 |
| flat-plane 4.5 | 234, 241, 376, 198 | 46, 39, 58, 60 |
| inline five | 243, 246, 208, 223 | 23, 24, 33, 40 |
| kei | 164, 160, 159, 177 | 31, 30, 28, 43 |
| rotary | 179, 178, 232, 195 | 41, 40, 56, 47 |
| straight-six 3.2 | 129, 128, 172, 137 | 14, 14, 14, 36 |
| supercharged V8 | 115, 123, 222, 146 | 45, 49, 44, 74 |
| turbo four | 144, 142, 140, 160 | 19, 19, 18, 40 |
| roadster | 155, 153, 182, 183 | 28, 25, 56, 35 |
| V10 | 147, 148, 431, 144 | 19, 36, 49, 45 |
| V12 | 217, **stops**, –, – | 59, 121, 75, 83 |
| VR6 | 153, 149, 181, 164 | 16, 18, 38, 38 |

**The 43 own geometries that are no rotary** (the patch changes their ECU too):

| Row | Today | The law |
|---|---|---|
| Restarts on the bench, off 1, 5, 60 s (129) | 38 high | **0 high,** back in 2 s |
| A stall on the bench, key off 1 s, started (43) | 10 high | **0 high** |
| Two key-on stalls, driving (86) | none high; back in up to 8 s | none; back in 2 s |
| Starts on the bench left standing, of the 172 above | 6 | 7 (a small twin's or single's coin, as H2 says) |
| Holds at −100, −30, +30, +300 rpm for 30 s (172) | 27 high, 15 at a stand or off the idle | **172 back at once** |
| Blips, 0.6 and 0.1 for 1 s (86): the dip, median and greatest | 100, 186 | 36, 130 |
| Air conditioner on, four instants (172), stalls | 59 | 46 |

## 3. Where it is worse than today
1. **`v12-65` let go by the dyno under its idle, on the BENCH, dies.** VER-F's row; I had missed it: the V12 was not among my
   ten builds, and I let those go in driving mode. The least speed after the release, rpm on 900, one run each:

   | held for | −120 | −100 | −90 | −80 | −70 | −60 | −50 | −30 | −10 | +5 | +30 | +100 | +200 |
   |---|---|---|---|---|---|---|---|---|---|---|---|---|---|
   | law, 3 s | 461 | **dead** | **dead** | **dead** | 229 | **dead** | 260 | 328 | 357 | 375 | 453 | 501 | 369 |
   | law, 6 s | 485 | **dead** | **dead** | 212 | 151 | **dead** | 277 | 301 | 383 | 346 | 422 | 510 | 431 |
   | law, 20 s | 468 | 497 | **dead** | **dead** | **dead** | 213 | 260 | 305 | 364 | 391 | 455 | 506 | 358 |
   | today, 3 s | 618 | 571 | 604 | 637 | 560 | 502 | 494 | 408 | 249 | 361 | 331 | **dead** | **dead** |
   | today, 6 s | 679 | 729 | 718 | 565 | 552 | 631 | 597 | **dead** | 325 | 243 | 260 | **dead** | **dead** |
   | today, 20 s | 882 | 847 | 848 | 852 | 803 | 723 | 759 | 636 | 626 | 229 | **dead** | **dead** | **dead** |

   **The law dies 10 of 39, all from 60 to 100 under; today 8 of 39, seven of them at 30 or more over.** So the law moves the hole more than
   it opens one. **No other petrol archetype does it:** the other 27 on the bench,
   90, 60 and 30 under after 3 and 20 s: 0 of 162 dead, the least 412 rpm. **In driving mode the law dies 0 of 39,** the least 844. The single distances differ from VER-F's (dead at −50
   and −30 after 3 s there, alive here): chance by the moment, the same band.
2. **A race cam in hard cold, restarted after a stall: `v6-35-na`.** At 253 K, after some 60 to 160 s of idle, stalled with the key
   on, 3 s at a stand, 2 s of START: **the first crank fails 9 of 32; today 0 of 32.** It catches near 450 rpm and dies. The cause as the trace shows it:
   this idle needs the integral near 0.5; the law starts it from 0, today's stands wound at 1. One of these also stood
   after a second crank; the rest ran.
   - **How narrow it is:** 0 of 8 at 273 K. 0 of 8 each on eight other archetypes with the same cam at 253 K. **On its own
     cam, 0 of 112: all 28 petrol archetypes, 253 K, half warm.** Stalled a few seconds after a start, six builds with the
     cam at 253 and 288 K and on their own at 253: 0 of 216 (today 1).
   - **My judgement: not a reason to hold the file.** H2 has the row, and names a cure to try (a start position by the coolant).
3. **`bike-vtwin-45` dies of the air conditioner at one instant of four;** today none of four. H2's page says the same (1 of 14).
   The compressor's own patch is to cure these.

## 4. The price: a resting foot holds the idle up
The valve gives nothing back while the pedal is down, so the pedal's air adds to the idle's:

| Pedal held 6 s, over the idle, 62 build and mode pairs | 0.02 | 0.03 |
|---|---|---|
| today, median and greatest, rpm | 0, 2 | 0, 30 |
| the law | 53, 159 | 111, 253 |

It goes on the lift, with a dip a quarter as deep as today's by the median (33 for 125). A cable throttle does the same; it is H2's trade for no stall.
**I suspected a latch here, and did not find one:** lugged up a grade for 40 s, then the clutch in and a foot left at 0.03 or
0.05, three cars stand 116 to 309 rpm over (the 309 is the
pedal's own air: today 312) and come back on the lift. Keyed with a foot at 0.03, no archetype latches either.
A lug hard enough to wind the valve far open I did not reach (0.16 at the most).

## 5. Not cured, and not the patch's
- **The rotaries among the own geometries.** `ref-16-rotary-2` idles about 200 over after most rows, rotary-3 now runs but
  swings, rotary-4 dies. H2 names them; they wait for N1's shared ports.
- **On the bench the reference's ECU never sees a stall** (READ, `ecu.fm`: the stall rule is for a driven engine). The crank stands, the
  state stays "running" and START does nothing until the key has been off. It is so on both trees, on every own geometry.
  Whether that is meant is for the lead; I name no fault.
- **The small-block after the 15 % hill** dips to 498 on 700 as the clutch goes in (552 today) and is back in 3 s.

## 6. What I did not run
`tests/`, other rates than 96 kHz, 253 K on the own geometries, and a listening.

## 7. To make the rows again
SimHost at a host rate of 48 kHz, `warmEngine()`, blocks of 120 to 480. START: key on 1 s, START 2 s, on. STALL: `crank.omega` written to 5
rad/s for 0.2 s, the key on. HOLD: `ctl.dynoSpeed`, `ctl.mode` 2, then 1 (driving) or 0 (bench). Speeds are 0.2 or 1 s means, the
least and greatest read each block. The V12's grid: bench, 11 s of idle, the hold, 8 s read. The race cam: intake 310° at the
seat, 270° at 1 mm, lift 15.2 mm, centre 104; exhaust 316°, 276°, 15 mm, 108.

## 8. `h2-idle-cold-start.patch` (768b081d, filed 30 Dec, 12:50 UTC): agreed at 13:43, withdrawn (section 9)
30 Dec, 12:52 to 13:43 UTC. The tree of the sections above with this patch over it; its `idle.fm` is the patch's own blob, b8724cd1. "The law" is
that tree without it. (`h2-continuous-lift` and `h2-idle-cases` change nothing under `sim/`.) Driving, engine stone cold at the air's
temperature unless said, one run each.

**The race-cam V6, `v6-35-na`, stalled half warm with the key on, first crank dead:**

| Air | Today | The law | With the patch |
|---|---|---|---|
| 253 K, my 32 instants again | 0 of 32 | 9 of 32 | **0 of 32** |
| 253 K, 16 instants more | | | **0 of 16** |
| 240 K, 16 instants | 1 of 16 | 5 of 16 | 1 of 16 |

**The margin is thin, as H2 says:** the least speed of a crank that lived is 339 rpm at 253 K and 305 at 240 K (means over 0.2 s; today at
240 K, 983). At 240 K it is as good as today, not better.

**Every petrol archetype on its own cam,** 253 K, 100 s of idle, stalled, cranked: **0 of 112 dead.** The other five race-cam builds: 0 of 30.

**Does a cold start flare or hunt with it?** All 28 petrol archetypes, 25 s from a first cold start, the patch against the law:

| | the flare, median and greatest change, rpm | the hunt (sd), greatest rise |
|---|---|---|
| own cam, 240 K | 0, +98 (`three-cylinder-10-turbo`; the least −60) | 0.3 |
| own cam, 253 K | 0, +2 | 0.2 |
| own cam, 273 K | 0, +2 | 0.2 |
| own cam, 293 K | 0, +1 | 0.3 |
| race cam, 253 K | 0, +318 (the straight-six below; no other stops) | |
| idle asked 1500, 253 K | −1, +6 | 0.5 |
| a foot at 0.05 for 6 s, then lifted, 253 K | +1, +18 | |
| the V6 pickup put in D on the brake 1 s after the start, 253 and 293 K | −2 and −1 | 0 |

**A warm start is the same:** the turbo four's start, restart and key-on stall read the same to every printed figure.

**One build cannot idle there on any tree, and it is not these patches':** `straight-six-twin-turbo-30` with the race cam at 253 K dies on its first
start, 3.6 s after START is let go on today's code and on the law, 8.2 s after with the patch, the valve wide open; a second crank dies too.
(Eight start times gave the same run each: from a stand it is one reading, not eight.) The cam is far outside what that engine has.

## 9. The window's trees, longer idles, and the cause (30 Dec, 13:45 to 19:55 UTC)
**Which engine.** From here on "the default engine" is the application's: SimHost, the build's file opened fresh with the cold air and the
cam in it (cylinder 1's bias −0.0228), heat free. "Moments" are the same engine with `noise.rs` written after the first block. Sections
2 to 8 set the air and the cam after opening, which redraws the cylinders, or wrote the seed at load: **other engines off the line**. Their
counts across moments ("9 of 32") are of one random stream, not rates.

**The trees,** each rebuilt here to its hash: today `sim` 45adf5c; the window's twenty e09e5bbe; the window's final 23, 42261eba.

### 9a. The V12 let go under its idle on the bench (section 3, row 1)
Dead of 39 (13 distances by 3, 6, 20 s), three seeds at load, other engines:

| today | the law alone | the law and `h2-idle-let-go` 538acf6c | the twenty | the twenty and the let-go |
|---|---|---|---|---|
| 8, 7, 8 | 11, 15, 15 | **0, 0, 0** | 2, 2, 2 | **0, 0, 0** |

**On the twenty it is no chance:** held 6 or 20 s at 100 under, dead at all three seeds. The band is narrow, 98 to 104 under, moving with
the hold: 4 of 24 rows round it die. VER-F's 60 missed it and its re-run found it. My ten builds' holds on the let-go: 60 of 60 back in 3 s.
After a minute at 100 under some flare 280 to 294 rpm over (49 to 53 without it).

### 9b. The race-cam V6 cold, by the length of the idle
`v6-35-na`, my race cam, 253 K, stalled with the key on, 3 s, START 2 s. First cranks dead of 8: the default engine; then its moments.

| Idle (coolant on the 23) | the 23 | with 3248b5af (768b081d over the 23) | with H2's candidate 00d3168e | today (its coolant) |
|---|---|---|---|---|
| 100 s (273 K) | 0; 0, 0, 0 | | | |
| 300 s (299 K) | 2; 0, 1, 1 | | | |
| 400 s (309 K) | 1; 1, 0, 4 | 0; 0, 0, 0 | | 0; 0, 0, 0 (344 K) |
| 500 s (317 K) | 2; 2, 2, 3 | 1; 0 at seven | 2; 0, 0, 0 | 0; 0, 0, 0 (354 K) |
| 600 s (324 K) | 1; 2, 2, 2 | 0; 5 of 56 | 1; 0, 2, 0 | 0; 0 of 32 (362 K) |
| 700 s (330 K) | 0; 0, 0 | 0; 0, 0 | 0; 0 | 0 |
| 800 s (336 K) | 0; 0, 0 | 0; 0, 0 | 0 | 0 |
| 1000 s (346 K) | 0; 0, 0 | 0; 0 | 0 | 0 |

- **The weak stretch** begins between 273 and 299 K and ends between 324 and 330 K.
- **I first told the lead that the window loses none: true at 100 s only.** `heat-coolant` had hidden it: it warms the coolant more slowly, so
  at 100 s the target is still 1070 rpm for 939. The law with it alone 0 of 48; the window without it 9 of 48. It delays the row, no more.
- **The margin:** today's living cranks stay over 900 rpm; with 3248b5af they fall to 220 (500 s) and 309 (600 s).
- **A second crank does not always do:** at 600 s four of the 23's five dead failed it too.

### 9c. The cause, by changing one value
**The law empties the valve's integral at a stand; today's code cranks with it at 1.** H2 found it by its trace; this is the same from the other side.
The 23, 500 s of idle, eight cranks a run:

| Set once | Dead | Speed as START is let go, rpm | Least |
|---|---|---|---|
| nothing | 2 of 8 | 139 to 749 | |
| the integral to 0.5, 0.05 s into the crank | **0 of 16** | 861 to 970 | 728 |
| the integral to 1.0 | **0 of 16** | 1029 to 1106 | 858 |
| the after-start air alone (0.5, 0.7, 1.0), after the catch | 0, 1, 1 of 8 | 280 to 899 | |

In one crank at 317 K: today's valve is at 1.00 as it catches and the engine at 965 rpm half a second later; on the 23 it is at 0.15 and the engine
at 600, burning a part of its charge. **I told the lead that more valve adds no air, since the manifold reads 100 kPa either way: wrong.**

### 9d. Every petrol archetype on its own cam
The 23, 253 K, the default engine, 28 cranks a build from 80 to some 450 s of idle, 6 s of idle between: **0 of 784 dead, all 28 builds;** the
least 660 rpm. The form is milder than 9b's: the race cam in it lost 2 of 112.

## 10. The remembered idle: E7 to F14 (30 Dec, 20:03 to 23:13 UTC)
H2's forms over the 23, `sim/ecu/idle.fm`: an engine cranks on no less than it last idled on (E7, 1ef7c00c); a start that sags is wound faster (F9
60c22acd, F11 3f473341); the valve opened at once only from 300 rpm under, and only a free engine helped (F13 c8d3b146); nothing for one that was
held since its catch (**F14 099dc334, `sim` c28f1300**). The default engine first, as in section 9.

**The verdict on F14: agree.** I found no crank, hold or restart that it loses and today's code keeps.

### 10a. Fitting a big cam while the engine stands (VER-F's row)
Warm, 20 s of idle, key off, my race cam set at the stand, START, 60 s read.
- **It is the mode that decides:** on the bench the V6 dies on the 23, 4 of 4 at 1.2 to 1.4 s; in driving mode 0 of 16, whatever the key does. VER-F, alone, found
  the same.
- **Which builds may be asked:** with the cam in the file, warm, today's code idles 60 s on 26 of 28 driving and 25 of 28 on the bench. **`v12-65` and
  `straight-six-twin-turbo-30` cannot idle on it on any tree tried;** nor, opened with it on the bench, `v6-35-twin-turbo-pickup`. My first V12 counts read only 10 s and were wrong.
- **On the bench, 25 builds, the default engine:** today 0 dead; the 23 loses the V6 and the hot-vee V8, on three cranks in a row; E7 and F9 none.

The least speed of the first start, the default engine and three moments, rpm:

| | today | E7 (one or two runs) | F9 | F11 | **F13** |
|---|---|---|---|---|---|
| bench: V6 | 638 to 647 | 349 | 414 to 467 | 538 to 585 | **432 to 480** |
| bench: hot vee | 616 to 627 | 248 | 275 to 338 | 433 to 455 | **344 to 439** |
| bench: pickup V6 | 563 to 580 | | 293 to 298 | 495 to 533 | **475 to 499** |
| driving: V6 | 623 to 636 | | 521 to 528 | 550 to 554 | **520 to 543** |
| driving: hot vee | 606 to 616 | | 436 to 451 | 502 to 542 | **393 to 476** |
| driving: pickup V6 | 532 to 562 | | 398 to 408 | 515 to 542 | **436 to 472** |

None dead in any of these. **F14 gives F13's 24 runs again, equal to every printed figure. On the whole list F14 loses none:** 26 builds driving and 26 on the
bench, the default engine, three cranks each; the lowest 402 (hot vee, bench). F11 was better here and was dropped for a second kick on ordinary cold starts (VER3).

### 10b. The cold row (section 9b), dead of 8 a cell

| | driving, 300 to 600 s | bench, 300 and 500 s (key off after the stall) |
|---|---|---|
| today | 0 at 400 to 600 s | 0, 0; least 901 |
| the 23 | section 9b | 1, 3 |
| E7 | 0 of 128, the default engine and three moments; least 634 | |
| F11 | 0 of 32; least 667 | 0 of 64; least 649 |
| **F13** | 0 of 16 (500, 600 s); least 669 | 0 of 16; least 638 |

An edit of the air by half a degree between the stall and the crank: F11 0 of 32.

### 10c. A stop and a restart after the idle was disturbed (F14)
Ten builds; the dyno at 100 and 30 under, at the idle, 30 and 300 over for 30 s, let go, and stopped while held; a foot at 0.03 and 0.05; a blip; the
air conditioner on and off; another idle asked and back; three starts in a second; a lug up a grade and a hill, three cars. **196 rows: 195 alive, none
high, all back within 3.6 s.** The one death, `kei-660-triple-turbo` started with the air conditioner on, is on the 23 and today's code too.

### 10d. A stale memory (F14)
**Can a person do it?** (READ, `heat.fm`; MEASURED.) Moving the air while the engine stands takes its coolant, oil and walls there at once, but only if it is less than half
warm; a warm engine stays warm. A cold start from the settings is the next launch's, with nothing remembered.
- **Made warm (317 to 325 K), used at 253 K:** V6 with the race cam 0 of 6 dead; all 28 on their own cams 0 of 28.
- **Made cold, used warm (313, 368 K):** V6 0 of 4; own cams 0 of 28.
- The highest flare is 283 rpm, back in 3.6 s; the V6's 273, back in 4.6 s.

### 10e. Ordinary cold first starts, 28 archetypes, 253 K (F13)
Over the settled idle, mean: F13 63 driving and 66 on the bench; the 23 62 and 65; today 56 and 60. One build is more than 30 over today's:
`straight-six-32-high-rev`, 45 and 52 for 5 (the 23 15).

### 10f. The reference's ECU at 253 K: `default.json` and `v8.json`
A first start, a stall and a restart, a stop of 3 s and a restart, 60 s each, bench (the key off after the stall) and driving; one run each. **None dead.**
- **The filed patch and the 23 are the same** in all four, to every printed figure (0.2 s means). So are H2's law alone and today's code.
- **The 23 is not the same as today's code, and it is `heat-exhaust-walls` alone:** `d-car-speed` over today's code, and `heat-slow-states` over it, change
  nothing; with the walls' patch over them the 23's figures come out exactly. It is so warm (293 K) too, both modes. HEAT found the same apart
  (`heat-float-steps.md`, last section): it is by design, and the null test's reference takes the same change.

**What parts first** (bench, 253 K, from START, every 20 ms): the pipes' walls, by 1e-6 K at 0.06 s; then the pipes' gas, by 1.5e-5 K at 0.3 s; then the
cylinder, the port's gas and the manifold together, at the first burns (0.42 to 0.52 s); then the speed; then the idle valve. By the last restart the walls are 0 to 3.5 K
apart on the Default and 0.1 to 5.4 on the V8, the most at the last pipe. HEAT read the headers' only: 0.1 to 0.8 K.

**Is it more than another moment of today's engine?** Today's code against itself, `noise.rs` written after the first block, six moments on the bench. The greatest
gap in any 0.2 s mean, rpm: the first start; the restart after the stall; the last restart.

| bench | today against itself | the 23 against today |
|---|---|---|
| Default, 253 K | 11 to 16; 100 to 432; 297 to 364 | 12; 82; **377** |
| Default, 293 K warm | 24 to 30; 255 to 420; 26 to 265 | 28; 222; 31 |
| V8, 253 K | 2 to 4; 112 to 395; 28 to 360 | 4; 100; 360 |
| V8, 293 K warm | 6 to 7; 56 to 474; 81 to 245 | 6; 274; 136 |

**No more than chance:** 11 of 12 cells are no greater than six moments give; the twelfth, 377 for 364, is 13 rpm over. Driving, three moments: the Default 8 to 36 for the 23's 9 to 22; the V8 6 to 9 cold for 7 to 9, 19 to 506 warm for 22 to 91.
The settled idles are within 0.9 rpm, but for the next line.

**Seen on the way, today's code:** `v8.json` warm, driving: one of four moments settles at 1743 rpm for 1257 after the restart from the stall, its valve's integral at 0.91. It is the reference's ECU, whose restart latch is kept on purpose (H2's 13b).

### 10g. A night's case that is missing
No case holds the reference's ECU through a cold RESTART. What it would be: `default.json` and `v8.json` with 253 K air in the file, opened fresh, bench and driving; 60 s of idle; stalled, 3 s
(on the bench the key off, or START does nothing); START; 60 s; key off 3 s; START; 60 s. **It asks:** the engine runs at the end of each 60 s, and the mean of the last 10 s stands within 25 rpm of a stated
idle for that temperature. Not the flare, nor when it falls: these part by 400 rpm between two moments of one engine. Driven warm it would need room for the V8's latch; cold I met none in 17 runs of today's V8.

## 11. A light engine on the reference's ECU, stopped warm and started (31 Dec, 00:09 to 00:41 UTC)
The lead's row, after H2 found `engines/ref-01-twin-360` worse on the window than on `main`. 293 K, warm, a stop of 4 s, START let go as `ecu.state` reads 2.
**All that die do so 0.2 s after the catch:** one firing passes 550 rpm, the starter lets go for good, and the next compression stops the crank.

**Counted over many natural stops** (each after another length of idle; up to 72 a cell, one stream; stops from a running engine only), alive:

| | bench: `main` | bench: the filed tree | driving: `main` | driving: the filed tree |
|---|---|---|---|---|
| twin-360 | 27 of 48 | **0 of 72** | 1 of 72 | **72 of 72** |
| V-twin 45 | 70 of 71 | 54 of 68 | 29 of 72 | **72 of 72** |
| twin 270 | 3 of 38 | **64 of 67** | 18 of 72 | **72 of 72** |
| single | 4 of 36 | 0 of 72 | 4 of 72 | **72 of 72** |
| all four | 104 of 193 | 118 of 279 | 52 of 288 | **288 of 288** |

- **On the bench the window is worse on three builds and better on one; driving it is better on all four and lost none.**
- **The resting angle has a large part, as H2 found.** On the bench the twin-360 lives from 331 to 350 degrees of a turn on `main` and dies from 285 to 338; the filed tree's steady idle always rests it at 253 to 274,
  and it always dies.
- **The angle is not all of it.** Taking only stops that rest within 2 degrees of one on the other tree: `main` lives 18 of 49, the filed tree 253 of 289. The twin 270 on the bench at 342 to 355: 2 of 11 and
  47 of 47. What else the stop leaves behind I have not found.
- **It is not the valve's stored value:** `idleInt` set at the crank to the other tree's (0.82 on the filed tree, 0.15 on `main`) leaves every row as it was: the filed tree's twin-360 on the bench 1 of 35, `main`'s
  driving 1 of 36.

**A row of eight moments at one stop length misled me first** (1 for 0 and 1 for 8 on the twin-360): the seeds change the burns, and the crank still rests in the same place. Count such a start over many stops.
In section 2, "starts on the bench left standing, 6 for 7" is this same row, not split by build there.

**The second press** (the filed tree, bench, natural stops). With the key off between, it started every first press that had died: off 1 s: twin-360 19 of 19, single 22 of 22, V-twin 3 of 3;
off 0.2 s: 5 of 5, 33 of 33, 3 of 3. START pressed again without the key off: 0 of 61, for the ECU still says it runs. The application turns the key off itself once the crank has stood 0.1 s
(READ, `h2-stall`; not driven through the shell). In these stops a few first presses did live: twin-360 4 of 45, single 5 of 92.

## 12. The starter that helps again after the catch, `3edabab1` (31 Dec, 00:50 to 03:10 UTC)
MEASURED on `sim` 84da7308 (the window's head with the cure) against 4426ef63 (the same without it); half-warm also against `main`, 45adf5c7. The default moment, START let go as `ecu.state` reads 2 unless said.
Counts are of stops from a running engine only. READ is marked.

**1. What still dies: the 51 builds of `engines/`, 293 K, up to 8 stops each**

| | without | with the cure |
|---|---|---|
| off 4 s, bench | 25 of 390 | **4 of 392** |
| off 4 s, driving | 0 of 402 | 0 of 402 |
| key flicked off 0.2 to 0.7 s, bench | 14 of 392 | **2 of 395** |
| key flicked off 0.2 to 0.7 s, driving | 4 of 402 | **5 of 402** |

VER-F counts 5 of 204 and 11 of 204 on the bench by another script; I have not run theirs. The eleven of mine, in three kinds (degrees in a cycle of 720):

- **Two-strokes, off 4 s, bench: 4.** `two-stroke-kart` at 699; `two-stroke-mx125` at 667, 672, 677 (it lives at 282 to 345 and at 706). The starter never comes back: READ, the cure asks `ownGeometry`, which is 0 on a two-stroke.
  The kart gave one stop from a running engine; traced over all eight stops, it died each time.
- **Driving, a flicked key: 5.** `bike-twin-180` (388 degrees, the key back at 554 rpm), `ref-00-single` (712, 132 rpm), `ref-02-twin-270` (639 and 640, 471 and 452 rpm), `ref-07-xplane-i4` (338, 556 rpm). All five are the stall rule, below.
- **Rotaries, a flicked key, bench: 2.** `rotary-4` (559, 778 rpm): it falls under 550 rpm at 0.58 s, after the cure's 0.5 s is over; the starter never comes. `rotary-3` (241, 652 rpm): the starter helps for 0.24 s, the engine
  reaches 1559 rpm, sinks again and is under 550 rpm at some 0.84 s, too late for the cure as well.

**2. Driving, the stall rule takes the starter away.** READ: driving, 0.08 s under the stall speed (250 to 450 rpm) sets state 3, and the cure needs state 2. In the traces the starter is on, the count reaches 0.08 s, and it is let go.
The `ref-02-twin-270` had by then CAUGHT: 2206 rpm, and it was switched off from there.

It costs most half warm (file at 253 K, coolant 264 to 363 K at the stop, median 316). Alive:

| | `main` | without | with the cure |
|---|---|---|---|
| single | 18 of 28 | 16 of 42 | 16 of 42 |
| twin-360 | 32 of 42 | 19 of 42 | 18 of 42 |
| twin 270 | 18 of 42 | 16 of 42 | 16 of 42 |
| V-twin 45 | 24 of 28 | 20 of 28 | 24 of 28 |
| all | 92 of 140 | 71 of 154 | **74 of 154** |

START held 1.5 s: 28 of 28 on each of the four, with and without the cure.
**Shown by a trial, in a scratch copy only (81602d2c; not a proposal):** the stall count held at nothing while the starter is on, all else the same. The same stops: **153 of 154** for 74, and the driving flicks of the four builds above 32 of 32 for 27.
What that would do to a stall in gear I did not look at.
Rest angles with the cure, in a turn of 360: the twin-360 dies from 210 to 285 (0 of 23) and lives from 300 on (14 of 14); the single dies from 285 to 315 (0 of 20). The twin 270 has no such clean band. (These two take every stop, also those after a failed start.)

**3. The door in gear, seen by my probe too.** First gear, driving, the clutch let up at once as the state reads 2: the starter comes back on 45 of 51 builds and pushes on 44, up to 0.24 s, in one or two goes.
VER-F's figure is 44 of 51, up to 0.27 s and up to 7 goes. 43 of the 51 have stalled 0.6 s later; I did not run this without the cure.

**4. Where it does its work.** Warm natural stops, the four builds of section 11 and `bike-vtwin-45`, bench and driving: 720 of 720. Cold at 253 K on the bench: 40 of 40 for 34. Cold and driving it does not help: 20 of 32 for 21 on the four.

**5. A healthy start.** 86 builds on this ECU, warm: the starter comes back on 3 first starts on the bench and 4 driving, and on 10 restarts in each; nearly always once, for 2 to 45 ms, never above 551 rpm.
Two stand out: `x007-heavy-piston`, up to 4 goes and 225 ms, and `x025-two-stroke-rotary-silent`, 495 ms. The sound of a first start on the bench is the same bytes on 83 of 86.
READ: each return is a new engagement in the starter's sound, with its solenoid and its strike. I have not listened, nor split its share from the engine's.
**Struck, 31 Dec, 04:34: my recordings do not hold that strike** (section 13); they say nothing of how a return sounds.

## 13. The starter's second form, `h2-starter-back-v2.patch` (1fc8ac2c) (31 Dec, 03:56 to 04:34 UTC)
MEASURED on `sim` 76751c98, H2's own hash, over 4426ef63. The same scripts, builds and stops as section 12; START let go at the catch.

**It does what it says. I agree with it, on what I ran.** Alive:

| | without | first form | second form |
|---|---|---|---|
| half warm, driving, the four small builds | 71 of 154 | 74 of 154 | **153 of 154** |
| the same, START held 1.5 s | 112 of 112 | 112 of 112 | 112 of 112 |
| 51 builds, warm, key flicked, driving | 398 of 402 | 397 of 402 | **402 of 402** |
| the same, bench | 378 of 392 | 393 of 395 | 393 of 395 |
| 51 builds, warm, off 4 s, driving | 402 of 402 | 402 of 402 | 402 of 402 |
| the same, bench | 365 of 390 | 388 of 392 | 388 of 392 |

**The seven that die:** the six of section 12 that H2 names and leaves (`two-stroke-kart` 1, `two-stroke-mx125` 3, `rotary-3`, `rotary-4`), and one single, half warm, at 668 degrees.
That one is not the hand-over: the starter carried it, it fired at 0.42 s and flared to 2654 rpm, then sank through its idle to a stop at some 0.8 s. The same stop dies on the trial of section 12.

**The door in gear is shut.** First gear, the clutch up at the catch, 51 builds: the starter comes back on 0 (45 on the first form). Eight builds with the clutch up at once, held half up, or let up 0.06 s late:
24 of 24 are the same as without the cure, to the digit.

**Healthy starts, 86 builds:** back on 2 first starts on the bench and 4 driving, on 10 restarts in each, mostly under 50 ms. `x025`, whose starter is off, now gets none. The sound of a first start on the bench is the same bytes on 84 of 86.
`x007-heavy-piston`, driving, is cranked for longer, 0.41 s in up to 6 goes for 0.21 to 0.23 s in up to 3, and dies all the same, as it does without the cure.

**The strike: I cannot judge it.** On two restarts the first form and this one give the same samples, though only the first strikes anew: the strike is not in what I record. The loud peak I had named after it (0.84) is there without it.
VER-G's reading is the one that counts there.

**Not run by me:** the Maps ECU's builds and the reference layouts (READ: the clause leaves both out), the tests, and other moments than the default one.

## 14. The help for the two-strokes, `h2-two-stroke-start.patch` (b2b005b6) (measured 31 Dec, 12:14 to 12:23 and 14:43 to 15:08 UTC)
MEASURED on `sim` 5ffb53e4 (H2's own hash), against v2, 76751c98. The scripts of sections 12 and 13; five two-strokes (`two-stroke-kart`, `mx125`, `road-twin`, `triple`, `utility`), 24 stops a row, the default ambient.

**I agree with it, on what I ran: no start died.** Alive, of the stops that came from a running engine:

| | v2 | with this |
|---|---|---|
| bench, warm, off 4 s | 80 of 90 | **120 of 120** |
| bench, the key flicked, 0.2 to 0.7 s | 96 of 97 | **120 of 120** |
| bench, half warm (253 K file) | 101 of 111 | **120 of 120** |
| drive, the same three | 360 of 360 | 360 of 360 |

- v2's totals are smaller because a dead engine cannot be stopped again: the kart counts only 3 warm bench stops there, all three dead.
- v2's dead: the kart 13, the mx125 7, the road twin 1 (a flick). With this, none; every start ends between 1458 and 3382 rpm.
- **In drive the traces are v2's to the digit** on all five. H2 saw the starter back for 10 to 100 ms on some driving starts that lived; my stops did not meet one.
- **In first gear, the clutch up at the catch:** the starter stays off on all five, the trace v2's to the digit.
- **The other engines do not move:** 86 builds' healthy first start and restart: the traces the same on 86 of 86, bench and drive; the bench's sound the same bytes, 172 of 172 recordings.
- READ: the one change in the law is the flag, `ecu.ownCrank` for `ownGeometry`.
- Predicted, before the runs: all of this. Nothing missed.

**Not run by me:** the tests, the diesels and the reference layouts (READ: the flag leaves both out), an engine opened live over another (H2's item 23), other two-stroke builds than the five, and how the returning starter sounds.
