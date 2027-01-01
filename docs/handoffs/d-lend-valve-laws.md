# d-lend-valve-laws: G's two lines in `sim/engine.fm` (card D, 1 Jan): LENT, the second with a condition

Asked by the lead at 06:38 for `g-pipe-mean-v2-DRAFT` (fb28c71d). I judge the two hunks of `engine.fm`, nothing else of the file.

1. **`:2187`, each cylinder's valve handed its port's mean, each sample: LENT as it is.** `exh.read()` has set `portMean` earlier in the same sample, beside the port's `z`; on the reference's
   pipes it is nought. By reading.
2. **`:2639`, the exhaust's valves converged where the builder's pipes carry a turbine: LENT, IF it is asked again at the end of `configure()`.** The key reads a thing of the exhaust's that
   `configure()` makes; `readSpec()`, where the line stands, runs BEFORE it, once a host's call. So a start's first call runs on the passes, and how long that is, is the host's block.
   G's page says "the one block" makes no chatter; but the block's size is then heard.

**MEASURED, 1 Jan, 06:42:** my stack (c9aec5a3) with the draft's `sim` hunks over it (they apply; G's own base not run). A cold start, 2 s of idle, half throttle, the controls moved only
where every block size has a boundary; calls of 64 against 512 and 4096 samples, the largest difference over the whole run, left channel:

| | without G's file | the draft | the draft, the line also after `configure()` |
|---|---|---|---|
| inline-five-turbo-rally (peak 0.55) | **0** | 0.70, from 16 ms on | **0** |
| twin-turbo-hot-vee-v8-40 (0.14) | **0** | 0.17 | **0** |
| first (0.07) | **0** | 0.079 | **0** |
| awd-turbo-six, truck-15l-six (no turbine in the builder's exhaust) | 0 | 0 | 0 |

Two sounds alike to an ear, most likely, and never the same: a null, a hash or a pin of a turbo build would hang on the block it was played in.

**The change, ready:** `probes/d-valve-laws.diff.txt`, over the draft: one function, `valveLaws()`, called at the end of `readSpec()` and of `configure()`; the comment above the old line said "a build
that runs the builder's pipes under boost.model alone keeps the passes", which the new key makes untrue where a turbine stands: restated. Probe: `probes/d-block-size.cpp.txt`.

**Not run by me:** the 255 builds with the key off against the bit (by reading the same: where no turbine stands the expression is the old one; a build with `valveSolve` 1 whose exhaust model is switched
while it runs takes it at the fade, not a call later); any tier; the audio thread's room.

**Not G's, seen on the way (LOW, mine):** a model switched ON while the engine runs already hangs on the block size, without G's file (rally five, 0.74 of 0.58, from the fade on). Cause not traced. It is a
hand's act at no set instant, so nothing repeats it but a test.
