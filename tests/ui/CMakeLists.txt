# tests/ui/CMakeLists.txt: the interface kit's headless tests (card J, item 5). One program, tee-ui-tests, a test a
# name; each is a CTest test "ui.<name>". Pictures (PNGs from FunkGui's software rasteriser) go under out/ui/ in the
# repository's root, which git ignores; goldens are the text files under tests/ui/golden/, written only by
#
#     tee-ui-tests <name> --bless        (or: tee-ui-tests all --bless)
#
# and reviewed from the PNGs.
# FunkGui's core compiled once, apart from our code: its sources come with FunkGui::core (an INTERFACE library), and
# our warnings-as-errors are for our files, not for a dependency's.
add_library(tee_ui_test_funkgui STATIC)
target_link_libraries(tee_ui_test_funkgui PRIVATE FunkGui::core)
if(TARGET FunkGui::desktop)
  target_link_libraries(tee_ui_test_funkgui PRIVATE FunkGui::desktop)
endif()
funkgui_configure_product(tee_ui_test_funkgui PRODUCT TheEngineEngine OBJC_PREFIX TeeUiTests ENV_PREFIX TEE_
                          PREFS_FOLDER TheEngineEngine)
funkgui_compile_shaders(tee_ui_test_funkgui)
# FunkGui's sources are compiled here, with none of our flags: without this, Apple's clang on arm64 (which has FMA)
# fuses multiplies and adds in FunkGui's geometry (its default is -ffp-contract=on) and every golden's geometry hash
# differs from Linux's and Windows' (x86-64 without FMA fuses nothing). FunkGui's own tests build the same way.
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
  if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(tee_ui_test_funkgui PRIVATE /clang:-ffp-contract=off)
  endif()
else()
  target_compile_options(tee_ui_test_funkgui PRIVATE -ffp-contract=off)
endif()
target_link_libraries(tee_ui_test_funkgui PUBLIC tee_ui_funkgui_headers
                      $<TARGET_PROPERTY:FunkGuiCore,INTERFACE_LINK_LIBRARIES>)

add_executable(tee-ui-tests Tests.cpp MockPlayer.h MockSpec.h RefTests.inc WidgetTests.inc BindTests.inc AppTests.inc InspectTests.inc HandleTests.inc KeyTests.inc)
target_link_libraries(tee-ui-tests PRIVATE tee_ui_app tee_ui_ref tee_ui_kit tee_ui_test_funkgui)
tee_ui_warnings(tee-ui-tests)
target_compile_definitions(tee-ui-tests PRIVATE
  "TEE_UI_TEST_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}\""
  "TEE_UI_REPO_DIR=\"${TEE_UI_REPO}\""
  "TEE_UI_OUT_DIR=\"${TEE_UI_REPO}/out/ui\"")

# The test program's own list of names is the truth (tee-ui-tests --list); this list must match it, which the test
# ui.names checks.
set(TEE_UI_TESTS
  names seed gui.parse gui.notes ports
  kinds.golden kinds.small kinds.large
  knob.drag knob.wheel knob.keys knob.reset slider.drag switch.click buttons.click menu.pick xy.drag pointer.area
  tabs.switch resize.layout scroll.wheel display.telemetry keyboard.hidden a11y
  shader.text shader.placeholder
  ref.strip ref.fallback ref.panel
  # J2
  units button.click toggle.click stepper.click textfield.type textfield.selectall list.select instruments plot.zoom curve.drag map.edit
  widgets.gallery
  fieldport fieldparams page.generated gui.auto gui.widgets page.split
  display.tail
  gui.element page.array
  table.edit inspect.type inspect.scrub inspect.owner inspect.filter inspect.keys inspect.wheel inspect.edit inspect.refusal.wraps inspect.card inspect.page inspect.partcard inspect.result inspect.action inspect.absent inspect.absent.a11y inspect.stored inspect.reset inspect.units inspect.selectall inspect.tab inspect.find inspect.sections inspect.listhelp inspect.pinned
  textfield.draft look.error page.array.narrow
  # IE-2
  handle.drag handle.shift handle.press handle.release handle.inputs handle.refused handle.owner handle.tabways handle.inks handle.busy handle.pair handle.fixed handle.escape handle.type handle.keys handle.stops handle.derived handle.ways handle.a11y handle.rest handle.picture
  # FG0: every frame drawn requires PrimList::rejected == 0 (Frames.h); this proves the check bites
  frame.rejected
  # FG4: keys
  pointer.key.release pointer.key.ends pointer.key.timer keys.repeat.once keys.f1.help ref.strip.keys inspect.f1 keys.f1.pinned keys.repeat.field inspect.repeat pointer.key.net ref.strip.net pointer.key.owner ref.strip.owner key.net.walltime)
foreach(_t IN LISTS TEE_UI_TESTS)
  add_test(NAME ui.${_t} COMMAND tee-ui-tests ${_t})
endforeach()
# Every host's draw() in a test goes through TEE_DRAW (Frames.h: PrimList::rejected == 0 on every frame).
add_test(NAME ui.frames.checked
  COMMAND "${CMAKE_COMMAND}" "-DROOT=${TEE_UI_REPO}" -P "${CMAKE_CURRENT_SOURCE_DIR}/FramesChecked.cmake")
string(REPLACE ";" "," _tee_ui_names "${TEE_UI_TESTS}")
target_compile_definitions(tee-ui-tests PRIVATE "TEE_UI_TEST_NAMES=\"${_tee_ui_names}\"")
set_tests_properties(ui.ref.panel PROPERTIES SKIP_RETURN_CODE 77)

# U1 and the workspaces after it: tee-view-tests, the frame's and every workspace's tests (tests/ui/views/ViewKit.h).
# Every tests/ui/views/*.cpp is compiled in, and the names of its VIEW_TEST(ident, "name") lines are its CTest tests, so
# a package adds a test file and nothing else. The example workspace (ui/views/_example/) is compiled here only.
file(GLOB _tee_view_test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/views/*.cpp")
set(TEE_VIEW_TESTS "")
foreach(_f IN LISTS _tee_view_test_sources)
  # its VIEW_TEST names are read here, at configure time: an edit to the file re-runs CMake (a new or renamed test
  # would otherwise run against a stale list; CONFIGURE_DEPENDS above sees only files added or removed)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_f}")
  file(STRINGS "${_f}" _lines REGEX "^[ \t]*VIEW_TEST\\([A-Za-z0-9_]+, *\"[^\"]+\"\\)")
  foreach(_l IN LISTS _lines)
    string(REGEX REPLACE ".*VIEW_TEST\\([A-Za-z0-9_]+, *\"([^\"]+)\"\\).*" "\\1" _n "${_l}")
    list(APPEND TEE_VIEW_TESTS "${_n}")
  endforeach()
endforeach()
add_executable(tee-view-tests ${_tee_view_test_sources} views/ViewKit.h "${TEE_UI_DIR}/views/_example/ExampleWorkspace.cpp")
target_include_directories(tee-view-tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/views")
target_link_libraries(tee-view-tests PRIVATE tee_ui_app tee_ui_kit tee_ui_test_funkgui)
tee_ui_warnings(tee-view-tests)
string(REPLACE ";" "," _tee_view_names "${TEE_VIEW_TESTS}")
target_compile_definitions(tee-view-tests PRIVATE
  "TEE_VIEW_TEST_NAMES=\"${_tee_view_names}\""
  "TEE_VIEW_GOLDEN_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/views/golden\""
  "TEE_UI_OUT_DIR=\"${TEE_UI_REPO}/out/ui\"")
foreach(_t IN LISTS TEE_VIEW_TESTS)
  add_test(NAME ui.${_t} COMMAND tee-view-tests ${_t})
  set_tests_properties(ui.${_t} PROPERTIES SKIP_RETURN_CODE 77)
  # a name ending ".pictures" makes pictures and checks nothing: labelled nightly (01-rules.md section 3's budget)
  if(_t MATCHES "\\.pictures$")
    set_tests_properties(ui.${_t} PROPERTIES LABELS nightly)
  endif()
endforeach()

# J2: the binding over card C's tee::Build with the real Spec (sim/), where the host is (the root's build).
# UI-P1c: tee-pilot, the GARAGE pilot's comparison tool (tests/ui/pilot/Pilot.cpp): the contact sheet, old beside new,
# and a frame's cost, written under out/pilot/ by hand (`tee-pilot all`), never committed. Its smoke (one pair, a few
# timings) keeps it running.
add_executable(tee-pilot pilot/Pilot.cpp pilot/Pilot.h pilot/PilotHook.cpp)
target_include_directories(tee-pilot PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(tee-pilot PRIVATE tee_ui_app tee_ui_kit tee_ui_test_funkgui)
tee_ui_warnings(tee-pilot)
target_compile_definitions(tee-pilot PRIVATE "TEE_PILOT_OUT_DIR=\"${TEE_UI_REPO}/out/pilot\"")
# (zlib, when the system has it, deflates the pictures: 2.4 GB of stored PNGs become tens of MB; optional)
find_package(ZLIB QUIET)
if(ZLIB_FOUND)
  target_link_libraries(tee-pilot PRIVATE ZLIB::ZLIB)
  target_compile_definitions(tee-pilot PRIVATE TEE_PILOT_ZLIB=1)
else()
  target_compile_definitions(tee-pilot PRIVATE TEE_PILOT_ZLIB=0)
endif()
add_test(NAME ui.pilot.smoke COMMAND tee-pilot smoke)

if(TARGET tee_ui_build)
  # Every tests/ui/build/*.cpp is compiled in beside BuildTests.cpp, and the names of their BUILD_TEST(ident, "name")
  # lines are CTest tests "ui.<name>" (tests/ui/build/BuildKit.h): a package adds a file and nothing else.
  file(GLOB _tee_build_test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/build/*.cpp")
  set(TEE_BUILD_TESTS "")
  foreach(_f IN LISTS _tee_build_test_sources ITEMS "${CMAKE_CURRENT_SOURCE_DIR}/BuildTests.cpp")
    file(STRINGS "${_f}" _lines REGEX "^[ \t]*BUILD_TEST\\([A-Za-z0-9_]+, *\"[^\"]+\"\\)")
    foreach(_l IN LISTS _lines)
      string(REGEX REPLACE ".*BUILD_TEST\\([A-Za-z0-9_]+, *\"([^\"]+)\"\\).*" "\\1" _n "${_l}")
      list(APPEND TEE_BUILD_TESTS "${_n}")
    endforeach()
  endforeach()
  add_executable(tee-ui-build-tests BuildTests.cpp build/BuildKit.h ${_tee_build_test_sources})
  target_include_directories(tee-ui-build-tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
  target_link_libraries(tee-ui-build-tests PRIVATE tee_ui_build tee_ui_test_funkgui)
  # card A's key chat panel, mounted in the frame (build.chat), where it is built (assistant/ is added after ui/:
  # resolved when the build is generated)
  target_link_libraries(tee-ui-build-tests PRIVATE $<TARGET_NAME_IF_EXISTS:tee_assistant_view>)
  target_compile_definitions(tee-ui-build-tests PRIVATE $<$<TARGET_EXISTS:tee_assistant_view>:TEE_HAS_CHAT_VIEW=1>)
  tee_ui_warnings(tee-ui-build-tests)
  target_compile_definitions(tee-ui-build-tests PRIVATE
    "TEE_UI_SIM_DIR=\"${TEE_UI_REPO}/sim\""
    "TEE_UI_BUILDS_DIR=\"${TEE_UI_REPO}/content/builds\""
    "TEE_UI_OUT_DIR=\"${TEE_UI_REPO}/out/ui\"")
  # One CTest test for them all (the lead's decision, 2026-11-24: sim/ compiled once a process, not once a case; the
  # rig reset between cases); the nightly ui.build.reverse runs them last first. TEE_BUILD_TESTS (the names) is kept
  # for the reader: each case's name is in the log.
  # Groups of their own (the lead's ruling, 29 Nov: U2's ENGINE sidebar cases brought ui.build to 29.4 s of its 30 s
  # cap): each prefix's cases run as ui.<prefix> and ui.build leaves them out, once a case of the group exists.
  # (build.tune: TUNE's rows, T1 (a), some 17 s, default tier. build.tunenightly: T1 (b), each of TUNE's shown rows
  # moved alone on the model, some 400 s: nightly only. The lead's ruling of 10 Dec 21:32; U2's, put to J2.)
  # (build.enginenightly: ENGINE's text looked at over every shipped build; build.engine has the quick case. IE-3's, the
  # lead's ruling of 22 Dec 18:41.)
  # (build.overprint: no word over another on EXHAUST and AIR, some 23 s, default tier; the lead's ruling of 22 Dec,
  # ui.build being near the 90 s an entry may take on CI. Its *.pictures case runs alone, nightly, as every one does.)
  # (build.valvesnightly: VALVES' drags listened to in a running engine, some 40 s. IE-C's, the lead's word of 22 Dec 21:49.)
  set(TEE_BUILD_GROUPS "build.engine" "build.enginenightly" "build.tune" "build.tunenightly" "build.overprint"
      "build.valvesnightly")
  set(_tee_build_except "")
  foreach(_g IN LISTS TEE_BUILD_GROUPS)
    set(_has FALSE)
    foreach(_t IN LISTS TEE_BUILD_TESTS)
      if(_t MATCHES "^${_g}\\." AND NOT _t MATCHES "\\.pictures$")
        set(_has TRUE)
      endif()
    endforeach()
    if(_has)
      list(APPEND _tee_build_except --except "${_g}.")
      add_test(NAME ui.${_g} COMMAND tee-ui-build-tests --group "${_g}.")
      if(_g MATCHES "nightly$")
        set_tests_properties(ui.${_g} PROPERTIES LABELS nightly)
      endif()
    endif()
  endforeach()
  add_test(NAME ui.build COMMAND tee-ui-build-tests all ${_tee_build_except})
  # (the nightly reverse run leaves out TUNE's nightly proof, which ui.build.tunenightly runs once a night on its own, and
  # ENGINE's and VALVES' likewise:
  # run twice it took ui.build.reverse to 1085 s; the lead's ruling of 11 Dec)
  add_test(NAME ui.build.reverse COMMAND tee-ui-build-tests --reverse --except build.tunenightly. --except build.enginenightly. --except build.valvesnightly.)
  set_tests_properties(ui.build.reverse PROPERTIES LABELS nightly)
  # a case named "*.pictures" runs alone, nightly ("all" skips it): long pictures that check little
  foreach(_t IN LISTS TEE_BUILD_TESTS)
    if(_t MATCHES "\\.pictures$")
      add_test(NAME ui.${_t} COMMAND tee-ui-build-tests ${_t})
      set_tests_properties(ui.${_t} PROPERTIES LABELS nightly TIMEOUT 1800)
    endif()
  endforeach()
endif()
