# Item 20: a governed diesel's reference turbo matched at its rated speed (N2, 10 Dec; a patch file, scratch only)

The lead's ruling (22:46 UTC), on D2's sources (docs/handoffs/d2-x059-sources.md): "the reference boost's flow scale
reads the rated speed for a governed diesel that states one", its own commit after (B).

## The patch

docs/handoffs/patches/n2-item20.patch, one commit (sha256 bbfcd420...), made on:
`3605efe7 + d-item15-stage1.patch (ten, sha256 00ec13bc...) + k-item19.patch (three, as it stood 22:54)`.

- **sim/engine.fm**, at the reference turbo's control: `mTurbo` is
  `1.2 · vTotal · ratedSpeed · 9.5493 / 120 · 0.9` where `fuelUse != 0 && spec.ecu.governor != 0 &&
  spec.ecu.ratedSpeed > 0`, the same gate as the ECU's `redlineFor`. Everywhere else it is the reference's `mRef`, to
  the bit. `boost.control` reads `mTurbo`.
- **The voices keep `mRef`.** My judgement: their input (`exh.mdot / mRef`, engine.fm:1126 on the scratch tree) is
  the exhaust's flow as a share of the engine's, a level for the sound, not the turbo's match. So item 20 moves no
  voice.
- **tests/sim/calibration/boost/GovernedTest.cpp**, in calibration.boost.warn: the V8 truck's torque at 1200 rpm as a
  share of its plateau (1600 rpm) must exceed 0.95. Its class, the Scania DC16 (SCA0837), makes 1.00 there.

**To rebase when (B) is in k-item19.patch:** the one context line `const float mRef = 1.2f * vTotal * ecu.redRpm ...`
becomes (B)'s `redRef`. The patch's own lines are unchanged: mTurbo falls back to whatever mRef (B) leaves.

## Measured (10 Dec 22:55-23:03 UTC)

**Predictions, written before the build:** at 1200 rpm, full pedal, against `main`:
- v8-truck +14 to +16 %;
- marine-v12 +23 to +27 %;
- classic +3 to +5 %;
- pickup-tuned and both truck-15l-six builds under +10 %;
- at rated, all six within 1 %;
- the hash: exactly these six move.

**1. The six by harness** (`--rpm 1200,<rated> --settle 2 --measure 0.5`, the default 8 s warm-up at 1200; three sim
trees: the branch's tip sim/, the base above (i19), and the base with item 20 (c20)):

| build | 1200: main / i19 / c20 N m | c20 against main | rated: main / c20 N m |
|---|---|---|---|
| diesel-v8-truck | 2997 / 3122 / 3129 | +4.4 % | 3156 / 3143 (1900) |
| diesel-marine-v12 | 2889 / 3595 / 3683 | +27.5 % | 3560 / 3529 (1800) |
| diesel-mechanical-classic | 2151 / 2168 / 2185 | +1.6 % | 2165 / 2164 (2100) |
| diesel-pickup-tuned | 1020 / 1020 / 1038 | +1.8 % | 1210 / 1212 (2900) |
| truck-15l-six | 2598 / 2598 / 2595 | −0.1 % | 2051 / 2051 (2100) |
| truck-15l-six-bobtail | 2598 / 2598 / 2595 | −0.1 % | 2051 / 2051 (2100) |

- Rated within 1 %: right on all six (the largest is the marine V12's −0.9 %).
- The marine V12 is right, at the top of its range.
- The truck and the classic are under my predictions: +4.4 % against +14-16, and +1.6 % against +3-5. On this
  protocol `main` already reaches 130 of the truck's 140 kPa at 1200, because of the 8 s warm-up at that speed, so
  there is little left to gain.
- The rest are right.
- **D2's figures** (D2's own scratch, its protocol) are the second measure: +14.7 / +24.9 / +3.6 % at 1200 for the
  truck, the marine V12 and the classic. They match my predictions, made from the same mRef ratios. On my protocol
  the spool is nearer finished.

**2. The null by hash** (`[.simhash]` in tee-tests-core: every shipped build from its start, 1 s idle, 1 s full
pedal, 1 s off, a hash of both channels' every sample and the engine's speed; `TEE_CORE_SIM` set to each tree):
- the base (i19) against item 20 (c20): exactly six builds differ, diesel-marine-v12, diesel-mechanical-classic,
  diesel-pickup-tuned, diesel-v8-truck, truck-15l-six and truck-15l-six-bobtail;
- the other 161 are identical, sound and speed. Predicted; right.

**3. The case** (protocol: 4 s warm-up at 1200, then 2 s each at 1200 and 1600, 0.5 s means). Its prediction:
`main` near 0.86-0.90, item 20 over 0.97.

| tree | 1200 / 1600 N m | share | case |
|---|---|---|---|
| main (the reference's redline) | 2655 / 3157 (harness) | 0.841 | would fail |
| i19 (item 19's high idle, no (B)) | 2969 / 3147 (the case's own run) | 0.944 | **failed** |
| c20 (item 20) | 3108 / 3148 (the case's own run) | 0.987 | **passed** |

- With (B) in item 19, its base reads as `main` (0.841), so the case fails without item 20 either way.
- I chose the 4 s warm-up after a first protocol (8 s) gave `main` 0.950, which does not discriminate. A 2 s warm-up
  gave 0.728 / 0.799 / 0.834, all failing.

## The whole default tier on the scratch tree (10 Dec 23:05-23:20 UTC)

- **621 of 622**, ref null tests included. Predicted: all but the bake's staleness.
- The one red is host.sim.bakes: the shipped V12's baked tables are not current by the sim's source hash
  (tests/host/EngineTest.cpp:1043, `knockLimitCurrent`). Every sim/ change does this until the bake; it is not
  item 20's.

## Not run

- calibration.boost's groups' time with the new case: it ran 2 s + 2 s + 4 s of engine time; the warn group was about
  11-14 s before it.

## Rebased on K's item 19 with (B) (21 Dec, 17:54-18:02 UTC by `date -u`)

**The patch:** docs/handoffs/patches/n2-item20-029.patch, sha256
c8666371946ac275e9416a09ce9b927daff47f78623f7250634289e0c3e51c56, one commit.
- **Base:** 694da7ce + i-bore-cap + item15-stage2-029 + n1-overrun-mends + g-n1-mend-iii + k-item19-029 (sha256
  e9a623a5..., checked). All applied with `git am` without conflict.
- **The one conflict, as expected:** mRef's line, which (B) makes `ecu.redRef` and whose rpm fraction reads
  `crank.rpm / ecu.redRef`. Resolved with (B)'s mRef kept. `mTurbo` reads the rated speed for a governed diesel that
  states one, else (B)'s mRef. The voices keep mRef, now the uncapped redline's.

**Measured on that stack**, three sim/ trees: before item 19 (g-n1-mend-iii), item 19 + (B), and item 20 on top.

1. **The truck at 1200 rpm**, the 10 Dec protocol (`--rpm 1200 --settle 2 --measure 0.5 --set
   engine.redlineTrim=0`):
   - before item 19: 2703.06 N m, 106.0 kPa;
   - item 19 + (B): 2703.06 N m, 106.0 kPa, identical, so (B) holds;
   - item 20: 3137.3 N m, 140.0 kPa (+16.1 %).

   My 10 Dec prediction for this protocol was +14 to +16 %. That is right at the top, and it matches D2's +14.7 %.
   Without the `--set` the harness reads the same tree at 2996.62 N m (130.05 kPa) before item 19 and with (B), so
   passing a `--set` changes the harness's run. The cause is not traced; both protocols show (B) identical.
2. **The null by hash** (`[.simhash]`, `TEE_CORE_SIM`), item 19 + (B) against item 20: exactly the six governed
   reference-boost diesels move. The other 161 of 167 are identical, sound and speed. Predicted.
3. **The case**, on a build of this tree: item 20 passes at 0.984 (1200 rpm 3109 N m, 1600 rpm 3158). Item 19 + (B)
   alone (engine.fm restored to it) fails at 0.841 (2655 / 3157).
4. **Lint on this tree fails, but not on item 20's lines:** sim/exhaust/duct.fm:602 and :660, the literal 101325 under
   rule 12. The base without item 20 fails on the same file. It is the stack's, not this patch's; sent to the
   integrator.

**Not run on this stack:** the whole default tier, and the ref null tests.
