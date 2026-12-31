# d-truck-sounds: the grind, the brakes' valves and the purge heard by the older listener; the brakes taken as they stand (card D, 31 Dec)

**THE READING (one protocol, D's, L's and VER-E's; the lead's ruling of 16:51).** Every figure below is by it.
1. The engine warm, as the application starts one (`tee::warmEngine()` written once after the load), then idled 10 s.
2. 48 kHz; drive mode, out of gear, the parking brake on; the build's default engine (kind 1).
3. `spec.sound.level` -50 written INTO THE INSTANCE (the parameter itself is clamped at -24, where a purge is still squeezed).
4. First its own straightness: the purge's envelope at half and at the whole, the same hiss: +6.0 dB within 0.3, at every view, truck and listener.
5. Both channels' energy. The sound: the run with it less the run without it, sample by sample; its loudest tenth of a second within the 0.64 s from the act.
6. Over the idle: less the idle's own loudest tenth in the same 0.64 s.

**FOR THE NEXT `sim` WINDOW**, the third of its files (after `d-starter-own-clutch`), and not without `d-window-cases`. Readers: VER-E; L; VER-G by ear.

**The patch (THIRD FORM, filed with its tier):** `patches/d-truck-sounds-v3.patch`, sha256
60529e3ef7e7b012bcc33aa565df918f3bb045bb4660c34918bb84e70fedf73b, commit 68612667. Over the round's tree with `d-clutch-case-day-v2`,
`d-clutch-state-tel-v4` and `d-starter-own-clutch` (sim 3acc1067, tests d6e02db8) it gives sim 4cf4e918, tests c8baf327.
`d-reverse-stays` (cb741302) goes over it unchanged.

The first (cd7b6285) was withdrawn: read before its tier had run. The second (6b8419b6): one gain set at one view; over the bay and at the wheel it was wrong
by up to 23 dB (L, VER-E). Its rows were then set three times more, each time read where something moved them: the squeeze, one channel for two, a cold
engine still coming down from its start. Hence the protocol.

## What was wrong, and the mends

- **Three sounds dropped.** `Listen::extra`'s sources were not heard at `sound.model` 0, the default: on four of the five eighteen-speeds a refused
  gear made no sound (M3), nor did the brakes' valves or the dryer's purge.
- **A release nobody made** (HEAT). The air system remembered the parking brake as set, so with it off it sounded the spring brakes' release the FIRST
  TIME START is pressed after a load (the load itself is silent). Today that is the tractor alone, the one truck on `sound.model` 1. And when
  `car.truckAir` is switched on in a running engine. It takes the brakes as it finds them (`truckair.fm`, one line in `engine.fm`).

## The gains (`listen.fm`, `LS_EXTRA0`), by view and place

| | Exhaust | Rear | Side | Engine | Cabin |
|---|---|---|---|---|---|
| the grind | 0.80 | 0.65 | 0.91 | 1.05 | **1.00** |
| the valves and the purge | 1.61 | 0.80 | 0.99 | 0.79 | 0.145 |

Set so that the three trucks' mean stands where the newer listener has it at the camera that answers the view. VER-E's own reading by the protocol asks
the same within 1 dB at every view (0.80 / 0.66 / 0.92 / 1.07; valves 1.54 / 0.78 / 0.94 / 0.79 / 0.14; purge 1.68 / 0.80 / 1.01 / 0.77 / 0.14).
**The cabin's grind is a ruling, not a mean** (0.77 by mine, 0.74 by VER-E's): no truck more than some 2 dB quieter at the wheel. VER-G's ear settles
it between 0.87 and 1.24.

## MEASURED: the older listener less the newer, each over its own idle, dB (diesel-v8-truck / the mechanical / truck-15l-six)

| | Exhaust | Rear | Side | Engine | Cabin |
|---|---|---|---|---|---|
| grind | +2.9 / -1.0 / -1.2 | +4.1 / -2.0 / -2.1 | +3.7 / -1.6 / -1.9 | -0.2 / +0.6 / -0.6 | +7.3 / -1.5 / +1.2 |
| valves | +3.3 / -1.4 / -1.0 | +4.4 / -2.6 / -1.6 | +4.3 / -1.6 / -1.4 | +0.1 / 0.0 / -0.5 | +5.0 / -3.8 / -0.7 |
| purge | +2.5 / -1.8 / -1.6 | +4.4 / -2.8 / -1.6 | +3.7 / -2.6 / -2.1 | +0.3 / 0.0 / -0.3 | +4.7 / -4.4 / -1.0 |

- The trucks part by their idles, not by the view: one gain cannot serve all three closer. **LOW: the V8 truck's refused gear at the wheel, 7.3 over.**
- **On a cold engine** the figures are some dB off for its first minutes: truck-15l-six at the wheel asks 1.27 for the grind, cold, for 0.87 warm.
- **The check on a truck the gains were not set on:** the tractor by the older listener (it ships on the newer): its three sounds as levels are
  truck-15l-six's within 0.7 dB at Exhaust and at Cabin. (Not over its idle: at the wheel that is some 20 dB under, L's card.)
- **NOBODY HAS HEARD ANY OF THIS YET.**

## What held the old law

`ListenerTest.cpp`'s "another package's source heard from its place" had `CHECK(off < -250.0)`, "dropped in model 0": RED by this patch, as meant. Its half for model
1 stays; model 0's is restated: the order of the views by place (louder behind than over the bay, least in the cabin), L's to own. The `truckAir` field's help and its two generated
tables, `sim/README.md`, `docs/models/diesel.md` and a comment said "sound.model 1" and no longer do. No other test holds it (`git grep`).

## The cases, each red on its break

| the case | the break | red |
|---|---|---|
| by night: three trucks, five views, three sounds: the older's reading pinned within 2.5 dB; near the newer within a bound a view; at the wheel no more than 2 dB quieter | twice the gain | 15 pins, 6 bounds |
| | half | 15 pins, 12 bounds, the wheel's |
| | the right channel out | 15 of the channels' check, 15 pins |
| | the purge and the valves at half their source | 10 pins |
| by night: the tractor's levels | not run on a break | |
| by day: the gains pinned on the listener's path, within 1 dB; the views' order | the second form's one gain; the cabin's doubled (both on an earlier set of rows) | the pins; the order |
| by day: the parking brake off from the first adds nothing to a start; the air system fitted late | d872f13f (the newer listener); the first form (both) | a release at -21 dB, over the tractor's starter at -31 |

## The tier

`ctest -LE nightly -j4`, 17:18:11 to 17:36:58 UTC: **1127 passed, 1 failed, 0 skipped of 1128.** The one is `host.sim.bakes`, the tables stale to a changed
`sim`. Lint exit 0. The night's cases by themselves: green. The undriven census and the driven hashes were made on the first and second forms (the builds
without these sounds the same to the bit); on this form they are not made again.
