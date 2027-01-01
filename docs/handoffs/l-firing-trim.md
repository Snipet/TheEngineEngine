# L: `l-firing-trim`, the exhaust's trim by the firing, kept by every cylinder and moved within the duck's bound (1 Jan 2027)

**The card (the lead, 05:41 UTC):** VER-G's section 73, items 2 and 3, in `sim/listen/listen.fm`. Its reader is VER-G.
It goes in window (B), before HEAT's glide. It is written from VER-G's tried form, with these conditions:
- (a) every shipped build opened fresh is the same to the bit, the whole set hashed before and after;
- (b) none of the drags ends off the opened build's level;
- (c) the trim's move is spread over a stated time, by the duck's bound, with the tick beside it;
- (d) `loudnessOf`'s levelling by layout is untouched at rest.

## What was wrong (VER-G's, read again here)

- `block1` kept the level it had computed by
  `sig = nCyl + cyc·0.001 + rotary·0.5 + fire[1]·0.0001`, which is **the second cylinder's angle alone**.
  - A bank or pin dragged while the engine runs moves other cylinders' angles and not always `fire[1]`.
  - The level then stayed that of the engine before the drag: up to 7.83 dB off the same build opened.
  - This is **in the product today.** Any write that changes the firing order while the engine runs meets it, with or
    without the glide. A line for the owner is at the end.
- When it was recomputed, `exLoud` took the new n_eff's level **in one sample**: 3.3, 5.0 or 7.8 dB at once. A remake
  under the fade hid this. HEAT's glide lets a person hear it under the hand.

## The mend (listen.fm only; 25 lines in, 3 out)

- `loudFire[MAX_CYL]` keeps the angles the level was computed for. Every cylinder's angle is compared each block, beside
  the count, the cycle and the rotor.
- `loudTgt` holds the computed level. `exLoud` goes to it **1.25 times in 25 ms**, in the gain, by `fminf`/`fmaxf`, so it
  lands on the level exactly. That is within the duck's bound of 1.25 in any 20 ms (`heat-open-duck.md`), with a fifth to
  spare. A 7.8 dB step takes some 100 ms.
- **The first time, at once** (`loudSig < 0`, as the listener starts). So a build opened fresh takes its level in its
  first block as before, and a build at rest never moves.
- `loudnessOf` itself is not touched, nor is `sound.model 0` (block1 is model 1's).
- **Where mine differs from VER-G's tried lines** (it named each of these as a weak point of its own, 05:48):
  - angles compared one by one, not one weighted float;
  - the rate taken from `rate`;
  - it lands exactly;
  - its start is set beside `exLoud`'s.
  - **One change is mine and not VER-G's: the move is bounded in the gain, not a 50 ms exponential.** The 50 ms form
    moves a 7.8 dB step 1.48 times in its first 20 ms, over the duck's 1.25. The first form I ran was VER-G's 50 ms
    one; section (c) gives both.

## The tree

- P's recipe (05:50):
  - from 0e841ee6, window A's 32 gives tree 9870ef29;
  - then (B)'s first eight, to heat-open-duck-v2, gives sim 60f4ffdd;
  - this patch is laid there: **commit 52831095, sim a094be2c** (the final form; the first, 50 ms form was 120e7a83);
  - heat-angle-glide and ie3-bank-glide then apply plain over it, giving **sim 3bf29774**. Every figure of (B) on this page
    was read on that sim, checked by `diff -r` against the tree the cases ran on.
- **The patch:** `docs/handoffs/patches/l-firing-trim.patch`, sha256
  `ea37104cfb28865e7ef9f73839b63173bf4b5058ced27370b69af12deea60bf0`, patch-id (stable) `0dd1598d`. It touches three
  files: `sim/listen/listen.fm`, `tests/sim/listen/FiringTrimTest.cpp` (new), and `tests/sim/listen/CMakeLists.txt` (which
  links nlohmann_json for the case's build files).
- "Before" for (a) and for the rows without the trim is (B)'s own sim with this file taken back, which hashes
  **4d6d8533**, P's ade9bfdf sim.

## (a) Every shipped build opened fresh, the same to the bit

**How it was run:** every file under (B)'s `content/builds`, rendered by (B)'s `tee-render --build` with the `rev-limit`
scenario's first 6 s at 48 kHz. Each was rendered on (B)'s sim without this file (4d6d8533) and with it (the final form),
and the two WAVs' sha256 compared.

| | files | the same to the bit | differ | render nothing |
|---|---|---|---|---|
| as shipped | 307 | **305** | 0 | 2 (`archetypes/data/*-maps`: data, not builds) |
| each build with `spec.sound.model` 1 written in | 305 | **305** | 0 | |

- **What that covers: model 1 run, and the same to the bit, on 215 builds.**
  - 39 of the shipped files are model 1 ("Places" or 1): 31 archetypes, 4 listeners, 3 combos and `first.json`.
  - With model 1 written in, 176 more render otherwise than at model 0, so the changed lines ran.
  - The 90 other part files render the same at both models: the renderer takes a part's own section only. They never
    reach this code, and model 0 is not touched.
- Predictions: 305 the same (**right**, both rows).
- Also, first: "only 3 builds are model 1" was **wrong**. It read the number and not the name.
- Earlier, on `main` with the first (50 ms) form: 104 of the builds that render the same, before I stopped it for (B)'s.

## (b) A drag ends at the same build's level opened

`tests/sim/listen/FiringTrimTest.cpp` (new, listener's own), run on the glide's tree through the whole simulator:
- **The set:** every custom four-stroke piston engine of `content/builds/engines` with two cylinders or more. On each,
  its last bank's angle (where it has two banks) and its last pin, **65 drags**.
- **A drag:** 45 degrees in 30 writes at 60 a second. It goes away from the nearer end, warm, at idle, model 1.
- **The check:** 1.5 s later the exhaust's level (`tel.sound.loudness`) is read against the same file with the angle the
  drag left, opened fresh.

| | off by over 0.05 dB | largest |
|---|---|---|
| (B), this file taken back | **6 of 65**: flat-plane V8, V10 72, V12, V10 90 banks +7.83; T-plane triple pin +4.58; V4 65 pin −3.25 | 7.83 |
| (B) with `l-firing-trim` | **0 of 65** | 0.00 |

- Predictions: 6 to 12 without (**right**); 0 with (**right**).
- The quick case, default run, is the flat-plane V8's bank, the V10 90's bank and the V4 90's pin: 7.5 s.
  - It fails on (B) without this file, by the V8's and the V10's 7.83.
  - My prediction that the V4 90's pin would land wrong was **wrong**: it lands right there.

## (c) The step: spread by the duck's bound, the tick beside it

**The case:** the same drags, each stopped at the frame where its n_eff moves. 19 of the 65 move it within 45 degrees.
- **Bounded: the trim's own move,** read as `tel.sound.loudness` each block. Its largest change over two blocks (21.3 ms)
  must be within 1.25 in 20 ms, which over 21.3 ms is 2.07 dB.
  - With the final form, **1.65 dB on every one of the 19** (the VR6 1.61). So the trim alone can raise no 20 ms by more
    than 1.25.
  - Prediction 1.65: **right**.
- **Heard beside it, not bounded:** from that frame to 0.5 s after the drag, against the larger of the idle before and
  the idle the drag left. Both readings are VER-G's measures: the loudest 20 ms, and the tick (the sharpest second
  difference).

| the 19 step drags on (B) | loudest 20 ms over 1.25 | tick over 1.5 |
|---|---|---|
| without this file (the step in one sample; 12 of the drags detected as stepping, n_eff kept by `fire[1]`) | 2, the most 1.62 | 4, the most 3.07 |
| the 50 ms form (VER-G's, with the fixes above) | 3, 1.62 | 4, 3.78 |
| **the final form** (1.25 in 25 ms) | **2, 1.62** | **4, 3.42** |

- **Where the trim does move the level, the step is clean.** These are the flat-plane V8, V10 72, V12, V10 90, T-plane
  triple, V4 65 and V16, whose level after differs from before by 3.25 to 7.83 dB. On them the tick is 0.59 to 0.90 and
  the loudest 20 ms 0.73 to 1.12.
- **Four drags go over, and they are not the trim's.** They are:
  - the flat four's bank: 1.78, loudest 1.62;
  - the bike twin 360's pin: 3.42, 1.20;
  - the VR6's bank: 1.64, 1.32;
  - the bike boxer twin's bank: 1.77, 0.86.
  - **Shown:** the same four with the trim held at its first value through the drag (the probe below) go further over:
    the ticks 2.30, 5.90, 1.91, 1.59, and the loudest 1.66, 1.82, 1.34, 1.27.
  - So what is left is the engine's firing changing under the hand, as in VER-G's section 73 item 4 ("the engine firing
    unevenly, which is what the hand asked for").
  - My prediction that the hold would read within 0.1 of the trim's was **wrong**: the trim's move makes those four
    quieter, not the same.
- **The probe:** `docs/handoffs/probes/l-trim-hold.diff`. It applies with `git apply` on this patch's commit (52831095),
  or over the glide's. It does two things:
  - in `sim/listen/listen.fm` it makes the glide's `if` never true, so the trim stays at the value it took at the first
    block;
  - in the test it adds an `FT_ONLY` filter on "build:field" pairs.
  - Build `tee-tests-listen` and run:
    `FT_ONLY="engines/ref-06-flat-4:bankAngle engines/bike-twin-360:pin engines/vr6:bankAngle engines/bike-boxer-twin:bankAngle" build/bin/tee-tests-listen "*the step of n_eff under a drag is no click"`.
  - The filter alone, without the sim's line, gives the same four with the trim moving: run the second with
    `TEE_CORE_SIM` set to an unpatched `sim/`.
  - **Ruled (the lead, 07:20):** the gain's bound is (c) for this file. The four drags over on the sound are a card of
    their own, "the firing's glide", which is HEAT's (the engine's side of the drag), with VER-G as its reader.
- **A bound not stood on:** the lead's (c) is worded on the sound ("the loudest 20 ms within 1.25 of an idle's"). The
  file meets it on the gain it moves, not on the sound of four drags, because the engine itself breaks it there. **The
  lead's to rule:** whether the gain's bound is (c), or those four want a card of their own (the firing's glide, HEAT's).
- Predictions for the sound: without the file, "tick over 1.5 on over half" was **wrong** (4 of 12). With it, "loudest
  within 1.25 on all" was **wrong** (2 to 3 over), and "tick over 1.5 on at most 5" was **right** (4).

## (d) `loudnessOf`'s levelling, at rest: nothing

- The function is not touched.
- At rest `exLoud` equals `loudTgt`, which equals `loudnessOf(...)` exactly, by the first block's "at once", or by the
  landing.
- (b)'s column shows it: 65 of 65 drags end on the opened build's level to 0.00.
- The levelling by layout (26 dB a decade of n_eff, a rotary −16) is the reference's, and the owner's "true levels with a
  fixed gain" left it standing. This file does not move it.

## VER-G's own harness, on the same tree

- `docs/handoffs/probes/verg-glide.cpp.txt` was copied to `tests/ui/build/VgGlideTests.cpp` on the (B) tree with this file
  (not filed), and run with `VG_SET=b`.
- That is ENGINE's page dragged with a pointer and the build attached to a host that plays: every layout but the
  rotaries, 90 drags.

| | off the same build opened | tick over 1.5 | thump over 1.5 |
|---|---|---|---|
| VER-G, before (its section 73) | 9 of 90 | 14 | |
| VER-G's trial form | 0 of 90 | 4, the largest 1.98 (the inline twin) | 6 |
| **this file** | **0 of 90** | **4, the largest 2.13** (the V4's pin 4; then the inline twin 1.79, the V4's pin 1 1.68, the inline three's pin 3 1.59) | **6, the largest 3.14** (the inline twin's pin 2) |

- Predictions: 0 off (**right**); the tick over 1.5 on 4 to 8 (**right**).
- The largest tick is over VER-G's trial by 0.15, on a V4 whose firing is changed by the drag. I have not isolated that
  row; it is VER-G's to hear.

## The rest of the listener's cases on (B) with this file

- `[sim]`: 23 of 23.
  - The new quick case takes 7.5 s.
  - **Timed alone** (07:21 UTC, load 0.4, this Linux machine): the group takes **159 s** with the new case and **151 s**
    without it. So it was over the 90 s that `tests/sim/listen/CMakeLists.txt` states for a grouped entry before this
    file. That is for K's lists, not mended here.
  - Without this file, 22 of 23: only the new case fails.
- The rig's cases (`~[sim]~[nightly]`): 18 of 18.

## For the owner: a line

"After a bank or pin is changed on a running engine, the exhaust can stay up to 7.8 dB louder or quieter than the same
engine opened from its file. That is today, in the product. `l-firing-trim` mends it, and the level then moves within the
same bound as the switch's duck."

## Not shown

- The nights' other cases.
- macOS and Windows.
- An ear.
- Rotaries and two-strokes, whose angles are not dragged this way.
- A layout picked, or another build opened over a running engine: a remake under the duck. The duck's own cases
  (`tee-host-tests "[open]~[nightly]"`, 6 of 6 on (B) with this file) pass. Whether the level then steps at once or moves
  within the bound under the silence is **not measured** here. *(VER-G measured it, below.)*

## VER-G's reading (07:49 UTC, `ver-g.md` section 75, ef25638b): GO

- 0 of 90 off the opened build, and 0 of 120 at other hand speeds. 36 of 36 shipped files the same to the bit on its
  own pull.
- **Picks while it plays** (my "not measured"): the level moves under the duck's silence and is there before the sound
  comes back (0.08 to 0.40 s of the 0.42). The widest, the V16 to the 360 twin (31 dB), is 0.8 dB off for 13 ms.
  Nothing to do.
- **The V4's pin 4** (my 2.13; 1.92 there): it is the engine's own idle at that angle, 1.83 standing still at 292
  degrees. It read 1.48 without this file only because its level was 3.25 dB too low.
- What is left over is the 360 twin's firing under the hand (1.98, against 1.17 at rest): the engine's side.
- **LOW, a gap in my cases:** the quick case stays green with the first level not taken at once (`exLoud = exLoud`),
  because the dragged bench and the opened one run the same simulator. Only (a)'s hash holds that line. Cylinders left
  out: RED. Ten times faster: RED in the night case only. **Offered to the lead:** a v2 with one default-run case (a
  build opened fresh reads its computed level at its first block, a twin's −23.48 dB, not 0 dB moving there). It is not
  filed unless asked, so P's tier is not churned.
- Probe: `docs/handoffs/probes/verg-rest-and-pick.cpp.txt`.

## `l-firing-trim-first-level`: the case for VER-G's LOW (tests only; the lead, 07:51: no v2, a file of its own behind it)

- `docs/handoffs/patches/l-firing-trim-first-level.patch`, sha256
  `bb8584213fcf9ef64ab856d74eb59a98a52d9a620aa3e8113ec77efebe36821b`, patch-id (stable) `59a56a94`.
  - It goes straight behind `l-firing-trim`: commit 6f520045 over 52831095, sim unchanged (a094be2c).
  - It also applies plain over the glide and the bank glide.
  - It lies before K's file of four shards.
- **The case:** "a build opened fresh takes its computed level in its first block", `[sim]`, 0.14 s once the sim is
  compiled. The 270 twin (n_eff 2) reads −15.65 dB in the first block after the key, where the listener first runs.
  - With "the first level taken at once" removed from `listen.fm`: −0.87 dB, **red**.
  - With it: −15.65 at once, green.
- **My first form was wrong:** it read before the key, where the listener has not run (n_eff 0) and the level is 0 dB on
  both sims. It was red both ways. My prediction of green was **wrong**. The first level is taken at the first block the
  listener runs, at the key, so a fresh build does not glide from the V8's level.

## v2 (1 Jan; the lead, 09:18): it would not compile on Windows

**Found by IE-C's Windows look over (B)'s trial.** `FiringTrimTest.cpp` included `<unistd.h>` and called `::getpid()`;
Microsoft's compiler has neither.

- **`docs/handoffs/patches/l-firing-trim-v2.patch`**, sha256
  `212140922066103b6b848fc129700eadefc029141f4c936129fcb5dd40e984b5`, patch-id (stable) `ee27e959`. It replaces
  ea37104c.
  - It sits in the same place: commit ce9e491f over 60f4ffdd, sim **a094be2c, unchanged**; 3bf29774 over the glide and
    the bank glide, unchanged.
  - `l-firing-trim-first-level` (bb858421) applies plain behind it, and its sim is unchanged.
- **What changed, v1 against v2, and nothing else:**
  1. The scratch file's name for "the same build opened" is made once a process from `std::random_device`, as
     `tests/sim/combo/ReferenceCacheTest.cpp` names its folders. It no longer uses the pid, and `<unistd.h>` is gone
     (`<random>` in).
  2. **A second Windows fault in the same lines, found while mending the first:** the case handed Bench a path made
     `fs::relative` from the temporary folder to `content/builds`. On Windows runners the tree is on `D:` and the
     temporary folder on `C:`, so that path would be empty and the case could not open its build: red at run time, not
     at compile time. Bench joins the name onto `content/builds` with `/`, where a whole path stands for itself on both
     systems, so the case now hands it the whole path.
- **Measured on Linux:** the quick case and the first-level case are green on the file. The quick case is red on (B)
  without the trim, as before. I have no Windows here; IE-C's look is the test of it.
- **`tests/sim/listen/` grepped** for `unistd.h`, `sys/`, `getpid`, `mkstemp` and `popen`: this file was the only one.
  With v2, none is left.

```diff
diff --git a/tests/sim/listen/FiringTrimTest.cpp b/tests/sim/listen/FiringTrimTest.cpp
index 1660aad55..7afb5957c 100644
--- a/tests/sim/listen/FiringTrimTest.cpp
+++ b/tests/sim/listen/FiringTrimTest.cpp
@@ -14,11 +14,10 @@
 #include <cstdlib>
 #include <filesystem>
 #include <fstream>
+#include <random>
 #include <string>
 #include <vector>
 
-#include <unistd.h>
-
 using tee::test::core::Bench;
 
 namespace
@@ -45,11 +44,12 @@ namespace
         j["spec"]["sound"]["model"] = 1;
         const fs::path dir = fs::temp_directory_path() / "tee-firing-trim";
         fs::create_directories(dir);
-        const fs::path out = dir / ("opened-" + std::to_string(::getpid()) + ".json");   // (one a process)
+        static const std::string tag = std::to_string(std::random_device{}());   // (one name a process, as ReferenceCacheTest names its)
+        const fs::path out = dir / ("opened-" + tag + ".json");
         std::ofstream(out) << j.dump(2);
-        // (Bench reads content/builds/<name>.json: the way there and back)
-        const std::string rel = fs::relative(out, fs::path(TEE_SOURCE_DIR) / "content" / "builds").replace_extension("").string();
-        Bench b(rel);
+        // (Bench reads content/builds / (<name>.json): a name that is a whole path stands for itself there; a path made
+        // relative would be empty on Windows, where the temporary folder and the tree are on two drives)
+        Bench b(fs::path(out).replace_extension("").string());
         b.warm();
         b.start(1.5);
         b.play(0.5);
```
