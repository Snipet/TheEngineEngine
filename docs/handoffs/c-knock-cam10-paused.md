# C: knock version 10 + cam version 10: where it stands at the owner's pause (1 Jan, 12:04 UTC)

Paused at the lead's word of 12:02 (the owner: "Find a place to stop for now to preserve usage."). Nothing of
mine is running. Nothing is filed: the work is a patch NOT filed, kept here so it is not lost with the container.

## The work

- `docs/handoffs/patches/wip-c-knock-cam10-NOT-FILED.patch`, sha256
  `bd760e7a4cc6e93393720c9334cc11ffa8e9be6242555177e5d2192cdb963349` (FILE sum). Uncommitted diff over the
  ruled base tree `d69d7285` (commit c5371252 in my worktree). NOT FILED: built, rule cases green, NOT tiered,
  no night cases, no breaks. To go beneath it: S1's `s1-cam-light-pedal` 7a7b59e4 (the bound by the plate;
  equal to `0.65f + pedal` on every shipped build; my measures used that scratch line).
- What is in it, against the lead's ruling of 11:32:
  - knock `kKnockBakeVersion` 10: VER-F's raise (`knockRowRaise`, in the bake's writer; rule case in
    `tests/host/KnockRuleTest.cpp`); the spark's rows by the probe kept as a switch, OFF by default
    (`rowProbes` empty); `--row-probes`, `--no-raise` in tee-dyno; B and D and the steady loads as before.
  - cam `kCamBakeVersion` 10: the rows between (`refine`) on by default; N1's take-back (the map's own curve
    with and without each added row, over both intervals it touches, at the pedal it was added for; taken
    back past `floor`); ONE part-load column at 0.90 (measured at pedal 0.25 where the spark gives up 0.25
    degrees or more, elsewhere S1's line, three quarters of the full column); the column's own probe rows
    (a quarter point whose best stands off the column's line by more than a step becomes a row of both
    columns); the 30 % spent-gas bar on `mean:comb.dilution` (S1's: an instance field, the mean over the
    cylinders; the predictor now reads a `mean:` field). `refineWhereKnocks`: the cheaper form the lead asked
    for (full load's rows only where either end knocks at some pedal), written, NOT yet built or measured.
  - tee-dyno: `--points N` reaches every bake (it did not at 16, the predictor's default: card below), and
    over 16 it says it bakes 16; `--pedal` reaches `--bake-cam`; `--no-refine`, `--refine-where-knocks`.
  - tests: the night case "tee-dyno --bake-spark --points N bakes N speeds ... says so over 16" (15/16/17);
    the night cases of this morning (V6 spark stage, mild six, flat-plane step, the nudges); VER3's LOW of
    section 15 (finishAll moved to the twin block's start). Not built in the tier yet.

## Measured (over S1's bound, VER-F's pull: 100 rpm/s from 993/1000/1007 to 2700, all and hard counts)

- VER-F's counter checked: every cell 40.2, V12 held at 1000 rpm and pedal 0.25: 840.9 of 856.9 hard (98.1 %).
- The raise alone (no cam part), against today's table on today's sim:
  - V12: 0.25 54-62 (today 55-62), hard 0 (today 5-10); 0.35 46-49 light for 0, +1.71 %, retard +0.50.
  - turbo four: at or under today's everywhere. high-rev six: 0 everywhere; -3.0 % at 0.15 (the bound's).
  - v9 unraised fails: V12 0.35 76-82 (retard +0.79); high-rev six 0.35 31 for 0.
- The V12 with the ruling whole (spark raised -> cam 10 -> spark again), FIRST form of the cam take-back (rows
  judged at full pedal only): 0.15 0 (+18.5 %); 0.25 38-40, hard 0 (+4.2 %); 0.35 0-1 for 0, retard +0.01:
  INSIDE the bar; 0.5 0, -0.52 %; full 0, +2.0 %. Rows at 2154 / 2221 / 2357 / 2629; none at 1600-1900 (the
  column's probe rows were taken back at full pedal). Files in `scratchpad/kn28/cv1/`.
- COST: V12 cam bake 359 s for 74 (x4.9); chain 471 s for about 150 (x3.1). The lead will not put this to the
  owner on one build.

## Stopped, not ended

- The V12 chain again with rows judged at their own pedal and the spent-gas bar: stopped in its cam stage at the
  pause (12:03). No result.

## The exact next step (the lead's 11:56)

1. Build the worktree (refineWhereKnocks is unbuilt); run `kn28/run12.sh` alone:
   `v12-65:282.74:full,cheap straight-six-32-high-rev:314.16:full,cheap turbo-four-20-gdi:314.16:full,cheap`;
   read with `kn28/read10.py <build> today c k-...` (the reader's form names: c-<build> full, c-k-<build> cheap).
2. ONE line to the lead: does the cheaper form meet VER-F's bar on the three, and at what chain seconds. The
   lead's rule: the file carries the form that meets the bar at the least bake time; the other a switch off.
3. Then the 14 chains, the 29 both ways, the nudge (104) on steady loads, full-pedal steps, quicker pulls
   through 1600-1800, N1's pin EngineTest.cpp:1128, the night cases, the tier alone, the page; file.
   Estimate was 19:00-19:30; it restarts from the resume.

## Owed to others

- HEAT: a reading of `heat-build-whole.patch` (5b10d997...e5) in host/ (CommandQueue hold/release,
  Build::whole, SimHost::Live::asked), page heat-build-whole.md 5: not begun.
- N1: figures of the V12's cam with and without refine (`kn28/v12-curve-cam*.txt`, measured 11:2x; not yet
  sent): 2200 +15.0 %, 1700-2000 -0.4 to -1.6 %, 2100-2400 knock-limited (about 1 degree).
- VER-F: the second V12 chain's rows and the 0.35/0.5 torque (not measured: stopped).
- Cards recorded for after the file: N3's dilution term in knock.fm (S1's law; the page line: light-pedal room
  is larger in truth than ours); the full-pedal knock list by build (strengths by VER-F's counter); K's clock
  rows 2-3 (EngineTest:2766, SimHostTest:571); FP's knock limit read over 1 atm at 80 kPa air (is that right
  for the table's law).
