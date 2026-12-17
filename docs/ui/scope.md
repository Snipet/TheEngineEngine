# SCOPE: the instrument bench

*Package U5. Code: `ui/views/scope/`. Tests: `tests/ui/views/ScopeTests.cpp`. Pictures: the software rasteriser's.*

Six plots, everything live, read only while the workspace is shown or open in its own window (its `step()` runs only
then), all held by **FREEZE**. Every plot has the kit's hover cursor: a line and each trace's value at it, in the title line.

| Plot | What it shows | Reads |
|---|---|---|
| CYLINDER PRESSURE | Cylinder 1 over its cycle (axis ticked at TDC and BDC), in crank degrees after firing top centre (found as the higher-pressure of the two smallest volumes). The valves' open periods as bands (INTAKE, EXHAUST) with IVO/IVC/EVO/EVC in numbers, the spark (dashed), half the charge burned (dotted), the peak marked; peak and angle as numbers in the bar; under it the knock retard by cylinder (amber with its degrees while it retards) and the knocks counted | Scope `pressure`, `volume`, `liftIntake`, `liftExhaust`, `degrees`; telemetry `ecu.advance`, `ecu.halfBurn`, `ecu.knockByCylinder[i]`, `ecu.knock` |
| P-V LOOP | The same cycle against volume, linear or log-log (**LOG P-V**); EVO, IVC and the spark as points | Scope `pressure`, `volume` |
| PORTS | Intake (solid, cold) and exhaust (dashed, hot) port pressures over the cycle, with the valves' bands and the air outside | Scope `portIntake`, `portExhaust` |
| OUTPUT WAVE | The output's last whole cycles (about 50 ms), its end at cylinder 1's cycle start so it stands still at a steady speed; on its own rising edge when there is no crank angle | `outputTail`; telemetry `engine.speed`, `engine.crank`, `sound.rate` |
| SPECTRUM | A 4096-point FFT (Hann, power smoothed over 0.12 s, analysed at most 30 times a second) in dB against log frequency; the firing frequency (the order of cylinders per revolution) and its multiples marked and numbered | `outputTail`; `engine.speed`; the layout's cylinders |
| SPEED MAP | The spectrum against engine speed (a Campbell diagram), 72 x 56 cells filled as the engine sweeps (brighter is louder, a scale beside the title); the firing orders as slanted dashed lines; the speed now in the accent. **CLEAR MAP** empties it | as SPECTRUM; `engine.redline` sets its range |

The inspector has no Spec page of its own: the listener (`sound`) is LISTEN's (docs/ui/listen.md).

**Absent data** draws an empty plot with words saying what is missing, and a dash for a number; nothing is made up
(`scope.absent`). Names read that the simulator does not write yet: Scope `portIntake`, `portExhaust`; telemetry
`ecu.advance`, `sound.rate` (48000 is assumed until then). U1's demo has all four, so the tests and pictures show them.

**Its own window** (card FG3: `ui/app/Detached.{h,cpp}`, `AppFrame::makeDetached`, `app/Main.cpp`). **OWN WINDOW**
in the tool row, beside FREEZE, opens SCOPE in a window of its own beside the main one (another display when there
is one, else to the right of the main window where it fits, else centred: `app/DetachedWindow.h`), 1280 x 800 so
that all six plots show. It is shown only where the shell can open a window (`FrameServices::detach`): not in
`tee-headless`, the rigs or the reference's panel, and not in SCOPE's own window. The window is a second SCOPE over
the frame's own context (the document, the telemetry, the Scope source, the units); its FREEZE, LOG P-V, plots and
speed map are its own. Under a header (SCOPE and the status line's first line) it fills the window; its title is
`SCOPE - <build>* - TheEngineEngine` (the star while the build is unsaved). One SCOPE is live at a time: while the
window is open, the main window's SCOPE stage is a card, "SCOPE is open in its own window.", with **Show** (the
window restored if it is minimised, then raised: `bringForward` in `app/Main.cpp`) and **Bring back**, and the
frame's own SCOPE is told it is not shown (`shownChanged(false)`), so it reads nothing. **Bring back**, or the
window's own close button, closes the window and SCOPE is on the main stage again; closing the main window closes it
too. The driving keys reach the car whichever of the two windows has the focus (the shell's raw route,
`app/WindowEvents.h`): a text field of the main frame holds back only the main window's keys, and only while the
main window has the system's focus; Cmd or Ctrl with Z, Y and F are handed to the frame (undo, redo, the search,
which raises the main window); F2, F9 and Cmd or Ctrl with N, O or S open their menu or dialog in the main window,
raised to be seen. A key hold begun in it ends when it loses the keyboard, is minimised or is hidden, as in the main
window. `--detach scope` opens it at launch. Tests: `detached.open`, `.rest`, `.keys`, `.keys.field`, `.build`,
`.keyslost`; `shell.window.detached`.

**At rest** (frozen, or the output unchanged) `moving()` is false and `drawKey()` stands (`scope.rest`, `scope.freeze`).

Tests: `scope.stage` (+`.dpi1`), `scope.large` (+`.dpi1`, `scope.paper`), `scope.campbell`, `scope.logpv`,
`scope.absent`, `scope.fft`, `scope.freeze`, `scope.rest`.
