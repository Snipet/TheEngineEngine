# N3: the air conditioner's stall at idle, and the idle law's second hand so far

24 Dec, to 12:26 UTC. Asked by the lead. Measuring only: no code is proposed and no file but this page is changed.
Figures are MEASURED unless marked READ.

**The tree:** sim 108c8099 (source hash 3252d30a5361488f), content 58040c4a, SimHost at 96 kHz, bench, warm, 288 K,
without `s1-guard-bounds` or any idle patch. **The trials** are the same tree with two lines of `friction.fm` changed in
scratch copies.

**The sequence:** key on, crank 2 s, 10 s of idle, the switch on for 8 s, off for 6 s. Each trial is repeated with the
switch 0, 0.3, 0.6 and 0.9 s later ("today") or 0 and 0.3 s later (the rest). `k/n` is stalls out of runs. No engine
that stalled came back when the switch went off (the key was not turned again).

**The control:** the same sequence with the alternator's 300 W edited to 300.5 in place of the switch, one run each: 44
of 46 idle on. Rotary-3 and rotary-4 stop with no load at all (section 5). So the edit itself is not the cause.

## 1. The answer
**The lead's reading is right on all three counts, and the third is the smallest.**
1. **The load grows as the engine slows** (READ, `friction.fm`: 2500 W over the speed, held only under 50 rad/s). Real
   compressors take a nearly constant torque (section 4).
2. **It has no size.** 18 to 20 N·m on a 0.4 to 1.3 litre motorcycle at 1200 to 1300 rpm; 34 on a 5.8 litre at 700.
3. **Nothing in the ECU knows of it** (READ).

**18 builds stalled at least once today**, 13 of the 46 every time: eleven bikes of VER-F's, `bike-v4-screamer` and
`v16-45`; then w16 and w12 3 of 4, rotary-4 2 of 4, `v10-90` and `ref-16-rotary-2` 1 of 4. Of the 45 that could be read.

**Against VER-F's 15:** all agree but one I cannot read (rotary-3, already stopped). I add three, `w12`, `v10-90` and
`ref-16-rotary-2`: they stall at some phases of the idle and not at others, so one run can miss them. **`bike-v4-screamer`, live
in VER-F's one run, stalls:** 4 of 4 here, 6 of 6 with VER-F's 1 s of crank (six more switch times), and 14 of 16 in
VER-F's own second reading (READ, its message). The tree is the same in both (sim 108c8099); the crank's length is not it.

| of VER-F's 15 (14 readable) | still stall |
|---|---|
| (a) the load is over the idle valve's whole reserve | 1: `bike-single` (18.3 against 14); at it: `bike-i4-600` (18.3 against 18) |
| the load is over the open throttle's reserve | 0 (`bike-single` 18.3 against 20) |
| (b) a constant 11.9 N·m | 2: `bike-twin-180`, `bike-twin-270`, 2 of 2 each |
| the load each has today, but constant as it slows | 9 (`bike-twin-360` and `w16` 1 of 2) |
| (c) today's load, the valve stepped with the switch | 5: `bike-single`, `v16-45`, `w16`; `bike-twin-360` and `bike-vtwin-90` 1 of 2 |
| the same, the valve stepped 0.2 s before the load | 4: `bike-single`, `v16-45`, `w16`; rotary-4 1 of 2 |
| a constant 18 N·m, the valve stepped with it | 0 (`ref-16-rotary-2`, not of the 15, 1 of 2) |
| **a constant 18 N·m, the valve stepped 0.2 s before it** | **0, of all 18; the worst dip on a piston engine 13 %** |

**So neither cure does it alone.** Size by itself (a) explains one or two. Most fall because the load climbs while the
manifold is still filling, on engines with little inertia. The V16 and W16 have ten times the reserve they need and still stall.

The step used is the valve opening that the load needs, from each engine's own curve of torque against valve: 0.035 to
0.07 on the 5.8 litre builds, 0.24 to 0.98 on the bikes. The rotaries have no usable curve and were given 0.05.

## 2. The table
Load: 2500 W at the idle speed. Reserve: brake torque on the dyno at the idle speed, over the running idle: the idle valve
wide open with the pedal up (the best of 0.6, 0.8 and 1), and the pedal down with the valve as it falls. One reading each.
"Same load, constant" is the load column held at every speed. – not run or not readable.

| build | cc | inertia, kg m² | idle, rpm | load, N·m | valve's reserve | pedal's reserve | today | same load, constant | 18 N·m | 11.9 N·m | today + step | + step 0.2 s early | 18 + step | 18 + step early |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| bike-boxer-twin | 1254 | 0.061 | 1204 | 19.8 | 41 | 64 | **4/4** | **2/2** | **1/2** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-i4-600 | 599 | 0.037 | 1304 | 18.3 | 18 | 27 | **4/4** | **2/2** | **2/2** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-i4-crossplane | 998 | 0.050 | 1305 | 18.3 | 33 | 47 | **4/4** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-i4-screamer | 998 | 0.050 | 1299 | 18.4 | 33 | 50 | **4/4** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-single | 373 | 0.041 | 1305 | 18.3 | 14 | 20 | **4/4** | **2/2** | **2/2** | 0/2 | **2/2** | **2/2** | 0/2 | 0/2 |
| bike-triple | 765 | 0.051 | 1302 | 18.3 | 23 | 35 | **4/4** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-twin-180 | 742 | 0.045 | 1238 | 19.3 | 28 | 41 | **4/4** | **2/2** | **2/2** | **2/2** | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-twin-270 | 690 | 0.043 | 1205 | 19.8 | 24 | 35 | **4/4** | **2/2** | **2/2** | **2/2** | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-twin-360 | 644 | 0.041 | 1204 | 19.8 | 22 | 32 | **4/4** | **1/2** | 0/2 | 0/2 | **1/2** | 0/2 | 0/2 | 0/2 |
| bike-v4-bigbang | 1103 | 0.053 | 1323 | 18.0 | 36 | 54 | **4/4** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-v4-screamer | 998 | 0.050 | 1300 | 18.4 | 33 | 53 | **4/4** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| bike-vtwin-45 | 1863 | 0.133 | 950 | 25.1 | 59 | 94 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| bike-vtwin-90 | 1100 | 0.056 | 1223 | 19.5 | 35 | 55 | **4/4** | **2/2** | **2/2** | 0/2 | **1/2** | 0/2 | 0/2 | 0/2 |
| inline-8 | 5760 | 0.240 | 700 | 34.1 | 358 | 407 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-00-single | 5000 | 0.196 | 1217 | 19.6 | 201 | 288 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-01-twin-360 | 5760 | 0.152 | 1200 | 19.9 | 216 | 258 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-02-twin-270 | 5760 | 0.152 | 1202 | 19.9 | 259 | 328 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-03-vtwin-45 | 5760 | 0.261 | 951 | 25.1 | 231 | 278 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-04-inline-3 | 5760 | 0.229 | 900 | 26.5 | 279 | 335 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-05-inline-4 | 5760 | 0.226 | 850 | 28.1 | 372 | 434 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-06-flat-4 | 5760 | 0.215 | 801 | 29.8 | 365 | 424 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-07-xplane-i4 | 5760 | 0.143 | 1300 | 18.4 | 337 | 423 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-08-inline-5 | 5760 | 0.231 | 801 | 29.8 | 383 | 463 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-09-v6-60 | 5760 | 0.216 | 749 | 31.9 | 364 | 433 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-10-inline-6 | 5760 | 0.237 | 700 | 34.1 | 366 | 425 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-11-flat-6 | 5760 | 0.186 | 850 | 28.1 | 362 | 441 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-12-v8-cross | 5760 | 0.240 | 700 | 34.1 | 361 | 414 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-13-v8-flat | 5760 | 0.212 | 1000 | 23.9 | 349 | 443 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-14-v10-72 | 5760 | 0.207 | 951 | 25.1 | 351 | 444 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-15-v12-60 | 5760 | 0.215 | 900 | 26.5 | 347 | 434 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| ref-16-rotary-2 | 5760 | 0.292 | hunts | 21.7 | §5 | §5 | **1/4** | **2/2** | 0/2 | **1/2** | 0/2 | 0/2 | **1/2** | 0/2 |
| rotary-3 | 5760 | 0.551 | hunts | 21.7 | §5 | §5 | – | – | – | – | – | – | – | – |
| rotary-4 | 5760 | 0.551 | hunts | 21.7 | §5 | §5 | **2/4** | 0/2 | 0/2 | 0/2 | 0/2 | **1/2** | 0/2 | 0/2 |
| triple-tplane | 5760 | 0.432 | 700 | 34.1 | 289 | 326 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| twin-180 | 5760 | 0.551 | 699 | 34.1 | 319 | 362 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| v10-90 | 5760 | 0.210 | 699 | 34.2 | 362 | 422 | **1/4** | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 | 0/2 |
| v16-45 | 5760 | 0.158 | 702 | 34.0 | 338 | 386 | **4/4** | **2/2** | 0/2 | 0/2 | **2/2** | **2/2** | 0/2 | 0/2 |
| v4-65 | 5760 | 0.364 | 700 | 34.1 | 334 | 378 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| v4-90 | 5760 | 0.364 | 700 | 34.1 | 310 | 353 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| v6-90-common | 5760 | 0.285 | 700 | 34.1 | 344 | 398 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| v6-90-split | 5760 | 0.285 | 700 | 34.1 | 367 | 429 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| vr6 | 5760 | 0.285 | 700 | 34.1 | 367 | 429 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| vtwin-60 | 5760 | 0.551 | 701 | 34.1 | 247 | 282 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| vtwin-90 | 5760 | 0.551 | 701 | 34.1 | 252 | 307 | 0/4 | 0/2 | 0/2 | 0/1 | 0/2 | – | – | – |
| w12 | 5760 | 0.188 | 702 | 34.0 | 349 | 402 | **3/4** | 0/2 | 0/2 | 0/2 | **2/2** | 0/2 | 0/2 | 0/2 |
| w16 | 5760 | 0.158 | 703 | 34.0 | 338 | 385 | **3/4** | **1/2** | 0/2 | 0/2 | **2/2** | **2/2** | 0/2 | 0/2 |

Most of the last three columns are blank because only builds that stalled today were taken on; 11.9 N·m on the others is one run.

## 3. A proposal
**The load's law:** a torque that does not change with speed, not a power: 2500 W is right near 1500 to 2000 rpm of the
crank and too much under it. **The feed-forward:** the idle valve stepped by the load's own torque, some 0.2 s before
the clutch closes, and stepped back as it opens; the integral keeps only the error. With both, every readable build here
holds its idle at 18 N·m. **The size is the owner's choice:** scale the torque by displacement; or keep one compressor
and let the panel refuse it on an engine whose valve cannot carry it. A motorcycle has none in life. At a constant 18 N·m the
`bike-single` is still over its valve's 14 and lives only on the spark's trim. (The 0.2 s was my one
trial figure, not a fitted one; I did not try other leads, or a size scaled by displacement.)

## 4. What a real compressor takes
| | swept volume | power, W, at the compressor's 1000 / 2000 / 3000 rpm | torque, N·m |
|---|---|---|---|
| Sanden SD7H15 (fact sheet) | 155 cc | 1500 / 3100 / 4650 | 14 to 15 |
| Sanden PXE16 (Sanden guide, p. 14) | 167 cc | 1550 / 3300 / 4900 | 15 to 16 |
| Sanden TRSA12 (Sanden guide, p. 13) | 120 cc (the family's largest) | 1400 / 2800 / 4250 | 13 to 14 |
| Sanden PXE14 (Sanden guide, p. 14) | 137 cc | 1200 / – / –; 6200 at 5000 | 11.5 to 12 |

READ by eye from the makers' charts (1.67 MPa over 196 kPa, gauge): good to some 5 %. **The torque holds within about 10 %
from 1000 rpm up.** At the crank it is multiplied by the pulley ratio.
- **At the crank, measured by others:** 16 N·m added at idle, 525 rpm in drive (READ, Bemporad et al., *IEEE Trans.
  Control Systems Technology* 20(1), 2012, their test vehicle).
- **The pulley ratio is poorly sourced:** two owners' posts give 1.27 and 1.9. No maker's figure found.
- **Cycling: not sourced.** Patents describe it; none I could read gives an on and an off time.
- **Feed-forward is ordinary practice:** US 4,724,810 (READ) calls it a "common expedient" to anticipate the
  compressor's load and delay it until the engine's power has changed.

A constant 18 N·m at the crank is my working figure from these, near Bemporad's 16. It is 1320 W at 700 rpm and 3770 W at 2000.

## 5. Seen on the way: the rotaries among the own geometries
**Owner: N1** (named by the lead, who reads it as N1's finding that the rotary's shared-port solve makes gas; I have not
traced it). Both are on the unmodified tree.
1. **They do not idle steadily.** `ref-16-rotary-2` swings between about 600 and 1700 rpm; rotary-3 and rotary-4 can stop
   by themselves within 11 to 20 s.
2. **Lifting the pedal raises the torque.** On the dyno at 1100 rpm, 4 to 5 s of full pedal and then the pedal up:

| | pedal up, before | full pedal | pedal up again, 12 s | manifold then |
|---|---|---|---|---|
| `ref-16-rotary-2` | −118 N·m | 460 | **+1000 to 1070, steady** | 185 to 189 kPa |
| rotary-4 | −215 | 920 | **+1200 to 4800, swinging** | 190 to 340 kPa |
| `ref-12-v8-cross` (control) | −84 | 242 | −84 | 15 kPa |

   Two runs each on the rotaries, both the same. There is no blower on them, so a manifold over the ambient 101 kPa with
   the throttle shut is wrong; I have not traced why. Off the dyno it does not show: after 1 s at 0.6 pedal the two-rotor falls from 8600 rpm
   back to its hunting idle (one run).

## 6. The idle law's second hand, so far
**On H2's first file (9d4a4305), since withdrawn;** the new one's
reading is `n3-idle-law.md`. "Today" is the tip with
`s1-guard-bounds`.

| | today | the withdrawn file |
|---|---|---|
| restarts, off 1, 5, 60 s and a key-on stall | 25 of the 31 archetypes latch 520 to 700 rpm high at each | 24 builds read: none, within some 2 rpm by 120 s |
| displacement up by half, a race cam, 253 K, another idle asked (6 builds) | many latch | all come back |
| **held 30 rpm under the idle for 60 s, then let go** | 9 of 9 petrol builds latch | **economy four, turbo four and V10 stay at 1416 to 1596** |
| held over the idle, then let go | dips (V6 pickup to 352) and returns | dips (economy four to 496) and returns |
| down a hill, up a hill, in D on the brake | | back within 5 s |

**The dip after a blip** (0.6 pedal, 0.5 s), rpm, today then the withdrawn file: big-block 240, 75; economy four 147, 53;
flat-plane 4.5 234, 74; inline five 243, 46; kei 164, 74; rotary 179, 56; straight-six 3.2 129, 30; supercharged V8 115,
62; turbo four 144, 46; roadster 155, 49; V10 147, 32; V12 217, 82; VR6 153, 37.

**A foot resting on the pedal stops two engines, today** (all 31 archetypes, held 6 s, then lifted; one run each). At 0.05
the pedal gives all the air the idle needs, so the law empties the valve; the lift then finds it shut.
- **Stops, driving:** the big-block 7.4 at 0.05 and the supercharged V8 6.2 at 0.08. On the bench both fall nearly to a stand and catch.
- **Deep dips at 0.05:** V12 606 to 620 rpm under its idle, V10 416 to 432, most other large engines 310 to 430.
- At 0.02 and 0.03 the dip is 37 to 142.

## 7. The V8 (`content/builds/v8.json`) after a key start: the lead's question
**It is not one of the latched, and it does not come down by itself at the air its file states, −40 °C (233 K).** It is not one
of the 31 either: it runs on the reference's ECU (`ecu.fm`), where the restart latch is the Maps ECU's.

Key on 1 s, crank 1 s, nothing touched after; rpm, means of 1 s, one run each. The idle's target is 1050 throughout.

| | 2 s | 3 s | 5 s | 10 s | 20 s | 60 s | later |
|---|---|---|---|---|---|---|---|
| **as shipped, 233 K, warm engine, bench** | 924 | 1530 | 1547 | 1597 | 1531 | 1590 | 1510 to 1600 to 120 s |
| the same in 263 K air | 905 | 1308 | 1281 | 1288 | 1288 | 1287 | |
| **the same in 293 K air** | 968 | 1242 | 1204 | 1214 | 1213 | **1212** | |
| `combo/v8.json` (states 293 K) | 968 | 1242 | 1204 | 1214 | 1213 | 1213 | 1213 at 120 s |
| `combo/v8.json` in 233 K air | 924 | 1530 | 1547 | 1597 | 1531 | 1590 | |
| as shipped, driving mode | 965 | 1477 | 1392 | 1394 | 1393 | 1393 | |
| 293 K, driving mode | 1149 | 1251 | 1235 | 1258 | 1261 | 1258 | |
| as shipped, **cold** engine, driving mode | 539 | 1712 | 1715 | 1611 | 1559 | 1352 | 1225 at 120 s, 1266 at 150 s |

- **Why it is over its target at all:** the idle valve is shut (0.000) and only the spark holds it. The race cam's engine makes
  more than its friction on the closed plate's leak, and denser air gives it more.
- **Why 1510 to 1600 and unsteady, on the bench at 233 K:** at the target + 450 rpm (1500) the bench's spark trim steps
  back to full (READ, `ecu.fm`, beside `trim =`), so it rides on that step. Driving mode has no step, and it is steady at 1393.
- **It is no latch:** dragged to 1190 rpm it is back at 1546 in 2 s; and the combo V8 put to 1600 is back at 1211 in 3 s.
- **The −40 °C is deliberate** (READ): the reference's presets are "converted faithfully" (`docs/formats.md`), and −40 was the end
  of its AMBIENT dial (`sim/spec/env.fm`). The lead: they stay as converted, nothing to mend.
- **1221 is the reference's 293 K warm figure;** 1213 here is within 8 rpm of it.

**D's climb is a cold engine hunting, read at four moments; the idle does not climb.** D's run was `combo/v8.json` in the
tour: 293 K air, driving mode, keyed at 0.25 s with no warming (READ, D by the lead, and `Combo.cpp`). The same here, one run:

| rpm | 2.0 s | 3.0 s | 4.0 s | 4.95 s |
|---|---|---|---|---|
| D | 1130 | 1366 | 1427 | 1502 |
| **mine, cold, the single reading at that moment** | **1092** | **1335** | **1404** | **1502** |
| mine, cold, the range within the half second from there (the last: before 5 s) | 1011 to 1640 | 1155 to 1548 | 1155 to 1542 | 1150 to 1522 |
| mine, warm, at that moment | 1160 | 1133 | 1228 | 1262 |

The cold means over 2 to 3, 3 to 4 and 4 to 5 s are 1351, 1347 and 1332: falling. Left alone, it comes to its warm speed:

| cold, 293 K, driving | 5 s | 20 s | 60 s | 120 s | 150 s | 300 s | 600 s |
|---|---|---|---|---|---|---|---|
| mean of the last 5 s (at 5 s: of 3 s), rpm | 1344 | 1239 | 1177 | 1144 | 1171 | 1233 | **1251** |
| range | 1247 to 1466 | 1070 to 1400 | 1023 to 1326 | 1001 to 1276 | 1051 to 1281 | 1223 to 1247 | 1245 to 1258 |
| coolant, K | 295 | 302 | 318 | 339 | 348 | 364 | 364 |
| oil, K | 293 | 294 | 298 | 307 | 313 | 340 | 364 |

(The ranges are of 0.2 s means, so they understate the swing.) Started warm in this mode it is 1259; on the bench 1213.
**The tour's idle window, 3 to 5 s, therefore reads a cold hunting engine:** its mean is sound, single readings are not.

**Any other build still climbing at 5 s:** of the 31 archetypes, none away from its target. After the start's sag seventeen are
still 3 rpm or more under it, the furthest `diesel-20-common-rail` (763 on 800), the tractor (679 on 700), the straight-six 3.2
(832 on 850) and the 6.7 diesel (733 on 750); by 8 s all are within some 1 %. Of the other top-level builds read, `large-diesel` climbs to 1259 at 5 s, then falls to 1056 by 15 s on 1034.
Not under their targets but settled above: `v10` 1236 on 964 and `combo/turbo-v8-dual` 1198 on 1050, valves shut, the V8's reason.
`diesel-marine-v12` holds 745 to 763 on 669. The bikes and the other diesels start high and come down in 5 to 15 s.

## 8. H2's cure read: `h2-air-conditioner.patch` (c2aa53e6, filed 30 Dec, 14:07 UTC)
30 Dec, 14:15 UTC to 31 Dec, 01:06 UTC. **Agree on the piston engines, once it is refiled: it does not apply over the window** (`sim/engine.fm`, the hunk at 1673: a context line,
`fabsf(car.v)`, is `fabsf((float)car.v)` there since `d-car-speed`). It does what section 3 asked: 18 N·m at every speed, the valve opened by the air that torque needs, the clutch closed 0.2 s after.

**Two trees.** "The law's": H2's idle law on the tip, where the patch applies plainly. "The window's": the filed 24 (`sim` c28f1300) with that one context line changed by hand.

| Row | Runs | Stops | |
|---|---|---|---|
| Switched on at a warm idle, 43 own piston geometries, four instants (the law's tree; bench) | 172 | **0** (today 59) | the least 0.84 of the idle, `bike-triple` |
| The same on the window's tree, two instants on the bench, one driving | 129 | **0** | the least 0.85; driving 0.86 |
| The 31 archetypes (the law's), the 31 (the window's), driving | 62 | **0** | the least 0.83, the kei |
| 16 of section 1's builds, three other engines each, two instants (the law's) | 96 | **0** | |
| **Cold, 253 K, on from the key, off, on again,** 77 builds (the law's) | 77 | **0** | pistons no lower than 0.85, `bike-single` |
| **In a gear, rolling at idle,** five cars; D on the brake, the pickup (the law's) | 6 | **0** | the roadster runs 102 rpm faster in first with it on |
| On and off eight times in 4 s (the law's) | | none newly dead | |
| Started with it on, stopped and started, ten archetypes (the window's) | | **0; the kei 660 too,** which dies of it on today's code | |

- **As it goes off** the idle flares by 338 rpm at most (`bike-i4-600`), and is back within the 8 s read.
- **Two engines too small for it stay low while it runs, as section 3 said:** `bike-i4-600` 72 to 85 rpm under its idle, `bike-single` 48 to 70. They live on the spark. Its size is the owner's question still.
- **The own rotaries are no measure of it:** rotary-4 dies without it; rotary-3 dies in some runs and not in others; `ref-16-rotary-2` lives.
- **Four builds did not start again in the on-and-off row** (`ref-00` to `ref-03`): the light engines' restart on the bench (`n3-idle-law.md`, section 11), with and without this patch. With it on, two of them failed
  more often (6 of 18 for 1, and 6 for 3); I take that for another resting angle and have not shown it.
- **Not read:** a diesel beyond its place among the 31, 253 K and a gear on the window's tree, a listening.

## 9. H2's sized form read: `h2-air-conditioner-v2.patch` (df753b30)
31 Dec, 19:33 to 20:05 UTC. **Agree.** Laid by my own hands over `h2-redline-at-rest-v2`: `sim` 3b0e299f, `tests` 58baf453, `ui` f9836603, as H2 states.
Warm, 288 K, 96 kHz; 10 s of idle, on for 8 s, off for 6 s; one run each. Its tests, tier and panel were read, not run.

| Row | Runs | Stops | |
|---|---|---|---|
| The 43 own piston geometries, four instants, bench | 172 | **0** | the least 0.87 of the idle (`bike-i4-600`, `bike-triple`); 0.84 under the one size |
| The 31 archetypes, two instants, driving, neutral | 62 | **0** | the least 0.94, the kei; the mean within 1 rpm of the idle |
| The own rotaries, four instants, without `h2-rotary-idle` | 12 | no new one | rotary-4 had stopped before the switch in all four; rotary-3 fell to 0.20 of its idle and lived |

- **The law is what the page says:** 13.3 N m times litres to the 0.184 on all 77 builds; another displacement written while it runs moves it at once (18.4 to 15.1 for 5.76 to 2 litres).
- **None on a two-stroke and none on a motorcycle:** no torque, no valve, also when `car.kind` is written while it runs, and it comes back with it. After a key off and on, asked for throughout, the clutch was open at 1 s and closed at 6 s.
- **The smallest two sit a little low:** `bike-i4-600` 33 to 38 rpm under its idle (72 to 85 before), `bike-single` up to 29 (48 to 70 before).

**The limit found: thin air, on the two smallest engines.** `spec.env.pressure` lowered, two instants each:

| | 101 kPa | 95 | 90 | 85 (some 1450 m) | 75 (some 2450 m) |
|---|---|---|---|---|---|
| `bike-single`, 373 cc, 11.1 N m | lives | 2 of 2 live | 2 of 2 live | **1 of 2 stops,** the other falls to 0.71 | **2 of 2 stop** |
| `bike-i4-600`, 12.1 N m | lives | 2 of 2 | 2 of 2 | 2 of 2 live, 88 rpm low | **2 of 2 stop** |
| the eleven other bike engines | live | – | – | 22 of 22 live | 22 of 22 live, the least 0.79 |
| the kei 660, the 1.0 triple, the 1.5 and 1.6 fours (driving) | live | – | – | 8 of 8 live | 8 of 8 live, the least 0.94 |

Without it both idle at 75 kPa (one run each). The valve's reserve falls with the air and the compressor's torque does not. Both are motorcycle engines in files without a vehicle; put in a motorcycle they have none. No small car's engine read here is near it. **I would not hold the file for it.**

**On the sources (READ, a search's extracts, not whole):** something was found under 125 cc. Sanden's scroll family TRSA has 53.9, 85.7 and 120 cc (its own table), and its replacement guide has a TRS090 on 1.5 to 2.0 litre
Hondas of 1994 to 2001; that the TRS090 is the 85.7 cc one is my inference from its number. The law gives a 1.5 litre 128 cc. So its small end may be heavy by about a third: the safe side for a stall test. No kei car's compressor was found.
The law's own spread: with the compact car at 1.0 or 1.6 litres for 1.3, the 373 cc single gets 12.0 or 10.3 N m for 11.1. The pulleys' 1.2 is under both owners' figures (1.27 and 1.9).

**One comment misquotes section 1** (`sim/ecu/ecu.fm`, at `AIR_CON_LEAD`): "stepped together four engines still stopped, 0.2 s before none of 18". At a constant 18 N m it was **one** stepped together (`ref-16-rotary-2`, 1 of 2), and none 0.2 s before.
The four are of the old load, with the valve 0.2 s early. The 0.2 s itself stands.

**Not read here:** a cold engine, a gear, a diesel beyond the archetypes', a listening (section 8 has the first two for the one size).

## 10. The third form, the difference alone: `h2-air-conditioner-v3.patch` (486bb492)
1 Jan 2027, 05:28 to 05:43 UTC. **Agree.**
Laid by my own hands from ce7e9cf2: the window's 25 files (`sim` faccf7a1, P's), `h2-opened-parts-v2` (15af241d), `heat-switch-keeps-v2` (283084f0), then this: `sim` 67510b5a, `tests` 9d2a7033, `ui` 34850da7, as H2 states.

**What differs from v2, READ line by line:** the added lines are v2's but for `Ecu::handOver()`, three lines, and one day case. The law, the 0.2 s and who has none are untouched. **The new line is right:** the valve and the compressor's share of it are written in one step of the ECU, by both models, and it takes off the share that step put on.

**MEASURED:** twelve builds, `ecu.model` flipped both ways at a warm idle on the bench, against a copy with the new line alone undone; one run a cell, 6 s after the flip. The most over the speed before, rpm:

| the flip comes | this form | the line undone | the same flip, no air conditioner |
|---|---|---|---|
| 6 s after it came on (24 flips) | **-24 to +103** | -24 to +184 | -29 to +116 |
| 6.4 s after (24) | -28 to +101 | -28 to +175 | |
| 0.1 s after, its clutch still open (24) | -34 to +112 | -34 to +185 | |
| in the call that turns it off (24) | the same as undone, to the digit | | |

- **No engine stopped in 144 runs of this form, nor in the 96 of the copy.** With it a flip under the air conditioner does what a flip does without: within 21 rpm on eleven builds, some 40 more on `bike-single`, which swings so under the load.
- **The +100 on the turbo four and the 1.0 triple is no flare:** the two ECUs hold another idle on them, and the flip goes to it, air conditioner or none.
- **Lowest:** `bike-i4-600` flipped 0.1 s after it came on falls 211 rpm, to 0.84 of its idle, and lives.
- **The new case can see the fault:** its bound is 50 rpm up; with the line undone its two builds rise 75 to 88 here.

**Not run:** the tier, the nights, the new case itself (H2's figures); a flip while driving; thin air; a cold engine.
