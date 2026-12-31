# The application's round: its files, in their order (IE-C, 31 Dec 2026)

*Last changed 19:35 UTC, 31 Dec. Base: `1d41b0ad28572d97e9e5eff10f023a7a3cf09ac9`. Each file by plain `git am`, in the table's order; every one has its reader's GO and the lead's word. A file with two patch-ids holds two commits.*

## Where it stands

| | Rows | Tree outside `docs/` | State |
|---|---|---|---|
| **A** | 1 to 39, 40 commits | `eb08c432` | PUSHED on the lead's word, 13:04 UTC, `a806ea1a`; its run is 52969687987 |
| **A and B** | 1 to 47, 48 commits | **`70868cfd`** | PUSHED by K, `9c851746`; its run is 52998804837: **RED ON WINDOWS**, a compile error; `main` does not move on it |

- **`main` moves on B's long run alone.** B asks it; none of B's eight messages holds the line that asks (looked for: none), so K's push must.
- **The red:** `tests/sim/combo/Combo.cpp(982,21): unused function 'bootId'`, an error under `-Werror`: row 41's function is used on POSIX alone. Linux (1122 of 1122, the window's 21 of 21) and asan are green, macOS had no runner, both parts of the long run still play (the lead, 17:17 UTC).
- **The mend:** X's `x-combo-lock-win` e9f488f1, one attribute on that one line, plain over `9c851746`; the combination's day groups and lint green on it (X, 17:29 UTC). With `docs/` taken out the tree is `c8ed3c71` (K's lay and mine the same).
- **THE SAME BYTES (18:01 UTC).** The release trees of the mend and of `9c851746`, each built from clean without the compiler cache: all 65 programs and libraries the same by sha256 (41 and 24; every sum in [data/iec-same-bytes/release.txt](data/iec-same-bytes/release.txt)), `tee-tests-combo` among them, and `Combo.cpp.o` itself. So by the lead's rule the long run playing on `9c851746` stands for the mend, and its push asks no other. The application's trees, and the base a second time, follow here.
- **The mend is pushed** (K, 18:03 UTC, `fd8c6827`, run 53013481408): **RED ON macOS**, a second compile error of row 41: `tests/sim/combo/ReferenceCacheTest.cpp:171` compares a file's age inside a `CHECK`; Apple's library counts that time in `__int128`, which Catch cannot print. B's first run had no Mac. Asan green; Linux and Windows still running at 18:13. Seen here too, with clang and LLVM's libc++, the library Apple's comes from: the same error word for word, and no other in B's other C++ sources.
- **The second mend:** `iec-file-clock-text` 49ad5923 over the first (VER-S: GO; X: taken; the lead's leave for these two files in X's folder): a small header, `tests/sim/combo/FileClockText.h`, that gives Catch the text of such a time for LLVM's library alone, its `#include` on a blank line, so that no line moves. **65 of 65 programs and libraries the same bytes as `9c851746`'s** (from clean, 18:28 UTC), and all 1145 objects the same as the first mend's: the long run stands for it. Without `docs/` the tree is `d8608e21`. **PUSHED** (18:29 UTC, `0429792f`, run 53017223613); lint and the day's combination groups green on it here (18:31).
- **Looked at for a third such line:** Windows' own Build step is green on `fd8c6827`; the whole tree read here with libc++, 490 sources, the application's among them: line 171 and no other (by the first form of the look, which read our Linux branches; by the second, 19:18 UTC, on the trial of the next push, none in 493). (The application's tree of the first mend and the base's second build were set aside for this.)
- **B lies plain on the branch's head** with A in it, and the result outside `docs/` is `70868cfd` (tried 15:42 UTC).

## B's eight files

| Row | File | What | Reader |
|---|---|---|---|
| 40 | `x-judge-copies` 35986ce1 | the night's combinations judged over copies, with records | VER-S: GO |
| 41 | `x-combo-lock` d7cf66eb | the references' lock names its holder; a killed one's is cleared | VER-S: GO |
| 42 | `x-known-x097` 6f93cb68 | the old click at the mild six's lift, held by a record with a ceiling and a floor | VER-S: GO |
| 43 | `k-skip-guard-v2` 6d8598e5 | the night's skips by name; one nobody wrote down is red | VER3: GO |
| 44 | `k-soak-two-parts-v5` 9cb5f607 | the long run in two jobs, each from a list; it needs row 38, which brings an entry the list names | VER3: GO |
| 45 | `k-night-logs-v3` 1a0c2658 | the night reads its past by `curl`; without it on `main` no scheduled night runs: `gh` refused to print the log on 31 Dec, why is not known | VER3: GO |
| 46 | `d-clutch-case-day-v2` 0e470220 | the clutch's long drives to the night, a short case of each law by day | VER-E: GO |
| 47 | `k-window-crash-output-v4` 045c0a1a | a window test that dies by a signal keeps its output and prints its stacks | VER3: GO, 1 LOW: its own test does not check on CI, where lint runs before the bootstrap; after the round |

B changes, over A, 28 files: `tests/sim/combo`, `tests/sim/vehicle/ClutchHoldTest.cpp`, `tests/night-parts`, `tests/ci`, `content/scenarios/combo/warm.json`, `host/test/Scenario.cpp` and its header, `tools/tee-fuzz/main.cc`, `scripts/`, `docs/testing.md`, `.github/workflows/build.yml`. Nothing under `sim/`, `ui/`, `app/`, `shell/`, `host/src` or `content/builds`.

## B's counts

- **On `132fb456` (rows 1 to 46), here:** built plain and asan, no warning; lint ok (777 sources); **the default tier 1122 of 1122** (1460 s, 15:28 UTC); **asan 503 of 503** (173 s, 15:31 UTC), no sanitizer line.
- **They stand for `70868cfd`:** row 47 is `build.yml`, `bootstrap-cloud.sh`, `lint.sh`, `test-xvfb-run.sh` and `xvfb-run.sh` and no more: no source, no CMake. What it does touch is run on `70868cfd` itself:
- **On `70868cfd`, here:** lint ok (777) with the wrapper's own test in it, 8 cases of 8; **the window's 30 of 30** under it, 21 by day and nine by night (15:38 UTC); the application built, no warning.
- **The gate's night on `ebad0742`** (rows 40, 41, 43 to 45 over A), in four shards by other hands: 262 passed, 1 failed, 14 skipped of 277. **The red**, `combo.nightly` triples 12 of 16, is row 42's click: old, by N3's and D's many timings of the shift; D's file moved the one timing this entry plays, its three forms alike ([iec-gate-red-forms.md](iec-gate-red-forms.md)). The night is still 277 entries, 139 and 138 (K).
- **N3, on `132fb456` laid by its own hand (16:21 UTC by its message):** `combo.nightly` triples 12 of 16 green, 3996 s, the red row held by row 42's record (median 2.920, ceiling 3.382), the other 119 rows as on `ebad0742`; `vehicle.clutch.nightly` green, 184.6 s; `vehicle.clutch` by day green, 24.9 s. It holds for `70868cfd`: `sim/`, `tests/` and `content/` are the same trees there.

## NOT run

- **The whole night on `132fb456` or `70868cfd`.** Of its 277, N3 played the two that rows 42 and 46 touch, and the window's nine ran here on `70868cfd`; the rest stand by the gate's run on `ebad0742`. B's long run on CI is the first whole night on the last tree.
- **The tier and asan on `70868cfd` itself**, for the reason above.
- **The sanitizer over anything but the interface's entries** (that is what the preset holds), and macOS on B: CI's alone, and it bit as Windows did (above). A part of it can be seen here with libc++; nobody had looked.
- **THE WINDOWS BUILD, AND IT BIT.** Nobody built B for Windows before the push, and this page said only that it was CI's alone. A part of it can be seen here: clang with the MinGW headers, set to Windows, warnings only, names the same error in a minute. Run after the fact on every C++ source B changes, and all of `tests/sim/combo` (CI stopped before most of them): no other error, no other warning; VER-S found the same by its own hand. Over the whole tree with the mend, the application with it: 488 sources read, none; four not read, by name in the script's commit. Microsoft's own headers, the link and the tests' running it cannot show.
- **A whole listening check:** not called, since the bench's sounds are the same to the bit (below).

## Open

- **THE CRASH, with no mend in the round.** `shell.window.fullscreen` fell once with a segmentation fault in A's run on the Linux runner. M3 has found a fault that falls the same way (16:21 UTC by its message; [m3-fullscreen-crash.md](m3-fullscreen-crash.md)): old, in bgfx, not in a patch of the round, and the CI binary of `1d41b0ad` falls by it too: around a change to or from full screen one frame draws 1920x1080 into a 1280x800 image. That it is the fault CI met is very probable, not proven: no core was kept. Row 47 keeps the stacks if it falls again.
- **The bake at ECONOMY:** after an edit there it takes 55 to 59 s where it took 10 to 11, on one lowered thread; the full rate stays. The mend is second after the round.
- **A scheduled night that fires after B's push and before `main` moves** may play B's long run a second time: `main`'s old copy does not see the two parts (`k-soak-gather`, which would have told it, is off by VER3's NO GO).

## The day's long entries, B's tier

The lead's rule of 14:20 UTC, by [probes/iec-grew.py](probes/iec-grew.py): `132fb456` against `a3506815` (24 files, before D's clutch), both on this machine. The median entry took 0.64 of its time before, so seconds are read against that.
- **Grown by more than 1.6 of the median, over 20 s:** `ui.build.outline`, 39.8 to 41.8 s, 1.6 times: at the line, and there since A (1.6 on `ebad0742`). **New:** `ui.build.car`, 37.7 s.
- **`vehicle.clutch`: 26.0 s, from 28.0 before D's clutch and 86.4 on `ebad0742`.** Against the median 1.5 times its old size, for its four new short cases; under the line.
- **Over 60 s:** the engine's cases 215.6; the idle's 152.5; `listen.sim` 107.0; `exhaust.engine-2` 103.9; `host.sim.bakes` 95.3; a bore dragged out and brought back 90.3; `host.sim.cases` 86.1; `exhaust.harness` 83.8; `diesel.governor-injection` 83.7; `combo.fast-2` 71.0; `combo.fast-1` 65.5; a larger bore at idle 63.7.

**The wrapper's cost (row 47).** The five entries that had moved most, on one build, without it, with, with, without, back to back (15:39 to 15:48 UTC), the means of two in seconds: `gpu` 13.2 to 12.7 (-4.4 %); `edits` 67.5 to 66.0 (-2.1 %); `twostage` 45.6 to 44.7 (-2.0 %); `resize` 7.6 to 8.0 (+6.3 %); `drop.dirty` 11.8 to 11.5 (-2.1 %). Together 145.7 to 143.0 s (-1.9 %). Two of each only: a few tenths of a second mean nothing here.

## After the round

The next push, in the lead's order (18:53 UTC), tried over `0429792f`: **eight files, 14 commits, all plain, tree `c1c36ed6`**; `sim` and `content` do not move. Built, no warning; lint ok (784 sources); 1127 entries by day; no tier yet: the round is not over. **The Windows check:** 68 sources read, nothing found, none unread. **The Mac's:** 69 read, nothing found, none unread, two read but for their `__APPLE__` branch (`app/Offline.cpp`, `tests/host/EngineTest.cpp`); by the second form of 19:18 UTC, which reads our other branch: the first reading, of 18:58, had read Linux's branches, and said less than it seemed to.

1. B's `b-quality-hold` 9be72439 (tests only: a race in the QUALITY bake's cases). VER-S: GO, the race made by hand and the mend green under it.
2. IE-X's `iex-air-named-2` b4c6b462: VER-G's GO; its one new LOW: a name leaps round its point some 40 % oftener in the narrowest window when the points tremble.
3. C's `c-economy-threads-v3` 49a011d8: the bake at ECONOMY.
4. B's `b-full-rate-cards-v2` 7cf83cd5.
5. X's `x-known-ceiling-v3` d1d689b9: a v4 is to come.
6. M3's `m3-bgfx-render-area` 60839a83 (VER3: GO): the full-screen crash.
7. IE-C's `iec-windows-look-v4` 18204c87 (VER-S: GO), then `iec-mac-look-v3` a584252c, which needs it before it (VER-S: GO on v2 with its last line put right, which v3 does; 2690755f is void: it read Linux's branches).

**Behind them, not plain:** `ie1-truck-hands` (seven files; IE-1 re-stacks it) and `k-soak-three-parts-v3` (`build.yml:189`, `scripts/test-night-reading.sh:9`; only at the owner's yes). HEAT's `heat-one-road-v2` 7c598e52, over form A and `heat-predict-start`: the bench's 252 sounds are read on it first.

**The two parts' lists lack four of its night's 281 entries**, and the split's check would stop the long run on them: `shell.app.fullrate.nightly` (B's); and three of X's: "a filed record's row always plays 40 copies; the same row without one stops at five", "the flip references' by-time bound is played from kFlipByTimeCopies copies, not 9", "the list mode takes a candidate to 80 copies in two seed families and lists it against its steady reference". For K's next deal.

## What has run, Linux, by tree

- `a3506815` (`heat-ref-staged` and the 23 from `c-economy-keys-classes-v2` to `iec-second-event-2`): the default tier 1120 of 1120.
- `14384999` (that, `heat-ref-staged-2`, `x-judge-copies`, IE-1's, FP's two, IE-X's): the default tier 1121 of 1121.
- `00156230` (that and `m3-valve-waits`): the interface by day 502 of 502, eleven of its nights 11 of 11 (`overprint.near` and `text.over.1` among them), the window's 30 of 30, asan 502 of 502.
- `8b015834` (that and `x-combo-lock`): built, no warning, lint ok, the combos' entries by day 4 of 4.
- `b194186b` (that and `m3-stage-speed`): the window's 30 of 30.
- `5f08c00c` (that and `k-skip-guard-v2`): built, no warning, lint ok, the combos' and the soak's entries by day 8 of 8.
- `c8723c65` (`5f08c00c`, `d-clutch-closing` in its first form, `fp-car-rows-v5`): the interface by day 504 of 504, all its nights 41 of 41, no warning, lint ok.
- `8619332e` (39 files, `d-clutch-closing-v2` and `fp-car-clutch-v2` under the CAR page): built, no warning, lint ok; the interface by day 504 of 504, by night 40 of 41: `ui.build.carnightly` red at `CarRowsTests.cpp:558`, a case of `fp-car-clutch-v2` alone, which is off (its sentence was false of two rotaries).
- `64d34d21` (A with D's second form): built, no warning; `n4-marks-off`'s two cases with their neighbours green.
- `a8827276` (the 40 of 11:11, `sim` d872f13f): built, no warning, lint ok (777); the car's and the clutch's entries by day and by night 9 of 9, `ui.build.carnightly` among them; **the default tier 1121 of 1122** (ended 11:52 UTC, 1968 s): the one red is `host.sim.bakes`, stale until P's keys are in.
- `1859f44e` (A with D's tests and C's timing case in its first form, before P's keys): built plain and asan, no warning; asan 503 of 503 (ended 12:03 UTC, 351 s). Not the final one: that runs on A's last tree.
- `eb08c432` (A, as pushed): the window's 30 of 30, 21 by day and nine by night (13:15 UTC), beside the tier and asan above.
- `ebad0742` (A AND B, B's last tree): built plain and asan, no warning; lint ok (777); **the default tier 1122 of 1122** (1611 s, 13:42 UTC); **asan 503 of 503** (200 s, 13:46 UTC), no sanitizer line.
- `132fb456` (B's five, X-097, D's day case v2): built plain and asan, no warning; lint ok (777); **the default tier 1122 of 1122** (1460 s, 15:28 UTC); **asan 503 of 503** (173 s, 15:31 UTC), no sanitizer line.
- `70868cfd` (B whole): lint, the wrapper's test, the window's 30 of 30.

**The clutch is not heard on the bench: shown on A's `sim`, d872f13f (31 Dec, ended 11:23 UTC).** Every sound of the three listening cases at their own moments, hashed over all its samples in both ears: VALVES 26, ENGINE 28, EXHAUST 198, 252 in all, against `sim` 4426ef63: **the same to the bit, all 252.** The same program twice gives the same bits (VALVES); different hands give different ones. The test compiles `sim/` where it lies: one bad line at the end of `vehicle.fm` stops it there. So by the lead's rule the whole cycle's check is not called again for `d-clutch-closing`; for any other change of `sim/` it is.

| | File (`docs/handoffs/patches/`) | sha256 | `git patch-id --stable` |
|---|---|---|---|
| 1 | heat-ref-staged.patch | `c38c359a6d80e2662b96ce3bef8f707cb0fe970dac547db6c7d2088c267d524e` | `51d33097177f2abd1a96875d11f80d6e8ae78632` |
| 2 | heat-ref-staged-2.patch | `d12b03959f8c315aab89eb771a3f9350e64c8d48a079a0378b8d458cc4b4f090` | `7d83c29b59b7ba872248fac920c18e07f27bc5be` |
| 3 | d-clutch-closing-v3.patch | `0e4e66fae0253d1cd844f39abdbb6daa20dc51231387b12bb9e11f53212258c2` | `7f6854ee8ceb0e6b0cd4037ad5724ded4ecf9b05` |
| 4 | d-clutch-closing-lows.patch | `d074bc44e9f82192ecf0b602cfb1490b8f564b1817ff545d3efedb0757c1af74` | `d0b380486f86a8fd9d23c9b383da5168efcf20cd` |
| 5 | c-economy-keys-classes-v2.patch | `37a1ee07a6667e959f67ffa9545f8d21dbd46ab9ef7ea58d2940276f2853dabc` | `bf81707050976879b1bfddca0696d9ac8c380281`, `c402df9b9fa84ef7e7b444c7b8d1312437f73fbd` |
| 6 | c-prepare-lock-v2.patch | `7548ad53cbc835d8b092a40d1ce415f759f84e1b3a6cf89a067d854553819bc8` | `c06ec073df6647ad45102761e2ebb2153ac66a3e` |
| 7 | c-after-first-v2.patch | `81c6453958a35f350464544caf754b57be355a8a3875572bbe66c908aafee840` | `f03815e1e9f54d75506b346b9f5342f9ad1c4d18` |
| 8 | k-tsan-preset.patch | `b761b0517cd3a02e4ad00113e59fa0b67ad8332d66eaacce1674d11a82097665` | `ce74d1384c6672375f077d8784ffaa458edfb703` |
| 9 | a-fault-stop-cases-v3.patch | `f0349605e2e08d188ba683883712b769d84d04af6cbe3e94761f92c7313d78d9` | `3b8776949a983920687984bcbd769e38109e3fa2` |
| 10 | a-fault-stop-unread-v3.patch | `be5c6be73308659f67c69b0ed7f7c5bc60e919164aace13bd14265d74db48969` | `b9b3f7ec3d7fccf654475bb5abc1c5489848ecf1` |
| 11 | fp-followup.patch | `7c615d1c5a65c1d0e45d38798594a85c29f683faec6e93992e602cee11ddac3f` | `8da6233133db4290a4730a8e9720776cbca7900f` |
| 12 | fp-true-stop-v2.patch | `2587d3b90c5e8f557e53700262452e59c720aee1e13bfce7bc77d1b26e5d5c8e` | `7e1e729381d208e4e7e10e2a11e564bf6f6e58a2` |
| 13 | fp-own-keys.patch | `827aa858d1f8e13960b18ccf73f7ce0d3eb1d4ec39ef565c28eaf3950faf597a` | `ece3e084fda7fe6ecc8aeb2fc8e1e7f59bd2103a` |
| 14 | k-app-cases-shards.patch | `7e4fa9d670fa10f104051f9ad337bc213d5d06aad984abbbdc0d35e81e85482b` | `4b2561f5fab7a627d78fa777debf5d7955d53360` |
| 15 | fp-preparing.patch | `701e2e26152e0f0fd5072315e55592e78ae24d18304e56bb2a92f4a8012c7645` | `11d6e9e9d9250699bb99adf0e4b0bc4264f673bf` |
| 16 | fp-text-past-v2.patch | `26a90c00d04e302bf2891c66f5b077639b0538751ccd93b20b90a947fa5ea692` | `2cf431448243c8011a3ed2e6e8d3d5f8ed9292f3` |
| 17 | fp-gears-chart.patch | `5b0226e4984992321744590884a30ccd2176e830ef9cc1e28393463a6b0e7d9c` | `9bb12a3498a238856ae69affec16f1c0ff37423c` |
| 18 | fp-gears-road.patch | `554dac96a8c75cb312d0aa38411b6bfdc4b893b5438219959163978535681610` | `f3498288d9588aa475478ef13c214d38d8db38c8` |
| 19 | fp-gears-async-v2.patch | `d375a58a864ea4ca924d0ae7795fdfc023a774a078dba659b3f87544289f6ce4` | `f688dbc97807fb42d7cd9a1c13203157f63c9816` |
| 20 | b-simulator-changed-v2.patch | `b68f920cda41508ea971307253e35b87a6a1e43450bf9c50777dd4dc0f1bc633` | `25115d35717b7ce818d54567532148bc63cc77a1` |
| 21 | b-headless-not-lowered-v3.patch | `8bd3e6a08ca1df864775ba1de0f299e197234638e67e83099a808542cd4a6417` | `e3ffd4bcb466bd1e775c7c660e11ec1b8356d6e2` |
| 22 | b-bake-waits-by-progress-v2.patch | `a723d38b9e8ebb646edcf6e54059cecfcf51996a03591e711a0874c25c760a1c` | `83a15086cb7b0329d5ad41b638e54d3e365ce897` |
| 23 | ie1-held-by-day.patch | `ad5afd0a0c946004efb175d7471fe6ef9651df3ff2355b45427a2e4c7218b8ca` | `99fb439c8b177eb59280422b358ccf73b50702f0` |
| 24 | iec-listen-idles.patch | `50c99ff5ca94d51a57eff09b95ff55184f719ff828a1217176d9967e3c558182` | `3c8a6f153d9959d1196a22b4a2fdc7b9fc62cc29` |
| 25 | iec-listen-due.patch | `d1c01eef70686bc1237656444d0b99fd55a587dbc7ceda8273d52c9b0f32aa9c` | `62216f0735704e7af57319ec93a8d599e57cdd68` |
| 26 | iec-second-event.patch | `62429f7ee7d17a2a7a2355c48d4a0a2a9038085069b6f791e2f666ccd23b1a58` | `e8d5a0c2dbe85f40c11b4f4124ea3bb51de1616c` |
| 27 | iec-second-event-2.patch | `379406796a6e8e257587fbc11ec7480d9563f0f69e5ecc2201d814738a984967` | `a25a1b4bed5b3f37b82eb20660b5dcb0edac55fa` |
| 28 | ie1-notice-by-box.patch | `f83f6f1a525e40f01ce9815bf0546c22941430d5f2a336e1bcecad448c331ec4` | `6523920bbb49d9a304981d7b6e5d7d3b65080a38` |
| 29 | fp-tune-notice.patch | `27469fced4019f0298a84879b9f8d80b459385ea1b89f7bc801b91af85e67b62` | `3a90245fd66a34b5a7c118dffde26160c12b9f45` |
| 30 | fp-gears-road-v8.patch | `58d1d0a8b6455eb6fa1603458647577153c6f28c485cc0ac8ed742ce87ab5ef7` | `88a9f050a243f1b93553f1cff447b9eaa343f6c4` |
| 31 | iex-air-named.patch | `bda796a98d38a483e322936b12b080d466eb001876aee10c1c71486728cd3371` | `5f53cd0f903bef2396e4acaf80004ee98ac2467f` |
| 32 | m3-valve-waits.patch | `c742e9212640959f5870908af26631f77614f2190229110fe4059557337e5821` | `04532a4d8c303f521cf56575822b8a76229634b0` |
| 33 | m3-stage-speed.patch | `639be684fbd403dec6d35ebcee2ccf74adc43a7c605a7ad17857b4830fcb4704` | `a090ce1927e70e05a0e35fa138af066354110226` |
| 34 | fp-car-rows-v5.patch | `b2488aa1918401ba25a4f628d2d4e06e792bbbeb6d465b2fed1853f392128c14` | `7dfa4865a60beee8d3ddcca5b8260475b8b1e7a4` |
| 35 | fp-page-top.patch | `14f336441145c48c9a5618c0763556734d68cd998925e782afa6b8aa8fc44f22` | `c5c32354a8321803a46356468440bf3abcfdbced` |
| 36 | fp-car-clutch-v3.patch | `ccb3b2357afd20e3f4aff11681d677debf9138de961519e9c64fef6c4bfcfafd` | `e3b2fa6a39cabb94d85669c7cc287b2efd558ab9` |
| 37 | n4-marks-off.patch | `7dd798249e1ab1274604bbd036324b81eb6290c1d1b1b581df42f14cb3fcbe17` | `3a1cdce032661a5e8b2d50b5d89319fee2e6d099` |
| 38 | c-economy-measure-v2.patch | `53d74822a3f19e7945eca64b9749599784d8bdeb84fb01f1217773a24f83c002` | `6362d6340857df0822b155c745f796e6d4227a77` |
| 39 | p-round-a-keys.patch | `74821997826d87c7ba26f0941d7eee23c3d4ceb82d08f0b15518718400598163` | `c0c73c1899c9973ff37a89bce07bf52212866b44` |
| 40 | x-judge-copies.patch | `35986ce11d2267ce4f515bd3617560649977acdd8f087ac01455161373524267` | `f4b9d9665ec332cbf9172c3e942e5749049028c6` |
| 41 | x-combo-lock.patch | `d7cf66eb78eac745d8256dc5591901528fcb7fd490271ef73643e27cd1a1745c` | `d548d988f7bb9534d7957ae483f644840a3ccea3` |
| 42 | x-known-x097.patch | `6f93cb6874b2e8c8e84d2fa44262fbb8aa6863be660e8904075797e99bdd65fa` | `5f061ce02bfa8ab4d9b0d8805bd81a7a9cc94bf5` |
| 43 | k-skip-guard-v2.patch | `6d8598e557df168a40b013304e2a63211fb0f80358fa730b7ffbf37c228e3311` | `b3b879c3dd5ec9bc573a0d5c710157cff98e7f26` |
| 44 | k-soak-two-parts-v5.patch | `9cb5f6072c0b1e21f8fe94197b9acd310c668eb40618d7cc21f8ab58decc37a7` | `037b8b4a7ec03852b6aa254b22f29f5b653c1d8b` |
| 45 | k-night-logs-v3.patch | `1a0c26581f6286b8315a9e068fe71c69f0719f2c4ad9f8c710ba109d3aa721d8` | `f43fbad7e0fcf24f4ffd113bef996d5e754f6463` |
| 46 | d-clutch-case-day-v2.patch | `0e470220464ee72c44b9837ff943fae987e7400490c76da53f4b6cde9ba30b03` | `a90e32729cfba3bede516447b5efb422439c3270` |
| 47 | k-window-crash-output-v4.patch | `045c0a1ad094a2288ab1c6789efc08a5da943d58f7916893ceb20331b108e5fb` | `7ae05fa4a460fd401017368b740d8b2d3638d30b` |
