# shell.app.cases: 8 shards, not 5 (K, 24 Dec; the round after the application's)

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
