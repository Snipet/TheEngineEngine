# N3: an independent check of item 15 stage 1 (the engine breathes the stated air)

N3, 10 Dec 2026, from 22:29 UTC (`date -u` before each stamp). On the lead's ask of 22:28. A scratch worktree at
3605efe7 with docs/handoffs/patches/d-item15-stage1.patch (sha256 00ec13bc..., checked) applied by `git am` (ten
commits, tree 779c2716, checked), then d2-x085.patch (sha256 8bff9bc5..., checked). Nothing leaves the machine but this
page. One local edit in the scratch tree, not in any patch: my probe (tests/sim/calibration/balance/Balance.cpp) takes
"default" as the Spec's own defaults (the default V8) instead of a build file; it is hidden ([.balance]) and does not run
in the default tier.

## Predictions, written 22:31 before any measurement

The builds: the default V8 (the Spec's defaults: reference intake, exhaust, valves and combustion, model 0 throughout),
economy-four-15 (lab valves, intake model 1, the builder exhaust, Fuels combustion with Woschni's walls), bike-superbike
(lab intake and valves; the reference exhaust and the reference combustion, fuel.model 0). Full pedal on the dyno, three
speeds each, stated outside 101325, 85000 and 70000 Pa, the air's temperature unchanged. The air's ratio, p / 101325:
**0.839** and **0.691**. Every ratio below is against the same build and speed at 101325.

1. **Trapped air a cycle.** Physics: a naturally aspirated engine's VE against the outside's density does not change with
   the pressure (the sound speed and so the tuning are the temperature's; the flow losses scale with the density as the
   pressures do), so the trapped air goes as the air: 0.839 and 0.691.
   - Default V8 (no waves): **0.839 and 0.691 within 0.5 %**; VE against the outside unchanged.
   - Economy four (waves in both pipes, whose impedance and density stage 2 still makes at one atmosphere:
     exhaust/duct.fm:347-348): **above the air at its tuned points**, up to +5 to +7 % at 70 kPa and +2 to +3 % at 85
     (N1 measured 0.732 against 0.681 at 5000); at the air within 1 % where the overlap's pressure is negative.
   - Superbike (waves in its intake only): between them, **0 to +4 %** over the air at 70 kPa.
2. **IMEP.**
   - Default V8 and superbike (the reference combustion: heat share 0.60 + 0.20 pPlenum / 101325, burn length growing
     below 0.8 of it): the air times the share's fall (0.963 at 85, 0.923 at 70) and a little burn length: **0.80 to
     0.81 at 85 kPa, 0.61 to 0.63 at 70** (N1's arithmetic), plus the superbike's wave excess.
   - Economy four (Fuels, a constant share; Woschni's walls going as p^0.8 against the charge as p): the trapped air
     times about **0.993 at 85 and 0.985 at 70**.
3. **FMEP.**
   - Default V8 (the reference friction, a curve in speed alone): **1.00**.
   - Economy four (Chen and Flynn, the ring term as the cycle's peak pressure): **-2 to -3.5 % at 85, -4 to -7 % at 70**,
     the least at the highest speed (the speed terms grow).
   - Superbike: whichever friction it carries; if Chen and Flynn, smaller falls than the four's (high speed).
4. **BMEP (the torque).** Below the IMEP's ratio, because friction does not fall with the air (and pumping, net in the
   IMEP, falls only about as the air): torque ratio = (r_IMEP IMEP - r_FMEP FMEP) / (IMEP - FMEP).
   - Default V8: **0.77 to 0.79 at 85, 0.55 to 0.59 at 70**, lower at the higher speeds (friction's share grows).
   - Economy four: **0.82 to 0.83 at 85, 0.66 to 0.69 at 70** (above the V8's: no 1-atm combustion calibration).
   - Superbike: **0.76 to 0.79 at 85, 0.53 to 0.58 at 70** (the reference combustion and a large friction share at
     high speed).
   Why torque is not the air's ratio: the friction's share (none of it but the ring term falls), the pumping against a
   thinner outside (it falls with the air, so it barely moves the ratio), and the reference combustion's calibration by
   one atmosphere (N1: n1-item15-read.md), which takes 4 % at 85 and 8 % at 70 from the two model-0 burns.
5. **The energy ledger** (released - walls - work - (H_out - H_in) - dU, my probe): closes within **1 %** of the fuel at
   every pressure on all three. Nothing in the books reads the outside.

## 1. The mechanical run

(pending)

## 2. The physics

(pending)

## 3. What reads wrong at altitude, not on stage 2's list

(pending)
