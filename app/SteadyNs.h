// app/SteadyNs.h: now, in nanoseconds on the steady clock: the one clock of the frame recorder (app/FrameTimes.h).
#pragma once

#include <chrono>
#include <cstdint>

namespace tee::app
{
    inline std::int64_t steadyNs() noexcept
    {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count();
    }
}
