# The steepening at a high mean: a true-height wave carried, and what it carries kept (G, before `g-pipe-mean`)

Ruled by the lead at 12:15Z and 12:16Z: this file comes before `g-pipe-mean`, and the turbo window waits for both. Readers: N3 and VER-S.

The conditions as ruled:
1. A known pulse through a long pipe at 100, 250 and 400 kPa: its mass and its energy out against in. The case is red on today's clamps at 400. It is held against a SOURCE for a finite wave's steepening and a weak shock's decay, read and named.
2. Where today's law does not bind, the same to the bit. Say for which builds today's floor binds at all. If it binds on unblown engines, the new law is switched as the mean is, so that an unblown engine and model 0 stay to the bit. The census proves it.
3. The brake's case (`diesel.brakes`) green, unloosened.
4. First, the count below.

## 0. The count on `first.json` floored (12:20Z; MEASURED, scratch; the prediction was written before it, at 12:19Z)

**How it was measured:**
- Probe `[.gclamp]` in scratch tree wtTW: the whole mend of `g-pipe-mean`, plus four scratch counters in `Duct::write` (x over +1, x under -0.6, the floor binding, the writes).
- The base is a copy of 1d41b0ad's `sim/` with the same four counters, run by `TEE_CORE_SIM`.
- `first.json` was floored at 3000 and 6000, settled 8 s, then one second counted: 96,256 writes per duct.
- The raw output is in `probes/g-clamp-first-mend.txt` and `probes/g-clamp-first-1d41b0ad.txt`.

The floor is the share of writes where the floor `df >= dPrevF - 0.5` binds, meaning a shock's front. Six ducts steepen on this build: the four primaries d[0..3], the collector d[32] and the downpipe d[48].

| duct | 1d41b0ad, 3000 | the mend, 3000 | 1d41b0ad, 6000 | the mend, 6000 |
|---|---|---|---|---|
| primaries d[0..3], floor | 3.3 to 4.6 % | 10.0 to 13.5 % | 2.8 to 3.6 % | 15.9 to 18.9 % |
| primaries, x at +1 | 0 | 0 | 0 | at most 0.01 % |
| primaries, x at -0.6 | 0 | 0 | 0 | 0 |
| collector d[32], floor | 2.4 % | 8.0 % | 1.3 % | 10.2 % |
| downpipe d[48], floor | 0.3 % | 1.4 % | 0.5 % | 5.3 % |

On the other ducts x never reaches either clamp.

**Against the prediction:**
- Held: 1d41b0ad's clamps never bind and its floor stays under 10 %.
- Held: more binds at 6000 than at 3000.
- Missed: I predicted the +1 clamp on every primary at 1 to 10 %. It all but never binds.
- Missed: I predicted the floor at 20 % or more. It is 10 to 19 %.
- Missed: I predicted nothing binding downstream. The downpipe's floor binds 1.4 and 5.3 %.

**What it means for the four's figures.** They were not made on a clipped x. They were made on a wave whose shock floor binds 3 to 5 times as often as today's. Whether that floor keeps the wave's mass and energy is this file's case (1). Until the case says so, the four's figures (the turbine's loss 12.9 and 7.7; 9.0 and 7.0 on the stack; the torque 320) are **provisional**. `g-pipe-mean.md` now says so at its head.

**What it says about the law.** The brake's collapse (x at +1 7,184 times and at -0.6 4,497 times in 2 s, the floor 80 %) is the brake's own, at the turbine's closed vanes. On the floored four, x stays inside its fit. The floor is the part of today's law the floored four leans on.

**A note for condition (2).** Today's floor binds on 1d41b0ad too, 3 to 5 % on this blown build. Which unblown builds it binds on is the census still to run.

## 1. Next

1. The source for a finite wave's steepening and a weak shock's decay, read and named.
2. The case: a known pulse at 100, 250 and 400 kPa, its mass and energy out against in.
3. The census of where today's floor binds.
4. The law.
