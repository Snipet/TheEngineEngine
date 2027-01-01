# The petrols as played for section 32 of `docs/handoffs/n4.md` (N4, 31 Dec 2026)

Scratch builds, NOT content. The tree: as in `../n4-matches/README.md`: b8aa4a4, the window's 23, N2's five (`sim` 3ad8c481). Each file is the archetype with the lines below and its OWN knock and cam tables by `cams.py`'s `bake()` on that tree.

| file | changed, beside its tables |
|---|---|
| `m.vee.z80`, `m.vee.z75` | `exhaust.primLen` 0.20 x 8, `colLen` 0.06 x 2; `boost.size` 0.80, 0.75 |
| `m.six.short`, `m.six.s45` | `primLen` 0.17 x 6, `colLen` 0.06 x 2; the second also `scrolls` Single, `turbEta` 0.75, `turbAR` 0.45 |
| `m.four.s50` | `primLen` 0.14 x 4, `colLen` 0.06; `scrolls` Single, `turbEta` 0.75, `turbAR` 0.50, `gateDiameter` 0.0223 |
| `m.four.s45` | the same with `turbAR` 0.45 |
| `m.four.s47` | the same with `turbAR` 0.47 (section 45) |
| `m.six.s40` | `m.six.s45` with `turbAR` 0.40: out, it flutters (section 44) |
| `m.v6.short` | `primLen` 0.185 x 6, `colLen` 0.06 x 2 |
| `m.five.short` | `primLen` 0.22 x 5, `colLen` 0.06 |
| `m.three.s10` | `primLen` 0.10 x 3, `colLen` 0.06 |
| `m.three.z70` | the same with `boost.size` 0.70: the owner's second variant (section 43) |
| `m.three.ar41` | its pipes left; `turbAR` 0.41: the window's (section 43) |
| `m.rotary.short` | `primLen` 0.17 x 2, `colLen` 0.06 x 2 |
| `m.kei.short` | `primLen` 0.14 x 3, `colLen` 0.06: NOT proposed, it adds a flutter |
| `m.kei.own`, `m.boxer.own` | nothing: their pipes are left |
| `m.flat.match` | its pipes left; `turbEta` 0.75, `primaryTo` [0, 1, 1, 0, 2, 3, 3, 2], `collectorTo` [0, 0, 1, 1] |

The pull adds `car.gearbox` 0 and `car.clutchTorque` 5000, on today's builds too.
