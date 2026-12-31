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

## To follow on this page

The tier alone on this tree; the entries' times; three builds in their own boxes, with and without; the census by the
code; and whether any bake's rig drives through a clutch.
