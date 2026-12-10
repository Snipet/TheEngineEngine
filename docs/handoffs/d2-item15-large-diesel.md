# Item 15: the large diesel at 70 kPa, and the cranking fuel as a mass (D2; 10 Dec, by `date -u`)

This page sits beside the integrator's (docs/handoffs/d-item15-stage1.md). It covers the finding that page left open:
"the large diesel does not start at 70 kPa". Everything here was read on b03aae5d with
`docs/handoffs/patches/d-item15-stage1.patch` applied (sim c9681433 plus stage 1). Nothing under sim/ is pushed.

## 1. The finding read: verdict (a), the lead's ruling of 21:19

**No site of stage 1 is wrong for a diesel. The engine as built would not start there, and a real one would not either.**

- **The build states -40 °C.** `content/builds/large-diesel.json` states its air at 233.15 K, -40 °C (the reference's
  preset, converted). The V8 truck states 300 K. The build stays as it is.
- **heavy.fm is not involved.** The large diesel states no governor (hd.on 0), so its start is the core's
  `Combustion::chargeDiesel` (sim/combustion/combustion.fm:192). The cylinders reach 550 rpm on the reference's ECU.
- **The gate reads only the temperature.** "Whether it lights at all" reads the charge's temperature at the top: none
  under 680 K, all at 740 K. The cylinder's pressure does not enter it.
  - At -40 °C, with the cranking glow (+200 K), the top reads 692-705 K at both pressures: 701.7 K at 101325 Pa and
    697.7 K at 70000 Pa, 1.8 s in. So 20-40 % of the charges light, at either pressure.
  - Lateness (Wolfer's delay, p^-1.19) grows, 3.8 degrees against 1.8, but it takes from the gate only past 10. It is
    not the cause.
- **What changes is the heat of each lit charge.** The reference's cranking fuel is an equivalence ratio of the air
  (0.75 x lever, lever 0.62), so it falls with the air: 2460 J against 3600 J a lit charge. Friction and the starter do
  not fall with it. The crank hangs at 180-280 rpm, 14 charges lit of 43 by 3.9 s (32 of 64 at 101325 Pa), and never
  makes 550 rpm.
- **The sea-level start at -40 °C is itself a draw of the noise.**

  | stated air | 101325 Pa | 70000 Pa |
  |---|---|---|
  | 223 K | 6.8 s | does not start in 15 s |
  | 228 K | does not start in 15 s | does not start |
  | 233.15 K (the build's) | 3.5 s | does not start, and should not |
  | 238 K | 11.0 s | does not start |
  | 243 K | 11.7 s | does not start |
  | 248 K | 2.3 s | does not start |
  | 258 K | 1.0 s | 1.8 s |
  | 273 K | 0.66 s | 1.06 s |
  | 300 K | 0.69 s | 1.11 s |

  (Stage 1's tree, the engine's one noise seed, a 15 s window; `[.item15start]`'s measure, a local probe reading each
  charge. The tree without stage 1 gives the same start at both pressures, as it should.)
- **A real engine's margin.** Qi and Li, "The Influence of Plateau Environment on Diesel Engine Starting Process",
  E3S Web of Conferences 441, 02001 (2023), doi 10.1051/e3sconf/202344102001, a review citing its refs 1-3: "when the
  diesel engine starts at an altitude of 4000 m and an ambient temperature of -25 °C, its starting difficulty is
  equivalent to the starting condition at -40 °C in plain areas".
  - That is some 15 K at 4000 m, so some 11 K at 3000 m (70 kPa) by a straight line (judgement).
  - So -40 °C at 3000 m is like some -51 °C at sea level. That is past where a 17.5:1 diesel starts unaided.
  - The model's shift is some 15-30 K: the same sign, somewhat larger, from a sea-level edge that is itself noisy.
- **What the V8 truck has that the large one lacks: its stated air.** At 300 K its top reads 816-823 K and every charge
  lights. The compression ratio is no factor (17.3 against 17.5).
- **To start it, a person would** give it warmer air (a block heater, a warm shed), or the aid the model does not have
  beyond its cranking glow: an intake grid heater or ether.
- **For the probe.** `[.item15start]` reads the large diesel at 70 kPa at a stated 300 K and 258 K. The -40 °C start at
  70 kPa stays in the table as "does not start, and should not".

## 2. (c): the cranking fuel as a mass (the lead's ruling of 21:19: yes, a patch file on the integrator's)

- **Why.** A pump's start quantity is a stroke, a mass: the same reason heavy.fm:209, the pump's full fuel, keeps
  101325. An engine that starts leaner the higher it is cranked is the 1-atmosphere calibration item 15 exists to
  remove.
- **Where the fuel falls with the air while cranking.** It does so on two paths:
  - **A, the reference's lever** (no governor stated): the fuel is `0.75 x lever` of the air. The builds are
    large-diesel, combo/large-diesel, combo/pack/large-diesel-all and combo/findings/x021-diesel-boost-vehicle.
  - **B, card D2's metered pump** (a governor stated): the fuel is already a mass (`rack x fuelFull`). But the boost
    compensator caps it at `afcPhi` of the air there. On the V8 truck at 70 kPa it takes 0.72 of the start's fuel
    (capShare 0.724; 1.0 at 101325). A pump's start quantity is apart from its full-load limit and above it (Bosch,
    the start quantity, as heavy.fm's comment at :210 already reads). B is the same rule on the other path, and the
    lead may take A alone.
- **The rule.** One factor, `kStart = 1 + (101325 / outside - 1) x exp(-sinceStart / 1 s)`:
  - 1 at 101325, so the float is untouched there (x * 1.0f and 101325.0f / 101325.0f are exact);
  - the air's ratio while cranking (sinceStart is 0 then), fading over the second after the catch as the reference's
    own start fuel does.
  - On A, the fuel's equivalence ratio is multiplied by kStart, and the burn of it levels off at 1, never below what it
    was.
  - On B, the compensator's cap is multiplied by kStart.

### Predictions, written before any measure (21:17 UTC)

Stage 1 alone against stage 1 + (c), each at 70000 Pa unless said:

| | stage 1 | predicted with (c) |
|---|---|---|
| large diesel, 300 K | 1.11 s | 0.70-0.95 s (near its sea-level 0.69) |
| large diesel, 273 K | 1.06 s | 0.68-0.95 s |
| large diesel, 258 K | 1.8 s | 0.9-1.5 s |
| large diesel, 248 K | does not start | starts, 2-12 s, the noise's |
| large diesel, 243 K | does not start | starts in some of five draws, not all |
| large diesel, 233.15 K | does not start | does not start in any of five draws (the gate, not the fuel) |
| V8 truck (300 K) | 0.363 s | 0.30-0.35 s (sea level 0.320; every charge already lights, B gives back its heat) |
| the other governed diesels (288-300 K: the three archetypes, pickup-tuned, mechanical classic, marine, truck-15l-six and its bobtail) | to be measured | each no later than under stage 1, within 0.1 s of its own sea-level start |
| combo/large-diesel, large-diesel-all, x021 (293 K, path A) | to be measured | each within 0.15 s of its own sea-level start |
| the null at 101325, `[.simhash]` over every shipped build | | 167 of 167 identical |

The scatter (the lead's item 4), five noise draws a temperature at both pressures:

| | 101325 Pa | 70000 Pa, stage 1 | 70000 Pa, with (c) |
|---|---|---|---|
| 233.15 K | 2-4 of 5 start | 0 of 5 | 0 of 5 |
| 243 K | 2-4 of 5 | 0 of 5 | 1-4 of 5 |
| 248 K | 3-5 of 5 | 0 of 5 | 2-5 of 5 |
| 258 K | 5 of 5 | 5 of 5 | 5 of 5 |

The measures follow in section 3.
