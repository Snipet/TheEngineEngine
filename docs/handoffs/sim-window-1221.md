# The simulator window of 21 Dec: the 25 steps, one commit a file (the lead, 22:54 UTC by `date -u`)

This is the stack of record, made by the lead from the owners' filed patches (`docs/handoffs/patches/<source>.patch`,
the column "from") with `git am --3way` on the working branch, then exported one commit a file with `git
format-patch`. Each file is its owner's commit: the author, the message and the change are the owner's. Nothing here
is new work.

**The base is e22b5cff** (B's `b-bake-clean-029`, on the branch since 22:53; documents may sit above it and change
nothing below). Applied in order on it, the 25 give these trees at the tip: `sim` 9be9960e, `tests` 4e81d2dc, `ui`
423416ae, `scripts` 2184115e; `app`, `shell`, `host`, `tools` and `content` are the base's (5ec979c5, 67b6f609,
af9a7561, b953fe4a, fdbdae87).

**What was run on exactly this code** (the lead's scratch tree, the same nine trees): the build with no warning; lint
ok at the tip; the whole default tier (the count is in the queue's entry of this hour). X's 384 on `sim` 9be9960e: 0
failed (13 at step 23, N1's 13, before the books). P's rehearsal bake on `sim` 9be9960e: its prediction exactly.

## How a step is pushed

```
git fetch origin claude/awesome-gates-ntdb58 && git merge --no-edit FETCH_HEAD     # your usual way to the tip
git am docs/handoffs/patches/sim-window-1221/NN-*.patch                            # your step(s), in order, no others
for t in sim tests ui scripts; do git rev-parse --short=8 HEAD:$t; done           # must be the row of your LAST step
scripts/lint.sh                                                                    # see the exception below
git push origin HEAD:claude/awesome-gates-ntdb58                                   # never forced
```

- **The four trees after your last step must be the row's.** If one differs: stop, push nothing, tell the lead what
  you got. (A document pushed by someone meanwhile changes none of the four.)
- **Only on the lead's word for your step**, and only when the step before yours is on the branch (the four trees of
  the branch's tip are the row before yours).
- **Lint: steps 3 to 9 fail `scripts/lint.sh` by design** (item 15 stage 2 before its allow list, step 10); every
  other step passes (the lead ran it at each of the 25). At 3 to 9 the only errors are lint-air's two lines, "the
  literal 101325 where the outside's pressure is meant", at `sim/exhaust/duct.fm:600` and `:658` (`:602` and `:660`
  from step 9), which step 10 names in `scripts/lint-air.allow`. Those two and no other: the lead's exception for
  this window. Any other lint error stops the push.
- **Every tip before P's bake is red on `host.sim.bakes`** (the bake's key): expected, never re-run. With B's
  `b-bake-clean-029` on the base, `shell.app.garage` is green on stale tables.
- No `[soak]` on any of the 25. P's bake carries it.
- Report from the push's own output line. Read `date -u` before you stamp.
- (Corrected 23:08: `git rev-parse --short=8` takes one revision at a time; the line above was wrong as first
  written. Found by U2, M, D2 and G in their rehearsals.)
- **HELD AT STEP 1 (23:19).** The window was called at 23:08. The integrator's session pushes nothing under `sim/`
  without the owner's permission in that session (the last one covered the twelve of 17 Dec), so steps 1 and 10
  wait for the owner; X's owner's rule asks a green whole tier before every push X makes, and every tip before the
  bake is red by the key, so steps 2, 23 and 25 wait for X's owner too. **Nobody carries another session's step
  around its owner's rule**, the lead included: the lead offered at 23:08 to push X's three and withdrew it at
  23:28, before anything was pushed. With the owner's word in the integrator's session, the one push of all 25 by
  the integrator (as on 17 Dec) needs no other session to push.
- The lead's own whole tier on the complete code state (the 25 on e22b5cff): 759 of 760, the one red
  `host.sim.bakes`.

## The steps

| step | owner | from | file | sim | tests | ui | scripts |
|---|---|---|---|---|---|---|---|
| 1 | the integrator | `i-bore-cap` | `0001-valvetrain-intake-a-sta...` | c5ab86a7 | 6b3af0ab | 19d981af | 36585885 |
| 2 | X | `x-089-cap` | `0002-tests-sim-combo-X-089-s...` | c5ab86a7 | 2a45159e | 19d981af | 36585885 |
| 3 | G | `item15-stage2-029` | `0003-exhaust-the-pipes-imped...` | 067e91e5 | 2a45159e | 19d981af | 36585885 |
| 4 | T | `item15-stage2-029` | `0004-two-stroke-the-column-b...` | d0f2695d | 2a45159e | 19d981af | b3c73ded |
| 5 | T | `item15-stage2-029` | `0005-two-stroke-the-chamber-...` | ec1dc3f0 | 2a45159e | 19d981af | b3c73ded |
| 6 | T | `item15-stage2-029` | `0006-tests-twostroke-item-15...` | ec1dc3f0 | 5f30c04e | 19d981af | b3c73ded |
| 7 | T | `item15-stage2-029` | `0007-two-stroke-every-pipe-a...` | d27ee2d6 | 5f30c04e | 19d981af | b3c73ded |
| 8 | T | `item15-stage2-029` | `0008-item-15-stage-2-from-N3...` | 371ec9a1 | 890aa72d | 19d981af | ab552dd4 |
| 9 | G | `item15-stage2-029` | `0009-exhaust-the-pipes-wall-...` | 57cce67a | 20dde1f3 | 19d981af | ab552dd4 |
| 10 | the integrator | `i-lint-air-stage2` | `0010-scripts-lint-air.allow-...` | 57cce67a | 20dde1f3 | 19d981af | 2184115e |
| 11 | N1 | `n1-overrun-mends` | `0011-combustion-a-fuelled-ov...` | d1b1c425 | 65573c99 | 19d981af | 2184115e |
| 12 | N1 | `n1-overrun-mends` | `0012-combustion-the-fuel-the...` | 1b328946 | 3f634376 | 19d981af | 2184115e |
| 13 | G | `g-n1-mend-iii-029` | `0013-exhaust-a-slug-that-lef...` | aec80b64 | 8fe7346c | 19d981af | 2184115e |
| 14 | K | `k-item19-029` | `0014-sim-ecu-a-stated-govern...` | 07ac6c65 | 8fe7346c | 19d981af | 2184115e |
| 15 | K | `k-item19-029` | `0015-sim-ecu-item-19-s-cap-g...` | a2e13d7e | 8fe7346c | 19d981af | 2184115e |
| 16 | K | `k-item19-029` | `0016-tests-core-X-057-s-case...` | a2e13d7e | 169cfeec | 19d981af | 2184115e |
| 17 | K | `k-item19-029` | `0017-sim-item-19-s-mend-B-th...` | 159aa01e | 3a9dae86 | 19d981af | 2184115e |
| 18 | U2 | `u2-item19-revlimit` | `0018-ui-revLimitOf-takes-a-d...` | 159aa01e | 8e5154bf | 423416ae | 2184115e |
| 19 | N2 | `n2-item20-029` | `0019-boost-model-0-a-governe...` | 1a5284d1 | 30d0d8a0 | 423416ae | 2184115e |
| 20 | M | `m-di-fuelcut` | `0020-sound-a-direct-injector...` | 9adb64f5 | 05cc0ea5 | 423416ae | 2184115e |
| 21 | D2 | `d2-droop-flag` | `0021-diesel-a-governed-diese...` | 6d1d4c9e | cfa70808 | 423416ae | 2184115e |
| 22 | N1 | `n1-x089-bound-noi17` | `0022-cylinder-the-intake-s-f...` | 04ff1950 | 2d665f57 | 423416ae | 2184115e |
| 23 | X | `x-089-bound` | `0023-tests-sim-combo-X-089-a...` | 04ff1950 | b20eb7d8 | 423416ae | 2184115e |
| 24 | N1 | `n1-itb-books-noi17` | `0024-intake-an-ITB-runner-is...` | 9be9960e | d9f61270 | 423416ae | 2184115e |
| 25 | X | `x-089-cure` | `0025-tests-sim-combo-X-089-c...` | 9be9960e | 4e81d2dc | 423416ae | 2184115e |

The subjects, in order:

1. valvetrain, intake: a stated valve or intake runner wider than the cylinder's bore is used
2. tests/sim/combo: X-089's builds as the bore cap's regression; X-089's line restated, not r
3. exhaust: the pipes' impedance, density and viscosity at the outside's pressure (item 15 st
4. two-stroke: the column by the port is a volume of the header's gas at the stated air (item
5. two-stroke: the chamber's sections take the outside as their mean (item 15 stage 2, at G's
6. tests/twostroke: item 15 stage 2's cases: the column by the port at the stated air; the ch
7. two-stroke: every pipe and section of the two-stroke is handed the outside (item 15 stage 
8. item 15 stage 2, from N3's check: the air box's air (airbox.fm:58, N1's) and a two-stroke'
9. exhaust: the pipes' wall loss re-made at a written pressure; commit 10's case reads the pi
10. scripts: lint-air.allow follows item 15 stage 2: the steepening's numerator and Duct's gua
11. combustion: a fuelled overrun's retard reaches its charge under the baked spark (card N1, 
12. combustion: the fuel the dilution's toll leaves no longer vanishes; the account's balance 
13. exhaust: a slug that left its cylinder alight burns in the pipe past the burned-share fit'
14. sim: ecu: a stated governor caps the redline at its high idle (X-057, item 19)
15. sim: ecu: item 19's cap gated on a diesel's governor (the integrator's review); held for t
16. tests/core: X-057's case passes with item 19's cap, and its null: a governed diesel under 
17. sim: item 19's mend (B): the cap moves the limiter, the shift points and what is shown, no
18. ui: revLimitOf takes a diesel governor's cap (item 19): ENGINE, TUNE, CAR and DYNO quote i
19. boost (model 0): a governed diesel's reference turbo matched at its rated speed (item 20, 
20. sound: a direct injector does not tick when it does not open (the fuel cut)
21. diesel: a governed diesel's limiter flag and lamp from its own droop band (hd.band), not t
22. cylinder: the intake's flow never carries the cylinder past its runner's pressure within a
23. tests/sim/combo: X-089 after N1's bound: its multi-valve heads held, its line restated for
24. intake: an ITB runner is given what its cylinder gave; the valve's stiffening's rectified 
25. tests/sim/combo: X-089 cured: its line out of Known.h, the last multi-valve row as a case

## The files' sums (sha256)

- `0001-valvetrain-intake-a-stated-valve-or-intake-runner-wi.patch` dd0661a08f53d71cc5ec0039a9ac1dde61d6e01b9916f2525e649eb1cbca048b
- `0002-tests-sim-combo-X-089-s-builds-as-the-bore-cap-s-reg.patch` c039d2456f284dc5d12946d1930927e33f1e4e4ad2392808b1315ef731b24bf1
- `0003-exhaust-the-pipes-impedance-density-and-viscosity-at.patch` c512b65668083159ebe86841643b8b7c786130e30701a72e7e221c1841235c54
- `0004-two-stroke-the-column-by-the-port-is-a-volume-of-the.patch` a9e46b6939a5d53478725da09632841c908be331b10f7fb53e34a67ecf9a45ae
- `0005-two-stroke-the-chamber-s-sections-take-the-outside-a.patch` 30e65a6156330eb34e986d50208a1eff1208fe400fe6c9f00e490c8133eeec0f
- `0006-tests-twostroke-item-15-stage-2-s-cases-the-column-b.patch` bf38fe51fc22f5be92d89ccc309e9e20dfc7c9c39b9530236d93d78467971b38
- `0007-two-stroke-every-pipe-and-section-of-the-two-stroke-.patch` eafcdbd016fd23a6f47769a543116e74ffe0d4f99b382bc62c38138e5d97c03c
- `0008-item-15-stage-2-from-N3-s-check-the-air-box-s-air-ai.patch` 031e5c7a8e538d74228a74441026b79bf546142725e828777cf972b350f9f8a1
- `0009-exhaust-the-pipes-wall-loss-re-made-at-a-written-pre.patch` 84d5957026b0a08dc0f0fa19a48cb0c0ebfe677a5e2b6a0539a34409699bb016
- `0010-scripts-lint-air.allow-follows-item-15-stage-2-the-s.patch` 6bf686b03276b35a83b590485b79686c9a1c740d7b15cbfd42bb36d2f240c57b
- `0011-combustion-a-fuelled-overrun-s-retard-reaches-its-ch.patch` 6f56d0a0893075d16449ba9344bbb51f7fc6b8d0aa6d1a0f218b4e59b6290411
- `0012-combustion-the-fuel-the-dilution-s-toll-leaves-no-lo.patch` afbd8870e28b9765e7030a07ca36eecd51189873906467f50536ce0f78b32528
- `0013-exhaust-a-slug-that-left-its-cylinder-alight-burns-i.patch` 2828a9b35dec74802f6b2dff93564ab97cb86bbf656a08a03b844004c115ea7e
- `0014-sim-ecu-a-stated-governor-caps-the-redline-at-its-hi.patch` aff0684778e9e3a3bfa1a456e90d6bdc303cc777067d0ccba8d9ab122e278c28
- `0015-sim-ecu-item-19-s-cap-gated-on-a-diesel-s-governor-t.patch` d6451b618cb6d53212e169bdfee6c30e35953fcd790a708c7fd822ac76f39a82
- `0016-tests-core-X-057-s-case-passes-with-item-19-s-cap-an.patch` 55f14baf452b77812bcaa569bba0d4877ad4ed2a875125e598f2d0899a3f45a6
- `0017-sim-item-19-s-mend-B-the-cap-moves-the-limiter-the-s.patch` 391ab405545a1bbea28f2a85f559754c8bccf043e1c3f5f76344ba41855a6642
- `0018-ui-revLimitOf-takes-a-diesel-governor-s-cap-item-19-.patch` b0918be7b451a18584e2837ea152db1d18ae5d283b1c8b22d93e02e9aaaa1a8a
- `0019-boost-model-0-a-governed-diesel-s-reference-turbo-ma.patch` 2939b4dc2f80a435028bdf257d522d568c8fede3e1d3399043d0d5efcae81dc7
- `0020-sound-a-direct-injector-does-not-tick-when-it-does-n.patch` 4e67ff7af8e443f83c7cdf8776bc5200f4d96b7967031fa92ec3f7624ab4750d
- `0021-diesel-a-governed-diesel-s-limiter-flag-and-lamp-fro.patch` d82f668b26f2893ac5a0cd095e8ca6174109527a48558e6ff0fbb4f46f84d79d
- `0022-cylinder-the-intake-s-flow-never-carries-the-cylinde.patch` 8c3ef18013035893ef1b1f9d99c00c52e67656d2322a5be1378a93629172942f
- `0023-tests-sim-combo-X-089-after-N1-s-bound-its-multi-val.patch` 946a9888e07f3bc0c873eff6dd51643284da3403e8f7d8ab7346b3cc6c3f4933
- `0024-intake-an-ITB-runner-is-given-what-its-cylinder-gave.patch` 4315790bf0e3901781ffc166b6dd2243e55dab654e73c01f853b678aa4c9d2ea
- `0025-tests-sim-combo-X-089-cured-its-line-out-of-Known.h-.patch` fc7a40ab045df630437ac19245ad25de9ddba6dbebc30adf97019fa7161504cb

## After step 25

P rebases its baked commit (25fc3e85 of its rehearsal: all 44 keys, values in the high-rev six's two tables only) on
the tip, runs the whole tier on the merged state and pushes it on the lead's word with `[soak]` on a line of its own.
Three platforms and the long run green, then the lead moves `main`. Item 17 with N1's exhaust hold, G's counters and
X's `x-060-rate` is not in this window.
