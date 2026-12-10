# Every read of ecu.redRpm under sim/, for item 19's cap and X-059's mend (B) (D, engine.fm's owner; 10 Dec, 22:5x UTC)

The lead asked on 10 Dec (22:37), with X-059 ruled: item 19's cap lowers `ecu.redRpm` to a governed diesel's high idle,
and mend (B) keeps `redRef` (the redline before the cap). Which readers should FOLLOW `redRef`, and which should STAY on
the capped `ecu.redRpm`?

**The rule I read by:**
- A reader that sizes or scales the hardware (the turbo, the pump's timing, the gearing, a load curve) **FOLLOWS** `redRef`.
- A reader that is about the speed the engine may reach (the panel, the keys, the shift points, a guard) **STAYS**.

Read on 240e41e8 (`grep -rn redRpm sim`), sim/ref/ left out. Where the cap is 0 (every build but a governed diesel),
`redRef == redRpm` and every row is unchanged to the bit.

**Measured: nothing on this page.** It is a reading of the code. The steward's three hunks had not reached me at the time
of writing.

## sim/engine.fm (mine)

| line | reader | word | why |
|---|---|---|---|
| :440 | `ecu.redRpm = ecu.redlineFor(...)` | (writer) | (B) sets `redRef` beside it, without the cap |
| :496, :1566 | `showRed` (the panel) | STAY | the needle's red is where the engine stops |
| :526, :1692 | `boost.designSpeed(...)`, a diesel with no `ratedSpeed` | **FOLLOW** | the machine's design speed is its size (N2's note). No shipped build moves: all state a rated speed |
| :528, :1694 | `boost.applyMachine(..., ecu.redRpm, ...)` → machine.fm:464 (spark), **:561 a supercharger's drive ratio** | **FOLLOW** | the machine's sizing. :561 is a fourth reader past N2's three: a governed diesel with a supercharger would re-gear its blower |
| :956 | `car.drive16(..., ecu.redRpm, ...)` | **SPLIT, see below** | the gearing (FOLLOW) and the shift speeds (STAY) share one argument |
| :964 | `hd.control16(..., ecu.redRpm, ...)` → heavy.fm:201 `rated` fallback, then `highIdle = rated x (1 + droop)` | **FOLLOW** | otherwise it is **circular**: the cap is the high idle, and an unstated high idle is reckoned from a rated speed that falls back to the capped redline. No shipped build moves (all three state `ratedSpeed`) |
| :988 | `mRef` (the reference turbo's flow scale) | FOLLOW | N2's (B) |
| **:990** | `boost.control(..., crank.rpm / ecu.redRpm, ...)` | **FOLLOW** | **a second read on the same call as :988, not in N2's list**: the reference turbo's speed ratio (sim/ref/engine.fm:1478, the same pair). Leave it and (B) still moves the boost |
| :1059 | `vt.control16(..., ecu.redRpm, ...)` → valvetrain lab.control | FOLLOW | the valvetrain's hardware. Moves only under valve.model 1 on a governed build |
| :1069, :1097 | the voices' `exh.mdot / mRef` | FOLLOW | N2's (B) |
| **:1521** | `voicesInputs(..., 1.2 vTotal ecu.redRpm / 120 x 0.9)`, the prime path | **FOLLOW** | **the same mRef written out again, not in N2's list.** Leave it and the voices at rest (prime) and while running disagree |
| :1204, :1436 | `mech.torques(..., ecu.redRpm, ...)` → mechanics.fm:35 `tl = load x idleTq x (0.15 + 0.85 (rpm/red)^2)` | FOLLOW | the LOAD dial's curve is a brake's, not the governor's. Moves only with `set.load` != 0 |
| :1930 | `tel.engine.redline` | STAY | X-057's case reads the capped value (k-item19.md: 245.02 → 210.94 rad/s) |
| :2017 | `guard()` bound, 5 x redline | STAY | a sanity bound; either value works |

## Outside engine.fm (others' files: named for the steward and the owners)

| file:line | reader | word | why |
|---|---|---|---|
| **combustion.fm:239** | a diesel's start of injection, `4 + 14 min(rpm/red, 1.2)` | **FOLLOW** | the pump's advance curve is hardware. **It moves the governed diesels' torque at every speed under the cap**: at 1200 rpm, 14 x (1200/2014 - 1200/2343) = +1.2 degrees earlier |
| **combustion.fm:283** | a diesel's burn duration, `4.5 + 2.5 min(rpm/red, 1)` | **FOLLOW** | the same: at 1200 rpm +0.21 degrees |
| combustion.fm:197 | a diesel's `droop`, the fuel taken away above red + 50 | STAY | this IS the cap's purpose: it fades the fuel at the governed high idle |
| combustion.fm:131, :162, :361 | pops, spark advance | (spark only) | not reached by a governed diesel |
| ecu.fm:144 | the keys' span, idle to redline | STAY | a key past the high idle would ask for a speed the engine can't reach |
| ecu.fm:233-235 | the spark limiter | (spark only) | — |
| ecu1.fm:166-197 | ecu.model 1's own `redRpm`, from `in->redBase` | — | it doesn't read `ecu.redRpm`. Say whether item 19's cap reaches it (the maps' axis, maps.fm:97, spans 1.1 x it) |
| **car.fm:216** (truck), **:234** (car), car.model 0's gearing | FOLLOW | car.model 0 regears **every drive16** (car.fm:741 calls configure). Under the cap the truck's final drive shortens 14 %. **On a governed truck under DRIVE this moves the gearing**: the engine dyno didn't see it |
| car.fm:760, :776 | model 0's downshift guard (0.97 x red), the paddle's speed | STAY | shift speeds are the reachable speed |
| vehicle.fm:304-309, :420, :456-467 (car.model 1, `redW`) | autoGearing's final drive | FOLLOW | the gearing, as above (`spec.autoGearing` 1 by default) |
| vehicle.fm:614 (`box.control(..., redW, ...)`), :728 (`wLaunch` 0.6 x red) | the shift schedule, launch | STAY | the reachable speed |
| heavy.fm:201 | (above, :964) | FOLLOW | — |

**The split at :956 and vehicle.fm's `configure(..., red)`:** one argument carries both. The mend (B) needs two:
- `redRef` for the gearing (car.fm:216/234; vehicle.fm:420/456-467);
- `ecu.redRpm` for the shift points and the launch.

Otherwise:
- if item 19 regears the truck, the truck's top speed falls;
- if the gearing reads `redRef` and the shift points do too, an automatic waits to upshift at 2343 rpm on an engine capped
  at 2014. **That one would be a hang.**

## The prediction (B) makes, and what would break it

N2's prediction 1 says "the three governed diesels at 1200, 1600, 1900 rpm, full pedal: identical to today's to the bit".
By this read that holds only if **all** of the following FOLLOW:
- :988, :990, :1069, :1097, :1521;
- combustion.fm:239 and :283.

With N2's three lines alone, :990's ratio, the injection timing and the burn still move. So I predict the dyno would
**not** be bit-identical. That is to be measured when the steward's hunks come, on the truck at 1200 rpm, with and without
the extra four.

In DRIVE, the gearing (the split above) moves the truck as well.
