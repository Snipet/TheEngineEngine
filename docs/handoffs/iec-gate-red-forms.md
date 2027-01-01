# The gate's red, played on four simulators (IE-C, 31 Dec 2026)

**The question (the lead, 13:46 UTC):** `combo.nightly` triples 12 of 16 is red on B's tree `ebad0742` (N3's shard 2): boost.model+fuel.model+car.model / turbo-six-mild / pull, the click at the lift. Is it D's `d-clutch-closing`, and which of its three forms?

**How:** one release build of `ebad0742`'s own `tee-tests-combo`, the same program four times side by side on one machine, 13:50 to 15:03 UTC. Only `sim/` changed (`TEE_SIM_DIR`), and in it only `vehicle/vehicle.fm`. Each run had its own directory of references. `content` was B's, so P's keys are stale on the three simulators that are not its own. Nothing was run twice.

| `sim/` | Tree | The entry | The row, by its first copy |
|---|---|---|---|
| D's third form, as pushed in A | d872f13f | RED | 4.43 of 2.48 |
| D's second form | d8d468db | RED | 4.43 of 2.48 |
| D's first form | 45684c2d | RED | 4.43 of 2.48 |
| D's file out: 1d41b0ad's own `sim/` | 4426ef63 | green | 1.83 of 2.47 |

**The three forms are one here.** All 120 rows of the entry print the same on the three, but for the time they took, and the red row's 40 copies are the same to the last digit printed. So neither the launch helper's line of the third form nor the second form's change brought it: what the three share, the closing's law, moved the timing across.

**N3's figures are read again to the digit it gave:** the median over 40 copies 1.18 of the bound (2.920 of 2.477), 30 of 40 over, the first copy at 1.79.

**What else moved, D's file in against out:** 13 of the 120 rows, all with car.model on, all in the pull; none of the 84 rows without it. One of the 13 changed its verdict, the red one. Of the other twelve some read higher and some lower (small-four with intake.model 1.91 to 1.94; v8 with ecu.model 3.43 to 2.68).

**Not shown here:** that the click is old. That is N3's and D's, by many timings of the shift; this entry plays one timing. This measure says only which file moved that one timing.
