# tests/shell/EntriesOnce.cmake: a test program registered as several ctest entries (groups by tag, shards of a group)
# runs every one of its cases in exactly one of them. A case no entry has is never run and nothing says so; shards lose
# and repeat cases when each process has its own order, which is Catch2's default (the first split of these entries was
# green so, 22 Dec: tests lost, tests run twice).
#
#   cmake -DEXE=<the program> -DENTRIES=<file> -DALL=<the spec of what the entries must cover; empty: every case that is
#         not hidden> [-DLIST=<how the program is asked for the names>]
#         [-DFOLDER=<how it is asked for the folder a run writes in>] -P EntriesOnce.cmake
#
# LIST, when not given, is Catch2's; tee-ui-build-tests, which is not Catch2's, takes --list. The program prints the names
# its other arguments choose, a line each. FOLDER, when given: no two entries may answer the same, as ctest runs them side
# by side.
#
# ENTRIES is written where the entries are registered, a line each with the very arguments ctest gives the program:
#   entry(<name> <argument>...)
cmake_minimum_required(VERSION 3.30)     # (a -P script has no policies else: IN_LIST is an error before CMake 4)

if("${LIST}" STREQUAL "")
  set(LIST --list-tests --verbosity quiet)
endif()
foreach(_need EXE ENTRIES)
  if("${${_need}}" STREQUAL "")
    message(FATAL_ERROR "entries: -D${_need}=... is needed")
  endif()
endforeach()

# The cases the program lists for these arguments, as a list in `out` (a name's own ; [ ] are written , ( ) in it: they
# would break a CMake list).
function(cases out)
  execute_process(COMMAND "${EXE}" ${ARGN} ${LIST}
                  OUTPUT_VARIABLE _names ERROR_VARIABLE _err RESULT_VARIABLE _rc)
  if(NOT _rc EQUAL 0)
    message(FATAL_ERROR "entries: ${EXE} ${ARGN} ${LIST}: ${_rc}\n${_err}")
  endif()
  if(_err MATCHES "does not guarantee disjoint coverage")     # Catch2's own warning: shards of a shuffled list
    message(FATAL_ERROR "entries: '${ARGN}' is a shard of a shuffled list: give it --order decl")
  endif()
  string(REPLACE "\r" "" _names "${_names}")
  string(REPLACE ";" "," _names "${_names}")
  string(REPLACE "[" "(" _names "${_names}")
  string(REPLACE "]" ")" _names "${_names}")
  string(REGEX REPLACE "\n+$" "" _names "${_names}")
  string(REGEX REPLACE "\n+" ";" _names "${_names}")
  set(${out} "${_names}" PARENT_SCOPE)
endfunction()

set(_ran "")
set(_repeated "")
set(_folders "")
set(_shared "")
set(_count 0)
macro(entry _name)
  math(EXPR _count "${_count} + 1")
  cases(_these ${ARGN})
  if(_these STREQUAL "")
    message(FATAL_ERROR "entries: ${_name} has no case")
  endif()
  foreach(_case IN LISTS _these)
    if(_case IN_LIST _ran)
      string(APPEND _repeated "  again in ${_name}: ${_case}\n")
    endif()
    list(APPEND _ran "${_case}")
  endforeach()
  if(NOT "${FOLDER}" STREQUAL "")
    execute_process(COMMAND "${EXE}" ${ARGN} ${FOLDER} OUTPUT_VARIABLE _folder RESULT_VARIABLE _rc
                    OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT _rc EQUAL 0 OR "${_folder}" STREQUAL "")
      message(FATAL_ERROR "entries: ${EXE} ${ARGN} ${FOLDER}: ${_rc}, '${_folder}'")
    endif()
    if(_folder IN_LIST _folders)
      string(APPEND _shared "  ${_name} writes in another entry's folder: ${_folder}\n")
    endif()
    list(APPEND _folders "${_folder}")
  endif()
endmacro()
include("${ENTRIES}")

if(ALL STREQUAL "")
  cases(_all)
else()
  cases(_all "${ALL}")
endif()
set(_lost "")
foreach(_case IN LISTS _all)
  if(NOT _case IN_LIST _ran)
    string(APPEND _lost "  in no entry: ${_case}\n")
  endif()
endforeach()
list(LENGTH _all _listed)
if(_listed EQUAL 0)
  message(FATAL_ERROR "entries: ${EXE} lists no case")
endif()
if(NOT "${_lost}${_repeated}" STREQUAL "")
  message(FATAL_ERROR "entries: not every case is in exactly one entry\n${_lost}${_repeated}")
endif()
if(NOT _shared STREQUAL "")
  message(FATAL_ERROR "entries: two entries, one folder\n${_shared}")
endif()
message(STATUS "entries: ${_listed} cases, each in one of ${_count} entries")
