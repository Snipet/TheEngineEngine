# U3: AIR and the outside air, for item 15 (10 Dec, 22:50 UTC by `date -u`)

Two patch files, made on a scratch tree: the tip 31dee767's branch with `d-item15-stage1.patch` (ten commits) and
`d2-x085.patch` applied by `git am`, clean. Apply in this order, after those:
- `patches/u3-item15-outside-air.patch` (sha256 9e12b026...): the outside air's line.
- `patches/u3-redline-sketch.patch` (sha256 077ab900...): the redline AIR sizes by, and the mirror's map labelled.
On that tree: `tee-view-tests all` 173 of 173, `tee-ui-tests all` 74 of 74.

**What there was.** spec/env.fm has `pressure` (50 to 110 kPa, default 101325, "Air pressure") and `temperature`
(233 to 322 K). Neither is marked hidden (whether a frame page lists them I did not check); no altitude field. AIR had
no page for them, and U1's stand-in (b02ea957) held ambientP at 101325 and said "moves the car's drag only".

**The design (patch 1).**
- The outside air is a line of its own under the charge path, always, by the air box where the air comes in:
  "OUTSIDE AIR 70.0 kPa, 20 C: about 3010 m (9880 ft) in the standard atmosphere"; "sea level" within 20 m;
  "below sea level" over 101325.
- The height is the pressure altitude of ICAO's Standard Atmosphere (Doc 7488/3, the same as ISO 2533:1975), its
  troposphere, both ways: `air::isaPressure(m)`, `air::isaAltitude(Pa)`. The test checks Doc 7488's table at 3000,
  5000 and -500 m, and round trips.
- What the engine loses, only as the app computes it: the dyno source's predicted peak torque, and how it stands
  to the prediction before ("PREDICTED PEAK 182 Nm, 31 % under the one before"). A change of the air is such a
  change. Nothing else is derived; where it does not fit, the comparison goes, then the figure.
- A press on the line selects it, and its page holds env.pressure and env.temperature ("Outside air").
- U1's stand-in leaves: the absolutes are over the stated air again, and its line is gone.
- The case: `ui.air.outside`. It fails without the patch (no line; the air box's absolute held at sea level).
  Picture: out/ui/air.outside.png (70 kPa, the frame's narrowest stage).
- Seen acting (a throwaway SimHost probe on that tree): the default V8 at full throttle reads a manifold of
  99.3 kPa at 101325 and 69.1 kPa at 70000.

**What read wrong against what landed (patch 2).**
- The redline: AIR sized its compressor mirror at the layout's redline plus the trim. The simulator resolves a
  custom engine's `redlineSpeed`, a diesel's piston-speed limit and the ECU's (`tel.engine.redline`). AIR now takes
  `tel.engine.redline` when there is one, and mirrors the stated `redlineSpeed` otherwise (`ui.air.redline`).
- The map: machine.fm's sizing moved to a design point and compressor.fm's map was refitted, so AIR's mirror is an
  older rule. Without the Scope's map the panel now says "A SKETCH, NOT THE SIMULATOR'S" in its corner. A new mirror
  is NOT attempted: a page of machine.fm's sizing, worth a window of its own.
- Hidden keys: AIR and EXHAUST hold no text entry or focus. Third patch, on U1's u1-demo-twostroke.patch:
  `patches/u3-demo-twostroke-port.patch` (4ea22bbe...), T's turn in the demo, a changed build re-reads the Scope.
- U2's rev limits (u2-rev-limits.md): the live `tel.engine.redline` AIR now reads is that rule. Its fallback without
  telemetry mirrors only the stated `redlineSpeed`, not TUNE's limiter, piston speed or a diesel's: when U2's
  `revLimitOf` lands, it is one line in resolveAir to call it. EXHAUST reads no redline.
