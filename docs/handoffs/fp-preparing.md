# "Preparing to bake" (FP, 24 Dec): FILED, `patches/fp-preparing.patch`; NOT LANDED

sha256 `701e2e26152e0f0fd5072315e55592e78ae24d18304e56bb2a92f4a8012c7645`, over C's `c-economy-keys` (706338cb). For the round after the application's. `ui/` and tests.

At QUALITY Economy a bake first compiles the engine at its full rate: 5 to 8 s by C's figures, with no stage and no count, and the line said "Baking the calibration".

| Where | Words |
|---|---|
| The status line, at any width | "Preparing to bake", with the edit's reason as while it bakes: "Preparing to bake   restarted: compression changed", or under it at 1100 |
| `get_status` | `waitingOn`: "the bake (preparing to bake)", "the bake (preparing to bake, restarted: compression changed)" |
| TUNE | "Knock limit: preparing to bake; ..." |

It never names the simulator nor the rate: a person did not ask for either. **For B:** the string is `BakeStatus::Phase::preparing` in `ui/app/BakeStatus.cpp`, read from the host's `preparing` in `ServiceBake::status()`. If the shared full-rate program moves where the host sets the field, nothing here changes.

*Cases:* `ui.frame.bake.stale`; and NIGHTLY, `ui.build.bake.preparing.pictures` (11 s): the real program compiled at 48 kHz, an edit, the service: said until the first stage, and never at the full rate. Three breaks, each red. MEASURED, Linux. Lint clean.
**The round after, a first reading** (the 28, A's two v3, `fp-followup`, `fp-true-stop-v2`, `fp-own-keys`, K's shards 7e4fa9d6, C's keys 706338cb, this): **the whole default tier 1103 of 1103 (1286 s), `asan` 494 of 494.** MEASURED, Linux, ended 18:03 UTC (my local 85f752f). Without B's v4, whose case (`QualityBakeTest`) C's keys turn red until B's own patch. The line that counts comes when B's shared program and C's refile are in.
To read: VER-E.
