# G: a muffler typed to a three-pass is the one built from the start (`patches/g-rebuild-pack.patch`)

**Status: WORK IN HAND, NOT FOR READING** (19:25Z: widened by the lead; a second commit, the main pipe's scattering; the case over 34 switches reads 4 not the build's, see the predictions log 19:21Z–19:25Z). First filed 19:11Z: It is one commit, `223e7db5`, on g-rebuild-glide v4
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
