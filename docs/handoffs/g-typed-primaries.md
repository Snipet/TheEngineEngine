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

## 1c. The whole cycle, and what makes the outsized pulse (07:41Z)

**The cuts over the whole cycle** (75 starts, every 80 samples, the first write's thump in 20 ms of the idle's own):

| sim | bore out: worst (start), starts at 0.5 or over | length out: worst (start), starts at 0.5 or over |
|---|---|---|
| 1d41b0ad | 0.69 (1040), 1 | 0.60 (1040), 1 |
| A: the primaries do not steepen | 0.09 (2480), 0 | **0.58 (2320), 1** |
| C: no floor on how fast arrivals bunch | **0.63 (3760), 1** | **0.67 (3760), 1** |

So section 1b's doubt was right: **the cuts move the hill; they do not end it.** Cut A happens to leave the bore's under; the length's is over at another start.

**IE-X's measure (07:27):** the typed run's next pulse is 1.30 times the ordinary one; the idle alone makes such pulses by itself (5 of 66 over 1.15 of the median in 2 s); a pulse merely moved reads only 0.03 to 0.23. So the meter reads "outsized less ordinary". The lead's question is then what makes the outsized pulse in the untouched idle.

**Measured here, the untouched idle, 2 s from the hand's moment.** Pulses are the left ear's troughs at least 1000 samples apart; depths are shares of the median:

| sim | pulses | over 1.15 of the median | the largest |
|---|---|---|---|
| 1d41b0ad | 68 | 2 | 1.22 |
| A: the primaries do not steepen | 68 | 4 | 1.32 |
| C: no bunching floor | 68 | 5 | 1.37 |
| D: the builder's flow and jet noise off (`noiseTrim` 0) | 67 | 5 | 1.33 |
| the mechanical voices at -60 dB (`voices.level`) | 68 | 2 | 1.22 |

- **The cylinders do not make them.** Each cylinder's last whole cycle, read as each completes (134 readings in the 2 s, on 1d41b0ad):
  - IMEP 0.95 to 1.04 of its median (1.8 % spread);
  - peak pressure 0.96 to 1.03;
  - trapped mass 0.99 to 1.01;
  - none over 1.15. Without the primaries steepening, the same.
- **Nor the steepening, its floor, the flow's noise or the mechanical voices:** with each taken away, outsized pulses remain, as many or more.
- **They come at no regular place.** On 1d41b0ad: the 5th (1.17), the 20th (1.22), the 31st, 35th and 54th (1.08 to 1.10) of 68. No beat shows in 2 s.

**My reading, not shown:** the cylinders' pulses are even within 5 %, and the gas sound leaving the tail is not. So the unevenness is made between the valves and the tail, by the exhaust's waves adding now constructively, now not: the reflections' timing drifts against the firing as the idle's speed wanders. That is the pipes' acoustics working as meant, not a fault of a pipe. A typed size changes those reflections at once, so it can tip one of those pulses onto the next firing, which fits IE-X's "whatever was typed".
**The cut that would show it, tried and not working:** the speed held fixed over the idle. The rig's frame loop did not take my scratch `holdSpeed` (the same 994 to 1024 rpm with it and without).
*Not tried:* the turbine's part (IE-X's `pTurbine` is the first to part).

## 1d. Shown: the outsized pulses are made by the turbine housing (07:46Z)

**The lead's test (07:42):** the speed held fixed in a core bench probe, then wandering by the idle's own 30 rpm, then the turbine's part cut out. The prediction was written first (g-predictions-24dec.md, 07:43).

**How (MEASURED, Linux).** A scratch probe in `EngineExplore.cpp` (`[.gheld]`, not filed): first.json with the listener's sizes, every element stated as its bare stage states them, written over (the application's route). The start, 3 s of idle, the idle's own speed read over 1 s, then 2 s of pulses (the left ear's troughs, as in section 1c; shares of the median). Speeds are read at each block's end.

| run | as shipped: rpm; over 1.10; over 1.15; the largest | **the housings cut out**: rpm; over 1.10; over 1.15; the largest |
|---|---|---|
| free | 997 to 1018; 2; 1; **1.415** | 997 to 1018; **0; 0; 1.048** |
| the dyno at the idle's own speed | 992 to 1031; 4; 2; 1.315 | 991 to 1030; **0; 0; 1.058** |
| the dyno wandering +-15 rpm at 0.5 Hz | 976 to 1044; 9; **8**; 1.485 | 975 to 1042; 3; **0**; 1.119 |
| the crank's speed written every block | 993 to 1039; 6; 3; 1.232 | 991 to 1037; **0; 0; 1.042** |
| the same, wandering +-15 rpm | 983 to 1048; 7; 5; 1.258 | 981 to 1047; **0; 0; 1.074** |

"The housings cut out" is one scratch line: every collector's `eng.housing[c] = -1` after the builder assigns them (`slots.fm`). The collectors then end direct, as for a supercharger; the turbo's machine still runs.

**What it shows:**
- **With the turbine's housing out of the exhaust's path, the tail's pulses are even:** none over 1.10 at any speed held or free, the largest 1.04 to 1.07. That is the cylinders' own spread (IMEP 0.95 to 1.04, section 1c), even with the speed wandering by 30 rpm (the largest 1.12).
- **With it in, they are uneven:** 1 to 8 of 68 over 1.15, up to 1.42 to 1.49, and more as the speed wanders.
- **So the outsized pulse is made at the turbine housing** (card F's machine at `XJ_HOUSE`, first.json's twin scroll on one collector), not by the pipes' waves as I read it in section 1c. That reading is withdrawn.

**What I could not do:** hold the speed fixed at the firing's scale. The dyno at idle wanders 39 rpm; the bench's `holdSpeed` does not act at idle; the crank's speed written every block still swings within the block. So "held fixed, even" is not tested as the lead asked. The turbine cut answers the question without it: even, whatever the speed does.

**Whose, and is it meant:** not `sim/exhaust`'s pipes. The housing junction is the builder's (`XJ_HOUSE`), and what it does is card F's machine's (`sim/boost/machine.fm`). HEAT's section 11 found that machine's `downpipe()` takes the gas at the MEAN of the two houses, one empty and cold, on twin scrolls on one collector, which first.json is; N2's five mend that (not in 1d41b0ad). Whether these pulses are that fault: not tested. The next cut would be the same probe on N2's five.

**For IE-X's meter:** the idle's own spread, as shipped on 1d41b0ad, free, 2 s, is 1 of 68 over 1.15, the largest 1.415 of the median, the least 0.917. With the housing out, 0 over 1.10, the largest 1.048. So "the idle's own pulses are uneven and that is right" holds only if the housing's unevenness is right, which is the question above.

## 1e. On N4's turbo stack the idle is even: the maker is the twin scroll fed by one collector (07:50Z)

**The lead's ask (07:46):** the same probe on N2's five. The tree is N4's turbo stack, `n4.md` section 40: 1d41b0ad, then the diesels' three, N2's four, `n2-scroll-feed-apply-on-n4`, `n4-feed-second-house` and `n4-one-collector-case`, by plain `git am`. **Its `sim` is 5cba88a8, N4's sum, matched.** With `n4-turbo-builds-2` the content is 4fedbeb9 (the four at A/R 0.50). The stack touches no host code, so the 1d41b0ad probe binary runs its `sim`.

| first.json's idle, 2 s, [.gheld] | free: over 1.10, over 1.15, the largest | the dyno wandering +-15 rpm | the crank pinned each block |
|---|---|---|---|
| 1d41b0ad, as the file states it | 3, **2, 1.399** | 5, 2, 1.450 | 2, 2, 1.230 |
| the stack's code, **the build as shipped**, the listener's sizes | **0, 0, 1.052** | 4, 0, 1.118 | 0, 0, 1.044 |
| the same, as the file states it | 0, 0, 1.046 | 2, 0, 1.128 | 0, 0, 1.046 |
| the stack's code, **the stack's own first.json**, the listener's sizes | **0, 0, 1.066** | 4, 0, 1.106 | 0, 0, 1.045 |
| the same, as the file states it | 0, 0, 1.061 | 8, 0, 1.129 | 0, 0, 1.040 |

**What it shows:** on the stack's code first.json's idle pulses are even, within the cylinders' own spread, with either content and either set of sizes. That is the same as with the housings cut out on 1d41b0ad (section 1d). It is so even for the build as shipped, because N2's `n2-scroll-feed` (93c841c6) runs a twin-scroll housing fed by one collector as one scroll in code: "the second scroll is never fed and averaged under the outside air", HEAT's section 11 fault. So the outsized pulses of section 1c are that fault, and **its mend is already written: the turbo window.** My prediction that the shipped build stays uneven on the stack's code missed, for that reason.

**What it means for the card:**
- **Nothing to mend in `sim/exhaust`.** The typed primaries' and collectors' rows were a fault-made outsized pulse tipped onto the next firing.
- **The turbo window also evens the idle of the engine a person drives first.** For the owner's choice.
- **For IE-X's meter:** on 1d41b0ad the idle's own pulses are uneven because of a fault (2 of 68 over 1.15, up to 1.40); on the stack they are not (none over 1.10, up to 1.05 to 1.07).
- *Not run:* the typed rows themselves on the stack, by the listener at every start. That is the meter's own check, IE-X's.

## 2. Next, before any mend (as written at 06:55; superseded by 1e: nothing to mend in sim/exhaust)
- **Shown, not read:** where the floor binds. I'll count in each primary, sample by sample, with and without the write, over the 20 ms.
- **Heard?** The row's level against the idle's own, by band, at 1040.
- **A mend's shape, to be measured, not filed:** the floor (and the mean) told of a size move as it happens, e.g. the arrivals already written retimed by the same ratio, so the line stays consistent. Thresholds, as the lead set them: both rows under 0.5 of the idle's own at every start, scanned every 8 samples over the whole cycle; no shipped build's fresh-open sound moved.
