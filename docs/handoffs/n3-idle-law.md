# N3: the second hand on `h2-idle-law.patch`

## PAUSED, 25 Dec (00:10 UTC, on the owner's word)
- **Verdicts given:** H2's idle law, 86e949b1: agree. **Since then one row against it, section 3, row 1: the V12 can die when the
  bench's dyno lets it go under its idle.** VER-F found it; I confirm it. The air conditioner's cause: `n3-air-conditioner.md`, done.
- **Half done:** the same row on the other 27 petrol archetypes, bench, −90, −60 and −30 rpm after 3 and 20 s: 78 of 162
  runs read, none dead. The scripts and rows lie only in this machine's scratch; section 7 says how to make them again.
- **Next:** the rest of those 162; H2's `h2-idle-start` (meant to mend the V12, says VER-F) on my V12 grid, my holds and the race
  cam's cold restart; then the compressor's patch on my 18 builds at four instants. None has reached me.
- **FOR THE LEAD:** (1) does 86e949b1 wait for `h2-idle-start`? Today's code dies in the same V12 grid nearly as often (8 of 39 for
  10), but at other distances. (2) On the bench the reference's ECU never sees a stall (section 5): is that meant?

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
   it opens one. **In driving mode the law dies 0 of 39,** the least 844. The single distances differ from VER-F's (dead at −50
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
