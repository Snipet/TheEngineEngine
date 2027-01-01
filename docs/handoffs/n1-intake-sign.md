# N1: the intake monopole's sign (1 Jan 2027): a page and no file

**The card (the lead, 03:18 UTC), from L's study of the Driver's camera** (`l-cabin-coherence.md`). Read and measured on
`main`'s `sim` d872f13f. The predictions were written first (`data/n1-intake-sign/predictions.txt`) and are marked
below. Nobody has listened to any of it.

## The answer

- **L is right: our intakes have the wrong sign beside our exhausts.** The exhaust radiates the change of its flow OUT,
  which is the physics. The air box and the boost machine's inlet radiate the change of their flow IN.
- **One intake of ours already has it right: trumpets open to the air** (`itb.fm`). So we disagree with ourselves. No
  shipped build opens its trumpets to the air.
- **The reference has the sign we have:** exhaust out, intake in. So "as the reference" and "as the physics" part here,
  and **which one we keep is the owner's to hear.**
- **Turning it is two lines. It is a change of tone, not a cure.** It makes as many builds quieter as louder, and it
  moves the nulls without removing them.
- **It matters most for L's turbo file, v2.** Over v2 it takes the boxer up 9 dB at the seat and the kei down 11.
  A listening of v2 made before the sign is settled would be made twice.

## (1) The physics

A source small against the wave radiates `p(r, t) = rho / (4 pi r) * dQ/dt (t - r/c)`, Q the volume flow INTO the air
around it. For an exhaust's mouth Q is the flow out of the pipe. For an intake's it is the flow out of the snorkel, which
is minus what the engine draws. A gulp that grows is a rarefaction; a puff that grows is a compression.

- The formula: any acoustics text, as Pierce or Kinsler and Frey (recalled, not opened today). A search's summary gave it
  in this form from lecture notes I did not open.
- **Read today:** D. Russell, Penn State, https://www.acs.psu.edu/drussell/Demos/rad2/mdq.html: a monopole sounds "by
  alternately introducing and removing fluid into the surrounding area", and two monopoles of opposite phase make a dipole.
- That the sign is set by the direction of the flow follows from the formula. I found no paper on an engine's intake and
  exhaust that says it in so many words.

| opening | where | what it differentiates | sign |
|---|---|---|---|
| tailpipes, older exhaust | `exhaust/exhaust.fm:1415` | q out | right |
| tailpipes, tips, stacks, cutouts, an outside wastegate's pipe | `exhaust/network.fm:605` | q out | right |
| a two-stroke's stinger | `core/twostroke/chamber.fm:232` | q out | right |
| trumpets in the open air | `intake/itb.fm:89` | q out of the runner | right |
| **air box's snorkel** (plenum; trumpets in the box) | `intake/airbox.fm:128` | qn, in | **wrong** |
| **boost machine's inlet** | `boost/sound.fm:182` | the flow in | **wrong** |
| **the extras' box** (`intake.model` 0) | `sound/extras.fm:244` | the throttle's flow, in | **wrong, as the reference** |
| turbine's outlet | none of its own: it feeds the pipes | | right, by the pipes' ends |
| blow-off, purge, rush, hiss | `boost/sound.fm`, `sound/extras.fm` | noise | has no sign |

The listener turns nothing over on the way: every gain and transmission is positive.

## (2) The reference (read only)

- Exhaust: `ref/engine.fm:1998`, `rad = (q - radPrev) * rate`, q out.
- Intake: `ref/sounds.fm:276`, `intake = (qb - qBoxPrev) * rate * 0.02`, qb the throttle's flow in through the box.
- **So it has the sign we have.** Our three "in" monopoles are copies of that line.

## (3) The flip, measured

- **How:** all 33 Places builds (the four `listeners/` V8s as one). Floored on the dyno at 0.3, 0.55 and 0.8 of the
  redline, the last 3 s of each 5 s hold, true levels. 594 renders with each group alone, and 66 more with the flipped
  paths alone. LU is ungated.
- **What was turned:** all three "in" monopoles, so the `listeners/` V8's `intake.model` 0 too.
- **The check on the method:** the two lines alone, edited in a second copy, gave the switch's levels on all 15 boosted
  builds.
- **Only the sums move.** The mouth alone and the machine's inlet alone are unchanged, LU and every third octave.
  Speed and torque are identical in every pair.

| | Driver | Tailpipe | Engine bay |
|---|---|---|---|
| louder / quieter, by the mean of the three speeds | 18 / 15 | 15 / 18 | 23 / 10 |
| a build's largest move at any speed, the median | 1.7 dB | 0.07 dB | 1.6 dB |
| the widest moves | +6.8, −4.3 | +1.2, −1.2 | +5.2, −6.3 |
| builds moving over 2 dB at some speed | 14 | 0 | 14 |
| the whole against its groups' powers, the mean | −0.3 → −0.2 | −0.1 → −0.1 | −1.3 → −1.0 |
| builds more than 3 dB under them in a band below 250 Hz | 20 → 15 | 6 → 4 | 25 → 22 |
| builds past −6 dB in some band | 11 → 15 | 4 → 0 | 21 → 19 |

(The groups here are four: tailpipes, mouth, machine's inlet, all the rest. L used six and counted 24 and 12 where I
count 20 and 11. Only bands within 25 dB of that speed's loudest are counted.)

- **It gives back what it takes.** Turning one of two sources turns the sign of the term between them, so what cancelled
  adds and what added cancels. That is why the means hardly move.
- **Who gains at the Driver:** the economy four +6.8 at 0.8 of the redline (L's worst, −5.8 under its powers, now +1.0);
  the small block +5.4, the 2.0 diesel +4.4, the kei +4.3, the hot hatch +3.5, all at 0.55.
- **Who loses:** the three −4.3, the boxer −3.6, the straight-six turbo −2.9, the small block −2.8, the flat-six −2.8.
  Most are gainers at another speed.
- **New nulls at the Driver:** the kei −16 dB at 317 Hz, the three −15 at 200, the boxer −14 at 125, the roadster −12
  at 504, the pickup diesel −11 at 126.

**VER-G's note on these tables (`ver-g.md` section 74), and I agree: the DEPTHS are too small.** I took "true levels" for
a straight chain. At level 0 the listener's compressor works: on the economy four 6 dB at the source comes out as 3.6 to
6.0. Louder and quieter stand, as heard. The three rows "against its groups' powers", "3 dB under" and "past −6 dB" compare
groups squeezed by different amounts. **They are made again here at
`spec.sound.level` −24, where the chain is straight; these rows take the place of the three above** (06:42 to 07:00 UTC,
594 renders):

| at −24, today → flipped | Driver | Tailpipe | Engine bay |
|---|---|---|---|
| a build's largest move at any speed, the median | 2.3 dB | 0.07 dB | 2.1 dB |
| the widest moves | +9.3, −5.1 | +1.9, −1.9 | +6.3, −10.4 |
| the whole against its groups' powers, the mean | −0.1 → +0.2 | 0.0 → 0.0 | −0.6 → −0.2 |
| the deepest build and speed | −6.2 → −3.3 | −1.0 → −1.1 | −6.2 → −7.8 |
| builds more than 3 dB under in a band below 250 Hz | 14 → 11 | 4 → 3 | 20 → 16 |
| builds past −6 dB in some band | 5 → 10 | 1 → 0 | 13 → 11 |

- **The moves were too small, as VER-G said; the count of nulls was too LARGE,** the other way from what I expected: 11
  today at the Driver, and it is 5. A group heard alone is squeezed otherwise than the whole.
- **The finding stands, and is plainer:** at the Driver the deep bands double with the flip (5 to 10 builds). In the bay and
  at the tailpipe they fall a little.

### VER-G, by the ear's measure, eight builds (no ear; on the glide's stack, without v2)

- **A fault that is not there today: the boxer at the seat,** floored, 2190 to 3670 rpm: 9.5 LU down at 2677 as heard, its
  firing note down by up to 24 dB. My three held speeds fell beside it.
- From the engine bay alone, the unblown V6, 3270 to 3840 rpm: 9.1 LU down at 3435.
- **A fault that goes: the economy four at the seat,** hollow today from 4140 to 5760 rpm. The small block's near 3100 and
  the 2.0 diesel's off idle go too.
- Over the eight at the seat, 10 % of the pull is hollow before and 10 % after. No new boom. Idle within 0.4 LU.

### Over L's v2 (v2 alone on `main`, not the window's stack), the Driver, the flip's move

| build | 0.3 | 0.55 | 0.8 |
|---|---|---|---|
| boxer | +3.8 | **+9.1** | +3.8 |
| turbo four | **−10.0** | +5.2 | +1.7 |
| kei | **−11.0** | −6.6 | −6.2 |
| three | −6.4 | −5.0 | −4.6 |
| turbo rotary | −6.8 | −1.5 | 0.0 |

- The other ten move 2.2 dB or less.
- The boxer against today at 0.55: −11.8 with v2, −2.7 with v2 and the flip. **The cancelling VER-G found in the boxer
  hangs on this sign. With it turned, the kei goes instead: −9.1, −6.0 and −12.4 against today.**

### The predictions

| | said | found |
|---|---|---|
| P0 | single paths and the engine unmoved | right |
| P1 | Driver: 15 to 22 louder; median move of the mean 1.5 dB; widest about 6 | 18, right; **0.3, wrong**; 6.8, near |
| P2 | nulls past −6 dB fall to 6 to 10 | **wrong: 11 rose to 15** |
| P3 | Tailpipe under 0.5 dB on 30 or more | 33 by the mean; **28 at every speed, wrong** |
| P4 | Bay under 1 dB on 28 or more | **wrong: 9 at every speed** |
| P5 | boosted builds move less than unboosted | **wrong: they move more, 2.5 dB against 1.3** |
| P6 | nothing over 1 dB above 1 kHz | **wrong: up to 5.6 in a band** |
| P8 | over v2, median 2 to 4; the boxer up 3 or more | **1.6, wrong**; the boxer right |

## (4) What it would touch

**The flip meant here is two lines:** `airbox.fm:128` and `boost/sound.fm:182`. `intake.model` 0 stays as the reference.

- **Builds whose sound changes: 117 of 305** (31 archetypes of 31, 7 at the top level of 17, 18 of the 40 in `combo/`,
  13 of 51 engines, 45 of 139 parts, 3 of 3 boost).
- **The listening pack: 25 of 99 renders.**
- **Torque, idle, and what the baked tables say: none expected.** No sound is read back by the engine, and speed and torque were
  identical in every pair here. The tables go stale by their stamp all the same (below).
- **The null test against the reference: not touched,** because model 0 is left. Turning model 0 too would break it by
  rule.
- **The default tier** (on 0e841ee6): without the two lines 1127 of 1127; with them **1126 of 1127**. The one red is
  `host.sim.bakes`: the tables carry a stamp of the `sim` they were baked on, and any change under `sim/` makes them
  stale. So the file needs P's bake behind it, like any other. The null test, the listener's cases and the voices' all
  pass. P7 (0 to 3 red, in the listener's or the intake's voice cases): the count right, the place wrong.
- **X's judge: NOT RUN.** It judges the heard mix, so its rows on those 18 builds can move either way. They need a night.
- **L's camera levels:** the seat's and the bay's by the table above, the tailpipe's by 0.1 dB or so. The
  transmissions in `scene.fm` (tau) were fitted by level to the reference's views. A level does not see the sign of one
  path alone, so no refit follows from this.
- **VER-G's readings of v2 and of the turbo window: all to be read again on the builds in the v2 table.**

## (5) What I recommend

1. **Take the physics' sign for `intake.model` 1 and the boost machine, and leave `intake.model` 0 as the reference.**
   It is the true sign, it makes us agree with our own trumpets, and it is two lines. I do not recommend it for levels:
   on the whole it gives none.
2. **The owner hears it first.** Before and after at the seat, on the economy four, the small block, the boxer and the
   kei: two that gain, two that lose.
3. **Not tonight, as the card says, but settle it before VER-G's last reading of v2.** v2's boxer null is a null
   because of this sign, and the kei's level holds up because of it.
4. **Do not count on it for the nulls.** They move to other speeds and bands. L's airborne cabin modes stay the honest
   change for those.
5. **If the owner keeps the reference's sound,** then the trumpets are the ones to turn (`itb.fm:89`), so that the house
   has one sign, and the comment in each file should say that it is the reference's and not the physics'.

**For the owner, in one breath:** the sign says which way the air moves, not which engine sounds cleaner. Turned over, the
seat's hollows move from some engines to others. What mends a hollow is the cabin (L's card). The boxer and the kei want
reading again after the turbine's loss is mended, for a hollow hangs on how near the two sources are in level: **so an
answer that waits for that loses nothing.**

## The owner's clips (04:11)

Eight were given to the owner in N1's session (none committed): the economy four, the small block, the boxer and the kei,
from the seat and the tailpipe, before and after, at true levels, on `main` without v2. Since 05:58 two more at the seat: the
boxer from 2000 to 4000 rpm (the fault that comes) and the economy four from 4000 to 6000 (the one that goes). The owner
has not answered yet.

## Files

Tables: `docs/handoffs/data/n1-intake-sign/` (each build, each camera; `over-l-v2-driver.txt`). The switch, the two
lines and the scripts: `docs/handoffs/probes/n1-intake-sign/`. None of it is a patch to land.

## Every build: the flip's move in LU at 0.3 / 0.55 / 0.8 of the redline

| build | Driver | Tailpipe | Engine bay |
|---|---|---|---|
| economy-four-15 | -1.5 / +0.0 / +6.8 | -0.1 / -0.3 / +0.2 | +1.0 / +2.2 / +3.6 |
| small-block-57-carb | -2.8 / +5.4 / -1.9 | -0.1 / -0.0 / +0.0 | -0.2 / +0.2 / -0.2 |
| diesel-20-common-rail | -0.5 / +4.4 / +1.2 | -0.7 / -0.0 / -0.0 | -0.1 / -0.2 / -0.0 |
| kei-660-triple-turbo | -2.3 / +4.3 / +0.3 | +1.2 / +1.0 / -1.2 | +3.1 / +0.6 / +0.4 |
| hot-hatch-16-16v | -2.3 / +3.5 / +2.1 | -0.3 / -0.2 / +0.3 | +0.1 / -0.3 / +0.2 |
| pickup-diesel-67-inline-six | -0.6 / +2.9 / -1.0 | +0.1 / +0.0 / +0.0 | +0.2 / +0.0 / +0.0 |
| twin-cam-roadster-18 | -2.2 / +2.6 / +2.9 | -0.3 / -0.3 / +0.3 | +0.4 / +0.5 / +0.3 |
| v6-35-twin-turbo-pickup | +0.4 / -1.6 / +2.8 | +0.0 / +0.0 / -0.0 | +1.4 / +0.3 / -0.1 |
| rotary-twin-13 | -0.4 / +2.5 / +1.6 | +0.4 / -0.1 / +0.0 | +0.3 / +0.2 / +1.3 |
| vr6-28 | -0.1 / +0.6 / +2.1 | +0.0 / +0.0 / +0.1 | -2.7 / +3.4 / -0.6 |
| flat-plane-v8-39-twin-turbo | -0.1 / -0.0 / +1.5 | +0.0 / -0.0 / +0.0 | -0.3 / +0.0 / +0.4 |
| pushrod-v6-38 | +0.5 / -0.4 / +1.3 | +0.0 / -0.0 / -0.1 | +3.9 / +3.8 / -0.9 |
| two-stage-cam-20 | -0.8 / +0.9 / -0.0 | -0.0 / -0.0 / -0.0 | -2.0 / +0.1 / +3.5 |
| twin-turbo-hot-vee-v8-40 | +0.8 / -0.7 / +0.0 | -0.3 / +0.0 / -0.0 | +5.2 / -0.0 / +0.0 |
| tractor-15-inline-six | +0.2 / +0.2 / +0.7 | -0.1 / +0.0 / +0.0 | +0.0 / +0.1 / -0.1 |
| v10-52 | +0.5 / -0.4 / -0.5 | -0.0 / -0.0 / +0.0 | +0.7 / -0.3 / +0.2 |
| supercharged-v8-62 | -0.2 / +0.4 / -0.2 | +0.0 / -0.0 / +0.0 | -0.3 / -0.3 / -1.1 |
| v12-65 | +0.1 / -0.1 / +0.0 | +0.0 / +0.0 / +0.0 | +0.3 / -0.1 / +0.0 |
| big-bore-70-pushrod-v8 | -0.2 / +0.0 / -0.1 | +0.0 / -0.0 / +0.0 | +1.2 / +0.7 / -0.3 |
| v8-driver | -0.4 / +0.2 / -0.1 | +0.0 / -0.0 / -0.0 | +2.1 / +0.1 / -0.1 |
| inline-five-turbo-rally | +0.1 / -0.8 / +0.1 | -0.0 / +0.0 / +0.0 | +0.4 / +1.4 / -0.0 |
| big-block-74-pushrod-v8 | -0.8 / +0.6 / -0.3 | -0.0 / +0.0 / -0.0 | -1.3 / -0.6 / -0.9 |
| rotary-twin-na-side-port | -0.1 / -0.8 / +0.6 | -0.0 / -0.0 / -0.0 | -0.3 / -2.4 / -0.5 |
| straight-six-32-high-rev | +0.2 / -0.1 / -1.0 | +0.0 / -0.0 / +0.0 | -1.5 / +0.5 / +3.7 |
| four-cam-v8-50 | +1.1 / -1.4 / +0.7 | -0.0 / -0.0 / -0.0 | +1.4 / -2.6 / -1.8 |
| v6-35-na | +0.2 / -1.5 / +1.5 | +0.0 / -0.0 / -0.0 | +0.8 / -6.3 / +2.5 |
| turbo-four-20-gdi | -0.2 / -1.7 / +1.6 | +0.5 / -0.2 / +0.1 | +3.5 / +0.3 / -0.4 |
| first | -0.2 / -1.7 / +1.6 | +0.5 / -0.2 / +0.1 | +3.5 / +0.3 / -0.4 |
| flat-plane-v8-45 | -2.0 / +0.4 / +0.2 | -0.0 / -0.0 / -0.0 | -1.9 / +0.3 / -0.1 |
| air-cooled-flat-six-36 | -1.2 / -1.3 / -2.8 | +0.1 / -0.1 / -0.0 | -1.6 / -1.2 / -1.5 |
| straight-six-twin-turbo-30 | -0.1 / +2.1 / -2.9 | -0.0 / -0.0 / -0.0 | +2.1 / +0.2 / +0.4 |
| boxer-four-turbo-unequal | -2.2 / -3.6 / +0.4 | -0.3 / +0.0 / -0.0 | +1.0 / +0.2 / -0.3 |
| three-cylinder-10-turbo | -4.3 / +3.0 / +2.1 | +0.8 / +0.3 / -0.0 | +1.9 / -0.6 / -0.3 |
