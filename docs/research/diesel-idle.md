# The diesel at idle: measured levels against petrol, what makes the sound, and the simulator's gap (N2)

Started 22 Dec 2026, 19:3x UTC by `date -u`, on the branch at the base sim 9be9960e. The lead's ask of 19:30: a
research page, no code. Sources are cited only when opened and read, each with what it measured and how. Nothing
here comes from a search's summary. Sections 2 to 6 are filled as the sources are read.

## 1. The simulator's 31 idles by source, as they stand (filed first, as asked)

Scenario p-idle-warm, 8-14 s, `tee-validate` with scratch targets. The mix's rms (the validator's level, dB), and each
source at the listener (`sound.srcLevel`, 0.4 s means averaged over the window, dB, before the cabin):
- tail 0 and tail 1: the tailpipes;
- intake: the intake's mouth;
- bay: the engine bay, shaded (valvetrain, block, headers' walls);
- bay open: the engine bay, carrying the turbo or supercharger, the starter and the combustion.

−200 means silent. The pickup reads as built; its other state, which 5 Pa of stated air or 0.1 s of the key's
release decides, is in brackets (docs/handoffs/n2-idle-surge.md).

| archetype | mix rms | tail 0 | tail 1 | intake | bay | bay open |
|---|---|---|---|---|---|---|
| air-cooled-flat-six-36 | −32.6 | −19.0 | −13.6 | −86.3 | −71.8 | −200 |
| big-block-74-pushrod-v8 | −29.8 | −14.5 | −9.1 | −96.9 | −90.0 | −200 |
| big-bore-70-pushrod-v8 | −25.0 | −7.4 | −1.9 | −97.8 | −90.3 | −200 |
| boxer-four-turbo-unequal | −35.1 | −21.5 | | −108.0 | −88.9 | −89.7 |
| **diesel-20-common-rail** | **−43.5** | −42.3 | | −59.3 | −84.4 | **−36.4** |
| economy-four-15 | −37.2 | −24.1 | | −100.3 | −88.6 | −200 |
| flat-plane-v8-39-twin-turbo | −27.7 | −13.0 | −7.6 | −106.6 | −72.3 | −89.6 |
| flat-plane-v8-45 | −25.4 | −8.3 | −2.6 | −92.2 | −70.0 | −200 |
| four-cam-v8-50 | −32.7 | −17.4 | −12.0 | −99.8 | −87.1 | −200 |
| hot-hatch-16-16v | −35.9 | −23.0 | | −100.7 | −88.3 | −200 |
| inline-five-turbo-rally | −30.7 | −13.5 | | −108.0 | −86.0 | −78.4 |
| kei-660-triple-turbo | −44.8 | −34.1 | | −109.5 | −87.5 | −90.6 |
| **pickup-diesel-67-inline-six** | **−42.7** (quiet state −53.1) | −47.6 | | −53.4 | −79.0 | **−32.4** (quiet −45.0) |
| pushrod-v6-38 | −34.0 | −21.7 | −16.4 | −97.6 | −91.7 | −200 |
| rotary-twin-13 | −42.3 | −31.4 | | −110.5 | −77.1 | −91.4 |
| rotary-twin-na-side-port | −30.7 | −12.0 | | −101.0 | −74.9 | −200 |
| small-block-57-carb | −36.3 | −22.8 | | −100.7 | −91.0 | −200 |
| straight-six-32-high-rev | −29.6 | −11.3 | | −86.8 | −87.2 | −200 |
| straight-six-twin-turbo-30 | −36.4 | −26.5 | −21.1 | −107.3 | −88.3 | −88.0 |
| supercharged-v8-62 | −30.7 | −17.0 | −11.6 | −96.0 | −89.2 | −61.1 |
| three-cylinder-10-turbo | −40.4 | −30.3 | | −108.0 | −87.4 | −89.1 |
| **tractor-15-inline-six** | **−44.3** | −35.2 | | −52.0 | −79.2 | **−42.2** |
| turbo-four-20-gdi | −36.8 | −23.6 | | −108.1 | −84.9 | −89.4 |
| twin-cam-roadster-18 | −35.5 | −21.7 | | −100.3 | −87.1 | −200 |
| twin-turbo-hot-vee-v8-40 | −35.6 | −24.2 | −18.1 | −111.6 | −87.6 | −93.1 |
| two-stage-cam-20 | −32.1 | −15.7 | | −99.6 | −85.8 | −200 |
| v10-52 | −28.9 | −19.0 | −13.7 | −94.8 | −71.4 | −200 |
| v12-65 | −22.6 | −3.2 | +2.3 | −103.0 | −81.2 | −200 |
| v6-35-na | −33.3 | −20.8 | −15.5 | −98.5 | −90.0 | −200 |
| v6-35-twin-turbo-pickup | −35.0 | −23.2 | −17.9 | −107.1 | −88.4 | −88.1 |
| vr6-28 | −35.3 | −21.4 | | −100.8 | −89.8 | −200 |

**Read from the table** (measured):
- The bay-open slot is silent (−200) on every naturally aspirated petrol build. On a turbo petrol build it carries the
  turbo (−78 to −93). On the three diesels it is their loudest source at idle (−32.4, −36.4, −42.2), so a diesel's
  combustion noise is modelled there.
- The diesels' mixes (−42.7 to −44.3, the pickup's quiet state −53.1) are under every petrol build of like size:
  - the petrol 2.0-2.0 L fours: −35.9 to −37.2;
  - the petrol sixes: −29.6 to −36.4;
  - only the kei (−44.8) and the rotary twin (−42.3) are as quiet.
