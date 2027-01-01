# tests/shell/: the shell's and the application's tests (docs/plan/w1-b-shell.md), run by ctest.
#
#   tee-shell-tests   Catch2: the controls, the files, the script, the reference as a Player, the audio device on SDL's
#                     dummy driver. Every .cpp here is a source (adding a file edits no CMake).
#   shell.headless.*  tee-headless itself, run on a script: the reference through a start, a rev and a stop to a WAV
#                     and a PNG under out/shell/; the simulator (sim/engine.fm) the same way, in the application's
#                     frame; the stand-in tone; a program that does not compile, shown in the Panel.
include(Catch)
file(GLOB _tee_shell_tests CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(tee-shell-tests ${_tee_shell_tests})
# the input probe itself (app/InputProbe.cpp, the window program's): WheelProbeTest.cpp's SIGNAL case runs it
target_sources(tee-shell-tests PRIVATE "${PROJECT_SOURCE_DIR}/app/InputProbe.cpp")
tee_target_defaults(tee-shell-tests)
target_include_directories(tee-shell-tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(tee-shell-tests PRIVATE tee_app Tee::shell_core Tee::shell_settings Tee::shell_files Tee::shell_ref Tee::shell_sdl Tee::shell_wheel
                                              Catch2::Catch2WithMain)
target_compile_definitions(tee-shell-tests PRIVATE
  "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\""
  "TEE_SOURCE_SIM_DIR=\"${PROJECT_SOURCE_DIR}/sim\"")
# The cases tagged [sharedsim] need the simulator compiled (seconds): they run as one test, one process, sharing one
# compile (support/SharedSim.h); ctest would run each discovered case in a process of its own, a compile each.
# app/TickHook.h forwards every virtual of FunkGui's Panel at the pin; one FunkGui adds would not be forwarded and
# nothing would say so: this fails, naming it (tests/shell/TickHookGuard.cmake).
add_test(NAME shell.tickhook.guard
  COMMAND "${CMAKE_COMMAND}" "-DPANEL=${FunkGui_SOURCE_DIR}/include/funkgui/panel/Panel.h"
          "-DHOOK=${PROJECT_SOURCE_DIR}/app/TickHook.h" -P "${CMAKE_CURRENT_SOURCE_DIR}/TickHookGuard.cmake")
set_tests_properties(shell.tickhook.guard PROPERTIES LABELS shell TIMEOUT 30)
# docs/parameters.md and the manual's copy are generated and committed: made again here and compared, so that a field added without it fails
# (tests/shell/ParametersDoc.cmake; one compile of sim/, in the tool's own process).
if(TARGET tee-schema)
  find_package(Git QUIET)      # (to print the differing lines; without it the test still judges, and names the file)
  add_test(NAME docs.parameters
    COMMAND "${CMAKE_COMMAND}" "-DSCHEMA=$<TARGET_FILE:tee-schema>" "-DSIM=${PROJECT_SOURCE_DIR}/sim"
            "-DDOCS=${PROJECT_SOURCE_DIR}/docs/parameters.md,${PROJECT_SOURCE_DIR}/docs/manual/parameters.md"
            "-DOUT=${PROJECT_SOURCE_DIR}/out/docs/parameters.md"
            "-DGIT=${GIT_EXECUTABLE}" -P "${CMAKE_CURRENT_SOURCE_DIR}/ParametersDoc.cmake")
  set_tests_properties(docs.parameters PROPERTIES LABELS docs TIMEOUT 300)
endif()
add_test(NAME shell.sim.cases COMMAND tee-shell-tests "[sharedsim]~[nightly]" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.sim.cases PROPERTIES TIMEOUT 600 LABELS shell ENVIRONMENT "SDL_AUDIODRIVER=dummy")
# (the cases that compile the program again, a QUALITY change's two: the soak tier's, one process of their own; the
# window's edits across a QUALITY change are shell.window.edits and shell.window.twostage, nightly too)
add_test(NAME shell.sim.cases.nightly COMMAND tee-shell-tests "[sharedsim][nightly]" -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.sim.cases.nightly PROPERTIES TIMEOUT 600 LABELS "shell;nightly" ENVIRONMENT "SDL_AUDIODRIVER=dummy")
catch_discover_tests(tee-shell-tests DISCOVERY_MODE PRE_TEST ADD_TAGS_AS_LABELS TEST_SPEC "~[sharedsim]"
  PROPERTIES TIMEOUT 600 ENVIRONMENT "SDL_AUDIODRIVER=dummy")

set(_out "${PROJECT_SOURCE_DIR}/out/shell")
set(_scripts "${CMAKE_CURRENT_SOURCE_DIR}/scripts")

add_test(NAME shell.headless.ref
  COMMAND tee-headless --engine ref --sim "${PROJECT_SOURCE_DIR}/sim" --script "${_scripts}/start-rev-stop.txt"
          --wav "${_out}/ref-start-rev-stop.wav" --shot "${_out}/ref-end.png"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
add_test(NAME shell.headless.sim
  COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --script "${_scripts}/sim-start-rev-stop.txt"
          --wav "${_out}/sim-start-rev-stop.wav" --shot "${_out}/sim-end.png"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
# An engine stalled on the BENCH is switched off, and START starts it again (scripts/bench-stall.txt; the V10, which
# stops at the idle speed's least)
add_test(NAME shell.headless.stall
  COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim"
          --preset "${PROJECT_SOURCE_DIR}/content/builds/archetypes/v10-52.json" --script "${_scripts}/bench-stall.txt"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.stall PROPERTIES TIMEOUT 600 LABELS shell)
# The mode button's round on a running engine: it runs in each mode, and DYNO holds its speed (scripts/mode-round.txt)
add_test(NAME shell.headless.modes
  COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --script "${_scripts}/mode-round.txt"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.modes PROPERTIES TIMEOUT 600 LABELS shell)
# The window's wait for the engine's compile, in tee-headless: the compile held back a second (--hold-compile), the frame
# drawn meanwhile with START doing nothing and the status line counting, then the engine started (scripts/hold-compile.txt)
add_test(NAME shell.headless.hold
  COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --hold-compile 1.0
          --script "${_scripts}/hold-compile.txt"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.hold PROPERTIES TIMEOUT 900 LABELS "shell;nightly")
# An engine the simulator finds diverged (FLAG_FAULT: put at rest and restarted) fails an offline run (exit 1), unless
# the run says it expected it (--expect-fault): made to diverge by holding the crank's speed absurd before every call.
add_test(NAME shell.headless.fault
  COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --hold-value crank.omega=1e7 --seconds 0.5
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
add_test(NAME shell.headless.fault.expected
  COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --hold-value crank.omega=1e7 --seconds 0.5
          --expect-fault
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.fault PROPERTIES WILL_FAIL TRUE LABELS "shell;nightly")
set_tests_properties(shell.headless.fault.expected PROPERTIES PASS_REGULAR_EXPRESSION "tee-offline: ok .* faults=[1-9]")
set_tests_properties(shell.headless.fault.expected PROPERTIES LABELS "shell;nightly")
set_tests_properties(shell.headless.fault shell.headless.fault.expected PROPERTIES TIMEOUT 900)
# QUALITY economy (card C's SimHost::setQuality: the engine at 48 kHz inside): the same start, rev and stop pass, and
# the summary says the inner rate it ran at
add_test(NAME shell.headless.economy
  COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --quality economy
          --script "${_scripts}/sim-start-rev-stop.txt"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.economy PROPERTIES PASS_REGULAR_EXPRESSION "tee-offline: ok .* inner=48000" TIMEOUT 900
                     LABELS "shell;nightly")     # (two compiles: the soak tier's)
add_test(NAME shell.headless.drive
  COMMAND tee-headless --engine ref --sim "${PROJECT_SOURCE_DIR}/sim" --script "${_scripts}/drive.txt"
          --wav "${_out}/ref-drive.wav"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
# (--panel plain: this script's pointer presses are at the plain Panel's start button and throttle strip, wherever
# the interface package's own Panel has its controls)
add_test(NAME shell.headless.tone
  COMMAND tee-headless --engine tone --panel plain --script "${_scripts}/tone.txt" --wav "${_out}/tone.wav"
          --shot "${_out}/tone.png"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
# A run cut short of its script (--frames) fails, and says the lines it never ran, though nothing else is wrong. (A
# pattern is given, so ctest does not read the exit code: "tee-offline: FAILED" is printed where the run returns 1.)
add_test(NAME shell.headless.short
  COMMAND tee-headless --engine tone --panel plain --script "${_scripts}/tone.txt" --frames 90
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.short PROPERTIES TIMEOUT 120 LABELS shell
  PASS_REGULAR_EXPRESSION "FAILED: script line 18 was never run.*tee-offline: FAILED [^\n]*checks=1 failed=[0-9]+")
# A line that cannot do what it says fails by its number, one failure each, and the run goes on to its last check.
add_test(NAME shell.headless.says
  COMMAND tee-headless --engine tone --panel plain --script "${_scripts}/says.txt"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.says PROPERTIES TIMEOUT 120 LABELS shell
  PASS_REGULAR_EXPRESSION "line 3: no parameter 'nosuch'\nFAILED: script line 4: no document to open [^\n]+\nFAILED: script line 5: no simulator [^\n]+\nFAILED: script line 6: windowkey is the window's[^\n]+\nFAILED: script line 7: windowclose is [^\n]+\nFAILED: script line 8: drop is [^\n]+\nFAILED: script line 9: await is .*script: 8 of 8 lines run, 2 of 2 checks\n.*tee-offline: FAILED [^\n]*checks=2 failed=7 ")
add_test(NAME shell.headless.error
  COMMAND tee-headless --sim "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/broken" --keep-going --frames 6
          --shot "${_out}/compile-error.png"
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
add_test(NAME shell.headless.refuses
  COMMAND tee-headless --sim "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/broken" --frames 6
  WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(shell.headless.refuses PROPERTIES WILL_FAIL TRUE)
set_tests_properties(shell.headless.ref shell.headless.sim shell.headless.drive shell.headless.tone shell.headless.error
                     shell.headless.refuses
  PROPERTIES TIMEOUT 900 LABELS shell)
# (the full forms, the soak tier's: the simulator's run alone with its WAV, whose checks shell.workspace.all also makes;
# the reference's start, rev and stop, and the reference driven: the application's retired engine)
set_tests_properties(shell.headless.sim shell.headless.drive shell.headless.ref PROPERTIES LABELS "shell;nightly")

# The garage's Library as the shell implements it (app/GarageLibrary.h): an executable of its own, where the frame is.
# A picture of CAR is of the build as it is (headless/CarPicture.cpp): three runs of tee-headless and the chart in their pictures.
if(TARGET tee_ui_build AND NOT TEE_PLACEHOLDER_PANEL)
  add_executable(tee-car-picture "${CMAKE_CURRENT_SOURCE_DIR}/headless/CarPicture.cpp")
  tee_target_defaults(tee-car-picture)
  add_dependencies(tee-car-picture tee-headless)
  add_test(NAME shell.headless.car COMMAND tee-car-picture "$<TARGET_FILE:tee-headless>" "${PROJECT_SOURCE_DIR}/sim" "${_out}/car"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
  set_tests_properties(shell.headless.car PROPERTIES TIMEOUT 600 LABELS shell)
endif()

if(TARGET tee_ui_build AND TARGET tee_ui_test_funkgui AND NOT TEE_PLACEHOLDER_PANEL)
  add_executable(tee-shell-frame-tests "${CMAKE_CURRENT_SOURCE_DIR}/frame/GarageLibraryTest.cpp"
                                       "${CMAKE_CURRENT_SOURCE_DIR}/frame/LoadWordsTest.cpp"
                                       "${PROJECT_SOURCE_DIR}/app/GarageLibrary.cpp")
  tee_target_defaults(tee-shell-frame-tests)
  target_include_directories(tee-shell-frame-tests PRIVATE "${PROJECT_SOURCE_DIR}/app" "${CMAKE_CURRENT_SOURCE_DIR}")
  target_compile_definitions(tee-shell-frame-tests PRIVATE TEE_HAS_UI_FRAME=1
    "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"" "TEE_SOURCE_SIM_DIR=\"${PROJECT_SOURCE_DIR}/sim\"")
  # (FunkGui's sources compiled in, as the interface package's own tests have them)
  target_link_libraries(tee-shell-frame-tests PRIVATE tee_ui_build tee_ui_test_funkgui Tee::shell_files Tee::shell_ref Tee::host
                                                      Catch2::Catch2WithMain)
  catch_discover_tests(tee-shell-frame-tests DISCOVERY_MODE PRE_TEST ADD_TAGS_AS_LABELS PROPERTIES TIMEOUT 600)
endif()

# The application's own panel in a test (app::makePanel, as tee-headless makes it, through tee_app_gui): the whole chain
# of the assistant's load over unsaved work (its tool, the frame's dialog, a click, the document) in one process.
if(TARGET tee_ui_build AND NOT TEE_PLACEHOLDER_PANEL AND COMMAND tee_app_gui)
  add_executable(tee-shell-app-tests "${CMAKE_CURRENT_SOURCE_DIR}/app/AskChainTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/AssistantWakeTest.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/app/GarageLoadTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/KeysTypingTest.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/app/EngineChatTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/BakeUndoTest.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/app/WindowStateTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/DetachedKeysTest.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/app/DynoFailTest.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/app/GarageCurveTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/FaultStopTest.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/app/QualityBakeTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/app/BakeLoweredTest.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/app/FullRateCurveTest.cpp")
  # SDL3 in every tree (the wake's case needs its events and timers only), not just through FunkGui::desktop below
  target_link_libraries(tee-shell-app-tests PRIVATE FunkGui::core SDL3::SDL3 tee_shell_sdl Catch2::Catch2WithMain)
  tee_app_gui(tee-shell-app-tests)
  if(TEE_BUILD_APP)
    target_link_libraries(tee-shell-app-tests PRIVATE FunkGui::gpu FunkGui::desktop)
    funkgui_compile_shaders(tee-shell-app-tests)
  endif()
  # the window's commands (app/WindowCommands.cpp: its drop route and its recorder, WindowStateTest.cpp). They need SDL's
  # events and FunkGui's core, no window, so they are in every tree: CI builds this program in the dev tree alone.
  target_sources(tee-shell-app-tests PRIVATE "${PROJECT_SOURCE_DIR}/app/WindowCommands.cpp")
  target_compile_definitions(tee-shell-app-tests PRIVATE TEE_TEST_WINDOW_COMMANDS=1)
  target_compile_definitions(tee-shell-app-tests PRIVATE
    "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"" "TEE_SOURCE_SIM_DIR=\"${PROJECT_SOURCE_DIR}/sim\"")
  # Groups by tag: the assistant's cases (shell.app.assistant), GARAGE's (shell.app.garage), its Undo past a bake
  # (shell.app.undo), the bake's clean mark (shell.app.bake), the window's (shell.app.window) and its commands
  # (shell.app.commands), GARAGE's pilot (shell.app.pilot), and the rest (shell.app.cases). The [nightly] cases, the whole
  # walks a quick default case stands for, are the soak tier's (shell.app.cases.nightly).
  # A grouped entry may take 90 s on a CI runner (docs/plan/01-rules.md 3), and most cases here take 10 to 35 s, each
  # with an engine of its own, so a group is several entries: `shards` of them, <name>.1, <name>.2 ..., Catch2's own
  # shards of the group's list, in the order declared: each case is then in exactly one, whatever is added (Catch2 shuffles
  # by default, each process its own way, and shards of different orders lose some cases and run others twice). More
  # cases, more shards: a shard near 60 s on this list's machine is near 90 s on CI's slowest.
  # Each entry has its own settings and user folders, as ctest -j runs them side by side.
  # And every case is in exactly one entry, nightly ones too: shell.app.entries (tests/shell/EntriesOnce.cmake), which is
  # given each entry's own arguments.
  set(_tee_app_entries "${CMAKE_CURRENT_BINARY_DIR}/shell-app-entries.cmake")
  file(WRITE "${_tee_app_entries}" "")
  function(tee_shell_app_entry test spec folder labels shards)
    foreach(_shard RANGE 1 ${shards})
      set(_name ${test})
      set(_own "${folder}")
      set(_args "")
      if(shards GREATER 1)
        math(EXPR _index "${_shard} - 1")
        set(_name ${test}.${_shard})
        set(_own "${folder}-${_shard}")
        set(_args --order decl --shard-count ${shards} --shard-index ${_index})
      endif()
      string(REPLACE ";" " " _words "${_args}")
      file(APPEND "${_tee_app_entries}" "entry(${_name} \"${spec}\" ${_words})\n")
      add_test(NAME ${_name} COMMAND tee-shell-app-tests "${spec}" ${_args} -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
      set_tests_properties(${_name} PROPERTIES TIMEOUT 600 LABELS "${labels}"
        ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_CONTENT_DIR=${PROJECT_SOURCE_DIR}/content;TEE_SETTINGS_DIR=${PROJECT_SOURCE_DIR}/out/shell/app-settings${_own};TEE_USER_DIR=${PROJECT_SOURCE_DIR}/out/shell/app-user${_own}")
    endforeach()
  endfunction()
  # 8 shards (K, 24 Dec, on the round after the application's): the 23 cases sum to 199.5 s here; at 5 the last
  # shard, where the fault-stop cases lie together, took 76.4 s alone and 78.6 s beside the others; at 8 the slowest is
  # 49.3 s by the cases' own times (6 and 7 leave it at 67.3)
  tee_shell_app_entry(shell.app.cases "~[garage]~[assistant]~[window-state]~[window-commands]~[quality]~[fullrate]~[nightly]~[pilot]" ""
                      "shell;app" 8)
  # (what a bake begun by a new program says, across QUALITY changes: QualityBakeTest's by-day cases, each in a shard of
  # its own: side by side at the cases' list's end they made its last shard 138 s, VER-S, 24 Dec; split by K's word into
  # cases of some 40 s or less. Their sim/ copies are folders of their own, so they run side by side. The roadster's
  # case, which needs a bake that outlasts the QUALITY's compile, is [nightly]: shell.app.cases.nightly takes it)
  # ((i) and (ii) cases of their own, (ii) and (iv) nightly: the lead and K, 30 Dec, on the default run's time; two by
  # day, a shard each)
  tee_shell_app_entry(shell.app.quality "[quality]~[nightly]~[pilot]" "-quality" "shell;app" 2)
  # (the DYNO card's and GARAGE's curves at the full rate whatever QUALITY plays, FullRateCurveTest. By day eight, with
  # the bakes and the full-rate compile lowered as shipped, in four shards: the switch keeps the cards on their program
  # (19 s here; its curve kept to the bit and never dropped, with the launch bake waited out, is nightly: K, 31 Dec); no
  # program asked while not wanted (17 s); with the ribbon folded each page that reads the curve gets it at FULL (a case
  # a page, one in a window of its own, and a wait for it: some 7 to 9 s each). The full forms (curves across two
  # launches, to the bit; a sim/ reloaded; the first need's whole walk; each page at ECONOMY; the switch's curve) are
  # nightly, an entry of their own beside shell.app.cases.nightly. One sim/ copy, in one case)
  tee_shell_app_entry(shell.app.fullrate "[fullrate]~[nightly]~[pilot]" "-fullrate" "shell;app" 4)
  # (the nightly forms in two shards, K's rule for night entries, 31 Dec: 319.8 s whole here, past two thirds of the
  # 600 s limit on the soak's runner; alone here .1 120.7 s, .2 198.1 s)
  tee_shell_app_entry(shell.app.fullrate.nightly "[fullrate][nightly]~[pilot]" "-fullrate-nightly" "shell;app;nightly" 2)
  tee_shell_app_entry(shell.app.window "[window-state]~[nightly]~[pilot]" "-window" "shell;app" 4)
  tee_shell_app_entry(shell.app.commands "[window-commands]~[nightly]~[pilot]" "-commands" "shell;app" 1)
  tee_shell_app_entry(shell.app.assistant "[assistant]~[nightly]~[pilot]" "-assistant" "shell;app" 4)
  tee_shell_app_entry(shell.app.garage "[garage]~[bake]~[settled]~[nightly]~[pilot]" "-garage" "shell;app" 3)
  # (a build opened during the first prediction: one case, a whole prediction waited out)
  tee_shell_app_entry(shell.app.settled "[garage][settled]" "-settled" "shell;app" 1)
  # (the owner's Undo past a bake: one case, half a minute)
  tee_shell_app_entry(shell.app.undo "[garage][bake][undo]~[nightly]~[pilot]" "-undo" "shell;app" 1)
  # (the bake's clean mark: each case waits out a real bake, some 17 s. They write one file, out/shell/app-bake-stale.json,
  # so its entries never run side by side)
  tee_shell_app_entry(shell.app.bake "[garage][bake]~[undo]~[nightly]~[pilot]" "-bake" "shell;app" 3)
  set_tests_properties(shell.app.bake.1 shell.app.bake.2 shell.app.bake.3 PROPERTIES RESOURCE_LOCK app-bake-stale)
  tee_shell_app_entry(shell.app.cases.nightly "[nightly]~[pilot]~[fullrate]" "-nightly" "shell;app;nightly" 2)
  # The same garage and keys cases with GARAGE's pilot in its slot (card UI-P1: the GarageView, --pilot garage), in an
  # entry of their own so that the present cases' entry keeps its time; the bake's (a minute) in the soak tier.
  tee_shell_app_entry(shell.app.pilot "[pilot]~[nightly]" "-pilot" "shell;app" 4)
  tee_shell_app_entry(shell.app.pilot.bake "[pilot][nightly]" "-pilot-bake" "shell;app;nightly" 1)
  add_test(NAME shell.app.entries COMMAND "${CMAKE_COMMAND}" "-DEXE=$<TARGET_FILE:tee-shell-app-tests>"
           "-DENTRIES=${_tee_app_entries}" -DALL= -P "${CMAKE_CURRENT_SOURCE_DIR}/EntriesOnce.cmake")
  set_tests_properties(shell.app.entries PROPERTIES TIMEOUT 60 LABELS "shell;app")
endif()

# The assistant's wake over a real App window (tests/shell/app/WindowPostTest.cpp, shell.window.post below): a program
# of its own with FunkGui's desktop host and app/AssistantWake.h, and nothing of the application's frame, so that CI's
# "Build the application" (named targets only) builds it at little cost beside TheEngineEngine. FunkGui's sources
# compile in it (INTERFACE libraries) with their warnings not errors, as tee_app_gui has it (app/CMakeLists.txt).
if(TEE_BUILD_APP AND TARGET FunkGui::desktop)
  add_executable(tee-shell-window-tests "${CMAKE_CURRENT_SOURCE_DIR}/app/WindowPostTest.cpp")
  target_include_directories(tee-shell-window-tests PRIVATE "${PROJECT_SOURCE_DIR}/app")
  target_link_libraries(tee-shell-window-tests PRIVATE FunkGui::core FunkGui::gpu FunkGui::desktop SDL3::SDL3
                                                       Catch2::Catch2WithMain)
  funkgui_configure_product(tee-shell-window-tests PRODUCT TheEngineEngine OBJC_PREFIX Tee ENV_PREFIX TEE_
                            PREFS_FOLDER TheEngineEngine)
  tee_target_defaults(tee-shell-window-tests)
  funkgui_compile_shaders(tee-shell-window-tests)
  set(_tee_window_funkgui "")
  foreach(_library FunkGuiCore FunkGuiGpu FunkGuiDesktop)
    if(TARGET ${_library})
      get_target_property(_sources ${_library} INTERFACE_SOURCES)
      if(_sources)
        list(APPEND _tee_window_funkgui ${_sources})
      endif()
    endif()
  endforeach()
  list(FILTER _tee_window_funkgui EXCLUDE REGEX "\\$<")
  if(_tee_window_funkgui)
    if(TEE_MSVC_FRONTEND)
      set(_tee_no_werror "/WX-")
    else()
      set(_tee_no_werror "-Wno-error")
    endif()
    set_property(SOURCE ${_tee_window_funkgui} TARGET_DIRECTORY tee-shell-window-tests APPEND PROPERTY COMPILE_OPTIONS
                 "${_tee_no_werror}")
  endif()
endif()

# Each workspace of the frame, opened by the application over the simulator (tee-headless --workspace): it opens,
# runs 120 frames (2 s) with the engine started, draws, writes its picture (out/shell/workspace-<id>.png) and exits 0. A
# workspace the frame does not have is an error (exit 2), so a renamed one fails here. shell.workspace.none: that.
if(TARGET tee_ui_build AND NOT TEE_PLACEHOLDER_PANEL)
  set(_tee_workspaces garage engine valves air exhaust tune car dyno drive scope)
  set(_tee_workspace_tests "")
  foreach(_ws IN LISTS _tee_workspaces)
    add_test(NAME shell.workspace.${_ws}
      COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --workspace ${_ws} --frames 120
              --script "${_scripts}/workspace.txt" --shot "${_out}/workspace-${_ws}.png"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    list(APPEND _tee_workspace_tests shell.workspace.${_ws})
  endforeach()
  add_test(NAME shell.workspace.none
    COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --workspace nowhere --frames 2
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
  set_tests_properties(shell.workspace.none PROPERTIES WILL_FAIL TRUE)
  list(APPEND _tee_workspace_tests shell.workspace.none)
  # UI-P1's switch (ui/app/ViewWorkspace.h): a --pilot for an id that has none is refused (exit 2), not ignored
  add_test(NAME shell.pilot.none
    COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --pilot nowhere --frames 2
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
  # (the refusal's words, not merely a failed run: with a pass expression ctest ignores the exit code)
  set_tests_properties(shell.pilot.none PROPERTIES PASS_REGULAR_EXPRESSION "--pilot: no pilot for 'nowhere'")
  list(APPEND _tee_workspace_tests shell.pilot.none)
  # (each workspace alone is the full form: [nightly]; the default run pictures them all in one process below)
  set_tests_properties(${_tee_workspace_tests} PROPERTIES TIMEOUT 600 LABELS "shell;workspace;nightly")
  # (it runs the simulator's start, rev and stop with its checks too, so one compile serves shell.headless.sim's
  # quick form: that one alone, with its WAV, is the nightly's)
  add_test(NAME shell.workspace.all
    COMMAND tee-headless --engine sim --sim "${PROJECT_SOURCE_DIR}/sim" --workspace all
            --script "${_scripts}/sim-start-rev-stop.txt" --shot "${_out}/workspace.png"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
  set_tests_properties(shell.workspace.all PROPERTIES TIMEOUT 600 LABELS "shell;workspace"
                       PASS_REGULAR_EXPRESSION "workspaces: [0-9]+ pictured.*tee-offline: ok")
endif()

# The window itself, where there is one to test and a headless desktop to open it on (Linux, scripts/xvfb-run.sh: Xvfb,
# openbox and Mesa's software Vulkan): five seconds and at least 60 frames of the application with the engine started
# and revved by a script, on SDL's dummy audio driver, and the last frame read back from the GPU path: the simulator
# in the application's frame (out/shell/window-gpu.png), the reference in its own panel with its three shaders
# (window-ref-panel-gpu.png), and the plain Panel. The pictures are the software Vulkan driver's, not a GPU's.
if(TARGET TheEngineEngine AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
  find_program(TEE_XVFB Xvfb)
  if(TEE_XVFB)
    # A test with a pattern passes by its pattern alone (ctest does not read the exit code then): every window test's
    # pattern ends with scripts/xvfb-run.sh's last line, the program's exit status said after it has ended, saying 0.
    set(_exited ".*\nxvfb-run: exit status 0\n")
    add_test(NAME shell.window.gpu
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --script "${_scripts}/window.txt" --frames 60 --shot "${_out}/window-gpu.png"
              --frame-rows "${_out}/window-gpu-frames.tsv"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    add_test(NAME shell.window.ref
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --ref-panel
              --script "${_scripts}/window-knob.txt" --frames 60 --shot "${_out}/window-ref-panel-gpu.png"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    add_test(NAME shell.window.plain
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --panel plain
              --script "${_scripts}/window.txt" --frames 60 --shot "${_out}/window-plain-gpu.png"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    # (--engine tone: --info waits for the simulator's compile, and this test is about the renderer)
    add_test(NAME shell.window.info
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --engine tone --info
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    # The assistant's wake in the real application (scripts/run-wake.sh): the window minimised, one call through tee-mcp
    # answered in time while it does not tick. CI runs the same script on the packed application (build.yml's "Run the
    # application"); this copy is for a tree with the application on, extra to that.
    if(TARGET tee-mcp)
      add_test(NAME shell.window.wake
        COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" "${PROJECT_SOURCE_DIR}/scripts/run-wake.sh"
                $<TARGET_FILE:TheEngineEngine> $<TARGET_FILE:tee-mcp>
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
      set_tests_properties(shell.window.wake PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
        PASS_REGULAR_EXPRESSION "run-wake: answered in [0-9.]+ s; window: minimised=1${_exited}"
        FAIL_REGULAR_EXPRESSION "run-wake: FAILED")
    endif()
    # The launch (app/Launch.h): a launch with no settings that names the first build (content/builds/first.json: a
    # scripted run opens none unless named) shows its notes' first line ("Try first: ...") and ends with its name and
    # every model switch the Schema has on, in the document and as the engine was sent them (a switch at 0, or one not
    # sent, fails it), opened clean, warm (the oil at its working temperature) and its cam stage changing across its speed
    # (scripts/first-launch.txt: the owner's report; the script's edits leave it with unsaved changes); a launch whose settings remember a build (tests/shell/fixtures/launch-last) ends with that one.
    add_test(NAME shell.window.first
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --first-build "${PROJECT_SOURCE_DIR}/content/builds/first.json" --frames 30
              --script "${_scripts}/first-launch.txt"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    add_test(NAME shell.window.last
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --first-build "${PROJECT_SOURCE_DIR}/content/builds/archetypes/economy-four-15.json" --frames 30
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.first shell.window.last PROPERTIES
      TIMEOUT 600 LABELS "shell;window" RUN_SERIAL TRUE)
    set_tests_properties(shell.window.first PROPERTIES
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/launch-no-settings"
      PASS_REGULAR_EXPRESSION "file: the first build, [^ ]*first\\.json \\(clean\\)\nnote: Try first.*checks: [0-9]+, 0 failed\nbuild: \"[^\"]+\" file=[^ ]*first\\.json unsaved=yes models: [a-z]+=[1-9].*\ntry-first: the card is wanted\ntitle: [^\n]+ \\* - TheEngineEngine\ntee-app: ok${_exited}"
      FAIL_REGULAR_EXPRESSION "models:[^\n]* [a-z]+=0/|models:[^\n]* [a-z]+=[0-9]+/0[ \n]|models:[^\n]* [a-z]+=[0-9]+[ \n]")
    # (the remembered build over the first: the soak tier's; the choice itself is LaunchTest.cpp's)
    set_tests_properties(shell.window.last PROPERTIES LABELS "shell;window;nightly"
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${CMAKE_CURRENT_SOURCE_DIR}/fixtures/launch-last"
      PASS_REGULAR_EXPRESSION "build: \"1\\.6 L 16-valve hot hatch\" file=[^ ]*hot-hatch-16-16v\\.json unsaved=no .*\ntee-app: ok${_exited}")
    # An edit's path from the document to the host in the window, on the first build: valve fields edited before the
    # first start, while running, after a restart and after a QUALITY change and back, each held and sent (the lead's
    # 21:51 question; tests/shell/scripts/valve-edits.txt). A minute of real time and two compiles: the soak tier's.
    add_test(NAME shell.window.edits
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --first-build "${PROJECT_SOURCE_DIR}/content/builds/first.json" --script "${_scripts}/valve-edits.txt"
              --frames 30
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.edits PROPERTIES TIMEOUT 600 LABELS "shell;window;nightly" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/edits-no-settings"
      PASS_REGULAR_EXPRESSION "checks: [0-9]+, 0 failed.*tee-app: ok${_exited}")
    # A launch's cam stage changing across its speed (scripts/first-stage.txt: the owner's report), on the first build,
    # cold (--cold: the default run has it warm, in shell.window.first).
    add_test(NAME shell.window.stage.cold
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --cold
              --first-build "${PROJECT_SOURCE_DIR}/content/builds/first.json" --script "${_scripts}/first-stage.txt"
              --frames 30
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.stage.cold PROPERTIES TIMEOUT 600
      LABELS "shell;window" RUN_SERIAL TRUE ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/stage-no-settings"
      PASS_REGULAR_EXPRESSION "checks: [0-9]+, 0 failed.*tee-app: ok${_exited}")
    set_tests_properties(shell.window.stage.cold PROPERTIES LABELS "shell;window;nightly")
    # The owner's two-stage-cam four in the window, warm as a launch is: the stage on opening, after QUALITY and back, and
    # opened over first.json (tests/shell/scripts/two-stage-cams.txt.in; the lead's 21:56 question). The soak tier's.
    # The script is written from its template here, its figures read from the two builds' own files (X-084): each
    # build's spec.valve.stages (On: 1) and its stageSpeed, checked within 1 rad/s (either side of its whole part).
    set(_twoBuild "${PROJECT_SOURCE_DIR}/content/builds/archetypes/two-stage-cam-20.json")
    set(_firstBuild "${PROJECT_SOURCE_DIR}/content/builds/first.json")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_twoBuild}" "${_firstBuild}"
                 "${_scripts}/two-stage-cams.txt.in")
    foreach(_which TWO FIRST)
      if(_which STREQUAL "TWO")
        file(READ "${_twoBuild}" _json)
      else()
        file(READ "${_firstBuild}" _json)
      endif()
      string(JSON _stages ERROR_VARIABLE _err GET "${_json}" spec valve stages)
      if(_err OR _stages STREQUAL "Off" OR _stages STREQUAL "0" OR _stages STREQUAL "")
        set(${_which}_STAGES 0)
      else()
        set(${_which}_STAGES 1)
      endif()
      string(JSON _speed ERROR_VARIABLE _err GET "${_json}" spec valve stageSpeed)
      if(_err OR NOT _speed MATCHES "^([0-9]+)")
        message(FATAL_ERROR "shell.window.twostage: no spec.valve.stageSpeed in the ${_which} build")
      endif()
      math(EXPR ${_which}_SPEED_LO "${CMAKE_MATCH_1} - 1")
      math(EXPR ${_which}_SPEED_HI "${CMAKE_MATCH_1} + 1")
    endforeach()
    configure_file("${_scripts}/two-stage-cams.txt.in" "${CMAKE_CURRENT_BINARY_DIR}/scripts/two-stage-cams.txt" @ONLY)
    add_test(NAME shell.window.twostage
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --first-build "${_twoBuild}"
              --script "${CMAKE_CURRENT_BINARY_DIR}/scripts/two-stage-cams.txt" --frames 30
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.twostage PROPERTIES TIMEOUT 600 LABELS "shell;window;nightly" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/twostage-no-settings"
      PASS_REGULAR_EXPRESSION "checks: [0-9]+, 0 failed.*tee-app: ok${_exited}")
    # The input probe (TheEngineEngine --probe-input, app/InputProbe.h): with no device it says "none seen"; with
    # SDL's own virtual joystick described as a wheel (TEE_PROBE_VIRTUAL, a test's stand-in) it reports the wheel's
    # type, axes and buttons and the changes made to it. No real device is opened by a test.
    # What the GPU drew (FG2 step d): the window's last frame by FunkGui's Window::writePng (--screenshot), and a resize
    # sweep as FunkGui's examples have it, with FunkGui's resize trace on (TEE_RESIZE_TRACE: our ENV_PREFIX); every size
    # must be reached and written, and all but two must change the drawable (lavapipe's pictures: software Vulkan, in
    # out/shell/). The default run's sweep is the quick one (16 sizes), under the 30-second rule, from the frame's
    # smallest (--size 1100x700, as CI's macOS runner opens it), so UP and back; the full 52 is the nightly's, from the
    # default size, DOWN to the smallest and back (shell.window.resize.full).
    add_test(NAME shell.window.resize
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --frames 30
              --size 1100x700 --screenshot "${_out}/window-screenshot.png" --resize-sweep "${_out}/resize" --resize-quick
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    add_test(NAME shell.window.resize.full
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --frames 30
              --resize-sweep "${_out}/resize-full"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.resize PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_RESIZE_TRACE=1"
      PASS_REGULAR_EXPRESSION "screenshot: [^\n]+window-screenshot\\.png \\([0-9]+ x [0-9]+, Vulkan, Window::writePng\\)\n.*resize: from 1100x700 up to [0-9]+x[0-9]+.*resize: 16 steps, 16 reached, 1[4-6] changed the drawable.*tee-app: ok.*\ntee-app: ended, exit 0${_exited}"
      FAIL_REGULAR_EXPRESSION "NOT REACHED|error: |resize: NOT RUN")
    # A drop over unsaved changes (REV's finding 5; tests/shell/scripts/drop-dirty.txt): an edit, then one drop of a
    # build and a text file. The drop waits for New's question (WindowCommands::openDropped): the build open stays,
    # unsaved; nothing else is opened or said for the text file meanwhile. Before, the dropped build replaced the changes
    # and the text file was a drop of its own.
    add_test(NAME shell.window.drop.dirty
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --first-build "${PROJECT_SOURCE_DIR}/content/builds/first.json" --frames 10
              --script "${_scripts}/drop-dirty.txt"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.drop.dirty PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/drop-no-settings"
      PASS_REGULAR_EXPRESSION "file: economy-four-15\\.json waits: the build has unsaved changes.*checks: [0-9]+, 0 failed.*build: \"[^\"]+\" file=[^ ]*first\\.json unsaved=yes.*tee-app: ok.*\ntee-app: ended, exit 0${_exited}"
      FAIL_REGULAR_EXPRESSION "file: opened [^\n]*economy-four|is not a build")
    # A --screenshot that is never written fails the run (REV's finding 8). The window is closed by its close request
    # (the script's windowclose, as the close button), where the screenshot is written, into a folder that cannot be
    # made (its parent is a plain file); before, that failure was dropped there and the run ended ok. The tone's plain
    # Panel, so no compile is waited for. The run must say why and end FAILED; a picture written fine is resize's.
    file(MAKE_DIRECTORY "${_out}/screenshot-bad")
    file(WRITE "${_out}/screenshot-bad/a-file" "not a folder\n")
    add_test(NAME shell.window.screenshot.unwritten
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --engine tone --frames 600
              --script "${_scripts}/windowclose.txt" --screenshot "${_out}/screenshot-bad/a-file/shot.png"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.screenshot.unwritten PROPERTIES TIMEOUT 120 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy"
      PASS_REGULAR_EXPRESSION "FAILED: script line [0-9]+ was never run: the run ended first\n.*error: no screenshot was written to [^\n]+shot\\.png \\(the write failed: above\\).*tee-app: FAILED.*\ntee-app: ended, exit 1.*\nxvfb-run: exit status 1\n"
      FAIL_REGULAR_EXPRESSION "tee-app: ok")
    # The two answers a display with no room gives (CI's macOS runner: usable 1024x613 points, the window at the frame's
    # smallest 1100x700), reproduced with the sweep's test-only variables: TEE_RESIZE_USABLE stands in for the display's
    # usable area, TEE_RESIZE_NO_GROW=1 for a system that will not let the window grow. .edge: the probe grows the window,
    # and the sweep is of the width only, past the display's edge. .notrun: it does not, and the run says NOT RUN without
    # failing (and without a steps line).
    # .edge runs with the window manager held (tests/shell/hold-wm.sh), so that every size is answered late, 0.3 s at a
    # time: the probe and each step must wait for the answer. Before, a size that held still for three turns was taken for
    # the answer, and a slow manager's window "would not grow" (CI's Linux, 23 Dec).
    add_test(NAME shell.window.resize.edge
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" "${CMAKE_CURRENT_SOURCE_DIR}/hold-wm.sh" 0.3
              $<TARGET_FILE:TheEngineEngine> --frames 30 --size 1100x700
              --resize-sweep "${_out}/resize-edge" --resize-quick
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    add_test(NAME shell.window.resize.notrun
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --frames 30 --size 1100x700
              --resize-sweep "${_out}/resize-notrun" --resize-quick
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.resize.edge PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_RESIZE_USABLE=1024x613"
      PASS_REGULAR_EXPRESSION "hold-wm: the window manager held 0\\.3 s.*resize: from 1100x700 up to [0-9]+x700, WIDTH ONLY, past the display's edge.*resize: 16 steps, 16 reached, 1[4-6] changed the drawable.*tee-app: ok.*\ntee-app: ended, exit 0${_exited}"
      FAIL_REGULAR_EXPRESSION "NOT REACHED|error: |resize: NOT RUN")
    set_tests_properties(shell.window.resize.notrun PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_RESIZE_USABLE=1024x613;TEE_RESIZE_NO_GROW=1"
      PASS_REGULAR_EXPRESSION "resize: NOT RUN: the display's usable 1024x613 cannot hold a window larger than 1100x700.*tee-app: ok.*\ntee-app: ended, exit 0${_exited}"
      FAIL_REGULAR_EXPRESSION "resize: [0-9]+ steps|error: ")
    set_tests_properties(shell.window.resize.full PROPERTIES TIMEOUT 600 LABELS "shell;window;nightly" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_RESIZE_TRACE=1"
      PASS_REGULAR_EXPRESSION "resize: from [0-9]+x[0-9]+ down to 1100x700.*resize: 52 steps, 52 reached, 5[0-2] changed the drawable.*tee-app: ok.*\ntee-app: ended, exit 0${_exited}"
      FAIL_REGULAR_EXPRESSION "NOT REACHED|error: |resize: NOT RUN")
    # F11 in the window (FG4 binds it in the frame, app/Main.cpp wires it to Window::setFullscreen): pressed as SDL
    # delivers it to the window (the script's windowkey), the window is full screen by SDL's flag; pressed again, back.
    add_test(NAME shell.window.fullscreen
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --script "${_scripts}/fullscreen.txt" --frames 10
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.fullscreen PROPERTIES TIMEOUT 120 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy" PASS_REGULAR_EXPRESSION "script: 8 of 8 lines run, 6 of 6 checks\nchecks: 6, 0 failed.*tee-app: ok.*\ntee-app: ended, exit 0${_exited}")
    # An engine the host's guard caught and restarted is running, and the status line says so and no more (24 Dec: it said
    # "error: the program was stopped" until the application was closed, in place of every other word). The simulator is
    # sim/ with one line added: a sample past the guard while the pedal is on the floor (faulty-sim.cmake).
    add_test(NAME shell.window.faulted.sim
      COMMAND "${CMAKE_COMMAND}" "-DSIM=${PROJECT_SOURCE_DIR}/sim" "-DOUT=${_out}/faulty-sim"
              -P "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/faulty-sim.cmake")
    set_tests_properties(shell.window.faulted.sim PROPERTIES TIMEOUT 60 LABELS "shell;window" FIXTURES_SETUP faulty-sim)
    add_test(NAME shell.window.faulted
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --sim "${_out}/faulty-sim" --script "${_scripts}/faulted.txt" --frames 10
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.faulted PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      FIXTURES_REQUIRED faulty-sim ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/faulted-no-settings"
      PASS_REGULAR_EXPRESSION "engine: it faulted and was restarted \\([1-9][0-9]* times since load\\).*checks: 4, 0 failed.*\nstatus: the simulator [^\n]*\n.*tee-app: ok${_exited}"
      FAIL_REGULAR_EXPRESSION "status: [^\n]*(stopped|faulted)")
    # An engine that faults at every start, nobody touching it: stopped at the third fault, said, still so after ten
    # seconds; a press of START runs it again, and it stops again (the host's restart policy, docs/handoffs/fp-stop.md).
    add_test(NAME shell.window.faultstop
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --sim "${_out}/faulty-sim" --script "${_scripts}/faultstop.txt" --frames 10
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.faultstop PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      FIXTURES_REQUIRED faulty-sim ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/faultstop-no-settings"
      PASS_REGULAR_EXPRESSION "engine: stopped: the engine faulted 3 times in a row \\([^\n]*press start\n.*engine: running again\n.*engine: stopped: the engine faulted 3 times.*checks: 5, 0 failed.*\nstatus: stopped: the engine faulted 3 times in a row [^\n]*press start.*tee-app: ok${_exited}")
    # The cylinder in ENGINE taken by hand in the real window (docs/handoffs/ie3.md; tests/shell/scripts/engine-edit.txt):
    # the pointer's events through SDL's queue, FunkGui's window, the frame, the handle, the document and the host, to the
    # running simulator, which must have the new bore and still run. The stage alone is ui.engine.edit.*'s.
    add_test(NAME shell.window.edit
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --first-build "${PROJECT_SOURCE_DIR}/content/builds/first.json" --workspace engine --pilot engine
              --size 1600x1000 --frames 10 --script "${_scripts}/engine-edit.txt"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.edit PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/edit-no-settings"
      PASS_REGULAR_EXPRESSION "script: 16 of 16 lines run, 7 of 7 checks\nchecks: 7, 0 failed.*tee-app: ok.*\ntee-app: ended, exit 0${_exited}"
      FAIL_REGULAR_EXPRESSION "tee-app: FAILED")
    # An await begun while the window ticks, the window then minimised with nothing detached (FG2's note, 21 Dec;
    # tests/shell/scripts/await-minimised.txt): the run's loop ends it at its bound, failed, and the run fails. Before,
    # nothing read it again and the run ended "ok" when --minimise-after closed the window 20 s later.
    add_test(NAME shell.window.await.minimised
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> --engine tone --frames 1
              --minimise-after 5 --script "${_scripts}/await-minimised.txt"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.await.minimised PROPERTIES TIMEOUT 120 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy"
      PASS_REGULAR_EXPRESSION "FAILED: script line 4: no parameter 'nosuch'\nFAILED: script line 5: wheel does nothing in the window\nFAILED: script line 6: pointer down is outside the window\nFAILED: script line 7: no simulator [^\n]+\nFAILED: script line 8: no document to open [^\n]+\n.*FAILED: script line 9 at 0\\.[0-9]+ s: rpm > 100000 within 1 s, and it is [^\n]+\n.*checks: 1, 7 failed.*tee-app: FAILED.*\ntee-app: ended, exit 1.*\nxvfb-run: exit status 1\n")
    # A build file reaching the window from outside (FG2b): given as a bare path (Windows' and Linux's "Open With"), it
    # opens over the launch's as File, Open opens one; then one dropped on the window (SDL's drop event, the script's
    # `drop`), a file that is not a build dropped (said, not opened), and one dropped with no window (`drop app`: the
    # macOS "Open With" route, FunkGui's App::openFiles). The files sit in a folder whose name is not ASCII (on Linux a
    # name is bytes: this proves the routes; Windows' code page is proved on CI's runner, build.yml's "Run the
    # application"). The run ends on the last one.
    set(_open_dir "${CMAKE_CURRENT_BINARY_DIR}/open-José-Μηχανή")
    file(MAKE_DIRECTORY "${_open_dir}")
    configure_file("${PROJECT_SOURCE_DIR}/content/builds/archetypes/economy-four-15.json" "${_open_dir}/economy-four-15.json" COPYONLY)
    configure_file("${PROJECT_SOURCE_DIR}/content/builds/archetypes/flat-plane-v8-45.json" "${_open_dir}/flat-plane-v8-45.json" COPYONLY)
    configure_file("${PROJECT_SOURCE_DIR}/content/builds/archetypes/diesel-20-common-rail.json" "${_open_dir}/diesel-20-common-rail.json" COPYONLY)
    file(WRITE "${_open_dir}/notes.txt" "not a build\n")
    # A script's line is one drop, its own batch, as SDL delivers one (its beginning, a file an event, its completion:
    # app/Main.cpp), and the run says both halves of that: the V8 and notes.txt on ONE line are one drop (the V8 opens,
    # notes.txt is "not opened" beside it), and notes.txt and the diesel on two lines of ONE time, so in one frame's
    # script loop, are two (notes.txt "is not a build", then the diesel opens with nothing beside it). Before, a line
    # pushed SDL's DROP_FILE alone and the two of one frame were one drop (a slow runner, 21 Dec). Each build is
    # waited for in the document before the next line acts. The last line is a drop 1 ms before the end: the run gives it
    # the frames it needs to be heard (app/Main.cpp, scriptRuns), so notes.txt is said once more.
    file(WRITE "${_open_dir}/drops.txt" "0.20  drop ${_open_dir}/flat-plane-v8-45.json ${_open_dir}/notes.txt\n"
                                        "0.20  await param engine.cylinders == 8 within 10\n"
                                        "0.40  drop ${_open_dir}/notes.txt\n"
                                        "0.40  drop app ${_open_dir}/diesel-20-common-rail.json\n"
                                        "0.40  await param engine.cylinders == 4 within 10\n"
                                        "0.999  drop ${_open_dir}/notes.txt\n1.00  end\n")
    add_test(NAME shell.window.open
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine> "${_open_dir}/economy-four-15.json"
              --script "${_open_dir}/drops.txt" --frames 10
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.open PROPERTIES TIMEOUT 300 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/open-settings;TEE_USER_DIR=${_out}/open-user"
      PASS_REGULAR_EXPRESSION "file: opened [^\n]*/open-José-Μηχανή/economy-four-15\\.json\n.*file: opened [^\n]*/open-José-Μηχανή/flat-plane-v8-45\\.json\n.*file: one build opens at a time: not opened: notes\\.txt\n.*file: [^\n]*/notes\\.txt is not a build \\(a \\.json file\\): not opened\n.*file: opened [^\n]*/open-José-Μηχανή/diesel-20-common-rail\\.json\n.*file: [^\n]*/notes\\.txt is not a build[^\n]*\n.*build: \"[^\"]+\" file=[^ ]*/diesel-20-common-rail\\.json .*\ntee-app: ok${_exited}"
      FAIL_REGULAR_EXPRESSION "was not opened|tee-app: FAILED|one build opens at a time[^\n]*\n.*one build opens at a time")
    # The assistant's wake over a real App (tests/shell/app/WindowPostTest.cpp): a worker's post reaches a resting window
    # at once, runs before the turn's tick, and draws nothing; a minimised window ticks nothing while posts drain.
    # Its own small program (tee-shell-window-tests: FunkGui's desktop host and app/AssistantWake.h, nothing of the
    # frame), which CI's "Build the application" step names on Linux: that step builds named targets only.
    if(TARGET tee-shell-window-tests)
      add_test(NAME shell.window.post
        COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:tee-shell-window-tests>
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
      set_tests_properties(shell.window.post PROPERTIES TIMEOUT 120 LABELS "shell;window" RUN_SERIAL TRUE
        ENVIRONMENT "SDL_AUDIODRIVER=dummy")
    endif()
    add_test(NAME shell.probe.none COMMAND $<TARGET_FILE:TheEngineEngine> --probe-input --probe-seconds 0.5
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    add_test(NAME shell.probe.virtual COMMAND $<TARGET_FILE:TheEngineEngine> --probe-input --probe-seconds 0.6
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    # --probe-wheel (input/g29/WheelProbe.h, its cases in WheelProbeTest.cpp over a stand-in): on a machine with no
    # wheel it reads nothing and writes nothing. Its switch's flag is the owner's alone to type: no entry passes it (a
    # case searches the tree)
    add_test(NAME shell.probe.wheel COMMAND $<TARGET_FILE:TheEngineEngine> --probe-input --probe-wheel --probe-seconds 0.5
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.probe.wheel PROPERTIES TIMEOUT 60 LABELS "shell;probe"
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;SDL_JOYSTICK_DISABLE_UDEV=1"
      PASS_REGULAR_EXPRESSION "wheel: nothing is sent to any device.*wheel: no G29 to read.*output reports written: 0.*probe: done")
    set_tests_properties(shell.probe.none PROPERTIES TIMEOUT 60 LABELS "shell;probe"
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;SDL_JOYSTICK_DISABLE_UDEV=1"
      PASS_REGULAR_EXPRESSION "none seen.*summary:.*none seen.*probe: done")
    set_tests_properties(shell.probe.virtual PROPERTIES TIMEOUT 60 LABELS "shell;probe"
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_PROBE_VIRTUAL=1;SDL_JOYSTICK_DISABLE_UDEV=1"
      PASS_REGULAR_EXPRESSION "vendor 0x046d, product 0xc24f.*SDL's type: WHEEL.*a Logitech G29 \\(version 0x[0-9a-f]+\\): in its own mode.*axes 4, buttons 12, hats 1.*#1 axis 1 = 32767.*#1 button 4 down.*#1 hat 0 up.*summary:.*axis 0: rest 0, seen 0 to 0 \\(did not move\\).*axis 1: rest 0, seen -32768 to 32767.*buttons pressed: 4.*hat 0 went: up.*the application's G29 buttons.*share +SHARE held.*d-pad up +edit: the inspector's row up.*probe: done")
    set_tests_properties(shell.window.gpu shell.window.ref shell.window.plain shell.window.info PROPERTIES
      TIMEOUT 600 LABELS "shell;window" ENVIRONMENT "SDL_AUDIODRIVER=dummy" RUN_SERIAL TRUE)
    # (the reference's panel and the plain Panel in a window: the soak tier's; the frame's is the default run's)
    set_tests_properties(shell.window.ref shell.window.plain PROPERTIES LABELS "shell;window;nightly")
    # (a test with a pattern passes by the pattern alone: each of these lines is printed only when all went well)
    set_tests_properties(shell.window.ref shell.window.plain PROPERTIES
      PASS_REGULAR_EXPRESSION "tee-app: ok${_exited}")
    # and the frame recorder over that run (--frame-rows: app/FrameTimes.h): frames that moved, bgfx's stamps found their
    # frames (a renderer's time that is not 0), the page kept and the rows written. Its numbers are judged by nothing here:
    # they are a software Vulkan's (its page beside a settings folder of the test's own, not the machine's).
    # No part of a frame is less than nothing.
    set_tests_properties(shell.window.gpu PROPERTIES
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_SETTINGS_DIR=${_out}/window-gpu-settings"
      PASS_REGULAR_EXPRESSION "while something moved: [1-9][0-9]* intervals.*  renderer +[0-9.]+ / +[0-9.]+ / +(0\\.[0-9]*[1-9]|[1-9]).*---- end ----\nframe times: kept in [^\n]*frame-times\\.txt\nframe times: [1-9][0-9]* rows in .*tee-app: ok${_exited}"
      FAIL_REGULAR_EXPRESSION "(submission|renderer|present) +[^\n]*-[0-9]")
    # SCOPE in a window of its own beside the frame (card FG3, docs/handoffs/fg3-detached.md): two windows of one App
    # over one engine, the script driving it; the detached window's frame read back (not of one colour), then closed
    # (BRING BACK) after 30 of the engine's frames while the main window runs on to its 60. Judged by the EXIT CODE, with
    # no PASS expression (which would make ctest ignore it): the application exits 1 when a check of the two windows
    # failed ("detached: FAILED"), and a crash in the close (the windows, the App's Panels, the frame, the device, the
    # settings: all after "tee-app: ok" is printed) is a signal, exit 139 through xvfb-run.sh. REV's finding, 17 Dec.
    add_test(NAME shell.window.detached
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --script "${_scripts}/window.txt" --frames 60 --detach scope --detach-close-after 30
              --detached-shot "${_out}/window-detached-scope.png"
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.detached PROPERTIES TIMEOUT 600 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy"
      FAIL_REGULAR_EXPRESSION "tee-app: FAILED|detached: FAILED")
    # The same at a display scale of 2 on a wide screen (REV's finding 10: Windows at 150 to 200 %, X11 scaled): the
    # detached window placed beside the main one in the desktop's own units (pixels here), so wholly inside the display
    # ("detached: ok" requires it: "inside its display's"). Judged by the exit code.
    add_test(NAME shell.window.detached.scaled
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --script "${_scripts}/window.txt" --frames 30 --detach scope
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.detached.scaled PROPERTIES TIMEOUT 600 LABELS "shell;window" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_XVFB_SCREEN=6000x2160x24;SDL_VIDEO_X11_SCALING_FACTOR=2"
      FAIL_REGULAR_EXPRESSION "tee-app: FAILED|detached: FAILED")
    # ... and where it DOES fit beside at a scale of 2 (8000 px wide): placed beside the main window, its left edge at the
    # main window's right edge plus the gap, in SDL's units (REV, after finding 10). Nightly.
    add_test(NAME shell.window.detached.beside
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --script "${_scripts}/window.txt" --frames 30 --detach scope --detach-expect beside
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.detached.beside PROPERTIES TIMEOUT 600 LABELS "shell;window;nightly" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy;TEE_XVFB_SCREEN=8000x2160x24;SDL_VIDEO_X11_SCALING_FACTOR=2"
      FAIL_REGULAR_EXPRESSION "tee-app: FAILED|detached: FAILED")
    # The same two windows with the main one minimised for a while (FG3, the lead's ask): the detached window ticks and
    # draws on and the engine's frame runs (beforeTick's gate is any of our windows, finding D-3), the main window and
    # the frame's own work (the bake, the assistant: shown.frame) rest until it is restored, then resume. Nightly; judged
    # by the exit code, as shell.window.detached.
    add_test(NAME shell.window.detached.minimised
      COMMAND "${PROJECT_SOURCE_DIR}/scripts/xvfb-run.sh" $<TARGET_FILE:TheEngineEngine>
              --script "${_scripts}/window.txt" --frames 220 --detach scope --detach-minimise 40,140
      WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
    set_tests_properties(shell.window.detached.minimised PROPERTIES TIMEOUT 600 LABELS "shell;window;nightly" RUN_SERIAL TRUE
      ENVIRONMENT "SDL_AUDIODRIVER=dummy"
      FAIL_REGULAR_EXPRESSION "tee-app: FAILED|detached: FAILED|detach-minimise: FAILED")
    # (and FunkGui's preferences file named beside ours: app/Main.cpp's --info, FG2 step c; and between them that the
    # first click from behind the window acts: SDL's click-through hint, set before the window opens)
    set_tests_properties(shell.window.info PROPERTIES
      PASS_REGULAR_EXPRESSION "renderer: Vulkan.*click-through: on\n.*settings: [^\n]+\npreferences: [^\n]+preferences\\.txt${_exited}")
  endif()
endif()
