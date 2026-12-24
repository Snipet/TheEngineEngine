# N3: the high idle after a restart, and ECONOMY against FULL

24 Dec, from 06:32 UTC (`date -u`). Asked by the lead. Measuring only: no code is proposed and no file but this page
is changed. Figures are MEASURED unless marked READ, one run each unless said.

**The tree:** sim 108c8099 (source hash 3252d30a5361488f at 96 kHz, 307f65391c388a04 with ECONOMY's define), host
5ee0c2b2, content 58040c4a, from frozen copies.

## 1. A stopped engine started again idles 500 to 700 rpm high, and stays there
**Owner: H2, the idle law** (`sim/ecu/idle.fm`, `IdleControl::control`). It is not ECONOMY: it is the same at both rates.

**The valve's integral is what is out.** It is left wound open by the stop, then latched:
1. Standing still, the speed is a whole idle under the target, so the integral climbs: 0.07 to 1 in some 2.5 s.
2. After the start it is held for 3 s (the law's own rule), then unwinds only while the smoothed speed is under the
   target + 500 rpm (READ).
3. The wound valve holds the engine above that. The integral freezes near 0.6, with the spark's trim at its floor, 0.3.

**The trace** (SimHost, 96 kHz, `first.json`, driving mode as the application opens, 288 K, key off 6 s; means of 1 s):

| | before | at the stand | 1 s after | 10 s | 40 s | 120 s |
|---|---|---|---|---|---|---|
| speed, rpm | 749 | 0 | 1317 | 1447 | 1448 | 1329 |
| **the valve's integral** | **0.066** | **1.00** | **1.00** | **0.65** | **0.65** | **0.57** |
| the valve | 0.066 | 1.00 | 0.73 | 0.30 | 0.30 | 0.28 |
| the spark's trim | 1.00 | 1.35 | 0.34 | 0.30 | 0.30 | 0.30 |
| the target, rpm | 750 | 750 | 750 | 750 | 750 | 750 |
| `ecu.state` | 2 | 0 | 2 | 2 | 2 | 2 |
| coolant, oil, walls, K | 368, 378, 455 | 367, 378, 451 | 368, 378, 450 | 368, 378, 452 | 370, 378, 455 | 372, 379, 458 |
| the two warm shares | 1, 1 | 1, 1 | 1, 1 | 1, 1 | 1, 1 | 1, 1 |

So the heat, the target, the state and the "warm" shares are all as they should be.

**The 31 archetypes** (driving mode, 96 kHz, key off 6 s, read 30 s after the restart; every first start is within 2 rpm of
its target):
- **20 latch,** 510 to 730 rpm over their target. Air-cooled six 1433, boxer four 1428, economy four 1266, flat-plane 3.9
  1548 and 4.5 1644, hot hatch 1480, inline five 1669, the two rotaries 1440 and 1352, straight-six 3.2 1373 and twin-turbo
  1327, turbo four 1448, roadster 1528, hot vee 1275, two-stage four 1577, V10 1581, V12 1580, V6 3.5 1213 and its pickup
  1270, VR6 1397.
- **8 come back,** in 5 to 12 s, after a peak 370 to 650 rpm over: the 7.4, 7.0, 5.7, 5.0 and supercharged 6.2 V8s, the 3.8
  V6, the kei triple, the one-litre triple.
- **The 3 diesels hold their speed,** within 3 s. Their integral winds up too (0.6 to 0.9), but READ: with the heavy governor
  on, the idle's fuel is that governor's own (heavy.fm:304), so nothing follows it.
- After 120 s: the inline five still 1670; the 5.7 V8 and the 2.0 diesel at their targets.

**What makes it, and what does not:**

| `first.json` | first start | after the restart, 60 s |
|---|---|---|
| driving, shipped tables, 96 / 48 kHz | 750 / 750 | 1348 / 1357 |
| driving, tables set aside, 96 / 48 kHz | 750 / 750 | 1421 / 1420 |
| bench, shipped tables, 96 / 48 kHz | 749 / 751 | 751 / 751 |
| bench, tables set aside, 96 / 48 kHz | 750 / 750 | **1402** / 750 |

- These are B's two readings in the window (1410 to 1435 with the tables set aside, 1350 to 1360 with them baked).
- **A stop of 1 s is enough** (1378 after 40 s; 1.5, 2 and 3 s: 1357, 1354, 1325).
- **A stall with the key on does the same.** The crank dragged to a stand, 6 s, then START: 1357 (`first.json`), 1517 (the
  roadster). The law does not ask why the engine stands.
- **How the key goes off does not matter:** 1 to 0 here; B's START held on the running engine gives the same.
- The pedal can clear it, or not: a hard blip (0.3 for 1.5 s) came back to 1328; a small one after it (0.05 for 2 s) to 751.
  One run.
