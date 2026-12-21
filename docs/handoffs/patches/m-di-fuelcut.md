# m-di-fuelcut.patch: a direct injector does not tick when it does not open (M, 10 Dec)

One commit, `git format-patch` (21 Dec, for D's stack: `git am docs/handoffs/patches/m-di-fuelcut.patch`), made on c6fe4e15 and applying with `git am` on 694da7ce; it replaces the plain diff of 10 Dec (base 6a91e544). Re-run on c6fe4e15 with it applied, 21 Dec 17:00 UTC: ref.null and the fast sound tier 42 of 42, its own case 6 of 6. Not applied: sim/ is closed.

**What an enthusiast hears.** Beside a gasoline direct-injection engine the injectors' tick is the sound of its idle,
and on a lift it stops: the ECU cuts the fuel and the injectors stay shut. Here it went on ticking through the overrun's
fuel cut (first.json, p-free-rev's overrun: ecu.flags' fuel cut held, the tick at the same strength as at idle).

**The change.**
- `sim/sound/extras.fm` (M's): `Extras::injectorClick(amp, fuelled)`. Package M's direct-injection tick
  (voices.model 1, a gasoline engine with injection Direct) fires only when `fuelled`; the reference's port and diesel
  clicks are as they were, fuelled or not (voices.model 0 bit for bit).
- `sim/engine.fm` (D's file, the arguments of M's two calls only): at each exhaust closing,
  `ex.injectorClick(0.3f, ecu.fuelCut || !vt.active(c) ? 0 : 1)`; the diesel's at the burn's start, `(1.0f, 1)`.
- `tests/sim/sound/EngineTest.cpp`: the case "engine: a direct-injection engine's injectors tick while it is fuelled
  and stop on the overrun's fuel cut" (nightly).
- The cam's high-pressure pump (the same slider, at half) keeps turning with the cam on the overrun, as a real one
  does; it is heard below 3 kHz and is unchanged.

**The case that fails without it.** first.json cold, p-free-rev's timeline (lift at 9 s), the tick alone (injectors
0 dB less -60 dB). The tick's rings' bands on the overrun (10 to 11.5 s, fuel cut held) against the same at idle:

| Band | Before | After | Bound |
|---|---|---|---|
| 4.4 to 4.6 kHz | +1.3 dB | -24.3 dB | under -20 |
| 8.0 to 8.4 kHz | +1.4 dB | -31.8 dB | under -20 |

Without the patch the case fails on both bands (2 checks); with it, 6 of 6 pass.

**Every build that moves (D's [.simhash] over all 306 builds, 21 Dec: 11 move, and they are exactly the 11 with
voices.model Voices and injection Direct, none a diesel):** first.json and ten archetypes (flat-plane-v8-39-twin-turbo,
flat-plane-v8-45, four-cam-v8-50, straight-six-twin-turbo-30, three-cylinder-10-turbo, turbo-four-20-gdi,
twin-turbo-hot-vee-v8-40, v10-52, v12-65, v6-35-twin-turbo-pickup). The null below covered the 17 top-level shipped
builds only. Audio only: the DI tick's state reaches nothing but the listener's mix (fuel.inject, vo.head).

**The null over the shipped builds.** Every build in content/builds (17), p-free-rev and p-idle-warm, rendered before
and after: 33 of 34 renders identical to the bit. The one that moves is first.json on p-free-rev (the only shipped
gasoline direct-injection build), from 6.253 s (its first limiter cut: the limiter cuts the fuel too, and the tick
drops out on those cycles as it should) to the end. first.json's warm idle is identical. ref.null and the fast sound
tier: 42 of 42; every engine sound case (10, nightly included): 57 of 57 assertions.

**The clip (first.json, p-free-rev warm; renders in out/, not committed).** The whole mix's bands on the overrun
(10 to 11.5 s), before and after:

| Camera | 4.4 to 4.6 kHz | 8.0 to 8.4 kHz | The tick removed, rms |
|---|---|---|---|
| Tailpipe (the app's opening camera) | 13.2 -> 13.2 dB | 7.2 -> 7.2 dB | -106.6 dBFS (mix -28.8) |
| Side | 14.5 -> 10.2 dB | 9.9 -> 6.7 dB | -73.7 dBFS (mix -27.8) |

At idle both cameras are identical before and after. So at Side, where a person stands beside the car, the overrun's
4.5 kHz band loses 4.3 dB: the tick was a part of the overrun's highs there, where none should be.
