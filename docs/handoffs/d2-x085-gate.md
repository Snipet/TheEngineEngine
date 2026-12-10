# X-085: a diesel's light/no-light gate reads the end temperature alone (D2's design note; 10 Dec, 21:32 UTC by `date -u`)

This note is docs only: no code and no patch until the lead rules on it. The integrator adds its view. The finding and
its measures are in docs/handoffs/d2-item15-large-diesel.md, section 3. Item 15 stage 1 does not grow with this.

## The finding

- **The gate.** `Combustion::chargeDiesel` (sim/combustion/combustion.fm) decides whether a charge lights at all:
  `pIgn = clamp((tTop - 680) / 60) x clamp((20 - late) / 10)`.
  - `tTop` is the charge squeezed to the top, with the cold's and cranking's losses and the glow.
  - The pressure enters only through `late`: Wolfer's delay at the top's pressure, and only once it runs past 10
    degrees after the top. While cranking, late reads 2-6 degrees at 70 kPa, so the pressure takes nothing.
- **The symptom.** With item 15 and (c), the model's altitude penalty is smaller than the source's:
  - 248 K starts every draw at 70 kPa, and -40 °C at 70 kPa starts in 2 of 5 draws.
  - Qi and Li (E3S Web of Conferences 441, 02001, 2023, doi 10.1051/e3sconf/202344102001) put 4000 m at -25 °C as hard
    as -40 °C at sea level. That is some 11 K at 3000 m by a straight line (judgement).
- **Measured on the stage-1 tree** (an instrumented copy, 0.5 s into the crank, one charge read), the top's temperature
  hardly moves with the outside; only its pressure does:

  | stated air | top at 101325 Pa | top at 70000 Pa | pIgn (both) |
  |---|---|---|---|
  | 233.15 K | 695.2 K, 35.9 atm | 695.1 K, 25.0 atm | 0.25 |
  | 243 K | 699.0 K, 36.4 atm | 698.4 K, 25.2 atm | 0.32 / 0.31 |
  | 248 K | 700.7 K, 36.5 atm | 700.6 K, 25.3 atm | 0.34 |
  | 258 K | 721.5 K, 37.5 atm | 718.4 K, 25.5 atm | 0.69 / 0.64 |
  | 273 K | 755.6 K, 38.3 atm | 751.9 K, 26.0 atm | 1.00 |
  | 300 K | 809.4 K, 38.1 atm | 805.7 K, 25.9 atm | 1.00 |

## What the gate would read: the end temperature at the delay it would have at the reference's end pressure

- **The argument.** The band of 680 to 740 K is a delay limit set at the end pressure a build reaches at 1 atm (its
  comment: "a 17:1 diesel some -20 F hard"). A charge squeezed to a lower pressure lights later at the same
  temperature. So the gate should read the temperature that gives the same delay at the reference's pressure.
- **The source and form.** Wolfer's correlation, already the model's delay: tau = 0.44 p^-1.19 exp(4650 / T). Equal
  delay at the pressure ratio r gives
  `tEq = tTop / (1 - kappa x (1.19 / 4650) x tTop x ln r)`, and the gate reads `tEq` in place of `tTop`.
  - r < 1 gives tEq < tTop.
  - kappa = 1 is Wolfer's whole pressure dependence.
- **The reference: what this build reaches at 1 atm, not an absolute.** The cylinder fills from the outside, so the
  end pressure the same build reaches at the same moment at 1 atm is `pTop x 101325 / outside`. Hence
  `r = outside() / 101325`.
  - It uses `comb.pAmb`, the member (c) gives Combustion. So X-085 sits after (c).
  - It is a constant, `ln r`, read once a charge (or once a configure).
- **Where.** One line in chargeDiesel, the gate's: `pIgn`'s first factor reads `tEq`. `tTop` itself, the delay
  (`tau`, `dTop`), lateness and everything else are untouched.
- **At 101325 it moves NOTHING.** `r = 101325.0f / 101325.0f = 1.0f`, `logf(1.0f) = 0.0f` exactly, the denominator is
  `1.0f`, and `tTop / 1.0f = tTop`: the same float. The null to show it is `[.simhash]` over every shipped build, 167
  identical. No branch is needed.
- **What it costs.**
  - Nothing a sample: the gate runs once a charge, at intake closing (a cylinder's once a cycle, some 20 to 100 a
    second on a six).
  - A charge: one logf (or none, if `ln r` is kept from configure), two multiplies, a subtract and a divide.
- **Running engines.** The gate matters while cranking and cold. Warm and running, tTop is 850 K and more, so even
  kappa = 1's 50 K leaves pIgn at 1.
  - A turbo holding its boost at altitude reaches nearly the sea level's end pressure. There, r from the outside
    overstates the deficit. That is harmless while tTop is far above the band, and it is the form's one simplification
    (an alternative reads r from the intake's pressure at closing, against the same build's at 1 atm, which no tree
    holds without a second run).

## kappa: Wolfer whole, or a share of it

The two forms, read on the measured table above (70 kPa; tEq and pIgn):

| top at 70 kPa | kappa = 1 | kappa = 0.4 |
|---|---|---|
| 695.1 K (233 K) | 652.2 K, 0.00 | 677.3 K, 0.00 |
| 698.4 K (243 K) | 655.1 K, 0.00 | 680.4 K, 0.01 |
| 700.6 K (248 K) | 657.0 K, 0.00 | 682.5 K, 0.04 |
| 718.4 K (258 K) | 672.7 K, 0.00 | 699.4 K, 0.32 |
| 751.9 K (273 K) | 701.9 K, 0.37 | 731.1 K, 0.85 |
| 805.7 K (300 K) | 748.6 K, 1.00 | 781.9 K, 1.00 |

- **kappa = 1** (Wolfer's correlation alone, no new figure).
  - The 70 kPa edge moves to 273 K, where pIgn is 0.37, like the sea level's 243 K. That is some 30 K of outside
    temperature, about three times the source's 11 K.
  - Wolfer's is a bomb's delay, and the gate is a lumped "does it light". Every classic correlation (Wolfer's, Watson's
    exp(2100/T), Hardenberg and Hase's) gives a shift as large or larger, because the band holds the wall's and the
    crank's losses as well as the delay.
- **kappa = 0.4** (judgement, aimed at the source).
  - The 70 kPa edge moves to about 258 K, where pIgn is 0.32, like the sea level's 243 K. That is some 15 K, against
    the source's 11 K.
  - Its figure stands on one review's sentence, which itself cites others.
- **My recommendation: kappa = 0.4.** Its form is Wolfer's, and its size is from the only source we have for a real
  engine's margin. kappa = 1 would make an engine that starts at sea level at -25 °C need 0 °C at 3000 m, which no
  source we hold supports. kappa is one named constant, stated with its source, for the window to rule.

## Predictions for the scatter's twelve cells, with X-085 at kappa = 0.4 (written before any run)

The same five noise draws as section 3 of the item-15 page (the engine's own, then noise.rs 987654321, 13579, 24680,
1122334); a 15 s window. The cell is starts of 5. The measured values today (without X-085) are in brackets.

| stated air | 101325 Pa | 70000 Pa, stage 1 + X-085 (no c) | 70000 Pa, stage 1 + (c) + X-085 |
|---|---|---|---|
| 233.15 K | 4 of 5, the same five times to the bit (4) | 0 of 5 (0) | 0 of 5 (2) |
| 243 K | 4 of 5, to the bit (4) | 0 of 5 (0) | 0 of 5 (3) |
| 248 K | 5 of 5, to the bit (5) | 0 of 5 (0) | 0-1 of 5 (5) |
| 258 K | 5 of 5, to the bit (5) | 0-2 of 5 (5) | 2-5 of 5 (5), slower: 2-12 s |

- **At kappa = 1:** every 70 kPa cell at 258 K and below reads 0 of 5 in both columns.
- **The null:** 167 of 167 identical at 101325.
- **The large diesel at 300 K, 70 kPa, with (c):** unchanged in kind, within 0.1 s of today's 0.736 s (pIgn stays 1).
  At 273 K a start in every draw but slower than today's 0.704 s.
- **The other shipped diesels** (288-300 K stated, tops of 800 K and more while cranking): unchanged at 70 kPa to
  within 0.05 s of their item-15 (c) times, and identical at 101325.
- **What a probe could then assert at 70 kPa** (if these hold): a start at 273 K and above. Below that, nothing.

## The preset's line, reworded (the lead's ruling 2, 21:31)

The large-diesel preset's -40 °C start at 70 kPa:

- **Stage 1:** "does not start, and should not".
- **When (c) lands:** "may not start below 248 K at altitude" (2 of 5 draws at 233 K and 3 of 5 at 243 K).
- **If X-085 lands as predicted:** the edge moves to about 258 K.
