# N1's mend (iii): the pipe's flame past the burned-share fit (G, 10 Dec, written 23:21 UTC by date -u)

On N1's two paragraphs of 22:46 (docs/handoffs/n1-overrun-bangs.md §3 and "(iii) is G's"). Scratch only. The patch file is
**docs/handoffs/patches/g-n1-mend-iii.patch** (sha256 50b812f2..., one commit). Apply it with `git am` on N1's mended
tree: 388f6b3e, then d-item15-stage1.patch and d2-x085.patch (both as at 388f6b3e), then n1-overrun-mends.patch
(local 21af172a, tree ba5cdaf4). The result is tree 7e6ad88b.

**1. Does (1 - 2.1 xb) hold out there? No source says so, and none says otherwise.** The term is Metghalchi and
Keck's dilution factor, from the Keck group's measurements of indolene-air-diluent mixtures. Rhodes and Keck (SAE
850047, 1985) tested simulated residual at volume fractions 0 to 0.3, at 350 to 550 K unburned and 0.4 to 12 atm. They
found the percentage reduction a function of the amount added only. Its zero at 0.476 is an extrapolation past the
data, and so is any use at the pipe's 1000 K. I found no measured laminar or turbulent burning velocity at burned-gas
shares of 0.4 to 0.7 (searched: high-EGR and residual correlations; the nearest reach 0.5 of a steam-nitrogen
diluent in hydrogen, or 0 to 0.15 in methane). So the honest statement is that the model has no data past 0.3. A
spark-lit kernel in such a gas is past the practical dilution limit of spark ignition (some 25 to 30 % EGR), which is
what the term's zero says, and nothing found moves it.

**2. A slug that left its cylinder alight: a flame continuing, not one lit. Mend: its burned share is taken at most at
the fit's edge, 0.3.** A slug lit by the hot gas it meets (own 0) keeps the term: no kernel past the dilution's limit.
- The edge, not the burn rate it left with: burnTime has no record of the charge's own burning rate (combustion.fm
  would have to hand one over, a new seam). The edge is the last point the correlation is measured at, so it
  invents no number. It is my judgement, said so.
- **Measured on first.json's overrun clip** (pops-overrun-fuelled-burned.json; P's measure: a new exhaust.bangTime
  with exhaust.bangEnergy > 0 inside the lifts 3.6-5.4, 6.1-7.9, 8.6-10.4 s; swept is slots.fm bangSwept's growth
  over the lifts, read through a scratch telemetry field):

  | tree | bangs | burned | per lift (bangs, J) | swept over the lifts |
  |---|---|---|---|---|
  | N1's (i)+(ii) | 22 | 963 J | 7/372, 9/353, 6/238 | 4.14 kJ |
  | with mend (iii) | 77 | 5393 J | 15/969, 29/2041, 33/2383 | 0.00 kJ |
  | every slug at the edge (own or not) | 77 | 5393 J | the same | 0.00 kJ |

  The first row reproduces N1's figures exactly. The last row equals the second because every slug on this clip left
  alight (N1's own finding), so the own-flame condition decides nothing here. It keeps lit slugs where the term put
  them. **Not reconciled:** 5.39 kJ burned is about 6 % over N1's "5.1 kJ to the pipe" for (i)+(ii). Bangs heating
  and pushing the pipe's gas change the later cycles' slugs, which may account for it. I have not shown that.
- **The case** (tests/sim/exhaust/BangFlameTest.cpp): an own-flame stoichiometric slug at a burned share of 0.6
  burns (before: -1, its heat swept); at 0.6 it burns as at 0.3; a lit slug at 0.6 does not; at 0.2 both burn. It
  fails without the mend: 2 of 9 assertions.
- **The null: every shipped build file identical.** N1's [.simhash] (tee-tests-core, TEE_SIMHASH_PARTS=1), base
  against mend: all 306 files the probe walks hash identically, sound and speed. ecu.overrun.fuel is 0 everywhere,
  and no shipped run has an own-flame slug past 0.3.
- **lint-air:** the flame correlation's line (in lint-air.allow) is byte-identical: the parameter is `xbIn`, and
  `xb` is taken from it on the line above. No allow change.
- **What it does to the sound** (77 bangs, 5.4 kJ on the clip, against 22 and 963 J) is P's and the owner's to hear,
  with L's level at the mouth (N1's §: the bangs were nearly inaudible at the mouth at 852 J). Not rendered for the
  owner here.

Sources: Rhodes, D. B., Keck, J. C., "Laminar Burning Speed Measurements of Indolene-Air-Diluent Mixtures at High
Pressures and Temperatures", SAE 850047 (abstract: saemobilus.sae.org/papers/laminar-burning-speed-measurements-
indolene-air-diluent-mixtures-high-pressures-temperatures-850047); Metghalchi, M., Keck, J. C., Combustion and Flame 48
(1982); the search for higher dilutions found only hydrogen at up to 0.5 diluent (Barain, Duva, Toulson) and methane at
0 to 0.15 (Duva, MSU dissertation).
