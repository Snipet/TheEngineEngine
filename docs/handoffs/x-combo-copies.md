# X: the nightly's combinations judged over copies — the bound, the records, the cost

Written by X, 23 Dec 2026 (first written at 15:57:13 UTC; rewritten to the lead's rulings at 17:31:08 UTC). Every figure
below was measured unless it is marked as a reckoning. Each run's prediction was written before the run, and its miss is
given where it missed.

## x-watch-report-case: report() itself fails on a grown watch (31 Dec, the lead's word of 22:38:46)

VER-S's low note on v5: with `report()` made to print a watch's red instead of failing on it, all three day groups
stayed green, because the cases read `filedWord` and `filedLines`' word, not `report()`'s FAIL_CHECK. A small file of
its own over v5, for the next push (v5 is not opened again): `docs/handoffs/patches/x-watch-report-case.patch` (sha256 df08d6b01bfc7343628dc543daba081b65470df8bf272abc219b7c9d34ce8992; first filed at 661f719c with two cases), two
commits over v5's tip b2be9399. It holds three fast-1 cases in FiledWordTest.cpp:
- "report() passes a watch's row that has not grown": an ungrown watch's row, nothing failed;
- "report() fails the night on a watch grown over its red ceiling, confirmed" (`[!shouldfail]`): it fails at the
  ROSE line, Report.cpp:387.

- "report() passes a watch grown over its red ceiling at 40 that the 80 pooled do not confirm" (VER-S, 22:46): the
  same grown row with its 80 pooled at 2.3, under the ceiling. With it, the pooled figure alone stands between this
  case and the red, so the red can't come from anything else in report(): a false check planted beside the watch's
  line turns this case red.

The first makes the second fail for the watch alone. Mutation: with `report()` printing the red, the second case is
red. fast-1: 35 cases, 34 passed and 1 failed as expected, 77 s here. lint ok. libc++ clean. Tests only, and
milliseconds.

## THE FILE AFTER THE ROUND, v5: the heavy day cases to the night, the same laws by day over fake copies (31 Dec, from 20:23)

`docs/handoffs/patches/x-known-ceiling-v5.patch`, sha256
8684e1449ae8faf26ecac328ffd699a6082a02204ae9e19c272a30a5dc135afa: twelve commits over 0421bca0 (main's 0429792f outside
docs). Its tip is b2be9399.

**Its proof:**
- The whole tier on its tip: 1122 of 1122, 1363 s, ending 21:53:33. In it, combo.fast-1, -2 and -3 took 97, 110 and
  50 s on four lanes.
- The six night forms over real runs: 6 of 6, 287 s on four lanes (ctest -R "over real runs").
- lint ok (783 sources). libc++: 20 of 20 sources clean.
- The ctest names carry the prefix "combo." (as K's lists must).

v4 (28f3d068) is HELD and superseded (the lead, 20:23:52, on IE-C's measure). Its HeldTest cases put the day's
`combo.fast-2` and `fast-3` at 4.3 and 9.4 times their seconds at 132fb456 on IE-C's machine, near the 900 s timeout
on CI. My v4 page called them 356 and 402 s "on a shared machine; each has a limit of 900 s": that was the place to
stop and say it. v5 is v4 and one commit, e1ff305a.

**How:** a day case of the judge's wiring needs the judge to run, not the engine. In a `FakeCopies` scope the short
tour is a build that does not load (a run of no samples, some milliseconds), and every copy's verdict is made by the
copy hook: the short tour's one window, `start`, against the hand-made bound 0.02, with its click, as a real short
tour gives it against tinyBounds. The judge's own stages, confirming draws, second line, held rows and gap test then
run as they do by night. Each case's body is one function, played by day over fake copies and by night over real
runs (", over real runs"). The guard's reference part stays on real runs (ownReference requires them): 5 copies and 3
by time.

| case (HeldTest.cpp) | what it holds | v4 by day (s, here) | v5 by day (s) | its night form |
|---|---|---|---|---|
| a red is confirmed by 40 fresh draws pooled to 80 ... | a red is confirmed against the steady reference, else NEAR | 285 | 0.7 | ", over real runs" |
| a held row is judged by its own listed interval ... | held, red when it grew, confirmed, back under | 234 | 0.5 | the same |
| a held row's red is its own check ... | no older record holds a held red; a faulty confirming draw is red | 185 | 0.3 | the same |
| a watch's event over its red ceiling at 40 draws ... | the watch's confirming draws, and only then | 211 | 0.4 | the same |
| every copy the judge plays is built under its own shift offset | the nudge's scope at every place a copy is played | 88 | 8.4 | the same |
| the gap test reads the first five copies ... | the gap test of five on a forty row | 48 | 0.1 | the same |
| a row takes its copies when copy 0 is over kCopyGate ... | the gate | 8 | 5.7 (real runs, kept by day) | none |
| a filed record's row plays its 40 copies at once, over fake copies (new) | the forty rule by day | (nightly only) | 0.1 | BoundRulesTest's |

**The day groups**, on this container, each alone and one after the other:

| group | B's tree (0421bca0) | v5 | ratio |
|---|---|---|---|
| fast-1 | 78.4 s | 84.0 s | 1.07 |
| fast-2 | 83.3 s | 86.9 s | 1.04 |
| fast-3 | 53.2 s | 44.7 s | 0.84 |

**The mutations are the measure.** Each turns a DAY case red in v5: 13 of 13.
1. A NEAR event counted as failed: FiledWordTest.
2. The gap test on every copy: the gap case.
3. The confirming draws' nudge scope out: the guard.
4. The by-time scope out: the guard (its reference part, real).
5. The watch's red never given: FiledWordTest.
6. No confirming for a watch: the watch case.
7. The gate at 0.90: the gate case.
8. A watch's ceiling compared on a red row: FiledWordTest.
9. The forty rule dropped: the new forty case over fake copies.
10. A red's confirming never NEAR: the confirm case.
11. A held row's confirming always red: the held case.
12. A held row's growth read loosely: the held case.
13. A held row's red as a click: the held-red case.

Numbers 2, 6 and 9 first ran nothing: their names hold commas, which Catch reads as separators. They were run again
with the commas escaped.

**X-097's watch, filed from 200 copies** (the lead, 20:57, on VER-S's read): the record is itself a draw. Resampling
the 200 for the record and for the night's 40 and 80, no N gives 1.19 x under 1 in 100. By that law the ceiling is
1.24 x the 200's median (1.966), 2.438: false reds 0.5 to 0.7 %, and red on 23, 58 and 93 % of nights for a click
grown 1.19, 1.3 and 1.5 x (x-timing-nudge.md).

**The other filed rows' ceilings**, one line each, as the lead asked:
- X-092's three (3.33, 3.47 and 3.49 over medians 2.68, 2.43 and 2.37) were set on 23 Dec as the 99.5th percentile of
  a median of five over their 40 copies: the record taken as the truth too. They are gates on a failing row, now met by
  a median of 40, which makes them looser, not falsely red.
- X-096 is bimodal, judged by its share of 15 copies over the bound; its ceiling is not read.

**report()** fails the night on a watch's red by its word (`filedLines`), not by the line's text (VER-S, 20:57).

**Its nightly entries new over main** (a full parse of every combo .cpp; sent to K first, just before a clock read of 21:03:51): nine. They are v4's
three, and the six night forms above.

## (HELD, superseded by v5) THE FILE AFTER THE ROUND, v4: x-known-ceiling with the timing nudge, VER-S's three mends and the lead's watch (31 Dec, its tier read at 20:12:58)

`docs/handoffs/patches/x-known-ceiling-v4.patch`, sha256
28f3d068a637ada5df544d5b62ec5f3bf726fb9a52d31111e5512645317c923e: ten commits over B with both of x-combo-lock's
mends (base 0421bca0, the same tree outside docs as K's 0429792f). **v3 (d1d689b9) is SUPERSEDED** and is not to be
laid. v4 is v3's seven commits and three more:

- 91818723, VER-S's three (18:48):
  - the watch said on its NEAR row (`filedSaid`);
  - the gap test of the first five copies;
  - every copy's offset held by a case (`shiftNudgeNow`).
- 6f696979, the lead's fourth (18:48): X-097 a `"watch"` with a RED ceiling of 2.416 (1.19 x its median over 40). It
  is red when the 40 and the 80 pooled with 40 fresh draws are both over it. False reds 0.91 to 0.98 % by resampling;
  a click grown 1.19, 1.3 and 1.5 x is red on 34, 70 and 88 % of nights.
- f8ff8b35, the copy gate as one number, `kCopyGate`, its three figures beside it. It is 0.80 in the file; the push
  sets it by K's reckoning (the lead, 19:29).

**Its proof:**
- The whole tier on v4's tip: 1122 of 1122, 1570 s, ending 20:12:58.
- The forty case (nightly) green. lint ok (783 sources). Its 20 combo, host/test and tee-fuzz sources clean under
  libc++.
- Mutations, each turning its case red: the watch line on NEAR; the gap of five; the confirming draws' and the
  by-time scope; the watch's red; its confirming; the gate; and from v3, the watch's ceiling compared and the forty
  rule dropped. Not every new case has one: NudgeTest's two (the offsets' spread, and a scoped copy playing as by
  hand) have none of their own; the copy guard covers the scope.
- Its nightly entries new over B: three ("a filed record's row always plays 40 copies; the same row without one stops
  at five", "the list mode takes a candidate to 80 copies in two seed families and lists it against its steady
  reference", "the flip references' by-time bound is played from kFlipByTimeCopies copies, not 9"). K's v7 parts hold
  281.
- It changes the night's rows, so its push carries a "[soak]" line and a whole night before it lands, in the order K
  and the lead set.

## (SUPERSEDED by v4) THE FILE AFTER THE ROUND: x-known-ceiling v3 with the timing nudge (31 Dec, its tier read at 18:31:59)

`docs/handoffs/patches/x-known-ceiling-v3.patch`, sha256
d1d689b991c2341486f54f58f5c6b9bc644dd491e5a02c27911a038992dc0e12: seven commits over B (9c851746) with both of
x-combo-lock's mends (fd8c6827, the Windows one; IE-C's iec-file-clock-text, the macOS one). It is not to be laid
before the round ends. Its parts:

- x-known-ceiling v2 and v3 (a row over its bound is a finding held by its own interval; every red confirmed by fresh
  draws; the list mode; the flips' by-time bound from 40 copies).
- The timing nudge, A = 0.15 s as ruled (x-timing-nudge.md).
- A filed record's row plays its 40 copies at once (VER-S's first road). The floor's staleness is said, not red.
- A record whose ceiling is under the row's bound is a watch: it holds nothing and is said every night (X-097 under
  the nudge).
- X-097's text set right: N4 as owner, N3's trace named, the figures over timings and temperatures, and the floor from
  medians of five neighbouring timings (VER-S's second road).
- BoundRulesTest names `<cmath>` (VER-S).

**Its proof:**
- The whole tier on the same chain over B and the Windows mend (c821b1a3): 1122 of 1122, 1710 s, ending 18:31:59.
- Replayed over the macOS mend, only `ReferenceCacheTest.cpp.o` is rebuilt. Stripped of debug information it is the
  same to the byte, and the code is the same, so that tier stands for the file.
- lint ok (783 sources). The new cases: NudgeTest's two and FiledWordTest's two (fast-1), and the forty case
  (nightly, run by hand: 5 copies without a record, 40 with).
- Two mutations bite: comparing a watch's ceiling, and dropping the forty rule.

## x-combo-lock's Windows mend: the attribute form; 29f430e1 WITHDRAWN (31 Dec, from the lead's word read at 17:17:19)

B (9c851746, run 52998804837) was red on Windows at the compile:
`tests\sim\combo\Combo.cpp(982,21): error: unused function 'bootId' [-Werror,-Wunused-function]` (K, 17:16). The
function came with `x-combo-lock`. Both its readers are in the `#else` of the lock's `#if defined(_WIN32)`, so on
Windows nothing calls it.

- **29f430e1 is WITHDRAWN** and is not laid: an `#if !defined(_WIN32)` round the function, four lines more. It
  crossed the lead's word of 17:17.
- **The mend as ruled:** `docs/handoffs/patches/x-combo-lock-win.patch`, sha256
  e9f488f1cde8d214087a0c12deaf4e3e41c69f036e482fb851f05dee96e8b2d8, commit d8ace130 over 9c851746. It is one line:
  `[[maybe_unused]]` before `std::string bootId()` on line 982. The file stays 2704 lines, and nothing else in the
  tree changes. The reason is that the soak on 9c851746 stands for the mended commit if Linux's programs come out
  the same bytes: IE-C proves that with two clean builds of the base, then the mend.
- **X's own check of the bytes (not the proof):** Combo.cpp compiled from 9c851746 and from the mend with the
  build's flags gives the same machine code (`objdump -d`), and the same .text, .rodata and .data. The objects differ
  in their debug information, but that comparison does not count, because the base copy was compiled from another
  path.
- **Its kin, looked for** in every file B changes under `tests/sim/combo/` and `host/test/` (`git diff origin/main
  9c851746`): each `#if`, `_WIN32`, POSIX header and call (`unistd.h`, `signal.h`, `sys/wait.h`, `::kill`,
  `::getpid`, `::fork`, `pid_t`, `errno` names), and `fopen` modes. None other found.
  - Combo.cpp's `<signal.h>` and `<unistd.h>` are under `#if !defined(_WIN32)`, and `pid_t`, `::kill` and
    `::getpid` are each in an `#else`. `errno`, `EEXIST` and `ESRCH` come from `<cerrno>`, outside any `#if`. The
    lock's `lock` parameter is `(void)`-ed on Windows.
  - ReferenceCacheTest.cpp's lock case is whole inside its `#else` (SKIP on Windows), with `<sys/wait.h>` and
    `<unistd.h>` guarded. Its other includes are used or unused alike on both platforms, and no warning names an
    unused include.
  - `std::fopen(lock, "wx")` compiles everywhere. On Windows it is never reached: no set is kept there (processKey
    reads `/proc/self/exe`, so the key is empty, and the lock is taken only for a non-empty key). Were it reached and
    "x" refused, fopen fails with EINVAL, not EEXIST, so the set is played and nothing is waited for.
  - host/test/Scenario.cpp's three lines (the warm hold and the two seeds) have no platform branch.
  - IE-C's check with a Windows-set clang (MinGW headers) over every source B changes found no other error.

## x-known-ceiling v2: REFILED, ITS TIER GREEN; ONE CONDITION OPEN ON THE FLIPS (31 Dec, after 12:49:05)

Written by X.

- **The patch:** docs/handoffs/patches/x-known-ceiling.patch is now v2, sha256
  9be9e5de27c73aa862f5724764b87892f18c602d488517eb54bec429eb95f88f.
  - Commit 10402272; over v4 and x-combo-lock by plain `git am`. It replaces 8cee9359.
- **Its default tier:** 1092 of 1092 green, 12:26:32 to 12:48:12 at 4 lanes, in F (v4 + the lock + v2), a plain
  worktree. Predicted at 12:26:32 (written a few seconds after the start): green, 18 to 30 min. It held.
- **VER-S's read of 11:12, mended in it:**
  - A held row's red is a check of its own, "held", which no older record holds (X-043 had taken one as known).
  - A fault in a confirming draw is red.
  - An event the steady reference does not name gets its factor by its basis.
  - Each mend has a case that fails with it taken out.
- **The cases' time:** the three heaviest moved to fast-2 and fast-3. On a shared 4-core machine fast-1 took 76 s,
  fast-2 356 s and fast-3 402 s; each has a limit of 900 s.
- **OPEN, and v2 does not meet the lead's line without it** (VER-S, 12:30 and 12:33; X, 12:31):
  - A flip is judged by time. Its by-time bound in a nightly case is the median of its reference's first 9 copies
    (`kByTimeCopies`).
  - Three of the turbo six's flips stand at 0.90 to 0.92 of that bound on the window's `sim`: ecu.model, voices.model
    and sound.model.
  - VER-S's model, with v2's factor and its scatter falling as the root of the copies: 5.3 / 14.5 % of changes of `sim`
    red at 9 copies, 1.6 / 3.8 % at 40, 1.4 / 2.1 % at 80.
  - **X's 12:26 figure of 1.2 / 1.8 / 1.5 % was NOT v2.** It assumed an 80-copy bound's scatter and a true steady bound
    for every row, the flips included.
  - The lead's mend, on measure: the flip references' by-time copies raised to the count measure (d) shows, if 40 or
    under and within the Mac's memory at four entries; else the by-time figure kept per window in the store.
  - Measure (d), the turbo six's flip reference at 81 copies by time on the window's `sim`, is running.

## x-known-ceiling: A ROW OVER ITS BOUND IS A FINDING (the lead's rulings, 31 Dec 08:54 to 10:28)

Written by X after 10:50:31 by `date -u`.

### Why, and what the lead ruled

- **The night's coin, from v4's old-simulator night** (a model: each row-event's own copies resampled, the bound drawn by
  three readings):
  - Under bare v4, a change of `sim` that moves nothing heard has at least one unheld red on 95 to 98 % of nights at
    width 0.02, and 46 to 64 % at 0.065.
  - The night is deterministic: K's night on 1d41b0ad matched CI's 2,002 rows to the digit. So the coin is tossed
    once per change of `sim`, not once per night.
- **The ruled design:**
  - A list made by a list-mode night: held rows are those whose median of 80 copies stands at 0.97 of the steady
    bound or over.
  - A held row is held by its own interval: red when a night's 14th of 40 is over the listed 27th. There is no
    ceiling.
  - Every red, held or not, is confirmed by 40 fresh draws pooled to 80, against the reference drawn at 4 x its
    copies.
  - The list mode's candidates are any event with one of its first 5 copies over 0.60. It stops a candidate at 15
    (median at or under 0.60) and at 40 (under 0.85).
  - The shards are dealt by reference.
- **The model's line with all of it:** 0.9 to 1.5 % of changes of `sim` at width 0.02; 0.4 to 0.9 % at 0.065. The
  lead's line is under 2 %.
- **The lead's order:** B goes first under bare v4 if its gate night is green. x-known-ceiling is the first file after
  the round, before the next `sim` window's gate.

### The file

- **The patch:** `docs/handoffs/patches/x-known-ceiling.patch`, sha256
  8cee9359d2839dd140495df3b6a9028aa0b431df7d0c545620fa49e862bf84e9.
  - Commit db7269f1; tests/sim/combo only: 9 files, +1010 -56.
  - Over v4 (6c267956) and x-combo-lock, by plain `git am`.
- **Its proofs on the filing tree:**
  - The new cases pass: the seed families; the held list's check; the pooled confirming; a held row by its own
    interval; the list mode at 80 copies.
  - Each rule's case fails with that rule taken out: the seed family past 40, the confirming, the held skip, the
    pooling, and the held confirming.
  - The combo groups fast-1, fast-2 and fast-3 pass (28, 10 and 4 cases); the night cases pass.
  - A real list-mode run of two pieces went through run-shard.sh to make-held.py: 6 listed, 0 held, no fault.
  - **Its default tier is NOT yet run.** It waits for the window night, which shares the machine.
- **Its limit:** the model's draws are re-dealt on one simulator's rows with one shape of click. A `sim` change that truly
  moves a row by a tenth will show, and should.

### The list mode's tools

- `docs/handoffs/probes/x-list-mode/` holds `run-shard.sh`, `deal.py`, the README and eight provisional shard lists.
- The lists come to 2.1 to 2.9 h a shard at 4 lanes (old night's counts, candidates scaled 1.0 to 1.5). 75 references
  are drawn 77 times over the eight shards.
- **A cost I first gave wrong:** 40,000 to 56,000 runs. The candidate rule gives 1,612 candidates on the old night alone,
  so it was about 140,000 before the stops.

### Two true draws beside the model

- **N4's half night under bare v4** (the round's tree, sim 4426ef63):
  - 0 combo reds; 17 rows NEAR, all with no record; 10 row-events at a median of 0.97 or over.
  - The nearest to red began its interval at 0.977, against 1.02 needed at width 0.02. Three NEAR rows had medians
    over their bounds: the turbo six's tour at the start (1.057), the mild six's tour at the lift (1.037), and the mild
    six's pull at shift 3-2 (1.059).
  - The small four's fuel+ECU rows at shifts 3-2 and 1-2 stood at 1.02 to 1.09 of their bounds.
- **The window night** (v4 on the window's tree) is still running: 54 of 141 entries in at 10:50.

## K's RECKONING, AND THE CAP WITH THE REFERENCES HALVED (the lead, 31 Dec 08:41; X's measure, 08:46)

Written by X after 08:46:20 by `date -u`.

- **VER-S: x-combo-lock (d7cf66eb) is GO** (08:34 by its message). It checked my case and live runs: an unwritable
  folder, a holder killed mid-draw, and four waiters behind a dead lock. The double draw: agreed, waste only.
- **K's reckoning, on the slowest runner class (a 7763), the lead's relay:**
  - v4 at 40: 396 min (361 to 420); the middle way 374 (342 to 397); the cap 359 (329 to 380).
  - Tonight's tree's judge: 216. The job's limit is 350, GitHub's 360.
  - No form fits one job at its middle figure.
- **The lead's ruling:**
  - v4 at 40 lands as two jobs (some 200 min each), if the owner accepts the cost; K writes the split as a held file.
  - The lock rides in any case.
  - The middle way and the cap stay held, for a no.
- **For a no, figures only** (no file): the cap with the references halved, 80 copies to 40 and 20 to 10.
  - **Prediction** (08:45:18): the bound's scatter rises about sqrt 2; false red at width 0.02 of about 0.2 % with
    the bound held, 1 to 2 % at full references and 2 to 5 % at halved; the catch about the same.
  - **The saving:** references are 2,720 of v4's night's 9,046 runs. Halved, they save 1,360 (15 %); with the cap,
    2,535 (28 %).
  - **In K's minutes, roughly:** v4's 396 against the cap's 359 puts the combos at about 285 min. Halving saves
    about 43 min: the cap with halved references about 316, the middle way about 331. Neither leaves K's 50 minutes.
  - **The bound's own scatter,** from the night's 108 kept references (each event's copies bootstrapped),
    |b/b0 - 1|:

| reference copies | median | 95th |
|---|---|---|
| 80 | 0.97 % | 3.81 % |
| 40 | 1.46 % | 5.16 % |
| 20 | 1.77 % | 9.48 % |
| 10 | 2.59 % | 12.69 % |

  - The bootstrap reads narrower than Combo.cpp's measured re-draw at 80 (1.6 % at the median). So each figure
    below is given as the bootstrap and, in brackets, widened by 1.6 / 0.97.
  - **The cap at 15:** the night's 457 row-events with 15 or more copies, each scaled to a median of s times its
    bound, 200 bound draws each. Red:

| s | width | bound held | full references | halved references |
|---|---|---|---|---|
| 1.0 (false red) | 0.02 | 0.00 % | 0.13 % (1.10) | 0.46 % (2.71) |
| 1.0 (false red) | 0.065 | 0.00 % | 0.00 % (0.09) | 0.02 % (0.43) |
| 1.3 | 0.02 | 93.7 % | 93.5 % (93.1) | 93.2 % (92.5) |
| 1.5 | 0.02 | 98.0 % | 97.9 % (97.9) | 97.9 % (97.9) |

  - **What it means:**
    - At the measured scatter, halved references put false red at the strictest width at 2.7 %, over the lead's
      1 in 100.
    - Halved references need the width's floor raised to about 0.045: there, 0.95 % false red (0.76 % at 0.05),
      the scaled catch 89.8 % at 1.3 and 97.4 % at 1.5.
    - The floor of 0.02 was set to the bound's re-draw at full references. It cannot be kept with half of them.
  - **The limit:**
    - These catches scale a row's own spread, which VER-S's planted clicks showed overstates the cap's catch (82.8 %
      at 1.5 by clicks, against 98 % here).
    - The planted-click catch with the bound jittered, at full and halved references, at widths 0.02 and 0.045, is
      asked of VER-S.
    - The per-window count path of the bound is not modelled.
  - **MISSES:**
    - The scatter's size: I predicted 1.6 % rising to 2.3 % at the median; the bootstrap gives 0.97 % rising to
      1.46 %. The ratio held.
    - False red with the bound held: I predicted about 0.2 %; it is 0.00 % (this night alone; the 0.18 % was both
      simulators).
    - False red with references drawn: I predicted 1 to 2 % at full and 2 to 5 % at halved. It is inside that range
      only when widened (1.10 %, 2.71 %), and below it by the bootstrap (0.13 %, 0.46 %).
    - The catch at 1.3: I predicted a few points lower at halved references. It is 0.4 points lower at the same
      width.
  - **Card (c),** re-keying the references on sim + content + source and caching them in CI, makes them free on any
    night whose simulator did not change. Halving matters only on the nights it did.
- **The lead's ruling (08:46:43):**
  - No sound form of v4 fits one job with room.
  - If the owner says no to two jobs, they are offered this table as the weaker thing it is. It is not prepared as a
    file.
  - Card (c) stands for after the round, with K.
- **VER-S's planted clicks with the bound drawn** (08:47 by its message). The lead had held this until an owner's no;
  VER-S ran it before that ruling reached it.
  - Its draws: 80 a size, 40,000 resamples. The bound is drawn each resample from a t of 4 degrees, scale 2.16 % at 80
    reference copies and 3.24 % at 40 (median 1.6 and 2.4 %, 95th 6.0 and 9.0 %). The scatter is X's figures, not
    VER-S's measure.
  - Red, %. What is not red is NEAR; a click read "under" is at most 0.03 %.

| | cap, 80 refs | cap, 40 refs | middle, 80 | middle, 40 | v4, 80 | v4, 40 |
|---|---|---|---|---|---|---|
| click 1.31, width 0.02 | 40.3 | 40.1 | 83.9 | 82.2 | 84.3 | 82.6 |
| click 1.31, width 0.045 | 35.8 | 34.7 | 78.7 | 75.7 | 79.1 | 76.1 |
| click 1.51, width 0.02 | 78.9 | 78.4 | 99.4 | 98.9 | 99.5 | 98.9 |
| click 1.51, width 0.045 | 71.6 | 70.5 | 98.6 | 98.0 | 98.6 | 98.1 |
| no click at 0.90, width 0.02 | 0.05 | 0.20 | 0.09 | 0.34 | 0.09 | 0.34 |
| no click at 0.95, width 0.02 | 0.24 | 0.76 | 0.46 | 1.57 | 0.46 | 1.58 |
| no click at 1.00, width 0.02 | 2.1 | 3.9 | 4.5 | 8.1 | 4.6 | 8.2 |
| no click at 0.95, width 0.045 | 0.10 | 0.42 | 0.17 | 0.80 | 0.17 | 0.80 |
| no click at 1.00, width 0.045 | 0.74 | 1.8 | 1.5 | 3.6 | 1.5 | 3.6 |

  - **VER-S's reading:**
    - Halving the references costs the catch 1 to 3 points at most. It costs false reds: two to four times as many on
      rows near their bound.
    - Width 0.045 brings those back to about the full references' figures at 0.02, for 5 to 7 points of catch at 1.31
      and 1 at 1.51 (8 under the cap).
    - The middle way with halved references at 0.045 (75.7 % and 98.0 %) catches far more than the cap with full
      references (40.3 % and 78.9 %): if runs must be saved, save them on the references first.
    - With the bound drawn, its earlier 82 to 83 % for the cap at 1.51 is 79.
  - **X's reading, beside it:**
    - With the bound drawn, a row at exactly its bound is red 4.6 % of nights under v4 itself at width 0.02 (against
      0.65 % with the bound held).
    - That figure rests on the heavy tail fitted to my two quantiles. My own bootstrap, with no fitted tail, gives
      1.10 % for the cap there.
    - Either way, a row that sits on its bound is red some nights under every form. It is a row to file, not a false
      red to count against a judge.

## THREE FILES OVER v4: x-combo-lock, x-judge-night-mid, x-judge-night-15 (the lead's rulings, 31 Dec 07:44 and 07:54)

Written by X. The lead's messages were sent at 07:43:40 and 07:54:03 by `date -u`; this page was pushed after 08:29:47.

- **The order of choice** (the lead, 07:54), when K's figure is in:
  1. v4 at 40, if it fits with room;
  2. else the middle way;
  3. else the cap, with its NEARs read every night.
  The owner's split, if given, ends the question.
- **The lock rides in any case.** The other two are HELD.

### x-combo-lock: card (5), the stale lock. For the round, behind v4. VER-S reads

- **The file:** docs/handoffs/patches/x-combo-lock.patch, sha256 d7cf66eb78eac745d8256dc5591901528fcb7fd490271ef73643e27cd1a1745c.
  - Commit abbfb23b; tests only (tests/sim/combo: Combo.cpp, Combo.h, ReferenceCacheTest.cpp).
  - Over v4 (6c267956) by plain `git am`, alone, and before or with x-judge-night-15.
- **What it does** (`takeReferenceLock`, `referenceLockHolderGone`, `touchReferenceLock`):
  - The lock is the same file made with "wx" beside the kept set. It now holds its maker's pid and this machine's boot
    (/proc/sys/kernel/random/boot_id).
  - The holder touches the lock after each copy it draws, so "untouched" means "not drawing". A live holder is never
    cleared for drawing long: an 80-copy reference on a slow runner is not near 15 minutes between two copies.
  - A waiter clears a lock at once when its holder is gone: no such pid here (`kill(pid, 0)` gives ESRCH), or another
    boot's. Another boot's lock is one restored from a cache, which is what card (c)'s cache step would bring back.
  - A lock untouched for 15 minutes is cleared, in place of an hour. That covers a holder that cannot be told: a lock
    being written, or a pid used again.
  - Where no lock can be made (`fopen` fails with anything but EEXIST: an unwritable folder, or none), the set is
    drawn and not kept, with one `::warning::reference store: ...` a process. There is never a wait. This is the loop
    that ran for ever.
  - Two waiters that both find a dead holder may both draw. That is the same set, kept once by its rename: waste, never
    a wrong figure.
- **Its case** (`the reference lock: ...`, [fast][fast-1][combo], 25 assertions), in four parts:
  - **A lock left by a killed process:** a forked child exits and is reaped, and its pid is written in the lock. The
    next run takes the lock in under a second, and the lock then names it.
  - **Another boot's lock:** its holder is gone, whatever its pid.
  - **A live holder** (this process) is waited for until its set is kept: three waits, then Kept. Its lock is never
    taken away.
  - **The age:** an untouched lock 16 minutes old is cleared; one 14 minutes old is not. A touch starts its age again.
  - **A folder that takes no lock** (none, or a file in its place) gives Unkept at once. The set is never waited on and
    no lock is made.
- **That the case bites** (two mutations, each built and run, the case under a 20 s timeout):
  - With "the holder is gone" always false, the case does not end (Terminated): the killed holder's lock is waited on.
  - With the EEXIST test taken out, it does not end either: the unwritable folder's loop is back.
  - **Its limit:** a mutation shows as a hang, which ctest's timeout reads as a failure, not as a quick red.
- **Its tier:** **1092 of 1092 green**, 07:50:08 to 08:08:36 at 8 lanes, in F (v4 + the lock), a plain worktree. The case rides in `combo.fast-1`, which passed in 140 s.
- **Prediction** (07:47:05): builds clean; the case passes; the cache's first case is unchanged; tier 1093 of 1093.
  - **MISS:** the tier is 1092, not 1093. It counts ctest entries, and a Catch case tagged [fast-1] adds none.

### x-judge-night-mid: the middle way. HELD: second in the order. VER-S reads its code (its GO in principle given)

- **The file:** docs/handoffs/patches/x-judge-night-mid.patch, sha256
  9a4693bb4a4968e8db4e2ebb217bec0cbdb46532801f1c9543e7247849e46483.
  - Commit 883a4071.
  - Over v4 (6c267956) by plain `git am`, alone or after the lock.
- **The rule:** 15 copies. A row goes on to 40 only where the 15 leave the event undecided AND their median is over the
  bound (over 1.0 of it).
  - Undecided at 15 with the median at or under the bound, the row stops there: NEAR.
  - The NEAR line, and its `::warning::` with no record, print the median's side: "(under its bound, stopped at 15)",
    "(under its bound)" at 40, or "(over its bound)". A reader can skip the under ones.
- **Its cases:**
  - The night's read-by-count case keeps its 40 copies. Its straddling "start" now has 8 of the first 15 at 1.03, so
    its median is over the bound and the row goes on.
  - A new night case stops a row at 15: "start" has 8 of 15 at 0.97, its median under. It is NEAR over 15 copies,
    and "the rest" is red on the same 15.
- **Its proof** over the lock (14eb07c9, F), predicted 08:09:18:
  - All three night cases pass (08:09:43 to 08:14:37).
  - fast-1, fast-2 and fast-3 pass: 24, 10 and 4 cases.
  - With the median's test taken out, the stop case fails 3 of 3: the row goes to 40. As predicted.
- **VER-S's measure** (07:54): planted 2 ms clicks, 80 draws a size, 40,000 resamples, the bound held still, width
  0.02 (the row's own). Red / NEAR / under, %:

| click: the row's median, of its bound | cap at 15 | middle | v4 at 40 | middle goes on to 40 |
|---|---|---|---|---:|
| none (0.58) | 0 / 0 / 100 | 0 / 0 / 100 | 0 / 0 / 100 | |
| 1.31 | 37.2 / 62.8 / 0 | 82.3 / 17.7 / 0 | 82.8 / 17.2 / 0 | 60 % |
| 1.51 | 82.8 / 17.2 / 0 | 99.8 / 0.2 / 0 | 99.9 / 0.1 / 0 | 17 % |
| 1.88 | 99.8 / 0.2 / 0 | 100 / 0 / 0 | 100 / 0 / 0 | |

  - Red at width 0.065, for the cap / middle / v4: at 1.31, 29.5 / 72.0 / 72.3; at 1.51, 69.3 / 99.0 / 99.0; at
    1.88, 99.8 / 100 / 100.
  - **Its price is in NEARs only.** An unclicked row scaled to a median of 0.90 is NEAR in 57.5 % of draws (v4 12.7);
    at 0.97, 90.3 % (75.4).
  - **Its false red is v4's own:** 0.06 % at 0.97; 0.64 % at 1.00 (v4 0.65).
  - **The cap's catch is weaker than my 97.5 %.** At a median of 1.5, VER-S finds 82.8 %. A real click widens the
    row's spread (its 10th to 90th: 0.97 to 1.99 of the bound), where my measure scaled the row's own.
  - VER-S's word: the cap is GO only with every NEAR read each night, and a row NEAR two nights running played to 40
    by hand or taken as red.
- **X's count on v4's old-simulator night** (no prediction written; the guess was VER-S's and the lead's):
  - Of the 47 rows that went to 40, 20 still go under the middle way and 27 stop at 15.
  - One row (flip / boost.model / turbo-six) is not rebuilt from the log; it is counted as stopping.
  - What 40 copies had decided on the 27 stopped rows: 22 events under, 11 NEAR, 0 red. Under the middle way the 22
    become NEARs printed "under".
  - Runs saved: 675 of the night's 9,046, some 7.5 %. The cap saves 1,175, some 13 %. On the lead's rough 355 min:
    the middle about 328, the cap about 310.
  - Each row's width is not in the log. The stage is read at both 0.02 and 0.065, which agree on "undecided at 15"
    for every event counted.

### x-judge-night-15: the cap at 15 copies. HELD: on only if K's reckoning says v4 at 40 does not fit. VER-S reads now

- **The file:** docs/handoffs/patches/x-judge-night-15.patch, sha256 758a9611bf6744e17a9cb87e5c789753ffb41d12274baa82ff247aa18bca7a93.
  - Commit bbd6447d.
  - Over v4 (6c267956) by plain `git am`, alone, or after x-combo-lock. v4's own sum is untouched.
- **What it does:**
  - `kMostCopies = 15` (Combo.h): `judgeCopies` takes a row to 15 copies and no further.
  - Undecided at 15 is NEAR, said and not red, with its 15 copies.
  - The 40 stage (`playTo(40)`) is taken out, and the comments that named 40 now name the cap (Combo.cpp, Combo.h,
    Report.cpp).
  - The figures in its commit: the measure of 07:43, below in "v4's COST". **Its catch there is overstated:** read
    VER-S's planted clicks under the middle way.
- **For VER-S's GO again,** what changes:
  1. **NEAR is said at 15, not 40.** A row the 40 stage would have decided is NEAR.
  2. **The catch is 97.5 %, not 100 %.** Measured on the 555 row-events with 15 or more copies, each row's own figures
     scaled to 1.5 x its bound. A missed catch is NEAR, never a pass.
  3. **False red is 0.18 %, against the 40's 0 %**, on the same row-events with their median set at their bound.
  4. **The night's case of the read by count, the 40-copy one:**
     - That case was VER-S's of 31 Dec 01:01: "start" straddling took the row to 40, and "the rest", read after it,
       was read at the places for 15.
     - With no row past 15, that hazard cannot come: every event a row judges is read on the same 15.
     - The rule itself (copyInterval by the count the row has) is kept in the code, and held by day by
       stageOf's case ("the third stage's interval is read by the row's count of copies", fast).
     - The night's case is re-made at the cap: "the judge takes no row past its cap: an undecided event is NEAR at 15,
       and one read after it is judged on the same 15".
     - In that case "start" straddles (NEAR at 15, never taken on), and "the rest" has 3 copies at 0.8 of its bound
       and 12 at 1.1 (red on the same 15). It checks copiesTaken == 15.
     - Red with the cap taken out: the row goes to 40.
  5. **The other night case** ("... through its third stage to red") now asks for red over 15 copies exactly, and
     copiesTaken == 15.
- **The limit of the measure, to be said with it:**
  - The 97.5 % scales a row's own scatter. A real planted click adds a level, and a level is easier to see over 15
    than a scaled scatter.
  - **VER-S's audio break at 15 copies is the truer test.** Asked of VER-S.
- **Its proof:** over the lock (e60ae074, F), predicted 08:09:18:
  - Both night cases pass: the cap case 3 assertions, "... to red" 2.
  - fast-1, fast-2 and fast-3 pass: 24, 10 and 4 cases.
  - With the 40 stage put back, the cap case fails 3 of 3 (08:29). As predicted.

## v4's COST ON THE LONG RUN: WHAT IT CAN BEAR (the lead, 07:34 and 07:41)

Written by X. Sent to the lead before 07:43:39 by `date -u` (stamped "07:44" there: a minute late). The lead's rough
sum: some 355 min on the slowest runner class, for a limit of 350.

- **Where the night goes** (v4's old-simulator night, counted in runs; one run is about 4 s of one lane here):
  - first draws: 2,818, 31 %;
  - copies past the first: 3,163, 35 % (252 rows took 5, 23 took 15, 47 took 40; the 40s alone are 1,833);
  - references drawn: 2,720, 30 % (12 x 80 + 88 x 20; 277 of 377 reference lines were read back from the kept store);
  - the second line: 345, 4 %.
- **(a) The least copies, measured** (prediction 07:42:54).
  - On every row-event with 15 or more copies (555, both simulators), the first N in the judge's own order.
  - False red: each row's median set exactly at its bound, width 0.02 (the strictest).
  - Catch: its median set at 1.5 x its bound, width 0.065 (the loosest).
```
row-events with 15 or more copies: 555 ; with 40: 372
N=15: ranks 4 and 12, coverage of the median 96.5 %
N=11: ranks 2 and 10, coverage of the median 98.8 %
N=9: ranks 2 and 8, coverage of the median 96.1 %
N=15: FALSE RED (median at the bound, width 0.02): 1 of 555 = 0.18 %;  CATCH (median 1.5 x, width 0.065): 541 of 555 = 97.5 %
N=11: FALSE RED (median at the bound, width 0.02): 0 of 555 = 0.00 %;  CATCH (median 1.5 x, width 0.065): 530 of 555 = 95.5 %
N=9: FALSE RED (median at the bound, width 0.02): 1 of 555 = 0.18 %;  CATCH (median 1.5 x, width 0.065): 538 of 555 = 96.9 %
on the 372 row-events with 40 copies: N=40: false red 0 (0.00 %), catch 372 (100.0 %)
on the 372 row-events with 40 copies: N=15: false red 1 (0.27 %), catch 362 (97.3 %)
```
  - **Every N holds false red under 1 in 100. None keeps the full catch**; a missed catch is NEAR, never a pass.
  - Predicted a 100 % catch at 15 and 11: **missed**.
  - The limit of this measure: it scales a row's own scatter, while a real planted click adds a level. VER-S's audio
    breaks are the truer test.
  - Runs: capped at 15, 87 % of now; at 11, 84 %; at 9, 82 %.
  - **X's choice if one must: cap at 15** (drop the 40 stage). About 13 % saved, about 310 min on the lead's 355.
  - For VER-S's GO again: NEAR said at 15, not 40; catch 97.5 %, not 100 %; the trap case re-made at 15.
- **(b) Copies on half the shards by turns:** about 14 % saved, about the same as (a). It loses more: half the rows a
  night are judged on one draw, and a red takes up to two nights to show. (a) is better on every count.
- **(c) References are 30 %,** drawn again whenever the binary changes, because the kept store's key includes the
  executable's hash. Keyed on sim + content + tests/sim/combo's source and kept across nights by CI's cache, they
  would be reused on every night whose simulator did not change: up to 30 % saved. My key change plus K's cache step;
  a card.
- **Card (5), the stale lock, in CI** (Combo.cpp, the LockGuard):
  - The lock is a file made with "wx", taken away when its scope ends. One older than an hour is cleared as a dead
    process's, so with a writable folder a waiter loses at most an hour, not for ever.
  - A lock is held only while a reference is drawn (minutes, at an entry's start). An entry killed at ctest's 7200 s
    almost never holds one, and a cancelled job leaves no entry to wait.
  - The risks: a draw that hangs or is killed (up to an hour lost, in a job near its limit); and an UNWRITABLE folder,
    where "wx" always fails, the lock cannot be aged, and the loop runs for ever.
  - The mend: the lock holds its pid, and a waiter clears it at once when that pid is gone; the age limit drops to
    15 min; an unwritable folder means drawing without keeping, with a ::warning::, never a wait. Tests-only, mine.

## v4 IN THE ROUND (the lead's ruling, 31 Dec 06:44): ITS READER's CONDITIONS

- **VER-S: GO (06:03)**, on its condition, in its words and the lead's: **v4 is a judge of LEVEL, not of growth.** A
  row that grows but stays under its bound passes (the flat-plane as built at its 2-3: +63 % by VER-S's medians, from
  0.58 to 0.97 of v4's bound, a NEAR at most).
  - **Not to be quoted as "the window changed nothing".**
- **"141 of 141" is no more than this:** v4 on the OLD simulator (`sim` 45adf5c7), with **164 rows held as known
  findings WITHOUT A CEILING.** A `Known.h` record holds a row whatever its figure (X-036's "0.0057 to 0.0069" is
  text only). The ceiling is a card after the round, `x-known-ceiling`, filed with the growth's watch.
- **The conditions to ride the round:**
  - (1) VER-S's count of the tree's judge over 1 in 100 (mine: 5.0 %);
  - (2) the whole night of v4 on the round's assembled tree before the push;
  - (3) its cost fits the long run. The times entry by entry are in `x-v4-night-times.md`, for K.

## THE WINDOW's 52, READ (31 Dec, from 06:02): the excess before and on the window

**(b) THE TREE's JUDGE's COIN, counted (06:33:58, prediction first; the lead's threshold before any count: more than 1
draw in 100 over the five-copy bound condemns it).**
- The tree's own judge (1d41b0ad's tests/sim/combo, untouched) played its combination references on the old simulator,
  giving each event's five-copy bound.
- Against those bounds: v4's old-simulator night's copies 1 and on, which are other moments of the same engine.
- Start, lift and flip are left out: the tree's judge reads those by time.
```
draws: 13045 on 1303 row-events (copies 1 and on; start, lift and flip left out, read by time); over the five-copy bound: 1045 = 8.0 %
  large-diesel / pull: 6 of 580 = 1.0 %
  large-diesel / tour: 0 of 48 = 0.0 %
  small-four / pull: 123 of 1465 = 8.4 %
  small-four / tour: 0 of 24 = 0.0 %
  turbo-six / pull: 102 of 1788 = 5.7 %
  turbo-six / tour: 8 of 261 = 3.1 %
  turbo-six-mild / pull: 569 of 5750 = 9.9 %
  turbo-six-mild / tour: 50 of 516 = 9.7 %
  turbo-v8-dual / pull: 61 of 681 = 9.0 %
  turbo-v8-dual / tour: 33 of 426 = 7.7 %
  v8 / pull: 85 of 1320 = 6.4 %
  v8 / tour: 8 of 186 = 4.3 %
skipped copies lines (no five-copy bound by name): 743

ROWS THE TREE'S JUDGE PASSED on the old simulator (copy 0 under the five-copy bound): 1221 row-events, 11652 other draws; over the five-copy bound: 582 = 5.0 %; row-events with at least one draw over: 163
  large-diesel / pull: 6 of 580 = 1.0 %
  large-diesel / tour: 0 of 48 = 0.0 %
  small-four / pull: 56 of 1312 = 4.3 %
  small-four / tour: 0 of 20 = 0.0 %
  turbo-six / pull: 74 of 1686 = 4.4 %
  turbo-six / tour: 1 of 222 = 0.5 %
  turbo-six-mild / pull: 328 of 5075 = 6.5 %
  turbo-six-mild / tour: 11 of 441 = 2.5 %
  turbo-v8-dual / pull: 43 of 617 = 7.0 %
  turbo-v8-dual / tour: 5 of 344 = 1.5 %
  v8 / pull: 56 of 1163 = 4.8 %
  v8 / tour: 2 of 144 = 1.4 %
```
- **The rows the tree's judge PASSED on the old simulator: 5.0 % of their other draws lie over its five-copy bound**
  (582 of 11,652, on 1,221 row-events; 163 row-events with at least one over). That is five times the threshold, so
  the tree's judge is condemned: it reds an engine that has not changed.
  - The count rests on rows v4 took into copies, which are its higher ones, so over every row the rate would be lower.
  - Predicted: 5 to 20 %. It held.

**v4's CONTROL AGAINST ITSELF** (06:45:36 prediction; the lead's threshold before any count: v4's false red under 1
in 100):
- Setup: 25 rows per reference (v8 tour, v8 pull, turbo-six-mild pull, large-diesel pull), each row a set of further
  moments of the all-off reference, seeded far from the reference's own, judged by v4 against that reference.
- **Old simulator: 100 rows, 0 red, 0 NEAR. The window: 100 rows, 0 red, 0 NEAR.** Predicted: red 0, NEAR 0 to 6. It
  held.
- **What it can say:** 0 of 100 is consistent with "under 1 in 100", but it cannot prove it at that count (the 95 %
  upper limit is about 3 in 100). Most rows passed on copy 0 alone; only some took copies.
- **Two corrections of my own run:**
  - (a) My first run's seeds passed 2^31 from row 15, and `noise.rs` is an int, so every copy of those rows drew one
    stream. The judge's own "not draws" caught them as red, which was right for that run. The run is withdrawn and was
    played again with seeds under 2^31.
  - (b) Two runs of the old simulator then waited 31 minutes on reference locks left by runs I had killed. That is
    VER-S's card (5) met for real: a killed run's lock makes the next wait for ever. I cleared my own stale locks.

**(c) v4 ON THE WINDOW** (b4e2f4f6; the 49 mask rows of K's table, played as the nightly plays them; prediction
06:12:42):
- **0 red, 7 NEAR, 42 clean.** Predicted: red unheld 5 to 20 (**missed**: 0); NEAR 10 to 30 (**missed**: 7).
- **The dc row passes under v4:** the played engine 0.0052, but 2 of 5 copies over, median 0.0049. That is the ruled
  form (the verdict on the copies' median, 17:24). My prediction "red on copy 0" applied the earlier interim rule: a
  miss of mine.
- **Medians, old against new:** of the 22 rows with copies on both simulators, none grew by more than a third. The
  most is engine.custom+intake.model+boost.model / turbo-six / pull / shift 2-3, +33 %. The other 27 had no copies on
  the old simulator: their draw there was under 0.80 of v4's bound.
- **v4's BLIND SIDE, its reader's condition (VER-S, the lead, 06:23): v4 judges LEVEL, not growth.** A row that grows
  but stays under its bound passes. The flat-plane as built at its 2-3 went from 0.58 to 0.97 of v4's bound, a NEAR
  at most, and VER-S's medians say it truly grew 63 %. Growth is for a comparison of nights, not for one night's
  verdict.

| Row | Event | v4 on the window (row line) | v4 median of its bound (window) | median excess old | median excess window | grew |
|---|---|---|---:|---:|---:|---:|
| valve.model+intake.model+boost.model / turbo-six / pull | shift 2-3 | excess 2.64 of 2.52 | 0.86 | - (0) | 2.17 (40) | - |
| valve.model+intake.model+boost.model / turbo-six-mild / pull | shift 2-3 | excess 2.86 of 3.00 | 0.72 | 2.51 (15) | 2.17 (5) | -14 % |
| engine.custom+valve.model+car.model / turbo-v8-dual / tour | dc | excess 2.48 of 2.80 | - | - (0) | - (0) | - |
| valve.model+fuel.model+car.model / turbo-v8-dual / pull | limiter | excess 3.37 of 4.23 | 0.70 | 3.23 (5) | 2.96 (5) | -8 % |
| engine.custom+engine.wallHeat+exhaust.model / turbo-v8-dual / pull | lift | excess 2.52 of 2.61 | 0.70 | 1.58 (5) | 1.83 (5) | +16 % |
| fuel.model+car.model+voices.model / turbo-six-mild / pull | the rest | excess 2.83 of 2.98 | 0.54 | - (0) | 1.62 (5) | - |
| valve.model+exhaust.model+fuel.model / large-diesel / pull | shift 2-3 | excess 2.79 of 3.09 | 0.87 | 1.98 (5) | 2.35 (5) | +19 % |
| valve.model+boost.model+car.model / turbo-six-mild / pull | shift 2-3 | excess 2.76 of 3.00 | 0.70 | 2.11 (5) | 2.10 (5) | -0 % |
| valve.model+boost.model+voices.model / turbo-six-mild / tour | cut | excess 3.09 of 2.94 | 0.75 | - (0) | 2.21 (5) | - |
| engine.wallHeat+boost.model+fuel.model / large-diesel / pull | shift 2-3 | excess 2.32 of 2.69 | 0.65 | 1.64 (5) | 1.76 (5) | +8 % |
| engine.wallHeat+boost.model+fuel.model / turbo-six-mild / pull | ? | excess 3.35 of 3.00 | - | - (0) | - (0) | - |
| engine.custom+intake.model+voices.model / turbo-six / tour | the rest | excess 2.92 of 3.02 | 0.72 | - (0) | 2.16 (5) | - |
| boost.model+fuel.model+voices.model / large-diesel / pull | shift 2-3 | excess 2.40 of 2.69 | 0.72 | 1.83 (5) | 1.94 (5) | +6 % |
| boost.model+fuel.model+voices.model / turbo-six-mild / pull | shift 2-3 | excess 3.34 of 3.00 | 0.82 | 2.31 (40) | 2.47 (40) | +7 % |
| engine.wallHeat+intake.model+car.model / small-four / tour | the rest | excess 2.39 of 2.77 | 0.67 | - (0) | 1.87 (5) | - |
| exhaust.model+fuel.model+car.model / turbo-v8-dual / pull | limiter | excess 3.21 of 4.26 | - | - (0) | - (0) | - |
| valve.model+boost.model+sound.model / turbo-six-mild / tour | cut | excess 3.40 of 2.94 | 0.87 | - (0) | 2.57 (15) | - |
| exhaust.model+fuel.model+voices.model / v8 / pull | shift 1-2 | excess 3.07 of 3.50 | 0.75 | - (0) | 2.62 (5) | - |
| engine.custom+intake.model+exhaust.model / turbo-v8-dual / pull | lift | excess 2.80 of 2.61 | 0.71 | - (0) | 1.86 (5) | - |
| engine.custom+boost.model+car.model / turbo-six-mild / tour | lift | excess 3.69 of 2.53 / NEAR | 1.04 | 2.65 (40) | 2.62 (40) | -1 % |
| engine.wallHeat+exhaust.model+fuel.model / v8 / pull | shift 1-2 | excess 3.07 of 3.50 | 0.75 | - (0) | 2.62 (5) | - |
| valve.model+ecu.model+car.model / turbo-v8-dual / pull | limiter | excess 3.17 of 4.28 | 0.74 | 3.05 (5) | 3.17 (5) | +4 % |
| engine.wallHeat+boost.model+voices.model / v8 / pull | shift 1-2 | excess 3.39 of 3.50 | 0.72 | - (0) | 2.53 (5) | - |
| valve.model+boost.model+exhaust.model / turbo-six-mild / tour | cut | excess 3.09 of 2.94 | 0.76 | - (0) | 2.22 (5) | - |
| boost.model+exhaust.model+fuel.model / large-diesel / pull | shift 2-3 | excess 2.32 of 2.69 | 0.65 | 1.64 (5) | 1.76 (5) | +8 % |
| boost.model+exhaust.model+fuel.model / turbo-six-mild / pull | shift 2-3 | excess 3.35 of 3.00 | 0.82 | 2.33 (40) | 2.47 (40) | +6 % |
| engine.custom+fuel.model+ecu.model / v8 / tour | cut | excess 4.83 of 3.22 | 0.71 | 2.59 (5) | 2.29 (5) | -11 % |
| fuel.model+sound.model+voices.model / small-four / tour | the rest | excess 2.58 of 2.77 | 0.69 | - (0) | 1.91 (5) | - |
| engine.wallHeat+boost.model+exhaust.model / v8 / pull | shift 1-2 | excess 3.38 of 3.50 | 0.72 | - (0) | 2.50 (5) | - |
| boost.model+exhaust.model+ecu.model / turbo-six-mild / tour | cut | excess 3.23 of 3.00 | 0.79 | - (0) | 2.38 (15) | - |
| engine.wallHeat+car.model+sound.model / large-diesel / pull | ? | excess 2.62 of 2.80 | - | - (0) | - (0) | - |
| intake.model+boost.model+voices.model / turbo-six / pull | shift 2-3 | excess 2.49 of 2.52 | 0.90 | 1.89 (5) | 2.27 (15) | +20 % |
| boost.model+ecu.model+voices.model / turbo-six-mild / tour | cut | excess 3.22 of 3.00 | 0.82 | - (0) | 2.46 (15) | - |
| intake.model+boost.model+exhaust.model / turbo-six / pull | shift 2-3 | excess 2.48 of 2.52 | 0.88 | 1.89 (5) | 2.23 (15) | +18 % |
| engine.wallHeat+fuel.model+ecu.model / small-four / tour | cut | excess 2.71 of 2.93 | 0.83 | - (0) | 2.42 (5) | - |
| engine.wallHeat+exhaust.model+car.model / large-diesel / pull | ? | excess 2.71 of 2.80 | - | - (0) | - (0) | - |
| fuel.model+ecu.model+voices.model / small-four / tour | cut | excess 2.70 of 2.93 | 0.82 | - (0) | 2.41 (5) | - |
| engine.custom+engine.wallHeat+boost.model / large-diesel / pull | ? | excess 2.69 of 2.57 | - | - (0) | - (0) | - |
| valve.model+fuel.model+ecu.model / small-four / pull | shift 3-2 | excess 3.57 of 2.50 | 0.89 | 2.02 (5) | 2.23 (40) | +10 % |
| engine.wallHeat+fuel.model+sound.model / small-four / tour | the rest | excess 2.56 of 2.77 | 0.70 | - (0) | 1.93 (5) | - |
| intake.model+fuel.model+ecu.model / small-four / pull | shift 3-2 | excess 2.84 of 2.50 / NEAR | 0.94 | - (0) | 2.34 (40) | - |
| intake.model+fuel.model+ecu.model / turbo-six / pull | cut | excess 2.45 of 2.59 / NEAR | 0.98 | 2.23 (5) | 2.54 (40) | +14 % |
| intake.model+fuel.model+ecu.model / turbo-v8-dual / pull | cut | excess 3.65 of 3.46 | 0.78 | 2.83 (5) | 2.71 (5) | -4 % |
| engine.wallHeat+car.model+voices.model / turbo-v8-dual / tour | the rest | excess 3.25 of 2.80 | 0.63 | - (0) | 1.77 (5) | - |
| fuel.model+car.model+sound.model / large-diesel / pull | lift | excess 2.12 of 2.41 | 0.60 | - (0) | 1.45 (5) | - |
| engine.custom+intake.model+boost.model / turbo-six / pull | shift 2-3 | excess 2.71 of 2.52 | 0.82 | 1.56 (5) | 2.08 (40) | +33 % |
| boost.model+fuel.model+sound.model / turbo-six-mild / pull | lift | excess 3.06 of 2.47 | 0.77 | 1.92 (40) | 1.91 (40) | -1 % |
| engine.wallHeat+fuel.model+car.model / turbo-six-mild / pull | the rest | excess 2.82 of 2.98 | 0.54 | - (0) | 1.62 (5) | - |
| intake.model+boost.model / turbo-six / pull | shift 2-3 | excess 2.48 of 2.52 | 0.88 | 1.89 (5) | 2.23 (15) | +18 % |

ROWS WHOSE MEDIAN GREW BY MORE THAN A THIRD (old and window both with copies): 0


Written by X; times are `date -u` reads. The lead's questions of 05:50 and 05:54. The tables' window's long run (run
52887013483 on 1d41b0ad) reds 52 combo rows by event and one by dc, under the tree's own five-copy judge. That judge's
code is the same to the byte as at 2ad8e81, whose long run was green (K's page, `k-soak-1d41b0ad.md`).

- **(1) My v4 night was NOT on the window's simulator.** It ran on b8aa4a4 + C's three + v4: `sim` 45adf5c7, `content`
  b257829f (2ad8e81's). 1d41b0ad is `sim` 4426ef63, `content` d18d2a50.
  - So 141 of 141 is v4 on the OLD simulator.
  - v4 on the window is built: 1d41b0ad + C's three + v4 = b4e2f4f6 (`sim` 4426ef63).
- **(2) The excess, old against new, for K's rows.** Played on both simulators: each row's copy 0, which is exactly the
  old judge's nominal run (no seed, 293.15 K). The excess is a row's own figure; the bound is apart.
  - The 50 rows of K's table that are a mask or an as-built build on the tour or the pull. The two flips and the
    targets row are left for their whole entries.
  - Probe 06:06:50; prediction written first.
  - **On every one of the 49 rows with the event on both simulators, the excess GREW on the window**: least +0.1 %,
    quartiles +15.5 / +40.9 / +67.6 %, most +134.7 %.
  - Predicted: grown on at least 35 of 50 (held); a median of 5 to 15 % (**missed**: +40.9 %).
  - The dc row: 0.0048 before, 0.0052 on the window (predicted so).
  - Also seen: on the window the large diesel's pulls have a "cut" event that they do not have on the old simulator.
  - **The lead's correction (06:23), which I should have made myself:** the 49 are the rows RED on the window, chosen
  for a high played draw there. Laid against their draw on the old simulator, nearly all must read lower, so the
  table overstates growth. VER-S's 40 draws a row: the flat-plane as built at its 2-3 GREW (median 1.39 to 2.26);
  valve+fuel+ecu / small four / pull and custom+fuel+ecu / V8 / tour did not.

| Row | Event | Excess before the window | Excess on the window | Change | K's bound on the window |
|---|---|---:|---:|---:|---:|
| valve.model+intake.model+boost.model / turbo-six / pull | shift 2-3 | 1.837 | 2.642 | +43.8 % | 2.26 |
| valve.model+intake.model+boost.model / turbo-six-mild / pull | shift 2-3 | 2.778 | 2.861 | +3.0 % | 2.63 |
| engine.custom+valve.model+car.model / turbo-v8-dual / tour | dc | 0.0048 | 0.0052 | +8.3 % | 0.005 |
| valve.model+fuel.model+car.model / turbo-v8-dual / pull | limiter | 3.228 | 3.367 | +4.3 % | 3.14 |
| engine.custom+engine.wallHeat+exhaust.model / turbo-v8-dual / pull | lift | 1.243 | 2.521 | +102.8 % | 2.42 |
| fuel.model+car.model+voices.model / turbo-six-mild / pull | the rest | 1.993 | 2.834 | +42.2 % | 2.65 |
| valve.model+exhaust.model+fuel.model / large-diesel / pull | shift 2-3 | 1.795 | 2.397 | +33.5 % | 2.31 |
| valve.model+boost.model+car.model / turbo-six-mild / pull | shift 2-3 | 1.958 | 2.758 | +40.9 % | 2.63 |
| valve.model+boost.model+voices.model / turbo-six-mild / tour | cut | 1.735 | 3.094 | +78.3 % | 3.05 |
| engine.wallHeat+boost.model+fuel.model / large-diesel / pull | shift 2-3 | 2.178 | 2.321 | +6.6 % | 2.31 |
| engine.wallHeat+boost.model+fuel.model / turbo-six-mild / pull | shift 2-3 | 2.330 | 3.345 | +43.6 % | 2.63 |
| engine.custom+intake.model+voices.model / turbo-six / tour | the rest | 1.518 | 2.916 | +92.1 % | 2.63 |
| boost.model+fuel.model+voices.model / large-diesel / pull | shift 2-3 | 2.369 | 2.405 | +1.5 % | 2.31 |
| boost.model+fuel.model+voices.model / turbo-six-mild / pull | shift 2-3 | 2.294 | 3.340 | +45.6 % | 2.63 |
| engine.wallHeat+intake.model+car.model / small-four / tour | the rest | 2.035 | 2.386 | +17.2 % | 2.29 |
| exhaust.model+fuel.model+car.model / turbo-v8-dual / pull | limiter | 3.006 | 3.213 | +6.9 % | 3.14 |
| valve.model+boost.model+sound.model / turbo-six-mild / tour | cut | 1.770 | 3.403 | +92.3 % | 3.05 |
| exhaust.model+fuel.model+voices.model / v8 / pull | shift 1-2 | 2.722 | 3.066 | +12.6 % | 3.01 |
| engine.custom+intake.model+exhaust.model / turbo-v8-dual / pull | lift | 1.953 | 2.804 | +43.6 % | 2.42 |
| engine.custom+boost.model+car.model / turbo-six-mild / tour | lift | 2.599 | 3.690 | +42.0 % | 2.86 |
| engine.wallHeat+exhaust.model+fuel.model / v8 / pull | shift 1-2 | 2.738 | 3.069 | +12.1 % | 3.01 |
| valve.model+ecu.model+car.model / turbo-v8-dual / pull | limiter | 3.152 | 3.173 | +0.7 % | 3.14 |
| engine.wallHeat+boost.model+voices.model / v8 / pull | shift 1-2 | 2.546 | 3.393 | +33.3 % | 3.01 |
| valve.model+boost.model+exhaust.model / turbo-six-mild / tour | cut | 1.735 | 3.088 | +78.0 % | 3.05 |
| boost.model+exhaust.model+fuel.model / large-diesel / pull | shift 2-3 | 2.178 | 2.321 | +6.6 % | 2.31 |
| boost.model+exhaust.model+fuel.model / turbo-six-mild / pull | shift 2-3 | 2.330 | 3.345 | +43.6 % | 2.63 |
| engine.custom+fuel.model+ecu.model / v8 / tour | cut | 2.833 | 4.830 | +70.5 % | 3.44 |
| fuel.model+sound.model+voices.model / small-four / tour | the rest | 1.881 | 2.576 | +36.9 % | 2.29 |
| engine.wallHeat+boost.model+exhaust.model / v8 / pull | shift 1-2 | 2.531 | 3.377 | +33.4 % | 3.01 |
| boost.model+exhaust.model+ecu.model / turbo-six-mild / tour | cut | 1.377 | 3.232 | +134.7 % | 3.05 |
| engine.wallHeat+car.model+sound.model / large-diesel / pull | shift 2-3 | 1.564 | 2.622 | +67.6 % | 2.31 |
| intake.model+boost.model+voices.model / turbo-six / pull | shift 2-3 | 2.155 | 2.492 | +15.6 % | 2.26 |
| boost.model+ecu.model+voices.model / turbo-six-mild / tour | cut | 1.577 | 3.217 | +104.0 % | 3.05 |
| intake.model+boost.model+exhaust.model / turbo-six / pull | shift 2-3 | 2.161 | 2.476 | +14.6 % | 2.26 |
| engine.wallHeat+fuel.model+ecu.model / small-four / tour | cut | 2.091 | 2.708 | +29.5 % | 2.61 |
| engine.wallHeat+exhaust.model+car.model / large-diesel / pull | shift 2-3 | 1.899 | 2.709 | +42.7 % | 2.31 |
| fuel.model+ecu.model+voices.model / small-four / tour | cut | 2.087 | 2.696 | +29.2 % | 2.61 |
| engine.custom+engine.wallHeat+boost.model / large-diesel / pull | shift 1-2 | 1.547 | 2.694 | +74.1 % | 2.41 |
| valve.model+fuel.model+ecu.model / small-four / pull | shift 3-2 | 1.825 | 3.573 | +95.8 % | 2.52 |
| engine.wallHeat+fuel.model+sound.model / small-four / tour | the rest | 1.888 | 2.559 | +35.5 % | 2.29 |
| intake.model+fuel.model+ecu.model / small-four / pull | shift 3-2 | 1.947 | 2.838 | +45.8 % | 2.52 |
| intake.model+fuel.model+ecu.model / turbo-six / pull | cut | 2.452 | 2.454 | +0.1 % | 2.44 |
| intake.model+fuel.model+ecu.model / turbo-v8-dual / pull | cut | 1.617 | 3.647 | +125.5 % | 2.77 |
| engine.wallHeat+car.model+voices.model / turbo-v8-dual / tour | the rest | 1.953 | 3.250 | +66.4 % | 2.72 |
| fuel.model+car.model+sound.model / large-diesel / pull | lift | 1.836 | 2.120 | +15.5 % | 2.06 |
| engine.custom+intake.model+boost.model / turbo-six / pull | shift 2-3 | 2.319 | 2.712 | +16.9 % | 2.26 |
| boost.model+fuel.model+sound.model / turbo-six-mild / pull | lift | 1.601 | 2.476 | +54.7 % | 2.47 |
| as built / flat-plane-v8-39-twin-turbo / pull | shift 2-3 | 1.488 | 3.165 | +112.7 % | 2.06 |
| engine.wallHeat+fuel.model+car.model / turbo-six-mild / pull | the rest | 2.007 | 2.823 | +40.7 % | 2.65 |
| intake.model+boost.model / turbo-six / pull | shift 2-3 | 2.161 | 2.476 | +14.6 % | 2.26 |


rows with the event on both: 49; the excess grew on 49; change: least +0.1 %, quartiles +15.5 / +40.9 / +67.6 %, most +134.7 %

## FILED v4, 31 Dec 05:0x: the night on it is in

Written by X after a `date -u` read of 05:06:01.

- **The file:** `docs/handoffs/patches/x-judge-copies.patch` is now v4: sha256
  35986ce11d2267ce4f515bd3617560649977acdd8f087ac01455161373524267, one signed commit 6c267956, author noreply.
  - Its base, by plain `git am`: b8aa4a4 + `c-economy-keys-classes-v2` + `c-prepare-lock-v2` + `c-after-first-v2`.
    `sim` 45adf5c7.
  - It replaces the v2 (7d9e7d36), which VER-S did not read as final.
- **Its tier: 1092 of 1092 green**, 01:58:01 to 02:16:12 at 4 lanes. Predicted: green, 20 to 35 min. It held.
- **Its night: 141 of 141 green** (the 139 entries and the two moved from the day), 02:16:13 to 05:05:47 at 4 lanes.
  Against the prediction of 01:57:54:
  - red unheld 0: held;
  - no row red by a copy's fault: held. No "[in copy" fault and no "not draws" anywhere in the night;
  - **no row clips:** held. No clip fault on any engine of the line;
  - the three held reds held: held.
    - engine.custom+exhaust.model+ecu.model / small-four / pull / shift 2-3: the lead's ruling of 23:15, median 1.15
      over 40, interval 1.06 to 1.18;
    - boost.model+fuel.model+sound.model / mild / pull: held by X-048;
    - engine.custom+fuel.model+ecu.model / small-four / pull: held by X-030;
  - NEAR 25 to 40: held, 32. Of them, 22 are the mild six with boost.model (N4's card) and 10 are others;
  - X-096 held: held, 10 of 15;
  - 3 to 4 h: **MISSED**, 2 h 49 min.
  - 164 rows read "known findings only", each held by its Known.h record.
- **HEAT's quick test** (HEAT, 05:39; measured, read after 05:40), `cyl[0]` and `cyl[1].bias` after the first block
  through SimHost:
  - with no build, plain, a seed at load and a seed after the first block all read -1.4079 / +2.2816 %. A seed at load
    is a moment there;
  - on all six combo builds: plain -2.2809 / +0.6698, at load -1.4043 / -2.1459, after the first block -2.2809 /
    +0.6698;
  - on all 31 archetype corpus builds, a seed at load changes the biases on every one.
  - **So none of the judge's copies run on a default-layout build.** The second line is other engines and the copies
    are moments, as labelled.
- **OWED, if HEAT's `heat-same-engine-v2` (4a961ed2) lands:** it makes a seed at load a moment, and two of my lent
  host/test lines then change (C's file):
  - a "line" push before noise.rs for `Scenario::seed`;
  - `// lint: moment` on the `seedAfterFirst` line (its lint rule 14).
  - Unchanged, the second line would silently become moments. It is never red, so no verdict would change, but its
    label would be false. The order is the lead's.
  - (My message to HEAT was stamped "06:0x" from a read taken after it: 06:02:09.)
- **C's word on late blocks** (the lead, 02:37; a card for after the round):
  - The host counts a block late (`HostStats::lateCallbacks`) when its processing took at least its own audio
    duration in wall time (SimHost.cpp, at "if (load >= 1.0)"). That counts in an offline Scenario run too, so it
    would say which rows cost more than real time.
  - **This night's machine is not quiet enough for that figure to mean anything.** Four lanes ran on four cores, each
    row's wall time is contended by the other three, and a late count there carries load the engine did not cause.
  - The card's figure wants a quiet run: one lane, nothing else on the machine.

## v4 IN PROOF, 31 Dec 01:57 (v3's run stopped by me at 01:47:15, before its night)

Written by X; times are `date -u` reads. The lead ruled two changes at 01:36, before a night was spent on v3.

- **The commit:** 6c267956 over the same base. Its file's sha256 is 35986ce11d2267ce4f515bd3617560649977acdd8f087ac01455161373524267
  (provisional). Its tier, then one night, run detached from 01:57:56.
- **(2) THE CLIP READ (a hole in the judge, the lead's ruling):**
  - The host's guard clamps a sample beyond full scale to 1.0, so the judge's "peak > 1.0" never fired through
    SimHost.
  - Now `judge()` keeps `HostStats::clippedBlocks` on the verdict, and `clipFault()` makes a "clip" fault with its
    count. `judgeCopies` applies it to copy 0 and to every copy as judged; `faultsInCopies` names it "[in copy i of
    n]". Off the line, a clip is a figure.
  - Cases:
    - "a clipped block is a fault on an engine of the line and a figure off it" (the function);
    - "the judge reads a clipped block in copy 0 and in copy 3" (through judgeCopies, by the hook). It is red with the
      read taken out of judgeCopies (MEASURED).
  - **Found while building it:** no archetype clips. Through the tour and the pull, at sound.level 0 and +12, each
    peaks at 0.85 to 0.90 of full scale (probe run after 01:47:15). The simulator limits its own output, so this read
    is a guard that should never fire.
- **(1) THE DAY's COST** (section 3: 30 s on the slowest runners, about 13 s here):
  - The day's through-judge cases are cut to a 4 s tour, 11 to 12 s each: copies all copy 0, the fault in copy 3, the
    clip.
  - The two long ones run in the night: the third stage reaching red (15 copies) and VER-S's trap (40). Their rule's
    day case is the function's: "the third stage's interval is read by the row's count of copies".
  - Every rule has one day case red when broken. The combo fast cases take 162 s (they were 262).
- **The prediction** (01:57:54):
  - the tier green, 20 to 35 min;
  - red unheld 0;
  - no row red by a copy's fault;
  - NONE of the rows clips;
  - the three held reds held;
  - NEAR 25 to 40;
  - X-096 held;
  - 3 to 4 h.
  - Its file says "the probe of 01:4x", a stamp I did not read; it is said here as "run after 01:47:15".

## v3 IN PROOF, 31 Dec 01:35 (not on the branch until its night is in)

Written by X; times are `date -u` reads. The lead ruled a v3 (00:54 and 01:01) from VER-S's read of the v2.

- **The commit:** 346fdd33 over the same base. Its file's sha256 is fc47e83d481560b43edf9159eee17c6fdbd5431d0b29d735bc1f59e32e2a8a24.
  It is provisional: the branch's `x-judge-copies.patch` stays the v2 until the night below is in.
- **The changes over v2:**
  - **The bimodal share** is a pure function, `bimodalShare` (the first 15 copies). Case: "a bimodal record's share is
    of the first 15 copies". It is red with the loop's bound of 15 taken out (MEASURED).
  - **The print's stale count:** a comment beside it says no verdict reads it. No case.
  - **A fault in an engine off the line:** not finite, the guard and telemetry not finite are red. A PEAK is that
    engine's loudness, a figure, never red (the lead's correction, 01:01). Held by the `faultsInCopies` case
    (`peaks` false).
  - **Cases THROUGH `judgeCopies`** (VER-S, 01:01: with the three rules taken out of the judge itself, every day case
    had stayed green). A test-only hook, `setCopyHook`, sets a copy's figures or puts a fault into one: no spec makes
    the simulator fault, because its fields are clamped (a level of 1000 dB plays 0.86 of full scale). Each case is
    red with its rule taken out of judgeCopies (MEASURED):
    - "the judge fails copies that are all copy 0": breaks if `copiesAreDraws` is not called;
    - "the judge names a fault in a copy but the first": breaks if `faultsInCopies` is not called;
    - "the judge takes an event over its bound through its third stage to red": breaks if the stage is not reached;
    - "the judge reads an event after the copies have grown by the count they have": VER-S's trap ("start" straddles
      1, so the row goes to 40; "the rest" has 12 copies at 0.8 and 28 at 1.1). It breaks with the old read at the
      4th and 12th.
  - **The cost:** the combo fast cases take 262 s now, against about 60, because these cases play real copies.
- **A FINDING, for the cards:** the host's guard clamps a sample beyond full scale to 1.0, and the judge's peak check is
  "> 1.0" without reading `HostStats::clippedBlocks`. So through SimHost a "peak" is never seen; only not finite,
  beyond 16 (the guard) or the engine's guard is.
- **VER-S's smaller points, not in v3 (a card):**
  - a copy that does not run, start or keep running ("run", "start", "stall") is unsaid, and its missing windows count
    as 0 of the bound;
  - `copiesAreDraws` would call a forced row with no period in any window "not draws".
- **The proof running** (detached, from 01:35): the default tier, then the night of every combo nightly entry. The
  prediction, 01:35:16:
  - the tier green, 20 to 35 min;
  - red unheld 0;
  - no row red by a copy's fault;
  - the three held reds still held;
  - NEAR 25 to 40;
  - X-096 held;
  - 3 to 4 h.

## REFILED (v2), 31 Dec 00:5x: VER-S's fault mended, and the two silences

Written by X after a `date -u` read of 00:52:44. VER-S's read of c7ffd203 (30 Dec 23:56) was NOT GO: the judge passed
rows that were over. The lead ruled one refile, over the same base.

- **The file:** `docs/handoffs/patches/x-judge-copies.patch`, now sha256
  7d9e7d360227a17082c1110d57645dc024133f8ef71da74ffdc49f6c37d1505f. One signed commit, 38ae5e52, author noreply.
  - Its base, by plain `git am`: b8aa4a4 + `c-economy-keys-classes-v2` + `c-prepare-lock-v2` + `c-after-first-v2`.
    `sim` 45adf5c7.
- **Its tier: 1092 of 1092 green**, 00:33:37 to 00:51:10 at 4 lanes. Predicted: green, 15 to 25 min. It held.
  - A first start at 00:22:24 was stopped at 46 of 1092, to fold in the blind band's comment.
- **The mends, each with a fast case red without it:**
  - **(1) The fault:** the third stage is read by the count of copies the row HAS (`copyInterval`, `stageOf`: the
    14th and 27th of 40, else the 4th and 12th of 15).
    - It had been read by the stage the event was in. When an earlier event had taken the row to 40 copies, the 4th
      and 12th of 40 (its 9 to 29 % quantiles) said "under" for rows over their bound.
    - The case: 12 low copies and 28 over (the 12th of 40 is 0.91, the 14th is 1.035) is red by count. The old read
      said under.
  - **(2)** A fault (not finite, a peak, the guard, telemetry not finite) in ANY copy fails the row, named "[in copy i
    of n]" (`faultsInCopies`). It was silent.
    - Also in an engine off the line: ruled yes by the lead at 00:53 (see (6)).
  - **(3)** A row whose copies all read as copy 0 to the bit fails: they are no draws (`copiesAreDraws`). It was
    silent.
  - **(4) A bimodal record's share is read on the first 15 copies.**
    - What was wrong: the share counted every copy the row had. When another event of the row had taken it to 40, a
      record's "4 or more of 15" was read on 40.
    - What holds it: **no fast case.** It is a change to the loop that counts (Combo.cpp, the bimodal block: now
      `i < 15`). VER-S's break, or a case on a pure function in a later file, is what would hold it.
  - **(5) A print's stale count.**
    - What was wrong: "over its bound in k of n copies" gave n as the 5 copies first played, while k counted every copy
      the row had ("6 of 5" on the mild six).
    - Now: n is the copies played.
    - What holds it: **no case.** It is a print only, and no verdict reads it.
  - **(6) A fault in an engine off the line is red** (the lead's ruling, 00:53: a NaN is never chance). Its figures
    stay never red. What holds it: the `faultsInCopies` case (from given figures), the same function applied to those
    engines.
  - Combo fast cases: 32, green.
- **The night (K, 19:18 to 22:17) read again by count** from its kept figures (453 events with 15 or more copies;
  no replay). Then the four row-events over 1.02 were played on the mended judge (00:08:25, prediction written first):
  - **red and held: 3.** Each is a finding about the application, held by its record:
    - boost.model+fuel.model+sound.model / mild / pull / shift 3-2: interval 1.035 to 1.171 (so its width is under
      0.035). Held by X-048.
    - engine.custom+exhaust.model+ecu.model / small-four / pull / shift 2-3: median 1.15, interval 1.06 to 1.18.
      Held by the lead's ruling of 23:15 (the upshift cut with ecu.model).
    - engine.custom+fuel.model+ecu.model / small-four / pull / shift 3-2: held by X-030.
    - The first two had been passed as "under" by the fault.
  - **red and unheld: 0.** So none touches a patch of the round.
  - **NEAR: 33** by count (the night printed 27). Among them is flip car.model / turbo-six / limiter (1.021 to 1.077,
    so its width is 0.021 or more).
  - Predicted (00:08:25): two red, one red or held, one NEAR. The red and NEAR held; I had not foreseen that all
    three reds would be held by records.
- **THE BLIND BAND (VER-S's measure; written beside `kMedianFactor`):**
  - On the v8's pull row with a 2 ms click planted in every copy (share of full scale): at idle it passes at 0.2 and
    is RED at 0.3; at full pedal it passes at 0.4 and is RED at 0.5 to 0.6.
  - VER-S's judgement, not listened: at full pedal a missed click lies 5 to 13 dB under the engine in every band; at
    idle one between 0.2 and 0.3 stands 1 to 5 dB over the engine at 500 to 2000 Hz and may be heard. One build, one
    row.
  - **Can idle's bound be drawn tighter without false reds? Not known, and I cannot say so from what is kept.** The
    night prints the copies only of rows that reached them, so the healthy rows' figures at idle are not on record. A
    tighter idle bound wants its false-red rate read on every row's own figure.
  - The card: one night printing every row's per-event nominal figure; then idle's factor set where the healthy rows'
    99.5th percentile sits, if that is under 1.76 x by enough to catch 0.2 of full scale.
- **The cards that follow** (the lead, 23:57):
  - the cold reference playing at +20 C while its rows play at -20 C (older than this patch). VER-S measured the v8's
    cold bound at 3.05 now and 2.70 with every copy at -20 C: 13 % tighter when mended;
  - a references folder that cannot be written waits for ever: a failure with a message instead.

## FILED, 30 Dec 22:5x: the nightly's judge over copies of the played engine

Written by X after a `date -u` read of 22:55:35, at the lead's ruling of 22:21: file when its tier is green, with the
misses named.

- **The file:** `docs/handoffs/patches/x-judge-copies.patch`, sha256
  c7ffd20303388b2c338b6035e9d7dab93a9c59bf7f80d323d14d16521df313a8. One signed commit, b00756d2, author noreply.
  - tests/sim/combo, content/scenarios/combo/warm.json and tools/tee-fuzz (mine);
  - the lent lines in host/test: the warm setter and its hold, the seed and its member, the seed after the first block
    and its member (C's yes to each).
- **Its base, by plain `git am`, in this order:** b8aa4a4 + `c-economy-keys-classes-v2` (37a1ee07) +
  `c-prepare-lock-v2` + `c-after-first-v2` (81c64539). The tree is `sim` 45adf5c7.
- **Its tier on that tree: 1092 of 1092 green**, 22:37:17 to 22:55:35 at 4 lanes, in a plain worktree. Predicted:
  green, 20 to 40 min with its first build. It held.
  - Beside it, as what was first built: c4103419 + judge-I (004b4012), 1053 of 1053, 24 Dec.
- **Its night** ran on K (b8aa4a4 + c-prepare-lock-v2 + c-after-first v1 + the judge, 296e3d28): 139 of 139 green,
  read below.
  - The filed tree differs from K by `c-economy-keys-classes-v2` (the lead's base; no file of the judge's),
    c-after-first's v2 (header words only, VER3 confirmed), and the redraw print and comment (no verdict changes).
- **The misses, named:**
  - the NEAR count (27 against "at most 15");
  - the hours (2 h 59 against 3 to 4);
  - (d), which predicted nothing.
- **The NEAR rows, said for what they are (the lead, 22:21):**
  - **19 of the 27 are the mild six (turbo-six-mild) with boost.model**: 17 on its pull (shift 3-2, the lift, shift
    1-2, shift 2-3) and 2 on its tour. That is a finding of the judge's, not a fault in it: **the mild six's wastegate
    hunts** (57 to 78 kPa at 2 Hz: N4's card, N4's page section 22). The judge hears it as intervals that straddle 1,
    and the lift is a coin on its moment (N4's test, above).
    - I first said "20 of the 27": that was not counted. Counted: 19.
  - **The other 8**, each with its interval:
    - as built / flat-plane-v8-39-twin-turbo / pull / shift 1-2: 1.012 (0.853 to 1.051). A boosted build.
    - engine.custom+boost.model+ecu.model / small-four / pull / shift 1-2: 0.958 (0.914 to 1.006). Boosted.
    - flip car.model / turbo-six / flip / limiter: 1.038 (1.021 to 1.077). A flip row, read across the redraw.
    - flip exhaust.model / turbo-six / flip / flip: 1.013 (0.950 to 1.053). A flip row, read across the redraw.
    - engine.wallHeat+fuel.model+ecu.model / small-four / pull / shift 3-2: 0.977 (0.890 to 1.037).
    - fuel.model+ecu.model+voices.model / small-four / pull / shift 3-2: 0.976 (0.895 to 1.036).
    - fuel.model+ecu.model+car.model / v8 / pull / shift 3-2: 0.970 (0.789 to 1.064).
    - intake.model+exhaust.model+car.model / turbo-six / tour / start: 0.997 (0.968 to 1.047).
  - **OPEN ITEMS of this page:**
    - fuel.model+ecu.model at the 3-2 downshift on the small four and the v8, three rows. It is possibly the ECU's
      shift cut (X-030's kind on the dual's pull), but no record holds these builds.
    - intake+exhaust+car / turbo-six / tour / start: no known cause.
- **OWED:**
  - (1) HEAT's form A (the biases a function of the build alone): the flip rows' copies become one engine again. Run
    the flip entries again, and look at their bounds.
  - (2) N2's twin-scroll series (the turbine's flow law on every turbo build): run the boosted rows again, and look at
    their bounds.
- **Its reader:** VER-S (the lead's word, 22:21). It lands as the round's 24th if VER-S's GO is in before the round is
  called, else first in the round after.
- The old files `x-judge-copies-NOT-FILED.patch` (the seeded form) and `x-judge-copy0-WIP-NOT-FILED.patch` are taken
  off the branch: neither is the form.

## KIND 2 BUILT, 30 Dec: copies of the played engine at other moments

Written by X; times are `date -u` reads.

- **The tree K:** b8aa4a4 + `c-prepare-lock-v2` + `c-after-first` (C's, filed 18:48; v2 at 19:05 changes the
  header's words only) + the judge, 296e3d28, `sim` 45adf5c7.
- **The copies:** every copy, row and reference alike, is the played engine at another moment.
  - The seed is written after the first block, through `Scenario::seedAfterFirst(n)`: three lines over C's
    `LoadOptions::afterFirst`, which C lent ahead.
  - The verdict is read on those copies, by the interval rule and the bound as before.
  - `kCopyKind` (2) is the constant.
- **The second line:** for each event that reaches the third stage, five engines off the line (seeded at load), printed
  "second line", never red.
- **A fast case:** copy 0 played twice is equal to the sample; a moment copy is not; an engine off the line is not.
  The combo fast cases: 30, green. Lint clean.
- **The default tier on K: 1091 of 1091 green**, 18:59:38 to 19:18:10 at 4 lanes. Predicted (18:54:46): green, 15 to
  30 min. It held.
- **The night on K began 19:18:10** (139 entries, 4 lanes, detached). The prediction, written 18:54:46:
  - (a) none red;
  - (b) X-096 held;
  - (c) at most 15 NEAR rows (the kind-3 night had 31);
  - (d) the mild six's lift rows "not bimodal, or bimodal across moments". **That predicts nothing, and is written
    so.**
  - (e) the dual's tour dc row passes;
  - (f) the warm idle green;
  - (g) 3 to 4 h.
- **C's two rules (v2), checked against the code (the lead agreed at 19:06):**
  - (1) the build before the first process(): met. Scenario attaches the build before `runTimeline`, which applies
    the t = 0 specs before block 0.
  - (2) a quality change or swap mid-run drops the seed: no combo scenario calls `setQuality` or `reload`. No restart.
- **A spec changed while running** (a flip, a stepped choice, a cut's rebuild, a ramp) makes the engine configure()
  again, which redraws the cylinders' biases from wherever the stream stands. So after the change each kind-2 copy is
  another engine.
  - **Ruled (the lead, 19:06): no code change and no restart.** It is what the application does today: a person who
    flips at another moment gets, by the same redraw, another engine after it. So the copies are faithful to `main`
    on both sides of the change.
  - To come, before the filing (a print and a comment; no verdict changes): each flip row's line prints that its
    windows after the change are read across the redraw, so a NEAR there is read as engine to engine. This and its
    tier come after the night.
- **The night on K ended 22:17:15: 139 of 139 green** (2 h 59 min at 4 lanes). Against the prediction of 18:54:46:
  - (a) none red: held.
  - (b) X-096 held: held, 10 of 15.
  - (c) at most 15 NEAR: **MISSED, 27.**
    - 20 of them are turbo-six-mild's pull with boost.model, at shift 3-2 and the lift. No interval clears 1 + width.
    - The highest is engine.wallHeat+boost.model+sound.model / mild / shift 3-2: median 1.128, interval 1.015 to
      1.224.
  - (d) predicted nothing (said). On kind 2 no lift row is bimodal; two bimodal warnings are on intake+boost / mild /
    the rest.
  - (e) the dual's tour dc passes: held, 0.0048.
  - (f) the warm idle green: held.
  - (g) 3 to 4 h: **missed by a minute.**
  - The second line printed 92 lines.
- **The redraw print and comment folded in:** e761066d over K's base. Combo fast cases 30, green; lint clean. It is a
  print only, so the night's verdicts stand for it. Its tier began 22:20:58.
- **Filing waits** on the lead's word, given the misses on (c) and (g).
- **OWED (the lead, 19:06):** when HEAT's form A lands (the biases a function of the build alone, after the tables'
  window), the flip rows' copies become the same engine again by themselves. Their intervals narrow, and a row green by
  a wide interval may turn. The flip entries must be run again then, and their bounds looked at.
- **Corrections of stamps:**
  - My message to the lead marked "19:1x" was sent before my read of 19:06:21: the stamp was wrong as well as unread.
  - My earlier "18:1x" messages (N4's test) are corrected above. From here, every time in a message is a `date -u`
    read.

## HELD, 30 Dec 17:24: the filing waits for copies of the same engine at other moments

Written by X at 17:3x UTC (`date -u`). **The lead's choice of 17:24 is (c): hold the filing for (ii).** The judge
on `main` today (the nudged copies) passed the round's long run, so nothing waits for this patch.

**The lead's reading:** the nudged copies WERE the played engine (one engine, its start nudged), but they shared one
stream. The seeds made the copies independent, but they changed the engine. Copies of the second kind (a seed
written after the first block) are both independent and the same engine.

**The form to file:**
- copy 0 is the application's fresh-open engine;
- copies 1 to N are that engine at other moments (kind 2), and the verdict is their median, with the interval rule and
  the bound as they were;
- the engines off the line (kind 3, as built tonight) are a SECOND LINE, printed and never red;
- the kind is a constant in the code.

**What it needs:** C's `LoadOptions::afterFirst`. C will make it itself rather than lend it, because it is written on
the audio thread: handles resolved in makeLive, written after the instance's first block. Then my three lines over
it (`Scenario::seedAfterFirst(n)`), lent as before. C takes it as a card after the idle gate's fourth form and the
reloadWith race. Then a night on that form, its prediction written first, both lines read.

**The patch files on the branch, both NOT FILED:**
- `x-judge-copies-NOT-FILED.patch`, now d8065a4f (sha256 bab0d77e): the seeded judge (kind 3) over b8aa4a4, the warm
  seam and the seed line in. Its tier is 1089 of 1089, and its night is read below.
- `x-judge-copy0-WIP-NOT-FILED.patch` (a0266620 over it, sha256 d2fa9500): rule (i), the verdict on copy 0 first.
  Kept as a reference, not as the form.

**N4's test of the mild six's lift rows** (N4, 17:46: "one engine, and its wastegate hunts").
- Setup: turbo-six-mild / pull / boost.model+ecu.model+sound.model, one engine at a time, the lift moved by 0.03 s.
  Each lift time had its own all-off reference with its lift moved the same way (20 engines, not the night's 80).
- The prediction (17:47:56): the figure crosses from under 0.80 to over 1.0 and back within half a second, and goes
  against the boost before the lift.

| Lift at (s) | 10.50 | 10.53 | 10.56 | 10.59 | 10.62 | 10.65 | 10.68 |
|---|---|---|---|---|---|---|---|
| default engine (k 0): figure of its bound | 1.22 | 0.90 | 1.27 | 0.83 | 0.78 | 0.77 | 0.65 |
| its boost before the lift, kPa | 65.3 | 65.6 | 66.1 | 66.6 | 67.0 | 67.5 | 67.7 |
| k 5: figure of its bound | 0.55 | 0.49 | 0.56 | 0.54 | 0.44 | 1.02 | 0.46 |

- **The row is a coin on the lift's moment:** the default engine crosses its bound and back twice within 0.09 s. The
  crossing held.
- **It does not follow the boost:** the boost moves smoothly while the figure flips on a 30 ms scale, finer than the
  gate's half-second swing. That half of the prediction missed. The 37-of-40 split by boost across engines stands as a
  correlation, not the cause. The cause, untested: the firing or a shift-cut phase at the lift.
- From 10.71 s no lift window is judged, likely because the window reaches the 11.0 s downshift.
- **My first two runs of this test were invalid:**
  - the first: an override at 10.5001 did not undo the 10.5 lift;
  - the second: the moved lift was judged against a reference that lifted at 10.5.
  The lift is now moved in the pull's own steps, in the probe tree only.
- **For the judge's form:** copies at other moments (kind 2) will take this coin in, and the lift row's median over
  them is the honest figure; copy 0 alone at a fixed 10.5 s is not.
- **A correction of stamps:** my messages of this test to N4 and the lead said "18:1x" without a `date -u` read. This
  section is written after a read of 18:16:08.

**Next, in this order:**
1. When C's afterFirst lands: the kind-2 copies, the second line, a tier.
2. The night on that form, its prediction written first, both lines read.
3. File.
4. Then VER-G and VER-F as before.

## RESUMED, 30 Dec (the lead's word of 09:29)

Written by X; each time is from `date -u`. Each prediction was written before its run (the files and times are in the
scratchpad). The section below this one is kept as written in the pause.

**(1) The nights:**
- **Proof (iii) is complete and green.** On W (tree 7046b36c, `sim` 9f3b4980), the one entry left was run again alone
  at 09:33 and passed.
  - In all: 124 passed and 14 skipped, 0 red.
  - The 14 are the switch entries for switches 11 to 14. They skip by design ("the program has N switches").
  - What can't be recovered: the warnings and NEAR rows of the 123 entries that ended on the 24th. ctest's full log
    was lost with the cut.
- **The tip's night on c4103419 (P) is NOT finished, on purpose.** What ended stands: 70 of 138, its 2 reds only the
  guard (S1's).
  - Its tree is not the one the patch lands on.
  - The night owed for filing is a whole one, on the filing tree, with the warm seam in.

**(2) The six cold renders on N1's final trees: no click on any of the six.** The prediction (24 Dec 20:45:27) held.
- I built the trees from the files: d3b9745 + the thirteen + g-solve-open-older-held-v2 gives e7917a3, `sim`
  a892f255; + n1-pipes-ramp-law.patch (19da62b5) gives 71ee79e, `sim` f3a509ba. Both hash as N1 gave them.
- The 0.30 twin is 0a9bdabb.
- The binary is 71ee79e + judge-I + the `[.xramp]` probes. Run 09:38 to 09:41.
- Medians over 5 copies, as a share of the bound:

| Tree | drag (94 writes, one a block) | wheel (8 notches) |
|---|---|---|
| the window tip, a892f255 | 0.56 | 0.58 |
| the law at 0.43, f3a509ba | 0.58 | 0.58 |
| the law at 0.30, 0a9bdabb | 0.58 | 0.58 |

**(3) The warm seam, written (not filed):**
- **The two lines lent in host/test:**
  - `Scenario& warm(bool on = true)`, which sets Timeline::warm;
  - in run(), `if (timeline_.warm) load.hold = warmEngine();`.
  - The hunk went to C for its word at 09:43. **C said YES to both lines as written** (09:5x): run() sets nothing else
    on `load.hold`, so this is its only writer, and it is set before attach.
  - **C's correction:** my reason "a scenario file with `"warm": true` is now held warm under Scenario too" was
    WRONG. Scenario never reads a file; its timeline is built by calls. No existing case and none of the ten
    `"warm": true` files under content/ change. The only way in is `warm()`.
- **On my side:**
  - `Kind::Warm`: held warm from the first block, a start, a warm idle from 3 to 8 s, the key off at 9 s. Its row and
    its reference both go through `scenarioOn`, which calls `.warm()` on each.
  - It is NOT in `allKinds()`; `savedKinds()` adds it for the scenario files and tee-fuzz.
  - `content/scenarios/combo/warm.json` is written by `tee-fuzz --write-scenarios`. The other four files come out
    unchanged.
  - A fast case: the warm idle's row and reference hold the coolant over 367 K, and the tour, from 20 C, stays under
    320 K. It passes.
  - A nightly entry: the warm idle on every archetype, with nothing on and with each switch alone.
    - **The first run was a miss of mine, and red:** 72 of 73 checks failed (09:47 to 09:54). The label `warm` was
      missing from `scenarioScript`'s table, so every row was refused before it was judged. Nothing was judged in
      that run.
    - Mended: `{"warm", "warm"}` is in the table, and in BoundRulesTest's list of labels.
    - Run again, 09:55:41 to 10:02:49 at one lane (on the branch's tip, `sim` 108c8099): **green**. 72 rows, the
      highest 0.73 of its bound, no warnings and no NEAR row. Predicted: green, 5 to 15 min. It held.
  - The combo suite's fast cases on the filing tree: 28 cases, all green.
- **Folded in:** the warm seam is now part of the judge's commit, which is still one signed commit: 989e0cff, over
  the branch's tip d209c857.
  - **Its default tier on that tree is green:** 1053 of 1053, 10:04:02 to 10:20:14 at 4 lanes (a plain worktree,
    `sim` 108c8099). Predicted: green, 25 to 45 min. Green held; the time missed (16 min).
  - The tier of c4103419 + judge-I (004b4012), 1053 of 1053 on the 24th, is kept beside it as the one first built
    (the lead's (b)).
  - **The patch file is replaced:** `x-judge-copies-NOT-FILED.patch` is now 989e0cff, sha256 5f4ee8fd, one signed
    commit over d209c857, with the author noreply.
  - **Still NOT FILED:** the whole night on this tree (the combo entries, 4 lanes) began at 10:24. Predicted: only the
    guard's two seed fuzz entries red (S1's), nothing of the judge's, X-096 held, the warm idle green, 3 to 4 h. I
    file when it ends as predicted.
  - **The night has ended: 137 of 139 green, 2 red.** The 2 reds are the guard's two seed fuzz entries, every failing
    check in them the guard (the same six rows as on the 24th). The guard's mend, f1e0b62 and 3f827d9, came onto the
    branch after d209c857 and is not in this tree.
    - Nothing red is the judge's. X-096 is held (9 of 15 copies over its bound), and the warm idle is green.
    - **Six NEAR rows, warnings with no record, none red.** I did not predict them:
      - as built / flat-plane-v8-39-twin-turbo / pull / shift 1-2: 1.021 (interval 0.959 to 1.151);
      - boost.model+exhaust.model+voices.model / turbo-six-mild / pull / shift 2-3: 0.870 (0.730 to 1.001);
      - boost.model+fuel.model+ecu.model / turbo-six-mild / pull / lift: 0.969 (0.819 to 1.124);
      - boost.model+fuel.model+sound.model / turbo-six-mild / pull / shift 2-3: 0.881 (0.803 to 1.009);
      - engine.wallHeat+valve.model+boost.model / turbo-six-mild / pull / shift 3-2: 1.024 (0.976 to 1.072);
      - flip car.model / turbo-six / flip: 0.932 (0.895 to 1.007).
      These are from the night's second part only. The first part's warnings were lost: my runner hit its own 2-hour
      job limit at 12:24, before ctest's log was copied.
    - The hours: 10:24:51 to 12:24 (58 entries), then 12:25:57 to 13:26:26 (81 entries), at 4 lanes. The four triple
      shards in flight at the kill were run again. Predicted 3 to 4 h; it took 3 h 0 min of running.
  - **Not filed yet**, for one reason: HEAT's finding of today (13:09, the lead's relay) is that runs nudged by
    temperature share one random stream. This judge's copies are nudges, so its bound and its copy intervals may rest
    on one draw. The six NEAR rows above are exactly where that matters. Seeded references beside the nudged ones are
    running (13:3x), and I file only after their result is on this page.

**HEAT's question (the lead, 13:09): nudged copies against seeded ones.** Measured 13:29 to 13:31 on N (sim f3a509ba),
the tour's all-off reference, 20 copies each:
- nudged: ±0.05 K by 0.005, as the judge has them;
- seeded: `noise.rs` = 1 + 1000003 k, written before the first block (HEAT's recipe), the temperature not nudged.
  This was done through a local, never-pushed `Scenario::initialValue`.

| Reference | Median, nudged | Median, seeded | 1.76 × median moves | (highest − lowest) / median, nudged → seeded |
|---|---|---|---|---|
| combo's v8, cold | 2.46 | 2.42 | −1.6 % | 0.38 → 0.45 |
| combo's v8, warm | 2.07 | 2.13 | +2.9 % | 0.46 → 0.49 |
| first.json, cold | 1.39 | 1.43 | +2.9 % | 0.51 → 0.42 |
| first.json, warm | 1.41 | 1.49 | +5.7 % | 0.41 → 0.67 |

- **(1) The quick test, by the code and by the measure.** Every copy starts at `noise.rs` 123456789 (engine.fm's
  init), and the nudged copies differ only by `env.temperature`, so they start on one stream. But by this judge's
  measure, the whole-run excess over the neighbouring firing periods, they do NOT read as one draw:
  - the nudged spread is as wide as the seeded one on 3 of the 4 references;
  - the seeded copies vary, so the seed does take.
  - I did NOT measure HEAT's correlation (its point 4), so I cannot give how many independent draws the 20 nudges are
    worth.
- **(2) The bound moves by −1.6 % to +5.7 %** between the two.
  - My prediction: under 5 % (missed on first.json warm), and a seeded spread at least 1.5 × the nudged one
    (**wrong** on 3 of 4).
  - On this measure, HEAT's "too narrow" (its point 6) shows only on first.json warm, at 1.6 ×.
- **What sat near the bound this month:**
  - Not near, and unchanged by this: the six cold renders (0.56 to 0.58), rows 5 and 6 warm (0.55), the warm idle's
    nightly (highest 0.73), the engine bay's corner (0.57 and 0.58).
  - Unchanged as red: the tailpipe's corner (4.40 × and 5.14 ×).
  - **Near, and can turn on the draw:** the six NEAR rows of the night on 989e0cff (0.87 to 1.02 of their bounds).
    A move of 6 % in their references' bound could take the shift 3-2 row (interval 0.976 to 1.072) over the line to
    red. They are warnings today, held by no record.
- **(3) What it means for the patch, as I read it (the lead decides):**
  - The judge's copies vary in two ways at once: the copy (a nudge) and the draw.
  - A row's copy k and its reference's copy k should share a seed (HEAT's point 3), and the copies should differ by
    seed, not by nudge (its point 7: a bound is a question of chance).
  - That needs one more line in host/test, the probe's `initialValue` (`load.initial`) or a `seed(n)`, beside the two
    lent ones, and the judge's copies changed from dT to seed. It changes every bound by up to the 6 % above.
  - Until that is ruled, the patch stays NOT FILED. It needs about an hour of my time and a night to re-prove.

**The seeded judge (the lead's ruling, 13:32: YES, the copies go from nudges to seeds).**
- **The base** is the code's head after the application's round, b8aa4a4.
  - Of the round's 212 commits (232 files), one touches files of this patch: K's `k-fuzz-cost-bound` (f796d0da),
    in `Combo.cpp`, `Combo.h` and `Report.cpp`, 38 lines.
  - The patch applied over it by `git am -3` with no conflict.
  - The guard's mend (f1e0b62, 3f827d9) is in this base.
- **The change:**
  - A copy is still named by its dT, but it plays at the scenario's own temperature.
  - `copySeed(dT)` writes `noise.rs` = 1 + 1000003 (k + 1000), k = dT / 0.005, before the first block. Copy 0 (the
    default tier's single draw) is the program's own stream.
  - So a row's copy k and its reference's copy k share one draw.
  - The 19 nudge sites (Combo.cpp, ComboTest.cpp, SwitchTest.cpp, TargetsTest.cpp) now call
    `.seed(copySeed(dT))`.
  - BoundRulesTest checks the seeds (distinct, copy 0 none, a row's k = its reference's k).
  - The reference's line now reads "(seeds k = -m to m)".
  - The kept references key on the executable's own hash, so no nudged set is read again.
- **The third lent line (C's yes, 14:14):**
  - `Scenario::seed(unsigned)` and its member, in Scenario.h;
  - in run(), `if (seed_ != 0) load.initial.push_back({"noise.rs", ...});`.
  - C checked: initial is written once after each init, prepare and restart; 0 is "the program's own"; it sits over
    the warm lines and is filed with them, in that order.
- **The commit:** d8065a4f, one signed commit over b8aa4a4, `sim` 45adf5c7.
  - The combo fast cases: 29, green.
  - **The default tier: 1089 of 1089 green**, 13:50:35 to 14:11:56 at 4 lanes. Predicted: green, 15 to 25 min. It
    held.
- **Its night began 14:14:27** (139 entries, 4 lanes, detached so no job limit can stop it). The prediction, written
  13:39:36 before it:
  - (a) none red of the judge's, and the guard's two fuzz entries green now;
  - (b) X-096 held;
  - (c) of the six NEAR rows, at most two NEAR again and none red; the turbo-six-mild rows, if near again, near on
    more than one seed (a state, N4's surge) rather than one copy;
  - (d) the warm idle green;
  - (e) 3 to 4 h.
- 5f4ee8fd stays NOT FILED until it ends.

**The seeded night ended 17:21:04: 138 of 139 green, 1 red** (3 h 07 min at 4 lanes).
- **What the seeds are (HEAT, the lead, 16:22 to 16:31; my reading of the sim):** every seeded copy is ANOTHER
  ENGINE OFF THE LINE (kind 3).
  - For any build whose dials differ from the defaults, the first block's process() calls configure()
    (engine.fm:2910), and configure() draws each cylinder's bias from `noise` (engine.fm:684). That happens after
    `LoadOptions::initial` wrote the seed.
  - Copy 0 (no seed) is the default engine, the one a person plays.
  - Each row is a new `Scenario::run`, with its own SimHost and instance: every build is opened fresh.
- **Against the prediction (13:39:36):**
  - (a) none red of the judge's: **MISSED.** One red, the dual's dc (below). The guard's two fuzz entries are green
    on this base, as predicted.
  - (b) X-096 held: held, 12 of 15.
  - (c) of the six NEAR rows, at most two again and none red: held. Two are NEAR again (wallHeat+valve+boost / mild /
    shift 3-2, 0.927; flip car.model / turbo-six, 0.918), and none red.
    - **NOT predicted: 31 NEAR rows in all.** The nudged night's 6 came from its second part only, so the two counts
      do not compare.
    - 21 of the 31 are on turbo-six-mild, nearly all with boost.model: its pull's shift 3-2 and its lift.
  - (d) the warm idle green: held.
  - (e) 3 to 4 h: held.
- **The red:** engine.custom+valve.model+car.model / turbo-v8-dual / tour / dc. **The played engine is under: 0.0048
  (copy 0); three of five engines off the line are over** (median 0.0050). By the lead's rule of 16:31 (the verdict
  read on copy 0 first), it is NOT red but a second-line note, and X-036 need not grow for it.
- **Condition (a), the same cause, shown** (probe at 17:00, 13 copies each: the default engine and 12 engines off the
  line; |running mean|):

| Mask on turbo-v8-dual | Drive | Default engine | 12 engines off the line: mean ± sd (min to max) | Over 0.005 |
|---|---|---|---|---|
| engine.custom+car.model (X-036's pair) | tour | 0.00463 | 0.00457 ± 0.00007 (0.00444 to 0.00471) | 0 of 12 |
| engine.custom+car.model | pull | 0.00587 | 0.00602 ± 0.00016 (0.00584 to 0.00639) | 12 of 12 |
| engine.custom+valve.model+car.model (the row) | tour | 0.00485 | 0.00496 ± 0.00015 (0.00462 to 0.00518) | 6 of 12 |
| engine.custom+valve.model+car.model | pull | 0.00625 | 0.00665 ± 0.00034 (0.00613 to 0.00735) | 12 of 12 |
| engine.custom+valve.model (no car) | tour | 0.00230 | 0.00245 ± 0.00011 | 0 |
| engine.custom+valve.model | pull | 0.00057 | 0.00063 ± 0.00013 | 0 |
| valve.model+car.model (no custom) | tour | 0.00234 | 0.00232 ± 0.00016 | 0 |
| valve.model+car.model | pull | 0.00353 | 0.00364 ± 0.00014 | 0 |

  - The dc goes with the pair, as X-036 says: without either half it halves or less. valve.model adds about 0.0003
    on the tour. So it is one cause, X-036's, on the dual's tour as well as its pull.
  - Predicted: the pair 0.0045 to 0.0070 on both drives, the pull higher (held); without either under 0.003
    (**missed**: valve+car's pull reads 0.0036); the sd under 0.0003 (**missed** once: the row's pull, 0.00034).
- **Condition (d), the line itself:** of 2818 rows' dc figures (copy 0), 14 read 0.0045 or more, within a tenth of
  the line.
  - 13 are the dual with engine.custom+car.model (the pulls 0.0055 to 0.0069, held by X-036; the tours 0.0045 to
    0.0050).
  - One is valve.model+fuel.model+car.model / the dual / pull, 0.0046.
  - The other 2804 read under 0.0045. So the line is not the finding: the dual's custom+car is.
- **The verdicts both ways (the lead's question):** over the 2061 row-events that took copies, read on the figures
  already rendered:
  - over its bound on copy 0 (the played engine), **80**; on the median over engines off the line, **16**;
  - both, 13; **copy 0 only, 67**; median only, 3 (X-096's diesel cut, held; custom+valve+boost / mild / lift; valve
    +fuel+ecu / small-four / shift 3-2);
  - 46 of the 67 read 1.00 to 1.10 on copy 0, and 36 of the 67 are on the turbo six's or the mild six's pull.
    (**Corrected 17:2x:** the first push of this line said "41". I had not counted that figure; it is counted here.)
  - So yes: the as-built 1.76 × median can be read copy 0 first without another night. But read so, **67 more
    row-events are over, each on ONE draw of the played engine.** That is the one unlucky draw the copies were built
    to avoid, and nothing measures how much of it is chance until the kind (2) copies (the same engine at other
    moments) exist.
- **The near rows, said for what they are, as far as tonight shows:**
  - turbo-six-mild's pull lift rows with boost.model+ecu.model read in **two clusters across engines**: 0.51 to 0.68,
    and 1.02 to 1.60 (the bimodal warnings, four of five).
  - That is a state with two branches, not a draw, consistent with the surge and two branches N4 and VER-F found
    today on boosted builds at low speed and full pedal. Consistent with it, not shown to be it: N4
    (`session_01LFAGgP54mXF3QfFQFKQhdz`) is the one to say.
- **The patch:** d8065a4f, tier 1089 of 1089 on b8aa4a4. NOT FILED: the lead's copy-0-first rule is not yet in its
  code, and the 67 just above are its question.

**The rule as ruled (the lead, 17:22): (i) now, (ii) as a card.**
- **(i) is written** (not committed yet) as `kCopyZeroRed` in Combo.h, with the interim's words in its comment:
  - a row is red when copy 0 is over 1 + width of its bound;
  - NEAR between its bound and that, printed every night with copy 0, the median and the width;
  - copy 0 under with the engines off the line over is a "second line" print, not red;
  - dc likewise: the played engine over 0.005 is red, and the played engine under with the engines over is a second
    line.
  - The combo fast cases: 29, green. Lint clean.
- **What (i) does to tonight**, read on the rendered figures (the width per row is not printed, so these bracket it):
  - red at any width (copy 0 over 1.065): 45;
  - red or NEAR by the row's width (1.02 to 1.065): 21;
  - NEAR at any width (1.00 to 1.02): 14;
  - second line: 3.
  - So the nightly would be red on 45 to 66 row-events where it was red on 1, before any record. Sent to the lead
    (17:25) with three ways: (a) file red as ruled; (b) said NEAR with a warning until (ii); (c) hold for (ii). The
    choice is one constant.
- **(ii), the card:** asked of C at 17:27. SimHost has no public state write between blocks, so a seed after the first
  block wants a SimHost line (`LoadOptions::afterFirst`, written once after an instance's first block) as well as the
  Scenario setter. C's design and word are awaited.
- **The mild six's lift rows, for N4** (sent 17:3x):
  - On boost.model+ecu.model with sound, voices or exhaust, the SAME engines fall in the same cluster (0.45 to 0.80,
    and 0.82 to 1.73). With fuel.model the split differs.
  - Probed at the lift (10.3 to 10.5 s, 71 engines, k = −35 to 35): the speed is the same in both clusters (4268 ± 21
    against 4266 ± 28 rpm).
  - **The boost before the lift separates them: the loud engines at 55.0 to 59.5 kPa, the quiet ones at 59.8 to 70.0,
    on 37 of 40.** The exceptions are loud at 61.4, 68.9, and the default engine at 65.3.
  - Predicted (17:25:32): the loud cluster with MORE boost, by over 10 %: **wrong in direction** (about 10 % less).
    The speeds within 3 %: held.
- **The ramp's rows 5 and 6, judged warm:** no click on any of the four renders (the law f3a509ba and the window tip
  a892f255, drag and wheel), each at 0.55 of its bound, row and reference both held warm. Predicted: no click, 0.50 to
  0.80. It held.
  - N1's own measure reads the law over 1.5 times the tip on these two rows (1.67 and 1.82 against 1.04 and 1.03).
    This judge does not, cold or warm: as at 19:06, its excess is a step over the neighbouring firing periods.
- **G's rebuild corner, judged warm** (first.json's tour, `exhaust.crossD` written to 0.05 at 4.0 s, on f3a509ba):
  - at the tailpipe: **red**, a median of 5.14 × its bound over 15 copies (interval 4.89 to 5.32). Cold it was 4.40 ×.
  - in the engine bay: nothing, 0.57 ×. Cold it was 0.58 ×.
  - Predicted: the tailpipe red and the engine bay nothing. It held.

## PAUSED, 25 Dec

Written by X at 00:11 UTC 25 Dec (`date -u`), at the lead's word of 00:09 relaying the owner's pause. Nothing new is
started. The two nights already under way run to their end, and their lines are added here when they end.

**Done (each is on this page below, or in the patch file):**
- The judge's patch, judge-I (`docs/handoffs/patches/x-judge-copies-NOT-FILED.patch`, one commit on c4103419,
  tests/sim/combo only). NOT FILED.
- Its default tier on c4103419 + the patch (004b4012): 1053 of 1053 green, 2194 s.
- Proof (i), on c4103419: green by the judge.
- Proof (ii), on ba279ff6: six red rows.
  - Five are the dual's dc, as predicted.
  - The sixth is the pickup diesel, which is bimodal. X-096 now holds it, with 9 of 15 copies over.
- The rebuild corner: red at the tailpipe camera (4.40×). Nothing in the engine bay.
- The pipes' ramp, cold, at 19:06: no click on any of the six (0.56 to 0.58 of the bound).
  - **CORRECTION:** that run was on N1's earlier law file, fb978da2, whose `sim` tree is 6b3f8c0e. That file did not
    hold VER-F's `Ramp` mend.
  - So the verdict is on the UNMENDED form, and it stands as that.
  - The filed law has only N1's warm reading so far (0.54 to 0.58).

**Half done (in the scratchpad, which is lost if the container is replaced):**
- **Proof (iii)**, the night on W. W is bb196ea1 + n1-pipes-smooth-v2 + -2s + g-solve-open + g-wall-switch + the
  patch; tree 7046b36c, `sim` 9f3b4980. Started 19:04.
  - At 00:11: 84 of 138 done, 0 red.
  - Predicted: green by the judge, with the census, count and bimodal warnings only.
- **The tip's night "i2"**, on P (004b4012, `sim` 108c8099). Started 19:57:32.
  - At 00:11: 56 of 138 done, 2 red.
  - The two reds are the two seed fuzz entries (seeds 100 to 149 and 200 to 249). Every failing check in them is the
    guard: corners 133, 202, 247 and 248; random 227 and 248. That is S1's fault, as predicted.
  - X-096 has not been read yet.
- **Missed estimate:** my 22:06 estimate that proof (iii) would end "around midnight" was wrong. Its triple shards
  ran 1000 to 2300 s each at 2 lanes, with all four cores busy.
- **The six cold renders on N1's law file made again** were prepared but NOT run. The runner, which waited for a
  free lane, was stopped at 00:10 for the pause.
  - The trees: the tip 108c8099; the law at 0.43 d4d7ee42 (c1a6a59c over 005a3ebd, matching the lead's own check);
    the law at 0.30 013a6bc3.
  - The prediction, written at 20:45:27 before any run, stands: no click on any of the six, each median 0.53 to
    0.65 of its bound, and the tip's two repeat 19:06's.
  - At 22:09 the lead said the file moves once more (cfd0cfc, `sim` 7ab02427). N1's final file and its sum have NOT
    reached X.

- **Both nights were cut off between 00:53 and 00:59 UTC by a restart of this session's worker.** No test process
  is left, and under the pause they are NOT started again. Proof (iii)'s run file was last written at 00:45:42, the
  tip night's at 00:58:58. Each counts as half a night, and neither is a verdict.
  - Proof (iii) ended at 123 of 138, 0 red.
  - The tip night ended at 70 of 138, 2 red: the two guard fuzz entries above, and nothing else.
  - The warnings, NEAR rows and X-096's share are NOT read. ctest writes its full log only at the end, and the run
    files hold only the output of failing entries.
  - The scratchpad survived. `proof/night.sh <tree> <name> 2` resumes each night on only the entries not yet ended.
    Those entries' warnings are read from that resume; the ones already ended would need their own re-run.

- **N1's final law file reached X at 03:04 UTC, during the pause, and nothing was run on it.**
  - The file: `n1-pipes-ramp-law.patch`, sha256 19da62b5 (pushed in 61e287a).
  - Its tree: 71ee79e is the branch tip d3b9745 + the sim window's thirteen + g-solve-open-older-held-v2 (e7917a3),
    then the law. Its `sim` tree is f3a509ba.
  - Against c1a6a59c it changes one sim line: a finished ramp sets `len` to 0. N1 says the audio hashes equal.
  - The window's tree under it changes the warm state and the idle. So the c1a6a59c trees prepared above (d4d7ee42
    and 013a6bc3) are of an older tree, and are NOT the ones to judge.
  - On the resume, the six run on f3a509ba (e7917a3 + the patch) and on its 0.30 twin. The tip row runs on e7917a3's
    own `sim`.
  - This answers FOR THE LEAD (a).

**Next, on the resume, in this order:**
1. Read the two nights' ends, if they finished, and write their lines here with hours. If the container was
   replaced, run both again: P by `git am` of the patch on c4103419; W as above.
2. The six cold renders on N1's final file:
   - `[.xramp]`, with the drag as 94 writes, one a block, and the wheel;
   - `TEE_SIM_DIR` set to each tree;
   - `engine.bore` from 0.0825 to 0.10725 at 4.0 s, on `content/builds/first.json`.
   Then say both `sim` hashes.
3. The warm seam:
   - the two lines lent in host/test (`Scenario& warm(bool on = true)`, and `if (timeline_.warm) load.hold =
     warmEngine();`);
   - the combo warm kind and a warm-idle scenario;
   - the hunk to C for its word.
   Then judge the ramp's rows and G's rebuild corner warm.
4. Fold it all into the patch, run the tier on the tip of the day, and file. The branch has moved past c4103419, so
   the tier is owed again.

**FOR THE LEAD:**
- (a) Is N1's final law file (cfd0cfc) on the branch yet, and under what name? Its sum has not reached X.
- (b) At filing, is the tier wanted on the branch's tip as it is then, or on c4103419 as built?


## The design as ruled (the lead, 16:12 and 17:00)

**The lead's ruling of 14:08 was reversed at 16:12 on the plant and on N2's trace.** At 14:08 the mild six's tour cut
with boost.model was ruled "a bound fault, not a finding", because a reference with boost.model on reads the same at the
cut. N2 has since traced that cut to a real fault: the wastegate's `kFace` at 0.03, under the whole sourced bracket of
0.07 to 0.4, so the gate is held shut and the housing reaches 4 bar. The all-off reference had found a fault.

- **Every row is judged against the all-off reference.** A reference with a switch on holds that switch's own faults
  (the plant below), so no row is judged like for like.
- **Over copies.** A row's nominal draw (dT 0) is played first. It takes four more copies (−0.07, −0.03, +0.03, +0.07 K)
  when it is **near**:
  - its nominal draw failed a click or dc check;
  - any event window's excess is over **0.80** of its bound;
  - dc is over 0.0035;
  - or it has a filed record.
- **The vote.** A click at an event, or a dc failure, stands only when more than half the copies fail it ("[over its
  bound in k of 5 copies]"). One voted down prints "copies: … not a failure". Every other check is the nominal draw's.
- **The bound.** It is **1.76 × the median over 80 copies of the all-off reference**, nudged within ±0.2 K by 0.005 K.
  - Its level is today's. This changes the bound's steadiness, not its strictness.
  - A row's median over five copies is judged against a bound made from a median.
  - The default tier keeps its single draw.
- **The record of two kinds** (Filed.h): a switch's measured excess at one row's event, filed with figures from copies.
- **Every night, all of it.** Not three copies (one unlucky draw fails a row whose median passes) and not the triples
  over two nights (a day's delay on the rows that found most this week).

**What it costs the project.** Every batch's long run goes from about 2 h 16 to about 3 h 10 to 3 h 50 (measured in the
records count below), so `main` moves about an hour later with each batch. The lead tells the owner, with what it buys.

## Status (24 Dec, 12:3x UTC): NOT FILED

The patch is `docs/handoffs/patches/x-judge-copies-NOT-FILED.patch`: one signed commit on c4103419, tests/sim/combo
only. It is pushed so that it survives a container's replacement, and **not filed**, for these reasons:
- **Proof (i)** (the next run's tree) is green by the judge, on judge-D. The patch adds, since: the count check and its
  records; the two null cases; and the warnings' final texts.
- **Proof (ii)** (ba279ff6, sim 67b78c96, the pair's tree; judge-F; 24 Dec 09:33 to 13:00, 3 h 27 at -j3). 6 rows red:
  - five as predicted: the dual's pull dc with exhaust.model and car.model, 0.0055 to 0.0065 against 0.005, over in 5 of
    5 copies;
  - one not predicted: as built / pickup-diesel-67-inline-six / tour / cut, 4.53 against 3.33 at 10.955 s, median 1.54
    of its bound over 15 copies (interval 1.36 to 1.64). It is red by the interval on that tree and green on the tip:
    the pair's late cut, or N2's quiet-idle case, not a coin.
  - The coin rows of ba279ff6's long run (switch 5 alone, its pairs, the flat-plane V8's tour) passed.
- **Proof (iii)** (G's refiled wall switch: n1-pipes-smooth-v2 cdffd11c, -2s 257acbd7, g-solve-open 1fd397ae,
  g-wall-switch e8a9d9a4, over bb196ea1; no g-junction-step) restarted at 13:56 on judge-I. A second night on the tip
  follows it, on judge-I.
- The planted click is red on the final form: a median of 1.47 × its bound over 15 copies, interval 1.41 to 1.57.

**A row of two humps (24 Dec 13:25 to 13:56).** The pickup diesel as built / tour / cut is bimodal: about 2 in 40 % of
copies, 5 to 6 in the rest. It has the same step (0.0072 to 0.0079 of full scale) and the same level (0.00032 to 0.00034)
on the tip as on the pair's tree. The tip's pass and the pair's red were both draws.
- **What the gate does without a record:** on a two-humped row whose humps sit either side of the bound, the interval of
  a median is a coin by construction. Its nominal draw lands in the low hump about 4 nights in 10, and then no copies are
  taken. Modelled on its 30 copies, such a row with no record is red about one night in three, NEAR one in five, and
  passed half the time. The "about 1.45 × caught 19 in 20" figure holds for a one-humped spread only.
- **What it does now:**
  - The gap test on five copies warns: `::warning::bimodal: …`.
  - A "bimodal" record makes its row take 15 copies every night, whatever its nominal draw, and judges it by the share
    over its bound: 4 or more of 15 is a click.
  - **X-096** is that record for the diesel, N2's kind, read again after N2's vaneMin mend. On 40 copies of the tip it
    reads 27 over; played as the nightly plays it, the nominal draw was 2.11 and 9 of 15 copies were over: held.
  - Its band was predicted at 8 to 13 of 15: held.

**The default tier on the patched tree (owed at filing): GREEN, 1053 of 1053** (2194 s at 2 lanes, 24 Dec 19:20 to 19:57), on
004b4012: c4103419 with `x-judge-copies-NOT-FILED.patch` (judge-I) applied by `git am`, in a plain worktree. The night on
that same tree began at 19:57; proof (iii)'s at 19:04.

**Lost and remade (24 Dec).** My container was replaced some time after 14:28. Proof (iii) on judge-I (begun 13:56), the tip's
second night and the patched tree's tier were lost with it; the pushed page and patch file were not. All three were begun again
at 19:01 from the pushed patch file, applied with `git am`:
- P: c4103419 + the patch, its default tier, then its night;
- W: proof (iii)'s tree, its four sums as above, + the patch.

**The pipes' ramp, by this judge (the lead's question, 24 Dec 18:44): no click on any of the three ways.**
- The run: first.json from a start at 293 K. It is not warm: the combo harness cannot hold an engine warm.
  - The bore goes 0.0825 to 0.10725 (+30 %) from 4.0 s, either dragged over 1 s or by the wheel (8 notches, 10 a second).
  - The window from the first write to 0.5 s after the last is judged as flip windows, against the same idle with no
    write, over copies, at the default camera.
  - The three simulators by TEE_SIM_DIR: the tip's 2 s; N1's law at 0.43 per s; and the same at 0.30 (the files as
    corrected below).
- Every way and drive reads 1.09 to 1.14 against bounds of 1.96 and 1.98: the median of five copies at 0.57 or 0.58 of the
  bound. None is NEAR and none red.
- **Corrected (19:06):** those first runs used N1's earlier law file (7973a32f) and a drag of 100 writes 10 ms apart. Run
  again on N1's exact form, they read the same:
  - the tip with `g-solve-open-older-held-v2.patch` (005a3ebd);
  - + `n1-pipes-ramp-law.patch` (fb978da2) at 0.43, and at 0.3;
  - the drag as 94 writes one a block.
  Drag 0.56, 0.57 and 0.58; wheel 0.58, 0.58 and 0.57 of the bound. No click. The prediction (no click) held.
- A check: the write does reach the engine (rms over 6 to 7 s 0.0167 to 0.0226).
- Predicted: the law's wheel NEAR or red; it missed (nothing).
- N1's 1.62 and 1.84 are a corner over the louder engine's own sound. This judge's excess is a step over the neighbouring
  firing periods, and by that the law's 0.62 s glide is as smooth as the idle.

**The rebuild's corner (G's question, 24 Dec 11:05).** first.json through the tour, with `exhaust.crossD` written to 0.05
at 4.0 s and the window after it judged as a flip window:
- at the default camera (the tailpipe): **red**, 8.32 against 1.95 at 4.019 s, a median of 4.40 × the bound over 15
  copies;
- in the engine bay: nothing, 0.58 ×.

**The four falls**, read by D (d-x072-car.md, "X's four falling counts") as the model's own kind each, and filed as
X-095, a count record that holds a fall. The tractor's flags (ecu.flags 3 on a diesel) are a finding for H2. The rows:
- supercharged-v8-62 as built / tour / limiter: 1 against 84;
- ecu.model+car.model / v8 / launch-control / limiter: 14 against 62;
- tractor-15-inline-six as built / pull / limiter: 1 against 4;
- boxer-four-turbo-unequal as built / pull / cut: 1 against 4.

## The form as built (judge-F, 24 Dec 09:33) and proof (i)

**The patch** (tests/sim/combo only) against 5e579709, which is c4103419's tests/sim/combo:
- **Every row against the all-off reference.**
  - The bound is 1.76 × the median of 80 copies for the 12 combination references, and of 20 for the rest.
  - Where a row has more windows at an event than its reference, the bound is the expected worst of N, with an
    exponential tail past a quarter of the pool.
  - A window counts only if it owns a sample, in the row as in its reference.
- **The copies.** The nominal draw first. Copies to 5 when near: over 0.80 of a bound, a click or dc failure, dc over
  0.0035, or a filed click record. Then to 15 and to 40 while the median of five is over 0.85 of the bound.
- **The verdict.**
  - Red only when the median's interval clears the bound by its own width at the row's N.
  - Undecided at 40 copies: NEAR, printed, and a `::warning::` (with the job summary's line) when no record holds it.
  - dc stands by the vote of five.
- **The count check.** A count over 4 × its reference's and 8 more is red unless a count record holds it. From 2.5 ×,
  and for a fall to a quarter or less, it is a warning.
- **Records (Filed.h).**
  - X-092: the mild six's harder second cut, a click record, a fault, N2.
  - X-094: the limiter held by a spinning wheel with car.model, a count record, the model's own kind (K's measure, D's
    agreement), owner I.
- **Other parts:**
  - the flip cases over copies;
  - the kept references locked across processes, and readable at 80 copies;
  - the count check's null case in the fast tier: sound.model on the V8's tour has its reference's count at every
    event. It fails with the faulty count: cut 81 against 2.

**What the old form cannot see, and what the new one costs to see it** (the head, for whoever reads it):
- **The old form** judged a switched row on one draw against max(2 × the lowest, the highest) of five reference copies.
  It had no chance red in 18 runs, but it cannot see a switch's own fault where the reference's long tail raised the
  bound (the mild six's cut, N2's kFace), and a re-draw moved its bound 7 % at the median and 22 % at the 95th.
- **The new form** sees an excess of about 1.09 × its bound 19 times in 20 on a row of the references' spread; about
  1.45 × on a row as wide as the mild six's cut; the planted click at 1.06 × and up. Its bound moves about 2 % to 6.5 %
  with N.
- **Its cost:** the copies, the third stage and the 80 / 20 references. Proof (i) below: 3 h 44 at -j3 here, about 3 h 16
  reckoned on CI at 4 wide, against about 2 h 16 for the old form.

**Proof (i), on the next run's tree** (jw3: c4103419, sim 108c8099; judge-D, which is judge-F without the count check and
its records; 24 Dec 05:41 to 09:24): **green by the judge.**
- 138 entries; 2 red, #222 and #224. Those are the guard's six fuzz rows (corners 133, 202, 247, 248; random 227, 248:
  FLAG_FAULT on S1's new bound of `cyl[c].rvMass`), S1's to mend, not the judge's.
- No row red by the interval.
- 30 NEAR rows: X-092 holds 3, and 27 are census warnings (listed in the run's log).
- 13425 s of wall (3 h 44 at -j3); lane time 37848 s (the triples 22800).
- The predictions (written 05:41) all held.

**The count list** (proof (i)'s night, 12318 row-events, each count on the nominal copy against its reference's):
- 10416 at 1 ×. The ratios run up to 3.0 ×; none lies between 3.0 and 5.0 ×; then 5.0 × to 57 ×.
- Over 4 × and 8 more: 45 row-events, every one a limiter with car.model on, now held by X-094.
- Falls (warnings):
  - supercharged-v8-62 as built / tour / limiter: 1 against 84;
  - ecu.model+car.model / v8 / launch-control / limiter: 14 against 62;
  - tractor-15-inline-six as built / pull / limiter: 1 against 4;
  - boxer-four-turbo-unequal as built / pull / cut: 1 against 4.

## The bound's own steadiness (a)

**The measure:** 160 fresh copies of each of the 12 all-off references (6 archetypes × tour and pull, 79 event cells) on
5e579709, nudged ±0.4 K by 0.005 K. For each way of making a bound and each number of copies N, I compared two disjoint
draws of N resampled from them.

| how the bound is made | N | move, median | move, 95th | worst cell, 95th |
|---|---|---|---|---|
| max(2 × lowest, highest) (today's) | 5 | 7.1 % | 22.2 % | 33.1 % |
| max(2 × lowest, highest) | 80 | 3.6 % | 13.8 % | 27.2 % |
| 2 × median | 5 | 6.2 % | 19.2 % | 31.0 % |
| 2 × median | 20 | 3.1 % | 9.9 % | 16.2 % |
| 2 × median | 40 | 2.2 % | 7.2 % | 11.6 % |
| **2 × median** | **80** | **1.6 %** | **5.0 %** | **8.3 %** |
| 1.3 × upper quartile | 80 | 1.8 % | 5.6 % | 8.3 % |

On the first 40 copies: mean + 3 sd at N = 20 moved 5.5 % and 17.0 %, and the highest alone moved 21.3 % at the 95th.
The tails are heavy. The turbo six's pull, "the rest", read 1.28 to 3.41 over 40 copies, six of them over 2.5. Neither
the highest nor the sd settles.

- **Predictions:**
  - max(2 × lowest, highest) never settles: held. Twice the lowest falls as N grows, and the highest rises.
  - mean + 3 sd settles at N of 15 to 25: missed.
  - 2 × median at N = 40, 2.1 % and 6.7 %, and at N = 80, 1.5 % and 4.8 %: close.
- **Copies 0.005 K apart are independent.** The lag-1 autocorrelation has a median of 0.007, between −0.11 and 0.17.
- **A trend with the nudge (a miss: I predicted none).** Over ±0.4 K the large diesel's pull cut falls from 1.31 to 1.11
  towards the warm end, 19.5 % per kelvin. The median cell moves 3.6 % per kelvin. So the copies keep a narrow span, ±0.2
  K. A meter that moves 19.5 % a kelvin in one cell is itself saying something about that cut: **the large diesel's pull
  cut is named among the records' candidates.**
- **The factor 1.76.** 2 × median reads 1.14 of today's bound (1.06 to 1.27), so 1.76 × median sets the level equal.
  The reference's own median of five was never over 1.76 × the median of 80 others, in 0 of 15800 resamples.
- **By time:** where a row's event lacks a reference event of its name, its bound is 1.76 × the median over the first 9
  copies, since each is a whole run held in memory. This is the looser kind: 2 × median at N = 10 moves 13.4 % at the
  95th.

**(b) The lean of the highest of several bounds is moot.** Under (A) no row takes a maximum of references.

## The records of two kinds (Filed.h)

A switch's measured excess at one row's event is filed as a record. It is in the form of IE-C's filed rows in Listen.h.
- **Its fields:** id, date, owner, kind, judged, the exact row (combination, build, scenario, event), its median over
  `copies` copies at filing, its ceiling and its floor. The ceiling is the 99.5th percentile, and the floor the 0.5th
  percentile, of a median of five over those copies. Each is passed by chance on 0.5 % of nights.
- **Its kind:**
  - "fault", with its page as `judged`;
  - "sound": the model's own sharp event, with who judged it so and on what measure. "The reference says so" is not a
    measure; that was the error of 14:08.
- **How a row with a record is judged:**
  - It always takes its copies.
  - It is **held** while its median over five copies is at or under the ceiling. Held rows are printed every run.
  - It is **red** when the median rises over the ceiling.
  - It is **red as stale** when the row no longer fails the event and its median falls under its floor and under the
    all-off bound. Over the floor it is held and said. So a record closes when its mend lands and cannot outlive it.
  - **Not "under 0.90 of the bound"**, my first rule. The mild six's cut over 40 copies has a median of 2.43 (1.39 to
    4.50) against a bound near 2.72, so its median of five is under 0.90 of the bound on about half the nights. Its band
    is floor 1.62, ceiling 3.47.
- **A vote of five is still a coin near the bound.** That same row's median of five is over 2.72 on 27 % of draws (the
  other mild-six cut row: 31 %). Any row without a record whose median sits within about a tenth of its bound is a coin
  at roughly that rate. So each row red in the records count is measured at 40 copies before it is filed or passed over.
  It is filed when its median of five is over the bound on more than 1 % of draws; otherwise it is said as near.
- **The default tier,** which takes no copies, holds a filed row and judges neither a rise nor a staleness.
- **No record is filed without copies:** 40 copies of the row, so that its median and ceiling are measured.

**Candidates already known:**
- the mild six's tour cut with boost.model: a fault, N2, `n2-boost-cut.md`;
- the twin-turbo V8's pull shift 2-3 with car.model (2.58 → 4.22 with car.model alone): to its owner once measured;
- the large diesel's pull cut (its trend with the air).

The full count is below, from the records count run.

## The plants (c)

- **(c1) The planted click:** one 0.3 sample at the 2-3 upshift with exhaust.model on, in a scratch sim. On this patch
  it is **red**: "switch 5 alone", exhaust.model / turbo-six / pull, shift 2-3, 3.37 against 2.51, in 5 of 5 copies.
  The all-off bound there is 1.76 × the median of 80 copies.
  - Through "switch 5 with each switch after it", 3 of its 5 turbo-six pull rows are red at shift 2-3: with fuel.model
    (4.07 of 2.51), sound.model (3.91) and voices.model (3.50). The rows with ecu.model (2.29 of 2.94) and car.model
    (1.59 of 2.51, judged against any event) do not show the plant. I predicted at least 4 red of "6"; there are 5 such
    rows and 3 are red, a miss. The plant keys on the gear going from 2 to 3 within one block; with ecu.model or
    car.model the shift's window does not hold that block.
- **(c2) The valve solve put back** (exhaust.valveSolve 1, item 17's pair) through the rows that met it: proof (ii).
- **The mild six's cut:** red without its record, held with it. To be run once the record is measured.
- **(c3) What the combination gate does not reach.**
  - Of the four known faults the lead named, three were never found by a combination row:
    - the wall switch's off (the three-cylinder's bore edited in a running engine);
    - the open end (the tail's bore typed);
    - the filters' order (the packed resonator's length).
  - IE-X's listening and click harness found them, along with VER-G's ear. Only the valve solve's chatter met the
    combinations, and X-051's exhaust nightly case found it.
  - The combination gate plays scripted drives and edits nothing in a running engine. So under any bound it does not
    reach a fault that shows only through a value edited in a running engine, or only on the listening cases' meters.
  - What reaches those: IE-X's harness, the `ui.build.*nightly` listening cases through `Listen.h`, and VER's reads.
    Faults 1 to 3 are live on the tree of proof (i), and the combination nightly passes on it.
- **The gap, named and not mended now:** the listening cases edit an engine as shipped, and the combinations switch
  models without editing. An edit under a switch that is not the shipped one is played by neither. That is worth knowing
  when the next click turns out to need both.

## The engine's stopping is not judged (VER's rotary peak, via the lead, 20:52)

VER found, on the rotary through `combo/pull.json`, an audio peak at 17.16 s, the file's end: coasting at 1000 rpm, the
ignition off since 14 s. It reads 0.289 on the shipped tree and 0.419 with the gate's two patches.

**The combination judge does not play that moment.** Its running stretch is from the start plus 0.5 s to the ignition's
off (`to = tm.off > 0 ? tm.off : tm.end`, Combo.cpp, in the judge, the reference and the by-time copies). So a click at
the engine's stopping, or at a file's last samples, is outside every window on every build. That is a third thing the
gate does not reach, beside an edit in a running engine and the listening meters.

Still to do, once the count is in: whether the peak is the engine's (the rotary at 1000 rpm with no ignition) or the
scenario's end (the render's last block). One run with the scenario a second longer tells, read over copies.

## N2's two meter notes (23 Dec 16:18)

The excess divides a step by the build's own level in the neighbouring periods, so a small real step over a very quiet
stretch reads as a click. **The excess, and the near band with it, reads a quiet build as clicking.** Neither of these
is to be counted as a click:
- the pickup-diesel-67's tour key-off cut: 5.54 and 5.67 from a step of 0.003 of full scale over an idle at rms 0.016,
  the diesel clatter's last clicks;
- the hot-vee V8's and the V6 pickup's pull start at 3.040 to 3.043 s: 3.0 to 4.2 from a step of 0.0008 over rms 0.019,
  the tyres' onset.

Both stand over boosted idles that are too quiet, which N2 is tracing. The flat-plane twin-turbo V8's limiter (3.07 to
3.18) stays N2's, as a record of a kind not yet judged.

## The records count (23 Dec, 18:27 to past 23:00, jw 5e579709 + judge-A80d)

All 138 nightly combination entries, -j3 here. The predictions were written at 17:08 and 18:00. 10 entries were red, 11 rows
(predicted 4 to 12 entries, 8 to 30 rows):

| rows | row | event | figure | copies over |
|---|---|---|---|---|
| 8 | turbo-v8-dual / pull, every one with car.model | limiter | 3.04 to 3.23 of 3.03 | 3 or 4 of 5 |
| 1 | boost.model+exhaust.model+voices.model / turbo-six-mild / tour | cut | 3.50 of 2.76 | 3 of 5 |
| 1 | engine.custom+boost.model+car.model / turbo-six-mild / tour | lift | 2.60 of 2.55 | 4 of 5 |
| 1 | flip boost.model / turbo-six | flip | 2.65 of 2.54 | single draw |
| 1 | flip car.model / turbo-six | limiter | 2.46 of 2.31 | single draw |

(The flip cases take no copies.)

- **By switch:** car.model 8; voices.model 5; fuel.model 3; exhaust.model, engine.wallHeat, intake.model, engine.custom and
  boost.model 2 each; valve.model 1.
- **The dual's limiter with car.model is a family on its bound.** Over the night its medians sit at 0.94 to 0.99 of it.
- **The mild six's boost cut is the traced fault** (N2, kFace). Its other row (boost.model+sound.model+voices.model) was
  green tonight: the coin.

**The gate's own error (a model):** each row's median given its own copies; a copy's spread pooled from the references'
160 copies; a prior flat in log m.
- 334 rows took copies (2123 row-events). Of those row-events, 6.6 % have a median of five within 0.85 to 1.15 of their
  bound.
- Expected false reds a night: **15.0** from the rows with copies. The night shows 9 red rows with copies, and the model's
  sum over the dual's family alone is about 7.6.
- The 1929 nominal-only rows add 10.1 by the model. I do not stand on that term (the flat prior).
- **The gate is not fit:** its error is far over 0.02.

**A third stage, simulated on those rows.** A row whose median of five lands in the band takes copies to 15, then to 40.
It is red or passed when the median's ~95 % interval clears the bound, and NEAR (said, not red) when it is still
undecided at 40.

| band | false reds a night | real excesses (> 1.05 of the bound) passed | NEAR rows | more copies | wall at 4 wide |
|---|---|---|---|---|---|
| 0.85 to 1.15 | 0.45 | 1.2 | 37 | about 2700 | about 35 min |
| 0.80 to 1.25 | 0.17 | 1.4 | 39 | about 3200 | about 40 min |

More copies do not reach 0.02. About 37 rows a night sit within the bound's own width, the 5 % a re-draw moves it. What
reaches 0.02 is a decision: such rows are NEAR and are never red unless their interval at 40 copies clears the bound.
That rule passes about 1.3 real 5 % excesses a night, and that is its price. Ruling asked at 22:57.

**The cost, measured:**
- Lane time: triples 17324 s against CI's base of 13077 (1.32×); the other combination entries 26041 s against 8595 (3.0×).
- The second excess is the references. Every kind and every corpus build is drawn at 80 copies, and the archetype corpus
  entry draws its builds one by one in one process: over 37 minutes, against 794 s before.
- **It does not fit at 80 copies everywhere.** I reckon CI at 4 wide at about 3 h 50 of Test, plus 10 min.
- **The fallback** is 80 copies for the 12 combination references and 20 for the corpus, targets, launch and cold ones.
  The 20-copy bounds are the looser kind: 9.9 % at the 95th.

## The measure night on the ruled form (jw, judge-B2: 23 Dec 23:24 to 24 Dec 03:23)

**The form:** every row against all-off over copies; the third stage; NEAR printed with the census failing (N = 1); 80 / 20
reference copies; the flip cases over copies; X-092 and X-093 filed. All 138 entries ran on 5e579709 at -j3.

**Time:**
- 14329 s of wall, 3 h 59. My plants, the 500 pools and jw2's builds shared the spare core.
- Lane time 40754 s: the triples 25793 (CI's base 13077: 1.97×), the other combination entries 14961 (8595: 1.74×).
- Reckoned for CI at 4 wide: about 3 h 28 with the build and the outside entries.
- Predicted 3 h 30 to 4 h 30 here and 3 h 00 to 3 h 40 on CI: inside both.

**Red:** 18 entries, 39 rows.

| kind | rows |
|---|---|
| the census (NEAR with no record): the count that N = 1 would make red, the measure of why it is a warning now | 28 |
| X-093 stale: its family is not uniform; rows with boost.model and car.model read 1.55 to 1.89 at the dual's limiter, under its floor of 2.77 | 10 |
| by the interval: flip car.model / turbo-six / flip / limiter, median about 1.1 of its bound over 15 copies | 1 |

Predicted 3 to 10 entries: missed. "X-093 holds its family": missed. The census at 10 to 40 rows held, and so did "no
record over its ceiling".

**NEAR: 45 rows.** X-093 held 14 and X-092 held 3; 28 had no record.

| cluster | rows |
|---|---|
| the mild six's pull lift and shift 3-2 with boost.model | 12 |
| the small four's and the V8's pull shift 3-2 with fuel.model+ecu.model | 6 |
| the mild six's pull shift 2-3 with boost.model | 4 |
| singles: flip all at once / turbo-six / limiter (1.000); flat-plane-v8-39-twin-turbo as built / pull / limiter (1.050); flip car.model / flip (0.932); turbo-six / tour / start with intake+exhaust+car (1.046) | 4 |

**The references' share:** 12 references at 80 copies, 82 at 20 (corpus, targets, launch, cold, flip), and the by-time
copies. That is about 10,100 lane-s of 40,754, **about a quarter of the night**, about 45 min of wall at 4 wide. It is
reckoned at 3.0 lane-s a copy (measured for the combination kinds) and 3.5 (assumed for the rest). A committed store,
keyed by sim and content without the binary, would draw the same once a window, about 45 min at 4 wide. The night would
keep one fresh reference against it as the check. That is K's and the lead's to rule.

## The worst of many windows (the lead's question of 23:17, after K's measure)

K measured the twin-turbo V8's pull limiter with car.model.
- All off: 2 limiter windows, 1.58 to 1.63.
- car.model: 135 windows, every one on a spinning wheel, 0.95 / 1.83 / 2.71.
- With a tyre that grips: 1 window, 1.71.
So the row's figure is the worst of 135 against the worst of 2: a statistic that is the worst of its windows grows with
their count, each window unchanged.

**The expected worst of N** (built in jw2, not in the night's form). The references keep every window's figure. Where a row
has more windows at an event than its reference's copies had (their median count), the bound is 1.76 × the reference's
pooled per-window figure at the quantile 0.5^(1/N), the median of the worst of N.

| row | its windows / the reference's | the bound, before → after | the row |
|---|---|---|---|
| car.model / turbo-v8-dual / pull, limiter | about 135 / 2 | 3.03 → 3.95 | 2.71 to 3.00, about 0.72: clear |
| boost.model+exhaust.model+voices.model / turbo-six-mild / tour, cut (X-092): VOID, the faulty count (below) | 94 to 96 / 2 | 2.76 → 3.86 | (void) |
| engine.custom+boost.model+car.model / turbo-six-mild / tour, lift | not more than the reference's | unchanged | NEAR: 0.974 over 40 copies (0.912 to 1.032) |
| the plant at the 2-3 upshift | 1 / 1 | unchanged | red |

**CORRECTED (24 Dec 05:32): the mild six's fault is a harder cut, not more cuts.** My first count compared two different
things. The judge keeps a window only where it owns a sample: a sample in two windows goes to the first, so a cut inside
a limiter episode is the limiter's. The reference's count was of the windows the judge kept, while the row's counted every
event window. On that count nearly every switched tour row read 33 to 100 cut windows against 2, sound.model alone on the
V8 included, and sound.model changes no engine.

Mended (the row counts only windows that own a sample) and re-probed, with the predictions written first; all three held:
- sound.model / V8 / tour / cut: 2 against 2;
- X-092's row: 2 against 2, its bound back at 2.76, the row NEAR and held by X-092;
- car.model / turbo-v8-dual / pull / limiter: 135 against 2, its bound 3.98, the row at 2.71 to 3.00.

So X-092 stays a click record (a fault, N2's kFace). The dual's limiter is the count check's one known case (the model's
own kind, K's measure). The table's second row above is void. The night on jw3 begun at 03:41 used the faulty count; it
was stopped at 05:32 and restarted at 05:41 on the mended form.

**The plant at four sizes** on judge-B2, through "switch 5 alone" (exhaust.model / turbo-six / pull, shift 2-3, bound 2.51):

| plant | median over the copies | interval | verdict |
|---|---|---|---|
| 0.15 | 1.06 × (15 copies) | 1.04 to 1.17 | red |
| 0.2 | 1.24 × | | red |
| 0.25 | 1.37 × | | red |
| 0.3 | 1.34 × (5 copies, the earlier form) | | red, 5 of 5 |

I predicted 0.75, 0.95 and 1.15 × with red at 0.25 only, a miss: the plant's excess is not linear in its size. The model's
19-in-20 figure for a row of the references' spread (about 1.09 ×) is borne out: 1.06 × was caught.

**The smallest excess caught 19 times in 20**, by the model, for the case's head:
- a row with the references' spread: about 1.09 × its bound (P(red) 0.035 at 1.00, 0.59 at 1.05, 0.93 at 1.08, 0.99 at
  1.10);
- a row as wide as the mild six's cut: about 1.45 × (0.022 at 1.00, 0.15 at 1.10, 0.54 at 1.30, 1.00 at 1.50).

## The expected worst of N for large N: the tail fit, judged by 500 copies (ruled 24 Dec 01:25)

**Where N passes a quarter of the reference's pool,** the bound's quantile 0.5^(1/N) is read from an exponential tail
fitted to the pool's top fifth: u + mean × ln(0.2 / (1 − p)), where u is the 80th percentile and mean is the excesses'
mean over it.

**The proof:** 500 copies of two references (every window, nudged ±0.25 K by 0.001 K). Each was drawn once in my tree
with the `[.xpool]` probe: XP_BUILD, XP_KIND, XP_EVENT and XP_N=500. It is not committed; the probe is in the handoff's
scratch.
- the dual's pull limiter: 1072 windows; the largest 2.53, 2.63 and 2.82;
- the mild six's tour cut: 1016 windows; the largest 2.41, 2.41 and 2.59.

| reference | N | the 500's bound (re-draw 5th to 95th) | the fit from the 80 | the fit from the 500 |
|---|---|---|---|---|
| limiter | 20 | 3.68 (3.62 to 3.75) | 3.56, −3.3 %, outside | 3.68 |
| limiter | 95 | 4.11 (3.89 to 4.22) | 3.91, −4.8 % | 4.15 |
| limiter | 135 | 4.20 (3.93 to 4.39) | 3.98, −5.2 % | 4.26 |
| cut | 20 | 3.56 (3.45 to 3.64) | 3.51, −1.3 % | 3.52 |
| cut | 95 | 3.91 (3.77 to 4.07) | 3.99, +2.0 % | 3.99 |
| cut | 135 | 4.01 (3.81 to 4.21) | 4.10, +2.1 % | 4.09 |

- The form holds: the fit from the 500 is within 1.5 % of the 500's own bound at every N, on both kinds.
- What remains is the 80 copies' sampling of the tail. The one miss outside the re-draw width is 3.3 % low, the strict
  side.
- Both of my predictions missed. I said the limiter's fit would be within the width at N = 20; it was not. I said the
  cut's fit would be 3 to 8 % high; it was 2 % high.
- **The NEAR band's inner edge** is the 80's sampling width measured against 500, not a guess. It is these six numbers,
  rounded: about 2 % where N is the reference's own count, 5 % at 20, and 6.5 % at 95 and over. If a later reference
  kind shows a miss on the blind side of over 3 %, the band is widened for that kind by the miss, in a recorded line.

## The pull and the limiter (N2 on a pull of VER's, via the lead, 19:17)

N2 read `combo/pull.json` on the turbo four (1-2 at 6.5 s, 2-3 at 8.5 s, full throttle). Second gear runs into the rev
limiter from about 7.2 s until the shift at 8.5 s: 6670 to 6800 rpm, ten cut episodes, the boost swinging with the cuts at
about 2.2 Hz. A limiter is a legitimate event, and the judge names a limiter window "limiter" where it finds one.

What the reference table shows of the pull's named windows, every switch off:
- **turbo-v8-dual** has a "limiter" window on its pull;
- small-four, v8, turbo-six, turbo-six-mild and large-diesel have none.

With a switch on, a "limiter" window appears on:
- turbo-v8-dual with car.model, engine.wallHeat, exhaust.model, intake.model, sound.model, valve.model or voices.model;
- turbo-six with fuel.model or intake.model;
- v8 with car.model.

**Not yet measured:** whether limiter cuts fall inside windows the judge names otherwise ("shift 1-2", "the rest"). The
pull's shift times are one script for every build, so a build that revs faster meets its limiter in second gear. Until
that is read from the ECU's cut flags per window, a record that names an event on a pull row says only the window's name,
not that the window holds no limiter cut. N2's `n2-the-gate.md` §2d part 2 has the turbo four's rows.

# The measures that led here

## Proof (i) as far as it ran (the 0.70 patch, stopped at 14:57)

The tree is 5e579709 (d99c5181 + g-valvesolve-default-0 + n1-shape-returned) with the patch. The run was stopped on the
lead's word at 14:57. 54 of 138 nightly combo entries ended: 52 passed, 2 red. At the time I read both reds as bound faults (the all-off reference not like for like). That reading was withdrawn at
16:12; see the design above.

- **Shard 1:** boost.model+sound.model+voices.model / turbo-six-mild / tour, the cut.
  - The copies read 2.66, 2.84, 3.08 and 2.75, a median of 2.75 against the all-off bound of 2.72.
  - With boost.model on alone, the reference's cut bound is 3.52, so the row is inside it.
- **Shard 15:** engine.wallHeat+ecu.model+car.model / turbo-v8-dual / pull, shift 2-3: 2.61 against 2.58, in 3 of 5 copies.
  - With car.model alone the bound there is 4.22; with wallHeat alone it is 3.93.
- **The A/B below** found the same cell a third time: boost.model+exhaust.model+sound.model / turbo-six-mild / tour, the
  cut, in 3 of 5 copies against 2.72.

**The boost reference's 3.52 cut bound** is what the boost model does today, not what is wanted. N2 traced it to the
wastegate's `kFace`, so it is a fault and goes as a record. The judged shard 3's red on the same boost row, against 2.72,
is the same fault a third time.

## The reference table: which switches change which events

- **The cells:** each of the 11 switches alone, and every switch off, on the 6 archetypes, through tour and pull. That
  is 144 references of five copies each, with 809 event lines, on 5e579709.
- **The rule as designed:** a switch changes an event when its bound there is over the all-off bound by more than the
  all-off spread (the highest copy less the lowest), or when the event exists only with the switch on.
- **The result:** it flags **63 of 132 cells**. I predicted 15 to 45, so that was a miss.

| switch | cells |
|---|---|
| boost.model | 10 |
| engine.wallHeat | 9 |
| engine.custom | 7 |
| car.model | 6 |
| ecu.model | 6 |
| exhaust.model | 6 |
| fuel.model | 6 |
| valve.model | 5 |
| intake.model | 4 |
| sound.model | 4 |
| voices.model | 0 |

Largest moves:
- car.model on turbo-v8-dual / pull: the limiter 3.25 → 5.42, shift 2-3 2.58 → 4.22.
- boost.model on turbo-six-mild / pull: shift 1-2 2.74 → 3.92.
- boost.model on v8 / pull: the rest 3.91 → 4.71.

**Null control** (predicted 1 to 4 of 12): I drew the all-off reference again with every copy moved +0.11 K and judged
it against the first draw by the same rule. It flags **3 of 12** cells with nothing switched:
- large-diesel / pull, shift 3-2: 2.59 → 3.13;
- turbo-six / tour, the limiter: 4.09 → 4.30;
- turbo-v8-dual / tour, the limiter: 4.81 → 5.56.

So the rule fires on about a quarter of the cells by draw alone, and perhaps half of the 63 are draw. Five copies' spread
understates the draw.

**Withdrawn (16:05, by the planted click): every cell gets its reference.** It is kept here for its measures. A switched row is judged, event by event, against the
highest bound among the all-off reference and the single-switch references of each of its switches. There is no table to
keep in step and no rule to misfire.
- **What it costs:** the 132 new references sum to 48 lane-minutes here (21.8 s each). That is about 12 min of wall at 4
  wide, kept across the job's processes as the all-off references are.
- **What it loses:** a row's bound is the highest of up to four references. A reference drawn high loosens that event
  for every row holding that switch.

**Why it was withdrawn.** A switch's reference holds that switch's own faults.
- **The plant:** one 0.3 sample at the 2-3 upshift with exhaust.model on.
  - The exhaust.model-alone reference read turbo-six / pull shift 2-3 at 6.75, against 2.38 with every switch off.
  - Every row with exhaust.model was judged against 6.75, and "a handful of pairs" passed with the plant in.
- **Mended and tried:** like for like only for rows of two switches or more. A row of one switch stays against every
  switch off. Predicted before the run, and it held:
  - "switch 5 alone" fails (exhaust.model / turbo-six / pull, shift 2-3, 3.37 of 2.38);
  - "switch 5 with each switch after it" passes all 12 rows, for example exhaust.model+sound.model at 3.91 of 6.75.
- **The one-switch rows cover only two cells:** the V8 through the tour and the turbo six through the pull. Elsewhere a
  switch's own fault is seen only by its triples, and like for like absorbs it.
  - The mild six's tour cut with boost.model (2.72 all-off, 3.52 with boost alone), the click the owner flagged, would
    fail no row again.
  - The "every switch on" rows would be judged against the highest of all eleven references.

**What I recommend instead (for the lead's ruling, 16:12):** every row against the all-off reference, judged over copies
with near at 0.80. A switch's measured excess is a Known.h finding with its owner, as X-048 and X-071 already are for
boost.model. The mild six's tour cut with boost.model is then a new finding to N2. This loses no sensitivity. It costs
records, which close as the mends land.

The alternative is like for like at two switches or more, plus one-switch rows on every archetype through the tour and
the pull against all-off. That adds 132 rows, about 55 lane-minutes plus their copies, and still needs the same records
for the one-switch rows.

## The cost, measured

The figures are for CI's nightly of 22 Dec (run 51034450396, job linux-x64-soak, ctest --parallel 4). Test took
7139 s of wall, and its entries sum to 28390 lane-s:

| entries | count | lane-s |
|---|---|---|
| triples | 16 | 13077 |
| other combo | 122 | 8595 |
| outside combo | 107 | 6718 |

A triple shard there averages 817 s. Here the base shard took 790 s and 825 s, four at once, so this machine runs at the
CI runner's speed.

**A/B on this machine** (predicted 2.6× to 3.4×): triple shards 3 and 11, the base tree against the judged tree, four
processes at once.

| | shard 3 | shard 11 |
|---|---|---|
| base | 825 s | 790 s |
| judged | 2088 s | 1863 s |
| factor | 2.53× | 2.36× |

The prediction missed low. The judged pair ran its last 18 minutes with the machine to itself, so the factor is if
anything understated. 54 % of rows took copies. The judged shard 3 failed on the bound fault above. Shard 11 passed.

**Reckoning from that one measured point.** Copies cost about 0.67 of a nominal play each, against the measured 2.45
mean. The factor is 1 + (k − 1) · f · 0.67, where k is the number of copies and f is the share of rows taken as near.
The minutes below apply that factor to every combo entry, which is an upper bound since some take no copies. They add
the new references, and leave the outside entries as they are. Today Test is 118 min of wall.

| near at | share of rows | 5 copies | 3 copies | 5 copies, triples over 2 nights |
|---|---|---|---|---|
| 0.70 | 54 % | 261 min | 196 min | 194 min |
| 0.75 | 37 % | 220 min | 175 min | 166 min |
| **0.80** | **25 %** | **191 min** | 161 min | 145 min |
| 0.85 | 16 % | 169 min | 150 min | 130 min |
| 0.90 | 11 % | 157 min | 144 min | 122 min |

The job adds about 10 minutes beyond Test: the build and the shell's nightly entries.

**At 0.70 with 5 copies it does not fit with room.** 261 + 10 min is about 4 h 31 of the 5 h limit.

## Near at 0.80, five copies, every night, every row against every switch off (ruled)

The table's minutes include the new references, about 12 minutes; without them, Test is about 179 min.

**About 3 h 09 of the 5 h** without the new references (179 + 10 min; 3 h 21 with them), with room for about 50 min of growth under the 4 h target.

What each alternative loses:

- **The threshold.** A row whose nominal draw is under the threshold takes no copies. If its median is over its bound,
  that is a false pass. At 0.80 that needs a draw 20 % under the row's median. The widest copies measured on one row
  (the mild six's cut: 2.66 to 3.08 about 2.75) run 3 % under to 12 % over it, so I reckon this is rare. Failures are
  always copied, so no false failure is added.
  - Nominal draws under 0.80 are not followed up, so a slow drift goes unseen until it crosses 0.80.
  - The near band still prints the rows within a tenth.
- **Three copies.** The vote is 2 of 3. One unlucky draw on top of the nominal fails a row whose median passes. The
  evidence rule (no single draw is evidence) is met only barely.
- **The triples over two nights.** Each triple is seen every other night, so a regression there is found up to a day
  later. The tree a night proves no longer holds the whole program.

## The two routes for a hidden field (from X-060)

- **The predictor route:** predictCurve writes every spec field from the build's values (host/src/Predict.cpp:145-154),
  so a hidden field stated in a build reaches its engine.
- **The dyno route:** save and load keep no hidden field (host/src/Build.cpp:195-200), so a hidden field does not
  survive a saved build.

The X-060 cases count the engines that held their valves (`exhaust.valveHeld`): 0 of 153 as it ships, and 153 of 153 on
item 17's pair. That shows which route each case took.

**X-060 holds a measured rate and nothing more.** As it ships it reads at most 36 of 153 nudges. The bound is the mean
plus 3 sd of 15 copies. On item 17's pair it reads at most 33 of 153.

## Still to run on the patch as ruled (bis/judge-A80.diff with its records)

0. The records count: all 138 entries on jw, started 17:08:36. Then each red row measured at 40 copies and filed.
1. Proof (i), the next run's tree: all green expected.
2. Proof (ii), the pair's tree ba279ff6: the coin rows pass and the dual's DC still fails.
3. Proof (iii), G's refiled wall-switch (e8a9d9a4): green expected.
4. The planted-click break.
   - On the patch without the new references, both judgements caught it: the old one at 3.37 of 2.38, the new one in 5
     of 5 copies.
   - With every cell's reference, it passed (above).

Each proof's hours will be stated when it ends.
