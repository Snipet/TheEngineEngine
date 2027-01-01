# A build opened after another: what is left of the one before (HEAT's card, the lead's of 31 Dec 06:21 and 06:23; behind form A)

## 1. The question, and the prediction (31 Dec, 08:24 UTC, before the run)

**What a person meets:** build B opened over build A against B opened fresh. All 305 shipped builds, on form A and G's `g-stated-lengths-v4` (so the cylinders and the stated pipes are the build's own already).

**Ten runs a build:** fresh; fresh at another moment (the scale: how far one engine is from itself); after each of four builds A that were open and never started; after each of the same four that ran 3 s and stood 3. A: a single, the 2.0 diesel, the hot vee, `first`. The heat is written warm as the application writes it at a start, in every run; the noise set to one place after B is in. Then: start, idle, floored at half the redline; the torque's mean over 2 s, the levels by octave at idle and floored, a hash of the sound.

**Predicted:**
- after an A that never ran: a third to two thirds of the builds apart by the hash; none by more in torque or level than the same engine's own two moments, but for a handful;
- after an A that ran: nearly all apart by the hash (the crank stands elsewhere, the pipes and the turbo hold A's gas); by ear and torque the same as above, with some turbo builds more: a turbo near its threshold may settle on another side;
- the VR6's 4 N m found again, and it no larger than its two moments.

## 2. What a person meets (31 Dec, 09:12 UTC): almost nothing in torque or sound; one engine that will not start, for another reason

**All 305 builds, ten runs each.** 298 run and pull; the seven others are findings and the utility two-stroke, which by this script do not. The size of the difference from the fresh open, over 298 builds and four earlier ones:

| | the same engine at another moment (the scale) | after a build never started | after a build that ran 3 s and stood 3 |
|---|---|---|---|
| torque at half the redline, floored: middle; 90 %; 99 % | 0.07; 0.22; 0.45 % | **0.06; 0.20; 0.42 %** | 0.10; 0.27; 1.27 % |
| level floored, dB(A) | 0.07; 0.20; 0.39 | **0.05; 0.29; 0.55** | 0.10; 0.32; 0.54 |
| level at idle, dB(A) | 0.05; 0.19; 1.18 | **0.07; 0.57; 0.95** | 0.20; 0.63; 1.79 |
| idle, rpm | 6; 21; 159 | 2; 16; 48 | 9; 48; 454 |

- **After a build that never ran: 253 of 305 are apart to the bit after at least one of the four, and by no more than the engine is from itself.** 52 are the fresh open's own bits after all four; 103 more come out one and the same whichever build was before, only not the fresh open's. The largest torque 1.4 % (a finding, X-024); nothing over 0.6 dB floored but `exhausts/dual-x-resonated-valved`, +1.0.
- **After a build that ran: 302 of 305 apart** (heat, gas and the crank's stand are the last engine's). A middle of 0.1 %; the most is twins and thumpers after the diesel, up to +2.4 %, some 9 s after the start.
- The largest idle figures are engines that hunt by themselves: `cams/hot-street`, `cams/race`, the four-rotor. Their own two moments are as far apart.
- **The predictions:** a third to two thirds apart after one never run: MISSED, more (212 to 229 a build before, 253 in all). By size no more than its own moments: met. Nearly all apart after one that ran: met. The VR6 was not singled out by either measure: met.

**Two things met on the way, neither of them this slip:**
1. **THE KART TWO-STROKE CAN BE LEFT DEAD WITH THE KEY ON.** One early firing kicks it past 550 rpm for an instant (28 ms after the key), the ECU takes that for running and drops the starter; it stands at 0 rpm "running", and a second turn of the key does not crank it: only off and on again. It happened after three of the four builds, and to a kart opened FRESH on its second start too. `sim/ecu/ecu.fm:341`: running is one look at the speed. *For the idle's owner.*
2. **A stopped engine's redline is stale** on 29 tunes (`parts/tunes/`, on the default V8's dials): opened fresh the dash would say 6500 until the key is turned, whatever limiter the tune states (the V12's 8900). Running, it is right at once. Read from `ecu.redRpm`; the dash itself not looked at. My own probe tripped on it: its first table held those 29 at other speeds, and is thrown away.

## 3. The cure, a proposal: no line of the simulator

The slip is state no `configure()` puts back, in a dozen units: finding each line is long, and each is a chance to move a fresh hash. **Two places decide the road instead:**

- **The bake and TUNE's curve (`host/src/Predict.cpp:142` on):** it writes the build, then starts the program up. Let it start the program up on its defaults and THEN write the build, the application's own order. **It is then the app's engine by construction, all 44 of G's too.** It wants the bake that form A wants anyway: so with form A or never.
- **The application, a build opened over a stopped engine:** a new instance, as a device's change already makes. Then "opened after" IS "opened fresh". Its price: the last engine's heat goes, and that is what a person would expect of another engine. Over a RUNNING engine nothing changes.

Not tried yet, either. The first is mine if the lead says so (`host/`, a few lines); the second is the application's.

## 4. CORRECTED (31 Dec, 09:21 UTC): the application comes in by BOTH roads itself

I wrote, and it was passed on, that the application always writes a build over the default, and that the bake had measured "an engine the app never plays". **By reading, that is not so.** `SimHost::prepare` makes a new instance and starts it up on the build in place (`makeLive`, `host/src/SimHost.cpp:328` to `:346`), and it is called whenever the audio device starts. So:

| | the road |
|---|---|
| **the build the application is launched with** (`loadEngine` writes it, then the device starts) | started up ON the build: the predictor's old road |
| the same after the device or its rate is changed, after a fault's restart, after a quality change | the same |
| a build opened from the library while the sound is on | written over: the census's road, "fresh open" on these pages |

**So today a person has two engines of one build,** by whether it was there at the launch or opened after: on 111 of 305 other cylinders (measured as the host's case of heat-same-engine has it: `first` -0.42 % against -2.28). **Form A makes the cylinders one on every road.** What is left between the roads is section 2's: no more than an engine's own scatter.

**One road for all needs one more place:** `makeLive` starting up on the defaults and then laying the Spec in, as `startAtBuild` now does for the predictor. *Asked of the lead; not written.*

## 5. The predictor's road: written, tried (31 Dec, 09:21 UTC)

`startAtBuild()` (`host/src/Predict.cpp`, `tee/Predict.h`), the predictor's own start: the defaults, `init`, then the build and every section's rev. By the lead's word of 09:13.
- **305 of 305 shipped builds: started at and opened over give the same sound to the bit,** 3.5 s, idling and floored. G's 44 among them.
- The case (`tests/host/StartAtBuildTest.cpp`, 24 s): seven builds, one of each kind; with the old order five are red.
- **FILED (31 Dec, 09:44 UTC): `patches/heat-predict-start.patch`,** sha256 `9ca729a74745a359fa331c036239381fed2b063d442e319bff26dc9809951f11`, over form A (applies over d43d7721 and over my refile's commits). Reader: VER-S.
- **The whole default tier, on form A as it will be refiled and this (tree c637e73d): 1104 passed, 2 failed, 0 skipped of 1106:** `ui.build` and `host.sim.bakes`, stale keys and nothing else (`EngineTest.cpp:642` happens to pass here: C's coin, not a cure).
- **What the bake then reads: its scatter.** The knock table of seven archetypes, one bake each, degrees:

| | today to form A: cells moved of 64; the most | form A to this | today to this |
|---|---|---|---|
| turbo four | 35; 3.43 | 35; 2.91 | 29; 3.33 |
| twin-turbo six | 31; 1.03 | 31; 1.64 | 31; 2.56 |
| V12 | 17; 1.20 | 17; 3.80 | 17; 3.39 |
| economy four | 18; 0.77 | 18; 0.39 | 18; 0.79 |
| three | 32; 0.40 | 32; 0.31 | 32; 0.43 |
| high-revving six | 8; 0.31 | 8; 0.51 | 8; 0.49 |
| flat-plane 4.5, an eight | 0 | 0 | 0 |

  None of these seven is among G's 44: with the noise paired the two roads are one engine there, and unpaired they stand at other moments of it. The same knock-limited cells move whatever is changed, and by as much; the turbo four's by nothing at all is 3.8 (VER-S). So no cell of these is moved by the change of road that can be told. The cam maps not run, nor the other 24 archetypes.

## 6. The application's one road: FILED, `heat-one-road-v2.patch` (section 7)

`SimHost::makeLive`, and the swap of a quality change: up on the defaults, then the Spec laid in. By the lead's word of 09:23. `tests/host/OneRoadTest.cpp`: eight builds, launched with, after a device change and opened from the library: **0 samples apart; five of the eight apart with the host as it was.** Through `SimHost`, which is what the application runs.

**FILED (31 Dec, 13:59 UTC): `patches/heat-one-road.patch`,** sha256 `27a18ce84fa0125eca350c65e681df42b2246ca4c86288972cd79752a4bb9bfa`, over form A and `heat-predict-start`; tree b0918dc0. C reads as `host`'s owner, VER-S as form A's reader; IE-C then reads its 252 sounds on it.
- **The default tier, on that tree: 1104 passed, 2 failed, 0 skipped of 1106:** `ui.build` and `host.sim.bakes`, stale keys.
- **The nights, on that tree: 231 passed, 25 failed, 14 skipped of 270: form A's own 25, and all 56 lines of failure the same word for word.** (1d41b0ad: 233, 23, 14. The reds are its own combo rows and form A's two turbo-six flips: `k-soak-1d41b0ad.md`, `heat-same-engine.md`.)
- **What moves:** no pinned figure, by day or by night. Launched with, 122 of 305 builds move to what the library gives: torque 0.78 % at the most (nine in ten under 0.20), floored 0.44 dB. The application itself (`tee-headless`), launch against opening, three builds, 312,000 samples each: 0 apart.
- **The hot reload is untouched** (`carry`): its cases are `ReplayReloadTest.cpp:76` and `:130`; a quality change's heat, `EngineTest.cpp:259` and `:2158`.
- **The time, `SimHost::prepare` (the launch's instance, a device's change), 40 of each on a busy machine, twice, four builds, ms:** the middle 1.30 to 1.51 before, 1.36 to 1.69 after: no difference that outlasts the second run. The first block after: 0.82 to 0.86, and 0.72 to 0.98. A launch is seconds of compile beside it.

## 7. v2, after the readers (31 Dec, 15:24 UTC)

**`patches/heat-one-road-v2.patch`,** sha256 `7c598e5298fa67344c1dd4cf780b03ecbfd41161e066ba2f9fc03e6519e1b27e`, tree bdd85f7d, over the same two; 27a18ce8 is superseded. **The whole default tier on that tree: 1104 passed, 2 failed, 0 skipped of 1106,** the stale keys, the same lines as before. The nights were run on v1's tree and not again: v2 differs in the tests and in how the Spec is copied, the same bytes today.
- **VER-S (GO with one case): the quality change's half was held by nothing.** Its case is in `OneRoadTest.cpp`: the VR6 after a change to Economy against the same opened at Economy, 0 of 112,640 samples apart; with the old line put back 112,351, red.
- **C (no fault; low 1): only the sections were laid in.** The whole Spec is copied now, so a field outside a section is not lost. The eleven sections are all 11,812 bytes of it today.
- **C (low 2, a question): a value `init` writes in the Spec would be lost on every road alike.** It writes none: 305 of 305 builds, every byte. A case holds it on the defaults and five builds; a line planted in `Engine::init` is red.

## 8. v3, with a start that is never given up (1 Jan, 01:47 UTC)

**`patches/heat-one-road-v3.patch`,** sha256 `7912f03dad5c8e1dca611598cc8a8ba7801359d555667fca935269c4c85f2364`, tree a8866d6c. It stands on, in order: main's 0429792f; `heat-same-engine-v3` dcad2310; `heat-predict-start` 9ca729a7 (unchanged, plain). 7c598e52 is superseded. **The whole default tier on that tree: 1121 passed, 2 failed, 0 skipped of 1123:** `ui.build` and `host.sim.bakes`, the stale keys. Free disk at its start and end 20 GB. The nights not run again.

**What is new, all of it only in a build with checks (`--checks`); the application as shipped has none:**
- **What I told the lead at 20:10 was true only by luck.** "Put the value right and START runs it": yes. But START with the value left as it was ended, 6 times of 8, in "a fresh instance failed too ... restart the application", and then nothing started, value put right or not. The lead asked for that second road as a case; it found this.
- **Why:** a failed bounds check raises a flag that is the PROGRAM's, not an instance's, and while it is up every call of the program returns early. A curve worked out on the same bad value, on another thread, fails again and again for as long as it works, and stops the fresh engine in its first millisecond.
- **The mend, and why not eight tries (the lead's question):** eight tries a quarter of a second apart were my first form, and were a wait: what ends the trouble is the curve's work ending, and a slower machine needs a ninth. So it is **never given up now:** tried each quarter of a second of the audio's clock for as long as an engine is wanted; each try clears the flag itself. After the eighth the words say it fails; they go when one starts. The same when the audio device opens (`prepare`): that one stands, and is not cranked.
- **What it does not cure:** a curve still working on the old value can stop the engine that PLAYS too, 1 time in 24 just after the value is put right: three faults in a row, "press start", and START again runs it. The case presses again. **The true cure is a program of their own for the curves and the bakes in a build with checks: `Predict`'s and `Bake`'s, C's ground; a card, not written.**
- **"Restart the application" is true nowhere now (C, 1 Jan, 01:49 UTC; I had written two roads, and both are wrong).** A program that cannot start on its own defaults is cured by mending it, which the reloader takes with no restart; out of memory throws and says no words at all (old, not this file's). And where the words still show, after eight failed tries, the host goes on trying and may recover by itself a moment later. They are `app/Offline.cpp`'s, not this patch's: by the lead's ruling (01:50) "trying again" takes their place, and B places it.
- **The cases (`FaultStopTest.cpp`):** the value left: START tried, stopped again, the words whole on the screen and "press start"; the device opened again meanwhile: an engine that stands; the value put right: START runs it, over half its idle's speed, heard. 24 of 24 runs green; with one try 2 of 8.

**Laid again over the duck: section 9.**

## 9. v4, laid over the silence of an opened build (1 Jan)

**`patches/heat-one-road-v4.patch`,** sha256 `ec21f9796ae5927f4979eeeb30d269c15a8464ff2f66ac101b3d3113a539fde9`, tree e11d2ee8; 7912f03d is superseded. It stands on, in order: window (B) with `heat-angle-glide-v2` 35c418d3 and `heat-duck-stopped` e8a40b6a (without L's trim); `heat-same-engine-v4` a503baca; `heat-spread-in-place` 3ea0cc4d; `heat-predict-start` 9ca729a7 (unchanged, plain). C's version 9 and `n4-predict-settled` were not beneath. **The whole default tier on that tree: 1186 passed, 1 failed, 0 skipped of 1187:** `host.sim.bakes`, the stale keys. 09:55 to 10:22 UTC, free disk 19 GB. The nights not run again. Readers VER-S, C.

- **What is new to v3:** `prepare()` clears the silence and then asks for a restart only where no engine could be made: the two files' lines stand together. Nothing else of v3's code is changed.
- **VER-S's meetings, in `OpenDuckTest.cpp`, on the stand-in:**

| meeting | the case | red with |
|---|---|---|
| a bounds fault in the silence | restarted, and heard when the silence is over | no restart asked for |
| an opening while a restart waits | not silenced; the engine comes back with the build | a silence over no engine; no restart asked for |
| an opening in the block after a fault | the same | a dead instance taken for one that runs |
| the stop in the 20 ms | a fault of the silence's own: `heat-duck-stopped`, in window (B) | there |
| the audio device opened again in the fall, the silence, the rise | heard at once; where no engine can be made, tried for | the silence left standing; no restart asked for |

- **Held by no case, and harmless:** an opening asked for and not yet taken when the device opens again is forgotten; the new engine stands, so it would silence nothing.
