# B: picking ECONOMY re-bakes every shipped table (measured, 24 Dec, 06:28 UTC)

The lead asked (04:42) for a measurement of C's reading: `LateBake` bakes on the player's live program, the bake's keys hold
`Sim::sourceHash`, which hashes the compile defines, and ECONOMY compiles with `TEE_ENGINE_RATE_48000`. So every shipped
table should read stale the moment a person picks ECONOMY. **C's reading is right.** This page only measures; nothing in the
code is changed.

**How it was run.**
- The tip 5365ef41, in the application's real window under Xvfb (`scripts/xvfb-run.sh`), on 4 cores, with SDL's dummy audio
  driver. That driver pulls the simulator as a device does; `--no-audio` does not, and the engine then never runs.
- A fresh `TEE_CACHE_DIR` and `TEE_SETTINGS_DIR` for each build, and one build at a time so the timings are not shared.
- A window `--script` for each build: open it, then QUALITY economy, full, economy again, each awaited. `print` every 5 s.
- The bake's words were read by a print added to `LateBake::tick` for these runs only (not committed). The words are the
  status line's own, `ui::bakeLine`.
- A second run of the first build had no engine running, for the bake's time alone.

The times below are seconds of real time from the new program to "baked". A bake slows when the engine runs beside it.

| Build | (1) Open at full | (2) ECONOMY | (3) Back to full | (4) ECONOMY again |
|---|---|---|---|---|
| `first.json`, 2.0 L turbo four (the build opened at launch; intake phaser 60°) | "baked" at once: the shipped tables are taken as they are | **re-bakes the whole chain: 114 s** (77 s with no engine running): spark map 72 points 43 s, cam 56 points 49 s, spark map again 21 s | **re-bakes the whole chain again: 252 s.** It checks the cache's spark map (8 points, 21 s) and bakes it (72); checks the cam (10) and bakes it (56); then the spark map again | from the cache: "baked" 1.5 s after the program, all three stages kept |
| `archetypes/v6-35-twin-turbo-pickup.json`, the V6 pickup (phaser 50°) | "baked" at once | **re-bakes: 123 s**: spark 59 s, cam 48 points 45 s, spark again 19 s (engine off then) | **re-bakes: 248 s**: check and bake spark (106 s), check and bake cam (103 s), spark again 38 s (engine running) | from the cache: 1.5 s |
| `combo/turbo-six-mild.json`, the mild six: a fixture (no shipped GARAGE build is a six with no moving cam); no phaser, no spark table of its own | bakes its spark map at launch: 72 points in 3.7 s | the spark alone: checks, then bakes, 3.1 s in all | from the cache: 1.5 s | from the cache: 1.5 s |

**What the status line says.** It says, for example, "Baking the spark map N of 72", "Baking the cam N of 56", "Baking
the spark map again N of 72" and "Checking the calibration N of 8". Nothing says that QUALITY caused it. To a person it
reads as if their build changed.

**Coming back to full does not restore the first tables.**
- The bake wrote ECONOMY's tables into the document.
- Launch took the shipped tables without putting them in the cache.
- So full quality finds no table of its own. It checks what the cache has, which fails, and bakes everything again. This is
  longer than ECONOMY's bake: 248 to 252 s.
- After one round trip each rate's tables are in the cache, and ECONOMY's second time takes 1.5 s. Full's second time is
  not measured; it should be the same.

**What the engine plays meanwhile** (the first build, a separate run with START pressed at several delays):
- It runs on through the switch and through the bake, on the tables it had.
- At ECONOMY it idles at **about 1,410 to 1,435 rpm**, against **740 to 765 at full**. This holds during the bake and after
  it (1,350 to 1,360 rpm at 214 to 238 s, the bake done at 124 s).
- So the high idle is ECONOMY's own, not the tables'. It is measured on this one build only, and its cause is not read. On
  the V6 at full, with ECONOMY's tables still in the document while it re-baked, the idle was 642 to 651 rpm.

**A slip of mine.** In the first runs START was pressed again 3 s after each switch, and held for 1.5 s. That switches a
running engine off. Those runs' "engine off in ECONOMY" is my own press, not the switch; the separate START run above
settles it.

**Not measured:** whether the build reads unsaved after these bakes, the bakes' tables against each other (C's measure),
and a real machine's times.
