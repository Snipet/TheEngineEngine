# G: the night's two longest in entries of their own, with a TIMEOUT and a COST (`patches/g-night-costs.patch`)

**Status: FILED; K's GO (00:29Z, 31 Dec); in the window's order after `n1-click-day-night`.** CMake lines alone: `tests/sim/exhaust/CMakeLists.txt`, one commit `b739cecb` over the
window's assembled order. That order is the 23, then `g-rebuild-seeds` 2c8964b0, `h2-idle-nights` 1dad8e6e,
`h2-idle-cold-start` 701f00ce, `g-tail-one-moment` 8249916b and `n1-click-day-night` a3aefb07; `tests` cb235855
before it. The patch's sha256 is `6837602cffe45fe753426f74717768315014fa87563716cf44873c8d77057d1d`. No case, source
or bound is touched.

## Why (K's timing, 31 Dec, ctest at -j4 as the soak runs them)

| entry | K's machine | slowest class | old TIMEOUT | COST |
|---|---|---|---|---|
| "a tail bore typed while idling is not heard over a whole cycle" | 1547.6 s | some 2170 to 3100 s (two thirds of the TIMEOUT is 2400) | 3600 | none |
| "every part a rebuild switches is the one built from the start: flags and settled sound" | 942.6 s | some 1320 to 1890 s | 3600 | none |

With no COST, each started by its number, not first.

## What it does

- **Both leave `catch_discover_tests`' `[nightly]` spec by name** (`~"..."`) and come back as `add_test` entries of
  their own. They keep their discovered names ("exhaust." and the case) and labels (exhaust, engine, junction or
  rebuild, nightly), so a list or a filter that named them still does.
- **TIMEOUT:** the whole cycle's 5400, over one and a half times the slowest class's 3100. The switches' 3600 as before.
- **COST:** the whole cycle 2000, the switches 1500, over the idle's long rows' 1000, so ctest starts them first among
  the night's. The figures are K's to set: K reads the patch.

## Checked (31 Dec, on the assembled order with it)

- `ctest -N -L nightly` lists 18 exhaust entries before and after: neither is lost or doubled.
- Each name appears once in all of `ctest -N`.
- `--show-only=json-v1`: the whole cycle TIMEOUT 5400, COST 2000, LABELS engine, exhaust, junction, nightly; the
  switches TIMEOUT 3600, COST 1500, LABELS engine, exhaust, nightly, rebuild.
- Each entry's command selects its one case ("1 matching test case"); the discovery's spec now matches neither of them
  (0).
- lint: ok. Not run here: the two cases themselves (26 and 16 minutes); their code is unchanged.

## A CARD, for later and not this patch: why the whole cycle takes 26 minutes, and what would halve it

**What it is:** 3 builds (`first`, the roadster, the hot vee), 75 starts 80 samples apart, each start run twice (typed
and left alone), each run 9 s of audio. That is 450 runs and some 4050 s of audio; 1547 s at -j4 is some 2.6 times
real time.

**What would halve it, by reading, none measured:**
- **Fewer moments by night.** 75 starts 80 samples apart cover 6000 samples, a whole cycle at idle. 25 starts 240
  apart would be a third of the runs. The question is whether the worst start is still found: the night's bound was
  drawn from 75, so the 75's spread would say how many a third would miss.
- **The cycle cut where the bore's write cannot be heard.** Each run is 4 s before the write and 5 s after. The
  corner is read only after the write, and the move lands within the glide's time constant (0.2 s). If the 5 s after
  could be 1.5 s, a run would be 5.5 s, not 9: some 40 % less. That changes what the case reads, so its bounds would be
  drawn again.
- **The left-alone run once a build, not once a start.** It is the engine at the same start without the write. If its
  corner over the window after 4 s does not hang on the start (to be shown on the 75), one run a build would do:
  nearly half the runs.

## Taken (the lead, 00:16Z, 31 Dec)

Passed on to K (its reader) and P. The window's order may take D's `d-clutch-hold-v2` (`sim/vehicle` and its tests)
and perhaps a mend of H2's for the reference's ECU before this. Neither should touch
`tests/sim/exhaust/CMakeLists.txt`. If P finds this does not go on by plain `git am` at its place, I refile; nobody
merges by hand. The card is for after the windows, measured before it is proposed. Addresses for next time: K
`session_01LFAGgPuDhrgAnggttDA8nH`, P `session_01LFAGgSHzU6yna9jNWSn93D`.

## K's GO (passed on by the lead, 00:29Z)

Plain `git am` on the assembled order. K compared every exhaust entry before and after by json-v1: 21 either way. The
only differences are the TIMEOUT 3600 to 5400 on the whole cycle, the COSTs 2000 and 1500, and the argument after the
name (the discovery's `--order decl` against `--durations yes`: nothing for an entry of one case). The names equal the
discovered ones to the byte, and the labels are the same sets. 1103 entries by day and 269 by night, unchanged. A
renamed case cannot drop out silently: the entry exits 2 and is red. The COSTs stand: the tail bore first, the
switches second, then the idle rows; K keeps its next round's under 1500.
