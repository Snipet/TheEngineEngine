# N1: G's converter field read against a real one, and where its two flows part (1 Jan 2027, 11:45 to 11:55 UTC)

The lead's card. `g-converter-stated` 413e5d48 laid over `a2c92d63` with `h2-opened-parts-v2`, `heat-switch-keeps-v2`,
`heat-open-duck-v2`, `heat-angle-glide`: `sim` 21b7aef8, as G gives it. Full load on the dyno, warm, 10 s, then 1 s read at every
output sample. One run a row, no seeds. The real side is N3's (`n3-brick-loss.md`); nothing new was looked up.

## In short

1. **The field does what it says.** Before the brick stands R times the flow plus what stands behind it, on every row.
2. **The 40 % is not the brick's. It is the twin scroll's starved half on `first`,** known since 23 December
   (`twin-scroll-feed.md`) and mended in the turbo window. On one-scroll builds the flow and the mass agree within 1.4 %.
3. **The clean read of the flow that G's page says is owed is there already:** `exh.b.net.bQ[exh.b.kMain[s]]`, the
   junction's own signed flow, each sample. No new field is wanted.
4. **Against a real brick:** stated at full flow it is right there and about twice too much at 0.3 of the redline.
5. **Two things beside it, in the model and not in G's file:** the gas behind a turbine is too large in volume by 15 to 22 %, and
   it does not swell as its pressure falls across the brick.

## Where the two flows part

| build, share of the redline | mass, kg/s | flow through the brick | the mass as a volume, as the turbine gives it | scrolls |
|---|---|---|---|---|
| boxer 0.30; 0.85 | 0.0458; 0.2332 | 0.117; 0.536 m3/s | 0.118; 0.536 | 1 |
| the three 0.30; 0.85 | 0.0233; 0.0935 | 0.0507; 0.2182 | 0.0513; 0.2183 | 1 |
| **`first` 0.30; 0.85** | 0.0935; 0.1959 | **0.143; 0.297** | **0.223; 0.483** | **2, one fed** |

- `Boost::downpipe` solves a twin scroll at its two halves' MEAN pressure and temperature (`machine.fm:777` to 782, 799). On
  `first` no pipe feeds the second half: it holds air at 270 to 305 K beside 950 to 1150 K. The mean is some 610 to 730 K, so the gas
  goes down the pipe at 0.61 to 0.66 of its volume. The mass is right.
- **So on `first`, and as I expect on the other builds in that state, the converter's loss and the pipe's behind it are too
  small today, by about a third or more.** N2's and N4's files in the turbo window feed or drop the second half. I have not run them.
- **For G's case:** on a one-scroll build R q can be HELD, not only said. Hold `pConv` less what stands behind the brick, or
  the flow itself, and not the rise of `pConv`: the pressure behind falls as the brick tightens.

| 0.85 of the redline | before the brick | R q | behind it |
|---|---|---|---|
| boxer: the rule; 10 kPa stated; 20 | 53.8; 85.4; 118.3 kPa | 17.1; 59.4; 99.1 | 36.7; 26.0; 19.2 |
| the three | 37.1; 48.3; 64.2 | 10.2; 24.9; 44.7 | 26.9; 23.4; 19.4 |
| `first` | 33.1; 50.4; 71.8 | 10.8; 32.5; 57.3 | 22.4; 17.9; 14.5 |

(`first` is G's row: 33.4, 49.7 and 70.5 there.) The rise before the brick is 0.75 to 0.83 of R q's here, as foreseen
(0.75 to 0.95).

## Against a real brick

N3's law for one 4.6 litre brick, at our own gas's mass, temperature and volume at the brick:

| build | the rule's loss | N3's brick | ours over it |
|---|---|---|---|
| boxer, 0.85 | 17.1 kPa | 18.4 | 0.93 |
| boxer, 0.30 | 3.0 | 1.3 | **2.3** |
| the three, 0.85 | 10.2 | 3.8 | 2.7 (that brick is far too large for a 1.0 litre: judge the next column's fall) |
| the three, 0.30 | 1.85 | 0.41 | 4.5 |

- **From full flow down to 0.30 the real loss falls to 0.07 and 0.11 of itself, ours to 0.18.** That is N3's finding, on our
  own gas: a linear brick is 1.7 to 2.5 times too tight at the low end when it is right at the top.
- **How much is at stake: some 2 kPa on the boxer at 0.30 of the redline,** of 8 before the brick. The rule's today; a tighter
  stated brick carries it up with it. N3's remark that the boost's foot sees too tight a brick holds.
- **A stated brick of 36 to 50 kPa for the four's two (N3) should be turned into the field at the gas the model gives it,** and
  after the twin scroll is mended: on today's `first` the same number would give two thirds of the loss it is meant to.

## Beside the field: two things of the model

- **The volume is taken at the turbine's INLET temperature** (`mt = q pp / (R tc)`, `machine.fm:800`), not at what leaves the wheel and
  has cooled in the pipe. The boxer: 0.536 m3/s for 0.467 at the brick's gas; at 0.30, 0.117 for 0.097. So R q is 15 to 22 %
  too large on every turbo build. The stated number means less than its words say: "at 0.1 m3/s" is not the brick's own flow.
- **The gas does not swell across the brick.** The pipe behind carries the same volume at a lower pressure. With 20 kPa stated on
  the boxer the mass falls by 5 % and the loss behind it by 48 %. A real pipe's would hardly move. So a tighter brick costs less before the turbine than it should.
- They pull opposite ways, and both are linear acoustics' price, not an error in G's lines. Named, not mended.

## What I recommend

1. **G's file as it is:** it is honest, it is null at 0, and its number is the right kind. No objection from this side.
2. **Its second case** held on a one-scroll build by `net.bQ`, when G next touches it. Not a condition.
3. **The square part** (N3's second number) is worth more at the foot of the boost than a finer first number. G's to weigh.
4. **N4's whole exhaust** is to be fitted only on the tree with the scrolls mended.

Probe: `probes/n1-converter.diff.txt` ([.n1conv]).

---

# v2 (`g-converter-stated-v2`, f9f0d6cf, `sim` 28bc19c2), read 11:56 to 11:58 UTC

**GO from this side.** The same runs, the field stated at N3's own brick (1340 Pa at the stated point: its a 0.70 and b 0.64 kPa)
and at three of it. Beside each, N3's law at the brick's OWN state in our run: the mass as a volume at the main pipe's temperature and
the pressure before the brick, and the density that goes with it.

| build, full load | share of the redline | 1340 Pa: ours, real, ours over it | 4020 Pa | v1's rule, over N3's brick |
|---|---|---|---|---|
| boxer | 0.30 | 1.73, 1.35 kPa: **1.28** | 1.27 | 2.3 |
| | 0.55 | 10.8, 10.3: **1.05** | 1.00 | |
| | 0.85 | 17.1, 18.4: **0.93** | 0.87 | 0.93 |
| the three | 0.30 | 0.53, 0.41: **1.28** | 1.29 | 4.5 |
| | 0.55 | 2.66, 2.22: **1.20** | 1.19 | |
| | 0.85 | 4.39, 3.95: **1.11** | 1.09 | 2.7 |

- **The fault at the foot is gone:** from twice and more down to 1.28, and the whole range within 0.87 to 1.29.
- **Foreseen:** 15 to 45 % over everywhere, the two ends within 20 % of each other. WRONG at the boxer's top, which is under, and its ends lie 32 % apart.
- **Why it is under there: two errors that lean on each other.** The flow is 15 to 22 % too large (the card). The square part's density is the pipe's at the OUTSIDE's
  pressure, 0.33 kg/m3 where the gas before the boxer's brick has 0.50. N3's `rho` is the gas's just before the brick.
- **SO THE TWO GO TOGETHER.** Mend the flow alone and the boxer's square part is a third too small at the top. Mend the density alone
  and it is some 20 to 25 % too large (worked out, not run). G's page says `g-pipe-mean` takes the density to the pipe's mean: so over that file, before N4's card, I
  expect ratios of 1.1 to 1.3 at the top. **Read again on the window's final tree.**
- **G's "rho" is on the page and not in the help.** The help needs no density: a person states a drop. Good as it is.

## Is one diesel's SCR brick near enough for a petrol three-way brick?

**Near enough to land, and it is the best measured one we have. Not the same.** Nothing new was looked up; this is worked out.

- The gas is no trouble: petrol's is hotter, and the law carries that by the viscosity and the density.
- **The brick's size is the weak side.** The laminar part goes as the flow over the face, the square part as that squared. So two bricks
  of one make and two sizes do not split alike at 0.1 m3/s; they split alike at the same SPEED through the face. The source is 4.6 litres. A 1.0 litre engine's brick has perhaps a
  quarter of the face, and at 0.1 m3/s would stand where the large one stands at 0.4: some 0.2 laminar and not 0.52.
- **What that costs:** on the three, from 0.85 down to 0.30 of the redline its loss would fall to some 0.07 to 0.08 of itself where the fixed split gives 0.12. Stated right at
  the top, that is a few tenths of a kPa at the foot, of 4 before the brick. Small beside the 1.28 above.
- Against that, N3's nitrogen trap, the smaller brick, reads MORE laminar (0.64 and 0.82), not less; its coating is another, and its two maps disagree. So size alone does not settle it.
- **If a petrol brick is found, it is one line of the law, and no build is stated again,** PROVIDED each states its maker's figure and the flow it was taken at in its notes. The field holds only the
  carried number: carried back by the old law, it cannot be told from one carried by the new. So: **the figure, its flow and its temperature stand in the build's notes.** That is my one ask of whoever states one.

## One LOW

`convLaw` is not in `Exhaust::sig`, nor does it glide: a running engine's flip steps the resistance within a block. On the boxer with 10 kPa stated: at idle 52 to 87 thousand Pa s/m3, at full load
196 to 135. **No click came of it:** the largest step between two samples 0.0006 for 0.0005 at idle, 0.063 for 0.049 to 0.053 at full load. For the day G
next touches the file.
