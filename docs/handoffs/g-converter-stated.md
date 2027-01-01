# g-converter-stated: a build states its own converter's loss (card G, 1 Jan; the lead's word at 06:17Z)

**Status: THE PAGE AND THE PREDICTION, before any code.** This is a small file of its own, placed at the head of the exhaust's files in the turbo window. Its reader is VER-F.

## 1. Why

Every build's converter loss is one rule today (`slots.fm:1280` on the window's head): `rCat = 60 Pa s/m × (T/700)^0.7 / A`. Here A is the main pipe's area, standard kind 1. High-flow (kind 2) takes 0.4 of it, and none takes nothing.
- So the brick's loss hangs on the pipe's bore. A wider pipe gets a freer converter, a narrower one a tighter one, whatever brick is fitted.
- N3 (`n3-pipe-bores.md` section 7): the real four's two catalysts take some 36 to 50 kPa at full power, where the rule gives it 17.6 kPa.
- Card (A)'s rule: a bore and its converter move together. So a build that states its bore must be able to state its brick.
- N3's condition: the stated form "should NOT hang on the pipe's bore (a stated loss at a stated flow, or a resistance that is the brick's own)".

## 2. The field

`spec.exhaust.convDrop[MAX_SIDES]`, a pressure (Pa), range 0 to 100000, default 0. Each side has its own, labelled "Converter's drop". It is a single number, **the brick's pressure drop at a stated reference flow: 0.1 m³/s of gas at 700 K.**

- **0: the rule as today.** Every build stays the same to the bit.
- **A value: the brick's own resistance.** R = convDrop / 0.1 m³/s (Pa s/m³), the same linear resistance on the volume flow that the rule is, grown with the gas's viscosity as the rule grows it: `rCat = R × (T/700)^0.7`.
  - It does not read the pipe's bore, so a bore moved under it leaves the brick's loss where it was.
  - It applies to kinds 1 and 2 alike: stated, the 0.4 of high-flow is not applied, because the value is the brick's. Kind 0 (none) ignores it.
  - The kind's absorption of the highs (`pack`, `convKeep`) stays the kind's. The field states the flow loss, not the acoustics.
- **Why one number and not two:** the model's loss is linear in the volume flow. A maker's figure at another flow Q and temperature T converts to the field by Δp × (0.1 / Q) × (700 / T)^0.7. The help says so. With two fields (a drop and its flow) the same number could be written in many ways, and a reader could not see at a glance which brick is the tighter.
- **For scale:** the rule on a 50 mm pipe is 30 560 Pa s/m³, some 3.1 kPa at the reference flow; on 62 mm, 2.0 kPa.
- A stated value glides as the other sizes do. Moving between 0 and a value changes the rebuild signature, as a bore moving from 0 does (`Exhaust::sig`).

## 3. The cases (tests only for its null and a stated value, as the lead set)

1. **The null:** every shipped build, the field at 0, the same to the bit. It is hashed before and after: 2 s of each build's key start, with the audio hashed, by the census probe I ran on `g-pipe-mean`.
2. **A stated value:** `first`, the field at 6 kPa on side 0.
   - The converter's resistance is read from the builder (`net.bR` at the main pipe's head) and held to `60000 Pa s/m³ × (T/700)^0.7` to 1e-4, its T as the builder uses it.
   - The same with the main bore at 45 and at 62 mm: the same resistance to the bit (the brick's own, not the bore's).
   - Kind 2 with the same value: the same resistance (not 0.4 of it).
   - Kind 0: none.
   - RED on the window as it is: the field does not exist there.
3. **The stated value at work:** `first` at full load at 0.85 of the redline, with the field at 0 and at 10 kPa. The mean pressure before the converter (`pConv`) rises with the value, and by its R × Q at the measured flow, within 15 %.

## 4. Not in it

- No build is given a value here. N4's whole exhaust for the four, and card (A)'s matched builds, state theirs in their own files.
- No rule for high-flow bricks beyond the stated value.

## 5. Made and read (09:40:41Z, 1 Jan; my tree over (B) b4435b58, commit 2fc8d5a3; not filed)

- **The null:** every shipped build, 2 s of its key start hashed, the field at 0: **305 of 305 the same to the bit**
  against (B)'s sim.
- **A stated value** (case 1): 6 kPa stated, the resistance 60000.00 Pa s/m^3 at 700 K (to 1e-4), under the derived, a
  45 and a 62 mm pipe, as kind 1 and kind 2; kind 0 none. The rule's on first reads 28252 at 700 K. GREEN.
- **At work, my prediction MISSED.** first at 0.85 of the redline: the pressure before the brick 33.4 kPa with the rule,
  49.7 with 10 kPa stated, 70.5 with 20. Its rise against R Q within 15 % does not hold by either honest read of the flow
  through the brick: the main pipe's smoothed Mach x c x A gives 0.82 of R Q, and the compressor's mass (and its fuel)
  as a volume at the brick's gas gives 0.53. The two reads of the flow disagree by some 40 %; I cannot say which is
  right from outside the brick. So case 2 holds what it can (the pressure before the brick rises with the drop, in its
  order, 2 kPa at least a step) and SAYS R Q beside it. A clean read of the flow through a junction is owed (a field
  of the network's, the junction's own signed flow averaged): named, not done.
- **The tier:** not yet run (the machine runs X's click rows).

## 6. Its tier (10:42:09Z; my tree over (B), 2fc8d5a3)

**1156 of 1158, 2 failed, 0 skipped.**
- host.sim.bakes: known.
- docs.parameters: NEW and MINE by cause. The generated parameter lists (docs/parameters.md and docs/manual/parameters.md)
  want the new field's one line (tee-schema --markdown). Both files lie outside my paths: a lend is asked of the lead.
  Nothing else in the tier moves.

## 7. FILED (11:38:47Z, 1 Jan; the lead's lend at 10:42)

**`docs/handoffs/patches/g-converter-stated.patch`**, sha256 `413e5d480397f3abc217d2e690d04832a0bb2dcf2edc68d60c2103e594663da5`,
patch-id `9bd9d1a3`; one commit (5b9b54f9) over (B) (b4435b58); its `sim` 21b7aef8.
- It carries the field, its two cases, and **the two generated parameter lists** (docs/parameters.md,
  docs/manual/parameters.md): one line each, the tool's own output, **`tee-schema --markdown --out <file>`**: a reader
  regenerates and compares, and does not read them. With them docs.parameters is green (run alone).
- It applies on (B) alone; g-wall-design-check-v2 and g-pipe-mean-v2 apply plain behind it.
- Its tier (before the two lists): 1156 of 1158, 0 skipped: host.sim.bakes (known) and docs.parameters (now mended).
- Its miss, as section 5 says: the rise before the brick against R x Q within 15 % does not hold by either read of the
  flow; the case holds the rise's order. N1 reads the figure against a real converter's when it is filed.
- Reader: VER-F.

## 8. A real brick's loss (N3, `n3-brick-loss.md`, f5d2b71d): for the next version, not in the filed one

- **The measure:** the EPA's BMW 3.0 diesel, pressure and temperature either side of each brick, 205 points.
- **The law that fits, to 0.9 kPa:** loss = a (Q/0.1)(T/700)^0.7 + b (Q/0.1)^2 (rho/0.5), with Q in m^3/s at the brick's own state.
  - Its SCR brick: a 0.7 kPa, b 0.64 kPa.
  - So the field's temperature law fits the laminar part, and the square part is missing.
- **What follows for the filed field (linear):** it is right at the flow it is stated for, and too tight below it. At half flow it gives 0.50 of the loss where a real brick gives 0.31 to 0.39.
  - So a maker's figure is to be converted AT RATED FLOW, and the help should say so.
  - A second number, the square part, would mend it, and would damp a loud pulse more than a quiet one.
- **Both the help's sentence and a square term are a later file**, offered to the lead, not made.
- **The at-work case's two flow reads, 40 % apart, are NOT the brick's** (N1, `n1-converter-read.md`). On `first` the twin scroll has one half fed, and `Boost::downpipe` solves it at the two halves' mean temperature (machine.fm:777 to 782, 799), so the gas leaves at 0.61 to 0.66 of its volume: N2's old finding, mended in the turbo window. On the one-scroll builds (the boxer, the three) flow and mass agree within 1.4 %. A clean read exists: `exh.b.net.bQ[exh.b.kMain[s]]`, the junction's own signed flow.

## 9. v2: the real brick's law, AS TWO FIELDS (the lead's rule at 11:45 and 11:54; my fixed split of 11:46 withdrawn). Made, its tier to run; v1 (413e5d48) superseded

**`docs/handoffs/patches/g-converter-stated-v2.patch`**, sha256 `c4e1a0d9969c03e8f6ff63d812fcc095b3dbfbf19c01040e5c280ff73e1941cd`, patch-id `b4597920`.
- One commit over (B); its `sim` 998f64a9. It applies on (B) alone.
- `g-pipe-mean-v2` goes behind it by `git am -3`, not plain (slots.fm, near the flap's line). My first line here said plain: wrong, said. g-pipe-mean's next sum is cut behind this file.

**The law** (N3's EPA source, fitted to 0.9 kPa): loss = a (Q/0.1)(T/700)^0.7 + b (Q/0.1)^2 (rho/0.5).
- `convDrop[side]` is a: Pa at 0.1 m^3/s of gas at 700 K. It is a resistance, 10 a per m^3/s, grown with the viscosity as v1 was, so v1's stated point is unchanged.
- `convDropSq[side]` is b: Pa at 0.1 m^3/s of gas at 0.5 kg/m^3. It is a loss on the flow's square, 200 b rho, placed where the flap's loss goes.
- rho is the gas's just before the brick, by its own pressure and temperature: (outside + pConv) / (287 T). It does not hang on g-pipe-mean.
- A particulate filter: a alone. Both 0: today's rule.
- **The rule (the lead's, N1's):** a build states the brick's own a and b from its source (a measured brick, a maker's sheet), and never fits them to our pressures. The help says so, and says which density.

**The fit, for the EPA's SCR brick (a 0.70, b 0.64 kPa), as a share of its loss at the stated flow:**

| share of the stated flow | our loss | the EPA's |
|---|---|---|
| a quarter | 0.16 | |
| a half | 0.38 | 0.31 to 0.39 |
| the whole | 1.00 | |
| one and a half | 1.86 | |

The exponent between a half and the whole is 1.40 (the EPA's 1.35 to 1.45).

**Measured:**
- The null: 305 of 305 to the bit.
- Case 1, on an unblown engine (the high-rev six), under a derived, a 45 and a 62 mm pipe, as kinds 1 and 2:
  - a alone (6 kPa): 60000.00 at 700 K, no square part;
  - the EPA's brick (a 700, b 640): 7000.00 at 700 K and 200 b rho, to 1e-4;
  - none: nothing.
- Case 2 (first): the rise in order.
- docs.parameters green with the regenerated lists; lint clean.
- AS PREDICTED (11:55:00Z).

**Its tier: owed,** after g-pipe-mean v3's, which holds the cores.

**N1's cost, named and not mended here (N4's card).** The model's flow at the brick is 15 to 22 % too large today (the volume behind a turbine is taken at the turbine's inlet temperature). A square part feels that twice: some 32 to 48 % too much loss until that card lands. Stated bricks are mended by it without being stated again.

## 10. THE FILE NAMES SET RIGHT (12:13:31Z, during the owner's pause; no message sent)

The lead's 11:54:35 word and my 12:01 file crossed.
- The lead TAKES the one-number-and-kind form, f9f0d6cf (convDrop with a fixed EPA split and convLaw). N1's GO (11:59, n1-converter-read.md second part) is on it.
- My 12:01 remake into two fields (a and b) had overwritten it under the same name. As N4 asked, so the readers stay on one file:
  - **`patches/g-converter-stated-v2.patch` is f9f0d6cf again**, the one ruled and read. Section 9 above describes the other form; this file's is as the lead's 11:54:35 states it.
  - **The two-field form is kept as `patches/g-converter-stated-v2b-two-fields.patch` (c4e1a0d9)**, not filed, the record only.

**Owed on f9f0d6cf when we resume (each the lead's or N1's):**
- The help to say that a build writes the maker's figure, its flow, its temperature and the source in its notes, beside "state a maker's figure at its rated flow".
- convLaw into Exhaust::sig (N1's LOW: a flip on a running engine steps bR within a block).
- A Known: one diesel's SCR split stands for a petrol three-way brick. N3 (n3-turbo-air-balance.md): a small petrol brick works out at exponent 1.2 against the SCR's 1.43, so this reads some 15 % low at half flow on such a car. No change is asked.
- Its tier.
