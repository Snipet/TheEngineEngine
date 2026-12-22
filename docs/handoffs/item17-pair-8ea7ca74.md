# Item 17's pair on the baked tip 8ea7ca74: rebase, the 83 builds, the tier (G, written 10:40 UTC 22 Dec by date -u)

This is for the next simulator window. The owner allowed shifts of up to about 3 % (the lead, 09:59). What follows separates
what was **measured** from what was **read**. My predictions were written before any run, and two of them were wrong (§5).

## 1. The stack (read and applied)

Base: 8ea7ca74 (sim 9be9960e, tests 4e81d2dc, ui 423416ae, scripts 2184115e, content 9dae35e7). The order ruled on 21 Dec:

| # | commit | from | sim | tests |
|---|---|---|---|---|
| 1 | f71577f8 | g-item17-x060-029 (1/3) | e7b2f08b | 62b8cf4e |
| 2 | d5c347a6 | g-item17-x060-029 (2/3) | d8fcc1fc | bffc8227 |
| 3 | 7bd0d4bd | g-item17-x060-029 (3/3) | 51f304f1 | 621eeb57 |
| 4 | 39b53099 | n1-exhaust-hold-029 | 1c1de639 | 47fe4dc9 |
| 5 | bc196556 | g-hold-telemetry-029 (212a0243…) | 4e98a1f8 | be618ede |
| 6 | 0d421b88 | x-060-rate | 4e98a1f8 | d783deee |

ui, scripts and content stay the base's at every step.
- **Did any hunk move? No line did.** Commits 1 and 3 needed `git am --3way`; commit 3 then applied with offsets only
  (cylinder.fm +2 and +36, engine.fm +10). Every added and removed line is identical to the filed patches. Commits 2, 4, 5
  and 6 apply as filed.
- **Same trees as N1's:** sim 51f304f1 before the hold, 1c1de639 with it, and tests 47fe4dc9. Two independent rebases
  agree.
- **Lint at the tip:** ok (637 sources).

The files (documents only):

| file | commits | sha256 |
|---|---|---|
| `patches/g-item17-x060-8ea7ca74.patch` | 1–3 | 1efab6171e700a5f… |
| `patches/g-hold-telemetry-8ea7ca74.patch` | 5 | 5a48b98f2fb5b8ab… |
| `patches/item17-pair-stack-8ea7ca74.patch` | 1–6, the whole stack in order | 032189308590f99a… |

N1's and X's commits appear only in the whole-stack file. Their owners refile their own halves.

## 2. The 83 builds against 8ea7ca74 (measured)

Same probe and the same 83 as 21 Dec, built from this tree so it reads the baked content. It runs a 12-point predicted
curve, a start, 4 s at idle and 4 s dyno-held at peak power. Base = 8ea7ca74's sim; s0 = the stack with valveSolve 0;
s1 = the stack as it ships (valveSolve 1). CSV: `item17-pair-8ea7ca74-83.csv` (sha256 681c9f7f823af46c…).

- **Identity:** s0 = 8ea7ca74 on **83 of 83** (bit-identical hashes). The pair (s1) differs on 83 of 83.
- **Peak torque:** median +0.008 %, median |change| 0.12 %; **3** builds over 1 %. The largest are:
  - twin-turbo six (archetype) −2.35 %;
  - economy four −1.41 %;
  - flat-plane V8 (part) +1.39 %.
- **Peak power:** median −0.38 %, median |change| 0.50 %; **16** builds over 1 %. The largest are:
  - 3-cyl 1.0 turbo (part) +4.61 % (§3);
  - big-bore 7.0 V8 (archetype) −2.85 %, 406.2 → 394.6 kW;
  - straight pipes −2.57 %;
  - open race −2.03 %;
  - big-bore V8 (part) −1.96 %;
  - small-four combo pack −1.55 %.
- **The hold:** acts on 80 of 83 (a median of 31 samples in 30 cycles); never with the passes.

### Over 3 % in peak torque or power: one on the 12-point probe, none at 48 points

**parts/engines/three-cylinder-10-turbo: +4.61 % on the probe** (89.52 kW at 6200 rpm → 93.65 kW at 6400). This is the
curve's top point, not a change in power (§3). **At 48 points, measured both ways: 93.6 → 93.3 kW (−0.32 %), the peak at
6400 rpm both ways.**

### Peak speeds that move one probe grid step or more

Every move here is at least one step of the probe's 12-point grid, because peaks are taken from the grid's points.

| build | peak | 8ea7ca74 → pair (rpm) | note |
|---|---|---|---|
| archetypes/big-block-74-pushrod-v8 | power | 5300 → 5500 | the top point (§3); at 48 points it does not move |
| archetypes/kei-660-triple-turbo | torque | 3436 → 4045 |  |
| archetypes/pickup-diesel-67-inline-six | torque | 2613 → 2451 |  |
| archetypes/straight-six-32-high-rev | power | 7900 → 7700 | the top point (§3); at 48 points it does not move |
| archetypes/straight-six-twin-turbo-30 | torque | 2555 → 3073 |  |
| archetypes/twin-turbo-hot-vee-v8-40 | torque | 3500 → 3000 |  |
| archetypes/v12-65 | power | 8800 → 8600 | the top point (§3); at 48 points it does not move |
| exhausts/dual-x-resonated-valved | torque | 4309 → 3836 |  |
| exhausts/glasspack-straight-through | power | 6200 → 5255 |  |
| exhausts/straight-pipes | torque | 3364 → 3836 |  |
| exhausts/straight-pipes | power | 6200 → 5255 |  |
| exhausts/zoomies | torque | 3364 → 2891 |  |
| parts/engines/big-block-74-pushrod-v8 | torque | 2955 → 2564 |  |
| parts/engines/big-block-74-pushrod-v8 | power | 4909 → 5300 |  |
| parts/engines/big-bore-70-pushrod-v8 | power | 6700 → 6182 |  |
| parts/engines/rotary-twin-13 | power | 7700 → 7900 | the top point (§3); at 48 points it does not move |
| parts/engines/rotary-twin-na-side-port | torque | 8700 → 7300 |  |
| parts/engines/three-cylinder-10-turbo | power | 6200 → 6400 | the top point (§3); at 48 points it does not move |
| parts/engines/tractor-15-inline-six | torque | 1658 → 1804 |  |
| parts/exhausts/long-tube-x-pipe | torque | 2418 → 2891 |  |
| parts/exhausts/open-race | power | 6200 → 5255 |  |
| parts/exhausts/sport-cat-back | power | 6200 → 5255 |  |
| parts/exhausts/truck-stack | power | 6200 → 5255 |  |

That is 23 moves on 19 builds. The five marked "the top point" were re-measured at 48 points both ways (measured):

| build | peak power, 48 points | peak torque, 48 points |
|---|---|---|
| archetypes/big-block-74-pushrod-v8 | 262.7 → 262.5 kW (−0.08 %), 5117 rpm both | 569.0 → 568.5 N m (−0.09 %), 3013 → 3104 rpm |
| archetypes/straight-six-32-high-rev | 234.2 → 231.1 kW (−1.32 %), 7900 rpm both | 322.3 → 320.3 N m (−0.62 %), 6417 → 6560 rpm |
| archetypes/v12-65 | 587.1 → 582.8 kW (−0.73 %), 8800 rpm both | 739.0 → 739.9 N m (+0.12 %), 6174 rpm both |
| parts/engines/rotary-twin-13 | 180.1 → 179.9 kW (−0.11 %), 7900 rpm both | 291.1 → 291.8 N m (+0.24 %), 2432 rpm both |
| parts/engines/three-cylinder-10-turbo | 93.6 → 93.3 kW (−0.32 %), 6400 rpm both | 172.4 → 172.6 N m (+0.12 %), 2770 rpm both |

At 48 points, two peak-torque speeds still move by one step of that finer grid (about 90 to 140 rpm): the big-block and
the high-rev six. The other 18 moves were **not** re-measured at 48 points. They are the open exhausts' flat tops
(6200 → 5255 rpm on five exhaust builds, as on 21 Dec), the pushrod V8s, the turbo sixes and eights, the diesels'
torque peaks, and the side-port rotary. Owner-facing figures come from the 16-point curve, which may place these
differently.

## 3. The top point (read, with the measures above)

The predicted curve measures one point past its grid, at the redline minus 100 rpm. It keeps that point only if the
limiter did not act there (`host/src/Predict.cpp:925–934` and `:1003`). On the 12-point probe this point was dropped on
one side and kept on the other for five builds, so their "peak power" jumped by 200 rpm and, on the 3-cylinder, by
4.6 %. At 48 points both sides kept it on all five. Which side drops it at 12 points is the limiter's knife edge at that
point. I read that from the code; it was not traced.

## 4. The tier on the stack's tip (measured)

**753 of 756**, at -j4, in 12 min 53 s. The three reds, by name:
- **host.sim.bakes:** the bake's key, as expected (five knock-limit tables stale).
- **host.sim.cases**, one assertion (`tests/host/EngineTest.cpp:611`, `REQUIRE(p.boostHunting)`): the turbo four at
  1000 rpm, held at one speed, is no longer flagged as hunting.
  - The rule (read, Predict.cpp:440–460): a point hunts while its boost moves more than 1 % of max(boost, 20 kPa) a
    cycle, which is 200 Pa here.
  - Measured: with the pair, the swing is 135 Pa (torque 163.7 to 168.4 N m).
  - On 8ea7ca74 the case passes; its comment from 10 Dec gives the base's swing as 0.2 kPa, at the threshold.
  - **The pair's:** deterministic, failed again on a second run.
- **ui.build** (ui.build.dyno.limiter, `DynoLimiterTests.cpp:92` and `:95`): first.json's sweep marks 2 points under the
  cut. One is 4845 rpm, which the case says "never is" marked.
  - On 8ea7ca74 it passes.
  - **The pair's:** deterministic, failed again on a second run.

Both were checked on the same build with 8ea7ca74's sim swapped in: both pass there. **Neither case is loosened.** Both
are the pair's effect on a property each case pins at its edge: boost steadiness at one speed, and the limiter's reach
under the cut. They are for the lead, and for the cases' owners, to rule before the window.

## 5. The predictions, written before the runs

- Rebase with at most offsets: **right**.
- s0 identical on 83: **right**.
- Medians near 21 Dec's: torque **right** (+0.008 % against +0.01 %). Power was −0.38 % against −0.25 %.
- "None over 3 %": **wrong on the probe** (the 3-cylinder, +4.6 %). At 48 points it is −0.3 %.
- "5–10 peak speeds move": **wrong**: 23 moves on 19 builds, five of them the top point.
- "Tier: only host.sim.bakes red": **wrong**: two more, both the pair's (§4).

## 6. Unchanged from 21 Dec

- D's read of the counters (the clear's order; the second k; a stray ';') is still open as recorded in item17-hold-impact.md.
- The counters move no sample.
