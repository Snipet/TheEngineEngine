# The look-ahead limiter: what of its work is owed to sound under 30 Hz, 45 builds (HEAT, 24 Dec 2026)

For `docs/handoffs/listener-idle.md`, part E. Each cell: the mean reduction, dB, with everything / with what is under 30 Hz taken out of its input (a linear-phase filter). A plain limiter worked in parts of 16 samples, not the look-ahead itself; the refiled high-pass in. At idle one build works it at all
(v8-tunnel-chase, its distance dial near 0). One reading each. A dash: under 0.05 both ways.

| build | state | Tailpipe | Engine bay | Driver | Trackside | Chase |
|---|---|---|---|---|---|---|
| big-block-74-pushrod-v8 | rev limiter | -0.1 / 0.0 | - | - | -0.3 / 0.0 | -0.2 / 0.0 |
| big-bore-70-pushrod-v8 | rev limiter | -8.1 / -7.7 | -4.6 / -3.7 | -5.6 / -4.1 | -7.4 / -6.7 | -8.4 / -7.6 |
| big-bore-70-pushrod-v8 | pull | -6.6 / -6.5 | - | -1.0 / -1.0 | -4.9 / -4.9 | -5.2 / -5.2 |
| flat-plane-v8-39-twin-turbo | rev limiter | -1.2 / -1.1 | -0.1 / -0.1 | - | - | -0.2 / -0.0 |
| flat-plane-v8-39-twin-turbo | pull | - | -0.1 / -0.0 | -0.1 / -0.0 | - | - |
| flat-plane-v8-45 | rev limiter | -8.2 / -8.2 | -7.4 / -6.9 | -4.1 / -3.1 | -7.6 / -7.4 | -8.2 / -7.8 |
| flat-plane-v8-45 | pull | -6.8 / -6.8 | -3.4 / -3.4 | -0.5 / -0.5 | -5.2 / -5.2 | -5.1 / -5.1 |
| four-cam-v8-50 | rev limiter | -0.2 / -0.1 | - | - | - | - |
| inline-five-turbo-rally | rev limiter | -7.2 / -7.2 | -4.5 / -4.5 | -3.3 / -3.2 | -6.9 / -6.9 | -7.6 / -7.6 |
| large-diesel | rev limiter | -0.4 / -0.4 | - | - | - | -0.4 / -0.4 |
| large-diesel | pull | -1.1 / -1.0 | -0.4 / -0.4 | -0.2 / -0.1 | -0.3 / -0.2 | -1.4 / -1.4 |
| rotary-twin-na-side-port | rev limiter | -5.7 / -5.7 | - | - | -3.1 / -3.1 | -4.9 / -4.8 |
| rotary-twin-na-side-port | pull | -3.8 / -3.8 | - | - | -0.7 / -0.7 | -2.1 / -2.1 |
| small-four | rev limiter | -5.1 / -5.0 | - | - | -2.7 / -2.5 | -3.8 / -3.6 |
| small-four | pull | -0.4 / -0.4 | - | - | - | - |
| straight-six-32-high-rev | rev limiter | -7.5 / -7.4 | -1.2 / -1.0 | -1.0 / -0.3 | -5.4 / -5.1 | -6.1 / -5.8 |
| straight-six-32-high-rev | pull | -4.1 / -4.1 | - | - | -1.5 / -1.5 | -2.5 / -2.5 |
| supercharged-v8-62 | rev limiter | -0.4 / -0.3 | - | - | - | - |
| tractor-15-inline-six | rev limiter | - | - | - | -0.5 / -0.5 | - |
| tractor-15-inline-six | pull | - | - | -0.1 / 0.0 | -0.1 / 0.0 | -0.1 / 0.0 |
| turbo-six | rev limiter | -6.4 / -6.1 | -1.1 / -0.8 | -1.2 / -0.3 | -4.7 / -4.4 | -5.3 / -4.8 |
| turbo-six | pull | -1.7 / -1.7 | - | - | - | -0.6 / -0.6 |
| turbo-six-mild | rev limiter | -7.9 / -7.7 | -3.4 / -3.1 | -2.6 / -1.6 | -6.1 / -5.9 | -8.4 / -8.1 |
| turbo-six-mild | pull | -3.2 / -3.2 | - | - | -0.7 / -0.7 | -1.5 / -1.5 |
| turbo-v8-dual | rev limiter | -8.6 / -8.3 | -4.8 / -4.2 | -5.2 / -4.1 | -7.0 / -6.3 | -9.7 / -9.2 |
| turbo-v8-dual | pull | -5.6 / -5.6 | - | - | -2.8 / -2.8 | -4.7 / -4.7 |
| twin-turbo-hot-vee-v8-40 | pull | - | -0.3 / -0.2 | - | - | - |
| two-stage-cam-20 | rev limiter | -6.2 / -6.1 | -0.1 / -0.1 | -0.2 / -0.0 | -4.0 / -3.8 | -4.8 / -4.6 |
| two-stage-cam-20 | pull | -0.8 / -0.8 | - | - | -0.1 / -0.1 | -0.2 / -0.2 |
| v10-52 | rev limiter | -1.1 / -0.5 | -0.2 / 0.0 | - | -0.1 / 0.0 | -0.1 / 0.0 |
| v12-65 | rev limiter | -8.3 / -8.2 | -6.5 / -6.0 | -6.4 / -5.3 | -10.3 / -9.9 | -10.7 / -10.3 |
| v12-65 | pull | -7.0 / -7.0 | -0.3 / -0.3 | -1.8 / -1.8 | -4.3 / -4.3 | -4.9 / -4.9 |
| v8 | rev limiter | -8.2 / -8.0 | -3.4 / -2.8 | -4.4 / -3.4 | -7.4 / -7.0 | -8.2 / -7.8 |
| v8 | pull | -7.1 / -7.1 | -0.6 / -0.6 | -0.5 / -0.5 | -4.9 / -4.9 | -5.5 / -5.5 |
| v8-driver | rev limiter | -8.2 / -8.1 | -3.4 / -2.8 | -4.2 / -3.2 | -7.5 / -7.1 | -8.3 / -8.0 |
| v8-driver | pull | -7.0 / -7.0 | -0.6 / -0.6 | -0.5 / -0.5 | -4.9 / -4.9 | -5.6 / -5.5 |
| v8-tailpipe | rev limiter | -8.2 / -8.1 | -3.4 / -2.8 | -4.2 / -3.2 | -7.5 / -7.1 | -8.3 / -8.0 |
| v8-tailpipe | pull | -7.0 / -7.0 | -0.6 / -0.6 | -0.5 / -0.5 | -4.9 / -4.9 | -5.6 / -5.5 |
| v8-trackside | rev limiter | -8.2 / -8.1 | -3.2 / -2.7 | -4.2 / -3.2 | -7.3 / -6.9 | -8.0 / -7.7 |
| v8-trackside | pull | -6.9 / -6.9 | -0.5 / -0.5 | -0.5 / -0.5 | -4.8 / -4.9 | -5.2 / -5.2 |
| v8-tunnel-chase | rev limiter | -8.0 / -7.9 | -7.4 / -7.3 | -5.2 / -4.9 | -10.2 / -10.2 | -12.2 / -12.1 |
| v8-tunnel-chase | pull | -8.0 / -8.0 | -5.4 / -5.4 | -2.6 / -2.6 | -8.7 / -8.7 | -10.2 / -10.2 |
| x040-intake-tiny-runner | rev limiter | -0.2 / -0.1 | - | - | - | - |
