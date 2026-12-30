# G: a three-pass's two chambers packed by the chambered's own law; the help says the four kinds as measured (`patches/g-three-pass-packed.patch`)

**Status: FILED; VER-G GO, no condition left (12:19Z)** (30 Dec 12:20Z). One commit, `3ac12a32`, on `g-rebuild-pack`'s head
`ae6fbb0c`. The patch's sha256 is `6676e6ae…2c11a218`.
- It replaces `3f92df1b` (`04ece1fc…`, which VER-G read) and `c289e8aa` (`a78c81e4…`).
- **Words only** (VER-G 10:27Z, the lead 10:28Z):
  - "at idle and the same size (from 0.2 up)" before the order in the help's four places;
  - in `exhaust.md`, "at idle" and VER-G's measured figures: the size from which the order holds, and the full pedal
    on `first` and on the V8, the economy four and the V6;
  - `slots.fm`'s comment gives the owner's later word, in place of "a road car's quiet three-pass" and "make it quiet".
- **The `sim/` code is equal to `3f92df1b`'s.** With `//` comments and the `ui::help` string stripped, `slots.fm` and
  `spec/exhaust.fm` are identical (diff of the two stripped trees: none).
- Its whole checks were begun again on `3ac12a32`. The runs on `3f92df1b` and `c289e8aa` were stopped before their
  tiers ended, so their results are not stated. It supersedes `patches/g-three-pass-packed-NOT-FILED.patch`
  (`8c2865b1…`).

**The whole default tier:**
- Mine, on `3ac12a32`, with three pipelines on the machine: 1051 passed, 2 failed, 0 skipped of 1053. The reds are
  `host.sim.bakes` (as on every head) and `ui.build`: its bake is held to 600 s and read "baking spark map again 17
  of 18" at 601 s.
- VER-G's (measured, Linux, a quiet machine, cited with leave), once on `9c15a372`: the junction step, the glide, the
  pack and this one (`sim/` `3f0b2fcb`). 1052 of 1053: `ui.build` passed in 177 s, and the one red is
  `host.sim.bakes`.
- So `ui.build`'s red was the load, shown by VER-G's run.

**Read on `3ac12a32` (12:20Z):**
- The census against `ae6fbb0c`: `parts/exhausts/stock-quiet` alone moves (`360d0eee…` to `2d31f337…`), the other
  305 bit for bit.
- `ref.*` 2 of 2.
- The rebuild cases (read 14:19Z): `[rebuild]` 957 assertions, the 43 switches 648, `[junction][nightly]` 490,
  `[rebuild][nightly]` 954: all green.
- The fuzz: 6 of 6. `[guard]`: core 1661 assertions, host 1181: green.
- Every check of `3ac12a32` is read. The pipeline was stopped once at the two-hour limit and carried on from where it
  stood.

**VER-G:** GO for the sound (10:27Z): `stock-quiet` is 2.0, 2.1 and 1.8 dB rms off the sound it has had at idle, half
and full pedal. GO for the words (10:38Z), once the whole tier is stated.

**The choking, closed.** The chambers' law was taken out of its choking (`lkc = len / 0.45`, no `/ (1 + 1.5 mach)`).
The shipped builds' rule case is red on it: `stock-quiet` at block 350, in the census's second of full throttle, on
chambers 53, 55, 68 and 70 (`pb0[1]`). I measured this and VER-G measured it too. As filed, 0 of 306 builds break the
rule. So a case with a pull catches it, and nothing is added.

## Why

The owner's choice (the lead, 30 Dec 09:39Z): "keep the familiar sound and correct the label". That is road (i)
with the packing.
- On `ae6fbb0c` alone, `stock-quiet` (the one three-pass among the 306) loses the packing it had carried by accident
  from the default's configure. Above 1 kHz it gets 10 to 24 dB brighter.
- Packed by the chambered's own law, it stays within about 2 dB rms of the sound it has had.
- Packed or not, a three-pass is louder than a chambered at the same size, so the help's "(quiet)" was not true.

## What it does

- **`sim/exhaust/slots.fm`:** the three-pass's two chambers are packed as part of the kind. The law is the
  chambered's own at the muffler's dial: (1.5 + 5 mu) dB above 1.1 kHz and (3 + 14 mu) above 5 kHz a pass, times the
  chamber's length over 0.45 m, choking with grazing flow. Its two tubes stay unpacked, every build.
- **The help** (`sim/spec/exhaust.fm`, `docs/manual/help.tsv`, `docs/parameters.md`, `docs/manual/parameters.md`):
  "Each side's muffler: none, straight-through, chambered, or three-pass (its chambers packed); at idle and the same
  size the chambered is the quietest, then the three-pass, the straight-through, and none". There is no "(quiet)" and no
  "(loud)".
- **`docs/models/exhaust.md`:** the packing, its source at the depth read, the loudness table, and how the
  three-pass was quiet only by accident before.
- **The rule's case**, renamed "every shipped build holds the exhaust's rule: no main pipe scatters but an inlet and
  a three-pass's chambers are packed by its own law and by nothing left over". It checks each chamber's packing
  coefficients against the law to within 0.01, and each tube for none. The same rule is held for a build loaded after
  another and through the random walk of rebuilds. The rebuilt three-pass is held to the one built from the start by
  `[part-2]` and the 43 switches.

## Source, at the depth read

Absorbent in a three-pass's chamber improves its attenuation at middle to high frequencies and lowers it about the
resonances. The source is Y. Fan and Z. Ji, "Three-pass perforated tube muffler with perforated bulkheads", Advances
in Mechanical Engineering 8 (2016), DOI 10.1177/1687814016676767. Only the abstract was read, for the direction, and
the full text was not opened. The SIZE is the model's own chambered law, not the paper's. Munjal is not cited.

## Measured (predictions written before each run, `g-predictions-24dec.md`)

**The four kinds' loudness at idle**, dB(A) over the chambered at the same mufSize, both sides. The drive is the
census's load and drive, and the weighting is A-weighting on third octaves from 50 Hz. Read on `3f92df1b`'s own
`sim/` at 09:45Z, it equals the 00:16Z read to the decimal.

| build, mufSize | none | straight-through | three-pass (packed) | chambered |
|---|---|---|---|---|
| `first`, 0.4 | +17.6 | +14.5 | +10.2 | 0 |
| `first`, 0.85 | +26.8 | +23.2 | +14.3 | 0 |
| four-cam V8, 0.4 | +19.7 | +13.4 | +9.3 | 0 |
| four-cam V8, 0.85 | +30.6 | +22.5 | +12.6 | 0 |

The order is the same at all four points, and it is the order the help states, at idle. The order is an idle's. At
full pedal (VER-G, measured), the packed three-pass is quieter than the chambered on `first`: -1.6 and -1.2 dB(A) at
5000 and 6000 rpm at size 0.4, and -3.8 to -2.4 from 4000 to 6000 at 0.85. On the four-cam V8, the economy four and
the V6, the straight-through passes none by up to 2.3 dB at high revs.

**`stock-quiet` against the sound it has had** (glide v4, the census's drive), third octaves from 50 Hz:

| window | level | sharpest step | bands rms | worst bands |
|---|---|---|---|---|
| idle | -0.01 dB | ×1.46 | 2.0 dB | +3.8 at 12.7 kHz, +3.6 at 16 kHz, +3.6 at 20.2 kHz |
| pull | -0.39 dB | ×1.21 | 1.8 dB | +4.0 at 20.2 kHz, +3.6 at 8 kHz, +3.6 at 12.7 kHz |

**Read on the 25 Dec commit (the same `sim/`), 00:40Z:**
- The census against `ae6fbb0c`: only `parts/exhausts/stock-quiet` moves.
- The 43 switches are green.
- The rule: 0 of 306 builds break it. On `ae6fbb0c` 1 of 306 does: `stock-quiet`, with its four chambers unpacked.
- The load's history: 0 differ, and 0 break the rule.
- The walk: 0 of 300 steps differ.

**To come on `3ac12a32`:**
- the whole default tier, as passed, failed and skipped of N;
- the census against `ae6fbb0c`;
- `ref.*`, `[rebuild]` with its nightly cases, the fuzz, and `[guard]`.

## Not done (later work the owner may want)

Road (ii) is not asked: a three-pass quiet by its geometry and turning losses, from a source opened in full. If it
is done, the help's order changes with it in that patch.

## The window

The lead's order is `g-junction-step` (`3af20f0a`), `g-rebuild-glide` (`5a3935a4`), `g-rebuild-pack` (`e5238d99`),
then this one. All four go in before P's values bake: the pack re-tosses the hot vee's knock table. VER-G reads and
listens, and P checks each for a baked value.
