# The push after the application's round (IE-C)

*Last changed 21:01 UTC, 31 Dec 2026. Base: `0429792f`, which is `main`. Made ready here; pushed on the lead's word, with "[soak]" (X's judge changes the night's rows). Nothing is final before that word.*

**By trial: eight files, 17 commits, tree `6f7e78a7`, all plain by `git am` in this order.** `sim` and `content` do not move; `host`, `ui`, `shell`, `app` and `tests` do.

| | Whose | File | sha256 | What | Read |
|---|---|---|---|---|---|
| 1 | B | `b-quality-hold` | `9be724394ec3cee2bc2acaf14a23e6b207e3735355ed04ea5e45121963e39483` | a race in the QUALITY bake's cases, tests only | VER-S: GO |
| 2 | IE-X | `iex-air-named-2` | `b4c6b462b93ce75b8db6f30f4fe6bef6ff8353b29911c576b3624f63b02bc687` | a point's name comes back to its side | VER-G: GO, 1 LOW: a name leaps round its point some 40 % oftener in the narrowest window when the points tremble |
| 3 | C | `c-economy-threads-v3` | `49a011d886aff76d04c6d3652facbd7080c889705237aa9ca13f3fa2a866e725` | the bake at ECONOMY on the predictor's own workers | VER3: GO |
| 4 | B | `b-full-rate-cards-v2` | `7cf83cd53b015f49701fc541cde69aea63b869256350a53c12b38eed22ebf011` | the DYNO card's curve and GARAGE's at the full rate | VER-S: GO |
| 5 | X | `x-known-ceiling-v4` | `28f3d068a637ada5df544d5b62ec5f3bf726fb9a52d31111e5512645317c923e` | the night's judge: held findings, 80 copies, the timing nudge; `kCopyGate` 0.80 | a v5 is to replace it (the lead, 20:24 UTC): the heavy cases to the night, a short one of each law by day |
| 6 | M3 | `m3-bgfx-render-area` | `60839a839736af68d3ad79f1be96d24a7fb347c195feffadc894fe132f274ac3` | the full-screen crash: upstream's lines over bgfx's pin | VER3: GO, no findings |
| 7 | IE-C | `iec-windows-look-v4` | `18204c87ab8739f6adeb177125ae6ab3c3f8190b291bf5171e1d89a2ce17db08` | our C++ as Windows would see it | VER-S: GO |
| 8 | IE-C | `iec-mac-look-v3` | `a584252c2cb82c50d67c3bfce6a985eaa04374f4d93878ef9215398ea1af5fac` | the same with the Mac's kind of library; needs the one before it | VER-S: GO |

## What it waits for

- **X's v5**, with VER-S's word. X's v3 and v4 made two day entries too long, against `132fb456`'s tier here: `combo.fast-2` 71.0 s, by v3 270.2, **by v4 549.9**; `combo.fast-3` 40.2, 336.6, **344.3**. CI's Linux and Windows took 2.2 to 2.6 times this machine's seconds on the two on 31 Dec: so by v4 some 1330 to 1360 s for `combo.fast-2`, reckoned, over its timeout of 900. By v5 the three groups are to be within 1.6 of their old seconds (the lead).
- **K's deal of the two parts' lists.** The night has 281 entries on `6f7e78a7`, by ctest's own list ([data/iec-next-push/night-6f7e78a7.txt](data/iec-next-push/night-6f7e78a7.txt)), and the lists lack four: `shell.app.fullrate.nightly` (row 4) and three of row 5's: "a filed record's row always plays 40 copies; the same row without one stops at five", "the flip references' by-time bound is played from kFlipByTimeCopies copies, not 9", "the list mode takes a candidate to 80 copies in two seed families and lists it against its steady reference". On the final names. Without it the split's check stops the long run.
- **Then, with v5 in** (the lead's ruling: all else below stands): the day's combination groups, lint, both looks on what changed, the night's names, what grew in those three; K's lists checked on that tree; and the lead's word.
- **Behind these, not plain:** `ie1-truck-hands` (IE-1 re-stacks it); K's three parts (`k-soak-three-parts-v7` 1e489d1a is its present form; only at the owner's yes).
- **Not in it (the lead, 19:46 UTC):** anything that changes `sim/` or `content/`: that is the next `sim` window's.

## What has run on a trial

- The Windows look over `0429792f`: 68 sources read, nothing found, none unread. The Mac's: 69 read (2 but for their `__APPLE__` branch: `app/Offline.cpp`, `tests/host/EngineTest.cpp`), nothing found, none unread. They cannot say: the makers' own headers, those branches, arm64, the link, the programs' running.
- **The early tier, on `702b6e26`** (X's file by v3; ended 20:23 UTC): built plain and asan, no warning; lint ok (784); the default tier 1127 of 1127 (1517 s); asan 503 of 503 (143 s), no sanitizer line; the window's 30 of 30. The median entry took 0.89 of its time on `132fb456`. Grown by more than 1.6 of that, over 20 s: the two above, no other. New: `shell.app.fullrate.1`, 33.4 s.
- **THE FINAL TIER, on `6f7e78a7`** (all eight, X's by v4; 20:23 to 21:01 UTC), for all but `tests/sim/combo`:
  - built plain and asan, and the application: no warning; lint ok (784 sources);
  - the default tier **1127 of 1127** (1557 s); asan **503 of 503** (138 s), no sanitizer line; the window's **30 of 30**;
  - the Windows look over `0429792f`: 68 read, nothing found, none unread; the Mac's: 69 read (2 but for their `__APPLE__` branch), nothing found, none unread.
- **What grew** (against `132fb456`'s tier here; the median entry took 0.87 of its time): over 20 s and by more than 1.6 of that, the two combination groups above and no other. New: `shell.app.fullrate.1`, 32.1 s.
- **Over 60 s:** `combo.fast-2` 549.9; `combo.fast-3` 344.3; the engine's cases 187.5; the idle's 137.9; `listen.sim` 98.2; `exhaust.engine-2` 90.4; `host.sim.bakes` 76.4; a bore dragged out and brought back 73.7; `diesel.governor-injection` 69.5; `host.sim.cases` 68.4; `exhaust.harness` 66.6; `combo.fast-1` 61.8.
