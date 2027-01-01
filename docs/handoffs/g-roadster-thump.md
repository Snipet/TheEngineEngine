# The roadster's typed muffler thump at 1760: which patch moved it (G, 31 Dec)

**The lead's question (04:40 UTC).** IE-C's listening check on 1d41b0ad found one row near its bound. On the roadster, the muffler's length typed out (0.40 to 0.80 m), the first write's thump in 20 ms reads 0.4523 of the idle's own at 1760 samples on (bound 0.5). The case's own moment, 2160, reads 0.26. Which patch moved it, by how much, and is it the thump that grew or the idle's own that shrank?

**How (MEASURED, Linux).** I ran IE-C's listener, `build.exhaustnightly.listen`, with scratch filters that are not filed: that one row, the roadster alone, at 1760, 2160 and 960 samples on. A scratch print gives the absolute thump and the idle's own beside the share. `sim/` was set to each of the window's 20 sim commits in turn, from its base 45adf5c7 (51c3ec2c) to 4426ef63 (1d41b0ad), with content at 1d41b0ad. Then content was set back to 9a12125a, before the bake. One run each. On 1d41b0ad it reads IE-C's figures: 0.4523 and 0.26.

| sim after | 1760: share (thump / the idle's own) | 2160 | 960 |
|---|---|---|---|
| base 45adf5c7 (and df5fde86, 1baca04f the same) | 0.12 (0.00159146 / 0.0128823) | 0.35 | 0.38 |
| **1332a0d4** heat: the coolant takes the engine's own heat | **0.40** (0.00504422 / 0.0127269) | 0.25 | 0.19 |
| the next eight (idle, vehicle, doubles), unchanged | 0.40 | 0.25 | 0.19 |
| **82d6b6de** the exhaust pipes' walls in double | **0.45** (0.00573716 / 0.0126856) | 0.26 | 0.24 |
| **my nine** (9e0f23d8 to 7df9873c), the idle's 79a6e3fa, the clutch's 92f1df3a | 0.45, the same to six digits | 0.26 | 0.24 |
| sim 4426ef63, content before 1d41b0ad's bake | 0.42 (0.00534867 / 0.0126222) | 0.27 | 0.23 |

**What it says:**
- **It is the thump that grew.** At 1760 it went from 0.0016 to 0.0057 over the window, ×3.6. The idle's own thump fell 1.5 %.
- **None of my exhaust patches moves this row**, not in the last digit at these three moments. I predicted the glide's first patch: a miss. The typed muffler length's first 20 ms are the same before and after `g-junction-step`, `g-rebuild-glide`, `g-rebuild-pack` and `g-three-pass-packed`.
- **What moves it:** HEAT's coolant (+0.28 at 1760); HEAT's walls in double (+0.05); and the content's bake, measured on the whole window's sim (+0.03). As 1760 rose, 2160 and 960 fell (0.35 to 0.26, 0.38 to 0.24). My reading, not measured: the same thump lands at another moment of the cycle, since the engine's heat moves its idle a little. That reading would say the worst over the whole cycle moved a little: IE-C's 0.41 then against 0.4532 now.
- **Is it what a patch meant?** Not mine. The coolant and the walls change the engine's heat, and a typed write's thump depends on where in the cycle it lands. Whether 0.45 of 0.5 is a thing to look at is IE-X's and the lead's, with IE-C's scan from 1680 to 1840: a smooth hill with its top at 1776, 0.4532.
- *Not run:* the other moments; the other rows; the base's own worst over the cycle.
