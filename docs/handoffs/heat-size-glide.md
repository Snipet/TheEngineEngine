# The sizes of a rotary and a two-stroke, dragged by hand: cost and proposal (HEAT; the lead's order of 1 Jan, 12:00 UTC)

**PAUSED, 1 Jan, by the owner's word. This is a beginning, not the page that was asked.** No code is written; what was tried is a throwaway copy of the simulator, its difference below.

## What is silenced today, and who can reach it

`Build::remade` (`host/src/Build.cpp`) asks for a silence at each of these nine on a custom rotary or two-stroke, because the engine makes itself again each half second they move (`shapeInPlaceOk()`, `sim/engine.fm`: false for both kinds). By reading, `EngineSidebar.cpp`, `liveFields()`:

| field | rotary | two-stroke |
|---|---|---|
| `displacement` | shown | shown where bore and stroke are 0 |
| `bore`, `stroke` | hidden ("no pistons"); written by a file or the assistant, it makes an engine for nothing | shown |
| `rodLength`, `pistonMass`, `rodMass`, `rodRecip` | hidden, the same | shown |
| `place` | shown, each rotor's | hidden |
| `flywheelInertia` | shown | shown |

ENGINE's four handles reach none of them: a rotary and a two-stroke keep today's drawing (IE-3, `ie3-pilot-on.md`, 7). They are reached by the column. Ports and pipes of a two-stroke, and a rotary's ports, already go in place.

## Measured (one run, one machine; over window (C), `sim` c32be379)

Each field dragged by 15 % over 2.4 s on an idling engine, `rotary-twin-13`, `rotary-3`, `two-stroke-mx125`, `two-stroke-triple`, 22 rows:
- **Today: 5 engines made and 2.77 s of silence in every row,** the whole drag and 0.37 s after it.
- **The throwaway copy, in which both kinds take their sizes in place as a four-stroke does: 0 engines made in every row; none stopped.** The speed after the drag stays near the idle's own (`rotary-twin-13` 787 to 810 rpm; today 711 to 868).

**NOT MEASURED, and not to be read from those rows:** what the glide SOUNDS like. The probe meant to go past the silence and did not (its scratch document kept the host), so the sound was silent in the copy too. The audio thread's time was not readable either: the nights ran beside it.
**`rotary-3` with `flywheelInertia` 0.12 never started (0 rpm): my start value, not a finding; its rows are void.**

## The next step, exactly

1. In the probe (`probes/heat-drag-sizes.cpp.txt`) detach the scratch document (`q.attach(nullptr)` before `q.set`), run it again: ticks, thumps and loudness of the glide against the idle.
2. The engine at the drag's end against the same build opened so: every field, as card N1's case does for the four-stroke.
3. The block's time in the drag, the machine quiet. The bake: none expected, for a build at rest is the same; to be shown on the shipped builds to the bit.
4. Then the proposal, by reading so far: **in place for all nine, no second engine and no crossfade;** some 25 lines of `sim/engine.fm` and the silence's list in `Build::remade` shortened. What stays silenced: the counts (`rotors`, `tsCylinders`, `tsFiring`). What is H2's to be asked: the rotaries' idle, and the size alone as an edit (`h2-size-alone`).
5. IE-3 is to be told what comes out, for its pictures; not told yet.

## The throwaway difference (`sim/engine.fm` at c32be379)

```diff
--- now/engine.fm	2027-01-01 11:30:46.000000000 +0000
+++ pro/engine.fm	2027-01-01 12:02:02.321063400 +0000
@@ -1083,8 +1083,8 @@
         }
         if (moved != 0)
         {
-            vTotal = smSwept * (float)lay.n;
-            boreSq = expf(0.33333333f * logf(1.2732395f * smSwept));
+            vTotal = smSwept * (lay.rotary != 0 ? 2.0f : (float)lay.n);
+            boreSq = lay.rotary != 0 ? 0.09f : expf(0.33333333f * logf(1.2732395f * smSwept));
             lastSwept = smSwept;
             boreStroke();
             airSizes();
@@ -1102,6 +1102,15 @@
             rodRatio = rr;
             for (int c = 0; c < lay.n; ++c)
                 cyl[c].setup(smSwept, smCR, rodRatio, lay.rotary, lay.cyc);
+            if (cycleUse != 0)
+            {
+                for (int c = 0; c < two.n; ++c)
+                {
+                    two.cy[c].setup(&spec.engine, bore, strokeUse, 0.5f * rodRatio * strokeUse, smCR);
+                    two.cy[c].exhaustEdge(two.exDur);
+                }
+                two.vd = two.cy[0].sc.vd;
+            }
             // (the valves' areas go with the bore: a rod alone moves none of them)
             // (on the way by the bore alone; where the size has landed, whole, as a fresh start makes them)
             const int there = smSwept == swept && smBs == bs ? 1 : 0;
@@ -1136,8 +1145,10 @@
             geo.derive(&spec.engine);
         mm.setup(&spec.engine, &geo, bore, strokeUse, rodLen, smCR, jFly);
         shake.setup(&spec.engine, &geo, mm.mRec, mm.sc.r, mm.sc.lam);
-        fric.setup(&spec.engine, vTotal, strokeUse, lay.rotary);
+        fric.setup(&spec.engine, cycleUse != 0 ? (float)lay.n * two.vd : vTotal, strokeUse, lay.rotary);
         wall.size(bore, cyl[0].vd, lay.n);
+        if (lay.rotary != 0)
+            wall.setupRotary(cyl[0].vd);
         dyno.j = customUse != 0 ? mm.jMean : jFly;
         crankInertiaHeld(dynoOn);   // (running: readControls has set dynoOn for this block)
         massUsed = massSig;
@@ -1249,7 +1260,7 @@
     {
         const float swept = sweptOf();
         const float scale = swept / lay.swept;
-        const float vT = swept * (float)lay.n;
+        const float vT = swept * (lay.rotary != 0 ? 2.0f : (float)lay.n);
         const float kPipe = expf(0.45f * logf(fmaxf(scale, 1.0f)));
         // (the pipes' diameters and the machine's volume asked for, not set: stepped at once they clicked, +10 % at a bore of
         // 83 to 92.5 mm the roadster's idle's output 0.035 to 0.616 for three samples (IE-3, 22 Dec); they ramp there in
@@ -1277,7 +1288,7 @@
             pipesLand = 1;
         }
         pipes();
-        work.setup(lay.n, swept, lay.cyc);
+        work.setup(lay.n, cycleUse != 0 ? two.vd : swept, lay.cyc);
         massesInPlace();
         boost.designSpeed(fuelUse != 0 ? (spec.ecu.ratedSpeed > 0.0f ? spec.ecu.ratedSpeed * 9.5492966f : ecu.redRef) : -1.0f);
         boost.peakSpeed(&spec.ecu, spec.engine.compression);
@@ -1518,7 +1529,7 @@
     // dial). A rotary's ports and size and a two-stroke's sections are remade, after a rest, as a layout is
     bool shapeInPlaceOk()
     {
-        return lay.rotary == 0 && cycleUse == 0;
+        return true;
     }
 
     // A custom engine's layout from its geometry (spec.engine's banks, pins, revolutions, places; or its rotors), over
```
