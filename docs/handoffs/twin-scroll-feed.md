# The twin-scroll turbines' second scroll is never fed (N2, with G's half)

Started 23 Dec 22:39 UTC. Owner of the boost model's mend: N2. Owner of the exhaust builder: G. Trace only: no mend lands
until the owner has heard the table in part 3 (the lead's ruling, 23 Dec 22:25).

## 0. What is measured

Four shipped builds ask for a twin-scroll turbine: turbo-four-20-gdi (the default engine), the flat-plane 3.9 V8 twin
turbo, the straight-six 3.0 twin turbo and the twin-turbo 4.0 hot vee. On all four, no exhaust pipe ever reaches a
turbo's second scroll.

- **Mine** (a scratch simulator reporting telemetry only; it gives the unmodified simulator's audio to the byte on
  combo/pull.json, sha256 56c9e1dd…f0b7):
  - houseSeen, the bits of the housings any pipe reached, reads 1 on the turbo four (housing 0 only) and 5 on the
    three twins (housings 0 and 2);
  - scroll 1's mean pressure stands under the outside air: the turbo four at 6700 rpm reads 271.7 kPa abs in scroll
    0 and 87.8 in scroll 1; the flat-plane at 7000 reads 248.8 and 60.5;
  - the gate's push reads scroll 0 alone (machine.fm, house[2t]), and so reads 170 kPa gauge where the scrolls' mean
    is 78. That is why (a)'s spring rule missed on exactly these four (n2-the-gate.md §2e parts 4 to 4c).
- **G's** (one print of the builder's collectors on each, and reading; G, 22:25 and 22:28):
  - each bank gets ONE direct collector: every port goes to autoPort(i) = its bank (slots.fm:305-308);
  - a collector's group is its order among its bank's direct collectors (slots.fm:374-395), so group 1 exists only
    where a bank has two;
  - the turbo four: all four ports to collector 0, housing 0. The two V8s: bank 0 to housing 0, bank 1 to housing 2.
  - The straight-six reaches the exhaust as two banks (engine.fm:566, the layout's bank: ports 4 to 6 on bank 1,
    though its spec.engine.bank is all 0). So it takes housingOf's two-bank branch, 2 × bank + group, not the one-bank
    line I had suspected.
  - Nothing in the exhaust reads the scroll count.
- **So it is content and model together.** Each of the four asks for a twin-scroll turbine and builds an undivided
  manifold.
  - The model then stands half the nozzle on a scroll with nothing in it (an = nozzle / scrolls, machine.fm:810), and
    half the gate (0.5 × area each, :880-881).
  - The same is so on the shipped tree since the twin-scroll housing was built. 1be30697 (24 Nov) is the one-bank
    twin's grouping, not this path.

## 1. The two mends, and what each is

**(A) The divided manifold a twin-scroll turbine has: content, through G's builder as it is.**
- exhaust.primaryTo[port] sets each port's collector, and exhaust.collectorTo[c] each collector's side
  (spec/exhaust.fm:33, :48). The builder takes them before its own layout rule (slots.fm:322-326).
- Give a bank's ports two collectors by firing-order pairs, both to that bank's side. The builder then counts groups
  0 and 1, and housingOf as it is feeds every scroll:
  - housings 0 and 1 for the single turbo four (machine.fm:692);
  - 0, 1 and 2, 3 for a turbo a bank (machine.fm:688).
- The turbo four, firing 1-3-4-2: primaryTo [0, 1, 1, 0] (1-4 and 2-3, each pair 360 degrees apart), collectorTo
  [0, 0]. Checked: houseSeen then reads 3, and scroll 1 carries 186 kPa abs at 500 rad/s.
- An even-firing four and a flat-plane bank pair cleanly. A cross-plane bank (the hot vee) does not pair at 360
  degrees; a three-cylinder bank (the six as it reaches the exhaust) cannot split evenly.
- **It changes the sound** (G, by reading; not heard or measured):
  - each scroll's collector carries two pulses a cycle, 360 degrees apart, instead of four;
  - the trains meet only at the wheel, and the collectors' own resonances move.
  - Downstream is unchanged: one pipe out of the turbine.
- Limits: a bank's third and later direct collectors all take group 1 (slots.fm:391). A true one-bank twin-scroll
  twin (one bank, two turbos, two scrolls each) cannot be expressed on either side today; none of the four shipped
  builds is that case.

**(B) The boost maps a lone collector to both scrolls: an undivided feed into a divided housing is in effect a
single-scroll turbine. The model's, mine.**
- Its effect is that of scrolls 1 on these builds: the whole nozzle and the whole gate on the one fed housing.
- **(B), or a refusal, is needed as the floor whichever content chooses.** A person can ask for a twin-scroll housing
  on any manifold in the application and must not get half a turbine.
  - The model knows after the exhaust's configure which housings a pipe reached (houseSeen, as unfedTurbo() reads
    it for a twin's second wheel). A turbo whose scroll 1 is unfed can be built as one scroll.
  - Or the build refuses the pair with a warning, as the charge system's mismatches are warned (boost.fm's X-021
    warnings).

## 2. What each of the four is meant to be (a reader's search, 23 Dec; the lines verbatim)

| build | what it names itself after | the real engine's turbine | its manifold | source |
|---|---|---|---|---|
| turbo-four-20-gdi | EA888 gen 3, Mk7 Golf GTI, IHI IS20 | **mono-scroll**, with a twin-scroll inlet | 1-4 and 2-3 kept apart in the head "to a point just short of the turbocharger turbine" | Audi eSelf-Study 920243, pp. 21 and 53 (maker) |
| flat-plane-v8-39-twin-turbo | a 3.9 L flat-plane V8, a turbo a bank (Ferrari F154's class) | twin-scroll, a turbo a bank | which cylinders feed each scroll: not found | SAE Automotive Engineering, May 2015, quoting Ferrari; press |
| straight-six-twin-turbo-30 | "two twin-scroll turbos each fed by three cylinders" | **no production six of that kind found.** BMW's S55 and S58: two mono-scroll turbos, 1-3 and 4-6. BMW's B58: one twin-scroll turbo for six. | 1-3 and 4-6, a twin pipe | BMW ST1926, section 8.2 (maker) |
| twin-turbo-hot-vee-v8-40 | a 4.0 L cross-plane hot vee | twin-scroll in the AMG M177/M178 of the E63/S63 (single-scroll in the C63), the Audi EA825 and the BMW S63 | AMG: a bank's 1 and 4 in one duct, 2 and 3 in the other. BMW S63: cross-bank "8-into-4", two cylinders of opposite banks 180 degrees apart per scroll. | Daimler press text; Audi eSelf-Study 920493, p. 73; BMW press release |

The lines:
- Audi 920243, p. 21: "The exhaust ports of cylinders 1 and 4 as well as cylinders 2 and 3 converge at the
  transition to the turbocharger." p. 53: "An all new mono-scroll turbocharger is used on both the 1.8L and 2.0L
  versions of the third generation EA888 engine"; "Twin-scroll channeling of exhaust gases from the cylinder head
  outlets is continued to a point just short of the turbocharger turbine."
- BMW ST1926, section 8.2.2: "The S58 engine has a twin-turbocharger system using mono-scroll turbochargers as also
  used on the S55 engine."
- Daimler (2017 E63): "The exhaust gas from the first and fourth cylinders of the cylinder bank is fed into one duct
  and exhaust gas from the second and third cylinders to the other duct."
- BMW (M5, S63): "Each of the four manifold outlets is fed into each of the four available scrolls of the two
  twin-scroll turbochargers."
- Audi 920493, p. 73: "two cylinders create one stream of exhaust which is kept separate in its own channel inside
  the turbocharger until it reaches the turbine."

**So, for P and the owner** (the content's choice, not mine):
- **The turbo four** is, by its own source, a mono-scroll turbine behind a divided manifold. The model's nearest
  forms:
  - scrolls 1 with the 1-4 / 2-3 collectors of (A) (the pulses kept apart to the wheel, one nozzle);
  - or scrolls 2 with (A) (fully divided).
  - Shipped, it is neither: a twin-scroll turbine behind an undivided manifold, with half of it dead.
- **The straight-six** names an engine not found: two mono-scroll turbos (scrolls 1, BMW's S55 and S58) is the real
  kind.
- **The flat-plane and the hot vee** are twin-scroll by their sources and want (A). The hot vee is a cross-plane:
  AMG's per-bank 1+4 / 2+3 pairs, or BMW's cross-bank pairs, which the builder's banks may not express (G's to say).

## 3. The table the owner hears before anything lands (measured 23:02 UTC)

**Set-up:**
- the shipped simulator (kFace 0.03, the shipped springs; neither (a) nor (b)), each build's own 288.15 K;
- tee-dyno held steps, upward in one engine, each step held until the shaft is steady and the heat settles pressed
  in rounds (Dyno.cpp:452), 20 s and measured over 5 s;
- the base: duty 0 (the target set to 0) at the build's base point;
- 1733 rpm on the turbo four: the held probe, a fresh engine, from below (held at 1733 from rest), and from above
  (4500 rpm to 40 s, then 1733), read 160 to 170 s, the two halves of the window within 0.3 kPa;
- sound: tee-render's own mix, the RMS level in dBFS.

Variants:
- **(A)** the divided manifold by content: the turbo four's primaryTo [0, 1, 1, 0], the flat-plane's [0, 1, 1, 0, 2,
  3, 3, 2] (houseSeen 3: both scrolls fed);
- **(B)** scrolls 1, the in-effect single-scroll turbine of the model's mend.

No (A) for the straight-six or the hot vee: a three-cylinder bank and a cross-plane bank have no even pairs in the
builder.

**Largest first: the full-load torque, N m (and the boost, kPa), shipped against each mend:**

| build | the largest move | the low end | from 3000 rpm up | the base boost |
|---|---|---|---|---|
| **turbo four** (the default) | **2000 rpm: 389 → 269 (A, −31 %) and 237 (B, −39 %); boost 120 → 40 and 22** | 2500: 393 → 248 (A, −37 %), 400 (B); 1500: 224 → 242 (A), 199 (B) | within −2 to +5 % | 67.7 → 60.9 (A), 60.8 (B) at 6700 |
| **flat-plane** | **2000: 359 → 475 (A, +32 %); 2500: 616 → 559 (A, −9 %), 430 (B, −30 %)** | 2000 (B): 343 (−4 %) | **3000: 689 → 806 and 810 (+17 %)**; 3500 to 7500: +4 to +8 % | 80.3 → 74.9 (A), 74.8 (B) at 7000 |
| **straight-six** | **2000: 556 → 398 (B, −28 %); boost 99 → 29** | 1500: 370 → 338 (−9 %) | +1 to +7 % | 77.2 → 71.9 at 6000 |
| **hot vee** | **2000: 524 → 418 (B, −20 %); 2500: 687 → 569 (−17 %)** | 1500: 370 → 357 (−4 %) | +4 to +5 % | 61.9 → 58.3 at 2833 |

**The boost threshold** (the first step held at 90 % of the target or over):

| build | shipped | (A) | (B) |
|---|---|---|---|
| turbo four | 2000 | 3000 | 2500 |
| flat-plane | 3000 | 3000 | 3000 |
| straight-six | 2000 | | 2500 |
| hot vee | 2500 | | 3000 |

**The turbo four's two states at 1733 rpm:**

| | from below | from above |
|---|---|---|
| shipped | 40.7 kPa, 266 N m, gate 0 | **120.0 kPa, 377 N m** (the upper state) |
| (A) | 32.0 kPa, 253 N m | 32.4 kPa, 255 N m |
| (B) | 13.3 kPa, 210 N m | 13.7 kPa, 211 N m |

- **With the second scroll fed, the upper state is gone, measured:** one level from both sides.
- The turbine's inlet temperature reads 1000 and 1007 K under (A) from below and from above, and 976 and 983 under
  (B). Shipped it reads 638 and 672 K, but that is the scrolls' mean with the starved one in it, so it cannot speak
  to C's loop. C's question is answered by the state's absence, not by a temperature.

**Back pressure:** shipped's turbineIn is the scrolls' mean, the starved one in it, and is not comparable. Fed, the
turbo four at 4500 rpm reads 265 kPa abs before the turbine against 221 abs of boost, a ratio of 1.20 (A and B
alike).

**Sound, the turbo four** (tee-render's mix):

| | shipped | (A) | (B) |
|---|---|---|---|
| idle-warm (from 3 s) | −36.7 dBFS | −35.2 (+1.5 dB) | −35.0 (+1.7 dB) |
| combo/pull (4.5 to 10.5 s) | −31.4 dBFS | −29.2 (+2.2 dB) | −29.0 (+2.4 dB) |

Not listened to; levels only. The twins' sound is not measured yet.

**What it means, measured and suspected:**
- **Measured:** shipped, half the nozzle stands on a scroll with no gas. The turbine then acts as one of half the
  area, small and quick, which makes the low end's boost.
  - Fed, the turbo four comes on boost 500 to 1000 rpm later, and loses 31 to 39 % at 2000 rpm.
  - The flat-plane's low end moves both ways under (A) (+32 % at 2000, −9 % at 2500) and gains 17 % at 3000.
  - Every build's top gains 2 to 8 % (the lower back pressure, B's more than A's).
- **Suspected, not traced:** every turbine's size was matched against a nozzle half of which was dead. The match
  (machine.fm's matched A/R and wheel) assumed both scrolls carry gas. With the feed mended, each of the four may
  want its turbine matched again, and the content's boost maps and knock tables (baked on half a turbine) baked
  again.
  - The real EA888's 350 N m from 1500 rpm (the content's own note) is nearer shipped's low end than either mend's.
  - So mending the feed alone moves the default engine away from its source at the low end: the owner's question
    before anything lands.

## 4. What waits on this

- Patch (a) (kFace 0.17 and the springs) waits for the mend, then is measured again with the rule's springs. Its base
  case passes on all ten, or the rule is wrong (the lead, 22:20).
- (b) does not wait.
- Everything measured tonight on these four engines (the turbo four's two states at 1733, its tip-ins, the twins' two
  states at their tops, P's bake and the tail-bore residuals: G) was read on half a turbine.

## 5. The ECU at low speed (one paragraph, the lead's 22:28)

Read in the code, as fact:
- **The target:** the model's ECU asks for the boost from the build's boost map, by speed and gear (ecu1.fm:203). A
  build with the map on its formula gets the build's one level at every speed (maps.fm:66-68). Any low-speed taper
  is therefore the content's map; the ECU has no taper of its own.
- **Over-boost:** a fuel cut once the boost has stood over the over-boost level (ecu1.fm:213-224).
- **Knock:** nothing pulls boost on long knock retard. The retard acts on the spark alone.
- C measured that the shipped table's 14.6 degrees at 1733 rpm is the knock control's own equilibrium, not
  saturation. So no boost pull is needed to explain tonight's finding. An ECU that pulls boost on retard would be a
  question for the owner.
