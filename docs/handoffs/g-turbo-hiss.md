# The turbo's hiss: which maker after the turbine, and why more with a turbo (G, 31 Dec)

**The card (the lead, 11:04),** from the owner: "when I use a turbo, the engine sound is much quieter and overpowered by an air sound". N3 (`n3-turbine-loss.md` section 6): the hiss is made after the turbine. On N4's stack at 3000 rpm the 2 kHz octave is 10 dB under the unblown engine's at the turbine's outlet and 6 dB over it at the tail. Wanted: which maker puts it in, each maker's part by octave, why more with a turbo, and a plain line on whether it is right. Nothing mended. The prediction was written first (`g-predictions-24dec.md`, 11:11).

## 1. How (MEASURED, Linux, scratch only)

- A probe in `tests/sim/core/EngineExplore.cpp` (`[.ghiss]`, not filed): `first.json` as the application opens it, warmed, floored on the engine dyno at 3000 and 6000 rpm, 8 s.
- Then 1 s of the output's left ear (the default camera), by octave, dB on the probe's own scale. The output, not the pipe's wave: what a person hears, the intake and the mechanical voices in it.
- **Unblown** is the same file with `boost.kind` Natural, as N3's. The exhaust is the builder (`exh.model` 1) in all of these.
- **Each maker's part** is the energy the output loses with that maker alone off, one scratch line where the builder takes it (`exhaust.fm`, `b.net.flowK` or `b.net.jetK` set to 0).
  Setting them in `network.fm`'s setup does nothing: `exhaust.fm` writes them over at the build. My first run read so, and was thrown away.
- **Trees:**
  - 1d41b0ad (`sim` 4426ef63);
  - **N4's stack as I rebuilt it: the 11 files of `n4.md` section 40 through `n4-turbo-builds-2`, `sim` 5cba88a8 (N4's sum), content 4fedbeb9.** That is NOT N3's 8ea01827: it has no choices and no trial bake. So its tables are 1d41b0ad's on a new `sim`, and its torque is a little under N3's.
- The makers after the turbine (`network.fm`, READ):
  - **the flow's noise at a branch** (`noiseOf`): `flowK` 0.017 x the branch's loss coefficient x 1/2 rho u^2, u the flow over the branch's area, no cap: its pressure goes as u^2, its power as u^4. It is put in at the collectors' joints, each side's cone, and the muffler's inlet and outlet: the silencer's own flow noise is part of this maker;
  - **the jet at the tail's mouth**: `jetK` 0.005 x un^3 x area, un = (the smoothed flow out / the end's area) x 0.025, **capped at 4** (160 m/s): its power goes as u^6 up to the cap.

## 2. The parts, by octave (dB; the whole, then each maker's part)

**1d41b0ad**

| | 500 | 1 k | 2 k | 4 k | 8 k | torque; speed at the tail |
|---|---|---|---|---|---|---|
| 3000 turbo, whole | -42.9 | -41.1 | **-39.6** | -43.2 | -48.5 | 353 N m; 89 m/s |
| flow noise | -46.4 | -43.5 | -41.7 | -45.6 | -51.6 | |
| tail jet | -49.6 | -46.6 | -46.1 | -48.6 | -52.8 | |
| 3000 unblown, whole | -41.8 | -40.7 | **-40.2** | -43.8 | -48.1 | 168 N m; 78 m/s |
| flow noise | -48.9 | -46.5 | -44.0 | -53.1 | -55.4 | |
| tail jet | -50.9 | -51.1 | -48.0 | -54.3 | -59.6 | |
| 6000 turbo, whole | -39.0 | -35.6 | -31.6 | -32.5 | -36.6 | 287 N m; 156 m/s |
| 6000 unblown, whole | -35.5 | -32.3 | -31.2 | -32.8 | -36.7 | 161 N m; 150 m/s |

**N4's stack (rebuilt as above)**

| | 500 | 1 k | 2 k | 4 k | 8 k | torque; speed at the tail |
|---|---|---|---|---|---|---|
| 3000 turbo, whole | -41.5 | -36.9 | **-33.8** | -35.6 | -40.0 | 335 N m; **132 m/s** |
| flow noise | -47.2 | -40.7 | **-36.2** | -38.3 | -43.4 | |
| tail jet | -44.6 | -40.6 | -38.5 | -40.1 | -43.9 | |
| 3000 unblown, whole | -41.9 | -46.1 | **-41.6** | -44.8 | -48.5 | 156 N m; 75 m/s |
| flow noise | -53.4 | -49.6 | -47.6 | -54.5 | -64.1 | |
| tail jet | -51.9 | -58.1 | -51.6 | -52.5 | none | |
| 6000 turbo, whole | -41.8 | -34.2 | **-28.3** | -27.7 | -30.2 | 285 N m; **220 m/s, past the jet's cap** |
| flow noise | none | -38.4 | **-29.9** | -29.1 | -31.7 | |
| tail jet | -45.8 | -41.9 | -36.0 | -37.5 | -38.0 | |
| 6000 unblown, whole | -28.7 | -35.9 | **-32.9** | -34.4 | -38.3 | 154 N m; 150 m/s |
| flow noise | -49.1 | -40.6 | -36.7 | -38.6 | -42.5 | |
| tail jet | -43.4 | -40.3 | -38.1 | -40.7 | -42.6 | |

("none": that maker off took nothing measurable from the octave.)

**What it shows:**
- **On the stack the hiss is there and is mostly the flow's noise at the joints** (the collectors, the cone and the muffler's inlet and outlet). At 2 kHz, 3000 rpm, the turbo engine is 7.8 dB over the unblown one, N3's 6 at the tail by another road. The flow noise's part is 11.4 dB over the unblown's, the tail jet's 13.1. At 6000 the flow noise is the larger by 6 dB; the jet is held at its cap.
- **On 1d41b0ad there is little such hiss:** turbo against unblown, within 1 dB from 1 to 8 kHz at either speed. There the downpipe was given about two thirds of its gas (HEAT's mean of two houses), and the tail's gas ran 89 m/s for the unblown 78.
- So **N4's stack, by mending the turbine, also brings the hiss in**: the gas now leaves at the speed its mass flow asks.
- **My prediction (the jet the larger part) missed:** at 2 kHz the flow's noise at the joints is the larger on both trees; the jet is 2 to 6 dB under it. "The jet's part 10 dB or more over the unblown's" held on the stack at 3000 (13.1). "The cap not reached at 3000; perhaps at 6000" held: un 3.31 at 3000, 5.49 at 6000.

## 3. Why more with a turbo

- **The pipes are the unblown engine's.** The derived pipe and tail bores (`sim/engine.fm`, `kPipe`: the layout's own scaled by the 0.45th power of the displacement over the layout's) follow the engine's size alone, never its boost. `first.json` states neither bore.
- So the turbo four's mass flow, about twice the unblown four's (335 against 156 N m), runs through the same pipes 1.77 times as fast at the tail (132 against 75 m/s, at 3000). The code's own comment names the mechanism for big engines: "through the layout's 60 mm its gas ran at near half the speed of sound, a hiss".
- **Each maker then follows its law in that speed.** 1.77 times the speed gives the flow noise (power u^4) +9.9 dB and the jet (u^6) +14.9 dB; measured at 2 kHz, +11.4 and +13.1. **Neither law is outside its range at 3000:** no cap binds and the gas is under Mach 0.3 at the tail.
- **At 6000 the turbo's tail gas runs 220 m/s, past the jet's cap (un 4, 160 m/s).** The jet law is held there, so it under-reads rather than over-reads. The flow noise has no cap and keeps its u^4.
- The hot gas after a turbine: the laws take rho and the flow's speed as they are, so a hotter, lighter gas is faster at the same mass flow; nothing in either law refuses it. Whether a law was fitted over such gas: not known to me.

## 4. The plain line

**The hiss is not a law run wild: it is the flow's noise and the jet, each by its law, made loud because a turbo engine's doubled gas is pushed through pipes sized for the engine unblown.** The 1.77 times faster gas at the tail is what makes it. Neither law is outside its range at 3000 rpm; at 6000 the jet's is (held at its cap).

Whether the hiss is right for that flow by a source, I cannot say from here:
- **Exponents, my recollection, not checked on this page:** in-duct flow noise from a constriction goes as about u^4 below the duct's cut-on (Nelson and Morfey), a free jet as u^8 (Lighthill). By those, the laws' exponents are not too steep.
- **Against the one measured pair** (N3: unblown and turbo truck diesels, 5 to 6.5 dB LESS from 2 to 8 kHz with the turbo), the simulator goes the other way.
- **The likeliest reason, my reading, not measured:** a real turbo engine has pipes sized for its flow, so its tail gas runs no faster than the unblown engine's. Here it runs 1.77 times as fast.

So the question for a mend is the derived pipes' law, which leaves boost out (`sim/engine.fm`, not `sim/exhaust`), more than the makers' laws. Not mended, not tried.

*Not run:* N3's own tree 8ea01827; the other turbo builds; the cameras other than the default; pipes sized for the turbo's flow (a test of the reading above).
