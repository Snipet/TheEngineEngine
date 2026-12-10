# Item 15 stage 2: the two-stroke's piece (T; 10 Dec, 22:51 UTC by `date -u`)

**The file:** docs/handoffs/patches/t-item15-stage2.patch, five commits, sha256 a5274227... (refreshed 23:22 UTC by
`date -u`: commit 5 adds N3's two lines, section 5).

**Where it applies:** `git am` on 3605efe7 + the ten (d-item15-stage1.patch) + X-085 (d2-x085.patch) + **G's stage-2 duct.fm**.
It does not compile without G's file: it writes `seg[i].pAmb`, which only G's change gives a Duct. Until G's file
lands, my scratch tree carries a stand-in that does exactly what I asked G for (sent 22:40). It is in no file here.

**What I asked G for:**
- Duct holds `pAmb` and `outside()` as Valve does, and `Duct::set` reads `outside()` at duct.fm:347 (z), :348 (rho) and :321 (nu).
- Valve's `gk` at :691 is `0.59 z / (1.4 outside())`.

If G names it differently, I follow G's and redo the patch.

## On G's real file (23:41 UTC by `date -u`)

The stand-in is no longer needed. The chain is 3605efe7 + d-item15-stage1 + d2-x085 + g-item17-x060 + g-item15-stage2
(G's, 23:37) + this patch. Each applies with `git am`.

- `tee-tests-core "[air]"`: **10 of 10 pass**. The two failures above were the stand-in's: G's `airToParts` hands
  every four-stroke Duct.
- `tee-tests-twostroke`, whole: **22 of 22**.
- `[.simhash]` over the 6 two-stroke builds: identical with and without this patch on G's tree.
- `scripts/lint-air.py` flags duct.fm:600 and :665 there. Both are G's lines; G has been told.

## 1. The column by the port (cylinder2.fm:263; commit 1)

**What it should be: a volume, stated as one.** It is a tenth of the swept volume, of the header's gas next to the port:
the gas a returning wave pushes back first. That gas sits at the header's mean pressure, which is the outside's. So its
mass follows the stated air.

- `capVol = 0.1 vd`, set at setup.
- The step takes `lastCap = capVol x 1.18 x (pAir / 101325)`. 1.18 kg/m^3 is the judgement's density at the
  reference's 1 atm (and 299 K). The ratio is exactly 1.0 at 101325, so the default's bits stay.
- One line in scripts/lint-air.allow, under its own reason.

**Why not the stated air's own density, `pAir / (287 tAir)`:** it changes the default's bits unless `tAir` is 299 K.

**The case:** "item 15: a two-stroke's column by the port is a volume of the stated air". At 70 kPa the cap is 10.18 mg.
- Without commit 1 it reads 14.73 mg and fails: AirTest.cpp:53, 1 assertion.

## 2. The chamber takes the pressure (chamber.fm, twostroke.fm; commits 2 and 4)

- `ExpansionChamber::air(p)` hands `pAmb` to the pipe and all of its sections (`TS_MAX_SEG`). `build` and `retune` read
  it at `set`.
- `TwoStroke::reset` hands the outside to every chamber, including the ones this engine leaves unused, before `build`.
  So a pressure written while stopped is taken at `configure`, as the cylinders take it.
- `control16` retunes when `pAirSeen` differs from `pSet`, the pressure last tuned for. That covers a pressure written
  while running, with no configure. Before the first step `pAirSeen` is 0 and nothing is retuned.

Commit 4 exists because the walk of every `pAmb` in the core's AirTest found my unused chambers and sections at 0.
Handing them the outside is cheap and keeps the walk's rule as D wrote it.

**The case:** "item 15: a two-stroke's chamber holds the stated air, configured at it and written while running".
Every section's z must equal gamma p / (c a) at the stated pressure. In the running bench the pipe's gas is held at
700 K (`two.tFixed`), so that only the pressure can retune it: with the gas free, the pipe's own warming retunes it
within two blocks anyway, and the case passed with the line removed.

| Without | It fails |
|---|---|
| commits 2 and 4 | AirTest.cpp:75 and :77 (20 of 20 sections off configured, and 20 off running) |
| only the running retune | :79 (20 off) |

## The null and the failures (the scratch tree, everything applied, with the stand-in)

**The null:** `[.simhash]` over every build with "two-stroke" in its name (6) is identical to the bit before and after
the four commits.

| Build | Hash |
|---|---|
| engines/two-stroke-mx125 | 428cc12f24af433a |
| engines/two-stroke-kart | 7146112fa17745b6 |
| engines/two-stroke-road-twin | a13e5c4854262484 |
| engines/two-stroke-triple | c72412d15aa5653d |
| engines/two-stroke-utility | 5afd25f9721ae888 |
| combo/findings/x025-two-stroke-rotary-silent | 5f88a387fc404c8e |

**`tee-tests-twostroke`, whole (nightly included):** 22 of 22 pass (with commit 5).

**`tee-tests-core "[air]"`:** 7 of 9 pass (with commit 5). Two fail, and both failures are the stand-in's, not this patch's:
- "item 15: every pAmb in the program holds the stated air, the schema walked"
- "item 15: a pressure written while running reaches every part within a block, no configure"

Every field they find at 0 is a four-stroke Duct that the stand-in gives a `pAmb` and that nothing hands one:
`exh.b.net.d[]`, `intk.run[]`, `exh.prim[]`, `exh.tail[]`, `exh.sec[]`, `exh.pipe[]`, `exh.mid[]`, `exh.ch1[]`,
`exh.ch2[]`, `exh.cross`. Handing those is G's stage 2 (`airToParts`). No field under `two.` fails.

**Checked** (22:54 UTC): the stand-in alone, without this patch, fails the same two cases on the same fields,
plus `two.ch[].seg[]`, which this patch hands.

## 5. N3's two lines (commit 5; the lead's 23:13)

**Its null:** `[.simhash]` over all 167 shipped builds (parts too, by default the builds), before and after commit 5,
is identical to the bit (101325 Pa, 20 C).

**sim/intake/airbox.fm:58, the air box's density. N1's file: N1 reads this hunk.**
- `rho = 1.204 x (pAir / 101325)`, 20 C as before. `pAir` is a new AirBox field, 0 meaning the reference (card E's
  standalone AirBoxTest never hands it).
- sim/intake/intake.fm hands `box.pAir = outside()` just before `box.setup`. That runs every 16 samples, so a pressure
  written while running is taken at the next one.
- The field is `pAir`, not `pAmb`, so the core's walk does not count it twice; the intake's own `pAmb` is walked already.
- **Its case** (tests/sim/core/AirBoxAirTest.cpp, the superbike, whose box is on): the box's resistance for Q 2.2,
  rho c sqrt(Le / (A V)) / 2.2, at the stated air, configured at 70 kPa and two blocks after 70 kPa is written while
  running. Without the line it reads 1.4475 of it in both, and fails at :38 and :40.

**sim/engine.fm:1232, a two-stroke's carburettor volume flow:** `two.mIn / (1.18 x (spec.env.pressure / 101325))`.
- **Its case** ("item 15: a two-stroke's carburettors draw a volume at the stated air", the mx125, 70 kPa, half throttle):
  12.34 l/s for 10.06 g/s. Without the line it reads 8.525 l/s and fails at AirTest.cpp:98.

Both lines are densities at the reference times the outside's ratio, exactly 1 at 101325. They get two allow lines
under one reason.

**cylinder2.fm:263**, N3's third, is commit 1 (section 1).

## 3. The floor after 1 and 2

**Predicted** (22:47:25 UTC): the waves 0.69 as strong, so the deepest `pAir + 2b` about 9 to 12 kPa. The floor binds on
0 to 1 % of exhaust-open samples. Brake ratio 0.62 to 0.65, with indicated about 0.69.

**Measured** (22:47 to 22:48 UTC; the mx125, full throttle on the dyno, warm, 6500 to 12 000 rpm in 250 rpm steps; the
same scratch counter as the read, never committed):

| | 101325 Pa | 70 kPa, stage 1 | 70 kPa, after 1 and 2 |
|---|---|---|---|
| Floor binds (exhaust-open samples) | 0 of 679 891 | up to 11 % a point | **0 of 680 201** |
| Deepest `pAir + 2b` | 17.2 kPa | -0.6 kPa | **14.5 kPa** (9789 rpm) |
| Torque peak | 9948 rpm, 10.98 N m | 9442 rpm, 7.12 | **9789 rpm, 6.89** |
| Brake ratio, at 9948 / peak to peak | | 0.635 / 0.648 | **0.621 / 0.627** |
| IMEP ratio, at 9948 / peak to peak | | 0.687 / 0.692 | **0.675 / 0.677** |
| Delivery at the peak | 1.003 | 1.045 | **0.988** |
| Pipe gas at the peak | 949 K | 869 K | **900 K** |

The 101325 rows are identical to the read's, to every printed digit.

**What is left: nothing binds.** The deepest suction is 14.5 kPa, shallower than my 9 to 12.

**Where I was wrong:** stage 1's over-strong waves did give something, about 1.7 % of indicated work.
- **Delivery:** the deeper suction had pulled 1.045 at the peak; now 0.988.
- **The ratio:** brake now sits at 0.621 at the sea-level peak's speed, a hair under my range.
- **The band:** with the waves right it moves down 1.6 % (9948 to 9789), not 5 %. Part of the read's 5 % was the
  over-strong waves, and the pipe's gas runs 900 K, not 869 K.

## 4. The cooler pipe: the model or a coefficient? (a design note; nothing built)

**The model's walls:** `hA = hA0 (0.6 + rpm/2500)`, fixed in pressure. At 70 kPa the same heat leaves a charge 0.69 as
heavy, so the walls' share of it grows by 1/0.69 = 1.45.

**Real engines:** Woschni's correlation (SAE 670931, 1967; Heywood, *Internal Combustion Engine Fundamentals*, 1988,
section 12.4) gives h = 3.26 B^-0.2 p^0.8 T^-0.55 w^0.8. Annand's, Nu = a Re^0.7, gives h as rho^0.7. Either way,
the coefficient falls with the gas's density. The heat per unit of charge grows only as p^-0.2: about 1.08 at 0.69,
not 1.45.

**Altitude:** Woschni is known to lose accuracy at altitude (a modified form for plateau conditions, *Frontiers in Energy
Research* 2022, doi 10.3389/fenrg.2022.828215, simulated by lowering the intake pressure), but none of these forms
holds h fixed in pressure.

**So the coefficient should follow the density, and the model overstates the cooling.** The pipe's gas is set by the
ports' gas (twostroke.fm's mass-weighted average), which is cooler when the walls take more. How much of the remaining
49 K drop is this, I have not measured. Nothing was built.

**A real pipe in thin air does not simply run cooler**, for two reasons that pull opposite ways, neither in the model:
- **Mixture:** a carburettor meters fuel by volume, so in thin air it runs rich (AFR as sqrt of the air's density: about
  0.83 of its sea-level value at 70 kPa). Hence re-jetting at altitude (Jennings, *The Two-Stroke Tuner's Handbook*).
  A rich charge burns cooler. The model holds `tsAfr` fixed: it is a jetted engine.
- **Burn and flow:** less charge, and a burn spread no wider, give a lower heat release per cycle but a similar
  temperature after it.

A search found no published two-stroke EGT against altitude at a fixed jet. I state none.

**The design** (stage 2 or later, the core's; nothing built):
- Take Woschni's pressure dependence by the outside's ratio, `hA x (pAir / 101325)^0.8`, as `expf(0.8 logf(r))`
  (FMinus has no powf). It is exactly 1 at the default, so it is a null, and it needs one allow line.
- The cylinder's own pressure instead (h as p_cyl^0.8 each sample) would be truer, but it changes the default's bits and
  is a re-calibration of the wall's 260 W/m^2/K: a later item.
- A test: the mx125 at 70 kPa, the pipe's gas at the peak within 2 % of sea level's, and the band within 1 %.

## Sources

- Woschni, SAE 670931 (1967); Heywood, *Internal Combustion Engine Fundamentals* (1988), section 12.4 (from the books).
- [Frontiers in Energy Research 2022, 10.3389/fenrg.2022.828215](https://www.frontiersin.org/articles/10.3389/fenrg.2022.828215/pdf)
- [CSU, engine heat transfer notes](https://www.engr.colostate.edu/~allan/heat_trans/page7a/page7a.html)
- [Expansion chamber](https://en.wikipedia.org/wiki/Expansion_chamber) (wave speed set by the gas's temperature)

**What to listen to:** the mx125 at 70 kPa against sea level, 8000 to 11 000 rpm. After this patch the band should sit
about 150 rpm lower, not 500. Nobody here can hear it.
