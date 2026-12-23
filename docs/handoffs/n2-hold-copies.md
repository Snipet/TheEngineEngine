# N2: first.json's held turbo step at 1796 rpm: where 384.2 comes from, and judging it over copies

23 Dec, from 05:51 UTC (`date -u`). Asked by the lead at 05:50, from G's finding (nine copies, one over).
Scratch runs only. The patch is tests-only: docs/handoffs/patches/n2-hold-copies.patch.

## 1. Where 384.2 comes from (measured)

**It is the simulator's own reading, pinned, not a sourced figure.**
- It is N1's 20 s hold on `main`'s sim (26 Nov, d586682c), recorded in docs/plan/integration-queue.md:1723.
- It was written into the case at cde897ca (26 Nov 05:18): "1796 rpm ... now 383.4 after 27.1 s held (N1's 384.2
  held 20 s)".
- The only source near it is the cited band for a 2.0 L turbo four's peak, 333 to 368 N m
  (docs/measurements/validation/2026-11-25-*). The pin is already above that band.

**Probe.** A local, uncommitted copy of `heldTurboStep` was used: the outside's temperature nudged, the sim
directory and the build file chosen by environment. It was built into tee-host-tests and run nine times per tree
(0, ±0.01, ±0.03, ±0.05, ±0.07 K, G's nudges). The host is today's (9358a6a5). Old trees came from `git archive`.
The file was restored afterwards.

| sim tree | first.json | mean ± sd (N m) | over 391.88 | at 0 K |
|---|---|---|---|---|
| cde897ca (sim 1ff0fce0), the pin's | cde897ca (ab03f152), the pin's | 385.28 ± 1.20 | 0/9 | 383.41 (cde897ca's own "383.4 after 27.1 s") |
| d586682c (main, sim f23337cc) | d586682c | 385.28 ± 1.20 | 0/9 | 383.41 |
| cde897ca | bake fcc5ff53, 703032e5, 738d5f70, 6ced75ef (each) | 385.28 ± 1.20, bit for bit | 0/9 | 383.41 |
| cde897ca | **bake ba279ff6** (22 Dec) | **390.78 ± 0.86** | 1/9 | 391.50 |
| cde897ca | bake f7ad62d5 | 390.78 ± 0.86 | 1/9 | 391.50 |
| cde897ca | ba279ff6's knock-limit table alone on 6ced75ef's build | 389.62 ± 0.55 | 0/9 | 388.44 |
| cde897ca | ba279ff6's intake cam map alone on 6ced75ef's build | 385.85 ± 1.17 | 0/9 | 383.90 |
| ba279ff6 (sim 67b78c96), the bake's own | ba279ff6 | 390.52 ± 1.32 | 1/9 | 390.05 |
| the tip 82bbabce (sim e206eb4d) | the tip (f7ad62d5's) | 390.52 ± 1.32 (the same draws) | 1/9 (392.95 at +0.03 K) | 390.05 |

**Read:**
- Today's host reproduces the pin's own figure to the digit, so no host change moved the case.
- Every sim change since the pin moves it by −0.3 at most.
- The **+5.5 N m** is one named, intended change: the bake **ba279ff6** (22 Dec, "the bake for the simulator window
  (sim 67b78c96)"). It re-baked first.json's knock-limit table (+4.3 alone; for example, row 0's third cell from 12.4
  to 2.5) and its intake cam map (cells 2 and 3 from 55 and 50 to 60; +0.6 alone).
- The four bakes before it changed only their keys at this point.
- The pin was never made again after that bake. It is stale for an intended change, so it is made again, not loosened.

## 2. The mend: n2-hold-copies.patch (tests only, tests/host/EngineTest.cpp)

**Written down before it was run:**
- `heldTurboStep` takes a temperature nudge dT, as the X-060 case does.
- The 1796 rpm case runs five copies (0, ±0.02, ±0.04 K). Each must not be spooling. The **median** is judged within
  2 % of **390.5**, the tip's nine-copy mean.
- The comment carries the history above, and the reason the pin moved.
- Predicted: a median of about 390, and about +40 s on the nightly.

**Measured, on the tip 82bbabce** (tests 13d63dcd):
- The five copies read 390.1, 389.9, 391.1, 391.0, 390.0. Median **390.1**; held 24.3 to 34.1 s; none spooling.
- 35 assertions passed.
- The case took 74.8 s. One copy averaged 9.9 s in the probe, so the case adds about 1 minute, not the 40 s I
  predicted.
- **The coin's chance, from the nine draws.** The old case put one draw against a 2 % bound, 1.4 N m beyond its
  mean, and failed 1 time in 9 here. The new case puts the median of five (sd about 1.25 · 1.32 / √5 ≈ 0.74) 7.8 N m
  from the bound: more than 10 sd. That is a judgement on a normal model, not a measured rate.
- **The guard is the same as before.** The default 0.6 s read of 239 N m fails it by 38 %.

- **Sha256:** 62e27ef17ae8bdf5ed32ba6aea404252feb2fe525136608dbce6527037e7d797.
- **Applies to:** tip 82bbabce (`git apply --check`).

## 3. Every other row of host.sim.nightly near its bound

Running: the whole `[sim][nightly]` set once with expanded assertions, then nine copies on each row found within a
quarter of its bound. To be filled.
