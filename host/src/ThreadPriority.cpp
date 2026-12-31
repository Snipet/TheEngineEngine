// host/src/ThreadPriority.cpp: see the header.
#include "tee/ThreadPriority.h"

#include <atomic>

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <pthread.h>
#include <pthread/qos.h>
#include <sys/qos.h>
#else
#include <cerrno>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif

namespace tee
{
    namespace
    {
        thread_local bool lowered = false;
        std::atomic<int> asked[3]{}, held[3]{};

        // The calling thread made one step below ours, and its class read back (true: read back as asked)
        bool lowerAndReadBack() noexcept
        {
#if defined(_WIN32)
            return SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL) != 0
                   && GetThreadPriority(GetCurrentThread()) == THREAD_PRIORITY_BELOW_NORMAL;
#elif defined(__APPLE__)
            return pthread_set_qos_class_self_np(QOS_CLASS_UTILITY, 0) == 0 && qos_class_self() == QOS_CLASS_UTILITY;
#else
            const auto tid = static_cast<id_t>(syscall(SYS_gettid));
            if (setpriority(PRIO_PROCESS, tid, 10) != 0)
                return false;
            errno = 0;
            const int nice = getpriority(PRIO_PROCESS, tid);   // (-1 is a nice value too: errno tells)
            return errno == 0 && nice == 10;
#endif
        }
    } // namespace

    bool lowerThisThread(Background part) noexcept
    {
        const auto i = static_cast<int>(part);
        ++asked[i];
        lowered = lowerAndReadBack();
        if (lowered)
            ++held[i];
        return lowered;
    }

    bool thisThreadLowered() noexcept
    {
        return lowered;
    }

    BackgroundCount backgroundCount(Background part) noexcept
    {
        const auto i = static_cast<int>(part);
        return {asked[i].load(), held[i].load()};
    }
} // namespace tee
