# Real rotaries' published torque and power: the sources for the shared-port table

N1, 30 Dec (the lead's 09:45: reading only, no change to `sim/`). These are the figures the shared-port solve's table
compares the shipped rotaries against, before and after, so the owner can judge the change before anything lands.
**The solve is written and measured (31 Dec, on the owner's word): the table is `n1-runner-tally.md` section 9.**

Each figure is given with where it was read. Published ratings vary by market, model year and how they are stated, so
the spread is given where the sources disagree. None was checked against Mazda's own printed literature except where a
Mazda page is named.

## The four engines

| Engine | Car | Layout | Rated power | Rated torque | Where read |
|---|---|---|---|---|---|
| 13B-REW | RX-7 (FD), 1992 to 2002 | 2 × 654 cc, sequential twin turbos | 255 hp at 6500 rpm (the export figure); 239 hp and 265 PS (195 kW at 6500) for other markets and years | **294 N m at 5000 rpm** (the same in every source) | auto-data.net, RX-7 III (FD) 255 hp; carsales.com.au, RX-7 2000 RB-S; fastestlaps.com, RX-7 |
| 13B-MSP (RENESIS) | RX-8, 2003 to 2012 | 2 × 654 cc, side ports, naturally aspirated | 192 to 250 hp by tune (250 hp at 8500 rpm for the high-power version) | **211 to 216 N m**: 216 at 7500 rpm (high power), 211 at 5500 (2003 to 2005 lower versions) | auto-data.net, RX-8 1.3 Wankel 192/215/240/250 hp; Wikipedia, Mazda RX-8 |
| 20B-REW | Eunos Cosmo, 1990 to 1995 | 3 × 654 cc (1962 cc), sequential twin turbos | 280 PS at 6500 rpm (the Japanese makers' agreed cap; enthusiast sources say nearer 300) | **402 to 403 N m at 3000 rpm** (41.0 kgf m on the Japanese spec sheet) | motor-fan.jp, Eunos Cosmo 1990 archive; carsguide.com.au; motorverso.com, 20B engine |
| R26B | 787B, Le Mans 1991 | 4 × 654 cc (2616 cc), peripheral ports, variable intake, naturally aspirated | 700 PS at 9000 rpm (Mazda); 515 kW at 9000 (the R26B paper) | **608 N m at 6500 rpm** (62 kgf m, Mazda) | mazda.com, Le Mans R26B page; the R26B technical paper (SAE 920309 and its copy); Wikipedia, Mazda 787B |

## Which shipped build each is set beside

| Shipped build | What it is | The real engine beside it | How close the comparison is |
|---|---|---|---|
| `archetypes/rotary-twin-13` | 2 × 654 cc, 9.0:1, sequential twin turbos | 13B-REW | Close: the build's notes name it and quote 294 N m at 5000 |
| `archetypes/rotary-twin-na-side-port` | 2 × 654 cc, 10:1, side ports, 9000 rpm limiter | 13B-MSP (RENESIS) | Close: the build's notes name it |
| `engines/rotary-3` | a custom three-rotor, every other field at its default | 20B-REW by rotor count only | **Loose:** the build is not turbocharged and its notes name no engine. It shows the direction and size of the move, not a match |
| `engines/rotary-4` | a custom four-rotor, every other field at its default | R26B by rotor count only | **Loose:** both are naturally aspirated, but the R26B is a race engine at 9000 rpm with variable intake. Same caveat |
| `engines/ref-16-rotary-2` | the two-rotor on its own geometry | 13B-MSP, the nearest naturally aspirated two-rotor | Loose: a reference build, not a model of one engine |

The generic builds' displacement comes from the size dial (`engine.fm`:622 to 629: a rotary's litres over two
chambers, whatever its rotor count). So their sizes are read from the runs themselves when the table is made, not
assumed here to be 654 cc a rotor.

## What the table will hold, when the owner says go

For each shipped rotary on the joint path (`n1-runner-tally.md` §8): full-throttle torque and power at the real
engine's rated speeds, before (the tip) and after (the joint solve), beside the published figures above. The earlier
scratch figure (`n1-runner-tally.md` §7: the half-shift's factor at 0, N3's dyno row) moved full-throttle torque by 30 %
on `ref-16-rotary-2` and 27 % on `rotary-4`. The joint solve is predicted to land near those figures and not above them.

Sources:
- [auto-data.net: Mazda RX-7 III (FD) Wankel twin turbo 255 hp](https://www.auto-data.net/en/mazda-rx-7-iii-fd-wankel-twin-turbo-255hp-11128)
- [carsales.com.au: Mazda RX-7 2000 RB-S](https://www.carsales.com.au/research/mazda/rx-7/2000/rb-s/)
- [fastestlaps.com: Mazda RX-7](https://fastestlaps.com/models/mazda-rx-7)
- [auto-data.net: Mazda RX-8 1.3 Wankel 250 hp](https://www.auto-data.net/en/mazda-rx-8-1.3-wankel-250hp-11246)
- [auto-data.net: Mazda RX-8 1.3 Wankel 215 hp](https://www.auto-data.net/en/mazda-rx-8-1.3-wankel-215hp-11244)
- [Wikipedia: Mazda RX-8](https://en.wikipedia.com/wiki/Mazda_RX8)
- [motor-fan.jp: Mazda Eunos Cosmo (1990)](https://car.motor-fan.jp/article/10015912)
- [carsguide.com.au: three reasons why the Eunos Cosmo is better than the RX-7](https://www.carsguide.com.au/oversteer/three-reasons-why-the-Eunos-cosmo-is-better-than-the-RX-7-69696)
- [motorverso.com: 20B engine](https://motorverso.com/20b-engine/)
- [mazda.com: R26B, Le Mans](https://www.mazda.com/en/experience/mspr/motorsports/lemans/r26b/)
- [SAE 920309 (the R26B paper)](https://saemobilus.sae.org/content/920309/)
- [Wikipedia: Mazda 787B](https://en.wikipedia.org/wiki/Mazda_787B)
