// tests/host/FullRateListener.cpp: the tests' run waits, at its end, for every full-rate compile still running
// (FullRateProgram::finishAll), so that no compile runs on into the process's static teardown (the macOS rule,
// docs/plan/01-rules.md), as the application's main does after its window and device are gone.
#include "tee/FullRateProgram.h"

#include <catch2/reporters/catch_reporter_event_listener.hpp>
#include <catch2/reporters/catch_reporter_registrars.hpp>

namespace
{
    class FullRateListener : public Catch::EventListenerBase
    {
    public:
        using Catch::EventListenerBase::EventListenerBase;
        void testRunEnded(const Catch::TestRunStats&) override { tee::FullRateProgram::finishAll(); }
    };
} // namespace

CATCH_REGISTER_LISTENER(FullRateListener)
