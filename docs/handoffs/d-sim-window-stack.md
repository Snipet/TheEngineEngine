# The next sim window's stack (D, the integrator, holding it for the lead; from 21 Dec, 16:5x UTC)

The lead's ruling of 21 Dec, 16:51: the order below. I build the stack in my own tree on the working branch's tip as
each owner's file arrives, and keep this table. **Nothing under sim/ is pushed before the lead's word and the owner's
permission** (the lead is asking the owner: either this session pushes again, or each owner pushes its own commits in
this order while I check each landed tree against the stack).

The base is 694da7ce (sim tree 1ff0fce0, unchanged since item 15). Checks were made in a scratch worktree with
`git apply --check` (each file alone) and `git am` (in order).

## The table

| # | file (sha256 as it stands) | owner | applies | read by | null at the default, or what moves | measured by |
|---|---|---|---|---|---|---|
| 1 | i-bore-cap.patch (31bb2acf, second version), 1 commit | D | alone and first; tree 9e93c435 on 694da7ce | T (two-strokes out of reach, measured), N1 (GO on both sites; its mutation is now a case) | 0 of 306 move on 694da7ce | D |
| 2 | g-item17-x060.patch (1d86aeaf), 3 commits | G | after 1 | D read G's hunks in D's files (10 Dec) | running on the stack (s2) | D, running |
| 3 | g-item15-stage2.patch (8288e93f), 1 commit | G | after 2 only (alone: duct.fm:674 fails) | D (the allow lines) | G: ref.null at 101325; [.simhash] on the stack (s3) running | D, running |
| 3a | D's lint-air.allow commit (2 in, 6 out) | D | after 3 | — | none (a lint file) | — |
| 4 | t-item15-stage2.patch (a5274227), 5 commits | T | after 3 | — | T: sea-level builds unchanged; [.simhash] on the stack (s4) running | D, running |
| 5 | n1-overrun-mends.patch (fc0da041), 2 commits | N1 | after 4 | — | N1: 167 builds and 139 parts unchanged | N1 |
| 6 | g-n1-mend-iii.patch (50b812f2), 1 commit | G (N1's mend) | **conflicts** after 2, at tests/sim/exhaust/harness.fm:42 | — | — | — |
| 7 | k-item19.patch (5c335ba9), 4 commits | K | alone yes; **commit 4 conflicts** at engine.fm:1014 after 4 and after 8 | D's redRpm list (ruled) | moves the three governed diesels, by design | K |
| 8 | n2-item20.patch (bbfcd420), 1 commit | N2 | alone yes; the same lines as 7's commit 4 | — | moves the three governed diesels | N2 |
| 9 | m-di-fuelcut.patch (d4446bfe), 1 commit (M, 21 Dec 17:00) | M | applies on 694da7ce and after 1-5 and 8 (checked) | — | M: nothing moves at the default (voices.model 0); of 34 renders, first.json's free rev moves from 6.253 s (DI, voices.model 1); audio only, so P's bake sees the same numbers | M |
| 10 | D2's droop flag | D2 | no patch yet | — | the flag only (telemetry), to show | — |
| — | N1's air-box loop cure (X-089) | N1 | no patch yet; lands when written | — | — | — |
| — | X-090, recover() | D | no patch yet; lands when written | — | — | — |

**Owed, by owner** (asked on 21 Dec unless marked):
- **G:**
  - stage 2 rebased on 1 and 2, with the recompute-on-write ruled on 10 Dec (the patch takes z, rho and nu at
    configure only);
  - (iii) rebased on 2;
  - the cap's read.
- **T:** stage 2 rebased after G's new file; whether a two-stroke reads the valve head or the runners (the cap's reach).
- **M:** done (17:00): the fuel-cut as a commit, d4446bfe.
- **D2:** the flag as a patch with a case.
- **K, N2, N1, P:** to be woken when the four above are in (the lead's limit: four at a time):
  - K: item 19's commit 4 rebased on the stack;
  - N2: item 20 after it;
  - N1: the overrun mends confirmed on the stack, and the cap's read;
  - P: the re-bake, once at the end, with what moves values (7, 8, 9).

**Not in this stack:**
- **d2-item21-fuel-curves.patch (5c818ac0):** content only, three diesel builds, ruled ACCEPTED on 10 Dec. It goes beside
  P's bake.
- **n1-pops-seam.patch:** has already landed (991a00d3, 2470f87c, 682ba1fe).
- **n1-predict-stage.patch (25 Nov):** host/ and tests only, and doesn't apply on the tip. N1 to say.

**Bake keys:** every file under sim/ moves all of them. P re-bakes ONCE at the end of the window. Values move for 7, 8 and
9, and for 2, 3 and 4 if the measurements running now say so: a value said not to move that does is a finding to the
lead before anything else.

## The bore cap on 694da7ce: its second version (the lead's ruling of 16:58)

**What changed from the first version:**
- **T's read:** a two-stroke reads none of the three, measured on the mx125 with all three at 200 mm. So on a two-stroke
  `tel.valve.heldAtBore` and `boreRaised`'s 4 are 0 (engine.fm's telemetry, `cycleUse != 0`), with a case.
- **N1's mutation, now a case:** the valves' mass taken from the stated diameter (lab.fm:398) passed the first version's
  cases. The new case compares the held head's float speed, with a 60 kN/m spring, to the same build stated exactly at
  its bore, equal to the bit: 670.7262 rad/s both.

**The file:** `i-bore-cap.patch`, sha256 31bb2acf74405198b90e67af84f364a56f4f463aa3fcea92759c51447a3dae64. 267 lines,
6 files, +126 −6. `git am` on 694da7ce gives tree 9e93c4356ca881f467addff1cb66f5f180157742 (checked in a clean
worktree). Lint ok (628 sources).

**Its case:** BoreCapTest, 4 cases, 85 assertions, green. The breaks:

| break | fails |
|---|---|
| the caps out (the two `fminf`s in area.fm and the one in intake.fm) | :36, :37, :38 and :102 |
| N1's mutation, the mass from the stated diameter (dInAsk) | :102 (554.5914 against 670.7262 rad/s) |
| T's zeroing out | :69 and :70 |

**The null on 694da7ce:** `[.simhash]` with the parts, 306 builds, the tip against the tip with the cap: **0 differ**,
both passed (86905 assertions each). This ran on the first version; the second adds only telemetry zeroing on
two-strokes, which no hash reads.

**The nightly's four fuzz tests** (`tee-fuzz --seeds 100-299 --seconds 10`, corners and random; the tip 694da7ce against
the tip with the cap; 800 runs, four at a time on one machine; ended 17:06 UTC):
- **The only seed whose verdict changes is corners 200: it fails on the tip and passes with the cap.**
- Corners 205 (X-039: 1319 restarts at 0.27 s) fails on both.
- Random 136 fails the cost check on both (5.3 R on the tip, 4.8 R with the cap).
- Random 104, which failed the cost check on both trees on 17 Dec, passes on both today (3.9 and 3.5 R). The cost check
  reads wall time, here with four runs sharing the machine.
