# G: a muffler typed to a three-pass is the one built from the start (`patches/g-rebuild-pack.patch`)

**Status: FILED, CHECKS RUNNING (24 Dec 19:53Z).** Two commits on glide v4 (`fda90b36`), head `4d60614d`, sha256
`56bd6664…fcab194`. The tier line comes when its run ends.

**The second commit (the lead's widening, 19:15Z):**
- **A second flag of the same shape.** A resonator typed on left the main pipe scattering (backOn 1, where built from the
  start it is 0). The main pipe scatters only as the muffler's inlet. Mended: `back(500, 0)` where it is set.
- **The case over 34 switches** (nightly, `RebuildKindTest.cpp`): the 12 muffler pairs, the resonator, the converter,
  the hot vee's crossover kind, the bypass, a stepped primary. Each is set from the start, typed at 4 s, and compared
  with the target built from the start:
  - every used pipe's flags, exactly;
  - the settled sound 2.5–3 s on, the property, within 10 % rms / 30 % sharpest or 1.5 times the floor's;
  - the same half a second on, with two named transients.
  - The floor is the given with its walls 0.3 K warmer at 4 s. The hot vee's idle moves 6–9 % for that; first's 0.3 %.
  - Read: green on the mend; on glide v4, 5 switches' flags and 3 settled sounds are not the build's.
- **The two transients** (first, mufKind 0→2 rms 0.894 and bypass 0→1 sharpest 0.467, half a second on; both
  equal by 2.5 s): carrier OPEN. Ruled out, each put equal at the write:
  - the heat, tLet, the turbo's rotor, the charge side's gas, the ECU's idle loops;
  - also every field of the exhaust (to 1 %) and the idle speed.
  - The full history is in `g-predictions-24dec.md`, 19:16Z–19:49Z.
- **The hot vee's crossover rows: what a rebuild rightly carries** (the walls' heat). The heat put equal at the write
  brings them in, and the control above shows the sensitivity.
- **For P and X:** the hot vee idle's settled rms swings 9 % for 0.3 K of wall. Looked at (20:31Z): NOT a fork. No signal takes two states (the gates stay shut), and +0.3 K and −0.3 K part the same way. A small difference grows about an e-fold every 0.05 s up to the idle's cycle-to-cycle scatter (speed 0.3 %, rotors 0.6 %), and a 0.5 s rms is a statistic of that scatter.

First filing (19:11Z), kept below:
(`fda90b36`), sha256 `5cd594b6…00eb6c`. It touches `sim/exhaust/slots.fm` (+7) and
`tests/sim/exhaust/RebuildKindTest.cpp` (new).

## The fault (measured, first.json, idle, mufKind 3 typed on both sides at 4 s)

- A rebuild reuses the muffler's slots. A pipe's packing (`Duct::packOn`) was put to 0 only at configure.
- The three-pass is unpacked and never calls `pack()`. So a chambered muffler (which packs slots +0 and +2) or a
  straight-through (+0) typed to a three-pass kept its packing.
- Field by field at 5 s, over 1346 fields of the pipes, the built-by-write system and the one built from the start
  have the same graph, delays, lengths and bores. One flag differs: packOn 1 on pipes 53 and 55 against 0.
- The sound: the written run settled at 2.5 to 3.2 times the chambered's sharpest step, the one built from the start at
  17 to 25. The tree under (the fade) reads the same, so it is not form 3's.
- Found while measuring form 3, whose rows had measured against the wrong floor. `g-predictions-24dec.md`, 18:45Z to
  19:09Z, has the history, the misses included.

## The mend

The three-pass's four pipes are given `pack(700, 0, 4000, 0)` on every build: packOn 0, with one key, so pack's cache
holds.

## Measured (bounds and predictions written before; `g-predictions-24dec.md` 19:09Z)

- **Its case** (`[part-2]`, "a muffler typed to a three-pass is the one built from the start: its packing"): the
  packing, scattering and wall flags of all 252 pipes, built by the write against built from the start. 0 differ with
  the mend; red on `fda90b36` (2 differ: 53 and 55).
- **The sound, settled** (by eighths of a second, over the chambered's sharpest step): 16.7 to 24, against the given's
  16.8 to 24.8 (2.5 to 3.2 before).
- **To come:** the whole default tier, the census (predicted 306 of 306 the same bits: configure already puts packOn to
  0), ref.*, fuzz, [guard].
