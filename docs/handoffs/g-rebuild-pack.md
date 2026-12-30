# G: a build is the one its file says: the exhaust's stale flags (`patches/g-rebuild-pack.patch`)

## 30 Dec (09:46Z, G): NO LONGER HELD

The owner chose (the lead, 09:39Z): keep `stock-quiet`'s familiar sound and make the label true. So this pack goes
into the tables' window with `g-three-pass-packed` (`3f92df1b`, filed after it, its checks running). The order is
`g-junction-step`, `g-rebuild-glide`, this pack, then the three-pass, all before P's values bake. Road (ii), a
three-pass quiet by its geometry from a source opened in full, is not asked: later work the owner may want.

## PAUSED, 25 Dec (00:32Z, G)

**Filed:**
- `g-junction-step` v6 (sha256 `3af20f0a…`): VER-G GO.
- `g-rebuild-glide` v4 (`5a3935a4…`, head `fd0da2f7`): VER-G GO. The whole default tier is 1052 of 1053.
- `g-leave-layout` v2 (`47450ad6…`): VER-G GO.
- `g-rebuild-pack`, refiled: head `ae6fbb0c` (three commits on `fda90b36`), sha256 `e5238d99…df92324`.
  - It carries VER-G's two flags (the resonator's link, the pipe after a crossover), every ordered pair of resonator
    kinds, and the random walk.
  - Measured before filing: the census matches `4b3a7240` bit for bit; the 43 switches, the rule, the load's history
    and the walk (0 of 300) are green; on `4b3a7240` the new rows and 4 walk steps are red.
  - Its whole checks, under way at the pause, ended at 02:06Z (read 02:07Z): the whole default tier: 1052 of 1053 on
    `ae6fbb0c`, the one red `host.sim.bakes`, as on every head since glide v4; the census's 306 bit for bit with
    `4b3a7240`; ref 2 of 2; the rebuild cases (956 assertions), the wide (648), the nightly rebuild (953) and
    junction (490) cases, the fuzz 6 of 6, and the core (1661) and host (1181) guards all green. It does NOT land
    before the owner has chosen what the three-pass is: by itself it makes `stock-quiet` 10 to 24 dB brighter above
    1 kHz.

**Half done, where it lies:**
- `patches/g-three-pass-packed-NOT-FILED.patch` (sha256 `8c2865b1…`, one commit over `ae6fbb0c`): the three-pass's
  chambers packed by default; the help's words the measured order (Spec, `docs/manual/help.tsv`, both
  `parameters.md`); `docs/models/exhaust.md`; the rule case held to "chambers packed by their own law".
  - I began it after the owner's word (the lead 00:08Z). Your pause (00:09Z) and your withdrawal (00:11Z) reached me
    at 00:31Z, after it was written. It is a document, not a decision.
  - Its runs, which were under way at the pause, ended at 00:40Z. The census moves only `stock-quiet` against the
    refile; the 43 switches, the rule, the load's history and the walk are green; the rule is red on the refile (stock-quiet's
    four chambers unpacked), as predicted.
  - The figure for the model pages (test 8's insertion loss) is not measured on it.
- Form 3: `patches/g-rebuild-ahead.patch`, WIP, rebased on the pack's earlier `4d60614d`, NOT FILED. See
  `g-rebuild-corner.md`'s state of 19:06Z and after.

**What I'd do next, on the resume:**
1. Read the pack refile's whole checks and file its line. VER-G reads it.
2. Rebase form 3 on `ae6fbb0c` and run its whole checks. Owed with it: C's host half for `ctl.hostLoad`, S1's word on
   the `engine.fm` lines, N2's read of the boost peeks.
3. Read HEAT's walls' hunks, and run the port's-books case on them.

**FOR THE LEAD:**
1. Your 00:11Z withdrawal is taken: the three-pass's question goes back to the owner with the two roads:
   - (i) the help says the order as measured;
   - (ii) the geometry and turning losses revisited from a source opened in full.
   What each does to `stock-quiet`:
   - (i), with packing: about 2 dB rms from its old sound, still +9 to +14 dB(A) over a chambered.
   - (i), unpacked as written: much brighter.
   - (ii): not measured; it needs the source.
2. Do you want the NOT-FILED patch's help words ("the four in the order they are loud") kept whichever road is chosen?
   They are true on both.


**Status: FOR READING (24 Dec 23:28Z). IT LANDS ONLY WHEN THE OWNER HAS CHOSEN FOR `stock-quiet` (below), as the lead
ruled at 22:05Z.** The whole default tier: 1052 of 1053 on `4b3a7240` (the one red is `host.sim.bakes`, the
program-keyed table).
- Two commits on glide v4 (`fda90b36`), head `4b3a7240`, sha256 `1aeb3c68…ef0d87446`.
- Files: `sim/exhaust/slots.fm` and `tests/sim/exhaust/RebuildKindTest.cpp` (new).
- Every figure is measured on Linux. Bounds and predictions were written first in `g-predictions-24dec.md` (24 Dec,
  19:09Z–22:06Z), misses included.

## What was wrong

**Flags put right only at configure.** A pipe's packing (`Duct::packOn`) and scattering (`backOn`, `bComp`) were set by
the builder only for the pipes whose role asks for them, and put to none only at configure. So a role that ended left
them on:
- a three-pass muffler (unpacked by design) kept the packing of the chambered (slots +0, +2) or the straight-through (+0)
  before it;
- a side's main pipe that is no muffler's inlet kept the scattering it had as one.

**"Before" came three ways:**
- a rebuild on a running engine (a kind typed, a resonator added);
- an earlier pass of the build's own configure;
- the build loaded before it. The census and the application load a build onto a player reset to the default, so the
  default is configured first, and its chambered packing and main pipes' scattering stood on the next build's slots.

**So on `main` today a build's settled sound can depend on the build loaded before it, and on whether it was reached by
an edit.**

## The mend

- The three-pass's four pipes get `pack(700, 0, 4000, 0)` on every build: none, with one key, so the cache holds.
- On every pass, before the side loop, a main pipe that is no side's inlet (`prevMuf` of a side on, without a bypass)
  has its flag put to none. Only the flag is reset, not through `back()`, whose `setDelay` snaps the delay. An inlet is
  left untouched.

## The shipped builds whose sound it changes: 28 of 306 (the census against glide v4), each right by the rule after

| build | why it was not its own |
|---|---|
| `archetypes/flat-plane-v8-39-twin-turbo` | within its own configure: a main pipe that is no side's inlet scattering |
| `archetypes/straight-six-twin-turbo-30` | within its own configure: a main pipe that is no side's inlet scattering |
| `archetypes/twin-turbo-hot-vee-v8-40` | within its own configure: a main pipe that is no side's inlet scattering |
| `archetypes/v6-35-twin-turbo-pickup` | within its own configure: a main pipe that is no side's inlet scattering |
| `boost/twin-turbo-v8` | within its own configure: a main pipe that is no side's inlet scattering |
| `combo/findings/x024-tiny-engine-huge-inducer` | within its own configure: a main pipe that is no side's inlet scattering |
| `combo/pack/turbo-v8-dual-all` | within its own configure: a main pipe that is no side's inlet scattering |
| `exhausts/dual-x-resonated-valved` | carried from the default's configure: both main pipes (48, 63) scattering, no side's inlet |
| `exhausts/glasspack-straight-through` | carried from the default's configure: both main pipes (48, 63) scattering, no side's inlet |
| `parts/engines/flat-plane-v8-39-twin-turbo` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/engines/straight-six-twin-turbo-30` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/engines/twin-turbo-hot-vee-v8-40` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/engines/v6-35-twin-turbo-pickup` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/exhausts/h-pipe-dual` | carried from the default's configure: both main pipes (48, 63) scattering, no side's inlet |
| `parts/exhausts/stock-quiet` | carried from the default's configure: the chambered's packing on its three-pass (+0, +2), and both main pipes scattering |
| `parts/turbos/boxer-four-turbo-unequal` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/diesel-20-common-rail` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/flat-plane-v8-39-twin-turbo` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/inline-five-turbo-rally` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/kei-660-triple-turbo` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/pickup-diesel-67-inline-six` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/rotary-twin-13` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/straight-six-twin-turbo-30` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/three-cylinder-10-turbo` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/tractor-15-inline-six` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/turbo-four-20-gdi` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/twin-turbo-hot-vee-v8-40` | within its own configure: a main pipe that is no side's inlet scattering |
| `parts/turbos/v6-35-twin-turbo-pickup` | within its own configure: a main pipe that is no side's inlet scattering |

All of them break the rule on glide v4, and none does on the mend (the second case below). The ones "within its own
configure" show in a build loaded alone; the four "carried from the default's" show only in the census's load order.
Commit 1 alone moves only `stock-quiet`.

## What a person hears: three of them, before (glide v4) and after (the mend)

- Each is loaded and driven the way the census does it.
- **Idle** is the second 1 s of idle; **pull** is 1 s at full pedal.
- Third octaves from 50 Hz to 20 kHz, over 32768 samples with a Hann window.

| build | idle | pull |
|---|---|---|
| `archetypes/twin-turbo-hot-vee-v8-40` | level −0.64 dB, sharpest ×0.98, 250–794 Hz down 1.7–3.1 dB, 198 Hz +1.5 | +0.02 dB, ×1.09, 1.26 kHz +1.1 |
| `exhausts/dual-x-resonated-valved` | −0.12 dB, ×1.12, 198 and 794 Hz +1.3 and +1.5 | +0.02 dB, ×1.13, no band over 1.25 dB |
| `parts/exhausts/stock-quiet` | −0.22 dB, **×10.3**; every band above 1 kHz up: +7.6 dB at 1 kHz, +13.6 at 4, +18.8 at 8, +24 at 20 | −1.53 dB, **×4.8**; 50–630 Hz down 1–6 dB; above 2 kHz up 5–19 |

The hot vee's idle moves 6–9 % in settled rms for 0.3 K of wall on its own. It is a sensitive idle, not a fork (looked at
20:31Z), so part of its idle figure may be that.

## `stock-quiet`: the owner's choice, before this lands

- It is the only build of the 306 with a three-pass, and no whole build copies it.
- It has been heard as a three-pass with packing the model doesn't give a three-pass: the default's chambered packing,
  left on its chambers. Measured: the same seven coefficients on the same four slots as the default's own `pack()`, to
  the last digit a float holds.
- There was never one old sound. Loaded after another build, it carried that build's packing or none. The census's sound
  (after the default) is the one most often heard.

The three options, each against the census's old sound (third-octave rms over the bands, and the worst band):

| option | idle | pull | notes |
|---|---|---|---|
| (a) the part as its file says: an unpacked three-pass, what the mend gives | 11.5 dB rms, worst +24 at 20 kHz | 9.0 dB rms | much brighter |
| (b) the nearest the model has: a chambered at dial 0.4 (the file has 0.85) | level −1.32 dB, 2.8 dB rms | −0.55 dB, 2.8 dB rms | 315 Hz stays about 9 dB louder in every chambered figure tried |
| (c) a three-pass that can be packed, set to the default's chambered figures | the census's old sound, to the bit | the same | needs a Spec field the model lacks (`exhaust.mufPack`, default none, so no other build moves); nothing of it is written until the owner chooses |

For (c), "to the bit" rests on the code and on the measured coefficients.

Whether real quiet stock mufflers pack a reverse-flow can is answered only from memory here (Munjal, *Acoustics of Ducts
and Mufflers*). The source hasn't been opened, so it is no citation.

## The cases (all nightly, `RebuildKindTest.cpp`)

**1. Every part a rebuild switches is the one built from the start.**
- 34 switches: the 12 muffler pairs, the resonator, the converter, the hot vee's crossover kind, the bypass, a stepped
  primary.
- What it holds: every used pipe's flags exactly; the settled sound 2.5–3 s after the switch; and the same half a second
  after it.
- Floor: the given build with its walls 0.3 K warmer.
- Two named transients in the early window: `first`'s mufKind 0→2 and bypass 0→1, gone by 2.5 s. Their carrier is open;
  ruled out are every field of the exhaust, its heat, the books' gain, the rotor, the charge side and the ECU's loops.
- Green on the mend. On glide v4, 5 switches' flags and 3 settled sounds are not the build's.

**2. Every shipped build holds the rule** (no main pipe scatters unless it is an inlet; no three-pass is packed), in the
census's order and on its drive.
- 0 of 306 break it on the mend; 28 on glide v4, exactly the census's 28.

**3. A build loaded after another has the flags it has loaded alone.**
- The 306 after the default, and a dozen pairs chosen to differ: a three-pass after a chambered and the reverse; a
  straight-through after a chambered; a plain after each resonator; a single side after a dual X and the reverse; a
  stepped primary after a plain; a bypass after none; model 0 after model 1 and the reverse.
- 0 on the mend. On glide v4, 6: the four after the default, a three-pass after a chambered, a dual X after a single.
- The sound's bits differ across a load by the random numbers that run on (S1, by design), so this case holds flags,
  not bits.

## Its checks on `4b3a7240`

Measured on Linux (23:28Z), as predicted:
- **The whole default tier:** 1052 of 1053 on `4b3a7240`; the one red is `host.sim.bakes`, the program-keyed table.
- **The census against glide v4:** 28 of 306 move, the 28 above exactly.
- **The rest:** ref.* nightly 2/2; [rebuild] default 4 of 4; the three nightly cases 3 of 3 (and the 34-switch case
  alone); junction nightly 2/2; fuzz on s1-guard-bounds 6/6; [guard] core 11/11, host 4/4.
