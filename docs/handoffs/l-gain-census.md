# L: the fixed gain and the limiter, every build (31 Dec 2026)

**Asked by the lead (03:08 UTC):** for every build, at the default camera and in the driver's seat, floored through
the range and on the rev limiter: the peak, and how much of the time and how deep the output's limiter acts. Each at
today's gain, at 3 dB less and at 5.8 dB less. Then the gain at which no build is limited more than 3 dB in a pull,
and what each gain does to the quietest idles. One table and my recommendation. **Nothing is changed: the owner
decides.**

**How it was measured** (`date -u` 03:11 to 03:45).
- **Code:** `sim` 4426ef63 (1d41b0ad's, the same at 84d2b979). The −3, −5.8 and −11.6 dB gains are scratch trees,
  the staging 1.531 scaled in `finish1` and nothing else. Renders stay in `out/xgain/`, never committed.
- **Builds:** 34 files: the 31 archetypes, `default.json`, `v8.json` and `first.json`. `first.json` is
  `turbo-four-20-gdi` to the byte, so the counts below are of 33.
- **Each run:** Places, true levels, at the Tailpipe camera (the default, with choice B's −11 dB) and at Driver.
  Warm, then:
  - idle (8 to 14 s, bench);
  - the gain's own point (dyno, 45 % of the redline, pedal 0.3);
  - floored from 25 to 98 % of the redline in 10 s (dyno);
  - floored on the rev limiter, no load (bench, 36 to 42 s).
- **The idle** is read again on the validation's own `p-idle-warm` (in the car, in neutral), against the archetypes'
  guard "the idle is audible" (−46 dB rms).
- **Measures:** loudness in LU (K-weighted, both channels). The limiter from `tel.sound.limiter`.
  - "Share" is the fraction of the window whose 0.4 s deepest is under −0.05 dB. That window smears, so a share is
    an upper bound.
  - "Deep" is the deepest single 0.4 s value.
- **Size:** 204 runs and 70 idle runs; all ran, none failed.
- **Checks:**
  - **The depth falls dB for dB with the gain:** the flat-plane 4.5 reads −14.6, −11.6 and −8.8 at 0, −3 and −5.8.
    At −11.6 it measures −3.0, as predicted.
  - **The idle is linear in the gain:** the kei and the pickup diesel at −5.8 read exactly −5.8.
  - **It agrees with HEAT's:** the kei floored −33.7 LU (HEAT −33.6); `first.json` at the gain's point −33.9
    (HEAT −33.4).

## The table

Counts are of 33 builds. "Pull" is floored through the range; "Rev lim." is floored on the rev limiter. The
deepest reduction in each case is given in dB.

| camera | gain | pulls limited | rev limiters limited | highest peak | idles under −46 dB (p-idle-warm) | the kei: idle rms / floored |
|---|---|---|---|---|---|---|
| **Tailpipe** | **today** | **8**: flat-plane 4.5 −14.6, V12 −13.3, V8 preset −11.3, big-bore V8 −10.3, high-rev six −7.4, two-stage 2.0 −5.6, side-port rotary −4.8, V10 −0.2 | **13**: rally five −19.4, V12 −17.2, flat-plane 4.5 −17.1, big-bore −14.8, V8 preset −14.0, high-rev six −11.5, side-port −8.4, two-stage −7.9, flat-plane 3.9 −5.0, four-cam −3.0, V10 −2.3, s/c V8 −1.9, Default −0.5 | 0.72 (the limiter's 0.70) | **0** | −44.8 dB / −33.7 LU |
| Tailpipe | −3 dB | 7 (the same less the V10; deepest −11.6) | 9 (deepest −16.4, the five) | 0.71 | **3**: kei, tractor, diesel 2.0 | −47.8 / −36.7 |
| Tailpipe | −5.8 dB | 5 (flat-plane 4.5 −8.8, V12 −7.5, V8 −5.5, big-bore −4.5, high-rev six −1.6) | 8 (deepest −13.6, the five) | 0.71 | **5**: + rotary 1.3, three | −50.6 / −39.5 |
| Tailpipe | **−11.6 dB** | **none past 3 dB** (flat-plane 4.5 −3.0, V12 −1.7; measured) | still the five, V12 and flat-plane at −5.5 (measured: flat-plane, V12) | 0.70 | **15** (the idle is linear in the gain) | −56.4 / −45.3 |
| **Driver** | **today** | **4**: V12 −3.6, V8 preset −2.3, big-bore −1.8, flat-plane 4.5 −1.6 | **7**: V12 −9.4, big-bore −8.9, rally five −8.2, V8 −8.1, flat-plane 4.5 −6.6, high-rev six −2.8, two-stage −0.8 | 0.70 | 2: kei, rotary 1.3 (the guard is set at Tailpipe) | −47.6 / −33.0 |
| Driver | −3 dB | 1 (V12 −0.6) | 5 (deepest −6.4) | 0.70 | 5 | −50.6 / −36.0 |
| Driver | −5.8 dB | **none** | 5 (V12 −3.6 the deepest) | 0.70 | 7 | −53.4 / −38.8 |

- **The share of the time** for the deepest pulls: flat-plane 4.5, V12, V8 preset, big-bore and side-port at 100 %;
  high-rev six 80 %; two-stage 51 %. On the rev limiter every limited build is at 100 %.
- **The gain at which no pull is limited past 3 dB:**
  - at the Tailpipe: **11.6 dB under today** (the flat-plane 4.5 sets it; measured);
  - in the driver's seat: 0.6 dB under (the V12).
  - On the rev limiter at the Tailpipe, the same rule needs **16.4 dB** (the rally five, whose pull is not limited
    at all: it is its cut's bangs).
- **The pickup diesel** idles at −52.7 dB at every gain, today included. That is the known MISS written on the
  guard itself (its compressor's reversed flow at idle, N2's open card), and it is left out of the counts.

## Matching again on the fed build moves the gain by 0.0 dB, not 5.8 (measured)

The owner's rule (27 Nov, `places-sound.md` section 2) does not fix how loud `first.json` is. It fixes **Places
against the reference listener on the same sound**, at that point. The reference hears the same exhaust, so I
measured both listeners, today and with N2's feed. N2's series 1, 2 and 5 (`n2-stage-law`, `n2-scroll-feed`,
`n2-scroll-feed-apply`) apply cleanly to a scratch copy of today's `sim`.

| `first.json`, Tailpipe | Places today → fed | Reference today → fed | Places over the Reference, today / fed |
|---|---|---|---|
| idle | −43.0 → −41.7 LU (+1.4) | −32.0 → −30.7 (+1.4) | −11.0 / −11.0 |
| **the gain's point** | −33.9 → −30.9 (+3.1) | −22.8 → −19.7 (+3.1) | **−11.2 / −11.2** |
| pull | −28.4 → −24.7 (+3.7) | −17.4 → −13.8 (+3.6) | −11.0 / −10.9 |

The −11 is choice B. The match holds to 0.1 dB fed, so **"match it again" by the owner's own rule asks for no
change.** The 5.8 dB cut matches an absolute level, which no ruling has set.

**On the build as it would land (03:47 UTC by `date -u`, the lead's ask), the match holds.** N4's `m.four.s50` (primaries 0.14,
collector 0.06, one scroll, A/R 0.50; `docs/handoffs/data/n4-lengths/`) on the fed tree, at the gain's point:
- **Places −28.2 LU, the reference −17.0.** That is +5.8 over `first.json` today, HEAT's step exactly.
- **Places over the reference: −11.1 dB** (idle −11.0, pull −10.9), so re-matching moves the gain by 0.1 dB.
- At pedal 0.3 it makes 277 N m.

So the +3.1 against +5.8 below is N4's lengths and housing, not the feed.

Two things here were not traced before that run:
- **My fed step is +3.1 LU at that point, where HEAT reads +5.8.** HEAT's fed tree may carry more than N2's three
  sim patches (section 11's lengths, the smaller turbo). That is for HEAT to say.
- **Fed, the dyno at pedal 0.3 reads 201 N m for 281.** So "the same point" is not the same torque.

## Predictions (written 03:11 UTC, before any run), against the results

- P1, the Tailpipe pull limited in 6 to 8: **right (8).** "The side-port rotary deepest, 12 to 15 dB": **wrong.** It
  is −4.8; the deepest is the flat-plane 4.5 at −14.6. I took HEAT's −14.2 LU for a depth.
- P2, the rev limiter in 10 to 13: **right (13).** "Deepest 14 to 18": **wrong**, −19.4 (the rally five).
- P3, the driver's seat with 0 to 2 pulls and 2 to 5 rev limiters limited: **wrong.** It is 4 and 7.
- P4, 4 to 5 pulls limited at −3 and 2 to 3 at −5.8: **wrong.** It is 7 and 5. "DB for dB": right.
- P5, the gain for 3 dB at 9 to 12 dB under: **right (11.6).**
- P6, the kei at −44.8 and under the guard at −3 dB, with 3 to 6 builds under at −5.8: **right** (−44.8; yes; 5).

## My recommendation (L's; the owner decides)

**Keep today's gain.**
1. **The rule asks for nothing.** Matched again as the owner defined the match (Places beside its reference on
   `first.json`), the fed build gives the same gain to 0.1 dB.
2. **A global cut does not cure the squash, and it costs the quiet end.**
   - At −5.8 dB, five pulls are still limited at the Tailpipe (up to 8.8 dB) and eight rev limiters (up to 13.6).
   - The cure for the pulls needs −11.6 dB, and the rev limiter needs −16.4.
   - Already at −3 dB, three idles fall under the −46 guard; at −5.8, five; at −11.6, fifteen.
   - The span from the loudest to the kei is some 23 LU, and one gain cannot serve both ends.
3. **The squash is the loud end's own, and the tool for it exists.**
   - Each build already has `spec.sound.level` (−24 to +12 dB, acting before the compressor). Trimming those
     builds is content, not `sim`.
   - ~~Each pull falls dB for dB, so the trim that brings each to no more than 3 dB is known:
     flat-plane 4.5 −11.6, V12 −10.3, V8 preset −8.3, big-bore −7.3, high-rev six −4.4, two-stage −2.6, side-port
     rotary −1.8.~~ **WITHDRAWN (1 Jan, measured 11:31 to 11:33 UTC): these figures are wrong.** "dB for dB" held for the staging
     gain, which acts after the compressor. `spec.sound.level` acts before it, and the compressor passes 0.6 dB a dB
     over its −30 dB, so a trim takes the limiter down some 0.6 dB a dB. Measured: −11.6 on the flat-plane takes it from
     −14.5 to −7.6 dB, not to −3. The trims that do bring each pull to −3 dB, rendered: **flat-plane 4.5 −19.2 (−2.9),
     V12 −17.3 (−3.0), V8 preset −10.8 (−3.0)**; the others, by the same rule (depth − 3)/0.6, are not rendered. See
     "What the squash sounds like" below.
   - But that is per-build levelling, which **the owner set aside for true levels** (27 Nov; my headroom page of
     10 Dec, option d1). So I offer it only as the owner's choice, not as mine to make.
4. **In the driver's seat at today's gain the squash is small:** 1.6 to 3.6 dB on four pulls. The owner's choice B
   already keeps the Tailpipe camera 11 dB down for this reason.

**If the owner wants less squash at the Tailpipe camera without per-build trims,** the honest option is a deeper
choice B at that camera alone, not a lower gain for every camera. Its cost is the Tailpipe's quiet idles: the
"idle is audible" guard is read there. I have not measured it beyond the linear figures above.

## What the squash sounds like, and what a trim does (1 Jan; for the owner's choice on trims)

**Asked by the lead (11:29 UTC):** what the squash sounds like on the loudest three today, against the same with its
trim: is the pull flattened, does the pedal stop making it louder. Clips in L's session, given to the owner at 11:34
UTC (none committed): three pairs at the Tailpipe camera, at true levels.
- **The tree, a fault of mine found and mended:** the first renders (11:31) ran on this branch's working sim (faccf7a1,
  22 files ahead of `main`), not on `main`'s, though the clips' caption said `main`. Rendered again on `main`'s own sim
  (d872f13f, 0e841ee6) at 11:35, they read within 0.1 of the table below in every cell (the V8's to the bit). The clips
  were replaced with `main`'s and given again at 11:36. The table is `main`'s.
- **Each clip:** the pedal slowly to the floor at 60 % of the redline over 6 s, then a floored pull from 25 % to 98 % of
  the redline in 10 s.

| build | as heard | pull, mean LU | pull's rise, 25 % → 98 % | limiter in the pull, deepest / share | pedal 0 → 1 at 60 %, rise (last half) |
|---|---|---|---|---|---|
| flat-plane 4.5 | today | −11.8 | **−0.8** | −14.5 dB / 100 % | +2.0 (+0.3) |
| | trim −11.6 (the census's, wrong) | −13.4 | +3.5 | −7.5 / 62 % | +2.8 (+0.3) |
| | **trim −19.2** | −16.6 | **+7.7** | −2.9 / 26 % | +2.2 (+0.3) |
| V12 | today | −10.7 | +2.4 | −13.4 / 100 % | +0.3 (+0.1) |
| | trim −10.3 (wrong) | −12.2 | +4.8 | −7.2 / 58 % | +2.8 (+0.3) |
| | **trim −17.3** | −14.4 | **+6.8** | −3.0 / 44 % | +5.9 (+0.2) |
| V8 preset | today | −13.1 | +0.3 | −9.5 / 100 % | −2.4 (−0.3) |
| | trim −8.3 (wrong) | −14.1 | +3.1 | −4.5 / 79 % | −0.6 (−0.3) |
| | **trim −10.8** | −14.9 | **+4.3** | −3.0 / 63 % | +0.7 (−0.2) |

- **The pull is flattened today.** From a quarter of the redline to the top, the flat-plane gets no louder (−0.8 LU)
  and the V8 barely does (+0.3). The limiter is working all the way through. Trimmed to −3 dB of limiting, the same
  pulls climb +7.7 and +4.3 LU: the engine is heard winding up.
- **The pedal's last half adds nothing, trimmed or not** (+0.1 to +0.3 LU; the V8 −0.3). That is the compressor's
  doing, not the limiter's: a trim does not give the pedal back its top half. Its first half does move.
- **The cost of a trim:** the trimmed pull is 1.8 to 4.8 LU quieter on average. It is not the trim's 10.8 to 19.2 dB,
  because the compressor makes up most of it. Its idle falls too (not measured here).
- **What I would tell the owner, as before:** keep today's gain. If they want the loudest pulls to climb as they
  climb, it is a trim a build (content), at the figures above, not the census's. It is per-build levelling, their
  choice, not mine.
- Predictions (`out/xclip/predictions.txt`): the pedal's last half "trimmed rises 4 to 8" was **wrong** (+0.3); the
  pull's rise trimmed over today "3 to 6 larger" was right on one of three (+8.5, +4.4 and +4.0 against the right trims
  are larger still); the trims (depth − 3)/0.6 giving −2 to −4 dB were **right** (−2.9, −3.0, −3.0).
- **Against a real engine** (N3's `n3-real-loudness.md`, 572427a3, read 11:56 UTC): at full load from a quarter of the
  redline to the whole, a petrol engine's noise grows some 30 dB (Priede's laws; inlet and exhaust 27, turbo diesel 24).
  Our pulls, 25 % to 98 %, climb **−0.8 to +2.4 LU today** and **+4.3 to +7.7 trimmed** to −3 dB of limiting.
  - So a trim gives back only part of the rise. The compressor (0.6 dB out a dB over −30 dB) would show a real 30 dB
    as some 18 dB. What is left under that is the simulator's own growth, or its loudness per order; I have **not
    measured** which.
  - N3's span from the loudest to the small ones is 25 to 31 dB(A) in one official test (0.5 m, no load). Our 23 LU
    from the loudest to the kei is real, if anything a little small.
- **The simulator's own rise, before the output stage** (asked by the lead at 11:56; measured 11:58 to 12:01 UTC, on
  `main`'s sim d872f13f):
  - **How:** the same floored pulls. A scratch copy of the sim has `finish1`'s compressor held at one fixed gain and no
    limiter and no ceiling (a probe, nothing filed). At level −24 nothing clips; a first try clipped at 0.99 and was
    made again with the fixed gain 30 dB lower. The rise is the K-weighted loudness of the second at 98 % of the redline
    over the second at 25 %, against the same pull heard today.
  - (These builds are Places, so the output stage is `finish1`'s, the same form as `finish0`'s: a compressor over −30 dB
    passing 0.6 dB a dB, a limiter, a ceiling.)

  | build | camera | the simulator's own rise | heard today | taken by the output stage |
  |---|---|---|---|---|
  | flat-plane 4.5 | Tailpipe | **+15.6** | −0.8 | 16.4 |
  | V12 | Tailpipe | **+9.9** (+14.3 at its most in the pull) | +2.4 | 7.5 |
  | V8 preset | Tailpipe | **+9.4** | +0.3 | 9.1 |
  | kei | Tailpipe | +4.5 | +4.2 | 0.3 |
  | economy four | Tailpipe | +0.2 | +1.0 | −0.8 |
  | flat-plane 4.5 | seat | +4.6 | +2.6 | 1.9 |
  | V12 | seat | +1.5 | +1.0 | 0.5 |
  | V8 preset | seat | +2.8 | +2.0 | 0.8 |
  | kei | seat | +1.6 | +1.6 | 0.0 |
  | economy four | seat | −1.2 | +0.8 | −2.1 |

  - **The simulator itself grows far less than a real engine's some 30 dB:** +0.2 to +15.6 LU at the Tailpipe, −1.2 to
    +4.6 at the seat. By the lead's rule that is a finding about the sound's sources, **for G and N1**, not for the
    gain. (Caveats: LU is K-weighted and Priede's law is in dB(A), for old engines at 1 m; one second at each end.)
  - **The output stage takes most of what there is at the Tailpipe on the three loudest** (7.5 to 16.4 LU), and at the
    seat 2 LU or less. On the quiet two it takes nothing. So the trims' question stands for the Tailpipe camera on the
    loudest, and it is small at the seat.
  - Predictions: flat-plane 12 to 18, right; V12 and V8 8 to 12, right; the kei and the economy four 3 to 8, right for
    the kei and **wrong** for the economy four (+0.2). My unweighted first guess, "all 12 to 20 dB", was **wrong**.
- **Over G's pipe form** (measured 11:40 to 11:42 UTC): `g-wall-design-check-v2` and `g-pipe-mean-v2` (515d674e) laid
  on my (B) tree (sim 3bf29774 → 36854957). That is the earlier (B) without `h2-size-alone`, not G's own tree 6e46e0ad,
  but the same base on both sides, so the difference is G's form alone. The same pull, Tailpipe, true levels, level 0:

  | build | pull LU, (B) → G's v2 | limiter in the pull, (B) → G's v2 | peak | trim to −3 on G's v2 |
  |---|---|---|---|---|
  | flat-plane 4.5, V12, V8 preset | the same to 0.0 | the same (−14.5, −13.4, −9.5) | the same | −19.2, −17.4, −10.8, as today |
  | **twin-turbo flat-plane 3.9** | −15.1 → **−12.0** (+3.1) | −0.0 → **−4.0** (38 % of the pull) | 0.52 → 0.70 | **−1.7** |
  | rally five | −17.5 → −14.6 (+2.9) | −0.1 → −0.1 | 0.32 → 0.64 | none needed |

  - G's form acts on pipes before a turbine, so the three loudest, which are unblown, do not move.
  - It puts **one more build on the limiter**: the twin-turbo flat-plane, at −4 dB, which a trim of −1.7 dB would take
    to −3.
  - The rally five comes up 2.9 LU and doubles its peak, but in this pull it stays off the limiter. VER-G's "8 LU
    louder" is another measure (its section 82, its own moments at the tailpipe), not this pull's mean.
  - **G's 0.833 peak at −24 dB** (a test fixture, `combo/turbo-six-mild`, at the shifts and the late cut, one 2 ms
    cell among surroundings of 0.06 to 0.19) is another thing: a transient front through the listener, not a level
    squashed. It is not a trim's to mend, and G's v3 (the fronts at cuts and shifts) is where it is answered.
  - Predictions (11:39): "the flat-plane 4.5 and the rally five 4 to 8 LU louder, limited 3 to 6 dB deeper" was
    **wrong**. I took VER-G's "flat-plane" for the 4.5; it is the twin-turbo 3.9. The rally five is +2.9 and not
    limited. For the twin-turbo 3.9, "+3 to +8 LU, limited −3 to −8" was **right**.
