// tests/shell/AudioDeviceTest.cpp: the audio device (shell/audio/AudioDevice.h) on SDL's dummy driver, which plays to
// nowhere in real time: the only driver a machine with no sound card has, and the same code path as a real one from
// the stream up. What it cannot say is anything about a real device's buffer or latency.
#include "audio/AudioDevice.h"
#include "player/TonePlayer.h"

#include <SDL3/SDL.h>

#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <functional>
#include <string>

using namespace tee;

namespace
{
    // The dummy driver's thread gives callbacks in real time, when the machine lets it run: on a slow or loaded runner
    // (Windows, 21 Dec: none in 100 ms after a reopen) a fixed wait says nothing. Each expectation of a callback is a
    // wait with a bound: true as soon as `arrived`, false after `boundMs` with nothing.
    bool waitFor(const std::function<bool()>& arrived, audio::Device& device, Uint64 boundMs = 2000)
    {
        const Uint64 t0 = SDL_GetTicks();
        while (!arrived())
        {
            if (SDL_GetTicks() - t0 > boundMs)
                return false;
            SDL_Event e;
            while (SDL_PollEvent(&e))
                device.handleEvent(e);
            device.pump();
            SDL_Delay(5);
        }
        return true;
    }
}

TEST_CASE("shell: the audio device runs its callback on SDL's dummy driver", "[shell][audio]")
{
    SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
    player::TonePlayer tone;
    ControlsFrame frame;
    frame.ignition = 2;
    frame.throttle = 0.5f;
    tone.setControls(frame);

    audio::Device device(tone);
    std::string why;
    audio::Request request;
    request.bufferFrames = 256;
    const Uint64 opening = SDL_GetTicks();
    REQUIRE(device.open(request, why));
    INFO(why);
    const audio::DeviceInfo info = device.info();
    CHECK(info.open);
    CHECK(info.driver == "dummy");
    CHECK(info.silent);
    CHECK(info.rate > 0);
    CHECK(info.bufferFrames > 0);
    CHECK(info.bufferMs > 0.0);
    std::printf("audio device under SDL's dummy driver: %s (no real device: this says nothing about one)\n",
                info.line().c_str());

    // real time: callbacks until a tenth of a second's frames has played (a wait with a bound, not a fixed half second)
    const std::uint64_t tenth = static_cast<std::uint64_t>(info.rate) / 10;
    const bool played = waitFor([&] { return device.callbacks() > 2 && device.frames() > tenth && tone.blocks() > 2; },
                                device);
    INFO("callbacks " << device.callbacks() << ", frames " << device.frames() << ", blocks " << tone.blocks());
    CHECK(played);
    CHECK(device.callbacks() > 2);
    CHECK(device.frames() > tenth);                                                // at least a tenth of a second's
    // and no more than two seconds' over the time it has been open: the device plays on while this thread is held up
    const std::uint64_t playedFrames = device.frames();   // before the clock
    const std::uint64_t openMs = SDL_GetTicks() - opening;
    CHECK(playedFrames < static_cast<std::uint64_t>(info.rate) * (2000 + openMs) / 1000);
    CHECK(device.flushToZeroSeen());
    CHECK(tone.blocks() > 2);
    CHECK(tone.largestBlock() <= device.maxBlock());
    CHECK(tone.outputPeak() > 0.0f);                        // the source was asked, and played

    // closed, the callback stops. No block is in flight once close() returns: it destroys the stream, which SDL does
    // under the stream's lock, the lock the callback runs under. So any block after this is the device's fault, not
    // the test's timing, and a fixed wait for one that should not come is honest.
    device.close();
    CHECK_FALSE(device.isOpen());
    const long long blocks = tone.blocks();
    SDL_Delay(100);
    CHECK(tone.blocks() == blocks);

    // and it opens again: a new block comes (a wait with a bound)
    REQUIRE(device.open(request, why));
    const bool again = waitFor([&] { return tone.blocks() > blocks; }, device);
    INFO("blocks before the reopen " << blocks << ", now " << tone.blocks());
    CHECK(again);
    CHECK(tone.blocks() > blocks);
    device.close();
}
