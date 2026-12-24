# G: a rebuild while a size glides leaves nothing of the moves behind: `g-rebuild-glide.patch`

Card G, 24 Dec 16:33Z. A SIMULATOR patch, a document only: the integrator lands it. VER-G's LOW on `g-junction-step`
(13:38Z), ordered by the lead (13:39Z) as a patch of its own, directly after `g-junction-step` v5.
**ITS CHECKS ARE RUNNING: NOT YET FOR READING.** **A RED (17:47Z):** the first filing (`9a914c8c`, commit `d84625a5`) failed
one geometry-in-place case: its `XEnd::clear` landed an end's design move that the fresh start is still in. That
half comes out (the end's fields mid-move are in use, not left behind); the patch is being remade with `Duct::clear`'s
two lines only.

- **The patch:** `docs/handoffs/patches/g-rebuild-glide.patch`, two commits, on `g-junction-step` v5 (`4e4aa537`,
  tree `0d0f59ca`).
- **Commit 1** (`sim/exhaust/`): `Duct::clear` also clears `zJTo` and `zJInc` (`zJ = z` already landed the move);
  `XEnd::clear` lands a design's move under way, its last step, which leaves nothing of it (`rTo`, `rInc`, `rN`).
- **Commit 2** (`tests/sim/exhaust/RebuildGlideTest.cpp`, default tier): VER-G's drive on `first` (`exhaust.tailD`
  0.05 at 4 s, 0.065 at 5 s, `exhaust.mufLen` 0.5 at 5.02 s: a rebuild while the tail glides), every builder pipe's
  and end's move fields read at 6 s. Before the mend 2 of 588 not 0 (`exh.b.net.d[59].zJTo` 184869, `.zJInc` -5.24);
  with it none. The drive's output is the same to the bit (one hash, both).
