# TheEngineEngine: the manual

A workshop for engines. Build one (its layout, bore and stroke, cams, intake, turbos or blower, exhaust, fuel and
ECU), put it in a car, start it, rev it, drive it, put it on the dyno, and listen. The sound is not recorded: it is
made, sample by sample, from a physical model of the gas in each cylinder and pipe.

## Start here

- [Getting started](getting-started.md): pick a build, start it, rev it, drive it, read the dyno, change a cam and
  watch the curve move.
- [Controls](controls.md): keyboard, gamepad, and (later) a wheel.
- [Claude](claude.md): Claude Desktop's extension and the chat with your own key: installing, allowing, what
  Claude can and cannot do, what is sent where, and what to send when it fails.

## The screens

[The ten workspaces](workspaces/README.md): GARAGE (the library), ENGINE, VALVES, AIR, EXHAUST, TUNE, CAR, DYNO,
DRIVE and SCOPE.

## How it works

[A page for each part of the model](models/README.md): what is simulated, what is left out, what the numbers mean,
and what is known to be wrong today.

## Reference

- [Glossary](glossary.md): BMEP, VE, overlap, lobe separation, A/R, surge, lambda, knock and more.
- [Every setting](parameters.md), generated from the simulator's own description of itself.
- [Writing a build file](build-files.md): a build by hand or by an agent: where it goes, its shape, its units, what
  loading does.
- [The shipped builds](builds.md): the thirty archetypes and the parts they are made of.
- [How right is it?](validation.md): each archetype against published figures, and the table of misses.
