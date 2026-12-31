# shell/cmake/TeeGpu.cmake: what FunkGui is told about its GPU layer, before it is added (cmake/TeeDeps.cmake).
#
# Without TEE_BUILD_APP: FunkGui's core alone (no bgfx, no desktop host), as tee-headless and the tests need it.
#
# With TEE_BUILD_APP: FunkGui::gpu and FunkGui::desktop, on
#   bgfx     bgfx.cmake with bgfx, bx and bimg inside it, each cloned by git at its pin (cmake/TeePins.cmake) into the
#            dependency cache; FunkGui is pointed at the clone (FETCHCONTENT_SOURCE_DIR_BGFX) and fetches nothing.
#   shaderc  bgfx's shader compiler, which FunkGui's and our own shaders are built with. A prebuilt one is used when
#            there is one: TEE_SHADERC, else ${TEE_DEPS_DIR}/tools/shaderc-<bgfx.cmake's version>/shaderc with a
#            shaderc.stamp beside it that names the pinned bgfx.cmake commit (FunkGui's own convention; CI keeps one a
#            platform in a cache). With none, bgfx's tools are built in this tree: about 2,000 CPU-seconds, once.
include_guard(GLOBAL)

set(FUNKGUI_WITH_BGFX OFF)
set(FUNKGUI_WITH_DESKTOP OFF)
if(NOT TEE_BUILD_APP)
  return()
endif()
set(FUNKGUI_WITH_BGFX ON)
set(FUNKGUI_WITH_DESKTOP ON)

# clang-cl: large objects and UTF-8 sources, for what is added from here on (bgfx and its tools, FunkGui, and our own
# targets, which lose nothing by it), as FunkGui's consumers build it on Windows. windows.h is left whole here: bgfx's
# shader compiler counts on the parts WIN32_LEAN_AND_MEAN leaves out (the targets that compile FunkGui define that
# for themselves: app/CMakeLists.txt).
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
  add_compile_options($<$<COMPILE_LANGUAGE:CXX,C>:/bigobj> $<$<COMPILE_LANGUAGE:CXX,C>:/utf-8>)
endif()

if(NOT FETCHCONTENT_SOURCE_DIR_BGFX)
  tee_source(bgfx_cmake _tee_bgfx_dir)      # first: the three below are cloned into its directory
  tee_source(bgfx _tee_bgfx_sub)
  tee_source(bx _tee_bgfx_sub)
  tee_source(bimg _tee_bgfx_sub)
  set(FETCHCONTENT_SOURCE_DIR_BGFX "${_tee_bgfx_dir}")
endif()

# ---- a mend of bgfx's laid over the pin; out again when the pin moves (patches/bgfx-render-area.patch says what) ----
# bgfx's folder is left as it is (the dependency cache holds the pin, clean): the one file is written, mended, into the
# build tree, and bgfx compiles it in place of its own. Done once every directory has been read, for bgfx's target is made
# later (FunkGui adds it) and only its sources say which file is compiled: a tree keeps the bgfx folder of its first
# configure (bgfx's BGFX_DIR is cached), whatever it is told after. What decides is that file's sum, at every configure, of
# the committed bytes (git show: a Windows checkout may hold CRLF). The pin's own clone with another file stops the
# build, so that a moved pin is never patched blindly; another bgfx with another file is built as it is, with a warning.
# (Not for the Xcode generator, which we do not use: bgfx sets this file's language, Objective-C++, by its path there.
# With Ninja the flag is the whole target's and holds.)
function(_tee_mend_bgfx)
  set(_before 8d5a8361ab86ac6cf88886d40673a289e4a7d7c573ac5623b5e4c8b877b78847)
  set(_after 8b0de71548c6d122a59bc7508170bf496960f33987d186025d4008cc8ebfc22d)
  set(_patch "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/patches/bgfx-render-area.patch")
  set(_dir "${PROJECT_BINARY_DIR}/_deps/bgfx-mended")
  set(_file "${_dir}/src/renderer_vk.cpp")
  set(_try "${_dir}/try/src/renderer_vk.cpp")
  set_property(DIRECTORY "${CMAKE_SOURCE_DIR}" APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_patch}")
  # the file bgfx compiles
  get_target_property(_sources bgfx SOURCES)
  set(_own "${_sources}")
  list(FILTER _own INCLUDE REGEX "/src/renderer_vk\\.cpp$")
  list(LENGTH _own _count)
  if(NOT _count EQUAL 1 OR BGFX_AMALGAMATED)         # (amalgamated: one source that includes its own copy)
    message(FATAL_ERROR "TheEngineEngine: bgfx does not compile renderer_vk.cpp as one source of its own (${_own}): "
                        "bgfx-render-area.patch would not be in it")
  endif()
  cmake_path(GET _own PARENT_PATH _own_dir)
  # its committed bytes, or where there is no clone of git's, the file as it lies there
  find_package(Git REQUIRED)
  file(MAKE_DIRECTORY "${_dir}/try/src")
  execute_process(COMMAND "${GIT_EXECUTABLE}" show "HEAD:src/renderer_vk.cpp"
                  WORKING_DIRECTORY "${_own_dir}/.." OUTPUT_FILE "${_try}" RESULT_VARIABLE _rc ERROR_VARIABLE _err)
  if(NOT _rc EQUAL 0)
    file(COPY_FILE "${_own}" "${_try}")
  endif()
  file(SHA256 "${_try}" _have)
  if(NOT _have STREQUAL _before)
    file(REMOVE_RECURSE "${_dir}")
    file(REAL_PATH "${TEE_DEPS_DIR}/src/${TEE_BGFX_SOURCE_NAME}/src" _pinned)
    file(REAL_PATH "${_own_dir}" _used)
    if(_used STREQUAL _pinned)
      message(FATAL_ERROR "TheEngineEngine: bgfx's src/renderer_vk.cpp is not the file ${_patch} is for "
                          "(sha256 ${_have}, wanted ${_before}): if bgfx's pin has moved, see whether it holds the "
                          "mend, and take the patch and its block in shell/cmake/TeeGpu.cmake out")
    endif()
    message(WARNING "TheEngineEngine: bgfx is compiled from ${_own_dir}, not the pin's clone, and its renderer_vk.cpp "
                    "is another file (sha256 ${_have}): built as it is, WITHOUT bgfx-render-area.patch")
    return()
  endif()
  # made again when the mended file is not the one wanted, or the patch is not the one it was made with
  file(SHA256 "${_patch}" _patch_sum)
  set(_have "")
  set(_made "")
  if(EXISTS "${_file}" AND EXISTS "${_dir}/patch.sha256")
    file(SHA256 "${_file}" _have)
    file(READ "${_dir}/patch.sha256" _made)
  endif()
  if(NOT _have STREQUAL _after OR NOT _made STREQUAL _patch_sum)
    file(REMOVE "${_dir}/patch.sha256")
    # (applied in try/ and copied only if it differs, so that nothing is compiled again for a word in the patch's head;
    # the ceiling: the build tree may lie in our own checkout, where git apply would look for the file in the index)
    execute_process(COMMAND "${CMAKE_COMMAND}" -E env "GIT_CEILING_DIRECTORIES=${_dir}"
                            "${GIT_EXECUTABLE}" -c core.autocrlf=false apply --whitespace=nowarn "${_patch}"
                    WORKING_DIRECTORY "${_dir}/try" RESULT_VARIABLE _rc ERROR_VARIABLE _err)
    file(SHA256 "${_try}" _have)
    if(NOT _rc EQUAL 0 OR NOT _have STREQUAL _after)
      file(REMOVE_RECURSE "${_dir}")
      message(FATAL_ERROR "TheEngineEngine: ${_patch} did not give the file it should "
                          "(sha256 ${_have}, wanted ${_after}):\n${_err}")
    endif()
    file(MAKE_DIRECTORY "${_dir}/src")
    file(COPY_FILE "${_try}" "${_file}" ONLY_IF_DIFFERENT)
    file(WRITE "${_dir}/patch.sha256" "${_patch_sum}")
  endif()
  list(REMOVE_ITEM _sources "${_own}")
  set_target_properties(bgfx PROPERTIES SOURCES "${_sources};${_file}")
  target_include_directories(bgfx PRIVATE "${_own_dir}")
  message(STATUS "TheEngineEngine: bgfx's renderer_vk.cpp: mended by bgfx-render-area.patch, sha256 ${_have}")
endfunction()
cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}" CALL _tee_mend_bgfx)
# ---- (the end of the mend) ----

set(TEE_SHADERC "" CACHE FILEPATH
    "A prebuilt shaderc of the pinned bgfx, its shaderc.stamp beside it; empty: the dependency cache's, else built here")
if(TEE_SHADERC)
  set(FUNKGUI_SHADERC "${TEE_SHADERC}")
elseif(NOT FUNKGUI_SHADERC)
  set(_tee_shaderc "${TEE_DEPS_DIR}/tools/shaderc-${TEE_BGFX_CMAKE_VERSION}/shaderc")
  if(CMAKE_HOST_WIN32)
    string(APPEND _tee_shaderc ".exe")
  endif()
  set(_tee_stamp "")
  if(EXISTS "${TEE_DEPS_DIR}/tools/shaderc-${TEE_BGFX_CMAKE_VERSION}/shaderc.stamp")
    file(STRINGS "${TEE_DEPS_DIR}/tools/shaderc-${TEE_BGFX_CMAKE_VERSION}/shaderc.stamp" _tee_stamp LIMIT_COUNT 1)
  endif()
  if(EXISTS "${_tee_shaderc}" AND _tee_stamp STREQUAL "bgfx.cmake ${TEE_BGFX_CMAKE_COMMIT}")
    set(FUNKGUI_SHADERC "${_tee_shaderc}")
    message(STATUS "TheEngineEngine: the prebuilt shader compiler ${_tee_shaderc}")
  else()
    message(STATUS "TheEngineEngine: no prebuilt shaderc stamped for bgfx.cmake ${TEE_BGFX_CMAKE_COMMIT} in "
                   "${TEE_DEPS_DIR}/tools: bgfx's shader compiler is built in this tree (about 2,000 CPU-seconds, once)")
  endif()
endif()
