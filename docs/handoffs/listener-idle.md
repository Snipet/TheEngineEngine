# The listener at a diesel's idle (HEAT, 24 Dec 2026; the patch is part C)

The lead's card of 06:16 UTC. Sim: the branch's tip as shipped, warm held, 288.15 K. Every change was tried on a scratch copy.

## The answer

- **For the owner, first: the patch makes the step from idle to full pedal smaller by what the idle gains.** `first.json`: 28.5 dB today, 26.9 with it (VER-G's measure, `ver-g.md` section 29). Full pedal stays within 0.2 dB; it is the idle that comes up.
- **(A) The loudness stage should not hear what nobody hears. A high-pass at 40 Hz on its measure, and on nothing else, is the cure I would propose.** The fault is not the diesels' alone: at the default camera sub-bass turns down **15 of the 45 builds' idles by 1 to
  2.6 dB**, all of them petrol. The high-pass leaves mid load and full pedal within half a decibel, but for three readings at mid load (0.6, 1.1 and 1.3), and moves the owner's named point by 0.1 dB.
- **(B) The clatter keeps its distance properly. The exhaust is what is quiet beside it:** some 30 dB(A) under trucks of 1981 at the same half metre, a comparison of unlike engines (the caveat below). **The cause is the turbine with its vanes shut**, which N2
  has already found (`docs/research/diesel-idle.md` section 7). It is not the listener's, and not the muffler's alone.
- **I had this comparison wrong this morning** (`diesel-noise.md` section 8, corrected there). The lead's card was built on it.

**A CAVEAT OVER THE TRUCKS, 24 Dec, from N2's answer (the lead, 07:49 UTC). Read it before leaning on any figure set against them:**

- **They are not our engines' kind.** Trucks of 1981: no variable vanes, no particulate filter, no catalyst. "Our exhaust is so many dB under theirs" and "our engine stands so many over our exhaust" compare unlike things. They are **not a finding against our exhaust pipes**, and a modern diesel's idle may well be
  mostly knock at its tailpipe.
- **Shut vanes at a warm idle are right in kind:** N2's sources have them mostly or fully shut. What is out is the degree: our idles hold 14 to 44 kPa of back pressure over the sourced band. N2's mend, a vane floor for each engine, gives back a fifth to a half of what "vanes open" does here (N2's measure, unweighted: pickup +4 to +9 dB, 2.0 +2 to +3, tractor 0 to +4).
- **NO LIKE SOURCE WAS FOUND:** a modern common-rail diesel with variable vanes and aftertreatment, its outlet against its engine at idle. Several searches in English and German, the papers opened where they would open; the nearest, SAE work by Elnady, Abom and Yang (2014) on a passenger car's exhaust at idle, could not be read (its record answered 503), so neither its fuel
  nor its levels are known here. **The owner's ears are the only reading.**
- **What stands:** the clatter's place and distance law; that the turbine with its vanes shut is what takes the exhaust's sound here; that our back pressure at idle is too high, by N2's sources.

## A. What the loudness stage listens to

`finish1`: the mean square of what is heard, unweighted, 30 ms up and 400 ms down; 0.4 dB back for each dB over -30.

**The census:** the 31 archetypes, `first.json`, the seven other files that play Places, and the six combo engines (set to Places for this; they ship on the old listener): 45. Idle; mid load (dyno, 45 % of redline, 0.3 pedal); a pull (dyno, full pedal, 35 to 95 % of redline in 4 s, not X's or L's car pull). Default camera
and engine bay. All four measures were run side by side on the same sound. Every build: `docs/measurements/sound/2026-12-24-loudness-stage-census.md`.

What is heard, dB(A), against today, once restaged to keep the named point; least / median / most, and how many of 45 move over 1 dB:

| | high-pass 40 Hz | A-weighted | K-weighted (BS.1770) |
|---|---|---|---|
| idle, tailpipe | -0.4 / +0.2 / +2.6; **15** | -2.1 / +1.7 / +6.3; 35 | 0 / +0.8 / +3.2; 19 |
| idle, engine bay | -0.1 / -0.1 / +1.4; 1 | -2.1 / -2.1 / +4.4; 38 | -0.9 / +0.1 / +1.5; 1 |
| mid load, tailpipe | -0.4 / -0.1 / +1.3; 1 | -2.1 / +0.5 / +4.1; 34 | -0.8 / +0.2 / +2.2; 1 |
| mid load, engine bay | -0.2 / -0.1 / +1.1; 1 | -2.2 / -0.4 / +2.8; 23 | -1.3 / 0 / +1.8; 4 |
| pull, tailpipe | -0.2 / -0.1 / 0; 0 | -2.1 / -1.6 / +2.1; 32 | -1.1 / 0 / +0.3; 1 |
| pull, engine bay | -0.2 / -0.1 / +0.3; 0 | -2.1 / -0.9 / +2.2; 28 | -1.0 / 0 / +0.3; 0 |
| **the named point** moves | **+0.11** | +2.06 | -0.05 |
| **the staging** (1.531 today) | 1.512 | 1.207 | 1.540 |

- **The pickup:** oscillating (288.05 K) it is held 3.1 dB down today and 0.0 with the high-pass; its two engine-bay idles come to -36.9 and -36.9 dB(A). The 2.0 gets its 1.5 dB back.
- **Up most at the default camera:** straight-six twin-turbo, twin-cam roadster, four-cam V8 (+2.5 to +2.6); V6s and small fours after them. A four at 750 rpm fires 25 times a second, a six 37: under 40 Hz.
- **A-weighting is a different sound,** not a mend: it moves most builds in every state. K is close, but takes up to 1.3 dB off some loaded readings, since it hears the top 4 dB louder.
- **The limiter** on the pull is as deep as today within 0.5 dB with any of K's or the high-pass's.

**What it asks of the owner's rulings.** One fixed staging, matched at the named point: kept (1.512). Choice B's 11 dB: untouched. But `first.json`'s idle at the tailpipe would stand about **2 dB louder against its reference** than today, because the old
listener has the same stage with the same fault and stays as it is. L's table had that idle at +0.2. The ruling names mid load, so it allows this; it is the owner's to know.

**The old listener is untouched:** `finish0` is its own function. With `finish1` altered, model 0 renders of `first.json` and the pickup are byte for byte the tip's. The null test itself is to be run with a patch.

**What X will need to read again:**
- "true levels at the defaults: first.json at the default camera 11 dB under its reference (choice B), its range kept" (`tests/sim/listen/EngineTest.cpp`): its idle moves some 2 dB. The one I expected to fail; it passes (part C);
- the voices through Places and the engine's tilt through Places, same file; the reference's five views (`ListenerTest.cpp`), which should not move;
- the 31 archetypes' "the idle is audible" and "a free rev is loud enough": idles only rise;
- combo rows holding `sound.model` (40 lines of `Known.h` name it): judged on steps against the level around them, and this gain moves over 30 ms at the quickest. Expected not to move, not run.
- And every bake key goes stale, as with any change under `sim/`.

**Not done here:** other corners than 40 Hz. The other cameras, Auto and the car's pull are in part C; a rider's head is not read.

## B. Where the clatter stands

**How each reaches a camera** (`scene.fm`): every source has a place, falls as 1 over its distance, and has the ground, the capsules' pattern and the air's loss. The mouth adds the piston law and the body's shadow; the bay adds a shade that for the
clatter's part never falls below 0.7.

| | exhaust mouth | clatter (the bay's middle) |
|---|---|---|
| place, m (across, along, up) | 0.4, 0, 0.35 | 0, 3.4, 0.6 |
| to the Tailpipe camera | 0.60 m: +4.4 dB | 3.96 m: -12.0 dB, shade -3.0 |
| to 15 m at the side | 15.65 m: -23.9 dB | 15.97 m: -24.1 dB, shade 0 |
| **camera to 15 m: distance alone** | -28.3 dB | -12.1 dB |
| **camera to 15 m: heard, dB(A)** | -28.1 to -29.2 | -12.4 to -12.9 |

**The law is there and right.** Each source alone (the others muted, the loudness stage's slope at 0), clatter over exhaust, dB(A):

| | tailpipe camera | 15 m |
|---|---|---|
| 2.0 common rail | +22.7 | +37.9 |
| pickup 6.7 | +19.0 | +35.5 |
| tractor 15 L | +14.4 | +30.9 |
| ELAB's five trucks, 1981, whole engine | | +1 to +11 |

The balance is 20 to 37 dB off at 15 m. **Why it read "rises by 2 to 3":** at 15 m the exhaust is so low that the "rest" I had divided by was the turbo and the intake.

**Which of the two is wrong.** The exhaust's radiation is in m3/s2, so its pressure at 0.5 m follows from the monopole's law with no listener in it:

| exhaust alone at 0.5 m | dB(A) | flat, 5 Hz up |
|---|---|---|
| **tractor, idle** | **41.8** | 56.4 |
| pickup, idle | 35.6 | 51.7 |
| 2.0, idle | 33.5 | 61.4 |
| *ELAB trucks, idle* | *74 to 82* | *87 to 95* |
| tractor, 1300 rpm, light | 58.9 | 68.1 |
| tractor, 2000 rpm, light | 73.8 | 77.1 |
| *ELAB, half speed / full speed, no load* | *88 to 93 / 98 to 100* | *95 to 103 / 102 to 111* |
| tractor, 1200 rpm, full pedal | 88.2 | 90.7 |
| petrol idles (small four, first, big V8) | 47.1, 46.1, 57.2 | 78.3, 78.6, 87.1 |

- **The tractor's idle exhaust is 32 to 40 dB(A) under the trucks'.** The gap narrows with speed. At full pedal it is plausible.
- **The clatter,** put on the same scale through its ratio to the exhaust, is about 46 to 48 dB(A) at 15 m, against 52 to 58 for the trucks' engines: if anything a little **low**. So turning the knock down would move it away from the measurement.
- *Limits:* the trucks are of 1981, with no filter or catalyst; the scale passes through the listener's fitted strengths; the petrol idles have no measured figure beside them.

**Where it goes,** same idle, one part changed:

| exhaust alone at 0.5 m, dB(A) (flat) | as built | vanes fixed open | no turbo |
|---|---|---|---|
| tractor | 41.8 (56.4) | 55.9 (79.6) | **69.9 (90.7)** |
| pickup | 35.6 (51.7) | 52.3 (76.5) | 62.0 (83.4) |
| 2.0 | 33.5 (61.4) | 47.3 (75.5) | 53.5 (80.5) |
| petrol turbo four | 46.1 (78.6) | | 51.0 (82.5) |

- **With no turbo the tractor lands within 4 to 12 dB(A) of the trucks,** and inside their flat range. So the turbine takes 20 to 28 dB(A), of which the shut vanes take 14 to 17.
- N2 had this unweighted (19 to 30 dB) and a measured turbine beside it: 11 to 13 dB with the vanes shut (Tiikoja 2014; no data under 100 Hz).
- **Why they are shut at idle** (read in `machine.fm`): the boost loop asks the full target at any speed, falls short, and drives the vanes to their stop. The tractor then idles with 21 kPa of boost in its charge pipe, the pickup 9.
- **One cause, more than one complaint:** with the vanes open the pickup's shaft turns at 778 rad/s for 2324 and its compressor flows steadily (at this one air). The 2.0 still oscillates with them open.

## C. The patch: `patches/heat-loudness-highpass.patch` (24 Dec, on the lead's word to write it; not applied)

sha256 `35158fcdd3b17fa3545a77cad25a6de0f631432f2569e30ef7f80cde1454be56`, **refiled** after VER's reading and the Auto trace, in place of 161e662d ("The refile", below); and once more for a word in `docs/models/listen.md`, in place of dae7bd82: `sim/` and `tests/` are the same trees, so every check below stands. Made on 68be609c with `s1-guard-bounds.patch` and its keys-only bake over it. **It lands only on the owner's word.** **Read: VER, GO; VER-G, GO for the sound, 40 Hz kept** (24 Dec 10:20 UTC): on a slow rise from idle the gain fades out by some 1500 to 2200 rpm with no new dip. No ear has heard it.

**What it does.** `finish1`'s compressor takes its level through a two-pole high-pass at 40 Hz, a filter a channel; the sound goes on unfiltered. The staging is 1.512 for 1.531. The filters are emptied with the look-ahead limiter, so a switch of listener starts from rest.

**What it moves,** the real patch against its base, dB(A), least / median / most of the 45 builds (dyno and bench, warm):

| camera | idle | mid load | pull |
|---|---|---|---|
| Tailpipe | -0.4 / +0.2 / **+2.7** (15 over 1 dB) | -0.4 / 0 / +1.2 | -0.2 / -0.1 / +0.1 |
| Engine bay | -0.2 / -0.1 / +1.3 | -0.2 / -0.1 / +1.1 | -0.2 / -0.1 / +0.6 |
| Driver | -0.3 / -0.1 / +1.5 (the tractor) | -0.2 / -0.1 / +0.9 | -0.3 / -0.1 / +0.6 |
| Trackside | -0.1 / -0.1 / +0.2 | -0.2 / -0.1 / +0.5 | -0.2 / -0.1 / +0.3 |
| Chase | -0.3 / -0.1 / +0.6 | -0.3 / -0.1 / +0.2 | -0.2 / -0.1 / +0.1 |

- **In the car:** all 31 archetypes' own pull scenario, 5 to 12.5 s: -0.3 to +0.6 dB. The largest peak of any stays 0.713.
- **Auto: nothing, by the refile.** The first filing made a rev out of idle 2.1 to 2.4 dB quieter there.
- **306 shipped builds hashed** (`[.simhash]`): 39 move, exactly those that play Places. No engine's speed moves.

**The limiter stays a guard.** It works in the same builds as before at idle (0 to 4 of 45 by camera), at mid load, and on the pull at the Tailpipe camera (16), Engine bay (18) and Chase (16). Two builds newly touch it, on the dyno pull only: the hot-vee V8 at Driver, the twin-turbo flat-plane V8
at Trackside (0.2 dB). The most any reading's **mean** reduction grows is 0.36 dB; the deepest single moment grows most on the tractor's pull in the engine bay (1.7 to 3.0 dB) and the twin-turbo flat-plane's at Driver (1.3 to 2.0). In the car pulls it works in 16 of 31, before and after; the V10's
deepest goes from 1.7 to 2.4 dB, no other by 0.1.

**L's archetype row, "the limiter a guard on a floored free rev"** (`sound.limiter`, mean of 5 to 9 s, -13.5 to 0 dB), all 31, before and after (24 Dec 12:14 UTC): **none out of range either way.** The nearest is the V12, -12.36 before and -12.37 after; then the flat-plane V8 4.5, -12.28 both. It grows most on the V10, by 0.34 dB (-0.91 to -1.25).

**The listener's author has read it (L, by way of the lead): GO.** In L's words, shortened:
- The filter is in substance K-weighting's high-pass (BS.1770) without its treble shelf; the census above has the shelf moving loaded readings by up to 1.3 dB, so leaving it out is the smaller change.
- The detector was unweighted because it was a copy of the reference listener's compressor, so that Places' presets would null against the five views (still 2.97 dB rms). Under true levels it became a leveller of loudness, and for that an unweighted measure is the wrong one.
- If the owner uses Auto, its stage and its exposure should be filtered together, as one change measured as a pair (part E).
- The cabin's lowest mode, 42 Hz at a Q of 5, sits on the corner: hence the Driver camera's -0.3 to +1.5 dB at idle.
- L has not listened.

**The case,** "the loudness stage: what is under hearing turns nothing down, and is still played": a 300 Hz tone, then an 18 Hz line of the pickup's size (-21.9 dB) beside it.

| | tone at -36.6 dB (the pickup's idle) | tone at -25 dB |
|---|---|---|
| patched | 0.00 dB (held under 0.2) | -0.43 dB (held under 0.6) |
| **today's code** | **-2.95: fails** | **-2.52: fails** |
| *break:* the sound filtered too | the line comes out 14 dB short: fails | the same |

**Said plainly:** the second level is mine, and 0.2 does not hold there: two poles leave some of the 18 Hz. I set 0.6 after seeing 0.43.

**The refile.**
- **Auto, traced.** On Auto the exposure sets the level from what the stage gives it, and stands where the idle puts it. Filtered, the four-cam V8's idle came to it 2.6 dB louder (2.6 dB taken back for 5.2), so it stood 2.6 dB lower (-5.3 for -2.7). The rev's peaks do not pass the idle's by enough to move it,
  so the whole rev was heard that much down. The lead's guess was right. **The cure: on Auto the stage's level stays unfiltered.** Auto makes up a level by itself, so the high-pass gave it nothing when held. Eight builds' idle, rev and idle on Auto are byte for byte today's.
- **The case reads both channels** (VER's LOW: the right one's sound filtered had passed).
- **A second case:** an 18 Hz line reads 15.4 dB under itself at the stage with true levels and 1.2 on Auto; the 14.2 between is the filter's own 14.1 at 18 Hz.
- **The 0.6 bound's reason is the corner** (VER): at 25 and 32 Hz the case fails, at 36 and 40 it passes; the comment says so, and that the number was set on the figure.
- *Breaks, each red:* the left's sound filtered, the right's, Auto filtered, today's code (both cases).

**Checks, on the filed tree** (546e40ac here):
- the whole default tier: **1054 of 1055**; the red one is `host.sim.bakes`, whose keys any change under `sim/` makes stale;
- **the null test: all nine `ref.null` entries pass** (they are in the tier); model 0 byte for byte, by the hash above too;
- the fuzz entries: the nightly's six, 6 of 6, and the tier's two; `[guard]`: 11 of 11 in core, 4 of 4 in host;
- the listener's level, voices, tilt, loudness, Auto, ceiling and soak cases, the nightly ones with them: 20 of 20. All 306 hashes are the first filing's, so its tables above stand. No compiler warning.
- Not run: the rest of the nightly.

**X's rows:**

| row | before | after |
|---|---|---|
| "true levels at the defaults": `first.json`'s idle over its reference, choice B taken out (bound 2) | -0.1 dB | **+1.5** |
| the same: the rev's rise over the idle, reference 9.2 (bound 2) | 9.3 | **7.8** |
| the same: the big V8's idle over `first.json`'s, reference 8.9 (bound 2) | 8.4 | **7.6** |
| "the idle is audible", 31 builds (guard -46) | none under; nearest -44.8 | none under; nearest -44.9 (moves -0.3 to +2.5) |
| "a free rev is loud enough", 31 builds (guard -39.2) | none under; nearest -37.9 | none under; nearest -38.0 (moves -0.1 to +1.4) |
| the five views as presets | 2.97 dB rms | 2.97 |

**I expected "true levels" to fail. It passes, with 0.5 dB left.** No bound was touched. The room is real but small: the next change that lifts `first.json`'s idle will meet it.

## D. The vanes open, with the high-pass in; and the corner (24 Dec 08:02 UTC, the lead's question)

**With the high-pass the stage still hears an exhaust's rumble, about half of it.** Two poles at 40 Hz take 4 dB off a 35 Hz line and 10 off one at 25: a corner, not a wall. Warm idle at the Tailpipe camera, vanes fixed open:

| | firing | taken back: today | with the high-pass | heard, dB(A): today | with it | (vanes shut, with it) |
|---|---|---|---|---|---|---|
| tractor | 35 Hz | 4.6 dB | 3.2 | -56.0 | **-54.7** | -53.6 |
| pickup | 37 Hz | 3.2 | 2.1 | -56.8 | **-55.7** | -55.2 |
| 2.0 | 26.6 Hz | 1.6 | 0.0 | -59.2 | **-57.7** | -57.9 |

- **So the idle is not louder by the rumble's whole worth.** It comes 1.1 to 1.5 dB(A) up from today's, and the tractor's and the pickup's knock are still turned down some by their own exhaust. In the engine bay the vanes open change little either way.
- **The limiter does not meet it:** no reduction in any of the twelve; the largest peak at the Tailpipe 0.052 (0.7 is its line), in the bay 0.27.

**The corner, tried at 25, 40 and 60 Hz on the 45 builds** (dB(A) against today, named point kept; least / median / most; over 1 dB):

| | 25 Hz | **40 Hz** | 60 Hz |
|---|---|---|---|
| idle, tailpipe | -0.6 / 0 / +1.5; 5 | -0.4 / +0.2 / +2.6; 15 | -0.3 / +0.5 / +3.7; 19 |
| idle, engine bay | -0.2 / -0.1 / +0.7; 0 | -0.1 / -0.1 / +1.4; 1 | -0.2 / -0.2 / +1.2; 1 |
| mid load, tailpipe | -0.3 / 0 / +0.9; 0 | -0.4 / -0.1 / +1.3; 1 | -0.6 / -0.1 / +2.4; 1 |
| the pickup's 18 Hz still takes | **1.1 dB** | 0.0 | 0.0 |
| staging | 1.522 | 1.512 | 1.494 |

**I would keep 40.** A corner under the lowest firing line of a shipped idle is a corner under **20 Hz** (the 1.0 three at 19.9 Hz, the kei at 21.0, the fours at 25 to 28), and the pickup's oscillation is at 18: no corner spares the one and stops the other. At 25 a third of the pickup's fault is left. At 60 the staging moves twice as
far and firing lines people do hear start to go uncounted. An idle's firing at 25 to 37 Hz is itself hardly heard, which is why the 15 petrol idles rise: the same fault, not a side effect.

## E. The same fault elsewhere in the listener: a page, no patch (24 Dec 09:25 UTC)

The lead's card: every other place model 1 measures a level or a peak and acts on it, and whether a sound nobody hears can drive it. Read in `sim/listen/`, measured with the refiled high-pass in, on the 45 builds. **One other place has it badly: the Auto setting's exposure.**

| what acts | what it listens to | can the inaudible drive it? | how much |
|---|---|---|---|
| **Auto's exposure** (`autoLevel`) | the peaks after the stage, whole band; and, by the refile, a stage that is unfiltered on Auto | **yes** | **idle held down by up to 6.6 dB** (below) |
| the look-ahead limiter | the peak of the whole band | a little | mean under 1.6 dB, on the rev limiter |
| the soft ceiling, the last clamp | each sample, after the limiter | only past it | guards; not reached |
| the loudness stage | its level, high-passed at 40 Hz | mended for true levels | parts A to D |
| the hall, the place's reflections | nothing: set by the dials and the place | no | |
| the wind; the rider's and cabin's voices | the car's speed; the engine's shaking | no level is measured | |
| `tel.sound`'s levels | whole band | they only report | a meter of them reads infrasound too |

### Auto

Warm idle, Tailpipe camera, 20 s settled, Auto as it is against its peaks taken through a 30 Hz high-pass (a scratch copy; the stage left as it is): **21 of 45 idles are held down by over 1 dB; median 0.9, most 6.6.** In the engine bay (6 s settled) 17 of 45, most 5.1.

| the most, Tailpipe | dB | | dB |
|---|---|---|---|
| economy four 1.5 | 6.6 | twin-turbo hot-vee V8 | 4.5 |
| four-cam V8 | 5.4 | twin-cam roadster | 4.0 |
| 1.0 three turbo | 5.2 | pickup 6.7 (oscillating) | 3.2 |
| straight-six twin turbo | 4.9 | first.json | 2.9 |

- **A rev out of idle does not duck with it:** the four-cam V8's four seconds come +0.4 to +2.3 dB, the economy four's +0.9 to +1.4, the V12's within 0.2. That is the other way from what the high-pass did in the stage alone, since here the exposure stops counting the rumble in the first place.
- **Four builds go the other way,** the two-stage-cam 2.0 by 3.2 dB. A peak depends on phase and the filter turns it, so taking sound out can raise one: my reading, not traced. **So this filter is a probe, not a design.** A level in place of a peak might be the better measure for an exposure.
- Auto is not the default. Whether to mend it is worth a card only if the owner uses it.

### The limiter

At idle it works on one build and owes nothing to the inaudible. On a pull the mean owed is 0.14 dB at most. Every build: `docs/measurements/sound/2026-12-24-limiter-under-30hz.md`.

- **The tractor's pull** at Driver, Trackside and Chase: its deepest moments, 1.9 to 2.1 dB, are **all** owed to what is under 30 Hz; without it the limiter does not work there. They are moments: 0.1 dB in the mean.
- **On the rev limiter** (a held full pedal, the cut's bounce): the big-bore V8 most, 1.6 dB of 5.6 in the mean at Driver, 0.9 of 4.6 in the bay; the big-block, the V10 and the four-cam V8 work it in places only for that reason, by 0.2 to 1.2 dB at the deepest.
- **I would leave it.** It is a guard on the samples that leave, and an inaudible peak clips as well as any other. If it is ever to do less, the cure is to take the infrasound out of what is played, which is the owner's sound and another question.

### DC and drift

The mean over 12 s of idle, each camera, and over each pull and rev limiter, against the same stretch's rms. **No camera carries a standing offset:** at idle the most is 33 dB under the rms (38 at the Tailpipe). On a pull the mean stands as high as 19 dB under it (the pickup at Driver), which is the slow swell of the pull itself, not an offset.
Twelve seconds, not the minute asked for: a drift slower than that would not show.

## What I would do

1. **The back pressure at a diesel's idle, N2's,** first, by its vanes' floor. It gives back less than "vanes open" does here, and nothing found says how much exhaust there should be.
2. **The high-pass on the loudness stage's measure,** 40 Hz, staging 1.512: small and separate. Written: part C. The two do not wait for each other.
3. **The knock left as it is** until the exhaust is right. The owner's six files still ask a fair question, but "less knock" would then be an answer about the balance, not the knock.

## How to repeat

Scratch probes, not filed: the census reads `finish1`'s input (scaled, its gain and limiter bypassed) and runs the four measures on it; its limiter is a plain sample-by-sample one, not the look-ahead. Each figure is **one reading**; the pickup's idle was read at four airs.
