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

# The four things not looked at: predictions, then measures (the lead's ask of 31 Dec, 10:10)

## Predictions, written before any run (10:12 UTC; from reading `sim/engine.fm`'s `customLayout`, `layoutDue`, `sim/exhaust/`)

1. **Headers and pipes.**
   - A build that states no wiring of its own (`primaryTo`, `collectorTo`) follows the count by itself: `customLayout` groups the ports by each cylinder's bank, two banks two pipes, one bank one collector or two that fire evenly. So a V6 made a V8 gets four into each of its two collectors. A build that states them keeps them for the cylinders that had them, and the new ones take the layout's.
   - Picked on a running engine: the layout is remade once, under the fade, some 0.15 to 0.5 s after the press. It does not stall for any of the 28; no tick or thump above the listening case's bounds (3 and 1.7) against the louder of the two idles.
2. **Maps.** Each pick is a new key, so both baked tables are stale. The engine plays on at once (unbaked or on the old tables); the bake takes minutes, more for more cylinders. An undo takes the old tables back from the cache at once.
3. **Rotary and two-strokes.** Piston to rotary runs if the size is written for it (its chambers), and back needs a bore and a stroke, which a rotary build does not state: so the choice must write them. Two-strokes take 1 to 4 cylinders by another field: the choice does not reach them.
4. **Sound.** None of the 28 silent, none clipped, at idle or floored. With each cylinder kept the level rises with the count: some 10 to 15 dB from the single to the sixteen at idle.

## Measured (31 Dec, 10:35 UTC; Linux, four cores, the branch at 49bb4c52)

**The answer: it can be built without a line of `sim/`.** Four of the predictions' parts were wrong; each is marked.

### 1. Headers and pipes

- **A new count joins up by itself** on a build that states no wiring: the V6 made a V8 has four headers into each of its two collectors, the pipes, the H and the mufflers as they were (seen on EXHAUST).
- **MISSED BY MY PREDICTION: two things a build can state come out wrong,** and the choice must hand them back to the layout in the same press (tried, both cured):
  - `primaryTo`, `collectorTo` (one shipped build, `straight-six-twin-turbo-30`): made a V8, its cylinders 1 to 3 go to one turbine and the rest across the banks to the other.
  - `sides` (32 of the 104 shipped builds): a dual V6 made an inline four keeps a second pipe with nothing in it (its tail 59 dB under the other).
  - The lengths, bores, converters, mufflers and tails stay the person's.
- **Six engines to six layouts** (the V6, the twin-turbo six and V8, the diesel pickup, the big block, the turbo boxer; to 1, 4, V6, V8, V12, W16): 36 of 36 start, idle, rev, none refused.
- **Picked on the running V6**, each of the 28 at three moments: never stalls (the lowest 722 rpm), none refused, settled at its own idle.
- **WRONG: it is heard.** Some 0.1 s after the press the new engine comes in under the fade: a thump of up to 7.3 times the louder idle's own and a tick of up to 8.7, against the 1.7 and 3 I gave. **It is what the Layout list does today** on a listed engine, by the same measure: up to 5.9 and 6.4 (eight layouts, three moments). Its loudest sample is 0.31 of full scale (0.26 is the V6 at full throttle). The listening case's bounds are for a size changed in place, and do not fit an engine swapped for another.

### 2. The maps

- **WRONG: not minutes.** Intake cam, then spark, one after the other as the application bakes them: inline four 28 + 7 s, V8 35 + 10, V16 46 + 9. The owner's machine is not measured.
- **Meanwhile:** the old tables are set aside at once (`unfitBy`, host/src/Bake.cpp: `engine.cylinders` or `engine.layout` moved), so the engine plays on the built-in schedules and never on another engine's tables. READ; the page says "Bakes in a moment".
- **One gap, READ:** a V6 at 60 degrees made one at 90 moves neither field, so the old tables play until the bake is in. It is a small one: the same cylinders, fired as evenly.

### 3. Rotary and two-strokes

- **Pistons to a rotary: offered.** The V6 as two and three rotors starts, idles, revs, with 1.3 L and with its own 3.46 L kept. **By the same rule as the pistons,** each chamber takes the old cylinder's volume (two rotors of 576 cc: 1.15 L); that size itself I have not run.
- **WRONG: back to pistons needs no bore and stroke.** `rotary-twin-13` made an inline four runs on the size dials alone, and with 86 x 86 written. The choice should write them all the same, so that the rows say something.
- **Two-strokes: not offered.** Their count is `engine.tsCylinders`, 1 to 4; with an inline four written into its layout `two-stroke-road-twin` still runs as a two-cylinder two-stroke (ENGINE's drawing; the line under the name says "Inline 4"), and its idle falls from 1874 to 1488 rpm, for the list still sets what is left over. On a two-stroke the page shows its own count, 1 to 4, and no shape.

### 4. The sound

Each of the 28 for five seconds at idle and five at full throttle, held at 4775 rpm: **none silent, none clipped.**

| | Quietest | Loudest | Its loudest sample |
|---|---|---|---|
| Idle | single, -54.9 dB | W12, -30.7 dB | 0.10 of full scale |
| Full throttle | twin 180, -34.3; single, -34.8 dB | V4 even firing, -14.7 dB | 0.66 (V16) |

**WRONG: the range at idle is 24 dB, not 10 to 15,** and it does not follow the count alone: a two-bank engine is louder than a one-bank one (an even V4 at full throttle 16 dB over the inline four). Nobody has listened.

**What it costs to play:** 45 to 52 % of a core at idle from the inline four to the W16, one run each: no layout is out of reach for its count.

### 5. The switch FROM THE LAYOUT LIST / MY OWN ENGINE, and saved builds

- The field (`engine.custom`) stays in the file and in the simulator; only the page's switch goes. No saved build is rewritten.
- 15 shipped builds come from the list (`default`, `v8`, `v10`, the 15 L trucks among them). They read as their choice ("V8, crossplane") and run as today. Picking another layout makes them engines of one's own, with a bore and a stroke; the page says what it says now, that friction is then worked out part by part. One undo brings the old one back.

## What the choice writes, then

`engine.custom`, `layout` (the nearest of the 17), `cylinders`, `rotors`, `bankAngle`, `bank`, `pin`, `fireRev`, `place`; the bore, stroke and `displacement` by the size rule; `exhaust.sides`, `primaryTo` and `collectorTo` back to the layout's. One gesture, one step.
