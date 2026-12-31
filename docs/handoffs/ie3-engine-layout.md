# ENGINE: one choice for the layout and the cylinder count, a proposal (IE-3, 31 Dec 2026, 10:10 UTC)

*For the owner's report of 31 Dec. What the page does today is [iec-engine-layout.md](iec-engine-layout.md)'s. The drawings are on a private page, its link with the lead. Nothing is built: it waits for the owner's three answers.*

## The three questions

1. **Which form?** (1) Rows at the page's top: the shape (inline, V, flat, W, rotary), then only the counts that shape has, then a third row where there is a real difference (a V8's crank, a V6's angle, a twin's). (2) Every engine as a small picture, over the page. (3) On the drawing: the shape above the block, plus and minus at its end. **My pick: (1).** (3) can call the same choice later.
2. **The size on a new count?** Keep each cylinder (the 3.5 L V6 made a V8 is 4.61 L) or keep the litres (85.4 x 75.4 mm for 94 x 83). **My pick: each cylinder:** the bore, stroke, valves and cams stay right.
3. **Counts we have no crank for** (a V5, a V7)? Not shown, or shown and refused with the reason. **My pick, and the lead's lean: not shown.** They stay possible by hand.

## What would hold in any form (my recommendation)

- One press writes the cylinders, banks, pins, turns, places **and** the list's dial, one step of undo. The count has no row of its own beside it.
- FROM THE LAYOUT LIST / MY OWN ENGINE goes. A listed build stays as it is until another layout is picked.
- The count, angles, pins and turns by hand stay, folded; the choice then says "By hand, from a V6". A crank set there that cannot run: the choice names the engine that runs, so no row says 8 over a six. A build that matches no choice says so too, and opening one changes nothing.
- The line under the name says the engine's own layout, not the list's.

## Measured (Linux, the branch at 49bb4c52)

- **The counts we have a crank for:** 31 choices, each taken from a build already in `content/builds/engines`: inline 1, 2 (360, 270, 180), 3, 4 (and crossplane), 5, 6, 8; V 2 (45, 60, 90), 4 (even, uneven), 6 (60, 90, narrow), 8 (crossplane, flat-plane), 10, 12, 16; flat 2, 4, 6; W 12, 16; rotary 2, 3, 4. No crank is invented. The list has 17 of them.
- **They run:** the 28 piston ones written into `v6-35-na`, each cylinder kept and the litres kept: 56 of 56 start, idle at 4 s (669 to 885 rpm), take full throttle and none has `layoutRefused`. (My check of 3000 rpm in two seconds failed on the single alone, both ways: 2857 and 2630.) So no line of the simulator.
- **Builds that open:** of the 120 files outside `combo/` with a layout of their own (parts counted beside their engines), 114 are one of the 31 exactly, by bank angles and firing. The six: `bike-v4-bigbang`, `ref-14-v10-72`, `triple-tplane`, `two-stroke-triple`, `v4-65`, `v6-90-common`.

## Not looked at

Pistons to a rotary and back (the rotary's size is its chambers'); two-strokes, which have a count of their own (`engine.tsCylinders`, 1 to 4); the exhaust's headers, the throttles and the baked maps on a new count beyond that the engine runs; how any of them sounds; a size the simulator holds (30 cc to 5 L a cylinder) when the litres are kept.

# The four things not looked at: predictions, then measures (the lead's ask of 31 Dec, 10:10)

## Predictions, written before any run (10:12 UTC; from reading `sim/engine.fm`'s `customLayout`, `layoutDue`, `sim/exhaust/`)

1. **Headers and pipes.**
   - A build that states no wiring of its own (`primaryTo`, `collectorTo`) follows the count by itself: `customLayout` groups the ports by each cylinder's bank, two banks two pipes, one bank one collector or two that fire evenly. So a V6 made a V8 gets four into each of its two collectors. A build that states them keeps them for the cylinders that had them, and the new ones take the layout's.
   - Picked on a running engine: the layout is remade once, under the fade, some 0.15 to 0.5 s after the press. It does not stall for any of the 28; no tick or thump above the listening case's bounds (3 and 1.7) against the louder of the two idles.
2. **Maps.** Each pick is a new key, so both baked tables are stale. The engine plays on at once (unbaked or on the old tables); the bake takes minutes, more for more cylinders. An undo takes the old tables back from the cache at once.
3. **Rotary and two-strokes.** Piston to rotary runs if the size is written for it (its chambers), and back needs a bore and a stroke, which a rotary build does not state: so the choice must write them. Two-strokes take 1 to 4 cylinders by another field: the choice does not reach them.
4. **Sound.** None of the 28 silent, none clipped, at idle or floored. With each cylinder kept the level rises with the count: some 10 to 15 dB from the single to the sixteen at idle.
