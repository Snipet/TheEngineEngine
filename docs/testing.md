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
4. **When it applies.** A soak can go newly red in two ways.
   - **The sim tree changes**, which happens only in a window. After each window's bake, the first soak's new reds are
     measured this way (rules 2 and 3, two trees) before the window is called closed.
   - **The judge changes**, with the sim unchanged, as on 28 Nov, when the restated judge's first soak went red in 21
     rows. Two trees cannot separate that, so before such a change is pushed:
     - the whole nightly tier is played locally under the new judge;
     - each row over that Known.h lacks is measured against its control (item 7) and written into Known.h by that rule;
     - `main` moves only after a soak under the new judge is green.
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
7. **Every 17-copy measurement carries its control** (the lead's rule, 28 Nov 23:07). The control is the same 17 nudges
   with nothing switched on, or with no flip. A measurement states both counts and the two-sided Fisher p.
   - **A finding** is separable from its control (p under 0.05), or has its median over the bound.
   - **A sometimes-row** is over at the nominal draw and not separable.
   - **A row whose control itself goes over** is read against the control's rate, and the bound for that window goes
     back to X.
   - **A control can itself go over in a window of a bang** (the lead's ruling, 29 Nov 03:58 and 04:00). Five copies
     under-sample a bang's spread. Measured on 29 Nov, the steward's 17 copies of each targets baseline's own script
     against its five-copy bound:
     - the dog box's cut and its 2-1 blip: 3 of 17 (5.56 and 5.16 against 5.12; 4.23 against 4.19);
     - wet-traction-on's cut: 2 of 17 (2.05 and 2.02 against 2.00).
     In each, the excess was over by 0.8 % to 8.6 %, every dT 0 was under, and the bound there was twice the lowest of
     the five copies (not "(raised)"). A row there is read against these floors (3 of 17 and 2 of 17), not against
     zero. The other four baselines' controls read 0 of 17: limiter-1, both wet rolling starts and launch-control,
     medians 0.63 to 0.75 of the bound.
   - The lead's stop line of 02:55, "every control at 0 or 1 of 17", was withdrawn at 03:58: it was the wrong test of
     the construction, and the test that stands is this rule.
   - **Not ruled, not built** (the next window's list): whether a bound drawn from the copies' median, or from more
     copies, would serve a bang's windows better.

## The bound (X-068, restated 29 Nov: the lead's rulings of 00:01 and 00:39; combo::windowBound)

- **The reference plays the case's own script.** Each scenario label names the script its reference must play
  (combo::scenarioScript). report() fails a row judged against a reference of another script, and a label no table
  entry names, in every tier, so a new scenario cannot borrow a reference silently.
  - The generator's and the corpus's tour, pull, launch and cold use their own scenario.
  - The targets use their own baseline: the same timeline with the switches under test off (combo::baselineCopy), with
    ecu.pops 0.3 for a cut that sends fuel to the pipe. Since the lead's ruling of 29 Nov 02:55 it is drawn as every
    reference is: five copies at the standard nudges, the bound below. It replaced one run, and for a bang the largest
    of three copies 0.01 K apart, which its own script nudged by 0.15 K went over in 9 and 10 of 17.
  - The flip, dyno, short-key, step, boost-extras, X-001 and X-007 scenarios each have a reference of their own
    timeline, every switch off.
- **The form:** max(twice the lowest of the reference's copies, their highest), so the reference passes its own bound
  by construction (combo::copyBound).
  - A copy with none measured (an excess of -1) has no say: the bound is drawn from the copies that have the figure.
  - The reference line says "(from N copies)" where that is fewer than all, and "(raised)" where the highest copy set
    the bound.
- **The basis, by the kind of event:**
  - by NAME: the reference has an event of that name;
  - by TIME: the reference lacks the name and the SCRIPT makes the event at its own time (the start, a lift, a flip).
    The bound is read from the reference's worst step over the same span;
  - against ANY EVENT: the reference lacks the name and the RUN makes it (a limiter, a cut, a shift the reference did
    not make, a box's change into neutral). The bound is the reference's worst window over any of its events;
  - by the WHOLE RUN: only for a reference with no events.
- Each row's line names every fallback it used ("fallback by time", "fallback to any event", "fallback to the whole
  run"). Each failure names its basis.
- **The soak's wall is read scaled by a gauge, never bare** (the lead's ruling, 29 Nov 14:03). The runners differ
  in speed by nearly a factor of two, and that swamps any change the code makes.
  - The gauge is host.sim.nightly, which has nothing of combo in it.
  - From the sim window's long run on (the push of 1 Jan with `k-host-night-split-v2`), host.sim.nightly is 25
    cases: C's two Economy-bake cases of 31 Dec ran inside it that one night (53049823445) and are
    host.sim.nightly.workers since. Its seconds from then on are not the table's below, which were read on older
    contents. The reference for the 25 is the window's own soak: its part's host.sim.nightly seconds and the
    bench's CPU line, said here when it ends. Until then, the one figure by measure: 1972 s on 53049823445 part 2's
    runner (the whole 27 took 2335.69 s there; the 25's share by K's split run, 1197.09 of 1418.39 s).
  - The scaled wall is the soak job's wall x 620.57 / host.sim.nightly's time in that run. 620.57 s is its time in
    run 46190870701, the reference runner.
  - To read the gauge from a run's LastTest.log (tests-linux-x64-soak), take the "Test time =" line that follows
    "Testing: host.sim.nightly".
  - The runners come in classes. The soak job's bench step ("The bench, quickly (the soak's runner)") prints the
    CPU on its "Machine:" line. A class does not fix the gauge: the same EPYC 9V74 gave 829.89 s one night and
    1040.75 s another. Read the gauge from each run; never take it from the class. The classes seen so far:

    | CPU (the bench's "Machine:" line) | gauge | runs |
    |---|---|---|
    | AMD EPYC 9V45 | 546.33 s | 48617836085 |
    | Intel Xeon 6975P-C | 615.59 s to 647.23 s | 46190870701, 47021643503, 47267469036, 47648050181 |
    | AMD EPYC 9V74 | 829.89 s, 1040.75 s | 46261040820, 46434047348 |
    | Intel Xeon Platinum 8573C | 843.24 s | 48356101301 |
    | Intel Xeon Platinum 8370C | 984.61 s | 46750278717 |
    | AMD EPYC 7763 | 1136.72 s to 1144.75 s | 46233999457, 46316180618, 47518722751, 47834907140, 48084313272 |

  - The gauge leaves up to about 8 % between classes. On the one sim tree (c9681433, 30 Nov to 10 Dec), EPYC
    7763 runners scaled to 4824 to 4883 s, Xeon runners to 5004 to 5097 s, and the EPYC 9V45 to 5218 s. That is
    inside the 900 s line, so a rise of that size across classes is not a finding. The spread is between classes
    at both ends of the gauge: one faster than the reference class (the 9V45, 546.33 s, at 5218 s scaled) as well
    as ones slower (the 7763, about 1140 s, at 4824 to 4883 s). Compare a night with nights of its own class before reading
    a trend.

  - The bench's CPU line names the class a run drew. It cannot stand in for the gauge, because the bench
    understates the spread: v8 free-revs at 1657, 1983 and 2262 ns is x1.20 and x1.37, where the gauge is x1.34
    and x1.83. Scale by the gauge, and record the CPU beside it.
- **The reference wall for the ruled judge is 4860 s, scaled.** The two soaks of f4788590 give it:

  | run | tree | job wall | gauge | runner vs reference | scaled wall |
  |---|---|---|---|---|---|
  | 46190870701 | 7c9f9b44 (the first restatement) | 5296 s | 620.57 s | x1.00 | 5296 s |
  | 46233999457 | f4788590 (by hand, [soak]) | 8867 s | 1136.72 s | x1.83 | 4841 s |
  | 46261040820 | f4788590 (scheduled, main) | 6521 s | 829.89 s | x1.34 | 4876 s |

  - The two f4788590 runs scale to within 35 s of each other, so the gauge works.
  - The ruled judge is about 440 s cheaper than the first restatement, not dearer. The 5154 s that stood here was
    arithmetic, built up from estimates, and is retired.
  - Both f4788590 runs gave the same rows, apart from the timing fields: 0 over that Known.h lacks, 126 known-only,
    and 139 of 251 known records silent.
- **The reference with the window's nightly step is 5090 s, scaled** (the lead's go, 10 Dec 22:42). The soak has
  configured, built and run the application's tree since cc4b0201 (k-window-soak), which costs about 230 s:

  | part | raw | scaled |
  |---|---|---|
  | the window's nightly step (six shell.window.* tests) | 176.9 s | 174 s |
  | the application's configure and build | 19 + 38 s | 56 s |

  (On `claude/funkgui-029` the window's nightly step has eight tests since 17 Dec: `shell.window.resize.full` and
  `shell.window.detached.minimised` joined the six, about 29 s more on the lead's 4-core container, 12.5 s and
  16.3 s. The row above is the measure of the six and has not been taken again.)

  So 4860 + 174 + 56 = 5090 s. This was ONE NIGHT ON ONE CLASS: C's [soak] 48647053042 on c7b1aa8e, a Xeon 6975P-C at
  gauge 630.34 s, scaled wall 5337 s. It held until the night of 21 Dec.
- **The reference from the night of 22 Dec is 5444 s, scaled** (the lead's go, 21 Dec 15:40): the mean of the three
  scheduled nights with the window's step and `ui.build.reverse --except build.tunenightly.` in (U2's 5aef6a1d),
  all on the 316f9b30 code, two classes:

  | night | run | class | gauge (host.sim.nightly) | scaled wall |
  |---|---|---|---|---|
  | 18 Dec | 50270164845 | EPYC 9V74 | 846.38 s | 5222 s |
  | 19 Dec | 50470650312 | EPYC 9V45 | 524.50 s | 5690 s |
  | 20 Dec | 50608190964 | EPYC 9V45 | 572.49 s | 5421 s |

  For the eye, not in the mean: 21 Dec's scheduled night 5050 s (EPYC 7763, gauge 1153.55 s), and two long runs on
  push the same day, 9ca5572b 5217 s (EPYC 9V74, 830.64 s) and dc68fc63 5548 s (EPYC 9V45, 552.35 s).
- **The line is 15 minutes:** a scaled wall more than 900 s over the reference is read at once: 6344 s (5444 + 900)
  for a soak that carries the window's step, from the night of 22 Dec (5990 s, from 5090, before it), and 5760 s
  (4860 + 900) for one that does not.
- **A wall prediction names the gauge it assumes, or is given scaled.**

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

- It prints the reference's whole-run bound, then a `window | dT | event | excess | at | over/under | bound | basis |
  check | raised` line per event per copy.
  - The check is the failure an over window made, `click` or `click-shift-cut` (`-` from `[.flipproof]`).
  - The last field is `raised` where the reference's highest copy set that window's bound, else `-`.
- Each window is judged against its own bound, max(twice the lowest of the reference's copies, their highest), above.
  The basis is `event`, `time`, `any event` or `whole run`.
- A row's rate is the number of its event's `over` lines out of 17.
- A flip row (scenario `flip`) uses `FLIPPROOF="<switch index> <archetype>"` with the same `BOUNDPROOF_DT`
  (tests/sim/combo/SwitchTest.cpp).
- scripts/combo-spread.sh does the two runs and the count together (above).

## What the soak's log shows (from 28 Nov)

- The soak tier keeps its test log every night (the artifact tests-linux-x64-soak, seven days). Its LastTest.log holds
  every row's `combo |` line, green or not.
- Each line ends with `excess E of B`, the row's worst excess over its firing periods against its bound; since X-068
  the window nearest its own bound and that window's bound, followed by `| fallback by time`, `| fallback to
  any event` or `| fallback to the whole run` where a window had no reference event of its name.
- That worst excess is the row's worst WINDOW, while Known.h matches per EVENT. So a known row can read over its bound
  here and still be "ok (known findings only)".

The first such log (run 46155625398, 73924cf3):

- 2280 rows carry an excess and a bound; 415 read n/a.
- 167 sit at or over 0.85 of their bound. 43 are over it, all known.
- The three highest, all known:
  - the rally five's tour as built, 4.25 of 2.49;
  - the small four's pull with custom+wallHeat+ecu, 4.12 of 2.82;
  - the flat-plane V8's pull as built, 3.19 of 2.33.

## The window's scripts: wait for a state, with a bound (FLK, 17 Dec)

- **A script waits for a state, with a bound; it does not sleep and assert.** A check read at a fixed time after an
  edit or a key flaked on slow machines (`shell.window.edits`, 11 to 17 Dec; docs/handoffs/flk-window-edits.md).
- `T await <what> <op> <value> within <s>` (app/Script.h) names what an `expect` names, and `quality` (-1 while a
  QUALITY change is made). It is read after each frame; the script's clock stands still meanwhile, so no later line
  acts first. Past `s` seconds it fails with the value last read and the wait; held, it prints its wait.
- `expect` stays for a state that holds whenever it is read (the oil warm, the stage at idle), and is read before any
  later line acts. A bound is a few times the slowest wait on a loaded container. tee-headless refuses `await`.
- **A wait must be able to fail: read first that the thing is NOT so.** A check the engine satisfies without the edit proves
  nothing (31 Dec: `valve.inPhase < 0.5` after "range 0" was read where the cam map asks for no phase at all; `valve.stage
  == 1` after "pedal down" was read with the stage still in from the floor before). Read the other state just before the
  edit, at the same speed. And read a figure that depends on the speed with the speed HELD, not as the engine passes: a rev
  limiter set by the script holds a floored engine (tests/shell/scripts/valve-edits.txt). "Sent" alone proves the way to the
  host, not that the engine heard: hold it where the edited figure and the file's own give different answers.
- **What undoes a check comes at a later time than the check.** Lines of one time act in one frame, before the frame's checks
  are read: a `set` at the check's own time has the engine on its way when it is read, and only on a late frame.

## A script runs whole, or its run fails (M3, 22 Dec)

- Every run with a `--script` ends with a line such as `script: 8 of 8 lines run, 6 of 6 checks`, whether the script has
  checks or not, and **fails for each line it never ran**, naming its number. (Before, a window on slow frames could stop at
  the script's `end` with its last checks never made, and say "0 failed".)
- So a test's script must be able to finish. tee-headless given `--frames` or `--seconds` runs exactly that long: a script
  longer than that now FAILS there. In the window, a line after the window has closed fails too.
- Past its `end` the window's run goes on until the last line is read. If no line is read for 10 s, it stops and fails.
- `end` is no line: it is not counted.
- **A line that could not do what it says fails the run, by its number**: a parameter nothing has, a build that does not
  open, a quality with no simulator, a line that is the other program's (`wheel` and `shot` do nothing in the
  window; tee-headless has no window), a press outside the window. A key or a `windowkey` that does not exist is refused before the run starts.
  (Before, these were a note or nothing, and the run said ok.)
- **A new test must read the verdict.** ctest ignores the exit code of a test that has a PASS_REGULAR_EXPRESSION: a pattern
  that names only what the test is about passes a run that said FAILED. So either give no pattern (the exit code judges), or
  end the pattern with the verdict: `tee-app: ok` (in the window, with `${_exited}` after it) or `tee-offline: ok`.
- **A key that must be held is held over frames, not over times alone.** Each `await` lets the script's clock run on for a
  frame, so on slow frames "key down" and "key up" can come due in one frame. Put a few `print`s between them: the line
  after a `print` waits for the next frame (tests/shell/scripts/valve-edits.txt, the stop).

## A long run: keep the turn alive, or make the run resumable (K, 23 Dec; X's finding)

- **A session's container is reclaimed when the session is idle, and a background job does not count as activity.** X
  lost its container four times on 23 Dec: at about 00:56, after 07:37, at about 11:40 and at about 12:30. It was not
  memory: X's sampler read 919 MiB of 16 GiB and a load of 3 at its last sample before the fourth. Each time, X's session
  had ended its turn and was waiting on a background job. K's container went the same way between about 02:25 and 03:29
  the same night, idle on two background watchers.
- **What a restart takes:** every process of the session (background jobs, watchers, a build or a ctest run in flight),
  the shell's state, and anything only in memory.
- **What it left, in the restarts seen so far:** the files on disk: the repository's working tree and its worktrees,
  the scratchpad, a build tree as far as it got (ninja picks up where it stopped), and unpushed commits. That is what was
  seen, not a promise: a container that is replaced rather than restarted keeps none of it, so push what matters.
  Always kept, outside the container: what is pushed, CI's jobs on GitHub, and a reminder scheduled with send_later or a
  scheduled task.
- **So, for a run longer than a few minutes, either:**
  - keep the turn alive: wait on it in the foreground, in steps of at most ten minutes (each step a command that returns),
    with a check-in about every 20 minutes as the backstop (send_later), so that a lost container is noticed; or
  - make the run resumable: its results written to disk as it goes, so that the same command after a restart carries on
    from the last entry done (ctest's `--rerun-failed`, or a script that skips what it has), and say in the run's line
    that it was resumed.
- **After a restart, check before carrying on:** what was running (its output file says how far it got), what was
  pushed since (`git fetch`, the branch's log), and the CI runs since; then start again only what was lost.

## When main moves: the checkpoint (the lead's rule, written down by K, 23 Dec)

- **A tip T moves to main when all of these hold:**
  - T's own fast jobs are green, none replaced: linux-x64, macos-arm64, windows-x64 and, since 23 Dec, linux-x64-asan
    (the interface's tests under AddressSanitizer: build.yml's asan job, the owner's yes of 23 Dec);
  - a long run (linux-x64-soak, `[soak]`) is green on a commit L at or under T whose eight counted trees (sim, content,
    host, tools, app, shell, scripts, assistant) are T's, tree for tree (`git rev-parse L:<tree>` against T's);
  - only reviewed commits under `ui/` and `tests/` (and documents, and `.github/`, which no tree counts) lie between L and T;
  - **and, whenever any `ui/` or `tests/` commit lies between L and T: the nightly-labelled `ui.` entries are run on T
    itself, by the lead, before main moves** (the lead's ruling of 23 Dec 16:20). The fast jobs leave the nightly label
    out, and the long run played L's tree, not T's, so without this nothing plays them on the commit that goes to main:
    `ui.build.reverse` runs every default `ui.build` case last first, `ui.build.enginenightly` and `ui.build.valvesnightly`
    listen through `tests/ui/build/Listen.h`, and the `*.pictures` and `ui.frame.text.over.N.pictures` entries are
    nightly too (26 on 23 Dec). Their count and any red go in the queue's line for the move; a red holds main as a job's
    red does.
- **main moves to T, not to the branch's head.** Once T's jobs have ended, a later push cannot touch them (a newer push
  replaces only jobs still waiting), so reviewed `ui/` and `tests/` pushes may go above T on the lead's word while T
  waits for its long run. A tip above T whose counted trees are still L's goes to main later on its own four jobs and
  its own run of the nightly `ui.` entries, with no long run of its own.
- **A macOS job cancelled unacquired** ("The job was not acquired by Runner of type hosted even after multiple
  attempts", no step run) is no red: on T alone, once T's run has ended, the lead starts that one job again (each time
  it is cancelled that way: the exception is for the kind of cancel, not a count) and records it. On a tip that will
  not go to main it is left. **When GitHub's capacity notice is on the job** ("Due to capacity constraints, jobs
  targeting macOS arm64 runners may experience longer queue times") and the restarts go unacquired too, they are not
  made every fifteen minutes: once an hour, each recorded, until one gets a runner, and at once if any macOS job of
  ours is seen getting one meanwhile (the pool is seen only through a job of ours in its queue, so waiting to see it
  serving would wait for ever). 23 Dec: T2's macOS went unacquired four times from 19:49 to 21:27, no macOS job on the
  branch having had a runner since 18:52:45; main waited at 028a81d9 and lost nothing.
- **A job started again is safe from a later push only once it reads QUEUED (past its group) or has a runner.** While it
  reads PENDING it waits in its group, and a newer push's job of the same platform replaces it ("Canceling since a
  higher priority waiting request ... exists"). So read the restarted job's state from the API before any word that
  lets a push go: while it is pending, no push goes. (23 Dec: T's macOS, started again at 17:24:25 into an empty group,
  read queued at once, and INSP-1's push at 17:25 left it alone; the word was given on that state, and the rule is
  written so that it is always read first.)

## The fast tier's time: how §3's 90 s is applied, and where the tier stands (the lead's ruling, 24 Dec 02:08; K)

`docs/plan/01-rules.md` §3 stands as written (the owner's word). This is how its figures are read on CI.

- **A grouped entry is split when it is among the last to end on CI's Linux Test step (it holds the tier's tail),
  read from the step's log; its time alone is no reason.** §3's "a grouped entry may take up to 90 s (longer, and it
  is split into two entries, so that ctest's four jobs still pack the tier)" is a packing line. CI does not enforce it:
  the entries' own limit is ctest's TIMEOUT (900 s for `host.sim.cases`, `host.sim.bakes` and "core: the engine's
  cases, one process"). The measure, 24 Dec, from ctest's own start and end lines:

  | job | Test step | host.sim.cases | core: the engine's cases | listen.sim | last to end |
  |---|---|---|---|---|---|
  | a016acf6 linux-x64 (159059526566) | 00:46:43 to 01:03:19 | 00:49:02 to 00:50:45 (103.03 s) | 00:53:44 to 00:56:25 (161.52 s) | 00:56:24 to 00:58:26 (121.83 s) | shell.app.bake.2, .3, shell.workspace.all, host.timing |
  | b57cf4c8 linux-x64 (159085659287) | 01:15:15 to 01:38:54 | 01:18:34 to 01:21:14 (160.24 s) | 01:25:20 to 01:29:22 (242.04 s) | 01:29:21 to 01:32:28 (187.19 s) | the same four |

  None of the three held the tail, so a split would have bought no wall and cost a compile and a process start
  (§3's 6.6 CPU-s a process). `host.sim.cases` is not split. If its owner (C) wants a split, it goes by a Catch tag the
  cases already carry, not by a count.
- **An entry's time is read scaled to the reference runner,** with `scripts/test-budget.sh <ctest log> <tee-bench
  --quick table>`, never bare. The same tree read 161.52 s to 280.03 s for "core: the engine's cases" across tonight's
  four jobs (a016acf6's Linux, macOS 179.81 s, Windows 280.03 s; b57cf4c8's Linux 242.04 s): a bare figure judges the
  machine.
- **The whole fast tier is over its §3 figures, and is written here as over, not restated** (24 Dec; the figures stay
  as §3 has them until the owner restates them, with the reason). On a016acf6's Linux job, `scripts/test-budget.sh`
  on its log:
  - the whole tier 4070 test-s against the 2400 cap;
  - the Test step 16.6 min (a016acf6) and 23.7 min (b57cf4c8) against "under 10 minutes on Linux";
  - packages over budget (test-s against budget): shell 730 / 80, core 617 / 80, ui 369 / 80, diesel 224 / 135,
    host 208 / 70, exhaust 201 / 135 (and assistant, vehicle and twostroke over by less).

  The first step is the steward's measured list of shell's 730 and core's 617, entry by entry, with each entry's
  test-seconds and what it guards, for their owners (B for `shell/input`, FP and VER-S for the application's, S1 for
  core). Each owner proposes what moves to `[nightly]` by §3's "what guards most per second". What is left after that
  is the tier's true size, and only then are the 2400 and the 10 minutes taken to the owner to restate.

## A simulator window's rehearsal plays the nightly that reads the simulator (the lead's rule, 24 Dec; K)

- **Before the owner is asked for a window's word, the window's exact stack plays these nightly entries (here, or on
  the integrator's or the lead's machine), and they are green:**
  - the combination's fuzz entries: `combo.fuzz: …` (seeds 1 to 6, random and at the corners) and every
    `combo.nightly fuzz: …` (X-089's two, and seeds 100 to 299 in four entries);
  - every other nightly entry that reads the simulator: all of the nightly label but the `ui.` entries (224 of 251 on
    24 Dec; the 27 `ui.` entries are the lead's on T at the move, as the checkpoint says).
- **"The exact stack" is the commit whose word is asked, not a patch of it alone or the window without its last
  commit.** The seeds are fixed, so a red there is a red of that tree, and a step-through finds its commit.
- **Why (24 Dec):** a016acf6's long run went red on #222 and #224 (six fuzz rows, the guard stopping engines that were
  not diverging); c8c2b694, the guard's own commit, fails them alone. The tier and the nightlies of the valves, core,
  ECU and boost were run on the window, but no one ran the long fuzz, and those two entries would have shown it.

## An entry's room under its limit, whose time a nightly line is, and a break that reaches its program (the lead's rules, 30 Dec; K)

- **Room under a limit:** an entry fits when its time on the slowest runner class a long run has drawn, carried there
  by the gauge (host.sim.nightly's seconds, class against class), is under two thirds of its ctest `TIMEOUT`. "Past
  half, look again" stays as the trigger to review. (30 Dec: "core: the engine's cases' full forms, one process", 1800 s,
  was some 528 s on an EPYC 7763 by the gauge, from 407.45 s on a Xeon 8573C and 292.26 s on a Xeon 6975P-C.)
- **A nightly line is the entry's:** a filing's line for a nightly set comes from `ctest` running the entry (its name,
  its limit, its time), never from the test program run by hand. A program run by hand has no limit and proves no fit
  (30 Dec: an entry that would have timed out in the window's long run was reported "22 of 22" three times).
- **A break in `sim/` must reach the program that runs it, and a break harness proves itself first (the lead's rule,
  30 Dec; VER3's finding).** `build-<preset>/bin/sim` is a COPY of the tree's `sim/`, not a link. The target
  `tee_app_data` makes it (`app/CMakeLists.txt`, `copy_directory_if_different`). It is an `ALL` target and
  `tee-headless` depends on it, so the copy is refreshed by a build of the whole tree or of `tee-headless`, and at no
  other time. It only adds and replaces: a file deleted from `sim/` stays in the copy. A macOS bundle has a second copy
  of its own, `Contents/Resources/sim`, made when `TheEngineEngine` links.
  - **Who reads which `sim/`:**
    - The application's programs read the copy, unless given `--sim` or `TEE_SIM_DIR`. These are the programs on
      `tee_app`'s `findSim` (`app/Engine.cpp`): `tee-headless`, `TheEngineEngine`, and `tee-shell-tests`' cases that
      load an engine without naming a `sim/`.
    - Three kinds of program read the tree's `sim/` itself:
      - `tee-tests-core` reads `TEE_CORE_SIM`, else the source tree's `sim/` (`tests/sim/core/Engine.h`).
      - The simulator packages' tests on `Tee::test` read the checkout's, unless given `TEE_SIM_DIR`
        (`host/test/CMakeLists.txt`).
      - The tools read `--sim`, else `TEE_SIM_DIR`, else the checkout's (`tools/CMakeLists.txt`). So do the `shell.`
        entries that pass `--sim ${PROJECT_SOURCE_DIR}/sim`.
  - **The trap:** a break made by editing the tree's `sim/` without a build, or by binding a broken tree over `sim/`
    alone, never reaches a program that reads the copy. That case then reads GREEN: a false "this break is not caught".
  - **The rule:** make a break in `sim/` in one of three ways:
    - by a build, which refreshes the copy;
    - by the variable the program reads: `TEE_CORE_SIM` for `tee-tests-core`; `TEE_SIM_DIR` (or `--sim`) for
      `tee_app`'s programs, the tools and `Tee::test`'s tests;
    - by binding over BOTH the tree's `sim/` and the build's copy.
  - **EVERY BREAK HARNESS PROVES ITSELF FIRST WITH A CONTROL:** one break known to go red, run the same way before the
    breaks under test. VER3's control: a cam's phase read by the load of the moment turns "a cam's phase rests at a held
    speed" red (`EventsTest.cpp:190`, `tee-tests-core`). If the control stays green, the harness is not reaching the
    program, and none of its greens count.

## The long run in two parts (k-soak-two-parts, on the owner's word)

- Linux's long run is two jobs, `linux-x64-soak-1` and `linux-x64-soak-2`. Each runs the nightly entries of its
  own list, `tests/night-parts/part-1.txt` or `part-2.txt`, with `ctest --preset nightly --tests-from-file`. The
  window's nine and the bench are part 1's. Each part's artifact is `tests-linux-x64-soak-1` or `-2`.
- The two lists together must be the night's entries exactly: `scripts/night-parts.py check` runs first in each part
  and is red on an entry in neither list or in both, or a name the night has not got. A patch that brings a nightly
  entry puts it in one list. When the night changes much, `scripts/night-parts.py deal` deals the lists again from
  `tests/night-parts/weights.tsv` (each weight with its source).
- Each part keeps the single job's `timeout-minutes` of 350. Two thirds of it is 233 min; the Test step prints each
  part's minutes of tests and warns past 224 (233 less the job's other steps, some 9 min). At that warning a third
  part is put to the owner before the next window adds to the night (the lead's ruling, 31 Dec).
- The night counts a commit as had only when both parts have ended, neither cancelled. A red part counts as had, as a
  red single job did: nobody runs a red one again (the lead, 23 Dec and 31 Dec).
- **Nobody asks for `[soak-all]` until the Mac's and Windows' long runs are dealt with.** Each is still one job, and
  with X's judge v4 a night there would run past any job's limit (the Mac has three cores). `[soak]`, Linux's alone, is
  the only long run asked for by a push (the lead's ruling, 31 Dec).
