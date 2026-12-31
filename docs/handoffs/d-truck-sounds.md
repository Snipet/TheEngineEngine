# d-truck-sounds: the grind, the brakes' valves and the purge heard by the older listener; the brakes taken as they stand (card D, 31 Dec)

**FOR THE NEXT `sim` WINDOW**, the third of four (after `d-starter-own-clutch`). Readers: VER-E; L for the listener's case; VER-G by ear.

**The patch (SECOND FORM, filed with its tier):** `patches/d-truck-sounds-v2.patch`, sha256
6b8419b65d0aa26f68931558399bcba66bc6c1d690c096388b7a5a641f91d6be, commit 1527d7da. Over the round's tree with `d-clutch-case-day-v2`,
`d-clutch-state-tel-v4` and `d-starter-own-clutch` (sim 3acc1067, tests d6e02db8) it gives sim e753694c, tests 5be40c27.
`d-reverse-stays` (cb741302) goes over it unchanged.

**The first form (cd7b6285, f764d98c) is WITHDRAWN.** It was put up to be read before its own tier had run, and VER-E's tier was red by it.

## What was wrong, and the mends

- **Three sounds dropped.** `Listen::extra`'s sources were not heard at `sound.model` 0, the default: on four of the five eighteen-speeds a refused
  gear made no sound (M3), nor did the brakes' valves or the dryer's purge. `listen.fm` adds them, by the view's gain for what is under the
  car, times one gain, 5.6; only on a sample where one sounds.
- **A release nobody made** (HEAT). The air system remembered the parking brake as set, so with it off it sounded the spring brakes' release:
  - the FIRST TIME START is pressed after a truck is loaded, not at the load, which is silent. Today that is the tractor alone, the one truck on
    `sound.model` 1; the first form of this patch would have given it to the other four;
  - and when `car.truckAir` is switched on in a running engine.
  It takes the brake and the pedal as it finds them, on its first tick and whenever it is fitted (`truckair.fm`, one line in `engine.fm`).

## What held the old law

| holder | what it said | now |
|---|---|---|
| `tests/sim/listen/ListenerTest.cpp`, "another package's source heard from its place" | `CHECK(off < -250.0)`: "dropped in model 0". RED by this patch, as meant | model 0 -71.9 dB, where the newer has -59.7 behind the car and -72.1 over the bay; the same from the gearbox's line (-71.8): it has no places |
| `sim/spec/car.fm`, `truckAir`'s help, and `docs/parameters.md` and the manual's copy, made from it | "(with the listener, sound.model 1)" | taken out |
| `sim/README.md`, `docs/models/diesel.md`, a comment in `listen.fm` | heard only with sound.model 1 | both listeners |

Searched by `git grep` for `Listen::extra`, `listen.extra`, "dropped in model 0" and "sound.model 1": no other test holds it.

## MEASURED: each sound's loudest tenth of a second over the idle's, left / right, dB (kind 1, the default engine of each)

| | the older listener | the newer | the older less the newer, as judged |
|---|---|---|---|
| truck-15l-six and its bobtail: grind | -11.0 / -10.4 | -9.6 / -8.9 | -1.4 |
| valves | -3.6 / -2.4 | +5.2 / +4.4 | -7.7 |
| purge | -0.5 / +0.6 | +5.5 / +6.6 | -6.0 |
| diesel-v8-truck: grind | -10.3 / -9.6 | -17.7 / -13.9 | +5.8 |
| valves | -6.4 / -3.7 | -0.7 / +0.8 | -5.1 |
| purge | -2.7 / -0.3 | +1.3 / +4.1 | -4.2 |
| diesel-mechanical-classic: grind | -18.8 / -19.5 | -21.6 / -23.9 | +3.6 |
| valves | -10.5 / -11.3 | -3.7 / -7.4 | -5.3 |
| purge | -6.1 / -6.9 | -1.7 / -3.4 | -3.9 |

**"As judged" is one gain set by figures, and NOBODY's EAR yet.** The valves and the purge stand 4 to 8 dB under the newer listener's; the grind 4 to 6
over it on two trucks. If VER-G's ear asks another gain, or one for each, it is a third form and these figures move with it.

## The cases, each red on its break

| the case | on the patch | the break | red |
|---|---|---|---|
| each sound, each channel, within 2.5 dB of the judged (one truck by day, three by night in `vehicle.clutch.nightly`) | all 24 readings within 1.6 | twice the gain; three times; the right channel out | three checks each, by day |
| the parking brake off from the first adds nothing to a start (a truck and the tractor, both listeners) | -200 dB | d872f13f | the newer listener on both: a release at -21 and -22 dB, the tractor's starter at -31 |
| | | the first form | all four |
| the air system fitted, taken out and fitted again to an idling engine | -200 dB | d872f13f, the first form | -22 dB, 13 over the idle |

By day the two take 13.5 and 8.0 s, each an entry of its own by discovery; none is added by hand.

## What else moves

- **Driven:** the combination's six archetypes, 36 runs: the same to the bit (`d-clutch-state-tel.md`, its end).
- The undriven census of the 305 builds was made on the FIRST form: 300 the same, the five trucks not. On this form it is not made yet.

## The tier

`ctest -LE nightly -j4`, 15:18:46 to 15:38:20 UTC: **1126 passed, 1 failed, 0 skipped of 1127.** The one is `host.sim.bakes`, the tables stale to a
changed `sim`. Lint exit 0. **`vehicle.clutch` 144.9 s in it (130 alone), over the 90 s of 01-rules section 3:** by the light's and the starter's cases;
`d-window-cases` brings it back, and the window should not land without it.
