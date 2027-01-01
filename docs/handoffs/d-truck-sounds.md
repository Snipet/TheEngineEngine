# d-truck-sounds: the grind, the brakes' valves and the purge heard by the older listener; the brakes taken as they stand (card D, 31 Dec)

**THE READING (one protocol, D's, L's, VER-E's and VER-G's; the lead's rulings of 16:51 and 17:49).** Every figure below is by it.
1. The engine warm, as the application starts one (`tee::warmEngine()` written once after the load), then idled 10 s.
2. 48 kHz; drive mode, out of gear, the parking brake on; the build's default engine (kind 1).
3. `spec.sound.level` -50 written INTO THE INSTANCE (the parameter itself is clamped at -24, where a purge is still squeezed).
4. First its own straightness: the purge's envelope at half and at the whole, the same hiss: +6.0 dB within 0.3, at every view, truck and listener. A
   reading without this line is void (one was: a level that never took).
5. Both channels' energy. The sound: the run with it less the run without it, sample by sample; its loudest tenth of a second within the 0.64 s from the act.
6. Over the idle: less the idle's own loudest tenth in the same 0.64 s.
7. **In dB(A)** (IEC 61672), at every view; plain energy printed beside, holding nothing. A truck's idle is mostly under 100 Hz, which an ear hardly
   hears, and these sounds are hiss: by plain energy a grind 18 dB(A) over the idle at the wheel passed.

**FOR THE NEXT `sim` WINDOW**, the third of its files (after `d-starter-own-clutch`). Readers: VER-E; L; VER-G by the sound's levels.

**The patch (FOURTH FORM, filed with its tier):** `patches/d-truck-sounds-v4.patch`, sha256
2ddec8667edcecef81c39c60501f186d1320f32c5195ded585fd5e513d6f1d32, commit da4eb73a. Over the round's tree with `d-clutch-case-day-v2`,
`d-clutch-state-tel-v4` and `d-starter-own-clutch` (sim 3acc1067, tests d6e02db8) it gives sim c32df4bc, tests d4f8f980.
`d-reverse-stays` (cb741302) goes over it unchanged. The scratch form that was read (745a3598, sim 7a10c594) had the same rows; since then a value that is
not a number is dropped before the floor, and words.

The first form (cd7b6285) was withdrawn: read before its tier had run. The second (6b8419b6): one gain set at one view; wrong by up to 23 dB over the bay and
at the wheel (L, VER-E). The third (60529e3e): right in plain energy; at the wheel 8 to 17 dB(A) too loud and far too bright (VER-G).

**NEVER LAID WITHOUT `d-window-cases`:** its night case still checks, at one instant, "no truck more than 2 dB quieter at the wheel", a law the lead has since
put on the median of five moments; `d-window-cases` takes that check out and holds the three trucks' mean.

## What was wrong, and the mends

- **Three sounds dropped.** `Listen::extra`'s sources were not heard at `sound.model` 0, the default: on four of the five eighteen-speeds a refused
  gear made no sound (M3), nor did the brakes' valves or the dryer's purge.
- **A release nobody made** (HEAT). The air system remembered the parking brake as set, so with it off it sounded the spring brakes' release the FIRST
  TIME START is pressed after a load (the load itself is silent). Today that is the tractor alone, the one truck on `sound.model` 1. And when
  `car.truckAir` is switched on in a running engine. It takes the brakes as it finds them (`truckair.fm`, one line in `engine.fm`).
- **At the wheel, the floor.** Flat, a refused gear sounded as if the box lay open beside the seat. The newer listener brings what lies under the car to the
  driver through a filter (`scene.fm`, `floorF`: 260 Hz, Q 0.8); the older has the same one on its exhaust (`cabEx`). The three sounds now pass a copy
  of it, with its own state, on their own road, before they join the engine's (L's finding, the lead's ruling). It rings out and is then empty.

## The gains (`listen.fm`, `LS_EXTRA0`), by view and place

| | Exhaust | Rear | Side | Engine | Cabin (through the floor) |
|---|---|---|---|---|---|
| the grind (the gearbox) | 0.80 | 0.84 | 1.06 | 0.70 | **2.00** |
| the purge (the right side) | 1.61 | 1.10 | 1.23 | 0.50 | 1.90 |
| the valves (the driven axle) | 1.61 | 1.08 | 1.15 | 0.54 | 1.90 |

Set so that the three trucks' mean stands where the newer listener has it at the camera that answers the view. **The cabin's grind is a ruling, not a
mean:** no truck more than some 2 dB quieter at the wheel (at VER-G's 1.80 the mechanical's was 2.4 under).

## MEASURED: the older listener less the newer, each over its own idle, dB(A) (diesel-v8-truck / the mechanical / truck-15l-six)

| | Exhaust | Rear | Side | Engine | Cabin |
|---|---|---|---|---|---|
| grind | +3.8 / -0.7 / -0.8 | +4.1 / -1.4 / -2.0 | +3.5 / -1.6 / -1.5 | +2.1 / -2.7 / +1.2 | +5.2 / -1.5 / -0.1 |
| valves | +3.6 / -0.7 / -0.7 | +4.5 / -1.8 / -1.7 | +3.8 / -2.0 / -1.3 | +2.4 / -2.0 / +1.7 | +4.6 / -2.0 / -0.4 |
| purge | +3.3 / -1.3 / -1.3 | +4.8 / -2.0 / -1.4 | +3.7 / -1.9 / -1.2 | +1.9 / -2.0 / +1.2 | +4.4 / -3.0 / -0.6 |

- **The table is one moment, after 10 s of idle: no law for one truck,** for a truck's idle moves. (VER-E's first figure, 2 to 5 dB(A) within 2 s, is withdrawn: some 0.5, as the lead
  passed it on at 23:06. Over the bay the mechanical's moves by up to 2.5 over my five moments: its governor.) **At the
  wheel, the median over five moments** (10, 12, 14, 16, 18 s of idle), and from the least to the most, dB(A):

| | diesel-v8-truck | the mechanical | truck-15l-six |
|---|---|---|---|
| grind | +5.5 (+5.2 to +5.8) | **-1.7 (-2.4 to -1.5)** | -0.1 (-0.1 to +0.1) |
| valves | +4.7 (+4.6 to +4.7) | -2.2 (-2.6 to -1.9) | -0.4 (-0.6 to -0.4) |
| purge | +4.3 (+4.3 to +4.4) | -2.4 (-3.0 to -2.0) | -0.7 (-0.9 to -0.6) |

  The lead's condition (18:28) is on the grind's median: no truck more than some 2 under. It holds. My moments spread by 1 at most.
- The three trucks' mean: within 0.8 at every view but the cabin's grind, +1.2.
- The trucks part by their idles, not by the view: one gain cannot serve all three closer. The V8 truck's refused gear at the wheel, 5.2 over, stays: by the
  newer listener it is only just heard, and a refused gear should be (VER-G's word and the lead's).
- **At the wheel the grind's octaves** at 1, 2 and 4 kHz against its own 200 to 630 Hz: -15 to -17, -26 to -29, -40 to -42 dB; the newer listener's
  -14 to -16, -23 to -26, -34 to -36.
- **VER-G, by levels: yes at all five views** (`ver-g.md`, section 60). VER-E's own two readings (after 10 and 12 s of idle) move no
  row: each within 1 dB(A) in their mean, as the lead passed it to me at 18:28.
- **Where two honest readings part: the mechanical, over the bay**, by up to 4 dB. Its governor hunts (650 to 775 rpm every 0.6 s; D2's page has it), and
  each rise is some 10 dB(A) over the quiet between by the older listener, some 14 by the newer. I read over the idle's loudest tenth (the surge), VER-G over
  its middle. The window holds one surge whole, so the case is no coin. On the other two trucks we agree there within 0.8 dB.
- **The check on a truck the gains were not set on:** the tractor by the older listener (it ships on the newer): its three sounds as levels, dB(A), are
  truck-15l-six's within 1.5 dB at Exhaust and at Cabin.
- **The engine's own road at the wheel:** the engine with a sound under it, less that sound alone, less the engine alone: 5.5e-10 left on a peak of
  3.7e-4 (rounding), and the same to the bit 50 ms after it stops. **No ear has heard any of this.**

## What held the old law

`ListenerTest.cpp`'s "another package's source heard from its place" had `CHECK(off < -250.0)`, "dropped in model 0": RED by this patch, as meant. Its half for model
1 stays; model 0's is restated: the order of the views by place (louder behind than over the bay and than in the cabin), L's to own. The `truckAir` field's help and its two generated
tables, `sim/README.md`, `docs/models/diesel.md` and a comment said "sound.model 1" and no longer do. No other test holds it (`git grep`).

## The cases, each red on its break

| the break | by night, truck-15l-six (of 240 checks) | by day, the listener alone |
|---|---|---|
| no floor | 9 (octaves up to 34 dB off) | 6 |
| the floor at 4 kHz | 9 | 6 |
| one pole for two | 8 | none |
| the cabin's row at 1.0 | 7 | 3 |
| cut at a sound's end, not rung out | 3 | 3 |
| the sounds through `cabEx` itself | 1 (not straight) | 6 |
| the filter over the whole cabin while one sounds | 1 (not straight) | 3 |
| the right channel out | 32 | 15 |
| a value that is not a number let into the floor | - | 3 |

Earlier, on the third form's: twice the gain, half, the purge and the valves at half their source: pins and bounds red. The brakes' phantom release: red on
d872f13f and on the first form.

## The tier

`ctest -LE nightly -j4`, 18:25:44 to 18:46:02 UTC: **1128 passed, 1 failed, 0 skipped of 1129.** The one is `host.sim.bakes`, the tables stale to a changed
`sim`. Lint exit 0. The four cases by name, the night's too: all passed (818 assertions). The undriven census and the driven hashes were made on the first
and second forms (the builds without these sounds the same to the bit); on this form VER-G finds the engine without the sounds v3's to the bit, 20 of 20.
