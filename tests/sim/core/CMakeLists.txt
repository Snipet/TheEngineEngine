# tests/sim/core/: the mechanics' tests (docs/plan/w1-d-mechanics-layouts.md), run by ctest as tee-tests-core.
#
# They compile sim/core/*.fm with rig.fm (a bench of the mechanics' own) through the host's tee::Program, and read the
# layout presets of content/builds/engines/. Every .cpp here is a source.
if(TARGET tee-tests-core)
  return()
endif()
include(Catch)
file(GLOB _tee_core_test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(tee-tests-core ${_tee_core_test_sources})
tee_target_defaults(tee-tests-core)
target_include_directories(tee-tests-core PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/tests")
target_link_libraries(tee-tests-core PRIVATE Tee::host Catch2::Catch2WithMain nlohmann_json::nlohmann_json)
target_compile_definitions(tee-tests-core PRIVATE "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"")
# The light cases one a process; the whole-engine cases ([engine]) together in one process, one compile, the kept player
# reset between them (Engine.h; the lead's rule, 01-rules.md section 3): their names in the log as Catch prints them.
catch_discover_tests(tee-tests-core DISCOVERY_MODE PRE_TEST ADD_TAGS_AS_LABELS TEST_SPEC "~[engine]" TEST_PREFIX "core: "
                     PROPERTIES TIMEOUT 900 LABELS core)
add_test(NAME "core: the engine's cases, one process" COMMAND tee-tests-core "[engine]~[nightly]~[idle]~[opened]" --durations yes)
set_tests_properties("core: the engine's cases, one process" PROPERTIES TIMEOUT 900 LABELS "core;engine")
# (the idle's, OwnIdleTest.cpp: 134 s of the 367 the entry above took with them, 30 Dec, one machine)
add_test(NAME "core: the idle's cases, one process" COMMAND tee-tests-core "[engine][idle]~[nightly]" --durations yes)
set_tests_properties("core: the idle's cases, one process" PROPERTIES TIMEOUT 900 LABELS "core;engine")
# (an engine opened over a running one, OpenedLiveTest.cpp: the idle's entry is near its limit)
add_test(NAME "core: engines opened live, one process" COMMAND tee-tests-core "[engine][opened]~[nightly]" --durations yes)
set_tests_properties("core: engines opened live, one process" PROPERTIES TIMEOUT 900 LABELS "core;engine")
# (the idle's long rows, OwnIdleTest.cpp, in entries of their own below: with them this one ran past its 1800 s. A nightly case of
# the idle's carries its entry's tag; one without stays here. A row listens as long as its kind's latest death on record asks for;
# one row of each kind, the sentinels, a full 15 s: in feet the V12 at 0.05, in heldtwin the V12 100 rpm under, in jolts the twin
# 180's cam, the W12's air conditioner, the V10 90's key off 0.5 s and the V-twin 90's cam step; a braked car's all do, in moves)
add_test(NAME "core: the engine's cases' full forms, one process"
         COMMAND tee-tests-core "[engine][nightly]~[cold]~[feet]~[held]~[heldtwin]~[jolts]~[moves]~[restarts]" --durations yes)
set_tests_properties("core: the engine's cases' full forms, one process" PROPERTIES TIMEOUT 1800 LABELS "core;engine;nightly")
# Each TIMEOUT: over one and a half times what CI's slowest class would take, by the full forms' entry, 230 s here and 528 there (K):
# and a fifth more, this machine's own spread; quiet, here, 30 Dec: feet 492 s, held 497, heldtwin 233, jolts 323, moves 341,
# restarts 525. COST: ctest starts the dearest
# first, on a fresh runner too, so that these do not make the job's tail
foreach(_tee_idle "feet 2400" "held 2400" "restarts 2400" "jolts 1500" "moves 1500" "heldtwin 1200" "cold 1800")
  separate_arguments(_tee_idle)
  list(GET _tee_idle 0 _tee_tag)
  list(GET _tee_idle 1 _tee_limit)
  add_test(NAME "core: the idle's ${_tee_tag}, one process" COMMAND tee-tests-core "[engine][nightly][${_tee_tag}]" --durations yes)
  set_tests_properties("core: the idle's ${_tee_tag}, one process" PROPERTIES TIMEOUT ${_tee_limit} COST 1000 LABELS "core;engine;nightly")
endforeach()
