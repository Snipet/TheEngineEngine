# CAR's GEARING chart against the gears the simulator plays (FP, 24 Dec)

**The chart is wrong on 179 of the 216 shipped whole builds. On 177 of them every gear is one and the same line. Nothing is mended yet.**

MEASURED, Linux, 20:08 UTC, on the round after (ab525c5) with a scratch hook (`patches/wip-fp-gears-measure-NOT-FILED.patch`). Each file was opened
in the frame, its predicted curve waited for, and CAR's own functions asked for each gear's speed at the limiter and the top speed. The same Spec was given
to an instance in DRIVE and the gears read from its state after 4 blocks and again after 534: no build's gears moved between the two.

**The count.** 308 files; two are data (`archetypes/data`), 90 are parts or tunes, 216 are whole builds. My "218" of this afternoon counted the two
data files as builds.

| | builds | the chart |
|---|---|---|
| "Gear it for the engine" off, not CVT nor eighteen-speed, and all six motorcycles of the vehicle model | 37 | right: every gear's speed within 0.1 % |
| "Gear it for the engine" on (the default) | 173 | WRONG on all: the simulator chooses the ratios, the file says none, and the chart draws the field's default of 1 for each gear: six lines on one another |
| eighteen-speed, off | 5 | four show six gears on one line, the simulator plays eighteen; `tractor-15-inline-six` is right to about 1 % (its file has the eighteen) |
| CVT, off (`economy-four-15`) | 1 | one gear at ratio 1; the simulator's belt goes from 2.5 to 0.45 |

**What a person has been reading.** On `v8`: "221 km/h in 1, at the limiter", all six gears at 225 km/h at the limiter. The simulator plays 96, 139, 187, 236,
288 and 351; with those the chart's own reckoning says 321 in 6.

**The top speed** (the chart's own reckoning, once with its gears and once with the played ones; 165 of the 179 have both):

- Never too high (none by more than 1 %). Too low by more than 5 % on 153, by more than 10 % on 148, by more than 25 % on 61, by more than 50 % on 9. Median 23 % low, the worst 75 %
  (`combo/large-diesel`: 77 km/h, 300 with the played gears).
- It names the wrong gear on 164 of the 165: first, always.
- 8 of the other 14 show no top speed where the played gears give one; 6 have none either way.

**The heavy trucks:**

| build | chart | with the played gears | the limiter's speeds, chart | played, first to last |
|---|---|---|---|---|
| `diesel-v8-truck` | 91 km/h in 1 | 125 in 18 | 107, six times | 7 to 147 |
| `truck-15l-six`, `-bobtail` | 106 in 1 | 145 in 18 | 111, six times | 8 to 153 |
| `diesel-mechanical-classic` | 104 in 1 | 143 in 18 | 120, six times | 8 to 165 |
| `archetypes/tractor-15-inline-six` | 127 in 18 | 127 in 18 | 8 to 149 | 8 to 149 |
| `diesel-marine-v12` (the reference's truck) | 62 in 1 | 133 in 18 | 65, six times | 7 to 140 |
| `archetypes/economy-four-15` (CVT) | 67 in 1 | 149 at its highest ratio | 70 | 67 to 417 |

**What these figures do not say.** The "played" top speed keeps the chart's drag, mass and rolling: it is the error of the gears, not a speed driven.
159 of the 179 play the reference's car (`car.model` 0), which READ has its own tyre radius (0.33 m; 0.31 a bike; 0.52 a truck), drag area and rolling in the code.
Its radius differs from the file's on 37 builds and is counted in the speeds above; its drag is not. The gears were read from the
state; that the wheels turn at them on the road was not driven here.

**The mend, waiting on D's answer on the seam.** One place both read, giving for a build: how many gears, each overall ratio (a CVT's two ends), the tyre radius
the simulator rolls on. The chart, its shift points and the top speed take all from it. For the lead: whether the top speed also takes the reference car's own drag.
