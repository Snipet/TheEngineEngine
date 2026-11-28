# X-068: the judge's like-for-like bound (design note and measurement; nothing ruled, nothing in tests/)

The lead's ask of 28 Nov. Measured by the steward on a scratch tree with the hidden case `[.x068]`
(docs/handoffs/patches/x068-variant.patch and x068-variant.md, reviewed by X at 18:13). Every figure below is from the
nominal 293.15 K draw: it NOMINATES and does not judge (docs/testing.md). A row that moves is read on 17 copies before
anything is called tightened.

## 1. Who wrote it

X's session wrote it, in ce2e61d1, 97a7f92e, 72684d9b, b70bac3f and 5f9d7431. X says that no note kept the reference
whole-run on purpose. Part B made the case per event, and the bound (Combo.cpp :944-967, :1108) stayed twice the
reference's whole-run `stepExcess`.

## 2. The bound, stated like for like

The case's window at event E is judged against twice the LOWEST, over the reference's five copies (`kBoundNudges`), of
the reference's own excess at E. "At E" can be read in two ways:

- **By name (a):** each copy's WORST window at the event of the same name. The reference is judged into windows by the
  same `judge()`.
  - It sees: a case that is worse at a shift or a cut than the reference is at that shift or cut, even where the
    reference's whole-run worst step sat elsewhere.
  - It is blind to: an event the reference lacks, which falls back to the old bound. It also cannot see a case event
    held at another time from the reference's ("name-time": first windows more than 0.3 s apart).
  - It is looser where an event has many windows, since a copy's worst of about forty limiter windows is high.
- **By time (t):** the reference's worst step-profile sample within this window's own span.
  - It sees: a case that is worse than the reference was at the same moment of the run.
  - It is blind to: where the case and the reference do different things at the same moment. A case on its limiter
    while the reference is not is held against a quiet stretch of the reference, so t is tight on the tour's limiter
    (below).
- **The same listener (b, tb):** as (a) or (t), with the reference keeping `sound.model` on where the row's set holds
  it. It removes the listener's own share of the excess, so it cannot see a fault the listener makes (X-065's kind).
  Only the row `sound.model` alone keeps a model-0 reference.

## 3. Its effect on the kept soak log (run 46155625398, 73924cf3)

Measured on checkout 55fc0ecc (sim tree 22314cde, content tree d17e3b18). 2189 rows were played: every tour, pull,
launch and cold row. That is 95 976 windows, run in four shards from 18:17:04 to 19:05:54 UTC, all four with rc 0.

**Scope.**
- The log's 43 lines over their bound are 42 distinct rows, because 20 rows are printed twice. 40 of them are in scope.
  The two out of scope are the flip rows, exhaust.model and engine.wallHeat on the turbo six.
- Its 167 lines at or over 0.85 of their bound are 164 rows; 157 of them are in scope.
- The variant's old bound reproduces the log exactly: 40 over, no row differs.

| bound | over | of the 40 over today: still over | of the 157 at or over 0.85: still over / still at or over 0.85 | newly over (not over today) | over today, now under |
|---|---|---|---|---|---|
| old (today) | 40 | 40 | 40 / 157 | 0 | 0 |
| (a) per event, by name | 109 | 29 | 58 / 109 | 80 | 11 |
| (b) (a), same listener | 118 | 30 | 65 / 111 | 88 | 10 |
| (t) per event, by time | 226 | 37 | 85 / 149 | 189 | 3 |
| (tb) (t), same listener | 252 | 36 | 89 / 149 | 216 | 4 |

**It does not only loosen.** It moves both ways under every reading:
- (a) loosens 78 488 windows and tightens 15 805, but its over count still rises from 40 to 109.
- (t) tightens 82 570 windows and loosens 8 772.

**Where the newly over rows fall.** docs/handoffs/patches/x068-newly-over.txt lists every row with its worst window.
- **(a): 80 rows,** 65 pulls and 15 tours, almost all at shifts and lifts: shift 2-3 34, lift 13, cut 11, shift 3-2 10.
  The median is 1.07 of the bound, and 28 rows are within 1.05.
- **(t): 189 rows,** 109 tours and 80 pulls, led by the tour's limiter (104).
  - 30 of them carry name-time at their worst window, and 5 fall back to the old bound.
  - So most of (t)'s growth is its blind spot above, not evidence.

**The rows that go under.**
- **(a): 11 rows go under.** They include the four X-065b rows on the turbo six's tour, which read 1.01 to 1.07 today:
  - engine.custom+exhaust.model+sound.model 0.75;
  - engine.wallHeat+sound.model+voices.model 0.77;
  - fuel.model+ecu.model+sound.model 0.83;
  - intake.model+exhaust.model+sound.model 0.83.

  X-065a's rotary as built also goes under (1.11 to 0.97). So it is the per-event reference, not the listener, that
  takes X-065b under.
- **(t): the same four X-065b rows stay over** (1.02 to 1.24), and so does the rotary (1.14).

## 4. Proof it still bites

**On 62a6a7fd's tree: its sim AND its content** (TEE_SIM_DIR and TEE_CONTENT_DIR, run 19:10:55 to 19:12:41 UTC). The
harness and the judge are this checkout's.

| row | old | (a) | (b) | (t) | (tb) |
|---|---|---|---|---|---|
| X-015 pull: custom+valve+boost+exhaust / large diesel | 6.58 / 3.19 (2.06x, shift 1-2) | 6.58 / 2.37 (2.78x) | 2.78x | 2.78x | 2.78x |
| X-015 tour | 13.33 / 3.08 (4.33x, limiter, name-time) | 13.33 / 2.45 (5.44x) | 5.44x | 13.33 / 3.12 (4.27x) | 4.27x |
| X-014: straight-six-twin-turbo-30 / tour as built | 8.84 / 3.57 (2.48x, the rest) | 8.84 / 2.47 (3.58x) | 3.58x | 2.48x | 2.48x |

- All three still fail under every bound.
- The figures are not the recorded 7.33 / 3.19, 4.07 / 3.64 and 7.77 / 4.60: today's judge and harness read them
  differently from 25 Nov's.
- **On 62a6a7fd's sim alone, with today's content, they do NOT reproduce.** The pull reads 2.47 against 3.19 and the
  tour 4.49 against 3.08. X-014 reads 3.63 against 3.45, and under (a) it reads 1.64x.
  - content/builds/combo/large-diesel.json and the straight-six's parts changed after 62a6a7fd.
  - So "their old tree" has to mean the sim and the content together.

**The diesel's trains on this checkout** (X-033 to X-035; run 19:07:59 to 19:09:55 UTC) pass under every bound:

| row | old | (a) | (b) | (t) | (tb) |
|---|---|---|---|---|---|
| engine.custom+boost.model / pull | 0.53 | 0.68 | 0.68 | 0.68 | 0.68 |
| all / pull | 0.47 | 0.64 | 0.65 | 0.63 | 0.65 |
| engine.custom / pull | 0.53 | 0.64 | 0.64 | 0.64 | 0.64 |

The highest is 0.68 of its bound (shift 1-2, bound 2.37 against today's 3.19).

## 5. Against the predictions (17:55:18 UTC, written before any code)

| prediction | result | |
|---|---|---|
| 3(a): of the 43 over, 20 to 35 stay over | 29 of 40 in scope | right |
| 3(a): of the 167, 60 to 120 stay at or over 0.85 | 109 of 157 | right |
| 3(a): 10 to 40 not over today go over | 80 | wrong, twice the top |
| 3(a): it both tightens and loosens | yes | right |
| 3(b): the sound rows mostly loosen; X-065b goes under | under in (b), but already in (a) | right, for the wrong cause |
| 3(b): the over count drops a further 5 to 15 | rises by 9 (109 to 118) | wrong |
| 4: X-015 and X-014 still fail | yes, on the sim and content of 62a6a7fd | right |
| 4: X-015's tour margin 5 to 25 % | 4.27x to 5.44x | wrong |
| 4: the diesel's trains pass | yes | right |
| 4: one within 15 % of a tightened bound | the highest is 0.68 | wrong |

## What this does not decide

- The counts above are one nominal draw per row. "Moved" needs 17 copies on the rows near 1.0:
  - 28 of (a)'s 80 new rows are within 1.05;
  - 63 of (t)'s 189 are.
- (t)'s limiter growth is mostly its name-against-time blind spot.
- (a) and (t) disagree on X-065b. Which reading the judge should take is the lead's ruling, with X.

## 6. After the ruling: the 17 nudges against the restated bound (28 Nov, 19:17 to 20:00:51 UTC)

The lead ruled (a), per event by name. The bound used here is the steward's variant, not X's code, which equals it to the
digit on the six proof rows (X, 19:42). An event the reference lacks is bounded by time, and the whole-run bound is used
where neither exists. The reference is five copies at kBoundNudges; the case is played at 17 nudges, 293.15 ±0.15 K.

- **Tree:** checkout 55fc0ecc (sim tree 22314cde).
- **Rows:** 120, made up of the 29 that stay over, the 80 that go over and the 11 that leave. Every row has 17 copies.
- **Faithfulness:** each dT 0 copy reproduces the nominal read.
- **"all" rows:** the variant reads "all" as every switch. X's `[.boundproof]` read it as no switches until X's fix.
- **The classes (the lead's rule):**
  - over in 3 or more of 17, or the median over the bound: a finding's row;
  - 1 or 2 of 17 with the median under: a sometimes row;
  - 0 of 17, for a row in Known.h today: it leaves.
- **A row's family** is the event of its worst window over the bound, taken most often across the copies. For a row at
  0 of 17, it is the worst window's event.

| group | finding | sometimes | 0 of 17 |
|---|---|---|---|
| the 29 that stay over | 20 | 9 | 0 |
| the 80 new | 55 | 25 | 0 |
| the 11 that leave | 3 | 1 | 7 |

**The leaving rows.**
- The 7 at 0 of 17 are all in Known.h today:
  - X-065b's four, already withdrawn;
  - all / small four / pull;
  - the supercharged V8 62 as built / tour;
  - engine.wallHeat+ecu.model+car.model / turbo six / tour.
- 3 of the 11 that leave by the nominal draw are findings at 17 copies:
  - the rotary as built / tour, 4 of 17 (X-065a);
  - intake+exhaust+ecu / turbo six / pull, 9 of 17, median 1.01;
  - valve+exhaust+ecu / turbo six / pull, 3 of 17.

**Windows not bounded by name** (the case has an event the reference lacks; X's store-v2 point):
- 36 rows have such windows, and 7 of those rows have one over its bound.
- The flat-plane V8 as built / pull has 1105 of them (its limiter), 42 over, and reads 17 of 17.

**Against the prediction (19:16:41 UTC):**
- Right:
  - X-065b at 0 of 17;
  - the rotary at 4 of 17;
  - 55 findings among the 80 new, against 40 to 60;
  - 25 sometimes among the 80 new, against 15 to 30;
  - 7 of the 11 at 0 of 17, against 7 to 11;
  - shifts on pulls lead (51 of 82 findings);
  - a run time of 41 min, against 30 to 45.
- Wrong:
  - the 29 that stay over give 20 findings, against 24 to 29, and 9 sometimes rows, against 0 to 5;
  - none of the 80 new reads 0 of 17, against 5 to 15.

| build | scenario | family | finding | sometimes | 0 of 17 | rates (over of 17) |
|---|---|---|---|---|---|---|
| flat-plane-v8-39-twin-turbo | pull | limiter | 1 | 0 | 0 | 17 |
| inline-five-turbo-rally | tour | limiter | 1 | 0 | 0 | 15 |
| large-diesel | tour | cut | 0 | 1 | 0 | 1 |
| rotary-twin-na-side-port | tour | limiter | 1 | 0 | 0 | 4 |
| small-four | pull | downshift | 1 | 0 | 0 | 12 |
| small-four | pull | upshift | 2 | 3 | 1 | 13, 13, 2, 1, 1, 0 |
| small-four | tour | cut | 1 | 0 | 0 | 3 |
| small-four | tour | lift | 0 | 1 | 0 | 1 |
| supercharged-v8-62 | tour | limiter | 0 | 0 | 1 | 0 |
| turbo-six | pull | downshift | 0 | 3 | 0 | 1, 1, 1 |
| turbo-six | pull | start | 2 | 0 | 0 | 7, 3 |
| turbo-six | pull | upshift | 5 | 6 | 0 | 9, 8, 7, 4, 3, 2, 1, 1, 1, 1, 1 |
| turbo-six | tour | cut | 0 | 0 | 1 | 0 |
| turbo-six | tour | limiter | 0 | 0 | 2 | 0, 0 |
| turbo-six | tour | start | 1 | 0 | 0 | 13 |
| turbo-six | tour | the rest | 1 | 1 | 2 | 3, 1, 0, 0 |
| turbo-six-mild | pull | downshift | 7 | 0 | 0 | 11, 10, 9, 9, 9, 9, 5 |
| turbo-six-mild | pull | lift | 8 | 0 | 0 | 15, 11, 8, 8, 8, 7, 6, 5 |
| turbo-six-mild | pull | start | 0 | 1 | 0 | 2 |
| turbo-six-mild | pull | upshift | 4 | 1 | 0 | 13, 13, 8, 8, 1 |
| turbo-six-mild | tour | cut | 4 | 1 | 0 | 7, 6, 4, 4, 1 |
| turbo-v8-dual | pull | downshift | 1 | 0 | 0 | 9 |
| turbo-v8-dual | pull | limiter | 2 | 0 | 0 | 16, 10 |
| turbo-v8-dual | pull | upshift | 17 | 3 | 0 | 12, 11, 10, 9, 8, 8, 8, 7, 5, 4, 4, 4, 4, 3, 3, 3, 3, 2, 2, 1 |
| turbo-v8-dual | tour | cut | 1 | 0 | 0 | 4 |
| turbo-v8-dual | tour | the rest | 2 | 0 | 0 | 4, 3 |
| v8 | pull | downshift | 6 | 0 | 0 | 13, 11, 10, 10, 9, 6 |
| v8 | pull | lift | 2 | 5 | 0 | 4, 3, 2, 1, 1, 1, 1 |
| v8 | pull | upshift | 8 | 6 | 0 | 14, 9, 5, 5, 4, 4, 4, 3, 2, 2, 1, 1, 1, 1 |
| v8 | tour | cut | 0 | 3 | 0 | 1, 1, 1 |

| family | finding | sometimes | 0 of 17 |
|---|---|---|---|
| cut | 6 | 5 | 1 |
| downshift | 15 | 3 | 0 |
| lift | 10 | 6 | 0 |
| limiter | 5 | 0 | 3 |
| start | 3 | 1 | 0 |
| the rest | 3 | 1 | 2 |
| upshift | 36 | 19 | 1 |

**Every row** (row | group | over of 17 | median | nominal | class | family | windows not bounded by name, over):

- as built|flat-plane-v8-39-twin-turbo|pull | stay | 17 | 1.30 | 1.36 | finding | limiter | 1105, 42
- as built|inline-five-turbo-rally|tour | stay | 15 | 1.10 | 1.27 | finding | limiter | 0, 0
- exhaust.model+fuel.model+sound.model|large-diesel|tour | new | 1 | 0.69 | 1.01 | sometimes | cut | 0, 0
- as built|rotary-twin-na-side-port|tour | leave | 4 | 0.97 | 0.97 | finding | limiter | 0, 0
- engine.custom+fuel.model+ecu.model|small-four|pull | stay | 12 | 1.17 | 1.38 | finding | downshift | 0, 0
- engine.custom+boost.model+ecu.model|small-four|pull | stay | 13 | 1.06 | 1.09 | finding | upshift | 0, 0
- engine.custom+exhaust.model+ecu.model|small-four|pull | stay | 13 | 1.08 | 1.12 | finding | upshift | 0, 0
- engine.custom+engine.wallHeat+ecu.model|small-four|pull | stay | 2 | 0.77 | 1.43 | sometimes | upshift | 0, 0
- engine.custom+intake.model+ecu.model|small-four|pull | stay | 1 | 0.78 | 1.18 | sometimes | upshift | 0, 0
- engine.wallHeat+valve.model+ecu.model|small-four|pull | stay | 1 | 0.72 | 1.25 | sometimes | upshift | 0, 0
- all|small-four|pull | leave | 0 | 0.91 | 0.99 | 0 of 17 | upshift | 0, 0
- intake.model+fuel.model+ecu.model|small-four|tour | new | 3 | 0.78 | 1.30 | finding | cut | 0, 0
- boost.model+fuel.model+car.model|small-four|tour | new | 1 | 0.78 | 1.01 | sometimes | lift | 0, 0
- as built|supercharged-v8-62|tour | leave | 0 | 0.85 | 0.98 | 0 of 17 | limiter | 0, 0
- valve.model+boost.model|turbo-six|pull | stay | 1 | 0.87 | 1.04 | sometimes | downshift | 17, 1
- valve.model+boost.model+exhaust.model|turbo-six|pull | stay | 1 | 0.87 | 1.04 | sometimes | downshift | 17, 1
- valve.model+boost.model+voices.model|turbo-six|pull | stay | 1 | 0.87 | 1.04 | sometimes | downshift | 17, 1
- intake.model+exhaust.model+car.model|turbo-six|pull | stay | 7 | 0.75 | 1.06 | finding | start | 17, 0
- engine.custom+intake.model+exhaust.model|turbo-six|pull | stay | 3 | 0.68 | 1.01 | finding | start | 34, 0
- intake.model+exhaust.model+ecu.model|turbo-six|pull | leave | 9 | 1.01 | 0.87 | finding | upshift | 34, 0
- engine.wallHeat+exhaust.model+ecu.model|turbo-six|pull | new | 8 | 1.00 | 1.05 | finding | upshift | 0, 0
- engine.custom+exhaust.model+ecu.model|turbo-six|pull | stay | 7 | 0.92 | 1.15 | finding | upshift | 0, 0
- intake.model+boost.model+sound.model|turbo-six|pull | stay | 4 | 0.87 | 1.14 | finding | upshift | 17, 0
- valve.model+exhaust.model+ecu.model|turbo-six|pull | leave | 3 | 0.90 | 0.99 | finding | upshift | 0, 0
- valve.model+boost.model+sound.model|turbo-six|pull | stay | 2 | 0.90 | 1.23 | sometimes | upshift | 17, 1
- boost.model|turbo-six|pull | stay | 1 | 0.84 | 1.14 | sometimes | upshift | 17, 0
- boost.model+exhaust.model|turbo-six|pull | stay | 1 | 0.84 | 1.14 | sometimes | upshift | 17, 0
- boost.model+exhaust.model+voices.model|turbo-six|pull | new | 1 | 0.84 | 1.09 | sometimes | upshift | 17, 0
- boost.model+fuel.model+ecu.model|turbo-six|pull | new | 1 | 0.71 | 1.03 | sometimes | upshift | 17, 0
- boost.model+voices.model|turbo-six|pull | new | 1 | 0.84 | 1.09 | sometimes | upshift | 17, 0
- fuel.model+ecu.model+sound.model|turbo-six|tour | leave | 0 | 0.75 | 0.83 | 0 of 17 | cut | 0, 0
- engine.custom+exhaust.model+sound.model|turbo-six|tour | leave | 0 | 0.70 | 0.75 | 0 of 17 | limiter | 0, 0
- engine.wallHeat+sound.model+voices.model|turbo-six|tour | leave | 0 | 0.72 | 0.77 | 0 of 17 | limiter | 0, 0
- intake.model+exhaust.model+car.model|turbo-six|tour | stay | 13 | 1.14 | 1.19 | finding | start | 0, 0
- exhaust.model+ecu.model+sound.model|turbo-six|tour | new | 3 | 0.74 | 1.04 | finding | the rest | 0, 0
- intake.model+exhaust.model+voices.model|turbo-six|tour | leave | 1 | 0.85 | 0.94 | sometimes | the rest | 0, 0
- intake.model+exhaust.model+sound.model|turbo-six|tour | leave | 0 | 0.80 | 0.83 | 0 of 17 | the rest | 0, 0
- engine.wallHeat+ecu.model+car.model|turbo-six|tour | leave | 0 | 0.70 | 0.81 | 0 of 17 | the rest | 0, 0
- boost.model+fuel.model+ecu.model|turbo-six-mild|pull | new | 11 | 1.18 | 1.02 | finding | downshift | 0, 0
- boost.model+fuel.model+sound.model|turbo-six-mild|pull | stay | 10 | 1.09 | 1.23 | finding | downshift | 0, 0
- engine.wallHeat+boost.model+exhaust.model|turbo-six-mild|pull | new | 9 | 1.01 | 1.01 | finding | downshift | 0, 0
- engine.wallHeat+boost.model+voices.model|turbo-six-mild|pull | new | 9 | 1.02 | 1.02 | finding | downshift | 0, 0
- engine.wallHeat+valve.model+boost.model|turbo-six-mild|pull | new | 9 | 1.01 | 1.11 | finding | downshift | 0, 0
- valve.model+boost.model+sound.model|turbo-six-mild|pull | new | 9 | 1.01 | 1.04 | finding | downshift | 0, 0
- engine.custom+boost.model+fuel.model|turbo-six-mild|pull | new | 5 | 0.99 | 1.05 | finding | downshift | 0, 0
- engine.wallHeat+boost.model+ecu.model|turbo-six-mild|pull | new | 15 | 1.20 | 1.23 | finding | lift | 0, 0
- boost.model+ecu.model+sound.model|turbo-six-mild|pull | new | 11 | 1.06 | 1.16 | finding | lift | 0, 0
- boost.model+ecu.model+voices.model|turbo-six-mild|pull | stay | 8 | 0.92 | 1.20 | finding | lift | 0, 0
- boost.model+exhaust.model+ecu.model|turbo-six-mild|pull | stay | 8 | 0.92 | 1.20 | finding | lift | 0, 0
- engine.custom+boost.model+sound.model|turbo-six-mild|pull | new | 8 | 1.00 | 1.23 | finding | lift | 0, 0
- engine.custom+boost.model+voices.model|turbo-six-mild|pull | new | 7 | 0.95 | 1.18 | finding | lift | 0, 0
- valve.model+boost.model+ecu.model|turbo-six-mild|pull | stay | 6 | 0.96 | 1.11 | finding | lift | 0, 0
- engine.custom+boost.model+exhaust.model|turbo-six-mild|pull | new | 5 | 0.97 | 1.17 | finding | lift | 0, 0
- engine.custom+exhaust.model+car.model|turbo-six-mild|pull | new | 2 | 0.70 | 1.01 | sometimes | start | 0, 0
- boost.model+exhaust.model+sound.model|turbo-six-mild|pull | stay | 13 | 1.06 | 1.09 | finding | upshift | 0, 0
- boost.model+sound.model+voices.model|turbo-six-mild|pull | stay | 13 | 1.07 | 1.08 | finding | upshift | 0, 0
- boost.model+exhaust.model+voices.model|turbo-six-mild|pull | stay | 8 | 1.00 | 1.26 | finding | upshift | 0, 0
- intake.model+boost.model+fuel.model|turbo-six-mild|pull | stay | 8 | 0.99 | 1.44 | finding | upshift | 0, 0
- engine.wallHeat+ecu.model+voices.model|turbo-six-mild|pull | new | 1 | 0.77 | 1.01 | sometimes | upshift | 0, 0
- boost.model+car.model+sound.model|turbo-six-mild|tour | new | 7 | 0.95 | 1.06 | finding | cut | 17, 0
- engine.custom+boost.model+sound.model|turbo-six-mild|tour | new | 6 | 0.90 | 1.43 | finding | cut | 17, 0
- engine.custom+boost.model+exhaust.model|turbo-six-mild|tour | new | 4 | 0.92 | 1.06 | finding | cut | 17, 0
- engine.custom+boost.model+voices.model|turbo-six-mild|tour | new | 4 | 0.93 | 1.06 | finding | cut | 17, 0
- engine.wallHeat+car.model+voices.model|turbo-six-mild|tour | new | 1 | 0.74 | 1.01 | sometimes | cut | 0, 0
- fuel.model+ecu.model+car.model|turbo-v8-dual|pull | new | 9 | 1.02 | 1.05 | finding | downshift | 34, 8
- engine.wallHeat+car.model+sound.model|turbo-v8-dual|pull | new | 16 | 1.07 | 1.28 | finding | limiter | 34, 0
- engine.custom+car.model+sound.model|turbo-v8-dual|pull | new | 10 | 1.02 | 1.19 | finding | limiter | 34, 0
- intake.model+car.model+sound.model|turbo-v8-dual|pull | new | 12 | 1.04 | 1.02 | finding | upshift | 34, 0
- car.model+sound.model+voices.model|turbo-v8-dual|pull | new | 11 | 1.07 | 1.16 | finding | upshift | 34, 0
- engine.custom+engine.wallHeat+car.model|turbo-v8-dual|pull | new | 10 | 1.02 | 1.26 | finding | upshift | 34, 0
- engine.custom+fuel.model+car.model|turbo-v8-dual|pull | new | 9 | 1.01 | 1.02 | finding | upshift | 34, 0
- ecu.model+car.model+voices.model|turbo-v8-dual|pull | new | 8 | 1.00 | 1.05 | finding | upshift | 34, 0
- engine.custom+ecu.model+car.model|turbo-v8-dual|pull | new | 8 | 1.00 | 1.03 | finding | upshift | 34, 0
- engine.wallHeat+exhaust.model+ecu.model|turbo-v8-dual|pull | new | 8 | 0.99 | 1.04 | finding | upshift | 0, 0
- engine.wallHeat+car.model+voices.model|turbo-v8-dual|pull | new | 7 | 0.98 | 1.17 | finding | upshift | 34, 0
- exhaust.model+fuel.model+ecu.model|turbo-v8-dual|pull | new | 5 | 0.94 | 1.01 | finding | upshift | 0, 0
- boost.model+fuel.model+car.model|turbo-v8-dual|pull | new | 4 | 0.84 | 1.12 | finding | upshift | 34, 0
- boost.model+fuel.model+ecu.model|turbo-v8-dual|pull | new | 4 | 0.96 | 1.01 | finding | upshift | 17, 0
- engine.custom+boost.model+ecu.model|turbo-v8-dual|pull | new | 4 | 0.97 | 1.02 | finding | upshift | 17, 0
- valve.model+ecu.model+voices.model|turbo-v8-dual|pull | new | 4 | 0.83 | 1.06 | finding | upshift | 0, 0
- all|turbo-v8-dual|pull | new | 3 | 0.93 | 1.11 | finding | upshift | 34, 0
- engine.custom+engine.wallHeat+fuel.model|turbo-v8-dual|pull | new | 3 | 0.87 | 1.23 | finding | upshift | 0, 0
- engine.custom+fuel.model+voices.model|turbo-v8-dual|pull | new | 3 | 0.86 | 1.24 | finding | upshift | 0, 0
- engine.wallHeat+exhaust.model+voices.model|turbo-v8-dual|pull | new | 3 | 0.87 | 1.02 | finding | upshift | 0, 0
- engine.custom+ecu.model+sound.model|turbo-v8-dual|pull | new | 2 | 0.79 | 1.00 | sometimes | upshift | 0, 0
- intake.model+exhaust.model+car.model|turbo-v8-dual|pull | new | 2 | 0.89 | 1.10 | sometimes | upshift | 34, 0
- engine.custom+engine.wallHeat+ecu.model|turbo-v8-dual|pull | new | 1 | 0.83 | 1.38 | sometimes | upshift | 0, 0
- valve.model+fuel.model+ecu.model|turbo-v8-dual|tour | new | 4 | 0.86 | 1.51 | finding | cut | 0, 0
- engine.custom+fuel.model+car.model|turbo-v8-dual|tour | new | 4 | 0.88 | 1.03 | finding | the rest | 17, 0
- engine.custom+exhaust.model+fuel.model|turbo-v8-dual|tour | new | 3 | 0.83 | 1.18 | finding | the rest | 0, 0
- engine.custom+fuel.model+ecu.model|v8|pull | new | 13 | 1.06 | 1.15 | finding | downshift | 0, 0
- intake.model+fuel.model+ecu.model|v8|pull | new | 11 | 1.13 | 1.05 | finding | downshift | 0, 0
- engine.wallHeat+fuel.model+ecu.model|v8|pull | new | 10 | 1.01 | 1.13 | finding | downshift | 0, 0
- fuel.model+ecu.model+voices.model|v8|pull | new | 10 | 1.01 | 1.13 | finding | downshift | 0, 0
- fuel.model+ecu.model+sound.model|v8|pull | new | 9 | 1.01 | 1.08 | finding | downshift | 0, 0
- exhaust.model+fuel.model+car.model|v8|pull | new | 6 | 0.86 | 1.14 | finding | downshift | 238, 2
- engine.wallHeat+boost.model+ecu.model|v8|pull | new | 4 | 0.93 | 1.04 | finding | lift | 0, 0
- valve.model+boost.model+fuel.model|v8|pull | new | 3 | 0.80 | 1.03 | finding | lift | 0, 0
- engine.custom+exhaust.model+fuel.model|v8|pull | new | 2 | 0.77 | 1.06 | sometimes | lift | 0, 0
- boost.model+exhaust.model+fuel.model|v8|pull | new | 1 | 0.84 | 1.15 | sometimes | lift | 0, 0
- boost.model+fuel.model+voices.model|v8|pull | new | 1 | 0.85 | 1.15 | sometimes | lift | 0, 0
- engine.custom+valve.model+intake.model|v8|pull | new | 1 | 0.73 | 1.06 | sometimes | lift | 0, 0
- engine.wallHeat+boost.model+fuel.model|v8|pull | new | 1 | 0.84 | 1.15 | sometimes | lift | 0, 0
- valve.model+fuel.model+ecu.model|v8|pull | new | 14 | 1.23 | 1.08 | finding | upshift | 17, 0
- engine.wallHeat+valve.model+ecu.model|v8|pull | stay | 9 | 1.01 | 1.22 | finding | upshift | 0, 0
- engine.custom+valve.model+ecu.model|v8|pull | stay | 5 | 0.94 | 1.38 | finding | upshift | 0, 0
- valve.model+ecu.model+voices.model|v8|pull | new | 5 | 0.90 | 1.04 | finding | upshift | 0, 0
- ecu.model+sound.model+voices.model|v8|pull | new | 4 | 0.86 | 1.08 | finding | upshift | 0, 0
- intake.model+ecu.model+voices.model|v8|pull | new | 4 | 0.91 | 1.07 | finding | upshift | 0, 0
- valve.model+exhaust.model+ecu.model|v8|pull | new | 4 | 0.91 | 1.08 | finding | upshift | 0, 0
- valve.model+intake.model+ecu.model|v8|pull | new | 3 | 0.80 | 1.10 | finding | upshift | 0, 0
- boost.model+ecu.model+sound.model|v8|pull | new | 2 | 0.85 | 1.05 | sometimes | upshift | 0, 0
- engine.wallHeat+ecu.model+voices.model|v8|pull | new | 2 | 0.84 | 1.23 | sometimes | upshift | 0, 0
- boost.model+ecu.model+voices.model|v8|pull | new | 1 | 0.87 | 1.07 | sometimes | upshift | 0, 0
- boost.model+exhaust.model+ecu.model|v8|pull | new | 1 | 0.87 | 1.07 | sometimes | upshift | 0, 0
- engine.custom+engine.wallHeat+ecu.model|v8|pull | new | 1 | 0.81 | 1.06 | sometimes | upshift | 0, 0
- engine.wallHeat+exhaust.model+voices.model|v8|pull | new | 1 | 0.85 | 1.03 | sometimes | upshift | 0, 0
- engine.wallHeat+fuel.model+ecu.model|v8|tour | new | 1 | 0.75 | 1.10 | sometimes | cut | 0, 0
- fuel.model+ecu.model|v8|tour | new | 1 | 0.75 | 1.10 | sometimes | cut | 0, 0
- fuel.model+ecu.model+voices.model|v8|tour | new | 1 | 0.75 | 1.10 | sometimes | cut | 0, 0
