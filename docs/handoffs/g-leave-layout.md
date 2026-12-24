# G: a size at the layout's given its own on a running engine bangs: `g-leave-layout.patch`

Card G, filed 24 Dec 09:39Z. A SIMULATOR patch, a document only: the integrator lands it. Found by VER-G while reading
`g-junction-step` (an old fault, on the tip with and without that patch); taken by the lead's ruling of 08:25Z.
Scratch: G's `duct/predictions.md` (each prediction stamped before its run, the misses with them).

- **The patch:** `docs/handoffs/patches/g-leave-layout.patch`, two commits, sha256
  `491275778558ca02892145abd96a3154180181b835377526bbbede674e73a174`. It goes on `dc132538`
  (`git am`, checked on a fresh tree: tree `614fba9e`, sim `c6a31b65`; `scripts/lint.sh` ok on it). It and
  `g-junction-step.patch` apply over each other in either order (they touch different parts of `slots.fm`).
- **Commit 1** (`sim/exhaust/slots.fm` only): `XBuild::glideOwn`. A size whose reading as its own or the layout's
  differs between the glided description and the owner's is held where it is; the rebuild under the fade takes it
  whole (`build()` snaps it).
- **Commit 2** (`tests/sim/exhaust/LeaveLayoutTest.cpp`, and `exhaust.engine-3` in its `CMakeLists.txt`): the case.

## The fault

A person gives a size that stood at 0 (the layout's) its first value while the engine runs. That changes the
builder's signature (`Exhaust::sig`), so the system is rebuilt under the exhaust's short fade. But the size also
glided (`XBuild::glide`) from the stored 0 toward the new value, and the pipes still playing until the fade is down
took that glided value at once: a bore or a length of nearly nothing (a bore raised to its 10 mm floor). The sound
for those few milliseconds is a bang. It is the leaving of 0 that bangs, not the new value: two values give the same
figure to the digit for `mainD` and `tailLen` (`mufLen` 3.03 and 2.88). Nobody had met it, because every listening states the sizes before the engine starts.

## The list: every field whose 0 means the layout's

`spec/exhaust.fm` has 19: 15 sizes (`primLen primD primStepAt colLen colD colVol mainLen mainD crossD resD mufSize
mufLen bypassD tailLen tailD`; the muffler's size is the layout's at -1, a collector's volume and the primaries' step
are "none" at 0) and 4 tables (`primaryTo` -2, `collectorTo` -1, `sides` 0, `exitAt` -1). No other field has such a
value. The tables do not glide (a kind's rebuild); they are in the case because they are on the list.

The case's figure: idle on the bench, the field's first entry written at 3 s; the loudest sample in the 0.5 s after
the write over the larger of the loudest before it and the loudest once settled (1 s after it to 6 s). The bound: 1.5
times the larger of 1 and **the fade's own**, the same figure for a rebuild with nothing new to build (the
crossover's bore on these one-sided builds).

| given its own, on the tip | `first` | roadster | economy four |
|---|---|---|---|
| the fade's own (the bound) | 0.72 (1.50) | 1.51 (2.27) | 0.86 (1.50) |
| `mainD` | **13.8** | **19.8** | **18.5** |
| `tailLen` | **5.7** | **12.7** | **11.4** |
| `mufLen` | **5.0** | **8.7** | **7.9** |
| the other 16, the worst | 1.44 (`primD`) | 1.79 (`tailD`) | 1.17 (`tailD`) |
| given back to the layout's, the worst of 19 | 0.95 | 1.70 | 1.07 |
| **with the hold**, given its own, the worst of 19 | 0.93 | 1.52 | 0.93 |
| **with the hold**, given back, the worst of 19 | 1.02 | 1.70 (`tailLen`, as on the tip) | 1.05 |

- The tip fails 9 of 114 rows (the three sizes on the three builds, all given their own); the hold passes 114 of
  114. The default case (first, given its own, 19 rows, 38 s) fails on the tip at 13.8 and passes with the hold.
- **Going back to the layout's does not bang** on these three builds (the worst 1.70 on the roadster, its fade's own
  1.51). By my reading, the glide runs down from the stated size and the fade is down before it is small (not
  measured). The hold covers going
  back too, by the same test.
- **An earlier read** (the probe, written at 4 s, the loudest of 4 to 9 s): `primD` on the economy four 3.37, and
  `tailD` on first a corner 180 times the engine's own with the loudness 0.82. Neither is over at the case's moment;
  both are held by the same test. The roadster's `tailD` reads 1.79 on the tip (under its bound, 2.27), 1.51 with
  the hold.
- **The roadster's fade's own is 1.51 at 3 s:** any rebuild there, at that moment, is that loud by itself (no write:
  0.98; the crossover's bore written at 4 s: 1.03, at 5 s: 0.94). It is the rebuild under the fade, not this fault, and
  is not changed here.
- **Two bounds of mine were wrong before this one, and are said:** first, "the loudest 4 to 9 s under 1.5 times the
  loudest before" read a smaller muffler's louder steady sound as a bang (`mufSize` 0.4 on the economy four, 1.50 on
  both trees). Then a fixed 1.5 failed the roadster on 31 of 38 rows that were only its fade's own. Each restated bound
  was written before the case ran on it.

## The older exhaust (model 0)

It reads none of these fields. Its sizes come from the layout (`lay->tailD` and the rest), and a write rebuilds only
the builder (`checkSpec`, model not 0). On `v8` (model 0), every field written both ways leaves the sound identical
to the bit to the run left alone, on the tip and with the hold. The reference has no such fields, so there is nothing
of the reference's to keep.

## At rest, the null, the guard, the cost

- **The census** (`[.simhash]`, the parts, against the tip's sim; written before its run: 306 of 306): 306 of 306
  identical (held). A build snaps the glided sizes to the owner's; the hold acts only while a size leaves or returns
  to the layout's on a running engine.
- **The null:** `ref.*` 43 of 43 (the nightly two included). `sim/ref` and the older exhaust are untouched.
- **The guard:** over `s1-guard-bounds.patch` (`04e6dd49`), `git am` on this patch: `[guard]` green
  (`tee-tests-core` 11 cases, `tee-host-tests` 4); the six nightly fuzz entries 6 of 6 on a quiet machine. **The first run was 5 of 6:** #223 (seeds 150 to 199) failed in 265 s, and passed
  alone (205 s) and in the rerun of all six (244 s). Its output was lost (a `ctest -N` of mine overwrote the log). The
  seeds are fixed. The one check that reads the clock is the cost (over 4 R), and that run shared four cores with five
  or six heavy processes of mine. Likely that, NOT SHOWN.
- **Both patches together** (`g-junction-step` then this): this case's default 0.928 (green), the junction's default
  1.5911 (as alone).
- **Cost:** one more test a size a control step (15 sizes); not measured.

## What it needs

VER-G's read. It rides in the first simulator window it is ready for (the lead, 08:25Z).
