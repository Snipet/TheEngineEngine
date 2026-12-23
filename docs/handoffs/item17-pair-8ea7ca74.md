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

## 7. The lead's 10:42 asks: the two reds diagnosed, the 18 moves as places (written 10:57 UTC by date -u)

Everything here is on the 8ea7ca74 stack's own build (wtN). Three sims were run:
- **base:** 8ea7ca74's sim 9be9960e;
- **item 17 alone:** sim 51f304f1, the stack's commit 3, before the hold;
- **the pair:** sim 1c1de639 plus the counters, 4e98a1f8.

The traces come from a scratch probe that was never committed: Bench with TEE_CORE_SIM, so it does take each sim.

### 7.1 host.sim.cases, EngineTest.cpp:611, REQUIRE(boostHunting): item 17's solve, not the hold (measured)

**The predictor's own point** (tee-dyno --predict --steps 104.72, the case's fixture):

| sim | 1000 rpm |
|---|---|
| base | **boost hunting**, torque 163.7 to 167.7 N m, swing 0.2 kPa |
| item 17 alone | **not hunting** |
| the pair | **not hunting** (the tier's run: torque 163.66 to 168.37 N m, boostSpread 135 Pa) |

**So the hold is not what moved it: item 17 alone does.**

**Why the swing fell** (12 s held at 1000 rpm wide open, boost averaged over 0.12 s windows, one engine cycle):

| sim | slow swing (0.15 Hz line) | cycle-to-cycle step | steps over 200 Pa | cycle torque | X-051 chatter |
|---|---|---|---|---|---|
| base (the passes) | **96 Pa** | median 101, max 332 Pa | 18 of 55 | 175.8 to 183.9 N m | — |
| item 17 alone | **77 Pa** | median 103, max 326 Pa | 18 of 55 | 175.8 to 183.2 N m | 0 |
| the pair | **75 Pa** | median 95, max 324 Pa | 15 of 55 | 176.5 to 183.4 N m | 0 |

The other lines (4.0 and 2.1 Hz, about 80 and 70 Pa) are the same in all three. They are the windows beating against the
cycle.
- **X-051 chatter:** read from the counter on the pair's tree with valveSolve 0. That trace is bit-identical to the base's,
  and chatter reads **0**.
- **Not the passes' numerical cycle:** the base's hunting was not X-051 chatter of the unconverged passes.
- **A real oscillation:** the 0.15 Hz swing of the boost loop is in all three trees. The converged flow shrinks it by about
  a fifth (96 → 77 Pa), and the hold adds nothing (77 → 75).
- **The fixture's edge:** the predictor calls a point hunting when its boost moves more than 1 % of max(boost, 20 kPa),
  200 Pa here (Predict.cpp:440). The fixture sat at that edge ("0.2 kPa" on the base).

**Answer to the lead's either/or:** neither branch exactly.
- The hold does not damp a real oscillation: item 17 without it gives the same, measured.
- The passes did not drive a numerical limit cycle: their chatter is 0, measured.
- The converged exhaust flow changes a real, small, slow boost swing by about 20 %, and that moves a fixture that sat on the
  predictor's threshold to the other side.

The case is C's (10 Dec). This reads as a fixture to restate on a point that still hunts clearly. That is C's and the lead's
call, not mine. I have not touched the case.

### 7.2 ui.build.dyno.limiter, DynoLimiterTests.cpp:92 and :95: the ECU's rev limiter, sampled through its own dip (measured)

**Which flag:**
- **The limiter itself:** the mark is FLAG_LIMITER. For this petrol build that is ecu.limiting, which is Ecu1's
  limiter.active (engine.fm:2032; comb.droop is 1 off the diesel path).
- **When it is on:** first.json's limiter is a fuel cut. It is on above the cut (5000 rpm, as the case sets it) and off
  under cut − 140 (limiter.fm:129–133).
- **Not the hold:** it reads no limiter.
- **Not my counters:** nothing reads them.

**Measured with first.json, ecu.model 1 and the cut at 5000 rpm:**
- **Held at 4845 rpm** (dyno, wide open, 3 s, read every 32 samples): the limiter is never on in base, item 17 alone or the
  pair. The ECU's speed spans 4815 to 4862 rpm in all three; the ripple is the same.
- **Swept at 60 rad/s², the runner's rate, from 4500 toward 5400 rpm:** in all three the limiter first fires at 5000/5001
  rpm.
  - The fuel cut drops the crank about 120 to 140 rpm within about 10 ms, and the hysteresis holds the flag on to 4860.
  - The limiter switches on 4 times in each.
  - Limiter-on time with the crank inside the runner's "4845" bin (505 to 515 rad/s, 4822 to 4918 rpm): **28.0 ms on the
    base, 29.3 ms on item 17 alone, 28.0 ms on the pair.**
  - The runner marks a bin if the flag is on at any of its 512-sample block ends inside it (Dyno.cpp:349 and :380).
  - At one block phase of my drive, block ends land in that time **0 times on the base, once on item 17 alone and once on
    the pair.**

**So:**
- **Not a cut under the cut:** there is no cut at 4845. The cut is at 5000, and a driver hears that one on every tree.
- **Not the hold:** item 17 alone reproduces it.
- **The case's premise is false on the base too:** "4,844 never is, wherever the bins fall" (DynoLimiterTests.cpp:73–74).
  On the base there are 28 ms in that bin with the flag on. Whether a block end lands there is the block phase, and the
  pair's slightly different speeds move that phase.
- **Whose line (read):** the runner's per-block mark (Dyno.cpp:380, C's) together with the limiter's 140 rpm hysteresis, and
  the case's premise. I have not touched either.

**Not measured:** my drive approximates the runner's timeline; it is not its exact plan. The host window's dyno change (C's,
a stepped dyno reaching near the cut from close below) is not on this tree yet. Both cases are to be re-run on the host
window's tip when it lands.

### 7.3 The 18 peak-speed moves at 48 points, read as places (measured curves; my reading of peakPlace)

The host window has not landed. peakPlace is not in this tree, so I applied the ruling as written
(c-peak-place-predictor.md, 01:05):
- the points within share 0.02 of the highest, joined across gaps of up to 2 points;
- limiter points not read;
- spans ordered by their height.

A speed **moves** if the first span's centre moves by more than one grid step of that curve. No band test is applied: these
builds have no cited band. The curves are tee-dyno --predict --points 48, base sim against the pair's, on this tree's content.

**Moves (first span's centre past one step):**

| build | peak | base: first span (centre) | pair: first span (centre) | move / step | what it is |
|---|---|---|---|---|---|
| exhausts/straight-pipes | power | 6089–6200 (6144), 251.5 kW; 2nd 5204, 247.1 | 5094–5204 (5149), 245.0 kW | −996 / 112 | **flat top, two humps swap**: the 6150 hump falls under the 5150 one |
| parts/exhausts/open-race | power | 5979–6400 (6190), 248.1; 2nd 5094–5204, 247.2 | 5094–5204 (5149), 244.8 | −1040 / 112 | **flat top, two humps swap** (0.4 % apart on the base) |
| parts/engines/rotary-twin-na-side-port | torque | 7226–8900 (8063), 207.3; 2nd 5096–5260, 206.7 | 5260 (5260), 207.6; 2nd 7226–8900, 207.0 | −2803 / 165 | **flat top, two humps swap** (0.3 % apart) |
| archetypes/straight-six-twin-turbo-30 | torque | 2091–2698 (2394), 562.7 | 2334–2819 (2576), 566.0 | +182 / 123 | the span moves up |
| archetypes/twin-turbo-hot-vee-v8-40 | torque | 2872–4277 (3574), 731.8 | 2989–3809 (3399), 735.1 | −176 / 119 | the span narrows |
| archetypes/kei-660-triple-turbo | power | 7557–7900 (7728), 53.2 | 7900 (7900), 53.1 | +172 / 144 | the span shrinks to the curve's last point. **Not one of the 18:** the 12-point table moved its torque, which stays here (3922 both ways); this power move shows only at 48 points |
| archetypes/pickup-diesel-67-inline-six | torque | 2057–2774 (2416), 1021.6 | 2019–2736 (2378), 1020.6 | −38 / 38 | **exactly one step** (open above both ways) |

**The five open exhausts the lead named:**
- straight pipes and open race: **flat top, humps swap** (above);
- glasspack, sport cat-back and truck stack: **stay**. The 5150 hump leads both ways: centres 5149 → 5204, 5149 → 5204 and
  5149 → 5149, all within one step. Their 12-point "6200 → 5255" was the coarse grid choosing between two humps under 2 %
  apart.

**Stay (within one step):** every other move from the 12-point table:
- the kei triple's torque (its 12-point move);
- dual-x resonated and zoomies torque;
- long-tube x-pipe torque;
- the big-block part's torque and power;
- the big-bore part's power;
- the tractor six's torque;
- the five top-point builds of §2.

The full lines are in my scratch file (place48.txt), one per build and peak, with every span.

## 8. X's refreshed rate as commit 6 (written 11:07 UTC by date -u)

X refreshed x-060-rate onto 8ea7ca74: `patches/x-060-rate-8ea7ca74.patch`, sha256 c2a10ff4… (checked). It names X-060's
point by its place in the grid (points[1], 8700 rpm) instead of the curve's last point. It replaces commit 6.
- **The new commit 6:** 5d1c32ca. It applies after bc196556 with no conflict and touches tests/host/EngineTest.cpp only.
- **The tip's trees:** sim 4e98a1f8 (unchanged), **tests 40386dd9**, ui 423416ae, scripts 2184115e, content 9dae35e7.
- **The refiled whole stack:** `patches/item17-pair-stack-8ea7ca74.patch`, six commits, sha256 66dac7c44bb38b3f….
- **Lint:** ok.

Measured on it:
- **X-060's nightly case:** passes, **18 of 153** nudges over the settle floor against its bound of 33.
- **host.sim.cases:** fails on EngineTest.cpp:611 only, the boost-hunting fixture of §7.1. X-060's day case prints its draw
  (standard error 2.090 against the floor 1.956) and passes.
- **Not re-run:** the rest of the tier. Only tests/host changed since §4's run.

## 9. docs.parameters: item 17's hidden field in docs/parameters.md (written 17:44 UTC by date -u)

D's rehearsal on ec89855c (17:4x) found docs.parameters red on the pair. M3's ParametersDoc check reached the tier after the
pair was filed. Item 17 adds the hidden field exhaust.valveSolve, and the committed file lacked its line (:277).

- **The stack on ec89855c:** the six commits apply cleanly. sim 4e98a1f8 is unchanged; tests are 7754a650 there.
- **The cure, one commit:** d78384fe, `tee-schema --markdown --out docs/parameters.md`, docs only. **One line is added**,
  :277 "`valveSolve` (hidden) | Valve flow solved | choice: Passes, Converged | 0 to 1 | Converged …". Nothing else
  changes. docs tree 1c2f8c6d.
- **The tool is the same code:** the tee-schema used was built on 8ea7ca74. Its writer (host/src/Fields.cpp and
  tools/tee-schema/main.cpp) is the same on ec89855c; tools b953fe4a on both, and neither file is in host's diff. The same
  binary run on ec89855c's own sim reproduces ec89855c's committed file **byte for byte**.
- **The check itself:** tests/shell/ParametersDoc.cmake run with that tee-schema and the tip's sim.
  - With d78384fe: "docs/parameters.md is what the program says".
  - With the six alone: it fails with "Make it again and commit it".

Two files, so the lead can choose:
- `patches/g-item17-params-ec89855c.patch`: d78384fe alone, to follow the six (sha256 74f7472b3ca354b0…);
- `patches/item17-pair-stack-ec89855c.patch`: all seven on ec89855c, in order (sha256 76b9344220eefda6…).

**Not run on ec89855c:** the rest of the tier. §4 and §8 were on 8ea7ca74.

## 10. The sound guards that flip (P's rehearsal; the lead's 18:41 asks), measured (written 18:58 UTC by date -u)

Every figure here is tee-validate on the guards' own scenarios, on the stack's own build (wtN), with four sims:
- **base:** 9be9960e;
- **item 17 alone:** 51f304f1;
- **the pair:** 4e98a1f8;
- **the pair with valveSolve defaulted to Passes:** a scratch copy of the pair's sim with one default changed, never committed.

Telemetry was read with scratch validation targets ("tel", "audio" rms or peak over windows). They are filed under
`docs/handoffs/probes/item17-sound/`; run `tee-validate --sim <dir> <file>` from a tree at the stack.

### 10.1 P's two flips, reproduced exactly

| guard | base | item 17 alone | the pair | pair, valveSolve Passes |
|---|---|---|---|---|
| pickup-diesel-67 "idle is audible" (rms 8–14 s, ≥ −46 dB) | −42.66 | −42.65 | **−53.07** | −42.66 |
| diesel-20 "free rev loud enough" (peak, ≥ 0.08) | 0.08014 | 0.07299 | **0.06247** | 0.08014 |

**(c):** Passes gives the old values exactly, so the field is a clean switch.

### 10.2 The pickup's idle: a compressor surge that starts or does not

From p-idle-warm, on the pickup-diesel-67 archetype.

**Level in half seconds.** Item 17 alone and the pair agree within 0.05 dB from 0 to 4.5 s, reaching about −53 dB at
3.5–4.5 s. At 4.5 s item 17 alone jumps to about −43 dB and stays; the pair stays at about −53.

**The hold:** it acts **once** in the run, one sample between 0.5 and 1.0 s (cranking), taking off 2.29 Pa. Its count is 1
from 1.0 s to 14 s.

**The sound's sources at 10 s** (item 17 alone / the pair, dB at the listener):

| source | item 17 alone | the pair | note |
|---|---|---|---|
| exhaust radiation | −28.3 | −28.2 | the same |
| exhaust source 0 | −47.6 | −47.5 | the same |
| intake mouth | −53.8 | −60.5 | |
| engine bay, open (turbo, starter, combustion) | −32.4 | −45.0 | **12.6 dB** |
| mix level | −31.7 | −41.8 | |

**The surge flag** (tel.boost.flags bit 1), mean over 8–14 s: base 0.217, item 17 alone 0.217, **the pair 0**. Over
3–4.5 s it is 0 in all three.
- Boost is about 9 kPa in all three.
- Speed and manifold pressure agree within 0.1 % (78.5 rad/s mean).
- So the loud idle is the turbo's compressor surging at warm idle, and the exhaust is unchanged.

**The knife edge, on the base itself.** The build's stated air pressure was nudged in a scratch copy of content:

| air pressure | base: rms 8–14, surge | the pair: rms 8–14, surge |
|---|---|---|
| 101305 Pa | −42.7, 0.21 | −42.7, 0.21 |
| 101320 Pa | **−53.1, 0** | −42.7, 0.20 |
| 101325 Pa (as built) | −42.7, 0.22 | **−53.1, 0** |
| 101330 Pa | **−53.1, 0** | −42.7, 0.21 |
| 101345 Pa | −42.6, 0.21 | −42.7, 0.21 |

- Every run lands at about −42.7 or −53.1 dB, never between.
- Over these five airs the pair surges at idle 4 times and the base 3.
- **The pair does not make this idle quieter.** The base already flipped this coin on 5 Pa of air. The shipped guard figure
  landed "surging".

**The other knobs (19:32 UTC by date -u):** 5 Pa of air is one of three knobs that flip this coin. VER, measuring independently, flips it on the base and on the pair alike by moving the key's release 0.1 s; both trees give exactly the same two values, and the ten decibels sit in a 17.8 Hz line that is no engine order. VER's table is `docs/handoffs/ver-item17-sound.md` §2 (VER's path, 19:52; filed by the lead). N2 reads the flag as reverse flow through a nearly stopped compressor (machine.fm:1428), with the diesel 2.0 always in the loud state: `docs/handoffs/n2-idle-surge.md`. The lead's ruling (19:30): the pair stands as filed; the diesels' idle sound goes to the next window.

**Which is the right physics (read, not measured):** a light diesel's compressor surging steadily at warm idle, at a
pressure ratio of about 1.09, is not what a pickup sounds like at idle. The non-surging idle reads as the truer one. The
fault is that the idle's operating point sits on the surge line, a boost-model matter (N2's), not the valve's. **The
idle guard on this build passes or fails by luck on either tree.**

### 10.3 The free revs: a one-sample peak, not loudness

From p-free-rev, pedal floored 5–9 s.

| build | measure | base | item 17 alone | the pair |
|---|---|---|---|---|
| diesel-20 | rms 5–9 s | −38.17 dB | −38.18 | −38.19 |
| diesel-20 | peak 5–9 s (the guard) | 0.0801 | 0.0730 | 0.0625 |
| twin-turbo pickup | rms 5–9 s | −30.29 dB | −30.40 | −30.26 |
| twin-turbo pickup | peak 5–9 s | 0.190 | 0.271 | 0.267 |

- **Surge:** its mean over 5–9 s and 9–12 s is the same in all three on both builds.
- **The twin-turbo pickup's +44 %** comes with item 17's solve alone, not the hold.
- **One cause for both:** the converged flow changes the pulses' shape and phase. The crest of a single sample moves ±15
  to 40 % while the energy stays within 0.15 dB.
- **Not checked one by one:** the other 13 builds P lists over 3 %.

### 10.4 What I would do (d)

Neither mend the pair nor re-set the guards to the pair's figures:
- **The idle:** the valve is not the fault (10.2). The pickup's idle guard passes on a surging compressor on the base and
  would pass or fail by luck after a re-set. N2 should say whether the compressor should surge at warm idle with about 9 kPa
  of boost. If not, that boost-model mend settles the idle's level for both trees.
- **The free rev:** the guard reads a one-sample peak, which any change of pulse shape moves. The owner's "true levels" is
  better served by a window's rms or a peak over a short mean; that is L's and P's to choose.
- **What to put to the owner:** the pair does not change how loud these engines are. It flips a surge coin the base
  already flips on 5 Pa of air, and it moves single-sample peaks at unchanged energy. The table in 10.2 is what I would put
  to the owner.

### 10.5 The other sound movers (P's list), the pair alone against base (measured, written 19:04 UTC by date -u)

These are the builds P listed (P's rows compare the whole stack plus the bake). Here they are re-measured with **the pair
alone**: p-free-rev, tee-validate, base sim against the pair's sim, same content. The columns:
- **peak:** the guards' statistic, the largest sample;
- **rms 5–9:** the pedal-floored stretch;
- **rms all:** the whole 14 s;
- **limiter:** the output limiter's mean depth over 5–9 s, in dB.

| build | peak | rms 5–9 s | rms 0–14 s | limiter 5–9 s |
|---|---|---|---|---|
| air-cooled-flat-six-36 | 0.4337 → 0.4563 (+5.2 %) | -23.22 → -23.27 (-0.05 dB) | -26.05 → -26.06 (-0.01 dB) | 0.00 → 0.00 |
| big-block-74-pushrod-v8 | 0.6023 → 0.6302 (+4.6 %) | -19.13 → -19.13 (+0.00 dB) | -22.49 → -22.49 (+0.00 dB) | -0.09 → 0.00 |
| boxer-four-turbo-unequal | 0.1737 → 0.1853 (+6.7 %) | -30.22 → -30.25 (-0.03 dB) | -30.11 → -30.10 (+0.01 dB) | 0.00 → 0.00 |
| economy-four-15 | 0.2881 → 0.2524 (-12.4 %) | -28.79 → -29.09 (-0.30 dB) | -29.93 → -30.02 (-0.09 dB) | 0.00 → 0.00 |
| flat-plane-v8-39-twin-turbo | 0.6996 → 0.6984 (-0.2 %) | -17.74 → -18.01 (-0.27 dB) | -18.58 → -18.61 (-0.03 dB) | -1.52 → -1.88 |
| four-cam-v8-50 | 0.6969 → 0.6948 (-0.3 %) | -20.37 → -20.63 (-0.26 dB) | -23.13 → -23.26 (-0.13 dB) | -0.36 → -0.62 |
| rotary-twin-13 | 0.1638 → 0.1663 (+1.5 %) | -35.52 → -35.60 (-0.08 dB) | -39.51 → -39.71 (-0.20 dB) | 0.00 → 0.00 |
| rotary-twin-na-side-port | 0.7058 → 0.7058 (+0.0 %) | -22.02 → -21.80 (+0.22 dB) | -21.01 → -20.75 (+0.26 dB) | -5.69 → -5.29 |
| small-block-57-carb | 0.4147 → 0.4039 (-2.6 %) | -23.08 → -23.06 (+0.02 dB) | -27.44 → -27.40 (+0.04 dB) | 0.00 → 0.00 |
| straight-six-32-high-rev | 0.7041 → 0.7016 (-0.4 %) | -17.29 → -17.26 (+0.03 dB) | -18.61 → -18.63 (-0.02 dB) | -8.19 → -7.62 |
| straight-six-twin-turbo-30 | 0.1841 → 0.1730 (-6.0 %) | -31.28 → -31.38 (-0.10 dB) | -30.29 → -30.25 (+0.04 dB) | 0.00 → 0.00 |
| supercharged-v8-62 | 0.6990 → 0.5975 (-14.5 %) | -20.02 → -19.80 (+0.22 dB) | -24.10 → -23.88 (+0.22 dB) | -1.01 → 0.00 |
| turbo-four-20-gdi | 0.1482 → 0.1600 (+8.0 %) | -33.40 → -33.33 (+0.07 dB) | -32.61 → -32.60 (+0.01 dB) | 0.00 → 0.00 |
| twin-turbo-hot-vee-v8-40 | 0.2856 → 0.2359 (-17.4 %) | -29.37 → -29.33 (+0.04 dB) | -29.04 → -29.12 (-0.08 dB) | 0.00 → 0.00 |
| v10-52 | 0.6910 → 0.6843 (-1.0 %) | -19.42 → -19.42 (+0.00 dB) | -22.22 → -22.32 (-0.10 dB) | -0.91 → -0.86 |
| v6-35-na | 0.5609 → 0.5056 (-9.9 %) | -22.93 → -23.00 (-0.07 dB) | -25.06 → -25.11 (-0.05 dB) | 0.00 → 0.00 |
| v6-35-twin-turbo-pickup | 0.1904 → 0.2671 (+40.3 %) | -30.29 → -30.26 (+0.03 dB) | -29.64 → -29.63 (+0.01 dB) | 0.00 → 0.00 |

- **Loudness barely moves:** rms over 5–9 s moves at most 0.30 dB on all 17, and 14 of them under 0.1 dB.
- **Peaks move a lot:** −17.4 % to +40.3 %, up and down about equally.
- **The output limiter's depth** moves at most 0.53 dB. The supercharged V8 and the big-block go from just touching it to
  not.
- **VER's correction to this section (19:52 UTC by date -u):** three of these crests are not one-sample noise.
  - On the supercharged V8, the economy four and the NA V6 the pair's peak is lower at every start phase VER tried. The
    supercharged V8's peak is 0.693–0.699 on the base and 0.577–0.630 with the pair; its 99.9th percentile is 0.615
    against 0.495; it has 55 spikes over 0.6 in 3.5 s against none.
  - VER reads them as the passes' unconverged blowdown spikes, gone under the converged solve, with rms and mass per
    event unchanged (ver-item17-sound.md §4).
  - The twin-turbo pickup's +40 % is a coin, as at the idle.
  - My "one-sample noise" reading in 10.3 holds for the rest; for these three the crest change is systematic, and real.
- **So for the free revs:** the pair changes the waveform's crest, not the level a person hears, and the peak-based guards
  read the crest. This is the same finding as 10.3, now on every build P listed. The pickup diesel's idle (10.2) is the one
  real level change, and it is the surge coin.

## 11. The pair off by default: `g-valvesolve-default-0.patch` (written 01:35 UTC by date -u)

The lead ruled at 00:51 that the pair goes off by default in a small third window. The pair is not shown faulty: the
diesel's cut and the six's upshift read as coins (measured three ways). But the dual's running mean on a pull stands
unexplained, and the nightly combinations cannot judge the pair as they are built. The code stays.

- **The file:** `patches/g-valvesolve-default-0.patch`, one commit (0b92f624), sha256 `ff04e7a1050a15b3536cd7010954a5e99b6728658383c6b1b20fb759c7f7706d`. Base: the branch head 966c1896.
- **Trees:** sim 3c625e09, tests 06e020ef, docs 1af28f7c.
- **What it changes:**
  - `sim/spec/exhaust.fm`: valveSolve's default 1 → 0, with its help.
  - My two `ValveTest.cpp` cases state valveSolve 1.
  - `docs/parameters.md` and `docs/manual/parameters.md` made again (both identical, "Passes").
  - X's x-060-rate stays on the default (X, 00:54).
- **The prediction, checked:** this tree's samples equal the tip's with the pair's five sim commits reverted (9ac816a0,
  05841889, 8ff5a275, c40f7f19, ba0eb2b0) on **306 of 306** of [.simhash]'s list with the parts, the 83 among them.
  These are the old chain's values. Same hash and drive as [.simhash], through my scratch probe.
- **Lint:** ok.
- **The default tier: 986 of 988.** The two reds:
  - **host.sim.bakes:** the bakes' key, expected.
  - **host.sim.cases**, `EngineTest.cpp:636–637`: the turbo four's 6700 rpm top point is not hunting (boostSpread 0).
    It passes with the tip's own sim (pair on), and fails with the pair reverted and with main's sim 9be9960e. With the
    default-0 sim and the content as baked before the pair (6ced75ef's tables) it **passes** (29 assertions). So it is
    the stale bake: tables made under the pair, played with it off.
  - **Prediction:** both reds go green on P's re-bake of this tree. Not measured; P's bake will say.
