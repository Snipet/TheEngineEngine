# Item 15: my read of D2's (c), and a design note on the diesel's ignition gate (D, the integrator; 10 Dec, 21:31 UTC by `date -u`)

## 1. The read of docs/handoffs/patches/d2-item15-c.patch

The patch is the lead's file (sha256 starts 157fff36d2d965d0). I applied it with `git am` on my stage-1 series
(b21961f8), and both commits applied cleanly.

**The sites.**
- **A: `chargeDiesel`'s `kStart`** (combustion.fm, after the lever's phi).
  - At 101325, `101325.0f / outside()` is exactly 1, so `kStart` is exactly 1.0f.
  - `phiIn = phi`, and `fminf(phiIn, fmaxf(phi, 1.0f))` returns `phi`. So every expression after it sees today's float.
  - The default is bit-identical by construction.
  - `sinceStart` is 0 while the ECU cranks (ecu.fm:267, `state == 1 ? 0 : ...`). So `kStart` holds its full ratio
    through a long crank and fades only over the second after the catch, as the comment says. I checked this, because a
    clock from the key would have faded it during the crank.
- **B: `phiMetered`'s cap times `kStart`.** It's the metered pump's one air-relative limit, and the only one.
- **Are A and B the right two places, and the only two?** For the start's fuel, yes.
  - A cranking diesel's fuel reaches chargeDiesel as its lever, whichever of the ECU or heavy.fm's start fuel
    (heavy.fm:306, `0.45 x exp(-sinceStart)`) set it.
  - The lever becomes a ratio of the air at one line, `phi = f1 ? phiAt(lever) : 0.75 lever`, which A scales.
  - The metered pump's fuel is a mass (rack x fuelFull), and air enters it only through the compensator's cap, which B
    scales.
  - I found no third place where a cranking diesel's fuel is set as a ratio of the air: chargeDiesel's other uses of
    `air` are the heat (`q = air phi ...`), which must stay a ratio, and the dilution.
  - heavy.fm's start quantity (`fuelFull` at :209) is already a mass and stays the pump's calibration.
- **comb.pAmb's hand-off order: right.**
  - `airToParts()` runs at the top of `configure()`, `mechanicsSetup()` and every `control16()`, so a charge after any of
    those reads the handed value, and every charge comes after at least one.
  - At a configure, the hand-off precedes the cylinders' reset.
  - The new line sits with the other parts' in airToParts; order inside it doesn't matter, as each line only stores.
  - My schema-walking case (section 3) reads `comb.pAmb` with every other pAmb, so the hand-written list in the
    hand-off case no longer has to carry it.

**Measured on the applied tree** (`[air]` built from the patch's AirTest.cpp, `TEE_CORE_SIM` to a frozen copy):
- D2's case passes. Large diesel, 93.11 mg a stroke at 101325 against 93.02 mg at 70000 (0.999). V8 truck, 119.8
  against 119.8 mg (1.000).
- The null over all 306 builds, (c) against stage 1 alone: RUNNING at this commit; its result comes in the next one.

**Two things the patch needs before it lands:**
1. **Lint rule 12 fails on it**, at six new lines of combustion.fm: the guard and its comment (:54, :56), three comment
   lines (:217, :219, :220), and `kStart`'s `101325.0f / outside()` (:224).
   - None of them is wrong. The ratio is the start fuel's calibration at one atmosphere, a reference.
   - They need naming in scripts/lint-air.allow under their reasons: the guard under "Each part's guard", the comments
     under "Words", and :224 under the references.
   - In the combined file this is one commit of mine after D2's two (scripts/ is mine). D2 is told.
2. **The V8 truck's window in the case is tight.**
   - `Crank{"diesel-v8-truck", 0.28}` REQUIREs cranking throughout to 0.28 s. The truck catches at 0.320 s (warm,
     70 kPa: 0.363 s).
   - A later change that starts it 40 ms sooner fails the case on its REQUIRE, not on the fuel.
   - Not wrong today. To say in the case's comment, or read from the catch: a window that ends at the first block
     with state 2.

## 2. A design note on the ignition gate (the lead's question; D2's section 3; NOT code)

**What it reads today** (combustion.fm, chargeDiesel, after the delay):
- `pIgn = clamp((tTop - 680) / 60) x clamp((20 - late) / 10)`.
- The first factor reads only the end temperature, `tTop`, the charge squeezed to the top plus the glow.
- The end pressure enters only through `late`: the Wolfer delay that runs past the top, which takes from the gate only
  past 10 degrees.
- So at 70 kPa the gate opens at the same 680-740 K as at sea level. That's a calibration of one atmosphere, the same
  class as the reference combustion's load axis.

**What a real engine's limit reads:** the end temperature AND the end pressure, both of which the autoignition delay
depends on (D2's source names both; Wolfer's correlation, already in the code, is the measure of it). Held at the same
delay, `4650 / T` must rise by `1.19 ln(p_ref / p)`:

| outside over 101325 | the gate's threshold (680 K at sea level) | the charge must be warmer by | at the preset's 233.15 K |
|---|---|---|---|
| 0.691 (about 3000 m) | 726.7 K (+46.7) | x1.069 | 249.2 K |
| 0.620 (about 4000 m) | 741.7 K (+61.7) | x1.091 | 254.3 K |
| 0.500 | 773.3 K (+93.3) | x1.137 | 265.1 K |

D2's source puts 4000 m at -25 C as hard as -40 C on the plain: about 15 K. Wolfer gives about 21 K at 4000 m. It's
the same order, from a correlation already in the code, with no new constant.

**Two forms, in order of preference:**
- **(i) The gate on the delay itself.** The charge lights when the delay at the top (`dTop`, degrees, already computed from
  `pTop` and `tTop`) is under a limit. The limit is chosen so that at sea level the gate opens where it does now:
  `dTop` at 680 K and the engine's own sea-level `pTop`.
  - It's the physical form: one criterion, pressure and temperature together.
  - It is NOT bit-identical at the default: `dTop`'s value at the threshold depends on each engine's `pTop`, so every
    diesel's sea-level cold start moves a little, through which charges light while cranking.
  - That's a bake of its own, and D2's start tests and the diesel combo rows re-read.
- **(ii) The threshold shifted by the outside's ratio only.** `680 + dT(r)`, with `dT` from the table's relation and
  exactly 0 at r = 1 (written as a term that is 0.0f when `outside() == 101325`). The 740 K top end shifts the same.
  - Bit-identical at the default, by construction.
  - It moves only builds at a stated air, which is stage 1's promise.
  - It's an approximation: it reads the outside, not the charge's own end pressure, so it misses a boosted diesel
    cranking with a spun-up turbine (none does at a cold crank).

**Where:** combustion.fm, the two clamps of `pIgn` (core: mine to write, H's path through N1 to read).
- What it would move under (ii): only diesels at a stated air off 101325, which start later or not at all.
- With (c) applied, -40 C at 70 kPa would go from 2 of 5 draws to none, and 248 K from every draw to near the edge (to
  measure, five draws a temperature, as D2's scatter).
- Under (i): also every diesel's sea-level cold start, slightly.

**My view:**
- (ii) for stage 1's window, if the lead wants the gate at all before stage 2. It keeps the null, and it's the same
  shape as stage 1 (the outside replacing a literal 1 atm).
- (i) belongs with the reference combustion's load axis, the other one-atmosphere calibration (the lead's 21:00 point 5,
  N1 holding H's paths). Both are calibrations of the reference's combustion to its own pressure, and they want one
  read and one bake together.
- Neither is in stage 1 (the lead: stage 1 does not grow). D2's view is D2's to add.

## 3. My view on D2's X-085 form (docs/handoffs/d2-x085-gate.md, 4e199521; the lead's three questions, 21:34)

The lead accepted D2's form, `tEq = tTop / (1 - kappa (1.19/4650) tTop ln r)` with r = outside()/101325, kappa = 0.4. It
is the same physics as my section 2's (ii), written on the charge's own temperature rather than as a shifted
threshold, and it is exact at 101325 by the same argument. I would land D2's form, not mine.

**Is the gate's first factor the only place the end pressure should enter?**
- Yes, for the gate. The delay itself (`tau`, `dTop`) and the lateness factor already take the charge's own end
  pressure through Wolfer's p^-1.19, and they must stay as they are.
- The two then overlap: a charge squeezed to a lower pressure is penalised once by `late` (only past 10 degrees, which
  while cranking it seldom reaches: 2-6 degrees at 70 kPa, D2's figure) and once by `tEq`.
- That overlap is a reason kappa below 1 is defensible beyond fitting the source. Say it in the code's comment, so the
  next reader doesn't add the pressure a third time.
- Nothing else in chargeDiesel should read `r`. The heat (`q`) is a ratio of the air and must stay one; the start's fuel
  is (c)'s.

**Does ln r belong in airToParts' hand-off with comb.pAmb?**
- No. Compute it where it's read, from `outside()`, once a charge: one `logf` at intake closing, some 20 to 100 a second.
- A second stored value (`comb.lnR`) is a second source of truth that has to be kept in step with pAmb, and my
  schema-walking case would not see it go stale (it isn't named pAmb).
- If it is cached anyway, it must be written in `airToParts()` itself, beside `comb.pAmb`, never anywhere else. That is
  the only place that runs at every configure, every mechanicsSetup and every control16.

**Is "kept from configure" wrong in the core's order of calls?**
- **Yes. Don't keep it from configure.**
- **Written while running:** no configure follows a pressure written while running. airToParts hands the new pressure
  at the next control16, but a value kept from configure keeps the old one until the next layout change or stop.
- **Written while stopped:** with my stopped-air patch, `dialsMoved()` counts the pressure, so a configure follows and
  the value would be fresh. WITHOUT that patch (which lands with X-045's line, after stage 1), a stopped write takes no
  configure until something else moves. The key itself configures only on `dialsMoved()` (`keyDown`, engine.fm).
- So **the first cranking charges, exactly the ones the gate decides, would read the old `ln r`**, which is the
  wrong one in the case this item is about.
- Computed per charge from `outside()`, it is right in every order:
  - airToParts runs at the top of every control16, so pAmb is current before any charge that follows;
  - X-085 then doesn't depend on whether the stopped-air patch has landed.

**One more for the note:** the boosted-diesel simplification (r from the outside overstates the deficit when a turbine
holds the sea level's end pressure) is harmless while cranking, where no shaft has spun up. It is worth one line in the
comment, so nobody "fixes" it by reading the plenum. The plenum at intake closing differs from the same build's at 1 atm
for reasons other than the air.
