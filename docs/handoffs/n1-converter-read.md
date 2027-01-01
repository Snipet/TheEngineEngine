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
