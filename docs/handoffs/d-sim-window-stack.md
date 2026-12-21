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
| 1 | i-bore-cap.patch (ff215ef7), 1 commit | D | alone and first | N1, G, X, T asked (21 Dec): none in yet | 0 of 306 move (36f32848); on 694da7ce: running | D |
| 2 | g-item17-x060.patch (1d86aeaf), 3 commits | G | after 1 | D read G's hunks in D's files (10 Dec) | running on the stack (s2) | D, running |
| 3 | g-item15-stage2.patch (8288e93f), 1 commit | G | after 2 only (alone: duct.fm:674 fails) | D (the allow lines) | G: ref.null at 101325; [.simhash] on the stack (s3) running | D, running |
| 3a | D's lint-air.allow commit (2 in, 6 out) | D | after 3 | — | none (a lint file) | — |
| 4 | t-item15-stage2.patch (a5274227), 5 commits | T | after 3 | — | T: sea-level builds unchanged; [.simhash] on the stack (s4) running | D, running |
| 5 | n1-overrun-mends.patch (fc0da041), 2 commits | N1 | after 4 | — | N1: 167 builds and 139 parts unchanged | N1 |
| 6 | g-n1-mend-iii.patch (50b812f2), 1 commit | G (N1's mend) | **conflicts** after 2, at tests/sim/exhaust/harness.fm:42 | — | — | — |
| 7 | k-item19.patch (5c335ba9), 4 commits | K | alone yes; **commit 4 conflicts** at engine.fm:1014 after 4 and after 8 | D's redRpm list (ruled) | moves the three governed diesels, by design | K |
| 8 | n2-item20.patch (bbfcd420), 1 commit | N2 | alone yes; the same lines as 7's commit 4 | — | moves the three governed diesels | N2 |
| 9 | m-di-fuelcut.patch (4832eacc), a plain diff | M | applies; no commit or message | — | M: 42/42 null and sound cases; DI sound under the cut moves | M |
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
- **M:** the fuel-cut as a commit with its message.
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

## The bore cap on 694da7ce

Re-applied cleanly, lint ok (628 sources). Its case: 46 assertions, green. Its break (the two `fminf`s out) fails
BoreCapTest.cpp:35, :36 and :37. The null (306 builds) and the nightly's four fuzz tests (100 to 299, corners and random,
the tip against the tip with the cap) are running; their results follow here.
