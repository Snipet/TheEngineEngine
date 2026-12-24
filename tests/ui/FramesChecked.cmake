# tests/ui/FramesChecked.cmake: the test ui.frames.checked, by cmake -P with ROOT set to the repository.
#
# Every frame a test draws from a HeadlessHost goes through TEE_DRAW (tests/ui/Frames.h), which requires
# PrimList::rejected == 0. This fails on any `.draw()` or `->draw()` with no arguments in a test source under tests/ui,
# tests/shell or tests/assistant but Frames.h itself, so that a new case cannot draw around the check. (A widget's
# draw takes a Canvas, so a draw() with no arguments is a host's.)
if(NOT ROOT)
  message(FATAL_ERROR "FramesChecked.cmake: set ROOT to the repository")
endif()
file(GLOB_RECURSE _sources LIST_DIRECTORIES false
     "${ROOT}/tests/ui/*.cpp" "${ROOT}/tests/ui/*.h" "${ROOT}/tests/ui/*.inc"
     "${ROOT}/tests/shell/*.cpp" "${ROOT}/tests/shell/*.h" "${ROOT}/tests/shell/*.inc"
     "${ROOT}/tests/assistant/*.cpp" "${ROOT}/tests/assistant/*.h" "${ROOT}/tests/assistant/*.inc")
list(LENGTH _sources _n)
set(_bad "")
foreach(_f IN LISTS _sources)
  if(_f STREQUAL "${ROOT}/tests/ui/Frames.h")
    continue()
  endif()
  file(STRINGS "${_f}" _hits REGEX "(\\.|->)draw\\(\\)")
  foreach(_h IN LISTS _hits)
    file(RELATIVE_PATH _rel "${ROOT}" "${_f}")
    string(STRIP "${_h}" _h)
    string(APPEND _bad "  ${_rel}: ${_h}\n")
  endforeach()
endforeach()
if(_bad)
  message(FATAL_ERROR "a frame drawn without TEE_DRAW (tests/ui/Frames.h: it requires PrimList::rejected == 0):\n${_bad}")
endif()
# And a host's picture is written by TEE_PICTURE (tests/ui/Picture.h), which makes its folder and fails the case when there
# is no picture: any other `.writePng(` or `->writePng(` in tests/ui is one that may lean on another case's folder.
foreach(_f IN LISTS _sources)
  if(NOT _f MATCHES "^${ROOT}/tests/ui/" OR _f STREQUAL "${ROOT}/tests/ui/Picture.h")
    continue()
  endif()
  file(STRINGS "${_f}" _hits REGEX "(\\.|->)writePng *\\(")
  foreach(_h IN LISTS _hits)
    file(RELATIVE_PATH _rel "${ROOT}" "${_f}")
    string(STRIP "${_h}" _h)
    string(APPEND _bad "  ${_rel}: ${_h}\n")
  endforeach()
endforeach()
if(_bad)
  message(FATAL_ERROR "a host's picture written without TEE_PICTURE (tests/ui/Picture.h: it makes the folder):\n${_bad}")
endif()
message(STATUS "frames checked: ${_n} test sources, every host's draw() through TEE_DRAW, its picture through TEE_PICTURE")
