// tests/host/ThreadPriorityTest.cpp: the lowering of the bake's threads (ThreadPriority.h) held by the default tier, in
// milliseconds (VER2's read, 30 Dec: the read-back and the shipped default were held by nightly cases alone). A thread
// lowered reads its class back and is counted as held; the thread that asked nothing is not lowered; the bake's
// options lower by default (the application's policy, Bake.h).
#include "tee/Bake.h"
#include "tee/ThreadPriority.h"

#include <thread>
#include <catch2/catch_test_macros.hpp>

using namespace tee;

TEST_CASE("a thread lowered reads its class back and is counted; the bake lowers by default", "[host][priority]")
{
    CHECK(CalibrationBakeOptions{}.lowered);   // the shipped default
    CHECK_FALSE(thisThreadLowered());          // this thread asked nothing
    const BackgroundCount before = backgroundCount(Background::Compile);
    bool held = false, lowered = false;
    std::thread t([&] {
        held = lowerThisThread(Background::Compile);
        lowered = thisThreadLowered();
    });
    t.join();
    CHECK(held);
    CHECK(lowered);
    const BackgroundCount after = backgroundCount(Background::Compile);
    CHECK(after.asked - before.asked == 1);
    CHECK(after.held - before.held == 1);
    CHECK_FALSE(thisThreadLowered());   // the lowering is the thread's own, not the process's
}
