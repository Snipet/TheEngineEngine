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
- the twenty bikes (`bike-*` and `engines/bike-*`);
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
- None of the twenty bikes or the straight six's part states an idle field. Their bypass is the default, so no idle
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
