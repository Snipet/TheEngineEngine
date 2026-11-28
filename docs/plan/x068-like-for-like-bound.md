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

## 7. The proposed row-by-row mapping (for the lead to read before X writes Known.h)

The lead's rules (28 Nov 20:02), applied by the steward. Nothing here is in Known.h. The numbers NEW-A to NEW-G are
placeholders; the lead gives the numbers, from X-069.

**First, a correction to section 6: the shift-cut ruling.**
- 11 of the 29 rows that stay over have no Known.h number. They read "ok (known findings only)" in the soak because of
  the lead's shift-cut ruling: report() accepts "click-shift-cut" (a step of at most 42 inside an upshift's cut) for a
  set with ecu.model and without fuel.model (Report.cpp, shiftCutRuled).
- Section 6 counted every window over its bound, whatever its check.
- The variant now copies the judge's own shift-cut test. The 35 rows with ecu.model, without fuel.model and over at an
  upshift were rerun at 17 nudges (20:06:28 to 20:20:00 UTC). Their over counts before acceptance equal section 6's.
- Once the windows the ruling accepts are taken out, 22 of the 35 read 0 of 17. That includes 6 of the 11 rows that
  stay over, and those 6 are consistent with today's soak.
- **The classes after the ruling** (120 rows):

  | group | finding | sometimes | 0 of 17 |
  |---|---|---|---|
  | the 29 that stay | 15 | 8 | 6 |
  | the 80 new | 46 | 19 | 15 |
  | the 11 that leave | 1 | 2 | 8 |
  | all | 62 | 29 | 29 |

- **Prediction (20:05:49 UTC):**
  - all 11 stay rows' upshift over windows are shift cuts: right;
  - at least 18 of the other 24 have every upshift over window at the cut: right, 22 of 24;
  - the mild six's boost+ecu lifts and downshifts are not shift cuts and keep their numbers: right.
  - The two exceptions both hold car.model: ecu+car+voices and custom+ecu+car on the turbo-v8-dual's pull.

**Rules as applied:**
- A row is numbered once per event family it is over in, because Known.h matches per event. "Copies over in it" is that
  family's own rate.
- Where rule 2 leaves two, the steward proposes X-031 for a downshift on the V8's pull with fuel.model+ecu.model, since
  X-031's words name the V8's downshift. Every other "two fit" is left for the lead.
- The column "already matched today by" is Known.h's own matcher on the row and the event, check "click".
  - X-031 (+fuel+ecu / v8 / pull, no event field) and one X-048 row (wallHeat+valve+boost / mild six / pull, no event
    field) already match every event of their rows.
  - X-030's "+fuel+ecu" entry carries the check "click-shift-cut", so it applies only where the window is at an
    upshift's cut.

**The proposed new numbers** (rule 3; one a family):

| placeholder | family | entries | rows | owner from the switches |
|---|---|---|---|---|
| NEW-A | the lift (27 on the pull: the mild six's boost rows, the V8's; 1 tour row, small four, a sometimes row: folded in, or apart if the lead prefers) | 28 | 28 | the mild six's: boost.model (N2); the V8's: mostly fuel+ecu, already matched by X-031 |
| NEW-B | the start: two sometimes rows (the turbo six's start findings are X-043, rule 1) | 2 | 2 | not read |
| NEW-C | the rest | 8 | 8 | not read |
| NEW-D | a downshift with neither boost.model nor ecu.model: exhaust+fuel+car / v8 / pull | 1 | 1 | car.model |
| NEW-E | an upshift with neither boost.model nor ecu.model: 10 of 12 hold car.model on the turbo-v8-dual's pull | 12 | 12 | car.model (the steward) |
| NEW-F | a cut without ecu.model: the mild six's tour with boost.model (4 findings), 2 sometimes rows | 6 | 6 | boost.model (N2) |
| NEW-G | the limiter without ecu.model: 7 of 8 hold car.model on the turbo-v8-dual's pull | 8 | 8 | car.model (the steward) |

That makes 7 new numbers, or 8 with the tour's lift apart.

**Rule 4: the rows whose over windows are not bounded by name.** These are not proved by the like-for-like bound.

| row | family | over windows not by name (copies) |
|---|---|---|
| as built / flat-plane-v8-39-twin-turbo / pull | limiter | 42 |
| fuel+ecu+car / turbo-v8-dual / pull | downshift | 8 |
| exhaust+fuel+car / v8 / pull | limiter | 2 |
| valve+boost / turbo-six / pull | downshift | 1 |
| valve+boost+exhaust / turbo-six / pull | downshift | 1 |
| valve+boost+sound / turbo-six / pull | downshift | 1 |
| valve+boost+voices / turbo-six / pull | downshift | 1 |

The turbo six's pull reference has no "shift 3-2" (X, 20:18), so its 3-2 is judged by time.

**Every entry:**

| row | class (over of 17, median) | family | copies over in it | events | number | rule | already matched today by | windows not by name |
|---|---|---|---|---|---|---|---|---|
| as built|flat-plane-v8-39-twin-turbo|pull | finding (17, 1.30) | limiter | 16 | limiter | X-055 | rule 1 | X-055 | 42 |
| as built|flat-plane-v8-39-twin-turbo|pull | finding (17, 1.30) | upshift | 13 | shift 1-2 | X-055 | rule 1 | X-055 |  |
| as built|inline-five-turbo-rally|tour | finding (15, 1.10) | limiter | 15 | limiter | X-041 | rule 1 | X-041 |  |
| as built|inline-five-turbo-rally|tour | finding (15, 1.10) | the rest | 2 | the rest | X-041 | rule 1 | X-041 |  |
| exhaust.model+fuel.model+sound.model|large-diesel|tour | sometimes (1, 0.69) | cut | 1 | cut | NEW-F (a cut, no ecu) | rule 3 |  |  |
| as built|rotary-twin-na-side-port|tour | finding (4, 0.97) | limiter | 4 | limiter | X-065a | rule 2 | X-065a |  |
| engine.custom+fuel.model+ecu.model|small-four|pull | finding (12, 1.17) | downshift | 11 | shift 3-2 | X-044 | rule 1 | X-044 |  |
| engine.custom+fuel.model+ecu.model|small-four|pull | finding (12, 1.17) | upshift | 2 | shift 1-2, shift 2-3 | X-044 | rule 1 | X-044 |  |
| boost.model+fuel.model+car.model|small-four|tour | sometimes (1, 0.78) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| intake.model+fuel.model+ecu.model|small-four|tour | finding (3, 0.78) | cut | 2 | cut | X-044 | rule 2 |  |  |
| intake.model+fuel.model+ecu.model|small-four|tour | finding (3, 0.78) | the rest | 1 | the rest | NEW-C (the rest) | rule 3 |  |  |
| boost.model+exhaust.model+voices.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 | rule 2 |  |  |
| boost.model+exhaust.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 | rule 1 | X-048 |  |
| boost.model+fuel.model+ecu.model|turbo-six|pull | sometimes (1, 0.71) | upshift | 1 | shift 2-3 | two fit: X-048 / X-030 | rule 2 |  |  |
| boost.model+voices.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 | rule 2 |  |  |
| boost.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 | rule 1 | X-048 |  |
| engine.custom+intake.model+exhaust.model|turbo-six|pull | finding (3, 0.68) | start | 3 | start | X-043 | rule 1 | X-043 |  |
| intake.model+boost.model+sound.model|turbo-six|pull | finding (4, 0.87) | upshift | 4 | shift 2-3 | X-048 | rule 1 | X-048 |  |
| intake.model+exhaust.model+car.model|turbo-six|pull | finding (7, 0.75) | start | 7 | start | X-043 | rule 1 | X-043 |  |
| intake.model+exhaust.model+ecu.model|turbo-six|pull | sometimes (1, 0.67) | start | 1 | start | NEW-B (the start) | rule 3 |  |  |
| valve.model+boost.model+exhaust.model|turbo-six|pull | sometimes (1, 0.87) | downshift | 1 | shift 3-2 | X-048 | rule 1 | X-048 | 1 |
| valve.model+boost.model+sound.model|turbo-six|pull | sometimes (2, 0.90) | upshift | 1 | shift 2-3 | X-048 | rule 2 |  |  |
| valve.model+boost.model+sound.model|turbo-six|pull | sometimes (2, 0.90) | downshift | 1 | shift 3-2 | X-048 | rule 1 | X-048 | 1 |
| valve.model+boost.model+voices.model|turbo-six|pull | sometimes (1, 0.87) | downshift | 1 | shift 3-2 | X-048 | rule 1 | X-048 | 1 |
| valve.model+boost.model|turbo-six|pull | sometimes (1, 0.87) | downshift | 1 | shift 3-2 | X-048 | rule 1 | X-048 | 1 |
| exhaust.model+ecu.model+sound.model|turbo-six|tour | finding (3, 0.74) | the rest | 3 | the rest | NEW-C (the rest) | rule 3 |  |  |
| intake.model+exhaust.model+car.model|turbo-six|tour | finding (13, 1.14) | start | 13 | start | X-043 | rule 1 | X-043 |  |
| intake.model+exhaust.model+car.model|turbo-six|tour | finding (13, 1.14) | cut | 5 | cut | X-043 | rule 1 | X-043 |  |
| intake.model+exhaust.model+voices.model|turbo-six|tour | sometimes (1, 0.85) | the rest | 1 | the rest | NEW-C (the rest) | rule 3 |  |  |
| boost.model+ecu.model+sound.model|turbo-six-mild|pull | finding (7, 0.90) | lift | 4 | lift | NEW-A (the lift) | rule 3 |  |  |
| boost.model+ecu.model+sound.model|turbo-six-mild|pull | finding (7, 0.90) | downshift | 4 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| boost.model+ecu.model+voices.model|turbo-six-mild|pull | finding (5, 0.77) | lift | 4 | lift | NEW-A (the lift) | rule 3 |  |  |
| boost.model+ecu.model+voices.model|turbo-six-mild|pull | finding (5, 0.77) | downshift | 1 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| boost.model+exhaust.model+ecu.model|turbo-six-mild|pull | finding (5, 0.77) | lift | 4 | lift | NEW-A (the lift) | rule 3 |  |  |
| boost.model+exhaust.model+ecu.model|turbo-six-mild|pull | finding (5, 0.77) | downshift | 1 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| boost.model+exhaust.model+sound.model|turbo-six-mild|pull | finding (13, 1.06) | upshift | 11 | shift 1-2, shift 2-3 | X-048 | rule 1 for shift 2-3; uncovered: shift 1-2; rule 2 | X-048 |  |
| boost.model+exhaust.model+sound.model|turbo-six-mild|pull | finding (13, 1.06) | downshift | 6 | shift 3-2 | X-048 | rule 2 |  |  |
| boost.model+exhaust.model+sound.model|turbo-six-mild|pull | finding (13, 1.06) | the rest | 1 | the rest | NEW-C (the rest) | rule 3 |  |  |
| boost.model+exhaust.model+voices.model|turbo-six-mild|pull | finding (8, 1.00) | upshift | 6 | shift 1-2, shift 2-3 | X-048 | rule 1 for shift 2-3; uncovered: shift 1-2; rule 2 | X-048 |  |
| boost.model+exhaust.model+voices.model|turbo-six-mild|pull | finding (8, 1.00) | downshift | 3 | shift 3-2 | X-048 | rule 2 |  |  |
| boost.model+fuel.model+ecu.model|turbo-six-mild|pull | finding (11, 1.18) | downshift | 8 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| boost.model+fuel.model+ecu.model|turbo-six-mild|pull | finding (11, 1.18) | lift | 7 | lift | NEW-A (the lift) | rule 3 |  |  |
| boost.model+fuel.model+sound.model|turbo-six-mild|pull | finding (10, 1.09) | downshift | 8 | shift 3-2 | X-048 | rule 1 | X-048 |  |
| boost.model+fuel.model+sound.model|turbo-six-mild|pull | finding (10, 1.09) | upshift | 3 | shift 1-2, shift 2-3 | X-048 | rule 2 |  |  |
| boost.model+sound.model+voices.model|turbo-six-mild|pull | finding (13, 1.07) | upshift | 11 | shift 1-2, shift 2-3 | X-048 | rule 1 for shift 2-3; uncovered: shift 1-2; rule 2 | X-048 |  |
| boost.model+sound.model+voices.model|turbo-six-mild|pull | finding (13, 1.07) | downshift | 5 | shift 3-2 | X-048 | rule 2 |  |  |
| boost.model+sound.model+voices.model|turbo-six-mild|pull | finding (13, 1.07) | the rest | 1 | the rest | NEW-C (the rest) | rule 3 |  |  |
| engine.custom+boost.model+exhaust.model|turbo-six-mild|pull | finding (5, 0.97) | lift | 4 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.custom+boost.model+exhaust.model|turbo-six-mild|pull | finding (5, 0.97) | upshift | 1 | shift 1-2 | X-048 | rule 2 |  |  |
| engine.custom+boost.model+fuel.model|turbo-six-mild|pull | finding (5, 0.99) | downshift | 4 | shift 3-2 | X-048 | rule 2 |  |  |
| engine.custom+boost.model+fuel.model|turbo-six-mild|pull | finding (5, 0.99) | upshift | 1 | shift 2-3 | X-048 | rule 2 |  |  |
| engine.custom+boost.model+sound.model|turbo-six-mild|pull | finding (8, 1.00) | lift | 5 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.custom+boost.model+sound.model|turbo-six-mild|pull | finding (8, 1.00) | downshift | 4 | shift 3-2 | X-048 | rule 2 |  |  |
| engine.custom+boost.model+voices.model|turbo-six-mild|pull | finding (7, 0.95) | lift | 5 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.custom+boost.model+voices.model|turbo-six-mild|pull | finding (7, 0.95) | upshift | 2 | shift 1-2 | X-048 | rule 2 |  |  |
| engine.custom+exhaust.model+car.model|turbo-six-mild|pull | sometimes (2, 0.70) | start | 2 | start | NEW-B (the start) | rule 3 |  |  |
| engine.wallHeat+boost.model+ecu.model|turbo-six-mild|pull | finding (13, 1.19) | lift | 11 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.wallHeat+boost.model+ecu.model|turbo-six-mild|pull | finding (13, 1.19) | downshift | 9 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| engine.wallHeat+boost.model+exhaust.model|turbo-six-mild|pull | finding (9, 1.01) | downshift | 5 | shift 3-2 | X-048 | rule 2 |  |  |
| engine.wallHeat+boost.model+exhaust.model|turbo-six-mild|pull | finding (9, 1.01) | upshift | 4 | shift 1-2, shift 2-3 | X-048 | rule 2 |  |  |
| engine.wallHeat+boost.model+exhaust.model|turbo-six-mild|pull | finding (9, 1.01) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.wallHeat+boost.model+voices.model|turbo-six-mild|pull | finding (9, 1.02) | downshift | 5 | shift 3-2 | X-048 | rule 2 |  |  |
| engine.wallHeat+boost.model+voices.model|turbo-six-mild|pull | finding (9, 1.02) | upshift | 4 | shift 1-2, shift 2-3 | X-048 | rule 2 |  |  |
| engine.wallHeat+boost.model+voices.model|turbo-six-mild|pull | finding (9, 1.02) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.wallHeat+valve.model+boost.model|turbo-six-mild|pull | finding (9, 1.01) | downshift | 8 | shift 3-2 | X-048 | rule 2 | X-048 |  |
| engine.wallHeat+valve.model+boost.model|turbo-six-mild|pull | finding (9, 1.01) | upshift | 1 | shift 1-2 | X-048 | rule 2 | X-048 |  |
| engine.wallHeat+valve.model+boost.model|turbo-six-mild|pull | finding (9, 1.01) | lift | 1 | lift | NEW-A (the lift) | rule 3 | X-048 |  |
| intake.model+boost.model+fuel.model|turbo-six-mild|pull | finding (8, 0.99) | upshift | 5 | shift 1-2 | X-048 | rule 1 | X-048 |  |
| intake.model+boost.model+fuel.model|turbo-six-mild|pull | finding (8, 0.99) | downshift | 3 | shift 3-2 | X-048 | rule 2 |  |  |
| intake.model+boost.model+fuel.model|turbo-six-mild|pull | finding (8, 0.99) | the rest | 1 | the rest | NEW-C (the rest) | rule 3 |  |  |
| valve.model+boost.model+ecu.model|turbo-six-mild|pull | finding (5, 0.88) | lift | 4 | lift | NEW-A (the lift) | rule 3 |  |  |
| valve.model+boost.model+ecu.model|turbo-six-mild|pull | finding (5, 0.88) | downshift | 2 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| valve.model+boost.model+sound.model|turbo-six-mild|pull | finding (9, 1.01) | downshift | 6 | shift 3-2 | X-048 | rule 2 |  |  |
| valve.model+boost.model+sound.model|turbo-six-mild|pull | finding (9, 1.01) | upshift | 5 | shift 1-2, shift 2-3 | X-048 | rule 2 |  |  |
| boost.model+car.model+sound.model|turbo-six-mild|tour | finding (7, 0.95) | cut | 7 | cut | NEW-F (a cut, no ecu) | rule 3 |  |  |
| engine.custom+boost.model+exhaust.model|turbo-six-mild|tour | finding (4, 0.92) | cut | 4 | cut | NEW-F (a cut, no ecu) | rule 3 |  |  |
| engine.custom+boost.model+sound.model|turbo-six-mild|tour | finding (6, 0.90) | cut | 6 | cut | NEW-F (a cut, no ecu) | rule 3 |  |  |
| engine.custom+boost.model+voices.model|turbo-six-mild|tour | finding (4, 0.93) | cut | 4 | cut | NEW-F (a cut, no ecu) | rule 3 |  |  |
| engine.wallHeat+car.model+voices.model|turbo-six-mild|tour | sometimes (1, 0.74) | cut | 1 | cut | NEW-F (a cut, no ecu) | rule 3 |  |  |
| all|turbo-v8-dual|pull | finding (3, 0.93) | upshift | 3 | shift 2-3 | two fit: X-048 / X-030 | rule 2 |  |  |
| boost.model+fuel.model+car.model|turbo-v8-dual|pull | finding (4, 0.84) | upshift | 4 | shift 2-3 | X-048 | rule 2 |  |  |
| boost.model+fuel.model+ecu.model|turbo-v8-dual|pull | finding (4, 0.96) | upshift | 4 | shift 2-3 | two fit: X-048 / X-030 | rule 2 |  |  |
| car.model+sound.model+voices.model|turbo-v8-dual|pull | finding (11, 1.07) | upshift | 9 | shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| car.model+sound.model+voices.model|turbo-v8-dual|pull | finding (11, 1.07) | limiter | 3 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  |  |
| ecu.model+car.model+voices.model|turbo-v8-dual|pull | finding (8, 1.00) | upshift | 8 | shift 2-3 | X-030 | rule 2 |  |  |
| ecu.model+car.model+voices.model|turbo-v8-dual|pull | finding (8, 1.00) | limiter | 1 | limiter | X-052 | rule 2 |  |  |
| engine.custom+car.model+sound.model|turbo-v8-dual|pull | finding (10, 1.02) | limiter | 6 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  |  |
| engine.custom+car.model+sound.model|turbo-v8-dual|pull | finding (10, 1.02) | upshift | 6 | shift 1-2, shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.custom+ecu.model+car.model|turbo-v8-dual|pull | finding (3, 0.93) | upshift | 2 | shift 2-3 | X-030 | rule 2 |  |  |
| engine.custom+ecu.model+car.model|turbo-v8-dual|pull | finding (3, 0.93) | limiter | 1 | limiter | X-052 | rule 2 |  |  |
| engine.custom+engine.wallHeat+car.model|turbo-v8-dual|pull | finding (10, 1.02) | upshift | 7 | shift 1-2, shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.custom+engine.wallHeat+car.model|turbo-v8-dual|pull | finding (10, 1.02) | limiter | 5 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  |  |
| engine.custom+engine.wallHeat+fuel.model|turbo-v8-dual|pull | finding (3, 0.87) | upshift | 3 | shift 1-2, shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.custom+fuel.model+car.model|turbo-v8-dual|pull | finding (9, 1.01) | upshift | 6 | shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.custom+fuel.model+car.model|turbo-v8-dual|pull | finding (9, 1.01) | limiter | 6 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  |  |
| engine.custom+fuel.model+voices.model|turbo-v8-dual|pull | finding (3, 0.86) | upshift | 3 | shift 1-2, shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.wallHeat+car.model+sound.model|turbo-v8-dual|pull | finding (16, 1.07) | limiter | 12 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  |  |
| engine.wallHeat+car.model+sound.model|turbo-v8-dual|pull | finding (16, 1.07) | upshift | 10 | shift 1-2, shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.wallHeat+car.model+voices.model|turbo-v8-dual|pull | finding (7, 0.98) | upshift | 5 | shift 1-2, shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.wallHeat+car.model+voices.model|turbo-v8-dual|pull | finding (7, 0.98) | limiter | 3 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  |  |
| engine.wallHeat+exhaust.model+voices.model|turbo-v8-dual|pull | finding (3, 0.87) | upshift | 3 | shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| exhaust.model+fuel.model+ecu.model|turbo-v8-dual|pull | finding (5, 0.94) | upshift | 5 | shift 2-3 | X-030 | rule 2 |  |  |
| fuel.model+ecu.model+car.model|turbo-v8-dual|pull | finding (9, 1.02) | downshift | 8 | shift 3-2 | two fit: X-031 / X-044 | rule 2 |  | 8 |
| fuel.model+ecu.model+car.model|turbo-v8-dual|pull | finding (9, 1.02) | limiter | 1 | limiter | X-052 | rule 2 |  |  |
| fuel.model+ecu.model+car.model|turbo-v8-dual|pull | finding (9, 1.02) | upshift | 1 | shift 2-3 | X-030 | rule 2 |  |  |
| intake.model+car.model+sound.model|turbo-v8-dual|pull | finding (12, 1.04) | upshift | 9 | shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| intake.model+car.model+sound.model|turbo-v8-dual|pull | finding (12, 1.04) | limiter | 6 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  |  |
| intake.model+exhaust.model+car.model|turbo-v8-dual|pull | sometimes (2, 0.89) | upshift | 2 | shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.custom+exhaust.model+fuel.model|turbo-v8-dual|tour | finding (3, 0.83) | the rest | 3 | the rest | NEW-C (the rest) | rule 3 |  |  |
| engine.custom+fuel.model+car.model|turbo-v8-dual|tour | finding (4, 0.88) | the rest | 4 | the rest | NEW-C (the rest) | rule 3 |  |  |
| valve.model+fuel.model+ecu.model|turbo-v8-dual|tour | finding (4, 0.86) | cut | 4 | cut | X-044 | rule 2 |  |  |
| boost.model+ecu.model+sound.model|v8|pull | sometimes (1, 0.83) | downshift | 1 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| boost.model+exhaust.model+fuel.model|v8|pull | sometimes (1, 0.84) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| boost.model+fuel.model+voices.model|v8|pull | sometimes (1, 0.85) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| ecu.model+sound.model+voices.model|v8|pull | sometimes (1, 0.67) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.custom+exhaust.model+fuel.model|v8|pull | sometimes (2, 0.77) | lift | 2 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.custom+fuel.model+ecu.model|v8|pull | finding (13, 1.06) | downshift | 9 | shift 3-2 | X-031 | rule 2: X-031's words name the V8's downshift (X-044 also fits by family) | X-031 |  |
| engine.custom+fuel.model+ecu.model|v8|pull | finding (13, 1.06) | upshift | 6 | shift 1-2, shift 2-3 | X-030 | rule 2 | X-031 |  |
| engine.custom+valve.model+ecu.model|v8|pull | sometimes (1, 0.70) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.custom+valve.model+intake.model|v8|pull | sometimes (1, 0.73) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.wallHeat+boost.model+ecu.model|v8|pull | finding (3, 0.83) | lift | 2 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.wallHeat+boost.model+ecu.model|v8|pull | finding (3, 0.83) | downshift | 1 | shift 3-2 | two fit: X-048 / X-031 / X-044 | rule 2 |  |  |
| engine.wallHeat+boost.model+fuel.model|v8|pull | sometimes (1, 0.84) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| engine.wallHeat+exhaust.model+voices.model|v8|pull | sometimes (1, 0.85) | upshift | 1 | shift 2-3 | NEW-E (an upshift, no boost or ecu) | rule 3 |  |  |
| engine.wallHeat+fuel.model+ecu.model|v8|pull | finding (10, 1.01) | downshift | 7 | shift 3-2 | X-031 | rule 2: X-031's words name the V8's downshift (X-044 also fits by family) | X-031 |  |
| engine.wallHeat+fuel.model+ecu.model|v8|pull | finding (10, 1.01) | upshift | 4 | shift 1-2, shift 2-3 | X-030 | rule 2 | X-031 |  |
| engine.wallHeat+fuel.model+ecu.model|v8|pull | finding (10, 1.01) | lift | 2 | lift | NEW-A (the lift) | rule 3 | X-031 |  |
| engine.wallHeat+valve.model+ecu.model|v8|pull | sometimes (1, 0.72) | lift | 1 | lift | NEW-A (the lift) | rule 3 |  |  |
| exhaust.model+fuel.model+car.model|v8|pull | finding (6, 0.86) | downshift | 4 | shift 3-2 | NEW-D (a downshift, no boost or ecu) | rule 3 |  |  |
| exhaust.model+fuel.model+car.model|v8|pull | finding (6, 0.86) | limiter | 2 | limiter | NEW-G (the limiter, no ecu) | rule 3 |  | 2 |
| fuel.model+ecu.model+sound.model|v8|pull | finding (9, 1.01) | downshift | 6 | shift 3-2 | X-031 | rule 2: X-031's words name the V8's downshift (X-044 also fits by family) | X-031 |  |
| fuel.model+ecu.model+sound.model|v8|pull | finding (9, 1.01) | upshift | 3 | shift 1-2, shift 2-3 | X-030 | rule 2 | X-031 |  |
| fuel.model+ecu.model+sound.model|v8|pull | finding (9, 1.01) | lift | 1 | lift | NEW-A (the lift) | rule 3 | X-031 |  |
| fuel.model+ecu.model+voices.model|v8|pull | finding (10, 1.01) | downshift | 7 | shift 3-2 | X-031 | rule 2: X-031's words name the V8's downshift (X-044 also fits by family) | X-031 |  |
| fuel.model+ecu.model+voices.model|v8|pull | finding (10, 1.01) | upshift | 4 | shift 1-2, shift 2-3 | X-030 | rule 2 | X-031 |  |
| fuel.model+ecu.model+voices.model|v8|pull | finding (10, 1.01) | lift | 2 | lift | NEW-A (the lift) | rule 3 | X-031 |  |
| intake.model+fuel.model+ecu.model|v8|pull | finding (11, 1.13) | downshift | 9 | shift 3-2 | X-031 | rule 2: X-031's words name the V8's downshift (X-044 also fits by family) | X-031 |  |
| intake.model+fuel.model+ecu.model|v8|pull | finding (11, 1.13) | upshift | 2 | shift 2-3 | X-030 | rule 2 | X-031 |  |
| intake.model+fuel.model+ecu.model|v8|pull | finding (11, 1.13) | lift | 1 | lift | NEW-A (the lift) | rule 3 | X-031 |  |
| valve.model+boost.model+fuel.model|v8|pull | finding (3, 0.80) | lift | 3 | lift | NEW-A (the lift) | rule 3 |  |  |
| valve.model+fuel.model+ecu.model|v8|pull | finding (14, 1.23) | upshift | 10 | shift 1-2, shift 2-3 | X-030 | rule 2 | X-031 |  |
| valve.model+fuel.model+ecu.model|v8|pull | finding (14, 1.23) | downshift | 7 | shift 3-2 | X-031 | rule 2: X-031's words name the V8's downshift (X-044 also fits by family) | X-031 |  |
| valve.model+fuel.model+ecu.model|v8|pull | finding (14, 1.23) | lift | 1 | lift | NEW-A (the lift) | rule 3 | X-031 |  |
| engine.wallHeat+fuel.model+ecu.model|v8|tour | sometimes (1, 0.75) | cut | 1 | cut | X-044 | rule 2 |  |  |
| fuel.model+ecu.model+voices.model|v8|tour | sometimes (1, 0.75) | cut | 1 | cut | X-044 | rule 2 |  |  |
| fuel.model+ecu.model|v8|tour | sometimes (1, 0.75) | cut | 1 | cut | X-044 | rule 2 |  |  |

**At 0 of 17 once the shift-cut ruling's windows are taken out** (no number; a row in Known.h today leaves):

- all|small-four|pull (leave; 0 of 17 copies had an over window the ruling accepts)
- as built|supercharged-v8-62|tour (leave; 0 of 17 copies had an over window the ruling accepts)
- boost.model+ecu.model+voices.model|v8|pull (new; 1 of 17 copies had an over window the ruling accepts)
- boost.model+exhaust.model+ecu.model|v8|pull (new; 1 of 17 copies had an over window the ruling accepts)
- engine.custom+boost.model+ecu.model|small-four|pull (stay; 13 of 17 copies had an over window the ruling accepts)
- engine.custom+boost.model+ecu.model|turbo-v8-dual|pull (new; 4 of 17 copies had an over window the ruling accepts)
- engine.custom+ecu.model+sound.model|turbo-v8-dual|pull (new; 2 of 17 copies had an over window the ruling accepts)
- engine.custom+engine.wallHeat+ecu.model|small-four|pull (stay; 2 of 17 copies had an over window the ruling accepts)
- engine.custom+engine.wallHeat+ecu.model|turbo-v8-dual|pull (new; 1 of 17 copies had an over window the ruling accepts)
- engine.custom+engine.wallHeat+ecu.model|v8|pull (new; 1 of 17 copies had an over window the ruling accepts)
- engine.custom+exhaust.model+ecu.model|small-four|pull (stay; 13 of 17 copies had an over window the ruling accepts)
- engine.custom+exhaust.model+ecu.model|turbo-six|pull (stay; 7 of 17 copies had an over window the ruling accepts)
- engine.custom+exhaust.model+sound.model|turbo-six|tour (leave; 0 of 17 copies had an over window the ruling accepts)
- engine.custom+intake.model+ecu.model|small-four|pull (stay; 1 of 17 copies had an over window the ruling accepts)
- engine.wallHeat+ecu.model+car.model|turbo-six|tour (leave; 0 of 17 copies had an over window the ruling accepts)
- engine.wallHeat+ecu.model+voices.model|turbo-six-mild|pull (new; 1 of 17 copies had an over window the ruling accepts)
- engine.wallHeat+ecu.model+voices.model|v8|pull (new; 2 of 17 copies had an over window the ruling accepts)
- engine.wallHeat+exhaust.model+ecu.model|turbo-six|pull (new; 8 of 17 copies had an over window the ruling accepts)
- engine.wallHeat+exhaust.model+ecu.model|turbo-v8-dual|pull (new; 8 of 17 copies had an over window the ruling accepts)
- engine.wallHeat+sound.model+voices.model|turbo-six|tour (leave; 0 of 17 copies had an over window the ruling accepts)
- engine.wallHeat+valve.model+ecu.model|small-four|pull (stay; 1 of 17 copies had an over window the ruling accepts)
- fuel.model+ecu.model+sound.model|turbo-six|tour (leave; 0 of 17 copies had an over window the ruling accepts)
- intake.model+ecu.model+voices.model|v8|pull (new; 4 of 17 copies had an over window the ruling accepts)
- intake.model+exhaust.model+sound.model|turbo-six|tour (leave; 0 of 17 copies had an over window the ruling accepts)
- valve.model+ecu.model+voices.model|turbo-v8-dual|pull (new; 4 of 17 copies had an over window the ruling accepts)
- valve.model+ecu.model+voices.model|v8|pull (new; 5 of 17 copies had an over window the ruling accepts)
- valve.model+exhaust.model+ecu.model|turbo-six|pull (leave; 3 of 17 copies had an over window the ruling accepts)
- valve.model+exhaust.model+ecu.model|v8|pull (new; 4 of 17 copies had an over window the ruling accepts)
- valve.model+intake.model+ecu.model|v8|pull (new; 3 of 17 copies had an over window the ruling accepts)

## 8. The numbers, by the lead's rulings (28 Nov 20:23): the table X writes Known.h from

The lead accepted section 7 with these rulings:
- **Two fit:** filed under one number by a fixed order, naming the other as "two fit, not separated":
  - boost.model in the set: X-048;
  - otherwise, a downshift on the V8's pull with fuel+ecu: X-031;
  - otherwise X-044.
- **New numbers:** X-069 to X-074, by suspect where the switches name one.
- **Rule 4's rows** keep their number and say "not proved like for like".
- **Rows that an existing event-less entry already matches** are that finding's rows, and the entry is left as it is.

**Corrections to the steward's 20:22 message, from the table:**
- NEW-E's upshifts: 8 of 12 hold car.model, not 10.
- NEW-G's limiters: all 8 hold car.model, not 7.
- So X-072 is 8 upshifts, 1 downshift and 8 limiters (17 entries on 9 rows), and X-073 is 4 upshifts and no limiter.
- X-074's six rows: only 4 hold boost.model, the mild six's tour findings. The two sometimes rows do not:
  - exhaust+fuel+sound / large-diesel / tour;
  - wallHeat+car+voices / mild six / tour.

  So N2 owns only the four.

**The lift:** X-069 takes 22 rows. Of the 28 lift rows, 5 V8 rows stay X-031's, through its event-less entry
(+fuel+ecu / v8 / pull). One mild-six row stays X-048's, through its event-less entry (wallHeat+valve+boost / mild six
/ pull).

**The event-less entries that take an entry from the rules:** 12 entries on 7 new rows, 11 to X-031 and 1 to X-048.
(Commit 260b2632's message also names X-041. That is wrong: the rally five's tour is a row that stays, numbered by
rule 1.)

**"The rest", as a window:** the whole running stretch. A sample is judged there only if it lies in no other event's
window: not the start (to 2 s after the key), a flip, a shift (0.3 s either side of a gear change), a limiter
episode, an ECU cut, or a lift (0.05 s before to 0.5 s after the throttle falls through 0.1). It is the steady
running between events (Combo.cpp, events()).

**Check of X-030's entry:** X-030 covers +fuel+ecu on the pull with the check "click-shift-cut", so it holds an
upshift window only where the judge puts it at the cut. The variant measured the cut only on rows without fuel.model.
For the 4 X-030 entries below, X's binary decides click against click-shift-cut, and the words should say which.

**Correction (28 Nov, after X wrote Known.h at 153db493):**
- **Seven false notes.** The steward's "already matched today by X-048's event-less entry" was wrong on 7 entries. The
  test matched an entry's id, build and scenario but not its combination. X found three of them: shift 1-2 on
  boost+exhaust+sound, boost+exhaust+voices and boost+sound+voices on the mild six's pull.
  - The other four are:
    - intake+boost+sound / turbo-six / pull, upshift;
    - valve+boost+sound / turbo-six / pull, downshift;
    - boost+fuel+sound / mild six / pull, downshift;
    - intake+boost+fuel / mild six / pull, upshift.
  - All seven were X-048 by the rules anyway, so no number changes.
  - The 12 genuine event-less matches (X-031 ×11, X-048 ×1) stand.
  - The table below is regenerated with the matcher's own result.
- **Ties at the printed digits.** The variant compares the printed two-decimal figures, so a tie reads as under. X's
  binary compares them unrounded, and its ecu+car+voices / turbo-v8-dual / pull reads 9 of 17 against the variant's
  8, where its -0.13 K copy is 2.58 against 2.58.
  - 18 rows hold such a tie in a window the ruling does not accept. 16 are findings already.
  - The two whose class it could change:
    - engine.wallHeat+ecu.model+voices.model / v8 / pull: 0 of 17, one tie at the lift. It could be 1 of 17, a
      sometimes row.
    - engine.wallHeat+exhaust.model+voices.model / v8 / pull: 1 of 17. It could be 2, still a sometimes row.
  - X's binary decides both.

| number | entries | rows | rows: findings / sometimes |
|---|---|---|---|
| X-030 | 4 | 4 | 4 / 0 |
| X-031 | 17 | 6 | 6 / 0 |
| X-041 | 2 | 1 | 1 / 0 |
| X-043 | 4 | 3 | 3 / 0 |
| X-044 | 8 | 7 | 4 / 3 |
| X-048 | 46 | 34 | 24 / 10 |
| X-052 | 3 | 3 | 3 / 0 |
| X-055 | 2 | 1 | 1 / 0 |
| X-065a | 1 | 1 | 1 / 0 |
| X-069 | 22 | 22 | 13 / 9 |
| X-070 | 2 | 2 | 0 / 2 |
| X-071 | 8 | 8 | 7 / 1 |
| X-072 | 17 | 9 | 8 / 1 |
| X-073 | 4 | 4 | 3 / 1 |
| X-074 | 6 | 6 | 4 / 2 |

| row | class (over of 17, median) | family | copies over in it | events | number | words |
|---|---|---|---|---|---|---|
| as built|flat-plane-v8-39-twin-turbo|pull | finding (17, 1.30) | limiter | 16 | limiter | X-055 | bounded by time / by the whole run in 42 over windows: not proved like for like |
| as built|flat-plane-v8-39-twin-turbo|pull | finding (17, 1.30) | upshift | 13 | shift 1-2 | X-055 |  |
| as built|inline-five-turbo-rally|tour | finding (15, 1.10) | limiter | 15 | limiter | X-041 | already matched today by X-041's event-less entry |
| as built|inline-five-turbo-rally|tour | finding (15, 1.10) | the rest | 2 | the rest | X-041 | already matched today by X-041's event-less entry |
| exhaust.model+fuel.model+sound.model|large-diesel|tour | sometimes (1, 0.69) | cut | 1 | cut | X-074 |  |
| as built|rotary-twin-na-side-port|tour | finding (4, 0.97) | limiter | 4 | limiter | X-065a |  |
| engine.custom+fuel.model+ecu.model|small-four|pull | finding (12, 1.17) | downshift | 11 | shift 3-2 | X-044 | already matched today by X-044's event-less entry |
| engine.custom+fuel.model+ecu.model|small-four|pull | finding (12, 1.17) | upshift | 2 | shift 1-2, shift 2-3 | X-044 | already matched today by X-044's event-less entry |
| boost.model+fuel.model+car.model|small-four|tour | sometimes (1, 0.78) | lift | 1 | lift | X-069 |  |
| intake.model+fuel.model+ecu.model|small-four|tour | finding (3, 0.78) | cut | 2 | cut | X-044 |  |
| intake.model+fuel.model+ecu.model|small-four|tour | finding (3, 0.78) | the rest | 1 | the rest | X-071 |  |
| boost.model+exhaust.model+voices.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 |  |
| boost.model+exhaust.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 | already matched today by X-048's event-less entry |
| boost.model+fuel.model+ecu.model|turbo-six|pull | sometimes (1, 0.71) | upshift | 1 | shift 2-3 | X-048 | two fit, not separated: also X-030 (the steward (the ECU's shift cut)); filed X-048 (N2 (boost.model)) |
| boost.model+voices.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 |  |
| boost.model|turbo-six|pull | sometimes (1, 0.84) | upshift | 1 | shift 2-3 | X-048 | already matched today by X-048's event-less entry |
| engine.custom+intake.model+exhaust.model|turbo-six|pull | finding (3, 0.68) | start | 3 | start | X-043 | already matched today by X-043's event-less entry |
| intake.model+boost.model+sound.model|turbo-six|pull | finding (4, 0.87) | upshift | 4 | shift 2-3 | X-048 |  |
| intake.model+exhaust.model+car.model|turbo-six|pull | finding (7, 0.75) | start | 7 | start | X-043 | already matched today by X-043's event-less entry |
| intake.model+exhaust.model+ecu.model|turbo-six|pull | sometimes (1, 0.67) | start | 1 | start | X-070 |  |
| valve.model+boost.model+exhaust.model|turbo-six|pull | sometimes (1, 0.87) | downshift | 1 | shift 3-2 | X-048 | already matched today by X-048's event-less entry; bounded by time / by the whole run in 1 over windows: not proved like for like |
| valve.model+boost.model+sound.model|turbo-six|pull | sometimes (2, 0.90) | upshift | 1 | shift 2-3 | X-048 |  |
| valve.model+boost.model+sound.model|turbo-six|pull | sometimes (2, 0.90) | downshift | 1 | shift 3-2 | X-048 | bounded by time / by the whole run in 1 over windows: not proved like for like |
| valve.model+boost.model+voices.model|turbo-six|pull | sometimes (1, 0.87) | downshift | 1 | shift 3-2 | X-048 | already matched today by X-048's event-less entry; bounded by time / by the whole run in 1 over windows: not proved like for like |
| valve.model+boost.model|turbo-six|pull | sometimes (1, 0.87) | downshift | 1 | shift 3-2 | X-048 | already matched today by X-048's event-less entry; bounded by time / by the whole run in 1 over windows: not proved like for like |
| exhaust.model+ecu.model+sound.model|turbo-six|tour | finding (3, 0.74) | the rest | 3 | the rest | X-071 |  |
| intake.model+exhaust.model+car.model|turbo-six|tour | finding (13, 1.14) | start | 13 | start | X-043 | already matched today by X-043's event-less entry |
| intake.model+exhaust.model+car.model|turbo-six|tour | finding (13, 1.14) | cut | 5 | cut | X-043 | already matched today by X-043's event-less entry |
| intake.model+exhaust.model+voices.model|turbo-six|tour | sometimes (1, 0.85) | the rest | 1 | the rest | X-071 |  |
| boost.model+ecu.model+sound.model|turbo-six-mild|pull | finding (7, 0.90) | lift | 4 | lift | X-069 |  |
| boost.model+ecu.model+sound.model|turbo-six-mild|pull | finding (7, 0.90) | downshift | 4 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| boost.model+ecu.model+voices.model|turbo-six-mild|pull | finding (5, 0.77) | lift | 4 | lift | X-069 |  |
| boost.model+ecu.model+voices.model|turbo-six-mild|pull | finding (5, 0.77) | downshift | 1 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| boost.model+exhaust.model+ecu.model|turbo-six-mild|pull | finding (5, 0.77) | lift | 4 | lift | X-069 |  |
| boost.model+exhaust.model+ecu.model|turbo-six-mild|pull | finding (5, 0.77) | downshift | 1 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| boost.model+exhaust.model+sound.model|turbo-six-mild|pull | finding (13, 1.06) | upshift | 11 | shift 1-2, shift 2-3 | X-048 |  |
| boost.model+exhaust.model+sound.model|turbo-six-mild|pull | finding (13, 1.06) | downshift | 6 | shift 3-2 | X-048 |  |
| boost.model+exhaust.model+sound.model|turbo-six-mild|pull | finding (13, 1.06) | the rest | 1 | the rest | X-071 |  |
| boost.model+exhaust.model+voices.model|turbo-six-mild|pull | finding (8, 1.00) | upshift | 6 | shift 1-2, shift 2-3 | X-048 |  |
| boost.model+exhaust.model+voices.model|turbo-six-mild|pull | finding (8, 1.00) | downshift | 3 | shift 3-2 | X-048 |  |
| boost.model+fuel.model+ecu.model|turbo-six-mild|pull | finding (11, 1.18) | downshift | 8 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| boost.model+fuel.model+ecu.model|turbo-six-mild|pull | finding (11, 1.18) | lift | 7 | lift | X-069 |  |
| boost.model+fuel.model+sound.model|turbo-six-mild|pull | finding (10, 1.09) | downshift | 8 | shift 3-2 | X-048 |  |
| boost.model+fuel.model+sound.model|turbo-six-mild|pull | finding (10, 1.09) | upshift | 3 | shift 1-2, shift 2-3 | X-048 |  |
| boost.model+sound.model+voices.model|turbo-six-mild|pull | finding (13, 1.07) | upshift | 11 | shift 1-2, shift 2-3 | X-048 |  |
| boost.model+sound.model+voices.model|turbo-six-mild|pull | finding (13, 1.07) | downshift | 5 | shift 3-2 | X-048 |  |
| boost.model+sound.model+voices.model|turbo-six-mild|pull | finding (13, 1.07) | the rest | 1 | the rest | X-071 |  |
| engine.custom+boost.model+exhaust.model|turbo-six-mild|pull | finding (5, 0.97) | lift | 4 | lift | X-069 |  |
| engine.custom+boost.model+exhaust.model|turbo-six-mild|pull | finding (5, 0.97) | upshift | 1 | shift 1-2 | X-048 |  |
| engine.custom+boost.model+fuel.model|turbo-six-mild|pull | finding (5, 0.99) | downshift | 4 | shift 3-2 | X-048 |  |
| engine.custom+boost.model+fuel.model|turbo-six-mild|pull | finding (5, 0.99) | upshift | 1 | shift 2-3 | X-048 |  |
| engine.custom+boost.model+sound.model|turbo-six-mild|pull | finding (8, 1.00) | lift | 5 | lift | X-069 |  |
| engine.custom+boost.model+sound.model|turbo-six-mild|pull | finding (8, 1.00) | downshift | 4 | shift 3-2 | X-048 |  |
| engine.custom+boost.model+voices.model|turbo-six-mild|pull | finding (7, 0.95) | lift | 5 | lift | X-069 |  |
| engine.custom+boost.model+voices.model|turbo-six-mild|pull | finding (7, 0.95) | upshift | 2 | shift 1-2 | X-048 |  |
| engine.custom+exhaust.model+car.model|turbo-six-mild|pull | sometimes (2, 0.70) | start | 2 | start | X-070 |  |
| engine.wallHeat+boost.model+ecu.model|turbo-six-mild|pull | finding (13, 1.19) | lift | 11 | lift | X-069 |  |
| engine.wallHeat+boost.model+ecu.model|turbo-six-mild|pull | finding (13, 1.19) | downshift | 9 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| engine.wallHeat+boost.model+exhaust.model|turbo-six-mild|pull | finding (9, 1.01) | downshift | 5 | shift 3-2 | X-048 |  |
| engine.wallHeat+boost.model+exhaust.model|turbo-six-mild|pull | finding (9, 1.01) | upshift | 4 | shift 1-2, shift 2-3 | X-048 |  |
| engine.wallHeat+boost.model+exhaust.model|turbo-six-mild|pull | finding (9, 1.01) | lift | 1 | lift | X-069 |  |
| engine.wallHeat+boost.model+voices.model|turbo-six-mild|pull | finding (9, 1.02) | downshift | 5 | shift 3-2 | X-048 |  |
| engine.wallHeat+boost.model+voices.model|turbo-six-mild|pull | finding (9, 1.02) | upshift | 4 | shift 1-2, shift 2-3 | X-048 |  |
| engine.wallHeat+boost.model+voices.model|turbo-six-mild|pull | finding (9, 1.02) | lift | 1 | lift | X-069 |  |
| engine.wallHeat+valve.model+boost.model|turbo-six-mild|pull | finding (9, 1.01) | downshift | 8 | shift 3-2 | X-048 | already matched today by X-048's event-less entry |
| engine.wallHeat+valve.model+boost.model|turbo-six-mild|pull | finding (9, 1.01) | upshift | 1 | shift 1-2 | X-048 | already matched today by X-048's event-less entry |
| engine.wallHeat+valve.model+boost.model|turbo-six-mild|pull | finding (9, 1.01) | lift | 1 | lift | X-048 | an event-less X-048 entry already matches it (by the rules alone X-069): leave the entry |
| intake.model+boost.model+fuel.model|turbo-six-mild|pull | finding (8, 0.99) | upshift | 5 | shift 1-2 | X-048 |  |
| intake.model+boost.model+fuel.model|turbo-six-mild|pull | finding (8, 0.99) | downshift | 3 | shift 3-2 | X-048 |  |
| intake.model+boost.model+fuel.model|turbo-six-mild|pull | finding (8, 0.99) | the rest | 1 | the rest | X-071 |  |
| valve.model+boost.model+ecu.model|turbo-six-mild|pull | finding (5, 0.88) | lift | 4 | lift | X-069 |  |
| valve.model+boost.model+ecu.model|turbo-six-mild|pull | finding (5, 0.88) | downshift | 2 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| valve.model+boost.model+sound.model|turbo-six-mild|pull | finding (9, 1.01) | downshift | 6 | shift 3-2 | X-048 |  |
| valve.model+boost.model+sound.model|turbo-six-mild|pull | finding (9, 1.01) | upshift | 5 | shift 1-2, shift 2-3 | X-048 |  |
| boost.model+car.model+sound.model|turbo-six-mild|tour | finding (7, 0.95) | cut | 7 | cut | X-074 |  |
| engine.custom+boost.model+exhaust.model|turbo-six-mild|tour | finding (4, 0.92) | cut | 4 | cut | X-074 |  |
| engine.custom+boost.model+sound.model|turbo-six-mild|tour | finding (6, 0.90) | cut | 6 | cut | X-074 |  |
| engine.custom+boost.model+voices.model|turbo-six-mild|tour | finding (4, 0.93) | cut | 4 | cut | X-074 |  |
| engine.wallHeat+car.model+voices.model|turbo-six-mild|tour | sometimes (1, 0.74) | cut | 1 | cut | X-074 |  |
| all|turbo-v8-dual|pull | finding (3, 0.93) | upshift | 3 | shift 2-3 | X-048 | two fit, not separated: also X-030 (the steward (the ECU's shift cut)); filed X-048 (N2 (boost.model)) |
| boost.model+fuel.model+car.model|turbo-v8-dual|pull | finding (4, 0.84) | upshift | 4 | shift 2-3 | X-048 |  |
| boost.model+fuel.model+ecu.model|turbo-v8-dual|pull | finding (4, 0.96) | upshift | 4 | shift 2-3 | X-048 | two fit, not separated: also X-030 (the steward (the ECU's shift cut)); filed X-048 (N2 (boost.model)) |
| car.model+sound.model+voices.model|turbo-v8-dual|pull | finding (11, 1.07) | upshift | 9 | shift 2-3 | X-072 |  |
| car.model+sound.model+voices.model|turbo-v8-dual|pull | finding (11, 1.07) | limiter | 3 | limiter | X-072 |  |
| ecu.model+car.model+voices.model|turbo-v8-dual|pull | finding (8, 1.00) | upshift | 8 | shift 2-3 | X-030 |  |
| ecu.model+car.model+voices.model|turbo-v8-dual|pull | finding (8, 1.00) | limiter | 1 | limiter | X-052 |  |
| engine.custom+car.model+sound.model|turbo-v8-dual|pull | finding (10, 1.02) | limiter | 6 | limiter | X-072 |  |
| engine.custom+car.model+sound.model|turbo-v8-dual|pull | finding (10, 1.02) | upshift | 6 | shift 1-2, shift 2-3 | X-072 |  |
| engine.custom+ecu.model+car.model|turbo-v8-dual|pull | finding (3, 0.93) | upshift | 2 | shift 2-3 | X-030 |  |
| engine.custom+ecu.model+car.model|turbo-v8-dual|pull | finding (3, 0.93) | limiter | 1 | limiter | X-052 |  |
| engine.custom+engine.wallHeat+car.model|turbo-v8-dual|pull | finding (10, 1.02) | upshift | 7 | shift 1-2, shift 2-3 | X-072 |  |
| engine.custom+engine.wallHeat+car.model|turbo-v8-dual|pull | finding (10, 1.02) | limiter | 5 | limiter | X-072 |  |
| engine.custom+engine.wallHeat+fuel.model|turbo-v8-dual|pull | finding (3, 0.87) | upshift | 3 | shift 1-2, shift 2-3 | X-073 |  |
| engine.custom+fuel.model+car.model|turbo-v8-dual|pull | finding (9, 1.01) | upshift | 6 | shift 2-3 | X-072 |  |
| engine.custom+fuel.model+car.model|turbo-v8-dual|pull | finding (9, 1.01) | limiter | 6 | limiter | X-072 |  |
| engine.custom+fuel.model+voices.model|turbo-v8-dual|pull | finding (3, 0.86) | upshift | 3 | shift 1-2, shift 2-3 | X-073 |  |
| engine.wallHeat+car.model+sound.model|turbo-v8-dual|pull | finding (16, 1.07) | limiter | 12 | limiter | X-072 |  |
| engine.wallHeat+car.model+sound.model|turbo-v8-dual|pull | finding (16, 1.07) | upshift | 10 | shift 1-2, shift 2-3 | X-072 |  |
| engine.wallHeat+car.model+voices.model|turbo-v8-dual|pull | finding (7, 0.98) | upshift | 5 | shift 1-2, shift 2-3 | X-072 |  |
| engine.wallHeat+car.model+voices.model|turbo-v8-dual|pull | finding (7, 0.98) | limiter | 3 | limiter | X-072 |  |
| engine.wallHeat+exhaust.model+voices.model|turbo-v8-dual|pull | finding (3, 0.87) | upshift | 3 | shift 2-3 | X-073 |  |
| exhaust.model+fuel.model+ecu.model|turbo-v8-dual|pull | finding (5, 0.94) | upshift | 5 | shift 2-3 | X-030 |  |
| fuel.model+ecu.model+car.model|turbo-v8-dual|pull | finding (9, 1.02) | downshift | 8 | shift 3-2 | X-044 | two fit, not separated: also X-031 (the steward (the ECU's downshift)); filed X-044 (the steward (the ECU's overrun cut)); bounded by time / by the whole run in 8 over windows: not proved like for like |
| fuel.model+ecu.model+car.model|turbo-v8-dual|pull | finding (9, 1.02) | limiter | 1 | limiter | X-052 |  |
| fuel.model+ecu.model+car.model|turbo-v8-dual|pull | finding (9, 1.02) | upshift | 1 | shift 2-3 | X-030 |  |
| intake.model+car.model+sound.model|turbo-v8-dual|pull | finding (12, 1.04) | upshift | 9 | shift 2-3 | X-072 |  |
| intake.model+car.model+sound.model|turbo-v8-dual|pull | finding (12, 1.04) | limiter | 6 | limiter | X-072 |  |
| intake.model+exhaust.model+car.model|turbo-v8-dual|pull | sometimes (2, 0.89) | upshift | 2 | shift 2-3 | X-072 |  |
| engine.custom+exhaust.model+fuel.model|turbo-v8-dual|tour | finding (3, 0.83) | the rest | 3 | the rest | X-071 |  |
| engine.custom+fuel.model+car.model|turbo-v8-dual|tour | finding (4, 0.88) | the rest | 4 | the rest | X-071 |  |
| valve.model+fuel.model+ecu.model|turbo-v8-dual|tour | finding (4, 0.86) | cut | 4 | cut | X-044 |  |
| boost.model+ecu.model+sound.model|v8|pull | sometimes (1, 0.83) | downshift | 1 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| boost.model+exhaust.model+fuel.model|v8|pull | sometimes (1, 0.84) | lift | 1 | lift | X-069 |  |
| boost.model+fuel.model+voices.model|v8|pull | sometimes (1, 0.85) | lift | 1 | lift | X-069 |  |
| ecu.model+sound.model+voices.model|v8|pull | sometimes (1, 0.67) | lift | 1 | lift | X-069 |  |
| engine.custom+exhaust.model+fuel.model|v8|pull | sometimes (2, 0.77) | lift | 2 | lift | X-069 |  |
| engine.custom+fuel.model+ecu.model|v8|pull | finding (13, 1.06) | downshift | 9 | shift 3-2 | X-031 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-031 (the steward (the ECU's downshift)); already matched today by X-031's event-less entry |
| engine.custom+fuel.model+ecu.model|v8|pull | finding (13, 1.06) | upshift | 6 | shift 1-2, shift 2-3 | X-031 | an event-less X-031 entry already matches it (by the rules alone X-030): leave the entry |
| engine.custom+valve.model+ecu.model|v8|pull | sometimes (1, 0.70) | lift | 1 | lift | X-069 |  |
| engine.custom+valve.model+intake.model|v8|pull | sometimes (1, 0.73) | lift | 1 | lift | X-069 |  |
| engine.wallHeat+boost.model+ecu.model|v8|pull | finding (3, 0.83) | lift | 2 | lift | X-069 |  |
| engine.wallHeat+boost.model+ecu.model|v8|pull | finding (3, 0.83) | downshift | 1 | shift 3-2 | X-048 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-048 (N2 (boost.model)) |
| engine.wallHeat+boost.model+fuel.model|v8|pull | sometimes (1, 0.84) | lift | 1 | lift | X-069 |  |
| engine.wallHeat+exhaust.model+voices.model|v8|pull | sometimes (1, 0.85) | upshift | 1 | shift 2-3 | X-073 |  |
| engine.wallHeat+fuel.model+ecu.model|v8|pull | finding (10, 1.01) | downshift | 7 | shift 3-2 | X-031 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-031 (the steward (the ECU's downshift)); already matched today by X-031's event-less entry |
| engine.wallHeat+fuel.model+ecu.model|v8|pull | finding (10, 1.01) | upshift | 4 | shift 1-2, shift 2-3 | X-031 | an event-less X-031 entry already matches it (by the rules alone X-030): leave the entry |
| engine.wallHeat+fuel.model+ecu.model|v8|pull | finding (10, 1.01) | lift | 2 | lift | X-031 | an event-less X-031 entry already matches it (by the rules alone X-069): leave the entry |
| engine.wallHeat+valve.model+ecu.model|v8|pull | sometimes (1, 0.72) | lift | 1 | lift | X-069 |  |
| exhaust.model+fuel.model+car.model|v8|pull | finding (6, 0.86) | downshift | 4 | shift 3-2 | X-072 |  |
| exhaust.model+fuel.model+car.model|v8|pull | finding (6, 0.86) | limiter | 2 | limiter | X-072 | bounded by time / by the whole run in 2 over windows: not proved like for like |
| fuel.model+ecu.model+sound.model|v8|pull | finding (9, 1.01) | downshift | 6 | shift 3-2 | X-031 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-031 (the steward (the ECU's downshift)); already matched today by X-031's event-less entry |
| fuel.model+ecu.model+sound.model|v8|pull | finding (9, 1.01) | upshift | 3 | shift 1-2, shift 2-3 | X-031 | an event-less X-031 entry already matches it (by the rules alone X-030): leave the entry |
| fuel.model+ecu.model+sound.model|v8|pull | finding (9, 1.01) | lift | 1 | lift | X-031 | an event-less X-031 entry already matches it (by the rules alone X-069): leave the entry |
| fuel.model+ecu.model+voices.model|v8|pull | finding (10, 1.01) | downshift | 7 | shift 3-2 | X-031 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-031 (the steward (the ECU's downshift)); already matched today by X-031's event-less entry |
| fuel.model+ecu.model+voices.model|v8|pull | finding (10, 1.01) | upshift | 4 | shift 1-2, shift 2-3 | X-031 | an event-less X-031 entry already matches it (by the rules alone X-030): leave the entry |
| fuel.model+ecu.model+voices.model|v8|pull | finding (10, 1.01) | lift | 2 | lift | X-031 | an event-less X-031 entry already matches it (by the rules alone X-069): leave the entry |
| intake.model+fuel.model+ecu.model|v8|pull | finding (11, 1.13) | downshift | 9 | shift 3-2 | X-031 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-031 (the steward (the ECU's downshift)); already matched today by X-031's event-less entry |
| intake.model+fuel.model+ecu.model|v8|pull | finding (11, 1.13) | upshift | 2 | shift 2-3 | X-031 | an event-less X-031 entry already matches it (by the rules alone X-030): leave the entry |
| intake.model+fuel.model+ecu.model|v8|pull | finding (11, 1.13) | lift | 1 | lift | X-031 | an event-less X-031 entry already matches it (by the rules alone X-069): leave the entry |
| valve.model+boost.model+fuel.model|v8|pull | finding (3, 0.80) | lift | 3 | lift | X-069 |  |
| valve.model+fuel.model+ecu.model|v8|pull | finding (14, 1.23) | upshift | 10 | shift 1-2, shift 2-3 | X-031 | an event-less X-031 entry already matches it (by the rules alone X-030): leave the entry |
| valve.model+fuel.model+ecu.model|v8|pull | finding (14, 1.23) | downshift | 7 | shift 3-2 | X-031 | two fit, not separated: also X-044 (the steward (the ECU's overrun cut)); filed X-031 (the steward (the ECU's downshift)); already matched today by X-031's event-less entry |
| valve.model+fuel.model+ecu.model|v8|pull | finding (14, 1.23) | lift | 1 | lift | X-031 | an event-less X-031 entry already matches it (by the rules alone X-069): leave the entry |
| engine.wallHeat+fuel.model+ecu.model|v8|tour | sometimes (1, 0.75) | cut | 1 | cut | X-044 |  |
| fuel.model+ecu.model+voices.model|v8|tour | sometimes (1, 0.75) | cut | 1 | cut | X-044 |  |
| fuel.model+ecu.model|v8|tour | sometimes (1, 0.75) | cut | 1 | cut | X-044 |  |

## 9. Re-read on X's binary (7c9f9b44, the restated judge; 28 Nov 21:19:58 to 21:26:42 UTC)

The rows below were read with `[.boundproof]` and `[.flipproof]` at the 17 nudges, in a dev build of 7c9f9b44 (its own
worktree). A copy is over where a window reads "over", except a "click-shift-cut" window in a set with ecu.model and
without fuel.model (the shift-cut ruling).

| row | X's binary, over of 17 | the steward's variant | over windows: event (basis, check) |
|---|---|---|---|
| all / small-four / pull | 0 | 0 | none |
| all / turbo-v8-dual / pull | 3 | 3 | shift 2-3 ×3 (by name, click-shift-cut) |
| wallHeat+boost+ecu / mild six / pull (X-069, X-048) | 13 | 13 | shift 3-2 ×9, lift ×11 (by name, click) |
| custom+exhaust+car / mild six / pull (X-070) | 2 | 2 | start ×2 (by name, click) |
| exhaust+ecu+sound / turbo-six / tour (X-071) | 3 | 3 | the rest ×3 (by name, click) |
| wallHeat+car+sound / turbo-v8-dual / pull (X-072) | 16 | 16 | limiter ×21, shift 2-3 ×9, shift 1-2 ×2 (by name; 28 click, 4 click-shift-cut by car.flags, not ruled) |
| wallHeat+exhaust+voices / v8 / pull (X-073) | 1 | 1 | shift 2-3 ×1 (by name, click) |
| custom+boost+sound / mild six / tour (X-074) | 6 | 6 | cut ×6 (by name, click) |
| boost+exhaust+sound / mild six / pull (X-048) | 13 | 13 | shift 2-3 ×11, 3-2 ×6, 1-2 ×3, the rest ×1 (by name, click) |
| valve+fuel+ecu / v8 / pull (X-031) | 14 | 14 | 1-2 ×8, 3-2 ×7, 2-3 ×3, lift ×1 (by name; 8 click, 11 click-shift-cut) |
| wallHeat+ecu+voices / v8 / pull (X-069, the tie row) | 1 | 0 | lift ×1 (by name, click): the tie at -0.11 K, unrounded over, as X said |
| flip engine.wallHeat / turbo-six | 6 | (not run) | flip ×6 (by time: the reference has no flip); X-053 |
| flip exhaust.model / turbo-six | 15 | (not run) | flip ×23 windows (by time); X-053 |

- Every over-of-17 count agrees with the variant, except the tie row, which is resolved as X said.
- Every over window's basis agrees with the table.
- The "all" rows agree. The variant read "all" as every switch.
- **all / turbo-v8-dual / pull:** all three of its over windows are "click-shift-cut". The set holds fuel.model, so the
  ruling does not accept them, but X-030's family entry (+fuel+ecu, pull, click-shift-cut) matches them. They are X-030's,
  not the X-048 that section 8's order gave.
- **valve+fuel+ecu / v8 / pull:** its 11 click-shift-cut windows are likewise held by X-030's family entry. Its 8 click
  windows are held by X-031.
- **The two flip rows** are judged by time, as the reference has no flip. Like rule 4's rows, they are not proved like
  for like.

**Against the prediction (21:18:41 UTC):**
- Right:
  - all / small-four at 0;
  - all / turbo-v8-dual at 3, at shift 2-3;
  - both flips over in at least 1 of 17, X-053 unchanged;
  - the sample within 1 and on the same basis.
- Wrong: "all click" for all / turbo-v8-dual. All three are click-shift-cut, held by X-030's family entry.
