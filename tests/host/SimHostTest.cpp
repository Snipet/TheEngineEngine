// tests/host/SimHostTest.cpp: the threaded host (card C, section 2) on the stand-in: commands in order and whole, the
// guard, the checks, nothing allocated on the audio thread, a made-up audio thread against a busy UI thread, the load
// meter, the scope, prepare, two instances at once.
#include "Support.h"

#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>
#include <limits>
#include <thread>
#include <vector>

using namespace tee;
using namespace tee::test;

namespace
{
    struct Blocks
    {
        std::vector<float> left, right;
        explicit Blocks(int n) : left(static_cast<std::size_t>(n)), right(static_cast<std::size_t>(n)) {}
        void play(SimHost& host, int count = 1)
        {
            for (int i = 0; i < count; ++i)
            {
                host.process(left.data(), right.data(), static_cast<int>(left.size()));
                host.service();
            }
        }
        double peak() const
        {
            double p = 0.0;
            for (std::size_t i = 0; i < left.size(); ++i)
                p = std::max({p, static_cast<double>(std::fabs(left[i])), static_cast<double>(std::fabs(right[i]))});
            return p;
        }
        bool finite() const
        {
            for (std::size_t i = 0; i < left.size(); ++i)
                if (!std::isfinite(left[i]) || !std::isfinite(right[i]))
                    return false;
            return true;
        }
    };

    std::vector<unsigned char> curveBytes(const SimHost& host, float y, int n)
    {
        const FieldInfo* f = host.fields().find("spec.engine.torqueShape");
        std::vector<unsigned char> bytes(f->size, 0);
        for (const FieldInfo::Leaf& leaf : f->leaves)
            for (std::size_t k = 0; k < leaf.count; ++k)
            {
                double v = 0.0;
                if (leaf.name == "x")
                    v = 100.0 * static_cast<double>(k);
                else if (leaf.name == "y")
                    v = y;
                else if (leaf.name == "n")
                    v = n;
                writeScalar(bytes.data() + leaf.offset + k * scalarBytes(leaf.scalar), leaf.scalar, v);
            }
        return bytes;
    }

    SimControls running()
    {
        SimControls c;
        c.ignition = Start;
        c.throttle = 0.4f;
        return c;
    }
} // namespace

TEST_CASE("a host plays the stand-in: the Spec at its defaults, controls in, telemetry out", "[simhost]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    Blocks b(512);
    host.setControls(running());
    b.play(host, 200);   // about 2 s
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.state") == 2);              // cranked and running
    CHECK(tel(host, t, "tel.engine.speed") > 100.0);
    CHECK(tel(host, t, "tel.engine.redline") == 680.0);        // spec.engine.redline's default reached the simulator
    CHECK(tel(host, t, "tel.probe.level") == 0.3f);
    CHECK(t.host.block == 200);
    CHECK(t.host.samples == 200 * 512);
    CHECK(b.peak() > 0.01);
    CHECK(b.peak() <= 1.0);
}

TEST_CASE("a set is clamped to its range, bumps its section's rev once a drain, and a stale ref is refused", "[simhost]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    Blocks b(256);
    b.play(host);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.probe.engineRev") == 0);

    CHECK(host.set(ref(host, "spec.engine.redline"), 5000.0));   // its range ends at 1200
    CHECK(host.set(ref(host, "spec.engine.idle"), 90.0));
    CHECK(host.set(ref(host, "spec.engine.idle"), 95.0));
    CHECK_FALSE(host.set(ref(host, "tel.engine.speed"), 1.0));    // no Spec field
    CHECK_FALSE(host.set(ref(host, "spec.engine.rev"), 7.0));     // the host's own
    CHECK(host.readSpec(ref(host, "spec.engine.redline")) == 1200.0);
    b.play(host);
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.redline") == 1200.0);
    CHECK(tel(host, t, "tel.engine.idle") == 95.0);
    CHECK(tel(host, t, "tel.probe.engineRev") == 1);              // three writes, one drain, one bump
    CHECK(tel(host, t, "tel.probe.soundRev") == 0);               // another section's untouched

    FieldRef stale = ref(host, "spec.engine.idle");
    stale.generation += 1000;
    CHECK_FALSE(host.set(stale, 100.0));
}

TEST_CASE("commands arrive in order and whole: a table is never seen half written", "[simhost][commands]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(48000.0, 64), errors));
    const FieldRef curve = ref(host, "spec.engine.torqueShape");
    Blocks b(64);
    float lastFirst = -1.0f;
    int k = 0;
    for (int round = 0; round < 300; ++round)
    {
        // several tables a block, each all one value: a half-written one would show a spread
        for (int j = 0; j < 1 + round % 7; ++j, ++k)
        {
            const auto bytes = curveBytes(host, static_cast<float>(k), 16);
            REQUIRE(host.setBytes(curve, bytes.data(), bytes.size()));
        }
        b.play(host);
        TelemetryFrame t;
        REQUIRE(host.telemetry(t));
        CHECK(tel(host, t, "tel.probe.curveSpread") == 0.0);
        CHECK(tel(host, t, "tel.probe.curveN") == 16);
        const float first = static_cast<float>(tel(host, t, "tel.probe.curveFirst"));
        CHECK(first == static_cast<float>(k - 1));   // the newest, after every one before it
        CHECK(first > lastFirst);
        lastFirst = first;
    }
}

TEST_CASE("a full queue refuses a write, counts it, and the next frame's retry gets through", "[simhost][commands]")
{
    LoadOptions options = offline();
    options.commandSlots = 8;
    options.poolBytes = 4096;
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), options, errors));
    const FieldRef idle = ref(host, "spec.engine.idle");
    int accepted = 0;
    for (int i = 0; i < 20; ++i)
        accepted += host.set(idle, 60.0 + i) ? 1 : 0;
    CHECK(accepted == 8);
    // a table too large for what is left of the pool, and one too large for any pool
    const FieldRef map = ref(host, "spec.ecu.spark");
    std::vector<unsigned char> big(map.size, 0);
    CHECK_FALSE(host.setBytes(map, big.data(), big.size()));
    Blocks b(128);
    b.play(host);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(t.host.commandsRefused == 13);
    CHECK(tel(host, t, "tel.engine.idle") == 67.0);
    CHECK(host.set(idle, 120.0));
    b.play(host);
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.idle") == 120.0);
}

TEST_CASE("the guard catches a planted NaN: no blast, a flag, a fresh instance once the Spec is sane", "[simhost][guard]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    host.setControls(running());
    Blocks b(512);
    b.play(host, 100);
    REQUIRE(b.peak() > 0.01);

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const FieldRef level = ref(host, "spec.sound.level");
    REQUIRE(host.setBytes(level, &nan, sizeof nan));   // setBytes is not clamped: what a corrupt file could do
    for (int i = 0; i < 20; ++i)
    {
        b.play(host);
        CHECK(b.finite());
        CHECK(b.peak() <= 1.0);
    }
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(t.host.guardTrips >= 1);
    CHECK(t.host.faulted == 1);
    CHECK(host.stopReason().find("output guard") != std::string::npos);
    CHECK(b.peak() == 0.0);   // silent while the Spec holds the NaN

    CHECK(host.set(level, 0.3));
    for (int i = 0; i < 200; ++i)
    {
        b.play(host);
        CHECK(b.finite());
        std::this_thread::sleep_for(std::chrono::microseconds(1500));   // the restart is rate-limited to 4 a second
    }
    REQUIRE(host.telemetry(t));
    CHECK(t.host.faulted == 0);
    CHECK(t.host.restarts >= 1);
    CHECK(b.peak() > 0.01);
}

TEST_CASE("a development build's bounds check stops the call; the host reports FMinus's words", "[simhost][checks]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(true), offline(), errors));
    host.setControls(running());
    Blocks b(512);
    b.play(host, 50);
    REQUIRE(b.peak() > 0.0);
    const std::int32_t outside = 9;
    REQUIRE(host.setBytes(ref(host, "spec.sound.tap"), &outside, sizeof outside));
    for (int i = 0; i < 5; ++i)
    {
        b.play(host);
        CHECK(b.finite());
    }
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(t.host.stops >= 1);
    INFO(host.stopReason());
    CHECK(host.stopReason().find("bounds check") != std::string::npos);
    CHECK(host.stopReason().find("harmonics") != std::string::npos);
    CHECK(b.peak() == 0.0);
}

TEST_CASE("a second host on a Sim with the checks is refused; without them two hosts play at once", "[simhost]")
{
    Sim::Options withChecks;
    withChecks.checks = true;
    std::string errors;
    auto checked = Sim::compile(standin(), withChecks, errors);
    REQUIRE(checked != nullptr);
    SimHost a, b;
    REQUIRE(a.attach(checked, offline(), errors));
    CHECK_FALSE(b.attach(checked, offline(), errors));

    auto shared = standinSim();
    SimHost c, d;
    REQUIRE(c.attach(shared, offline(), errors));
    REQUIRE(d.attach(shared, offline(44100.0, 128), errors));
    c.setControls(running());
    Blocks bc(512), bd(128);
    bc.play(c, 100);
    bd.play(d, 100);
    TelemetryFrame tc, td;
    REQUIRE(c.telemetry(tc));
    REQUIRE(d.telemetry(td));
    CHECK(tel(c, tc, "tel.engine.speed") > 50.0);
    CHECK(tel(d, td, "tel.engine.speed") == 0.0);   // its own instance: nobody started it
}

TEST_CASE("prepare makes the instance afresh at the new rate with the Spec the host sent", "[simhost]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    REQUIRE(host.set(ref(host, "spec.engine.idle"), 120.0));
    Blocks b(256);
    b.play(host, 4);
    host.prepare(96000.0, 2048);
    CHECK(host.sampleRate() == 96000.0);
    Blocks big(3000);   // longer than the longest call: cut into calls of 2048 and 952
    big.play(host);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.idle") == 120.0);
    CHECK(tel(host, t, "tel.probe.calls") == 2);   // the instance is new: two calls since
}

// prepare() on a host whose own worker runs (the application's road: SimAdapter attaches, then prepares at each load
// and at each opening of the audio device). The worker's service() reads the rate and the restart policy's counts and
// may hand in a fresh instance; prepare() writes them. Before 30 Dec prepare() did so outside the worker's lock: a race
// only tsan calls. The overlap is made, not waited for (VER2's, 30 Dec: with the worker's own 4 ms beside a 3 ms sleep
// the race was caught one run in three): a second thread calls service() without pause (it is public, off the audio
// thread) while this one prepares, beside the worker. In the plain build the case checks that every prepare leaves an
// instance at its rate and the engine running. Its name carries "simhost" for the tsan preset's filter (its tag alone
// is not matched there).
TEST_CASE("simhost: prepare on a host whose worker runs: each rate taken, nothing raced", "[simhost]")
{
    SimHost host;
    std::string errors;
    LoadOptions options = offline();
    options.worker = true;   // the host's own thread calls service() every few milliseconds, as in the application
    REQUIRE(host.attach(standinSim(), options, errors));
    host.setControls(running());
    std::atomic<bool> going{true};
    std::thread servicing([&] {
        while (going.load())
            host.service();
    });
    Blocks b(256);
    for (int i = 0; i < 200; ++i)
    {
        const double rate = i % 2 == 0 ? 96000.0 : 48000.0;
        host.prepare(rate, 256);   // the audio stopped (this thread plays it), service() not
        CHECK(host.sampleRate() == rate);
        b.play(host, 4);
    }
    going = false;
    servicing.join();
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.probe.calls") > 0);
}

TEST_CASE("the scope is copied only while asked for, and ctl.scopeOn says so", "[simhost][scope]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    host.setControls(running());
    Blocks b(512);
    b.play(host, 100);
    ScopeFrame s;
    CHECK_FALSE(host.scope(s));   // nothing copied before anybody asked
    b.play(host, 10);
    REQUIRE(host.scope(s));
    const FieldInfo* filled = host.fields().find("scope.filled");
    const FieldInfo* pressure = host.fields().find("scope.pressure");
    CHECK(s.get(*filled) > 0);
    double highest = 0.0;
    for (std::size_t i = 0; i < 720; ++i)
        highest = std::max(highest, s.get(*pressure, i));
    CHECK(highest > 101325.0);
    // nobody asks for a second: it stops being copied
    b.play(host, 100);
    const std::uint64_t copied = s.block;
    ScopeFrame again;
    REQUIRE(host.scope(again));   // this asks again, and gives the last one copied before
    CHECK(again.block > copied);
    CHECK(again.block < 200);   // copies stopped about half a second after the last ask
}

TEST_CASE("each frame of 60 a second finds a new copy of the scope, whatever the audio's block", "[simhost][scope]")
{
    for (const int block : { 128, 256, 441, 480, 512, 768 })
    {
        CAPTURE(block);
        SimHost host;
        std::string errors;
        REQUIRE(host.attach(standinSim(), offline(), errors));
        host.setControls(running());
        Blocks b(block);
        ScopeFrame s;
        static_cast<void>(host.scope(s));       // asked: copied from the next block on
        b.play(host, 20);
        REQUIRE(host.scope(s));
        // two seconds of frames, each after the blocks that ended by its time
        std::uint64_t seen = s.block;
        int stale = 0, played = 0;
        for (int frame = 1; frame <= 120; ++frame)
        {
            for (; (played + 1) * block <= frame * 800; ++played)       // 48000 / 60
                b.play(host);
            REQUIRE(host.scope(s));
            stale += s.block == seen ? 1 : 0;
            seen = s.block;
        }
        CHECK(stale == 0);
    }
}

TEST_CASE("a read of a host that has played nothing fails, and leaves the reader's frame as it was", "[simhost]")
{
    const auto sim = standinSim();
    std::string errors;
    SimHost played, silent;
    REQUIRE(played.attach(sim, offline(), errors));
    REQUIRE(silent.attach(sim, offline(), errors));
    played.setControls(running());
    ScopeFrame s;
    static_cast<void>(played.scope(s));
    Blocks b(512);
    b.play(played, 100);
    TelemetryFrame t;
    REQUIRE(played.telemetry(t));
    REQUIRE(played.scope(s));
    REQUIRE(t.host.block > 0);
    REQUIRE(tel(played, t, "tel.engine.speed") > 0.0);

    const TelemetryFrame had = t;
    CHECK_FALSE(silent.telemetry(t));
    CHECK(t.tel == had.tel);
    CHECK(std::memcmp(&t.host, &had.host, sizeof t.host) == 0);
    CHECK(t.generation == had.generation);
    CHECK(t.telOffset == had.telOffset);
    const ScopeFrame scopeHad = s;
    CHECK_FALSE(silent.scope(s));
    CHECK(s.bytes == scopeHad.bytes);
    CHECK(s.block == scopeHad.block);
    CHECK(s.generation == scopeHad.generation);
    CHECK(s.scopeOffset == scopeHad.scopeOffset);
}

// The audio thread plays blocks of a few samples without a pause, so it is nearly always writing: many reads find it so at
// every try and fail. What the reader had must be there still (VER-G's find, 23 Dec: the needles at nought for one frame).
TEST_CASE("a read of the telemetry or the scope that fails leaves the reader's frame as it was", "[simhost][threads]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(48000.0, 64), errors));
    host.setControls(running());
    Blocks warm(64);
    ScopeFrame s;
    static_cast<void>(host.scope(s));
    warm.play(host, 800);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    REQUIRE(host.scope(s));

    std::atomic<bool> stop{false};
    std::thread audio([&] {
        std::vector<float> l(1), r(1);
        while (!stop.load(std::memory_order_relaxed))
            host.process(l.data(), r.data(), 1);
    });
    int failed = 0, changed = 0, scopeChanged = 0, backwards = 0, scopeFailed = 0;
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(20);
    TelemetryFrame had = t;
    ScopeFrame scopeHad = s;
    for (long i = 0; (failed < 200 || scopeFailed < 10) && std::chrono::steady_clock::now() < until; ++i)
    {
        if (host.telemetry(t))
        {
            backwards += t.host.block < had.host.block ? 1 : 0;
            had = t;
        }
        else
        {
            ++failed;
            changed += t.tel != had.tel || t.host.block != had.host.block || t.generation != had.generation
                       || t.telOffset != had.telOffset ? 1 : 0;
        }
        if (i % 4 == 0)
        {
            if (host.scope(s))
                scopeHad = s;
            else
            {
                ++scopeFailed;
                scopeChanged += s.bytes != scopeHad.bytes || s.block != scopeHad.block ? 1 : 0;
            }
        }
    }
    stop.store(true);
    audio.join();
    INFO("reads that failed: telemetry " << failed << ", scope " << scopeFailed);
    // (whether a read ever loses every try is the machine's: where none did, this has shown nothing and says so; the case
    // above judges on every machine)
    if (failed == 0)
        WARN("the telemetry's failed reads: not judged on this machine (none in 20 s)");
    if (scopeFailed == 0)
        WARN("the scope's failed reads: not judged on this machine (none in 20 s)");
    CHECK(changed == 0);
    CHECK(scopeChanged == 0);
    CHECK(backwards == 0);
}

// [timing]: a wall-clock budget, so it runs alone (tests/host/CMakeLists.txt: host.timing, RUN_SERIAL)
// LoadOptions::afterFirst on the audio thread (the lead's 17:32: show it takes no lock and allocates nothing): a fresh
// host's very first block counted, the value written after it read back on the caller's thread (an offline host), and
// written once: the program's own counting goes on from it. The stand-in's tel.probe.calls (a call counter).
TEST_CASE("simhost: afterFirst is written once, after the first block, and the audio thread allocates nothing for it",
          "[simhost][realtime]")
{
    for (const bool with : {false, true})
    {
        CAPTURE(with);
        SimHost host;
        std::string errors;
        LoadOptions options = offline();
        if (with)
            options.afterFirst.push_back({"tel.probe.calls", 1000.0});
        REQUIRE(host.attach(standinSim(), options, errors));
        host.setControls(running());
        Blocks b(512);
        const long before = AllocationCounter::count();
        AllocationCounter::countThisThread(true);
        host.process(b.left.data(), b.right.data(), 512);   // the first block, and the write after it
        AllocationCounter::countThisThread(false);
        if (AllocationCounter::available())
            CHECK(AllocationCounter::count() - before == 0);
        double calls = 0.0;
        REQUIRE(host.readState("tel.probe.calls", calls));
        CHECK(calls == (with ? 1000.0 : 1.0));
        host.process(b.left.data(), b.right.data(), 512);
        REQUIRE(host.readState("tel.probe.calls", calls));
        CHECK(calls == (with ? 1001.0 : 2.0));   // once: not written again

        // a fault's fresh instance is a new instance: written again after ITS first block (VER3's (2), 30 Dec): the
        // same values, so a seeded run restarted by the guard starts from the same moment again
        const float nan = std::numeric_limits<float>::quiet_NaN();
        const FieldRef level = ref(host, "spec.sound.level");
        REQUIRE(host.setBytes(level, &nan, sizeof nan));
        b.play(host, 20);
        TelemetryFrame t;
        REQUIRE(host.telemetry(t));
        REQUIRE(t.host.guardTrips >= 1);
        REQUIRE(host.set(level, 0.3));
        b.play(host, 50);   // the fresh instance made by service() and played
        REQUIRE(host.readState("tel.probe.calls", calls));
        CAPTURE(calls);
        if (with)
            CHECK(calls >= 1000.0);   // its counting went on from the value written after its own first block
        else
            CHECK(calls < 1000.0);
    }
}

TEST_CASE("nothing on the audio thread allocates, and the host's own work in a block is small", "[simhost][realtime][timing]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    host.setControls(running());
    const FieldRef idle = ref(host, "spec.engine.idle");
    const FieldRef curve = ref(host, "spec.engine.torqueShape");
    Blocks b(512);
    b.play(host, 4);
    ScopeFrame s;
    host.scope(s);
    const long before = AllocationCounter::count();
    for (int i = 0; i < 2000; ++i)
    {
        // a busy UI: a few writes a block, a table now and then, the scope asked for
        REQUIRE(host.set(idle, 70.0 + i % 50));
        if (i % 10 == 0)
        {
            const auto bytes = curveBytes(host, 1.0f, 8);
            REQUIRE(host.setBytes(curve, bytes.data(), bytes.size()));
            host.scope(s);
        }
        SimControls c = running();
        c.throttle = static_cast<float>(i % 100) / 100.0f;
        host.setControls(c);
        AllocationCounter::countThisThread(true);
        host.process(b.left.data(), b.right.data(), 512);
        AllocationCounter::countThisThread(false);
        host.service();
    }
    if (AllocationCounter::available())
        CHECK(AllocationCounter::count() - before == 0);
    else
        WARN("allocations on the audio thread not counted here (Windows or ThreadSanitizer): that part is skipped");
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    UNSCOPED_INFO("host's own work a block of 512: mean " << t.host.hostMicrosMean << " us, peak " << t.host.hostMicrosPeak
                                                         << " us; load mean " << t.host.loadMean << ", peak " << t.host.loadPeak);
    CHECK(t.host.hostMicrosMean < 20.0);   // card C's budget
    CHECK(t.host.loadMean > 0.0);
    CHECK(t.host.loadPeak >= t.host.loadMean);
    CHECK(t.host.commandsApplied >= 2000);
    WARN("host's own work a block of 512 at 48 kHz: mean " << t.host.hostMicrosMean << " us, peak "
                                                            << t.host.hostMicrosPeak << " us; the stand-in's load mean "
                                                            << t.host.loadMean);
}

TEST_CASE("a made-up audio thread in a tight loop while another thread sets ten thousand fields and tables",
          "[simhost][threads]")
{
    LoadOptions options = offline(48000.0, 256);
    options.worker = true;   // the host's own thread services it, as in the application
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), options, errors));
    const FieldRef idle = ref(host, "spec.engine.idle");
    const FieldRef harmonic = ref(host, "spec.sound.harmonics[1]");
    const FieldRef curve = ref(host, "spec.engine.torqueShape");

    std::atomic<bool> done{false};
    std::atomic<long> audioAllocations{0};
    std::atomic<int> spreads{0};
    std::thread audio([&] {
        Blocks b(256);
        const long before = AllocationCounter::count();
        AllocationCounter::countThisThread(true);
        while (!done.load(std::memory_order_relaxed))
            host.process(b.left.data(), b.right.data(), 256);
        AllocationCounter::countThisThread(false);
        audioAllocations = AllocationCounter::count() - before;
    });
    std::thread reader([&] {
        TelemetryFrame t;
        ScopeFrame s;
        const FieldInfo* spread = host.fields().find("tel.probe.curveSpread");
        while (!done.load(std::memory_order_relaxed))
        {
            if (host.telemetry(t) && t.get(*spread) != 0.0)
                ++spreads;
            host.scope(s);
            std::this_thread::yield();
        }
    });

    int last = 0;
    for (int i = 0; i < 10000; ++i)
    {
        const auto attempt = [&](auto&& write) {
            while (!write())
                std::this_thread::yield();   // a full queue: try again, as a UI does next frame
        };
        switch (i % 4)
        {
            case 0: attempt([&] { return host.set(idle, 50.0 + i % 100); }); break;
            case 1: attempt([&] { return host.set(harmonic, (i % 10) / 10.0); }); break;
            default:
            {
                const auto bytes = curveBytes(host, static_cast<float>(i), 1 + i % 16);
                attempt([&] { return host.setBytes(curve, bytes.data(), bytes.size()); });
                last = i;
                break;
            }
        }
        if (i % 500 == 0)
        {
            SimControls c = running();
            c.throttle = static_cast<float>(i % 7) / 7.0f;
            host.setControls(c);
        }
    }
    // let the audio thread take the rest: until it has applied all ten thousand (the queue holds 16384, so this thread
    // can finish before the audio thread has run a block at all: a loaded runner that schedules it late, and a fixed
    // sleep then stopped it before its first block, with nothing ever published: Windows CI, 9c36dbd1)
    {
        TelemetryFrame t;
        const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(20);
        while (std::chrono::steady_clock::now() < until && !(host.telemetry(t) && t.host.commandsApplied == 10000))
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
    done = true;
    audio.join();
    reader.join();
    if (AllocationCounter::available())
        CHECK(audioAllocations.load() == 0);
    else
        WARN("allocations on the audio thread not counted here (Windows or ThreadSanitizer): that part is skipped");
    CHECK(spreads.load() == 0);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.probe.curveFirst") == static_cast<float>(last));
    CHECK(t.host.commandsApplied == 10000);
}

TEST_CASE("the values a host holds (LoadOptions::hold) are written before every block; a path the program lacks is skipped", "[simhost]")
{
    SimHost host;
    std::string errors;
    LoadOptions load = offline();
    load.hold = {{"spec.engine.redline", 600.0}, {"heat.tCool", 368.0}};   // the stand-in has no heat
    REQUIRE(host.attach(standinSim(), load, errors));
    // a write through the queue is undone by the hold at the next block
    REQUIRE(host.set(ref(host, "spec.engine.redline"), 650.0));
    Blocks b(512);
    host.setControls(running());
    b.play(host, 20);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.redline") == 600.0);
    CHECK(warmEngine().size() == 5);
}

namespace
{
    // One block with the audio thread's allocations counted (where they can be: AllocationCounter::available()), the
    // host serviced after, off the count, as its own thread would.
    long countedBlock(SimHost& host, Blocks& b)
    {
        const long before = AllocationCounter::count();
        AllocationCounter::countThisThread(true);
        host.process(b.left.data(), b.right.data(), static_cast<int>(b.left.size()));
        AllocationCounter::countThisThread(false);
        const long made = AllocationCounter::count() - before;
        host.service();
        return made;
    }

    SimControls keyOn()
    {
        SimControls c;
        c.ignition = 1;
        c.throttle = 0.4f;
        return c;
    }
} // namespace

TEST_CASE("a finite sample beyond full scale is clamped and counted: no fault, the engine runs on", "[simhost][guard]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    host.setControls(running());
    Blocks b(512);
    b.play(host, 100);
    host.setControls(keyOn());
    b.play(host, 20);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    REQUIRE(tel(host, t, "tel.engine.state") == 2);

    const float loud = 5.0f;   // five times the level's range: the stand-in's output some 1.5, finite (setBytes: unclamped)
    REQUIRE(host.setBytes(ref(host, "spec.sound.level"), &loud, sizeof loud));
    long allocations = 0;
    double peak = 0.0;
    for (int i = 0; i < 60; ++i)
    {
        allocations += countedBlock(host, b);
        CHECK(b.finite());
        peak = std::max(peak, b.peak());
    }
    CHECK(peak <= 1.0);
    REQUIRE(host.telemetry(t));
    CHECK(t.host.guardTrips == 0);
    CHECK(t.host.restarts == 0);
    CHECK(t.host.faulted == 0);
    CHECK(t.host.clippedBlocks > 0);
    CHECK(t.host.largestSample > 1.0f);
    CHECK(t.host.largestSample < 16.0f);
    CHECK(tel(host, t, "tel.engine.state") == 2);   // still running
    if (AllocationCounter::available())
        CHECK(allocations == 0);
}

TEST_CASE("after a fault's fresh instance, an ignition left on cranks it back to running", "[simhost][guard]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    host.setControls(running());
    Blocks b(512);
    b.play(host, 100);
    host.setControls(keyOn());   // the key on, not held in start: a person who started it and let go
    b.play(host, 20);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    REQUIRE(tel(host, t, "tel.engine.state") == 2);

    const float nan = std::numeric_limits<float>::quiet_NaN();
    const FieldRef level = ref(host, "spec.sound.level");
    REQUIRE(host.setBytes(level, &nan, sizeof nan));
    long allocations = 0;
    for (int i = 0; i < 5; ++i)
    {
        allocations += countedBlock(host, b);
        CHECK(b.finite());
    }
    REQUIRE(host.telemetry(t));
    CHECK(t.host.guardTrips >= 1);
    CHECK(t.host.faulted == 1);
    CHECK(host.stopReason().find("restarted") != std::string::npos);

    CHECK(host.set(level, 0.3));
    for (int i = 0; i < 300; ++i)
    {
        allocations += countedBlock(host, b);
        CHECK(b.finite());
        std::this_thread::sleep_for(std::chrono::microseconds(1500));   // the restart is rate-limited to 4 a second
    }
    REQUIRE(host.telemetry(t));
    CHECK(t.host.faulted == 0);
    CHECK(t.host.restarts >= 1);
    CHECK(t.host.restarting == 0);
    CHECK(tel(host, t, "tel.engine.state") == 2);   // running again, as the person left it
    CHECK(host.controls().ignition == 1);            // the person's controls untouched
    CHECK(b.peak() > 0.01);
    if (AllocationCounter::available())
        CHECK(allocations == 0);
}

// ---- the restart policy (LoadOptions::faultsToStop; the lead's ruling of 24 Dec, #69) -------------------------------
namespace
{
    constexpr const char* kStopped = "stopped: the engine faulted";

    // plays one block and counts the times the stop's words were newly said
    struct Watch
    {
        SimHost& host;
        Blocks& b;
        int told = 0;
        std::string last;
        void play(int blocks = 1, int sleepMicros = 0)
        {
            for (int i = 0; i < blocks; ++i)
            {
                b.play(host);
                const std::string now = host.stopReason();
                if (now != last && now.rfind(kStopped, 0) == 0)
                    ++told;
                last = now;
                if (sleepMicros > 0)
                    std::this_thread::sleep_for(std::chrono::microseconds(sleepMicros));
            }
        }
    };

    // the driver lets go of the key and turns it to start again: a press
    void pressStart(SimHost& host, Watch& w)
    {
        host.setControls(keyOn());
        w.play();
        host.setControls(running());
    }

    // the stand-in, made to say FLAG_FAULT on a block whose pedal is past 0.95 (a fault a test can make without an edit)
    std::shared_ptr<Sim> faultingStandin()
    {
        Program::Files files = standinFiles();
        std::string& text = files["engine.fm"];
        const std::string was = "tel.engine.flags = cut;";
        const std::size_t at = text.find(was);
        REQUIRE(at != std::string::npos);
        text.replace(at, was.size(), "tel.engine.flags = ctl.throttle > 0.95f ? 4 : cut;");
        std::string error;
        auto sim = Sim::compileFiles(std::move(files), {}, error);
        INFO(error);
        REQUIRE(sim != nullptr);
        return sim;
    }
} // namespace

TEST_CASE("three guard trips in a row stop the engine: told once, silent, no crank; a press of start cranks it again",
          "[simhost][guard][policy]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    host.setControls(running());
    Blocks b(512);
    Watch w{host, b, 0, {}};
    w.play(100);
    REQUIRE(b.peak() > 0.01);

    // a Spec every fresh instance faults on (setBytes is not clamped): each restart trips again
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const FieldRef level = ref(host, "spec.sound.level");
    REQUIRE(host.setBytes(level, &nan, sizeof nan));
    for (int i = 0; i < 600 && !host.faultStopped(); ++i)
        w.play(1, 1500);   // (the restart is rate-limited to 4 a second)
    REQUIRE(host.faultStopped());
    TelemetryFrame t;
    w.play();
    REQUIRE(host.telemetry(t));
    CHECK(t.host.faultStopped == 1);
    CHECK(t.host.faultsInARow == 3);
    CHECK(t.host.guardTrips == 3);
    CHECK(host.stopReason()
          == "stopped: the engine faulted 3 times in a row (a sample not finite, or beyond 16 times full scale): press start");
    const std::uint32_t restarts = t.host.restarts;
    CHECK(restarts == 2);
    // and its frame says so: off and at rest, not the last block's running engine (the Driver, the gauges, the assistant)
    CHECK(tel(host, t, "tel.engine.state") == 0);
    CHECK(tel(host, t, "tel.engine.speed") == 0);
    CHECK(tel(host, t, "tel.engine.torque") == 0);

    // stopped: no fresh instance, no crank, silence, the words said once
    for (int i = 0; i < 200; ++i)
    {
        w.play(1, 1500);
        CHECK(b.peak() == 0.0);
    }
    REQUIRE(host.telemetry(t));
    CHECK(t.host.restarts == restarts);
    CHECK(t.host.guardTrips == 3);
    CHECK(t.host.restarting == 0);
    CHECK(w.told == 1);

    // an edit clears the count and starts nothing
    CHECK(host.set(level, 0.3));
    w.play(50, 1500);
    CHECK(host.faultStopped());
    CHECK(b.peak() == 0.0);
    REQUIRE(host.telemetry(t));
    CHECK(t.host.faultsInARow == 0);

    // the driver's press of start: a fresh instance, cranked, running, the stop's words gone
    pressStart(host, w);
    for (int i = 0; i < 300; ++i)
        w.play(1, 1500);
    CHECK_FALSE(host.faultStopped());
    REQUIRE(host.telemetry(t));
    CHECK(t.host.faultStopped == 0);
    CHECK(t.host.restarts == restarts + 1);
    CHECK(tel(host, t, "tel.engine.state") == 2);
    CHECK(host.stopReason().rfind(kStopped, 0) != 0);
    CHECK(b.peak() > 0.01);

    // and a Spec that faults again stops it again after three, said again (once)
    REQUIRE(host.setBytes(level, &nan, sizeof nan));
    for (int i = 0; i < 600 && !host.faultStopped(); ++i)
        w.play(1, 1500);
    CHECK(host.faultStopped());
    w.play(20, 1500);
    CHECK(w.told == 2);
    CHECK(b.peak() == 0.0);
}

TEST_CASE("offline, faster than real time, three guard trips stop it too: the restart's limit is the audio's clock",
          "[simhost][guard][policy]")
{
    // (VER, 24 Dec: the limit on wall time let an offline run's trips fall more than quietSeconds of samples apart)
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(standinSim(), offline(), errors));
    host.setControls(running());
    Blocks b(512);
    b.play(host, 100);
    const float nan = std::numeric_limits<float>::quiet_NaN();
    const FieldRef level = ref(host, "spec.sound.level");
    REQUIRE(host.setBytes(level, &nan, sizeof nan));
    int blocks = 0;
    for (; blocks < 2000 && !host.faultStopped(); ++blocks)
        b.play(host);   // no sleep: as fast as the machine runs
    CAPTURE(blocks);
    REQUIRE(host.faultStopped());
    CHECK(blocks < 100);   // two restarts a quarter second of audio apart: some 50 blocks of 512
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(t.host.guardTrips == 3);
    CHECK(t.host.restarts == 2);
}

TEST_CASE("FLAG_FAULT counts too: two then 5 s of quiet running is no stop, an edit clears the count, three in a row stop it",
          "[simhost][guard][policy]")
{
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(faultingStandin(), offline(), errors));
    SimControls c = running();
    host.setControls(c);
    Blocks b(512);
    Watch w{host, b, 0, {}};
    w.play(100);
    REQUIRE(b.peak() > 0.01);
    const auto fault = [&] {
        c.throttle = 1.0f;
        host.setControls(c);
        w.play();
        c.throttle = 0.4f;
        host.setControls(c);
        w.play(4);
    };
    const auto inARow = [&] {
        TelemetryFrame t;
        REQUIRE(host.telemetry(t));
        return static_cast<int>(t.host.faultsInARow);
    };

    fault();
    fault();
    CHECK(inARow() == 2);
    w.play(470);   // 5.0 s of running at 48 kHz in blocks of 512
    CHECK(inARow() == 0);
    fault();
    CHECK(inARow() == 1);
    CHECK_FALSE(host.faultStopped());

    const FieldRef level = ref(host, "spec.sound.level");
    fault();
    CHECK(inARow() == 2);
    CHECK(host.set(level, 0.31));   // an edit: from 0
    w.play();
    CHECK(inARow() == 0);
    fault();
    CHECK(inARow() == 1);
    CHECK_FALSE(host.faultStopped());

    fault();
    fault();
    CHECK(host.faultStopped());
    CHECK(inARow() == 3);
    CHECK(host.stopReason()
          == "stopped: the engine faulted 3 times in a row (the simulator put a diverged engine at rest (FLAG_FAULT)): "
             "press start");
    w.play(100);
    CHECK(b.peak() == 0.0);
    TelemetryFrame t;
    REQUIRE(host.telemetry(t));
    CHECK(t.host.restarting == 0);
    CHECK(t.host.restarts == 0);
    CHECK(w.told == 1);

    // faultsToStop 0: never stopped, as before the policy
    SimHost old;
    LoadOptions never = offline();
    never.faultsToStop = 0;
    REQUIRE(old.attach(faultingStandin(), never, errors));
    old.setControls(running());
    Blocks ob(512);
    for (int i = 0; i < 100; ++i)
        ob.play(old);
    SimControls full = running();
    full.throttle = 1.0f;
    old.setControls(full);
    for (int i = 0; i < 10; ++i)
        ob.play(old);
    CHECK_FALSE(old.faultStopped());
}
