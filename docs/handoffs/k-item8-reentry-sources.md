# Item 8, sources first: the fuel's re-entry after an overrun cut (the steward)

Written 10 Dec 2026, about 22:44 UTC by date -u, read on the branch at e5f59a89. This is the sources half only.
Nothing is designed or built here, and no clips have been made for the owner yet. The item's other parts (X-036's
cause, X-044's downshift under the custom engine, X-030's first burn back after an upshift's cut) are not covered.
P's docs/handoffs/p-pops-overrun.md, on the same ground, is read below where it touches this.

## What the sim does today

- **The reference ECU** (sim/ecu/ecu.fm:236-246 on this tip):
  - the cut: with the pedal up for 0.12 s above the idle + 700 rpm, `dfco` cuts the fuel;
  - the re-entry: it comes back at once under the idle + 320 rpm, or with the pedal at 0.02;
  - no ramp: the next charge is fuelled and sparked as if there had been no cut. The spark only has the idle trim's
    own correction (ecu.fm:208-218), which is not a re-entry rule.
- **ecu.model 1** (sim/ecu/overrun.fm, `OverrunCut::control`):
  - the same thresholds and the same step back;
  - `ecu.overrun.retard` is the spark taken back DURING a fuelled overrun (pops), not after it ends;
  - I found no re-entry ramp in sim/ecu/.
- **No wall film:** sim/combustion/mixture.fm:22 says "What it leaves out: wall wetting and its transients
  (carburettors and port films: later)". So a re-entry in the sim is never lean on its first charges. A real
  port-injected engine's is, because the cut has dried its port walls.
- **The record so far** (integration-queue.md, 26 Nov 07:49): this is the upshift's re-entry, not the overrun's.
  - The first firing back against the median of the four after it: the reference 1.16 (small four) and 1.51 (V8);
    the new models 1.66 and 2.01.
  - "No source sizes the first firing against the next."
  - The shift cut's length fault found then was X-047 (item 16), since landed.

## What the sources say about the re-entry

1. **The torque comes back on a ramp from low.** Torque-based ECUs resume from an overrun cut by ramping the
   torque target up from a low start to the driver's demand.
   - The ME7.1 "Funktionsrahmen", as summarised in a search I could not open in full (Scribd), describes the
     reinstatement this way.
   - So does GM's patent US8214127 ("Torque based clutch fuel cut off"): "a torque ramp from a first torque value
     up to a torque value determined by the driver input".
   - Another result notes that an abrupt torque change on recovery from a fuel cut causes shock. That one came from
     the search's summary, and I haven't read its patent.
2. **The spark carries the ramp.**
   - US4259723 (Nissan, 1981): after the fuel resumes, the timing is retarded to a fixed value, -20 degrees in its
     example, then advanced a step on each following pulse back to normal.
   - EP0007998A1 (Bosch, from US4285314): the ignition after the pedal comes back is "delayed by sequentially
     smaller and smaller amounts until the normal ignition timing is resumed".
   - A BMW E36 M44 repair manual (DME): during the cut the timing is retarded, and after the injection is reactivated
     "the ignition timing drifts back in advance direction". It also says the cut-in speed depends on the engine
     temperature and on how fast the speed is dropping. Ours is a fixed idle + 320 rpm.
   - HP Tuners' parameter guide names a tunable "DFCO disable ignition retard recovery time", the time the timing
     takes to come back to normal (GM).
3. **Tuners' figures (forums, not authoritative):**
   - Link ECU forum: about 10 degrees of retard into and out of the cut is smooth; one user's ramp was 15 degrees a
     second with a 1 s transition.
   - The 26 Nov record cites tuners at 20 to 30 degrees, ramped out over 50 to 100 ms. These two disagree by an
     order of magnitude in time, so neither sizes anything.
4. **The wall film makes the first charges lean.**
   - HP Academy's forum: a re-entry is only as clean as the ECU's film compensation, because the cut strips the
     port walls and the fuel brought back first rebuilds the film (a temporary lean condition).
   - The model behind that is Aquino's (SAE 810494, 1981; abstract read, not the paper): the wall film as a linear
     first-order process, a deposit fraction X and an evaporation time constant tau, the "X-tau" model.
   - X and tau depend on speed, load, temperature and fuel (Almkvist and Eriksson 1994, as cited; not read).

## What this means for a design (not made tonight)

- A re-entry rule has two candidate parts, and the sources support both:
  - (a) a spark ramp from a fixed retard back to the map over a number of firings or a time;
  - (b) a lean first few charges from a film, if the sim ever models one.
- (b) needs the wall film mixture.fm leaves out. That is a model, not an ECU rule, and much larger than item 8.
- (a) alone is an ECU rule. Its size is the open question: the sources give the shape (fixed retard, stepped back
  each pulse), one example value (-20 degrees, US4259723) and forum ramps of 50 ms to 1 s. None is a production
  calibration for a given engine.
- So, per the item's own words ("a ramp, if proposed, is sized from what production ECUs do, sources first, with
  clips for the owner"), the next step is clips:
  - the overrun's end on two builds, the small four and the V8, as shipped;
  - with a -20 degree retard stepped out over 4 firings, and over 0.3 s;
  - for the owner to hear before any size is proposed.
- The null would be: 0 (no ramp) keeps today's re-entry bit for bit.

## Sources

- [Link ECU forum: overrun fuel cut and ignition retard](https://forums.linkecu.com/topic/8932-overrun-fuel-cut-and-ignition-retard/)
- [HP Academy: fuel cut vs ignition cut](https://www.hpacademy.com/forum/efi-tuning/show/fuel-cut-vs-ignition-cut-1/)
- [ME7.1 Funktionsrahmen overview (Scribd)](https://www.scribd.com/document/166690773/Translated-Funktionsrahmen-Modules-22-05-2012-pdf)
- [US8214127, torque based clutch fuel cut off (GM)](https://www.freepatentsonline.com/8214127.html)
- [US4259723, method for controlling operations of a combustion engine](https://patents.google.com/patent/US4259723)
- [EP0007998A1 (Bosch)](https://data.epo.org/gpi/EP0007998A1)
- [BMW E36 M44, deceleration fuel cutout](https://manuals.autorepairshq.com/BMW/1997/318i%20Convertible%20%28E36%29%20L4-1895cc%201.9L%20DOHC%20%28M44%29/Repair%20and%20Diagnosis/Powertrain%20Management/Fuel%20Delivery%20and%20Air%20Induction/Description%20and%20Operation/Deceleration%20Fuel%20Cutout)
- [HP Tuners: DFCO disable ignition retard recovery time](https://docs.hptuners.com/CORE_ECU_Parameter_Guide/Engine_Protection/Deceleration_Fuel_Cut/Tunable_Parameter/Deceleration_Fuel_Cut_DFCO_Disable_Ignition_Retard_Recovery_Time/)
- [Aquino, SAE 810494 (abstract)](https://saemobilus.sae.org/content/810494)
- [US5119781, fuel injection around deceleration fuel cut-off](https://image-ppubs.uspto.gov/dirsearch-public/print/downloadPdf/5119781)
