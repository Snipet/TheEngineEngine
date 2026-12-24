# What the newer exhaust would make of the files that run the older (HEAT, 24 Dec 2026; measured only)

The lead's card of 09:26 UTC. 192 shipped files run the older exhaust: G's count, found again here. Each was run twice on the branch's simulator as shipped: once as it is, once with `exhaust.model` 1 and nothing else. **This page proposes nothing.**
The table, sorted by how much moves: `docs/measurements/sound/2026-12-24-older-newer-exhaust.md`; every octave: the `.csv` beside it.

## The answer

- **Under load they are very nearly the same engine.** At mid load and on a pull the level at the default view moves over 1 dB(A) on 9 of 156 different engines, 1.8 at most. Torque at full pedal goes up 0.9 % at the middle of the list, 2.7 % down to 9.6 % up at the ends.
- **What changes there is the top:** on a pull the octaves from 2 kHz up fall by 1 to 1.6 dB at the middle of the list, 3 to 4 on the big multi-cylinders.
- **At idle a few are not the same,** and this is where a person would notice: engines already hunting at idle hunt differently, one can stop, and the twins and fours of the bikes get an unsteady hiss.
- **It is not the muffler, the junctions or the end:** those are the older exhaust's own parts, built again. It is two pieces of physics the older one leaves out (below).
- **"Same or different" is not said here.** X's answer: its judge counts clicks, not likeness, and a threshold would be invented. The figures stand alone, beside what one degree of outside air does.

## Who the 192 are

- **None of the 31 archetypes is among them:** all run the newer exhaust. So "the archetypes first" had nobody in it, and all 192 were run instead of a sample.
- They are 104 whole builds (`engines/` 51, the root's 16, `cams/` 10, `combo/` 20, `listeners/` 4, `cars/` 3) and 88 parts, played as whole builds on the default car: 31 tunes, 29 cams, 28 cars.
- **They are 156 different engines.** 32 files, the default engine under different cars, render the same to the byte.
- `cams/compression-brake` never starts on either (known), so its row reads nothing.

## How far apart, against a yardstick

"Moves": the rms change over the octaves that count (within 30 dB of the loudest, A-weighted), the mean of idle, mid load and pull.

| moves | engines, of 156 |
|---|---|
| under 0.5 dB | 22 |
| 0.5 to 1 | 39 |
| 1 to 1.5 | 63 |
| 1.5 to 3 | 26 |
| over 3 | 6 |

**The yardstick:** 24 of them, on the older exhaust both times, with the outside air 1 K warmer: 0.30 dB at the middle, 1.8 at most. So most of the list moves a few times what a degree of weather does.
On the twelve that move most, five air temperatures on each exhaust: under load the two exhausts stand 0.3 to 3.6 dB apart where copies of either stand 0.1 to 0.5 apart. The difference is real, and small.

## The ones that differ most: all at idle

| file | what happens | copies (five airs unless said) |
|---|---|---|
| `cams/hot-street` | hunts at idle on both; on the newer it **can stop** | older: 0 stopped of 13, 842 to 1306 rpm; newer: **1 of 13**, the shipped air, the rest 869 to 1012 |
| `engines/rotary-3`, `rotary-4` | die or barely run at idle on both, as shipped (H2's) | rotary-3: older idles in 3 of 9 (877 to 914 rpm), newer in none; rotary-4: at 0 rpm: 2 of 5 on the newer, 1 of 5 on the older |
| `parts/cams/big-block-74-pushrod-v8` | +11 dB(A) in the shipped air | a chance: +11 in one of five, the other four as the older |
| `bike-naked-twin` | +2 dB(A) on the mean, louder above 500 Hz | unsteady on both |
| `engines/bike-i4-600`, `bike-v4-screamer`, `bike-twin-360` | the octaves from 500 Hz up rise by up to 16 dB, some runs and not others, far under the exhaust's own note | older: steady to 1 dB; newer: spread over 12 to 17 dB |
| `engines/inline-8` | the 125 Hz octave down 4.5 dB, the 31 Hz up 20 (from almost nothing) | the same in all five |

One of thirteen is one event: it does not say how often `hot-street` would stop.

## What makes it

The builder at its defaults draws the older exhaust's own pipes, muffler and ends (`docs/models/exhaust.md`). Two defaults of `sim/spec/exhaust.fm` add what the older one has not:

- **`portHeat`:** the ports' water-cooled walls cool the gas before the headers (Caton and Heywood).
- **`flowClose`:** the pipes are given what the valves let out on the mean; the older one gives them 5 to 20 % more.

Moves, dB, against the older (idle / mid / pull):

| file | newer | port cooling off | flow closing off | both off |
|---|---|---|---|---|
| `engines/ref-12-v8-cross` | 2.3 / 0.9 / 1.9 | 2.0 / 0.6 / 1.7 | 2.3 / 0.8 / 0.4 | 1.4 / 0.2 / 0.1 |
| `parts/tunes/v10-52` | 1.7 / 1.4 / 2.2 | 0.9 / 1.0 / 2.0 | 1.7 / 1.2 / 0.9 | 1.0 / 0.7 / 0.3 |
| `engines/v16-45` | 0.5 / 2.3 / 1.9 | 0.2 / 0.5 / 1.8 | 0.5 / 2.0 / 0.2 | 0.2 / 0.3 / 0.1 |
| `cars/awd-turbo-six` | 2.5 / 1.0 / 1.5 | 2.5 / 0.4 / 1.4 | 2.6 / 1.1 / 0.5 | 2.4 / 0.5 / 0.2 |
| `engines/bike-i4-600` | 6.6 / 0.5 / 0.5 | 0.3 / 0.1 / 0.3 | 1.1 / 0.5 / 0.4 | 0.3 / 0.2 / 0.1 |
| `engines/ref-08-inline-5` | 0.5 / 1.0 / 1.8 | 0.2 / 0.6 / 1.7 | 0.6 / 1.0 / 0.5 | 0.2 / 0.2 / 0.2 |

- **The pull's lost top is the flow closing; mid load is mostly the port cooling.**
- **The bike four's idle hiss** goes with the port cooling off; how the cooling makes it is not traced.
- **With both off, 0.1 to 0.7 dB is left under load.** At idle two of the six keep 1.4 and 2.4: not traced.
- The inline five's torque stays 2 to 3 % up with both off, so that is neither of them. Not traced.

## Limits

- One reading for each row; copies only for the twelve that move most, `hot-street` and `rotary-3`. An idle's row is one draw, and the big-block cam shows what that can mean.
- The bench and the engine dyno, warm, level road air; not in the car. Each file on its own listener: 187 of the 192 play the older one, whose own limiter and loudness stage are in the figures.
- A build's stored knock and cam tables were left as they are. A build really moved to the newer exhaust would be baked again, and its torque would then move by more or less than here.
- No click was looked for. X offers its combo judge for that.
- Nobody has listened to a pair.
