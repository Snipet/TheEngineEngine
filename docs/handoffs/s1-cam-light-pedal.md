# S1: the cams' load at a light pedal (`s1-cam-light-pedal`)

Window (C), under the one values bake, beneath C's knock version 9. Ruled by the lead on 1 Jan: one line, 0.65 + pedal, in
this file now; the number a build gets is baked with the cam band later. How 0.65 was chosen, and why the knock at a light
pedal is the cams': `s1-knock-no-retard.md`. Filed for its readers; day tier 1170 passed, 1 failed of 1171 (host.sim.bakes, the keys: the bake's); no pin moves; the idle's night entries feet, held, restarts, jolts, moves, heldtwin 6 of 6 (H2 runs "aircon"); the night's engine cases (braked, late intakes), warm start, phaser and launch 6 of 6. VER-G: GO by sound and feel (`ver-g.md` 84). N1: no pin of theirs at a light pedal.

## The line, and two things the chosen one did not say

`camLoad = min(loadAvg, 0.65 + plate + 10 x max(plate - 0.35, 0))`, the plate asked for the pedal (the pedal itself on every
shipped build: see the last section).

- **It replaces the pedal-up term of `s1-cam-rest` (`shut`, `low`), which it makes idle:** with the pedal up the bound is
  0.65 at every speed, and every shipped map asks for the rest up to 0.75. One rule in place of two, and no edge between them.
- **It lets go above a pedal of 0.35.** 0.65 + pedal alone is 1.65 at a full pedal: a map that a person draws with rows at a
  boosted load (the axis runs to 3.0) would never be read there. No shipped map differs over 0.95, so no figure moves.

## Foreseen, before the runs (the window's `sim/` with and without the line; 14 builds)

1. Idle, 10 s: the same to the last digit on all 14.
2. Pedal up from 2000 and 4000 rpm in neutral: none stops; no least speed over 30 rpm lower than without.
3. Away in first gear: at a full pedal the same to the last digit. At 0.1 to 0.2 the V12, the mild six and the four are
   sooner at 10 and 20 km/h; the high-rev six, the three-cylinder and the economy four later, by 5 % at the most. None stalls.
4. Tip-in from 0.1 to 0.5 at 1000, 1250 and 1500 rpm, over 0.15 s and over 2 s: the most the torque moves from one working
   turn to the next is at most a fifth over what it is without the line.
5. 3000, 4000 and 5000 rpm, pedals 0.1 to 0.35: the same at 0.1; none loses over 3 % elsewhere.

## What came (`probes/s1-cam-light-pedal-runs.txt`; each point one run a side, no seeds)

| | Foreseen | Measured |
|---|---|---|
| Idle, 10 s | the same | the same to the last digit on 14 of 14 |
| Pedal up from 2000, 4000 rpm | none stops, none 30 rpm deeper | none stops; the deepest 10 rpm deeper (the four-cam V8, one of its four); the mild six 16 to 18 SHALLOWER from 2000 (its cam was still 60 degrees forward half a second on) |
| Away in first, full pedal | the same | the same on 14 of 14 |
| Away in first, 0.1 to 0.2 | the losers 5 % later at the most | the high-rev six 5.8 % later to 10 km/h at 0.1: OVER what I foresaw. The economy four at most 2.6 %. The three-cylinder is no later |
| Tip-in, 0.1 to 0.5 | the most in a turn a fifth over | 81 of 84 within; over it: the turbo four at 1000 (7 to 11 N m in a turn) and 1250 rpm (8 to 10), the V12 at 1000 (34 to 41), all over 2 s. No dip: at most 4 N m down in a turn |
| 3000 to 5000 rpm | the same at 0.1; none over 3 % down | 196 of 252 the same to the digit, 41 of 42 at 0.1; the worst -1.75 % (the high-rev six, 3000, 0.15); the mild six +11 to +14 % at 3000 |

**Held at 1000, 1400 and 1800 rpm, pedals 0.1 to 0.25 (168 points, the shipped tables, no answer worked out from a grid):**
knocks counted 1325 without, 36 with; points with more than 3 knocks in 3 s: 37 without, 3 with. 72 points gain over 2 %,
21 lose over 2 %.

**Away on a tenth of the pedal, the mild six:** 10 km/h after 6.3 s and 283 knocks; with the line 1.75 s and none. That is
the one a driver meets first.

## Whom it costs: known, and why

| Build | Worst | N m | Where |
|---|---|---|---|
| The three-cylinder turbo | -7.8 % | 79.6 to 73.4 | 1000 rpm, pedal 0.2 |
| The high-rev six | -7.1 % | 137.7 to 127.9 | 1000 rpm, pedal 0.1 |
| The economy four | -3.7 % | 95.6 to 92.0 | 1000 rpm, pedal 0.15 |
| The flat-plane V8 4.5 | -2.4 % | 248.4 to 242.4 | 1800 rpm, pedal 0.25 (it knocked there) |

The first and third are a little worse than the grid had told (-6.7, -3.5): these are the figures. The other ten lose under 2 %
anywhere. **The loss is the line's fault, not right for the engine:** these three draw little exhaust back, so there the
advance only traps more air. **Its cure is the baked number:** the load at a shut pedal from which a build's bound runs to 0.95
at a pedal of 0.30. To check that bake by: 0.50 V12, mild six, flat-plane turbo, four-cam V8; 0.60 turbo four, hot vee; 0.65
boxer, flat-plane V8, V10; 0.70 V6, turbo V6; 0.80 high-rev six; 0.85 economy four, three-cylinder (none then loses over 2 %,
none over 30 % of spent gas).

## Its cases, and what breaks them

- **The ECU's own** (`CamRestEcuTest.cpp`; it replaces my case of 24 Dec, whose band is gone): the map read at 9 pedals and 3
  speeds; falling to the idle moves the cam nowhere; a pedal put down over a second brings it with no step over 0.1 degrees;
  a map drawn on into boost is reached; V's late intakes as they were.
- **The V12 held at 1000 rpm and 0.15:** at most 3 knocks in 3 s (277 without), the cam under 15 degrees.
- **The mild six away on a tenth of its pedal:** 10 km/h in under 3 s (4.3 without, 1.7 with).

| Broken | Red |
|---|---|
| The line taken out (today's) | all three |
| The load alone, no rule at all | all three, and 2 of the late-intake cases (the V12 dragged to 360 degrees stops) |
| A switch at a pedal of 0.3 | the ECU's own |
| No letting go for boost | the ECU's own, in its 2 lines of a boosted map |
| 0.75 for 0.65 | the ECU's own, and the V12's |

**Said openly.** (1) I wrote an engine case of the tip-in too, with bounds of a fifth of the whole rise in a turn and 3 % of it back: seven engines broke them
WITHOUT the line (a pedal's first tenth brings more than that), and the switch above passed them, for the phaser's own 200
degrees a second hides it. It guarded nothing and is out; the 84 rows above are the evidence, the ECU's case the guard.
(2) The V12's braked cases of `s1-cam-rest` no longer go red with every rule taken out: the idle's loop has changed since.
They hold an engine that idles on; what holds the cam is the ECU's case.

## The late intake

The line below it, V's, still reads the manifold alone: such an engine needs its advance at a light pedal as at the idle.
Decided, not overlooked. At a pedal of 0.05 it now gets what it needs (15 degrees at 130) and not the whole map's 50.

## Also held here, for after C's tables (the lead, 09:38)

A knock is silent unless the charge lit before its spark (`cylinder.fm:655`, `combustion.fm:591`): VER-G's line, how loud a
hard knock is at a full pedal, N1 on a real one's ring, a case red today, the owner told first. With it N3's: `knock.fm` counts
the spent gas's heat and not that it slows the lighting.

## The patch

`patches/s1-cam-light-pedal.patch`: `ecu1.fm` (one line, 3 out), two cases in a new file, one anew, the fixture. By plain
`git am` on the window's tree with s1-one-player-v2 and also over s1-wall-carry-v4. `h2-cam-stage-v3` touches the same lines
and is laid again over it (H2). Every shipped table's key moves: the one bake.
Readers: VER-F (the physics), VER-G (feel and sound at a light pedal), N1 (pins at a light pedal).

## The lead's two conditions on what I added (10:23), and N1's question

**(1) The pedal-up rule's own cases under the new line.** Its engine cases (braked, late intakes) stand as written and are
green. Its ECU case, as it was on 24 Dec, run over the new line: 677 of 682 checks green; the 5 red are all the OLD RULE's
LIMITS, none a thing it guarded: three ask for the full advance above 1.6 times the idle with the pedal up, two for it at once
at a pedal of 0.05. Green: at rest near the idle, no step there or back, every late closing, the exhaust's cam.
**A map no build ships, where the two differ:** the old rule read such a map at 0.6 near the idle and at the true load above
it; the new one at 0.65 everywhere with the pedal up. So a map that rises between 0.6 and 0.75 is asked for a little more near the
idle, and less above it. On the V12 with its advance drawn in from a load of 0.55 (the whole 50 degrees by 0.75), and with
30 degrees drawn from 0.3 up, each fallen from 3000 rpm and braked from 50 km/h:

| Drawn | Fall, least rpm: old, new | Braked, least: old, new |
|---|---|---|
| From 0.55 | 801, 790 | 557, 601 |
| 30 degrees from 0.3 | 741, 725 | 537, 541 |

It idles on in all eight. Such a map dips deeper than a shipped one (854) under either rule. One run each.

**(2) No step where it lets go.** The bound is 1.0 on both sides of 0.35; only its slope changes. The turbo four at 2500 rpm,
its map's row at a load of 3 drawn back to 20 degrees (manifold 2.1), half a second a hundredth of the pedal:

| Pedal | 0.30 | 0.32 | 0.34 | 0.35 | 0.36 | 0.37 | 0.38 | 0.39 | 0.40 | 0.45 | 0.46 | 0.60 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Cam, degrees | 55.4 | 55.1 | 54.8 | 54.6 | 52.7 | 50.8 | 48.9 | 47.0 | 45.1 | 35.6 | 34.9 | 34.4 |

At most 1.9 degrees a hundredth of the pedal there, for 2.8 below 0.30; the torque goes on smoothly. The patch's ECU case now
puts the pedal down over this map too (no step over 0.1); a switch at 0.35 turns it red (`patches/` renewed).

**N1's question:** `pedal` is the driver's (or the bench's for a held speed), not the throttle the ECU asks for. Under a limiter,
traction or launch control at a full pedal the bound stays open, as before: meant.

## Known: TUNE's live point on the cams' maps (VER-F's finding, 10:40)

`TuneWorkspace.cpp:59`, `:60`: the live cell of the intake's and the exhaust's cam map is drawn at `ecu.load`, the manifold's. The
V12 at a pedal of 0.15 shows it at 0.94, in the 50 degree column, while the ECU reads the map at 0.80: a person who edits the
cell under the dot hears nothing change. `s1-cam-rest` had it near the idle only; with this line it is every light pedal. No
number in the telemetry says what the ECU reads. The cure: `ecu.camLoad` in the telemetry, filled where `ecu.load` is, and the
two maps' live point drawn by it. It touches `sim/spec/telemetry.fm`, so it lies in a sim window. The lead's yes, 10:41:
`s1-tune-loads`, right behind this one.

## By the plate asked for, not the foot (VER-F's finding, 11:18; refiled as 7a7b59e4 for e59c91df)

VER-F drew a steep pedal map (0.1 opens the plate to 0.35, 0.2 to 0.7, 0.35 to 1): the plate open, the manifold full, and my
bound held the cam back for a foot that only looked light. The bound goes by the plate now, as the pedal's map asks it, read
before the limiter's, traction's and a blip's hands on it: so the answer to N1 stands. Held 3 s, N m (no line; by the pedal;
by the plate), a pedal of 0.1:

| | 1000 rpm | 2500 rpm |
|---|---|---|
| The high-rev six | 274.8; 198.1; 274.8 | 263.1; 232.9; 263.1 |
| The three-cylinder turbo | 83.1; 60.2; 83.1 | 116.0; 84.2; 116.0 |
| The V12 | 454.4; 347.4; 454.4 | 452.8; 414.7; 452.8 |
| The turbo four | 159.6; 125.0; 159.6 | 301.9; 187.6; 301.3 |

At 0.15 and 0.2 too the plate gives back what no line makes, to 0.1 N m (16 of 16 points). **No shipped figure moves:** 252 rows
(held, idle, away in first, 14 builds) are the same to the last digit by the pedal and by the plate, so the night entries and
the readers' figures stand. The ECU's case has the steep map; the pedal put back for the plate turns it red.

## Where it stands at the pause (1 Jan, 12:02)

`s1-cam-light-pedal` 7a7b59e4: filed. Its full day tier ran as 68009054 (1170 of 1171); since then one check, then the bound by the
plate (252 rows the same to the last digit on shipped builds; the ECU's cases green). THE TIER ON 7a7b59e4 ITSELF IS OWED, with
`s1-tune-loads` over it (that page's last section). H2: "aircon" green, every row the same to the digit (on 68009054). VER-G: GO
(on e59c91df). N1: no pin. VER-F: reading. It lands with C's version 10 or not at all (the lead, 11:32); C has my three asks.

**For the later card, a knock's ring:** N3's `n3-knock-sound.md` (44506538): keep the pitch and the length, let the ring out; to be
checked at a full pedal: the bay's knocking cycle 10 to 17 dB over a clean one in the combustion's own sound, the seat hardly moved.
Not begun.
