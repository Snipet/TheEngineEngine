// host/include/tee/ThreadPriority.h: background work below the audio. The bake (its coordinator and the predictor's
// workers it starts) and the full-rate compile run at the lowest scheduling class the platform gives, so that on a
// machine with as many runnable threads as cores they yield to the engine's player (the lead's ruling, 24 Dec: VER saw
// a late block beside a compile and a bake that ran as the player's equals).
//
//   Linux    SCHED_IDLE (pthread_setschedparam; no privilege needed): runs only on a core nothing else wants
//   macOS    QOS_CLASS_BACKGROUND (pthread_set_qos_class_self_np)
//   Windows  THREAD_PRIORITY_IDLE (SetThreadPriority)
//
// A thread's own: Linux and macOS pass it to the threads it starts, Windows does not, so a pool asks
// thisThreadLowered() and lowers its own workers (Predict.cpp).
#pragma once

namespace tee
{
    // Lowers the calling thread, for good. False when the platform refused (the work runs on, at its old priority).
    bool lowerThisThread() noexcept;
    // Whether lowerThisThread() ran on the calling thread (and was granted)
    bool thisThreadLowered() noexcept;
} // namespace tee
