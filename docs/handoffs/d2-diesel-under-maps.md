# A diesel under the Maps ECU: which blocks does it read? (D2; 10 Dec, 22:30 UTC by `date -u`)

This page answers the lead's question of 22:29, for U2's TUNE rule (docs/handoffs/u2-tune-dead-rows.md section 6, open
question 2). It is docs only. The sim tree is c9681433 (main's; the code read is the shipped sim, not item 15's).

## How a diesel's ECU path runs

The "how" first. Every block below is decided by one of these facts.

1. **Ecu1 computes every block for any fuel.** It runs `Ecu1::control` (sim/ecu/ecu1.fm:158-248) every 16 samples
   under ecu.model 1. A diesel is only told `in->gasoline = false` (sim/ecu/ecu.fm:339). What the engine then TAKES
   from it is decided in `Ecu::control1` (ecu.fm:358-377). For a diesel (`fuelUse != 0`) it takes:
   - **`throttle` = Ecu1's plate:** the pedal map's output, under the limiter's and traction's ceilings and over
     launch's floor (ecu.fm:360; ecu1.fm:219-220);
   - **`idleRpm` = Ecu1's idle target** (ecu.fm:361);
   - **`redRpm` = `redlineFor`:** the limiter's speed when stated (ecu.fm:367, :125-130);
   - **`bypass` = Ecu1's idle governor** (ecu.fm:368: "a diesel's idle governor: its fuel");
   - **`kRet` = knock's most retard** (ecu.fm:377).

   It does NOT take `trim`, `limiting`, `dfco` or `fuelCut` (ecu.fm:369-376, `if (fuelUse == 0)`). A diesel's fuel
   cuts are the reference control's (`control0`) and its governor's.
2. **The diesel's burn reads none of Ecu1's spark, lambda, knock or oxygen.** `Combustion::chargeDiesel`
   (combustion.fm:192-...) reads only these of the ECU: `throttle` (the lever), `bypass` (the idle fuel, 0.5 x bypass
   under model 1), `sinceStart`, `redRpm` (the droop), `trim` (the reference's, not model 1's, for a diesel: point 1),
   `fuelCut`, `state` and `timing` (spec.ecu.timing, both ECUs). No spark, no lambda target, no kRet, no `comb.oxygen`.
3. **A governed diesel** (spec.ecu.governor 1 or 2: hd.on, heavy.fm) passes the ECU's `throttle` to its governor as the
   driver's PEDAL (engine.fm:964, `hd.control16(..., ecu.throttle, ..., ecu.idleRpm, ecu.redRpm, ...)`; heavy.fm:271,
   :295). It sets the rack in place of the lever (`diesel.lever`, combustion.fm). So the pedal map, the limiter's
   ceiling and traction still reach it, as the pedal.
4. **The boost machine reads Ecu1's boost target, anti-lag and nitrous for any fuel** (engine.fm:999,
   `boost.control16(d16, ecu.boostTarget(), ecu.antiLag(), ecu.nitrous())`; machine.fm:394-396, :1017, :1176, :1282).
   It does so only when the machine is active (spec.boost.model Machine).
5. **The valvetrain reads Ecu1's cam targets and lift for any fuel** (engine.fm:1059-1060) when its own model has the
   phasers and the lift.

## Predictions, written before any run (22:30 UTC)

"Read" means moving the field moves the engine, given its gate open (on, the button or mode, a formula switch off).

| Maps block | field(s) | ungoverned diesel (large-diesel set to Maps) | governed diesel (archetypes/diesel-20-common-rail: Maps, Machine, Electronic) | decided at | by design or an item |
|---|---|---|---|---|---|
| Limiter | speed | READ (redline: the droop, the boost's size, the gearing) | READ (redline; the governor's rated when none stated) | ecu.fm:367, :125-130 | design |
| Limiter | kind, soft band, soft retard | not read (LIMIT_FUEL forced; its cut not taken) | not read | ecu1.fm:180; ecu.fm:369-376 | design: a diesel's governor limits it |
| Idle | speed | READ (the idle governor's target and fuel) | READ (heavy.fm's idle: `idleRpm`) | ecu.fm:361, :368; engine.fm:964 | design |
| Idle | cold fast idle | READ, halved for a diesel | READ | ecu1.fm:165 | design |
| Overrun | fuel, retard | not read (`dfco` not taken; retard is spark) | not read | ecu.fm:369-376 | design: the governor takes the fuel to ~0 above idle with the pedal up |
| Knock control | on, step, most, recover | not read (kRet unread by chargeDiesel) | not read | combustion.fm chargeDiesel | design: no spark to retard |
| Launch | on, speed | read only through the plate's floor (`launch.plateMin`), in drive with its button | the same, as the pedal | ecu1.fm:220 | partly; its retard and cut are not read: design |
| Launch | retard, flat-shift | not read (spark; spark cut) | not read | ecu1.fm:224; ecu.fm:369-376 | design |
| Traction | on, slip, pit limiter | READ through the plate's ceiling (in drive) | READ, as the pedal | ecu1.fm:220 | design |
| Anti-lag | on, from, to | READ if the machine is active (fuel to the housing); not read on the reference boost | READ (Machine) | engine.fm:999; machine.fm:1017 | an ITEM to weigh: real anti-lag is a spark engine's retard and richness |
| Anti-lag | retard, lambda | not read | not read | ecu1.fm:224-225 | design |
| Nitrous | on, from, gear | READ if the machine is active (mass and cooling into the charge); the diesel's burn ignores the oxygen | READ (Machine), the same | machine.fm:1176; combustion.fm (no oxygen in chargeDiesel) | an ITEM: nitrous on a diesel is real, and its oxygen is not burned here |
| Nitrous | retard, lambda | not read | not read | ecu1.fm:224-225 | design |
| Maps | spark (and its knock limit) | not read | not read | chargeDiesel | an ITEM to weigh: a diesel's map is its injection timing (spec.ecu.timing is read, a constant) |
| Maps | lambda | not read | not read | chargeDiesel | design: a diesel's mixture is its fuel, the smoke limiter (afc) caps it |
| Maps | boost | READ if the machine is active and its formula switch off | READ (Machine) | ecu.fm:458-463; machine.fm:1282 | design |
| Maps | cam in, cam ex, lift | READ if the valvetrain has phasers and lift (any fuel) | the same | engine.fm:1059-1060 | design |
| Maps | pedal | READ (the lever) | READ (the governor's pedal) | ecu1.fm:219 | design |
| Over-boost cut | | not read (`fuelCut` not taken) | not read | ecu.fm:369-376 | an ITEM to weigh: a real diesel's controller derates on over-boost |
| Timing | (spec.ecu.timing) | READ (the injection's start) | READ | chargeDiesel's soi | design |

Predicted against U2's finding (idle, overrun, anti-lag, nitrous, knock and the maps not moving): overrun, knock and
the spark and lambda maps agree. The idle speed, the pedal map and, with the Machine, the boost map, anti-lag and
nitrous SHOULD move a diesel. Where U2's run saw nothing, either its diesel state lacked the gate (the Machine, a
button, drive), or my reading is wrong: the measures below decide.

## The measures (22:31-22:34 UTC by `date -u`)

- **The probe** (local, `[.d2maps]`, not pushed): the build's own sim (c9681433), one field or one group moved alone
  against none moved. Free engine: started, 2 s at idle, 2 s at half pedal, 2 s at full, 1.5 s off. The engine's speed
  and the boost each block go into a hash. "MOVES" means the hash differs from the unmoved run's.
- **The two diesels:**
  - archetypes/diesel-20-common-rail: Maps, the Machine's boost, an electronic governor.
  - large-diesel set to Maps and stated at 300 K: the reference's boost, no governor. At its own 233 K a 1 s key
    does not start it.
- **A table is moved** by its formula switch off and a 2 x 2 table stated in full: nx 2, ny 2, x 0 and 1000, y 0 and
  10, every z the same (pedal 0.4, boost 30000 Pa, spark -10 degrees, lambda 0.8).

| moved | governed (diesel-20, Machine) | ungoverned (large-diesel, reference boost) | predicted | |
|---|---|---|---|---|
| limiter.speed (180 rad/s) | MOVES (full 4185 to 4045 rpm) | MOVES (full 2422 to 1741 rpm) | read | right |
| limiter.kind, soft, retard | same | same | not read | right |
| idle.speed (95 rad/s) | MOVES (idle 932 to 1016 rpm) | MOVES (780 to 1019) | read | right |
| idle.coldRise (0) | MOVES | MOVES | read | right |
| overrun.fuel, retard | same | same | not read | right |
| knock.on, step | same | same | not read | right |
| antiLag.on (window 50-400 rad/s), retard | same | same | READ with the Machine | **WRONG**, see below |
| spark, lambda, boost, pedal, cam, lift formula switch alone | same, every one | same | (the tables) | see below |
| table.pedal | MOVES (idle 932 to 1490 rpm) | MOVES | read | right |
| table.boost | MOVES (full's boost 60 to 38 kPa) | same | read with the Machine; not on the reference boost | right |
| table.spark | same | same | not read | right |
| table.lambda | same | same | not read | right |
| overBoost (1000 Pa) | same (the boost stood at 60 kPa) | same | not read | right |
| timing (8 degrees) | MOVES | MOVES | read | right |

**Not run, gated by what the probe does not make** (the bench has no gear, no buttons, no drive). These stand on the
code's reading in the table above:
- launch (its button);
- traction and its pit limiter (drive);
- nitrous (its button and a gear);
- cam in, cam ex and lift (the diesel-20's valvetrain has no phasers or lift control).

### What the measures add

1. **Anti-lag is read but lights nothing on a diesel.** The machine pools the fuel Ecu1 sends and lights it only
   while the turbine's housing is over 750 K (machine.fm:1023). A diesel's exhaust with the pedal up is far colder, so
   no change can follow. Strictly it is "read, and dead in practice". For TUNE: leave it out on a diesel, with the
   reason "a diesel's exhaust off the pedal is too cold for anti-lag to light". That is a physical fact, not an
   omission: real anti-lag is a spark engine's retarded, rich burn.
2. **A map's formula switch alone moves nothing on any fuel.** `EcuMaps::read` (maps.fm:131-136) falls back to the
   formula whenever the table is empty (`nx < 1 || ny < 1`). A shipped build's tables are empty. A table moves the
   engine only once its points are stated (nx, ny, x, y, z).
   - **This likely answers U2's open question 1** ("Maps' tables do not move the engine even with their formula
     switch off"): if its run moved z with nx and ny at 0, the read never reached the table. U2 to check against its
     script.
   - TUNE: the switch without a table says nothing to the engine, which is the editor's to make plain.

### For U2's rule: a diesel under Maps

- **Not read by design** (leave out, with the reason):
  - the limiter's kind, soft band and soft retard ("a diesel's governor limits its speed");
  - overrun's fuel and retard ("the governor takes the fuel off above idle");
  - knock control, whole ("no spark to retard");
  - anti-lag, whole ("a diesel's exhaust off the pedal is too cold to light it");
  - launch's retard and flat-shift ("spark");
  - nitrous's retard and lambda ("spark, mixture");
  - the spark map and its knock limit, and the lambda map ("no spark; the fuel is the governor's").
- **Read** (keep):
  - the limiter's speed;
  - idle speed and cold fast idle;
  - the pedal map;
  - the boost map (with the Machine);
  - the cam and lift maps (with phasers and lift);
  - launch (on, speed: the plate's floor);
  - traction (on, slip, pit: the plate's ceiling);
  - nitrous (on, from, gear: with the Machine);
  - timing.
- **Not read, and worth an item each** (for the lead to number or not):
  - **(i) the over-boost cut.** A diesel's controller derates on over-boost in real engines; here `fuelCut` is not taken
    for a diesel (ecu.fm:369-376). Small.
  - **(ii) the spark map has no diesel counterpart.** A diesel's injection timing is a map in a real controller; here
    only `spec.ecu.timing`, a constant, reaches it. Larger: a design question for the diesel's ECU, not a bug.
  - **(iii) nitrous on a diesel.** The machine adds the nitrous's mass and cooling, but `chargeDiesel` ignores the
    oxygen (`comb.oxygen`). It is a real use, so the gain is understated. Small.
- **Overrun's fuel cut, the idle speed and the torque ceiling,** the lead's examples:
  - the idle speed IS read (measured);
  - overrun is the governor's by design;
  - the torque and power ceilings are spec.ecu.torqueMax and powerMax, heavy.fm's, not Maps blocks: read when a
    governor is stated, under either ECU.
