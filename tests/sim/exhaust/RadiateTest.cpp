// tests/sim/exhaust/RadiateTest.cpp: the sound out of the open end, the flow's change (sim/exhaust/network.fm solveOpen,
// exhaust.fm's tail), while a size moves. Card G.
#include "Rig.h"
#include "tee/Warm.h"
#include "sim/Twin.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <functional>
#include <set>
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
    // 0), its engine's bore moved by `by` at `at` s (4 unless said) in `writes` writes, one a block of 512 (0: left alone). The layout's
    // pipe and tail bores follow the engine's bore in place (engine.fm, pipeDWant and tailDWant), so the older exhaust's
    // tail glides
    struct Older
    {
        double corner = 0.0;   // the sharpest corner from the moment (4 s unless said)
        double energy = 0.0;   // the output's energy from the moment (both ears)
        double bore = 0.0;     // the engine's bore read back after the drive, and as stated before it
        double bore0 = 0.0;
        double tail0 = 0.0;    // the older tail's bore (tel.exhaust.tailD) just before 4 s, and after the drive
        double tail = 0.0;
        double landed = 0.0;   // (speed) the older tail's bore 0.3 s after its ramp began, as it runs
    };
    // The engine's own ramp length for the sizes in place on the older exhaust (Engine::pipesGlide's, by the law),
    // read from its behaviour:
    // a bore written on a running first.json, and Ramp::s, seconds along the ramp, watched each control step until it lands
    // (it stops one control step short of the length, then lands). A control step is 16 of the engine's samples at its
    // 96 kHz, so 8 of the host's at 48 kHz
    double rampLength(EnginePlayer& p)
    {
        EngineBuild b = test::engineBuild(p, "first");
        b.values["exhaust.model"] = {0.0};
        b.values["boost.model"] = {0.0};
        b.values["engine.bore"] = {0.0825};
        b.values["engine.stroke"] = {0.0928};
        p.reset();
        applyBuild(p, b);
        p.reset(48000.0, true);
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        c.throttle = 0.0f;   // (closed: the shared player's controls hold what an earlier case left; G, 16:10Z)
        std::vector<float> l(8), r(8);
        for (int k = 0; k < static_cast<int>(2.0 * 48000.0 / 8.0); ++k)
        {
            c.ignition = k < 6000 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            p.process(l.data(), r.data(), 8);
        }
        const int fb = p.specIndex("engine.bore");
        p.setSpec(static_cast<std::size_t>(fb), 1.12 * p.spec(static_cast<std::size_t>(fb)));
        double most = -1.0;
        for (int k = 0; k < static_cast<int>(10.0 * 48000.0 / 8.0); ++k)
        {
            p.process(l.data(), r.data(), 8);
            std::string error;
            double s = 0.0;
            REQUIRE(p.instance().read(p.schema(), "fPipeD.s", s, error));
            if (s < 1.0e29)
                most = std::fmax(most, s);
            else if (most >= 0.0)
                break;
        }
        REQUIRE(most > 0.0);
        return most + 8.0 / 48000.0;
    }

    // speed: the older tail's ramp run that many times faster than the pipes', the pipes held to the 2 s the case was
    // measured at (G, 24 Dec), each driven as a share of the engine's own ramp length (rampLength(), measured in a
    // pre-run: no constant restated), played in chunks of 8 host samples (a control step). 0: as the engine has it.
    // at: the write's time (4 s unless said). warm: the engine held at its working temperatures from the start
    // (warmEngine(), as the application starts), each block. older false: first's own exhaust, the newer (the builder).
    // writes below 0: the wheel (VER-F's drive), -writes equal notches of the whole change, 10 a second, from at.
    // start: the bore the engine starts at, as a share of first's own (the engine it becomes: 1 + by, left alone)
    // (seed: the noise's stream, written after the reset and before the first block, 0 the shipped one: HEAT's recipe,
    // heat-seeds.md)
    Older boreCornerOlder(EnginePlayer& p, double by, int writes, int speed = 0, double at = 4.0, bool warm = false,
                          bool older = true, double start = 1.0, int seed = 0, bool played = false)
    {
        const double len = speed > 1 ? rampLength(p) : 0.0;
        EngineBuild b = test::engineBuild(p, "first");
        if (older)
        {
            b.values["exhaust.model"] = {0.0};
            b.values["boost.model"] = {0.0};
        }
        // (a custom engine reads its bore only with a stroke beside it, engine.fm: both stated in every run, the one left
        // alone too, near the build's own 1.98 l at 0.889: 0 is the layout's, and moving off it would rebuild)
        b.values["engine.bore"] = {0.0825 * start};
        b.values["engine.stroke"] = {0.0928};
        if (played)
        {
            // (played: the application's engine, as a file opens: reset(rate) then its build; a seed is written after
            // the first block, the same engine at another moment, and the warm values once, at the open: FREE heat)
            p.reset(48000.0);
            applyBuild(p, b);
        }
        else
        {
            p.reset();
            applyBuild(p, b);
            p.reset(48000.0, true);
            if (seed != 0)
            {
                std::string se;
                REQUIRE(p.instance().write(p.schema(), "noise.rs", double(seed), se));
            }
        }
        const int fm = p.specIndex("exhaust.model"), bm = p.specIndex("boost.model"), fb = p.specIndex("engine.bore");
        REQUIRE(fm >= 0);
        REQUIRE(bm >= 0);
        REQUIRE(fb >= 0);
        if (older)
        {
            REQUIRE(p.spec(static_cast<std::size_t>(fm)) == 0.0);   // the older exhaust: neither model asks for the builder
            REQUIRE(p.spec(static_cast<std::size_t>(bm)) == 0.0);
        }
        const double v0 = p.spec(static_cast<std::size_t>(fb));
        REQUIRE(v0 > 0.0);
        const int ft = p.telemetryIndex("exhaust.tailD");
        REQUIRE(ft >= 0);
        double tail0 = 0.0, landed = 0.0;
        int kRamp = -1;
        double tRamp = 0.0;   // (speed) the time along the ramps as driven
        std::vector<float> l(512), r(512);
        EnginePlayer::Controls& c = p.controls();
        c.mode = EnginePlayer::kModeBench;
        double last[2][2] = {{0, 0}, {0, 0}}, most = 0.0;
        long n = 0;
        double energy = 0.0;
        const int k4 = static_cast<int>(std::lround(at * 48000.0 / 512.0));   // (the block the moment falls on)
        // (5 s from the moment, and never less than to 9 s: the 2 s cap's ramp and its corner after it heard whole)
        const int kEnd = static_cast<int>(std::lround(std::fmax(9.0, at + 5.0) * 48000.0 / 512.0));
        for (int k = 0; k < kEnd; ++k)
        {
            const double t = k * 512.0 / 48000.0;
            c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
            c.throttle = 0.0f;
            if (played && seed != 0 && k == 1)
            {
                std::string se;
                REQUIRE(p.instance().write(p.schema(), "noise.rs", double(seed), se));
            }
            if (warm && (!played || k == 0))
            {
                std::string we;
                for (const tee::HeldValue& h : tee::warmEngine())
                    REQUIRE(p.instance().write(p.schema(), h.path, h.value, we));
            }
            if (k == k4)
                tail0 = p.telemetry(static_cast<std::size_t>(ft));
            if (writes > 0 && k >= k4 && k < k4 + writes)
                p.setSpec(static_cast<std::size_t>(fb), v0 * (1.0 + by * (k - k4 + 1) / writes));
            for (int j = 0; j < -writes; ++j)   // (the wheel: notch j at the first block at or after at + 0.1 j)
                if (k == (j == 0 ? k4 : static_cast<int>(std::ceil((at + 0.1 * j) * 48000.0 / 512.0))))
                    p.setSpec(static_cast<std::size_t>(fb), v0 * (1.0 + by * (j + 1) / -writes));
            if (speed > 1 && k > k4)
            {
                for (int i = 0; i < 512; i += 8)
                {
                    // (the dial reaches the pipes on the engine's own schedule; once the ramps run, each is set where
                    // its own drive has it this step: the pipes at t / 2 s of the length, the tail at t speed / 2 s. One
                    // write a control step, 8 host samples: written once in two steps, the step between fell where the
                    // ramp's own length put it, and the case read the ramp's length, 2.12 at 0.25 s against 3.31 at 2 s:
                    // N1, 24 Dec, the lead's ruling of 18:07)
                    std::string error;
                    double sPipe = 0.0, sTail = 0.0;
                    REQUIRE(p.instance().read(p.schema(), "fPipeD.s", sPipe, error));
                    REQUIRE(p.instance().read(p.schema(), "fTailD.s", sTail, error));
                    const double d16 = 8.0 / 48000.0;   // (one control step)
                    if (sTail < 1.0e29 && kRamp < 0)
                    {
                        // (first seen running: its own s is the time since it began, so the drive goes on from there)
                        kRamp = k;
                        tRamp = sPipe < 1.0e29 ? sPipe : sTail;
                    }
                    if (kRamp >= 0)
                    {
                        const double t0 = tRamp + d16;
                        tRamp = t0;
                        if (sPipe < 1.0e29 && t0 / 2.0 * len < len - d16)
                            REQUIRE(p.instance().write(p.schema(), "fPipeD.s", std::fmax(t0 / 2.0 * len - d16, 0.0), error));
                        if (sTail < 1.0e29 && t0 * speed / 2.0 * len < len - d16)
                            REQUIRE(p.instance().write(p.schema(), "fTailD.s", std::fmax(t0 * speed / 2.0 * len - d16, 0.0), error));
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
                    if (n >= 2 && t >= at)
                        most = std::fmax(most, std::fabs(x - 2.0 * last[s][0] + last[s][1]));
                    if (t >= at)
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
// Here the older tail's own ramp runs 8 times faster than the pipes' (the pipes held to the 2 s it was measured at, the
// tail over 0.25 s, each as a share of the engine's own ramp length read in a pre-run, so the drive is the same whatever
// the pipes' ramp's law gives: N1, 24 Dec, the lead's ruling of 13:31; boreCornerOlder's speed, the factor stated before the run): only exhaust.fm's read-again at the new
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

// The pipes' ramps bounded in rate (engine.fm: pipesGlide, kPipesLeast and kPipesRate, the older exhaust's,
// kPipesLongest; the lead's rulings of 24 Dec 17:13, 18:00, 18:38 and 18:45, docs/handoffs/n1-pipes-ramp.md sections 5
// to 12): the sound's reason for the numbers, row by row. A bore moved on a warm engine (as the application starts):
// typed in one write, dragged over 1 s (a write each block of 512), or by the wheel (VER-F's: 8 notches of the whole
// change, 10 a second). Each reading is the sharpest corner after the change over the louder of the engine left alone
// and the engine it becomes (first.json started at the new bore), at twenty renders: THE APPLICATION's ENGINE (the
// fresh-open order, reset(rate) then its build, no seed) and four draws of the noise written after its first block (the
// same engine at four other moments), each at four moments of the idle cycle, FREE heat (the warm values written once,
// at the open; heat-seeds.md, the lead's ruling of 30 Dec 22:26: five seeds written before the first block were five
// other engines) (VER-F: twenty moments of one run are worth some two draws, a whole run sitting high or low; the
// lead's ruling of 30 Dec 14:07). The row is held by the third worst of its twenty: within 1.5 times the tip's own
// constant 2 s's third worst on the same row (the same drive, the same size, the same seeds and moments); and by its
// worst, a looser second line, within twice the tip's own worst (VER-F's statistic, ver-f.md section 64, the lead's
// ruling of 30 Dec 12:00: over its forty blocks the third worst has room over its own scatter where the worst had none,
// and still fails four times the pace on every row; the median lets that pass on two). The 1.5 stated 24 Dec before the
// law's rows were read; the tip's column measured again 30 Dec 22:4xZ in this form on the tree the law lands on (the
// window's 23, sim 42261eba), at these twenty moments on distinct blocks, before the law's column there was read. Rows
// that cannot tell the law from the law twice as fast (said on the page) are held by the geometry's case below.
// THE ROWS RANK; THEY DO NOT CHOOSE: the newer's 0.25 s and 0.65 a second were chosen by VER-G's high band (the lead's
// ruling of 30 Dec 20:55), which hears what these do not (a least of 0.125 s by the wheel at +70 % fails the band by
// 5.1 dB and reads 1.22 here on the played engine, under its bound). EACH NEWER ROW's OWN BREAK, the least made a
// quarter, an eighth and a sixteenth of 0.25 s (0.06, 0.03, 0.015 s, the rate unbounded), these twenty, 30 Dec on the
// 23: row 1 1.20 / 1.89 / 3.37 (red from an eighth); row 2 1.15 / 1.30 / 1.96 (red at a sixteenth); row 3 1.15 / 1.40 /
// 2.16 (a sixteenth); row 4 2.23 / 4.27 / 7.90 (red from a quarter); row 5 1.36 / 2.34 / 4.21 (an eighth); row 6 1.53 /
// 2.72 / 4.71 (an eighth; at a quarter 1.53 for its bound 1.64); the train 2.45 / 5.30 / 10.68 (red from a quarter). So
// row 4 and the train hold "not a quarter", rows 1, 4, 5 and 6 and the train "not an eighth", all seven "not a
// sixteenth"; no more is claimed. The older rows' breaks are not measured here (the older's rate, separately)
namespace
{
    struct SoundRow
    {
        bool older;
        double by;
        int writes;        // 1 typed, 94 dragged, -8 by the wheel
        double tipThird;   // the tip's own 2 s on this row: the third worst of its twenty moments
        double tipWorst;   // and its worst
    };
    const SoundRow kSoundRows[] = {
        {false, 0.12, 1, 1.087, 1.148}, {false, 0.12, 94, 1.111, 1.181}, {false, 0.12, -8, 1.103, 1.162},
        {false, 0.30, 1, 1.165, 1.294}, {false, 0.30, 94, 1.079, 1.235}, {false, 0.30, -8, 1.092, 1.109},
        {true, 0.06, 1, 1.113, 1.123},
        {true, 0.12, 1, 1.096, 1.177}, {true, 0.12, 94, 1.092, 1.167}, {true, 0.12, -8, 1.083, 1.127},
        {true, 0.30, 1, 1.532, 1.711}, {true, 0.30, 94, 1.334, 1.374}, {true, 0.30, -8, 1.312, 1.324},
    };
    // The train (the lead's ruling of 30 Dec 19:31): +70 % by the wheel, 8 notches 10 a second, a drive none of the rows
    // above is, where VER-G's band heard a least of 0.125 s (+5.1 dB, 14 of 40 blocks over its line). The tip's own
    // measured 30 Dec 22:4xZ on the 23 (sim 42261eba), the application's engine and four moments, before the law's
    // column was read
    const SoundRow kTrainRow = {false, 0.70, -8, 0.999, 1.048};

    // One row: twenty renders, the application's engine and four moments (the same in the tip's column and the
    // law's): the third worst within 1.5 times the tip's own third worst, and the worst within twice the tip's own
    // worst (the second line); returns the third worst
    double lawThird(EnginePlayer& p, const SoundRow& row)
    {
        std::vector<double> ratio;
        std::vector<double> seedWorst;
        for (int k = 1; k <= 5; ++k)
        {
            const int seed = k == 1 ? 0 : 1 + 1000003 * (k - 1);   // (k 1 the application's engine; 2 to 5 its moments)
            std::set<int> blocks;
            double w = 0.0;
            for (int i = 0; i < 4; ++i)
            {
                // (moment i at block 375 + 16 i: 4.0 s on, sixteen blocks of 512 apart, a turn-pair at 750 rpm being
                // fifteen; each on its own block: 5.3 ms apart, twenty moments once fell on ten, VER-F)
                const double at = (375.0 + 16.0 * i) * 512.0 / 48000.0;
                REQUIRE(blocks.insert(static_cast<int>(std::lround(at * 48000.0 / 512.0))).second);
                const Older alone = boreCornerOlder(p, row.by, 0, 0, at, true, row.older, 1.0, seed, true);
                const Older becomes = boreCornerOlder(p, row.by, 0, 0, at, true, row.older, 1.0 + row.by, seed, true);
                const Older moved = boreCornerOlder(p, row.by, row.writes, 0, at, true, row.older, 1.0, seed, true);
                REQUIRE(std::fabs(moved.bore - (1.0 + row.by) * moved.bore0) <= 1.0e-6 * moved.bore0);
                const double den = std::fmax(alone.corner, becomes.corner);
                REQUIRE(den > 0.0);
                ratio.push_back(moved.corner / den);
                w = std::fmax(w, moved.corner / den);
            }
            seedWorst.push_back(w);
        }
        std::vector<double> sorted = ratio;
        std::sort(sorted.begin(), sorted.end(), std::greater<double>());
        const double third = sorted[2], worst = sorted[0];
        std::printf("first.json warm on the %s exhaust, the bore %+.0f %% (%s), twenty renders (the application's engine and four moments) of an idle cycle, the sharpest corner "
                    "over the louder of the engine left alone and the engine it becomes: the third worst %.3f (the bound %.3f, "
                    "1.5 times the tip's own %.3f), the worst %.3f (the line %.3f, twice the tip's own %.3f); the twenty:",
                    row.older ? "older" : "newer", 100.0 * row.by,
                    row.writes == 1 ? "typed" : (row.writes > 0 ? "dragged" : "by the wheel"), third, 1.5 * row.tipThird,
                    row.tipThird, worst, 2.0 * row.tipWorst, row.tipWorst);
        for (const double r : ratio)
            std::printf(" %.3f", r);
        std::printf("; each seed's worst of four:");
        for (const double w : seedWorst)
            std::printf(" %.3f", w);
        std::printf("\n");
        INFO((row.older ? "older" : "newer") << " " << 100.0 * row.by << " %, " << row.writes << " writes: the third worst "
                                             << third << ", the worst " << worst);
        CHECK(third < 1.5 * row.tipThird);
        CHECK(worst < 2.0 * row.tipWorst);
        return third;
    }
}

// Every row at twenty moments, sixteen blocks of 512 (0.17 s) apart from 4.0 s, 3.4 s in all: a worst needs them (a few
// moments of the turn tick; eight found +6 % at 0.5 s as 1.31 where thirty-six found 2.30: VER-F, the lead's rule of
// 18:59). Each on its own block: a write lands on a block, and 5.3 ms apart the twenty fell on ten (VER-F, 30 Dec). Too
// long for the default tier (some 50 minutes), so the nightly's; the default tier holds the law by its geometry (the
// arrival case below)
#define RADIATE_SOUND_ROW(i)                                                                                                        TEST_CASE("nightly: a bore moved on a warm engine is not heard as a tick, row " #i " of 13",                                        "[exhaust][engine][radiate][nightly]")                                                                        {                                                                                                                            static EnginePlayer* p = test::enginePlayer(48000.0).release();                                                          lawThird(*p, kSoundRows[i - 1]);                                                                                 }
RADIATE_SOUND_ROW(1)
RADIATE_SOUND_ROW(2)
RADIATE_SOUND_ROW(3)
RADIATE_SOUND_ROW(4)
RADIATE_SOUND_ROW(5)
RADIATE_SOUND_ROW(6)
RADIATE_SOUND_ROW(7)
RADIATE_SOUND_ROW(8)
RADIATE_SOUND_ROW(9)
RADIATE_SOUND_ROW(10)
RADIATE_SOUND_ROW(11)
RADIATE_SOUND_ROW(12)
RADIATE_SOUND_ROW(13)
#undef RADIATE_SOUND_ROW

TEST_CASE("nightly: a bore moved on a warm engine is not heard as a tick, the train (+70 % by the wheel)",
          "[exhaust][engine][radiate][nightly]")
{
    static EnginePlayer* p = test::enginePlayer(48000.0).release();
    lawThird(*p, kTrainRow);
}

// The law itself, held by the geometry (the lead's ruling of 18:38): after a typed bore the pipes and the tail arrive at
// the law's length, clamp(|change| / x / rate, least, 2 s) read off the ramp where its last target moved, not later
// than it and one control step and not sooner than it less one. Three sizes a model, one where each term governs: the
// newer exhaust (the builder) at least 0.25 s and 0.65 a second, the older at least 1 s and 0.107 a second, the cap 2 s
// (engine.fm: kPipesLeast, kPipesRate, kPipesLeastOlder, kPipesRateOlder, kPipesLongest). So the case is red with any
// of them moved: the rate doubled or halved, the least halved, the cap moved. Its tolerance either side: one control
// step and the ramp's own clock's drift, by its float sum (below)
namespace
{
    struct ArrivalRow
    {
        bool older;
        double by;
        int term;   // 0 the least governs, 1 the rate, 2 the cap
    };

    // One run a row, the bore typed at 4 s, played to tEnd s
    void arrivals(std::initializer_list<ArrivalRow> rows, double tEnd)
    {
        EnginePlayer* p = test::enginePlayer(48000.0).release();
        const double d = 8.0 / 48000.0;   // (one control step: 16 of the engine's samples at its 96 kHz)
        // (and the way back, the bore typed back down: 30 % on the newer (the pipes shrink 27 %), 15 % on the older (14 %),
        // the rate governing on both: VER-F's break, the pipes shrinking at the least whatever the change, passed every case
        // before, 30 Dec; it reads 0.25 s and 1.00 s on these rows)
        for (const ArrivalRow row : rows)
        {
            const double least = row.older ? 1.0 : 0.25, rate = row.older ? 0.107 : 0.65, longest = 2.0;
            EngineBuild b = test::engineBuild(*p, "first");
            if (row.older)
            {
                b.values["exhaust.model"] = {0.0};
                b.values["boost.model"] = {0.0};
            }
            // (the way back starts from the larger engine and is typed back to 82.5 mm: the pipes never go under the layout's own)
            // (and the largest: from a 50 mm bore to 250 mm, the swept volume's ceiling near, its pipes +170 %)
            b.values["engine.bore"] = {row.by < 0.0 ? 0.0825 / (1.0 + row.by) : (row.by > 2.0 ? 0.050 : 0.0825)};
            b.values["engine.stroke"] = {0.0928};
            p->reset();
            applyBuild(*p, b);
            p->reset(48000.0, true);
            const int fb = p->specIndex("engine.bore");
            REQUIRE(fb >= 0);
            const double v0 = p->spec(static_cast<std::size_t>(fb));
            EnginePlayer::Controls& c = p->controls();
            c.mode = EnginePlayer::kModeBench;
            std::vector<float> l(8), r(8);
            // per ramp (the pipes', the tail's): its target, where it stood when the target last moved, when it moved, and
            // when it stood on it
            const char* want[2] = {"pipeDWant", "tailDWant"};
            const char* at[2] = {"fPipeD.x", "fTailD.x"};
            double lastWant[2] = {-1.0, -1.0}, xBefore[2] = {0.0, 0.0}, xFrom[2] = {0.0, 0.0}, moved[2] = {-1.0, -1.0};
            double arrived[2] = {-1.0, -1.0};
            for (int k = 0; k < static_cast<int>(tEnd / d); ++k)
            {
                const double t = (k + 1) * d;   // (the time at the end of this step)
                c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
                c.throttle = 0.0f;
                {
                    std::string we;
                    for (const tee::HeldValue& h : tee::warmEngine())
                        REQUIRE(p->instance().write(p->schema(), h.path, h.value, we));
                }
                if (k == static_cast<int>(4.0 / d))
                    p->setSpec(static_cast<std::size_t>(fb), (1.0 + row.by) * v0);
                p->process(l.data(), r.data(), 8);
                for (int j = 0; j < 2; ++j)
                {
                    std::string e;
                    double w = 0.0, x = 0.0;
                    REQUIRE(p->instance().read(p->schema(), want[j], w, e));
                    REQUIRE(p->instance().read(p->schema(), at[j], x, e));
                    if (t > 4.0 && w != lastWant[j] && lastWant[j] >= 0.0)
                    {
                        moved[j] = t;              // (this step began its cubic, from where the last one left it)
                        xFrom[j] = xBefore[j];
                        arrived[j] = -1.0;
                    }
                    if (moved[j] > 0.0 && arrived[j] < 0.0 && x == w)
                        arrived[j] = t;
                    lastWant[j] = w;
                    xBefore[j] = x;
                }
            }
            for (int j = 0; j < 2; ++j)
            {
                REQUIRE(moved[j] > 0.0);
                REQUIRE(arrived[j] > 0.0);
                const double change = std::fabs(lastWant[j] - xFrom[j]) / xFrom[j];
                const double ask = change / rate;
                const double law = std::fmin(std::fmax(ask, least), longest);
                const int term = ask < least ? 0 : (ask > longest ? 2 : 1);
                const double took = arrived[j] - moved[j] + d;   // (its first step included)
                INFO((row.older ? "older" : "newer") << " " << 100.0 * row.by << " %, the " << (j == 0 ? "pipes" : "tail")
                     << ": " << 100.0 * change << " % asks " << ask << " s, the law " << law << " s; on it in " << took << " s");
                std::printf("first.json warm on the %s exhaust, the bore %+.0f %%, the %s: they move %.1f %%, the law's %.4f s (%s); on "
                            "it in %.4f s\n", row.older ? "older" : "newer", 100.0 * row.by, j == 0 ? "pipes" : "tail", 100.0 * change, law,
                            term == 0 ? "the least" : (term == 1 ? "the rate" : "the cap"), took);
                // (either side, one control step and the most the ramp's own clock can drift: Ramp::step sums s += d16 in
                // float, each add rounding by up to half an ulp of s, so over L / d steps by up to (L / d) ulp(L) / 2: 3.6e-4 s
                // over 1 s, 1.4e-3 over 2 s; measured 24 Dec it lands up to 3e-4 s early. The lead's ruling of 19:08)
                const double ulp = std::ldexp(1.0, std::ilogb(law) - 23);
                const double tolerance = d + (law / d) * ulp / 2.0;
                CHECK(term == row.term);
                CHECK(took <= law + tolerance);
                CHECK(took >= law - tolerance);
            }
        }
    }
}

// By day what holds the newer exhaust's two constants and no more (the lead's ruling of 30 Dec 23:28: the day's 30 s on
// the slowest runner class): its least and its rate, and the way back, played to 5.5 s (the longest of them 0.80 s from
// the write at 4 s); red at the rate 0.86 and 0.43 and at a least of 0.18 s. By night the cap and the older exhaust
TEST_CASE("after a typed bore the pipes arrive at the law's length, the least's, the rate's or the cap's",
          "[exhaust][engine][radiate][part-2]")
{
    arrivals({{false, 0.06, 0}, {false, 0.60, 1}, {false, -0.30, 1}}, 5.5);
}

TEST_CASE("nightly: after a typed bore the pipes arrive at the law's length, the cap's and the older exhaust's",
          "[exhaust][engine][radiate][nightly]")
{
    arrivals({{false, 4.0, 2}, {true, 0.06, 0}, {true, 0.15, 1}, {true, 0.30, 2}, {true, -0.15, 1}}, 9.0);
}

// A ramp re-aimed mid-way, the same way on, carries its rate (VER-F's reading of Ramp::step, the lead's ruling of 24 Dec
// 20:23: the mend had no case a tree without it failed). first.json on the newer exhaust, the bore x2.2 typed at 4 s
// (its pipes' target moves at 4.5 s onto the 2 s cap), then x2.4 typed 0.3 s after that, so its target moves again
// mid-ramp, the same way. The pipes' diameter each control step: the largest change of its rate a step within 3 steps of
// the re-aim, against the largest anywhere else on the moving ramp (more than 10 steps from it). Measured 24 Dec on
// the law: 7.5e-9 at the re-aim, 3.0e-8 elsewhere; with the running cubic read on the new length (the form before the
// mend) the rate jumped 6.41e-6 to 9.25e-6 at the re-aim, 2.85e-6. The bound, stated before the case's own run: within
// twice the largest elsewhere
TEST_CASE("a ramp re-aimed mid-way the same way on carries its rate", "[exhaust][engine][radiate][part-2]")
{
    EnginePlayer* p = test::enginePlayer(48000.0).release();
    EngineBuild b = test::engineBuild(*p, "first");
    b.values["engine.bore"] = {0.0825};
    b.values["engine.stroke"] = {0.0928};
    p->reset();
    applyBuild(*p, b);
    p->reset(48000.0, true);
    const int fb = p->specIndex("engine.bore");
    REQUIRE(fb >= 0);
    const double v0 = p->spec(static_cast<std::size_t>(fb));
    EnginePlayer::Controls& c = p->controls();
    c.mode = EnginePlayer::kModeBench;
    std::vector<float> l(8), r(8);
    const double d = 8.0 / 48000.0;   // (one control step: 16 of the engine's samples at its 96 kHz)
    std::vector<double> x;
    std::vector<int> moves;           // the steps at which the pipes' target moved
    double want = -1.0, firstMove = -1.0;
    bool again = false;
    for (int k = 0; k < static_cast<int>(8.0 / d); ++k)
    {
        const double t = (k + 1) * d;
        c.ignition = t < 1.0 ? EnginePlayer::kIgnitionStart : EnginePlayer::kIgnitionOn;
        c.throttle = 0.0f;
        if (k == static_cast<int>(4.0 / d))
            p->setSpec(static_cast<std::size_t>(fb), 2.2 * v0);
        if (!again && firstMove > 0.0 && t >= firstMove + 0.3)
        {
            p->setSpec(static_cast<std::size_t>(fb), 2.4 * v0);
            again = true;
        }
        p->process(l.data(), r.data(), 8);
        std::string e;
        double w = 0.0, xp = 0.0;
        REQUIRE(p->instance().read(p->schema(), "pipeDWant", w, e));
        REQUIRE(p->instance().read(p->schema(), "fPipeD.x", xp, e));
        if (t > 4.0 && want >= 0.0 && w != want)
        {
            moves.push_back(static_cast<int>(x.size()));
            if (firstMove < 0.0)
                firstMove = t;
        }
        want = w;
        x.push_back(xp);
    }
    REQUIRE(moves.size() == 2);   // (onto the ramp, then mid-ramp)
    const int at = moves[1];
    auto change = [&](int i) { return std::fabs((x[i] - x[i - 1]) - (x[i - 1] - x[i - 2])); };
    double near = 0.0, elsewhere = 0.0;
    for (int i = moves[0] + 2; i < static_cast<int>(x.size()); ++i)
    {
        if (x[i] == want)
            break;   // (landed on the last target)
        if (std::abs(i - at) <= 3)
            near = std::fmax(near, change(i));
        else if (std::abs(i - at) > 10)
            elsewhere = std::fmax(elsewhere, change(i));
    }
    REQUIRE(elsewhere > 0.0);
    std::printf("first.json on the newer exhaust, a ramp re-aimed mid-way the same way on: the largest change of the pipes' rate a "
                "step within 3 steps of the re-aim %.3g, elsewhere on the ramp %.3g (%.2f times)\n", near, elsewhere, near / elsewhere);
    CHECK(near < 2.0 * elsewhere);
}
