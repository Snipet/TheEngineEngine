# G: a rebuild while a size glides leaves nothing of the moves behind: `g-rebuild-glide.patch`

Card G, 24 Dec 16:33Z. A SIMULATOR patch, a document only: the integrator lands it. VER-G's LOW on `g-junction-step`
(13:38Z), ordered by the lead (13:39Z) as a patch of its own, directly after `g-junction-step` v5.
**v4 FOR READING (24 Dec 19:18Z): sha256 `5a3935a4…7cca7f`, 2 commits on v6 (`a7911196`), the head `fd0da2f7`.**
**The whole default tier: 1052 of 1053 on `fd0da2f7`.** The one red is `host.sim.bakes`, the program-keyed V12 table,
as on v3. Measured on Linux:
- The census: 306 of 306, the same bits as v3's `sim/`. Against the tip, the same four parts/exhausts as v3.
- `ref.*` nightly: 2 of 2.
- The junction cases: default 3 of 3, nightly 2 of 2.
- Fuzz on s1-guard-bounds: 6 of 6. `[guard]`: core 11 of 11, host 4 of 4.
- VER-G's GO (19:09Z, `ver-g.md` section 32): 48 of 48 rebuilds with v3's bits, no field left.

(History below.) **A RED (17:47Z):** the first filing (`9a914c8c`, commit `d84625a5`) failed
one geometry-in-place case: its `XEnd::clear` landed an end's design move that the fresh start is still in. That
half comes out (the end's fields mid-move are in use, not left behind); the patch is being remade with `Duct::clear`'s
two lines only.

- **REMADE OVER v6, 18:18Z: BOTH HALVES, ONE IN `Duct::clear`, ONE IN `XNet::open`.** On v6's tree its own case was
  red in `exhaust.engine-2`: first because it counted a move under way as left behind (mended: a move's target and
  step count as left only once its count has ended it); then, read that way, a real leftover on v6 that v4 and v5 had
  hidden: `XNet::open` (whose two lines stay) ends a new end's design move (`rN = 0`) without clearing its `rTo` and
  `rInc`. So the patch clears them there, beside the two lines. Two commits, sha256
  `5a3935a44c70caf030f9abcad6561ced3aed8b367c08db2b77123caf496cca7f`, on v6 (`a7911196`), tree `0cbdbb3b`, sim
  `b49884af`. Its case (504 fields read at 6 s): v6 alone leaves 16, `Duct::clear`'s half alone 14, both 0; the
  geometry-in-place case that the first filing broke is green on it. Its full checks run on THIS tree.
- **REBASED OVER `g-junction-step` v6 (24 Dec 17:58Z):** v4 and v5 are withdrawn (the two lines for a new end's
  `dLast` and `rN` stay: VER-G, open stacks). The patch is now two commits, sha256
  `bbb6fb80ad0462b35dca0acaabd16b9957c2fd0d8dc912ce0fe2b898fb81516b`, on v6 (`a7911196`), tree `29ac4ac5`, sim
  `f9bcb1ad`. It changes `Duct::clear` only (`zJTo`, `zJInc`); it does not touch `XEnd`, so a new end's `dLast`
  and `rN` are set in `XNet::open` as v3 sets them, and an end's design move under way at a rebuild goes on, as a
  fresh start's would. Its checks run on THAT tree. (The first filing `9a914c8c` and the remade one `09a4dc36` stood
  on v5: withdrawn with it.)
- **The patch:** `docs/handoffs/patches/g-rebuild-glide.patch`, two commits, on `g-junction-step` v5 (`4e4aa537`,
  tree `0d0f59ca`).
- **Commit 1** (`sim/exhaust/`): `Duct::clear` also clears `zJTo` and `zJInc` (`zJ = z` already landed the move);
  `XEnd::clear` lands a design's move under way, its last step, which leaves nothing of it (`rTo`, `rInc`, `rN`).
- **Commit 2** (`tests/sim/exhaust/RebuildGlideTest.cpp`, default tier): VER-G's drive on `first` (`exhaust.tailD`
  0.05 at 4 s, 0.065 at 5 s, `exhaust.mufLen` 0.5 at 5.02 s: a rebuild while the tail glides), every builder pipe's
  and end's move fields read at 6 s. Before the mend 2 of 588 not 0 (`exh.b.net.d[59].zJTo` 184869, `.zJInc` -5.24);
  with it none. The drive's output is the same to the bit (one hash, both).
