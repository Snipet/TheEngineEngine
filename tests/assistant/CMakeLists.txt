# tests/assistant/: card A's tests (docs/plan/w3-a-detailed.md, "Proof"), added from assistant/CMakeLists.txt.
#
#   tee-tests-assistant   Catch2. The inbox, the names and the drivers alone (discovered, a process each: no simulator);
#                         the tools on a real simulator, document and library, on a simulated clock of 60 frames a
#                         second as tee-headless runs (tagged [sharedsim]: assistant.sim.1 to .5, one compile a process,
#                         tests/shell/support/SharedSim.h).
if(TARGET tee-tests-assistant)
  return()
endif()
include(Catch)
file(GLOB _tee_assistant_tests CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(tee-tests-assistant ${_tee_assistant_tests})
tee_target_defaults(tee-tests-assistant)
target_include_directories(tee-tests-assistant PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${PROJECT_SOURCE_DIR}/tests/shell")
target_link_libraries(tee-tests-assistant PRIVATE Tee::assistant Tee::shell_ref Tee::shell_files Tee::host Catch2::Catch2WithMain)
target_compile_definitions(tee-tests-assistant PRIVATE
  "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\""
  "TEE_SOURCE_SIM_DIR=\"${PROJECT_SOURCE_DIR}/sim\"")
if(TARGET tee-mcp)   # (macOS and Linux) the bridge, run by McpTest.cpp as Claude Desktop runs it
  target_compile_definitions(tee-tests-assistant PRIVATE "TEE_MCP_EXE=\"$<TARGET_FILE:tee-mcp>\""
                             "TEE_MCPB_MANIFEST=\"${CMAKE_BINARY_DIR}/mcpb/manifest.json\"")
  add_dependencies(tee-tests-assistant tee-mcp)
endif()
if(TARGET CURL::libcurl AND NOT WIN32)   # the real transport, tested against a loopback server
  target_compile_definitions(tee-tests-assistant PRIVATE TEE_TEST_CURL=1)
endif()
# (five entries: together they took 107 to 133 s on CI's runners, over the 90 s a grouped entry may take
# (docs/plan/01-rules.md 3). Catch2's own shards of the list in the order declared, so that each case is in exactly one
# (it shuffles by default, each process its own way); each compiles the simulator once, some 7 s)
set(_tee_sim_entries "${CMAKE_CURRENT_BINARY_DIR}/assistant-sim-entries.cmake")
file(WRITE "${_tee_sim_entries}" "")
foreach(_shard RANGE 1 5)
  math(EXPR _index "${_shard} - 1")
  set(_args "[sharedsim]~[nightly]" --order decl --shard-count 5 --shard-index ${_index})
  string(REPLACE ";" " " _words "${_args}")
  file(APPEND "${_tee_sim_entries}" "entry(assistant.sim.${_shard} ${_words})\n")
  add_test(NAME assistant.sim.${_shard} COMMAND tee-tests-assistant ${_args} -d yes WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
  set_tests_properties(assistant.sim.${_shard} PROPERTIES TIMEOUT 600 LABELS assistant)
endforeach()
# every [sharedsim] case in exactly one of them (tests/shell/EntriesOnce.cmake): a [nightly] one, of which there is none,
# would need an entry of its own, and fails here until it has one
add_test(NAME assistant.sim.entries COMMAND "${CMAKE_COMMAND}" "-DEXE=$<TARGET_FILE:tee-tests-assistant>"
         "-DENTRIES=${_tee_sim_entries}" "-DALL=[sharedsim]" -P "${PROJECT_SOURCE_DIR}/tests/shell/EntriesOnce.cmake")
set_tests_properties(assistant.sim.entries PROPERTIES TIMEOUT 60 LABELS assistant)
catch_discover_tests(tee-tests-assistant DISCOVERY_MODE PRE_TEST ADD_TAGS_AS_LABELS TEST_SPEC "~[sharedsim]"
  TEST_PREFIX "assistant." PROPERTIES TIMEOUT 120)

# The chat's panel, drawn by FunkGui's software rasteriser (pictures under out/assistant/), its own executable: it needs
# FunkGui's sources (tee_ui_test_funkgui, tests/ui), which the rest does not.
if(TARGET tee_assistant_view AND TARGET tee_ui_test_funkgui)
  add_executable(tee-tests-assistant-view view/ChatViewTest.cpp view/ProseTest.cpp view/CodeMarksTest.cpp)
  tee_target_defaults(tee-tests-assistant-view)
  target_link_libraries(tee-tests-assistant-view PRIVATE Tee::assistant_view tee_ui_test_funkgui Catch2::Catch2WithMain)
  target_compile_definitions(tee-tests-assistant-view PRIVATE "TEE_SOURCE_DIR=\"${PROJECT_SOURCE_DIR}\"")
  catch_discover_tests(tee-tests-assistant-view DISCOVERY_MODE PRE_TEST ADD_TAGS_AS_LABELS TEST_PREFIX "assistant.view."
    PROPERTIES TIMEOUT 120)
endif()
