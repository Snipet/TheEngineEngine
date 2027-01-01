# N3: the RX-7 FD's sequential pair (13B-REW): what its maker and its owners say

For N4's card of the rotary's. Written 06:42 UTC, 1 Jan 2027. A search only: nothing of ours was run, and nothing was sent out but the search words.
READ = I opened the page; EXTRACT = a search's quotation, the page not opened or refused; WORKED OUT = my arithmetic.

## In short
- **(a) Yes, the second turbo is spun up before the changeover. Mazda says so, and why.** Its precontrol works from about 3000 rpm. **No trustworthy shaft speed was found.**
- **(b) The dip: from 10 psi to about 8, some 14 kPa, in third gear, by Mazda's own training centre.** How long: no log found; "recovers almost immediately". Second gear's dip: not found.
- **(c) The load moves the changeover. Mazda: about 4500 rpm at full throttle in third gear on the road; 5500 in the workshop's test.** Nothing was found on quick against slow pulls.
- **(d) Boost: above 10 psi (69 kPa) on the first alone; about 10 on both, falling to some 8 (55) from 6000 up.**

## 1. Mazda's own text (READ: 1993 and 1994 factory service manuals, section F, scanned; I read the tables from the pages' pictures)

**What it says (F-84, 1993):** "In the low-speed, light-load range, turbocharging is done only by the primary turbocharger; in the high-speed, heavy-load range, [...] by the primary and secondary turbochargers in union. To prevent a drop of boost pressure when the secondary turbocharger begins to operate, the secondary turbocharger is made to spin prior to its operation."

**Its table, left to right as speed and load rise:**

| | first: second stopped | then: "preliminary rotation" | then: both |
|---|---|---|---|
| turbo precontrol (a small valve that lets exhaust to the second turbine) | duty controlled | duty controlled | 5 %: fully open |
| wastegate | 95 %: fully closed | fully closed | duty controlled |
| charge relief (vents the second compressor to the air cleaner) | open | open | closed |
| charge control (the second compressor's outlet) | closed | closed | open |
| turbo control (the large valve to the second turbine) | closed | closed | open |

- So on the first turbo alone the PRECONTROL holds the boost: **the exhaust the first turbine does not need is what spins the second.** The wastegate proper stays shut until both run.
- The valves' states in words (open, closed) for charge relief and charge control are from the output table on F-197; the solenoids' own ON and OFF read the other way about.

**The engine speeds (F-162 of both years; F-176 of 1993):**

| valve | manual gearbox | automatic |
|---|---|---|
| precontrol works | above 3000 rpm, 20 to 60 % | the same |
| charge relief shuts | 4000 to 5500, for 8 s (1993); 4 to 8 s (1994) | 3500 to 5000, for 4 s; 4 to 8 s |
| turbo control and charge control open | **above 5500** | **above 5250** |

- **These are a mechanic's test values, marked "initial acceleration", with no load given.** I take it as the engine revved in neutral (my reading; the manual does not say). On the road Mazda's own figure is 4500, below.
- The relief's line is odd beside the first table: it shuts some way BEFORE the changeover, or after some seconds in that range. Shutting it loads the second compressor and brings its pressure up to the first's. Owners' accounts disagree on when (3500; 4500). Left open.

**On the road, by Mazda's Training Center, Pleasanton** (READ, as copied out on an owners' site, 1997): third gear, full throttle from 35 mph. "Primary: needle above 10 psi up to 4500 rpm. Secondary: needle will drop to about 8.0 psi just after 4500 rpm [...] then begin rising towards maximum boost. A slight and smooth increase in power should be felt at approximately 4500 rpm."

## 2. What owners add

| | figure | how sure |
|---|---|---|
| third gear, all stock | 10 psi at 3000; 8 at 4500; 10 at "4500+, recovers almost immediately"; 8 from 6000 to the redline | READ, one owner |
| how long the dip lasts | "a fraction of a second" | EXTRACT, one poster; **no log, no seconds** |
| a dip logged | 0.74 to 0.42 kg/cm², 73 to 41 kPa, on a shift from first to second | EXTRACT; the owner asked if it was a fault |
| second gear, full throttle from 2000 rpm | the same 4500 | READ; a test for the valves, no boost dip given |
| the second's outlet before it joins | the valve waits for 4500 AND for the second's pressure to reach the first's | READ, one owner's account; Mazda's text does not say it |
| the second's pressure while it pre-spins | about 0 at 3000 to 3500, about 8 psi at 4000 to 4500 | EXTRACT, one owner's test |
| the changeover at high throttle | 4000 | EXTRACT, one poster on the factory's logic |
| it moves with the throttle | yes; the speed it drops back at does not | EXTRACT, of an aftermarket computer's tables |
| back to one turbo | under about 3000 rpm | EXTRACT, two owners |
| the second's shaft speed before; after | 100 000; over 140 000 rpm | EXTRACT, a turbo seller's page; it refused me. **Do not use** |
| the first's boost from | 1800; 2400 to 3000 rpm | EXTRACT, disagree |

## 3. Not found
- **The shaft speed,** from anyone I would trust. Mazda's own paper on the system is SAE 910624 (1991), and on this engine 941030 (1994): abstracts READ, the text is sold. 910624's abstract names "reduced temporary torque drop occurring when the second turbo starts" as an aim. That paper is where (a) and (b) would be settled.
- **The dip in seconds,** and any log of second against third gear.
- **Quick against slow pulls.** What WOULD follow, WORKED OUT as a guess only: if the second must first reach the first's pressure, a quick pull joins it later in rpm.
- Mazda's Japanese technical review: not found by search.

## 4. What it means for a model (judgement)
- **Four things a model can be held to, all from Mazda:** the second turns before it joins; the gas that turns it is the first's surplus, with the wastegate shut; the join at about 4500 under full load in third; the dip some 14 kPa and no more.
- The join is set by speed AND load: one number, 4500, is the full-throttle one.
- Our build's note says "no Mazda figure read" of its 4500: **it now has one** (the training centre's sheet, at second hand).
- The workshop's 5500 is not a contradiction to build in: another test, without the load.

Sources: [1993 and 1994 manuals](https://www.rotaryheads.com/PDF/3rd_gen/), [the training centre's sheet and an owner's pattern](http://www.fd3s.net/boost_test.html), [owners' fault-finding](http://fd3s.net/boost_problems.html), [SAE 910624](https://saemobilus.sae.org/content/910624), [SAE 941030](https://saemobilus.sae.org/content/941030/), [throttle and the changeover](https://www.rx7club.com/power-fc-forum-47/sequential-turbo-transition-points-847529/), [high throttle 4000](https://www.rx7club.com/2nd-generation-specific-1986-1992-17/those-you-considering-sequential-fd-twin-turbos-904199/).
