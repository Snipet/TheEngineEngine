// ui/app/host/PlayedCar.h: FrameServices::playedCar over card C's host (target tee_ui_build).
#pragma once

#include "app/PlayedCar.h"

#include "tee/Build.h"
#include "tee/Sim.h"

#include <condition_variable>
#include <cstdint>
#include <memory>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

namespace tee::ui
{
    // The car the simulator plays for a build, asked of the simulator: an instance of its own, given the build, put in DRIVE
    // with the starter on for a few milliseconds of its time, its gears read from its state, and let go. The engine that plays
    // is not touched. MEASURED (docs/handoffs/fp-gears-chart.md): 3 to 8 ms, 15 at the worst, and the gears so read are the same as
    // after three seconds of running on every shipped build.
    //
    // NOT ON THE FRAME'S THREAD (the lead, 24 Dec: nothing new goes there that can take a frame): a thread of its own asks. of()
    // never waits: it gives the newest answer there is, of the build a moment ago while the next one is made (a drag's chart is
    // a frame or two late, and no frame is), and of a drag's many builds only the newest is asked. UI thread.
    // The thread holds a program (a Sim) only while it asks; the destructor lets that ask end (15 ms at the worst) and joins it, so
    // no program is held past the service, which is the frame's owner's and gone before main returns. follow() lets go of a
    // program the player no longer has, CAR shown or not.
    class ServiceCar
    {
    public:
        enum class Answers
        {
            late,      // the application's window
            waited,    // of() waits for the answer to the build as it is: where a picture is taken of the frame drawn next (a run
                       // with no window, --shot, a test), for a picture is never of an answer that has not come
        };
        explicit ServiceCar(Answers answers = Answers::late) : answers_(answers) {}
        ~ServiceCar();
        ServiceCar(const ServiceCar&) = delete;
        ServiceCar& operator=(const ServiceCar&) = delete;

        const PlayedCar& of(const std::shared_ptr<tee::Sim>& sim, const tee::Build& build);
        // Once a frame, whatever page is shown: the player's program now (null: none, or it is being made).
        void follow(const std::shared_ptr<tee::Sim>& sim);
        // Questions put so far; an answer's own number is PlayedCar::answer.
        std::uint64_t questions() const noexcept { return wanted_; }
        // The last of()'s answer is of that build as it was then, not of one before it.
        bool current() const noexcept { return shown_ == wanted_; }
        int asked() const;                   // probes made, and the thread the last was made on: tests
        std::thread::id askedOn() const;

    private:
        // The Spec's bytes and where they go: what a probe needs of a build, taken on the caller's thread.
        using Spec = std::vector<std::pair<std::size_t, std::vector<unsigned char>>>;
        void work();

        const Answers answers_;
        std::shared_ptr<tee::Sim> sim_;      // the caller's: what wanted_ is of
        std::uint64_t hash_ = 0;
        std::uint64_t wanted_ = 0, shown_ = 0;   // questions, counted; and the one car_ answers
        std::uint64_t first_ = 0;                // the first of sim_: an answer before it is another program's
        PlayedCar car_;

        mutable std::mutex mutex_;
        std::condition_variable wake_, done_;
        bool stop_ = false;
        std::uint64_t question_ = 0, answered_ = 0;
        std::shared_ptr<tee::Sim> askSim_;
        Spec askSpec_;
        PlayedCar answer_;
        int asked_ = 0;
        std::thread::id askedOn_;
        std::thread thread_;                 // made at the first question
    };
}
