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

## The patch, built (the lead's ruling of 21:34; 10 Dec, 21:44 UTC by `date -u`)

### kappa's second source: looked for, not read

The search took half an hour at most, on public sources only, with nothing of the project in any query.

- **SAE 2022-01-0444** (Xu, Fang, Lou, Zhang, Pan and Yang, "Cold Start Performance and Combustion Characteristics of
  Diesel Engine at Low Temperature and High Altitude", doi 10.4271/2022-01-0444). Only its abstract and conclusion
  could be read.
  - It tested a common-rail turbocharged heavy diesel at 0, 3000 and 4000 m, from 10 down to -20 °C. Its conclusion:
    "When the ambient temperature is below -10°C and the altitude is above 3000m, the engine has obvious cold start
    difficulty or even failure", and "Start failure at an altitude of 4000m and an ambient temperature of -20°C".
  - It states no sea-level limit, so it gives no margin. It is consistent with some 10 K or more at 3000 m.
- **Thermal Science 24 (2020) 51-62, doi 10.2298/TSCI180724316Z** (a low compression ratio diesel's cold start). A
  search engine's summary of it reads a self-start boundary of -20 °C at sea level and 2000 m at 0 °C (compression
  ratio 14), which would be some 20 K at 2000 m. Its page and PDF could not be fetched (403 and 503), so the figure is
  NOT read and is not used.
- **So kappa = 0.4 stands on ONE source** (Qi and Li 2023), as the constant's comment and this page say. If the
  Thermal Science figure is read and holds, it would argue for kappa nearer 1: 20 K at 2000 m is about the full
  Wolfer's 30 K at 3000 m, for a 14:1 engine. kappa between the two would then be some 0.6 to 0.7.

### The files

- `docs/handoffs/patches/d2-item15-c.patch`: (c), A and B, rewritten.
  - 246 lines, sha256 starts 73416061e0aba798. It replaces 157fff36.
  - Its case's window now ends at the catch, at least five blocks read (the integrator's point: the truck caught at
    0.320 s inside a fixed 0.28 s window).
  - Its comments say "1 atm" where they said 101325.
  - The sim's code is the same as measured in section 3 of the item-15 page.
- `docs/handoffs/patches/d2-x085.patch`: X-085, one commit, its own item, after (c), never folded into stage 1.
  - 185 lines, sha256 starts e695392319f7ccff.
- **Applied:** both apply with `git am` after the integrator's four-commit `d-item15-stage1.patch` (793c37ac) on its
  base 3605efe7, cleanly (`git am -3`, checked 21:43).
- **Lint rule 12 on the applied tree** flags four of my lines, each a reference for `scripts/lint-air.allow` (the
  integrator's file, as it said for (c)):
  - combustion.fm:63 and :65: Combustion's guard, its comment and `outside()`, under "Each part's guard".
  - combustion.fm:234: `kStart`'s `101325.0f / outside()`, the start fuel's calibration at 1 atm.
  - engine.fm:396: `comb.lnAir = logf(comb.outside() / 101325.0f)`, X-085's reference, the same build at 1 atm.

### What X-085 is

- **The constant:** `kGateKappa = 0.4f` (combustion.fm), with its source, "judgement", and "ONE source" in its comment.
- **The gate:** in chargeDiesel, the gate's first factor reads `tEq = tTop / (1 - kGateKappa (1.19/4650) tTop lnAir)`.
  `tTop`, `tau`, `dTop` and lateness are untouched.
- **ln r:** `comb.lnAir = logf(outside / 101325)` is written in `airToParts()` beside `comb.pAmb`, the lead's "kept from
  configure (airToParts' hand-off)". airToParts runs at the top of every configure, mechanicsSetup and control16, which
  meets the integrator's one condition for keeping it: never stale for a charge, with or without the stopped-air patch.
- **The comment says:**
  - r from the outside overstates a held boost's deficit; harmless while cranking (no boost there) and while warm;
  - read the outside, not the plenum;
  - the end pressure now enters the gate twice (here and through lateness), so add it nowhere else.
- **For the tests:** `diesel.gateT` (the gate's first factor) and `diesel.tTopLast`.

### The cases and their breaks

AirTest, `[core][engine][air]`, five cases in all:

- **"X-085: a diesel's gate at a stated 70 kPa lights fewer charges than at 101325 for the same top".** The large
  diesel at 258 K, cranking 0.1-0.5 s at both pressures. The top is the same within 8 K, and the gate at 70 kPa must be
  under 0.75 of the sea level's. It needs no start.
  - X-085: top 716.6 against 715.4 K; gate 0.610 against 0.276. Passes.
  - kGateKappa = 0: 0.590 against 0.610. **FAILS at AirTest.cpp:133.**
- **"X-085: the large diesel at a stated 70 kPa and 273 K starts"** (what is safe to assert): 0.885 s with X-085.
  - Without X-085 it passes too (0.704 s); it is the safe assertion, not the break.
- **(c)'s case, with the window at the catch:** 0.999 and 1.000.
  - The fuel put back on the air: 0.692 and 0.721, **FAILS at AirTest.cpp:91** for each build.
  - A alone: the truck at 0.721 **FAILS at AirTest.cpp:91**.
  - (On the trees without X-085, its gate case also fails, at Engine.h:82: its field `comb.diesel.gateT` does not
    exist there.)

**The null:** `[.simhash]` over every shipped build, stage 1 + (c) against stage 1 + (c) + X-085. **167 of 167
IDENTICAL** (the rad/s lines' diff empty; "All tests passed (47429 assertions)"; 21:40:32 UTC).

### The twelve cells against the predictions (kappa 0.4)

Starts out of five draws; the times are in seconds.

| stated air | 101325 Pa | 70 kPa, stage 1 + X-085 (no c) | 70 kPa, (c) + X-085 |
|---|---|---|---|
| 233.15 K | 4 of 5, identical to the bit (pred. 4: right) | 0 (pred. 0: right) | 0 (pred. 0: right) |
| 243 K | 4, identical (right) | 0 (right) | 0 (right) |
| 248 K | 5, identical (right) | 0 (right) | 0 (pred. 0-1: right) |
| 258 K | 5, identical (right) | 1 of 5: 7.20 s (pred. 0-2: right) | 5 of 5 (pred. 2-5: right); 4.08, 1.40, 1.24, 2.34, 2.29 s (pred. "slower, 2-12 s": WRONG on two draws under 2 s) |

### The governed diesels, the V8 truck and the rest at 70 kPa, against their (c) times (the engine's own draw)

| build | 101325 | 70 kPa, (c) | 70 kPa, (c) + X-085 |
|---|---|---|---|
| diesel-20-common-rail | 0.352 | 0.352 | 0.352 |
| pickup-diesel-67-inline-six | 0.459 | 0.448 | 0.448 |
| tractor-15-inline-six | 0.459 | 0.459 | 0.459 |
| diesel-marine-v12 | 0.459 | 0.459 | 0.459 |
| diesel-mechanical-classic | 0.437 | 0.427 | 0.427 |
| diesel-pickup-tuned | 0.384 | 0.395 | 0.395 |
| truck-15l-six, and its bobtail | 0.384 | 0.405 | 0.405 |
| diesel-v8-truck | 0.320 | 0.331 | 0.331 |
| combo/large-diesel, large-diesel-all, x021 | 0.672, 0.544, 0.704 | 0.704, 0.565, 0.747 | the same |
| large-diesel at 300 K | 0.693 | 0.736 | 0.736 (pred. within 0.1 s: right) |
| large-diesel at 273 K | 0.661 | 0.704 | 0.885 (pred. "every draw, slower": slower, right on the one draw) |
| large-diesel at 258 K | 0.981 | 2.059 | 4.085 |

Every shipped diesel at 288-300 K is unchanged by X-085 at 70 kPa (pred. within 0.05 s: right). Their tops are past
the band even at tEq.

### What is safe to assert, and the preset's line with X-085

- **At 70 kPa with (c) + X-085:** 258 K started in five draws of five (1.2-4.1 s), and 248 K in none.
  - The case asserts the start at 273 K, as ruled, with a margin.
  - 258 K would assert today. It is one draw-set from the edge, so it is not asserted.
- **The preset's line:**
  - With (c) alone: "may not start below 248 K at altitude".
  - With X-085: "may not start below 258 K at altitude (70 kPa)": every draw at 248 K failed, every draw at 258 K
    started.
- **Against the source:** the 70 kPa edge is now 15-25 K warmer than the sea level's (whose draws start 4 of 5 even at
  233 K). That is in the range of Qi and Li's 11 K at 3000 m and the unread Thermal Science figure's larger one.

## OPEN QUESTION ON kappa (the lead's ruling of 21:46)

- **kappa = 0.4 stands on one source**, Qi and Li 2023: some 11 K at 3000 m.
- **Thermal Science 24 (2020) 51-62, doi 10.2298/TSCI180724316Z: UNREAD** (D2 at 21:40; the lead at 21:46: the
  publisher's pages 503, the indexes refused).
  - What we were told it says, from a search engine's summary only: a 14:1 diesel self-starts to -20 °C at sea level
    and up to 2000 m at 0 °C, some 20 K at 2000 m.
  - If that holds: kappa near 1 on it alone (Wolfer whole gives some 30 K at 3000 m), and some 0.6 to 0.7 between it and
    Qi and Li.
- **SAE 2022-01-0444 (Xu et al., abstract and conclusion read)** stays cited as consistent: difficulty below -10 °C
  above 3000 m, failure at 4000 m and -20 °C. It states no sea-level limit, so it gives no margin.
- **One constant, kGateKappa.** It is revisited the day either paper is read, by whoever reads it, with the twelve cells
  rerun (five draws each: 233.15, 243, 248 and 258 K; 101325 Pa, 70 kPa without (c), 70 kPa with (c)).

## Amended (the lead's ruling of 21:47, the integrator's view): ln r computed a charge, no stored value

- **The change.** `comb.lnAir` and its line in `airToParts()` are gone. chargeDiesel computes
  `const float lnAir = logf(outside() / 101325.0f)` where it reads it, once a charge (20 to 100 a second). It is exactly
  0 at 101325, as before, and the same float as the stored value off it.
- **Why.** A second stored value has to be kept in step with pAmb by hand, and the integrator's schema-walking case
  does not see it. The comment's three sentences are kept: the boost simplification, the outside and not the plenum,
  and the end pressure entering the gate twice already, so add it nowhere else.
- **The file:** `docs/handoffs/patches/d2-x085.patch`, now 165 lines, sha256 starts 7e65e8c82c92384b. It replaces
  e6953923. It applies after `d-item15-stage1.patch` (793c37ac) and `d2-item15-c.patch` (73416061) on 3605efe7
  (21:50).
- **Measured again (21:47-21:50 UTC):**
  - `[air]`: all five cases pass, 1046 assertions. The same figures as before: the gate 0.610 against 0.276 at the same
    top, 716.6 against 715.4 K; the 273 K start 0.885 s; (c) 1.008 and 1.000.
  - The kappa-0 break still **FAILS at AirTest.cpp:133** (0.590 against 0.610).
  - `[.simhash]` against stage 1 + (c): **167 of 167 IDENTICAL** (21:50:48).
  - No case or null moved, so the twelve cells' counts are not rerun.
- **Lint rule 12 on the applied tree now flags four lines:**
  - combustion.fm:63 and :65: (c)'s guard, its comment and `outside()`;
  - combustion.fm:233: (c)'s `kStart`;
  - combustion.fm:292: X-085's `logf(outside() / 101325.0f)`.
  - engine.fm no longer appears.

## On the rebuilt stage-1 file (the lead's 21:56; 22:05 UTC by `date -u`)

- **The base.** `d2-x085.patch` is rebased onto the integrator's nine-commit `d-item15-stage1.patch` (sha256 18deaa43)
  on 3605efe7. It is now 165 lines, sha256 starts 2e112211c911434e, and replaces 7e65e8c8.
  - The sim's lines are unchanged.
  - The one conflict was the end of AirTest.cpp, where both append cases. Both are kept.
- **Built there and run (21:58-22:05 UTC):**
  - `[air]`: 7 cases, 1425 assertions, all pass. The figures are the same: the gate 0.610 against 0.276 at tops of
    716.6 and 715.4 K; the 273 K start in 0.885 s; (c) 1.008 and 1.000.
  - `[.simhash]` over every shipped build, the nine against the nine + X-085: **167 of 167 IDENTICAL** (both "All
    tests passed (47429 assertions)").
- **Lint rule 12 on the nine + X-085: one line,** combustion.fm:292, `const float lnAir = logf(outside() /
  101325.0f);`. Reason: "X-085's reference: the gate's ratio to 1 atm". The allow file is the integrator's: asked at
  21:58 whether it gives the line for this commit or adds a tenth.
- **Found in the nine** (reported to the lead and the integrator at 21:58): commits 6 and 7 are the FIRST (c),
  157fff36, not the refreshed 73416061.
  - The sim's code is identical.
  - The case keeps the truck's fixed 0.28 s window with "cranking throughout".
  - Three comments say 101325, hence six allow lines, not three.

## On the ten-commit stage-1 file (the integrator's 22:01; 22:14 UTC by `date -u`)

- **The base.** The integrator's file now holds the refreshed (c) (73416061) as commits 6 and 7, and a tenth commit:
  `d-item15-stage1.patch`, sha256 00ec13bc84e22824, tree 779c2716. My 21:58 finding is answered by it.
- **`d2-x085.patch` is rebased onto it:** 188 lines, sha256 starts **8bff9bc5917aa955**. It replaces 2e112211.
  - It applies with `git am` after the ten on 3605efe7, with no conflict.
  - It carries its own allow line, as the integrator asked, in `scripts/lint-air.allow` under "# References and
    calibrations": `const float lnAir = logf(outside() / 101325.0f);   // (ln r, a charge's; 0 at the default,
    exactly)`. The heading's reason gains "; X-085: the diesel's ignition gate's ratio of the outside to 1 atm (Wolfer's
    equal delay; exactly 0 at the default)". (The lint matches the line's trimmed text: edit both together.)
  - `scripts/lint.sh`: ok.
- **Built in that tree and run (22:06-22:14 UTC):**
  - `[air]`: 8 cases, 1623 assertions, all pass, the same figures.
  - `[.simhash]`, the ten against the ten + X-085: **167 of 167 IDENTICAL**.
  - kGateKappa = 0: **FAILS at AirTest.cpp:243** (0.590 against 0.610). The line moved with the ten's appended cases.

## On the eleven-commit stage-1 file (the integrator's, 7f3eeb74; 23:19 UTC by `date -u`)

- **The base.** The integrator's eleventh commit ("combustion: the reference walls' share reads the load over the
  outside") takes the `q` line out of `scripts/lint-air.allow`'s "References and calibrations".
- **The conflict:** `d2-x085.patch` met it in that file only, where both sides touch the heading's block.
  - Resolved: the eleven's heading, with X-085's reason appended as before, and without the `q` line the eleventh
    removed.
  - X-085's own allow line is unchanged. lint ok.
- **`d2-x085.patch` MOVED:** 188 lines, sha256 starts **e48796f8d35d96d9**. It replaces 8bff9bc5 and applies with
  `git am` after the eleven on 3605efe7.
- **Built in that tree and run (23:15-23:19):**
  - `[air]`: 9 cases, 2769 assertions, all pass. The same X-085 figures: the gate 0.610 against 0.276 at tops of 716.6
    and 715.4 K; the 273 K start in 0.885 s.
  - `[.simhash]`, the eleven against the eleven + X-085: **167 of 167 IDENTICAL**.
  - The kappa-0 break's line is now AirTest.cpp:305 (the eleven's cases before it).
