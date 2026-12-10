# B2, 10 Dec (burst): state, rev limits, item 15 at 80 kPa, P's method against two bikes

Stamped 22:46 UTC (date -u). Read on `main` 3605efe7 and branch tip 93811605. Nothing in sim/, host/ or tools/ is
proposed here: the measures ran on scratch trees only, and nothing landed from them.

## 1. State (ten lines)

1. **On main (3605efe7):** all of B2: bike.fm, bspec.fm, chain.fm, the bike Spec and telemetry blocks, tests/sim/bike
   (15 tests), 13 engine builds and 6 bike builds, validation targets, listening scenarios, docs/models/bike.md.
2. The follow-ups are on main too: X-007's jCrank fix (fb4545d), the budget split, bike.sim grouping (e93625d), and the
   clutch latch (9eb34e2a).
3. **Branch only:** no bike file. Branch and main are identical on every B2 path (`git diff origin/main HEAD` over them is empty).
4. **Held unbuilt:** none. I have no patch file and no unpushed commit.
5. Open, not mine to land: superbike 77 kW against class about 145 (the engine breathes about 55 % of class; D/E).
6. Open, not mine to land: G's 4-2-1 is not read by the engine yet, so the bikes use the dials (0.25/0.2/0.15).
7. Open: the listening scenarios. Nobody has heard any of the eight.
8. **Last finding with no ruling (new tonight):** the two V4 redline notes are low for the engines whose dimensions
   they borrow (section 2a).
9. **New tonight, no ruling:** on item 15's ten, the bikes lose about 1.15 times what air density predicts at 80 kPa.
   The cars do not (section 2b).
10. Not B2's, already cured: the quickshift cut ran at 100 ms through the ECU, twice its setting. Item 16 (d28b3412)
    cured it to 50 ms.

## 2a. Rev limits shown in ENGINE (2aa33cfa, `engine::revLimitOf`)

`revLimitOf`'s rule for a custom engine with `redlineSpeed` > 0 is: the source is "own Redline" and the rpm is
max(red + trim, idle + 1500). No bike build has an ECU, so there is no limiter override. I read every bike build:

| build | shown | source | note in make_builds / build | piston speed at limit |
|---|---|---|---|---|
| boxer | 9000 | own Redline | 9000 | 22.8 m/s |
| i4-600 | 16000 | own Redline | 16000 | 22.7 |
| crossplane | 14000 | own Redline | 14000 | 23.8 |
| screamer | 14500 | own Redline | 14500 | 26.6 |
| single | 10500 | own Redline | 10500 | 21.0 |
| triple | 13000 | own Redline | 13000 | 23.1 |
| twin-180 / -270 / -360 | 10500 / 10000 / 8000 | own Redline | same | 24.0 / 22.9 / 18.9 |
| v4-bigbang | 13000 | own Redline | 13000 | 23.2 |
| v4-screamer | 14500 | own Redline | 14500 | 23.4 |
| vtwin-45 | 5500 | own Redline | 5500 | 20.9 |
| vtwin-90 | 11000 | own Redline | 11000 | 25.7 |
| bikes: superbike, 600, naked, cruiser, adventure, small single | 14000, 16000, 10000, 5500, 9000, 10500 | own Redline | same | — |

**Wrong against the sources:** none against their own notes. None is floored by the idle + 1500 rule, and none is over
the 30 m/s piston-speed warning. **Doubtful against the real engines (my judgement, not measured):**
- **v4-screamer** is 81 × 48.4 mm (998 cc), the Desmosedici Stradale R's dimensions. That engine revs to about 16,000,
  not 14,500.
- **v4-bigbang** is 81 × 53.5 mm (1103 cc), the Panigale V4's dimensions. That engine's limiter is about 14,500, and
  13,000 is its power peak.
Both are content (B2's build files). If the lead wants them raised, I make the change as an ordinary content push.
The engine makes ~55 % of class power, so this changes nothing measured today.

## 2b. Item 15 on the motorcycle builds

**Trees:** base = 3605efe7 (sim tree c9681433). Patched = 3605efe7 + `git am` docs/handoffs/patches/d-item15-stage1.patch
(sha256 00ec13bc…, ten commits), HEAD ba76b454, tree **779c2716** (matches D's). Each bike build was given env.pressure
and 300 K. Measured with `tee-dyno --sim <tree>/sim --from 150 --to 1750 --spacing 50` (34 points, ~1,400 to ~16,700 rpm).

**Null at 101325 Pa: holds, byte for byte.** Each base CSV equals its patched CSV:

| bike | sha256 (first 16), base = patched |
|---|---|
| superbike | 75be56eea9d35fc2 |
| supersport-600 | b7fb6dde185aca9b |
| naked-twin | ccf53a663eb85b53 |
| cruiser | 809bd53066bf8238 |
| adventure-twin | 9fb2264773f8dca2 |
| small-single | 9a36d2ba9df37566 |

**Prediction, written before the measure:** the torque ratio at 80 kPa would be 0.74 to 0.78, against air density's
0.790 at a fixed 300 K. The fours would be lowest (0.73 to 0.76) and the cruiser about 0.78.

**Measured at 80,000 Pa (patched tree):**

| bike | Tmax 101k (N m @ rpm) | Tmax 80k | ratio | Pmax 101k (kW) | Pmax 80k | ratio | believable vs ∝ density (0.790)? |
|---|---|---|---|---|---|---|---|
| superbike | 71.10 @ 9074 | 46.36 | **0.652** | 75.41 | 46.33 | 0.614 | no: loses 1.21 × density's share |
| supersport-600 | 42.64 @ 12414 | 28.70 | **0.673** | 61.32 | 37.00 | 0.603 | no |
| naked-twin | 51.44 @ 6685 | 34.40 @ 3823 | **0.669** | 41.57 | 25.26 | 0.608 | no; the torque peak also moves 2,900 rpm down |
| cruiser | 139.48 @ 2858 | 94.51 | **0.678** | 56.12 | 34.75 | 0.619 | no |
| adventure-twin | 94.96 @ 3824 | 64.01 @ 3350 | **0.674** | 70.78 | 43.02 | 0.608 | no |
| small-single | 25.74 @ 4302 | 16.66 | **0.647** | 20.30 | 11.03 | 0.543 | no |

The prediction was wrong: every bike loses more than predicted, and more than density.

**Cross-check on cars, same tree:**

| build | torque ratio at 90 kPa | torque ratio at 80 kPa |
|---|---|---|
| economy-four-15 | 0.876 | 0.766 |
| v10-52 | 0.876 | 0.766 |
| bike-cruiser | 0.832 | 0.682 |
| bike-superbike | 0.811 | 0.653 |

Density's ratios are 0.888 and 0.790. The cars are about at the rule, and the bikes lose more at both pressures.

**Why a bike would lose more:** for a brake ratio of 0.67 with indicated torque ∝ 0.79, friction would have to be about
36 % of indicated torque at the cruiser's 2,858 rpm. That is not believable, so the extra loss is not plain friction.

**Ruled out, on the cruiser at 101,325 and 80,000 Pa:**

| changed on the cruiser | torque ratio at 80 kPa |
|---|---|
| intake model → Reference | 0.687 |
| valve model → Reference | 0.687 |
| both → Reference | 0.681 |
| one body + plenum | 0.679 |
| trumpets in the air | 0.683 |
| economy-four-15's ECU (Maps) | 0.686 |
| economy-four-15's Builder exhaust | 0.685 |
| both of those | 0.684 |
| economy-four-15's car block (vehicle kind) | 0.687 |

So the extra loss is not the bike's lab intake, valve, ECU, exhaust or the vehicle kind.

**Cause found (22:48 UTC).** I moved parts between the cruiser and economy-four-15. With the economy's engine block,
the cruiser keeps 0.745; the economy build with the cruiser's engine keeps 0.754. The economy's `fuel` block alone
gives 0.751. Setting only `engine.wallHeat: "Woschni"` on the bikes gives the cruiser 0.743 and the superbike 0.719.

With wallHeat Woschni:

| bike | Tmax at 101k (N m) | Tmax at 80k (N m) | ratio |
|---|---|---|---|
| cruiser | 148.32 | 110.21 | 0.743 |
| superbike | 74.99 | 53.90 | 0.719 |

The cause is in sim/combustion/combustion.fm on the patched tree. With `walls == 0` (no wallHeat), the reference
fuel path's share of heat kept is `0.60 + 0.20 * fminf(pPlenum / 101325.0f, 1.2f)` (lines 122 and 330). That reads
**absolute** plenum pressure as load. At 80 kPa, an engine at wide-open throttle is taken for part load: share 0.758
in place of 0.80, so about 5 % less heat before friction. The burn duration (lines 174, 341, 434) and the reference
spark (lines 166, 377) read `pPlenum / 101325.0f` the same way. Item 15's ten made the engine breathe the outside air.
These load proxies still read sea level.

**Who it touches:** 107 of the 170 shipped build files set no wallHeat. That is the 6 bikes, the 13 bike engines,
default.json, v8.json, v10.json, the ref-00..16 engines, the diesels, the two-strokes, and the combo packs. The 63
with Woschni (the archetypes) are right.

**What I suggest (stage 2, sim/, D's or the integrator's, as a patch file):** read load as `pPlenum / outside()` in
those five places. It is the null at 101325 (`outside()` returns 101325 there), so main's numbers do not move. I have
not written it: sim/ is closed. Content alternative (mine, not done): give the bike builds wallHeat Woschni. That
moves their sea-level numbers (cruiser +6 %, superbike +5 %) and their tests, so it waits for the lead's word.

T's two-stroke for comparison: 0.635 at 70 kPa is about 0.92 of density's share. The bikes' four-strokes are at 0.82 to 0.86.

**Verdict for item 15:** the null holds for every bike. The bikes' loss at altitude is not believable. The cause is
the reference walls' load proxy reading absolute pressure, which item 15's ten leaves in place, and it touches every
build without wallHeat, not only the bikes. It does not change anything at 101325, so it need not hold stage 1. It
belongs in stage 2.

## 3. P's method (docs/plan/spec-to-build.md) against two bikes

### Worked example 1: the superbike

The target is 998 cc, inline 4, NA petrol, 14,000 rpm, about 150 kW crank.
- **Start:** by fuel → aspiration → cylinder count → two-stage cam, the start is `economy-four-15` (1497 cc, 6,600 rpm,
  inDur1mm 200°, lift 8.3 mm, runner 0.38 m modern).
- **The class bounds do not reach a sport four from there.**

| field | the method's bound | a superbike needs |
|---|---|---|
| inDur1mm | 185–215° | about 262° |
| inLift | 7.1–9.5 mm | about 10.5 mm |
| runner | 0.27–0.49 m | ITB + trumpet, about 0.26 m |

  The cam is out of reach on both fields, so the fit runs them to the bound and stops.
- **One at a time, the fit stalls.** On a bike, runner tuning and cam timing are coupled: the runner's tuned speed moves
  with the inlet closing. Moving one with the other fixed walks away from both peaks.
- **The predictor grid is too coarse.** About 16 points to 14,000+ rpm is about 900 rpm spacing. The power peak sits
  within 1,000 rpm of the limiter, so it is the "last point" problem the Fit showed, made worse.
- **Today's engine makes ~55 % of class**, so every bike target is out of reach. The fit must report the shortfall, not
  spend it by moving cams to their bounds.
- **The published figure is crank power with ram air.** Magazine rear-wheel figures are about 10–12 % lower. The method
  must say which one it fits.

### Worked example 2: the cruiser

The target is a 1,863 cc 45° V-twin, NA petrol, 5,500 rpm.
- **Start:** by fuel → aspiration → cylinder count (2), the only 2-"cylinder" NA archetype is `rotary-twin-na-side-port`.
  It has no cams, no valves and no bore/stroke. The rule needs: **a rotary never starts a piston engine.** Fall back to
  the nearest piston count by displacement per cylinder.
- **Firing order and layout are not in the method.** A 45° twin's uneven firing (315°/405°) is in the layout, not in a
  field the fit can move. The start must copy the layout, or it fits a different engine.

### The mapping has no bike rows

| bike spec | the method's row today | what it needs |
|---|---|---|
| car.kind Motorcycle | none | its own row |
| primary ratio, sprockets | none | rows; the final drive is the sprockets |
| gearbox ratios | taken as overall | `ratio[]` is gearbox-only on a bike, and `finalDrive` is ignored |
| front/rear tyre sizes | one size | two, as they differ |
| wet / dry weight | one mass | both; which one the sheet means |
| kerb mass | +75 kg rule | doubles the rider: `riderMass` is separate (default 80) |
| ITBs, trumpets, air box | not in any manifold class | a class of their own |
| 4-2-1 exhaust | not in the classes | a row |

### What I would add for bikes

A bike class with its own bounds:

| field | bound |
|---|---|
| sport-four inDur1mm | 250–270° |
| inLift | 9–11 mm |
| ITB tuned length | 0.20–0.30 m |
| cruiser inDur1mm | 200–225° |

Plus a joint (runner, inlet closing) move, or a two-field step, in place of one-at-a-time for those two. Plus the rule
that a fit which reaches a bound reports "out of reach by X kW" and leaves the field at the class centre.

## 4. The V4 redlines as a patch file (lead's GO at 22:49, after the bisect)

**File:** `docs/handoffs/patches/b2-v4-redlines.patch`, one commit, sha256 1c49b94d7634d08e…. It applies with `git am` on
6ca32328 and gives tree fe4c0c61. Content and docs only: make_builds.py, the two engine files it regenerates,
docs/models/bike.md's table and docs/manual/builds.md's two rows. The bike builds (superbike, 600, …) use no V4, so
none of them moves.

| engine | was | now | source | piston speed |
|---|---|---|---|---|
| bike-v4-screamer, 81 × 48.4 mm, 998 cc | 14,500 | **16,000** | Ducati's Panigale V4 R / Desmosedici Stradale R engine page: 16,000 rpm in gears 1 to 5, 16,500 in sixth | 25.8 m/s |
| bike-v4-bigbang, 81 × 53.5 mm, 1103 cc | 13,000 | **14,500** | the first Panigale V4 / V4 S: Fast Bikes (Mar 2019), "25.85 m/s at its 14,500rpm redline". That matches 2 × 53.5 mm × 14,500 / 60 = 25.86. Ducati quotes 15,000 in gears 2 to 5 on later models; I kept the limit that holds in every gear | 25.9 m/s |

**Read:**
- Before the run I predicted all bike tests pass, since only the two limits move. With the two regenerated engine
  files in place, `tee-tests-bike` passed 19 of 19 test cases (143,397 assertions).
- `engine::revLimitOf` will show 16,000 and 14,500, source "own Redline". Both are under the 30 m/s warning, and
  neither is floored.
- No UI golden or other test names these files (grep over tests/, ui/, host/).
