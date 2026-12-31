# A pipe that stands at another mean pressure than the outside's takes its own (G, for the turbo window)

**The card (the lead, 11:08),** from N3 (`n3-turbine-loss.md` section 7). Every pipe's impedance and density are reckoned at the outside pressure (`duct.fm`, `Duct::set`: `z = 1.4 outside() / (c a)`, `rho = 1.35 outside() / c^2`). Before a turbine the gas stands at 228 to 283 kPa, so the wave a mass pulse makes is born too weak. Ruled: a file of mine for the turbo window. The order: the gate's shard 1 first when B's tree comes, then this, then the hiss.

## 0. What the code does, and what a whole mend needs (11:14Z; READ, nothing run)

**N3 is right.**
- The valve solve (`duct.fm`, `Valve::flowPasses` / `flowConv`) hands the pipe q, the gas's volume at the pipe's own pressure (`q pp = kd A pc sqrt(R Tc) psi`).
- The wave it makes is `z g q`, with z = gamma p_out / (c A).
- The true wave is rho_m c q / A = (p_m / p_out) times that. At a mean of 250 kPa the model's wave is 0.4 of its due, -8 dB; at 1 bar it is right.

**Why the comment says "the outside's":** item 15 stage 2, mine. The outside's pressure became a dial (altitude), and every pipe was set at it because an unblown exhaust's mean stands near it. `Valve::gkOf`, the finite-wave gain, was then written `0.59 z / (1.4 outside())`, right only while z is at the outside's.

**The plumbing a whole mend must follow (READ):**
1. **The builder's pipes:** `Duct::set` takes a mean the builder gives each pipe (0: the outside's, as today).
   - Before a turbine: the housing's smoothed mean (`slots.fm` already keeps `pTurb`, the collectors' mean over the outside).
   - After it: its section's mean (`pConv`, `pMuf`).
   - Model 0's pipes are not touched: they are the reference's (`ref.null`).
2. **The valve's side:** `exhaust.fm` gives the cylinders the builder's port as `prim[i].z = b.net.portZ(i)`, which `sim/engine.fm` hands to the cylinder's `vE.flow(..., z, ...)` (`sim/core/cylinder.fm`).
   - So the port's new z reaches the valve solve by itself: its back pressure, `pp = pq + z g q`, comes right.
   - **But `gkOf(z)` then grows by p_m / p_out as well,** which is wrong: the finite-wave gain wants z over gamma p_m.
   - `Valve` is in my `duct.fm`, but it is the cylinder's member, and only the engine hands it its outside (`vE.pAmb`, item 15).
   - **So a whole mend needs one lent line in `sim/engine.fm`:** each cylinder's `vE` given its port pipe's mean (a new `Valve` field, 0: the outside's) where `pAmb` is handed. Without it the valve's gain is wrong by the same factor the wave is mended by.
3. **What else reads the pipe's rho** (each to be measured, not assumed):
   - the walls' loss shelves (`Duct::wall`, keyed on `outside()`: keyed on the pipe's own quantised mean, so a moving mean does not redesign them each sample);
   - the joints' loss coefficients (`lossKap`);
   - the flow noise (rho u^2: before the turbine it under-reads today by the same factor, so the hiss card's figures move).
4. **The switch:** by the build having a turbo or a blower (the housing junctions), not by the mean itself. So an unblown engine is the same to the bit, by construction and then by the census.
5. **The intake under boost:** its runners are `Duct`s in N1's `intake.fm`. A figure from me (what it is wrong by), no change.

**Asked of the lead before I write it:** the one lent line in `sim/engine.fm` (2 above), or a ruling that the valve's gain stays as it is for now, said as a known error.
