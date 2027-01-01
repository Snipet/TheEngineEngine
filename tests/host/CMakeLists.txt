# tests/host/: the host's and the tools' tests (card C): tee-host-tests, Catch2, run by ctest. Every .cpp here is a
# source (adding one edits no CMake). fixtures/standin/ is a small FMinus program with the simulator's outside
# (02-contracts.md, section 1), on which SimHost, Build and the rest are tested whatever state sim/ is in.
file(GLOB _tee_host_test_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(tee-host-tests ${_tee_host_test_sources})
tee_target_defaults(tee-host-tests)
target_include_directories(tee-host-tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(tee-host-tests PRIVATE Tee::host Tee::test Catch2::Catch2WithMain)
target_compile_definitions(tee-host-tests PRIVATE
  "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\""
  "TEE_STANDIN_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/fixtures/standin\""
  "TEE_HOST_TESTS_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}\"")
# The cases tagged [sim] compile the real simulator (seconds each; tee::test::compiled() keeps one per process): they
# run as a few tests, one process each, sharing the compiles; ctest would run each discovered case in a process of its
# own, a compile each. The default run's are two entries (the bakes, the rest), each under the 90 s a grouped entry may
# take; the [nightly] ones one. The rest are discovered one by one.
add_test(NAME host.sim.bakes COMMAND tee-host-tests "[sim][bake]~[nightly]" -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(host.sim.bakes PROPERTIES TIMEOUT 900 LABELS "host;sim")
add_test(NAME host.sim.cases COMMAND tee-host-tests "[sim]~[bake]~[nightly]" -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(host.sim.cases PROPERTIES TIMEOUT 900 LABELS "host;sim")
# the [nightly] ones two (K, 1 Jan): the Economy bake's two cases on the predictor's workers (C's, 31 Dec) an entry of
# their own, for the whole stood at 0.65 of its 3600 on the soak's runner (2336 s, 1 Jan's part 2). Each prints its
# cases' seconds (-d yes), so that the night's kept log says where an entry's time went.
set(_host_workers "\"an Economy bake's tables are the same to the bit on one worker and on several\",\"an Economy service keeps its full-rate program a while after a bake\\, and lets it go after\"")
add_test(NAME host.sim.nightly COMMAND tee-host-tests "[sim][nightly]~[economy-measure]~\"an Economy bake's tables are the same to the bit on one worker and on several\"~\"an Economy service keeps its full-rate program a while after a bake\\, and lets it go after\"" -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(host.sim.nightly PROPERTIES TIMEOUT 3600 LABELS "host;sim;nightly")
add_test(NAME host.sim.nightly.workers COMMAND tee-host-tests "${_host_workers}" -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(host.sim.nightly.workers PROPERTIES TIMEOUT 1800 LABELS "host;sim;nightly")
# the Economy player measured beside the bake (EngineTest.cpp): a measure, printed, that nothing beside it may disturb:
# run by itself, and first (COST: ctest starts the dearest first), some 3.5 minutes
add_test(NAME host.sim.economy.measure COMMAND tee-host-tests "[economy-measure]" -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(host.sim.economy.measure PROPERTIES TIMEOUT 900 RUN_SERIAL TRUE COST 100000 LABELS "host;sim;nightly")
# a case tagged [timing] checks a wall-clock budget: alone, not beside a parallel run's load
add_test(NAME host.timing COMMAND tee-host-tests "[timing]~[sim]" WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
set_tests_properties(host.timing PROPERTIES TIMEOUT 900 RUN_SERIAL TRUE LABELS "host;timing")
catch_discover_tests(tee-host-tests DISCOVERY_MODE PRE_TEST ADD_TAGS_AS_LABELS TEST_SPEC "~[sim]~[timing]" PROPERTIES TIMEOUT 900)
# the tools a test runs, beside the tests in bin/
target_compile_definitions(tee-host-tests PRIVATE "TEE_BIN_DIR=\"$<TARGET_FILE_DIR:tee-host-tests>\"")
foreach(_tool tee-dyno tee-render tee-validate)
  if(TARGET ${_tool})
    add_dependencies(tee-host-tests ${_tool})
  endif()
endforeach()
# tee/PeakPlace.h alone, in a program that does not link the host: the interface's views include it so
add_executable(tee-peakplace-alone "${CMAKE_CURRENT_SOURCE_DIR}/alone/PeakPlaceAlone.cpp")
tee_target_defaults(tee-peakplace-alone)
target_include_directories(tee-peakplace-alone PRIVATE "${PROJECT_SOURCE_DIR}/host/include")
target_link_libraries(tee-peakplace-alone PRIVATE Catch2::Catch2WithMain)
add_test(NAME host.peakplace.alone COMMAND tee-peakplace-alone)
set_tests_properties(host.peakplace.alone PROPERTIES TIMEOUT 60 LABELS "host")
