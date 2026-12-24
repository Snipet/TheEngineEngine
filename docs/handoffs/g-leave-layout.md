# G: a size at the layout's given its own on a running engine bangs: `g-leave-layout.patch`

Card G, filed 24 Dec 09:39Z. A SIMULATOR patch, a document only: the integrator lands it. Found by VER-G while reading
`g-junction-step` (an old fault, on the tip with and without that patch); taken by the lead's ruling of 08:25Z.
Scratch: G's `duct/predictions.md` (each prediction stamped before its run, the misses with them), lost in a
container restart about 12:10Z and rebuilt as `g-predictions-24dec.md`; the `duct/f223/` logs were lost with it.

- **The patch:** `docs/handoffs/patches/g-leave-layout.patch`, two commits, sha256
  `491275778558ca02892145abd96a3154180181b835377526bbbede674e73a174`. It goes on `dc132538`
  (`git am`, checked on a fresh tree: tree `614fba9e`, sim `c6a31b65`; `scripts/lint.sh` ok on it). It and
  `g-junction-step.patch` apply over each other in either order (they touch different parts of `slots.fm`).
- **Commit 1** (`sim/exhaust/slots.fm` only): `XBuild::glideOwn`. A size whose reading as its own or the layout's
  differs between the glided description and the owner's is held where it is; the rebuild under the fade takes it
  whole (`build()` snaps it).
- **Commit 2** (`tests/sim/exhaust/LeaveLayoutTest.cpp`, and `exhaust.engine-3` in its `CMakeLists.txt`): the case.

## v2, 24 Dec 16:07Z: FOR READING (a third commit, tests only: VER-G's LOW)

The patch file is now v2: three commits, sha256 `47450ad65c71c7b3c1a89f007714afff502f216c5ff25938098677bb98bf3233`,
on `dc132538`, tree `ebe27bf`, sim `c6a31b6` (the sim as filed): a third commit, tests only, VER-G's LOW. The
primaries' bore (0.048 m) on `first` and the tail's bore (0.052 m) on the economy four, each over ten moments against
a bound drawn from the mend's own ten by the week's rule (1.317, 1.854): the mend 0.878 and 1.236; the tip and each
size's own break (that size alone on the old glide) 1.778 and 2.077: red. Nightly. At 0.7 and 1.0 of their ranges
and on the other builds, the tip and the mend read alike at the case's moment (`g-predictions-24dec.md`).

- **The whole default tier: 1053 of 1054 on `9c324046`** (v2). The red: `host.sim.bakes` (the program-keyed V12
  table). (One entry more than the junction tree's: this patch's own `exhaust.engine-3`.)
- **The nightly `[leavezero]` cases:** green, 271 assertions: the three builds both ways as before (first 0.928 /
  1.015, the roadster 1.521 / 1.702, the economy four 0.929 / 1.046) and the two rows of their own bounds (0.878
  against 1.317, 1.236 against 1.854).
- **The sim is the one filed** (`c6a31b6`), so its census (306 of 306), `ref.*` (43 of 43), fuzz and `[guard]`
  below stand.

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

## The rebuild's own corner (named, not mended here)

Any builder edit that rebuilds under the fade leaves a sharp corner, on both trees: on `first` about 32 times the
engine's own (the crossover's bore on a one-sided build, which builds nothing new; the roadster about 1, the economy
four about 5). It is the exhaust's own rebuild (`Exhaust::apply`, card G's), not the engine's remake: N1's
`n1-remake-carry` (`2056b02e`) under the same tree leaves it identical to the bit (31.97). At that instant, from the
write, on `first`: the fade starts down 182 samples after it; at the fade's quiet (about 10 ms) the new system is
built with every pipe at rest; the fade comes up over 12 ms, but the new system radiates almost nothing until the
first wave from the ports has crossed its pipes, and that wave reaches the open end as a front at 18.8 ms (0.0006 to
0.0096 in two samples, the fade's gain about 0.75): that step is the corner. With the main pipe stated 2 m it falls
879 samples after the write (33.7 times); at 4 m, 1140 samples (9.4 times), after the fade is fully up: 5.4 ms for
2 m, about 370 m/s. A corner, not a bang (the loudest sample there is under the idle's). Whether it is heard is IE-X's
ear or X's judge to say. A mend would be mine: carry the waves across a rebuild when the graph is the same, or fill
the new pipes with the running flow before the fade comes up. Not started.

## The older exhaust (model 0)

It reads none of these fields. Its sizes come from the layout (`lay->tailD` and the rest), and a write rebuilds only
the builder (`checkSpec`, model not 0). On `v8` (model 0), every field written both ways leaves the sound identical
to the bit to the run left alone, on the tip and with the hold. The reference has no such fields, so there is nothing
of the reference's to keep.

## At rest, the null, the guard, the cost

- **The census** (`[.simhash]`, the parts, against the tip's sim; written before its run: 306 of 306): 306 of 306
  identical (held). A build snaps the glided sizes to the owner's; the hold acts only while a size leaves or returns
  to the layout's on a running engine.
- **The whole default tier** (run after `g-junction-step`'s first filing was found red in it; not run before this
  page's first filing): 1047 of 1048. The red is `host.sim.bakes` (the shipped V12's knock table, keyed to the
  program: stale until the keys are baked, as with any simulator change).
- **The null:** `ref.*` 43 of 43 (the nightly two included). `sim/ref` and the older exhaust are untouched.
- **The guard:** over `s1-guard-bounds.patch` (`04e6dd49`), `git am` on this patch: `[guard]` green
  (`tee-tests-core` 11 cases, `tee-host-tests` 4); the six nightly fuzz entries 6 of 6 on a quiet machine. **The first run was 5 of 6:** #223 (seeds 150 to 199) failed in 265 s, and passed
  alone (205 s) and in the rerun of all six (244 s). Its output was lost (a `ctest -N` of mine overwrote the log). The
  seeds are fixed. The one check that reads the clock is the cost (over 4 R), and that run shared four cores with five
  or six heavy processes of mine.
- **#223 twenty times under load (the lead's ruling, 09:41Z), every output kept** (G's scratch `duct/f223/`): ten on
  this patch (with `04e6dd49`) and ten on the tip with `04e6dd49` alone, the two at once with three more heavy
  simulator runs on the same four cores (load average 4.8 to 5.1; 302 to 359 s a run, against the failed run's 265 s).
  **20 of 20 pass, and no row of any run is other than ok:** no flagged fault, no guard, no cost. The entry's heaviest
  build, random 158, reads 2.28 R on a quiet machine and under this load 2.03 to 3.09 R on the patch, 2.07 to **3.95 R**
  on the tip, against the cost check's 4 R. **So the failure stands as: once, not reproduced, cause not shown.** The one
  check that reads a clock came within 1 % of its bound under load on the tip, without this patch.
- **Both patches together** (`g-junction-step` then this): this case's default 0.928 (green), the junction's default
  1.5911 (as alone).
- **Cost:** one more test a size a control step (15 sizes); not measured.

## What it needs

VER-G's read. It rides in the first simulator window it is ready for (the lead, 08:25Z).
