# N3: where real engines put their cams at a light pedal, and how much burned gas a charge bears

For S1's bound (`s1-knock-no-retard.md`), VER-F, C and the lead. The lead's order of 09:05, 1 Jan 2027.
READ = I opened the page; EXTRACT = a search's quotation, the page not opened; WORKED OUT = my arithmetic; JUDGEMENT = mine. Nothing of ours was run.

## In short
- **S1 is right, and its bound has a maker's pattern.** Ford's patent takes the LESSER of two cam maps: one by speed and air, one by speed and throttle. Bosch's control goes further: its cam map is keyed by the air the driver ASKS for, and is switched off at idle. Neither goes by the manifold's pressure.
- **The shape, from Ford's own map at 1000 rpm: the intake cam rests up to about 2 bar of mean pressure, then comes forward about in step with the load,** reaching its full-load place near 8 bar.
- **The ceiling: 30 % burned gas** (Heywood, and Volvo's rule). 20 % is usual at part load, 7 at full.
- **A charge of 40 % burned gas at 530 K lighting itself is real:** engines are run so on purpose. Our burned gas is not too hot either. **But our knock leaves out that burned gas also SLOWS the lighting,** and says so itself (`knock.fm`, its list of what it leaves out). So ours overstates the knock of a diluted charge; by how much I do not know.

## 1. The cams by speed and load
**Ford's 1.6 with both cams moving** (Kramer and Phlips, SAE 2002-01-1101; I READ its two figures as a Chalmers thesis reprints them, by eye; the contours at 1000 rpm are broken, so the loads are good to about 1 bar). Degrees after top centre; the intake's rest is about +12, its range 50; the exhaust's rest about +5, its range 45.

| | intake opens | exhaust closes | overlap |
|---|---|---|---|
| start and idle | +12 (rest) | +5 (rest) | **none** |
| 1000 rpm, 2 bar | +10 | 15 to 20 | 5 to 10 |
| 1000 rpm, 3 bar | 0 to +10 | 20 | 10 to 20 |
| 1000 rpm, 4 to 5 bar | 0 to -10 | 15 to 20 | 15 to 30 |
| 1000 rpm, 8 bar (nearly full) | -20 | 10 | 30 |
| 1500 to 2000 rpm, full | -30 | 30 to 40 | 60 to 70 |
| **2000 to 3000 rpm, 2 to 5 bar** | 0 to -15 | **45 to 50** | **45 to 65: burned gas drawn back on purpose, mostly by the EXHAUST cam** |
| over 4500 rpm, full | 0 to +10 | 10 to 20 | 0 to 20 |

**As a share of the advance it has at full load, 1000 rpm** (WORKED OUT): 2 bar about 0.05; 3 bar 0.05 to 0.35; 4 to 5 bar 0.35 to 0.65; 8 bar 1.

- S1's own best on the V12: 10 of 50 degrees at 0.15 of pedal, 30 at 0.25. At its torques, 222 and 354 N m, that is 4.3 and 6.8 bar (WORKED OUT), shares of 0.2 and 0.6. **The same shape, a little later.**
- **Ford, a second source** (US 6,371,066, READ, its figure 2, a sketch with torque to 100): overlap 0 at no torque, 30 degrees at 30, at most 50 at 60, 30 at 90, 0 at 100, by DEMANDED torque.
- **Toyota's table** (as a Toyota site gives it, READ): idle and low load, intake at rest, least overlap; medium load, more overlap; high load at low and middle speed, intake closes early. Toyota's own text says the same of idle (READ; it is the source `ecu1.fm` already cites).
- **Ford's tutorial** (IFAC 2002, READ): exhaust cam "base timing at low load, retarded at part load, and base (or slightly retarded) at high load", for at low load burned gas "negatively affects combustion stability".

## 2. How much burned gas
| | burned gas | stability (spread of the work, cycle to cycle) | |
|---|---|---|---|
| usual at part load; at full load | about 20 %; 7 % | | Heywood, as the thesis quotes him, READ |
| **most for stable running** | **30 %** | | the same, and Volvo's rule for its maps |
| added exhaust gas borne at part load | 15 to 30 % | | the same |
| usual in ordinary engines, all loads | 5 to 25 % | | Wisconsin thesis, READ |
| a research engine, 600 rpm, light | 29 to 40 % MEASURED | 3.0 to 6.0 % | the same. Helped: very rich mixture, compression 5.95, a wide plug gap |
| the same, 1200 rpm, light | 22 to 45 % MEASURED | 0.9 to 3.6 % | the same |

- Over 35 % that charge became quickly uneven from place to place.
- Limits used: 10 % (Wisconsin's outer bound), 5 % (Michigan, READ), 6 % (a review, EXTRACT). **For idle alone I found no figure in percent.**
- **Ours:** 19.5 % at a quarter pedal is inside the limit, but the V12 there stands at some three quarters of its load, where 7 to 10 is usual (JUDGEMENT, between Heywood's two). 40.5 % at 0.15 is over it.

## 3. What the map is keyed by
| who | key | how a light pedal is kept from reading as full |
|---|---|---|
| **Ford, US 5,609,126 (READ)** | "the minimum of" a map by speed and AIR PER CYLINDER and a map by speed and THROTTLE | the lesser wins. Each alone fails: by throttle alone it dilutes too much at low air (altitude) |
| the same | a closed-throttle mode of its own under a set speed | idle is apart |
| **Bosch ME7.3.1, Alfa 2.0 (READ: its function sheet)** | speed and the DESIRED air, corrected for altitude (`rlshk`, from `rlsol`) | the wish comes from the pedal. Off at idle (`B_ll`), cold, just after a start. An on-off cam |
| Ford, US 6,371,066 (READ) | speed and demanded indicated torque (pedal and speed) | "engine indicated torque is a good predictor of such stability limits"; the power setting fades in from 80 to 90 % of the torque to be had |

- **Nobody I found keys it by the manifold's pressure alone.** One patent uses a desired pressure to reach a wanted air (EXTRACT).
- Ours reads the measured pressure, save where `loadByPedal` is on.

## 4. Is a self-lighting charge real?
**Yes.** Gasoline "must be raised to a temperature on the order of 1050 K" to light by itself, and at a compression of about 12 "substantial quantities of hot residuals ... are typically retained" to get there (Sandia, READ). Such engines hold 40 to 60 % (EXTRACT); Michigan's ran at about 44 (READ).
- **WORKED OUT for the V12** (compression 13.5; I take 12 as its true one, and an exponent of 1.32): 345 K at the valve's closing gives some 760 K at the top, 432 gives 960, **531 gives 1180.** So 0.15 of pedal is well past the mark and a quarter pedal just under it, before any flame. S1's table agrees.
- **Is our burned gas too hot? No.** S1's two rows ask for 790 and 805 K of it (WORKED OUT, by mass). A test engine's exhaust: 840 K (READ), 670 K at 600 rpm, very rich (READ).
- **What ours leaves out:** the gases themselves slow the lighting. Sandia: they "tend to retard the combustion phasing", part by taking up heat, part by thinning the oxygen. `knock.fm` names it among its omissions. The heating half is in, the slowing half is not.
- So: a real engine would light this charge, and a real engine never makes it, because its cam is not there.

## 5. For the bound
1. **Its form: keep the lesser of two.** S1's pedal limit is Ford's second map in one line.
2. **Better keyed by the air asked for, if our controller has it** (Bosch). By pedal it means a different load at each speed: S1 found it harmless above 2500 rpm.
3. **Its shape at 1000 rpm, as a share of the full-load row's advance (JUDGEMENT, a line through Ford's map):** none up to a quarter of full load's mean pressure, then straight to the whole at nine tenths. Check: 0.4 at half load, 0.65 at two thirds.
4. **Its floor is the rest.** Real engines put the cam AT REST at idle and light load; the trial reads the map at 0.6, which is the rest only because every shipped map asks for that up to 0.75 (`ecu1.fm`'s own note).
5. **Its test: burned gas at most 30 % anywhere, and about 20 at part load.**
6. **The part-load overlap of 2000 to 3000 rpm should be the exhaust cam's work.** Whether ours does it I have not looked.
7. **Another card, C's:** the slowing of the lighting by burned gas.

## Not found
- Heywood's second edition and Bosch's handbook themselves. A production map for a big V12, or any at 50 degrees of intake advance at 1000 rpm. A figure in kelvin at the valve's closing at 1000 rpm.

Sources: [Chalmers thesis](https://publications.lib.chalmers.se/records/fulltext/255844/255844.pdf), [US 5,609,126](https://patents.google.com/patent/US5609126A/en), [US 6,371,066](https://patents.google.com/patent/US6371066B1/en), [Bosch ME7.3.1](https://files.s4wiki.com/docs/ME-7.3.1H-Alfa-2_0L-FunctionAndDataSheet.pdf), [IFAC tutorial](https://skoge.folk.ntnu.no/prost/proceedings/ifac2002/data/content/01499/1499.pdf), [Wisconsin](https://minds.wisc.edu/server/api/core/bitstreams/3293f0a2-3aa2-4c8b-a682-e9bb47e75923/content), [Michigan](https://websites.umich.edu/annastef/papers_hcci/Larimore2012.pdf), [Sandia](https://www.osti.gov/servlets/purl/1266152), [the 840 K](https://www.osti.gov/pages/servlets/purl/1756265), [Toyota's table](https://www.toyota-club.net/files/faq/16-01-01_faq_vvt_3_eng.htm), [Toyota's own](https://static.nhtsa.gov/odi/inv/2021/INRD-PE21005-17010.pdf).
