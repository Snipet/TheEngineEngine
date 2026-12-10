# Item 15 stage 1: N1's owner's read (intake and the ECU's barometer) and the two combustion questions

N1, 10 Dec 2026, 21:21 UTC (`date -u`), on the lead's ask of 21:18. Read in a scratch worktree: the branch at 2aa33cfa
with `docs/handoffs/patches/d-item15-stage1.patch` (four commits) and `d-item15-stopped-air.patch` applied
(`git am`, clean). Measured with `build-dev/bin/tee-dyno --sim <that tree>/sim` on build copies in my scratchpad.
Nothing under `sim/` is touched. The integrator's page is `docs/handoffs/d-item15-stage1.md`.

## The sites, each in a line

Every change at my sites puts `outside()` where the literal 101325 stood. Each is right only if every reader that
turns the runners' gauge waves back into absolute pressure adds the same outside. It does:
- the cylinder's port pressure is `ppI = fmaxf(outside() + 2 bI + zI qI, 8000)` (core/cylinder.fm:419, also patched);
- Engine hands one `pa` to the intake, the ECU, the cylinders and their valves, the walls and the exhaust
  (engine.fm:386-396).

| Site | Verdict | Why |
|---|---|---|
| intake.fm:49, `pAmb` and `outside()` | right | The member is zeroed with the module, so a rig that builds the intake alone reads 101325 as before. Engine always hands it; env.pressure's range (50 to 110 kPa) keeps 0 out of a build. |
| intake.fm:137, `pEnds = outside()` | right | At reset the runners' open ends (individual throttles' "manifold") stand at the outside, as the plenum does. Under 101325 it is the old line to the bit. |
| intake.fm:270 and :342, `pg = pPlenum - outside()` | right | The runners are linear waves about the outside: their far end is driven by the plenum's gauge, and the cylinder adds the same outside back (above). At 70 kPa a plenum at the outside reads gauge 0, so the waves rest, as they should. |
| intake.fm:310, `pOut = fmaxf(pBox + box.p, 8000) - outside()` | right | `pBox` is absolute (`spec.env.pressure`, or the machine's or model 0's absolute boost), and `box.p` is "Pa above the air outside" (airbox.fm:49). Their sum is absolute, less the outside a gauge, so the trumpets' supply is the right gauge at any altitude. The 8 kPa floor stays absolute, as the cylinder's. |
| intake.fm:332, `pEnds += (outside() + pSum / np - pEnds) ...` | right | The ends' mean gauge plus the outside is the absolute "manifold" the ECU reads under individual throttles. It glides as before. |
| ecu.fm:28, `pAmb` and `outside()` | right | As the intake's: zeroed, guarded, handed by Engine (engine.fm:395). |
| ecu.fm:321, `in->ambient = outside()` | right, and wanted | Ecu1 reads two things from it. `load = manifold / ambient` (ecu1.fm:194) is the axis of every map but a formula spark: the cam map, lambda, the boost by gear and the knock table's index under Maps. `over = manifold - ambient` (ecu1.fm:217) is the over-boost cut's boost over the air. At altitude wide open is load about 1 again, so the baked cam map's full-load row is the one read. Its bake read manifold over 101325 at sea level, the same number there, so the bake stays consistent. The over-boost cut reads boost over the real air. |

One line left at one atmosphere is mine to keep, and I would: **ecu1.fm:195, `loadRef = manifold / 101325`**, the
formula spark's axis. Its use is the spark's, and the spark's limit is the end gas's absolute density (knock), not
the throttle's share. A thinner charge at altitude knocks less and takes more advance, which an absolute axis gives
and a relative one would not. Measured below: at 70 kPa the economy four is asked 0.6 to 0.7 deg more (13.85 against
13.22 at 3000 rpm, 17.84 against 17.12 at 5000), with no knock either way.

## Question 1: the default V8's IMEP falling more than the air (0.61 to 0.63 against 0.69)

It is the reference combustion's calibration by one atmosphere, not physics said by accident. The arithmetic
accounts for all of it. The reference's charge heat (combustion.fm, `walls` 0) is `0.60 + 0.20 x pPlenum / 101325` of
the fuel's.
- Wide open the plenum goes from about 100 to 69 kPa (the page: 31 kPa down), so the share goes from 0.797 to 0.736:
  a factor 0.923.
- Its burn length `44 + 11 x max(0.8 - pPlenum / 101325, 0)` goes from 44 to 45.3 deg (about 3 % more), a small
  further loss.
- 0.691 (the air) x 0.923 = 0.638, less the burn's share: the measured 0.613 to 0.627.

That share and that burn length were made for the throttle. A low manifold at sea level means part load: more burned
gas drawn back, a slower and leakier burn. At altitude wide open, the manifold over the outside, and with it the
residual (the exhaust's back pressure falls with the air too), is a full-load engine's. The physics of a thinner charge
is mild and runs the other way for the flame:
- the laminar flame speed rises slightly as the pressure falls (Metghalchi and Keck's pressure exponent is
  negative, the reason the allow-list keeps their p0);
- the turbulent burn barely cares;
- the walls take a slightly larger share. With Woschni's coefficient as p^0.8 and the charge's heat as p, the share
  goes as p^-0.2: about +8 % of a share of some 20 %, so about 1.5 % of the work.

The real number for a naturally aspirated engine is the air's, near enough. SAE J1349's correction takes indicated
power as the air's pressure ratio.

My predictions:
- **(a) Kept at one atmosphere:** the reference V8 stays at 0.61 to 0.63 at 70 kPa (and at 0.80 to 0.82 at 85 kPa,
  where the air is about 0.84). Wrong by some 8 % at 3000 m, in a direction no engine shows.
- **(b) Stage 2 hands the outside** to the reference's two load terms (the heat share and the burn length read
  `pPlenum / outside`): the V8's IMEP at 70 kPa is 0.68 to 0.70, the air's within a point. The null holds at 101325
  to the bit.

The economy four (fuel.model 1, Woschni's walls, share 0.97 constant) already falls with the air (0.696 at 3000 rpm,
measured below). That is the check that (b) is the physics.

I'd take (b) for the heat share and the burn length, and keep the formula spark's axis absolute (above). That
combustion.fm line is the combustion's owner's (H's file, mine to propose). Same for ecu1.fm:195's comment, "the
reference's formulas go by 1 atm": the spark yes, the efficiency no.

## Question 2: the economy four's friction falling 4 to 6 %, and its 5000 rpm point above the range

Measured (economy-four-15, full pedal, 8 s settle, sea level against 70 kPa; the patched tree):

| | 3000 rpm: 101325 / 70000 Pa | ratio | 5000 rpm: 101325 / 70000 Pa | ratio |
|---|---|---|---|---|
| manifold (kPa) | 99.6 / 68.4 | 0.686 | 98.7 / 67.2 | 0.681 |
| trapped charge (mg) | 399 / 280 | 0.700 | 415 / 304 | **0.732** |
| IMEP (kPa) | 1332 / 927 | 0.696 | 1412 / 1028 | **0.728** |
| torque (N m) | 140.6 / 94.0 | 0.669 | 141.9 / 97.9 | 0.690 |
| FMEP (kPa) | 132.9 / 124.4 | 0.936 | 170.1 / 162.3 | 0.954 |
| knock retard (deg) | 0 / 0 | | 0 / 0 | |
| overlap pressure (Pa) | -15130 / -11910 | | +514 / +2794 | |

**The friction: expected.** The physical friction is Chen and Flynn's (core/friction.fm), whose ring term is
`fricPeak x the cycle's peak pressure`, the gas pressing the rings on the wall. At 70 kPa the peak falls about as the
charge, 30 %. A fall of 6.4 % (3000) and 4.6 % (5000) means that term is about 20 % and 15 % of the FMEP, its share
shrinking as the speed terms grow. That's the correlation's own physics. The reference V8's friction has no pressure
term (its curve is in speed alone), which is why it is unchanged.

**The 5000 rpm point: a sign, not physics.** My prediction was knock relief (a knock-limited point at sea level
gaining advance at altitude). Wrong: there is no retard at either pressure. The excess is in the breathing:
- the trapped charge falls to 0.732 where the manifold falls to 0.681;
- the overlap's scavenging pressure rises from +0.5 to +2.8 kPa;
- at 3000 the charge follows the air (0.700).

Nothing physical should change a naturally aspirated engine's volumetric efficiency at altitude: the speed of sound and
so the tuning are the temperature's, and the flow losses scale with the density as the pressures do. What does change
in the patched tree is the ducts' own reference. Their acoustic impedance and density are still made at one
atmosphere (exhaust/duct.fm:347-348, `z = 1.4 x 101325 / (c a)`, `rho = 1.35 x 101325 / c^2`, listed in
lint-air.allow as stage 2, G's (a)). So a given volume flow makes waves the size it would at sea level, about 1 / 0.69
too strong against the mean pressure at 70 kPa. Where the engine is tuned (this four's 5000 rpm, overlap pressure
positive), those overstrong waves ram and scavenge too well.

My prediction: with stage 2's ducts handed the outside, the four's 5000 rpm trapped charge and IMEP fall to 0.69 to 0.71
of sea level, and the 3000 rpm point barely moves. It's a confirmation that stage 2 is needed, not a stage 1 fault.

## Summary for the lead

- Stage 1 at my sites: all right; the ECU's barometer line wanted. Keep ecu1.fm:195 (the formula spark) at one
  atmosphere, for knock's sake.
- Q1: a calibration by one atmosphere, not physics. Stage 2 should hand the outside to the reference's heat share and
  burn length (prediction: the V8 to 0.68 to 0.70 at 70 kPa), and keep the spark absolute.
- Q2: the friction is expected (Chen and Flynn's ring term). The 5000 rpm excess is the ducts' one-atmosphere
  impedance (stage 2, G's); the prediction is that it goes when they take the outside.
- What I measured: the economy four, two speeds, two pressures, the patched tree. What I did not: the V8's (b)
  (arithmetic only), any other build, the large diesel's start (D2's with the integrator).
