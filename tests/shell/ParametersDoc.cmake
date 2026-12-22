# tests/shell/ParametersDoc.cmake: docs/parameters.md is what the program says now (docs.parameters, a ctest entry of
# tests/shell/CMakeLists.txt). The file is generated and committed, and nothing noticed when a field was added without
# it: on 22 Dec it was 20 fields behind. This makes it again with the documented command, into a file of the test's own,
# and fails with the differing lines when the committed one is not the same.
#
#   cmake -DSCHEMA=<tee-schema> -DSIM=<sim/> -DDOC=<docs/parameters.md> -DOUT=<file to make> [-DGIT=<git>]
#         -P ParametersDoc.cmake
#
# The committed file is never written here. To bring it up to date: tee-schema --markdown --out docs/parameters.md
foreach(_need SCHEMA SIM DOC OUT)
  if(NOT DEFINED ${_need} OR "${${_need}}" STREQUAL "")
    message(FATAL_ERROR "parameters: -D${_need}=... is needed")
  endif()
endforeach()
if(NOT EXISTS "${DOC}")
  message(FATAL_ERROR "parameters: there is no ${DOC}")
endif()

# (the last run's file away first: a tool that wrote nothing must not be compared by what it wrote before)
file(REMOVE "${OUT}")
cmake_path(GET OUT PARENT_PATH _folder)
file(MAKE_DIRECTORY "${_folder}")
execute_process(COMMAND "${SCHEMA}" --sim "${SIM}" --markdown --out "${OUT}" RESULT_VARIABLE _made)
if(NOT _made EQUAL 0 OR NOT EXISTS "${OUT}")
  message(FATAL_ERROR "parameters: tee-schema --markdown did not make the file (${_made})")
endif()

# the bytes, but for a line's end (.gitattributes keeps LF in every checkout; an editor may not)
execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files --ignore-eol "${DOC}" "${OUT}"
                RESULT_VARIABLE _same OUTPUT_QUIET ERROR_QUIET)
if(_same EQUAL 0)
  message(STATUS "parameters: docs/parameters.md is what the program says")
  return()
endif()

if(GIT)
  # (git is only a differ here: --no-index reads two files, of no repository; it answers 1 when they differ)
  execute_process(COMMAND "${GIT}" --no-pager diff --no-index --no-color --no-ext-diff --ignore-cr-at-eol --unified=0
                          -- "${DOC}" "${OUT}")
endif()
message(FATAL_ERROR "parameters: docs/parameters.md is not what the program says (above: '-' the committed file's lines, "
                    "'+' the program's; the program's whole file is ${OUT}).\n"
                    "Make it again and commit it:  tee-schema --markdown --out docs/parameters.md")
