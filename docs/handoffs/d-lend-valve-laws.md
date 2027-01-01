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

# G's v3 candidate, the pipes' mean over one engine cycle: my look (1 Jan, 11:52; `g-pipe-mean-v3-cycle-mean.diff.txt` over v2 515d674e)

Trees: window (B)'s `sim` b4435b58, with v2's `sim` hunks, and with the candidate over them (G's own base not run). Measured unless it says read.

**G's question: no route found where it hangs on the host's block.** Calls of 1, 3, 5, 960 and 3840 samples against 64, `first`, the rally five, truck-15l-six, the turbo four (the same exhaust as `first`, by its
figures): a cold start, idle, 0.8 of the pedal, the key off and the crank run down to a stand; and the same with `boost.model` turned on in the running engine: 40 pairs of 40 the same to the bit, every
sample finite. Why (read): the meter counts its own four samples, kept from call to call; the speed it takes is handed every 16 samples of the engine's, not once a call.

The lead's four:
1. **The speed near nought:** the 300 rpm floor holds the time at 0.4 s; the run-down above goes through it. A speed that is not a number reads as 300 (read).
2. **Calls under four samples:** 1 and 3 above: the same.
3. **`valveLaws()`'s three calls stand as I wrote them** (v2 `engine.fm`, the ends of `configure()`, `readSpec()` and `remodel()`); the candidate does not touch the file. LOW: the comment "The Spec into the
   Dials..." now stands over `valveLaws()`, parted from `readSpec()`.
4. **Switched on mid-run:** the meter begins at its first reading, whole, of pipes just emptied, so near the outside's (read); the pairs above.

**Held steady on the dyno** (0.25, 0.5, 0.85 of the redline; 0.3 and the whole of the pedal) the mean is a mean: it swings 0.6 to 7 % (v2 0.4 to 10), z steps 0.18 % at the most. But `first` floored at 0.85
(5780 rpm): 50 % (v2: 16).

**WHAT I WOULD NOT PASS OVER: the rally five on its limiter, AND IT IS IN v2 ALREADY.** Floored in neutral, 3 s, the collector's junction (`net.jP`), kPa over the air:

| `inline-five-turbo-rally` | least | looks under a perfect vacuum | most | its mean | the pipes' mean |
|---|---|---|---|---|---|
| window (B), without G's file | -2 | **0** | 693 | 266 | - |
| v2 | **-566** | 3.3 % | **1684** | 281 | 211 to 379 |
| the candidate | **-395** | 1.1 % | **2032** | 274 | 39 to 866 |

- Under -101 there is no gas to have that pressure. The time mean hardly moves, so the turbine's work may look right while the waves do not.
- The candidate's mean is not at fault by itself: laid beside my own one-cycle mean of the raw pressure it is the same within 2 kPa. It follows a pressure that is already impossible.
- **My guess, not shown:** after a cut the collector is near the outside's while z stands for 3 to 5 bar, so a pulse on it is born 2 to 3 times too tall, and the reflections with it. v2 lags the cut; the candidate lags it
  by a cycle and then overshoots upwards: z now moves up to **5.3 %** between two of the builder's steps there (v2: 0.3).
- `first`, the hot vee and the two-litre diesel on the limiter: never under 3 kPa over the air; their most 1.3 to 1.5 times the window's (543 for 363; 580 for 403), the diesel's the same.
- The walls are made again up to 4000 times a second there (9 pipes; v2 520). Cost not measured.

I judge nothing here but my own two lines. Probes: `probes/d-cycle-mean-blocks.cpp.txt`, `probes/d-collector-limiter.cpp.txt`.
