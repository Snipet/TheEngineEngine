# Fuelled overrun under Maps: why it makes no burned bang, and what it would take (N1)

N1, 10 Dec 2026, 22:35 UTC (`date -u`), on the lead's ask of 22:17. Tree: branch ac346731, sim c9681433 (`main`
3605efe7). Read with P's page (docs/handoffs/p-pops-overrun.md, 0128ca1f) and its measure: a bang is a new
`exhaust.bangTime` with `exhaust.bangEnergy` over 0 inside a lift of G's clip,
`content/scenarios/pops/pops-overrun-fuelled-burned.json`. Everything here is scratch: renders with `tee-render
--build B --scenario S --sim D --csv C`, and one scratch copy of `sim/` given ten read-only telemetry fields (the
overrun charge's spark, burned share, late fuel and what the pipe was given and swept), never committed. No fix, no
patch.

**In one paragraph.** Under Maps a fuelled overrun charge's spark is retarded, but under the baked spark (`sparkAuto`)
each charge's spark is computed again from the formula. The formula adds advance for the charge's burned share: a
diluted charge burns slowly, so it is lit earlier. An overrun at a closed throttle draws back 50 to 75 % burned gas,
and that addition (about 40 deg at a share of 0.55 against 0.04) undoes the overrun's 30 or 35 deg. So the charge is
still lit before the top, burns in the cylinder (`inCyl` 1), and hands the pipe no late fuel. The only charges that do
reach the pipe are the rare ones whose cylinder was cut the cycle before: it pumped air, so its burned share is low,
and its spark lands after the top. That is a chance alignment of the cut pattern with the lift, so the V10's count is
a sometimes row. first.json's clip never has one. And when late fuel does reach the pipe, a slug with a burned share
over 0.476 has no flame speed there and is swept out unburned.

## 1. The chain, from the code

| Link | Where | Reads zero when |
|---|---|---|
| The overrun cut is in | ecu/overrun.fm:62-71 (`OverrunCut::control`), from ecu1.fm:177 | the pedal up under 0.12 s, the speed under idle + 700 rpm, or under idle + 320 once in |
| A firing is fuelled | ecu1.fm:231 (`overrunFuel = set->overrun.fuel`), ecu1.fm:250-253 (`fire`: `pattern.next(overrunFuel)`, an even pattern; the rest are fuel cuts) | `ecu.overrun.fuel` 0 (every shipped Maps build) |
| Its spark is retarded | ecu1.fm:252 (`sparkFor = spark - overrunRetard - knock`) | |
| **Its spark is computed again** | combustion.fm:342-350, under `maps.sparkAuto`: `adv += 0.517 burnBase flame + 25 min(dx, 0.3) - kHalfBurn - sparkBase`, with `burnBase` growing with the burned share (`(1 + 2.5 dx)`, combustion.fm:325) | **the burned share is high (most overrun charges): the formula's dilution terms add some 40 deg back, more than the retard takes** |
| The share burned in the cylinder | charge1.fm:74-75: `inCyl = min(max(1 - sparkAfter / 60, 0), 1)`, `sparkAfter = -adv` | **the spark before the top (adv >= 0): inCyl 1, nothing late** |
| The late fuel | combustion.fm:403-405: `late = outFuel - mix.unburned` for an overrun charge (the mixture's own leftover goes to the unmixed store, which never bangs) | inCyl 1 |
| Held to the exhaust's opening | overrun.fm `hold` (`pf = min(late, fuel, air / afr)`), `release` | late 0 |
| Lit | overrun.fm `release`: at once if the charge still burns as its valve opens (`own`, combustion.fm `sample`), else waits 16 ms (`kSlugLife`) lit with the chance `(T - 900) / 300` of the hottest gas it meets | a cool pipe, the slug past its life |
| **The pipe's flame** | slots.fm `burnTime`: Metghalchi and Keck's laminar speed times `(1 - 2.1 xb)`, `xb` the cylinder's burned share at its intake closing; `-1` when `phi` is outside 0.6 to 1.8 | **`xb` >= 0.476 (most overrun charges): no flame, the heat counted `bangSwept`** |
| What burns in the pipe | slots.fm `bangIn`: `share = min(stay() / tau, 1)` of it | the gas leaving faster than the burn |
| The telemetry | exhaust.fm:1834-1836: `bangEnergy = bangHeat`, the last bang's | `exhaust.model` 0 or `exhaust.bang` 0 |

## 2. Why first.json's clip is silent, on both trees

Measured (today's tree, the instrumented copy; the three lifts of the clip as the pack runs it, 0.25 / 30 deg):

| Lift | Overrun charges fuelled | Their spark (deg before the top) | Their burned share | Late fuel | Given to the pipe | Bangs |
|---|---|---|---|---|---|---|
| 3.6-5.4 s | 36 | 0.0 to 24.0 | 0.00 to 0.68 | 0 | 0 J | 0 |
| 6.1-7.9 s | 42 | 3.6 to 24.7 | 0.30 to 0.67 | 0 | 0 J | 0 |
| 8.6-10.4 s | 45 | 8.3 to 26.2 | 0.34 to 0.67 | 0 | 0 J | 0 |

**The zero link is the spark.** Not one of the 123 fuelled charges is lit after the top, so none leaves fuel late.
Most of them would also meet the second zero, a burned share over 0.476, in the pipe. P found the same 0 on 74d46356.

The pack's judgement of that clip cannot have been of a burned bang: there was none on either tree. Nor was it of a
louder engine. I predicted that a quarter of the charges firing late would make the lifts audibly louder than a clean
cut. **Wrong:** the lifts render at -31.5, -31.1 and -31.1 dBFS fuelled against -31.5, -31.1 and -30.9 with
`ecu.overrun.fuel` 0. A charge that dilute barely burns, so the fuelled overrun sounds like a clean cut. The checkpoint
(docs/checkpoints/M2.md:69) states an expectation for 44 b, "a pop or two after each lift". I find no record of a
judgement against it. A listener comparing 44 a and 44 b would have heard pulses only in a: the carved pulse is the
account's own hazard, a different path, not this one.

## 3. The V10 at 0.5 / 35: a sometimes row, and which commit moved it

The same instrumentation on 74d46356 shows where its bangs came from. Every charge that bangs is one whose burned share
fell to 0.04 to 0.32, a cylinder cut the cycle before:
- in lift 2: spark -1.9 deg, late 0.16 mg, bangs of 2 to 11 J;
- in lift 3: spark -1.9 to -15.6 deg, late 0.10 to 1.41 mg, bangs of 4 to 59 J.

All the others are lit 17 to 27 deg before the top. Which cylinders are cut when the lift begins decides it, so the
count at one temperature is chance. P's measure, 17 copies (env.temperature 300 K +- 0.15 K in 0.02 steps, the
clip's other events unchanged):

| `sim/` tree (the V10 as built on 74d46356) | Copies of 17 with a bang | Bangs a copy |
|---|---|---|
| 823e45cd (the window's parent) | 11 | 0 to 10 |
| **98d0dc4d** (the idle valve's P term on the speed alone) | **7** | 0 to 6 |
| 393519ea (a branch without 98d0dc4d) | 11 | as 823e45cd |
| 9e52a186, 5941904e, e6ae3a8b, 9c107de6, e0bdc69f | 7 | identical to 98d0dc4d's, copy for copy |
| e7088e2b, 62732766, cc934603 | 7 | different copies, the same rate |
| 2c4624e5 (the revert) | 8 | 0 to 13 |
| today's `sim/` | 8 | identical to the revert's |
| **today's `sim/` with today's V10** (its knock table re-baked, the only difference) | **2** | 0, 3, 5 |

My prediction was that the rate holds, so 10 to 0 was chance. Half right. The rate moved twice:
- **98d0dc4d** took it from 11 to 7. Its revert brought it back to 8.
- The largest step is not a `sim/` commit at all. It is **the build's re-baked knock table** (content: the bakes
  since 25 Nov): 8 to 2 of 17.

Neither meant to. 98d0dc4d's message and test are the idle valve's hunt (X-032: the turbo six's warm idle sd), and the
knock bake is the spark's. Each moves the engine's state at the lift a little, which moves which charges are cut
first. No commit in the window "holds it at 0". P's single-temperature count of 0 today is the 15 of 17 copies that
happen to miss.

## 4. What "a little" should be, and what the model needs to give it

**Physically.** A sports exhaust's burble on a lift is fuel kept on through the overrun, a share of the firings or all
of them, with the spark retarded until the charge burns late, past the top. Its flame and unburned remainder then go
on burning in a hot header, a few dB over the engine at the tailpipe for a second or two after the lift. The fuel
share, the retard and the tailpipe level are makers' calibrations. **I have no source that gives numbers**, so none is
given here.

**What the model needs (a mend in the mechanism; content alone cannot do it).** No value of `ecu.overrun.fuel` and
`retard` gives a reliable burble today. The bangs it can give hang on which cylinders happen to be cut. Three links, in
order of what they block:
1. **The overrun's spark must stay retarded** (combustion.fm:342-350, H's file, proposed by me). Under the baked spark
   the formula's dilution terms re-advance every overrun charge by about as much as the retard takes. The retard
   should apply after them, or the overrun spark should be an angle after the top, not an offset. Prediction: the
   V10 at 0.5 / 35 then lights every fuelled charge 10 to 25 deg after the top, with late fuel of 0.5 to 2 mg each.
2. **A partly burned charge's fuel should reach the pipe** (combustion.fm:315-322, the dilution toll `cb` (line 316), H's, mine
   to propose). Today a charge with a burned share of 0.6 releases about a quarter of its heat (`cb` 0.24), and the rest of its
   fuel vanishes: it is neither heat nor fuel in the pipe. Its unburned remainder is what a real overrun's pops are
   made of.
3. **The pipe's flame at a high burned share** (slots.fm `burnTime`, G's). `(1 - 2.1 xb)` is Metghalchi and Keck's
   dilution term, fitted near 0.2 to 0.3. Taken to 0.476 it says no flame can run in a slug that left its cylinder
   still alight. Whether a burning slug keeps its flame there is G's to rule (no source is offered here).

Then, and only then, content: a share and a retard by class (P's table shape stands), chosen so that the tailpipe
reads a few dB over the engine in a lift. Whether 40 to 200 J of heat in the collector is that loud is G's acoustic
side: P measured at most +0.7 dB for any burn today.

**Recommendation.** P's proposal should hold its values until mend 1 at least is in (a window's item, H's file by me,
with its null: `overrun.fuel` 0 everywhere today, so no shipped build moves). The silent class can land as it is: 0 is
what it says. The V10 count is not a regression to chase. It is a sometimes row whose rate a test should read over
copies, as spread.sh does, never one copy.

## Notes

- Scratch, on this machine only: the instrumented `sim/` copy, the 74d46356 trees, the CSVs and the renders (under my
  scratchpad's `pops/`).
- Not measured: the hot hatch's and the twin-turbo six's rates (P's single copies only); mends 1 to 3 themselves (no
  patch, as asked).

## 5. From bangEnergy to the pressure at the mouth (the lead's second end, 22:38; L's page, docs/handoffs/l-bang-at-listener.md)

**The closed form, before measuring.** Heat released at a rate Q/tau in the collector's gas is a volume source
`q = (gamma - 1) / (gamma p) x Q / tau` (slots.fm `bangStep`, `k = 0.33 / (1.33 bangP())`), and the network adds it at
the collector's node (exhaust/network.fm:510-516). An open node of branches with total area SA answers with `p' = q /
sum(1/z)`, and since `rho c^2 = gamma p` that is `p' = (gamma - 1) Q / (c SA tau)`. For the hot hatch (c about 600 m/s
in the collector, SA about 54 cm^2 from the node's own admittance, 2.3e-5 m^3/(s Pa)): a 49 J bang over 3 ms makes
about 1.6 kPa on average and twice that at the Wiebe curve's peak. Over 20 ms it would be 0.2 kPa. A closed collector
(0.5 L) would bound it at 32 kPa, but sound crosses the collector in about half a millisecond, so the open node is the
right model. My prediction was that the big bangs are slow folded burns (tau 10 to 40 ms) and the small ones fast
own-flame burns, which would make more energy quieter. **Wrong:** every bang measured carried its own flame.

**Measured** (hot-hatch-16-16v, Overrun 0.5 / 35, today's tree, the scratch-instrumented copy: each bang's heat, burn
time, flame and the pressure its source alone makes at the node, `popQ / sum(1/z)`, its peak over the burn):

| t (s) | Q (J) | tau (ms) | own flame | slug length (m) | share burned in the pipe | node pressure from the bang (Pa) |
|---|---|---|---|---|---|---|
| 3.731 | 49.4 | 3.16 | yes | 0.159 | 1.00 | 3152 |
| 3.753 | 30.0 | 3.17 | yes | 0.142 | 1.00 | 1915 |
| 3.774 | 15.7 | 3.35 | yes | 0.124 | 1.00 | 952 |
| 3.785 | 5.2 | 3.37 | yes | 0.117 | 1.00 | 313 |
| 6.199 | 58.4 | 2.37 | yes | 0.170 | 1.00 | 4868 |
| 6.210 | 28.2 | 2.49 | yes | 0.146 | 1.00 | 2248 |
| 6.231 | 14.1 | 2.57 | yes | 0.123 | 1.00 | 1093 |
| 6.242 | 0.9 | 2.71 | yes | 0.110 | 1.00 | 69 |
| 8.699 | 10.9 | 2.25 | yes | 0.116 | 1.00 | 926 |

The placement is the closed form's to a few percent: the 49 J bang's 3.2 kPa peak is twice the 1.6 kPa mean. All the
heat is placed (share 1), at the node, and **more energy is louder there**, in proportion. Nothing is lost or left
unplaced in slots.fm `bangIn`, `bangStep` or network.fm. That is why no line goes to G tonight: the duct and the
placement do what their law says.

**At the mouth** (the render's own audio, the 30 ms after each bang):

| t (s) | Q (J) | with the bangs | the same clip, `ecu.overrun.fuel` 0 (no bangs) | difference: rms / peak |
|---|---|---|---|---|
| 3.731 | 49.4 | -32.0 dBFS | -31.1 dBFS | -0.9 / +0.8 dB |
| 3.753 | 30.0 | -31.4 | -30.6 | -0.7 / +0.5 |
| 6.199 | 58.4 | -32.4 | -32.7 | +0.3 / +3.1 |
| 6.210 | 28.2 | -33.0 | -32.9 | -0.1 / +2.0 |
| 6.242 | 0.9 | -32.3 | -32.0 | -0.3 / +1.7 |

So the bangs are nearly inaudible at the mouth: 1 to 5 kPa at the collector is the size of the engine's own pulses
there, and the muffler passes both alike.

**Why more energy reads quieter: the measure's reference window, not the bang.** In each lift the bangs come in falling
energy (49, 30, 16, 5 J; 58, 28, 14, 0.9 J), and the first and largest follows the blip at once. The 0.25 s before it
holds the blip's tail: -30.0 dBFS before the 49 J bang against -32.2 before the 5 J one, while the 30 ms after each sit
within 1.2 dB of one another. The excess "after over before" therefore falls as the energy rises. The correlation is
real in L's numbers but says when the bangs come, not what they are.

**Where it stands.** The second end is not a fault in the duct or the placement. **The bang is small because its fuel
is small:**
- 0.1 to 1.3 mg a bang (5 to 58 J), where a real overrun pop is a good part of a charge's fuel (10 to 40 mg, some 0.4
  to 1.8 kJ). That gives 15 to 60 kPa at this node by the same closed form, well over the engine.
- That is the first end again: the overrun charge burns in the cylinder (section 1, mends 1 and 2), and so little is
  left for the pipe.

The first mend, then, serves both ends. Prediction for it: on the hot hatch at 0.5 / 35, late fuel of 2 to 6 mg a
fuelled charge and node peaks of 10 to 30 kPa, audible at the mouth. The listener's headroom on the spark cut's +13.9
dB is the owner's, as L says.

## 6. Mends (i) and (ii), built as the lead ruled (22:42): `docs/handoffs/patches/n1-overrun-mends.patch`

Two commits, on a scratch tree: the branch at 388f6b3e with `d-item15-stage1.patch` (its commits through the
stopped air) and `d2-x085.patch` applied, base 07072ddd. Not for push under `sim/`: the patch waits for its window.

**(i) faac62e1: the overrun's retard reaches its charge under the baked spark** (combustion.fm, the `sparkAuto` block).
- *What the formula's dilution advance is for:* a part-load charge with burned gas in it burns slowly, so the formula
  lights it earlier, `(1 + 2.5 dx)` in the burn's length and `25 min(dx, 0.3)` for its late lighting, to keep its half
  burned at `kHalfBurn` (best torque).
- *The mend:* a fuelled overrun charge (`CHARGE_OVERRUN`, which exists only while `ecu.overrun.fuel` > 0) takes its
  retard from the spark it would have undiluted. Its two dilution terms are left out for it alone. Every other charge,
  part load's included, is lit as before.
- *The case* (tests/sim/ecu/OverrunSparkTest.cpp, nightly): first.json on G's overrun clip burns in the pipe in every
  lift (at least one bang in each, over 100 J in all). Before: 0, 0, 0 and 0 J, so it fails. After: 21 bangs, 852 J.
  - The charges, measured: lit 9 to 18 deg after the top (before: 0 to 26 before it), 0.5 to 1.8 mg late each.
  - 2.3 kJ to the pipe, 1.46 kJ of it swept by mend (iii)'s term.
- *Its null:*
  - `ecu.overrun.fuel` is 0 on every shipped build, and `CutPattern::next(0)` never fires an overrun charge
    (limiter.fm:33-36).
  - Measured by `[.simhash]` (tee-tests-core, `TEE_SIMHASH_PARTS=1`, every build file under content/builds, parts
    included): the scratch base against the mended tree: **all 167 builds the probe walks hash identically, sound and speed** (the probe printed 167; the folder holds 308 .json files, among them data files and part files it loads as builds; the lead's count of 306 shipped files is not what this probe walks, said so).

**(ii) f5972969: the fuel the dilution's toll leaves no longer vanishes** (charge1.fm `make`, combustion.fm, overrun.fm).
- *Before:* the toll (`cb`, 0.24 at a burned share of 0.6) scaled a charge's heat, but the fuel counted burned was
  `(fuel - unburned) x inCyl` without it. So `(1 - cb)` of that fuel was neither heat nor fuel out. In the balance
  "fuel in = burned in the cylinder + burned in the pipe + out of the tail unburned", it was a term with no home.
- *After:* `make` takes `complete` (cb).
  - A fuelled overrun charge burns `lit x complete` and lets the rest out with its own air, as premixed, late fuel for
    the pipe.
  - Any other charge's outputs (outFuel, outAir, its heat) are as before. Its toll is counted (`Combustion::fuelToll`),
    out of the tail unburned, and not sent to the stores. That keeps the null: a carved bang lights the unmixed store.
  - The tallies: `Combustion::fuelMixed`, `fuelBurned`, `fuelToll`, and `FuelAccount::flushed`.
- *The balance, measured* (a case in the same file, default tier: the V8, both models, the pipe's burn, overrun 0.5 /
  35, three blips and lifts): **mixed 30426 mg = burned 26948 + toll out 1579 + to the pipe 673 + flushed 1223 + held
  2** (within 0.1 %). Before (ii) the toll's 1579 mg, 5.2 % of the fuel, and the overrun charges' own had no home.
- *What it adds over (i)* on first.json's clip: 5.1 kJ to the pipe (2.3), 4.1 kJ of it swept by mend (iii)'s term,
  and 22 bangs, 963 J (21, 852).
- *Its null:* by construction as above. Measured by the same hash, (i) and (ii) together against the base:
  **the same 167, identical**.
- *A source* for the unburned share of a dilute, late charge: **none found.** Heywood (Internal Combustion Engine
  Fundamentals, ch. 11) names partial burning as a hydrocarbon source under heavy dilution and late spark, with no
  number used here. The share is the model's own toll.

**Run on the mended tree:**
- tee-tests-ecu `[ecu]`, all 24 cases, nightly included: 10627 assertions, all pass.
- H9's fuelled overrun under the carved bang: 7 bangs and 18 mg at 0.1, 25 and 73 mg at 0.25. It passes.
- Not run: the whole default tier on the scratch tree. That is for the window, beside the item-15 stage's own.

**(iii) is G's**, after item 17: the two paragraphs sent to G at 22:46 (the pipe's flame past Metghalchi and Keck's fit:
`(1 - 2.1 xb)` is zero at 0.476, and whether a slug that left its cylinder alight needs it).

**For P:** with (i) and (ii) in, a fuelled overrun burns in the pipe on every lift of first.json's clip. The class
values can then be chosen against a sound, once (iii) and L's level at the mouth are read.
