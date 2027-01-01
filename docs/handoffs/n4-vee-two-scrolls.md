# The hot vee's two scrolls: a question for the owner (N4, 1 Jan 2027)

**State: the file is made and HELD. Its reader (VER-F) has not had it; nobody has listened; no table is baked for it.**
`patches/n4-vee-two-scrolls.patch`, sha256 303d513037ed04b3c5a23affafd26801f96fdccacd7e65fc567a6634d6e1444c. Content alone: the vee's build, its engine and turbo parts, `generate.py`, the manual's line.

## In short
- **The engine our vee's figures describe has two scrolls to each turbo. Ours has one.** Nothing else about it changes: a turbo to each bank, and the size 0.80 the owner chose.
- **It pulls harder low down and gives up a little of the top.** What to expect of a real one: **655 N m at 2250 rpm for 558, and 419 kW for 429** ("with a leak" below). What the file itself gives in our simulator: 721 and 405, because our two scrolls are sealed from each other as no real housing's are.
- **Its sound changes little by my reading of one render; the owner should hear it.**
- **It does not end the surge.** Floored at a speed that is held under 2400 rpm it still surges, as today.

## What the real engine has
- Our build: cross-plane, 86 x 86 mm, 3996 cc, 10.5:1. That is Audi's EA825 4.0 by its bore and stroke. Its self-study book (920493, READ by N3): a turbo with two scrolls to each bank, 660 N m from 1850 to 4500 rpm, up to 2.2 bar absolute.
- **Which cylinders share a scroll the book does not say.** Ours are paired as BMW's N63TU2 and Audi's earlier 4.0 pair theirs (READ by N3): those whose fires stand 270 and 450 degrees apart. CHOSEN.
- The scrolls' pipe lengths (0.2 and 0.06 m) are ours, not Audi's.
- Source and detail: `n3-surge-pulses.md` sections 7 and 8, `n4.md` sections 70 and 73.

## The two tables
MEASURED, 1 Jan, 11:24 to 11:31 UTC, one run a cell, on the stack it would land on: `main`, the window, (B), G's `g-pipe-mean-v2`, my turbo files (`sim` ef0d1654). If G's file changes, they are to be run again. "With a leak": our two scrolls do not leak into each other at all, and a real housing's do; this is the same with the hole Ford's model of a real V8 needed (15 mm). **It is not in the file, and the truth is likely nearer to it.**

**The pull, floored in sixth from a steady 1500 rpm, N m:**

| rpm | 1750 | 2000 | 2250 | 2500 | 3000 | 3500 | 4000 | s to 4000 |
|---|---|---|---|---|---|---|---|---|
| one scroll, as now | 392 | 463 | 558 | 654 | 709 | 700 | 694 | 13.4 |
| **two scrolls** | **495** | **610** | **721** | **721** | **738** | **715** | **685** | **11.7** |
| two, with a leak | 429 | 532 | 655 | 739 | 737 | 723 | 703 | 12.3 |

**Held, full pedal, N m:**

| rpm | 1496 | 1768 | 2040 | 2312 | 2584 | 2856 | 3400 | 4216 | 5032 | 5848 | 6664 | kW |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| one scroll, as now | 390 | 485* | 596* | 659* | 683* | 712 | 715 | 711 | 700 | 654 | 615 | 429 |
| **two scrolls** | 556* | 658* | 722* | 741* | 754 | 750 | 737 | 702 | 680 | 625 | 580 | 405 |
| two, with a leak | 449 | 611* | 701* | 727* | 748* | 749 | 739 | 717 | 697 | 645 | 600 | 419 |

\* the boost swings by 7 kPa or more: surging.

**Floored from a cruise at a held speed, N m after 1, 2, 5 and 60 s:**

| | 1750 | 2000 | 2500 | 3000 |
|---|---|---|---|---|
| one scroll, as now | 362, 407, 453, 471 | 395, 463, 547, 564 | 478, 656, 678, 679 | 644, 717, 712, 714 |
| **two scrolls** | 460, 548, 635, 648 | 491, 625, 712, 716 | 553, 756, 754, 757 | 678, 749, 743, 744 |
| two, with a leak | 396, 458, 551, 597 | 434, 530, 675, 690 | 528, 745, 754, 753 | 687, 749, 743, 744 |

Real cars of the class (makers' figures): 350 to 470 kW, 700 to 850 N m from 2000 to 4500 rpm.

## What it does not cure
- **The surge.** Held and floored it surges up to 2500 rpm for 2700 as now. In the pull air runs back 13 to 26 % of the time from 1750 to 2500, for 18 to 36 % now. From a cruise at 2000 it surges within 3 s, as now; from 2500, 11 % of the time for 28.
- A real V8 of this layout, a Ford prototype with two scrolls a bank, was held down by surge at full load below some 2600 rpm (N3, READ). So that much is not unlike the real thing, though no maker sells it so.

## The sound
READ off one render each on my earlier build of G's physics, nobody has listened: the bank's uneven beat stays, its strongest tones within some 5 dB of today's balance, and the whole is 1 to 2 dB quieter.

## The file's own tests
Its whole tier on my stack before G's file: 1102 of 1105, the three reds known, their counts as known. All 31 archetypes idle within their bands, warm and cold. On the stack above it goes on plain; the tier is NOT RUN there.

## What must come first
1. VER-F reads the file. 2. VER-G renders the pull before and after for the owner's ear. 3. A bake of its spark and cam tables, which may move these figures. 4. The owner's word.

**The question:** keep the single scroll as it is, or give the vee the two scrolls its real engine has: more pull at 1750 to 2500 rpm (a tenth to a sixth in a real one, a quarter or more in our simulator as it stands), for 10 to 24 kW at the top?
