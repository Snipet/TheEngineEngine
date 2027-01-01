# Why a knock read moves by degrees for a change of one part in 100,000 (S1, for C; VER-F and P read)

Asked by the lead, 1 Jan 2027, 05:17 UTC. A study, no patch. The two points are VER-F's: `v6-35-na` at 3314 rpm, pedal 0.25; `v12-65` at 4257 rpm, full.

## Predictions, written at 05:18:33 UTC from reading alone, before any run

What I read: `sim/ecu/knockctl.fm`, `sim/combustion/knock.fm`, `combustion.fm`; `Rig::point` and `knockRetard` in `host/src/Predict.cpp`; `bakeKnockLimitAt` in `host/src/Bake.cpp`.

1. **No limit cycle: a random process.** Each cylinder has its own retard: up 1.5 to 3 degrees at a knock, down 2 degrees a second. Each charge draws its own heat, spark and burn from the engine's random stream, so whether a cycle knocks is drawn each time. The knocks of a cylinder will come at irregular gaps (the spread of the gaps at least half their mean), about one a second a cylinder once it has settled, by the balance of 2 degrees a second.
2. **The window cuts it short.** The bake takes two windows of 1 s: some 10 to 15 knocks on the V6, twice that on the V12. The read's sd over nudges: 0.6 to 1.5 degrees on the V6, 0.4 to 1.0 on the V12.
3. **The read is a mean over the cylinders that are retarded at that moment, not over all** (`knockRetard`): a cylinder that reaches 0 leaves the mean and lifts it. I expect this to add to the spread where few cylinders knock, and a mean over all the cylinders to be steadier by a quarter or more.
4. **Longer windows:** the spread falls as one over the root of the time: at 8 times the window (16 s) still over 0.2 degree on the V6.
5. **A fixed count of knocks** does no better than the time that holds as many.
6. **A coin:** yes, at the single cycle. The same random numbers are drawn with and without the nudge, so the runs agree until one marginal cycle knocks in one and not in the other; from there the two retards part by a step and the later cycles are other cycles.
7. **The history:** the retard itself. A point starts with the retard the last one left, which sheds 2 degrees a second, so up to 7.5 s, while the read may be taken over the first 2 s, as soon as two windows' TORQUES agree within 1 %. I expect the start's retard to move the read by more than the walls or the manifold do.
8. **A continuous margin** (the end gas's integral at the burn's end, each cycle, with knock control off) will hold within the equal of 0.2 degree in the time the bake spends today.
