# app/Window.cmake: TheEngineEngine, the application in a window (TEE_BUILD_APP; included by app/CMakeLists.txt).
# FunkGui's desktop host over SDL3's window and bgfx, the shell's audio device and input, and the same Panel and
# offline renderer tee-headless has.
#
# What it needs at run time goes with it: sim/ and content/ beside the executable (in a macOS bundle: its Resources),
# and the licences of what it holds (FunkGui's font and bgfx, by funkgui_add_font; the rest by the packaging step of
# .github/workflows/build.yml). On macOS it is an application bundle, signed ad hoc at the end of its build with the
# entitlement FMinus's JIT needs under the hardened runtime (macos/TheEngineEngine.entitlements).
add_executable(TheEngineEngine MACOSX_BUNDLE "${CMAKE_CURRENT_LIST_DIR}/Main.cpp"
                                             "${CMAKE_CURRENT_LIST_DIR}/WindowCommands.cpp"
                                             "${CMAKE_CURRENT_LIST_DIR}/InputProbe.cpp")
target_link_libraries(TheEngineEngine PRIVATE FunkGui::core FunkGui::gpu FunkGui::desktop Tee::shell_sdl Tee::shell_wheel
                                              Tee::shell_settings)
tee_app_gui(TheEngineEngine)
funkgui_compile_shaders(TheEngineEngine)
funkgui_add_font(TheEngineEngine)
# FG5: the prose face (Inter, embedded in tee_ui_kit: ui/kit/gui/ProseFace.h) ships its licence, the OFL text of the
# pin `inter` (cmake/TeePins.cmake), as licences/Inter-LICENSE.txt beside FunkGui's (Resources/licences in the macOS
# bundle), where the pack step of .github/workflows/build.yml takes them. Not funkgui_add_font(... INTER): that would
# ship FunkGui's subset, which nothing reads, and it has no form for the licence alone (finding M-3). The same
# placement as funkgui_add_font's own.
get_property(_tee_prose_licence GLOBAL PROPERTY TEE_PROSE_FACE_LICENCE)
set(_tee_inter_licence "${CMAKE_CURRENT_BINARY_DIR}/prose-licence/Inter-LICENSE.txt")
configure_file("${_tee_prose_licence}" "${_tee_inter_licence}" COPYONLY)
if(APPLE)
  target_sources(TheEngineEngine PRIVATE "${_tee_inter_licence}")
  set_source_files_properties("${_tee_inter_licence}" TARGET_DIRECTORY TheEngineEngine
                              PROPERTIES MACOSX_PACKAGE_LOCATION Resources/licences)
else()
  add_custom_command(TARGET TheEngineEngine PRE_LINK
    COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:TheEngineEngine>/licences"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${_tee_inter_licence}" "$<TARGET_FILE_DIR:TheEngineEngine>/licences"
    VERBATIM)
endif()
add_dependencies(TheEngineEngine tee_app_data)

if(APPLE)
  set_target_properties(TheEngineEngine PROPERTIES
    MACOSX_BUNDLE_BUNDLE_NAME "TheEngineEngine"
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.snipet.theengineengine"
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
    MACOSX_BUNDLE_INFO_STRING "TheEngineEngine ${PROJECT_VERSION}"
    MACOSX_BUNDLE_COPYRIGHT "GPL-3.0-only"
    # CMake's own template with one document type, build files (.json) at the rank Alternate: the Finder's "Open With"
    # and a drop on the Dock icon reach the application (FunkGui's App::openFiles), which never becomes .json's default
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_LIST_DIR}/macos/Info.plist.in")
  # The simulator's source and the content into the bundle, then the signature over all of it (a file added after
  # the signature would break its seal). A POST_BUILD step runs only when the executable is linked, so the link
  # depends on every file of sim/ and content/: an edited .fm or build file links again, and the copy and the
  # signature follow it. Without this the bundle kept the engine of its last link (tee_app_data's copy beside the
  # executables is not the one a bundle reads). A file deleted from sim/ or content/ stays in an old bundle: the
  # copy only adds and replaces.
  file(GLOB_RECURSE _tee_bundle_data CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/sim/*" "${PROJECT_SOURCE_DIR}/content/*")
  set_property(TARGET TheEngineEngine APPEND PROPERTY LINK_DEPENDS ${_tee_bundle_data})
  add_custom_command(TARGET TheEngineEngine POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_directory_if_different "${PROJECT_SOURCE_DIR}/sim"
            "$<TARGET_BUNDLE_CONTENT_DIR:TheEngineEngine>/Resources/sim"
    COMMAND "${CMAKE_COMMAND}" -E copy_directory_if_different "${PROJECT_SOURCE_DIR}/content"
            "$<TARGET_BUNDLE_CONTENT_DIR:TheEngineEngine>/Resources/content"
    COMMAND codesign --force --sign - --entitlements "${CMAKE_CURRENT_LIST_DIR}/macos/TheEngineEngine.entitlements"
            "$<TARGET_BUNDLE_DIR:TheEngineEngine>"
    COMMENT "sim/ and content/ into TheEngineEngine.app, and its ad-hoc signature"
    VERBATIM)
endif()

# tee-wheel-dump (app/WheelDump.cpp): a connected Logitech G29's HID elements and their live values beside what
# shell/input/g29/G29.h's table makes of them, for checking the table on a wheel (docs/controls.md). macOS only (IOKit).
# Built with the application (not EXCLUDE_FROM_ALL) so that CI's macOS build compiles it; never installed or packed.
if(APPLE)
  add_executable(tee-wheel-dump "${CMAKE_CURRENT_LIST_DIR}/WheelDump.cpp")
  target_link_libraries(tee-wheel-dump PRIVATE Tee::shell_core "-framework IOKit" "-framework CoreFoundation")
  tee_target_defaults(tee-wheel-dump)
endif()
