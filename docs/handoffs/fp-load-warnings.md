# What a load warns of, said where the person looks (FP, taken 24 Dec, 04:00 UTC; NOT STARTED)

**It starts after the readers' findings on the twelve patches of `fp-stamps.md`, not before** (the lead).

**The finding** (H2's, READ, not run): the build's loader makes warnings, for a value cut to its field's range and for what it kept unread. A load from GARAGE drops them (`app/GarageLibrary.cpp`, `load`: the list is
filled and never read), and File, Open says only "(1 notes in the console)". It bit: `engine.idleTrim`'s range was 800 and cut the utility two-stroke's 1500, so a sourced idle of 2,800 rpm sat in the file and never reached the engine.

**The rule, the lead's:** a load that changed a value says so where the person is looking. The status line gives the count and the first in words ("1 value was out of its range and was cut: Idle trim 1500 to 800"). The full
list stands somewhere a person can open without a console. Every way of loading says the same, and the assistant's load gives the list back as its result.

**To do, in order:**

1. Reproduce by a run, a build with one field over its range: by GARAGE's LOAD (both views), File, Open, a dropped file, the assistant's load. What a person sees in each.
2. A proposal in a few lines to the lead, with where the full list should stand. VER-E reads the `ui/` part.
3. Then the mend, with a case for each way.
