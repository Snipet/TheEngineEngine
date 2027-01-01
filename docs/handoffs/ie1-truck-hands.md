# IE-1: the eighteen-speed's clutch worked for the driver

*The owner chose it ("Go with your recommendations", as the lead relayed on 31 Dec). This page is the FOURTH form. The first (`d234373e`) is void, and so is every count of grinds I gave before 07:00 UTC on 1 Jan: see "A count that was too kind".*

## WHERE IT STANDS: paused by the owner's word, 1 Jan 2027, 12:05 UTC. NOT FILED

**Nothing here is for reading or landing.** The form under test is `patches/ie1-truck-hands-wip.patch`, sha256 `b98b4a8f7ddee5fc428a037c822aeca1ce5566f64fcafb84042edbc72eee2648`, one commit over `b9d89cd9` (the push of `a2c92d63` in it). On my machine it is branch `n-hands`, `bd80640f9`.

Done, MEASURED on this form (Linux): the build; the truck and gearbox unit cases (8, 6,198 assertions) and the five day cases of the truck; the count below (160 drives, 0 grinds, widest 4.2 of 8); 27 of 31 breaks, each red, two of them by the application's cases alone.

Breaks without a result, 4: "the clutch pulls against the brake" DID NOT APPLY (its line now reads `s.gear != 0`: mend the line in `brk.sh`); "a stall leaves the gear" was running when I stopped it for the pause; "a shifter's gate worked too" and "Z takes the range with it" had not begun.

Not begun on this form: lint; the whole tier; the application's tree with its window and probe entries; the six `shell.app.truck*` entries timed each alone; the hills, stops and rough drives. (Green on an earlier form, `9de67f83`, before the cure and the rebase: lint, the tier 1128 of 1128, the windows 21 of 21. That is no evidence for this one.) Least free disk: 34 GB.

**The next step, exactly:** those four breaks by `brk.sh`, then `hd4.sh`, then the last three lines of `all4.sh` (all in `probes/ie1-truck-hands.txt`). All green: fill in this page, file `ie1-truck-hands.patch`, take the wip file away, name the sum. Should the branch have taken a change of `sim/` meanwhile, the count is taken again first.

**What I owe others:**
- K: the seconds of the six entries, each alone, with the machine's speed beside them (it ran at about half of 31 Dec's today).
- IE-3: I said yes at 11:53 UTC to its lines in `ui/app/AppFrame.cpp` at the page's remake, on seven conditions (`inspectorKeySeen_` left alone, lines matched by what they are, nothing moved, the units, `drawKey`, cases, the cost of a frame). I read those lines when they are filed.
- VER-E, VER-F, VER-G, H2: the sum, when there is one.
- After this file: `ie1-gear-says-v3`, which also waits for the owner's answer on the pictures (the box beside GEAR, its place and words).
- Filed earlier and waiting for the lead's word: `ie1-held-by-day`, `ie1-notice-by-box`.

What follows is the page as it will be filed; what stands between two `@` is not known yet.

## The file: `ie1-truck-hands.patch`, on `@TIP@`

Filed 1 Jan 2027, @TIME@ UTC, sha256 `@SUM@`. Its reader: VER-E (the lead, 1 Jan); VER-F for the verdict, VER-G by ear with `d-truck-sounds-v4`, H2. No line of `sim/` or `host/`. **It stands without `ie1-gear-says` and lands before it**; that file is re-stacked over this one afterwards, under a new sum.

Lines outside my paths, all granted: `shell/input/{Driver,Controls,TruckHands}`, `app/Offline.cpp`, `shell/CMakeLists.txt`, `docs/controls.md`, `tests/shell/**` as named, and in `tests/shell/CMakeLists.txt` the two entries of their own (the lead and K, 1 Jan).

**What a person has, in DRIVE, the clutch setting not Yours:** E from a stand takes first and the truck pulls away; E and Q go through all eighteen; a gear that cannot be had is let go and the pedal stays theirs; to a stand in a gear above first it goes to first by itself; on a hill it is held while first goes in.

## The cause of the grinds

With the torque off, the driveline knocks in its play (`vehicle.fm`, `lash`), and the box's output shaft with it. The dogs take 8 rad/s at the input shaft; the output's error comes there times the gear's turns (50 in first, 25 in fourth).

| | I had | MEASURED |
|---|---|---|
| Moving, t s after the gear is out | 0.06 / t rad/s | nine in ten under that; the worst some 0.2 / t (4 drives of each truck, the bobtail the worst) |
| At a stand, out of one gear into another | no wait | 0.13 rad/s after a quarter of a second: 6.5 of the 8 in first |
| At 10 frames a second | the lever at the first look past the speed | the shaft falls 3 rad/s from one look to the next: 5.2 of the 8 |

So: the lever waits for the worst, by the gear's turns; at a stand from the last of three (the gear out, the wheels stopped, the brake let go of); and it goes at the look nearest the speed.

**What is judgement:** the grind of the night run of 06:00 was not itself caught on a trace. What was traced is a near miss of 5.9 in the same case, and the cure is for that.

Why a block's length matters at all: the simulator takes the controls and tells its state once a block, 43 ms at the menu's largest. Hence the shift is double-clutched: no engine falls evenly (31 to 150 rad/s a second, MEASURED), and the box's shaft does, at 30.

## A count that was too kind

`DriveRig` read grinds off telemetry cached for 4 ms of wall time: a short one was seen or not as the machine was quick or slow. Now:
- it reads the box's own count (`car.m1.rr.grinds`);
- **it keeps how far apart the speeds were at every gear that went in, and over 7 of the 8 is red:** a near miss shows before it is a grind;
- its readings no longer hang on wall time (the keys once fell a frame apart from run to run).

## The count, on the tree it lands on (Linux)

By the box's own count, every truck, the same code as filed:

| | Drives | Grinds | Stalls | Widest, of 8 |
|---|---|---|---|---|
| Random keys, seeds 100 to 131, 20 to 60 frames a second, blocks 800, 1,024, 2,048 | 32 (3,200 presses) | 0 | 0 | 4.2 or under |
| Random keys, seeds 600 to 615, 10 to 30 frames a second | 16 (1,600) | 0 | 0 | 4.2 or under |
| Random keys, seeds 400 to 431 (fresh), 20 to 240 frames a second | 32 (3,200) | 0 | 0 | 4.2 or under |
| **The key's moment swept** (the lead): every gear up and down at 2,048 samples, the keys moved by 0 to 750 samples in steps of 50, and by whole frames besides | 80 | 0 | not counted | 4.2 or under |

**Nothing is counted in frames any more:** I read the hands through once for it. Every filter and wait goes by the clock, and the one place where a frame's length matters (the look nearest the speed) reckons with it. The mean miss at the dogs, tree before the rebase: -0.5 at 10 frames a second, 1.3 at 60.

**What a shift costs** (the sweep, seconds from the press to the gear, mean and worst): the splitter 0.13 and 0.15 (0.87 once, into second); up by the lever 1.9 and 2.6 into third, 0.8 to 1.2 and 2.5 above it; down 0.7 to 1.4 and 1.9. Down into second 2.4 and 8.0: a heavy truck slows out of second before it is in, and is given first.

**Hills:** @HILLS@

## What the rest is made of

- **Which way it rolls** is D's `car.velocity`, read in one place (`Controls::tick`, `seen.road`). My guess by the wheels is out.
- **Reverse** is driven like any gear: D's mend keeps it in, so my half-held pedal and eased throttle are out.
- **The box's input shaft** is not in the telemetry and is reckoned: the crank's with the clutch in, else 30 rad/s a second down, 250 under the clutch brake. That is a second copy of two numbers of `roadranger.fm`. **A wish for D: `car.shaftIn`**, and the output shaft's speed: with that the wait for the knocking would be a reading and not the worst case.
- Untouched: nothing of it works in BENCH, on the dynos, with Yours, or with a wheel's shifter and its clutch pedal; byte for byte the branch's `Driver` there (a case by day; 540,000 random frames on the third form, before the rebase).

## Against a real box (READ: N3's page, `n3-truck-box.md`; none of it mine)

- The 8 rad/s stands: a heavy automated box with face dogs went in 302 times of 302 between 3.6 and 8; above 8 not tried. At under 0.9 it went in 19 times of a hundred, tooth on tooth: a real driver aims a little off nought. Ours never refuses there, so the hands aim at nought.
- A whole shift by the lever: 0.7 to 0.8 s by machine, 0.8 to 2.0 allowed on a heavy truck. Ours are 0.7 to 1.4 in the mean above third, 1.9 into third.
- From a stand the hands do what the maker's manual says: the clutch to the floor, where its brake is, then the lever.
- **The play of the driveline has no witness:** `lash` is a judgement of `vehicle.fm`'s, so the wait for the knocking is right for our truck and not shown for a real one. If `lash` is changed, `kRing` and `kStandRing` are measured again.

## Not done, or as it is

- On 5 % a truck that starts in first gets to second and stays: third would have slowed away before the engine fell to it. The splitter alone needs no neutral.
- A real driver would use the engine brake to shift up faster. Not in here.
- "The clutch is yours" beside GEAR, and a word there for the hold, come with `ie1-gear-says`. Here the hold is on the status line.
- **Not run:** macOS, Windows, a real wheel, a real sound card, a person's ear.

## Cases, breaks, runs

@RUNS@
