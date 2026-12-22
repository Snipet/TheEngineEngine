# Every value a person can edit today: the inventory behind interactive-editing.md

*Session V, 22 Dec 2026. Made by a script from the program at `1e9cef3`, not written by hand. The plan is [interactive-editing.md](interactive-editing.md).*

**445 values in 54 groups**, an array counted once (628 with each element apart). Six more fields are hidden (the keys of the baked tables and the like) and are not listed.

How each column was made:

- **Value, type, range, unit**: `tee-schema --markdown` on this tree. Ranges are in SI, as the build holds them; the application shows mm, kPa, rpm and C. `docs/parameters.md` has each value's help.
- **A change is heard** (MEASURED): the simulator run warm at about 2500 rpm on the bench on four builds (`twin-cam-roadster-18`, `first`, `two-stroke-mx125`, `diesel-20-common-rail`), each field changed once and the engine's and the exhaust's fades read back for 0.26 s. The strongest answer of the four is given. The vehicle was not driven, so a CAR field that does something only on the road was not heard doing it.
  - *at once*: no fade; the simulator takes or glides to it.
  - *at once\**: at once, except that going from 0 (the simulator's own value) to a stated one, or back, rebuilds the exhaust under a short fade.
  - *exhaust rebuilt*: a short fade of the exhaust alone.
  - *engine remade*: the whole engine configured again under a fade at every change, with no wait for the hand to rest. Dragged, these stall a running four-stroke (the plan, section 2); changed once, the engine stumbles (section 3).
  - *remade at rest*: the same, 0.15 s after the last change.
- **Bake** (MEASURED with the bake's own key functions): which baked table the change makes stale. The old table plays on until the new one lands; *(set aside)* means it is dropped at once instead (`unfitBy`). A `-` bakes nothing. No field needs a restart of the application.
- **Drawn today**: READ, from `docs/ui/` and the views.
- **Sort** (JUDGEMENT): A edited on the drawing, B edited in place beside the drawn part, C a list. The plan says what each group's interaction is.

## What can be edited on a stage today (47)

READ, from the views. Every other value, 398 of them, is reached by hand only through the panel.

`valve.inDurSeat`, `valve.inDur1mm`, `valve.inLift`, `valve.inCentre`, `valve.exDurSeat`, `valve.exDur1mm`, `valve.exLift`, `valve.exCentre`, `valve.inDurSeatB`, `valve.inDur1mmB`, `valve.inLiftB`, `valve.inCentreB`, `valve.exDurSeatB`, `valve.exDur1mmB`, `valve.exLiftB`, `valve.exCentreB`, `valve.freeInOpen`, `valve.freeInClose`, `valve.freeExOpen`, `valve.freeExClose`, `engine.tsExhaustDur`, `engine.tsTransferDur`, `ecu.maps.spark`, `ecu.maps.sparkAuto`, `ecu.maps.lambda`, `ecu.maps.lambdaAuto`, `ecu.maps.boost`, `ecu.maps.boostAuto`, `ecu.maps.camIn`, `ecu.maps.camInAuto`, `ecu.maps.camEx`, `ecu.maps.camExAuto`, `ecu.maps.pedal`, `ecu.maps.pedalAuto`, `ecu.maps.lift`, `ecu.maps.liftAuto`, `ecu.maps.knockLimit`, `ecu.maps.knockLimitAuto`, `fuel.grade`, `fuel.octane`, `sound.listenerX`, `sound.listenerY`, `sound.facing`, `sound.windows`, `sound.camera`, `sound.place`, `sound.view`.

## What stays a list when every phase is done (112)

JUDGEMENT. The 30 `voices` fields belong to no workspace today: the frame shows them on a VOICES page of ENGINE's panel.
One of them, `voices.model`, is counted with the model switches.

- **ENGINE: Friction and load (10):** `engine.rough`, `engine.benchLoad`, `engine.fricConst`, `engine.fricPeak`, `engine.fricSpeed`, `engine.fricSpeed2`, `engine.fricBearing`, `engine.frictionValvetrain`, `engine.alternator`, `engine.airCon`.
- **ENGINE: Mechanical voices (29):** `voices.level`, `voices.gearCut`, `voices.whine`, `voices.axle`, `voices.rattle`, `voices.pinion`, `voices.timing`, `voices.timingLevel`, `voices.belt`, `voices.blowerDrive`, `voices.fan`, `voices.fanOn`, `voices.fanBlades`, `voices.fanLevel`, `voices.injection`, `voices.injectors`, `voices.pump`, `voices.prime`, `voices.lifters`, `voices.lash`, `voices.valveLevel`, `voices.gate`, `voices.gateDump`, `voices.starter`, `voices.starterPower`, `voices.starterLevel`, `voices.chain`, `voices.lashLevel`, `voices.dryClutch`.
- **VALVES: Cam dial (1):** `valve.cam`.
- **VALVES: Two-stroke scavenging and burn (5):** `engine.tsMixing`, `engine.tsShortCircuit`, `engine.tsSpark`, `engine.tsBurnDur`, `engine.tsAfr`.
- **EXHAUST: The reference's four dials (4):** `exhaust.headers`, `exhaust.pipe`, `exhaust.crossover`, `exhaust.muffler`.
- **EXHAUST: Port heat, bangs (2):** `exhaust.portHeat`, `exhaust.bang`.
- **TUNE: Knock and overrun (9):** `ecu.timing`, `ecu.pops`, `ecu.starter`, `ecu.overrun.fuel`, `ecu.overrun.retard`, `ecu.knock.on`, `ecu.knock.step`, `ecu.knock.most`, `ecu.knock.recover`.
- **TUNE: Engine and exhaust brakes (8):** `ecu.engineBrake`, `ecu.brakeSwitch`, `ecu.brakeValve`, `ecu.brakeMin`, `ecu.exhaustBrake`, `ecu.exBrakeSwitch`, `ecu.exBrakeLimit`, `ecu.exBrakeLeak`.
- **TUNE: Injection (7):** `fuel.direct`, `fuel.knockDelay`, `fuel.injector`, `fuel.soiAdd`, `fuel.pilot`, `fuel.rail`, `fuel.overFuel`.
- **CAR: Gearbox behaviour and aids (21):** `car.kind`, `car.gearbox`, `car.clutchTorque`, `car.gearEfficiency`, `car.shiftTime`, `car.converterK`, `car.converterRatio`, `car.couplingPoint`, `car.lockUp`, `car.cvtEfficiency`, `car.proTree`, `car.chainEfficiency`, `car.chainLash`, `car.slipper`, `car.slipperTorque`, `car.quickshifter`, `car.quickshiftCut`, `car.autoBlip`, `car.wheelieControl`, `car.wheelieAngle`, `car.clutchDry`.
- **LISTEN: Levels (6):** `sound.distance`, `sound.room`, `sound.level`, `sound.intake`, `sound.mechanical`, `sound.autoLevel`.
- **all: Simulation models (10):** `engine.wallHeat`, `valve.model`, `intake.model`, `boost.model`, `exhaust.model`, `fuel.model`, `ecu.model`, `car.model`, `sound.model`, `voices.model`.

## ENGINE (71 values, 8 groups)

### A: Cylinder size (6)

Drawn today: the section, bore, stroke, rod and clearance to scale; DERIVED; the P-V loop.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Displacement | `engine.displacement` | number | 5e-05 to 0.03 | volume | remade at rest | spark, cam (set aside) |
| Bore / stroke | `engine.boreStroke` | number | 0.5 to 2 | ratio | at once | spark, cam (set aside) |
| Compression | `engine.compression` | number | 6 to 25 | ratio | at once | spark, cam |
| Bore | `engine.bore` | number | 0 to 0.25 | length | engine remade | cam |
| Stroke | `engine.stroke` | number | 0 to 0.25 | length | engine remade | cam |
| Rod length | `engine.rodLength` | number | 0 to 0.6 | length | engine remade | cam |

### A: Banks and crank (5)

Drawn today: the block from above, the crank pins, the firing ring.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Bank angle | `engine.bankAngle` | array | -180 to 180 | deg | engine remade | cam |
| Bank | `engine.bank` | array of choices | 0 to 3 | - | engine remade | cam |
| Crank pin | `engine.pin` | array | 0 to 360 | deg | engine remade | cam |
| Fires on revolution | `engine.fireRev` | array of choices | 0 to 1 | - | engine remade | cam |
| Place along the crank | `engine.place` | array | 0 to 2 | length | engine remade | cam |

### B: Layout and count (7)

Drawn today: the block from above.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Layout | `engine.layout` | choice of 17 | 0 to 16 | - | engine remade | spark, cam (set aside) |
| Custom engine | `engine.custom` | switch | - | - | engine remade | cam |
| Cylinders | `engine.cylinders` | integer | 1 to 16 | cylinders | engine remade | spark, cam (set aside) |
| Rotors | `engine.rotors` | integer | 0 to 4 | rotors | engine remade | cam |
| Cycle | `engine.cycle` | choice of 2 | 0 to 1 | - | engine remade | cam (set aside) |
| Cylinders | `engine.tsCylinders` | integer | 1 to 4 | cyl | engine remade | cam |
| Firing | `engine.tsFiring` | choice of 2 | 0 to 1 | - | engine remade | cam |

### B: Moving masses (7)

Drawn today: the piston, rod and crank are drawn; no mass is.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Flywheel | `engine.flywheel` | number | 0 to 1 | fraction | at once | cam |
| Piston, pin and rings | `engine.pistonMass` | number | 0 to 20 | mass | engine remade | cam |
| Rod | `engine.rodMass` | number | 0 to 20 | mass | engine remade | cam |
| Rod's share moving with the piston | `engine.rodRecip` | number | 0 to 1 | fraction | engine remade | cam |
| Crank and flywheel | `engine.flywheelInertia` | number | 0 to 5 | inertia | engine remade | cam |
| First-order balance shafts | `engine.balance1` | switch | - | - | at once | cam |
| Second-order balance shafts | `engine.balance2` | switch | - | - | at once | cam |

### A: Idle and redline (3)

Drawn today: the rev bar (its red zone) in the cockpit.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Idle trim | `engine.idleTrim` | number | -400 to 800 | rpm | at once | cam |
| Redline trim | `engine.redlineTrim` | number | -3000 to 3000 | rpm | at once | cam (set aside) |
| Redline | `engine.redlineSpeed` | number | 0 to 2500 | rotation | at once | cam (set aside) |

### A: Rotary ports (4)

Drawn today: VALVES draws the ports of a rotary as a four-stroke's events; no drawing of the ports themselves.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Rotary: exhaust port opens | `engine.portExOpen` | number | 0 to 1080 | deg | engine remade | cam |
| Rotary: exhaust port open for | `engine.portExDur` | number | 0 to 720 | deg | engine remade | cam |
| Rotary: intake port opens | `engine.portInOpen` | number | 0 to 1080 | deg | engine remade | cam |
| Rotary: intake port open for | `engine.portInDur` | number | 0 to 720 | deg | engine remade | cam |

### C: Friction and load (10)

Drawn today: nothing.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Rough | `engine.rough` | number | 0 to 1 | fraction | at once | cam |
| Bench load | `engine.benchLoad` | number | 0 to 1 | fraction | at once | cam |
| Friction: constant | `engine.fricConst` | number | 0 to 200000 | pressure | at once | cam |
| Friction: rings by peak pressure | `engine.fricPeak` | number | 0 to 0.02 | ratio | at once | cam |
| Friction: rings and skirts by piston speed | `engine.fricSpeed` | number | 0 to 10000 | Pa s/m | at once | cam |
| Friction: by piston speed squared | `engine.fricSpeed2` | number | 0 to 1000 | Pa s2/m2 | at once | cam |
| Friction: bearings, per 1000 rpm | `engine.fricBearing` | number | 0 to 20000 | Pa | at once | cam |
| Friction: valvetrain | `engine.frictionValvetrain` | choice of 4 | 0 to 3 | - | at once | cam |
| Alternator load | `engine.alternator` | number | 0 to 5000 | power | at once | cam |
| Air conditioner | `engine.airCon` | switch | - | - | at once | cam |

### C: Mechanical voices (29)

Drawn today: nothing (LISTEN has the levels of the places).

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| All voices | `voices.level` | number | -60 to 12 | dB | at once | - |
| Gear teeth | `voices.gearCut` | choice of 3 | 0 to 2 | - | at once | - |
| Gear whine | `voices.whine` | number | -60 to 12 | dB | at once | - |
| Final drive whine | `voices.axle` | number | -60 to 12 | dB | at once | - |
| Neutral rattle | `voices.rattle` | number | -60 to 12 | dB | at once | - |
| Pinion teeth | `voices.pinion` | integer | 0 to 17 | teeth | at once | - |
| Cam drive | `voices.timing` | choice of 3 | 0 to 2 | - | at once | - |
| Cam drive level | `voices.timingLevel` | number | -60 to 12 | dB | at once | - |
| Accessory belt | `voices.belt` | number | -60 to 12 | dB | at once | - |
| Supercharger drive | `voices.blowerDrive` | choice of 2 | 0 to 1 | - | at once | - |
| Cooling fan | `voices.fan` | choice of 3 | 0 to 2 | - | at once | - |
| Fan comes in at | `voices.fanOn` | number | 300 to 400 | temperature | at once | - |
| Fan blades | `voices.fanBlades` | integer | 2 to 12 | blades | at once | - |
| Fan level | `voices.fanLevel` | number | -60 to 12 | dB | at once | - |
| Injection | `voices.injection` | choice of 2 | 0 to 1 | - | at once | - |
| Injector tick | `voices.injectors` | number | -60 to 12 | dB | at once | - |
| Fuel pump | `voices.pump` | number | -60 to 12 | dB | at once | - |
| Prime | `voices.prime` | number | 0 to 10 | time | at once | - |
| Lifters | `voices.lifters` | choice of 2 | 0 to 1 | - | at once | - |
| Lash | `voices.lash` | number | 0 to 0.0008 | length | at once | - |
| Valvetrain tick and float | `voices.valveLevel` | number | -60 to 12 | dB | at once | - |
| Wastegate | `voices.gate` | number | -60 to 12 | dB | at once | - |
| External gate vents | `voices.gateDump` | choice of 2 | 0 to 1 | - | at once | - |
| Starter | `voices.starter` | choice of 2 | 0 to 1 | - | at once | - |
| Starter power | `voices.starterPower` | number | 0 to 10000 | power | at once | - |
| Starter level | `voices.starterLevel` | number | -60 to 12 | dB | at once | - |
| Chain whine | `voices.chain` | number | -60 to 12 | dB | at once | - |
| Chain lash clunk | `voices.lashLevel` | number | -60 to 12 | dB | at once | - |
| Dry clutch rattle | `voices.dryClutch` | number | -60 to 12 | dB | at once | - |

## VALVES (77 values, 10 groups)

### A: Cam lobes (29)

Drawn today: the cam editor: handles for centre, lift and seat today; the timing ring.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Intake actuation | `valve.inKind` | choice of 2 | 0 to 1 | - | at once | cam |
| Intake duration at the seat | `valve.inDurSeat` | number | 140 to 360 | angle | at once | cam |
| Intake duration at 1 mm | `valve.inDur1mm` | number | 100 to 340 | angle | at once | cam |
| Intake lift | `valve.inLift` | number | 0.002 to 0.02 | length | at once | cam |
| Intake centreline | `valve.inCentre` | number | 60 to 160 | angle | at once | spark, cam |
| Intake lobe fatness | `valve.inFat` | number | 0 to 1 | fraction | at once | cam |
| Exhaust actuation | `valve.exKind` | choice of 2 | 0 to 1 | - | at once | cam |
| Exhaust duration at the seat | `valve.exDurSeat` | number | 140 to 360 | angle | at once | cam |
| Exhaust duration at 1 mm | `valve.exDur1mm` | number | 100 to 340 | angle | at once | cam |
| Exhaust lift | `valve.exLift` | number | 0.002 to 0.02 | length | at once | cam |
| Exhaust centreline | `valve.exCentre` | number | 60 to 160 | angle | at once | spark, cam |
| Exhaust lobe fatness | `valve.exFat` | number | 0 to 1 | fraction | at once | cam |
| Free intake opens | `valve.freeInOpen` | number | 0 to 720 | angle | at once | cam |
| Free intake closes | `valve.freeInClose` | number | 0 to 720 | angle | at once | cam |
| Free exhaust opens | `valve.freeExOpen` | number | 0 to 720 | angle | at once | cam |
| Free exhaust closes | `valve.freeExClose` | number | 0 to 720 | angle | at once | cam |
| Free valve flank | `valve.freeFlank` | number | 10 to 90 | angle | at once | cam |
| Second exhaust event | `valve.auxOn` | choice of 2 | 0 to 1 | - | at once | cam |
| Second event opens | `valve.auxOpen` | number | 0 to 720 | angle | at once | cam |
| Second event duration | `valve.auxDur` | number | 20 to 200 | angle | at once | cam |
| Second event lift | `valve.auxLift` | number | 0.0005 to 0.01 | length | at once | cam |
| Intake B duration at the seat | `valve.inDurSeatB` | number | 140 to 360 | angle | at once | cam |
| Intake B duration at 1 mm | `valve.inDur1mmB` | number | 100 to 340 | angle | at once | cam |
| Intake B lift | `valve.inLiftB` | number | 0.002 to 0.02 | length | at once | cam |
| Intake B centreline | `valve.inCentreB` | number | 60 to 160 | angle | at once | cam |
| Exhaust B duration at the seat | `valve.exDurSeatB` | number | 140 to 360 | angle | at once | cam |
| Exhaust B duration at 1 mm | `valve.exDur1mmB` | number | 100 to 340 | angle | at once | cam |
| Exhaust B lift | `valve.exLiftB` | number | 0.002 to 0.02 | length | at once | cam |
| Exhaust B centreline | `valve.exCentreB` | number | 60 to 160 | angle | at once | cam |

### A: Phasers (3)

Drawn today: a band over the cam editor; PHASERS.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Intake phaser range | `valve.inPhaseRange` | number | 0 to 80 | angle | at once | spark, cam |
| Exhaust phaser range | `valve.exPhaseRange` | number | 0 to 80 | angle | at once | spark, cam |
| Phaser speed | `valve.phaseRate` | number | 20 to 1000 | deg/s | at once | cam |

### A: Valves in the head (5)

Drawn today: the flow bench's curve; not the valves in the bore.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Valves a cylinder | `valve.valves` | integer | 2 to 5 | valves | at once | cam |
| Intake valve diameter | `valve.dIn` | number | 0 to 0.08 | length | at once | cam |
| Exhaust valve diameter | `valve.dEx` | number | 0 to 0.07 | length | at once | cam |
| Intake port quality | `valve.portIn` | number | 0.5 to 2 | x | at once | cam |
| Exhaust port quality | `valve.portEx` | number | 0.5 to 2 | x | at once | cam |

### B: Stages and lift control (6)

Drawn today: PHASERS AND STAGES; the second lobe ghosted.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Two-stage cams | `valve.stages` | choice of 2 | 0 to 1 | - | at once | cam |
| Stage change speed | `valve.stageSpeed` | number | 100 to 1100 | rotation | at once | cam |
| Stage change hysteresis | `valve.stageHyst` | number | 0 to 150 | rotation | at once | cam |
| Continuous lift | `valve.liftControl` | choice of 2 | 0 to 1 | - | at once | cam |
| Least lift | `valve.liftMin` | number | 0.03 to 1 | fraction | at once | cam |
| Lift is the load control | `valve.liftThrottle` | choice of 2 | 0 to 1 | - | at once | cam |

### B: Springs and train (4)

Drawn today: the float speed and its margin.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Valvetrain | `valve.train` | choice of 5 | 0 to 4 | - | at once | cam |
| Spring rate | `valve.springRate` | number | 0 to 400000 | N/m | at once | cam |
| Spring preload | `valve.springPreload` | number | 0 to 2000 | N | at once | cam |
| Valve mass | `valve.valveMass` | number | 0 to 0.3 | mass | at once | cam |

### B: Cylinder rest (4)

Drawn today: the cylinder boxes.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Cylinders that can rest | `valve.deacMask` | integer | 0 to 65535 | bits | at once | cam |
| Deactivation from | `valve.deacLow` | number | 50 to 600 | rotation | at once | cam |
| Deactivation to | `valve.deacHigh` | number | 100 to 800 | rotation | at once | cam |
| Deactivation below load | `valve.deacLoad` | number | 0 to 1 | fraction | at once | cam |

### C: Cam dial (1)

Drawn today: the lobes when the lab is off.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Cam | `valve.cam` | number | 0 to 1 | fraction | at once | cam |

### A: Two-stroke ports (10)

Drawn today: PORT TIMING: marks for both durations today.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Exhaust port open | `engine.tsExhaustDur` | number | 140 to 220 | deg | engine remade | cam |
| Exhaust port width | `engine.tsExhaustWidth` | number | 0.3 to 1 | fraction | engine remade | cam |
| Exhaust port's corner radius | `engine.tsExhaustRadius` | number | 0 to 0.5 | fraction | engine remade | cam |
| Transfer ports open | `engine.tsTransferDur` | number | 100 to 150 | deg | engine remade | cam |
| Transfer ports' width | `engine.tsTransferWidth` | number | 0.3 to 1.6 | fraction | engine remade | cam |
| Transfer ports' corner radius | `engine.tsTransferRadius` | number | 0 to 0.5 | fraction | engine remade | cam |
| Ports' discharge coefficient | `engine.tsPortCd` | number | 0.4 to 0.9 | ratio | engine remade | cam |
| Power valve closed: exhaust open | `engine.tsValveDur` | number | 0 to 220 | deg | at once | cam |
| Opens from | `engine.tsValveFrom` | number | 0 to 2000 | rotation | at once | cam |
| Fully open at | `engine.tsValveTo` | number | 0 to 2000 | rotation | at once | cam |

### B: Two-stroke crankcase and inlet (10)

Drawn today: the crankcase panel; ENGINE's section.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Crankcase compression | `engine.tsCrankcaseRatio` | number | 1.1 to 2 | ratio | engine remade | cam |
| Inlet | `engine.tsInletKind` | choice of 3 | 0 to 2 | - | engine remade | cam |
| Inlet's open area | `engine.tsInletArea` | number | 0.0001 to 0.003 | area | engine remade | cam |
| Reed fully open at | `engine.tsReedFull` | number | 1000 to 50000 | pressure | at once | cam |
| Reed's natural frequency | `engine.tsReedHz` | number | 100 to 2000 | frequency | at once | cam |
| Reed's damping | `engine.tsReedDamping` | number | 0.02 to 1 | ratio | at once | cam |
| Disc opens | `engine.tsDiscOpen` | number | 0 to 360 | deg | engine remade | cam |
| Disc open for | `engine.tsDiscDur` | number | 90 to 250 | deg | engine remade | cam |
| Piston port open for | `engine.tsPistonDur` | number | 90 to 200 | deg | engine remade | cam |
| Carburettor bore's area | `engine.tsCarbArea` | number | 0.0001 to 0.003 | area | at once | cam |

### C: Two-stroke scavenging and burn (5)

Drawn today: numbers only.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Scavenging: mixing | `engine.tsMixing` | number | 0 to 1 | fraction | at once | cam |
| Short-circuited share | `engine.tsShortCircuit` | number | 0 to 0.5 | fraction | at once | cam |
| Spark | `engine.tsSpark` | number | 0 to 40 | deg | at once | cam |
| Burn's duration | `engine.tsBurnDur` | number | 20 to 90 | deg | at once | cam |
| Air-fuel ratio | `engine.tsAfr` | number | 10 to 16 | ratio | at once | cam |

## AIR (58 values, 11 groups)

### A: Runners (4)

Drawn today: the runners, to the longer length; RAM NEAR.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Runner length | `intake.runnerLength` | number | 0 to 1.2 | length | at once | cam |
| Runner bore | `intake.runnerBore` | number | 0 to 0.08 | length | at once | cam |
| Second runner length | `intake.runnerLength2` | number | 0 to 1.2 | length | at once | cam |
| Second length from | `intake.runnerSwitch` | number | 0 to 1100 | rotation | at once | cam |

### B: Throttle and plenum (4)

Drawn today: the throttle, plenum and trumpets.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Throttle | `intake.throttleKind` | choice of 2 | 0 to 1 | - | at once | cam |
| Throttle area | `intake.throttleArea` | number | 0 to 0.02 | area | at once | cam |
| Trumpets open to | `intake.trumpets` | choice of 2 | 0 to 1 | - | at once | cam |
| Plenum volume | `intake.plenumVolume` | number | 0 to 0.03 | volume | at once | cam |

### B: Air box (3)

Drawn today: the air box.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Air box volume | `intake.boxVolume` | number | 0 to 0.05 | volume | at once | cam |
| Snorkel length | `intake.snorkelLength` | number | 0 to 1.5 | length | at once | cam |
| Snorkel bore | `intake.snorkelBore` | number | 0 to 0.15 | length | at once | cam |

### A: Boost target and gate (6)

Drawn today: the boost bar with its target; the gate's poppet.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Boost | `boost.level` | number | 0 to 1 | fraction | at once | spark, cam |
| Wastegate | `boost.gate` | choice of 2 | 0 to 1 | - | exhaust rebuilt | spark, cam |
| Gate diameter | `boost.gateDiameter` | number | 0 to 0.06 | length | at once | spark, cam |
| Gate spring | `boost.gateSpring` | number | 10000 to 300000 | pressure | at once | spark, cam |
| Boost target | `boost.target` | number | 0 to 300000 | pressure | at once | spark, cam |
| Over-boost flag at | `boost.overBoost` | number | 0 to 400000 | pressure | at once | spark, cam |

### B: Arrangement (4)

Drawn today: the charge path, part by part.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Aspiration | `boost.kind` | choice of 5 | 0 to 4 | - | engine remade | spark, cam (set aside) |
| Arrangement | `boost.layout` | choice of 8 | 0 to 5 | - | at once | spark, cam (set aside) |
| Second turbo joins at | `boost.seqFlow` | number | 0 to 1 | flow | at once | spark, cam |
| Second turbo joins above | `boost.seqRpm` | number | 0 to 20000 | rpm | at once | spark, cam |

### B: Turbo wheels and housing (15)

Drawn today: the compressor's map; the scrolls.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Turbo size | `boost.size` | number | 0.5 to 2 | ratio | at once | spark, cam |
| Inducer diameter | `boost.compInducer` | number | 0 to 0.12 | length | at once | spark, cam |
| Exducer diameter | `boost.compExducer` | number | 0 to 0.16 | length | at once | spark, cam |
| Compressor A/R | `boost.compAR` | number | 0.3 to 1.2 | ratio | at once | spark, cam |
| Peak efficiency | `boost.compEta` | number | 0.55 to 0.85 | fraction | at once | spark, cam |
| Turbine wheel | `boost.turbWheel` | number | 0 to 0.14 | length | at once | spark, cam |
| Turbine A/R | `boost.turbAR` | number | 0 to 2 | in | at once | spark, cam |
| Turbine peak efficiency | `boost.turbEta` | number | 0.5 to 0.85 | fraction | at once | spark, cam |
| Housing | `boost.scrolls` | choice of 2 | 1 to 2 | - | exhaust rebuilt | spark, cam |
| Housing volume | `boost.housingVolume` | number | 0 to 0.003 | volume | at once | spark, cam |
| Nozzle | `boost.vanes` | choice of 2 | 0 to 1 | - | at once | spark, cam |
| Vanes shut to | `boost.vaneMin` | number | 0.15 to 0.8 | fraction | at once | spark, cam |
| Back-pressure limit | `boost.backPressure` | number | 1 to 4 | ratio | at once | spark, cam |
| Turbo matched at | `boost.designShare` | number | 0.2 to 1 | fraction | at once | spark, cam |
| Torque peak from | `boost.peakRpm` | number | 0 to 20000 | rpm | at once | spark, cam |

### B: Shaft (4)

Drawn today: the shaft's speed bar.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Rotor inertia | `boost.inertia` | number | 0 to 0.0005 | inertia | at once | spark, cam |
| Bearings | `boost.bearing` | choice of 2 | 0 to 1 | - | at once | spark, cam |
| Electric assist | `boost.assist` | number | 0 to 20000 | power | at once | spark, cam |
| Shaft speed limit | `boost.maxSpeed` | number | 0 to 40000 | rotation | at once | spark, cam |

### B: Blow-off valve (4)

Drawn today: its poppet.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Blow-off valve | `boost.blowOff` | number | 0 to 1 | fraction | at once | spark, cam |
| Blow-off valve | `boost.blowOffKind` | choice of 3 | 0 to 2 | - | at once | spark, cam |
| Blow-off opens at | `boost.blowOffSpring` | number | 5000 to 100000 | pressure | at once | spark, cam |
| Blow-off diameter | `boost.blowOffDiameter` | number | 0.01 to 0.05 | length | at once | spark, cam |

### B: Intercooler (5)

Drawn today: the intercooler.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Intercooler effectiveness | `boost.icEffect` | number | 0 to 0.95 | fraction | at once | spark, cam |
| Intercooler drop | `boost.icDrop` | number | 0 to 50000 | pressure | at once | spark, cam |
| Intercooler rated flow | `boost.icFlow` | number | 0.05 to 2 | flow | at once | spark, cam |
| Intercooler core mass | `boost.icMass` | number | 0.5 to 30 | mass | at once | spark, cam |
| Charge pipes' volume | `boost.chargeVolume` | number | 0.0005 to 0.03 | volume | at once | spark, cam |

### B: Supercharger (6)

Drawn today: the blower, its drive.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Supercharger | `boost.charger` | choice of 3 | 0 to 2 | - | at once | spark, cam |
| Displacement a turn | `boost.scDisplacement` | number | 0 to 0.004 | volume | at once | spark, cam |
| Pulley ratio | `boost.scRatio` | number | 1 to 4 | ratio | at once | spark, cam |
| Built-in volume ratio | `boost.scVolumeRatio` | number | 1 to 3 | ratio | at once | spark, cam |
| Step-up gear | `boost.scStepUp` | number | 2 to 6 | ratio | at once | spark, cam |
| Bypass at part throttle | `boost.scBypass` | switch | - | - | at once | spark, cam |

### B: Anti-lag and nitrous (3)

Drawn today: a lamp; the bottle.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Anti-lag | `boost.antiLag` | switch | - | - | at once | spark, cam |
| Nitrous shot | `boost.nitrousShot` | number | 0 to 300000 | power | at once | spark, cam |
| Nitrous bottle | `boost.nitrousBottle` | number | 0.5 to 10 | mass | at once | spark, cam |

## EXHAUST (63 values, 8 groups)

### A: Primaries and collectors (10)

Drawn today: primaries to scale with each other; collectors.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Primary joins | `exhaust.primaryTo` | array of choices | -2 to 7 | - | exhaust rebuilt | cam |
| Primary length | `exhaust.primLen` | array | 0 to 3 | length | at once\* | cam |
| Primary bore | `exhaust.primD` | array | 0 to 0.12 | length | at once\* | cam |
| Primary differences | `exhaust.primSpread` | number | 0 to 0.3 | fraction | at once | cam |
| Step at | `exhaust.primStepAt` | number | 0 to 0.9 | fraction | at once\* | cam |
| Step | `exhaust.primStepD` | number | 1 to 1.5 | ratio | at once | cam |
| Collector joins | `exhaust.collectorTo` | array of choices | -1 to 9 | - | exhaust rebuilt | cam |
| Collector pipe length | `exhaust.colLen` | array | 0 to 1.5 | length | at once\* | cam |
| Collector pipe bore | `exhaust.colD` | array | 0 to 0.15 | length | at once\* | cam |
| Collector volume | `exhaust.colVol` | array | 0 to 0.004 | volume | at once\* | cam |

### A: Pipes and tails (11)

Drawn today: the pipes and the ends (not to scale).

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Sides | `exhaust.sides` | choice of 3 | 0 to 2 | - | exhaust rebuilt | cam |
| Main pipe length | `exhaust.mainLen` | array | 0 to 5 | length | at once\* | cam |
| Main pipe bore | `exhaust.mainD` | array | 0 to 0.13 | length | at once\* | cam |
| Pipe after crossover | `exhaust.postLen` | number | 0.1 to 2 | length | at once | cam |
| Pipe after resonator | `exhaust.linkLen` | number | 0.1 to 2 | length | at once | cam |
| Tailpipe length | `exhaust.tailLen` | array | 0 to 2 | length | at once\* | cam |
| Tailpipe bore | `exhaust.tailD` | array | 0 to 0.13 | length | at once\* | cam |
| Tips | `exhaust.tips` | array | 1 to 2 | tips | exhaust rebuilt | - |
| Wastegate pipe length | `exhaust.gateLen` | number | 0.05 to 1 | length | at once | cam |
| Wastegate pipe bore | `exhaust.gateD` | number | 0.015 to 0.08 | length | at once | cam |
| Exits | `exhaust.exitAt` | array of choices | -1 to 6 | - | exhaust rebuilt | cam |

### A: Crossover (4)

Drawn today: the H or the X.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Crossover kind | `exhaust.crossKind` | choice of 3 | 0 to 2 | - | exhaust rebuilt | cam |
| Crossover at | `exhaust.crossAt` | choice of 2 | 0 to 1 | - | exhaust rebuilt | cam |
| Crossover bore | `exhaust.crossD` | number | 0 to 0.13 | length | at once\* | cam |
| H pipe length | `exhaust.crossLen` | number | 0.05 to 1 | length | at once | cam |

### B: Converter, resonator, muffler (9)

Drawn today: each a shape by its kind.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Converter | `exhaust.converter` | array of choices | 0 to 2 | - | exhaust rebuilt | cam |
| Resonator | `exhaust.resonator` | array of choices | 0 to 3 | - | exhaust rebuilt | cam |
| Resonator note | `exhaust.resHz` | array | 40 to 2000 | frequency | at once | cam |
| Resonator bore | `exhaust.resD` | array | 0 to 0.13 | length | at once\* | cam |
| Chamber volume | `exhaust.resVol` | array | 0.0002 to 0.02 | volume | at once | cam |
| Bottle length | `exhaust.resLen` | array | 0.1 to 1 | length | at once | cam |
| Muffler kind | `exhaust.mufKind` | array of choices | 0 to 3 | - | exhaust rebuilt | cam |
| Muffler size | `exhaust.mufSize` | array | -1 to 1 | fraction | at once | cam |
| Muffler chamber | `exhaust.mufLen` | array | 0 to 1 | length | at once\* | cam |

### B: Bypass valve and brake flap (9)

Drawn today: the butterfly, open or shut.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Bypass valve | `exhaust.bypass` | array of choices | 0 to 4 | - | exhaust rebuilt | cam |
| Bypass bore | `exhaust.bypassD` | number | 0 to 0.13 | length | at once\* | cam |
| Valve opens above | `exhaust.bypassRpm` | number | 1000 to 9000 | rpm | at once | cam |
| and above load | `exhaust.bypassLoad` | number | 0 to 1 | fraction | at once | cam |
| Valve travel | `exhaust.bypassTime` | number | 0.05 to 2 | time | at once | cam |
| Exhaust flap | `exhaust.flapKind` | choice of 2 | 0 to 1 | - | at once | cam |
| Flap shut | `exhaust.flapOrifice` | number | 0.005 to 0.3 | fraction | at once | cam |
| Flap relief | `exhaust.flapRelief` | number | 50000 to 600000 | pressure | at once | cam |
| Flap travel | `exhaust.flapTime` | number | 0.02 to 1 | time | at once | cam |

### C: The reference's four dials (4)

Drawn today: the pipes they stand for.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Headers | `exhaust.headers` | number | 0 to 1 | fraction | at once | cam |
| Pipe | `exhaust.pipe` | number | 0 to 1 | fraction | at once | cam |
| Crossover | `exhaust.crossover` | number | 0 to 1 | fraction | at once | cam |
| Muffler | `exhaust.muffler` | number | 0 to 1 | fraction | at once | cam |

### C: Port heat, bangs (2)

Drawn today: nothing.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Port cooling | `exhaust.portHeat` | choice of 2 | 0 to 1 | - | at once | cam |
| Bangs | `exhaust.bang` | choice of 2 | 0 to 1 | - | at once | cam |

### A: Two-stroke pipe (14)

Drawn today: the chamber, lengths and bores to scale.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Header | `engine.tsHeaderLen` | number | 0.02 to 0.6 | length | engine remade | cam |
| Diffuser | `engine.tsDiffuserLen` | number | 0.05 to 0.8 | length | engine remade | cam |
| Belly | `engine.tsBellyLen` | number | 0 to 0.5 | length | engine remade | cam |
| Baffle cone | `engine.tsBaffleLen` | number | 0.05 to 0.5 | length | engine remade | cam |
| Stinger | `engine.tsStingerLen` | number | 0.05 to 0.5 | length | engine remade | cam |
| Header's bore | `engine.tsHeaderDiam` | number | 0.015 to 0.08 | length | engine remade | cam |
| Belly's bore | `engine.tsBellyDiam` | number | 0.03 to 0.2 | length | engine remade | cam |
| Stinger's bore | `engine.tsStingerDiam` | number | 0.01 to 0.05 | length | engine remade | cam |
| Steps a cone | `engine.tsConeSteps` | integer | 1 to 16 | steps | engine remade | cam |
| Pipe | `engine.tsChamber` | choice of 2 | 0 to 1 | - | engine remade | cam |
| Silencer | `engine.tsSilencer` | choice of 2 | 0 to 1 | - | engine remade | cam |
| Silencer's length | `engine.tsSilencerLen` | number | 0.1 to 0.6 | length | engine remade | cam |
| Silencer's bore | `engine.tsSilencerDiam` | number | 0.012 to 0.12 | length | engine remade | cam |
| Silencer's packing | `engine.tsSilencerPack` | number | 0 to 30 | dB | engine remade | cam |

## TUNE (77 values, 7 groups)

### A: Maps (16)

Drawn today: the heat map and its table, edited there today.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Spark advance | `ecu.maps.spark` | map | - | rotation by ratio | at once | spark, cam |
| Spark: formula | `ecu.maps.sparkAuto` | switch | - | - | at once | spark, cam |
| Lambda | `ecu.maps.lambda` | map | - | rotation by ratio | at once | spark, cam |
| Lambda: formula | `ecu.maps.lambdaAuto` | switch | - | - | at once | spark, cam |
| Boost target | `ecu.maps.boost` | map | - | rotation by ratio | at once | spark, cam |
| Boost: formula | `ecu.maps.boostAuto` | switch | - | - | at once | spark, cam |
| Intake cam | `ecu.maps.camIn` | map | - | rotation by ratio | at once | spark, cam |
| Intake cam: formula | `ecu.maps.camInAuto` | switch | - | - | at once | spark, cam |
| Exhaust cam | `ecu.maps.camEx` | map | - | rotation by ratio | at once | spark, cam |
| Exhaust cam: formula | `ecu.maps.camExAuto` | switch | - | - | at once | spark, cam |
| Pedal to plate | `ecu.maps.pedal` | map | - | rotation by fraction | at once | - |
| Pedal: formula | `ecu.maps.pedalAuto` | switch | - | - | at once | - |
| Lift command | `ecu.maps.lift` | map | - | rotation by ratio | at once | - |
| Lift: formula | `ecu.maps.liftAuto` | switch | - | - | at once | - |
| Knock limit | `ecu.maps.knockLimit` | map | - | rotation by ratio | at once | - |
| Knock limit: not baked | `ecu.maps.knockLimitAuto` | switch | - | - | at once | - |

### A: Diesel fuel curve and governor (10)

Drawn today: nothing of the curve.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Diesel governor | `ecu.governor` | choice of 3 | 0 to 2 | - | at once | - |
| Governor droop | `ecu.droop` | number | 0.01 to 0.15 | fraction | at once | - |
| High idle | `ecu.highIdle` | number | 0 to 2100 | rotation | at once | - |
| Rated speed | `ecu.ratedSpeed` | number | 0 to 2100 | rotation | at once | - |
| Pump set for boost | `ecu.fuelBoost` | number | 0 to 400000 | pressure | at once | - |
| Smoke limiter | `ecu.afc` | number | 0 to 1.2 | ratio | at once | - |
| Full-load fuel: speed | `ecu.fuelCurveRpm` | array | 0 to 6000 | rpm | at once | - |
| Full-load fuel: a stroke | `ecu.fuelCurveMg` | array | 0 to 2000 | mg | at once | - |
| Torque ceiling | `ecu.torqueMax` | number | 0 to 10000 | torque | at once | - |
| Power ceiling | `ecu.powerMax` | number | 0 to 2000000 | power | at once | - |

### B: Limiter, launch, idle, traction (24)

Drawn today: the red zone; the map's speed axis.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Limiter | `ecu.limiter.kind` | choice of 4 | 0 to 3 | - | at once | - |
| Limiter speed | `ecu.limiter.speed` | number | 0 to 2100 | rotation | at once | - |
| Soft band | `ecu.limiter.soft` | number | 5 to 105 | rotation | at once | - |
| Soft retard | `ecu.limiter.retard` | number | 0 to 30 | angle | at once | - |
| Launch control | `ecu.launch.on` | switch | - | - | at once | - |
| Launch speed | `ecu.launch.speed` | number | 100 to 1050 | rotation | at once | - |
| Launch retard | `ecu.launch.retard` | number | 0 to 40 | angle | at once | - |
| Flat-shift | `ecu.launch.flatShift` | switch | - | - | at once | - |
| Cold fast idle | `ecu.idle.coldRise` | number | 0 to 105 | rotation | at once | - |
| Idle speed | `ecu.idle.speed` | number | 0 to 210 | rotation | at once | - (set aside) |
| Traction control | `ecu.traction.on` | switch | - | - | at once | - |
| Slip target | `ecu.traction.slip` | number | 0.01 to 0.5 | fraction | at once | - |
| Pit limiter | `ecu.traction.pitSpeed` | number | 0 to 40 | speed | at once | - |
| Anti-lag | `ecu.antiLag.on` | switch | - | - | at once | - |
| Anti-lag from | `ecu.antiLag.low` | number | 0 to 1050 | rotation | at once | - |
| Anti-lag to | `ecu.antiLag.high` | number | 0 to 1050 | rotation | at once | - |
| Anti-lag retard | `ecu.antiLag.retard` | number | 0 to 60 | angle | at once | - |
| Anti-lag lambda | `ecu.antiLag.lambda` | number | 0.6 to 1 | ratio | at once | - |
| Nitrous | `ecu.nitrous.on` | switch | - | - | at once | - |
| Nitrous from | `ecu.nitrous.low` | number | 0 to 1050 | rotation | at once | - |
| Nitrous from gear | `ecu.nitrous.gear` | integer | 1 to 18 | gear | at once | - |
| Nitrous retard | `ecu.nitrous.retard` | number | 0 to 20 | angle | at once | - |
| Nitrous lambda | `ecu.nitrous.lambda` | number | 0.6 to 1 | ratio | at once | - |
| Over-boost cut | `ecu.overBoost` | number | -1 to 400000 | pressure | at once | - |

### C: Knock and overrun (9)

Drawn today: the knock trace.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Timing | `ecu.timing` | number | -20 to 20 | angle | at once | - |
| Pops | `ecu.pops` | number | 0 to 1 | fraction | at once | - |
| Starter | `ecu.starter` | switch | - | - | at once | - |
| Overrun fuel | `ecu.overrun.fuel` | number | 0 to 1 | fraction | at once | - |
| Overrun retard | `ecu.overrun.retard` | number | 0 to 40 | angle | at once | - |
| Knock control | `ecu.knock.on` | switch | - | - | at once | - |
| Retard a knock | `ecu.knock.step` | number | 0 to 5 | angle | at once | - |
| Most retard | `ecu.knock.most` | number | 0 to 30 | angle | at once | - |
| Recovery | `ecu.knock.recover` | number | 0.1 to 20 | deg/s | at once | - |

### C: Engine and exhaust brakes (8)

Drawn today: nothing.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Engine brake | `ecu.engineBrake` | choice of 2 | 0 to 1 | - | at once | - |
| Engine brake switch | `ecu.brakeSwitch` | choice of 4 | 0 to 3 | - | at once | - |
| Brake valve diameter | `ecu.brakeValve` | number | 0 to 0.08 | length | at once | - |
| Brakes cut out below | `ecu.brakeMin` | number | 0 to 300 | rotation | at once | - |
| Exhaust brake | `ecu.exhaustBrake` | choice of 3 | 0 to 2 | - | at once | - |
| Exhaust brake switch | `ecu.exBrakeSwitch` | choice of 2 | 0 to 1 | - | at once | - |
| Exhaust brake pressure | `ecu.exBrakeLimit` | number | 50000 to 500000 | pressure | at once | - |
| Exhaust brake leak | `ecu.exBrakeLeak` | number | 0.005 to 0.5 | fraction | at once | - |

### B: Fuel (3)

Drawn today: the fuel panel, pressed there today.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Fuel | `fuel.kind` | choice of 2 | 0 to 1 | - | engine remade | spark, cam (set aside) |
| Fuel | `fuel.grade` | choice of 10 | 0 to 9 | - | at once | spark, cam |
| Octane | `fuel.octane` | number | 0 to 120 | AKI | at once | spark, cam |

### C: Injection (7)

Drawn today: nothing.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Direct injection | `fuel.direct` | number | 0 to 1 | fraction | at once | - |
| Knock delay | `fuel.knockDelay` | number | 0.25 to 8 | ratio | at once | - |
| Injector size | `fuel.injector` | number | 0.0001 to 0.02 | kg/s | at once | - |
| Injection timing | `fuel.soiAdd` | number | -20 to 20 | angle | at once | - |
| Pilot injection | `fuel.pilot` | number | 0 to 0.1 | fraction | at once | - |
| Rail pressure | `fuel.rail` | number | 200 to 3000 | bar | at once | - |
| Over-fuel | `fuel.overFuel` | number | 0 to 0.4 | fraction | at once | - |

## CAR (73 values, 6 groups)

### A: Body and weight (10)

Drawn today: the side view, to scale.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Mass | `car.mass` | number | 100 to 50000 | mass | at once | - |
| Wheelbase | `car.wheelbase` | number | 1 to 8 | length | at once | - |
| Centre of mass height | `car.cgHeight` | number | 0.2 to 2.5 | length | at once | - |
| Weight on the front | `car.frontWeight` | number | 0.2 to 0.8 | fraction | at once | - |
| Track | `car.track` | number | 0.8 to 2.6 | length | at once | - |
| Rider | `car.riderMass` | number | 0 to 200 | mass | at once | - |
| Rider's centre of mass height | `car.riderHeight` | number | 0.4 to 1.6 | length | at once | - |
| Rider ahead of the rear axle | `car.riderForward` | number | 0 to 1 | fraction | at once | - |
| Tuck | `car.tuck` | number | 0 to 1 | fraction | at once | - |
| Pitch inertia | `car.pitchInertia` | number | 5 to 300 | inertia | at once | - |

### A: Gearing (10)

Drawn today: the gearing chart.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Forward gears | `car.gears` | integer | 1 to 18 | gears | at once | - |
| Gear it for the engine | `car.autoGearing` | switch | - | - | at once | - |
| Ratios | `car.ratio` | array | 0.3 to 20 | ratio | at once | - |
| Reverse | `car.reverseRatio` | number | 1 to 20 | ratio | at once | - |
| Final drive | `car.finalDrive` | number | 1 to 12 | ratio | at once | - |
| CVT lowest ratio | `car.cvtLow` | number | 1.5 to 5 | ratio | at once | - |
| CVT highest ratio | `car.cvtHigh` | number | 0.3 to 1.2 | ratio | at once | - |
| Primary drive | `car.primaryRatio` | number | 1 to 4 | ratio | at once | - |
| Front sprocket | `car.frontSprocket` | integer | 10 to 30 | teeth | at once | - |
| Rear sprocket | `car.rearSprocket` | integer | 25 to 70 | teeth | at once | - |

### B: Tyres and road (9)

Drawn today: the grip curve; the wheels.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Tyres | `car.tyre` | choice of 10 | 0 to 9 | - | at once | - |
| Rolling radius | `car.tyreRadius` | number | 0.2 to 0.7 | length | at once | - |
| Wheel inertia (each) | `car.wheelInertia` | number | 0.2 to 60 | inertia | at once | - |
| Motorcycle tyres | `car.bikeTyre` | choice of 6 | 0 to 5 | - | at once | - |
| Air temperature | `env.temperature` | number | 233.15 to 322.04 | temperature | at once | - |
| Air pressure | `env.pressure` | number | 50000 to 110000 | pressure | at once | - |
| Surface | `env.surface` | choice of 5 | 0 to 4 | - | at once | - |
| Surface, left side | `env.surfaceLeft` | choice of 6 | -1 to 4 | - | at once | - |
| Grade | `env.grade` | number | -0.3 to 0.3 | fraction | at once | - |

### B: Drive and differentials (15)

Drawn today: the driveline from above.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Driven wheels | `car.drive` | choice of 3 | 0 to 2 | - | at once | - |
| Torque to the front | `car.centreSplit` | number | 0 to 1 | fraction | at once | - |
| Centre preload | `car.centrePreload` | number | 0 to 5000 | torque | at once | - |
| Centre viscous | `car.centreKSpeed` | number | 0 to 500 | N m s/rad | at once | - |
| Centre torque bias | `car.centreKTorque` | number | 0 to 1 | fraction | at once | - |
| Centre locked | `car.centreLocked` | switch | - | - | at once | - |
| Front preload | `car.frontPreload` | number | 0 to 5000 | torque | at once | - |
| Front viscous | `car.frontKSpeed` | number | 0 to 500 | N m s/rad | at once | - |
| Front torque bias | `car.frontKTorque` | number | 0 to 1 | fraction | at once | - |
| Front locked | `car.frontLocked` | switch | - | - | at once | - |
| Rear preload | `car.rearPreload` | number | 0 to 5000 | torque | at once | - |
| Rear viscous | `car.rearKSpeed` | number | 0 to 500 | N m s/rad | at once | - |
| Rear torque bias | `car.rearKTorque` | number | 0 to 1 | fraction | at once | - |
| Rear locked | `car.rearLocked` | switch | - | - | at once | - |
| Live rear axle | `car.liveAxle` | switch | - | - | at once | - |

### B: Aero and brakes (8)

Drawn today: the drag and downforce arrows.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Drag area (Cd A) | `car.cdA` | number | 0.2 to 12 | area | at once | - |
| Downforce area (Cl A) | `car.clA` | number | -2 to 5 | area | at once | - |
| Downforce on the front | `car.aeroBalance` | number | 0 to 1 | fraction | at once | - |
| Brakes | `car.brakeDecel` | number | 0.3 to 2.5 | g | at once | - |
| Brake bias to the front | `car.brakeBias` | number | 0.3 to 0.9 | fraction | at once | - |
| ABS | `car.abs` | switch | - | - | at once | - |
| Drag area tucked in | `car.cdATuck` | number | 0.1 to 1.5 | area | at once | - |
| Air system | `car.truckAir` | switch | - | - | at once | - |

### C: Gearbox behaviour and aids (21)

Drawn today: the driveline names the box.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Vehicle | `car.kind` | choice of 3 | 0 to 2 | - | at once | - |
| Gearbox | `car.gearbox` | choice of 6 | 0 to 5 | - | at once | - |
| Clutch capacity | `car.clutchTorque` | number | 0 to 20000 | torque | at once | - |
| Gearbox efficiency | `car.gearEfficiency` | number | 0.8 to 1 | fraction | at once | - |
| Shift time | `car.shiftTime` | number | 0.05 to 1 | time | at once | - |
| Converter capacity | `car.converterK` | number | 5 to 40 | rad/s/sqrt(N m) | at once | - |
| Stall torque ratio | `car.converterRatio` | number | 1 to 3 | ratio | at once | - |
| Coupling point | `car.couplingPoint` | number | 0.6 to 0.95 | fraction | at once | - |
| Lock-up clutch | `car.lockUp` | switch | - | - | at once | - |
| CVT belt efficiency | `car.cvtEfficiency` | number | 0.8 to 1 | fraction | at once | - |
| Pro tree | `car.proTree` | switch | - | - | at once | - |
| Chain efficiency | `car.chainEfficiency` | number | 0.85 to 1 | fraction | at once | - |
| Driveline lash | `car.chainLash` | number | 0 to 0.25 | rad | at once | - |
| Slipper clutch | `car.slipper` | switch | - | - | at once | - |
| Slipper's back torque | `car.slipperTorque` | number | 0.05 to 1 | fraction | at once | - |
| Quickshifter | `car.quickshifter` | switch | - | - | at once | - |
| Quickshift cut | `car.quickshiftCut` | number | 0.02 to 0.12 | time | at once | - |
| Auto-blipper | `car.autoBlip` | switch | - | - | at once | - |
| Wheelie control | `car.wheelieControl` | choice of 3 | 0 to 2 | - | at once | - |
| Wheelie held at | `car.wheelieAngle` | number | 0 to 40 | deg | at once | - |
| Dry clutch | `car.clutchDry` | switch | - | - | at once | - |

## LISTEN (16 values, 3 groups)

### A: Where you stand (5)

Drawn today: the plan, dragged there today.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Windows | `sound.windows` | number | 0 to 1 | fraction | at once | - |
| Listener across | `sound.listenerX` | number | -60 to 60 | length | at once | - |
| Listener along | `sound.listenerY` | number | -60 to 60 | length | at once | - |
| Listener height | `sound.listenerZ` | number | 0.1 to 10 | length | at once | - |
| Listener facing | `sound.facing` | number | -180 to 180 | deg | at once | - |

### B: Place and camera (5)

Drawn today: the plan.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| View | `sound.view` | choice of 5 | 0 to 4 | - | engine remade | - |
| Camera | `sound.camera` | choice of 8 | 0 to 7 | - | at once | - |
| Place | `sound.place` | choice of 5 | 0 to 4 | - | at once | - |
| Engine place | `sound.enginePlace` | choice of 3 | 0 to 2 | - | at once | - |
| Ground | `sound.ground` | choice of 3 | 0 to 2 | - | at once | - |

### C: Levels (6)

Drawn today: nothing.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Distance | `sound.distance` | number | 0 to 1 | fraction | at once | - |
| Room | `sound.room` | number | 0 to 1 | fraction | at once | - |
| Level | `sound.level` | number | -24 to 12 | dB | at once | - |
| Intake | `sound.intake` | number | 0 to 1 | fraction | at once | - |
| Mechanical | `sound.mechanical` | number | 0 to 1 | fraction | at once | - |
| Auto level | `sound.autoLevel` | choice of 2 | 0 to 1 | - | at once | - |

## On every workspace (10 values, 1 group)

### C: Simulation models (10)

Drawn today: words on each stage.

| Value | Field | Type | Range | Unit | Heard | Bake |
|---|---|---|---|---|---|---|
| Wall heat | `engine.wallHeat` | choice of 2 | 0 to 1 | - | engine remade | cam |
| Valvetrain model | `valve.model` | choice of 2 | 0 to 1 | - | engine remade | cam (set aside) |
| Induction model | `intake.model` | choice of 2 | 0 to 1 | - | engine remade | spark, cam (set aside) |
| Model | `boost.model` | choice of 2 | 0 to 1 | - | engine remade | spark, cam (set aside) |
| Exhaust model | `exhaust.model` | choice of 2 | 0 to 1 | - | engine remade | spark, cam (set aside) |
| Combustion model | `fuel.model` | choice of 2 | 0 to 1 | - | engine remade | spark, cam (set aside) |
| ECU model | `ecu.model` | choice of 2 | 0 to 1 | - | engine remade | - (set aside) |
| Vehicle model | `car.model` | choice of 2 | 0 to 1 | - | engine remade | - |
| Listener | `sound.model` | choice of 2 | 0 to 1 | - | engine remade | - |
| Mechanical voices | `voices.model` | choice of 2 | 0 to 1 | - | engine remade | - |
