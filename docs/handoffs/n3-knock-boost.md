# N3: what real engine controls do when the knock retard is deep on a boosted petrol engine

For H2's card (`h2.md` section 28) and N4. Written 06:48 UTC, 1 Jan 2027. A search only: nothing of ours was run, and nothing was sent out but the search words.
READ = I opened the page; EXTRACT = a search's quotation, the page not opened or refused; WORKED OUT = my arithmetic; JUDGEMENT = mine.

## In short
- **Yes, they all take the boost down, and our loop is a known fault.** GM's patent describes it almost word for word (section 1).
- **From what:** the MEAN retard over the cylinders, slowly filtered. Not one cylinder's.
- **Where it starts:** some 3 degrees at high speed, 6 at 2000 to 3000 rpm, **about 7.5 at 1000 to 1700** (one decoded Audi map); 4 to 5 in others.
- **How much:** to 0.77 to 0.86 of the allowed AIR at 11 degrees; by Volvo's figure 3 kPa of boost a degree.
- **How fast:** down in 3 to 5 seconds, back in 5 to 7 (Bosch's starting values). Boost is always given back slower than it is taken.
- **On what:** the limit on the cylinder's air (load). The gate and the throttle then follow from it. Nobody here acts on the gate's duty alone.
- **For the four at 1786 rpm that alone may come too late.** What holds a real one there first is a low ceiling on the air at low speed (section 4).
- **The Golf's own computer (Simos 18): not found.** Everything in numbers below is its forerunners or another maker's.

## 1. The loop itself
- **GM, US 7,346,447 (2007; READ, by text recognition):** "spark retard results in higher exhaust temperatures, which in turn result in increased boost of the turbocharger [...]. Consequently, engine knock actually increases as a result of spark retard. Accordingly, the spark retard is continuously increased until the spark retard authority is fully consumed."
  Its cure: a knock measure per cylinder from 0 to 1; each cylinder's spark by its own; **the limit on the cylinder's air by the WORST cylinder's and the speed; the gate then holds the boost to that air.** No numbers.
- **Bosch, M-Motronic technical instruction (READ):** the timing first; "further action [...] in the form of a reduction in boost pressure is initiated only once the ignition-retard limit, which varies according to the temperature of the exhaust gas, has been reached. This makes it possible to maintain exhaust-gas temperatures within acceptable limits".
  And: Bosch "only uses boost-pressure control in conjunction with knock control".

## 2. Bosch ME7, as Audi used it: the best-documented one (1.8 and 2.7 turbo, about 1998 to 2006)
**The function (LDRLMX 3.100; READ, an owner's English translation of Bosch's function sheets):** the allowed maximum air for the speed, times a factor "as a function of the mean ignition angle retardation in knock control". The factor has two parts:

| | takes in | time down | time back |
|---|---|---|---|
| **slow**, kept when the engine is switched off | the fuel's octane; learns only above about 0.6 of the allowed air | **3 to 5 s** | **5 to 7 s** |
| **fast**, what the slow part does not cover | everything else | **1 to 2 s** | **2 to 4 s** |

- These are Bosch's starting values for a calibrator, "extremely project-specific". They are time constants.
- Its warning, which would hold for ours: the slow part must learn at a load it can still reach once it has cut, **"otherwise [...] a very large decrease will be locked in"**.
- **A second ceiling for lasting knock:** "about 15 % less" than the normal one, by the same notes. In the two Audi files printed it is NOT lower, and higher from about 2100 to 5000 rpm (READ). So the advice was not always followed.

**The slow part's map, decoded (READ: an owner's study of the Audi TT 1.8 T; which of its two files it is, and that it is untouched, the study does not say).** Factor on the allowed air, by mean retard in degrees:

| rpm | 3 | 4.5 | 6 | 7.5 | 11.25 |
|---|---|---|---|---|---|
| **1000 and 1720** | 1 | 1 | 1 | **1.00** | **0.86** |
| 2000 | 1 | 1 | 0.97 | 0.94 | 0.83 |
| 3000 | 1 | 1 | 0.96 | 0.90 | 0.80 |
| 5000 | 1 | 0.98 | 0.94 | 0.87 | 0.77 |
| 6000 | 0.98 | 0.93 | 0.89 | 0.83 | 0.77 |
| 6500 | 0.96 | 0.90 | 0.86 | 0.80 | 0.76 |

- 1.5 degrees: 1 everywhere. The map ends at 11.25.
- On the same computer the mean is of the latest six corrections, and one knock takes 3 degrees (READ: a tuner's post; the TT study).

## 3. Others

| maker, source | starts at | how much | down | back | acts on |
|---|---|---|---|---|---|
| Bosch, US 5,231,830 (READ; its worked example) | a limit in degrees by speed and boost, set for exhaust heat | steps of 0.1 bar while over it | a wait between steps, no time given | spark 3 degrees in 10 s; **boost 0.1 bar every 20 s** | the boost's target; the cut is REMEMBERED for each running point and taken at once next time |
| Volvo, US 4,463,565 (READ; on a test engine) | with the spark, at 5 knocks in 20 cycles | **0.03 bar a degree**: 0.075 bar and 3 degrees a step | "rapid" | 0.075 bar and 3 degrees every 5 s | the boost |
| Nissan, US 4,509,331 (READ) | the retard's limit (6 degrees in its example), or the exhaust's heat | not given | | | the boost |
| Toyota, US 4,715,184 (READ) | 5 degrees, judged only ABOVE a load for each speed | the supercharger let go | | | the boost; below that load the retard "does not reflect the octane" |
| GM 2.0 turbo LNF, as owners log it (EXTRACT, one owner) | spark alone to about 2; "at about 4 [...] boost and desired boost all drop significantly" | a table of air by degrees | | | the air's limit, then the boost's target, then the gate |
| Ford EcoBoost (READ, a tuner's guide, Focus RS) | a learned octane figure, +1 to -1 | "-1 indicates minimum timing advance and minimum load limits" | learned | | the load's limits |

- Volvo's reason for doing both at once, same engine at 2700 rpm on 91 octane fuel for 97: torque 250 to 214 N m by boost alone; 233 by both, **with the exhaust no hotter.**
- When the mean is large the Golf's Simos 18 "can additionally enrich the mixture" (EXTRACT, a tuner's page). That cools the exhaust, and cuts the same loop another way.

**The Golf itself.** An owner's logs of a Mk8 GTI on 87 and 93 octane (READ): "nearly zero knock", even hot, on 87. "The ECU aggressively pulls timing when [intake temperatures] are high, even without knock, and runs more boost to compensate." A Golf 1.8 TSI of 2017: 1.9 degrees at most on 93, 4.1 on 87 (READ, one owner).
So a stock one stays shallow, for its spark and load are set to keep off knock. **7.6 degrees, held, is not a state a healthy Golf sits in.** It should be the exception.

## 4. What this says for the card (JUDGEMENT but where marked)
**H2's question, whether a lower target does anything at 1786 while the gate is still shut.** By Bosch's way the cut is a factor on the allowed AIR, and the allowed air at that speed is itself low. In the two Audi files the ceiling at 1720 rpm is 128 and 130 %, against peaks of 160 and 185 % (READ).
- **So at low speed the plain ceiling bites first and the knock factor second.** Ours asks for 120 kPa at 1786 as everywhere; that is what it is climbing to.
- With a flat 120 as the thing multiplied, Audi's factor at 7.6 degrees is 1.00 at this speed, and at 11 to 15 degrees 0.86 (WORKED OUT). **It would not have stopped our four,** whose table already holds it at 7.6.
- VW gives this engine its 350 N m from 1500 rpm, so the ceiling cannot be lowered far there. It should be the air that makes 350, and no more.

**What I would try, in this order**
1. The ceiling at low speed first (N4's: the target by speed), at VW's 350 N m.
2. Then the knock's factor on the LOAD's limit, from the mean retard: 1 up to 6 degrees, falling to 0.80 at 11, held beyond. Above 4000 rpm from 4 degrees.
3. Times: 4 s down, 6 s back; the way back only once the mean is under the start, or it will hunt.
4. Nothing under about 0.6 of the allowed air (Toyota's and Bosch's reason): light-load retard says nothing of the octane.
5. What the cut takes must be able to fall below the boost that is there. Bosch's does by nature: it is a limit on air, and the throttle closes to it where an open gate is not enough. How ME7 shares it between the two I have not read.

**What to check it against:** the loop must END. At 1786 held, the mean retard and the boost settle, and the exhaust's heat with them, within some 10 to 15 s and not two minutes.

## 5. Not found
- Simos 18's or any EA888 Gen 3 map, and any maker's published number for a modern direct-injection engine.
- The fast part's map (only its name, KFFSLDE), and the limit on the whole retard (KRMXN) in degrees.
- A log of a real car held at low speed and full pedal for minutes. Nobody seems to do it.

Sources: [GM patent](https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/7346447), [Bosch M-Motronic](https://e28goodies.com/wp-content/uploads/2016/11/Bosch-M-Motronic-Technical-Instruction.pdf), [ME7 functions, translated](https://nyet.org/cars/info/Translated%20Funktionsrahmen%20Modules%20(10-01-2012).pdf), [the TT study](http://contiman.free.fr/reprog/reprogrammation%20moteur%201.8t.pdf), [the mean of six](http://nefariousmotorsports.com/forum/index.php?topic=2303.0), [Bosch patent](https://patents.google.com/patent/US5231830A/en), [Volvo](https://patents.google.com/patent/US4463565A/en), [Nissan](https://patents.google.com/patent/US4509331A/en), [Toyota](https://patents.google.com/patent/US4715184A/en), [Focus RS](https://cobbtuning.atlassian.net/wiki/spaces/PRS/pages/608632980/Focus+RS+Tuning+Guide), [Simos 18](https://carcalibration.pl/en/knowledge-base/simos18-ignition/), [GTI on two fuels](https://www.vwvortex.com/threads/gti-fuel-octane-research-datalogging-results.9558020/), [Golf 1.8 on two fuels](https://www.vwvortex.com/threads/alltrack-pulls-more-timing-with-87-octane-vs-93-octane-per-vcds-logs.9314683/).
