# K (build and CI steward): where I stand at the owner's pause, 1 Jan 2027 ~12:05 UTC

Written on the lead's word of 12:02:33: start nothing, send nothing, write the state here.

## CI, as last read (12:00 UTC; nothing cancelled or run again by me)

| run | commit | job | state |
|---|---|---|---|
| 53109028760 | a2c92d63 (window A) | platforms, asan, macOS | green |
| | | windows-x64 | RED: ui.build.engine choice.files (the "/combo" filter on backslash paths; IE-3's test, mended in 6fd0c711) |
| | | linux-x64 | RED: the window count pinned at 21, 22 ran, all passed (mended in 6fd0c711) |
| | | soak-2 164458619140 | GREEN, 07:48:42-10:36:50, 161/161, 163 min of tests (quick class); 16 warnings sent to X |
| | | soak-1 164458619018 | RUNNING at 12:00 (4 h 11 min; my reckoning for the slowest class ended 12:18) |
| 53117266904 | 6fd0c711 (IE-3's filter + k-window-count-22, one [soak]) | platforms, asan, macOS, linux-x64 | green (Linux: window 22 of 22, tier 1171 of 1171) |
| | | windows-x64 | RED: ui.build.gears.redrawn, GearsTests.cpp:509 followed >= 2: 1 (a timing count; FP's fp-gears-redrawn-sure mends it, at (B)'s head) |
| | | soak-2 164484304154 | RUNNING since 10:36:53 |
| | | soak-1 164484303905 | PENDING behind a2c92d63's soak-1 (not cancelled) |
| 53131872782 | scheduled night, created 11:26:52 | platforms | green, SKIPPED: "a long run is running or waiting on the branch: 6fd0c711... pending" |

- `main` stays at 0e841ee6. The lead ruled: it does not move to 6fd0c711, since its Windows job is red. It moves to (B)'s commit on (B)'s own six green jobs, or earlier only on the owner's word.
- RULE IN FORCE: no push outside docs/, and no "[soak]" line, until 6fd0c711's soak-1 has STARTED. (B) must not be pushed while it is pending: (B)'s soak parts would cancel it.

## Window (B): my two files, FILED and READ

- `docs/handoffs/patches/k-core-flips-split.patch`: sha256 21399900900b9f558f84ce4561f78ac7a8694cea23ec345b553f4efb97e86bb5, patch-id 575a1959. Lent by the lead.
  - "core: the engine's cases, one process" loses [flip] and [drag] to "core: the engine's flips and drags, one process".
  - 99 = 85 + 14; all 141 day [engine] cases, none twice.
  - Alone here: 298.6 s and 160.0 s.
- `docs/handoffs/patches/k-listen-shards.patch`: sha256 2ede75c0c5e6549dd706a5e2b7272d7b310c5ce7f384e933f47774a319f9fd22, patch-id ac0585b5. Lent by L, for six.
  - listen.sim.0 to .5, "[sim]" --order decl --shard-count 6.
  - The 24 exactly; alone 19.1 to 44.6 s.
- VER-E: GO on both (ver-e.md section 69). Its one LOW becomes a card: a listen.sim.entries guard like shell.app.entries.
- By P (11:50): both lie plain over (B) + h2-rotary-key + FP's gears, giving trees 1a3044b9 and 62714819, with sim e2052fca.
- (B)'s order, by P: the 14 (tree e215639d), with FP's fp-gears-redrawn-sure 4th (5a71c848), then h2-rotary-key, b-economy-drop-joined (B's; not yet filed at 12:00), my two, iec-look-slash-v2, and P's keys last.
- My lays are scratch only (wt-b15 = e215639d, wt-b16 = 5a71c848 + my two = 69e13d73, fully built). Nothing of (B) is pushed.

## (B)'s night lists: NOT YET DEALT (the exact next step)

- On 5a71c848 + my two, ctest --preset nightly -N gives 327 names: (A)'s 322 plus five new.
- The five, with weights measured here or by IE-C:
  - "core: the idle's aircon, one process": 169 s four abreast (IE-C, ade9bfdf).
  - "core: the idle's rotaries, one process": 130 s four abreast (IE-C), plus 30 to 60 s with h2-rotary-key (H2).
  - "core: the idle's flip, one process": about 740 s alone (HEAT).
  - "listen.the firing's trim: a bank or a pin dragged while it runs settles at the same build's level opened": 140.61 s alone here.
  - "listen.the firing's trim: the step of n_eff under a drag is no click": 140.82 s alone here.
- NEXT:
  1. Lay (B) whole once b-economy-drop-joined and iec-look-slash-v2 are filed.
  2. ctest -N nightly on it.
  3. Deal TWO parts, as the lead ruled (a recorded exception, some 242 min middling and 272 slowest a part). Have the three-part deal ready beside it.
  4. Write the exception's figures on the page.
  5. Run docs/handoffs/probes/iec-pins.py on the final tree (it needs an app build).
  6. The dry run for (B)'s push, with ONE [soak] line, on the lead's word and only after 6fd0c711's soak-1 has started.

## Done today (pages)

- `docs/handoffs/k-clock-verdicts.md`: the 36 clock-reading test files.
  - Row 1, tests/host/EngineTest.cpp:3546 (< 0.1 s ten times, nightly), went to B as b-economy-drop-joined.
  - Rows 2 to 6 are cards with owners, P to name them.
  - The second reading (late counts with no clock in the file) is owed after (B).
- The core's day entries, read from the testlogs: the window added about 84 s to the engine's and 43 s to the idle's. a2c92d63's Linux runner was 1.38 times main's (196 entries, median).
- The sharded entries on main (assistant, shell.app.cases) both already carry --order decl: nothing has been losing cases.

## Owed, after (B)

- docs/testing.md:
  - an entry's line is judged on the slowest class seen, 1.38 between today's Linux classes;
  - shards MUST run with --order decl;
  - the 25-case gauge's reference, with the 620.57 s line marked as for older runs;
  - the 90 s line's purpose.
- Cards: the listen.sim.entries guard; N1's 58.6 s IntakeZeroTest case (four fresh Benches?); the idle's entry at 0.60 on the slow class; the 15 grouped entries over 90 s; d: the report step in build.yml (VER3 reader).
- X: part 1's warnings when a2c92d63's soak-1 ends.

## Stopped at the pause

- My watchers: the soak-start watcher and the job-end watcher were stopped by id. My nightly-read scheduled task (trig_0127hqQKSzGYRgf22MxebXiM) is turned off, not deleted.
- No background job of mine is running. The scratch worktrees and builds are kept in my scratchpad.
