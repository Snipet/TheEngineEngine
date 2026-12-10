# Pops under Maps: what the shipped builds should do on the overrun, and where the burned bang stands (P)

The lead's item C, 10 Dec. U2 found (docs/handoffs/u2-tune-dead-rows.md, "Pops under Maps, sourced") that 65 of the
73 shipped Maps builds state Pops above 0, but Maps never reads Pops, and none of the 73 states any Overrun fuel.
U2's T1 proved it bit for bit. This page is the proposal and the measurements behind it. No file is changed by it.

## The measure

- **The clip:** G's `content/scenarios/pops/pops-overrun-fuelled-burned.json`, from the listening pack's line 105:
  in neutral, three blips to about 6000 rpm, each followed by a lift (3.6 to 5.4, 6.1 to 7.9, 8.6 to 10.4 s). Only
  its first event's spec is varied.
- **The tool:** `tee-render --build B --scenario S --out W --csv C`, with `--sim` pointed at the tree named.
- **A bang:** a new `exhaust.bangTime` with `exhaust.bangEnergy` over 0 inside a lift (or anywhere, where "whole"
  is said). Its energy is summed.
- **Its loudness:** the 30 ms after it at the listener (camera Tailpipe, the archetypes' default), against the
  0.25 s before it.
- **The measure sees bangs where the pack hears them:** the spark-cut clip on `flat-plane-v8-45` (whole render) gives
  204 bangs on 74d46356 and 199 today, and the limiter clip on `inline-five-turbo-rally` gives 196 and 200.

## On today's tree (sim c9681433), three builds

| Build | Maps, no Overrun fuel | Reference ECU, Pops 0.1 / 1.0 | Maps 0.05 / 15 deg, 0.1 / 20 deg | Maps 0.2 / 30 deg | Maps 0.5 / 35 deg |
|---|---|---|---|---|---|
| hot-hatch-16-16v | 0 | 0 / 0 | 0 / 0 | 9 bangs, 40.5 J, +0.6 dB | 9, 212.8 J, -0.6 dB |
| v10-52 | 0 | 0 / 0 | 0 / 0 | 1, 13.6 J, -2.8 dB | **0** |
| straight-six-twin-turbo-30 | 0 | 0 / 0 | 0 / 0 | 1, 3.3 J, +0.7 dB | 0 |
| first.json, the clip as the pack runs it (0.25 / 30 deg) | | | | | 0 bangs, 0 J, the whole render |

So "a little, as 0.1 did under the reference" has no target to match: the reference ECU's Pops make no burned bang
here, and the burns Maps does make stand under 1 dB above the engine at the tailpipe.

## Where it stopped: the trees

The lead's bounded job: render the pack's line 105 on the tree where the clips landed (74d46356, 25 Nov 23:23), and
bisect if it banged there. Today's tools (host ef1715f6) load every older sim tree used here.

1. **Line 105 on 74d46356, exactly as the pack runs it** (`first.json` and the clip as they were at that commit):
   **0 bangs, 0 J** over the whole render. With today's `first.json`, it is also 0. **So by this measure the clip
   never made a burned bang on the overrun.** Either the measure misses what the pack heard there, or the pack's
   judgement heard something else (the engine's own overrun). Per the lead's rule, there is nothing to bisect for
   that clip.
2. **The V10, at the same two trees (lifts only):**

   | Maps fuel / retard | 74d46356 | today |
   |---|---|---|
   | 0.2 / 30 deg | 1 bang, 16.1 J | 1 bang, 13.6 J |
   | 0.5 / 35 deg | **10 bangs, 207.3 J** | **0** |

   That one count did change, so it was bisected over the 26 commits touching `sim/` since 74d46356:

   | Commit | Bangs | Energy |
   |---|---|---|
   | 823e45cd | 10 | 207.3 J |
   | **98d0dc4d** "ecu: the idle valve's proportional part reads the speed alone, not its rate (X-032: the turbo six's idle hunt)" | **0, the first** | |
   | 2c4624e5, the steward's revert of 98d0dc4d | 0 | |
   | f6e9b77e, 89963aee, 2f6bbbeb, b927619c, today | 0 | |

   **The revert did not bring the count back.** So 98d0dc4d is where it first went to 0, and some other commit between
   98d0dc4d and 2c4624e5 keeps it at 0. That window (26 Nov, 00:18 to 03:28) holds:
   - the listener's burst key (5dc80fc4);
   - the stopped engine's configuration (393519ea);
   - the exhaust's settle and heat (9e52a186, e6ae3a8b, 5941904e, e7088e2b);
   - the split headers (9c107de6, e0bdc69f);
   - the intake walls (62732766);
   - a telemetry bit (cc934603). Not bisected further: the lead
   asked for the first zero, and no cause is offered here.

## Corrected by N1 (docs/handoffs/n1-overrun-bangs.md; the lead, 10 Dec 22:41)

- **Why line 105 is silent.** Under the baked spark (`sparkAuto`), each charge's spark is computed again from the
  formula. Its dilution terms add back about 40 deg for an overrun charge's burned share, undoing the clip's 30 deg of
  retard. All 123 fuelled overrun charges of first.json's clip are lit before the top: no late fuel, and 0 J to the
  pipe. The measure was right, and the mechanism had a hole.
- **The V10 at 0.5 / 35 deg is a sometimes row**, so it must be read as a rate over copies, never one copy. Over 17
  temperature copies it banged in:
  - 11 at 823e45cd;
  - 7 at 98d0dc4d;
  - 8 at the revert;
  - 8 today, and 2 with today's V10 (its re-baked knock table).
  The bisect above, and "the revert still 0", were one copy each. They do not name a commit that stopped it.
- **A bang that reaches the pipe is small at its mouth** (L's measure): 213 J is -1.0 dB rms against the engine.
- **Ruled:** the content values wait until N1's mend (i) lands at least. Mend (i) keeps the overrun's spark retarded
  under `sparkAuto`. The silent class may land as it is. Nothing else in the lists changes.

## The proposal (its shape stands; its values wait on a bang that sounds)

- **Which builds,** by the generator's car and exhaust classes:
  - **Silent** (Overrun fuel 0, as a stock ECU cuts its fuel): economy-four-15, three-cylinder-10-turbo, v6-35-na,
    pushrod-v6-38, vr6-28, kei-660-triple-turbo, v6-35-twin-turbo-pickup, the three diesels, and
    big-block-74-pushrod-v8 (the automatic muscle car).
  - **A little** (a factory sports exhaust's overrun): the tubular and tuned exhaust classes and the sports classes.
    These are flat-plane-v8-45, flat-plane-v8-39-twin-turbo, air-cooled-flat-six-36, hot-hatch-16-16v,
    supercharged-v8-62, v10-52, v12-65, two-stage-cam-20, twin-cam-roadster-18, straight-six-32-high-rev,
    four-cam-v8-50, big-bore-70-pushrod-v8, turbo-four-20-gdi (and first.json with it), straight-six-twin-turbo-30,
    twin-turbo-hot-vee-v8-40, boxer-four-turbo-unequal, small-block-57-carb, and both rotaries.
  - **Bangs:** inline-five-turbo-rally, which already has anti-lag and a spark cut.
- **The generator's rule:** a table by car class (beside `CARS`) giving Overrun fuel and retard for silent, a little
  and bangs. Pops is written 0 under Maps, so the file says what plays. The tune part files follow the rule, because
  they are written from the same tune.
- **Not a bake:** no bake key reads `ecu.overrun.*` or `ecu.pops`. The knock key's field list and the cam key's
  sections (valve, intake, exhaust, boost, engine; fuel kind, grade, octane) leave them out. It is content only: the
  tier, and the five proofs show nothing went stale. Changing an exhaust model would be a bake. Nothing here does.
- **"The 33 on the reference exhaust"** is a miscount:
  - 31 are `parts/tunes/*` files, which hold only the ecu section and so no exhaust. They play on the engine they are
    loaded onto.
  - 2 are X's `combo/pack/v8-pops-*-ecu` files.
  - Every whole shipped Maps build (the 31 archetypes and first.json) runs the Builder exhaust.
