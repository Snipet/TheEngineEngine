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
