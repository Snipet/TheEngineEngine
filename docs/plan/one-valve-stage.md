# One intake valve nearly shut: a design for the valvetrain lab (owner's report 5.7)

N1, 10 Dec 2026 (written 20:50 UTC by `date -u`), on the lead's ask. Tree read: branch tip 3605efe7, sim c9681433.
`sim/` is closed: this is a proposal for the next sim window, with no code.

**The item** (docs/handoffs/owner-desktop-link-report.md, 5.7): a session building a 2010 Honda Fit wrote, "The
L15A7's low-speed mode barely opens one of the two intake valves. Two-stage cams apply one profile to all intake
valves, so this can't be represented."

**Read first: the premise is wrong for the L15A7.** Honda's own paper on the 2008-model Fit's engines (source 1)
gives the two of them different VTECs:
- The 1.3 L (L13A) has "VTEC that operates with one intake valve inactive".
- The 1.5 L has "high-output VTEC": a low-speed cam and a high-output cam working both intake valves, switched by
  engine speed. In the paper's words: "Where the previous 1.5-L model employed VTEC that operates with one intake valve
  inactive, the new model employs high-output VTEC that is intended to enhance driving performance" (section 4.1).

That 1.5 L is the US 2009 to 2013 Fit's engine. Honda's 2009 Fit specifications (source 4) give 117 hp at 6,600 rpm,
106 lb-ft at 4,800, 10.4:1, SOHC i-VTEC, 16 valves, and the paper's Table 2 gives 88 kW and 145 Nm at the same
compression ratio. The code L15A7 for it is a secondary source's (source 6). So the report's own build (two stages,
a B intake cam on both valves, a switch speed) represents the L15A7 as Honda describes it. Nothing needs changing for
that car.

The one-valve stage is real, though, on other Hondas: the 2003 to 2007 Fit's 1.5 L, the 2008 Fit's 1.3 L, the
VTEC-E and three-stage heads, and the lean-burn K20A. The rest of this page is that model.

## 1. What the valvetrain holds today

- **One lumped curtain.** `sim/valvetrain/area.fm`, `Head::areaOf(n, d, q, L, k)` returns `n` times one valve's area
  at lift `L`. A cylinder's intake is `nIn` valves of one diameter `dIn` at one lift. The count comes from
  `spec.valve.valves` (2 to 5: one, two, two or three intakes). The diameters come from the bore unless stated. There
  is no per-valve state anywhere: no second lift, no second timing, and no swirl or tumble (area.fm says so: "What it
  leaves out: ... the swirl and tumble a port makes").
- **Tables per profile.** `sim/valvetrain/lab.fm` holds ten profiles (intake A and B, exhaust A and B, an auxiliary
  exhaust event, five continuous-lift steps). Each is built into an `AreaTable` of 129 points of total intake area
  over the event, from one `CamShape` (`cam[VT_IN_A]` from `inDurSeat`, `inDur1mm`, `inLift`, `inCentre`, `inFat`;
  `cam[VT_IN_B]` from the B fields). `AreaTable::build` calls `head->areaIn(lift x shape[i])`: every intake valve
  gets the same lift at every angle.
- **The switch** (lab.fm, `control`): stage B is wanted above `stageSpeed` and dropped below `stageSpeed -
  stageHyst`, only with the oil pressure over 100 kPa and the coolant over 10 C. Each cylinder then moves to the new
  stage's table only at an angle where both the old and new tables read zero area (its intake shut), so there is no
  lift jump and no crossfade, and the change goes round the engine in a cycle. The switch is speed only. Load enters
  only the cylinder deactivation (`deacLoad`), not the stage.
- **Telemetry.** `tel.valve.stage` and `tel.valve.lift` exist. The scope's `liftIntake` is one curve.

So the report is right about the model: a stage applies one profile to all of a cylinder's intake valves, and nothing
can hold one valve nearly shut.

## 2. The engines, with sources a person can check

| Engine | The one-valve mode | Switch | What the maker says it is for | Source |
|---|---|---|---|---|
| Honda K20A lean-burn 2.0 L (2000) | "one valve mostly inactive (1mm lift) in the low-speed range" | "about 2000 rpm" | "The combination of this minute lift of one valve and the port shape induces strong swirl flow"; lean limit A/F 23; swirl ratio 3.4 at a mean flow coefficient of 0.288 | 2 (sections 4 and 5.1.1) |
| Honda L13A 1.3 L, 2008 Fit | "VTEC that operates with one intake valve inactive"; the inactive valve's cam phase retarded 20 deg against the previous model | "controlled by the engine speed and load ... In a range where torque is needed, it will switch over to four-valve operation" | swirl, "combustion stability and ignitability during EGR"; the 20 deg retard gave "approximately 5%" more turbulence energy at about 320 deg (ignition) and about 1 % fuel at 1500 rpm, 175 kPa BMEP | 1 (sections 3.2.1, 3.2.2) |
| Honda L15A 1.5 L, 2003 Fit | "VTEC that operates with one intake valve inactive", "controls the amount of lift on one intake valve in the low-speed range to achieve rapid combustion" | not given | rapid combustion | 1 (section 1, Table 2) |
| Honda VTEC-E (D15Z1, 1992 Civic) | one intake valve barely opened at low speed, a 12-valve mode | about 2500 rpm | lean burn | 3 (the SAE paper, title and authors only read), 5 (secondary) |
| Honda three-stage VTEC (D15B, 1995) | 12-valve economy mode, then 16 valves on the mild cams, then the high-lift cam | about 2500 rpm, then about 5200 to 5500 (secondary sources disagree) | lean burn below, power above | 5 (secondary) |

The lift of the nearly shut valve is given once, as "1mm lift" (source 2). The other valve's lift is not given in
that paper. Taking a normal intake lift of some 9 to 10 mm, the share is about 0.1 (my judgement, no source for the
denominator). Every Honda source gives the purpose as charge motion: swirl and turbulence, for faster and more stable
combustion at low flow, a leaner limit and more EGR. None gives a burn duration with one valve against two.

**Others, to the model.** A swirl control valve or flap that shuts one of two intake ports (petrol lean-burn and port-
injected heads) and a diesel's switchable tangential or filling port do the same thing to the air: one path restricted
at low flow, for swirl. To the lumped model they differ from VTEC-E in one respect. A flap throttles the port at every
lift, so it is a share of AREA, while a minute lobe is a share of LIFT (curtain-limited, so smaller at low lift and
timed by its own lobe). I have no source with numbers for those here: named for the class only.

## 3. The smallest model that is true

**The restriction (sourced in form).** A share of the other intake valves' lift in the one-valve mode,
`s` (1 by default: both valves the same, today's model). Stage A's intake table becomes, at each angle,
`areaOf(1, dIn, qIn, L) + areaOf(nIn - 1, dIn, qIn, s x L)`. It is built only when `s < 1`, so at the default the
table is today's to the bit. For a two-valve head (`nIn` 1) it is ignored. Its timing is the first valve's (Honda's
small lobe has its own phase, 20 deg retarded on the L13A; at 1 mm of lift that moves little area, and it would be a
second field).

What it does to the air (computed from area.fm at the default ports, dIn 28 mm, a 9 mm main lift, s 0.1): low on the
flanks both valves are curtain-limited, so the pair flows about 0.55 of today's; at the main valve's peak the minute
valve adds some 15 % of one valve, about 0.57 of the pair's. So at peak lift the intake loses about 43 % of its area.

**A switch that is true to the engines.** The engines above leave the one-valve mode on load as well as speed
(source 1, verbatim above). Today's stage is speed only. With speed alone, a one-valve mode below the switch would
cost full-load torque that the real engine never pays, because the real engine opens both valves when torque is
asked. So the mode needs its own switch, not stage A's:
- `spec.valve.inSecondLift` (the share, 0.02 to 1, default 1: off);
- `spec.valve.inSecondSpeed` (the speed above which both valves open; stageHyst reused);
- `spec.valve.inSecondLoad` (the manifold load above which both open whatever the speed; 0: speed alone).

As its own switch, the mode covers all five engines. With stages off it is VTEC-E or the L13A. Below stage A on a
two-stage build it is the K20A, and the three-stage D15B is the one-valve mode, then stage A, then stage B. It needs
one more profile, stage A with the share (`VT_IN_A1`: ten profiles to eleven, twenty tables to twenty-two). Each
cylinder moves to and from it at the angle where its intake is shut, as a stage does now.

**The burn: owed, and not sourced in numbers.** With the restriction alone, the one-valve mode is only a weaker
engine, and nobody would build that. What the real engine gains is charge motion. Today's burn length
(`sim/combustion/combustion.fm`, `burnDur` and `burnBase`) takes the bore and stroke (`burnK`), the fuel's burn speed,
the burned share, the manifold pressure, the compression ratio and the speed. It takes no turbulence or swirl
term, and its residual tolerance (`d50` 0.56) is fixed. A factor on the burn's length while the one-valve mode is in
(and on `d50`) would be the natural input. But nothing I can check gives the number:
- Honda's 5 % is turbulence energy for a 20 deg cam change between two one-valve designs, not one valve against two.
- The K20A's A/F 23 lean limit is credited to the swirl port, the chamber, the piston crown, the plugs and the cam
  timing together.
- The swirl ratio 3.4 has no burn time beside it.

So I propose the restriction alone, named as that: "one valve nearly shut: the area only; its swirl's faster burn is
not modelled". The burn factor waits for a source with a burn angle or a COV against swirl, one valve against two.

## 4. Predictions, before any code

On the report's Fit (the appendix: 73 x 89.4 mm, 10.4:1, stage B 252/214/0.365 in at 110, switch 4,400 rpm,
hysteresis 300; stage A the template's):
- **With the field at the L15A7's own value:** that value is 1 (it has no one-valve mode: "Read first", above). Identical to the
  bit, at every speed and at idle.
- **The same build given a one-valve mode as the 2003 Fit 1.5 L or the L13A has it** (share 0.1, both valves open
  above 2,500 rpm or above 0.8 load), at full load:
  - 1500 rpm: within 3 % of today's, because the load gate has opened both valves at full load. Without the gate (speed
    alone), 2 to 6 % less: Taylor's Mach index rises from about 0.13 to 0.22 there, under the knee near 0.6 (Taylor,
    The Internal Combustion Engine in Theory and Practice, vol. 1, ch. 6, recalled, not checked against the page).
  - 2500 and 3500 rpm: the same as today's at full load (both valves open by the gate). Speed-gated alone and held to
    3,500, 10 to 20 % less at 3500 (Mach index about 0.5, near the knee).
  - **Idle:** within the run-to-run scatter of today's. The throttle sets idle air, and the valve's pressure drop at
    idle flow is small. With the restriction alone, nothing makes the idle steadier: the real gain is the burn's,
    which this would not model.
  - **The predicted curve at the switch:** with the load gate, no step at full load, since the mode is already out.
    The change moves to a part-load tip-in, which is where the real engine makes it. Speed-gated alone at full load,
    a step of 8 to 15 % within one cycle at the switch speed: the ear would hear a step (VTEC's own is heard too, but
    this one would sit where the real engine has none).

These are predictions from area arithmetic, not measurements. Each is to be stated again beside its run.

## 5. The cost

- **The null.** At `inSecondLift` 1 the stage A table is today's (the branch is not taken) and no profile is added to
  a cylinder's choices, so every shipped build and the reference run identically to the bit. Any `sim/` change moves
  the program's hash, so the baked tables need P's bake after it, as for every sim window.
- **C (host), the bake keys:**
  - The cam key hashes every visible `spec.valve.*` field by value (host/src/Bake.cpp, `movesCam`). A new field at its
    default would change every shipped build's fields key (`intakeCamFieldsKey`) and void the verified reuse. So it
    needs skipping at its default, as `zeroOptional` skips `spec.fuel.octane` at 0.
  - The knock key reads a fixed list (`kKnockFields`). The one-valve mode moves the trapped charge below its switch,
    so the three fields belong in it, skipped at their defaults.
  - Both are C's, in `host/`, and both are needed in the same window as the sim change.
- **U2 (VALVES):** one row group, "One intake valve", with the share, its speed and its load, shown only when the head
  has two or more intakes. The stage's picture would draw the second valve's curve at `s x` the first's. The scope has
  one intake lift today, so either a second scope curve (`scope.liftIntake2`: mine, a hidden scope field) or the
  picture drawn from the fields. A word on screen that its swirl's faster burn is not modelled.
- **Names, by the spec's habits** (`inLift`, `inLiftB`, `stageSpeed`, `deacLoad`): `inSecondLift`, `inSecondSpeed`,
  `inSecondLoad`. Telemetry: `tel.valve.second` (0 or 1, the mode in), beside `tel.valve.stage`.
- **Tests (mine):**
  - the null: every archetype at default, and a build at `inSecondLift` 1 with the speed and load set, bit-identical;
  - the area: the table at s 0.1 against areaOf's sum;
  - the switch: a cylinder changes only with its intake shut, and the speed and load gates with their hysteresis;
  - the predictions above, at full load.

## 6. Recommendation

1. Fix the record first: the L15A7 is Honda's high-output VTEC (two cams on both intake valves), so the report's own
   build already represents it. Tell U4 or whoever answers item 12 of that report.
2. Build the one-valve mode as a restriction with its own speed and load switch only if an owner wants the
   VTEC-E or L13A family. It is a mild cost (one profile, three fields, C's two key lines, U2's row), and the null is
   cheap to keep.
3. Leave the burn until a source gives a burn angle or a COV for one valve against two. Without one, the mode is
   honestly "the area only", and it will show what it costs, not what it buys.

## Sources

1. Tagishi, Sato, Kawaguchi, Hagiwara, "Development of i-VTEC Gasoline Engine for 2008 Model Year Honda FIT", Honda
   R&D Technical Review Vol. 20 No. 1, April 2008, pp. 6 to 14 (Tables 1 and 2; sections 1, 3.2.1 to 3.2.2, 4.1 to
   4.2). https://global.honda/en/technical-review/PDF/020-1/20-1_6e.pdf
2. Niizato, Hayashi, "Development of New 2.0L Lean-burn Engine", Honda R&D Technical Review Vol. 12 No. 2, October
   2000 (sections 4 and 5.1.1, Figs. 6 to 9). https://global.honda/en/technical-review/PDF/012-2/012-2_45e.pdf
3. Horie et al., "The Development of a High Fuel Economy and High Performance Four-Valve Lean Burn Engine", SAE
   920455, 1992 (VTEC-E). The title and authors only: the paper itself was not read.
   https://saemobilus.sae.org/content/920455
4. Honda, "2009 Honda Fit Specifications and Features" (hondanews.com: 117 hp at 6,600, 106 lb-ft at 4,800, 10.4:1,
   SOHC i-VTEC, 16 valves).
   https://hondanews.com/en-US/honda-automobiles/releases/release-2ab78518acacd5d25ee5ba004c34bc93-2009-honda-fit-specifications-and-features
5. Wikipedia, "VTEC" and "Three-stage VTEC" (secondary: VTEC-E's and the D15B's switch speeds; the sources disagree
   on the D15B's upper switch). https://en.wikipedia.org/wiki/Three-stage_VTEC
6. Wikipedia, "Honda L engine" (secondary: the code L15A7 for the 2009 US Fit's 1.5 L).
   https://en.wikipedia.org/wiki/Honda_L_engine

Sources 1 and 2 were read in full from Honda's PDFs (text extracted locally). Sources 4 to 6 were read through search
results only. The page does not depend on 5 and 6 for anything but the switch speeds and the engine code.
