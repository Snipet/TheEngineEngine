# d-gear-start-tap: a tap of START in gear on a cold V8 can die (card D, 1 Jan): A CARD, NO FILE. For IE-1 and H2; LOW

**What:** `combo/pack/v8-pops-0-ecu` (its two sisters, 50 and 100, showed the same in a coarser sweep), on the Maps ECU, COLD, a gear in, a box that works its own clutch: idled 3 s and a
moment, stopped 4 s, START pressed and let go 0.15 s after, as the engine is taken as running: dead once in 12 moments. Measured, 1 Jan, `sim` c9aec5a3.

| 12 moments each | in neutral | in gear, this window | in gear, `main` |
|---|---|---|---|
| let go as it catches | 12 live | **11 live** | 0 |
| the key off for 0.2 s, START held 1 s | 12 | 12 | 5 |
| START held 3 s | 12 | 12 | 0 |

- The same with H2's starter and without it: its half second does not reach the Maps ECU.
- Warm, as the application starts an engine: 2700 starts of 2700 in gear live, over 300 builds (`d-starter-own-clutch.md`, its end). So a person meets this only on an engine left to go cold.

**What is owed: nothing but the words, and IE-1 has them:** "The engine did not start / Hold START until it runs" (the lead's reading). Held, it runs. IE-1 to say whether they come here, where the
engine is taken as running for a moment and then dies: I have not looked at a frame.

**It opens again** if a start HELD in gear fails on any build that starts held in neutral. Probe: `probes/d-gear-start.cpp.txt` (with its cold engine and twelve moments).
