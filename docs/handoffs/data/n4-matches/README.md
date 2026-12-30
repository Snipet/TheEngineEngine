# The four twin-scroll petrols as played for section 27 of `docs/handoffs/n4.md` (N4, 30 Dec 2026)

Scratch builds, NOT content. For a second hand to play as they are.

**The tree they were played on:** b8aa4a4, the window's 23 in the lead's order (`docs/plan/integration-queue.md`, 30 Dec 16:11; `sim` 42261eba), then N2's five by plain `git am`: `n2-stage-law` 010529dc, `n2-scroll-feed` a5d419af, `n2-stage-split-case` 6b9be387, `n2-scroll-feed-ui` 701b7a6d, `n2-scroll-feed-apply` b3d36e13 (`sim` 3ad8c481).
**The "as it stands" column** is not here: the 23 without N2's five, with `p-window-bake.HELD.patch` eb0cdd04, the archetypes' own files.

Each file is the archetype on that tree with the lines named below, and with its OWN `ecu.maps.camIn`, `camInKey`, `knockLimit`, `knockLimitKey` (and `stillKnocking` where it has one): `cams.py`'s own `bake()` (spark, cam, spark again) on `sim` 3ad8c481 with that build. The sentences are `docs/handoffs/twin-scroll-feed.md`'s.

| file | changed against the shipped file, beside its tables | from |
|---|---|---|
| `m.vee.one`, `m.six.one`, `m.flat.one`, `m.four.one` | nothing: N2's code runs a twin scroll on one collector as one scroll | 3e |
| `m.vee.match` | `boost.turbEta` 0.75; `exhaust.primaryTo` [0, 2, 1, 3, 1, 3, 0, 2]; `exhaust.collectorTo` [0, 0, 1, 1] | 3p: "The two V8s are on their sources' divided manifolds, both scrolls fed (2: AMG's 1+4 / 2+3 for the hot vee"; the numbers from 3b |
| `m.flat.match` | `boost.turbEta` 0.75; `exhaust.primaryTo` [0, 1, 1, 0, 2, 3, 3, 2]; `exhaust.collectorTo` [0, 0, 1, 1] | 3p: "for the flat-plane, the pairs 3b used"; the numbers from 3 (A). `collectorTo` is mine, by the vee's. Its maker's pairs: not found |
| `m.six.match` | `boost.turbEta` 0.75; `boost.scrolls` Single scroll | 3p: "The six has two mono-scroll turbos (BMW S55 / S58)" |
| `m.four.match` | `boost.turbEta` 0.75; `boost.scrolls` Single scroll; `boost.turbAR` 0.40; `boost.gateDiameter` 0.0223 | 3l: "A40E: A/R 0.40, eta 0.75"; the gate from 3b's sweep and A45E. The A/R is chosen against the maker's curve |
| `m.six.40` | as `m.six.match`, and `boost.turbAR` 0.40; its gate the model's own | 3p's six, the column "A/R 0.40" |
| `m.vee.40`, `m.vee.45` | as `m.vee.match`, and `boost.turbAR` 0.40 or 0.45; its gate the model's own | 3p's hot vee, those columns |

**The pull:** `car.gearbox` set to 0 (Manual) on ALL twelve, the shipped ones too, the ratios left as they are. From rest in first on the paddle at 0.35 pedal, up at 2600 rpm to sixth; then 1500 rpm held by the pedal for 60 s, `exhaust.heatSettle` and `boost.heatSettle` each raised once at 25 s and at 40 s; then the pedal at 1. The torque is `tel.engine.torque`, the mean over 0.15 s either side of the moment the speed is first passed. Heat free from the warm start.
**Settled:** held from 3 s after the start, pedal at 1, the two counters raised at 3 and 5 s, 100 s more, the last 20 s.
The probes themselves: `docs/handoffs/patches/wip-n4-stand4-NOT-FILED.patch` (held19.cpp, held20.cpp).
