# VALVES' three scripted drags, for listening (IE-C, 22 Dec 2026)

Idling engine, no window, 9.1 s; the hand is down from 4.0 s. From the repository's root:

```
H="build-dev/bin/tee-headless --workspace valves --pilot valves --size 1600x1000"; P=docs/handoffs/probes/iec-drags
$H --preset content/builds/first.json --script $P/cam.txt --wav cam.wav
$H --preset content/builds/archetypes/twin-cam-roadster-18.json --script $P/seat-stop.txt --wav seat-stop.wav
$H --preset content/builds/first.json --script $P/head.txt --wav head.wav
$H --preset content/builds/first.json --script $P/still.txt --wav still-first.wav
$H --preset content/builds/archetypes/twin-cam-roadster-18.json --script $P/still.txt --wav still-roadster.wav
```

| Script | What the hand does | Let go at |
|---|---|---|
| `cam.txt` | the intake lobe's top: centre to 109 degrees, lift to 10 mm, over 1.5 s | 5.55 s |
| `seat-stop.txt` | the roadster's intake seat mark, pulled in until it stops at 187 over 151 | 5.5 s |
| `head.txt` | the intakes' rim in the head from below, 20 px in over 1.5 s: a smaller valve | 5.55 s |
| `still.txt` | nothing: the control for either engine | |

`--wav` writes 48 kHz stereo, 32-bit float. **Measured on `4f23504`:** every check passes (9, 5, 9), no fault; `cam.txt` run twice gives the same file. Each drag's file equals its engine's still one, sample for sample, up to 4.21 s (cam), 4.06 s (seat-stop), 4.26 s (head): what differs after is the hand's.
With `iec-valves-softest` the roadster's mark stops at 186 over 150, so three checks of `seat-stop.txt` name the old stop there.
