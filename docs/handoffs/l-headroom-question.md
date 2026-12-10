# The headroom question: can a bang crack over a loud engine? (L, 10 Dec, for the owner)

## The question in two lines

On the loud builds the output limiter is always working, and it holds every peak to the same height, so a pop or bang
in the exhaust cannot stand out over the engine. Freeing it means giving those builds headroom, and every way of doing
that costs something else.

The loud builds are the flat-plane V8 4.5, the V12, the big-bore V8, the rally five and the high-revving six.

## What was measured

- **Two clips:**
  - the flat-plane V8 on its spark-cut clip (about 200 bangs), a loud build that lives on the limiter;
  - the hot hatch lifting off with its overrun burning (Maps 0.5 / 35 deg), a quiet build that never reaches the
    limiter.
- **Camera:** each build's default, the Tailpipe.
- **The crack:**
  - For the V8: a bang's peak over the same 30 ms of the same clip with the bangs carved instead of burned, which is the
    engine without the bang.
  - For the hot hatch: the bang's peak over the 0.25 s before it.
  - At the pipe's mouth, before the listener, the V8's bangs stand +12.7 dB over the engine (median; one in ten over
    +17.4).
- **Trees:** today's main (sim c9681433) and scratch copies of it; nothing pushed. Renders are in out/xbang/, and the
  predictions in out/xbang/predictions.txt (22:38:17Z, before any render).

A note on the measure: my first crack figure compared a bang with the 0.25 s before it, as P's does. On the spark cut
that window is full of other bangs, so it read about 0 dB on every tree. I changed to the carved comparison before
writing anything down; the first figures are kept in out/xbang/headroom.txt.

## The choices side by side

| choice | what you hear | the V8's crack (median / one in ten) | the quiet build | what it breaks |
|---|---|---|---|---|
| **(a) Today** | The V8's bangs are there, but no louder than its firing: a dense, even roar. The hot hatch's are as the pipe makes them. | **0.0 / +0.1 dB** | as it is | nothing |
| **(b) Every build's fixed gain lowered N dB** | The loud builds drop in level until the limiter lets go; then the bangs crack out. Every quiet build is simply N dB quieter. | N=6: 0.0 / +0.8<br>N=12: +0.3 / +2.5<br>N=18: **+3.3 / +5.6**<br>N=28: **+8.8 / +12.1** | hot hatch level -N dB; at N=18 its peak is 0.02 of full scale | +6 dB of crack takes about N=22. The quiet builds then fall 22 dB, and first.json's free rev peaks near 0.01. The validation floors (0.08 peak, -46 dB idle) break above N of about 1. |
| **(c) A limiter that lets short peaks through** (detector averaged over 5 ms; tried) | Louder overall and harsh: the peaks it lets through run into the soft ceiling and are bent there instead. | **-0.2 / 0.0 dB**: no crack | unchanged | The V8's output is +6.8 dB louder, 7 % of its samples are past 0.75 and it peaks at 0.99. The rotary's limiter row rises from 1.58 to 2.28 at nominal (bound 2.70): toward the finding of November, not past it in one draw. |
| **(d1) A per-build headroom on the loud builds only** (the "ceiling per build" set aside on 29 Nov) | As (b) on the loud builds alone. The quiet builds stay as they are. | about +3 to +9 dB, as (b)'s rows at 18 to 28 dB, on those builds | unchanged | It is levelling: the loud builds no longer stand 15 to 25 dB over the quiet ones. That is what "true levels with a fixed gain" ruled out. |
| **(d2) Another camera** (measured) | The same. | Rear 0.0 / +0.4, Driver 0.0 / +3.1, Trackside 0.0 / +0.5 dB | unchanged | Nothing changes: the V8 is 16 to 30 dB into the limiter from every camera on this clip. |

## Predictions against the figures

- **(a)** V8 about 0, hot hatch about -6: RIGHT (0.0, -6.2).
- **(b), medians:** about 0 at N=6 and 12 (0.0, +0.3), +2 to +4 at 18 (+3.3) and +5 to +8 at 28 (+8.8, 0.8 over the
  range). "+6 dB needs N of 24 to 28" was a little high: it is about 22.
- **(c)** crack +3 to +6 dB: WRONG, there is none (the ceiling takes the peaks). The rotary row over 2.70 at nominal:
  WRONG, 2.28 (one draw; 17 copies not run).

## My recommendation

Keep (a): a global cut that frees the cracks (about 22 dB) buries every quiet build and the peak-passing limiter only
trades the crack for distortion, so if the cracks on the five loud builds matter, the one option that measured clean is
per-build headroom on those five (d1), the levelling you set aside in November.
