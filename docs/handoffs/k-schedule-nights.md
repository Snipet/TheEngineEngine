# The nightly's skip counts the scheduled nights' own long runs (K, 30 Dec)

*[`patches/k-schedule-nights.patch`](patches/k-schedule-nights.patch) (mail file, `git am`), not applied: `ci:`,
`.github/workflows/build.yml` only, the platforms step's `schedule)` branch. For the next round that carries CI (the
lead's word of 30 Dec 09:29).*

## The fault (found by the night of 28 Dec)

- **What the step read:** "every linux-x64-soak job of the branch's last 30 runs", `actions/runs?branch=<branch>`.
- **Why it could not see a night:** a scheduled run is `main`'s. Its `head_branch` is `main` and its jobs' `head_sha`
  is main's (028a81d9), not the branch commit it checks out, so no scheduled night is in that list. "The tip has its
  long run already" (on `main`) and R's trees compare (on the branch) saw only pushed `[soak]` runs.
- **What it cost, 24 to 29 Dec:** one night ran twice on one commit: 28 Dec soaked cbc7abf4 again (27 Dec had), 9386 s
  of a runner. No night skipped wrongly. The other nights each soaked a new tip: those were docs-only pushes, which
  `main`'s step (a sha's compare, not R's trees) cannot skip in any case; R fixes that once `main` moves.

## The mend

- The step also reads the last ten scheduled runs (this one left out). Each night names the commit it soaked in its
  platforms job's log ("the nightly long run: <sha8>, the tip of …"); that commit, resolved in full by the API, stands
  for the night's soak job, with that job's status and conclusion.
- A night that skipped has no soak job; a night from before 23 Dec named no commit and is left out.
- The two lists are merged newest first by the run's `created_at`, so "the newest long run that ended" is the newest
  of both.
- Any read that fails still fails the step (`bash -e` on each assignment), as before.

## The dry run (the step as the YAML parses, `bash -eo pipefail`, 30 Dec 09:3x)

| Case | The old step | The new step |
|---|---|---|
| live API, tip 7a3d373e (docs only over 6c784f52, which the 29 Dec night soaked) | runs: soaks 7a3d373e | **skips**: "the tip 7a3d373e has the trees of 6c784f52, which has its long run already" (34 s) |
| hand-fed: a scheduled night's soak in progress | (cannot see it) | skips: "a long run is running or waiting" |
| hand-fed: no scheduled runs | — | the old behaviour: runs on 7a3d373e |

Hand-fed by a `gh` shim that answers the scheduled runs, one night's jobs and its platforms log, and passes every
other call to the real API. First try: a night of 23 Dec with no named commit failed the step; mended to leave such
nights out.

The sum: `k-schedule-nights.patch` sha256 c3c3ec35…, patch-id d6c8d465031d.
