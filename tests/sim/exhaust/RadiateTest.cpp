// tests/sim/exhaust/RadiateTest.cpp: the sound out of the open end, the flow's change (sim/exhaust/network.fm solveOpen,
// exhaust.fm's tail), while a size moves. Card G.
#include "Rig.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

using namespace tee;

namespace
{
    // The sharpest corner of the output (the largest |x - 2 x1 + x2|, either channel) from 4 s to 9 s of an idle, the tail's
    // bore stated at `from` from the start and, if typed, written `to` at 4 s
    double cornerAfter(EnginePlayer& p, double from, double to, bool typed, double* tailEnd = nullptr)
    {
        EngineBuild b = test::engineBuild(p, "first");
        b.values["exhaust.tailD"] = {from};
        p.reset();
        applyBuild(p, b);
        p.reset(48000.0, true);
        std::vector<float> l(512), r(512);
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        double last[2][2] = {{0, 0}, {0, 0}}, most = 0.0;
        long n = 0;
        for (int k = 0; k < static_cast<int>(9.0 * 48000.0 / 512.0); ++k)
        {
            const double t = k * 512.0 / 48000.0;
            c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            c.throttle = 0.0f;
            if (typed && k == static_cast<int>(4.0 * 48000.0 / 512.0))
            {
                std::string error;
                REQUIRE(p.setSpec("exhaust.tailD", to, error));
            }
            p.process(l.data(), r.data(), 512);
            for (int i = 0; i < 512; ++i, ++n)
                for (int s = 0; s < 2; ++s)
                {
                    const double x = s == 0 ? l[static_cast<std::size_t>(i)] : r[static_cast<std::size_t>(i)];
                    if (n >= 2 && t >= 4.0)
                        most = std::fmax(most, std::fabs(x - 2.0 * last[s][0] + last[s][1]));
                    last[s][1] = last[s][0];
                    last[s][0] = x;
                }
        }
        if (tailEnd != nullptr)   // (the open end's bore as it runs, tel.exhaust.tailD: the builder's first open end's pipe)
        {
            const int ft = p.telemetryIndex("exhaust.tailD");
            REQUIRE(ft >= 0);
            *tailEnd = p.telemetry(static_cast<std::size_t>(ft));
        }
        return most;
    }

    // The same corner on a build that runs the older exhaust (exhaust.model 0 and boost.model 0 stated: Exhaust::wanted()
    // 0), its engine's bore moved by `by` at 4 s in `writes` writes, one a block of 512 (0: left alone). The layout's
    // pipe and tail bores follow the engine's bore in place (engine.fm, pipeDWant and tailDWant), so the older exhaust's
    // tail glides
    struct Older
    {
        double corner = 0.0;   // the sharpest corner from 4 s
        double energy = 0.0;   // the output's energy from 4 s (both ears)
        double bore = 0.0;     // the engine's bore read back after the drive, and as stated before it
        double bore0 = 0.0;
        double tail0 = 0.0;    // the older tail's bore (tel.exhaust.tailD) just before 4 s, and after the drive
        double tail = 0.0;
        double landed = 0.0;   // (speed) the older tail's bore 0.3 s after its ramp began, as it runs
    };
    // speed: the engine's own ramp of the tail's bore (Engine::fTailD, 2 s) run that many times faster once it runs,
    // played in chunks of 8 samples (a control step: 16 of the engine's own at its 96 kHz, 8 of the host's at 48) with
    // its time advanced (speed - 1) x 8 / 48000 s more each chunk, so the older tail moves faster than the pipes' ramp
    // smooths it, smoothly at the control step; the pipe's own ramp runs on at its pace. 0: as the engine has it. (In
    // chunks of 16 the drive advanced the tail once in two control steps, unevenly, 15 to 1: a sawtooth of its own at
    // 3 kHz that the case read, 3.31 where the even drive reads 1.99; N1, 24 Dec, the lead's ruling of 18:37)
    Older boreCornerOlder(EnginePlayer& p, double by, int writes, int speed = 0)
    {
        EngineBuild b = test::engineBuild(p, "first");
        b.values["exhaust.model"] = {0.0};
        b.values["boost.model"] = {0.0};
        // (a custom engine reads its bore only with a stroke beside it, engine.fm: both stated in every run, the one left
        // alone too, near the build's own 1.98 l at 0.889: 0 is the layout's, and moving off it would rebuild)
        b.values["engine.bore"] = {0.0825};
        b.values["engine.stroke"] = {0.0928};
        p.reset();
        applyBuild(p, b);
        p.reset(48000.0, true);
        const int fm = p.specIndex("exhaust.model"), bm = p.specIndex("boost.model"), fb = p.specIndex("engine.bore");
        REQUIRE(fm >= 0);
        REQUIRE(bm >= 0);
        REQUIRE(fb >= 0);
        REQUIRE(p.spec(static_cast<std::size_t>(fm)) == 0.0);   // the older exhaust: neither model asks for the builder
        REQUIRE(p.spec(static_cast<std::size_t>(bm)) == 0.0);
        const double v0 = p.spec(static_cast<std::size_t>(fb));
        REQUIRE(v0 > 0.0);
        const int ft = p.telemetryIndex("exhaust.tailD");
        REQUIRE(ft >= 0);
        double tail0 = 0.0, landed = 0.0;
        int kRamp = -1;
        std::vector<float> l(512), r(512);
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        double last[2][2] = {{0, 0}, {0, 0}}, most = 0.0;
        long n = 0;
        double energy = 0.0;
        const int k4 = static_cast<int>(4.0 * 48000.0 / 512.0);
        for (int k = 0; k < static_cast<int>(9.0 * 48000.0 / 512.0); ++k)
        {
            const double t = k * 512.0 / 48000.0;
            c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            c.throttle = 0.0f;
            if (k == k4)
                tail0 = p.telemetry(static_cast<std::size_t>(ft));
            if (writes > 0 && k >= k4 && k < k4 + writes)
                p.setSpec(static_cast<std::size_t>(fb), v0 * (1.0 + by * (k - k4 + 1) / writes));
            if (speed > 1 && k > k4)
            {
                for (int i = 0; i < 512; i += 8)
                {
                    // (the dial reaches the pipes on the engine's own schedule: the ramp is sped once it runs)
                    std::string error;
                    double sRamp = 0.0;
                    REQUIRE(p.instance().read(p.schema(), "fTailD.s", sRamp, error));
                    if (sRamp < 2.0)
                    {
                        REQUIRE(p.instance().write(p.schema(), "fTailD.s",
                                                   std::fmin(sRamp + (speed - 1) * 8.0 / 48000.0, 1.999), error));
                        if (kRamp < 0)
                            kRamp = k;
                    }
                    p.process(l.data() + i, r.data() + i, 8);
                }
                if (kRamp >= 0 && landed == 0.0 && k >= kRamp + static_cast<int>(0.3 * 48000.0 / 512.0))
                    landed = p.telemetry(static_cast<std::size_t>(ft));
            }
            else
                p.process(l.data(), r.data(), 512);
            for (int i = 0; i < 512; ++i, ++n)
                for (int s = 0; s < 2; ++s)
                {
                    const double x = s == 0 ? l[static_cast<std::size_t>(i)] : r[static_cast<std::size_t>(i)];
                    if (n >= 2 && t >= 4.0)
                        most = std::fmax(most, std::fabs(x - 2.0 * last[s][0] + last[s][1]));
                    if (t >= 4.0)
                        energy += x * x;
                    last[s][1] = last[s][0];
                    last[s][0] = x;
                }
        }
        return {most, energy, p.spec(static_cast<std::size_t>(fb)), v0, tail0, p.telemetry(static_cast<std::size_t>(ft)), landed};
    }
}

// A tail bore typed while the engine idles glides there, and the pipe's impedance moves with it once in 16 samples: the flow
// out of the same wave stepped, and its change, which is the sound, was a spike each time (IE-X, 22 Dec: 23 and 28 times the
// listening case's limit on first.json and the twin-turbo V8). Now the last flow is read again at the new impedance while the
// area moves, and at rest nothing of it is taken (306 of 306 shipped builds' samples the same to the bit, G's page). Measured
// 23 Dec on this case: before, the corner after the typing 23.2 times the engine's own; with it, 3.0 (IE-X's control, the
// impedance moved every sample: 5.9). The bound is that control's
TEST_CASE("a tail bore typed while idling is not heard as a tick", "[exhaust][engine][radiate][part-2]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    double tailAlone = 0.0, tailTyped = 0.0;
    const double alone = cornerAfter(*p, 0.045, 0.045, false, &tailAlone);
    const double typed = cornerAfter(*p, 0.045, 0.060, true, &tailTyped);
    std::printf("first.json, the tail's bore as it runs (tel.exhaust.tailD): left alone %.5f m, typed %.5f m\n", tailAlone, tailTyped);
    // (the bore read back as it ran, VER-F: under the builder the field was read by no case)
    REQUIRE(std::fabs(tailAlone - 0.045) <= 1.0e-4);
    REQUIRE(std::fabs(tailTyped - 0.060) <= 1.0e-4);
    std::printf("first.json, the tail's bore typed 45 to 60 mm at 4 s: the sharpest corner after it %.6f, left alone %.6f (%.2f times)\n",
                typed, alone, typed / alone);
    CHECK(alone > 0.0);
    CHECK(typed < 6.0 * alone);
}

// The older exhaust (exhaust.fm's tail: the same reading again as XNet::solveOpen's) on a build that runs it. 192 of the
// 306 shipped files state neither exhaust.model nor boost.model, but a non-custom build has no bore to move in place
// (engine.bore is read only with engine.custom and a stroke), and the custom V8 among them idles some 2000 times rougher
// than first, which buries the end's tick. So the build is made for it: first.json with both models stated 0, its custom
// bore and stroke stated, the bore +12 % at 4 s. Measured 23 Dec, the corner over the engine's own: on 0b92f624 dragged
// over 1 s 2.85 with this half and 31.0 without it, typed in one write 6.28 and 66.5; on the third window's tip
// (07ed2611, sim 5a71fa80) dragged 2.28 and 24.0 (VER-F: 1.40 to 2.70 over 24 starts), typed 5.31 and 58.6 (2.44
// to 5.73; with the tail's glide frozen 4.89: what is left on the typed drive is not the tail's).
// The bound, stated before the run: under 6 times, the builder case's. The DRAGGED drive is judged by it. The TYPED drive
// is printed, not judged (the lead's ruling, 23 Dec): it read 6.28 against that 6 on the first tree, and it meets it as
// a check with the junction's patch, which takes the pipe before the tail (an engine bore glides lay.pipeD with
// lay.tailD, and that pipe's impedance steps once in 16 samples too)
TEST_CASE("an engine bore dragged on the older exhaust stays under six times the engine's own corner at its open end",
          "[exhaust][engine][radiate][part-2]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    const Older alone = boreCornerOlder(*p, 0.0, 0);
    const Older dragged = boreCornerOlder(*p, 0.12, static_cast<int>(48000.0 / 512.0));
    const Older typed = boreCornerOlder(*p, 0.12, 1);
    std::printf("first.json on the older exhaust, the engine's bore %.4f to %.4f m at 4 s: the sharpest corner after it dragged "
                "over 1 s %.6f (%.2f times the engine's own); typed %.6f (%.2f times: printed, not judged); left alone %.6f; "
                "the energy from 4 s dragged %.2f, left alone %.2f; the older tail %.5f to %.5f m (%.4f times) dragged, "
                "%.5f to %.5f m (%.4f times) typed\n",
                dragged.bore0, dragged.bore, dragged.corner, dragged.corner / alone.corner, typed.corner,
                typed.corner / alone.corner, alone.corner, dragged.energy, alone.energy, dragged.tail0, dragged.tail,
                dragged.tail / dragged.tail0, typed.tail0, typed.tail, typed.tail / typed.tail0);
    // (VER-F's breaks, 23 Dec: the case must hold that something happened. The bore read back at its new size; the
    // older tail's own bore read back (tel.exhaust.tailD) at what the new size owes it, (1.12^2)^0.45 times, the pipes
    // following the engine's swept volume as its 0.45th power (engine.fm, sizesInPlace); the dragged sound not the
    // engine left alone)
    REQUIRE(std::fabs(dragged.bore - 1.12 * dragged.bore0) <= 1.0e-6 * dragged.bore0);
    REQUIRE(std::fabs(typed.bore - 1.12 * typed.bore0) <= 1.0e-6 * typed.bore0);
    const double owed = std::pow(1.12 * 1.12, 0.45);
    REQUIRE(dragged.tail0 > 0.0);
    REQUIRE(std::fabs(dragged.tail / dragged.tail0 - owed) <= 0.005 * owed);
    REQUIRE(std::fabs(typed.tail / typed.tail0 - owed) <= 0.005 * owed);
    REQUIRE(alone.tail == alone.tail0);
    CHECK(std::fabs(dragged.energy - alone.energy) > 0.01 * alone.energy);
    CHECK(alone.corner > 0.0);
    CHECK(dragged.corner < 6.0 * alone.corner);
}

// The older exhaust's half of the open end's mend, held by itself (IE-1's measures and VER-E's breaks, 24 Dec: with N1's
// pipes' ramp in, the case above reads 1.92 against its 6 with that half taken out; only with the ramp cut too 21.10).
// Here the older tail's own ramp runs 8 times faster (some 0.25 s; boreCornerOlder's speed, the factor stated before
// the run), faster than the pipes' ramp smooths, the pipe's ramp at its pace: only exhaust.fm's read-again at the new
// impedance stands between the tail's moving impedance and a tick. (Landed in one control step it reads 1454 times
// with the half and 5158 without: another source, the older exhaust's junction before the tail, until its mend.)
// The bound, stated before the run (24 Dec 04:59Z): under 6 times the engine's own corner, the builder case's
TEST_CASE("an engine bore typed on the older exhaust, its tail moved 8 times faster than the ramp, is not heard as a tick",
          "[exhaust][engine][radiate][part-2]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    const Older alone = boreCornerOlder(*p, 0.0, 0);
    const Older fast = boreCornerOlder(*p, 0.12, 1, 8);
    const double owed = std::pow(1.12 * 1.12, 0.45);
    std::printf("first.json on the older exhaust, the engine's bore +12 %% typed at 4 s, the tail's ramp 8 times faster: the "
                "older tail %.5f to %.5f m 0.3 s into its ramp (%.4f of what it owes), %.5f at the end; the sharpest corner "
                "after it %.6f, %.2f times the engine's own (%.6f)\n",
                fast.tail0, fast.landed, fast.landed / (owed * fast.tail0), fast.tail, fast.corner, fast.corner / alone.corner,
                alone.corner);
    // (it moved as fast as asked: 0.3 s into its ramp, past the sped ramp's 0.25 s, the tail stands where it ends; and it
    // ends at what the new size owes it, to the case above's 0.5 %)
    REQUIRE(fast.tail0 > 0.0);
    REQUIRE(std::fabs(fast.landed - fast.tail) <= 1.0e-4 * fast.tail);
    REQUIRE(std::fabs(fast.tail / fast.tail0 - owed) <= 0.005 * owed);
    CHECK(alone.corner > 0.0);
    CHECK(fast.corner < 6.0 * alone.corner);
}
