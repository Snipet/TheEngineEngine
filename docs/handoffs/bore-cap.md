# The bore cap: valves and runners never used wider than the bore (D, the integrator; 21 Dec, 11:2x-12:xx UTC)

The owner ruled at about 11:14 on 21 Dec: "Cap valves and runners at the bore". The lead's form under it (the queue,
36f32848):
- the stated value is kept in the Spec and the build file;
- the value USED is capped at the bore;
- a telemetry bit says so, as `boreRaised` does.

The fields are `valve.dIn`, `valve.dEx` and `intake.runnerBore`. The lift isn't capped, and my proposed fractions (0.55
and 0.45 of the bore) are not ruled.

This page is the design note with its predictions, written first, then the measurements. **It is docs only.** The
change is a scratch patch for the next sim window: `sim/` is frozen until then, and nothing under it is pushed.

## The predictions, written at 11:2x UTC before any measurement

1. **The content scan:** 0 shipped builds or archetypes (167 builds and 139 parts) state a `valve.dIn`, `valve.dEx` or
   `intake.runnerBore` wider than the engine's bore.
2. **The null with the cap:** all 306 builds bit-identical (`[.simhash]`), so no baked value moves.
3. **X-089 with the cap** (the valve and the runner AT the bore, 32 mm on the 50 cc corner): **still diverges**, in the
   eight-field reduction and in corners 200 at 110 kPa (drive 200) and at 101325 (drives 203, 204, 215).
   - My reasoning: the loop's gain comes from the plate orifice's infinite slope at zero difference with the plates shut,
     and a 32 mm runner on a 50 cc single still has a small impedance.
   - Confidence about 60 %.

## 1. Every shipped build read against its bore: none is over (prediction 1 held)

- **The run:** a hidden run-only probe (`[.borescan]`, not kept) loads each of the 306 build files the way the app does.
  It starts each one and reads the engine's `bore` with the stated `spec.valve.dIn`, `dEx` and `spec.intake.runnerBore`.
- **The result:** 84 builds state a valve or a runner. **0 are over their bore.**
- **The widest, as a share of the bore:**

  | build | intake valve / bore |
  |---|---|
  | parts/engines/big-bore-70-pushrod-v8 | 56.0 mm on 104.8 mm, 0.534 |
  | parts/engines/supercharged-v8-62 | 0.523 |
  | engines/bike-twin-360 | 0.500 |
  | archetypes/vr6-28 and parts/engines/vr6-28 | 0.494 |

  The exhaust valves are all under 0.45.
- **Runners:** no shipped build states `intake.runnerBore` except `combo/findings/x040-intake-tiny-runner`, a finding's
  build under the 8 mm floor.
- **So no shipped engine is moved by the cap,** and nothing comes to the lead first.

## 2. The null: bit-identical on every build (prediction 2 held)

- **The run:** `[.simhash]` with `TEE_SIMHASH_PARTS=1`, one binary. Frozen copies of today's tip's sim (36f32848, sim
  tree 1ff0fce0) against the same with the cap.
- **The result:** 306 builds (167 and 139 parts), **0 differ**. Both runs passed (86905 assertions each).
- **Why it must be so:** `fminf(stated, bore)` returns the stated value itself whenever it is at or under the bore.
  - Where nothing is over the bore, the engine is the same to the bit.
  - So no baked VALUE moves. The bake's keys move with any change under `sim/`, as always.
- **Also on the cap's tree:**
  - `[air]`: 9 cases, 2769 assertions, passed.
  - lint: ok (592 sources).

## 3. X-089 with the cap: it does NOT diverge (prediction 3 was WRONG)

`tee-fuzz` on frozen copies. "Cap" is the tip's sim with the patch; "tip" is today's sim. The builds are unchanged:
they still STATE 80 mm. The cap uses the bore, 31.7 mm here.

| case | tip | cap |
|---|---|---|
| the eight-field reduction (the lead's), drive 200, 10 s | FAILED: 1085 restarts, at rest at 2.64 s | **ok** |
| corner 200 at 110 kPa, drive 200 | FAILED: 728 restarts, at rest at 5.73 s (the soak's) | **ok** |
| corner 200 at 101325, drive 203, 12 s | FAILED: 297 restarts, at rest at 11.44 s | **ok** |
| corner 200 at 101325, drive 204 | FAILED, the same | **ok** |
| corner 200 at 101325, drive 215 | FAILED, the same | **ok** |
| corner 200 at 101325, drives 200 to 215 (16) | — | **16 ok** |
| corner 200 at 110 kPa, drives 200 to 215 (16) | — | **16 ok** |
| X-039's corner 205 | FAILED: 1319 restarts, at rest at 0.27 s | FAILED, identical |

- **Correction (N1, 21 Dec):** the loop named below and in x089-air-box-loop.md is not X-089's mechanism. With no box
  (`intake.trumpets` 1) the reduction still fails: the closed runners are pumped up (101 to 830 kPa in 0.6 s). The cap's
  result stands as measured, but why it cures is N1's to show: by N1's read it shrinks the back and forth.
- **My prediction was wrong.** At the bore, this geometry's runner is 6.4 times smaller in area. Its impedance is 6.4
  times larger, and the plates' loop no longer reaches a gain of 1 in any of the 32 drives tried.
- **Corner 205 is not this family's.** Its valve.model and intake.model are both 0, which read no stated valve or runner,
  so the cap can't touch it. Its fault is a non-finite torque at 0.27 s: X-039 stays as it is.
- **What it says for X-089's line** (the lead's rule of 21 Dec): the line can leave the table the day the cap lands.
  - The cases that made it (the reduction, corner 200 under drives 200, 203, 204 and 215) pass with the cap.
  - **But the loop's cure is still owed for itself** (N1's, x089-air-box-loop.md section 2). The explicit box-to-plates
    loop is unchanged.
  - The cap only keeps the fuzz's legal draws below the gain the loop needs. 32 drives are not a proof that no legal
    geometry (a big-bore single with ITBs and wide runners at the bore) can reach it.
  - So I'd keep a fuzz case of the reduction (above) with the cap, as the regression, until N1's cure.

## 4. Where the cap is taken, and the bits

**One bore, the engine's own:** `Engine::bore` (engine.fm:165, set in `configure` by `boreStroke`). It's the bore every
other site already reads:
- the valve head: `vt.events(…, bore, …)` → `ValveLab::apply` → `Head::setup(valves, bore, dIn, dEx, …)`;
- the runners: `intk.runners(lay.ports, lay.bike, bore, rate)`.

Neither part reads any other bore.

On the lead's "the bore after its own 10 mm floor": **the engine's bore has no 10 mm floor.** It follows from the swept
volume, which is floored at 30 cc a cylinder (engine.fm:435). So the smallest bore is about 26.8 mm, at bore/stroke 0.5.
The 10 mm and 8 mm floors are the snorkel's and the runners' own (intake.fm:39). The runner's cap is taken after its
8 mm floor, `fminf(statedBore(runnerBore, 8 mm), bore)`; since the bore is never under 26.8 mm the order doesn't matter.

**The sites** (the patch's four files):
- **`sim/valvetrain/area.fm`, `Head::setup`** (the valve model's):
  - `dIn = dInSpec > 0 ? fminf(dInSpec, bore) : fi * bore;` and the same for `dEx`.
  - `heldAtBore = (dInSpec > bore ? 1 : 0) + (dExSpec > bore ? 2 : 0)`.
  - **Per valve, as the owner said it:** a head's every intake valve is the one `dIn`, so each is held at the bore. A
    multi-valve head's several valves, each at the bore, would not fit side by side in it. The ruling caps each valve,
    not their sum, and the fractions that would cap the sum stay a proposal.
- **`sim/valvetrain/valvetrain.fm`, `telemetry`:** `t->heldAtBore = lab.head.heldAtBore` (0 under valve.model 0, which
  reads no stated valve).
- **`sim/intake/intake.fm`, `runners`** (N1's):
  - `dRun = fminf(statedBore(spec->runnerBore, kRunnerBoreFloor), bore)`;
  - `runnerHeld` (model 1 only, where `runnerBore` is read at all) into `tel.intake.boreRaised` as its bit 4.
- **`sim/spec/telemetry.fm`:**
  - the new field **`tel.valve.heldAtBore`**: "Valves held at the bore: stated valves wider than the cylinder's bore,
    used at the bore: 1 the intake's, 2 the exhaust's; 0 none";
  - `tel.intake.boreRaised`'s help gains "4 the runners held at the cylinder's bore (wider than it)".

**Who reads what:**
- A rotary's "bore" is the program's fixed 90 mm and its valves are 80 mm at most, so it is never held.
- A two-stroke breathes through ports and states its header as `tsHeaderDiam`. Whether its cylinder (cylinder2.fm)
  reads the valve head or the runners at all was not checked here: T to say. The null holds on its builds either way.
- The inspector shows the two bits: the UI's, after the window.

**Its case** (`tests/sim/core/BoreCapTest.cpp`, `[core][engine][borecap]`, two cases, 46 assertions, green):
- The supersport 600 (67 mm bore), stated 80, 75 and 80 mm:
  - the Spec keeps the stated values;
  - the head's `dIn` and `dEx` and the runner's area are the bore's;
  - `heldAtBore` is 3 and `boreRaised & 4` is set.
- The same build with a 50 mm runner and its own valves: used as stated, nothing held.
- **The break** (the two `fminf`s taken out, the rest kept) fails :35, :36 and :37 (3 of 46).

## 5. The exhaust's primaries: a like field, no like case (said, not capped)

- **A like field:** `exhaust.primD` (range 0 to 0.12 m, sim/spec/exhaust.fm:39), with `primStepD` up to 1.5 times it. A
  two-stroke's `engine.tsHeaderDiam` runs 15 to 80 mm. A primary can be stated far wider than its cylinder's bore.
- **No like case seen:**
  - Corner 200 itself states 120 mm primaries on its 31.7 mm bore. With the cap (valves and runner held) it passes all
    32 drives above, its primaries still at 120 mm.
  - No fuzz failure in the nightly's 100 to 299 (17 Dec) names an exhaust primary.
- The exhaust has no plate against a box, which is the loop that needed the small impedance. That is a read, not a
  measurement of the exhaust's own stability with wide primaries.
- So it isn't capped: the owner's word names valves and runners. If the lead wants it watched, a fuzz case of corner 200
  with the valves and runner under the bore and the primaries at 0.12 would hold it.

## 6. The patch for the window, and its readers

- **`docs/handoffs/patches/i-bore-cap.patch`:** one commit, 190 lines, sha256
  ff215ef7e72ad398b6d2c12441498956d70cea896034d7483af34a7af26bcdd2.
  - Files: sim/valvetrain/area.fm, sim/valvetrain/valvetrain.fm, sim/intake/intake.fm, sim/spec/telemetry.fm, and the new
    tests/sim/core/BoreCapTest.cpp.
  - `git am` on 36f32848 gives the tree 642755c4f880f9c519735e5bbc9404eae7b30a23, checked in a clean worktree.
- **Readers:**
  - **N1** for intake.fm (`runners`, the runner's cap and bit).
  - **The valve model's owner** for area.fm and valvetrain.fm (`Head::setup`, the telemetry line).
  - **X** for the fuzz: it keeps drawing inside the declared ranges, unchanged; the model caps. Its corners will now often
    run with valves and runners held (any corner whose 80 mm meets a small bore), and `heldAtBore` / `boreRaised & 4` say
    which.
  - **The UI owners:** the two bits, for the inspector.
- **For the window:** re-apply on that tip, the null (`[.simhash]` with the parts) and the case's break again, and the
  nightly's four fuzz tests (100 to 299, corners and random), naming any seed that changes.
