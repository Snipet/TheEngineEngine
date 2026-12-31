# Two typed rows of first.json over their bound at moments no case plays: the cause by cuts (G, 31 Dec)

**The lead's card (06:48),** from IE-X's scan. The first write's thump in 20 ms, as a share of the idle's own (bound 0.5), at 1d41b0ad:
- the primaries' bore out: 0.688 at 1040 to 1056 samples on;
- the primaries' length out: 0.690 at 1048 to 1064.

The shape is a rise over about 60 samples and a cliff inside 8. It is older than the window: on 2ad8e81's sim the length out reads 0.566 at 4328. Wanted: the cause shown by a cut, whether it is heard, and a mend with its census. No file until the lead has read this page.

## 1. Reproduced, and the cuts (06:54Z)

**How (MEASURED, Linux).** IE-C's listener, `build.exhaustnightly.listen`, with scratch filters in wtTW that are not filed: one row, first.json, the row played at every moment named (the primaries' rows are otherwise played only at the engine's first). The moments are multiples of 80, the listener's step. A scratch print gives the absolute thump and the idle's own. Each cut is one scratch line in `sim/exhaust`.

| sim | bore out: 960 / **1040** / 1120 | length out: 960 / **1040** / 1120 | the idle's own thump |
|---|---|---|---|
| 1d41b0ad | 0.05 / **0.69** / 0.01 | 0.02 / **0.60** / 0.03 | 0.00901 |
| A: the primaries do not steepen (`steep` 0 on a plain primary, `slots.fm`) | 0.01 / **0.01** / 0.01 | 0.02 / **0.02** / 0.03 | 0.00875 |
| B: the steepening's running mean at 50 Hz, not 5 (`kMin`, `duct.fm`) | 0.22 / **0.44** / 0.02 | 0.08 / **0.49** / 0.04 | 0.00885 |
| **C: no floor on how fast arrivals bunch** (`df >= dPrevF - 0.5` taken out, `Duct::write`) | 0.05 / **0.01** / 0.01 | 0.02 / **0.02** / 0.02 | 0.00912 |

The reproduction is IE-X's: 0.69 at 1040, against IE-X's 0.688 at 1040 to 1056. The length out reads 0.60 at 1040, where IE-X's top is at 1048 to 1064, a step this grid does not play.

**What the cuts say:**
- **It is the primaries' steepening.** With the primaries not steepening, both rows are gone (0.01 and 0.02).
- **Inside the steepening, it is the floor that keeps a shock from folding.** `Duct::write` lets each sample's arrival come at most half a sample sooner than the one before (`df >= dPrevF - 0.5`). With that floor taken out, both rows are gone again. The idle's own thump does not move (0.00912 against 0.00901), so the floor is not what an idle sounds like.
- The running mean (cut B) is part of it, not the whole: faster, it halves the rows.

My prediction named the steepening primaries under a glide and the reader bunching the arrivals: held, as far as the steepening and the floor. It also said the turbine's housing is where the step is heard, not its cause: consistent with IE-X's first parting value, the turbine's inlet pressure, but not shown.

**My reading of the mechanism, not yet shown.** A typed size moves what enters a primary while a blowdown pulse is in its line:
- the bore through the junction's impedance ramp (16 samples, `Duct::set`);
- the length through the delay.

The steepening then wants an arrival sooner than the floor allows. The floor holds it back, so part of the pulse's front stacks up behind it and leaves the pipe as a step: the cliff is whether the front has been written when that happens. Neither cut A nor cut C is a mend: both change every shock at load.

## 1b. CORRECTION (07:00): the cuts at three moments do not show the cause

A scratch counter of the floor's binds (each sample whose arrival the floor held back), read per primary after each run, gives the same counts with the typed write as without it: d0 1455, d1 1937, d2 2340, d3 1908, at 960 and at 1040, for both rows. So:
- **the write does not make the floor bind more**, by this count over the run;
- **the floor binds thousands of times at idle anyway.** Cuts A and C change the whole engine's sound, not only what follows the write.

So a row gone at 960, 1040 and 1120 under a cut may only mean the hill moved to another moment of the cycle, as HEAT's coolant moved the roadster's. **Section 1's "what the cuts say" is not shown and is withdrawn as a finding;** its table stands as measured. Whole-cycle scans (every 80 samples, 75 starts) of 1d41b0ad, cut A and cut C are running.

## 2. Next, before any mend
- **Shown, not read:** where the floor binds. I'll count in each primary, sample by sample, with and without the write, over the 20 ms.
- **Heard?** The row's level against the idle's own, by band, at 1040.
- **A mend's shape, to be measured, not filed:** the floor (and the mean) told of a size move as it happens, e.g. the arrivals already written retimed by the same ratio, so the line stays consistent. Thresholds, as the lead set them: both rows under 0.5 of the idle's own at every start, scanned every 8 samples over the whole cycle; no shipped build's fresh-open sound moved.
