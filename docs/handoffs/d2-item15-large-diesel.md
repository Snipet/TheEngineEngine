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
  | 233.15 K (the build's) | 3.5 s | does not start (stage 1); with (c), may not start (2 of 5 draws) |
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
  70 kPa stays in the table:
  - **Stage 1:** "does not start, and should not".
  - **When (c) lands:** "may not start below 248 K at altitude" (the lead's ruling, 21:31). With X-085 after it, "may
    not start below 258 K at altitude (70 kPa)", as measured (docs/handoffs/d2-x085-gate.md). The -40 °C start then
    starts in 2 of 5 draws, the symptom of X-085 (docs/handoffs/d2-x085-gate.md). No case asserts a start below
    248 K at either pressure.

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

## 3. The measures (21:20-21:27 UTC), and the patch file

- **The patch:** `docs/handoffs/patches/d2-item15-c.patch`, two commits (git format-patch), 244 lines, sha256 starts
  157fff36d2d965d0.
  - **Base:** the integrator's `d-item15-stage1.patch` applied at b03aae5d. It applies cleanly on top
    (`git apply --check`). Apply with `git am` after the integrator's.
  - **A** (sim/combustion/combustion.fm, sim/engine.fm, tests/sim/core/AirTest.cpp): kStart on the reference's lever.
    Combustion holds `pAmb`, handed in `airToParts()`. `comb.pAmb` joins AirTest's hand-off list.
  - **B** (sim/combustion/diesel.fm, combustion.fm, AirTest.cpp): the metered pump's compensator cap times kStart.
    Take A alone by leaving B out.
- **The case:** AirTest.cpp, "item 15: a diesel's fuel while it cranks is a mass, the same at a stated 70 kPa"
  (`[core][engine][air]`). It reads each build's fuel a stroke (`comb.diesel.fuelLast`, what was injected), averaged
  each 512 samples from 0.1 s while it cranks at both pressures, and requires a ratio of 0.93 to 1.07.

  | tree | large-diesel (path A) | diesel-v8-truck (path B) |
  |---|---|---|
  | A + B | 93.11 / 93.02 mg, 0.999: passes | 119.8 / 119.8 mg, 1.000: passes |
  | A alone | 0.999: passes | 85.82 mg, 0.717: FAILS (AirTest.cpp:88) |
  | the fuel put back on the air (kStart = 1) | 64.44 mg, 0.692: FAILS (AirTest.cpp:88) | (fails the same) |

- **The null:** `[.simhash]` over every shipped build. Stage 1 (git archive of the integrator's patch) against stage
  1 + A + B, one tee-tests-core binary: **167 of 167 IDENTICAL** (the diff of the rad/s lines empty; both "All tests
  passed (47429 assertions)"; 21:26:52 UTC).

### The predictions against the measures (the engine's own noise draw; 15 s window)

| | stage 1, 70 kPa | predicted with (c) | measured with (c) | |
|---|---|---|---|---|
| large diesel, 300 K | 1.109 s | 0.70-0.95 s | 0.736 s (sea level 0.693) | right |
| large diesel, 273 K | 1.056 s | 0.68-0.95 s | 0.704 s (0.661) | right |
| large diesel, 258 K | 1.781 s | 0.9-1.5 s | 2.059 s (0.981) | WRONG on this draw (the five draws: 2.06, 0.89, 1.04, 0.80, 1.03; four in the range) |
| large diesel, 248 K | does not start | starts, 2-12 s | 4.277 s (2.315) | right |
| large diesel, 243 K | does not start | starts in some of five, not all | 3 of 5 (below) | right |
| large diesel, 233.15 K | does not start | 0 of 5 | **2 of 5** (below) | **WRONG** |
| V8 truck | 0.363 s | 0.30-0.35 s | 0.331 s (0.320) | right |
| diesel-20-common-rail | 0.373 s | no later than stage 1; within 0.1 s of sea level | 0.352 s (0.352) | right |
| pickup-diesel-67-inline-six | 0.480 s | the same | 0.448 s (0.459) | right |
| tractor-15-inline-six | 0.491 s | the same | 0.459 s (0.459) | right |
| diesel-marine-v12 | 0.501 s | the same | 0.459 s (0.459) | right |
| diesel-mechanical-classic | 0.437 s | the same | 0.427 s (0.437) | right |
| diesel-pickup-tuned | 0.395 s | the same | 0.395 s (0.384) | right (unchanged: neither cap bound) |
| truck-15l-six, and its bobtail | 0.427 s | the same | 0.405 s (0.384) | right |
| combo/large-diesel (293 K, A) | 1.077 s | within 0.15 s of sea level | 0.704 s (0.672) | right |
| combo/pack/large-diesel-all (293 K, A) | 0.725 s | the same | 0.565 s (0.544) | right |
| combo/findings/x021 (293 K, A) | 1.216 s | the same | 0.747 s (0.704) | right |
| the null at 101325 | | 167 identical | 167 identical | right |

### The scatter (the lead's item 4): five noise draws

The draws are the engine's own, then `noise.rs` written before the key: 987654321, 13579, 24680, 1122334. Starts are
in seconds; "-" means not in 15 s. The sea level is the same in both trees (the null).

| stated air | 101325 Pa | 70000 Pa, stage 1 | 70000 Pa, with (c) |
|---|---|---|---|
| 233.15 K | 4 of 5: 3.49, 5.53, -, 7.87, 4.88 | 0 of 5 | 2 of 5: 8.48, -, -, 6.44, - |
| 243 K | 4 of 5: 11.70, 3.70, -, 3.72, 4.16 | 0 of 5 | 3 of 5: 14.11, -, 13.00, 2.15, - |
| 248 K | 5 of 5: 2.31, 2.00, 1.94, 2.60, 2.52 | 0 of 5 | 5 of 5: 4.28, 2.07, 5.18, 4.76, 3.66 |
| 258 K | 5 of 5: 0.98, 1.10, 0.79, 0.81, 1.15 | 5 of 5: 1.78, 1.83, 2.40, 3.53, 1.70 | 5 of 5: 2.06, 0.89, 1.04, 0.80, 1.03 |

Against my predictions, the sea level was right at every temperature (2-4, 2-4, 3-5 and 5 of 5 predicted). With (c),
70 kPa was right at 243, 248 and 258 K, and WRONG at 233.15 K: it starts in 2 of 5.

**Safe to assert, for the probe:**
- At 70 kPa, a start within 15 s is certain at 248 K and above with (c), and at 258 K and above without it. At 300 K
  and 273 K it starts within 0.75 s with (c) and 1.11 s without it, on the one draw.
- Below 248 K the start is the noise's, at either pressure. Nothing there is safe to assert, and that includes the
  sea-level -40 °C start (4 of 5 draws).

### What the miss at 233.15 K says

With (c) the model's altitude penalty is smaller than the source's: 248 K starts every draw at 70 kPa, while
Qi and Li put 3000 m at some 11 K colder. That is because the gate that decides whether a charge lights still reads
only the temperature at the top. The pressure enters the delay (Wolfer's, p^-1.19) and only through lateness, which
takes from the gate past 10 degrees.

A real diesel's ignition limit falls with the compression's end pressure too: the same source names both, the end
temperature and the pressure. That gate is another calibration of one atmosphere, in the core's chargeDiesel. It is not
mended here: it is a question for the lead and the integrator, for after (c).

So, strictly, the line "does not start, and should not" in section 1 holds for stage 1. With (c), -40 °C at 70 kPa
starts in 2 of 5 draws, which the source says a real engine would not.
