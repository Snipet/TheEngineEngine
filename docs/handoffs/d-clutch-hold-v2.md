# d-clutch-hold-v2: the dry clutch's law, refiled over H2's cold start, for the tables' window (card D, 31 Dec)

**FILED for VER-E (its reader on this base), P and the lead, by the lead's ruling of 00:13 (`d-clutch-hold` joins
the tables' window) and 00:15 (refile over `h2-idle-cold-start`).** The law, its cases and its measures are
d-clutch-hold.md's. This page says only what differs and what is new. More follows below as it is measured.

**The patches:**
- **`docs/handoffs/patches/d-clutch-hold-v2.patch`**: sha256
  b7f4e33a867fd635d1d5913630158c21224c74d16a23b7ba351068f764d1add1, commit 58ee68f7.
  - It goes over the 23, `g-rebuild-seeds` 2c8964b0, `h2-idle-nights` 1dad8e6e and `h2-idle-cold-start` 701f00ce
    (sim c28f1300, tests 281db795), by plain `git am`.
  - It gives sim 4426ef63, tests 29c0639f.
  - Then `g-tail-one-moment` 8249916b and `n1-click-day-night` a3aefb07 go on plainly: sim 4426ef63, tests 0d44e750.
- **`docs/handoffs/patches/d-neutral-timeout-v2.patch`**: sha256
  1b6b5dc596fd935eccef10ae8ecfb2677bcda8883e61c53481c8f77d68543647, commit 10ae2b9c, over those.
  - 87f5d890 no longer goes on after v2: both change the vehicle tests' discovery spec, and both add entries at the
    CMake's foot.
  - It gives tests 34d35e34.
  - The resolution: the spec keeps both exclusions, `~[clutch]` in each of its two halves. Both blocks of entries
    are kept, the clutch's first. Nothing else.

## What differs from ad473481

- **The sim part's added and removed lines are ad473481's, to the byte** (compared line for line).
  - Only one hunk's context differs: `Engine::configure()`'s head, where H2's cold start writes its lines first.
  - So the sim part's patch-id moves, from 8e684dfa0304 (VER2's) to 39907f6800dd. That is its context, not its
    lines.
- **The order at the head of `configure()`:** H2's forgetting of the idle's learned air comes first, as H2 filed it.
  Then the line `car.m1.forgetTorque();`. Both are above `lastLayout = set.layout`, as H2 asks.
  - **The order does not matter:** `forgetTorque()` writes the car's torque seen alone (`tqSeen`, `tqCycle` and the
    cycle's sums), and reads nothing H2's lines write. H2's reads the layout, fuel, aspiration and size against their
    last values, and writes the idle's learned air alone. H2 said the same (via the lead, 00:32).
- **One case more, by VER-E's LOW** (a hand-set `car.clutchTorque` ignored, and no case failing on it):
  "clutch: a build's stated capacity is the capacity, whatever its engine is seen to make".
  - The NA rotary ships with 350 N m. Flat out in first for 3 s, locked, its capacity is 350.0 (the torque seen 235,
    its estimate 100).
  - With the field ignored, `dryCap()` returning 1.35 × max(estimate, torque seen), it reads 319.2: red. By day, in
    `vehicle.clutch`.

## The three LOW breaks no case holds (VER-E's read), named

- **The estimate halved** (1.35 × the larger of half the estimate and the torque seen): no case fails. Wherever a
  case runs, the torque seen is over the estimate, so the estimate's level is not read.
- **Not put back at a car's reset** (`forgetTorque()` out of `Vehicle::reset()`): no case fails. It does nothing a
  person can see (d-clutch-hold.md). It comes out with my next `sim/` change, by the lead's ruling.
- **"Harmless: fading in 6 s"** (VER-E's third, the fade's minute cut to 6 s): no case fails, since no case holds the
  torque seen through a long cruise by day.

## Entries

- With both patches: **by day 1104, by night 270** (`ctest -N`, the assembled tree), where K counts 1103 and 269
  without them.
- v2 adds `vehicle.clutch` (900) and `vehicle.clutch.nightly` (900). The timeout adds none: it moves one discovered
  entry to its own, by the same name (1500).

## The tier, alone, on the assembled tree with both patches (MEASURED, 31 Dec)

- The tree: the 23, seeds, nights, the cold start, v2, `g-tail-one-moment`, `n1-click-day-night`, then
  d-neutral-timeout-v2 (sim 4426ef63, tests 34d35e34). A full build, 0 warnings.
- `ctest -LE nightly -j4`, nothing else on the machine, 00:56:43 to 01:18:37 UTC: **1102 passed, 2 failed, 0 skipped
  of 1104**. The two are `host.sim.bakes` and `ui.build`, the stale keys, as VER2 found on the round's head (any
  change under `sim/` turns both red until P's bake).
- **The entries' times:**

  | entry | where it was read | time | limit |
  |---|---|---|---|
  | `vehicle.clutch` | in the tier, -j4 | 21.75 s | 900 |
  | `vehicle.engine` | in the tier, -j4 | 43.60 s | 900 |
  | `vehicle.clutch.nightly` | by its ctest entry, alone, after the tier | 51.35 s | 900 |
  | the neutral entry (the timeout's) | the assembled order with 87f5d890 (00:20); not run again on v2 | 229.38 s | 1500 |

## What it moves for a person, three builds in their own boxes, with and without (MEASURED, 31 Dec, 01:24 to 01:28 UTC)

**The trees:** the assembled order without v2 (sim c28f1300) and with it (4426ef63), the same content (f5b5c6ac, not
P's bake). Each build is opened as the application opens it, the default engine, heat free, one run each.

**The three acts:**
- **A launch from rest:** first gear, floored at once.
- **A clutch dropped at 4000 rpm:**
  - the manual: the pedal down, first in, held at 4000, the pedal let go at once with the throttle floored;
  - the dual clutch, which has no pedal of its own: held at 4000 in neutral, then first and the throttle floored.
- **The floored pull in top gear** from a steady 1,500 rpm.

Up the paddles at 95 % of the redline, one shift at least 0.6 s after the last.

| build (box) | act | without v2 | with v2 |
|---|---|---|---|
| **"Try first"** (dual clutch) | launch: the clutch over 5 rad/s; 0 to 100 | 1.49 s; 7.00 s | 1.43 s; 7.00 s |
| | dropped at 4000: over 5 rad/s; 0 to 100 | 0.53 s; 7.07 s | 0.43 s; 7.07 s |
| | top-gear pull: most N m against the clutch; the slip | 427 against 401; **25 rad/s, 2,237 to 2,888 rpm, 3.9 s** | 429 against 571; 2.3 rad/s |
| **the twin-turbo six** (dual clutch) | launch | 0.96 s; 7.94 s | 0.77 s; 7.94 s |
| | dropped at 4000 | 0.61 s; 7.87 s | 0.44 s; 7.88 s |
| | top-gear pull | 598 against 553; **49 rad/s, 2,423 to 3,085 rpm, 4.1 s**; 3,000 to 3,500 rpm in 6.55 s | 613 against 836; 0.0; 3.65 s |
| **two-stage-cam-20** (manual, unblown) | launch: over 5 rad/s; 0 to 100 | 1.07 s; 6.81 s | 0.92 s; **6.66 s** |
| | dropped at 4000: over 5 rad/s, locked by; the revs' least; 0 to 100 | 1.09 s, 0.42 s; 4,102 rpm; 6.93 s | 0.87 s, **0.15 s**; **3,845 rpm**; 6.81 s |
| | top-gear pull | 213 against 206; **46 rad/s, 1,589 to 1,966 rpm, 3.2 s** | 212 against 279; 2.5 rad/s |

- **A person in "Try first" or the six** launches and drops the clutch as before, to 0.01 s. The tyres spin the same
  (1.29 and 3.97 s; 3.70 and 3.98). What they meet is the top-gear pull: no flare.
- **In the unblown manual** a dropped clutch bites harder: it locks in 0.15 s, not 0.42, and pulls the revs down to
  3,845 rpm, not 4,102. It still slips when it should (0.87 s over 5 rad/s). A launch is 0.15 s quicker to 100.
- **VER-E's second hand** agrees on the launches and the drops (the same to 0.02 s on "Try first" and the six; the
  roadster's dropped clutch biting harder).
- **VER-E's pulls are smaller than mine on the window without v2** (the six 21 rad/s for 3.5 s, "Try first" 8.0).
  Its engines read 575 and 409 N m where mine read 594 to 598 and 424 to 427. My trees here are the assembled order
  (not P's bake); in d-clutch-turbo.md they were the 23 with P's bake. VER-E names its cruise before the floor as
  differing.
  - Mine settles at 1,500 rpm in top by a governor for 5 s, then floors.
  - The engines' torque differs by 3 to 4 %, and the six's capacity is 553 either way. The slip's size then follows
    how far over the capacity each engine is, so a 4 % stronger engine gives a slip several times the larger. I have
    not run VER-E's probe.
- **AN ERROR OF MINE, put right before these figures:** my first run of these acts asked an upshift on every block
  over 95 % of the redline. A car that reached it took two shifts at once, and its 0 to 100 read 1.4 s apart with
  and without v2. With one shift at least 0.6 s after the last, the two agree, as above. The first run's figures are
  not used.

## The census and the bake, by the code

- **A first start, the box in neutral:** the clutch passes nothing whatever its capacity. With the gear 0,
  `gearTorque` returns 0 (`vehicle.fm`, `if (g == 0.0f || cap <= 0.0f) return 0`). The cycle's mean and the
  forgetting write only the car's `tqSeen`, `tqCycle` and the cycle's sums, which nothing but `dryCap()` reads.
- So none of the 305 first starts can move. The hash's window drives no car: d-clutch-hold's census read 0 of 306 on
  the guard stack.
- **The bake's rigs:** on the dyno (`set.drive` 0) `crankStep` steps the crank on the bench or the absorber, and
  never calls `car.step`. So no cell can move. P says the chain's engines are on the dyno.

- **The census, run** (TEE_SIMHASH_PARTS=1, one binary, sim c28f1300 against 4426ef63, 01:29 to 01:36 UTC): **0 of
  305 differ**, a lower bound (the hash's window). VER3 runs it too.

## A correction (VER-E's word, 00:58)

The commit says every break is red by day. **One is red by night only: the torque seen never fading**
(`ClutchHoldTest.cpp:107`, the rotary eased off and floored, in `vehicle.clutch.nightly`). The rest are red by day.
No refile for it, by VER-E's word.

## Why my pulls read more than VER-E's (its question, 00:58)

- **My cruise:** up the gears at 0.45 pedal, then a governor to 1,500 rpm, floored some 5 s later; the heat free.
- **VER-E's:** 1,500 rpm held 60 s, the exhaust's and the boost's heat settled at 25 and 40 s.
- So my engine is floored with its exhaust and turbos still warm from the climb. I expect that is the 3 to 4 %; I
  have not measured it.

## Still owed

- The automatics in drive: a card for the turbo window.
