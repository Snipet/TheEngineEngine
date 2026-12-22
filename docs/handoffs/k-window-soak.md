# K: the window's nightly tests in the Linux soak (30 Nov)

`docs/handoffs/patches/k-window-soak.patch`: one commit, d47303c9, on becdac27, `.github/workflows/build.yml` only.
4377 bytes, sha256 `d665e551074c1326a28d0424ee4bccda28dbe59d36ebfcb3fc48547469b09d2c`.

Part 2 of the lead's ruling of 30 Nov 02:06. It follows X-084 (7dde9681). Part 1 is k-window-fast.patch, pushed as
043a8af2.
- "Configure the application" and "Build the application" also run for the Linux soak. The soak packs, uploads and
  runs nothing of it. A miss on the shader compiler's cache builds shaderc inside the application's build, once.
- After "The bench, quickly (the soak's runner)", a new step runs the six shell.window.* tests labelled nightly:
  `ctest --test-dir build-app -R '^shell\.(window|probe)\.' -L '^nightly$' --no-tests=error`. A count fails the step
  unless six ran.
- `tests-linux-x64-soak` keeps build-app/Testing/Temporary/LastTest*.log beside build-release's.

Measured in a container (4 cores; release, app on, tools off, tests on, at 043a8af2 with X-084), the step's own
commands: 6 of 6 passed in 174 s.

| test | s |
|---|---:|
| ref | 7.6 |
| plain | 11.5 |
| last | 7.8 |
| edits | 71.1 |
| stage.cold | 12.6 |
| twostage | 62.3 |

The soak's wall: until the first soak that carries this step, the reference is 4860 s plus the step's own scaled
time, read separately. That soak then gives the new reference, written under the gauge rule in docs/testing.md. The
line stays 900 s over.

## The nightly read's expectations restated (22 Dec, the lead's go of 15:43)

The steward's nightly read (a stored routine that fires 15:37 UTC) holds expected figures. The window's `Known.h`
(X-089 cured), today's tests and the nightly window's nine tests made five of them stale. They are restated from the
22 Dec scheduled soak (run 51034450396, built b37721e6), as read from its job log and its tests-linux-x64-soak
artifact, and nothing else in the routine changed. The counts are as of 22 Dec and rise as tests land: a higher count
is a difference to explain, not a fault.

| | was (21 Dec) | now (22 Dec) |
|---|---|---|
| (a) combo | 2574 ok + 121 ok-known | 2626 ok + 120 ok-known |
| (a) ctest | 229 run, 0 failed | 236 run, 0 failed |
| (b) silent | 145 of 252 (changed since 21 Dec) | 145 of 251 (changed since 22 Dec) |
| (d) Xeon 6975P-C | 615.59-647.23 | 615.59-653.21 (e80292d7's long run) |
| (d) Xeon Platinum 8573C | 843.24 | 843.24-885.08 (the 22 Dec scheduled run) |
| (f) the window's nightly step | six tests (ref, plain, last, edits, stage.cold, twostage): 6 ran | nine tests (the six, resize.full, detached.beside, detached.minimised): 9 ran |

Unchanged and still read so: corners 200 ok-known (a 21 Dec figure, labelled so now); combo.switch 11 to 14 not run
(14, the same on 22 Dec); the reference 5444 s and line 6344 s; the reverse rule. The 22 Dec night itself was red by
one stale case (#960, the garage library's background curves; mended by a418911a, passing on e80292d7's long run).
