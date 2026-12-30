# The long, quiet things: 31 archetypes, 26 minutes each, twice (HEAT, 24 Dec 2026)

For `docs/handoffs/long-quiet.md`. Two figures are the tip as it is / the stack about to land. One run each. "Settles": the first minute whose mean idle is within 10 rpm of the fifteenth's. "Restart over": the idle two minutes after the restart, over the first settled idle. "Stop in the script": from full speed, half brake, then neutral at once. The last two columns are short tests on the tip. By the minute: the `.csv` beside this page.

| build | idle at 15 min, rpm (sd) | settles, minute | coolant at 15 min, K | level, dB(A), minute 2 to 15 (tip) | knock retard at a 100 km/h cruise, deg | hottest coolant in the full-pedal minute, K | restart over, rpm | stop in the script | first to neutral, standing | 50 km/h to a stop at 0.3 brake, then neutral 3 s later |
|---|---|---|---|---|---|---|---|---|---|---|
| air-cooled-flat-six-36 | 850 (5) / 850 (5) | 3 / 5 | 365 / 366 | -59.4 to -61.1 | 0.0 / 0.0 | 420 / 372 | -0 / +0 | stalls / stalls | stalls | stalls |
| big-block-74-pushrod-v8 | 650 (5) / 650 (5) | 4 / 6 | 365 / 366 | -54.2 to -55.8 | 0.0 / 0.0 | 397 / 370 | -0 / -0 | runs / runs | - | runs |
| big-bore-70-pushrod-v8 | 750 (3) / 750 (3) | 4 / 6 | 370 / 372 | -36.6 to -37.5 | 0.0 / 0.0 | 394 / 368 | +0 / -0 | stalls / stalls | stalls | stalls |
| boxer-four-turbo-unequal | 800 (6) / 800 (6) | 3 / 6 | 370 / 372 | -63.4 to -65.1 | 0.0 / 0.0 | 420 / 370 | +624 / -0 | stalls / stalls | stalls | stalls |
| diesel-20-common-rail | 800 (14) / 800 (14) | 4 / 9 | 368 / 347 | -56.2 to -58.1 | 0.0 / 0.0 | 409 / 373 | -0 / +0 | runs / runs | runs | runs |
| economy-four-15 | 750 (6) / 750 (6) | 3 / 5 | 370 / 369 | -68.3 to -67.7 | 0.0 / 0.0 | 420 / 373 | +692 / +0 | runs / runs | - | runs |
| flat-plane-v8-39-twin-turbo | 900 (2) / 900 (2) | 3 / 5 | 372 / 371 | -42.7 to -41.4 | 0.0 / 0.0 | 420 / 371 | +642 / +0 | runs / runs | runs | runs |
| flat-plane-v8-45 | 1000 (3) / 1000 (3) | 3 / 5 | 371 / 369 | -36.1 to -37.8 | 0.0 / 0.0 | 420 / 371 | +618 / -0 | runs / runs | runs | runs |
| four-cam-v8-50 | 700 (3) / 700 (3) | 4 / 6 | 369 / 370 | -59.5 to -58.8 | 0.0 / 0.0 | 415 / 369 | +0 / +0 | stalls / stalls | stalls | stalls |
| hot-hatch-16-16v | 850 (6) / 850 (6) | 3 / 5 | 370 / 370 | -66.9 to -69.6 | 0.0 / 0.0 | 420 / 372 | +609 / +0 | stalls / stalls | runs | runs |
| inline-five-turbo-rally | 1000 (5) / 1000 (5) | 3 / 5 | 371 / 372 | -44.0 to -45.9 | 0.0 / 0.0 | 420 / 370 | +671 / -0 | runs / runs | runs | runs |
| kei-660-triple-turbo | 850 (10) / 850 (10) | 3 / 4 | 371 / 372 | -67.2 to -68.5 | 0.0 / 0.0 | 401 / 369 | -0 / +0 | stalls / stalls | runs | stalls |
| pickup-diesel-67-inline-six | 750 (7) / 750 (7) | 4 / 8 | 369 / 347 | -53.5 to -55.6 | 0.0 / 0.0 | 396 / 371 | +0 / -0 | runs / runs | - | runs |
| pushrod-v6-38 | 650 (5) / 650 (5) | 4 / 6 | 369 / 371 | -63.7 to -64.1 | 0.0 / 0.0 | 397 / 371 | -0 / +0 | runs / runs | - | runs |
| rotary-twin-13 | 800 (6) / 800 (6) | 3 / 3 | 372 / 370 | -64.6 to -64.3 | 0.0 / 0.0 | 420 / 370 | +639 / -0 | stalls / stalls | stalls | stalls |
| rotary-twin-na-side-port | 800 (6) / 800 (6) | 2 / 3 | 369 / 370 | -42.9 to -42.9 | 0.0 / 0.0 | 420 / 370 | +0 / -0 | stalls / stalls | stalls | stalls |
| small-block-57-carb | 700 (3) / 700 (3) | 3 / 6 | 365 / 366 | -58.1 to -59.8 | 0.0 / 0.0 | 396 / 370 | -0 / -0 | stalls / stalls | stalls | stalls |
| straight-six-32-high-rev | 850 (3) / 850 (3) | 3 / 6 | 370 / 373 | -42.0 to -41.8 | 0.0 / 0.0 | 420 / 371 | -0 / -0 | stalls / stalls | runs | runs |
| straight-six-twin-turbo-30 | 650 (5) / 650 (5) | 4 / 6 | 368 / 368 | -68.9 to -71.0 | 9.8 / 9.6 | 420 / 369 | +602 / -0 | runs / runs | runs | runs |
| supercharged-v8-62 | 700 (4) / 700 (4) | 3 / 5 | 369 / 372 | -55.9 to -56.5 | 0.0 / 0.0 | 420 / 369 | +0 / -0 | stalls / stalls | stalls | stalls |
| three-cylinder-10-turbo | 800 (9) / 800 (9) | 3 / 5 | 370 / 369 | -75.5 to -76.8 | 0.0 / 0.0 | 420 / 370 | -0 / +0 | stalls / stalls | stalls | stalls |
| tractor-15-inline-six | 700 (8) / 700 (8) | 4 / 9 | 371 / 349 | -44.3 to -54.1 | 0.0 / 0.0 | 390 / 370 | +0 / +0 | - | - | - |
| turbo-four-20-gdi | 750 (6) / 750 (6) | 3 / 6 | 369 / 371 | -68.6 to -68.7 | 2.1 / 2.1 | 420 / 369 | +586 / -0 | runs / runs | runs | runs |
| twin-cam-roadster-18 | 850 (5) / 850 (5) | 3 / 5 | 370 / 371 | -67.5 to -68.2 | 0.0 / 0.0 | 415 / 371 | +575 / +0 | stalls / stalls | runs | runs |
| twin-turbo-hot-vee-v8-40 | 650 (3) / 650 (3) | 4 / 6 | 369 / 369 | -62.9 to -62.9 | 0.1 / 0.1 | 420 / 370 | +628 / -0 | runs / runs | - | runs |
| two-stage-cam-20 | 900 (5) / 900 (5) | 3 / 5 | 371 / 369 | -46.6 to -47.3 | 0.0 / 0.0 | 420 / 370 | +590 / -0 | stalls / stalls | runs | runs |
| v10-52 | 900 (2) / 900 (2) | 3 / 5 | 371 / 373 | -49.8 to -49.7 | 0.0 / 0.0 | 420 / 373 | +669 / +0 | runs / runs | runs | runs |
| v12-65 | 900 (3) / 900 (3) | 3 / 6 | 371 / 371 | -36.4 to -36.9 | 0.0 / 0.0 | 420 / 372 | +679 / -0 | runs / stalls | runs | runs |
| v6-35-na | 700 (5) / 700 (5) | 4 / 6 | 370 / 368 | -63.2 to -62.8 | 0.0 / 0.0 | 415 / 371 | +512 / -0 | runs / runs | - | runs |
| v6-35-twin-turbo-pickup | 650 (5) / 650 (5) | 4 / 6 | 369 / 370 | -66.8 to -67.0 | 0.1 / 0.1 | 420 / 370 | +606 / -0 | runs / runs | - | runs |
| vr6-28 | 750 (4) / 750 (4) | 3 / 6 | 370 / 372 | -62.1 to -62.4 | 0.0 / 0.0 | 420 / 372 | +0 / +0 | stalls / stalls | stalls | stalls |
