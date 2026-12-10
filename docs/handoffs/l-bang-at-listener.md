# A burned bang at the listener (L, 10 Dec)

The lead's two questions of 10 Dec 22:30 UTC. The trees and tools:
- **Sim:** main's sim c9681433, so choice B and the look-ahead limiter are in.
- **Tools:** build-dev, preset dev, RelWithDebInfo, TEE_BUILD_APP OFF.
- **Renders and probe trees:** renders under out/xbang/, never committed. The probe trees are scratch copies of sim/
  under /tmp, not pushed.
- **Predictions:** written before the renders, at 22:30:19Z and 22:32Z, in out/xbang/predictions.txt.

## 1. Does the listener hold a burned bang down?

**The measure** is P's (docs/handoffs/p-pops-overrun.md):
- A bang is each new `exhaust.bangTime` with `exhaust.bangEnergy` over 0, inside a lift for the overrun clips, or
  anywhere for the spark cut.
- Its level is the rms over the 30 ms after its telemetry row, against the 0.25 s before. I also give the peak over
  the same 30 ms, against the peak of the 0.25 s before.

**Three points of the chain** are measured, each a scratch copy of today's listen.fm:
- **Mouth:** the two tailpipe signals as `mix()` is handed them, before the listener.
- **After the camera:** the listener's paths and its fixed gain, with the Tailpipe camera's staging (choice B), but no
  limiter and no ceiling.
- **Final:** the shipped output, through the 2 ms look-ahead limiter and the ceiling.

The 10 ms fade acts only at a switch of listener. None of these clips switches, so it plays no part here.

**The clips** play at each build's default camera, the Tailpipe:
- hot-hatch-16-16v on pops-overrun-fuelled-burned at Maps 0.2 / 30 deg and 0.5 / 35 deg (P's two cases);
- flat-plane-v8-45 on pops-spark-cut-burned (199 bangs).

| clip | bangs | rms excess: mouth / after the camera / final | peak excess: mouth / final | limiter at the bangs |
|---|---|---|---|---|
| hot hatch 0.2 / 30 | 9, 40.5 J | +0.7 / +0.5 / +0.5 dB | -0.6 / -0.9 dB | 0 dB |
| hot hatch 0.5 / 35 | 9, 212.8 J | -1.0 / -0.3 / -0.3 dB | -6.8 / -6.3 dB | 0 dB |
| flat-plane V8, spark cut | 199 | +1.1 / +1.0 / +0.9 dB | -3.7 (up to +13.9) / 0.0 (all) dB | -27.8 dB (median) |

**Read:**
- **The hot hatch's bangs are quiet because they are small at the mouth.** The chain does not hold them:
  - The listener passes them as they come, within 0.8 dB, and the limiter never acts on them.
  - Within one clip, a bigger bang is no louder at the mouth. The correlation of a bang's level with its log energy is
    -0.5 to -0.7: the 49 J bang stands at -2.2 dB, the 0.1 J one at +0.7.
  - So 213 J of heat in the pipe barely reaches the pressure at the tail. That half is the exhaust's, from
    exhaust.bangEnergy to the tailpipe's signal: N1's reading of the chain, with G.
- **The flat-plane V8's bangs stand out at the mouth, and the limiter holds them.** Their peaks reach up to +13.9 dB
  over the 0.25 s before. The limiter sits 28 dB deep there, even under choice B, and holds every peak to the same 0.7
  as the engine's own peaks, so no bang's peak stands over its surroundings at the output. The rms excess survives
  (+0.9 dB): the look-ahead's gain is nearly constant over a bang, so the shape is kept but not the crack's height.
- **Predictions:**
  - Hot hatch, small at the mouth and the limiter idle: RIGHT.
  - Flat-plane V8, the final rms 3 to 10 dB under the mouth's: WRONG. The rms is kept, and it is the peaks the limiter
    holds.

**What would let "a little" burble read 3 to 6 dB over the engine on a lift, without the rotary's limiter finding
coming back:**
- **On builds off the limiter** (the hot hatch, and most of the "a little" class under B): it has to come from the
  mouth. A bang 3 to 6 dB louder there passes the listener unchanged.
  - Its peaks stay far under the limiter: the hot hatch's lift peaks at 0.05 of full scale, so +6 dB is 0.1 against
    the limiter's 0.7.
  - The rotary's finding was the limiter's instant attack cutting fronts. The look-ahead has replaced that, so a
    louder front no longer meets a knee.
  - Nothing in the listener needs to change for this. No listener-side "emphasis" is proposed: it would make the bang
    louder than the pipe made it.
- **On builds that live on the limiter** (the flat-plane V8 4.5, the V12, the big-bore V8, the rally five, the
  high-revving six: still 10 to 16 dB deep on a free rev under B, docs/measurements/sound/x065-archetype-levels.md):
  - Any bang is held to the engine's own peak level, so no bang can stand over the engine there.
  - What would change that is headroom: the staging, which is the owner's choice B, or a per-build ceiling (C,
    levelling), which the owner did not choose.
  - That is the owner's question, not a cure.

## 2. The exposure rule for dense bangs, and G's bang hot gas

**G's patch is already in main.** docs/handoffs/patches/g-bang-hot-gas.patch is the same change as commit
5941904e, "exhaust: a housing books the burns' gas at its hot temperature, not the collector's". It landed on 26 Nov,
in the same window as L's dense-burn rule (5dc80fc4, the burst key while a burn is alight). `git apply --3way` of its
sim part on today's tree changes nothing. So the hold of 26 Nov ("until L's exposure rule takes dense bangs") was
lifted when both landed, and the patch file's README line ("not applied from here") is out of date.

**The cases it was held on, today:**
- tee-tests-listen "the auto level and the bangs*", both run here on main's sim, with the auto level as the cases set
  it.
- The rally five (default tier): Carved -29.2 dBFS, Burned -26.0 dBFS, so +3.3 dB against the bound of -2.
- The flat-plane V8 (nightly): Carved -30.8, Burned -30.7, so +0.1 dB.
- 2 of 2 pass. My prediction for the rally five (-1.0 to -2.5 dB) was WRONG: it is 3.3 dB over, not under.

**No new rule is designed.** Since 27 Nov the default is true levels: there is no exposure, and the only thing
between a dense train of bangs and the output is the look-ahead limiter. Part 1 shows what that does: it keeps the
train's rms and holds the peaks on the builds that live on it. The exposure rule (Auto) still takes dense bangs, as
the two cases show. A rule would only be needed if the owner wants bangs to crack over the engine on the builds that
live on the limiter, and that is headroom (part 1), not exposure.

## Not done

- Clips for the owner's ear of the three cases, at the three points. They are rendered in out/xbang/, not sent.
- The 74d46356 to today comparison that P bisected, at the listener: not asked of me, not done.
