// ui/app/host/PlayedCar.h: FrameServices::playedCar over card C's host (target tee_ui_build).
#pragma once

#include "app/PlayedCar.h"

#include "tee/Build.h"
#include "tee/Sim.h"

#include <cstdint>
#include <memory>

namespace tee::ui
{
    // The car the simulator plays for a build, asked of the simulator: an instance of its own, given the build, put in DRIVE
    // with the starter on for a few milliseconds of its time, its gears read from its state, and let go. The engine that plays
    // is not touched. MEASURED (docs/handoffs/fp-gears-chart.md): 5 to 8 ms, and the gears so read are the same as after three
    // seconds of running on every shipped build. Asked once a build (its hash) and a program. UI thread.
    class ServiceCar
    {
    public:
        const PlayedCar& of(const std::shared_ptr<tee::Sim>& sim, const tee::Build& build);
        int asked() const noexcept { return asked_; }   // probes made: tests

    private:
        std::shared_ptr<tee::Sim> sim_;
        std::uint64_t hash_ = 0;
        PlayedCar car_;
        int asked_ = 0;
    };
}
