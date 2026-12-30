// host/include/tee/FullRateProgram.h: the engine's program at its own full rate, one for each program, shared by all
// who ask for it. A Sim compiled with a rate define (the Economy quality: TEE_ENGINE_RATE_48000) plays at another
// rate inside; a table is baked at the full rate (the lead's ruling, 24 Dec), and the bake (CalibrationBakeService)
// asks for that program here. The DYNO card and GARAGE are its next readers (B's, lent): one owner, not three.
//
//   auto full = tee::FullRateProgram::of(sim);       // never blocks; a compile begun, or the one already there
//   while (!full->waitFor(std::chrono::milliseconds(20)) && !cancelled) {}   // (or poll ready() each frame)
//   if (full->ready() && full->program()) use(full->program()); else report(full->error());
//
// One program, one object: the key is the program less its rate (its bakeHash, entry, module, directory,
// optimisation and checks), so a Full program and its Economy twin meet. While anyone holds the object of() gives,
// every of() for that program gives the same object, and so the same program(): two readers whose program() compare
// equal (the same shared_ptr<Sim>) hold the same full-rate program and may keep what they made of it.
//
//   - A Sim with no rate define is its own full-rate program: ready at once, no compile, and found by its Economy
//     twin's of() while it is held.
//   - With a rate define, the program is compiled on a thread of its own. At most one compile is in flight for one
//     program: an asker while it runs, or after its first asker let it go, takes the same object. The thread reads
//     only its own copies of the directory and the options. Once compiled, the object lives while anyone holds it and
//     its program is freed with its last holder (when no one holds it as the compile ends, on the compile's thread).
//   - A Sim compiled from memory (Sim::compileFiles: no directory) cannot be compiled again: ready at once, failed,
//     its words in error().
//
// The process's end: no static owns a program (the macOS rule, docs/plan/01-rules.md). A compile still running when
// main is about to return is waited for by finishAll(), which main calls after its window and audio device are gone
// (and the tests' run, at its end): a quit within a compile lingers for that compile's seconds, nothing else.
#pragma once

#include "tee/Sim.h"

#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>

namespace tee
{
    struct FullRateCompiles;   // (FullRateProgram.cpp: the process's register of them)

    class FullRateProgram
    {
    public:
        // The full-rate program of `sim`. Never blocks (a compile it starts runs on a thread of its own, below our
        // audio and frame when `lowered`, ThreadPriority.h: the asker's policy; a compile already running keeps its own).
        static std::shared_ptr<FullRateProgram> of(const std::shared_ptr<Sim>& sim, bool lowered = true);

        bool ready() const;                                   // compiled, or failed
        bool waitFor(std::chrono::milliseconds most) const;   // ready within `most`
        std::shared_ptr<Sim> program() const;                 // nullptr until ready, and when it failed
        std::string error() const;                            // why it failed

        // Waits for every compile still running (their programs let go when no one holds them). Main, before it
        // returns; after it, of() still works.
        static void finishAll();
        // How many compiles this process began (cases: ten askers in turn, one compile)
        static int compilesStarted() noexcept;

        struct Made;   // (of()'s own)
        explicit FullRateProgram(const Made&);

    private:
        friend struct ::tee::FullRateCompiles;
        void finish(std::shared_ptr<Sim> program, std::string error);

        mutable std::mutex mutex_;
        mutable std::condition_variable ready_;
        bool done_ = false;
        std::shared_ptr<Sim> program_;
        std::string error_;
    };
} // namespace tee
