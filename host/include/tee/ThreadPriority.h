// host/include/tee/ThreadPriority.h: background work below our own audio and frame threads. The bake (its coordinator
// and the predictor's workers it starts) and the full-rate compile yield to the engine's player and to the window's
// frame, so that on a machine with as many runnable threads as cores they do not make a block late (VER saw one
// beside a compile and a bake that ran as the player's equals). They are still work a person watches (a status line,
// a card filling in), not maintenance: one step below, not the lowest class (the lead's ruling, 24 Dec):
//
//   Linux    nice +10, the calling thread's own (setpriority on its thread id; on Linux the nice value is a per-thread
//            attribute, sched(7)). Each step of nice is a factor of 1.25 in the scheduler's favour (sched(7)), so our
//            threads at 0 are favoured about 9 to 1 where they contend, and the bake still runs beside them. Not
//            SCHED_IDLE, which sched(7) gives "for running jobs at extremely low priority (lower even than a +19
//            nice value)".
//   macOS    QOS_CLASS_UTILITY: Apple's class for "work that may take some time to complete and doesn't require an
//            immediate result", whose tasks "typically have a progress bar that is visible to the user"; not
//            BACKGROUND, "work that ... isn't visible to the user", which the system may defer (Energy Efficiency
//            Guide for Mac Apps, Prioritize Work at the Task Level).
//   Windows  THREAD_PRIORITY_BELOW_NORMAL: base priority 7 in a normal process, against 8 for our frame thread
//            (Scheduling Priorities). Windows schedules strictly by priority ("only when there are no executable
//            threads at a higher level does scheduling of threads at a lower level take place", SetThreadPriority),
//            so it also yields to other programs' normal threads; not THREAD_PRIORITY_IDLE (base 1).
//
// Only Linux's has run (docs/handoffs/c-economy-keys.md: what to measure on the other two). A thread's own: Linux and
// macOS pass it to the threads it starts, Windows does not, so a pool asks thisThreadLowered() and lowers its own
// workers (Predict.cpp).
#pragma once

namespace tee
{
    // The background threads that lower themselves, by their part (for the read-back below)
    enum class Background
    {
        Compile,   // FullRateProgram's compile
        Bake,      // CalibrationBakeService's coordinator
        Worker     // a predictor's worker started by a lowered thread (Predict.cpp's pool)
    };

    // Lowers the calling thread, for good, and reads its class back: true only when the class read back is the one
    // asked (false, and the work runs on at its old priority, when the platform refused).
    bool lowerThisThread(Background part) noexcept;
    // Whether lowerThisThread() ran on the calling thread and its class read back as asked
    bool thisThreadLowered() noexcept;

    // How many threads of a part asked to be lowered in this process, and how many read their class back as asked
    // (cases: every one asked is held; VER's break, a lowering recorded but not made, reads back otherwise)
    struct BackgroundCount
    {
        int asked = 0;
        int held = 0;
    };
    BackgroundCount backgroundCount(Background part) noexcept;
} // namespace tee
