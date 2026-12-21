# The ITB runners' books: phantom air from the valve's stiffening (card N1, 21 Dec)

The second mechanism behind X-089's last 13 runs, and the lead's ruling of 19:02: it's a books error in every
engine with a throttle body a runner (ITBs), the shipped ones included. On the shipped engines it doesn't diverge,
because the plates' idle bypass and the blip vent it. It only diverges where nothing can vent it. This page gives the
identity, the measurements and the proposed cure. The patch and its table on all 22 ITB builds come next. Nothing under
`sim/` is pushed.

All measurements were taken on the sim window's stack: 694da7ce + the cap 31bb2acf, item15-stage2-029, the lint-air
allow, the overrun mends, G's (iii), item 19, item 20, M's fuel-cut, D2's flag, item 17 -029, then
n1-x089-bound-029. I used scratch tallies in `cylinder.fm` and `intake.fm` and hidden run-only probes; none of them
is kept.

## 1. The identity

- The intake valve gives its runner `qIa = g q`, while the cylinder books `q`. Here `g = 1 + gk q` is the pipe's
  first-order stiffening (`duct.fm`, Valve: the simple wave's pressure for a flow, capped at 1.6).
- Over any stretch, the runner therefore gains, beyond what the cylinder gave:

      sum (g - 1) q dt = sum gk q^2 dt  >=  0

  The flow's back and forth is rectified into volume that no cylinder gave.
- **The plenum path gives it back every sample.** That is `intake.fm`'s `mStiff` and `mValves`: the plenum gives up
  what the valves took beyond what the runners were given (card N1, 25 Nov).
- **The ITB path has nothing that does.** Each runner's far end is its plate, and the plate's flow answers only the
  pressure. So the excess stays in the runner until the plate lets it out.
- **Where it diverges:** X's row of the X-089 family (5 valves a cylinder, `portIn` 2, bore/stroke 2, each intake
  held at the bore, the backflow-conserving cylinder on).
  - While cranking with the plates shut, the runners were handed 2.4e-2 m^3 beyond what the cylinders booked, 17 times
  the volume booked. Their mean pressure climbed from 101 to about 540 kPa, and the engine diverged.
  - The cylinders themselves were held by the bound (their largest per-sample share was 0.55).
  - The conserving cylinder makes the back and forth large enough: the same build with wall heat 0 passes.
  - Open trumpets don't help, since the excess sits in the runner, before the plate.
  - With a plenum (`throttleKind` 0) it passes, because the plenum's books give it back.

## 2. The shipped engines

Twenty-two builds state ITBs ("A body a runner"):
- the nineteen bikes (six `bike-*` and thirteen `engines/bike-*`);
- the high-rev straight six (its archetype and its part);
- X-022's finding.

I measured four of them. Each run cranks for 1 s, idles 2 s with the throttle closed (after a 1.5 s settle), then
blips 0.6 s and lifts into a 1.2 s overrun.

The table gives the runners' excess (what they were handed beyond the cylinders' books) as a share of the air the
plates let in over the same phase:

| build | conserve | crank | closed-throttle idle | overrun |
|---|---|---|---|---|
| bike-supersport-600 | 0 | 3.5 % | 4.8 % | 20 % |
| archetypes/straight-six-32-high-rev | 1 | 1.6 % | 1.4 % | 31 % |
| engines/bike-i4-screamer | 0 | 5.2 % | 6.5 % | 35 % |
| engines/bike-single | 0 | 2.0 % | 3.4 % | 20 % |

- **None diverges.** The bypass and the blip vent the excess.
- **But the books are wrong at closed throttle.** That much of the runners' air is air no cylinder took, so the
  runners hold their idle and overrun pressure above what the books give.
- **The runners' mean drift per cycle** (asked at 17:03): −1.6 to −9 kPa a cycle while cranking, +38 to +750 Pa a
  cycle at idle, −0.7 to −2 kPa a cycle on overrun.
  - These are dominated by the real pull-down and settling, so they don't measure the pump.
  - The excess above is the measure of it.

**Which idles were set by hand (the lead's (3)):**
- None of the nineteen bikes or the straight six's part states an idle field. Their bypass is the default, so no idle
  bypass was set against this air.
- `archetypes/straight-six-32-high-rev` runs the Maps ECU with a stated idle target, `ecu.idle.speed` 89.0 rad/s
  (850 rpm). That idle is closed-loop, so the controller takes up a change. Its baked tables (cam map and knock limit)
  are re-baked by any change under `sim/` in any case.

**Packing** (`n1-packing.patch`) only makes the valves smaller, and the excess scales with q^2. The shipped bikes are
4-valve heads well inside the packing bound and still carry 20 to 35 % on overrun. So if packing alone removes the
13, it is a smaller valve hiding the same pump, not a cure.

## 3. The cure proposed (the lead's ruling of 19:02: write it, its own patch after the bound)

- **Where:** in the ITB path, each runner is handed what its cylinder gave.
  - The stiffening's waves are kept: g q stays the shape of what the runner gets, sample by sample.
  - Their rectified mean is given back, as `mStiff` does for the plenum: a running mean over 20 ms of each port's
    (g − 1) q, taken back out of what the runner gets at the valve's end.
  - Nothing is fitted. The 20 ms is the plenum path's own, so the two paths keep one set of books.
- **Its case** (module level, ITBs and plenum both, so the two paths are pinned to the same books): a closed runner
  with a valve exchanging a zero-mean flow holds its mean pressure. Today the ITB path's gains.
- **It moves shipped builds**: the 22 ITB builds, above all at closed throttle. So it comes with its table, like
  item 17, as the lead asks:
  - idle speed and idle manifold pressure;
  - the overrun: the manifold through a lift from high rpm, the fuel cut's entry and exit, pops, and the level at
    the listener and beside the car;
  - the torque curve's peaks (wide open, the plates vent it);
  - cranking and the start;
  - changes of kind (stall, hunt, an idle to re-set);
  - the five largest and the medians, and in words what a rider would hear;
  - the other 284 builds identical by `[.simhash]`.

## 4. The patch and its table (written 19:15 UTC by `date -u`)

**`docs/handoffs/patches/n1-itb-books-029.patch`** is one commit on the stack, after n1-x089-bound-029. It touches
`sim/intake/intake.fm` (`Intake::given`), `sim/engine.fm` (each port's (g − 1) q summed beside its g q) and the case
(`tests/sim/intake/ItbBooksTest.cpp` with `itbbooks.fm`). It applies to a fresh stack, and lint is ok (636 sources).

- **The case.** One runner with its plates or throttle shut and no bypass, and a valve exchanging a zero-mean flow made
  in the harness.
  - With ITBs the runner's mean ends within 2 % of the air its plate draws from. Before the patch it sat 9 % over, at
    110.6 kPa. What remains, 1.3 % under, is the shut plate's own orifice rectifying the ripple: its flow goes as the root
    of its difference.
  - With a plenum, the plenum gives up what the runner was given, 1.2 % apart.
  - Without the patch it fails at :30.
- **The null.** `[.simhash]` with the parts, against the stack with the bound: exactly the 22 ITB builds move, and the
  other 284 are identical.
- **X-089's last 13** (X's row: 5 valves, `portIn` 2, bore/stroke 2, both pressures) now pass, and `tee-tests-intake`
  passes whole.

**The table: the 22 ITB builds, the stack with the bound against the same with this patch, in one binary.**

The measures are G's probe (`docs/handoffs/probes/`): the predictor's peaks, a start and 4 s of idle, and the
fixed-gain true level. A second probe of mine adds the start, a free-rev blip to 0.85 of the redline (1.5 s at most),
and a 2 s lift.

| measure | median | median of the size | the largest |
|---|---|---|---|
| peak torque | −0.28 % | 0.67 % | x022's finding −2.0 %, supersport 600 +1.7 %, v4-bigbang −1.4 % |
| peak power | +0.32 % | 0.52 % | x022's finding −8.1 %; of the shipped, bike-single +2.9 %, twin-180 +2.6 % |
| idle speed | −0.8 rpm | 2.9 rpm | vtwin-90 −7.2 rpm, triple −7.1, x022 −7.0, i4-crossplane −6.7, single +6.6 |
| idle manifold | −0.07 kPa | 0.11 kPa | twin-180 −0.60 kPa, single −0.38 |
| idle level | +0.07 dB | 0.10 dB | supersport 600 +1.95 dB, twin-360 +0.79 dB |
| level at peak power | −0.01 dB | 0.03 dB | twin-180 −0.59 dB |
| overrun manifold, lowest | −3.4 kPa | 3.4 kPa | naked-twin 15.5 → 8.0 kPa (the floor), v4-screamer 33.1 → 25.7 |
| overrun manifold, mean of the lift | −3.6 kPa | 3.6 kPa | i4-600 42.3 → 36.2 kPa, v4-screamer 38.1 → 33.1 |
| overrun level | 0.0 dB | 0.08 dB | supersport 600 +0.9 dB, cruiser −0.5 dB |
| time to fire | 0 | 0 | none moves |

- **The peak speeds move on flat curves.** vtwin-90's torque peak goes from 2927 to 7245 rpm and i4-crossplane's from
  9191 to 5809. The curves are flat within their ripple, and the peak's place moves; the torque at it moves under 1.5 %.
- **The fuel cut's entry and exit, and the pops.**
  - The 22 run the reference ECU, and none cut its fuel on these lifts: `engine.firing` never fell to 0 in either
    tree.
  - No pop or after-fire was made in either tree.
  - So neither moves, and there is nothing to show.
- **Changes of kind: none.** No build stalls, hunts, faults or fails to fire that didn't before.
- **What a rider would hear.**
  - At idle, nothing for most. The supersport 600 is 2 dB louder at idle and 1 dB louder on the lift. Its runners no
    longer hold the phantom air, so its plates draw harder at the same idle speed.
  - On the lift, the runners now pull a deeper vacuum, by some 3.5 kPa. That is what a closed-throttle overrun on ITBs
    does without the phantom air, and the engines come down about as before (the end speed after 2 s moves a median
    25 rpm).
- **Calibration (the lead's (3)).** No shipped ITB idle was set against this: see section 2. Nothing in content needs
  re-setting by these numbers.
