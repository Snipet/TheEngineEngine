# The mechanical voices (package M)

*`sim/sound/` (`Extras` and `Voices`), `sim/spec/voices.fm` (`spec.voices`), tests in `tests/sim/sound/`
(`tee-tests-sound`, ctest `sound.*`).*

`spec.voices.model` 0 (the default) is the reference's engine bay, bit for bit (the null test). With 1, `Extras`
runs `Voices`: eight voices, each driven by what the model does, none a recording or a loop. Each voice is its own
module with its own noise stream, so switching one never moves another's samples (the integrated tests rely on it:
a run with a voice less one without is that voice alone). Inputs come every 16 samples through
`Extras::control16` (called last in `Engine::control16`); events (valves landing, injectors) through the clicks.

## Shared machinery (`osc.fm`)

Every tone is the teeth or blades of a shaft: each shaft keeps a phase in turns; a mesh of z teeth is z times it,
wrapped, so its tones stay locked to the shaft and a speed change never clicks. Sines from a 1024-point table with
linear interpolation (error < 5e-6). Levels are set every 16 samples and ramp over the next 16 (`Glide`): no voice
steps on or off (test `clicks`). A level of -60 dB is off and costs nothing.

## The voices

| Voice | Module | Physics, numbers (source) | Driven by | Output (place) |
|---|---|---|---|---|
| Gear whine | `gears.fm` | Transmission error at the mesh frequency and two harmonics; amplitude k min(fm/1 kHz, 4)(0.12 + load) (Smith, *Gear Noise and Vibration*, 2003: profile error a few um, bending ~10 um at full load). Countershaft box: constant mesh 19 into 19 x 1.55; each pair's teeth sum to 48 (one centre distance); a direct gear (ratio within 2 % of 1) loads no mesh. Straight cut +12 dB and harmonics 0.6/0.35 against helical's 0.3/0.1 (Smith ch. 4; Houser: 8-15 dB). Eccentricity: 12 % AM by each shaft (sidebands). Reverse: straight-cut idler, 13 teeth. | gear, input speed, gearbox ratio, torque / peak, clutch | `vo.gearbox` (gearbox) |
| Final drive | `gears.fm` | Pinion `pinion` teeth or 41 / ratio (>= 7), ring ratio x pinion; helical-like harmonics; load = torque x gearbox ratio / 3 | propshaft speed | `vo.axle` (differential) |
| Neutral rattle | `gears.fm` | Three loose gears within their backlash (4, 5.5, 7 mrad; dog box x2), pulled to the layshaft by oil drag (20, 35, 50 /s), striking at +-b, restitution 0.3 (impact model after Singh, Xie and Comparin 1989); strikes ring the case at 1.9/3.3/5.2 kHz. Dog box 1, manual 0.25, dual clutch 0.5, automatic and CVT 0. | the crank's own speed each sample (its firing ripple) | `vo.gearbox` |
| Accessory belt | `drives.fm` | Alternator 2.8x crank, 6 pole pairs x 6 diodes = 36 a turn (100.8 per crank turn); water pump 1.2x, 6 vanes; steering pump 1.1x, 10 vanes; belt rib hiss near 3 kHz ~ speed^2 (Bosch Automotive Handbook) | crank | `vo.front` (front of engine) |
| Cam drive | `drives.fm` | Chain: the reference's 21-tooth whine, untouched. Toothed belt: 21 a turn, half the chain's level. Gears: 30-tooth straight-cut spur, AM once a cam turn, load 0.5. | crank | `vo.front` |
| Supercharger drive | `drives.fm` | Belt: hiss ~ speed^2 (0.3 + 0.7 boost share). Gears: 40-tooth spur, load = boost share. Only with `asp` 4. | crank, boost | `vo.front` |
| Cooling fan | `fan.fm` | Viscous: 1.1x crank, slip 25 % cold to 90 % locked over the 15 K below `fanOn`, fluid time constant 4 s. Electric: on at `fanOn`, off 5 K lower, 40 turns/s, up in 0.35 s, coasts in 1.2 s. Rushing air with a tone inside it: broadband ~ tip speed^2.75 in amplitude (sound power ~ U^5.5), band at 2x BPF, falling above 8x; blade passing + harmonic from unevenly spaced blades (SAE 2008-01-0569), spread over the shaft orders beside them, every line 10 dB under the rush in its third octave; tip speed at 0.4 m. | coolant (K), crank, key | `vo.front` |
| Fuel pump | `fuel.fm` | In-tank turbine pump on a DC motor, 110 turns/s free less 15 under pressure (time constant 0.25 s); 41 vanes, 8 commutator segments, once a turn. Prime `prime` s (2) at key-on, then on while the crank turns (Bosch, *Gasoline-engine management*). | ignition, state, crank | `vo.tank` (tank, rear) |
| Direct injectors | `fuel.fm` | Gasoline DI only: a sharp tick at the injector's opening and 1.5 ms later its closing (4.5, 8.2 kHz rings, Q 20-25), and the cam's high-pressure pump (the reference's `pres`) at 0.5; port injection: no HP pump, the reference's soft click. A diesel keeps the reference's. | the cylinders' exhaust closing (the reference's injector event) | `vo.head` (head) |
| Lifters | `valvegear.fm` | Solid: the lash's tap at every valve, strength x lash / 0.25 mm, ringing 4.8 and 7.5 kHz; at intake closing a tap 240 crank degrees later (exhaust opening), at exhaust closing one 1.4x (intake opening merged). Hydraulic: nothing added. | valve events, crank degrees | `vo.head` |
| Valve float | `valvegear.fm` | Card E's `vt.clatter` (0-1): two bounces 0.6 and 1.3 ms after each landing at 0.6 and 0.3 x clatter (card E also makes the landing 1 + 2 clatter harder). | `vt.clatter` | the head's ring (Extras' `vres`) |
| Wastegate | `gate.fm` | Internal flap: knocked each firing by 4 g(1-g) x exhaust flow share, ringing 2.7/4.1 kHz (EA888's known rattle; judgement). External to the air: jet noise ~ gate flow, 1.2 kHz band + low part, pulsed with firings. | gate opening (reference: open as boost reaches its most), exhaust flow, firing rate | `vo.gateOut` (turbo) |
| Starter | `starter.fm` | Pinion 10 on ring 130 (13:1); direct drive armature 13x crank, reduction 3.6 more (47x); pinion mesh, commutator 20 segments, planetary sun 12; housing at 420 Hz (1.2 kW / P)^(1/3); level ~ sqrt(P); P by size 1.2 kW sqrt(V / 2 L), 0.8-3 kW, diesel x1.6. Solenoid knock (180 Hz, 1.1 kHz), pinion strike 3 ms later (2.6 kHz); run-down 0.25 s after the key. | ECU's starterOn, crank | `vo.starter`, replaces Extras' `starter` |
| Chain (motorcycle) | `bike.fm` | Roller chain's chordal action and roller impacts at front sprocket teeth x its turns, gear-mesh level law k min(f/1 kHz, 4)(0.15 + load), straight-cut harmonics, 12 % once a sprocket turn (Binder, *Roller chain drives*) | card B2's `Car::sprocketSpeed()`, `spec.car.frontSprocket`, torque | `vo.chain` (rear sprocket, swingarm) |
| Lash clunk (motorcycle) | `bike.fm` | The drive's play closing on and off the throttle: its closing speed / 3 rad/s rings 140 Hz (swingarm, frame), 650 Hz (sprocket), 2.1 kHz (links) | card B2's `Car::lashStrike()` each sample | `vo.chain` |
| Dry clutch rattle (motorcycle) | `bike.fm` | Two plates in the basket's slots (6, 9 mrad of play, drag 15, 25 /s) driven by the basket (crank / primary ratio), as the gearbox's rattle; quiet under load (gone by a third of the most), with the lever pulled, or wet | crank each sample, `spec.car.clutchDry`, `primaryRatio`, lever (1 - clutch) | `vo.clutch` (clutch cover) |

`vo.all` (every voice but the starter: gearbox, axle, front, head, tank, gateOut, chain, clutch) is added to `Extras::mech`, so today's mix hears them until card L places
each output.

## The intake's voice with card E's induction

With `spec.intake.model` 1 (whatever `spec.voices.model`), `Extras::tick` takes card E's own radiated sound
(`intk.sound`: its air box's snorkel, or individual throttle bodies' trumpets) in place of the reference's box
filter; the throttle's hiss is added as before. `ex.mouth` is the intake's mouth alone, for the listener to place.
Test `intake:` (the default four at 4000 rpm wide open on the dyno): ITBs over a plenum's snorkel +31.7 dB in
`ex.mouth`, as card E's own measure; in the mix, through the listener's compressor and soft ceiling at -24 dB,
+18.2 dB at the firing's first six harmonics.

## Measured

- Lines: every voice's line within 0.5 % of its computed frequency (standalone, all six gears at 150/300/520 rad/s;
  in the engine: the alternator at 100.8 x crank on the bench, the constant mesh at 19 x crank in third, both found
  at the computed frequency). Straight cut over helical 12.0 dB.
- Monotonic: whine with load and speed; fan with coolant and revs; cam gears with revs; supercharger drive and gate
  dump with boost and flow; lash tick with lash; starter with power.
- Silence when the cause is absent: no gearbox on the bench (the whole program's output identical to the bit with
  the whine on or off); final drive at rest; rattle with the clutch out, in gear, a smooth crank, an automatic; no
  turbo, no gate; fan below its temperature or with the key off; pump with the key off after its prime.
- Clicks: each voice's largest step while coming in and going out at most its steady one (x1.05).
- Soak: ten minutes of random inputs, every voice on: finite, peak < 1.
- Level in the mix (V8, drive-car, view Engine, 1 s windows): the reference engine bay 0.0016-0.0028 rms of a mix
  of 0.08-0.23; the voices (all but pump and starter) 0.0002-0.0015, 6 to 18 dB under the reference's bay. In the
  exhaust view both are some 80 dB under the mix: where they are heard from is card L's.
- Cost (`tee-bench --engine`, 5 runs, everything on: gear cam drive, solid lifters, direct injection, fan running):
  V8 drive-car 1.092 against 1.021 off, free-revs 1.087 against 1.027: about 0.06-0.07 R (budget 0.08). Profile:
  GearVoice 46 ns, DriveVoice 38, FanVoice 28, StarterVoice 16, FuelVoice 14, the rest under 5 a sample.

Bike (`bike:`): chain line at the computed frequency for 14/16/18 teeth at 60/150 rad/s; louder with load; none
without a bike; the clunk grows with the closing's speed (4.5 rad/s over twice 1.9's peak); the dry clutch rattles at
idle with the lever out and is silent pulled, under half load, or wet. In the engine (bike-naked-twin): the chain's line
found at 257.2 Hz against 257.5 from `tel.car.sprocketSpeed`; four lash closings heard on and off the throttle. A
bike's own gearbox (card B2's `Car::bikeGearboxInput()`, `bikeGearboxRatio()`, `gearNow()`) feeds the gear whine as a
sequential (straight-cut) box; its chain is its final drive, so the final drive's whine gets no speed: the constant
mesh at 19 x crank / primary found at 792.0 Hz against 796.8.

## Levels at idle

The owner's 21:32 report: first.json (a 2.0 litre turbo four, direct injection, an electric fan) through card L's
Places listener (camera Side) carried a high hum. Measured (p-idle-warm, 8 to 14 s, each voice set to -60 dB in
turn): the 3895 Hz line was the fuel pump's impeller (41 vanes x 95 turns/s), 760 Hz its commutator (8 x 95), 280 and
560 Hz the electric fan's blade passing (7 x 40) and its harmonic. The fan ran because a warm idle holds the coolant
at 368 K, which was `fanOn`'s default: a few hundredths of a kelvin either side of the hold decided whether the fan
came in. `fanOn` is now 373 K (100 C) by default, off 5 K below (a thermo switch's two contacts; cited, card P: the Mahle
Behr 0065453924 switch, on 100 C, off 95 C; BMW's 95 / 90, VW's and Audi's two-stage switches 11 K apart;
docs/measurements/2026-11-25-0032-judgement-sources.md): the warm hold sits
at the off point, 5 K under the on, so every warm render has the fan off unless its coolant climbs past 373 K by
itself (a long pull) or the build sets `fanOn` lower.

Who carries what (the lead's ruling, 21:47): package M sets each voice's level at its source,
stated against the exhaust's through the reference's listener (`spec.sound.model` 0, which has no places and no
distance); card L carries everything from the scene's inputs to the ear. Neither trims one voice to make up for the
other's path.

Each voice alone, less the same run with every voice silent (an exact cancellation), in dB against that silent run's
mix (the exhaust's above all). first.json, cold idle 3.5 to 5.5 s, the fan switched at 300 K with the air at 301 K so it
runs; test `engine: levels at idle`:

| Voice | dB(A) | 250 Hz | 500 | 1 k | 2 k | 4 k | 8 k | Bound (judgement) |
|---|---|---|---|---|---|---|---|---|
| Fuel pump | -49.5 | -112 | -108 | -40.1 | -99 | -28.2 | -80 | A record only: its bound is through Places, where the tank's wall is (below) |
| Electric fan | -23.3 | -21.8 | -12.9 | -15.6 | -14.9 | -17.4 | -25.4 | 15 to 35 dB(A) under, 12 under at 4 and 8 kHz: a fan is heard in front of an idling car, its broadband falling above its peak |
| Direct injectors | -34.3 | -90 | -61 | -53 | -40.1 | -14.2 | -11.0 | 25 to 45 dB(A) under, within 25 dB at 4 kHz: the tick heard beside a DI engine |
| Accessory belt | -60.3 | -101 | -78 | -70 | -46.4 | -50.7 | -46.9 | 45 dB(A) under |

What changed for it: the pump 30 dB down (before: -30 dB(A), -8.2 in the 4 kHz octave; 20 dB for the report, 10 more by
the lead's ruling of 22:19, not scaled by the engine's size); the fan's broadband now falls
18 dB an octave above twice its band (before: -3.4 in the 8 kHz octave). The fan's 280 Hz line is as it was.

The pump's level, 24 November (the owner's words are why it is where it is: do not raise it again from a spectrum
alone; a change goes through the owner's ears). Against the voices-off mix through the reference's listener, first.json
at idle:

| | Gain in `fuel.fm` | dB(A) | 4 kHz octave | Why |
|---|---|---|---|---|
| As shipped to the owner | 0.0035 | -30 | -8.2 | Judgement: "heard through the floor, about the chain's at idle" |
| -20 dB (57bd971a) | 0.00035 | -49.2 | -29.7 | The owner (21:32): "a high pitched hum that almost sounds like the turbo at idle, but far too loud" |
| -30 dB (1a3812e6), before the wall | 0.00011 | -59.9 | -37.4 | The lead's ruling (22:19): the owner's "far too loud"; an in-tank pump under a running engine is at most barely heard outside the car; 1.6 to 3.4 dB of margin on the small engines' hum row was one camera from red. Not scaled by the engine's size |

| The tank's wall (L's f6bf38ec) | - | - | - | Places radiated the in-tank pump as in open air under the car: 5 mm of HDPE by the mass law (Bies and Hansen) takes 27 dB at 760 Hz, 38 at 3.9 kHz, in the path |
| -20 dB (the lead's 22:46) | 0.00035 | -49.5 (a record only) | -28.2 | 20 of the 30 given back for the wall, on the masking criterion: through Places every line at least 10 dB under the engine's third octave about it (judgement: a tone is masked by the noise in its own critical band), cold and warm, at Tailpipe, Rear, Side and Driver |

Measured at -20 dB, first.json, the pump's energy against the engine's in the third octave about each line (dB;
warm through tee-render's warm hold, cold through the same scenario without it, 8 to 14 s); and the prime (key on,
no start, 0.3 to 1.9 s, rms) over the same key-on with the pump silent:

| Camera | 95 Hz warm / cold | 760 Hz | 3895 Hz | Prime over the silence, warm / cold |
|---|---|---|---|---|
| Tailpipe | -47.9 / -45.6 | -22.9 / -26.7 | -24.6 / -27.1 | +19.0 / +1.7 |
| Rear | -48.2 / -44.5 | -11.2 / -15.3 | -20.5 / -23.0 | +16.2 / +1.0 |
| Side | -43.8 / -40.1 | -15.7 / -19.2 | -41.5 / -43.2 | +14.2 / +0.8 |
| Driver | -43.1 / -40.3 | -19.1 / -21.3 | -37.6 / -38.8 | +14.1 / +0.7 |

The cold key-on's "silence" is not silent: with the engine standing, the pipes' gas settles from the simulator's 300 K
start to the build's air (first.json's 288 K), some 21 dB over a warm key-on's floor; heard only because voices.model 1
renders from the key. Reported to the lead and card D (22:50); card D's f6a8b88d makes a standing engine take the
build's air at once (the pipes' port at 288.15 K from the first block), but most of it is left (22:59, first.json at
288 K through Side: a transient from the reset peaking at -49 dBFS near 0.1 s, then a steady -83; neither at 300 K).
Card D traced the rest (23:03): the boost machine's volumes and intercooler core (card N2's) start at 300 K and feed
the intake each sample; with `boost.model` 0 nothing is left above -121 dBFS. The cure, its stores starting at the
build's air at a configure at rest, is N2's. It buries a cold prime until it is cured. (Times here are this session's clock at receipt; the lead's
messages of 22:41 and 22:46 carried estimates up to 24 minutes fast.)

The diesel clatter (the reference's, `extras.fm`'s setClatter / clatterClick, kicked at each burn's start) is untouched
here. Under `fuel.model` 1 when the burn starts moves from cycle to cycle (card D2's 4c253094, in card H's
`combustion.fm`: sigma = 0.172 x the ignition delay, 0.64 degrees at a warm idle; recalled, not cited), and the kick
with it, so its panel modes no longer ring as sharp firing harmonics. Owner of that spread: card D2.

The prime keeps the same level as the pump's hum (the lead, 22:27: a louder prime would be a judgement on a judgement;
it is heard at key-on because nothing else sounds, and from the cabin, which is the listener's business).

The same voices through Places, camera Side (first.json's own listener), measured the same way: the pump -11.7 dB(A)
before the 20 dB, the fan +3.9, the belt -40.4, that is 23 to 35 dB higher against the exhaust than at the source,
with the silent mix itself 15 dB(A) lower than through the reference's. That part is the path's (card L's).

The prime at key-on (first.json, warm, the key on and no start, 0.3 to 1.9 s, rms): through the reference's listener
-105.6 dBFS against -106.3 without the pump (the listener's own floor), some 80 dB under the idle's mix (-25.8):
heard only with the volume far up. Through Places Side -68.4 dBFS against -81.5 without it, 42 dB under the idle's
mix (-26.1): the one sound at key-on there. At idle the pump is -80.6 dBFS through Places Side, 54 dB under the mix.

What a person should compare by ear (the owner's ears are the only measurement these levels will have), each through
the reference's listener (`sound.model` Reference), at a warm idle, with `voices.level` 0, one voice's slider moved:
1. The pump: key on without starting (its 2 s prime, alone), then idling. Beside a real car at idle, is an in-tank
   pump heard at all? If the prime is heard but the idle's whine is not, the level is about right.
2. The fan (`fanOn` 300 to force it on): does it sound like an electric radiator fan in front of an idling car,
   plainly heard but under the exhaust, a hum at 280 Hz with a soft rush, no hiss above it?
3. The direct injectors' tick against `injection` Port: beside a direct-injection engine at idle, is the ticking as
   clear as this, clearer, or less?
4. The belt (`belt` +12 against 0): is the alternator's whine at idle heard at all on a real car?
Each answer moves one number in the table above, at the source; whether the same holds at camera Side is a question for
card L's path.

## The fan's tone (25 Nov)

The owner's hum came back whenever the fan ran: at even blade spacing and its old level the blade pass (7 x 40 =
280 Hz) and twice it stood 7.6 to 21.7 dB over everything else in their third octaves at the cameras (12:4x, tip
ce169231, forced on). The lead's ruling: a cooling fan is heard as rushing air with a tone inside it; every one of its
tones at least 10 dB under the fan's own rush in its third octave, at Tailpipe, Rear, Side and Driver, when it runs.

What changed (`fan.fm`):
- **Uneven blade spacing.** Blade i of B sits at (i + d_i) / B of a turn, d_i = 0.25 sin(2 pi i / B) of a pitch; the
  tone is the sum over shaft orders of the blades' pulses (`makeLines`), so the blade pass's energy spreads to the
  orders beside it. Cooling fans are made this way: SAE 2008-01-0569 (Lee and Nam, "Development of Low-Noise Cooling
  Fan Using Uneven Fan Blade Spacing"); a sinusoidal modulation of the spacing is reported to take 8 dB off a 22-blade
  fan's fundamental (cited at second hand in Int. J. Acoustics and Vibration 29 (2024), not checked at its source).
  The modulation here (0.25 of a pitch, once round) is **judgement**: by its own geometry it takes the blade pass
  down 6.5 dB (J0(pi / 2)) and puts the rest at the orders either side. What would replace it: a measured spectrum of
  a production electric cooling fan, or the SAE paper's own blade angles and figures.
- **The tone against the rush, judgement** set to the ruling: the tone's amplitude 0.0001 at a 40 m/s tip (was
  0.004), the rush's band at twice the blade pass (was four times). The rush's level is as it was.

Measured (first.json, warm idle with the fan forced on, `fanOn` 300 K, 8 to 14 s, through Places):

| Camera | Fan alone: worst line, 280 Hz third | 560 Hz third | Whole mix, 280 Hz tone ratio, fan on / muted (before: on) | 560 Hz (before: on) | The fan's sum, dBFS (before) |
|---|---|---|---|---|---|
| Tailpipe | -12.6 | -11.1 * | -23.6 / -27.6 (+7.6) | -15.0 / -21.0 (+8.0) | -76.6 (-66.2) |
| Rear | -12.6 | -11.5 * | -21.9 / -27.6 (+10.4) | -15.5 / -19.8 (+7.4) | -72.9 (-62.9) |
| Side | -12.6 | -9.2 * | -14.4 / -28.2 (+21.7) | -14.4 / -21.3 (+9.2) | -57.4 (-50.5) |
| Driver | -12.7 | -10.7 * | -15.5 / -27.7 (+18.9) | -14.3 / -19.7 (+9.5) | -61.8 (-52.3) |

(*) The 560 Hz third's worst line in the engine renders is 600 Hz, 24 x the firing rate: with the fan's tone switched
off altogether it reads the same (-9.3 at Side), so it is the engine's (the fan's air changes the engine's heat, and so
a little of its sound), not the fan's. The fan alone, in the rig (no engine, no path; the path is smooth within a
third octave, the same within 0.2 dB at the four cameras): 280 Hz -13.3, 520 -14.3, 560 -16.7, 600 -14.5 dB
(test `fan: an electric fan running`, bound -10; at even spacing and the old level it reads +13.6 at 280 and +10.1 at
560 and fails). The fan is some 7 to 10 dB quieter in all, the tone having been most of it. The 2.30 kHz line in
these renders is the engine's fixed resonance (25 Nov, not a voice), and is not the fan's.

Cost (`tee-bench --profile --engine`, first.json with the fan forced on, 10 s): FanVoice 32 ns a sample before, 71
after (the shaft's orders by rotation from the lowest one kept, four table reads a sample), some +0.025 R while the
fan runs and nothing while it is off. On the same machine `tee-bench --engine` on free-revs read voices.model 1
against 0 on first.json at 0.24 R (3054 against 2722 ns a sample): far over the voices' 0.08 R and not this change's;
not yet profiled (25 Nov, open).

## On the overrun (10 Dec)

The lead's question with P's pops finding (docs/handoffs/p-pops-overrun.md): with the burned bangs gone, what are the
voices on an overrun? p-free-rev warm (the limiter 5 to 9 s, then the lift), the default camera, each voice alone (the
others and the starter at -60 dB) less every voice silent, A-weighted against that silent run's mix (the exhaust's):

| Build, window | rpm | All voices | Each |
|---|---|---|---|
| first.json, on the limiter | 6749 | -52.1 | rattle -59, gate -54, injectors -68, belt -69, pump -84 |
| first.json, overrun high | 6053 | -53.6 | rattle -54, injectors -63, belt -66, pump -78 |
| first.json, overrun mid | 4619 | -59.0 | rattle -60, injectors -66, belt -72, pump -80 |
| first.json, overrun low | 3329 | -54.4 | rattle -56, injectors -61, belt -72, pump -73 |
| diesel-v8-truck, governed | 2007 | -84.7 | fan -86, belt -93, pump -94 |
| diesel-v8-truck, overrun | 1795 to 891 | -78.9 to -84.4 | pump -80 to -91, fan -85 to -96, belt -88 to -93 |

The exhaust itself on first.json falls from 59.2 dB(A) on the limiter to 36.9 to 47.8 on the overrun while its rms
in dBFS stays put (-28.5 to -30.9): what is left is low. The voices sit 53 to 84 dB(A) under it: they neither make the
overrun nor hide it, and with them or without, the overrun sounds as the exhaust makes it. Of the twelve shipped builds
without them (voices.model 0), nothing of this applies. My prediction before the measure was wrong in size (the belt
some 30 dB under; it is 66 to 72), right in kind. The measure found one fault: the direct injectors went on ticking
through the fuel cut (-61 to -66 dB(A) at the default camera, a part of the highs at Side): the patch
docs/handoffs/patches/m-di-fuelcut.patch.

## Judgement

Every level (the idle bounds above included); the constant ratio 1.55 and the 48-tooth sum; the 12 % eccentricity; the rattle's backlash, drag and
case modes; the resonances of injectors, lifters, gate housing, starter; the 240-degree tap timing; the fan's
clutch curve and band, its blades' spacing (0.25 of a pitch) and its tone against its rush; the pump's speeds and vane count; the gate's chatter law.

## Not done

- A spider-gear voice (the differential's own gears, cornering) waits for steering.
- Done since the first handoff: the key-on prime (card D renders from the ignition's rise; test `engine: the fuel
  pump's prime`), card F's gate (`telGate`, `spec.boost.gate`; test `engine: card F's wastegate`), the intake's own
  sound (`intake:`), the motorcycle's voices and gearbox (`bike:`, `engine: a naked twin's`, `engine: a bike's`).
