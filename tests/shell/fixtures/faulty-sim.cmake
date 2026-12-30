# faulty-sim.cmake: a copy of sim/ (SIM) in OUT whose engine writes one sample far past full scale in every block it
# runs with the pedal on the floor, so that the host's guard refuses the block and restarts it; and tells FLAG_FAULT in every
# block it runs while spec.engine.idleTrim is over 700, so that every start faults until the host stops it.
file(REMOVE_RECURSE "${OUT}")
file(COPY "${SIM}/" DESTINATION "${OUT}")
file(READ "${OUT}/engine.fm" _text)
set(_last "        writeTelemetry(peak);\n")
string(FIND "${_text}" "${_last}" _at REVERSE)
if(_at LESS 0)
  message(FATAL_ERROR "sim/engine.fm no longer ends its process() with writeTelemetry(peak)")
endif()
string(LENGTH "${_last}" _length)
math(EXPR _after "${_at} + ${_length}")
string(SUBSTRING "${_text}" 0 ${_after} _before)
string(SUBSTRING "${_text}" ${_after} -1 _rest)
file(WRITE "${OUT}/engine.fm" "${_before}        if (ecu.state == 2 && ctl.throttle > 0.95f && n > 0)\n            left[0] = 1.0e30f;\n        if (ecu.state == 2 && spec.engine.idleTrim > 700.0f)\n            tel.engine.flags = tel.engine.flags | FLAG_FAULT;\n${_rest}")
