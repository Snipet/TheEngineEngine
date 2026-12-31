# A stopped engine takes the dials that ease at once (S1, 31 Dec)

`patches/s1-dials-at-rest.patch`, sha256 `c9d7b34b3c583bd74d137ea4ed67bfa7e3282ccdfaddbe6834cadd5b7fdcf3da`. **Its base:** 1d41b0ad, `c-after-first-v2`, **`heat-same-engine-v2` d43d7721, which it needs.** Plain `git am`; it goes on last over the next window's whole order, too. Reader: VER3. It lands behind HEAT's.

## The fault

A build opened, or a dial turned, on a stopped engine could start with the last build's dial still easing over, some 0.3 s into the start. A stopped engine was configured only for another layout, fuel, air, size or geometry. The dials that ease in a running engine (80 ms) were left to ease: the exhaust's four, the turbo's two, the cam, the compression, the bore over the stroke. A low item: **6 of the 305 shipped builds, opened over the stopped default, all exhaust parts,** and any of those dials turned by hand.

## The cure

`dialsMoved()` asks about those nine, too (`easing()`), each within 0.001. The engine is then configured at once, as for a size. It stays the same engine only because HEAT's patch draws the cylinders the same way at each configure; without that, a turned dial would make another one.

The reference has the same gap and keeps it.

## The checks (measured, on this tree)

- **Every shipped build over the stopped default:** 6 of 305 with a dial on its way before, up to 0.6 off; **none after.** None configures itself again at rest.
- **The tier:** 1103 passed, 2 failed, 0 skipped of 1105. `ui.build` and `host.sim.bakes`: the tables' keys, but for one check in the second, `EngineTest.cpp:642`. That one HEAT's page names as red with HEAT's patch alone.
- **The census against HEAT's: 6 of 305 move, the same six exhaust parts.** Not one other.
- **Two cases** (`DialsAtRestTest.cpp`): eight dials turned on a stopped engine, each where a fresh start has it, on the same cylinders; and three engines stopped with their dials in place, left alone. The first is red without the cure, a check for every dial.
- **Not run:** the nightlies. **Not caught by a case:** the ninth dial, the turbo's size, is in the cure and in no row.

Probe: `probes/s1-dials-every-build.cpp.txt`.
