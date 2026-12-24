// host/src/ThreadPriority.cpp: see the header.
#include "tee/ThreadPriority.h"

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <pthread.h>
#include <sys/qos.h>
#else
#include <pthread.h>
#include <sched.h>
#endif

namespace tee
{
    namespace
    {
        thread_local bool lowered = false;
    }

    bool lowerThisThread() noexcept
    {
#if defined(_WIN32)
        lowered = SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_IDLE) != 0;
#elif defined(__APPLE__)
        lowered = pthread_set_qos_class_self_np(QOS_CLASS_BACKGROUND, 0) == 0;
#else
        sched_param p{};
        p.sched_priority = 0;
        lowered = pthread_setschedparam(pthread_self(), SCHED_IDLE, &p) == 0;
#endif
        return lowered;
    }

    bool thisThreadLowered() noexcept
    {
        return lowered;
    }
} // namespace tee
