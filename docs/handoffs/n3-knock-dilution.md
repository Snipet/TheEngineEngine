# N3: how much burned gas slows the charge's own lighting (for C's card on `knock.fm`)

1 Jan 2027, written 11:49 UTC. Asked by the lead (11:45). Published fits, read; the factors are worked from them. No run of ours, no mend.

## 1. In short
- **The published term is a power of the undiluted share: delay x (1 - x)^-n, x the burned gas's share.** Douaud and Eyzat's fit, which `knock.fm` uses, has none, and is known to "fail to predict the knock onset when increasing EGR" (Cho and others 2019, EXTRACT).
- **Middle of the sources: the delay 1.1 to 1.15 times longer at 10 % burned gas, 1.2 to 1.35 at 20, 1.4 to 1.65 at 30.** n from 0.9 to 1.4.
- **This is the chemistry alone.** The heat the burned gas takes up is already in ours and comes on top.

## 2. The fits
| source | what was measured | n | 10 % | 20 % | 30 % |
|---|---|---|---|---|---|
| McKenzie and Cheng | a modern boosted engine; residual, EGR and air counted together; EGR to 12.5 % | 0.618 | 1.07 | 1.15 | 1.25 |
| **Hoepke, Jannsen, Kasseris, Cheng, SAE 2012-01-0707** | a boosted engine, cooled EGR | **0.888** | **1.10** | **1.22** | **1.37** |
| Michigan (Walton and others), all data | iso-octane in a rapid compression machine, by the oxygen's share | 1.14 | 1.13 | 1.29 | 1.50 |
| Michigan (He and others 2005) | the same, even ignition only | 1.41 | 1.16 | 1.37 | 1.65 |
| Chen and others | an engine, EGR and lambda | 3.01 | 1.37 | 1.96 | 2.93 |

Read: the three engine fits in Cho and others, Energies 2019, 12, 844, table 1 (a quotation, not the papers themselves); Michigan's two in their own paper (equations 4 and 5). Michigan's count is oxygen; burned gas of a full mixture holds none, so the oxygen falls as 1 - x.
- **Two engines and two machines agree within a tenth at 20 %. Chen's stands alone;** its pressure and temperature powers also differ much from the rest, and it was fitted by a search over all of them at once. I would not use it.
- **Take n with its own fit's pressure and temperature terms in mind:** each n was found beside other powers than Douaud and Eyzat's. Put on ours it is a borrowed term. Hoepke's is the nearest case, an engine and the same integral.

## 3. Two checks from elsewhere
- **Octane:** "every ~1 % EGR was equivalent to a 0.5 octane number increase" (Alger, quoted by Oak Ridge, SAE 2020-01-2053, READ). By our own octane law from 90: 1.20 at 10 %, 1.43 at 20 %. That holds the heat's part too, so it should lie above the chemistry's 1.10 and 1.22. It does.
- **It is not one number.** Oak Ridge's chemistry (READ, 0, 10 and 20 % EGR): where pressure rules, 20 % moves the 8 ms line by up to 50 % in pressure, about a doubling of the delay; at high pressure and low temperature by under 20 K, hardly anything. So at high boost it helps less than any power says.

## 4. For C's measurement
- The term multiplies the delay, so it divides `knockRate` by the same factor: once a cycle, no table moved.
- **Count all burned gas,** what stayed and what came back, by mass. Do not add the heat's effect again.
- **Douaud and Eyzat's own engine held some burned gas too,** perhaps 5 to 8 % (JUDGEMENT; not in what I read). Taken strictly the factor is ((1 - x) / (1 - x0))^-n: some 5 to 7 % less. A charge emptier than theirs would then knock a little sooner.
- **Size of the thing, at 800 K:** 20 % burned gas is worth as much as cooling the end gas by 32 K (Hoepke) to 50 K (Michigan's larger).
- **Where it will show:** the light pedal, where ours holds 20 to 40 % and knocks most (`n3-cam-phasing.md` section 4). At 40 % the same powers give 1.6 to 2.0, outside every engine fit's range. At full load, 4 to 8 %, it is 1.04 to 1.12: worth one to three points of octane by our law, so the full-load tables move a little too. Against Douaud and Eyzat's own burned gas (above) most of that falls away.

Sources: [Cho](https://www.mdpi.com/1996-1073/12/5/844), [Michigan](https://public.websites.umich.edu/~mswool/publications/HCCI_Imaging_Final_Draft.pdf), [Oak Ridge 1](https://www.osti.gov/pages/servlets/purl/1376439), [Oak Ridge 2](https://www.osti.gov/servlets/purl/1659613).
