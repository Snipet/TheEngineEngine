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

## Proposal: WITHDRAWN (24 Dec, 04:5x UTC)

My proposal, a plain cap at the runner's own gas with the excess handed on to the plenum, was naive. N1 had already
measured one: `docs/handoffs/n1-runner-tally.md`. As N1 told S1, a plain cap at the runner's contents moves 223 of 306
builds, through hot backflow at idle, and makes corner 133 worse. There the cylinder's own mass is 35 to 350 times
what it can hold, so mass is made at the port and the tally only follows. N1's page is the measure to build on, and
the store came from N1's own conserve change (e8c65755). Who takes the mend is settled with N1 (see the queue); I read
it as cylinder.fm's owner.

What still stands from this page: the tally is uncapped, and the guard (S1's 1e12) no longer stops the fuzz's corners.
So these play with it until the mend, which is a fuzz-corner matter: shipped builds peak at 0.0029 kg (S1), and N1
found that a hot stall on the three builds it tried does not get there.
