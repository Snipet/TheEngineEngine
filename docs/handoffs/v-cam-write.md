# A cam written across its range in one step (V, 24 Dec 2026)

## WHERE V STANDS at the pause (1 Jan 2027 12:04 UTC)

- **Done:** `patches/v-cam-write.patch`, third form, 39d81c16. VER3: GO, nothing owed (31 Dec 07:31). Its place: over `s1-valves-in-place` (437a2d2a) and `s1-cam-rest` (6d2278b0), not before them. All measured results are below.
- **Running:** nothing. No watcher or reminder of mine is set.
- **Next step:** none until the lead's word. If a patch under it gets a new sum: apply by plain `git am`, compare the `sim` tree with the one tested, and run the valvetrain's groups and nightly.
- **Lent** (1 Jan 11:53, on the lead's word): to IE-3, `followResults` in `ui/kit/inspect/FieldInspector.h`, `.cpp`, its pass-through in `RowsPage.h` and its case in `tests/ui/InspectTests.inc`; nothing else there. Its conditions: both copies of the outline written; the line found by heading and name, not by place; a value that needs another number of lines left as it is; labelled lines only. VER-G and VER-E read it.
- **Owed to others:** nothing. **Open, others':** `cams/hot-street` hunting at its own idle (H2); the sweep of 1,021 was not run on the third form.

## FILED, 31 Dec, the fifth time: `patches/v-cam-write.patch`: over S1's cam at rest, 18 degrees a second

sha256 `39d81c1673d25a36b6007f21eee587a6d171127711159be21914e1a29e0309d6`, one commit (4ce79619), over the tables' window as pushed, **then `s1-valves-in-place.patch` (437a2d2a), then `s1-cam-rest.patch` (6d2278b0)**, by plain `git am`. **It replaces 2420dec0**, which VER3 refused, and the three void ones before it. For VER3 and P.

**This is the filing's third form.** The first two, 9f57e7d4 and 9fd58f18, are void: S1 found and VER3 confirmed a HIGH in them.

### What the third form mends: the stage that rests was made again at every control tick

- **The fault** (S1, 31 Dec 04:50; VER3, 04:56): with two stages on, a field of the stage not playing, written alone, ran over real time for its whole way: `valve.inCentreB` to 60 on `first`, 260 blocks over, 669 ms behind (VER3).
- **The cause:** a travelling cam asked for its next tables as soon as the last were made. Only a cylinder still reading the old copy held it back, and no cylinder reads the stage that rests. **It is true both ways** (measured): with the second stage playing, `first` at 5000 rpm, a first-stage field made 64 tables a block.
- **The mend:** no new asking sooner than 21 ms after the last table was made (`VT_REST`, 128 control ticks at 48 kHz), whoever reads it.
- **My reading had missed it:** I had timed the first stage's centre, duration and flank, and the *Cam* control, and nothing of the second stage.
- **The case, widened to the class:** all 52 fields of the valves but the model, alone and with a bore, on `four-cam-v8-50` (one stage) and on `first` with each stage playing. At most 12 tables a block and 70 after one write. **Red without the rest: 64 and 576.** 20 s alone. (A block of 512 samples has 64 control ticks. Its rows with a bore need S1's valves in place under them.)
- **S1's own probe on this form,** all 459 fields of a build, on `first` and `cams/two-stage`, alone and with a bore: no field of the valves over. `engine.compression` with a bore and `boost.seqFlow` alone read 2 and 3 blocks over in one run, and 0 in three more on a quiet machine.

**The marks again on this form** (one write, read 60 s; dead, least rpm): `four-cam-v8-50`'s free intake 0 of 32, 423; `straight-six-twin-turbo-30`'s exhaust centre 0 of 32, 478; `v6-35-na` 0 of 8 each: exhaust 576, intake 590, flank to 10 330, to 20 380; `first` 0 of 8, 593; the four-cam's flank to 10 and 20, 415 and 507; the six's, 472 and 496.
**On this form:** the tier 1106 of 1108 (`host.sim.bakes`, `ui.build`); the nightly green, 607 s; the 166 hashes equal with it and without; the groups `-4` and `-5`, 55 and 61 s.
**The breaks on this form:** 21, each red: the 19 of the first form, the flank at the events' own rate, and the rest taken out.
**On the whole stack** (S1's two, this, N1's 89dc251f and 44dadf0c, `s1-volume-clock` e8b2df4f; without `h2-starter-back-v2`): the valvetrain's groups and nightly green; core's geometry green but one, "a larger bore at idle makes nothing over its null in the high band", 0.00039153 against 0.00039080. **Not this patch's:** the same digits with it left out, and green without `s1-volume-clock`. Told to S1.
**Not run again on it:** the sweep of 1,021 and the table of processor time further down; they are the first form's.

**From the second form** (the lead, 31 Dec 04:34; VER3's MEDIUM, a day case of 35.6 s against 30): that case is cut in two and its last row stands in the case of the kinds. No row lost, none by night alone. Alone here: 17.2, 18.6 and 13.6 s; each red with the rate broken.

**The rule** (the lead's, 30 Dec): *the furthest of the overlap's growth, the intake's closing, the exhaust's opening (sooner or later) and a free valve's flank is held to 18 degrees a second, each degree of the flank counted for one and a half* (the last by its ruling of 31 Dec 00:59). Every field of the write travels with it. The *Cam* control is held to 0.55 of its range a second upwards.
At once, as before: a lift, a shape, ports and valves alone; an edge that adds no overlap and moves neither of the two; a standing engine; a configure; a fresh start.

### VER3's list, each answered

| | What | Answer |
|---|---|---|
| HIGH | A bore, a stroke or the *Cam* control written while a cam was on its way put the whole throw in at once, and the engine died as without the patch | **Mended as VER3 tried it.** `settle()` ("there at once") stood in `valvesMade()`, which the running engine calls too; it stands at `configure()`'s own call now. Two cases |
| MEDIUM 1 | 15 on the edge: 1 dead of 31 moments of the four-cam's free intake | **The cam map's, not the rate's:** over S1's cam at rest none of 32 at 15, 18 or 22. VER3 has since read that one run as an engine that caught itself |
| MEDIUM 2 | A free valve's flank, 40 degrees to 20, taken at once, kills | **It travels now,** at 12 degrees a second. A case |
| LOW 1 | A cam's 1 mm duration and fatness at the same seat angles are at once | A sentence in `lobes.fm` says so and why: they move no event, and stop an engine only at the ends of their ranges |
| LOW 2 | A free angle written across 720/0 went the long way round | **The short way now,** all four angles. A case |
| LOW 3 | Which seeds were mine | Below, and they do not explain the difference |

**My own case had leaned on the HIGH's fault.** "Lobes on their way when the engine is configured again" changed the displacement, which on that engine goes in place and configures nothing. It changes the layout now, and checks that another engine stands there.

### The rate: 18, by the lead's ruling of 30 Dec 22:12

*Measured on this patch over S1's: the application's engine, 8 s of idle, one write, each run read for 60 s; dead of moments, then the least rpm of them all. The first moment has no seed; moment k (1 and up) has `noise.rs` = k + 1 + 1000003 k, written after the first block.*

| Throw | 15 (read 9 s) | **18** | 22 | 25 | 30 |
|---|---:|---:|---:|---:|---:|
| `four-cam-v8-50`, a free intake 325 to 643 (**mark: none dead, least over 250**) | 0 of 32; 516 | **0 of 32; 419** | 0 of 32; 270 | 0 of 32; 150 | **32 of 32** |
| `straight-six-twin-turbo-30`, exhaust centre to 60 (**mark: none dead,** and the next three) | 0 of 8; 531 | **0 of 8; 484** | 0; 401 | | 0; 205 |
| `v6-35-na`, exhaust centre to 60; intake centre to 60 | 0; 606. 0; 586 | **0; 573. 0; 601** | 0; 525. 0; 550 | | 0; 349. 0; 389 |
| `first`, intake centre to 60 | 0; 601 | **0; 602** | 0; 599 | | 0; 605 |
| `four-cam-v8-50`, both lobes sooner; both later | | **0; 614. 0; 654** | 0; 606. 0; 621 | | 0; 595. not run |

- **22 is what the marks as first written gave, the fastest that holds both. It was not taken.** The free intake's row stands on a cliff: 419, 270, 150, and every one dead at 30. At 22 the engine nearly stalls, and an owner's build a little weaker than this one would be over the edge. The 250 was written before anyone knew the fall was that steep. The lead moved the choice the cautious way.
- **`archetypes/two-stage-cam-20`'s wild cam is no reason either way, and is out of the nightly.** It is the cam's own: started on it, the engine stops once in six as well (VER3).
- **S1's and VER3's own runs agree at 15 and 12:** S1's 180 throws, none dead; VER3's 31 moments of the free intake, none dead, 519 the least.
- **IT MUST NOT LAND WITHOUT S1's.** On the window's twenty-three alone, at 15: the straight six dies in 5 of 8 with the flank to 20, the four-cam in 8 of 8 with the flank to 10 (it does not idle on that flank at all there). Traced on the four-cam: the flank is there at 2.0 s, the engine lives on for six seconds in
  a hunt between 340 and 960 rpm, and dies when the cam map throws its phaser 20 degrees. At 4 degrees a second it dies too, 6 of 8.
- **The straight six, VER3's 0 of 7 against my 5 of 7: explained, to the last digit** (31 Dec 03:45, with VER3). On the window alone at 15 this row is an edge, and three small things of ours moved it:
  my probe made a one-step write before four blocks and VER3's before two, each of us believing it was one; my seeds there were 1 + 1000003 k, not what this page said; and one of my five fell to 42 rpm and caught itself. **With one write we agree in every digit.** Of 31 moments 4 die and 4 more fall under 60 rpm and catch themselves. Over S1's neither of us saw one die.
- **VER3's trap in the probe, read:** it says DEAD of an engine that fell under 60 rpm and caught itself. In the 15 and 18 tables here none did. In the old list of 44 one had (`v6-35-twin-turbo-pickup`'s wild cam: 546 at the end), so it was 43.

**Two corrections to every one-step row on this page** (31 Dec):
- **The write was made before four blocks, not one** (the same value each time; the lab asks for its tables again at each). The marks run both ways moved by 16 rpm at most and none died either way (next). The sweep, its 39 and the older tables were not run again.
- **The seeds:** the columns at 18 and above are as said above the table, k + 1 + 1000003 k. The column at 15 and the older sections used 1 + 1000003 k.

### On the window as pushed (50272c90, the tables baked), S1's and this over it

*Measured 31 Dec: the application's engine, 8 s of idle, each run read for 60 s; dead of moments; the least rpm with one write, then with four.*

| | dead | one write | four |
|---|---:|---:|---:|
| `four-cam-v8-50`, a free intake 325 to 643 | 0 of 32 | 421 | 425 |
| `straight-six-twin-turbo-30`, exhaust centre to 60 | 0 of 32 | 476 | 477 |
| `v6-35-na`, exhaust centre to 60; intake centre to 60 | 0 of 8; 0 of 8 | 572; 594 | 576; 582 |
| `first`, intake centre to 60 | 0 of 8 | 593 | 585 |
| flank 40 to 10: `v6-35-na`; `four-cam-v8-50`; `straight-six-twin-turbo-30` | 0 of 8 each | 341; 417; 473 | 352; 425; 465 |
| flank 40 to 20: the same three | 0 of 8 each | 397; 502; 484 | 381; 510; 490 |

The whole tier there: 1105 of 1107, red `host.sim.bakes` and `ui.build`. **VER3, 04:33: GO with one MEDIUM:** the first day case takes 35.6 s alone, over the 30 s of a day case: mended in the second form, above.

### The flank: a degree of it counts for one and a half

*Measured, both valves made free beforehand, one write at 8 s of idle; dead of moments, least rpm. The column "18" is the flank at the events' own rate; read 60 s but for the v6 at 18 (10 s).*

| Flank 40 to 10 | at once, S1's alone | 15 | 16 | 17 | 18 | **as filed: 12** |
|---|---:|---:|---:|---:|---:|---:|
| `v6-35-na` | 8 of 8 | 0 of 8; 222 | 1 of 8 | 3 of 8 | **8 of 8** | **0 of 8; 318** |
| `four-cam-v8-50` | 8 of 8 | 0 of 8; 409 | 0 of 8; 422 | 0 of 8; 308 | 1 of 8 | **0 of 8; 295** |
| `straight-six-twin-turbo-30` | 4 of 4 | 0 of 4; 423 | 0 of 4; 397 | 0 of 4; 368 | 0 of 4; 333 | **0 of 8; 470** |

Flank 40 to 20 as filed: none of 8 dead on each, least 505 (`four-cam-v8-50`), 485 (`straight-six-twin-turbo-30`), 378 (`v6-35-na`; 255 at 18). **The price:** 40 to 20 takes 1.7 s where it would take 1.1. It touches nothing else: all 1,021 throws of the sweep give the same sound with it and without, to the bit, from the start to 6 s after the write.

### The waits at 18

| Field, alone in its write | The throw | Seconds |
|---|---|---:|
| Intake or exhaust duration | 231 to 360; 231 to 140 | 3.6; 2.5 |
| Intake or exhaust centre, in or out | 110 to 60; 110 to 160 | 2.8; 2.8 |
| the same, 10 degrees; 5 degrees | | 0.6; 0.3 |
| A free valve's flank | 40 to 20; 40 to 10 | 1.7; 2.5 |
| A whole range in one write | a duration 140 to 360; a centre 60 to 160 | 6.1; 5.6 |
| Lift, shape, 1 mm duration, ports, valves | any | at once |
| The *Cam* control | 0.35 to 0.9; 0 to 1; down | 1; 1.8; at once |

### What else in the running engine calls what was written for a configure (READ, every caller)

| What takes a cam at once | Who calls it | |
|---|---|---|
| `Valvetrain::settle()` | `configure()`, its only caller now | by design |
| `configure()` | init and reset; a stopped engine (twice: a load, a key); `renderAt` under the fade, for another layout, size, fuel or air | by design: another engine |
| `ValveLab::apply(.., 1)`, all tables made at once | `settle()`; `events()` when the bore or the cylinders differ or the lab is taken up; `control16()` when the lab is taken up | **on a bore written while it runs it is called, and the lobes stay on their way:** the 1 says how the tables are made, not where the lobes stand |
| `haveLobes = 0` | `settle()`; `ValveLab::reset()`, whose only callers take the lab up from the reference's model | by design |
| `turning == 0` | the crank under 1 rad/s at the last tick | by design: a standing engine |
| `events()` on a rotary with free ports | reads the Spec's angles itself, whenever the valves are made | **outside:** a rotary has no lab; its free ports jump, as before the patch. Not measured |
| the second exhaust event (`auxOn` and its angles) | `apply()` | **outside:** a switch, at once, as before the patch; VER3 saw it kill, and its own help says the engine cannot start on it |

- **As before the patch, and not mended here:** where a bore is written on a running engine, the tables are made at once and every cylinder is put on the new one, its valve shut or not. VER3 names it as a possible click. It is older than this patch.
- **The other way: does a drag disturb the travel?** No. A bore or a stroke dragged by 3 % over 2 s, a write each block: the lobe is there when the rate says, within 0.03 s, and no block of it is faster than the rate. The lobe steps on the control's own tick; a write only says where to.
- **A reading, older than the patch, that shows for longer now:** the lab's shown 1 mm duration and overlap pair the table cylinder 0 uses with the cam built last. While a cam travels those are two cams, and the number is off by some 24 degrees, once by 110 for two blocks. The engine does not read it. A finding, not mended here.
- **S1's new term reads the cam as it stands** (`parkedClosing()`), so a cam on its way moves it with it; nothing there writes the lobes.

### The new cases

- The exhaust's centre to 60 on `archetypes/small-block-57-carb`, with the bore at the throw, the stroke and the *Cam* control half a second after, and the bore dragged: the lobe's own speed, its arrival and the engine's life. **Red on 2420dec0.** By night three builds, 1 % and 0.1 % of bore, stroke, control, at both times, and both dragged.
- The flank 40 to 20 on `four-cam-v8-50` and `straight-six-twin-turbo-30`, 40 to 10 on `v6-35-na`: speed, arrival, life. Red with the flank at the events' own rate.
- What a write costs, counted and not timed: every field of the valves; at the head of this page. The lab has a counter for it, `tablesMade`.
- Each of the four free angles across 720/0, there and back, on the dyno: never the long way, there in 2.2 s, or at once where it adds no overlap.
- A kind change on top of a write on its way goes on from where the cam stands.
- They run in two groups of their own (`valvetrain.integrated-4` and `-5`, 64 and 49 s here): the first group had grown past its 90 s.

### The sweep at 18: 1,021 throws, each read for 60 s

*66 Lab builds, 16 throws each (15 but on the archetypes), the application's engine, one write at 8 s of idle.* **39 stop.** The list at 15 further down was read for 10 s, so its counts and these do not compare: **"none on an archetype", said from it, is withdrawn.**

**31 of the 39 were in the old lists.** 28 of them do not start, or stand still, at every one of three starts on the cam; `cams/two-stage`'s exhaust centre to 60 at two of three; `cams/hot-street`'s two are below.
**Eight are new to it.** Each at 8 moments, 60 s:

| | dead at 15 | at 18 | started on the cam | what it is |
|---|---:|---:|---:|---|
| `archetypes/big-bore-70-pushrod-v8`, the wild cam | 8 of 8 | 8 of 8 | 8 of 8 | the cam's own: at 12 to 14 s, past the old reading's end |
| `archetypes/v12-65`, the wild cam | 8 | 8 | 6 | the cam's own |
| `archetypes/two-stage-cam-20`, the wild cam | 7 | 7 | 1 | stops at 10 to 12 s; also at once without this patch, 4 of 4. It mostly stands when started on it |
| `cams/stock-v8` and `cams/two-stage`, the exhaust's duration to 360 | 8; 8 | 8; 8 | 8; 8 | the cam's own |
| `archetypes/flat-plane-v8-45`, the wild cam | 2 | **6** | 1 | **the rate matters;** at once 3 of 4. Most stop 35 to 45 s after |
| `engines/bike-triple`, both lobes later | 0 | **8** | 8 | **the rate matters,** but it does not stand on that cam |
| `cams/race`, the intake's duration to 150 | 4 | **6** | 0 | **the rate matters:** next |

### Three throws that lived written at once and stop when they travel

*36 of the 39 stop written at once too (S1's patch alone, 1 to 4 moments). The other three, traced and tried on `main` (b8aa4a4a) with a slow hand: the field dragged evenly over the time given, 8 moments, 60 s.*

| | at once | travelling at 18 | a slow hand on `main` | |
|---|---:|---:|---|---|
| `cams/race`, intake duration 310 to 150 | 0 of 4 | 6 of 8 | over 4.4 s: 2 of 8; 15 s: **8 of 8**; 40 s: **8 of 8** | **the cam's.** Started on them it idles at 150, 165 and 240 up, and on none of 180, 195, 210, 225. Whatever goes through goes through that |
| `cams/hot-street`, both lobes 40 later | 0 of 2 | 8 of 8 | 2 s: **8 of 8**; 8 s: **7 of 8**; 30 s: **8 of 8** | **the cam's.** Written at once to 5, 10 or 15 later, 8 of 8 stop; to 25 later, 3 of 8 |
| `cams/hot-street`, exhaust duration 288 to 360 | 0 of 8 | 6 of 8 | 0.5 s: 0; 1 s: 5; 2 s: 5; 3 s: 5; 4 s: 4; 5 s: 0; 6 s: 1; 8 s and 30 s: 0 | **the moment's, not the travel's:** below |

**The last one, traced.** This engine hunts on its own cam, nobody touching it: from some 490 to 1600 rpm about once a second, down to 197 in 60 s. Each swing shuts the idle valve (0.00, its integral at 0.02) and draws the manifold down. At 8.0 s the write lands as the revs peak at 1606.
Written at once, the cam now has 104 degrees of overlap and the manifold falls only to 61 kPa: the swing is caught at 800 rpm. Travelling, the engine has nearly its old cam for that fall, the manifold goes to 50 kPa, and the trough half a second later meets 80 degrees of overlap with 156 mg trapped where it had 238 before the write. The idle valve is at 0.2 only when the revs are already at 641.
**So it is where in the hunt the write falls.** My 8 moments all wrote at 8.0 s, near the same peak (the seed moves the hunt little). With the write put at 8.0, 8.1 .. 8.9 s, one swing's length: **at once stops 5 of 10, travelling 5 of 10.** Neither is the better. Not S1's cam at rest (this build has no cam map, and the trace shows no phaser), and not the idle valve wound for the old cam: its integral is empty.
What would cure it is an idle that does not hunt on `cams/hot-street`. A finding for the idle's owner, not mended here.
**And the limit it shows of every row here:** a moment by seed alone is not a moment of a hunt. The marks' engines do not hunt so; I have not put their writes at other instants, but the nightly's dial cases do (14 instants, five builds).

### What a travel costs in processor time

*Measured, 31 Dec 01:44, for the lead: the thread's own CPU a block of 512 samples (10.67 ms of sound), warm idle, one write, the 3.2 s after it; nothing else of mine running; the filed rule before its counter was added. Milliseconds: mean; the worst block. `main` and S1's alone take the write at once.*

| | `main` b8aa4a4a | S1's alone | as filed |
|---|---:|---:|---:|
| `first`: centre to 60 | 2.5; 3.3 | 2.3; 2.7 | 1.9; 2.9 |
| `first`: centre by 10; duration by 10; by 50 | 2.4; 2.8. 2.7; 4.0. 2.3; 3.0 | 2.5; 3.6. 2.3; 2.9. 3.4; 4.3 | 2.5; 2.9. 1.8; 2.1. 1.9; 2.1 |
| `first`: flank 40 to 20 | 2.4; 2.9 | 3.5; 6.6 | 2.9; 5.4 |
| `four-cam-v8-50`: centre to 60 | 3.9; 6.6 | 3.6; 5.0 | 5.7; 6.2 |
| `four-cam-v8-50`: centre by 10; duration by 10; by 50; flank | worst 5.5; 5.1; 4.9; 3.7 | worst 4.0; 3.8; 3.9; 3.7 | worst 5.6; 6.9; 5.3; 4.5 |
| `small-block-57-carb`: the same five | worst 3.9 | worst 5.5 | worst 5.0 |
| the *Cam* control 0.35 to 0.9: `first`, `v16-45`, `small-block-57-carb` | worst 4.2 | worst 5.3 | worst 4.4 |
| **blocks over 10.67 ms, all of the above** | **0** | **0** | **0** |
| *a bore typed 30 % up, `first` (VER3's finding)* | *25 over, 617 to 644 ms behind* | *25; 621* | *22; 443* |

- **No block of any cam's travel is over real time.** Most of the spread between trees is the machine's: the idle before the write moves by as much (1.8 to 2.8 on `first`). One row stood 2 ms up through its travel, `four-cam-v8-50`'s centre to 60 (3.7 before, 5.7 through it); another row of the same engine idled at 5.6 with nothing moving, so I cannot say whose those 2 ms are.
- **Why (read):** a lab cam's travel does not go through `valves()`. It asks for new tables only when the last are made, one table a tick, and each only into a copy no cylinder is reading. (**That held only for the stage a cylinder reads:** the third form's mend, at the head of this page.) The *Cam* control does go through `valves()`, which without a changed bore makes no table.
- **The typed bore stays as slow as on `main`,** with a cam on its way or without. That is S1's to mend in `valves()`; nothing here stands on it.


### The checks

*On the filed commit unless said.*

- Whole tier: 1101 of 1103; red are `host.sim.bakes` and `ui.build`, the simulator's text having moved, as before every bake. (An earlier form of the counter `tablesMade` ran on for good and turned three of core's geometry cases red: a bore or a stroke changed, or put back, must land on the fresh start's engine to the bit. It goes back to 0 when no cam is on its way.)
- The nightly: green (624 s).
- 21 breaks, each red, the simulator's files back as they were after each: 18 of the first 19 with the flank at 18 (the control's rate; the lab's; the overlap; the closing sooner, and either way; the opening sooner, and either way; the sum for the furthest; the kinds; a standing engine; `reset()`; `settle()` left out, and in `valvesMade()`; the control downwards; the second stage; the requests held to the end; the long way round, twice); the overlap again, the flank at once, the flank at the events' own rate, and every table each step on the rule as filed, before the counter's last form (every table each step: after it).
- The 166 builds of the simulator's hash, nobody touching a cam: equal with the patch and without (over S1's).
- Applied by plain `git am` to the window's twenty-three (3adf7b62) and S1's 6d2278b0: the filed commit's tree. It applies on the branch's tip of 31 Dec 03:23 (50272c90, the window pushed and baked) as well; what was run there is above.
- **Not done:** no reading by ear. The key's bake is P's, after the window's.

---

## VOID, replaced by the fifth above (was filed 30 Dec, the fourth time, 2420dec0): held either way, 15 degrees a second

sha256 `2420dec0c181fdfa7cf223c47c5ec4d700ce9e412e2a1147f93a8797eb6fd9dc`, one commit (2ccb1b31) over the tables' window's twenty with H2's three after `h2-continuous-lift` (twenty-three, on 2ad8e81's code), by plain `git am`. **It replaces 0ce58c5b, 0e3980a3 and 4033bf31, all void.** For VER3 and P.

**The rule** (the lead's, 30 Dec 14:21): *the furthest of the overlap's growth, the intake's closing and the exhaust's opening, sooner or later, is held to 15 degrees a second.* Every field of the write travels with it. The *Cam* control is held to 0.55 of its range a second upwards.
At once, as before: a lift, a shape, ports and valves alone; a lobe edge that adds no overlap and moves neither of the two; a standing engine; a configure; a fresh start.

### The five

1. **Either way: in.** Both lobes sooner (intake centre 60, exhaust centre 160): `archetypes/four-cam-v8-50` and `straight-six-twin-turbo-30` live at every rate from 22 down, 8 moments of 8, 601 rpm or more at 15.
2. **The kind change (cam to free valve) was a write that nothing held; it is now one that travels.** The new kind begins open over 1 mm where the old one was (of the stage it is on): joined at the seat, a free valve's steep flanks flow at once, and that alone killed the four-cam.
   Brought through as a rebuild instead, it died too (tried). **What is left is not the both-lobes matter:** a free valve's lobe is fuller, so each degree of it is worth more overlap; that is why it wants the slowest rate of all rows. A case holds it, each way.
3. **The rate: 15,** below. `content/builds/first.json`: below.
4. **`haveLobes = 0` in `reset()`:** a case holds it (the lab left, its cam edited, the lab taken up again).
5. **`archetypes/two-stage-cam-20`'s wild cam:** it is the limit's, not chance: at most moments dead at 25 and 22, at none of 8 at 18 to 15. (It is a rough cam even when started on it: one of three such engines stood still after ten seconds.)

### The rate, on the engine the application opens

*Kinds of run (`heat-seeds.md`): the application's engine, `reset(rate)` then `applyBuild`, warmed once and its heat free; first by itself, no seed: its least rpm, or D for dead; then, of other moments of the same engine (the seed written after the first block), how many died. One write after 8 s of idle.*

| | 22 | 18 | 17 | 16 | **15** |
|---|---|---|---|---|---|
| `four-cam-v8-50`, a free intake at 325 to 643 | 141; 4 of 7 | D; 7 | 64; 2 | 124; 1 | **163; 0** |
| the same, a free intake at 290 to 590; a free exhaust | 108; 5. 2 of 6 | 428; 0. 358; 0 | 363; 0. 328; 0 | 405; 0. 349; 0 | **370; 0. 394; 0** |
| `two-stage-cam-20`, the wild cam | 7 of 7 | 477; 0 | 776; 0 | 785; 0 | **793; 0** |
| both lobes sooner; both later (`four-cam`, `straight-six-twin-turbo-30`) | 602; 0 | 608; 0 | 602; 0 | 612; 0 | **610; 0** |
| `four-cam-v8-50`, `pushrod-v6-38`, one centre to 60 | 419; 0 | 235; 0 | 288; 0 | 275; 0 | **274; 0** |
| `twin-turbo-hot-vee-v8-40`, `v12-65`, `big-block-74` | 0 | 139; 0 | 162; 0 | 197; 0 | **173; 0** |
| *with a cam map that steps at idle:* | | | | | |
| `first.json`, intake centre 130 to 60 | D; 2 of 11 | 92; 4 of 14 | D; 8 | 202; 4 | **204; 2** |
| `straight-six-twin-turbo-30`, exhaust centre to 60 | 376; 0 | 132; 0 | D; 0 | D; 4 | **112; 5** |
| `v6-35-na`, intake centre to 60; exhaust centre to 60 | D; all. 2 | D; 7. 190; 0 | D; 7. 219; 0 | D; 7. 173; 0 | **D; 7. 153; 0** |
| ***the same three, over S1's cam at rest*** (b406207f) | | **494 or more; 0 of 35** | | | **533 or more; 0 of 35** |

- **15 is the fastest rate tried that stops no build on a cam it can run, once the map's rows are set apart.** From 18 to 16 the four-cam's free valve still dies.
- **`first.json`, the engine the application offers first.** Of eight throws two killed it: the intake's centre from 130 to 60, the end of its field, and a wild cam it does not start on. To 80, to 100, either duration to 360, the exhaust's centre to 60, both lobes sooner: none in 15, at any rate. At 15 it lives on the default engine and dies at 2 moments of 14.
  **Why it dies is its cam map, not the throw:** the two lowest rows ask 0 degrees at a load of 0.75 and 60 at 0.95. The thrown cam fills the manifold to 80 kPa, the map gives the whole phaser, and it runs away. **No rate cures that. S1's cam at rest does: 0 of 15, least 603 rpm.** S1 (16:40): the step is the bake's, on all
  14 builds with a cam map, and the rows are its own to cure. So this card is S1's, and its refile is what `first` waits for.
- **Why slower is not simply safer on the map's rows** (22 worse than 25 for `first`; 16 and 15 worse than 18 for the straight six): the map gives its degrees at 80 kPa however the engine came there. A fast throw drops the revs first, which opens the idle valve wide; a slow one meets the map with the valve nearly shut. Traced on `v6-35-na` (below).

### The waits at 15, both ways

| Field, alone in its write | The throw | Seconds |
|---|---|---:|
| Intake or exhaust duration | 231 to 360; 231 to 140 | 4.3; 3.0 |
| Intake or exhaust centre, in or out | 110 to 60; 110 to 160 | 3.3; 3.3 |
| the same, 10 degrees; 5 degrees | | 0.7; 0.3 |
| a duration 10 % longer | | 0.8 |
| A whole range in one write | a duration 140 to 360; a centre 60 to 160 | 7.3; 6.7 |
| Lift, shape, 1 mm duration, ports, valves | any | at once |
| The *Cam* control | 0.35 to 0.9; 0 to 1; down | 1; 1.8; at once |

A hand that drags a centre faster than 15 degrees a second sees the engine follow behind it. The manual's page on the valvetrain now says that an edit arrives over a time.

### The sweep: 66 Lab builds, 16 throws each (15 but on the archetypes), 1021 in all, at 15

The application's engine, one write each: **44 stop it.** Each of the 44 was then tried at four other moments, and the engine started on that cam three times:

- **36 are cams the engine does not start on:** 24 on 11 bikes (the intake closing 60 later, both lobes later, the intake's centre to 160), and 12 on `cams/stock-v8`, `cylinder-deactivation` and `early-intake-closing`, and `archetypes/v12-65`, `straight-six-twin-turbo-30` and `v6-35-twin-turbo-pickup`. No rate owes them anything.
  (S1's cam at rest saves 7 of the archetypes' 8 even so, 0 dead of 28.)
- **8 are cams it can start on, each named:**

| Build | Throw | Other moments | Why |
|---|---|---:|---|
| `archetypes/v6-35-na` | intake centre to 60 | 4 of 4 | its cam map; **0 of 4 over S1's cam at rest** |
| the same | intake duration to 360 | 4 of 4, and with S1's | **traced below: the idle valve has nothing to draw with on a full manifold.** H2's, and its map's |
| `cams/early-intake-closing` | exhaust centre to 60; both lobes later | 4; 4 of 4 | its own hunt at idle: no rate from 25 to 6 cured it |
| `cams/hot-street` | both later; exhaust duration to 360; intake duration to 150 | 2; 0; 0 of 4 | its own hunt: it dies when the write meets a trough |
| `cams/two-stage` | exhaust centre to 60 | 0 of 4 | a cam it hardly runs on: it stood still in 2 of 3 starts on it |

The two hunting cams wait for H2's cure of the hunt. *Not swept: other moments of the 977 throws that lived; the free valve's angles beyond the three throws above and small-block's, roadster's and big-block's.*

### `v6-35-na`, intake duration 246 to 360: what kills it (traced after the filing)

*The application's engine and the window's tree with the patch; the phaser's range at 0 where said, which is what S1's cam at rest comes to at an idle.*

| No phaser | rpm | manifold | idle valve |
|---|---:|---:|---:|
| **started on that cam**, steady | 700 | 99 kPa | **0.27** |
| brought to it over 9 s: at 7/8 of the way | 639 | 95 | 0.14 |
| at the end of the way | 597 | 98 | 0.17 |
| 0.25 s later | 404 | 100 | 0.28 |
| 1.4 s later | 0 | 101 | 0.83 |

- **The intake closes so late that the engine pushes most of its charge back out, and it idles only on a manifold at the outside pressure.** There the idle valve has almost no pressure to draw with: from 95 to 99 kPa the opening it needs doubles, 0.14 to 0.27. Its hand moves by the revs' error and comes too late; the revs fall, and
  each lower rev fills the manifold more. Started on the cam, the valve stands open already. **So it is the full manifold at low speed, not the limit's.**
- **By time:** 4.3 s (the patch's) dies, 9 s dies 3 of 3, 15 s lives 2 of 2 (323 and 489 rpm). To 320 degrees it lives (573 rpm); to 340 not.
- **With its phaser and today's map** another thing comes first: the map strikes at 80 kPa, half-way. The engine falls to 145 to 174 rpm, and over 9 or 15 s it lives, 5 of 5, for the map's 40 degrees close the intake sooner. At 4.3 s it dies. *I had written that 9 s kill it too: that was with the cam at rest; on the window's tree it lives.*
- **Whose:** the idle's hand on a nearly full manifold: H2's. No rate a person would bear closes it.

### The five restated Lab cases: what moved, and why

| Case (`ValvetrainLabTest.cpp`) | What was asked | Now | Why |
|---|---|---|---|
| "a cam edited while the engine runs" | the edited cam in every cylinder by the end of the run, the area's step within a table's own slope | in within the rate's time and two turns, not sooner, going and coming back; the same bound on the step (1.01) | 31 degrees of duration move the closing 15.5 |
| "a cam dragged while the engine floats" | every step of a drag taken within two turns | the same bound, on steps that make the lobes fuller and leave their ends; then one that moves the ends 12 degrees, within the rate's time and two turns | the old steps moved the ends 1 degree each 5 ms, 200 a second |
| "two stages: the second lobe dragged into float and out" | 400 ticks enough each way | the rate's time for 30.5 degrees more, each way | the lobes differ by 61 degrees of duration |
| "float: the bounce is on the valve that floats" | the two lobes swapped in one step | the same, the step taken as a standing engine takes it | its old fault is of one step; it still turns red |
| "two stages: a valve set free while the engine runs" | the free angles in after 400 ticks | asked once the lobes are there, within 6 s | a kind change travels |

No bound was widened. No golden moved.

### The checks, on the file as filed

- **The whole default tier: passed 1098, failed 2, skipped 0 of 1100:** `host.sim.bakes` and `ui.build` (its `bake.cells` and `bake.checked`), the keys' pair, red on the window's tree without this patch as well. No compiler warning; lint clean.
- **The nightly: passed:** 142 throws, none dead, the least 123 rpm (the four-cam's free intake, whose case asks only that it lives).
- **A cam nobody touches:** `[.simhash]` equal on all 166 whole builds, against the window's tree.
- **Breaks, 15, each red:** either model's limit out; the overlap, the closing, the closing's sooner half, the opening, the opening's sooner half not counted; their sum for their most; the kind change not joined; a standing engine limited; `reset()`'s line out; the configure not told; downwards limited; the second stage not counted; the tables made only
  at the end. (The two old faults of the float were broken on the filing before; their cases have since only been given other steps.)
- **Restated, five cases of the Lab's own,** each saying what it held: "a cam edited while the engine runs"; "a cam dragged while the engine floats"; "two stages: the second lobe dragged into float and out"; "float: the bounce is on the valve that floats"; "two stages: a valve set free while the engine runs".
- **Owed by others:** VER3's read; P's keys-only measure on this sum.
- **Not done:** N1's pipes' law under it; a car in gear on this form (section below: nothing died under a real pedal); macOS and Windows; listening.

---

## The third filing, 30 Dec (0ce58c5b, void): 22 degrees a second, chosen on seeds

sha256 `0ce58c5bb14a4d83b5a107442a01989a29772c91c1f0ff5b1e252b80abfcb61d`, one commit (c38d20d3) over the tables' window's twenty on the round's head (`sim` e09e5bbe, `content` f5b5c6ac, `tests` 7b308591, as P's), by plain `git am`. **It replaces 0e3980a3 and 4033bf31.** The rule is the second filing's, below; only its number
moved, from 25 to 22, with the comment and the two test files that hold it.

**Why again.** HEAT's rule (`heat-seeds.md`): my moments all shared one stream of the engine's noise, so my counts said *that* a throw can kill, not how often. Every throw that decided the number was run again on seeds (`noise.rs`, 1 + 1000003 k):

| Dead, of 8 seeds, on the thirteen | no limit | 35 | 25 | **22** | 18 |
|---|---:|---:|---:|---:|---:|
| `archetypes/four-cam-v8-50`, exhaust centre to 60; intake centre to 60 | 8; 8 | 8; 8 | 0; 0 | **0; 0** | 0; 0 |
| `pushrod-v6-38`, exhaust centre to 60 | 8 | 8 | 0 | **0** | 0 |
| `straight-six-twin-turbo-30`, the same | 8 | 8 | 0 | **0** | 0 |
| `twin-turbo-hot-vee-v8-40`, intake duration to 360 | 8 | 8 | 0 | **0** | 0 |
| `two-stage-cam-20`, the wild cam | 8 | 6 | 2 | **0** | 0 |
| `turbo-four-20-gdi` and `first`, intake centre to 60 | 8 | 4 | 6 | **0** | 3 |
| `v6-35-na`, exhaust centre to 60 | 8 | 1 | 0 | **6** | 0 |
| `v6-35-na`, intake centre to 60 | 8 | 0 | 8 | **8** | 8 |
| `four-cam-v8-50`, both lobes later (VER's) | 8 | 0 | 0 | **0** | 0 |
| `flat-plane-v8-45` and `v12-65`, the intake closing later | 8 | 0 | 0 | **0** | 0 |
| `engines/v10-90`, `v16-45`, `w12`, `w16`, the control (H2's row) | 8 | 0 | 0 | **0** | 0 |

- **`two-stage-cam-20` decides it.** With more seeds, over S1's cam at rest: **22 dead of 60 at 25, 0 of 60 at 22,** and 0 of 12 each at 20, 18, 15 and 12. So 25 was not the fastest rate that spares it; 22 is, of those tried.
- **Two things I had said and take back:** that 25 saves `turbo-four-20-gdi` and `first` (chance: 6 of 8 die there), and that 18 saves nothing more.
- **The rows that jump about are builds with a cam map** (the turbo four, `first`, `v6-35-na`): the map strikes, or not, as the engine happens to stand. Over S1's cam at rest (b406207f, which S1 has since withdrawn to refile) every one of them is 0 of 12, at 25, 22 and 18. **To be run again on the refile.**
- **What a rate cannot save,** 12 seeds each, over the cam at rest: `cams/early-intake-closing` 12 dead at 25, 22, 20, 15 and 12 (1 at 18: a window in its hunt); `cams/hot-street` 1 to 3 dead on each of its three throws at any rate; `v6-35-na`'s intake duration to 360, 12 at every rate.

**On the window's own tree at 22:** the 590 throws of 24 Dec: 38 dead (255 without a limit, on the thirteen). They are the hunting cams, cams the build does not start on, the builds with a cam map, and one of two of `cams/two-stage`'s exhaust centre (not traced).

**The price at 22:** the largest one-lobe throws take 2.9 s (a duration to 360), 2.3 s (a centre by 50 degrees) and 2.1 s (the exhaust's duration down to 140); 10 degrees of centre 0.45 s.

**The checks, on the file as filed, over the twenty:**

- **The whole default tier: passed 1097, failed 2, skipped 0 of 1099.** `host.sim.bakes`, and `ui.build` (its `bake.cells` and `bake.checked`: "waiting to bake" for "baked"). **Both of `ui.build`'s are red on the twenty without this patch as well,** tried: the tree has no bake yet. Both want the window's bake of the keys. No compiler warning; lint clean.
- **The nightly: passed,** 126 throws, none dead, the least 444 rpm. **`[.simhash]`:** 166 of 166 whole builds equal to the twenty's.
- The 13 breaks were run at 25; only the number has moved since.
- **Not done:** as below, and over G's twenty-first (tests only, not filed yet).

---

## The second filing, 30 Dec (0e3980a3, replaced): three ways a cam kills an idle, not one

sha256 `0e3980a3cc44d204eb70307f2c4594ba0a44a5ae27d2c6921c75df5b0c133c85`, one commit (c5da9fb0) over the tables' window's thirteen, by plain `git am`. **It replaces 4033bf31,** after VER's reading: both lobes 38 degrees later, with hardly any overlap added, killed
`archetypes/four-cam-v8-50` through my limit. VER is right: overlap was not the whole quantity.

**The rule now:** *the furthest that more overlap, a later closing of the intake, or a later opening of the exhaust has to go is held to 25 degrees a second.* The *Cam* control keeps its own 0.55 of its range a second (its lobes move one way together). A write that asks for none of the
three is taken at once; so is any on a standing engine, at a configure and at a fresh start.

### The trace: `four-cam-v8-50`, intake centre to 150 and exhaust centre to 74 (VER's throw)

| After the write | rpm | overlap | intake closes | exhaust opens | manifold | idle valve | phaser |
|---|---:|---:|---:|---:|---:|---:|---:|
| before | 705 | 24 | 643 | 95 | 42 kPa | 0.10 | 0 |
| 0.46 s | 682 | 35 | 657 | 115 | 45 | 0.11 | 0 |
| 0.70 s | 603 | 40 | 661 | 133 | 56 | 0.14 | 0 |
| 0.88 s | 453 | 40 | 665 | 133 | 75 | 0.21 | 0 |
| 1.06 s | 239 | 40 | 656 | 133 | 96 | 0.46 | 9 |
| 1.30 s | 0 | | | | 101 | 0.66 | 17 |

- **What steps is the air the engine needs.** On the new cam it idles at some 78 kPa where the old one did at 42. The later intake pushes part of the charge back out, the later exhaust leaves the piston to push the gas out. The idle opens its valve, but the manifold fills too slowly. Given over 3 s it fills
  along with it and the least is 663 rpm.
- **The phaser is not the cause here:** it moves only below 400 rpm. **So it is not the same thing as `v6-35-na`'s intake centre,** where the map strikes a recovering engine (the next section).

### The sweep: 66 Lab builds, ten throws that add little overlap or none, two moments 2 s apart, 1320 runs

| Throw | Dead of 132: no limit | through 4033bf31 | with this patch |
|---|---:|---:|---:|
| both lobes later, up to 40 degrees | 22 | 20 | 20 |
| the intake's centre to 160 | 14 | 14 | 13 |
| the intake 60 longer, closing later only | 26 | 26 | 22 |
| the exhaust 60 shorter, opening later only | 3 | 3 | 2 |
| both lobes sooner; intake or exhaust duration to 150 | 0 | 0 | 0 |
| the exhaust's centre to 160; 60 longer, opening sooner only | 2 | 2 | 2 |
| the intake 60 shorter, closing sooner only | 1 | 1 | 1 |
| **All of 1320** | **68** | **66** | **60** |

**The sum hardly moves because nearly all of it cannot be saved:** 35 pairs of a build and a throw killed through 4033bf31. Each, and VER's, was then started on its cam, and given it over 0.5, 1, 2 and 4 s.

- **26 pairs, all on 11 bikes: the engine does not start on that cam.** Two of them ran when given it over 4 s (`engines/bike-triple`, both lobes later; `engines/bike-v4-bigbang`, intake centre to 160), at 25 they mostly die.
- **What 4033bf31 missed and this saves:** `archetypes/four-cam-v8-50` (VER's throw), `v12-65` (both later; the intake closing later) and `flat-plane-v8-45` (the intake closing later). The least rpm on them is 587, 181 and 597. (The last two did not
  start on the later-closing intake, and run on it when it is given to them.)
- **What still stops on a cam it can start on:** `v12-65` with the exhaust opening 60 later (3 of 3; it dies over 4 s too: its map; **S1's cam at rest cures it, 0 of 3**), and the two that hunt, `cams/hot-street` and `cams/early-intake-closing`.

### The quantity and the number

| Form, at 25 | `four-cam-v8-50`, least of 4 | The largest one-lobe throw |
|---|---|---:|
| overlap, and the intake's closing | dead, 171, 172, 179 | 2.6 s |
| **the furthest of the three** | **587 to 594** | **2.6 s** |
| the sum of the three | 643 to 651 | 5.2 s |

The sum saves `engines/bike-triple` besides, and a hunting cam once in four; it doubles the wait on every plain change of duration. **I took the furthest of the three.**

**25 stands:** on the 104 pairs that died or fell far, and VER's throw, at three moments: 92 dead of 315 at 35, 91 at 25, 88 at 18. What 18 saves is one run in three on a bike that cannot start on that cam, and hunting cams. The choice of 25 over 35 rests, as before, on the overlap throws of the next section.

**The price, by field** (alone in its write, from the default lobe of 231 degrees at 110):

| Field | the way that waits | seconds | the other way |
|---|---|---:|---|
| Intake duration | longer, to 360 | 2.6 | at once |
| Exhaust duration | longer, to 360; **shorter, to 140** | 2.6; 1.8 | - |
| Intake centre | in, to 60; **out, to 160** | 2.0; 2.0 | - |
| Exhaust centre | in, to 60 | 2.0 | at once |
| Lift, shape, 1 mm duration, ports, valves | | at once | at once |

A change of 10 degrees of centre takes 0.4 s. Across a whole range in one write, 4.4 s for a duration and 4 s for a centre.

**VER's last row, said plainly:** while a write is on its way, *every* lobe field of it goes along by one share, lift and shape too, so that what stands on the way is a cam between the two (a longer seat with the old 1 mm duration is not one). The file's comment now says so, and a case holds it.

### The checks, on the file as filed

- **The whole default tier: passed 1058, failed 1, skipped 0 of 1059.** The one is `host.sim.bakes`, the keys. No compiler warning; lint clean.
- **The nightly case: passed:** 126 throws, none dead, the least 430 rpm. Run before one last edit of another test file; the simulator is the same.
- **A cam nobody touches:** `[.simhash]` equal on all 166 whole builds, on the same simulator.
- **Breaks, 13, each red:** the control's limit out; the Lab's out; each of the three ways not counted (3); their sum for their most; a standing engine limited; the configure not told; downwards limited; the second stage not counted; the tables made only at the end; two old faults of the float.
- **P's keys-only measure is of 4033bf31** and is to be made again on this file.

**A fourth Lab case is restated,** beside the three below: "float: the bounce is on the valve that floats". It swaps the two lobes in one step, which is two of the three ways at once, so the swap is now taken as a standing engine takes it; the old fault still turns it red. And of the three: a floating drag's steps now open the
exhaust sooner and make the intake's lobe fuller, for a longer intake waits; and in "two stages" the exhaust's way into the float waits too.

**Not done:** the dyno's load; N1's pipes' law under this patch; macOS and Windows; listening. **Not traced:** `two-stage-cam-20`'s wild cam.

---

## The first filing, 30 Dec (4033bf31, replaced): the rate's number, and the overlap

sha256 `4033bf310d820c552d613466c3895d21762afafbeb37a173ee7250f065cc62ac`, one commit (d0707ab9) over the tables' window's thirteen (the thirteenth `h2-continuous-lift` 1cd44211), by plain `git am`. For VER; then a simulator window with a bake of the keys. Sections 1 to 5 below are the study
of 24 Dec that led to it; where a number differs, this section is the later one.

**What it does.** Only the growth of the valve overlap is held to a rate: the *Cam* control 0.55 of its range a second upwards, the Lab's cams 25 degrees of overlap a second (`sim/valvetrain/lobes.fm`). A change that adds no overlap is taken as today.
So is any change on an engine that stands still, at a fresh start, and where the engine is configured again.

**A build loaded over a running engine** that needs no configure takes a cam with more overlap at the rate (the lead's ruling, 30 Dec: it is a write across the range like any other). Tried, and a case holds it:
`archetypes/small-block-57-carb` loaded over itself with an intake duration of 360 falls to 623 rpm at the least and idles on. Another engine loaded over it has its own cam at once.

### The two numbers, on the window's tree

**The Lab:** every one of 66 builds, each of four lobes thrown to its end, and the wild cam on the 31 archetypes, two instants:

| | no limit | 35 degrees/s | **25** |
|---|---:|---:|---:|
| Dead of 590 | 255 | 51 | **37** |

Then the 32 throws that killed at either rate, at four instants each, and each engine started on that cam to see whether it can run on it:

- **25 and not 35.** Eight builds that can run on their cam stop at 35 and not at 25: `archetypes/four-cam-v8-50` (both centres), `pushrod-v6-38`, `straight-six-twin-turbo-30`, `v6-35-na` (exhaust centre), `turbo-four-20-gdi` and `first` (intake centre),
  `twin-turbo-hot-vee-v8-40` (intake duration), `two-stage-cam-20` (the wild cam).
- **Not slower than 25:** 18 saves no further build outright, and stops `turbo-four-20-gdi` and `first` once each.
- **Four builds still stop at 25 on a cam they can start on:** the next section, each with its cause.
- The other 16 throws are cams on which the engine did not start.

**The control: 0.55.** H2's row and two others on its five engines, and 0 to 1 on all 60 builds that use it: at 0.55 and at 0.5 the same runs die, `engines/rotary-4` (H2's) and `v10.json` (which does not start at 0). 0.5 saves nothing. The least rpm on the five engines is 428 for 450.

### OPEN: who still stops at 25, and why (30 Dec, after the filing; the patch is unchanged)

Moments 2.03 s apart, eight of them, so that no two share a run of firings (S1's finding).

**1. `archetypes/v6-35-na`, intake centre to 60. Not a coin, and not the limit: its own cam map.**

| | 25 | 35 | 25, S1's cam at rest | 35, S1's cam at rest |
|---|---:|---:|---:|---:|
| Dead of 8 | **8** | 0 | **0** | 0 |
| Least rpm | 0 | 214 to 270 | **527 to 555** | 213 to 252 |

- **What moves at that instant is the phaser.** At 25, 2.0 s after the write, the engine stands at 547 rpm with 53 degrees of overlap and the manifold at 77 kPa, and is catching itself: 635 rpm at 2.2 s. Then the manifold passes 80 kPa, the map takes that for load
  and adds 10, 22, 35, 40 degrees within half a second, on top of the cam's own. 398 rpm, 166, 0.
- **At 35 it is luck.** The engine falls faster, to 262 rpm, which opens the idle valve to 0.46 before the map's 40 degrees are in; that air throws it back to 824. It lives on the valve, not on the rate.
- **With S1's cam at rest** (`s1-cam-rest` b406207f, over patch 3) the phaser stays at 0 and it idles on.

**2. The same build, intake duration to 360: 8 of 8 dead at 25 and 35, with the cam at rest or without. Not the rate:** ramps of 4, 6 and 9 s kill it too, over the cam at rest (corrected at the head of this page: on the window's tree 9 s does not) (one of 12 s did not). It does idle when started on that cam (641 rpm at the least in 28 s). So long an event closes the intake so late that the
charge is pushed back out: the manifold stands at 100 kPa by the end of the throw with nothing left to give. H2's to know; no rate of ours closes it.

**3. `cams/hot-street`: it dies of its own hunt.** Left alone on its own cam it swings between some 300 and 1600 rpm (section 5 of `v-cams-start.md`). The write kills it when it lands near the bottom of a swing, and not when it lands elsewhere:

| Dead of 8 | 35 | **25** | 12 | 6 |
|---|---:|---:|---:|---:|
| exhaust centre to 60 | 3 | **3** | 2 | 0 |
| intake centre to 60 | 2 | **2** | 0 | 0 |
| exhaust duration to 360 | 5 | **5** | 3 | 2 |
| *the largest throw of one lobe takes* | *1.8 s* | *2.6 s* | *5.4 s* | *10.8 s* |

**4. `cams/early-intake-closing`, exhaust centre to 60: the same, and no rate closes it.** It hunts between 506 and 930 rpm on its own cam. Dead of 8: 7 at 35, **7 at 25**, 5 at 12, **8 at 6**.

**So 3 and 4 wait for a cure of their hunting (H2's list), and I would not buy them with the rate:** 10.8 s for a typed cam, and one of the two dies all the same.

### With S1's cam at rest: 25 stands

| Dead of 590 | 35 | **25** |
|---|---:|---:|
| the thirteen | 51 | **37** |
| the thirteen and S1's cam at rest | 32 | **21** |

- **It cures `archetypes/v12-65` whole** (all five throws), and every wild cam but `two-stage-cam-20`'s (dead twice of 6).
- **35 still loses builds that can run, all four times of four:** `archetypes/four-cam-v8-50` (both centres) and `pushrod-v6-38`. At 25 none of these. So the number does not turn when S1's is in.
- **By the ruled measure, at 25 with S1's in:** the throws left on a cam the build can start on are the ones above (2, 3, 4) and `two-stage-cam-20`'s wild cam, in 2 of 6 (not traced; no slower rate tried on this tree).
- **One thing for S1:** with the cam at rest two throws go the other way. Intake duration to 360 on `archetypes/twin-turbo-hot-vee-v8-40` (0 of 6 dead without it, 6 of 6 with it) and on `three-cylinder-10-turbo` (0 of 2, 2 of 2). Neither then starts on that cam, where the hot vee did without it: the map's advance
  closed the late intake earlier, and that was what let it run. An extreme cam; it is S1's trade to weigh.

### In gear (the thirteen, two moments each)

Third gear, the pedal held, the whole throw in one write:

| | pedal | without the limit | with it, 25 |
|---|---|---|---|
| `archetypes/small-block-57-carb`, intake duration to 360 | 0.2 and 0.4, pulling, 2700 to 4100 rpm | lives | lives, no dip |
| | 0.05, 911 rpm | 545 rpm at the least | 869 |
| | up, at a stand | **dead** | 641 |
| `engines/w16`, the control 0.35 to 0.9 | 0.2 and 0.4, 3600 to 6600 rpm | lives | lives, no dip |
| | 0.05, 974 rpm | 455 | 984 |
| `archetypes/v12-65`, exhaust centre to 60 | 0.2 and 0.4 | lives | lives, no dip |
| | 0.05, 1114 rpm | **dead** | 572 |
| | up, at a stand | **dead** | 247 |

**Under a real pedal a throw kills nothing, with the limit or without; it is idle and near it that kill.** (`engines/w16` with the pedal up stalls as my probe takes third at a stand, before any write; `v6-35-na` is an automatic my probe left in neutral: neither is counted.)

### The price

- **A drag of the control over half a second lags 284 ms for today's 87,** and cannot be as today: it is as fast as what kills. A drag over one second lags 92 ms for 88 (computed; the case reads 97 with its blocks).
- A whole throw of the control takes 1.8 s; the largest throw of one Lab lobe 2.6 s; a duration 10 % longer about half a second.
- It holds at any speed, also where an engine at 5000 rpm would not need it.

### The checks, on the file as filed

- **The whole default tier: passed 1058, failed 1, skipped 0 of 1059.** The one is `host.sim.bakes`, the keys. No compiler warning; lint clean.
- **The nightly case: passed** (7 min): H2's row at 14 instants on five engines, and four archetypes with four lobes at three instants: 118 throws, none dead, the least 433 rpm.
- **A cam nobody touches:** `[.simhash]` equal on all 166 whole builds, against the same tree without the patch.
- **Breaks, 8, each red:** the limit out of the control; out of the Lab; an engine at a stand limited; the configure not told; downwards limited too; the second stage's overlap not counted; the tables made only at the end; the old fault of the floating drag; (made at 35, the cases have
  since only changed that number).

**The three Lab cases, restated** (each says so where it stands):

| Case | Before | Now |
|---|---|---|
| "a cam edited while the engine runs" | in within the run, valve shut | the bigger cam within the rate's time and two turns, not sooner; back again within two turns; every step with the valve shut |
| "a cam dragged while the engine floats" | each step within two turns | the same, on steps whose centres go out so that no overlap is added; then the centres back in, within the rate's time and two turns |
| "two stages: the second lobe dragged into float and out" | 400 ticks each way | into the float as before; out of it, which adds 30.5 degrees, with the rate's time |

**With the window's other patches:** over the thirteen and then `d-car-speed`, `heat-slow-states`, `g-junction-step` and `g-rebuild-glide` it goes in by plain `git am` (applied only, not run).

**Not done:** the dyno's load; N1's pipes' law under this patch (its base is moving); macOS and Windows; listening.

---

Asked by the lead (21:04), found by H2 (`h2.md`, 13b). MEASURED unless marked READ or JUDGEMENT.
The valvetrain is package E's by its files' heads (READ); I took the question as it was sent to me.

## In short

- **Confirmed.** The cam put from 0.35 to 0.9 in one write kills the V10, V16, W12 and W16, 14 of 14 each (H2 has 10 of 14 on the V10: other instants). From 0 to 1 it kills **the default V8** too, and the 13 builds made on it.
- **It is wider than the control.** Half the shipped builds, every archetype among them, do not use that control but the Lab's cams. There a duration or a lobe centre typed far kills as well: 100 of 190 runs.
- **One cause:** the valve overlap grows faster than the idle can follow. Lift, the lobe's shape, port quality and any change that shrinks the overlap never killed.
- **I propose a limit on how fast the overlap may grow:** the control at 0.55 of its range a second, the Lab's cams at 25 degrees of overlap a second. H2's row: **0 dead of 70 on today's idle, 0 of 70 on H2's law.**
- **It does not save every Lab build:** 22 of 190 of those hard throws still kill, against 100 today. Most of the rest die by their phasers or cannot idle on that cam at all.

## 1. What exists today (READ)

| What a person writes | What spreads it |
|---|---|
| The *Cam* control (`valve.cam`, model Reference) | the dials' 80 ms filter (`kDial`, `engine.fm`): 95 % there in 0.24 s, whatever the change |
| The Lab's durations, lifts, centres, shapes, free valves' angles | **nothing.** A new table is made, and each cylinder takes it at its next shut valve: all within a turn or two of the cam |
| Valve sizes, port quality, number of valves | the same: a new table |
| The phasers' range | the phaser's own rate (200 degrees a second, asked by map or schedule) |
| Bore, stroke, displacement | the dials' 80 ms or N1's sizes in place; **S1's clock is to carry them.** Nothing here touches them |
| Two stages, a free valve, the second exhaust event turned On | switches: at once |

So S1's clock and this do not meet: no cam angle is on it.

## 2. The control: how fast an engine can follow

H2's law applied; one write or a straight ramp; warm idle. Dead of 14 instants, 0.35 to 0.9:

| | one write | over 0.25 s | 0.5 s | 1 s | 1 s, today's idle |
|---|---:|---:|---:|---:|---:|
| V10 90 | 14 | 14 | 14 | 0 | 0 |
| V16 | 14 | 14 | 14 | 0 | **8** |
| W12 | 14 | 14 | 14 | 0 | 0 |
| W16 | 14 | 14 | 14 | 0 | **9** |
| T-plane triple | 0 | 0 | 0 | 0 | 0 |

**The time grows with the change, so it is a rate.** The shortest ramp of those tried with none dead on any of the four (four instants each):

| Change | 0 to 0.5 | 0.35 to 0.6 | 0.35 to 0.75 | 0.5 to 0.9 | 0.35 to 0.9 | 0 to 1 |
|---|---|---|---|---|---|---|
| Shortest | one write | one write | 0.75 s | 0.75 s | 1 s | 1.5 s |
| That is, a second | | | 0.53 | 0.53 | 0.55 | 0.67 |

(0.7 to 1 is another matter: the W16 hunts at 0.7, down to 193 rpm as it stands, and died from there at every length tried, in 1 to 3 instants of 4.)

**All 60 shipped builds on this control, 0 to 1, two instants:** one write kills 19 of them; over 2 s only `rotary-4` still dies (H2's, known).
Not counted: `v10.json`, which does not start at a cam of 0; it lives through 0.35 to 1.

**Downwards nothing dies:** 1 to 0, 0.9 to 0.1 and 0.9 to 0.35 in one write, on six engines at three instants, 54 of 54 live.

## 3. The Lab's cams

Seven builds, each field in one write to the end of its range, two instants:

| Kills | Never kills (from what the build has) |
|---|---|
| intake or exhaust duration to 360; intake or exhaust centre to 60 | lift to 2 mm and to 20 mm; port quality to 0.5 and to 2; the lobe's shape; durations to 150; exhaust centre to 160 |

(The intake centre to 160 stops one bike, which does not start on that cam either.) All that kill make the overlap larger. The control does the same: 0 to 1 is 88 degrees of it.

Then every Lab build: one field thrown to its end, and, on the archetypes, a wild cam typed whole (both durations 340, both centres 85):

| Dead of 190 | today's glide | 35 degrees/s | **25** | 18 |
|---|---:|---:|---:|---:|
| one field | 50 of 128 | 20 | 13 | 10 |
| the wild cam whole | 50 of 62 | 15 | 9 | 7 |
| **All** | **100** | 35 | **22** | 17 |

**Who is left, looked into at 35 degrees a second, 24 cases:**
- **The phasers.** The V12 dies of nearly all of these, even over 6 s. With its phasers' range at 0 it lives through all four single fields. As the revs dip its cam map adds 40 degrees of overlap on top: S1's finding, whose cure is S1's "cam at rest near idle" (`s1-cam-rest.md`). The same frees the wild cam on the hot vee, the twin-turbo six, both 3.5 V6s, the GDI four and the three-cylinder.
- **Cams the engine cannot idle on.** Eleven of the 24 do not run even when started on that cam. No ramp can help.
- **A few are saved by slower still:** the four-cam V8, the pushrod V6, the hot vee's intake duration.

## 4. The proposal

**The overlap may grow no faster than a rate; everything else is as today.**

- **The control:** its 80 ms filter stays, and its step upwards is held to **0.55 a second**. One line in `engine.fm`.
- **The Lab:** the durations, centres and free valves' angles move together from where they stand to what is asked, so that the overlap grows at most **25 degrees a second**. A change that does not grow it is taken at once. A person changing both durations at once is seen as one change.
- **A stopped engine takes everything at once,** and so does a load.

**Why a rate and not N1's `clamp(change / rate, least, cap)` on a cubic.** It is the same law: the length is the change over the rate. But a cubic is begun again at each write of a drag, and would lag behind a hand where today's filter does not (JUDGEMENT: I did not try the cubic). The rate only acts when the hand is faster than the engine. The least is today's 80 ms; the cap is the range over the rate, 1.8 s.

**How it reads to a hand** (the control, 0.35 to 0.9; computed from the filter):

| | Half-way behind the hand: today | proposed |
|---|---:|---:|
| a write of 0.05 | 55 ms | 56 ms |
| a drag over 3 s | 88 ms | 88 ms |
| a drag over 1 s | 88 ms | 92 ms |
| a drag over 0.5 s | 87 ms | **284 ms** |
| one write | 55 ms | **500 ms** |

A drag as fast as half a second **is** held back, and must be: it kills the engine as the write does. On the Lab a duration 10 % longer (23 degrees) takes about half a second, where today it takes a turn or two.

**Two choices for the lead:**
1. **25 or 35 on the Lab.** 25 saves 13 more of 190 and makes the largest throw 2.6 s for 1.8. I would take 25.
2. **The control at 0.55 or 0.5.** 0.5 has more in hand (the V16's least 482 rpm against 428, 0.35 to 0.75) but a one-second drag then lags 120 ms. I would take 0.55, for "a drag by hand reads as today".

## 5. The trial (scratch, not a patch)

`probes/v-cam-write-trial.diff.txt`: `engine.fm` and two files of `sim/valvetrain`, some 120 lines, with 0.55 and 25.

- **H2's row in one write:** 0 of 70 dead on today's idle, 0 of 70 on H2's law. The lowest any engine fell in any of the control's rows at 0.55 is 428 rpm.
- **An engine whose cam nobody touches is the same to the bit:** `[.simhash]`, all 167 whole builds the same. The keys move all the same, as the source text does.
- **The default tier without the bakes, at 35 degrees: 1041 passed, 3 failed, of 1044.** The three are the Lab's own cases which ask that an edited cam is taken within two turns: "a cam dragged while the engine floats", "a cam edited while the engine runs", "two stages: the second lobe dragged into float". Each must be told the new promise, by its owner's word: a grown overlap arrives at the rate, still with every valve shut.
- **Not run:** the nightlies; the 25 through the tier; anything with a load, a gear or a pedal; listening. In the trial an engine at 5000 rpm is held to the same rate, though it would not need it.

**What the patch would need:** those three cases restated; H2's row at 14 instants on its five engines; a Lab archetype's duration and centre; a downward write and a stopped engine taken at once; a one-second drag's lag. It goes over `h2-idle-law`, in a window with a bake.

Probe: `probes/v-cam-write.cpp.txt`. Some 4600 runs, one engine at a time from its own start, 8 s of idle before the write.
