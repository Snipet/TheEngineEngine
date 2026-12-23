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

## 3. The table the owner hears before anything lands

Pending: measured settled at 288.15 K on the shipped simulator, against shipped:
- under (B) for all four, and under (A) for the turbo four and the flat-plane;
- the boost threshold, the full-load curve, the back pressure, the base boost, the idle's and a pull's level in the
  mix;
- whether the turbo four's upper state at 1733 rpm survives a fed second scroll, with the turbine's inlet
  temperature in both states (C's loop).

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
