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
