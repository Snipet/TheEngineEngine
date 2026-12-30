# shell.app.cases: 8 shards, not 5 (K, 24 Dec; the round after the application's)

## PAUSED, 25 Dec (K, the steward; 00:10 UTC, on the lead's word of 00:09)

**Filed** (all mail files, `git am`; read back by patch-id):
- `k-fuzz-cost-bound.patch` e0161938, patch-id 6815bcca619a: the application's round, 41st of 42.
- `k-soak-warnings.patch` 3e92e854, patch-id 77162bad238e: the application's round, 42nd; on its long run, read the
  step "The soak's warnings": rc 0 and "none" (or the list).
- `k-app-cases-shards.patch` 7e4fa9d6, patch-id 4b2561f5fab7: the round after, 6th. Page `k-fuzz-cost-bound.md` holds
  the first two.

**Half done:** placing B's two QualityBakeTest cases (b-simulator-changed v2, not filed). Ruled by me and taken by the
lead (23:38): `[quality]` and an entry of their own, `shell.app.quality`; the roadster's case nightly, said in its
name; the mild six by day, split at its steps. B owes the times of steps (i) to (iv), and the shard count comes from them.
- **Measured, the last step before the pause** (00:00 UTC, not repeated): the queue's 0f7dbaa list, every sum checked,
  the 42 + seven of the round after through `c-economy-keys` 00839d19 + B's wip v2: 50 by plain `git am`, trees at
  the 42nd as the queue's. Dev build, Linux, 4 cores. `shell.app.cases.1` to `.8` alone, one after another: 14.90,
  24.44, 22.50, 0.01, 6.63, 36.20, 37.81, and **`.8` FAILED at 182.43 s**. The mild six's case 78.17 s, passed. The
  roadster's case ("across a QUALITY change mid-bake the reason is carried unchanged …") **FAILED once**:
  QualityBakeTest.cpp:301, `REQUIRE( rig.until([&] { return prepared; }, 60.0, across) >= 0.0 )`, -1.0: no
  "Preparing to bake" within 60 s. 80 of 81 assertions. VER-S had it green; not re-run (the pause).
- **Lies in:** this container's scratchpad only (wt48, its build); nothing of it is on the branch but this paragraph.

**Next, when work resumes:** re-run the roadster's case alone on the same stack (once, to see whether it repeats, and
show the output to B); then, with B's step times and C's small refile, place and measure the shards and refile
`k-app-cases-shards` if the count moves. Then the application's round's runs: its five jobs, its long run, and the
warnings step. Task #14 (shell's 730 and core's 617 entry by entry) after `main` moves.

**The nightly read during the pause (read only):** 25 Dec's scheduled run (51772993977, on 4d2587f3, the code R's)
is red as on 24 Dec: 249 of 251, #222 and #224, the same six fuzz rows (the guard's bound, mended in the round); combo
2620 ok + 120 ok-known; silent 145 of 251; the window's nine 9 of 9. A new CPU class on this tree, Intel Xeon 6975P-C:
gauge 919.85 s (the x1.4 expectation 862 to 914); ui.build.reverse ratio 1.15; the job's wall 6964 s of 18000. 26 Dec's (51933737787, on
f1d33633) the same: 249 of 251, the same six rows; AMD EPYC 9V45, gauge 839.64 s (+5.2 % on this tree's 798.18);
ui.build.reverse ratio 1.22; the job's wall 6286 s.

27 and 28 Dec: the same red (EPYC 9V74, gauge 1233.30; Xeon Platinum 8573C, gauge 1259.16).

**A FAULT OF MINE, found by the 28 Dec night:** the scheduled run's "the tip has its long run already" never sees a
scheduled night's own long run. The platforms step (`build.yml`, `schedule)`) lists
`actions/runs?branch=claude/awesome-gates-ntdb58`, and a scheduled run is `main`'s: its `head_branch` is `main` and
its jobs' `head_sha` is main's 028a81d9, not the branch sha it checks out. So 28 Dec soaked cbc7abf4 a second time
(27 Dec had), and the same tip is soaked every night until something is pushed with `[soak]`. Harmless to the
verdict, about 2.5 h of a runner a night. The mend (not made, the pause): also read the last scheduled runs and take
the sha each one named ("the nightly long run: <sha>" in its platforms job, or a job name carrying the sha), then
count a completed, not-cancelled soak job of a run that named the tip. A workflow change, a commit of mine, a run to
prove it.

**FOR THE LEAD:** (0) the fault above: mend it when work resumes? (1) the roadster's case's one red above: B's to see before its filing (I have not told B, by the
pause). (2) Nothing else waits on you from me.


*[`patches/k-app-cases-shards.patch`](patches/k-app-cases-shards.patch), not applied: one number in
`tests/shell/CMakeLists.txt` (5 to 8) and a three-line comment. It applies on the round-after stack, not on the
branch's tip (the tip's `shell.app.cases` is one entry).*

**The stack measured:** the branch at a5480ae, then by `git am` in FP's order (`fp-standing.md`) the 28
(`fp-settled-v2` … `fp-case-folders`), `a-fault-stop-cases-v2`, `fp-followup`, `fp-true-stop-v2`, and A's
`a-fault-stop-unread-v2` (nightly): 32 commits. Dev build, Linux, 4 cores, this container.

## The times

| | 5 shards | 8 shards |
|---|---|---|
| each alone, one after another | 25.3, 44.6, 9.2, 44.1, **76.4** s | 9.3, 27.4, 25.9, 9.5, 7.9, 31.1, 39.8, **44.6** s |
| side by side, `-j4` (8) / `-j5` (5) | 33.0, 51.1, 10.1, 49.0, **78.6** s | 10.6, 37.1, 29.6, 11.4, 10.3, 39.2, 47.0, **54.5** s |
| inside the whole default tier, `--parallel 4` | — | 9.8, 34.0, 29.6, 10.4, 8.3, 33.7, 46.7, **52.1** s |

- **Why 8:** Catch2 cuts the list into shards of equal count in declared order, not equal time, and the fault-stop
  cases lie together at the list's end. The 23 cases sum to 199.5 s. By their own times the slowest shard is 76.4 s
  at 5, 67.3 s at 6 and at 7, 49.3 s at 8 to 11, 40.7 s at 12. 8 is the fewest under the note's 60 s here.
- **One case alone is over a default case's 30 s:** "the assistant's start over a faults' stop waits for a true read
  of the host's counts", 40.7 s by itself. No shard count takes that below 40.7 s; that is its owner's question.

## What reads the count

- `shell.app.entries` (tests/shell/EntriesOnce.cmake) reads the entry list the same function writes: it follows by
  itself (passes, 0.35 s). Each shard's own settings and user folders (`out/shell/app-settings-N`) follow too.
- Nothing in `.github/`, `scripts/`, `CMakePresets.json`, `docs/testing.md` or `docs/plan/01-rules.md` names
  `shell.app.cases.1` to `.5`. A tier's count of entries goes up by 3 (1082 here with 8; the tier was not run with 5).

## Checked

- The whole default tier, `ctest --preset dev --parallel 4`, on the stack with the patch: **1082 of 1082**, 1095.04 s.
- **The 18 to FP's 1100, by name** (the lead's 14:24): my tree was the dev preset with `TEE_BUILD_APP` off, which
  leaves out every entry that needs the application's target. Configured with it on, the default tier has 21 more:
  `shell.probe.none`, `.virtual`, and `shell.window.` `await.minimised`, `detached`, `detached.scaled`, `drop.dirty`,
  `edit`, `faulted`, `faulted.sim`, `faultstop`, `first`, `fullscreen`, `gpu`, `info`, `open`, `post`, `resize`,
  `resize.edge`, `resize.notrun`, `screenshot.unwritten`, `wake`. 1079 (5 shards) + 21 = 1100, FP's count; with this
  patch, 1103. Those 21, built and run on the same stack with the patch (an application tree, `ctest --parallel 4`):
  **21 of 21**, 218.40 s.
