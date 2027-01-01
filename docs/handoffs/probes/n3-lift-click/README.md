# The click at the lift (X-097): N3's 72 plays, to run again

Scratch probes, never for `tests/` or `host/`. What they found is in `docs/handoffs/n3-shard-2.md`, section 3.

## The two commands

From this folder, with `TREE` a checkout built with the release preset (`TREE/build-release`) and `SIM` the simulator folder to try:

```
python3 build.py.txt TREE /some/scratch/bin
bash run72.sh.txt TREE SIM /some/scratch/bin/n3combo /some/scratch/out-of-this-SIM 4
```

- The last number is how many plays run at once. On 4 cores: about 10 s to build, about 4 minutes for the 72.
- Use a new output folder for each `SIM`: a finished timing found there is kept, not played again.
- The program compiles `SIM` as it runs, so one build serves every form of `sim/`. `TREE` is not written to.

## What one play is

- Row: `boost.model+fuel.model+car.model` / `turbo-six-mild` / `pull`: the judge's own scenario (`scenario()` in `Combo.cpp`; `content/scenarios/combo/pull.json` is its saved form), the three switches on from the start.
- **The timings:** both upshifts (6.5 and 8.5 s) moved later by 12.3 ms + 25 ms x k, k = 0 to 23, by `scenario()`'s own `shiftPhase`. The lift stays at 10.5 s.
- **The three copies at each:** dT = 0, -0.030 and +0.030 K, made as the judge makes them: `env.temperature` 293.15 with `seedAfterFirst(afterSeed(dT))` and `seed(loadSeed(dT))`; dT 0 is the scenario as it is. As the judge's copies stand now, dT only picks the noise's seed; the air is 293.15 K in all three.

By hand, one timing (k = 3):

```
TEE_CONTENT_DIR=TREE/content TEE_SIM_DIR=SIM N3NOREF=1 N3UP=87.3 \
N3PLAY="boost.model+fuel.model+car.model turbo-six-mild pull OUT/u87.3 0 -0.030 0.030" n3combo "[.n3play]"
```

## How a play is counted over

- Each play prints a line for each window: `pw | dT | event | excess | bound | step | time`.
- A play's figure is the largest excess over its windows named `lift`. **It is over when that is above 2.4772**, the row's bound at the lift on ebad0742.
- `N3NOREF=1` leaves out the reference's 80 copies (some 3.5 minutes for each new `sim/`), so the bound column reads -1 and the fixed 2.4772 is used. The bound comes from the build with every switch off. If your form changes that build's sound, run once without `N3NOREF` and read the bound it prints for `lift`.

## What to expect (MEASURED with these files, 31 Dec)

| `sim` | over | nominal copies over | median | largest |
|---|---|---|---|---|
| d872f13f (B) | 14 of 72 | 4 of 24 | 1.46 | 4.76 |
| 4426ef63 (1d41b0ad's) | 11 of 72 | 4 of 24 | 1.43 | 4.22 |

Play by play in `72-d872f13f.txt` and `72-4426ef63.txt` (columns: the upshifts' delay in ms, then the copies 0, -0.030, +0.030). Run d872f13f first: it should give the same digits.

`pipe-mean-trial.diff.txt` is MY trial of the pipes' own pressure, over d872f13f, so that yours can be laid beside it: 0 of 72, median 1.65, largest 2.48. It is not G's file and not a proposal: the pipes before the turbine only, by the collectors' mean, and the valve's gain with them.

**Mind the largest as well as the count:** 2.48 stands at the bound, so 0 of 72 there is a near thing. And 14 against 11 is within chance: a difference of a few plays tells nothing.

## Also in the probe

- `N3SET="path=value ..."` sets Spec values from the start (`fuel.model=0`).
- `N3LIFT=ms` moves the lift instead of the upshifts.
- `N3F="field,field"` with `N3T="from to"` records internal fields every 16 samples into `OUT..._<dT>.rec` (doubles: the time, then the fields). With it, `N3HOLD="path=now,path=0"` holds fields from 10.5 s: how the gate was held (`boost.mach.turb[0].lift`, `liftMid`, `liftAt`).
- The recorder splits the host's blocks at 16 samples; the audio is the same to the bit.
