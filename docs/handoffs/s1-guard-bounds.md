# The guard's bounds: six builds of the long run it should not have stopped (S1, 24 Dec)

**PAUSED, 25 Dec.** Filed (04e6dd49), VER: GO; it waits for the owner. S1's whole state: the head of `s1-large-size.md`.


*[`patches/s1-guard-bounds.patch`](patches/s1-guard-bounds.patch), not applied. Figures are mine unless a name stands by them: dev build, Linux, the fuzz as the long run runs it (`tee-fuzz --seed N [--corners]`, 10 s).*

**The term that trips, in all six rows: `off(cyl[c].rvMass, 1.0f)` in `Engine::carried()`.** My bound was wrong and the engines were not diverging. `rvMass` is a running tally of the gas the intake has pushed back into its runner. Nothing caps it. I had held it to 1 kg, as if it were the gas in a cylinder.

## The six rows

| Row | Crosses 1 kg at | Restarts in 10 s | The most the tally reaches, left alone (kg) |
|---|---|---|---|
| corners 247 | 0.31 s | 188 | 37 |
| corners 133 | 0.32 s | 143 | 229 |
| corners 202 | 0.36 s | 19 | 163 |
| random 248 | 1.22 s | 1 | 1.6 |
| corners 248 | 4.44 s | 1 | 1.3 |
| random 227 | 4.73 s | 1 | 1.9 |

- **It crosses by under 0.03 % each time**, on the first sample past the bound.
- **The engines are cranked or stand stalled**, with gas leaking through open valves from the exhaust to the intake. Every sample adds to the tally.
- **Two shapes, one cause:** at three corners the tally reaches 1 kg within a third of a second, so each restart ends the same way. The restart does clear it; it climbs again. The integrator's candidate, a store the restart misses, is not what happens.
- **First red at c8c2b694**, my guard; 912dbbbb before it passes all six (K stepped through 227 and 247, I through 133, 227 and 248).

**What the old simulator did:** nothing went wrong. Corner 133 plays a quiet -44 to -57 dB for the whole run. With the guard it is silent 99 % of the time.

**What a person with such a build meets today:** silence, the key turned again and again for them, and "the engine diverged and was restarted" standing in the status line. Nothing ends it. That is the host's policy (`SimHost.cpp`, the crank-back after FLAG_FAULT), and the lead has given it to C.

## The mend

- **The tally is watched for a value that is not a number, and 1e12.**
- **Every other bound was measured, not only this one.** The first bounds rested on four builds at full throttle. Now each of the 52 stores was read at every sample of the long run's 400 builds and of the shipped builds (a tour each; a pull for those that are not parts). Any bound less than about a hundred times the most a store held is moved out.
- **A cylinder's gas is derived:** 1e10 Pa, the pressure's bound, in the largest cylinder the Spec has (30 l) at 200 K is 5200 kg, so 1e4. (30 l is the top of `engine.displacement`'s range for a whole engine, `sim/spec/engine.fm:43`, taken as one cylinder. A custom engine's bore and stroke, 0.25 m each at most, give 12.3 l. With the chamber at the lowest compression, 6, it is 36 l and 6300 kg: under 1e4 still.)
- **Cases:** the tally may climb (fails today); not-a-number planted in both masses; corner 247 cut to one second, in the fast tier (fails today, 43 restarts).

**It changes nothing that was approved:**

| | |
|---|---|
| The six rows | all pass; their audio is 912dbbbb's **to the byte** |
| The census of shipped builds (sound and speed hashed) | **0 of 306 move** |
| Each of the 52 stores planted with not-a-number, 1e18 and -1e18 | **156 of 156 told, once each** |

**The long run's own entries:** #222 and #224, red before, pass; so do the other fuzz entries of the nightly (six in all: seeds 1 to 6, and 100 to 299 random and at the corners).

**The whole tier on this file** (sha256 `04e6dd4925ceed304d096899354c5d7b0ef6e77ee47d108b0a6ca9076318a4e9`, on 132e7de, dev, Linux, 24 Dec 04:57 UTC): 1052 of 1053 pass, no compiler warning. The red one is `host.sim.bakes`, whose table waits for the bake of keys. **The nightlies of the valves, core, ECU, boost and the fuzz:** 27 of 27 pass.

## Why mend it, and not take the guard back

- **What it has caught that was real: one build.** Corner 205 (X-039, a supercharger's, known since 25 Nov): its intake pressure goes to infinity. The crank's own check stopped it before, too, 1319 times in 10 s; with the guard it is 571, and fewer of its readings are left not a number. Every other catch was a value planted by VER-S or me.
- **What taking it back would bring back:** a bad value planted in the engine changes its sound for good with nobody told, and on the default V8 one bad cylinder pressure is 50 faults in 50 calls and the key does not start it (`s1-seat-duration.md`, section 12).
- **It would not be cheaper:** either way `sim/` changes and the window's bake goes stale. Later commits of the window were tested with the guard in.

## How it got through

I ran the tier and the nightlies of the valves, core, ECU and boost. I did not run the long fuzz, and neither did the integrator's final check nor the lead's. **Entries #222 and #224 on my patch alone would have shown it:** the seeds are fixed, and c8c2b694 by itself fails them. VER-S found no fault on 400 random builds, but not with these seeds. My page gave the nearest margin as 0.16, from four healthy engines: that was a guess about "any engine".

**Before you file any change to `carried()`, or to anything it watches, run these three:**

1. `ctest --test-dir build-dev -R "nightly fuzz"`: all six entries, 10 minutes on four cores. A build the guard stops is a red row that names its seed; `tee-fuzz --seed N [--corners] --seconds 10` plays that one alone.
2. **A new store, or a new bound:** its margin over the 400 builds of seeds 100 to 299, random and at the corners (`probes/s1-guard-margins.diff.txt` is the scratch change that prints it; some 35 minutes). Under a hundred times, the bound is a guess: move it, or derive it. **A sum that only grows is no state: watch it for not-a-number.**
3. The `[.simhash]` census against the simulator before: 0 of 306 may move. A guard that does not trip changes nothing.

## Found on the way

**The tally itself, N1's** (`n1-runner-tally.md`). A cylinder draws its own pushed-back gas first, burned share and all. Written by hand into a stopped default V8, 2 g of burned gas a cylinder keeps it from starting; 0.5 g does not. The most any shipped build held was 2.9 g, on `tour-combo_findings_x029-rotary-tiny-primary`. I have not seen a shipped build fail to start by it.

## The table

What each store held at most, in SI units (rpm for the averaged speed, degrees for the valve events). X-039's two builds are left out: they do go to infinity. "Room" is the bound over the most held.

**What the bounds are of:** pressures in Pa, temperatures in K, masses in kg, flows in kg/s, shares and valve positions 0 to 1. **Ceilings in the code:** 3200 K in a cylinder, 1 for the shares, 1080 degrees for an event's angle. The others have none; their bound is taken from the most measured.

| Store | Fuzz, 399 builds | Shipped, 471 runs | Bound before | Bound now | Room, times |
|---|---|---|---|---|---|
| `cyl[c].p` | 9.5e+07 | 2e+07 | 1e+09 | **1e+10** | 106 |
| `work.peakMax` | 9.4e+07 | 2e+07 | 1e+09 | **1e+10** | 107 |
| `wall.pr[c]` | 8.9e+07 | 5.2e+05 | 1e+09 | **1e+10** | 113 |
| `ecu.one.speed.avg` | 8.3e+04 | 9e+03 | 1e+06 | **1e+07** | 120 |
| `two.cSet` | 5.9e+02 | 5.7e+02 | 1e+05 | same | 170 |
| `exh.b.net.d[i].mInF` | 3.7e+06 | 2.8e+05 | 1e+09 | same | 269 |
| `cyl[c].t` | 3.2e+03 | 3.2e+03 | 2e+04 | **1e+06** | 312 |
| `wall.tr[c]` | 3.2e+03 | 1.1e+03 | 2e+04 | **1e+06** | 312 |
| `boost.mach.telIcOut` | 3e+03 | 5.7e+02 | 2e+04 | **1e+06** | 333 |
| `boost.mach.shaft[t].omega` | 2.9e+04 | 2.1e+04 | 1e+06 | **1e+07** | 345 |
| `intk.run[i].qAbs` | 2.1e+08 | 7.7e+06 | 1e+09 | **1e+11** | 478 |
| `intk.pPlenum` | 2e+07 | 3e+05 | 1e+09 | **1e+10** | 505 |
| `vt.lab.dpOverlap` | 1.8e+07 | 3e+05 | 1e+09 | **1e+10** | 559 |
| `vt.dpOverlap` | 1.8e+07 | 3e+05 | 1e+09 | **1e+10** | 564 |
| `exh.mdotSlow` | 1.8e+02 | 1.6 | 1e+03 | **1e+05** | 570 |
| `burnK` | 1.5 | 1.2 | 1e+03 | same | 681 |
| `boost.mach.mIc` | 11 | 0.63 | 1e+03 | **1e+04** | 874 |
| `cyl[c].evo` | 1.1e+03 | 2.2e+02 | 1e+05 | **1e+06** | 926 |
| `cyl[c].edur` | 1.1e+03 | 4.1e+02 | 1e+05 | **1e+06** | 926 |
| `cyl[c].ivo` | 1.1e+03 | 6.9e+02 | 1e+05 | **1e+06** | 926 |
| `cyl[c].idur` | 1.1e+03 | 6.2e+02 | 1e+05 | **1e+06** | 926 |
| `boost.mach.bovAt` | 1 | 1 | 1e+03 | same | 1000 |
| `boost.mach.seqXfer` | 1 | 1 | 1e+03 | same | 1000 |
| `boost.mach.seqOpen` | 1 | 1 | 1e+03 | same | 1000 |
| `two.valve` | 1 | 1 | 1e+03 | same | 1000 |
| `boost.mach.bpOpen[t]` | 1 | 1 | 1e+03 | same | 1000 |
| `two.cy[c].reed` | 1 | 1 | 1e+03 | same | 1000 |
| `exh.prim[i].mInF` | 9e+05 | 2.1e+05 | 1e+09 | same | 1107 |
| `vt.pOil` | 5.2e+05 | 5.2e+05 | 1e+09 | same | 1934 |
| `two.cy[c].pc` | 4.4e+05 | 1.6e+05 | 1e+09 | same | 2284 |
| `heat.tSurf` | 3.7e+02 | 3.6e+02 | 2e+04 | **1e+06** | 2674 |
| `heat.tOil` | 3.2e+02 | 3e+02 | 2e+04 | **1e+06** | 3077 |
| `vt.tOil` | 3.2e+02 | 3e+02 | 2e+04 | **1e+06** | 3083 |
| `ecu.rpmRate` | 2.3e+05 | 4.7e+04 | 1e+09 | same | 4357 |
| `ecu.one.speed.rate` | 2.3e+05 | 2e+04 | 1e+09 | same | 4357 |
| `exh.sec[i].mInF` | 1.5e+05 | 7.8e+04 | 1e+09 | same | 6532 |
| `exh.pipe[i].mInF` | 1.4e+05 | 7.4e+04 | 1e+09 | same | 7117 |
| `cyl[c].m` | 0.99 | 0.0075 | 1e+00 | **1e+04** | 10136 |
| `exh.b.net.ends[i].qJet` | 8.8 | 1.3 | 1e+05 | same | 11414 |
| `cyl[c].bias` | 0.025 | 0.025 | 1e+03 | same | 40145 |
| `exh.tcWT` | 1e+07 | 2.5e+06 | 1e+12 | same | 98814 |
| `two.cy[c].reedV` | 8.2e+03 | 3e+03 | 1e+09 | same | 122234 |
| `wall.vr[c]` | 0.0058 | 0.005 | 1e+03 | same | 171733 |
| `exh.bookRatio` | 2.9e+03 | 4.1e+02 | 1e+09 | same | 341530 |
| `ecu.one.idle.integral` | 1 | 1 | 1e+06 | same | 1000000 |
| `ex.pumpPh` | 1 | 1 | 1e+06 | same | 1000000 |
| `exh.outR` | 8.1e+05 | 1.9e+04 | 1e+12 | same | 1232286 |
| `exh.outL` | 3.3e+05 | 2.3e+04 | 1e+12 | same | 3053435 |
| `intk.soundMs` | 3.1e+05 | 1.2 | 1e+12 | same | 3272251 |
| `heat.heatT` | 0.02 | 0.02 | 1e+06 | same | 50000000 |
| `cyl[c].rvMass` | 2.3e+02 | 0.0029 | 1e+00 | **1e+12** | 4366812227 |
| `boost.turbo` | 49 | 3.6 | 1e+12 | same | 20271639976 |
