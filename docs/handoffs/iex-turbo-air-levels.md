# IE-X: what sets the level of the "air" on a turbo (1 Jan 2027)

*Asked by the lead at 00:52 UTC for the owner's report of 31 Dec: "when I use a turbo, the engine sound is much quieter and overpowered by an air sound". READ on the branch's `sim` d872f13f. No file, no
mend, nothing played. Figures in dB(A) are N1's ([n1-turbo-air.md](n1-turbo-air.md)), read before me; what I worked out from them is marked. Nobody has listened. For the lead and VER-G.*

## In short

1. **The turbo's own voices have fixed gains, the same for every build, and none was set by a measure or a source.** They were copied beside the reference's numbers; the file says "nobody here has heard them" (`sim/boost/sound.fm:21`).
2. **No dial reaches them.** INTAKE turns the intake's voice only. On a turbo a person cannot turn down the whistle, the rush, the inlet's pulsing or the blow-off.
3. **Turning them down cannot give the engine back.** From the seat, floored, "Try first" needs all its airs 10 dB down before its exhaust leads them by 1, and the whole car is then 4 dB quieter still (worked out, `main`).
4. **The wrong I can point to is a path, not a gain:** the compressor's inlet and the whistle are heard past no air cleaner, and the pulsing is played twice. N3 found both. A cleaner has a source: 7 to 21 dB(A).
5. **Needs the lead: L's file for exactly that is left without the file it waits on.** `l-one-intake-voice-v2` was ruled to land only over `g-pipe-mean`, which was withdrawn at 00:25 today. Alone, VER-G has said NO to it (`ver-g.md`, section 55).

**This side has been looked at:** N1 measured each voice by itself, N3 found the two causes above, L wrote a mend, VER-G judged it. This page adds where each gain is and what turning it touches.

## Each part, and what sets it

Each voice is made in `sim/boost/sound.fm` from what `sounds()` gives it (`sim/boost/machine.fm`, 1230 to 1263).

| What is heard | Level goes with | The gain, and where | Whose | Set by |
|---|---|---|---|---|
| **The inlet's pulsing** (the engine's beat out of the compressor) | the rate the inlet's volume flow changes, in m³/s: a bigger engine is louder | 0.02, `tick()`; then two low-passes at 1 kHz | one for all | the scale of the intake's own voice; the low-passes "judgement" |
| **The rush** | (shaft speed over its limit)², times the flow over the compressor's choke flow, 1 at most | 0.15, `tick()`; a band from 1.5 to 7 kHz | one for all | the reference's number |
| **The whistle** and the blades | (shaft speed over its limit)² | 0.09, `whistle()`; the blades half of that, up to 18 kHz | one for all | the reference's number |
| **Blow-off to the air** | (the valve's flow over its own full flow)², 2.25 at most | 0.35, `tick()` | one for all | the reference's number |
| **Blow-off back to the inlet** | the same | 0.12, `tick()` | one for all | no reason given |
| **The intake's own voice** | the rate the THROTTLE's flow changes, through the air box | 0.02 (`airbox.fm:128`); `kIn` 0.8 | the box is the build's; the gains one for all | the reference's |
| ... and on any turbo | | **× 0.35** (−9 dB), `listen.fm:698` and `:915` | one for all | "some 9 dB weaker": judgement, from before the compressor was modelled |
| **The throttle's hiss** | the throttle's flow × (the pressure it drops)²: none wide open | 0.9, `extras.fm:252`; × 0.35 too | one for all | the reference's |
| **The exhaust's own hiss**, strongest at the tailpipe | the gas speed squared at the joints, cubed at the tail | 0.017 and 0.005 (`network.fm:214`, `:216`) | one for all; the speed is the build's pipes' | the reference's numbers |

Then the listener puts the turbo's voices together in the engine bay: `kTb` 1.0 (`listen.fm`), × 1.259 for Places (`:919`). That +2 dB was fitted, so that Places hears the reference's balance: a fit to the reference, not to the world.

**Three things that follow from the laws (READ):**
- **The whistle and the rush know no size.** At the same share of its shaft's limit a 0.66 litre kei's whistle is as loud as a 6.7 litre diesel's. The inlet's pulsing and the exhaust do grow with the engine. So small turbo engines should stand worst. N1's table agrees (the three's airs are 11 over its exhaust in the seat, the flat-plane V8's 12 under), and so mostly do the builds below.
- **Two turbos are no louder than one:** both are divided by the root of their number.
- **The shaft's limit is a volume knob by accident.** It is 560 m/s over the wheel's radius unless the build states `boost.maxSpeed`. No shipped build does. State a higher one and the whistle and the rush fall by its square, and the machine's own guard against over-speed moves with it.

**What is a build's own:** the blow-off's kind. Of the 15 shipped boosted builds heard by Places, eleven recirculate, the three diesels have none, and the supercharged V8 states none. So 0.35, the loudest gain in the table, is not in what the owner hears on any of the turbo ones.

## The three worst shipped builds, to match a car against

From the driver's seat, floored, `1d41b0ad`, MEASURED by VER-G (`ver-g.md`, section 56): the exhaust against everything else heard, LU, by eighths of a pull to 0.97 of the redline. Minus: the exhaust is under.

| | Build | Its exhaust against the rest | By N1, over the whole pull, its airs alone (`main`) |
|---|---|---|---|
| 1 | **Rotary twin,** twin turbos (`rotary-twin-13`) | **-12 to -7: under at every speed** | not split |
| 2 | **1.0 L three-cylinder turbo** (`three-cylinder-10-turbo`) | **-14 to +1** | airs 11 dB(A) over |
| 3 | **2.0 L turbo four** ("Try first") | **-11 to +6** | airs 9 dB(A) over |

- Then the boxer four with unequal headers, -10 to +5, and the kei 660 triple turbo, -9 to +1.
- **The kei is not the worst, as I would have said from the laws.** "Small stands worst" is a tendency, not a rule: the exhaust counts as much as the air.
- **The order is mine,** by how far under and for how much of the pull. "Everything else" holds the cabin's boom and the mechanics too, not the airs alone.
- VER-G ran these five only. The big ones lead their airs in N1's split: the straight six by 4, the hot vee by 2, the flat-plane V8 by 12. The rally five, the two pickups, the 2.0 diesel and the tractor have no split by anyone I found.

## What the owner's choice of 30 Dec froze

**Nothing here.** "Keep the familiar sound and correct the label" was said of the three-pass MUFFLER (`integration-queue.md`, 30 Dec, 09:40). It settles that its two chambers stay packed by default, that the help's "three-pass (quiet)" is reworded, and that
`stock-quiet`, the only build with one, stays within about 2 dB of its sound. It was G's card; I did not name the air. The owner's ruling that does touch this is of 27 Nov: true levels at one fixed staging, so no camera or engine is raised to hide a balance.

## What could be turned, and the cost

**From the seat, floored: the exhaust over the three airs together, as they are and turned down** (WORKED OUT from N1's sources by adding powers; the airs partly add in phase, so N3's own readings stand 1 to 3 dB worse for the engine). In brackets, what it does to the whole sound.

| | `main` | airs −6 | airs −10 | the turbo stack | airs −6 | airs −10 |
|---|---|---|---|---|---|---|
| Try first | −9 | −3 (−3.1) | +1 (−4.1) | −4 | +2 (−2.0) | +6 (−2.5) |
| the three | −11 | −5 (−4.3) | −1 (−6.0) | −9 | −3 (−4.4) | +1 (−6.4) |
| the straight six | +4 | +10 (−1.3) | +14 (−1.6) | +12 | +18 (−0.2) | +22 (−0.3) |
| the hot vee | +2 | +8 (−1.5) | +12 (−1.8) | +8 | +14 (−0.5) | +18 (−0.5) |

(The stack is N1's 183ba04e, not the window's last form.) **In the engine bay** the whistle alone stands 7 to 11 over the exhaust on four of N1's five on `main`; on the stack 0.6 to 8.6.

| Turn | What it moves | What it costs |
|---|---|---|
| **The turbo's strength in Places** (`listen.fm:919`) | the 17 builds that hear a machine by Places, in every camera | takes a supercharger's whine, a purge and anti-lag's bangs with it; breaks the fit to the reference's balance; the car quieter, as above |
| **`kTb`** | those, and every boosted build on the older listener, the trucks among them | the reference listener is held bit for bit by rule: no |
| **The whistle's 0.09** | every build on the machine, on either listener | little in the seat (Try first −0.6 for 6 dB); most in the engine bay, where a person goes to hear it. No figure to aim at |
| **The rush's 0.15** | the same | not measured apart: N1's "inlet" is the pulsing and the rush together, mostly 125 to 250 Hz, so mostly pulsing |
| **The × 0.35 on the intake** | every turbo on either listener | it is the second copy of one pulsing: the cure is to take it out, not to turn it (L's) |
| **A dial** for the turbo's voices, or INTAKE made to reach them | nothing until a person turns it | a new row, or INTAKE meaning more than it says; leaves the shipped balance as it is |
| **The air cleaner on the inlet's way, its rush and whistle too** | every turbo on the machine | a path with a source (below); the car quieter, as the table. By N3's reckoning the exhaust would lead by 6 to 14 floored, but that was with the exhaust's trial that is now withdrawn |

**The cleaner's source is N3's find** (`n3-turbine-loss.md`, section 10): a turbocharged Cummins, 95 dB(A) at an open inlet, 74 to 88 with 17 production cleaners. One 14 litre diesel; none was found for a turbo petrol car. Ours plays the open inlet.

**L's v2 boxes the pulsing alone:** the rush and the whistle stay bare in the bay.

## My lean, for the lead to rule

1. **Do not turn a gain.** There is no figure to turn to, and the complaint has two halves: turned down, the air makes the first half, "much quieter", worse. VER-G heard that hole in numbers: with L's v2 alone Try first falls 8 to 13 LU from 3400 rpm up.
2. **Rule again on L's file, now that G's is gone.** Its reason stands without G's: one pulsing played twice is wrong whatever the exhaust does. Its condition does not. The five builds of VER-G's bar (no eighth of a pull more than 3 LU under today's) want reading on the window as it now is: the stack by itself gives Try first's exhaust 5 dB, which v2 did not have under it when VER-G said NO.
3. **The dial is the one thing that helps the owner at once and decides nothing for them.** It is a question for the owner, not a mend.

**For VER-G, beside your levels:** (a) the rush and the pulsing apart, which nobody has; (b) the small engines first; (c) the seat and the engine bay apart: in the seat it is the pulsing, in the bay the whistle; (d) at the tailpipe the turbo's voices are 9 dB and more under the exhaust, so an "air sound" heard there is the exhaust's own hiss ([g-turbo-hiss.md](g-turbo-hiss.md)). **Which camera the owner sat at is not known, and it decides which of the two they mean. It is worth asking.**
