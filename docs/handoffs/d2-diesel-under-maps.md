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
