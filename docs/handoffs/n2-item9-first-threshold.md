# Item 9: first.json's boost threshold, with items 5 and 14 (N2, 10 Dec; harness only, nothing under sim/ changed)

## What first.json does today (tip c50f4e81, 10 Dec 22:32 UTC)

Engine dyno, full pedal, 40 s at each speed, 1 s mean. Predicted from the November readings: under 30 kPa at 1500,
the threshold between 1650 and 1800, 340-375 N m in the middle, 85 kPa at 6000. All right.

| rpm | N m | boost kPa | gate | VW (cited) N m |
|---|---|---|---|---|
| 1250 | 192 | 9.5 | 0 | |
| 1500 | 218 | 16.9 | 0 | 350 |
| 1650 | 243 | 27.0 | 0 | 350 |
| 1750 | 252 | 31.0 | 0 | 350 |
| 1850 | 382 | 118.0 | 0 | 350 |
| 2000 | 391 | 120.1 | 0.05 | 350 |
| 2500 | 393 | 120.1 | 0.14 | 350 |
| 3000 | 348 | 120.0 | 0.16 | 350 |
| 4000 | 357 | 120.1 | 0.35 | 350 |
| 4400 | 358 | 120.1 | 0.40 | 350 |
| 5000 | 335 | 110.6 | 0.46 | 309 (162 kW) |
| 5500 | 311 | 99.3 | 0.51 | 281 (162 kW) |
| 6000 | 290 | 85.1 | 0.56 | 258 (162 kW) |
| 6200 | 284 | 81.1 | 0.60 | 250 (162 kW) |

**The engine it imitates** (the build's own note, citing VW's press presentation): EA888 gen 3, Mk7 Golf GTI, IHI
IS20 turbo with an electric wastegate, 350 N m from 1500 to 4400 rpm, 162 kW from 4500 to 6200. A real engine of this
kind holds its full torque from 1500 rpm.

**The threshold:** 1750-1850 rpm, and abrupt: 31 kPa at 1750, 118 at 1850, with the gate shut below it. At 1500 the
engine makes 62 % of VW's 350 N m. From 2000 to 2500 it is 12 % over the plateau. From 5000 to 6200 it is 9-14 % over
the 162 kW line, even with the boost held to 85 kPa at 6000 by the 60 kPa spring (correcting my 26 Nov note: against
the source the soft spring is not what costs this build, its top end is if anything high).

## The dials measured (same method; boost in kPa)

| dial | 1500 | 1650 | 1750 | 2000 | 3000 | 4400 | 6000 |
|---|---|---|---|---|---|---|---|
| today | 218 / 17 | 243 / 27 | 252 / 31 | 391 / 120 | 348 / 120 | 358 / 120 | 290 / 85 |
| turbWheel 45 mm (50 today, a guess) | 211 / 14 | 230 / 21 | 246 / 29 | 387 / 120 | 334 / 121 | 353 / 120 | 287 / 85 |
| turbWheel 40 mm | 203 / 11 | 219 / 17 | 230 / 22 | 264 / 38 | 323 / 120 | 347 / 120 | 281 / 85 |
| designShare 0.75 (0.85 today) | 227 / 21 | 271 / 43 | 378 / 120 | 382 / 120 | 307 / 120 | 347 / 120 | 282 / 85 |
| designShare 0.70 | 233 / 25 | 352 / 109 | 352 / 114 | 377 / 120 | 301 / 120 | 339 / 120 | 277 / 85 |

- **The turbine wheel is not the lever.** I predicted 45 mm would bring the threshold to about 1600; wrong. A smaller
  wheel makes it later: the nozzle is the match's (turbAR 0), and a smaller wheel only loses tip speed. The wheel's
  50 mm stays a guess, but it doesn't help to change it.
- **The match's speed share is the lever:** 0.75 brings boost by 1750, 0.70 by 1650. I predicted about 1700 and 1600:
  right for 0.75, near for 0.70. Neither reaches 1500 (233 N m at 0.70).
- **Its cost at 3000 (−12 to −13 %) is mostly the cam, not the turbine.** N1 measured this on 26 Nov
  (the overlap's pressure +1.7 → −32.6 kPa at 3000 rpm, 0.85 against 0.6, by message). By harness I limited the intake
  phaser to 20° and recovered about 60 % of the loss (0.6: 278 → 317 N m against 342; not written up until now). That
  is the exhaust pushing back through the overlap under a cam schedule baked for today's turbine. So no turbine change can
  be priced on this build without re-baking spark and cam for it (C's order: match, spark, cam, spark).

## The smallest change that gets there, and what it needs

1. **Content alone does not get there.** No dial of the build's reaches 350 N m at 1500. The nearest (designShare
   0.70) gives 1650 and needs a re-bake to keep the mid-range.
2. **The next measure is the turbine's low-flow behaviour, not a dial.** The jump between 1750 and 1850 (31 → 118
   kPa over 100 rpm, gate shut) is a spool that runs away once the turbine's drive passes the compressor's need. A
   twin-scroll IS20's pulse capture at low flow is what a real engine has here. It is to be read against a published
   small turbine's map (efficiency against blade speed ratio at low flow) before any number: item 9 proper, in the
   window.
3. **With item 5 (step A):** the match on the build's own baked rated state. On the builds measured on 25 Nov it
   enlarged the turbine area 4-29 % (turbine-match-step-a.md), which moves the low end the wrong way for first.json.
   So step A and item 9 must be measured together. Step A's bake changes the turbine, then the cam and spark re-bake
   on it, and only then is first.json's low end read.

## Item 5: does n2-match-a.patch still apply

Not on 3605efe7 as it stood (base 9c5067bc). It conflicted at sim/boost/boost.fm:511 and sim/spec/telemetry.fm:117,
the two places mismatch bit 128 landed since. The five commits re-applied on 3605efe7 with bits 32, 64 and 128 kept
in order, and the patch file is replaced (docs/handoffs/patches/n2-match-a.patch, base 3605efe7).

Tested before this rebase, on 27 Nov on the branch's 2aba905c: whole default tier 580/582. The two reds were not
step A's: host.sim.bakes (the baked tables go stale by the sim's source hash, as every sim/ change does until the
bake), and assistant.sim (the link's socket path too long under a scratch directory). **Not run on 3605efe7:** the tier
and the null on this rebase.

**What it needs from C's bake stage:** the stage's match step writes spec.boost.ratedP4, ratedT3, ratedEtaC,
ratedAir and matchKey per build. They are read from tel.boost.turbineOut[], turbineInTemp[], efficiency[] and
engineAir at the design speed, by the rule I gave C on 26 Nov:
- spark ignition: designShare × the redline;
- a diesel: spec.ecu.ratedSpeed, else the redline;
- twin and quad: the mean;
- sequential: the primary;
- compound: nothing.
The stage runs before spark and cam, damped from pass 3, at most 4 passes.

## Item 14 (N2-38's read, for item 9)

Not first.json's: first.json has a wastegate, and the back-pressure limit acts only on variable vanes. What item 14
carries into item 9 is the diesels' low end:
- The back-pressure limit (1.4 × the boost's absolute, a judgement applied at every speed) holds the 2.0 common rail
  at 88 kPa of its 140 target at 1750 rpm. Lifting it to 2.0 gives 131 kPa and 275 N m (+11 %).
- On the pickup and the tractor the vanes buy boost the fuel can't burn, at 3-5 % of torque.
- The question to source before any number: what turbine-inlet to boost pressure ratio a production variable-vane
  diesel runs at low-speed full load.
