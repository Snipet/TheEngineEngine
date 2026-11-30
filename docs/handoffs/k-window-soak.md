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
