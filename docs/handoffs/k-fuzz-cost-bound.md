# The fuzz's cost bound: 8 R, with a warning from 4 (K, 24 Dec)

*[`patches/k-fuzz-cost-bound.patch`](patches/k-fuzz-cost-bound.patch), not applied; tests only (`tests/sim/combo/`:
Combo.cpp, Combo.h, Report.cpp, FuzzTest.cpp, Known.h). The lead's word and VER's go of 24 Dec 11:04/11:05; it rides
in the application's round.*

## What it changes

- **`judgeFuzz` fails a build at 8 R, not 4.** R is two wall clocks: the build's, and the reference's, measured once
  a process at another moment. A loaded machine moves it; the bound sits above that spread.
- **From 4 R to 8 R a row is warned of, never failed** (`costWarning`, Report.cpp): `::warning::fuzz cost: <row> at
  <R> R, over 4 R` and a Catch `WARN`, on every fuzz row and X-089's two plays.
- **X-016's two `Known.h` records go out.** They recorded random 1 at 3.2 to 4.6 R and corners 1 at 2.1 to 4.9 R
  (Q's, 24 Nov; Q measured corners 1 at 2.1 to 2.4 on a quieter host): the load's noise, written in November. They
  go because the bound is 8 R and the load's spread is x1.73, so neither can fire (today they read 1.47 and 0.60 R
  here), and a record that cannot fire is stale. X's consent, 11:17 (`Known.h` is X's): if either cost needs a
  record again, it is drawn afresh against the new bound.

## The figures

| What | Reading |
|---|---|
| random 158, quiet, this machine | 2.72, 2.74, 2.75 R |
| random 158, four other runs on four cores (load 4.9), this machine | 2.08 to 2.91 R (8 runs) |
| the same, by the thread's CPU clock instead | 2.13 to 3.00 R: the load slows the work itself |
| random 158, G's, quiet and loaded | 2.28; 2.07 to 3.95 R |
| random 158, CI's 19 long runs, 20 to 24 Dec | 2.21 to 2.47 R |
| random 104, CI's 19 long runs, 20 to 24 Dec | 2.19 to 3.94 R, median 3.07; five at 3.5 or more, none over 4 |
| every fuzz row on CI, those 19 runs | 7828 rows, median 0.8 R, none over 4 |

- **At 8 R** the worst spread measured (x1.73) fails only a build of 4.6 R quiet or more, over four times on a quiet
  machine too.
- **The only build the bound ever failed** was random 271 at 4.1 R (`x-bore-cap-read.md`), which the test excuses as
  X-016's heavy case.

## Where CI's R is read

- **Every row's R is on CI**, passing or failing: in `build-release/Testing/Temporary/LastTest.log` inside the long
  run's `tests-linux-x64-soak` artifact (kept 7 days). The step's own log carries a passing entry's output only on
  failure. `out/combo/runs.csv` is written under the build directory and not uploaded, so the log is the record.
- **So a warning reaches the job's log only when its entry fails**; on a green night it is in the artifact's log.
  Surfacing it on a green night needs the workflow to read that log (a `grep '::warning::fuzz cost'` over
  LastTest.log after the soak's Test step): a workflow change, proposed apart, not in this patch.

## Checked

- Built (tee-fuzz, tee-tests-combo); `combo.fast-*`, the two `combo.fuzz` nightly entries and X-089's two pass; #223
  passed on the 8 R bound alone (304.94 s). The warning was seen to print with its threshold lowered to 1 R for one
  local run (random 2 at 1.36 R), then put back.

## The annotation: `patches/k-soak-warnings.patch` (the workflow's, a commit of its own)

- **The lead's call of 11:15:** a warning only in an artifact is seen by nobody. One step in `build.yml`, after the
  window's nightly tests, on the soak only and whatever the tests' verdict (`!cancelled()`): it reads every
  `::warning::` line from both trees' `LastTest.log` (not `LastTestsDisabled.log`), lists them all in the job's summary
  with how many times each printed, and prints the first ten as annotations (GitHub shows ten warnings a step; an
  eleventh line says how many more the summary holds). No log: a warning saying so, never a failure.
- **Its cost:** 0.03 s on f9bf13ad's real soak log (1.15 MB and 75 kB), 0.04 s with two warnings planted in it.
- **It never fails the job** (the lead's low of 11:18, mended in the refile): the first ten annotations are taken by
  `sed -n '1,10…p'`, which reads all of its input, not by `head`, which leaves early and kills its writer with SIGPIPE
  (141) under `pipefail`. Rehearsed with 2,000 distinct 400-character warnings: the first filing's line ends the step
  141, the refile's 0. The summary lists the first 200 and says how many more (GitHub keeps 1 MiB of a step's
  summary; 2,000 such lines are 0.8 MB): 82 kB, under 0.3 s.
- **Rehearsed:** from the step as the YAML holds it, under `bash -eo pipefail` as GitHub runs it: on that log; on
  hand-fed logs (none; fifteen, one twice; a CR line; ctest's `218: ` prefix; one in each tree; a `|` in the text,
  escaped in the table); and with no log at all.
- **Any test's `::warning::` line is caught**, not only `fuzz cost`. A test that warns by Catch's `WARN` alone is not:
  it prints `warning:` with no `::` (X's judge's warnings, if they are only that, need a `::warning::` line too).
