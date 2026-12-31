# A reload carries its pointers, and swaps the program under the worker's lock (C, 30 Dec): `patches/c-reload-carry.patch`

**Filed:** `patches/c-reload-carry.patch`, the file sha256 e71017aa257e226cf258525692d01e10b34fcff976d86b786ec7df2c568e7fae, ONE commit **383a0aea** over **a54173e3**
(c-after-first-v2). For the round after the application's 23 (the lead's 19:20). Its reader is VER3.
- **VER3: GO, nothing owed** (21:39 UTC). All 166 whole builds were reloaded while running: no crash, and no fault or
  restart beyond the run without a reload. Four breaks of VER3's own were red: pointers not carried
  (ReplayReloadTest.cpp:182); the lost rule silenced (:192); the old address carried as it is (:186, :192); the new
  place four bytes off (ReloadRealTest.cpp:63, ReplayReloadTest.cpp:186). Not run by VER3: tsan, asan, the tier, a
  reload to a really edited simulator.
- Its tier, run alone: passed 1093, failed 0, skipped 0 of 1093 (1636 s). Lint ok; the build has no warnings.
- tsan: the race case was red 36 of 36 before the cure and 0 of 36 after; the [reload] cases are clean (551 assertions).

## The crash (VER3's, 30 Dec): the host's carry, not the simulator's state

`SimHost::reload` of the real simulator with a build running died inside the compiled program (rc 139 on `first` and
`engines/twin-180`). `carryNodes` copied every plain field and skipped pointers, on the premise that init takes each
pointer's memory. `valvetrain.fm` sets `spec` in apply() and `cyl` in events(), at configure. So `haveSpec`, `model`
and `nCyl` arrived set beside pointers still null, and `spec->model` was read through null. `boost.fm` and
`intake.fm` hold the same pair.

## The cure (the form the lead agreed, 19:20)

- A pointer into the old instance is carried as the same place in the new one, by its fields' names and indexes. The
  audio thread (or reload, when nobody plays) records where the instance stood when its bytes were taken.
- Null stays null. A pointer outside the instance (memory init took, as the stand-in's `work`) keeps the new
  instance's own.
- A module with a pointer to a place the new program lacks is not carried at all (its nested modules are carried each
  by itself) and starts as init made it. SimHost says how many and which in `stopReason()`: "reloaded: N module(s)
  started as the new program's init made them ...". What a person would notice is said in Reload.h: of boost, the
  reference model's spool and boost start again from setup's 0, while the machine model's shafts (a nested module)
  carry on. Only an edit that removes the field a pointer names does this.

## VER2's LOW 4 (#92): the race

`reloadWith` wrote `sim_` under `producers_` alone, while the worker's `service()` reads it for each restart. The
swap, its words and the hand-over of the pending instance now run under `serviceMutex_` too, in service()'s own order
(`serviceMutex_`, then `producers_`).

## Cases and breaks

| Case | Tier | Before the cure | Break by hand: red at |
|---|---|---|---|
| "a reload of the real simulator carrying the state, a build running: it plays on, the build's engine" | default (about 12 s alone) | SIGSEGV on `first` | pointers not carried: ReloadRealTest.cpp:68 (SIGSEGV) |
| "a reload of the real simulator to the program compiled again, a build running: it plays on" | nightly (about 19 s) | | |
| "a reload carries a pointer set at configure as the same place; a pointer whose place is gone leaves its module as init made it" (the stand-in made to point at configure) | default | | pointers not carried: ReplayReloadTest.cpp:182; the lost rule silenced: :192 (both SIGSEGV) |
| "simhost: a reload on a host whose worker restarts faulted engines: nothing raced" | default (tsan entry) | tsan red 36 of 36, at `sim_ = next` | |

The race case counts the reloads as "more than 100", not 200. A restart made after a reload's swap is the new
program's instance and stands in for the reload's, so the count varies.
