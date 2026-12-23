# S1: a seat duration pulled out over the same 1 mm duration

*22 Dec. An investigation: this page and its patch files; no code pushed. Sections 9 to 12, the evening's, are a tick, a loud firing, and values that are not numbers; their three patches go in the order `s1-listen-notanumber`, `s1-guard-carriers`, `s1-reset-paths`. Measured on the branch at `ace4b86`, dev build, Linux.
Eleven patches, in this order, all in [`patches/`](patches/): `s1-soft-ramp`, `s1-short-ramp`, `s1-valve-telemetry`,
`s1-two-stage-float`, `s1-free-valve-stage`, `s1-scope-lift`, `s1-free-valve-twice`, `s1-float-by-lobe`, `s1-free-valve-float`,
`s1-cases-more` and `s1-cases-last` (tests only).*

*Corrected the same day: the first version of section 4 gave the band's upper edge wrong (0.909 at 8.6 mm and a fatness of 0.5; the
simulator makes up to 0.927), and section 3 called the cam made past that edge the nearest one. It is not.*

**The answer.** The roadster with its intake's seat at 264 degrees over 204 at 1 mm loses its torque to a **rounding fault**, not
to the cam. The simulator reports valve float at 5353 rpm where the same curve, worked exactly, floats at 6669. The cure is in
one file, `sim/valvetrain/cam.fm`; with it the cam makes 163.6 N m at 5950 rpm, and none of the 306 shipped builds moves by a bit.

**Two more things found on the way:**

1. The simulator silently makes a different cam from the one asked: 264/204 is run as 264/212.6.
2. **There is a second cliff on the other side**, and it is worse: the seat pulled *in* to 219 degrees or less over 204, or the
   1 mm duration typed at 225 or more under a seat of 240, stops the engine making torque at every speed. That is not rounding: the
   solver jumps past the best ramp it has (section 3). The second patch cures it.

## 1. The reproduction and the map (measured)

    build-dev/bin/tee-dyno --sim sim --predict --build B.json --from 314.159 --to 623.083 --points 3 --coarse 3 \
        --top-point 0 --threads 1 --fields valve.floatSpeed,valve.floating

`B.json` is `content/builds/archetypes/twin-cam-roadster-18.json` with only `spec.valve.inDurSeat` and `inDur1mm` changed.
Full throttle; torque in N m. The three speeds are 3000, 4475 and 5950 rpm. The redline is 7000.

| Intake seat / 1 mm | 3000 | 4475 | 5950 | Float speed reported (rpm) |
|---|---|---|---|---|
| **240 / 204, shipped** | 165.8 | 178.2 | 169.6 | 7651 |
| **264 / 204** | 160.8 | 171.6 | **5.1** | **5353** |
| **264 / 224.4** (both x 1.1) | 160.7 | 168.8 | 163.6 | 8416 |
| 264 / 204, spring rate 0 (never floats) | 160.8 | 171.6 | 163.1 | none |

The page H2 left says 5.5, 170 and 163: the same finding. The last row shows that the float rule takes all of the loss.

**The seat alone, the 1 mm duration held at 204. A cliff, between 253 and 254 degrees; then it climbs back.**

| Seat | 3000 | 4475 | 5950 | Float | 5950 with the cure | Float with the cure |
|---|---|---|---|---|---|---|
| 244 | 165.0 | 178.5 | 169.8 | 7206 | | |
| 248 | 164.3 | 177.3 | 167.4 | 6802 | | |
| 252 | 163.7 | 176.1 | 165.9 | 6450 | | |
| 253 | 162.5 | 176.6 | 166.0 | 6321 | 165.9 | 6401 |
| **254** | 161.8 | 176.1 | **-23.6** | **5151** | 165.7 | 6408 |
| 260 | 161.8 | 172.0 | -10.0 | 5269 | | |
| 264 | 160.8 | 171.6 | 5.1 | 5353 | 163.6 | 6660 |
| 270 | 159.1 | 168.3 | 29.1 | 5472 | 162.0 | 6812 |
| 280 | 156.0 | 163.4 | 75.6 | 5674 | 157.6 | 7064 |
| 290 | 152.7 | 157.2 | 128.7 | 5877 | 153.6 | 7316 |
| 300 | 149.6 | 150.6 | 147.6 | 6079 | 147.4 | 7569 |

(Blank: not run with the cure.) At 3000 and 4475 rpm there is no cliff, only the gentle loss of a later closing.

**The exhaust's seat** (1 mm held at 200) has the same cliff between 248 and 250 degrees. At 5950 rpm: 248 makes 167.4, 250
122.4, 255 134.6, 260 147.2, 270 166.2. With the cure, 250 makes 167.3 and 255 169.2. **Nothing on the page shows this one:**
`valve.floatSpeed` is the intake's alone, and went on saying 7651.

**A pushrod V8** (`big-block-74-pushrod-v8`, 275.9 / 239.1, redline 5600; the seat alone x 1.02 to x 1.20): its reported float
speed drops from 7986 rpm at x 1.04 to 6430 at x 1.06. Its stiffer springs keep even the false figure above the redline, so its
torque to 5400 rpm shows no cliff (466.5 as shipped, 440.1 at x 1.10, the same with the cure; float 6673 without it, 8308 with).

## 2. The cause

**What the law does (read).** `cam.fm` makes the lift from `sin^p` and a ramp `1 - exp(-k^2 sin^2)`, and solves k so that the
1 mm duration comes out as asked. The ramp can only do so much: at 8.6 mm of lift and a fatness of 0.5 the 1 mm duration can be
0.805 to 0.927 of the seat's. Asked for less, the solver runs to its floor, k = exp(-3) = 0.05, and sets `CamShape.reached` to 0.
Nothing outside the valvetrain's own tests reads that flag.

**What breaks.** In `CamShape::raw` (`sim/valvetrain/cam.fm:109` at `ace4b86`), with k at 0.05 the exponential is a hair under 1
and `1.0f - expf(...)` keeps only its last few digits. The lift then moves in steps of about 2.4e-5 of itself. `ValveFloat::speedFor`
(`sim/valvetrain/float.fm`) takes the second difference of that lift every 0.45 degree and reads the steps as the valve being
thrown off the cam. Past the false speed the float rule does what it is written to do: it leaves the valve bouncing for up to 100
degrees after it should shut.

**The lift itself is sound (measured, from the simulator's own `lift01`, single precision).** Lift in mm, and its second
difference in thousandths of a mm per degree squared, against degrees before the centreline:

| Degrees | 240/204 | 264/204 | 264/224.4 | 2nd diff. 240/204 | 2nd diff. 264/204 | 2nd diff. 264/224.4 |
|---|---|---|---|---|---|---|
| -145 | 0.000 | 0.025 | 0.009 | 0.00 | 0.66 | 0.78 |
| -125 | 0.062 | 0.292 | 0.352 | 1.82 | 1.54 | 2.24 |
| -105 | 0.797 | 1.070 | 1.521 | 2.72 | 1.72 | 1.77 |
| -75 | 3.614 | 3.348 | 4.367 | 0.14 | 0.92 | -0.37 |
| -45 | 6.658 | 6.255 | 6.987 | -1.57 | -0.96 | -1.39 |
| -15 | 8.380 | 8.310 | 8.418 | -1.94 | **-2.90** | -1.60 |
| -6 | 8.565 | 8.553 | 8.571 | -1.97 | **-0.99** | -1.63 |
| 0 | 8.600 | 8.600 | 8.600 | -1.96 | **-3.05** | -1.62 |
| the most | | | | -1.97 | **-4.06** (cured: -2.62) | -1.63 |

No negative lift, no lost peak, no lobe that stays shut. Only the middle column's second difference is noise.

**Is any of the loss real?** A little, and the simulator has it. A 264 degree seat closes 12 degrees later and costs 3 to 4 % on
this engine. The curve with the longest ramp also has the most pointed nose, so it does float sooner than the shipped cam: 6669 rpm
against 7687 by its own curve. That is under this engine's 7000 redline, so some float near the top is right for these springs.
*Judgement:* 30 crank degrees from 0.15 mm to 1 mm is slow for a modern cam but could be ground; nothing about it would stop an engine.

## 3. The other side: the second cliff (measured; NOT cured by the patch)

The same roadster, the 1 mm duration too *near* the seat's:

| Seat / 1 mm | Share | 3000 | 4475 | 5950 | Float |
|---|---|---|---|---|---|
| 230 / 204 | 0.887 | 167.7 | 181.2 | 171.4 | 7404 |
| 224 / 204 | 0.911 | 169.1 | 182.1 | 169.6 | 6429 |
| 222 / 204 | 0.919 | 168.8 | 181.7 | 134.4 | 5840 |
| 221 / 204 | 0.923 | 169.6 | 182.6 | 51.2 | 5501 |
| 220 / 204 | 0.927 | 168.7 | 181.9 | -31.4 | 4851 |
| **219 / 204 and less** | 0.932 | **-28.2** | **-31.0** | **-37.9** | **2375** |
| 240 / 220 | 0.917 | 167.4 | 175.1 | 168.8 | 6453 |
| 240 / 222 | 0.925 | 167.2 | 175.4 | 97.8 | 5730 |
| **240 / 225 and more** | 0.938 | **-14.5** | **-31.3** | **-39.4** | **2603** |

(240 rows: on the tree with the cure, where these cams keep the old expression. The bold rows did not all settle: a dead engine.)

- **It is not rounding:** double precision gives the same speeds (2603 at 240/225 both ways). As k grows the ramp ends in a sharper
  corner, a tenth of a millimetre to two above the seat, where little but the spring's preload holds the valve.
- **The slope down is the curve's own** and defensible: a violent ramp throws the valve.
- **The step at the end is a second fault, in the solver.** `CamShape::build` bisects on k as if a sharper ramp always made a longer
  1 mm duration. It does not: the share rises to about 0.927 near k = 8 and then *falls* to 0.909 at the ceiling, k = 54.6. Asked for
  more than the peak, the solver runs to the ceiling. Measured from the simulator's own curve, seat 240:

| 1 mm asked | 1 mm made | k | Float (rpm) |
|---|---|---|---|
| 222 | 222.0 | 6.61 | 5730 |
| 222.5 | 222.5 | 7.82 | 5337 |
| **223** | **218.1** | **54.6** | **2603** |
| 225 | 218.1 | 54.6 | 2603 |

  `cam.fm`'s header says the generator "makes the nearest"; here it makes one further off, and far worse, than 222.5.
- **So a seat typed alone over 204 is sound today from about 224 to 253 degrees** (223 was not run), and fails on both sides.
- **The cure is the second patch, `s1-short-ramp.patch`** (section 5): where the bisection stopped short of what was asked, take the k where
  the share peaks, or, when what was asked lies under the peak, the k on the rising side that makes it.

| Seat / 1 mm asked | Made, before | Made, cured | 3000 | 4475 | 5950 | Float |
|---|---|---|---|---|---|---|
| 220 / 204 | 204.0 | 204.0 | 168.7 | 181.9 | -31.4 | 4851 |
| 219 / 204 | | | 168.8 | 182.6 | -38.1 | 4619 |
| 216 / 204 | 196.3 | 200.4 | 168.6 | 183.3 | -38.2 | 4549 |
| 240 / 225 | 218.1 | 222.65 | 166.1 | 175.4 | -18.4 | 5054 |

**The engine lives again under its float speed, and still loses everything above it.** These lobes do float near 4600 to 5000 rpm by
their own curve, so the interface's float amber is still needed.

## 4. What a person should meet (judgement, on the measured limits)

The share is the 1 mm duration over the seat's.

> **The corrected table. Do not copy the one in the page's first version (ef7e081), whose upper edges are wrong.** The upper edge also moves with
> the second patch, so take the edges from the function below and not from a table.

**Made as asked, measured from the simulator** (`CamShape.reached`, seat 240, steps of 0.0005; the flag allows 0.002 either way). **Today, and
with the first patch alone:**

| Lift | Fatness 0 | Fatness 0.5 | Fatness 1 |
|---|---|---|---|
| 7 mm | 0.771 to 0.837 | 0.785 to 0.912 | 0.807 to 0.991 |
| 8.6 mm | 0.790 to 0.858 | 0.804 to 0.927 | 0.826 to 0.993 |
| 10 mm | 0.802 to 0.871 | 0.816 to 0.936 | 0.839 to 0.994 |
| 12 mm | 0.816 to 0.886 | 0.830 to 0.945 | 0.853 to 0.995 |
| 14 mm | 0.826 to 0.897 | 0.841 to 0.950 | 0.863 to 0.996 |

**The upper edge with the second patch** (the lower does not move):

| Lift | Fatness 0 | Fatness 0.5 | Fatness 1 |
|---|---|---|---|
| 7 mm | 0.858 | 0.916 | 0.991 |
| 8.6 mm | 0.875 | 0.930 | 0.993 |
| 10 mm | 0.886 | 0.938 | 0.994 |
| 12 mm | 0.898 | 0.948 | 0.995 |
| 14 mm | 0.907 | 0.954 | 0.996 |

### The band, for the interface to draw

The band is a **share**, the 1 mm duration over the seat's. It depends on the lift and the fatness alone: the simulator gives the same edges at
seats of 200, 240 and 300, with no gap between them. So for a lift and a fatness, with `least` and `most` from the function below:

- a seat duration S can have a 1 mm duration from `least x S` to `most x S`;
- a 1 mm duration D can have a seat duration from `D / most` to `D / least`;
- each held inside its field's own range too (seat 140 to 360, 1 mm 100 to 340).

```cpp
struct Band { double least, most; };
Band rampBand(double liftM, double fat)
{
    const auto share = [&](double asked) {   // the 1 mm duration over the seat's that the law makes for the one asked
        Lobe l;
        l.durSeat = 240.0;                   // (any: the band is a share, the same for every seat duration)
        l.dur1mm = 240.0 * asked;
        l.lift = liftM;
        l.fat = fat;
        l.centre = 0.0;
        l.build();
        const double q = 1.0 / l.kNorm;      // 1 - exp(-k^2), the curve's most
        const auto width = [&](double h) {
            double lo = 0.0, hi = 0.5;
            for (int i = 0; i < 40; ++i)
            {
                const double u = 0.5 * (lo + hi), s = std::sin(3.14159265358979323846 * u);
                (std::pow(s, l.p) * -std::expm1(-l.k * l.k * s * s) < h / liftM * q ? lo : hi) = u;
            }
            return 1.0 - 2.0 * lo;
        };
        return width(0.001) / width(0.0001524);
    };
    Band b{ share(0.05), 0.0 };
    double lo = b.least, hi = 1.0;
    for (int i = 0; i < 14; ++i)
    {
        const double ask = 0.5 * (lo + hi);
        (std::fabs(share(ask) - ask) < 0.002 ? lo : hi) = ask;
    }
    b.most = lo;
    return b;
}
```

It uses `Lobe::build` as it is, and takes a few milliseconds a call (fifteen took under 100 ms): call it when the lift or the fatness changes, not each frame.
**When `s1-short-ramp` lands, `Lobe::build` needs the same branch in the same step** (after its bisection; `sharpest` in double precision).
Until then the drawing would show the old lobe outside the band. `rampBand` then follows by itself, with nothing changed in it. That is an
interface change, not in these patches.

**The upper edge must come from the solver, not from the law's own greatest share**: at a fatness of 0 the law could make 0.874 at 8.6 mm,
but the solver finds only 0.858. (My report of 12:41 said to take the greatest over k. That was wrong.) The least share alone has a closed form,
`share(q) = (1 - 2 asin((1/L)^(1/q))/pi) / (1 - 2 asin((0.1524/L)^(1/q))/pi)` at q = 4 - 1.5 x fatness, L in mm.

**Checked against the simulator, all fifteen pairs of the table above:** the most agrees within 0.0005, the table's step. The least is
0.0015 to 0.002 inside the table's, which counts the flag's tolerance; use the function's.

**`Lobe::build` agrees with today's simulator** (and with the first patch). Both curves measured in steps of 0.01 degree at sixteen points, sound and unsound; the seat, the 1 mm
duration and k were the same to every figure printed (0.01 degree, 0.001 in k):

| Seat / 1 mm asked | Lift, fatness | Made at 1 mm, both | As asked |
|---|---|---|---|
| 240 / 204 | 8.6, 0.5 | 204.00 | yes |
| 253 / 204 | 8.6, 0.5 | 204.00 | yes |
| 254 / 204 | 8.6, 0.5 | 204.58 | no |
| 264 / 204 | 8.6, 0.5 | 212.64 | no |
| 264 / 224.4 | 8.6, 0.5 | 224.40 | yes |
| 300 / 204 | 8.6, 0.5 | 241.64 | no |
| 222 / 204 | 8.6, 0.5 | 204.00 | yes |
| 216 / 204 | 8.6, 0.5 | 196.27 | no |
| 240 / 222.5 | 8.6, 0.5 | 222.50 | yes |
| 240 / 225 | 8.6, 0.5 | 218.08 | no |
| 275.9 / 239.1 | 11.7, 0.5 | 239.10 | yes |
| 303.5 / 239.1 | 11.7, 0.5 | 251.83 | no |
| 260 / 220 | 12, 0.5 | 220.00 | yes |
| 240 / 190 | 10, 0 | 192.83 | no |
| 240 / 210 | 10, 0 | 207.16 | no |
| 240 / 230 | 10, 1 | 230.00 | yes |

**The words** (each figure from the function; the example is 8.6 mm and a fatness of 0.5):

| Where | Kind | Words |
|---|---|---|
| Seat pulled out to `D / least` | stop | "The gentlest ramps this lobe can have: 253 degrees at the seat for 204 at 1 mm." |
| Seat pulled in to `D / most` | stop | "The steepest ramps this lobe can have: 220 degrees at the seat for 204 at 1 mm." |
| 1 mm duration down to `least x S` | stop | "The gentlest ramps this lobe can have: 194 degrees at 1 mm for 240 at the seat." |
| 1 mm duration up to `most x S` | stop | "The steepest ramps this lobe can have: 222 degrees at 1 mm for 240 at the seat." |
| Outside the band by the lift, the fatness or a file | amber | "This lobe runs 213 degrees at 1 mm, not 204." |
| A valve's float speed under the redline | amber | "The exhaust valves float from 4290 rpm, under the redline." |

Round a stop's figure *into* the band.

- **Near the lower edge today's float speed is wrong before the cam stops being made as asked.** 186/150 at 8.6 mm: 4663 rpm today, 4718 cured, 4720 by its
  own curve. 186.5/150: **3779 today**, 4705 cured. Until `s1-soft-ramp` lands, a stop right at the edge can show a figure some 900 rpm too low.
- **Made is not the same as sound at the upper edge.** With this roadster's spring the float speed there is 5230 rpm at 8.6 mm and a
  fatness of 0.5, and 364 at a fatness of 1. So the float speed needs its own amber.
- **The band moves with the lift and the fatness:** those two controls can carry a sound pair out of it.

**What is made when it is not what was asked** (measured from the simulator's `lift01` in steps of 0.01 degree): 254/204 is made at 204.6;
264/204 at **212.6**; 300/204 at 241.6; 216/204 at 196.3; 240/225 at 218.1. The seat's duration is always kept.

**How the simulator says it:** the third patch's `tel.valve.inDur1mm` and `exDur1mm`. Until it lands `Lobe::build` gives the same figure.

**The exhaust's float is modelled; only its speed is not reported** (read, and the exhaust's cliff in section 1 agrees). `lab.fm:401` works out
`omegaEx`, 494 its severity, 505 and 506 give its tables the bounce, and `valve.floating` is set by either valve. `valve.floatSpeed`
is `omegaIn` alone; the third patch (section 5) reports the other.

- **The simulator:** go on using the nearest cam it can make, with the patch. Do not refuse: a build from a file must still run.
- **The two durations (a drag or a typed figure):** a limit of the simulator, so by the plan's rule a **stop with its reason**.
  Long side: "The ramps are as long as this lobe can make them: 253 degrees at the seat, over 204 at 1 mm." Short side: "The ramps are
  as short as this lobe can make them." Dragging the seat mark with its ramps kept seldom meets either.
- **The lift and the fatness:** never stop them for this. When they carry the pair out, say it in **amber**: "This lobe runs 213
  degrees at 1 mm, not 204."
- **A build that arrives outside the band:** the same amber line.
- **Float under the redline:** amber, for **both** valves. The page has only the intake's speed; the exhaust's needs a telemetry
  field appended (`flt.omegaEx` is there already).
- The interface can know the first three with no simulator change: `ui/views/valves/ValvesModel.cpp`, `Lobe::build`, solves the same
  law in double precision. It lacks only the comparison of the share made with the share asked.

## 5. The cure

`patches/s1-soft-ramp.patch`, one commit: `CamShape::ramp(s, kk)` takes `1 - exp(-x)` from its series when k is under 0.5, and is
the old expression otherwise. `raw`, `riseTo` and `kNorm` use it.
The series is within 1.5e-6 of the exact value over its range.

**The case:** "float: a cam with long ramps floats where its curve says, not where its rounding does" (`[valvetrain][float]`): ten
cams, each one's float speed within 2 % of its own curve's in double precision, and the ramp's factor within 3e-6 of the exact one
from k = 0.05 to 0.5. Without the cure's use in `raw`, seven of the ten fail.

**Broken, one at a time, in `sim/valvetrain/cam.fm`:**

| Line (patched file) | The break | The case |
|---|---|---|
| 125, `raw` | the old `1 - expf(...)` | fails, 7 checks |
| 43, `kVtSoftRamp` | 0.04, under the solver's floor | fails, 8 checks |
| 43, `kVtSoftRamp` | 0.3 | fails, 1 check |
| 115, the series | its first term alone; a sign turned; its last term left out | each fails, 1 check |
| 131, `riseTo` | the old expression | **passes** |
| 195, `kNorm` | the old expression | **passes** |

**The last two rows are not held by any case, and are kept so on purpose.** All three places already call the one helper, `ramp`; a break of
the helper itself fails the case. These two breaks put the old expression back at one call, where its rounding does no measurable harm: the
change in `raw` alone cures the fault.

**The shipped builds (`[.simhash]`, frozen copies of `sim/` with and without the cure, one test binary): 306 builds (167, and 139
parts), 0 differ.** Why: the softest shipped cam (`bike-cruiser`, 260/220 at 12 mm) solves to k = 0.815, and every shipped cam is
reached. Checked from the simulator's own `CamShape` over all 1224 lobes the 306 builds give the lab (both valves, both stages): least k
0.8147, most 4.2377, none unreached. (That check was made after the hashes were run, not before.) The bake's keys still move, as with any change under `sim/`; no baked value should.

**The tiers, dev preset, on `ace4b86` with the patch:**

- `core: ` 20 of 20 and `valvetrain.` 15 of 15 (one of them the new case).
- The two `[nightly]` cases that cover the valvetrain, 2 of 2: `valvetrain.integrated.nightly`, and combo's "every choice and switch of
  spec.valve stepped while the V8 revs".
- `scripts/lint.sh`: ok, 636 sources. The patch applies with `git am` on the branch's tip `4afca01`; not built there.
- The rest of the fast tier: 732 of 733, so 767 of 768 in all. **The one red is `host.sim.bakes`**, 5 of its 17 cases, each at
  `REQUIRE(knockLimitCurrent(...))`, `EngineTest.cpp:1340`: the baked tables' key follows any change under `sim/`. Predicted; the window's bake should
  clear it (no bake was run here).

### The second patch: `s1-short-ramp.patch`

`sim/valvetrain/cam.fm` again: `shareAt`, `sharpest` and a branch in `build`, entered only when the cam is not reached and too little was made.

- **Case 1** (`[valvetrain][cam]`): 240 at the seat, 221 to 226 asked in quarter degrees: the made duration never falls, the float speed never drops
  over 7 % a step; and 240/209 at a fatness of 0, which the old solver missed, is made as asked.
- **Case 2** (`[integrated][part-3]`): the roadster asked for 240/230 is within 3 % of its 240/222.5 at 3000 and 4475 rpm.
- **Without the cure both fail** (218.1, 2603 rpm; -15.8 and -32.3 N m).
- **Broken, one at a time:** the branch's side turned, and the ceiling used for the peak: both cases fail. No solve on the rising side, and the
  coarse look alone: case 1 fails, case 2 passes.
- **The cost:** one build of such a cam takes about 345 us against 147 for any other (this machine, under load). It happens once an edit, and only
  for a cam outside the band; it is on the audio thread, as every build is.
- **It does not help a fatness of 1:** there the share has no peak under the ceiling, and such cams are made with a step of a ramp and float at a few
  hundred rpm.

### The third patch: `s1-valve-telemetry.patch` (it changes the telemetry contract)

**What moves in the contract.** Three fields are appended at the end of `tel.valve`: `floatSpeedEx`, `inDur1mm`, `exDur1mm`. No field is renamed, retyped
or reordered. `tel.valve` grows by 12 bytes, so every section after it (`tel.intake` and on) starts 12 bytes later in the block.

- `showIn1mm` and `showEx1mm` in `lab.fm` are the lab's own, not telemetry: the host reads them as `tel.valve.inDur1mm` and `exDur1mm`, which carry the attributes.
- **The host (C to read):** it finds fields by name through the program's own schema, and takes the block's size and offset from it (`SimHost.cpp`). I read
  no fixed offset there. A live reload onto the new program passes the room check at `SimHost.cpp:689`: the buffer has twice the old block's size.
- **The interface (IE-C, or whoever holds the Valves page):** nothing breaks. It reads `valve.floatSpeed` by name and can add the three.
- **`floatSpeed` keeps its meaning.** The lower of the two valves' would have changed it for the page, for `generate.py`'s spring rates and for three tests.
- **Under continuous lift `tel.valve.inDur1mm` is an estimate, and long.** It is the live event's length times the full lobe's share over 1 mm. The live lobe is lower
  too, so less of it is over 1 mm. Measured on the default lobe (231/212, 10 mm): exact at full lift; at a command of 0.75 it says 185 for 181; at 0.5, 158 for 150; at 0.25, 131
  for 116; at 0.1, 115 for 89; at 0, 104 for 60. **Do not show it as "made as" on such a build below full lift.** The exhaust's has no such error. `tel.valve.overlap` leans on the same
  estimate, and did before these patches. Not mended.

**The cases** (`[integrated][part-3]`): an inline four whose exhaust floats at 4288 rpm and its intake at 5446: the flag is down at 0.95 of the
exhaust's speed and up at 1.05; and the roadster's intake reported at 204.0 as shipped and 212.6 at 264/204, its exhaust at 200. **Broken:** the
intake's speed in the exhaust's place, the two durations crossed, one never written, the asked in place of the made: each fails.

### The three together

- **The 306 builds' hashes:** 306, **0 differ**, with the first two and with all three.
- They apply in order with `git am` on `25ee507`.
- **The whole fast tier on the three (on `ace4b86`): 768 of 769**, core 20 of 20 and valvetrain 16 of 16 in it. The red is `host.sim.bakes`, as with the
  first patch. The build gave no warning.
- **The valvetrain's two nightly cases: 2 of 2.**

## 6. Two stages: the engine floated by its first lobes alone

**What was wrong (measured).** Both float speeds came from the stage A cams, and both stages' tables bounced by them.

- **A sharp stage A floated a gentle stage B.** `two-stage-cam-20` with stage A at 224/208 (floats at 8065 rpm): at 8400 on stage B it made **104 N m against 198**.
- **A wild stage B never floated.** Stage B at 240/224 and 12.65 mm floats at 8696 by its own curve; the simulator went on saying 11193.
- **A second fault, found by the case for the first: a floating engine does not follow a dragged cam.** A cylinder moved to another table only where both
  read no area at all, and a floating valve leaks where it should be shut. So an engine that floated on stage A stayed on it. And in a drag whose first
  steps still float, the first step is never read, the table queue waits for good on the copy the cylinders were left on, and nothing after it is
  worked out, not even the float speed. Measured, the roadster held at 6000 rpm, from 220/204 (floats at 4851):

| The hand | Today | Cured |
|---|---|---|
| Dragged out to 229, thirty steps a second | 16 N m, still floating | 176 N m, no float |
| One edit straight to 232 | 164 N m: taken up | 164 N m |
| One edit to 221, which floats too | the old lobe still in use | the new lobe in use |

**No shipped figure is wrong today (measured, before and after, full throttle on stage B).** Eight of the 306 have two stages:

| Build | Speeds (rpm) | Torque, today and cured (N m) | Stage A floats | Stage B floats | Redline |
|---|---|---|---|---|---|
| `archetypes/turbo-four-20-gdi`, `first` | 3500, 5050, 6600 | 351.5, 331.2, 284.3 | 8300 | 7918 | 6800 |
| `parts/engines/turbo-four-20-gdi` | the same | 332.8, 318.1, 298.8 | 8300 | 7918 | 6800 |
| `archetypes/two-stage-cam-20` | 6200, 7500, 8800 | 208.5, 194.5, 196.5 | 11193 | 12288 | 9000 |
| `parts/engines/two-stage-cam-20` | the same | 190.5, 177.8, 175.3 | 11193 | 12288 | 9000 |
| `cams/two-stage`, on the default V8 | 5650, 6075 | 381.4, 412.6 | never: no spring | never | |
| `parts/cams/turbo-four-20-gdi`, on the same | the same | 344.9, 318.4 | 6608 | 6304 | |
| `parts/cams/two-stage-cam-20`, on the same | the same | 337.8, 399.0 | 9454 | 10379 (at 6075; at 5650 it is on stage A) | |

Every torque is the same to the printed figure on both trees. (At 6500 rpm the default V8 is in its limiter: no measure.)

**The cure: the fourth patch, `s1-two-stage-float.patch`** (`float.fm`, `lab.fm`, `area.fm`):

- Each of the four lobes has its own float speed and its own table's bounce.
- **During the change-over** each cylinder moves to the new lobe while its valve is shut, as before, and floats or not by the lobe it is on. The flag
  stays up while any cylinder is on a floating lobe. It takes one cycle to go round.
- "Shut" is now no more open than the floating valve's own leak (at most 3 % of its most area).
- **The step in a cylinder's area. My first version said it was never larger than that leak. Wrong for an edit taken up while floating** (found by VER-S): a new table was judged shut
  before its bounce was made, and the cylinder landed in mid-bounce, 47 % of the peak area in one tick over my random edits (58 % at VER-S's worst). Now the table has its bounce when it is made: 3.0 %.
  Looking at every tick, and not only where a cylinder changes tables, showed a second and older one: a bounce under way took a new float speed at once, **59 %, today's code too**. The severity now
  moves 0.0125 a tick at most: **5.5 % at the worst tick** of my case. **That is my case's figure and not a bound:** over 366,000
  ticks of random edits, speeds and stages VER-S read 59 % on patches 1 to 3, **52 % with the fourth alone**, and **7.8 % with the ten** (5.1 % where a cylinder changes tables). The fourth needs `s1-float-by-lobe`: with
  small steps one lobe's rise and another's fall cancel in the sum, and the bounce is made again late and all at once. **The two land together.** The step is per tick of 16 samples, so the slew is
  faster in time at a higher sample rate.
- **How long the take-up of an edit is:** 0.38 of a cycle at most in the lab's case, 0.76 the worst of 300 random rests with the severity's small steps (VER-S; 0.67 before them), two cycles the bound the cases hold. What bounds
  it: a cylinder waits only while its own valve is open or bouncing, plus one control tick (16 samples) for each table to rebuild. An edit that comes before the
  last one has gone round waits for that first, so two cycles is the bound the cases hold.
- `floatSpeed` and `floatSpeedEx` are of the lobe in use (cylinder 1's). So the figure on the page changes with the stage.
- With it the sharp stage A above makes 197.9 at 8400, as shipped; the wild stage B is said to float at 8657 and at 8900 makes 131.6, not 198.6.
- **Left alone:** a cylinder still enters or leaves deactivation only at no area at all, so not while it floats; the rule works at low speed.

**The cases:** on the lab, both valves with the sharp lobe first and second, through the change; and "a cam dragged while the engine floats: each step is taken up
within two turns of the cam". On the engine, the 8400 rpm figure; and **"a person drags a cam to cure the float they hear, and the float ends"**: gone within two
cycles and a block of the hand resting. **Broken, one at a time, twelve ways; each fails:** the seat test at no area (both valves,
and the exhaust alone), stage B never worked out, each valve's stage B speed taken from A's cam, the bounce by A's, the flag from cylinder 1 alone and the
exhaust's from A's, each reported speed A's, continuous lift ignored, the tails remade on A's change alone.

### The fifth patch: `s1-free-valve-stage.patch`

**The older note on `lab.fm:170` is true.** With two stages a free valve turned into a cam at the stage's speed. **Ruled by the lead (13:50): a free valve has no
second lobe and stays a free valve at every speed.** The case fails with either valve's line broken, and with B's lift in place of A's.

- **None of the 306 has both a free valve and two stages.**
- **The panel's fields that then do nothing on a free valve** (read, `ValvesWorkspace.cpp`): INTAKE, STAGE B (`inDurSeatB`, `inDur1mmB`, `inLiftB`, `inCentreB`) and EXHAUST, STAGE B (the same
  four). With both valves free, `stages`, `stageSpeed` and `stageHyst` too. Already so today on stage A: the seat, the 1 mm duration, the centreline and the
  fatness of a free valve. IE-C's, in the same step, with the pilot's drawing of B.
- **The second exhaust event is a free valve in the simulator** (measured at four settings, within 1e-6 of the free law): it leaves the seat at `auxOpen`, lands `auxDur` later, over flanks of
  the lesser of 0.4 x `auxDur` and `freeFlank`. The stage draws it as a cam: at the defaults 65.3 degrees for 60, and 0.78 mm for 0.36 at 7.5 degrees in.

### The sixth patch: `s1-scope-lift.patch`

**The Scope's record of cylinder 1's lift was wrong in three cases** (found by IE-H, `ieh.md`). The areas, and so the sound and the torque, were right.

| Case | Before | Now (measured in the cases) |
|---|---|---|
| A resting cylinder | The exhaust still opening, 0.909 of full lift | Both valves shut |
| The second exhaust event | Not shown | A 6 mm event from 560 to 660 shows there, 6 mm high. Where it meets the main event, the higher of the two |
| A floating valve | Shut on time | At 1.08 of its float speed: 0.23 of full lift at most, within the 37 degrees after the seat that `float.fm`'s rule gives (IE-H read a tail of 33.0 in its run); at 0.90, nothing |

- **The bounce needs no new physics.** `float.fm` keeps it as an area; the lift shown is the one at which that valve's own table has that area.
- **The leak after it is not shown:** it is a loss, not a place the valve stands.
- The scale is as it was, a share of the taller of the two stages' cams. A second event lifted higher than both reads over 1.
- **Broken:** seven ways, each fails a case (the resting check, the second event left out, taken from stage B's lobe or put in place of the main one, the bounce left out, the leak shown, the look-up
  turned). One passes: a coarser look-up, within 0.05 % of the area, harmless.

**Who reads it** (read): in `host/` nothing by name, the block is copied whole. In `ui/`: SCOPE and ENGINE's section; VALVES for a two-stroke's ports only.

- ENGINE takes the first opening after 0 degrees (`EngineWorkspace.cpp:433`), so a second event later in the cycle does not move it.
- **SCOPE's marks must be mended in the same step.** `events()` (`ScopeWorkspace.cpp:72`) keeps the *last* opening it finds. On a made-up curve through the same rule, a second event moves the exhaust's
  marks from 112 and 389 to 562 and 659; a bounce moves the intake's from 332 and 596 to 622 and 633. It should take the longest open stretch: IE-X's `iex-scope-events.patch` does.
- Three curves from the simulator with this patch are in `s1-scope-lift-curves.csv`. (The degrees above are from made-up humps.)

### Three older faults VER-S found, a small patch each

- **`s1-free-valve-twice.patch`** (`cam.fm`): a valve set free, back on its cam, and free again stayed the cam. `requestFree` wrote the kind before it asked whether it had changed. The shipped roadster
  meets it: its cam and the free valve's defaults have the same length, lift and middle.
- **`s1-float-by-lobe.patch`** (`lab.fm`): an edit that stops one valve floating as it starts the other left the bounce on the first. The change was judged by the sum of the severities; now lobe by lobe.
- **`s1-free-valve-float.patch`** (`float.fm`): the cam's spring floated a free valve. **Ruled by the lead (15:07): it does not float by it, and this lands with the fifth.** The rule asks when a valve leaves its cam, and a free valve has none.

| A free intake, 350 to 590 (N m) | 3000 | 4750 | 6500 |
|---|---|---|---|
| The roadster, floated (from 1894 rpm) | -27 | -32 | -42 |
| The roadster, not floated | 168 | 170 | 180 |
| `two-stage-cam-20`, floated (from 2894 rpm) | 66 | -42 | -51 |
| `two-stage-cam-20`, not floated | 191 | 183 | 207 |

  **No shipped figure moves.** Seven of the 306 have a free main valve (`cams/early-` and `late-intake-closing`, the two rotaries as archetypes and as parts, `combo/findings/x036-random103`). None states a
  spring, so none ever floated: every torque the same at five speeds from 1500 to 6300 rpm.
  **What stands for the actuator's own limit** is `freeFlank` alone, in degrees: 40 degrees is 1.1 ms at 6000 rpm and 6.7 ms at 1000, so the valve gets quicker with the engine, and a real one would not. At
  6000 rpm on the roadster a flank of 36, 72 or 90 degrees (1, 2 and, at the field's most, 2.5 ms) makes 164, 176 and 177 N m. A time for the actuator is a later item, and needs a source.

### The last patch, tests only: `s1-cases-more.patch`

Eight cases for the breaks of two readers that no case caught: the greatest 1 mm duration on lobes whose ramp peaks at k = 9 to 47; the durations shown under continuous lift; stage B's lobe dragged into float and
out; a valve set free while the engine runs, with two stages; each valve's own mass; the exhaust's stage under continuous lift; the flag down to the last cylinder; the clatter from the exhaust; the severity
counted to 1. Eleven such breaks were made again here: each fails now. **Two pass still, and are harmless:** the severity not reset by a build (the build makes the bounce itself now), and a coarser look-up of the
bounce's lift (within 0.05 %).

**And `s1-cases-last.patch`, tests only, the eleventh:** VER-S's four last breaks, each failing now: a free valve spared only on pushrods; a cam that states a free valve's own numbers taken for no change; the bounce's
lift on stage B by A's lobe; the second exhaust event added to the main one in the Scope. `valvetrain.` with it: 35 of 35. **The whole tier on the eleven: 787 of 788**, the bakes' key as before. VER-S: GO (16:13). It is not in the window's stack: it lands after it, on the lead's word.

**VER-S's verdict (16:04, `ver-s.md`): GO for 4 to 10**, 4 with 8, 5 with 9, 6 with `iex-scope-events`. Its own tier on the ten: 806 of 807 (the bakes' key), nightly 2 of 2.

### The hashes and the tier of the ten

**The whole fast tier on the ten (on `ace4b86`): 784 of 785**, `valvetrain.` whole in it. The red is `host.sim.bakes`, the same five cases at `EngineTest.cpp:1340`. **The valvetrain's two nightly cases: 2 of 2.** No warning.

**The hashes: three of the 306 move, not the one I had predicted.** All three are cam parts on the default V8, and all three float there in the hash's free rev. No engine build moves. Two move at the fourth as mended
(its severity now moves by small steps), the third at the eighth, `s1-float-by-lobe`, which moves the tractor's cam again (P's run, stage by stage).
**On the window's stack** (item 17's pair, N1's geometry and valves-keeps-spark, these ten, h2-spark-key, on `6ae289a1`; P, 15:59) the same three move and no other. Full throttle, nine speeds, today and with the ten:

| Part, on the default V8 | Moves with | Peak torque | Peak power | What moves |
|---|---|---|---|---|
| `parts/cams/turbo-four-20-gdi` | the fourth | 494.1 at 2000, the same | 209.2 kW at 5300, the same | 6400 rpm: 281.3 to 283.8 (+0.9 %) |
| `parts/cams/tractor-15-inline-six` | the fourth and the eighth | 489.0 at 2500, the same | 187.9 kW at 3800, the same | Only over its float speed, 4233 rpm: 396.1 to 394.4 at 4450; 183.3 to 185.7 at 5100 (+1.3 %) |
| `parts/cams/pickup-diesel-67-inline-six` | the eighth | 488.2 at 1850, the same | 160.0 kW at 3150, the same | Only over its float speed, 3624 rpm: 159.7 to 158.7 at 4450 (-0.6 %; VER-S reads -1.3 %, 161.5 to 159.4) |

The peak powers are the highest of my nine speeds. On a finer grid VER-S reads the tractor's at 201.4 kW at 4150 rpm and the pickup's at 175.5 at 3550, both unmoved. So the owner's 3 % is not reached.

**The first five, before the fourth was mended:**


**One of the 306 moves with the fourth patch, none more with the fifth.** It is `parts/cams/turbo-four-20-gdi`, on the default V8, named before the run: its stage B
floats at 6304 rpm there, under that engine's limiter. Full throttle, nine speeds from 2000 to 6400: the peaks are the same before and after, **494.1 N m
at 2000 and 209.2 kW at 5300**; only 6400 rpm moves, 281.3 to 283.8 N m (+0.9 %).

**With N1's patch** (`n1-geometry-in-place-029`, 7e08384b...): N1's first and then these five apply by `git am` on `513e3cf`, and the lint passes. Not built or run together
here. Read: the spark N1 found reset is reset by the CAM and bore/stroke *dials* (`engine.fm`, `valves()`); the lab's cam fields go to `vt.apply`, which does not
call it.

**The whole fast tier on the five (on `ace4b86`): 771 of 772.** The red is `host.sim.bakes`, the same five cases at `EngineTest.cpp:1340`. **The valvetrain's two nightly cases: 2 of 2.** That tier
ran before the two drag cases were written. **Run again on the five as filed, drag cases in: 771 of 772**, the same red (the integrated cases are grouped, so the new ones do not raise the count). No warning in the build.

**Not run:** macOS and Windows; the other nightly cases; the release preset; a listen.

## 7. Predictions against results

Written before the runs (12:21, 12:37, 12:46, 13:31 and 13:40 UTC).

- Right: a cliff, between 252 and 256; the false float speed as its cause; the exhaust the same past about 248; the lift sound; the
  1 mm duration made about 212.7 (212.6); 0 of 306.
- **Wrong in size:** I predicted a false float speed of about 4370 rpm at 264, from a copy of the law in another mathematics library; the
  simulator says 5353. The rounding differs; the fault is the same.
- **Wrong, and published for a few minutes:** the band's upper edge, which I took from the solver's ceiling.
- **Wrong again at 12:41:** the upper edge as the law's greatest share; the solver does not find it at a fatness of 0.
- **Not predicted at all:** the second cliff (section 3), and the pushrod V8 hiding its fault above its redline.
- **The second patch:** right that 240/223 would be made near 222.6 and float near 5000 to 5300 rpm (222.65, 5054), that the band would rise at a fatness of 0,
  and that nothing would change at a fatness of 1.
- **The fourth and fifth:** right that no shipped figure is wrong today, that one named build at most would move, and that the fifth moves none.
- **Wrong, and reported at 13:42:** that a floating engine never takes up an edited cam. One edit to a cam that does not float is taken up; a drag is not.
- **Wrong:** that the mended fourth and what follows it would move one build. Three move.
- **Wrong:** that a cylinder's area never steps by more than the leak.
- **Wrong:** 5.5 % as the most a cylinder's area steps; it is my case's figure (VER-S: 7.8 %).

## 8. For a later window (known, not mended)

What each would take is my estimate from the code; none of it was tried.

| What | What it would take |
|---|---|
| **The bounce's small steps are per tick of 16 samples** (`kVtSevStep`, `lab.fm`), so at twice the sample rate a bounce grows twice as fast in time | One line: a rate a second times `d16`, which `control` already has (75 a second is today's step at 96 kHz). A case at two rates. The three parts' hashes could move again by rounding |
| **`tel.valve.inDur1mm` runs long under continuous lift** below full lift (158 for 150 at half the command, 104 for 60 at the least) | The full lobe asked where it reaches 1 mm over the live lift's share (`riseDeg`), when the command moves and not each tick. `tel.valve.overlap` leans on the same estimate and would change with it. Telemetry only, so no hash should move |
| **A free valve's own limit is in degrees** (`freeFlank`), so the valve gets quicker with the engine | A time for the actuator, a field for it, the flank made again as the speed moves, and a source for the milliseconds |
| **A cylinder does not enter or leave deactivation while it floats** (`powerStroke`, `lab.fm`, asks for no area at all) | The same `shut` test as the change of lobes, and a case. The rule works at low speed, where few engines float |

## 9. The tick when the valvetrain's model is switched (22 Dec, evening; documents only)

**Asked by the lead, found by VER-G** (`ver-g.md`, section 15): the valvetrain model from Lab to the cam dial ticks at idle, 7 ms after the press.

**In short.** It is not the valvetrain. **Every package's model switch makes the same step, to the last digit.** Running, such a switch remakes the engine under a fade. The fade's gain is applied *before* two
stores of sound, and the remake empties both while they are still sounding. It is older than my patches. The cure is small and in `sim/listen/listen.fm`, which is not mine.

### What steps (read, then proved by taking each out)

1. A switch asks for the fade; `cutG` falls to 0 in 6 ms (`engine.fm`, `renderAt`).
2. `mix1` applies that gain to the engine's sound (`listen.fm:1098`). *After* it come the place's reflections (`plc`) and the look-ahead limiter's delay (`laL`, `laR`). Both still hold sound from before the quiet.
3. At `cutG` 0, `configure()` calls `listen.resetPaths()` (`engine.fm:576`), which clears both (`listen.fm:391` and `:393`). The output drops to nothing in one sample or two. On `first`: 0.00152, 0.00039, -0.00012.

No valve is concerned: the lift law does change at that instant, but behind a gain of 0.

| At idle, one press at one moment: sharpest corner in the 30 ms after, x the second before | `first` | Roadster | Big block | V10 |
|---|---|---|---|---|
| Nothing pressed | 0.9 | 0.6 | 0.8 | 0.7 |
| `valve.model`, and the same for `intake.model`, `exhaust.model`, `voices.model` | 9.3 | 1.3 | 5.6 | 0.6 |
| The reflections not cleared | 9.3 | 1.3 | 5.6 | 0.6 |
| The limiter's delay not cleared | 8.9 | 0.5 | 0.7 | 0.4 |
| **Neither cleared** | **2.2** | **0.5** | **0.5** | **0.4** |

The limiter's delay is the larger part. On `first` the reflections alone are still heard, 2 ms later.

### How bad, and how old (measured)

The step depends on what the engine was sounding at that moment, so: 24 presses 5 ms apart, the sharpest corner 5 to 20 ms after each.

| At idle: worst (median) of 24 | `first` | Roadster | Big block | V10 |
|---|---|---|---|---|
| Before my patches (`128f5a7c`) | 35.7 (19.8) | 2.6 (1.5) | 6.8 (3.1) | 0.8 (0.3) |
| Today (`7228960`) | 35.1 (20.9) | 2.7 (1.6) | 7.4 (3.4) | 1.2 (0.4) |
| **Today, neither cleared** | **3.1 (2.2)** | **0.4 (0.2)** | **0.5 (0.2)** | **0.4 (0.3)** |

- **It is older than my eleven.** VER-G's 28 on `first` lies inside this spread.
- **Held at 3000 rpm at half throttle it is under the engine's own sharpest corner** on all four (0.5 to 0.7).
- **What is left on `first`** (3.1, a step of 0.0005 of full scale) is the new engine's own first sound: its front reaches the listener some 12 ms after the quiet, down the path from the tailpipe, while the fade is at a twentieth. With the fade held
  at 0 for 20 ms more, in a scratch copy, the worst of 24 is 1.1. I leave it: that idle is very quiet, so the unit is small.

### The cure: `s1-reset-paths.patch`

`resetPaths(running)` (`listen.fm`): while the engine runs, the reflections and the limiter's delay are left to sound out; stopped, they are emptied as before. `configure()` passes `ecu.state`, which it already uses for "running": **one word in `sim/engine.fm`
besides the file lent to me**, since the listener cannot know it by itself.

**Every remake, measured** (24 writes each, the sharpest corner at the fade's end, worst and median, x the engine's own; the remake counted, so that a write that made none is not read as a clean one):

| Written, at idle | Today | With the patch |
|---|---|---|
| A listed layout (`default` through Places) | 2.4 (1.5) | 0.3 (0.1) |
| One pin, `first` | 36.5 (21.7) | 3.5 (1.6) |
| One pin, the roadster | 2.5 (1.6) | 0.7 (0.2) |
| One pin, the big block | 7.8 (3.0) | 0.6 (0.3) |
| One pin, the V10 | 1.2 (0.6) | 0.6 (0.4) |
| A size, the two-rotor (a four-stroke's size no longer remakes) | 0.6 (0.3) | not run through Places |

Through the reference's own listener (`sound.model` 0) a layout did not tick before either: that path has neither store.

**A fault still empties them.** `recover()` puts the engine at rest before it makes it afresh, so it does not count as running. Held by a case: a crank speed that is not a number, with a switch waiting for the fade.

**Two cases** (`tests/sim/listen/EngineTest.cpp`): four remakes on each of `first` and the big block, two packages' switches and a pin, against a null; and the fault. **Broken:** always emptied: the first fails (22 times on `first`, 4.4 on the big block). Never emptied, and
always said to be running: the second fails.

**Counts, 22 Dec 22:53 UTC:** 306 builds hashed, 0 differ. **The full tier failed in 15 cases of the listener's rig and was right:** the patch gave `resetPaths` an argument and the rig (`tests/sim/listen/rig.fm`) still called it without. Mended, and made again on top of sections 11 and 12's patches, which go in first: 0 of 306 again; the tier on the three together is in section 11.

**The listener:** `probes/s1-switch-tick.cpp.txt`: a running engine copied by `fork` at 5 s, so each press and the null start from the same state. It prints the largest step between samples, the largest second difference, and the 10 ms high-band energy (third
differences). 48 kHz, the left channel only. **Nobody has listened. Not tried:** a car in gear, other cameras.

**Of the two candidates in the lead's question,** the lift law changing under an open valve is not it: the same step comes from switches that touch no valve. The fade's end is.

## 10. The loud firing after a remake (a page only; no patch)

**130 to 205 ms after a switch the engine fires again, up to five times its idle's peak.** There are three causes. Each was proved by undoing it in a scratch copy.

**What a running engine holds, and what the remake gives it** (idle; "remade" within a millisecond after):

| | `first` | Roadster | Big block | V10 |
|---|---|---|---|---|
| **Crank speed** (rpm), before and after | 1003, **642** | 1113, **708** | 898, **579** | 1152, **739** |
| Plenum (kPa) | 40, **63** | 31, **57** | 51, **85** | 43, **68** |
| The gas in the cylinders (K, by mass) | 1102, **298** | 977, **298** | 1033, **293** | 789, **298** |
| Burned share of it | 0.54, **0** | 0.74, **0** | 0.66, **0** | 0.69, **0** |
| The headers' waves (kPa) | 1.2, **0** | 2.0, **0** | 2.0, **0** | 4.9, **0** |
| First full cycle's peak pressure (kPa), against idle's | 3682, 1392 | 4067, 1434 | 3726, 1306 | 4752, 1603 |
| **The output's peak in the 0.4 s after, against idle's** | 0.071, 0.038 | 0.131, 0.030 | 0.358, 0.085 | 0.237, 0.046 |

**1. The crank loses 35 % of its speed in one sample. This is an error, not a choice.** The crank is stepped by its energy, so the inertia it was last given must be the one it now has. `mm.setup()` leaves its own mean (0.301 kg m^2 on the big block); the bench's load then makes it 0.721; the root of
their ratio is 0.646, which is the drop. **N1 found and mended exactly this in the in-place path** (`engine.fm:778` to 786, with the reason in its comment). `mechanicsSetup()`, which a remake runs, does not have those lines. 128f5a7c drops the same 35 %. The idle
control then opens the air for an engine it sees stalling, which feeds the thump.

**2. The cylinders are given cold, clean air** in place of hot gas that is more than half burned. An idle's flame is held down by that burned gas; without it the first charges burn like a loaded engine's.

**3. The intake runners are set to the outside's pressure** (`intk.clear()`), against a plenum at a third to a half of it. They empty into it: 51 to 85 kPa in a millisecond.

**With each undone** (scratch copies; a cylinder kept only where the engine has the same count and size; the runners filled at the plenum's pressure):

| First full cycle's peak (kPa), and the output's peak | Idle | Today | Speed kept | and the gas | and the runners |
|---|---|---|---|---|---|
| `first` | 1392, 0.038 | 3682, 0.071 | 2759, 0.054 | 2093, 0.045 | **1461, 0.029** |
| Roadster | 1434, 0.030 | 4067, 0.131 | 2978, 0.124 | 2678, 0.098 | **1423, 0.057** |
| Big block | 1306, 0.085 | 3726, 0.358 | 2777, 0.337 | 1985, 0.208 | **1465, 0.149** |
| V10 | 1603, 0.046 | 4752, 0.237 | 3595, 0.257 | 2844, 0.161 | **1885, 0.090** |

The cylinders are then back at an idle's pressures. The sharpest corner after the switch, 24 presses, falls from 28.5 to 3.6 on `first` and from 19.0 to 5.3 on the big block. What is left of the output's peak I take to be the exhaust pipes made at rest (**judgement**, not tried).

**What a cure would be, in this order:**

1. **The speed:** N1's lines in `mechanicsSetup()` too, or one function for both. A few lines, no physics to choose. It matters beyond the sound: the engine nearly stalls at every remake.
2. **The runners:** filled at the plenum's pressure when running. Small.
3. **The gas:** kept where the engine is the same one, which every package's switch is. For another layout it cannot be kept; the new cylinders could take the old ones' mean temperature and burned share. That is a choice to make.

All of it is in `sim/engine.fm` and `sim/intake/`: D's and N1's. The scratch edits are not fit to land: they were written to prove the causes. **It also answers N1's question** about a pin's write: after `s1-reset-paths` what is left there is this, not a click (the corner 25 ms or more after the remake: `first` 23.5, roadster 14.6, big
block 17.8, V10 4.4, the same with the patch).

## 11. Found on the way: a value that is not a number in the listener is never caught at 48 kHz

**Planted, not seen to arise by itself.** One of the listener's filters made not a number while `first` idles (today's simulator, no patch of mine):

| Host's rate | The output | Faults told | Key off, 4 s later |
|---|---|---|---|
| 48 kHz | **a steady -0.986 of full scale** | **0** | **the same** |
| 96 kHz | silence | 100 in half a second: one every call | silence |

- **Why at 48 kHz:** the resampler's last clamp, `fminf(fmaxf(y, -0.99f), 0.99f)` (`listen.fm:1293`), turns it into -0.99 before `process()` looks for it (`engine.fm`, the check after `render`). At 96 kHz there is no resampler, and the guard works.
- **Why neither recovers:** the hall's lines are not emptied by `resetPaths()`, at rest or running, so the value goes round in them for good (**read**; that a remake does not heal it is measured, before and with my patch).
- **How likely:** every source is checked before it enters the listener (`finite()`, X-024), so it would have to be born inside. I know of no such case. But the outcome is the worst a speaker can be given, and nothing tells the host.
- **A way in, for the tools alone (measured):** `EnginePlayer::setSpec()` takes a value that is not a number. So written, `sound.room`, `sound.level`, `sound.intake` or `sound.mechanical` rails the output at 0.99. The application writes through `SimHost`, which puts the field's fallback in its place (read by VER-S: `Fields.cpp:228`, `SimHost.cpp:420`). For the host's owner; not in my patch.

**The cure: `s1-listen-notanumber.patch`** (`sim/listen/listen.fm`, `hall.fm`, `scene.fm`, one field in `sim/spec/telemetry.fm`, `tests/sim/listen/NotANumberTest.cpp`).

| Part | What it does |
|---|---|
| The resampler's clamp | lets the value pass, so that the engine's own check sees it, silences the call and tells the fault (`FLAG_FAULT`) |
| `Listen::rest()` | every store the listener keeps, put as `setup` leaves it (`setup` calls it too): the hall, the scene, the place, the cabin, the limiter's look-ahead, the resampler's rings, the glides, the auto level. Called when the engine is made afresh after such a value has left the listener |
| 0.1 s of silence after it | the engine put at rest breathes out once within some 20 ms, cold air in hot cylinders: up to twice the idle in Places, **0.6 of full scale** in the Reference listener (measured) |
| What is read only through a min, a max or a comparison | the compressor's level `env`, the auto level's memories, the camera's distance and others: summed once a part, and told in the same way. They changed the sound for good and never came out as a bad sample (VER-S found `env`) |
| Two indexes | the hall's sway `ph` (VER-S) and the Reference listener's delays `lnD`: either one, not a number, **crashed the process** |
| `tel.sound.dropped` | counts the samples of a source the mix leaves out (`finite()`, X-024), which was told to nobody |

**What it takes to mend (measured, one store at a time, `first` idling, Places at 44.1, 48, 88.2 and 96 kHz and Reference at 48 and 96):** one fault, silence in the call that tells it and for 0.09 s after, nothing left sounding, and the key starts it as loud as before. The fault comes when the value next reaches the output: at once for a glide, within the line's length for a delay.

**What it does not mend:** a constant worked out at setup (`kGlide`, `kEx`, a filter's coefficient) is told and silent on every call, for nothing writes it again. A value that is finite but absurd (1e18 planted) still comes out at 0.99 and is not told.

**Who reads the new field:** everything found reads `tel.sound` by name or path, and nothing by count or place (read, not run; C, the host's owner, says the same of the host). **It does not reach a person yet:** showing `dropped` on LISTEN's page or the status line is a later matter, for the interface.

**Where it could come from:** no such value has been seen to arise by itself; every one here was planted. Looked at (read): each source is checked as it enters Places (`finite()`), the Reference listener checks none, and the stores after that are fed by the listener alone.

**Swept as well:** one element, and the last, of every number the listener holds that a path reaches (516), at 48 and 96 kHz in both listeners. None crashes, none is loud. Those that stay bad and untold are not in use then (the other listener's filters, the other camera's): they are told when first heard (read, not swept).

**Broken once each, and a case fails for every one:** the resampler's pass, the call of `rest()`, the hall's lines, the resampler's rings, the place's level, the limiter's look-ahead, the camera's stage, the note taken in `finish`, the sum of what is held, the two indexes, the hall's sway put back, the count, the 0.1 s of silence.

**Added after VER-S's sweep of the first version** (three things it found left): an infinity in the limiter's delay, which the ceiling's `tanh` made 0.95; the resampler's position infinite, which hung the call; the sources' places, loud and untold. And from its breaks: stores for `autoQ`, `boomG` and a resting tap's gain, and two cases from the driver's seat.

**Counts, 23 Dec 00:27 UTC, on the code as filed:** 306 builds hashed, 0 differ; seven cases pass; each line VER-S asked for broken, and a case fails. The first version's full tier was 985 of 986 (the red: `host.sim.bakes`, the bake key) and its listener's nightlies 7 of 7. 

**On tonight's tip (6618fb7, after the second simulator window), the three patches together, 23 Dec 00:56 UTC:** 306 builds hashed, 0 differ. Full tier 991 of 993; the listener's nightlies 7 of 7. The two reds: `host.sim.bakes`, the bake key; and **`listen.sim`, one case of the tick's patch, my own**: it expected the limiter's ring at 96 after a fault, and stands at 144 now that a fault empties the resampler too, which fills 48 ahead again. The number was put right, a case added for an engine made at rest (which that one no longer covers), and the listener's, the guard's and the lint's entries run again at 01:03: 20 of 20. The whole tier was not run a second time: only tests and a comment changed.

## 12. The guard: a bad value anywhere in the engine

**`s1-guard-carriers.patch`, on section 11's.** `guard()` looked at the crank's speed alone, which a bad value seldom reaches: the crank's own floor makes a torque that is not a number a standing crank, and other floors and ceilings hide it upstream (VER-S's sweep: 162 plants on the turbo four changed the sound for good, untold).

| Part | What it does |
|---|---|
| `core/crank.fm`, `core/inertia.fm` | the floors let a value that is not a number pass; `crankStep` notes it and keeps the speed until the call's end, so that no table is read at an angle that is none |
| `carried()`, once a call | reads the few stores that carry the engine (VER-S's, and the shafts, the intercooler's flow, the valve events, some of the idle's, the sequential pair's valves, the walls' heat, a two-stroke's crankcase, reed and power valve), each **not a number or past a bound no engine reaches**: 1e9 Pa, 2e4 K, 1e6 rad/s for a turbo's shaft, 1 kg in a cylinder. The nearest any came at full throttle on four builds was 0.16 of its bound (a cylinder's gas) |
| The mix | a source left out for 0.05 s without a pause is told as a fault; the listener tells a level 120 dB over full scale |
| `recover()` | puts the engine's parts back as they were when first made (`Kept`, copied once at setup), and the car's with them, its warmth kept. **A car on the road stands still with its engine.** This goes further than was asked; the integrator has read it and finds the copy right (23 Dec): it rests on every part allocating in its setup and nowhere later, which its comment now says |
| Any fault | the call is silent, the listener emptied, and silent for 0.1 s more |

**Why `recover()` had to change:** `configure()` leaves some stores as they are. On the default V8, with section 11's patch alone, one bad cylinder pressure is **50 faults in 50 calls**, and the key does not start it. With this patch: one, and it starts.

**Swept.** Mine, on the first version (3364 numbers, `first` and `default` idling, 48 kHz, not a number planted): 558 told once and started again; 121 heal; 5895 make no difference; constants of setup are told on every call; 91 on `first` and 20 on `default` are untold with the sound changed, by name nearly all constants of setup (**judgement**, by name), none loud. **VER-S's, on the same version:** moving engine stores left bad, untold, with a changed sound went from 162 to 1 on the turbo four, 33 to 0 on the V8, 83 to 4 on the pickup in the car, 81 to 4 on the twin rotary; no fault on 400 random builds or on a healthy shipped build driven hard; the bounds hold from both sides. The stores it found left are in the version filed now, which is not swept yet.

**What its reading mended:** the car was not put back, so a bad value in its road's or wind's filters was told on every call and the engine never ran again; the engine's **warmth was not kept** though I had said so (`heat.stood()` took the outside air as moved and cooled it to that); four carriers; a custom crank's case, and cases for the Spec read again, one dropped sample, a rotary at full throttle.

**It does arise by itself:** `combo/findings/x039-single-blower-blowoff` diverges 0.28 s into its start (VER-S). Today it faults on every call; with this, once at each attempt.

**Cost:** 0.5 to 1.0 microseconds a call, whatever its length, by calls of one sample, the two versions side by side on three builds; a call of 512 took 4400 to 4500 for the fours and eights on the same machine, where the two cannot be told apart. (The first version read 0.16 to 0.29 on a machine some 1.8 times as fast; the rest is the stores added since, not measured apart.) **The call that tells a fault** takes 4.6 ms against 3.0 before, for 128 samples or 2.7 ms (VER-S, a loaded machine): it overruns once, into silence.

**A mistake on the way, caught by the hashes:** one bound was given in the wrong unit, and 14 of 306 good builds were stopped as faults. The bounds are only as good as that check.

**Not cured, and not new:** an engine stalled by an emptied plenum needs the key off before it starts again; today's simulator does the same.

**Counts of the version filed now, 23 Dec 02:59 UTC:** nine cases pass. Sixteen lines broken: a case fails for thirteen. The three others are told or mended by another way too: the walls' heat put back (`configure()` makes it again), the shafts (a second carrier tells), the crankcase (so does the reed). **The three patches together:** 306 builds hashed, 0 differ; full tier 992 of 993, the one red `host.sim.bakes`, the bake key; the listener's nightlies 7 of 7.
