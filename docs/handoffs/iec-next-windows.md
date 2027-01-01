# The next two windows, tried early (IE-C)

*1 Jan 2027, 09:20 UTC, at the lead's words of 04:36 and 05:56. TRIALS. Nothing here is laid for a push and nothing is decided by it; both trees will change. The pages of the files are P's ([p-next-sim-window.md](p-next-sim-window.md)). The window before them is in [iec-window-map.md](iec-window-map.md): tree `9870ef29`, and `6819a64b` with C's file, which came after these lays.*

The order of the windows (the lead, 05:28): (A) the 32 and C's file; (B) H2's and HEAT's; (C) the turbo's.

## (B) nearly whole, over `6819a64b`

P's `2ed57d4d` to the hash (eleven files over the 33: the head three, H2's three, HEAT's `heat-switch-keeps-v2` and duck, L's `l-firing-trim`, the glide's v2 35c418d3, `ie3-bank-glide`), and behind the trim L's `l-firing-trim-first-level` (bb858421, tests only). **Tree `6d6c4d9edb1c6bc282699ee060e3a4eaf851a3a3`, `sim` `fae2e32f`**, twelve files, all plain.

- **Day tier 1179 of 1180** in 1636 s; the one red `host.sim.bakes`, the keys'. So L's trim and the glide's v2 stand together by day.
- Built, no warning; the application's window and probe entries 31 of 31; asan 508 of 508, no sanitizer line.
- **Windows look from `6819a64b`: 1 FOUND of 218 read:** `tests/sim/listen/FiringTrimTest.cpp:20` (L's) includes `<unistd.h>` and calls `::getpid()`; Microsoft has neither, so it would not compile there. Mac look: 219 read, 0 found.
- Grew: `ui.build` 32 to 200 s (the keys); engines opened live 28 to 71; the engine's cases 228 to 325. New over 20 s: HEAT's duck, 35.5, 27.5, 27.0.
- Disk 26.5 to 26.3 GB. Not run: the night.
- **Lint is RED, at the same line the Windows look found:** `FiringTrimTest.cpp:20`, "a POSIX-only call in a file with no _WIN32 branch". L's to mend.
- Since then `h2-size-alone` (09c7f21a) is filed. By git alone, behind `h2-rotary-idle`, over the branch's 6fd0c711: all thirteen plain, tree `3db59575`, `sim` `44b9681d`, P's `sim`. Not built.

## (B) as it stood first, over `9870ef29`

Ten files, all plain: `n1-one-bench` 9aa5e7fb, `n1-bench-guard` 251072d5, `s1-one-player-v2` 7baec63e, `h2-opened-parts-v2` 2f828e73, `heat-switch-keeps-v2` 94c04a54, `h2-air-conditioner-v3` 486bb492, `h2-rotary-idle` 13979ab4, `heat-open-duck-v2` 60d38334, `heat-angle-glide` e0ea07d6, `ie3-bank-glide` 1ef8f363. Tree `ade9bfdf9fe6970618e770b500745a82672b5a1e`, `sim` `4d6d8533`. P's seven alone give P's `7fa9bcd8`.

**Measured on `ade9bfdf`:** built, no warning; lint ok, 807 sources. **Day tier 1176 of 1177** in 1661 s. The one red is `host.sim.bakes`, five cases at the one line, `knockLimitCurrent`: the keys'. **So S1's kept player and N1's guard stand beside H2's and HEAT's day cases.**

- **Grew** (against `184364ca`, the median 1.08): `ui.build` 32 to 185 s (the keys); core: engines opened live 28 to 70. The core's entries together 780 to 937 s, most of it in the engine's cases, 228 to 319.
- **New over 20 s:** HEAT's duck: "an opening's switch is under an idle…" 35.6, "a field that makes another engine is ducked…" 27.4, "a build opened over a running engine is ducked…" 26.7.
- **Night, the core's 29 entries of 323, four abreast: 29 of 29** in 1517 s. So S1's kept player and N1's guard stand beside the night's `[flip]` and `[drag]` cases too. Two entries are new: "the idle's aircon" 169 s, "the idle's rotaries" 130 s.
- **"core: the engine's cases' full forms, one process"** (TIMEOUT 1800): **953 s alone, 1027 s four abreast** on this machine; H2 read 1005 and 1032. Its longest: "a model switch flipped at the idle: seven engines, three moments" 592 s; "a 2 L engine warms from 20 to 90 C" 161; "an engine whose model was flipped pulls as the one built with it" 96; "an angle dragged on an idling engine is heard as the idle" 38. At 2.3 times (H2's factor to the slowest class) 1027 is 2362 s: over its 1800. Without the 592 s case the entry is some 360 s alone.
- **Not run:** the other 294 entries of the night, `combo`'s flips among them; the application; asan; the looks.
- **To change:** the glide's v2, with the duck's click and the flip entry; L's `l-firing-trim`; N1's shared port. N1's guard was laid here before its own full run ended.

## (C) The turbo's

**First over `9870ef29`: 31 files, tree `2f130ae5`, `sim` `ddd36321`. Day tier 1172 of 1173**, the one red the keys'; built, no warning. What the lay found:

1. `s1-wall-carry` needs `s1-one-player-v2` before it: it calls `test::keptPlayer()`. Laid plain without it, the tree did not build.
2. Form A's lint rule is red at three lines of others: N1's two in `RadiateTest.cpp`, the wall's one in `WallRemakeTest.cpp`. The wall's v4 mends its own; HEAT's v4 carries N1's.
3. `b-garage-unsettled` met B's own wheel probe in `tests/shell/CMakeLists.txt`. Its v4 (d2faf7c6) lies plain.
4. `heat-same-engine-v3` meets `s1-high-band-day` at `GeometryInPlaceTest.cpp:596`. Three-way takes it; a v4 is to come.
5. `n4-predict-settled` raises `kKnockBakeVersion` to 8 and `kCamBakeVersion` to 9. C's numbers go over them.

Grew: `host.sim.cases` 70 to 117 s (30 cases for 25); N4's `calibration.boost.gate` 19 to 59, `.rest` 17 to 56, `.vanes` 19 to 55 (new cases).

**Then over (B)'s `ade9bfdf`, by git alone, not built:** 30 files, 28 plain with B's v4. Not plain:

- **`heat-one-road-v3` against HEAT's own `heat-open-duck-v2`,** `host/src/SimHost.cpp` at the constants and at the start. Both write `restartWanted_` there, so it is not a matter of lines only. HEAT's to lay again.
- `heat-same-engine-v3`, as above.

No file of `sim/` or `host/` is touched by both N4's files and (B)'s. Form A meets H2's and HEAT's in `sim/engine.fm`, and the wall meets them in `sim/intake/intake.fm`: both plain, neither proved.

## The order red of `host.sim.nightly`, and its control

On the 32 as they stand (`9870ef29`), the filter `[sim][nightly]~[economy-measure]`, whole, `--order rand`:

| Seed | The order | Load | Result |
|---|---|---|---|
| 20270121 | the saturation report straight before the keep case | alone | green, 957 s |
| 20270121, 20270145, 20270166 | the same | four abreast | **red, all three**: `EngineTest.cpp:4011`, `bake(0.1) == 1`, 0 == 1 |
| 20270112 | the report, "asked at Economy", the keep case | four abreast | green |

It takes the order and the load. `--list-tests` with a seed prints the order that seed runs, so an order can be chosen. **C's `c-compiles-joined` (07561abc), tried on the same four seeds four abreast, then on 20270128, 20270167, 20270192 and 20270121 again: eight of eight green** (07:38, tree `6819a64b`).
