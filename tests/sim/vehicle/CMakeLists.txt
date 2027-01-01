# tests/sim/vehicle/: card I's tests (the vehicle, sim/vehicle/), as tee-tests-vehicle; ctest -R '^vehicle\.' runs them.
# Every .cpp here is a source (adding one edits no CMake).
if(TARGET tee-tests-vehicle)
  return()
endif()
file(GLOB _tee_vehicle_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(tee-tests-vehicle ${_tee_vehicle_sources})
tee_target_defaults(tee-tests-vehicle)
target_include_directories(tee-tests-vehicle PRIVATE "${PROJECT_SOURCE_DIR}/tests" "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(tee-tests-vehicle PRIVATE Tee::host Tee::test Catch2::Catch2WithMain nlohmann_json::nlohmann_json)
target_compile_definitions(tee-tests-vehicle PRIVATE "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"")
# The light cases one a process; the launches and the tyres' start (the whole simulator through tests/sim/ecu/Sim.h) in one process, one
# compile, the kept player reset between them (docs/plan/01-rules.md section 3).
catch_discover_tests(tee-tests-vehicle DISCOVERY_MODE PRE_TEST ADD_TAGS_AS_LABELS TEST_SPEC "~[launch]~[sim]~[engine]~[clutch]~[neutral],[neutral]~[nightly]~[launch]~[sim]~[engine]~[clutch]" TEST_PREFIX "vehicle."
                     PROPERTIES TIMEOUT 900)
add_test(NAME "vehicle.launch" COMMAND tee-tests-vehicle "[launch]~[nightly],[sim]~[nightly]" --durations yes)
set_tests_properties("vehicle.launch" PROPERTIES TIMEOUT 900 LABELS "vehicle;launch")
add_test(NAME "vehicle.launch.nightly" COMMAND tee-tests-vehicle "[launch][nightly],[sim][nightly]" --durations yes)
set_tests_properties("vehicle.launch.nightly" PROPERTIES TIMEOUT 1800 LABELS "vehicle;launch;nightly")
# the cases through the host's tee::test::Scenario ([engine]): one process, so tee::test::compiled's kept programs (one
# unchecked, one with the checks) serve them all: two compiles in all
add_test(NAME "vehicle.engine" COMMAND tee-tests-vehicle "[engine]~[nightly]" --durations yes)
set_tests_properties("vehicle.engine" PROPERTIES TIMEOUT 900 LABELS "vehicle;engine")
add_test(NAME "vehicle.engine.nightly" COMMAND tee-tests-vehicle "[engine][nightly]" --durations yes)
set_tests_properties("vehicle.engine.nightly" PROPERTIES TIMEOUT 3600 LABELS "vehicle;engine;nightly")
# the dry clutch's cases (ClutchHoldTest.cpp, card D): one process, one kept player (tests/sim/core/Engine.h's Bench): one
# compile; the roadster's further seeds by night
# (three entries by day, each under 90 s on every platform, docs/plan/01-rules.md section 3: the closing's laws; the
# clutch's word and the refusals; reverse, the starter in gear and a truck's own sounds)
add_test(NAME "vehicle.clutch" COMMAND tee-tests-vehicle "[clutch]~[nightly]~[word]~[starter]~[reverse]~[trucksounds]" --durations yes)
set_tests_properties("vehicle.clutch" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch")
add_test(NAME "vehicle.clutch.word" COMMAND tee-tests-vehicle "[clutch][word]~[nightly]" --durations yes)
set_tests_properties("vehicle.clutch.word" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch")
add_test(NAME "vehicle.clutch.reverse" COMMAND tee-tests-vehicle "[clutch][reverse]~[nightly],[clutch][starter]~[nightly],[clutch][trucksounds]~[nightly]" --durations yes)
set_tests_properties("vehicle.clutch.reverse" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch")
# (by night five, each under 600 s on the soak's slowest class (K's ruling, 31 Dec: an entry is cut, its limit not raised): the
# closing's long drives; the word's sweep over every build on each car; reverse, with two trucks'
# sounds; the other trucks')
add_test(NAME "vehicle.clutch.nightly" COMMAND tee-tests-vehicle "[clutch][nightly]~[word]~[starter]~[reverse]~[trucksounds]" --durations yes)
set_tests_properties("vehicle.clutch.nightly" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch;nightly")
add_test(NAME "vehicle.clutch.word.nightly" COMMAND tee-tests-vehicle "[clutch][word][nightly]~[refcar]" --durations yes)
set_tests_properties("vehicle.clutch.word.nightly" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch;nightly")
add_test(NAME "vehicle.clutch.word.reference.nightly" COMMAND tee-tests-vehicle "[clutch][word][refcar][nightly]" --durations yes)
set_tests_properties("vehicle.clutch.word.reference.nightly" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch;nightly")
add_test(NAME "vehicle.clutch.reverse.nightly" COMMAND tee-tests-vehicle "[clutch][reverse][nightly],[clutch][starter][nightly],[clutch][othertrucks][nightly]" --durations yes)
set_tests_properties("vehicle.clutch.reverse.nightly" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch;nightly")
add_test(NAME "vehicle.clutch.trucks.nightly" COMMAND tee-tests-vehicle "[clutch][trucksounds][nightly]~[othertrucks]" --durations yes)
set_tests_properties("vehicle.clutch.trucks.nightly" PROPERTIES TIMEOUT 900 LABELS "vehicle;clutch;nightly")
# the paddle into neutral at a stop and at speed (NeutralTest.cpp's nightly case, card D): its own entry, by its
# discovered name and labels, for its limit: some 359 s at -j4 on K's machine, 500 to 720 on the slowest runner class
# (K, 31 Dec): 900 was at two thirds of it
add_test(NAME "vehicle.neutral: a manual's paddle into neutral, standing, after a stop and at speed, leaves the engine running"
         COMMAND tee-tests-vehicle "[neutral][nightly]" -d yes)
set_tests_properties("vehicle.neutral: a manual's paddle into neutral, standing, after a stop and at speed, leaves the engine running"
                     PROPERTIES TIMEOUT 1500 LABELS "vehicle;neutral;nightly")
