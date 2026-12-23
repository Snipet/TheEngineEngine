# N2: the boost loop's hunt on the shipped boosted builds: how often, how large, where, and what a mend would be

23 Dec, 11:48 to 12:40 UTC (`date -u`). Asked by the lead at 11:46. Scratch runs only; no code is proposed for the
fourth window. The tree is the third window's baked tip, 7c2da4b4: sim 5a71fa80, host 9358a6a5, content/builds
1c0dab3f.

## 1. Two meters, and why both are needed

- **The predictor's flag** (`tee-dyno --predict`, the ribbon's default curve: 16 or 17 points). A point is flagged
  "boost hunting" when its boost swings more than 1 % of itself. The swing is read during the point's own settle, so
  it includes the spool's transient.
- **The held meter**, C's, so that we measure with one meter. It is a scratch probe case in tests/host (not filed;
  kept at scratchpad/hunt/n2held-probe.patch). Engine dyno, full load, the heat settled at 3 and 5 s. Over 20 to 26 s,
  the swing (max − min) of each engine cycle's MEAN boost (cycle = 4π/ω), and of every block's boost.
- C found (12:01) that the turbo four's top point hunts held on every copy (24 to 28 kPa, 8 to 26 s), while the
  predictor flags it on only 3 of 9. Held, the hunt is certain; the flag is the coin.

## 2. The predictor's census (15 shipped boosted builds on boost model 1, nine copies each)

Each build's own air nudged 0, ±0.02, ±0.04, ±0.06, ±0.08 K, about 23 s a curve. first.json and turbo-four-20-gdi read
the same curve, point for point. "A coin" here means a point flagged on some copies and not others.

| build | points | flagged on 9/9 | flagged on 1-8 of 9 (a coin) | flagged >5 kPa on >=5/9 | largest swing (kPa, rpm) | top point flagged | top point >5 kPa |
|---|---|---|---|---|---|---|---|
| boxer-four-turbo-unequal | 17 | 12 | 1 | 4 | 9.3 at 3280 | 9/9 | 7/9 |
| diesel-20-common-rail | 16 | 12 | 4 | 9 | 78.6 at 1980 | 9/9 | 9/9 |
| first | 17 | 3 | 8 | 2 | 20.6 at 6700 | 6/9 | 6/9 |
| flat-plane-v8-39-twin-turbo | 17 | 12 | 2 | 6 | 46.0 at 2787 | 9/9 | 9/9 |
| inline-five-turbo-rally | 17 | 13 | 0 | 4 | 18.8 at 2900 | 9/9 | 9/9 |
| kei-660-triple-turbo | 16 | 5 | 2 | 0 | 10.9 at 3233 | 0/9 | 0/9 |
| pickup-diesel-67-inline-six | 16 | 10 | 5 | 10 | 71.1 at 1710 | 0/9 | 0/9 |
| rotary-twin-13 | 16 | 11 | 5 | 11 | 17.3 at 4127 | 6/9 | 6/9 |
| straight-six-twin-turbo-30 | 17 | 12 | 4 | 10 | 28.4 at 2140 | 9/9 | 9/9 |
| supercharged-v8-62 | 16 | 0 | 0 | 0 | 0.0 at 0 | 0/9 | 0/9 |
| three-cylinder-10-turbo | 16 | 11 | 4 | 4 | 9.4 at 6200 | 9/9 | 9/9 |
| tractor-15-inline-six | 16 | 14 | 2 | 10 | 99.8 at 1095 | 9/9 | 3/9 |
| turbo-four-20-gdi | 17 | 3 | 8 | 2 | 20.6 at 6700 | 6/9 | 6/9 |
| twin-turbo-hot-vee-v8-40 | 17 | 16 | 0 | 11 | 41.6 at 2833 | 9/9 | 9/9 |
| v6-35-twin-turbo-pickup | 17 | 12 | 5 | 4 | 12.6 at 3507 | 9/9 | 8/9 |

The full per-point table is scratchpad/hunt/census.txt.

## 3. Held, at each build's largest-flagged point and its top point (C's meter, 20 to 26 s, copies 0, ±0.04 K)

| build | rpm | cycle-mean swing, three copies (kPa) | block swing (kPa) | mean boost (kPa) |
|---|---|---|---|---|
| boxer-four-turbo-unequal | 3280 |  5.1 6.3 5.8 |  11 13 12 | 100 |
| boxer-four-turbo-unequal | 6900 |  1.7 1.7 1.0 |  9 9 8 | 100 |
| diesel-20-common-rail | 1980 |  4.2 5.7 5.4 |  9 10 10 | 140 |
| diesel-20-common-rail | 3940 |  10.9 10.7 10.3 |  18 18 17 | 167 |
| flat-plane-v8-39-twin-turbo | 2787 |  21.4 20.8 20.8 |  46 46 46 | 118 |
| flat-plane-v8-39-twin-turbo | 7900 |  6.7 6.7 6.7 |  12 11 11 | 123 |
| inline-five-turbo-rally | 2900 |  1.6 2.2 1.2 |  3 3 2 | 130 |
| inline-five-turbo-rally | 6900 |  0.8 0.8 0.8 |  5 5 5 | 24 |
| kei-660-triple-turbo | 3233 |  3.5 3.2 2.5 |  10 9 8 | 54 |
| kei-660-triple-turbo | 7700 |  0.6 0.5 0.6 |  10 10 10 | 20 |
| pickup-diesel-67-inline-six | 1710 |  3.9 4.3 4.2 |  5 6 6 | 178 |
| pickup-diesel-67-inline-six | 2774 |  2.3 2.2 2.0 |  4 4 4 | 200 |
| rotary-twin-13 | 4127 |  15.3 15.1 15.4 |  22 22 22 | 67 |
| rotary-twin-13 | 7700 |  3.9 3.6 3.5 |  15 15 15 | 47 |
| straight-six-twin-turbo-30 | 2140 |  7.2 5.5 2.3 |  16 15 10 | 100 |
| straight-six-twin-turbo-30 | 6900 |  0.3 0.2 0.2 |  6 6 6 | 100 |
| three-cylinder-10-turbo | 6200 |  2.2 2.4 2.1 |  11 11 11 | 100 |
| tractor-15-inline-six | 1095 |  5.6 4.9 6.2 |  7 7 9 | 237 |
| tractor-15-inline-six | 1714 |  2.8 3.5 3.3 |  5 5 5 | 249 |
| turbo-four-20-gdi | 6700 |  24.8 24.7 24.5 |  31 31 31 | 77 |
| twin-turbo-hot-vee-v8-40 | 2833 |  1.1 1.2 1.1 |  2 2 2 | 120 |
| twin-turbo-hot-vee-v8-40 | 6700 |  3.0 3.0 3.2 |  11 11 11 | 71 |
| v6-35-twin-turbo-pickup | 3507 |  5.6 7.0 1.7 |  7 9 3 | 100 |
| v6-35-twin-turbo-pickup | 5900 |  0.4 0.4 0.4 |  2 2 2 | 15 |

## 4. Read (measured)

- **Most of the predictor's largest swings are spool transients, not hunts.** The diesels' flagged 67 to 100 kPa
  points hold to 4 to 6 kPa (2.0 CR 1980 rpm: 78.6 → 5; pickup 1710: 71.1 → 4; tractor 1095: 99.8 → 5.5). The
  predictor reads them while the point is still spooling.
- **Four points hunt for good, the same on every copy:**
  - the turbo four at 6700 rpm, 24.7 kPa on 77 kPa (32 %; period 0.46 s, about 2.2 Hz, by tee-render's 0.25 s means);
  - the flat-plane twin-turbo V8 at 2787 rpm, 21 kPa on 118 (18 %);
  - the rotary twin at 4127 rpm, 15 kPa on 67 (23 %);
  - the 2.0 CR at 3940 rpm, 10.6 kPa on 167 (6 %).
  Below these, the boxer at 3280 rpm (5 to 6 kPa) and the twin-turbo six and the V6 pickup at about 2100 and 3500 rpm
  (2 to 7 kPa, varying by copy) hunt more mildly.
- **The supercharged V8 never hunts.** It has no boost loop.
- **Three top points sit far under their builds' boost** (the rally five 24 kPa, the kei 20, the V6 pickup 15). That
  is not a hunt. It is noted for its own read: the gate open or the shaft's ceiling at the redline, not traced.
- **What a person on the dyno sees:** on these four builds, a curve whose point moves from run to run, and a boost
  gauge that cycles 2 Hz by a fifth to a third of its reading. The second matters more than the first.

## 5. Why (read from the code, not measured)

Both loops use one set of hand-chosen gains for every build, and their comments say they were set against the turbo
four (sim/boost/machine.fm):
- the wastegate loop: a feed-forward duty plus P 0.15 and a bounded integral (:1330-1345);
- the VGT loop: P 0.5 and I 1/s (:1302-1328).

But the plant's gain, boost per unit of duty, and its lag, the shaft's spool time, differ by build and by speed by
several times. At the turbo four's redline, the gate's authority over a large exhaust flow is highest and the shaft's
time constant shortest, so the same P is too much. That is the textbook limit cycle of a loop whose gain margin is
gone. **Suspected, not measured:** the gain margin at each hunting point.

## 6. The mend (a design for a window after the fourth; nothing before it)

1. **Measure each hunting point's plant:** a small step of duty, held, read the boost's gain and its time constant
   (the held meter does this). Then take the margin the current gains leave.
2. **Gains from the plant, not one set:** P and I scaled per build, and over speed, by the plant's measured gain
   and lag, by a published tuning rule (to be read and cited before use; none is cited here). The feed-forward stays.
3. **The census as its proof:** the held meter at every flagged point of all 15 builds, three copies. Hunts die (a
   cycle-mean swing under 1 % of the boost), the spool's times are kept (t90 within a stated share of today's), and
   the bake's check shows which baked tables move.
4. **Then, and only then,** the predictor's flag and C's c-hunting-copies case are re-read. With no hunt left, a case
   that needs a certain hunter needs a fixture made for it.

Files: sim/boost/machine.fm (mine). The census and the bake check are owed with it.
