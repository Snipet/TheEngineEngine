# Writing a build file

A build is one JSON file holding the whole machine: the engine, the car, the tune, the air and the listener. The
application writes one when you save, but you can also write one by hand (or have an agent write one) and open it like
any other. This page has everything needed for that. Each field is listed in [Every setting](parameters.md). The
format's contract is in [docs/formats.md](../formats.md), "A build". What follows was checked against the loader
(`host/src/Build.cpp`, `Build::load`) and against the example below, loaded in a test rig and in `tee-headless`.

## Where builds live

| | Where |
|---|---|
| Your own builds (Save writes here) | macOS: `~/Library/Application Support/TheEngineEngine/builds/` |
| | Windows: `%APPDATA%\TheEngineEngine\builds\` |
| | Linux: `$XDG_DATA_HOME/TheEngineEngine/builds/`, else `~/.local/share/TheEngineEngine/builds/` |
| | Anywhere: the folder named by the environment variable `TEE_USER_DIR` (it overrides the three above) |
| The shipped builds | `content/builds/` beside the application (in the macOS app: `Contents/Resources/content/builds/`) |

Each `.json` file in your folder appears in the application's list of builds under its file name, the next time the
list is opened. A shipped build of the same name is listed as `name (shipped)`. Saving writes `<name>.json` into your
folder and never over a shipped file. To try a file without copying it anywhere, run
`tee-headless --preset path/to/file.json`, which prints what the loader said (see "What loading does" below).

In the window, a build file can also be dropped on the window, or given to the application from outside, and it opens
as File, Open opens one:

- **macOS**: the Finder's **Open With** lists the application for `.json` files, and its Dock icon takes a dropped
  one. The application declares `.json` (`public.json`) at the rank *Alternate*: it is offered, never made the
  default for `.json` files.
- **Windows and Linux**: **Open With** (choose the application's executable the first time: nothing is registered for
  you), or from a terminal, `TheEngineEngine path/to/file.json`. The window starts on the build it would have opened
  and opens the file over it. One file at a time: given two, the application says so and does not start; with
  `--preset` or `--reference` beside it, likewise.

Several files dropped at once are taken as one drop: the first `.json` among them opens, and the status line names
the others as not opened (one build opens at a time).

If the build open has unsaved changes, a drop or an Open With asks first, as New does ("The build has unsaved
changes"):

- **Discard them and open** *name*: the changes are dropped and the file opens.
- **Save it first...**: the save dialog, to keep the changes in a file of your own. The dropped file is not opened
  after the save: drop it again.
- Dismissing the question opens nothing and keeps the changes; the status line
  does not say so.

While the window's own close question is showing, a drop is refused and the status line says so.

Not yet tried by a person: the Finder's or Explorer's Open With, and a file dropped on the Dock icon. The test
machines give the application files the way those do, not through them.

A file that is not a `.json` is not opened, and the status line says so; a `.json` the loader refuses is not opened
either, and the status line gives its reason. A path with letters outside ASCII (`José`, `Μηχανή`) opens on every
system (on Windows, version 10 1903 or later). The window's title is the build's name, with ` *` after it while the
build has unsaved changes.

Closing the window while the build has unsaved changes asks nothing: the changes are kept in your folder as the
build "Unsaved changes", which opens at the next start. Only if they cannot be kept (the folder cannot be written) does
the window stay and say why, with **Close anyway** and **Cancel**.

## One whole small example

A 1.6 L naturally aspirated four in a light front-drive car with five gears, on a standard day (15 C, 101.3 kPa):

```json
{
  "format": "tee-build",
  "version": 1,
  "name": "1.6 L four, by hand",
  "notes": "Written by hand from docs/manual/build-files.md.",
  "spec": {
    "engine": {"layout": "Inline 4", "displacement": 0.0016, "boreStroke": 0.88, "compression": 10.5, "idleTrim": 50},
    "fuel": {"kind": "Gasoline", "grade": "Premium (91)"},
    "ecu": {"starter": true, "limiter": {"kind": "Soft", "speed": 680.68}},
    "car": {"mass": 1150, "drive": "Front", "gearbox": "Manual", "gears": 5, "autoGearing": false,
            "ratio": [3.45, 1.94, 1.31, 1.03, 0.84], "finalDrive": 4.06, "tyreRadius": 0.30},
    "env": {"temperature": 288.15, "pressure": 101325}
  }
}
```

It loads with no warning and plays. The displacement, 1.6 L, is written `0.0016` (cubic metres). The limiter at
6500 rpm is written `680.68` (radians a second), because `limiter.speed` is a rotation. The idle trim of `50` is in rpm,
because that field is given in rpm. Every field it leaves out takes its default.

## The file's shape

| Key | Required | What it is |
|---|---|---|
| `"format"` | **yes**: exactly `"tee-build"` | Anything else is refused and nothing is loaded |
| `"version"` | no (write `1`) | A number above 1 is read as far as it goes, with a warning |
| `"name"` | no | The name shown in the top bar. Without one, the file's name is used |
| `"notes"` | no | Free text: what the build is and where its figures come from |
| `"sources"` | no | Where each field's value came from, and how far it is trusted (below) |
| `"part"` | no | Only in a part's file: `"engine"`, `"car"` or `"tune"` (below). A whole build has none |
| `"spec"` | no | The values, by section. Without it, every field takes its default |

`"format"` is the only required key. A file holding only `{"format": "tee-build", "version": 1}` loads as the default
build.

### The sections

Inside `"spec"`, each section is an object of fields. A field inside a group is written nested: `ecu.limiter.speed`
is `"ecu": {"limiter": {"speed": ...}}`. The fields of each section, with their kinds, ranges, defaults and units, are
in [Every setting](parameters.md).

| Section | What it holds | In the part |
|---|---|---|
| `engine` | Layout, displacement, bore and stroke, compression, the custom engine's geometry and masses | engine |
| `valve` | The cams, valves, phasers, springs and stages | engine |
| `intake` | Throttle, plenum, runners, air box | engine |
| `boost` | Turbos or a supercharger, wastegate, intercooler | engine |
| `exhaust` | Headers, collectors, pipes, mufflers | engine |
| `fuel` | Petrol or diesel, the fuel's grade, injection | engine |
| `ecu` | The tune: spark, fuel, limiter, idle, launch, knock control, maps | tune |
| `car` | The vehicle: mass, drive, tyres, gearbox and ratios, brakes, aero | car |
| `env` | The air and the road: temperature, pressure, the surface, the grade | whole build only |
| `sound` | The listener: where you stand, the room, the levels | whole build only |
| `voices` | The mechanical voices: gears, belts, fan, pump, starter | whole build only |

### How each kind of value is written

- **A number** is written as a number, in the field's stored unit (next section).
- **An integer** is written as a whole number (`"gears": 5`).
- **A switch** is written `true` or `false`.
- **A choice** is written by its name exactly as [Every setting](parameters.md) lists it (`"layout": "Inline 4"`,
  `"grade": "Premium (91)"`). Its index, counted from the range's minimum, is read too.
- **An array** (one value for each cylinder, bank or gear) is written as an array, first element first. Elements the
  file leaves out take the default.
- **A curve** is written as `{"x": [...], "y": [...]}`: the same number of points in each, at most 16.
- **A map** is written as `{"x": [...], "y": [...], "z": [[...], ...]}`: at most 16 by 16, where `z[i]` is the row at
  `x[i]`, with one value for each `y`. The values in a table are taken as given, and are not clamped.
- **A module repeated** (the turbos, for example) is written as an array of objects, one for each.

## Units

The same rule as the assistant's tools (`assistant/include/tee/assistant/ToolTable.h`, `kUnitsConvention`), in the
same words:

> Every number is in the field's stored unit, never the unit the app displays (get_build and describe_field give each
> field's quantity or unit). By quantity: length in metres (73 mm is 0.073; never inches or millimetres), area m^2,
> volume m^3, mass kg, inertia kg m^2, pressure Pa absolute, temperature K, speed m/s, rotation rad/s (6800 rpm is
> 712.1), torque N m, power W, angle degrees, time s, frequency Hz, flow kg/s, fraction 0 to 1 (62 % is 0.62), ratio a
> plain number. A field given a unit rather than a quantity (rpm, deg, dB, N) is in that unit.

[Every setting](parameters.md)'s **Unit** column gives each field's quantity (`length`, `rotation`, `fraction` and so
on), or its unit where the field has one (`rpm`, `deg`). The application's display units (millimetres or inches,
rpm, Celsius or Fahrenheit) never appear in the file. The air temperature is in kelvin (15 C is `288.15`), and its
pressure is absolute (sea level is `101325`).

### Each field's source

`"sources"` says where a field's value came from and how far you trust it. It is keyed by the field's path without
`spec.`:

```json
"sources": {
  "engine.bore":   {"source": "Honda's spec sheet", "confidence": "published"},
  "car.tyreRadius": {"source": "175/65R15 x 0.97", "confidence": "derived"}
}
```

- **The confidence** is one of, from most trusted to least:
  - `published`: a maker's figure, cited;
  - `derived`: worked from published figures by a stated rule;
  - `recalled`: from memory, uncited;
  - `class`: the class's or the starting build's value, a judgement;
  - `fitted`: moved by a search to meet a target;
  - `estimate`: a guess.
- **It is a note.** It never sets a value, and it does not change the build's hash or its baked tables' keys.
- **Editing a field clears its source**, since you have decided that value yourself. Undo brings it back with the
  value. A tool that sets a field (the assistant's `set_fields`) writes its own source in the same undo step.
- **A source the app cannot place is kept as written:** a path that is no field, or a confidence outside the list. The
  app says so once when it opens the file, not as a warning on every load.
- **A part's file** (engine, car or tune) carries the sources of its own sections only.
- **Write the path without `spec.`**: `"engine.bore"`, not `"spec.engine.bore"`. The app reports the second form
  once when it opens the file, and an edit of the field would not clear it.
- **The calibration bake** leaves a table's source alone when it writes the table, so a source on a baked table names
  who placed it, not the numbers the bake measured.
- **An older version of the app** ignores `"sources"` without a warning. Saving the build in it drops them.

## What loading does

| The file has | The loader |
|---|---|
| no `"format"`, another format, or text that is not JSON | refuses it: nothing is loaded and the build open stays as it was |
| a `"part"` other than `engine`, `car`, `tune`, or a part's file opened as another part | refuses it |
| a field it lacks | gives that field its default |
| a value outside its field's range | clamps it to the range, with one warning naming every such field, its number and the one it became |
| a value of the wrong kind (a choice's name misspelled, a string for a number, a number for an array, a table with a point or a cell missing or not a number) | gives that field its default, with a warning naming it |
| a list longer than the field, or a table of more than 16 points | reads the first of them, with a warning |
| a pipe or runner bore under the least stated (10 mm for the exhaust's pipes and the snorkel, 8 mm for a runner) | refuses that value: the field is set to 0, derived from the rest, with a warning |
| a field the program does not know | keeps it and writes it back when the build is saved, with one warning (a build from a newer application loses nothing in an older one) |

Loading a file is one undo step. Run `tee-headless --preset file.json` to see the warnings. For example, a copy of the
example with a displacement of `0.05`, a compression of `40`, `"drive": "Sideways"` and an unknown
`"turboColour": "red"` prints:

```
--preset: spec.car.drive: not a value of its kind (choice): its default
--preset: outside their ranges, clamped: spec.engine.displacement 0.05 to 0.03, spec.engine.compression 40 to 25
--preset: 1 field this program does not know, kept and written back: spec.engine.turboColour
```

It then plays at 0.03 m^3 (the range's top), a compression of 25, and the default drive. In the application, however
the file is opened, the status line says how many values were changed and the first of them, and GARAGE lists them all
under WHEN IT WAS LOADED. Saving over such a file asks first, since that writes the changed values over the file's own.

## The baked tables, and why a hand-written build has none

Two tables in `ecu.maps` are measured by the application rather than drawn:

- `knockLimit`: how far the spark stays from knock, at each speed and load;
- `camIn`: the intake cam's best advance, at each speed.

Each is stored with a key: `ecu.maps.knockLimitKey` and `ecu.maps.camInKey`. A key is a 31-bit hash of the simulator's
program, the fields that move that table, and the bake's own rules. Two switches say whether the table is used:
`ecu.maps.knockLimitAuto` and `ecu.maps.camInAuto` (`true` by default: no table, the knock control and the phasers'
own schedule do the work). A table is in use only while its switch is off and its key is the one the running
application computes for the build.

A hand-written build simply leaves all six out. On load, the application sees no current table. It plays at once, on
the knock control and the automatic cam, and bakes the tables in the background (TUNE shows "spark map: baking", then
"cam: baking", then "baked"). Saving afterwards writes the tables and their keys into the file. A table written by hand
does not work either: its key cannot match, so the application sets it aside and bakes its own. Do not copy a key from
another file, because a key belongs to its build and its program only. The other maps in `ecu.maps` (spark, fuel,
boost and so on) are ordinary tables, used as written.

## A shipped build and your own

- **A shipped build** is in `content/builds/` and is listed as `(shipped)`. The archetypes in
  `content/builds/archetypes/` are each whole (engine, car, tune; standard-day air) and carry their baked tables with
  keys current for the simulator they ship with: the tests check that every shipped table is current at once, with
  nothing to bake. Their notes name the sources of their figures. [The shipped builds](builds.md) lists them. Their
  engines, cars and tunes are also saved as parts in `content/builds/parts/`.
- **Your own builds** are in your folder. Their tables are baked on your machine. They are saved with their keys, so
  they open current next time, until the simulator changes; then they bake again in the background.
- **A part's file** carries `"part"` and only its sections: `"engine"` (engine, valve, intake, boost, exhaust,
  fuel), `"car"` (car) or `"tune"` (ecu). Opening one changes only those sections of the build that is open.

The shipped files are written by a generator (`content/builds/archetypes/generate.py`), and the application never
writes them. To change one, save it under a new name: the copy goes into your folder.
