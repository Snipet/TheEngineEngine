// NotANumberTest.cpp: a value that is not a number, planted in each of the listener's stores in turn while the engine
// idles, at the host rates people have. Engine::process silences the call it reaches and tells the fault; the listener
// (Listen::resetPaths) then empties everything it keeps. Before this the resampler's clamp made such a value full scale
// at 44.1, 48 and 88.2 kHz, for good, with no fault told; at 96 kHz the hall kept it and every call after was a fault.
#include "sim/core/Engine.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

using tee::EnginePlayer;
using tee::test::core::Bench;

namespace
{
    // One of the listener's stores: a field; or, when `at` is not empty, the buffer the field points to, at the place
    // the field `at` holds, `back` places before it (and again `twice` places on, for a ring kept twice)
    struct Store
    {
        const char* path;
        const char* at;
        int back;
        int twice;
        double value = std::nan("");
    };

    void plant(Bench& b, const Store& s)
    {
        if (s.at[0] == '\0')
        {
            b.write(s.path, s.value);
            return;
        }
        tee::Schema::Handle h;
        std::string error;
        const bool found = b.player().schema().find(s.path, h, error);
        INFO(error);
        REQUIRE(found);
        REQUIRE(h.scalar() == tee::Scalar::Pointer);
        float* buffer = nullptr;
        std::memcpy(&buffer, static_cast<const char*>(b.player().instance().data()) + h.offset, sizeof buffer);
        REQUIRE(buffer != nullptr);
        const int i = std::max(int(b.field(s.at)) - s.back, 0);
        buffer[i] = float(s.value);
        buffer[i + s.twice] = float(s.value);
    }

    void eachStore(double rate, int model, const std::vector<Store>& stores, bool driver = false)
    {
        Bench b("first");
        EnginePlayer& p = b.player();
        p.reset(rate);
        tee::EngineBuild build;
        std::string error;
        std::string warnings;
        REQUIRE(tee::loadBuild(p, std::string(TEE_SOURCE_DIR) + "/content/builds/first.json", build, error, warnings));
        tee::applyBuild(p, build);
        REQUIRE(p.setSpec("sound.model", double(model), error));
        if (driver)
            REQUIRE(p.setSpec("sound.camera", 4.0, error));
        if (driver)
            REQUIRE(p.setSpec("sound.view", 4.0, error));

        const int n = 480;
        std::vector<float> l(n);
        std::vector<float> r(n);
        bool finite = true;
        // `seconds` of calls: the largest sample
        const auto run = [&](double seconds)
        {
            double peak = 0.0;
            for (int c = 0; c < int(seconds * rate / n + 0.5); ++c)
            {
                p.process(l.data(), r.data(), n);
                for (int i = 0; i < n; ++i)
                {
                    finite = finite && std::isfinite(l[i]) && std::isfinite(r[i]);
                    peak = std::max({peak, double(std::fabs(l[i])), double(std::fabs(r[i]))});
                }
            }
            return peak;
        };
        const auto start = [&]
        {
            p.controls().ignition = EnginePlayer::kIgnitionStart;
            run(0.7);
            p.controls().ignition = EnginePlayer::kIgnitionOn;
            return run(0.3);
        };
        double idle = start();
        REQUIRE(idle > 0.001);
        for (const Store& s : stores)
        {
            INFO(s.path << ", model " << model << ", the host at " << rate << " Hz, idling at " << idle);
            const double before = b.field("faults");
            plant(b, s);
            double loudest = 0.0;
            int told = -1;
            for (int c = 0; c < int(0.4 * rate / n) && told < 0; ++c)
            {
                loudest = std::max(loudest, run(double(n) / rate));
                if (b.field("faultNow") != 0.0)
                    told = c;
            }
            CHECK(told >= 0);                       // the fault told, within 0.4 s,
            CHECK(loudest < 3.0 * idle);            // nothing louder than the idle on the way to it,
            const double last = std::max(std::fabs(*std::max_element(l.begin(), l.end())),
                                         std::fabs(*std::min_element(l.begin(), l.end())));
            CHECK(last == 0.0);                     // silence in the call that tells it,
            // and in the next 0.09 s (the engine, put at rest with cold air in hot cylinders, breathes out once: up to
            // 0.6 of full scale in the Reference listener, were it heard), then nothing left sounding,
            CHECK(run(0.09) == 0.0);
            CHECK(run(0.41) < 0.25 * idle);
            CHECK(b.field("faultNow") == 0.0);
            const double again = start();
            CHECK(again > 0.3 * idle);              // and the key starts it again, as loud as it was
            CHECK(again < 3.0 * idle);
            CHECK(b.field("faults") - before == 1.0);
            CHECK(finite);
            if (s.at[0] == '\0')
                CHECK(std::isfinite(b.field(s.path)));
            idle = again;
        }
    }

    // Places (model 1): the scene's line and one of its filters, the place's reflections, the hall's lines and its
    // damping, the levels, the limiter's look-ahead
    std::vector<Store> places()
    {
        return {{"listen.sc.buf", "listen.sc.w", 1, 0},
                {"listen.sc.vw[0].f[0].s", "", 0, 0},
                {"listen.plc.hL", "listen.plc.w", 0, 0},
                {"listen.plc.level", "", 0, 0},
                {"listen.hall.buf", "listen.hall.at[0]", 1, 0},
                {"listen.hall.lpS[3]", "", 0, 0},
                {"listen.hall.ph[2]", "", 0, 0},
                {"listen.env", "", 0, 0},
                {"listen.autoP", "", 0, 0},
                {"listen.autoQ", "", 0, 0},
                {"listen.boomG", "", 0, 0},
                {"listen.sc.vw[0].g[29]", "", 0, 0},
                {"listen.sc.sz[0]", "", 0, 0},
                {"listen.laL", "listen.laW", 0, 0, std::numeric_limits<double>::infinity()},
                {"listen.sc.rS", "", 0, 0},
                {"listen.outS", "", 0, 0},
                {"listen.camStage", "", 0, 0},
                {"listen.laL", "listen.laW", 0, 0}};
    }

    // the resampler's own state, which only a host not at 96 kHz has: the newest sample
    const Store kResampler = {"listen.rsL", "listen.rsW", 1, 256};

    std::vector<Store> resampledPlaces()
    {
        std::vector<Store> s = places();
        s.push_back(kResampler);
        s.push_back({"listen.rsFrac", "", 0, 0, std::numeric_limits<double>::infinity()});   // (it hung the call)
        return s;
    }
}

TEST_CASE("a value that is not a number in any of the listener's stores: silence, told once, 44.1 kHz", "[listen][engine][sim]")
{
    eachStore(44100.0, 1, resampledPlaces());
}

TEST_CASE("a value that is not a number in any of the listener's stores: silence, told once, 48 kHz", "[listen][engine][sim]")
{
    eachStore(48000.0, 1, resampledPlaces());
}

TEST_CASE("a value that is not a number in any of the listener's stores: silence, told once, 88.2 kHz", "[listen][engine][sim]")
{
    eachStore(88200.0, 1, resampledPlaces());
}

TEST_CASE("a value that is not a number in any of the listener's stores: silence, told once, 96 kHz", "[listen][engine][sim]")
{
    eachStore(96000.0, 1, places());
}

TEST_CASE("a value that is not a number in the Reference listener's stores: silence, told once, 48 and 96 kHz", "[listen][engine][sim]")
{
    std::vector<Store> s = {{"listen.lnBuf", "listen.lnW", 1, 2048},
                            {"listen.dirSh[0].s", "", 0, 0},
                            {"listen.airLp[0].s", "", 0, 0},
                            {"listen.gdS", "", 0, 0},
                            {"listen.lnD[0]", "", 0, 0},
                            {"listen.env", "", 0, 0},
                            {"listen.hall.buf", "listen.hall.at[0]", 1, 0},
                            {"listen.lim", "", 0, 0}};
    eachStore(96000.0, 0, s);
    s.push_back(kResampler);
    eachStore(48000.0, 0, s);
}

TEST_CASE("a source that is not a number is left out of the sound, and the host told how often", "[listen][engine][sim]")
{
    Bench b("first");
    b.start(0.3);
    CHECK(b.tel("sound.dropped") == 0.0);
    b.write("exh.shellHp[0].s", std::nan(""));
    b.play(0.2);
    CHECK(b.tel("sound.dropped") > 0.0);
    bool finite = true;
    for (float s : b.left())
        finite = finite && std::isfinite(s);
    CHECK(finite);
}

TEST_CASE("a value that is not a number in the cabin's stores, heard from the driver's seat: silence, told once", "[listen][engine][sim]")
{
    eachStore(48000.0, 1, {{"listen.boom.mode[0].z1", "", 0, 0},
                           {"listen.boom.cabLp.s", "", 0, 0},
                           {"listen.boomG", "", 0, 0},
                           {"listen.sc.floorF[0].z1", "", 0, 0},
                           {"listen.sc.wallF[0].s", "", 0, 0}}, true);
    eachStore(48000.0, 0, {{"listen.cabMode[0].z1", "", 0, 0}, {"listen.cabLp.s", "", 0, 0}, {"listen.cabEx[0].z1", "", 0, 0}, {"listen.cabIn.z1", "", 0, 0}}, true);
}
