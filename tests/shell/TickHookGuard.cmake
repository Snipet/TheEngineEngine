# tests/shell/TickHookGuard.cmake: app/TickHook.h forwards every virtual of funkgui::Panel to the Panel it wraps; a virtual
# FunkGui adds later with a default body would compile and silently not be forwarded. This fails when Panel.h (at the
# pin) declares a virtual that TickHook.h does not override, naming it.
#   cmake -DPANEL=<FunkGui>/include/funkgui/panel/Panel.h -DHOOK=<repo>/app/TickHook.h -P TickHookGuard.cmake
file(READ "${PANEL}" panel)
file(READ "${HOOK}" hook)
string(REGEX MATCHALL "virtual[^;{(]*[ &*]([A-Za-z_][A-Za-z0-9_]*)[ ]*\\(" decls "${panel}")
set(names "")
foreach(d IN LISTS decls)
  string(REGEX REPLACE ".*[ &*]([A-Za-z_][A-Za-z0-9_]*)[ ]*\\($" "\\1" n "${d}")
  list(APPEND names "${n}")
endforeach()
list(REMOVE_DUPLICATES names)
set(missing "")
foreach(n IN LISTS names)
  if(NOT hook MATCHES "[ &*]${n}\\([^;{]*\\)[^;{]*override")
    list(APPEND missing "${n}")
  endif()
endforeach()
list(LENGTH names count)
if(missing)
  message(FATAL_ERROR "app/TickHook.h does not forward these virtuals of funkgui::Panel: ${missing} (of ${count} in ${PANEL})")
endif()
message(STATUS "app/TickHook.h forwards all ${count} virtuals of funkgui::Panel")
