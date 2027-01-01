# N3: what a production catalyst and a diesel filter lose, MEASURED, against flow and temperature

1 Jan 2027, written 11:44 UTC. Asked by the lead (11:40) for G's converter field, N4's whole exhaust for the four, and N1's reading. Data: the US EPA's engine test packages (epa.gov, "Benchmarking Advanced Low Emission Light-Duty Vehicle Technology"); the pressures are theirs, MEASURED; every fit here is mine. No run of ours, no mend proposed.

## 1. In short
- **A real flow-through brick in its can is NOT linear in the flow. Its loss goes as the volume flow to the power 1.35 to 1.45 over an engine's whole range, and nearer 1.7 at full power,** because its cones and ends take a loss by the square beside the channels' laminar one.
- **G's field is linear. Stated at rated flow it is right there and too much everywhere below:** at half the flow it gives 0.50 of the loss where a real one gives 0.31 to 0.39.
- **The law that fits, to 0.9 kPa over 205 points:** loss = a x (Q / 0.1) x (T / 700)^0.7 + b x (Q / 0.1)^2 x (density / 0.5), Q in m3/s. One brick of 4.6 litres: a = 0.7, b = 0.64 kPa.
- **A whole real exhaust behind a petrol turbine loses more than ours:** some 55 to 65 kPa at the four's 180 g/s on Mazda's 2.5 turbo (section 4). N4's four with a 34 kPa downpipe stood at 59 (`n3-pipe-bores.md` 7).
- **NOT FOUND: a hot petrol three-way brick by itself** (a cold bare one: section 5). The bricks are a BMW diesel's: same kind of honeycomb, other sizes. The petrol cars have a gauge before the catalyst only.

## 2. The bricks: BMW N57, 3.0 litre diesel
Pressure and temperature before and after each, 205 steady points from 1000 to 4400 rpm, the whole map made twice. Volumes stated by the test house (FEV): nitrogen trap 1.96 litres (a coated flow-through brick close behind the turbine), particulate filter 2.94, SCR catalyst 4.58.

| exhaust, g/s | 50 | 90 | 130 | 170 | 210 | 250 |
|---|---|---|---|---|---|---|
| gas, K, at the trap | 725 | 740 | 700 | 735 | 785 | 880 |
| **trap 1.96 l**, kPa: first map | 1.6 | 2.3 | 3.9 | 7.5 | 9.0 | 18 |
| the same, second map | 3.1 | 5.3 | 8.7 | 13.3 | 19.6 | 24 |
| **filter 2.94 l**, first; second | 5.1; 4.2 | 8.1; 6.1 | 9.0; 11.8 | 14; 17 | 19; 24 | 26; 29 |
| **SCR 4.58 l**, first; second | 1.3; 1.1 | 3.9; 3.4 | 6.5; 5.7 | 9.6; 9.1 | 14.0; 14.3 | 20; 20 |
| **all three and the pipe between** | 9 | 16 | 23 to 30 | 36 to 46 | 52 to 65 | 73 to 84 |

(Flows rounded; middles of the points within 4 %.)

| | power on volume flow | fitted a, b (kPa at 0.1 m3/s; 700 K; 0.5 kg/m3) | misfit |
|---|---|---|---|
| **SCR** | **1.43, 1.44** | **0.72, 0.64; 0.67, 0.64** | **0.9 kPa; the cleanest** |
| trap | 1.35, 1.34 | 0.75, 0.43; 2.8, 0.61 | 2 kPa; **the two maps differ by up to twice**, cause unknown |
| filter | 0.92, 1.21 | 3.4, 0.26; 3.4, 0.54 | 3.5 kPa; its soot is not stated, which moves it |

- **Take the exponent from the SCR; take the filter as near linear,** as a wall of fine pores should be, plus its soot.
- The trap's gauge after it stands between two bricks in one can, in moving gas: its split from the filter is the least sure thing here. The two together are surer.
- Through hotter petrol gas the SCR's law gives (WORKED OUT, 1100 K): 2.3, 6.5, 12.6, 20.6, 30.4 kPa at 50, 100, 150, 200, 250 g/s. So one such brick at the four's 182 g/s is 17 to 18; the rule gives ours 14 to 17.6.

## 3. For G's field
- `convDrop` is the loss at 0.1 m3/s and 700 K, linear. To state a real brick, turn its loss AT THE BUILD'S RATED FLOW into it, and say so beside the figure.
- **What it costs, with the SCR's law stated at 250 g/s and 1100 K:** at 125 g/s ours would show 15 kPa, a real one 9 to 10. The boost's foot and the part-throttle sound see too tight a brick.
- **A second number, the square part, would mend it.** That is G's to weigh: a square loss also damps a loud pulse more than a quiet one, where a linear one damps both alike.
- G's two reads of the flow, 40 % apart: I cannot settle that from here. For the check, a real brick's loss is on the volume flow at the brick's OWN state; the mean of a pulsing square part is higher than the square of the mean.

## 4. The whole exhaust behind a real petrol turbine
Gauge at the catalyst's inlet, less the cell's air. The car's own system, catalysts and silencers, then a two-inch tube to the tunnel. **The tube is the cell's, not the car's:** Mazda's unblown 2.5 has a gauge at the tailpipe too, 4 kPa up at 90 g/s; by the square 15 to 20 at 180 to 200 g/s.

| engine | flow, g/s: kPa over the air |
|---|---|
| Mazda 2.5 turbo, 2016 | 66: 13; 99: 24; 132: 39; 165: 64; **198: 77** |
| Honda 1.5 turbo, 2016 | 43: 6.5; 62: 12.5; 81: 20; 100: 29; **119: 42** |
| Ford 1.6 EcoBoost, 2013 | 47: 10; 62: 15; 77: 21; **92: 29** |
| Ford 2.7 V6, 2015, the whole engine's flow, two banks | 90: 9; 133: 15; 176: 21; 219: 28; **262: 39** |
| Mazda 2.5 unblown, catalyst inlet to tailpipe | 45: 9; 60: 14; 75: 20 |

- Power on volume flow: Honda 1.67, Mazda turbo 1.50.
- **For the four at 180 g/s: the Mazda reads some 70, so some 55 less the cell's tube.** That is the third witness for 40 to 70, and the best measured. For the 1.0 three at 89 g/s: the 1.6's 28, less 4: ours 36.
- **The V6 pickup at 286 g/s: the 2.7's 39 at 262; ours 40.** This makes the Full-Race 52 look high, or the 3.5's system tighter.

## 5. A petrol brick, and the four's two (12:01 UTC; asked by N4)
**In short: D 1.8 for the four, as the SUM of two small petrol bricks, not as the trap's middle. Range 1.2 to 2.8 (400 cells; two of 1.2 litres at 600 would be 2.3 to 3.8). For one brick alone I would take 1.35.**

**What the car has (Mk7 GTI).**
- Two catalysts in the stock downpipe: the page with the flow bench says so (mygolfmk7.com, READ), and a maker of a replacement says the same (ModdedEuros, EXTRACT).
- **NOT FOUND: their volumes, faces and cells.** So everything below rests on an assumed size.

**A bare petrol-type brick by itself, MEASURED elsewhere.** Coventry thesis (Quadri 2008, READ): ceramic, 400 cells a square inch, channels 1.12 mm, no coating, cold air, steady. U is the speed ahead of the brick, m/s; the loss in Pa:

| length, mm | loss |
|---|---|
| 27 | 16.7 U + 1.12 U^2 |
| 40 | 21.0 U + 1.32 U^2 |
| 69 | 33.5 U + 1.75 U^2 |
| 100 | 44.8 U + 2.16 U^2 |

So a bare petrol brick has the two parts too, and v2's form fits it.

**Carried to the four's 182 g/s at 1100 K and 115 kPa (WORKED OUT):** the linear part by the gas's viscosity, the square by its density. The coating is ASSUMED to narrow each channel by 0.12 mm.

| one brick | 400 cells bare | 400 coated | 600 coated |
|---|---|---|---|
| 1.2 litres, 118 mm face | 7 kPa | 11 | 15 |
| 1.2 litres, 105 mm face | 11 | 18 | 25 |
| 0.8 litres, 118 mm face | 5 | 8 | 11 |

- In D, by N4's own scale (13 kPa at rated to each 1.0): one brick 0.6 to 1.9; two of 1.2 litres and 400 cells, 1.7 to 2.8; two of 0.8 litres, 1.2 to 1.7.
- **The face matters more than the volume.** 118 mm to 105 at one volume is 1.6 times the loss.
- The cones and the turbine's swirl are not in these; they add.
- At rated flow such a brick's exponent is 1.2, not the SCR's 1.43: its square part is a fifth, where v2 takes 0.48. **So on this car v2 is some 15 % low at half the flow.** Small beside the size we do not know.

**A check that does not touch our boost.** The flow bench: the whole stock downpipe lost 4.0 kPa cold at 169 CFM. Two coated 400-cell bricks would take 1.5 to 2.5 of it and leave 1.5 to 2.5 for pipe, bends and the open end, some 4 to 7 times the pipe's dynamic pressure. That is what such a pipe should take. One brick alone would leave 7 to 9 times: possible, less likely.

**Still wanted:** the two bricks' size from a parts maker, and a hot petrol brick with a gauge on each side.
