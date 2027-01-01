# g-rebuild-row-hold: the rebuild case's switches held by a spread measured now (card G, 1 Jan 2027)

**Filed:** `docs/handoffs/patches/g-rebuild-row-hold.patch` (sha256 `7e563dd4138a36d92c3d17a6e2aa93de4de2d5f134e2218fda12b40b9635d1f8`).
- One commit, tests only: `tests/sim/exhaust/RebuildKindTest.cpp`, its switch case ("every part a rebuild switches is the one built from the start").
- `git am` on the turbo window's head `22c1b6ed` gives tests `1f097a42` (checked). It also applies on ce7e9cf2's copy of the file.
- Reader: VER-S. It holds seeds 1000 to 1047 that I have not seen, and judges these bounds on them after filing.

Every figure below was predicted before it was run, in `g-predictions-24dec.md` (1 Jan, 01:40Z to 04:00Z). Its misses are said there and here.

## 1. Why the row went red

- **The red:** on the turbo window, the case's row `first` / `exhaust.bypass` 0 to 1 read 0.693 for a floor of 0.70 (settled, the sharpest step, mean of four seeds), every night.
- **The door is a coin.** The one commit that changes that run's samples is `s1-cam-rest`. At 48 seeds a side it moves neither the built run (+2.0 %, p 0.67), the typed run (−1.6 %, p 0.20) nor their ratio (p 0.59). It stays in the window.
- **The ratio's true mean is 0.87, not 1** (sd 0.22 a seed). Three candidates were tried on 48 seeds a sim, both sims (`probes/g-row-why-087.txt`):

| arm | 2.5 s on | 5 s on |
|---|---|---|
| ce7e9cf2 as it is | 0.878 (0.219), 13 of 48 outside 0.70–1.30 | 0.987 (0.069) |
| + N4's outlet cure | 0.868 (0.221), 13 of 48 | 1.012 (0.069) |
| + `s1-wall-carry` | 1.017 (0.082), 0 of 48 | 0.988 (0.091) |
| the window as it is | 0.862 (0.220), 10 of 48 | 1.023 (0.100) |
| + N4's outlet cure | 0.886 (0.199), 12 of 48 | 1.004 (0.081) |
| + `s1-wall-carry` | 0.989 (0.088), 0 of 48 | 0.997 (0.085) |

- **The cause is the walls' remake tick, as S1 found.** Every built run sharper than 1.25e-4 has its sharpest sample within 25 ms after a wall was designed again: 13 of 48 on ce7e9cf2's sim, 14 of 48 on the window's. No typed run is that sharp. The tick falls in the built run's window and never in the switched one's.
- **The rebuild is sound.** The rms ratio is 0.998 to 1.002 everywhere.
- My predictions that the outlet was the cause, and that the ratio would not drift to 1 later on, MISSED.

## 2. The law

- **What the row must catch:** a part that a rebuild did NOT switch, so that the typed engine is the one built with the old value. I measure that break as built(from) over built(to), per row and seed.
- **What it must not catch:** two draws of one engine.
- **The flags** (every used pipe's packing, scattering and wall, exact) catch a flag not switched with no noise. On 42 of 45 rows a part not switched differs in a used flag on every seed.
- **The sound** is for the rest.
- **The draw:** the seeds are fixed, so "red by chance" is over sims, reckoned from the seeds' own spread.

## 3. The measure

All 45 rows, 48 seeds each, on ce7e9cf2's sim (`d872f13f`) and the window's (`faccf7a1`): `probes/g-row-45x24.txt` and `g-row-45x48.txt`.
- Flags: 0 on every row and seed.
- One row sits within two of its spreads of a bound: the bypass row. It is the walls' Known.
- VER-S drew seeds 0 to 23 again on its own machine. They are the same to 5e-6, so that is one set made twice, worth nothing for the spread. Seeds 24 to 47 are the new draws.

## 4. The hold

- **Six seeds.** False red over the 180 figures:
  - normal reckoning: 5e-5 (ce7e9cf2) and 1.2e-4 (the window);
  - bootstrap: 2.0e-4 and 2.5e-4, together under 1 night in 2000.
  - At four seeds the bootstrap gave 4.4e-3, from single seeds at 1.4 to 1.5 on rows otherwise at 1.00 ± 0.10.
- **Centred on 1:**
  - rms within max(10 %, 4 sd / √6);
  - the sharpest within max(30 %, 4 sd / √6);
  - a tight third line on the settled rms, max(2 %, 5 sd / √6): 4.1 % on first, 7.2 % on its three rows into mufKind 0 (VER-S's split), 7.8 % on the hot vee, 2 % on the four-cam V8.
  - sd is the largest of a family's rows on both sims, at 48 seeds.
- **The named transients, restated** (half a second on, one-sided at their own figure): first's mufKind 0 to 2 (floor 0.874), and the switches into an X on the hot vee (0.840) and the four-cam V8 (0.899). Their cause is still open.
- **The bypass row, by three lines** (VER-S's advice, the lead's ruling):
  - (i) The same runs read again at 5 s on, with no allowance: the sharpest at 30 % and the rms at 2 %.
    - This is a fixed hour in the tick's quiet stretch.
    - Its near edge is soft. Its far edge is hard, a second behind: at 6.5 s on the switched engine ticks.
    - So a file that brings that tick forward by a second or more turns this line red. That is a signal about the walls' clock, not about the rebuild.
  - (ii) Its settled rms by its own spread: 2 %.
  - (iii) Its sharpest step, early and settled, one-sided at its own figure (floors 0.475 and 0.503) with the 1.30 ceiling kept, named to `s1-wall-carry-v3` (983d48b3; its sim is the one measured, checked).
  - When that file lands, (i) and (iii) go back to one plain reading at 2.5 s.
- **The built runs are shared** between rows that build the same. A built run is the same to every digit in any order (read). So a night is 402 runs where it was 360.

## 5. Breaks (the window's sim)

| break | under the new hold |
|---|---|
| b2, the three-pass's chambers not packed | RED, flags, 2 rows |
| b4, the post pipe's reset out | RED, flags, 2 rows (the four-cam's resonator rows on its X) |
| b5, the link's unpack out | RED, flags, 3 rows |
| b8, the fade's rise 0.75 s | RED on 45 of 45 |
| b10, the exhaust at 0.75 for a second | RED on 45 of 45 half a second on (rms 0.690 to 0.853) |
| a part not switched | RED on 90 of 90 row-sims: 84 by flags; first's converter 1 ↔ 2 by the sharpest step and the settled rms; the four-cam's crossKind 0 to 2 by the tight line ALONE (1.058; at 10 % and 30 % it passed) |
| bR, every wall designed again 2.6 s after a rebuild | GREEN: a remake to the same gas is the same wall, no fault. My prediction MISSED |
| bW, the switched engine's walls designed for a sound speed 3, 10 or 30 % under its gas's | GREEN on every line at every size. At 30 % the rms moves under 1 % and the sharpest step rises 17 to 23 %, under 1.30 |

**The row's limit (bW):** it cannot see walls designed for the wrong gas. Neither can any case in the tree: S1's `WallRemakeTest` holds that a remake does not step the wave, not that a wall suits its gas. The case says so. The field check that would see it is my next card but one, `g-wall-design-check`, to exist before `s1-wall-carry-v3` lands.

## 6. Seconds (for K)

All four runs were under one load:
- the new case: 892 s on the window's sim, 900 s on ce7e9cf2's;
- the old case: 801 s (red) and 788 s.

So the night gains **some 100 s, 11 to 14 %**. The bypass row's 12 runs are 250 blocks longer; the shared built runs pay for most of the rest.

## 7. The whole default tier

`ctest -LE nightly` on 22c1b6ed with the patch (wtWIN, its whole release build; the scratch hook taken out first, the tree the window's head and the patch alone, checked): **1151 passed, 1 failed, 0 skipped of 1152**, 1600 s.
- The red is `host.sim.bakes`, the window's known one: the program-keyed knock table goes stale with any change to the simulator until the keys' bake.
- The patch changes one nightly test file and cannot reach that entry. As predicted.

**VER-S: GO (04:20Z, page 850b351d).** On its own seeds 1000 to 1047, 0 of 320 night readings fall out of the filed lines. It also found a break of its own that the 30 % line alone catches: `Duct::pack()` keeping its first figures, with every flag right. One LOW note, for the next time the file is opened: the comment's "VER-S's 1.000 (0.069) and 1.015 (0.096)" are seeds 0 to 23, my own draws.
