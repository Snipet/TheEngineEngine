## PAUSED, 25 Dec (VER)

### Verdicts given tonight (24 Dec evening to 25 Dec)
- c-idle-gate 9aa3d7e0 + c-tee-dyno-options c3733b6e: GO (15:51). The three owed points were sent at 16:41, measured on 9aa3d7e0's stack. They carry to C's third form only by a diff of its sim/ and host hunks. The third form has not come to me.
- d-neutral-paddle: c8a511e3 GO WITH 3 LOW; refile 6e1060fe GO (the reverse line the only one that catches `gear > 0`).
- d-paddle-pending 58cabb19: GO WITH 2 LOW (sequences A to E).
- c-economy-keys:
  - df780aca: READ findings, then MEASURED: the destroy while preparing took 6.9–9.1 s. Tier on the 49: 1088 + 5 regex of 1093, 0 failed.
  - 40fb587d: GO WITH 1 MEDIUM + 1 LOW: the paced player red 1 run in 3, and the hand-in race. Tier passed 1093, failed 0, skipped 0 of 1093.
  - 00839d19: GO WITH 1 MEDIUM: five runs green with figures. With the lowering put out, still green 3 of 3, so the case does not tell lowered from not; suggested reading the threads' policy back. The race is closed (READ).
- The float-step sweep: placed by you as docs/handoffs/ver-float-steps.md (e53166b8), mine to the byte.
- s1-cam-maps-smoothed b02bee01: GO, on the guard and cam-events:
  - tier passed 1051, failed 2, skipped 0 of 1053 (the keys; EngineTest.cpp:636–637, the coin, green with c-hunt-census over it, 31 assertions);
  - census on this file 45 of 306, all phaser builds;
  - blips within 0.7 %.

### Half read (the scratch trees are mine; none is in the repository)
- heat-slow-states 45c99905 (sum checked). Scratch branch ver-hss in /home/user/ver-tip, over s1-guard-bounds (49a711c5); trees sim 300f5170 and tests 822ce8af, equal to HEAT's. Build 0 warnings. MEASURED so far:
  - its three cases pass mended (203, 70, 52 assertions);
  - each goes red with its old file put back: ChargerTest.cpp:261 (the bottle: 0.0 kg lost where 0.056 was due), ChargerTest.cpp:283 (the core: 2.0 K over the air where 0.82 K was due), TyreTest.cpp:144 (the tread: 8.0 K over where 4.6–5.1 K was due);
  - census against the guard-only tree: 58 of 306 differ, all boosted builds and parts. The largest move of the last instant's speed is parts/superchargers/supercharged-v8-62, −249.8 rpm (1417.7 → 1167.9), as HEAT said; the turbo parts move −133 to +83 rpm. Not yet weighed: whether that is a start's sensitivity, as HEAT reads it.
  - NOT done: its tier, and the walls' case HEAT names ("sets a wall 5 K short and does not play 25 minutes").
- d-car-speed 85b4f8d0 (sum checked). Scratch branch ver-dcs in /home/user/ver-c3 (a second worktree), over the guard. git am: 2 lines with whitespace errors. Build 0 warnings. READ so far:
  - the strict applier: every hunk must match exactly once, else REQUIRE fails naming it;
  - no file under sim/ref in the patch;
  - only NullTest and RefCarTest use the mended copy; app/Engine.cpp, ContractTest and ReferenceTest play sim/ref as it is;
  - the SEED case catches a changed byte, a missing file and a stray one;
  - the record case is honest: tagged [ref][record], it CHECKs that the original departs by over 5 %, and prints both.
  - NOT measured: none of its cases run; no break of a context line; no byte moved in sim/ref; no tier.
  - Two READ notes for when it resumes: the applier copies sim/ref's top level only (it has no subdirectory today), and it skips a hunk line that is wholly empty. A second stated departure fits as more hunks in the same file; a second FILE needs one more define in Ref.h.
- /home/user/ver-tip's home branch ver-gate is clean. /home/user/ver-c3 is left on ver-dcs, clean (it can be removed with `git worktree remove`).

### What I would read next, in this order
1. heat-slow-states 45c99905: its tier, and the walls' case (a second patch to come).
2. d-car-speed 85b4f8d0: the break of a context line, a byte moved in sim/ref, its cases and its tier.
3. C's small refile (the macOS and Windows constants).
4. S1's cam at rest (the companion), over the smoothed maps.
5. C's c-idle-gate third form, by a diff against 9aa3d7e0.

### Questions for you
- None that block. One standing: on economy-keys, do you want a case that reads the background threads' scheduling policy back? On this container the timing case does not tell lowered from not.

### Added by the lead (not VER's text; 25 Dec, 00:19 UTC)

Everything above is VER's one message for the pause, as sent at 00:18:56 UTC, placed unedited but for one escape the
message's transport had put in (`gear > 0`). VER changes no file in the repository; the lead placed it. VER's standing
question is answered: yes: C was asked at 00:03 for a case that reads the lowered threads' policy back, in the small
refile of `c-economy-keys` that is owed at the resume.
