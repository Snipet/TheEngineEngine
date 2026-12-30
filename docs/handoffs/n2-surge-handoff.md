# Handoff: the compressor's surge at low speed and full pedal (N2, 30 Dec 2026)

Written for the session that takes VER-F's finding (docs/handoffs/ver-f.md section 63; the lead's message of 30 Dec
11:48 UTC). N2's context is spent; nothing here was run for this finding. Read these first, in this order.

## The finding, as VER-F gives it (not N2's measure)
- On sim 45adf5c7, at low speed and full pedal, shipped builds surge.
  - the 2.0 diesel: 1500 to 2000 rpm, 243 N m at 1800 against the real engine's 320 from 1750;
  - the pickup diesel: the same;
  - the tractor: in bursts at 900 rpm;
  - the hot vee: at 2000 rpm, quiet for 35 to 50 s, then deep surge for good; at 2500, from the first 10 s;
  - the petrol four: does not surge.
- VER-F's reading: the average operating point lies right of the surge line (1.19 to 1.31), but the firing pulses'
  troughs cross it. The sizing rule's 10 % margin is on the average, and for diesels only.
- In scratch, a turbo size of 0.8 cures the 2.0 at 1800 (320 N m) for 2 % at 4000. None of these cures it: stating the
  torque peak, a lower target, half the charge volume.

## What already exists (read before writing anything)
- **The sizing and the surge guard:** docs/handoffs/n2-calibration.md, its opening section. The compressor is sized at
  the design tip speed, and the guard sits at 0.9 of the map's knee, the model's measured onset. Its "Open" item 1 is
  the surge cap, held.
- **The surge cap, built and held, changes nothing:**
  - the patch: an earlier N2 scratchpad, gone; rebuild it from the page if it is wanted. The cure named then was the
    compressor map's width, from published maps;
  - the compressor map model: docs/measurements/calibration/boost/compressor-map-model.md;
  - the design point: docs/measurements/calibration/boost/design-point.md;
  - (b) in the matching: docs/measurements/calibration/boost/b-in-the-matching.md.
- **The surge census, held 130 s, every boosted build:** docs/handoffs/n2-the-gate.md §2b part 5. It holds the deep
  rows: the hot vee at 2918 and 2445, the flat-plane at 2664, the six at 1991, 2482 and 2973 (S1's lost charges), the V6
  at 3100.
- **The same rows on the stage law:** docs/handoffs/twin-scroll-feed.md §3k and §3m. Every deep row still reverses:
  neither cured nor worsened.
- **The 2.0 diesel at 2014:**
  - twin-scroll-feed.md §3k: shipped cycles on 7 of 7 nudged copies; on the stage law 4 of 7 are steady (the start
    chooses);
  - n2-the-gate.md §2c and §3: the warm-start cycle, the vanes' floor, the 18 Hz idle;
  - n2-idle-surge.md: the surge flag's law (the flow negative, OR phi under 0.9 of the knee with the ratio over
    1.15).
- **The model's state:** the stage law and the feed are a five-patch series, filed and approved by VER-G but not
  landed (twin-scroll-feed.md, STANDING STATE at its head). Any surge mend must be measured on both trees, shipped and
  that series, since the law moves the low end. N3's zc fault (machine.fm:781, the housing's give, doubling at 48 kHz)
  is open as N2's (b), and it moves low-speed boost by 2 to 6 kPa.

## What the lead asks (30 Dec)
1. Is it the SIZING (the margin taken on the pulse's trough, for petrol too) or the SURGE LAW letting a trough of a few
   milliseconds flip it? VER-F is timing the troughs. Give a source for how a real compressor behind a four stands to
   its surge line.
2. A mend as a patch FILED, not landed.
3. A TABLE for the owner before any shipped engine changes: every shipped boosted build, low-speed full-load torque
   and boost before and after, with the real engine's figure where the build names one.

It moves values, so it rides a window after the tables' one.

## Method that held tonight (24 Dec), for the new session
- Predictions are written before every run. Comparisons run in one binary on one base. Held points run about 5 minutes
  from below and from above, warm start, with the ambient stated and the drift between window halves stated.
- **The heat settles:** a point read before the exhaust walls warm reads a different state. Pressed, the walls settle
  in seconds (§3n).
- Nudged copies (the ambient ±0.01 to 0.03 K) for any state that the start chooses.
- The probe used: an N2 scratchpad patch (gone) on tests/host/EngineTest.cpp, `[.n2held]`, configured by env:
  N2_PROBE_SIM, N2_HELD_LIST, N2_NOPRESS, N2_INITWARM, N2_ABOVE, N2_T90, N2_THR, N2_SERIES. Rebuild it from
  twin-scroll-feed.md's set-ups. It is never committed.
