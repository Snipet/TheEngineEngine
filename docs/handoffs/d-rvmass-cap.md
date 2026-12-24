# The runner's pushed-back gas has no cap (card D, cylinder.fm's owner; 24 Dec, for a later window)

Found by S1's tracing of the fourth window's red long run (`s1-guard-bounds.md`): all six fuzz rows tripped the guard on
`off(cyl[c].rvMass, 1.0f)`. S1's mend (`s1-guard-bounds.patch`, 04e6dd49) sets the guard's bound for rvMass at 1e12,
watching it only for a value that is not a number. That is right for the guard. This page is about the gas itself.

## What is there (read, `sim/core/cylinder.fm`)

- `rvMass` (:68) is the gas the intake pushed back into its runner, waiting to be drawn in first, with its burned share
  (`rvInert`) and heat (`rvMT`).
- It grows while gas leaves the cylinder by the intake (`mOutI >= 0`, :613), and drains only when the cylinder draws
  (:619-624).
- **Nothing caps it at what a runner can hold.**
- With the physical cylinder (`conserve != 0`), each later intake draws this tally first, at its own burned share and
  temperature (:529-533).

## Why it matters, and how much

- **Shipped builds:** the most any reaches is 0.0029 kg (S1's table), so no shipped build meets it today.
- **The fuzz's corners:** some 230 kg. That is 10^4 to 10^5 times the gas a runner holds (grams). Every later intake
  stroke would draw it back as the engine's own diluted, hot gas, for far longer than a real runner could supply it.
  The guard no longer stops these builds (S1's bound), so they now play with that charge. That is the cost of the
  bound, and it is why the cap is owed.

## Proposal (not measured; for a window with a census)

- Hold `rvMass` to the runner's own gas: its volume at the plenum's density, or the arriving wave's.
- Hand the excess on to the plenum's mass and heat (as the reference does when nothing is kept), so the books close.
- `rvInert` and `rvMT` scale with it.

**Before any code:**
- the census, predicted to be 0 of 306 in the hash's 3 s drive, a lower bound, given the shipped peak of 0.0029 kg
  against a runner's grams;
- the energy books case (the cylinder's sum) on a fuzz corner build, before and after;
- the two fuzz entries #222 and #224.
