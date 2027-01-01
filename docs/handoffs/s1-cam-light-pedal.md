# S1: the cams' load at a light pedal (`s1-cam-light-pedal`)

Window (C), under the one values bake, beneath C's knock version 9. Ruled by the lead on 1 Jan: one line, 0.65 + pedal, in
this file now; the number a build gets is baked with the cam band later. How 0.65 was chosen, and why the knock at a light
pedal is the cams': `s1-knock-no-retard.md`. IN WORK: not filed.

## The line, and two things the chosen one did not say

`camLoad = min(loadAvg, 0.65 + pedal + 10 x max(pedal - 0.35, 0))`.

- **It replaces the pedal-up term of `s1-cam-rest` (`shut`, `low`), which it makes idle:** with the pedal up the bound is
  0.65 at every speed, and every shipped map asks for the rest up to 0.75. One rule in place of two, and no edge between them.
- **It lets go above a pedal of 0.35.** 0.65 + pedal alone is 1.65 at a full pedal: a map that a person draws with rows at a
  boosted load (the axis runs to 3.0) would never be read there. No shipped map differs over 0.95, so no figure moves.

## Foreseen, before the runs (the window's `sim/` with and without the line; 14 builds)

1. Idle, 10 s: the same to the last digit on all 14.
2. Pedal up from 2000 and 4000 rpm in neutral: none stops; no least speed over 30 rpm lower than without.
3. Away in first gear: at a full pedal the same to the last digit. At 0.1 to 0.2 the V12, the mild six and the four are
   sooner at 10 and 20 km/h; the high-rev six, the three-cylinder and the economy four later, by 5 % at the most. None stalls.
4. Tip-in from 0.1 to 0.5 at 1000, 1250 and 1500 rpm, over 0.15 s and over 2 s: the most the torque moves from one working
   turn to the next is at most a fifth over what it is without the line.
5. 3000, 4000 and 5000 rpm, pedals 0.1 to 0.35: the same at 0.1; none loses over 3 % elsewhere.
