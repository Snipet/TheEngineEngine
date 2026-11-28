# Testing: how a soak's red is judged

The lead's ruling of 28 Nov, written down by the steward. It replaces "a second draw before it counts" and "three draws
nightly near the bound", which were both refused.

## Why a single soak cannot judge a row

- The soak runs each combo row once, at the nominal 293.15 K.
- On an unchanged sim tree, a row therefore reads the same number every night. For example, the seven sometimes rows
  of 27 Nov read exactly the same excesses on 28 Nov: 3.39, 2.71, 3.12, 3.16, 3.07, 3.18 and 3.00.
- A second draw at the same temperature is the same number. A row that passes on one tree and fails on the next has
  met a change of tree, not a draw.
- A green log does not mean a known row passed: the soak is also green when Known.h holds the row ("ok (known
  findings only)").

## The rule

1. **The nominal draw only nominates.** A row over its bound and not in Known.h is a candidate, nothing more. Nothing
   is called "made by" a commit on the nominal draw alone, and nothing is called "passed" on a green log.
2. **A candidate is judged by its 17-nudge spread on two trees:** the sim tree of the last green soak, and the tree it
   went red on. Run each on a frozen copy of that tree (below).
3. **The verdict:**
   - **The rate is the same on both trees within the spread:** a sometimes row (the seven of 27 Nov read 5 of 119
     before and 6 of 119 after). It goes into Known.h under its family, with both rates and the date, saying plainly
     "not made by" the change.
   - **The rate moved:** a finding, numbered, with the change that made it (X-065's two read 0 of 17 before and 3 of
     17 after).
4. **When it applies.** A soak can go newly red only when the sim tree changes, and the sim tree changes only in a
   window. So after each window's bake, the first soak's new reds are measured this way before the window is called
   closed.
5. **A "17 draws" figure names the tool that drew it.** Different tools measure different things under the same word
   (below).
6. **A silent record nominates a cure exactly as a red row nominates a finding** (the lead's ruling, 28 Nov 21:26). A
   nightly case's row line names the Known.h records that apply to it and hold none of its failures ("known silent:"),
   and each nightly case ends "known records silent: N of M played"; never a failure. On an unchanged sim tree the
   nominal draw reads the same every night, so the soak's total must be the same number every night: a change in it
   without a sim change is read at once (a judge change that loosens shows there). After a window's bake, the records
   that fell silent are the candidates for "cured", measured at 17 copies, not announced.
   A night's total, from the soak's test log (each nightly case prints its own line):
   `grep -h '^known records silent' LastTest.log | awk '{n += $4; m += $6} END {print n " of " m " played"}'`

## The script: scripts/combo-spread.sh (the judge's own measure, two trees, one table)

```sh
scripts/combo-spread.sh OLD_SIM NEW_SIM "<switches>|<build>|<scenario>[|<event>]" ...
scripts/combo-spread.sh OLD_SIM NEW_SIM --log LastTest.log      # the log's FAILED rows
```

OLD_SIM and NEW_SIM are frozen copies of sim/ (`git archive <sha> sim | tar -x -C <dir>`). For each row the script runs
`[.boundproof]` (or `[.flipproof]` for a flip row) at the 17 nudges on each tree, from a scratch folder of its own, and
prints one table:

    row | event | nominal old new | over of 17 old new | median old new | bound old new | d median/bound | Fisher p | word

- A copy's value is the named event's worst window, which is the judge's own measure; without an event, the copy's
  worst window. The 17 nudges include the nominal 293.15 K, printed as "nominal": the draw that nominated the row.
- The word is "moved" where the median moved by at least 10 % of the bound, or the counts differ at Fisher's exact
  p < 0.05; else "same rate". It decides nothing else.
- It is not run by ctest or CI.

Its acceptance (28 Nov 17:11; frozen trees efec3052, just before item 20, and 3ba103f4):

| row | event | nominal | over of 17 | median | bound | word |
|---|---|---|---|---|---|---|
| valve+boost+sound / turbo-six / pull | shift 3-2 | 2.18 to 3.39 | 2 to 2 | 2.18 to 2.32 | 2.67 | same rate |
| as built / rotary-twin-na-side-port / tour | limiter | 1.74 to 2.62 | 0 to 15 | 1.79 to 2.61 | 2.35 | moved |

The nominal draws on 3ba103f4 (3.39 and 2.62) are exactly the CI soak's values on that tree.

**Not this measure: tests/sim/combo/spread.sh.** It counts tee-fuzz --play's first "excess:" line, the excess at the
run's single largest step wherever it falls (v.stepExcess). That is at or below the judge's measure, and it does not
judge a row. Its own head and its first line of output now say so. For the same two rows on the same trees it reads 2
to 1 (medians 2.06 to 2.10) and 0 to 3 (1.52 to 2.10). Figures made with it are listed in the queue (28 Nov).
Since X-068 (28 Nov) it differs from the judge in its bound too: tee-fuzz (tools/, closed in this window) still bounds
a row by the reference's WHOLE-RUN excess, not the judge's per-event reference, so nothing quotes tee-fuzz's bound as
the judge's. Moving tee-fuzz to the per-event reference is on the next window's list.

## The command underneath (X's spread, `[.boundproof]` in tests/sim/combo/ComboTest.cpp)

A row as a soak prints it, `combo | <switches> | <build> | <scenario> | ... | excess E of B`, is run as follows. The
two `<tree>`s are each a frozen copy of sim/ at that commit (for example `git archive <sha> sim | tar -x -C <dir>`).

```sh
DTS="-0.15 -0.13 -0.11 -0.09 -0.07 -0.05 -0.03 -0.01 0 0.01 0.03 0.05 0.07 0.09 0.11 0.13 0.15"
# a switch triple on an archetype:
TEE_SIM_DIR=<tree>/sim BOUNDPROOF="<build> <scenario> <switches joined by +>" BOUNDPROOF_DT="$DTS" \
  build-dev/bin/tee-tests-combo "[.boundproof]"
# a corpus row as built ("as built" in the soak's line):
TEE_SIM_DIR=<tree>/sim BOUNDPROOF="corpus <build> <scenario>" BOUNDPROOF_DT="$DTS" \
  build-dev/bin/tee-tests-combo "[.boundproof]"
```

- It prints the reference's whole-run bound (twice the lowest of its five copies), then a `window | dT | event | excess
  | at | over/under | bound | basis | check` line per event per copy (check: the failure an over window made, `click` or
  `click-shift-cut`): since X-068 each window is judged against its own bound,
  twice the reference's excess at the same event (basis `event`), by time where the reference has no event of that
  name (`time`), or the whole run where neither (`whole run`). A row's rate is the number of its event's `over` lines
  out of 17.
- A flip row (scenario `flip`) uses `FLIPPROOF="<switch index> <archetype>"` with the same `BOUNDPROOF_DT`
  (tests/sim/combo/SwitchTest.cpp).
- scripts/combo-spread.sh does the two runs and the count together (above).

## What the soak's log shows (from 28 Nov)

- The soak tier keeps its test log every night (the artifact tests-linux-x64-soak, seven days). Its LastTest.log holds
  every row's `combo |` line, green or not.
- Each line ends with `excess E of B`, the row's worst excess over its firing periods against its bound; since X-068
  the window nearest its own bound and that window's bound, followed by `| fallback by time` or `| fallback to the
  whole run` where a window had no reference event of its name.
- That worst excess is the row's worst WINDOW, while Known.h matches per EVENT. So a known row can read over its bound
  here and still be "ok (known findings only)".

The first such log (run 46155625398, 73924cf3):

- 2280 rows carry an excess and a bound; 415 read n/a.
- 167 sit at or over 0.85 of their bound. 43 are over it, all known.
- The three highest, all known:
  - the rally five's tour as built, 4.25 of 2.49;
  - the small four's pull with custom+wallHeat+ecu, 4.12 of 2.82;
  - the flat-plane V8's pull as built, 3.19 of 2.33.
