# g-stated-lengths: a stated pipe length heard the same however the build was loaded (G, 31 Dec)

**WITHDRAWN (69a72980, as filed at 04:46): its default tier is 1100 passed, 4 failed, 0 skipped of 1104.** It broke "model 1 at its defaults is model 0 in the engine": exhaust.engine-1 and -all, depths 2.41, -0.74 and 0.69 dB on layouts 5, 10 and 12, wanted 60; identical to the bit on 1d41b0ad. host.sim.bakes (knockLimitCurrent) and ui.build (bake state) were red too. I first put them down to the 54 moved builds: WRONG. The tables' key holds the simulator's source hash (`Bake.cpp`, knockKeyOf: `sim->sourceHash()`), so any `sim` change makes them stale. They are red for v2 too, whose census moves nothing: the window's bake owes them, as on every `sim` step before (ver-g.md: "the tables are keyed to the simulator, which this step changes"). Model 1 laid out as the reference must carry the reference's history, line timing and all, and that mend took it off. Sections 2 and 5 describe that withdrawn mend. A narrower one, laid out as the reference keeping the reference's timing, is in section 7 and is being measured.

The lead's ask (03:50 UTC) on HEAT's finding (`heat-headers.md` section 13). (1) Reproduce it on 1d41b0ad and say which state of the pipes carries over, and whose it is. (2) The smallest mend, and what it moves on the census. (3) A case. (4) File it over 1d41b0ad. Predictions and reads, each written before it was run: `g-predictions-24dec.md`, from 03:52Z. Everything here is MEASURED on Linux, in scratch trees at 1d41b0ad, unless marked.

## 1. What carries over: each builder pipe's delay, through the clear

**Reproduced.** I gave `first.json` `exhaust.primLen` [0.5 x4] (scratch only). The core field case was red on 333 fields, the torque case red. With the file as shipped both were green (511 of 511).

**The field case cannot see it.** Its 333 fields are the ones that hold still 2.5 s on (boost.mach 325, ecu.one 3, listen 3, ex.stPh 1). The pipes' state moves on both runs, so it is left out.

**Found by copying state between the routes** (a scratch probe, never filed). Right after the load, before the first block, chosen fields of route 0 (written after the default) are taken from route 1 (initialised over the build). Then the torque case's run follows: noise and biases paired, 1500 rpm floored, the 5 to 6 s mean.

| route 0 takes from route 1 | route 0, N m | route 1, N m |
|---|---|---|
| nothing | 234.813624605 | 235.221095471 |
| every builder duct field (`exh.b.net.d`) | 235.221095471 | 235.221095471 |
| `mInF`; `rF ageF dPrevF`; both (`fd` is no field) | 234.813624605 | 235.221095471 |
| **`dNom` alone** | **235.221095471** | 235.221095471 |

My prediction named `mInF`: **a miss**. The carrier is the pipe's delay itself, read at the clear.

**The mechanism.**
- The builder clears its pipes before it sizes them, on the engine's configure (`slots.fm` build, `settleIt` 0), as the reference does. `Duct::clear` times each steepening line (`fd`, `rF`, `ageF`, `dPrevF`) for the `dNom` the pipe still holds, which is the last engine's.
- A cleared line holds zeros. Timed shorter than the new pipe, the reader only catches up and the sound is the same. Timed longer, the first pulse leaks out as a ramp: the "energy put in that was never given" of `network.fm`'s note on `settle`.
- The delays at the clear (samples, dumped):
  - route 1 holds the build's own cold sizes: first.json 198.5 to 223.9, its stated copy 132.3 to 149.2;
  - route 0 holds the default V8's: 198.5 to 223.9;
  - the stated copy sizes to 135.0 to 152.3, shorter than route 0's timing and longer than route 1's.

  So only route 0 ramps. Without the stated length, first.json's sizes equal the default V8's, which is why nobody met it.

**Whose:** mine. It lives in `sim/exhaust` (`Duct::clear`, `XNet::clear`), not in HEAT's walls. HEAT's 04:00 narrowing (`settle()` after `pipes()`) agrees.

## 2. The mend, and what it moves

**Tried first and wrong: `Duct::clear` timing every line for 4 samples.** The routes came equal, but `ref.null` went red in all ten entries (quick: large-diesel truck 2.3 dB, v8 bench 3.2 dB deep, wanted 100). `Duct::clear` is also the clear of the model-0 pipes, and those must match `sim/ref`, which clears by its own old delay, history and all. Its census figure (105 of 305) is void.

**The mend, the builder alone** (`network.fm`, about 20 lines):
- `XNet::clear` clears each used pipe, then times its line for 4 samples, a new pipe's delay, as after an init.
- `settle`'s timing goes into the same helper (`timeLine`), with no change to what it does.
- The model-0 pipes keep `Duct::clear`'s own timing.

**First.json with primLen, after the mend:** 235.221095471 on both routes; route 1 did not move. The core `[models]` cases pass, 511 of 511, with and without the stated length. `ref.null` quick is green; the full ref.null is in the tier below.

**The census** (`[.simhash]`, `TEE_SIMHASH_PARTS=1`, which lists 305 builds; 1d41b0ad's sim against the mend's, one binary, shipped content):
- **54 of 305 move:** 22 archetypes and their 22 `parts/engines/`, `first`, `boost/turbo-four`, two findings (x004, x021) and six packs. That only builder builds can move holds by construction, since the mend is in the builder's code alone; I did not read each build's model.
- My prediction was 40 to 90: held.
- Engine speed at the end of the census drive moves -3.6 to +4.4 rad/s. The largest moves are on the engine parts: economy-four +4.41, kei-660 -3.63, turbo-four +3.36. first.json moves +2.24 rad/s, the same as archetypes/turbo-four-20-gdi, which it is.
- None of the 251 others moves.
- *Not run:* any listening; the moved builds' sound beyond the hash.

## 3. The case

`tests/sim/exhaust/RebuildKindTest.cpp`: **"every stated exhaust length is heard the same loaded alone and loaded after another build"**, `[exhaust][engine][rebuild]`, default tier, 18 s.

**What it checks.** Ten lengths, each stated short on a build that uses it:
- the five a build leaves implied at 0: primLen, colLen, mainLen, mufLen, tailLen;
- the five with a length of their own: gateLen (with an external gate), resLen (with the packed bottle), linkLen (with a resonator), and crossLen and postLen (on the hot vee).

**Three routes:** initialised over the build; written after the default, as the application opens it; and written over the same build with that pipe long, initialised (the flags case's "after another"). The routes are paired as the core case pairs them: both noise streams written before the key and again in its first block, with the cylinders' biases. **Compared:** the output's bits from the key, 1.3 s, floored the last 0.2 s. The gate's run is floored 1.5 s, because shut, its pipe is not heard; at 1.5 s it stands 0.14 open. **And heard:** each stated length's sound differs from the build at its own length, so no row is empty.

**Red on 1d41b0ad's sim, for primLen, colLen and mainLen** (the steepening pipes), 161 of 162 assertions. **Green on the mend, 162 of 162.** My prediction held, with one change: crossLen and postLen were the same even before the mend.

**How it came to this form (each tried):**
- The third route was first "the long build configured by a block, then the build written over a running engine". That was apart for every length on both sims, the non-steepening ones too, so it tested another thing (section 4).
- resLen with resonator 1 was not heard (the quarter-wave stub has no bottle).
- gateLen floored 0.2 s was not heard.

## 4. NOT MENDED: a wider route slip, 42 of 305 builds, partly mine

I paired each shipped build's two routes as the case does and hashed the census's 3 s (idle, floored, off):
- on 1d41b0ad, **44 of 305 apart**;
- on the mend, **42 of 305**. The two it mends are the unequal boxer and its engine part.

The 42: bike-cruiser; five combo findings (x001, x025, x029, two x038); 22 `engines/*` (bike-vtwin-45, inline-8, ref-03, ref-09, ref-11, ref-12, ref-15, rotary-3 and -4, triple-tplane, twin-180, v10-90, v16-45, v4-65, v4-90, both v6-90s, vr6, vtwin-60 and -90, w12, w16); eight `exhausts/*` and six `parts/exhausts/*`.

**First traces (torque judge, scratch):**
- `exhausts/straight-pipes`: 506.667 against 506.683 N m. Copying all of `exh.*` equalises it, and so does the builder's state with `exh.model`, `seenRev` and `seenSig`; no smaller set does.
- **On the application's route the exhaust goes through its own fade.** At the load route 0 holds model 0 (the default V8's), and its first block faded to the quiet (`fadeG` 0.43 after it) and rebuilt by `apply()`, settled. Initialised over itself the exhaust configures at once, no fade, unsettled.
- `bike-cruiser`: copying `exh.*` equalises it too.
- `engines/vr6`: copying `exh.*` only narrows it (512.40 to 515.54 against 516.67). Something outside the exhaust carries too: not mine, not yet looked at.

**Whether the application should open a builder build over the default by the fade or by a configure is a design choice. It's the lead's to rule.** I have not mended it. Its size: straight-pipes 0.016 N m, vr6 4.3 N m (part of that outside the exhaust). Why the stated-length case is not caught by it: not read.

## 5. What a person hears of it, and why builds that state no length move (the lead's 04:58)

**The lead's ruling:** this is a `sim` change that moves shipped builds, so it wants a values bake. Its place is the next `sim` window, before P's values bake (after C's gate), not the turbo window.

**Measured (a scratch probe, `[.ghear]`).** The 54 moved builds, each on the application's route (the census's shared player), on 1d41b0ad's sim and on the mend's. Three windows of the left channel:
- the key's first 0.5 s;
- 2 s of idle, from 2.5 s;
- a blip: 0.2 s floored, then 1.3 s off.

Each window is read A-weighted and in octaves from 31.5 Hz to 8 kHz, dB. **The yardstick:** the same build on the same old sim, with the noise seeded after the first block (HEAT's kind 2: another moment of the same engine, which nobody would call another sound).

| window | the mend's change in A, median / most of 54 | kind 2's, median / most | the largest band change: mend / kind 2 | the mend over kind 2 in A |
|---|---|---|---|---|
| the key's first 0.5 s | 0.00 / 0.32 | 0.59 / 2.74 | 2.53 / 6.01 | 0 of 54 |
| idle 2 s | 0.04 / 0.95 | 0.05 / 0.33 | 3.00 / 3.08 | 18 of 54 |
| blip 1.5 s | 0.11 / 2.64 | 0.12 / 4.50 | 3.30 / 5.46 | 25 of 54 |

**first.json, dB, the mend less the old** (A, then 31.5 to 8 kHz). The kind-2 row is the yardstick, against the same old run:

| | A | 31 | 63 | 125 | 250 | 500 | 1 k | 2 k | 4 k | 8 k |
|---|---|---|---|---|---|---|---|---|---|---|
| key 0.5 s, mend | 0.00 | 0.00 | 0.00 | 0.00 | +0.01 | 0.00 | 0.00 | 0.00 | 0.00 | 0.00 |
| key 0.5 s, kind 2 | -0.20 | +0.37 | +0.24 | +0.41 | -0.71 | -0.94 | +1.29 | -0.06 | -3.02 | +1.63 |
| idle, mend | +0.13 | +0.07 | +0.09 | +0.08 | +0.76 | +0.20 | -0.17 | -0.08 | +0.07 | -0.02 |
| idle, kind 2 | -0.04 | -0.04 | -0.05 | +0.03 | -0.20 | -0.41 | +0.24 | +0.05 | +0.10 | +0.03 |
| blip, mend | +0.30 | -0.40 | +0.28 | +0.39 | +0.89 | +1.58 | -0.77 | +0.29 | -0.32 | -0.15 |
| blip, kind 2 | +0.62 | -0.37 | +0.14 | +0.42 | +0.25 | +4.25 | -0.03 | +0.57 | -0.14 | -0.32 |

**The worst of the 54:**
- **By the key's window**, `parts/engines/flat-plane-v8-39-twin-turbo` (its archetype second, 0.22):
  - key: A +0.32, 250 Hz -2.53 (kind 2: +1.69, 250 Hz -2.35);
  - idle: A -0.95, 250 Hz -1.73 (kind 2: -0.33, -0.66);
  - blip: A +1.08, 31 Hz +3.13, 500 Hz +2.05 (kind 2: -0.07, +1.23, +0.29).

  It is the one build where the mend's change stands over its yardstick in all three windows.
- **By the blip**, `boost/turbo-four`: A -2.64, 1 to 4 kHz -2.2 to -3.1 (kind 2: -4.50, -5.5 to -4.6). Its key window and its idle are the same to 0.16 dB.

**What a person hears, my reading of these figures (nobody here can hear).** The key's first moments are the same on first.json and the turbo four (to 0.01 dB); the most there is 0.32 dB A, on the flat-plane. After that the engine is at another moment of itself. Over the 54 the levels differ by about what a second start of the same engine differs by. Across the 54 no band moves more than a second start's largest (3.30 against 5.46 dB). But on single builds the mend can stand over its one yardstick: the flat-plane V8 twin-turbo's 31 Hz on the blip, +3.13 against +1.23. *Not run:* the cameras, the car, any other speed.

**Why builds that state no length move at all.** On the application's route (the default, then the build), the builder's lines were timed for the default V8's delays: 198.5 to 223.9 samples on its primaries. That is the last engine's, not the build's.
- Where a build's own pipe is shorter (a hot pipe, a short one), its first pulse leaked out as a ramp. Where it is longer, nothing happened. That is why 54 move and 251 do not.
- **It was a fault, not another choice:**
  - the builder starts its pipes unsettled on purpose, "as the reference starts its pipes", so that model 1 at its defaults is the reference (`exhaust.fm`, `builderPipes`);
  - the reference's own start after its init is timed for 4 samples (`network.fm`'s note on `settle`);
  - so the timing meant was 4 samples, and the default V8's delays were only what the last engine happened to leave.
- The mend gives the meant one on every route.
- **Model 0's pipes still carry what was before them** (`Duct::clear` by its own `dNom`, as `sim/ref` does). That is the reference's and cannot be reached from here.

## 6. The wider route slip: ruled (the lead's 04:58)

**Laid against form A (HEAT, 05:39):** `heat-same-engine-v2.patch` 4a961ed2 closes none of the 44 by HEAT's run of the same pairing (44 before, the same 44 after). That is as it must be: the pairing writes the cylinders' biases and the noise in both routes already. So what remains is the exhaust's own (straight-pipes, the cruiser: `exh.*` carries it) and, for the VR6, something outside the exhaust that nobody owns yet. By the ruling, the exhaust's part is mine to mend over form A, as a patch of its own. **Over form A, the case's `noise.rs` lines need `// lint: moment` (HEAT's lint rule 14).** g-stated-lengths-v2 is over 1d41b0ad, without form A, so it does not carry them yet.

First lay it against HEAT's same-engine form A, when HEAT files. My probe of the routes is `docs/handoffs/probes/g-routes.cpp.txt`, given to HEAT. On form A I run it and count how many of the 42 remain. What remains is the exhaust's own and mine to mend over form A, as its own patch, with the case's routes widened to every model-1 build. Not before.

## 6b. The 42 by exhaust model, and the VR6's carrier (31 Dec, 06:20)

**Measured (scratch probe on the census's route, `exh.model` read 0.05 s after the load): 41 of the 42 run exhaust model 0. Only `combo/findings/x029-rotary-tiny-primary` runs model 1.**
- Model 0's pipes are the reference's. They time their lines by their own old delay, and `sim/ref` does the same, so `ref.null` holds them to it: v1's trial in `Duct::clear` broke all ten ref.null entries. So their exhaust part is the reference's load order, not mendable in `sim/exhaust` without a ruling.
- My section 4 said straight-pipes was "partly mine". That was read before I knew its model, and its first trace named builder state. Both are now in question, to be read again.

**The VR6 (model 0), outside the exhaust.** Route 0 takes route 1's whole state right after the load (my copy probe), torque at 1500 rpm floored:
- with everything copied the routes are equal;
- with the exhaust alone, 515.54 against 516.67 N m;
- **taking any one of these twelve away parts them again:** `bore`, `customUse`, `cyl`, `dyno`, `ecu`, `fric`, `jFly`, `lay`, `mm`, `redBase`, `shapeUsed`, `smSwept`;
- the twelve with the exhaust are not enough either; only the whole state is;
- the derived values printed (bore, smSwept, customUse, shapeUsed, redBase, jFly) are equal on both routes from the first block on.

**x029-rotary-tiny-primary, the one model-1 build of the 42** (on v3's sim, torque judge): 316.446 against 316.072 N m. Copying `exh.*`, `exh.b` or `exh.b.net.d` from route 1 changes nothing, so its torque gap is outside the exhaust. Whether the exhaust also parts its sound, under the engine's own gap: not separable by this probe.

So the first block reads state the last engine left in several units before it is derived again: more than one carrier, set by route 0's order (the default V8, then the VR6 written over it). Which line reads which: not yet traced. **Named as far as this:** the engine's own state in `sim/engine.fm` and its units (cylinders, ECU, friction, dyno, mechanics, layout), not `sim/exhaust`.

**RULED (the lead, 06:21):**
- (a) model 0's exhaust keeps the reference's order, not mended: the null's rule stands over it;
- (b) no route-slip patch from me: by what can be measured nothing of the exhaust's is apart, and the one limit stands as written (the torque reads the engine, not the exhaust's sound beneath it);
- (c) the carriers outside the exhaust (section 6b's twelve units) are HEAT's, a card behind form A. HEAT has the probe (`docs/handoffs/probes/g-routes.cpp.txt`, sent 05:04). Their size is 0.2 % of the VR6's torque, and the application always takes one route.

**VER-G (06:23): g-stated-lengths-v3: GO, no condition** (ver-g.md section 47; probe `docs/handoffs/probes/verg-stated-lengths.cpp.txt`).
- *Measured there:* the case 162 of 162, red for each of primLen, colLen and mainLen alone; identity green; census 305 of 305 the same. Six builder builds with six stated lengths, after four engines: 180 of 180 as loaded alone (76 apart without). Typed on a running engine: 15 of 15 the same bits as before.
- **Low, written as found:**
  1. the mufLen and tailLen clause of `statesLength()` is held by no case: taken out, the case is green. first with either, loaded after `engines/ref-00-single`, would hold it;
  2. 40 samples in place of 4 passes too: the case holds "not the last engine's", not the 4 itself;
  3. my words: `combo/findings/x038-boost-tiny-tailpipe` does state a tailLen, on the reference's exhaust (model 0), so this clause never reaches it; its hash does not move.
- **For HEAT's card:** my 42 are after the default only. With no length stated, first and the roadster (model 1) are apart after the single; the hot vee and the flat-plane twin turbo after the diesel or the single. straight-pipes and the VR6 stay apart with a stated length. These are the reference's order kept by the builder laid out as the reference, as ruled (a).

## 7. v2: the reference's timing kept where the builder is laid out as the reference (31 Dec, 05:20)

**Why v1 could not land.** "Model 1 at its defaults is model 0 in the engine" is ruled on route 1 (renderRoute1). It wants the builder, laid out as the reference, to carry the reference's history: "built at every configure, so its pipes carry the reference's history" (`exhaust/EngineTest.cpp`). Model 0's pipes time their lines by their own old delay. Any builder line timed otherwise parts the two:
- v1 (4 samples always): 2.41, -0.74 and 0.69 dB on layouts 5, 10 and 12;
- a trial that sized the builder once before the clear: the same figures, so that is no way out either.

**v2** (`sim/exhaust/network.fm`, `slots.fm`):
- `XNet::clear` times each used pipe's line for 4 samples **only when the build states one of the lengths a layout would imply**: primLen, colLen, mainLen, mufLen or tailLen, any element over 0 (`statesLength()`, read as the builder builds).
- A build that states none is laid out as the reference and keeps the reference's timing.
- A stated length makes the builder no longer the reference's pipes, so the reference's history has no claim on it.

**Measured on v2 (scratch tree, then the clean one):**
- first.json with primLen: 235.221095471 on both routes;
- the core `[models]` cases: 511 of 511, with and without the length;
- "model 1 at its defaults is model 0": identical to the bit;
- the new case: 162 of 162 (red on 1d41b0ad: primLen, colLen, mainLen);
- **the census: 0 of 305 move.** No shipped build states one of those lengths, so no bake is wanted.

**What is left out, said plainly.** A build that states none of those lengths still starts by its load history, as the reference does (section 1's mechanism). So do builds that state only a length with a default of its own (crossLen, postLen, resLen, linkLen, gateLen); those pipes do not steepen, and the case shows them equal on 1d41b0ad. That history is part of the wider route slip (section 4), laid against HEAT's form A first, as ruled.

## The filing

**`docs/handoffs/patches/g-stated-lengths-v4.patch`, over 1d41b0ad**, two commits (d4b8fc05, v3's, then 95f0a940), sha256 b4527add120531c2ef1373980acd7729e70d137a8ee5dbebbcfb092d409872aa, filed 06:28Z. Ruled by the lead at 06:25.
- **v4 is v3 with one row more, tests only.** **The `sim` tree is ad54db94 in both v3's commit and v4's**: the `sim` diff is empty, so VER-G's GO on v3 carries for the code.
- **The row** (VER-G's low 1): first with `mufLen`, and with `tailLen`, stated 0.2 m, written over `engines/ref-00-single`.
  - With the clause `mufLen` / `tailLen` taken out of `statesLength()`, exactly those two rows go red (193 of 194). Put back, 194 of 194; the case takes 20.5 s.
  - `exhaust.engine-1`: passed, 59.0 s. `exhaust.engine-all`: passed. `scripts/lint.sh`: clean.
  - Over form A it applies by `git am -3`, and HEAT's `scripts/lint-seed.py` passes on the file there. On 1d41b0ad that lint flags only line 117, the older seeded helper, which HEAT's patch rewrites.
- **VER-G's other two lows:**
  - (2) 40 samples in place of 4 passes too. Not a fault, and no card: a cleared line timed at or under its pipe's delay only catches up, so any timing up to the shortest pipe's delay is the same sound. The case holds "never longer than the pipe"; 4 is the reference's own after an init.
  - (3) the words on x038: closed on this page (section 6b and VER-G's lows, above).
- **The figures read on v3's sim, which v4's is, byte for byte:** the default tier on f446e2da, 1102 passed, 2 failed (the tables' key: `host.sim.bakes`, `ui.build`), 0 skipped of 1104; the census 0 of 305; the exhaust's 17 nightlies 17 of 17. The tier was not run again for the row.
- **VER-G (06:30): v4 GO** (ver-g.md section 47). Measured: 194 of 194 in 21 s; with the clause taken out, both new rows red and nothing else; with the tail's part alone out, the tail's row alone. Low 1 closed. P has it in v3's place: sim ad54db94 alone, 88a49907 over N1's v2.
- **Replaced:** v3 (20cc99f6) by v4; v2 (3788df1a) by v3. **Withdrawn:** v1 (69a72980).
