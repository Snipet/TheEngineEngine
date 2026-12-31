# Gate B, shard 2, and the click at the lift (N3, 31 Dec)

Machine: a 4-core Linux session. Tool for the gate: the release build's `ctest`. Tool for the trace: a scratch copy of the combo test, linked over the gate's own objects, playing the judge's own copies; it gives the row's 40 figures to the digit, and its audio is the same to the bit with the recorder on. Every figure is MEASURED unless marked READ. Nothing in `sim/`, `tests/` or `content/` was changed; the trial copies are scratch, not proposals.

## 1. The shard

- Tree ebad0742 (`sim` d872f13f), alone on the machine, nothing run again. 12:31:44 to 13:41:57 UTC, 70.2 minutes.
- 70 entries: 66 passed, 1 failed, 3 skipped (`combo.switch` 11, 12 and 13: the program has 11 switches).
- **The red:** triples 12 of 16, boost+fuel+car / turbo-six-mild / pull / lift. Excess 4.43 of 2.4772; 40 copies: median 1.18 of the bound, interval 1.08 to 1.25, 30 over. Five engines off the line: 0.88 0.98 0.50 0.97 0.49, none over. Now filed as X-097.
- Six NEAR rows and one "bimodal" warning went to the lead and X by message.

## 2. Is it D's clutch file? No: an old click that the script's timing used to miss

- At the script's own timing, D's file out (`sim` 4426ef63): 0 of 40 copies over, median 0.65. In: 30 of 40. With the clutch on the estimate throughout: over too (15 copies, median 1.21).
- The clutch is shut at the lift on both trees, slip 0.00, 4,030 to 4,090 rpm.
- **Both upshifts moved** by 12.3 ms + 25 ms x k, k 0 to 23, three copies each (0, -0.030, +0.030 K):

| | file out | file in |
|---|---|---|
| nominal copies over | 4 of 24 | 4 of 24 |
| all plays over | 11 of 72 | 14 of 72 |
| median, largest excess | 1.43, 4.22 | 1.46, 4.76 |

- No rise this set can show. D's own set (144 timings) reads 34 and 43 over 2.41.
- **A guess of mine that was wrong:** that the crank's angle at the lift decides it. The lift moved through one whole cycle (ten steps of 3 ms, 10 copies each): 80 of 100 over with the file, 5 of 100 without.

## 3. Where the click starts: the wastegate opening at the lift

**The chain, on the script's timing (the nominal copy, 4.43):**
1. The build has no boost target, so the gate works on its spring alone (70 kPa; the loop's duty reads 0). Floored from 8.8 to 10.5 s the boost never settles: it swings between 59 and 84 kPa, the housing between 93 and 200 kPa over the outside, the gate between 0.01 and 0.58, every 0.34 to 0.45 s. The same on 4426ef63.
2. At 10.5 s the lift finds the gate all but shut (0.01) and the housing near the top of its swing (180 kPa, rising to 207).
3. The throttle shuts. The pressure before it rises (63 to 87 kPa), which pushes the gate from 0.01 to 0.44 in 100 ms, most of it between 10.55 and 10.59 s.
4. The housing empties through the gate into the downpipe, and a front comes out of the downpipe's far end 3.2 ms before the click, then through the muffler to the tail. In the sound it is one step of 0.56 in a sample, about 0 to 0.8 in two.

On 4426ef63 at the same timing the lift finds the housing at 113 kPa and the gate stays under 0.1: no click.

To run the timings again: `docs/handoffs/probes/n3-lift-click/`.

**Taken apart** (the seven timings where B is worst, three copies each, 21 plays; bound 2.4772):

| | over | median | largest |
|---|---|---|---|
| as it is | 16 of 21 | 3.01 | 4.76 |
| the gate held from 10.5 s where it stood | 1 | 1.24 | 2.51 |
| the gate held shut from 10.5 s | 0 | 1.22 | 1.51 |
| the gate set to 0.45 from 10.5 s | 3 | 2.01 | 2.69 |
| the blow-off valve's area nought from 10.5 s | 18 | 3.29 | 4.72 |
| valve.model on | 13 | 2.80 | 4.12 |
| exhaust.model on | 16 | 3.01 | 4.76 |
| the downpipe's steepening off | 8 | 2.33 | 4.03 |
| the primaries' and collectors' steepening off | 11 | 2.58 | 3.74 |
| all steepening off | 6 | 2.10 | 3.83 |

- **The gate is the cause:** the runs are the same until 10.5 s and only the gate differs after it.
- **The steepening sharpens the front; it does not make it.**
- exhaust.model on changes nothing: a turbo with boost.model on already brings the builder's exhaust in (READ, `exhaust.fm`, `wanted()`).
- The exhaust soloed gives 4.42 at the same sample; every other source alone is under 1.4.

**Over all 24 timings** (a change made from the start also moves the swing, so the seven worst timings are not a fair test of it):

| | plays over | median | largest |
|---|---|---|---|
| as it is | 14 of 72 | 1.46 | 4.76 |
| boost.model off (nominal copies) | 0 of 24 | 1.3 | 1.71 |
| fuel.model off (two copies) | 8 of 48 | 1.4 | 3.46 |
| all steepening off | 7 of 72 | 1.33 | 3.83 |
| the exhaust's pipes before the turbine at their own pressure (my trial of `n3-turbine-loss.md`) | 0 of 72 | 1.65 | 2.48 |

- fuel.model off still has it, at other timings: D's reading holds.
- **`g-pipe-mean`:** my trial of that law, not G's file, takes every play under the bound; the largest, 2.48, stands at it. The ordinary step is a little larger (median 1.65), so the front stands out less.
- **`g-steepening-high`:** not built, so not tried. With no steepening at all the click is halved, not gone, so that file alone should not be expected to cure it.

## 4. Is it heard?

By measure only; nobody has listened. On the nominal copy, in the whole mix:
- 5 ms about the click, A-weighted: 3.5 dB over the median of the 150 ms each side; from 2 to 12 kHz, 5.5 dB over. With the gate held the same moment is 10 dB lower.
- The loudest other 5 ms within 150 ms is as loud (0.5 dB over it, A-weighted), and the floored pull before it is louder still. Its peak, 0.82, is that of the pull (0.84).

So it is a single crack as loud as the pull was, in a moment when the engine is falling quiet. It may be heard; VER-G's ear decides.

**To hear it:** `turbo-six-mild` through `pull.json` with boost.model, fuel.model and car.model on: over on `sim` d872f13f (4.43, at 10.590 s), not over on `sim` 4426ef63 (1.66).

## 5. Is it like a real car? What is open

- READ in the code, not sourced: a gate on boost pressure does open when the throttle shuts on boost, so an opening at the lift is not wrong in itself.
- **The swing is the question:** a floored spring-gated turbo hunting by 25 kPa of boost every 0.4 s, the gate from shut to over half open. The code's own note (`machine.fm`, at `gateSpan`) tells of the same ringing on the turbo four and of the span widened against it. I have not checked it against a source, nor whether it stands at a held speed, nor on any other build.
- It decides whether the lift clicks, so it belongs to the boost's owner first; the pipes' pressure is G's.

## 6. The rows whose step moved from 1d41b0ad to B (for X)

28 of 149 rows with car.model on (27 of the 139 that name it, and 1 of the 10 named "all"), none of 403 with it off. 11 rose, 17 fell. The step is the whole run's largest; the log does not say at which event, so lifts and shifts cannot be told apart from it. The excess may move by the judge's own change as well.

| row | step, 1d41b0ad | step, B | excess of bound, 1d41b0ad | excess of bound, B |
|---|---|---|---|---|
| boost+fuel+car / turbo-six-mild / pull | 8.3 | 13.3 | 1.83 of 2.47 | 4.43 of 2.48 |
| valve+fuel+car / turbo-six-mild / pull | 11.0 | 12.4 | 1.59 of 2.47 | 2.17 of 3.03 |
| valve+ecu+car / turbo-v8-dual / pull | 13.9 | 15.0 | 3.17 of 3.14 | 3.17 of 4.28 |
| wallHeat+boost+car / turbo-six / pull | 8.1 | 8.9 | 2.04 of 2.44 | 2.30 of 2.59 |
| intake+boost+car / turbo-v8-dual / pull | 8.6 | 9.4 | 2.22 of 2.77 | 2.32 of 3.38 |
| exhaust+car+voices / turbo-six-mild / pull | 23.2 | 23.6 | 1.56 of 2.60 | 2.17 of 2.98 |
| fuel+car / turbo-six / pull | 9.9 | 10.3 | 1.79 of 2.44 | 2.25 of 2.87 |
| wallHeat+boost+car / small-four / pull | 10.8 | 11.2 | 1.68 of 2.83 | 1.90 of 2.59 |
| custom+intake+car / turbo-v8-dual / pull | 11.8 | 12.2 | 2.73 of 3.14 | 2.79 of 3.80 |
| valve+ecu+car / small-four / pull | 15.2 | 15.3 | 2.74 of 2.49 | 2.75 of 2.97 |
| valve+fuel+car / v8 / pull | 8.0 | 8.1 | 1.81 of 2.88 | 2.20 of 3.50 |
| exhaust+car+voices / turbo-v8-dual / pull | 15.7 | 15.6 | 2.84 of 3.14 | 2.80 of 4.31 |
| wallHeat+car+sound / turbo-v8-dual / pull | 14.1 | 14.0 | 3.04 of 3.14 | 3.45 of 4.26 |
| valve+ecu+car / v8 / pull | 13.3 | 13.2 | 2.24 of 3.01 | 2.19 of 2.56 |
| valve+fuel+car / small-four / pull | 10.6 | 10.4 | 1.91 of 2.38 | 1.48 of 2.44 |
| ecu+car+voices / small-four / pull | 14.2 | 14.0 | 1.64 of 2.49 | 1.53 of 2.30 |
| custom+valve+car / v8 / pull | 8.1 | 7.8 | 2.28 of 3.01 | 1.50 of 2.39 |
| custom+valve+car / turbo-v8-dual / pull | 12.5 | 12.2 | 2.71 of 3.14 | 2.71 of 3.80 |
| wallHeat+boost+car / v8 / pull | 11.4 | 10.8 | 2.35 of 3.01 | 1.66 of 2.39 |
| wallHeat+car+sound / large-diesel / pull | 13.2 | 12.5 | 2.62 of 2.31 | 1.51 of 2.41 |
| all / turbo-v8-dual / soak | 12.3 | 11.6 | n/a | n/a |
| boost+fuel+car / small-four / pull | 11.5 | 10.6 | 1.90 of 2.73 | 1.41 of 2.30 |
| intake+boost+car / v8 / pull | 11.7 | 10.3 | 2.67 of 3.18 | 2.33 of 3.46 |
| wallHeat+car+sound / turbo-six-mild / pull | 13.3 | 11.7 | 2.25 of 2.65 | 1.85 of 2.98 |
| exhaust+car+voices / v8 / pull | 11.7 | 10.0 | 2.66 of 3.61 | 1.74 of 2.56 |
| boost+ecu+car / v8 / pull | 19.3 | 16.3 | 2.56 of 3.01 | 1.82 of 2.39 |
| ecu+car / v8 / dog-box | 26.8 | 22.7 | 1.69 of 2.04 | 1.95 of 2.85 |
| ecu+car+voices / v8 / pull | 19.4 | 13.8 | 3.43 of 3.61 | 2.68 of 3.46 |

The rise of 5.0 stands alone: the next is 1.4. So this row is one timing crossing an edge, not the tail of a shift that touches every pull.

## 7. Every row with car.model in shard 2 (for X)

Columns: switches, build, scenario, step, dc, excess, bound, verdict.

```
custom+valve+car small-four tour 14.1 0.0009 3.17 4.50 ok
custom+valve+car small-four pull 10.4 0.0005 1.69 2.44 ok
custom+valve+car v8 tour 9.1 0.0035 1.64 2.70 ok
custom+valve+car v8 pull 7.8 0.0010 1.50 2.39 ok
custom+valve+car turbo-six tour 12.0 0.0022 1.62 2.78 ok
custom+valve+car turbo-six pull 13.0 0.0010 1.90 2.47 ok
custom+valve+car large-diesel tour 6.5 0.0003 1.66 2.73 ok
custom+valve+car large-diesel pull 8.3 0.0014 2.30 3.09 ok
custom+valve+car turbo-v8-dual tour 13.4 0.0052 2.48 2.80 ok
custom+valve+car turbo-v8-dual pull 12.2 0.0062 2.71 3.80 ok (known findings only)
custom+valve+car turbo-six-mild tour 12.3 0.0026 1.59 2.53 ok
custom+valve+car turbo-six-mild pull 16.6 0.0007 1.85 3.03 ok
valve+fuel+car small-four tour 11.8 0.0003 1.96 2.83 ok
valve+fuel+car small-four pull 10.4 0.0001 1.48 2.44 ok
valve+fuel+car v8 tour 9.4 0.0011 1.71 3.10 ok
valve+fuel+car v8 pull 8.1 0.0012 2.20 3.50 ok
valve+fuel+car turbo-six tour 13.2 0.0001 2.31 3.93 ok
valve+fuel+car turbo-six pull 11.5 0.0008 1.97 2.87 ok
valve+fuel+car large-diesel tour 7.7 0.0002 1.97 2.73 ok
valve+fuel+car large-diesel pull 7.2 0.0015 1.38 2.41 ok
valve+fuel+car turbo-v8-dual tour 10.6 0.0021 1.93 2.80 ok
valve+fuel+car turbo-v8-dual pull 16.5 0.0046 3.37 4.23 ok
valve+fuel+car turbo-six-mild tour 13.4 0.0005 2.77 4.56 ok
valve+fuel+car turbo-six-mild pull 12.4 0.0010 2.17 3.03 ok
exhaust+car+voices small-four tour 14.6 0.0001 1.71 2.93 ok
exhaust+car+voices small-four pull 10.4 0.0001 1.42 2.30 ok
exhaust+car+voices v8 tour 12.5 0.0018 2.75 3.86 ok
exhaust+car+voices v8 pull 10.0 0.0015 1.74 2.56 ok
exhaust+car+voices turbo-six tour 10.8 0.0006 2.14 3.02 ok
exhaust+car+voices turbo-six pull 16.9 0.0008 1.93 2.87 ok
exhaust+car+voices large-diesel tour 14.9 0.0008 2.06 2.74 ok
exhaust+car+voices large-diesel pull 9.0 0.0021 1.83 2.78 ok
exhaust+car+voices turbo-v8-dual tour 14.3 0.0019 1.76 2.80 ok
exhaust+car+voices turbo-v8-dual pull 15.6 0.0034 2.80 4.31 ok
exhaust+car+voices turbo-six-mild tour 16.4 0.0006 2.55 3.05 ok
exhaust+car+voices turbo-six-mild pull 23.6 0.0005 2.17 2.98 ok
wallHeat+boost+car small-four tour 12.7 0.0002 1.79 2.83 ok
wallHeat+boost+car small-four pull 11.2 0.0002 1.90 2.59 ok
wallHeat+boost+car v8 tour 13.6 0.0011 2.07 3.23 ok
wallHeat+boost+car v8 pull 10.8 0.0013 1.66 2.39 ok
wallHeat+boost+car turbo-six tour 8.5 0.0016 1.60 2.88 ok
wallHeat+boost+car turbo-six pull 8.9 0.0001 2.30 2.59 ok
wallHeat+boost+car large-diesel tour 7.0 0.0005 1.90 2.74 ok
wallHeat+boost+car large-diesel pull 7.9 0.0014 1.72 2.78 ok
wallHeat+boost+car turbo-v8-dual tour 10.9 0.0001 2.24 2.99 ok
wallHeat+boost+car turbo-v8-dual pull 9.8 0.0002 1.95 3.38 ok
wallHeat+boost+car turbo-six-mild tour 9.3 0.0011 2.65 4.57 ok
wallHeat+boost+car turbo-six-mild pull 8.9 0.0028 1.53 2.47 ok
valve+ecu+car small-four tour 11.8 0.0003 1.76 2.85 ok
valve+ecu+car small-four pull 15.3 0.0002 2.75 2.97 ok
valve+ecu+car v8 tour 9.6 0.0017 1.86 3.22 ok
valve+ecu+car v8 pull 13.2 0.0012 2.19 2.56 ok
valve+ecu+car turbo-six tour 11.1 0.0009 2.07 2.83 ok
valve+ecu+car turbo-six pull 14.3 0.0008 1.62 2.58 ok
valve+ecu+car large-diesel tour 6.7 0.0007 1.57 2.73 ok
valve+ecu+car large-diesel pull 8.1 0.0012 1.65 1.93 ok
valve+ecu+car turbo-v8-dual tour 11.3 0.0025 2.02 2.73 ok
valve+ecu+car turbo-v8-dual pull 15.0 0.0036 3.17 4.28 ok
valve+ecu+car turbo-six-mild tour 11.6 0.0010 2.15 3.06 ok
valve+ecu+car turbo-six-mild pull 20.0 0.0005 1.46 2.47 ok
intake+boost+car small-four tour 13.5 0.0001 1.92 2.85 ok
intake+boost+car small-four pull 9.7 0.0001 1.78 2.44 ok
intake+boost+car v8 tour 12.6 0.0013 1.62 2.70 ok
intake+boost+car v8 pull 10.3 0.0011 2.33 3.46 ok
intake+boost+car turbo-six tour 9.1 0.0020 2.09 3.02 ok
intake+boost+car turbo-six pull 8.8 0.0003 1.78 2.59 ok
intake+boost+car large-diesel tour 6.5 0.0004 1.84 3.04 ok
intake+boost+car large-diesel pull 9.0 0.0007 1.84 3.09 ok
intake+boost+car turbo-v8-dual tour 8.6 0.0004 2.26 2.73 ok
intake+boost+car turbo-v8-dual pull 9.4 0.0006 2.32 3.38 ok
intake+boost+car turbo-six-mild tour 9.7 0.0010 2.70 2.94 ok
intake+boost+car turbo-six-mild pull 9.0 0.0025 1.50 2.47 ok
boost+ecu+car small-four tour 14.4 0.0003 1.90 2.85 ok
boost+ecu+car small-four pull 10.2 0.0002 1.57 2.59 ok
boost+ecu+car v8 tour 12.1 0.0017 3.47 4.69 ok
boost+ecu+car v8 pull 16.3 0.0014 1.82 2.39 ok
boost+ecu+car turbo-six tour 8.9 0.0013 2.34 3.02 ok
boost+ecu+car turbo-six pull 9.0 0.0004 1.96 2.59 ok
boost+ecu+car large-diesel tour 7.3 0.0005 1.55 2.57 ok
boost+ecu+car large-diesel pull 8.7 0.0008 1.83 2.80 ok
boost+ecu+car turbo-v8-dual tour 9.4 0.0005 1.67 2.73 ok
boost+ecu+car turbo-v8-dual pull 12.3 0.0003 1.98 3.38 ok
boost+ecu+car turbo-six-mild tour 10.4 0.0013 2.51 3.05 ok
boost+ecu+car turbo-six-mild pull 8.6 0.0029 2.37 2.98 ok
wallHeat+car+sound small-four tour 11.3 0.0001 2.10 2.77 ok
wallHeat+car+sound small-four pull 11.4 0.0000 1.64 2.44 ok
wallHeat+car+sound v8 tour 9.4 0.0001 1.65 2.70 ok
wallHeat+car+sound v8 pull 10.1 0.0005 2.16 3.46 ok
wallHeat+car+sound turbo-six tour 13.3 0.0002 3.00 3.93 ok
wallHeat+car+sound turbo-six pull 11.0 0.0001 1.92 2.87 ok
wallHeat+car+sound large-diesel tour 14.6 0.0000 1.72 2.91 ok
wallHeat+car+sound large-diesel pull 12.5 0.0002 1.51 2.41 ok
wallHeat+car+sound turbo-v8-dual tour 10.7 0.0001 2.01 2.80 ok
wallHeat+car+sound turbo-v8-dual pull 14.0 0.0008 3.45 4.26 ok
wallHeat+car+sound turbo-six-mild tour 13.4 0.0003 1.83 3.00 ok
wallHeat+car+sound turbo-six-mild pull 11.7 0.0001 1.85 2.98 ok
fuel+car v8 tour 10.9 0.0014 2.73 4.69 ok
fuel+car turbo-six pull 10.3 0.0009 2.25 2.87 ok
exhaust+car v8 tour 12.5 0.0018 2.74 3.86 ok
exhaust+car turbo-six pull 16.9 0.0008 1.95 2.87 ok
ecu+car v8 dog-box 22.7 0.0014 1.95 2.85 ok
ecu+car v8 wet-rolling-traction-off 20.8 0.0015 3.93 2.89 ok (known findings only)
ecu+car v8 wet-rolling-traction-on 20.0 0.0007 3.13 2.89 ok (known findings only)
custom+intake+car small-four tour 11.8 0.0007 2.85 4.48 ok
custom+intake+car small-four pull 9.7 0.0003 1.94 2.89 ok
custom+intake+car v8 tour 11.4 0.0027 2.64 4.67 ok
custom+intake+car v8 pull 8.0 0.0010 1.84 2.39 ok
custom+intake+car turbo-six tour 12.6 0.0023 1.86 2.88 ok
custom+intake+car turbo-six pull 15.0 0.0009 1.62 2.52 ok
custom+intake+car large-diesel tour 12.4 0.0007 1.96 2.74 ok
custom+intake+car large-diesel pull 8.2 0.0023 1.63 2.93 ok
custom+intake+car turbo-v8-dual tour 16.0 0.0045 2.04 2.99 ok
custom+intake+car turbo-v8-dual pull 12.2 0.0058 2.79 3.80 ok (known findings only)
custom+intake+car turbo-six-mild tour 14.7 0.0027 2.16 3.05 ok
custom+intake+car turbo-six-mild pull 19.8 0.0007 2.04 2.98 ok
boost+fuel+car small-four tour 13.2 0.0002 1.75 2.77 ok
boost+fuel+car small-four pull 10.6 0.0001 1.41 2.30 ok
boost+fuel+car v8 tour 13.7 0.0010 2.38 3.23 ok
boost+fuel+car v8 pull 11.5 0.0014 2.79 3.55 ok
boost+fuel+car turbo-six tour 7.9 0.0013 1.79 2.88 ok
boost+fuel+car turbo-six pull 9.6 0.0001 1.74 2.52 ok
boost+fuel+car large-diesel tour 6.8 0.0005 1.84 3.04 ok
boost+fuel+car large-diesel pull 6.8 0.0014 1.77 2.80 ok
boost+fuel+car turbo-v8-dual tour 9.8 0.0002 2.31 2.73 ok
boost+fuel+car turbo-v8-dual pull 11.7 0.0006 2.53 4.04 ok
boost+fuel+car turbo-six-mild tour 10.2 0.0006 1.92 2.94 ok
boost+fuel+car turbo-six-mild pull 13.3 0.0020 4.43 2.48 FAILED
ecu+car+voices small-four tour 12.7 0.0002 2.72 4.52 ok
ecu+car+voices small-four pull 14.0 0.0002 1.53 2.30 ok
ecu+car+voices v8 tour 12.4 0.0020 1.70 2.70 ok
ecu+car+voices v8 pull 13.8 0.0014 2.68 3.46 ok
ecu+car+voices turbo-six tour 11.9 0.0008 2.38 3.02 ok
ecu+car+voices turbo-six pull 15.8 0.0007 1.83 2.52 ok
ecu+car+voices large-diesel tour 10.3 0.0001 1.80 2.74 ok
ecu+car+voices large-diesel pull 8.0 0.0019 1.74 1.93 ok
ecu+car+voices turbo-v8-dual tour 13.0 0.0027 1.69 2.73 ok
ecu+car+voices turbo-v8-dual pull 15.6 0.0038 3.22 4.29 ok
ecu+car+voices turbo-six-mild tour 11.8 0.0011 1.88 2.93 ok
ecu+car+voices turbo-six-mild pull 19.0 0.0007 1.57 2.98 ok
```

Those that took copies at the lift: switches, build, scenario, bound, then the copies in order, the nominal first.

```
custom+valve+car v8 tour 3.2288 : 0.9644 1.2907 1.2769 1.0374 1.1301
custom+valve+car turbo-v8-dual tour 3.4086 : 1.5018 1.4589 1.2965 1.7130 1.3381
wallHeat+boost+car turbo-six pull 2.4688 : 1.3099 1.3865 1.2409 1.4026 1.1618
valve+ecu+car small-four pull 2.2974 : 1.3421 1.5515 1.0768 1.0718 1.4407 1.3990 1.2629 1.8018 1.4546 1.1754 1.4592 1.5841 1.4101 1.0813 1.3488 1.6755 1.3103 1.3917 1.2639 1.1633 1.2722 1.6568 1.1751 1.2404 1.1581 1.0519 1.2647 1.2676 1.0764 1.2013 1.0661 1.2188 1.0998 1.2287 1.4785 1.3226 1.2709 1.2974 1.1804 1.4146
valve+ecu+car v8 pull 2.3861 : 1.4522 1.5794 1.3731 1.5445 1.2251
valve+ecu+car large-diesel pull 2.4053 : 1.0357 1.0045 1.4087 1.1009 1.1973
intake+boost+car turbo-v8-dual tour 3.4086 : 1.5545 1.7127 1.1837 1.7496 1.4322
intake+boost+car turbo-six-mild tour 2.5280 : 1.3294 1.3337 1.2317 1.3246 1.4926
boost+ecu+car turbo-six-mild tour 2.5280 : 1.6152 1.2307 1.3879 1.3402 1.3330
custom+intake+car turbo-v8-dual tour 3.4086 : 1.4448 1.6445 1.3687 1.7508 1.6082
boost+fuel+car turbo-v8-dual tour 3.4086 : 1.6774 1.3304 1.2739 1.4241 1.6913
boost+fuel+car turbo-six-mild pull 2.4772 : 4.4288 2.8299 3.9699 4.0607 2.6744 2.8030 2.0062 3.3022 2.5546 2.1890 2.8966 2.0100 3.0351 2.9968 2.3840 2.9099 4.1970 1.4299 2.9307 3.7154 3.3006 2.2158 3.2279 2.8523 3.0673 2.7969 2.1627 3.1054 2.3580 3.0547 3.6106 2.0204 3.3515 2.0112 3.1132 3.7756 2.5687 2.5555 3.0301 3.4230
ecu+car+voices large-diesel pull 2.4053 : 1.1477 1.0813 1.2193 1.3083 1.3179
```
