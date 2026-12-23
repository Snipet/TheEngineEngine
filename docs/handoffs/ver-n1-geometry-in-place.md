# VER: N1's geometry in place (`n1-geometry-in-place-029.patch`), the second measurement

*Filed by the lead, verbatim from VER's message of 22 Dec 12:55 UTC (VER pushes nothing).*

22 Dec, Linux container (4 cores), dev preset. Nothing pushed.

## The trees

- 8ea7ca74 + `item17-pair-stack-8ea7ca74.patch` (66dac7c4, six commits, plain `git am`): sim 4e98a1f8, tests 40386dd9.
- \+ `n1-geometry-in-place-029.patch` (e0a7d0d8, one commit, plain `git am`): sim 762afb2d, tests 31e1e316.
- Both as the lead stated. Build: 0 warnings.

## VERDICT: GO WITH

GO with one mend before it lands: finding 1, a default-tier red the patch makes. Finding 2 is the patch's own predictions, missed against their nulls. Both are stated, not hidden.

## Findings

1. **MEDIUM, MEASURED. A new default-tier red, `combo.fast-1`.**
   - Where: DecisionsTest.cpp:478, reported at Report.cpp:144.
   - What fails: "engine.custom / default / keyfields: 1 fields apart (written while stopped against initialised over): nMade 2 against 1".
   - Cause: the new `nMade` counter is a module field. Writing `engine.custom` while stopped configures once more than initialising over the build does.
   - Mend (one line, the owner's choice): name `nMade` among the decisions test's allowed fields, as the revision counts are; or keep the counter out of the instance the test compares.
   - Not in the lead's expected list.

2. **LOW to MEDIUM, MEASURED. The page's predictions, missed against their nulls (no stall anywhere).**
   - My drags: the roadster; bore and stroke +10 %, rod 133 to 170 mm, piston mass +30 %, flywheel +50 %; each at 60, 10, 4 and 2 writes a second over 1.5 s; at idle and on the bench (dyno at 2500 rpm, pedal 0.4).
   - Plus the small-four's displacement dial, 1.6 to 1.8 L.
   - Result: 44 drags, none reaches state 0, `nMade` constant (no remake during any).
   - **Idle** (null -1.8 %): rod -5.5 % (60/s over 1.5 s) and -6.0 % (2/s), against "within 5 %".
     - Bore, stroke, masses and flywheel: -1.7 to -5.4 %, within their bounds.
   - **Bench** (null -1.7 %): bore at 4 and 2/s -4.7 and -5.2 %; stroke -3.6 to -6.0 % at every rate; rod at 60, 4 and 2/s -4.1 to -5.2 %; against "within 3 %".
     - Masses and flywheel: -1.8 to -2.0 %, met.
     - The slow rates dip more than 60/s on several fields.
     - JUDGEMENT on the cause, not measured: at slow rates each write is a large step, and its rest makes the sizes at once (throttle area, plenum, pipes) after each step.
   - **The dial at idle:** the small-four's own idle swings -13 % in its null. The drag adds 1.3 to 3.7 points, within the bound.
   - N1's bench setup may differ from mine (V's script, its pedal). By N1's own rule these are misses to state, with their cause found, not bounds to widen.

3. **LOW, MEASURED. The 42 fields are not the whole of what configure() makes.**
   - Method: a full-instance diff, the custom-against-table null's method. Every schema field, in place against fresh, leaving out what moves in either run over 0.5 s.
   - Cases: roadster bore 0.086; small-four dial 1.8 L and 1.4 L; turbo four bore 0.090; roadster flywheel 0.20. Each at 2.5 s and at 8 s.
   - **Equal everywhere, though not in `kMade`:** `ecu.idleRpm`, `showRed`, the boost machine's sizes (turbo four), `fric`, `wall`, `shake`, `geo`, `work`, every cylinder, every runner and header.
   - **Not equal:**
     - (a) The reference exhaust's builder network, `exh.b.net.d[0..3]` (diam, area, y, z), keeps the build's size after a dial change, still at 8 s: 0.03520 m against fresh 0.03661 (1.8 L) and 0.03367 (1.4 L). It does no work a sample on exhaust model 0 and is rebuilt from the bore when model 1 is applied, so it is not heard. But it is not "to the bit".
     - (b) The intake runners' wall-loss cache `dWall` stays 3.5e-6 m short of the final diameter, under its 1e-5 m refresh (duct.fm:358). Their loss filters then differ from fresh by about 1e-6.
     - (c) `boost.mach.comp[*].mc` on the NA roadster differs 7 %. It is the compressor's choke flow "now", from the inlet's air at the last sizing: running state, not a fault.
   - **What the 42 leave out, by kind:** the builder network; cylinders other than 0 and 3; runners and headers other than [0]; the boost machine; `fric`, `wall`, `shake`, `geo`, `work`; `ecu.idleRpm`.
   - Cure: add (a) to the list, refresh `dWall` when a shape lands, and compare the whole instance as the custom-against-table case does.

4. **LOW, MEASURED. Two of my mutations fail no test.**
   - **M3: a rotary's edges taken without the ports-shut guard. NO TEST FAILS.** The skipped or doubled event the guard prevents has no case.
   - **M5: a two-stroke's port tables rebuilt without `exhaustEdge`. NO TEST FAILS.** Likely an equivalent mutant: the next control step sets the edge from the power valve.

5. **LOW, JUDGEMENT. Test time.**
   - Each geometry case makes its own player (`fresh`), so a compile per case, against rule 3's "one compile a process".
   - Six default cases take about 90 s here. The two-stroke case takes 30.7 s alone on this box, over 30 s; this box runs about 1.7 times slower than the others'.

## Read (2), line by line against the design

- **In place:** bore and stroke as the swept volume (and the dial's), rod, masses, flywheel, place[], a rotary's port edges, a two-stroke's ports. Its pipe is rebuilt alone. Matches the design.
- **Remade:** counts, banks, pins and firing, by `layoutDue`, 0.15 s after the last change or 0.5 s after the first. `configure()` resets the clocks.
- **The glide:** the dials' `kDial`. `glide()` lands within 1e-4 or when a step stops moving it.
- **The sizes:** made at rest once landed, or at the 0.5 s cap.
- **Mid-cycle:** `Cylinder::setup` sets `vd`, `vc` and `rr` only. The next step's `dv = vNew - v` includes the jump, and `u = p v / g1 + dq - p dv` (cylinder.fm:493, :663). Mass and energy are kept; the jump's work goes into the gas and not to the crank, as stated.
- **Realtime:**
  - FMinus's effect check (`src/ir/Effects.cpp`) refuses any allocation reachable from `process` (marked `[[clang::nonblocking]]`, engine.fm:2532). So a compile proves no allocation on the audio path.
  - It does not check loops. The new and newly reached code has no `while`. Its loops are bounded by `lay.n`, `two.n`, `MAX_CYL` and `ENGINE_MAX_BANKS`.
  - `massesInPlace()` runs every 16 samples while a shape moves. Its CPU was not measured (no tee-bench run).
- **Minor:** `layoutDue()` sits behind short-circuit `||` terms in the `cutWant` condition, so its rest clocks do not advance in a block where an earlier term is true. Harmless: a remake is due then anyway.
- **EngineTest.cpp:700 (the lead's :775):** a named list extended by eight signature fields (`laySig` … `massUsed`), which by construction differ between custom (non-zero) and table (zero). No bound widened.

## Claims (3)

- **No stall:** my 44 drags (finding 2) and the patch's rod drag. Met; the margins are as in finding 2.
- **To the bit, the 42:** the patch's two default cases pass. The full instance: finding 3.
- **`[.simhash]` with the parts:** 306 builds on sim 4e98a1f8 and on 762afb2d, the same binary (`TEE_CORE_SIM`), TEE_SIMHASH_PARTS=1. 306 against 306 lines, 0 differ. Met.

## Mutations (4), each run, then restored

| # | mutation (sim/engine.fm) | result |
|---|---|---|
| M1 | the bench's load term not set before the inertia is taken (`massesInPlace`) | GeometryInPlaceTest.cpp:56 (the bore case stalls: speed under 30) and :132 (rod drag) |
| M2 | no 0.5 s cap on a layout (`|| layWait > 0.5f` out) | :165 (stream: at least 3 remakes during it) |
| M3 | a rotary's edges taken without the ports-shut guard | NO TEST FAILS |
| M4 | the sizes never made at rest (`sizesInPlace` not called) | :67 (18 fields) and :70 |
| M5 | a two-stroke's port tables without `exhaustEdge` | NO TEST FAILS (likely equivalent) |

## The whole default tier (5)

768 entries; 764 pass. The four reds:
- `host.sim.bakes`: EngineTest.cpp:1345, five cases (the bake's key). Expected.
- `host.sim.cases`: EngineTest.cpp:611, `REQUIRE(p.boostHunting)` (the pair's). Expected.
- `ui.build`: DynoLimiterTests.cpp:92 and :95 (4844 rpm marked; the pair's dyno.limiter). Expected.
- **`combo.fast-1`: DecisionsTest.cpp:478 / Report.cpp:144, `nMade` (finding 1). NEW, made by this patch.**
