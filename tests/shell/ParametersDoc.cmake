# tests/shell/ParametersDoc.cmake: docs/parameters.md, and the manual's own copy of it (docs/manual/parameters.md, the
# one the manual links to), are what the program says now (docs.parameters, a ctest entry of
# tests/shell/CMakeLists.txt). The file is generated and committed, and nothing noticed when a field was added without
# it: on 22 Dec it was 20 fields behind. This makes it again with the documented command, into a file of the test's own,
# and fails with the differing lines when the committed one is not the same.
#
#   cmake -DSCHEMA=<tee-schema> -DSIM=<sim/> "-DDOCS=<docs/parameters.md>,<docs/manual/parameters.md>" -DOUT=<file to make> [-DGIT=<git>]
#         -P ParametersDoc.cmake
#
# The committed files are never written here. To bring one up to date: tee-schema --markdown --out <that file>
foreach(_need SCHEMA SIM DOCS OUT)
  if(NOT DEFINED ${_need} OR "${${_need}}" STREQUAL "")
    message(FATAL_ERROR "parameters: -D${_need}=... is needed")
  endif()
endforeach()
string(REPLACE "," ";" DOCS "${DOCS}")

# (the last run's file away first: a tool that wrote nothing must not be compared by what it wrote before)
file(REMOVE "${OUT}")
cmake_path(GET OUT PARENT_PATH _folder)
file(MAKE_DIRECTORY "${_folder}")
execute_process(COMMAND "${SCHEMA}" --sim "${SIM}" --markdown --out "${OUT}" RESULT_VARIABLE _made)
if(NOT _made EQUAL 0 OR NOT EXISTS "${OUT}")
  message(FATAL_ERROR "parameters: tee-schema --markdown did not make the file (${_made})")
endif()

# the bytes, but for a line's end (.gitattributes keeps LF in every checkout; an editor may not)
set(_behind "")
foreach(_doc IN LISTS DOCS)
  if(NOT EXISTS "${_doc}")
    message(FATAL_ERROR "parameters: there is no ${_doc}")
  endif()
  execute_process(COMMAND "${CMAKE_COMMAND}" -E compare_files --ignore-eol "${_doc}" "${OUT}"
                  RESULT_VARIABLE _same OUTPUT_QUIET ERROR_QUIET)
  if(_same EQUAL 0)
    message(STATUS "parameters: ${_doc} is what the program says")
    continue()
  endif()
  string(APPEND _behind "  tee-schema --markdown --out ${_doc}\n")
  if(GIT)
    # (git is only a differ here: --no-index reads two files, of no repository; it answers 1 when they differ)
    execute_process(COMMAND "${GIT}" --no-pager diff --no-index --no-color --no-ext-diff --ignore-cr-at-eol --unified=0
                            -- "${_doc}" "${OUT}")
  endif()
endforeach()
if(NOT _behind STREQUAL "")
  message(FATAL_ERROR "parameters: not what the program says (above: '-' the committed file's lines, '+' the program's; "
                      "the program's whole file is ${OUT}). Make again and commit:\n${_behind}")
endif()
