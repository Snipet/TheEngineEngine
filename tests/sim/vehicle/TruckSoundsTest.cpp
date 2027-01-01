// TruckSoundsTest.cpp: a truck's own sounds are heard by both listeners. The eighteen-speed's grind, the air dryer's
// purge and the brakes' valves reach the mix by Listen::extra, which the older listener (sound.model 0) dropped: a gear
// refused for want of the clutch made no sound at all on four of the five eighteen-speeds (M3's finding, 31 Dec).
// Each is read as what it adds: the same engine rendered with it and without it, sample less sample, against the idle.
// Card D, the vehicle's owner.
#include "sim/core/Engine.h"

#include "tee/Warm.h"
#include "support/Audio.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
#include <string>
#include <vector>

namespace
{
    using tee::test::core::Bench;

    constexpr int kWindow = 60;     // blocks: 0.64 s

    // Samples of both channels, one after the other in each pair, as played and as an ear weighs them
    struct Windows
    {
        std::vector<std::vector<float>> played;
        std::vector<std::vector<float>> weighed;
    };

    // The A weighting (IEC 61672) of a whole record at 48 kHz, by its spectrum: no delay, exact to the band's end. The left
    // channel is the transform's real part and the right its imaginary
    std::vector<float> aWeighted(const std::vector<float>& stereo)
    {
        std::size_t size = 1;
        while (size < stereo.size() / 2 + 4800)
            size *= 2;
        std::vector<std::complex<double>> a(size);
        for (std::size_t i = 0; i < stereo.size() / 2; ++i)
            a[i] = {double(stereo[2 * i]), double(stereo[2 * i + 1])};
        tee::test::fft(a);
        for (std::size_t k = 0; k < size; ++k)
        {
            const double f = 48000.0 * double(std::min(k, size - k)) / double(size), f2 = f * f;
            const double w = std::pow(10.0, 0.1) * 12194.0 * 12194.0 * f2 * f2
                             / ((f2 + 20.6 * 20.6) * std::sqrt((f2 + 107.7 * 107.7) * (f2 + 737.9 * 737.9)) * (f2 + 12194.0 * 12194.0));
            a[k] = std::conj(a[k] * (w / double(size)));
        }
        tee::test::fft(a);
        std::vector<float> out(stereo.size());
        for (std::size_t i = 0; i < stereo.size() / 2; ++i)
        {
            out[2 * i] = float(a[i].real());
            out[2 * i + 1] = float(-a[i].imag());
        }
        return out;
    }

    // THE READING (docs/handoffs/d-truck-sounds.md): the engine warm, as the application starts one, idled 10 s; 48 kHz, drive
    // mode, out of gear, the parking brake on; sound.level -50, written past the field's range (-24): there nothing after the
    // mix squeezes a sound (at -24 twice the purge read +0.8 dB). Then five windows of 0.64 s, both channels: the lever
    // pushed to 1 with the clutch up (refused, grinding), and drawn back; the parking brake let off, and set again before the
    // tanks reach where the dryer purges; then the purge's envelope let go at half and at the whole, for the straightness.
    // `acts` false: the same seconds with nothing done. By the older listener (sound.model 0) or the newer, at one of model
    // 0's views or the camera that answers it. Weighed whole, then cut
    Windows windows(const std::string& build, int listener, int view, bool acts)
    {
        Bench b(build, {{"sound.model", double(listener)}, {"sound.view", double(view)}, {"sound.camera", double(view)}});
        b.write("spec.sound.level", -50.0);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().handbrake = 1.0f;
        b.start(10.0 - 0.64);
        std::vector<float> all;
        std::vector<std::size_t> kept;
        std::vector<float> l(512), r(512);
        auto play = [&](bool keep) {
            if (keep)
                kept.push_back(all.size());
            for (int i = 0; i < kWindow; ++i)
            {
                b.player().process(l.data(), r.data(), 512);
                for (std::size_t k = 0; k < 512; ++k)
                {
                    all.push_back(l[k]);
                    all.push_back(r[k]);
                }
            }
        };
        play(false);
        if (acts)
            b.ctl().lever = 1;
        play(true);
        if (acts)
        {
            CHECK(std::lround(b.tel("car.gear")) == 0);
            CHECK(std::lround(b.tel("car.shiftWhy")) == 1);
        }
        b.ctl().lever = 0;
        play(false);
        if (acts)
            b.ctl().handbrake = 0.0f;
        play(true);
        b.ctl().handbrake = 1.0f;
        play(false);
        play(false);
        play(false);
        if (acts)
        {
            b.write("air.loaded", 1);
            b.write("air.p", 829990.0);
        }
        play(true);
        play(false);
        play(false);
        for (double envelope : {0.5, 1.0})
        {
            if (acts)
            {
                b.write("air.nz.rs", 90210.0);      // (the same hiss for both)
                b.write("air.hp1", 0.0);
                b.write("air.hpX", 0.0);
                b.write("air.purge", envelope);
            }
            play(true);
            play(false);
            play(false);
        }
        const std::vector<float> weighed = aWeighted(all);
        Windows out;
        for (std::size_t at : kept)
        {
            const std::ptrdiff_t from = std::ptrdiff_t(at), to = std::ptrdiff_t(at + kWindow * 1024);
            out.played.emplace_back(all.begin() + from, all.begin() + to);
            out.weighed.emplace_back(weighed.begin() + from, weighed.begin() + to);
        }
        return out;
    }

    // The loudest tenth of a second of a (less b), both channels' energy or one's, dB
    double loudest(const std::vector<float>& a, const std::vector<float>* b, int channel = -1)
    {
        double most = 0.0;
        for (std::size_t at = 0; at + 9600 <= a.size(); at += 4800)
        {
            double sum = 0.0;
            for (std::size_t i = at; i < at + 9600; ++i)
            {
                if (channel >= 0 && int(i % 2) != channel)
                    continue;
                const double x = double(a[i]) - (b != nullptr ? double((*b)[i]) : 0.0);
                sum += x * x;
            }
            most = std::fmax(most, sum / 9600.0);
        }
        return 10.0 * std::log10(most + 1.0e-24);
    }

    // What a sound adds in the octave about fc, against the same in 200 to 630 Hz, dB
    double octave(const std::vector<float>& a, const std::vector<float>& b, double fc)
    {
        std::vector<float> d(a.size() / 2);
        for (std::size_t i = 0; i < d.size(); ++i)
            d[i] = a[2 * i] - b[2 * i];
        double in = 1.0e-24, low = 1.0e-24;
        for (std::size_t from = 0; from + 4096 <= d.size(); from += 2048)
        {
            const std::vector<double> power = tee::test::powerSpectrum(d, from, 4096);
            for (std::size_t k = 1; k < power.size(); ++k)
            {
                const double f = double(k) * 48000.0 / 4096.0;
                in += f >= fc / std::sqrt(2.0) && f < fc * std::sqrt(2.0) ? power[k] : 0.0;
                low += f >= 200.0 && f < 630.0 ? power[k] : 0.0;
            }
        }
        return 10.0 * std::log10(in / low);
    }

    const char* kSounds[3] = {"grind", "valves", "purge"};
    const char* kViews[5] = {"Exhaust", "Rear", "Side", "Engine", "Cabin"};

    // Each sound's loudest tenth over the idle's in dB(A) by the older listener, on each truck and at each view: a pin, 2.5 dB
    // each side, which holds the gains and the sources (twice or half either is red). Its distance from the newer listener's
    // is held on the three trucks' mean, as the gains were set, and loosely on each at this one moment: one truck's moves with
    // the moment, for its idle does: by up to 1 dB(A), and over the bay by 2.5 on the mechanical, whose governor hunts, every
    // 0.6 s some 10 dB(A) over its quiet. In dB(A): a truck's idle is mostly under 100 Hz, which an ear hardly hears, and by
    // plain energy a sound 18 dB(A) too loud passed. The plain figures are printed beside, and hold nothing
    struct Truck
    {
        const char* build;
        double pins[3][5];
    };
    const Truck kTrucks[3] = {{"diesel-v8-truck", {{5.5, 11.4, 17.7, 16.8, 7.2}, {23.9, 26.4, 30.9, 27.0, 7.4}, {31.2, 33.6, 38.4, 33.2, 14.8}}},
                              {"diesel-mechanical-classic", {{-9.0, -3.3, 4.6, 10.7, -1.3}, {8.4, 10.2, 16.6, 19.5, -1.6}, {15.7, 17.6, 24.5, 26.6, 5.5}}},
                              {"truck-15l-six", {{4.5, 10.2, 17.5, 18.7, 8.2}, {23.2, 24.9, 30.9, 28.9, 7.8}, {30.4, 32.3, 38.6, 35.2, 15.1}}}};

    void asJudged(int v)
    {
        // (each truck's own distance at this moment: the farthest of 31 Dec and 0.7)
        const double apart[5] = {4.5, 5.5, 4.5, 3.4, 5.8};
        double mean[3] = {0.0, 0.0, 0.0};
        for (const Truck& truck : kTrucks)
        {
            double over[2][3], plain[2][3], high[2][3];
            for (int m = 0; m < 2; ++m)
            {
                const Windows still = windows(truck.build, m, v, false), moved = windows(truck.build, m, v, true);
                INFO(truck.build << ", " << kViews[v] << ", sound.model " << m);
                // the reading shows itself straight first: twice the source, twice the sound
                const double half = loudest(moved.played[3], &still.played[3]), whole = loudest(moved.played[4], &still.played[4]);
                REQUIRE(std::fabs(whole - half - 6.02) < 0.3);
                for (std::size_t a = 0; a < 3; ++a)
                {
                    over[m][a] = loudest(moved.weighed[a], &still.weighed[a]) - loudest(still.weighed[a], nullptr);
                    plain[m][a] = loudest(moved.played[a], &still.played[a]) - loudest(still.played[a], nullptr);
                    if (m == 0)     // (model 0 puts it in the middle: a channel out is heard here)
                        CHECK(std::fabs(loudest(moved.played[a], &still.played[a], 0) - loudest(moved.played[a], &still.played[a], 1)) < 0.5);
                }
                for (int o = 0; o < 3; ++o)
                    high[m][o] = octave(moved.played[0], still.played[0], 1000.0 * std::pow(2.0, o));
            }
            if (v == 4)
            {
                // at the wheel, through the floor: a refused gear's highs as far down as by the newer
                std::printf("truck sounds: %-26s Cabin, the grind's octaves at 1, 2 and 4 kHz against its 200 to 630 Hz: %.1f, %.1f, %.1f dB by the older listener, %.1f, %.1f, %.1f by the newer\n",
                            truck.build, high[0][0], high[0][1], high[0][2], high[1][0], high[1][1], high[1][2]);
                INFO(truck.build);
                for (int o = 0; o < 3; ++o)
                    CHECK(std::fabs(high[0][o] - high[1][o]) < 8.0);
            }
            for (int a = 0; a < 3; ++a)
            {
                std::printf("truck sounds: %-26s %-7s %-6s over the idle %+.1f dB(A) by the older listener, %+.1f by the newer: %+.1f (plain: %+.1f, %+.1f)\n",
                            truck.build, kViews[v], kSounds[a], over[0][a], over[1][a], over[0][a] - over[1][a], plain[0][a], plain[1][a]);
                INFO(truck.build << ", " << kViews[v] << ", " << kSounds[a]);
                CHECK(std::fabs(over[0][a] - truck.pins[a][v]) < 2.5);
                CHECK(std::fabs(over[0][a] - over[1][a]) < apart[v]);
                mean[a] += (over[0][a] - over[1][a]) / 3.0;
            }
        }
        // (on 31 Dec within 0.8, the cabin's grind 1.2 over by the lead's ruling; the mean moves less than 1 with the moment)
        for (int a = 0; a < 3; ++a)
        {
            std::printf("truck sounds: %-7s %-6s the older less the newer, the three trucks' mean: %+.1f dB(A)\n", kViews[v], kSounds[a], mean[a]);
            INFO(kViews[v] << ", " << kSounds[a]);
            CHECK(std::fabs(mean[a]) < 2.5);
        }
    }
}

TEST_CASE("truck sounds: as loud by the older listener as judged, on three trucks: behind and beside", "[vehicle][clutch][trucksounds][nightly]")
{
    asJudged(0);
    asJudged(1);
    asJudged(2);
}

TEST_CASE("truck sounds: as loud by the older listener as judged, on three trucks: over the bay and at the wheel", "[vehicle][clutch][trucksounds][othertrucks][nightly]")
{
    asJudged(3);
    asJudged(4);
}

// The tractor plays the newer listener as shipped, and the gains were not set on it: by the older its three sounds alone, as
// levels, are the litre six's within 1.5 dB at the default view and at the wheel (not over its idle: in the cabin that is 20 dB under, card L's)
TEST_CASE("truck sounds: on a truck the gains were not set on, the same levels by the older listener", "[vehicle][clutch][trucksounds][nightly]")
{
    for (int v : {0, 4})
    {
        double level[2][3];
        for (int t = 0; t < 2; ++t)
        {
            const char* build = t == 0 ? "truck-15l-six" : "archetypes/tractor-15-inline-six";
            const Windows still = windows(build, 0, v, false), moved = windows(build, 0, v, true);
            for (std::size_t a = 0; a < 3; ++a)
                level[t][a] = loudest(moved.weighed[a], &still.weighed[a]);
        }
        for (int a = 0; a < 3; ++a)
        {
            std::printf("truck sounds: %-7s %-6s alone by the older listener: the litre six %.1f dB(A), the tractor %.1f\n", kViews[v], kSounds[a], level[0][a], level[1][a]);
            INFO(kViews[v] << ", " << kSounds[a]);
            CHECK(std::fabs(level[1][a] - level[0][a]) < 1.5);
        }
    }
}

TEST_CASE("truck sounds: the parking brake off as a truck is loaded, or its air system fitted late, is not a release", "[vehicle][clutch][trucksounds]")
{
    // loaded, the key pressed: the first 0.4 s of cranking the same with the parking brake off from the first as with it set (it
    // sounded its release then, over 20 dB above the starter by the newer listener: HEAT's finding, 31 Dec)
    for (const char* build : {"truck-15l-six", "archetypes/tractor-15-inline-six"})
        for (double listener : {0.0, 1.0})
        {
            INFO(build << ", sound.model " << listener);
            std::vector<float> got[2];
            for (int set = 0; set < 2; ++set)
            {
                Bench b(build, {{"sound.model", listener}});
                b.ctl().handbrake = float(set);
                std::vector<float> l(512), r(512);
                for (int i = 0; i < 57; ++i)
                {
                    b.ctl().ignition = i < 19 ? tee::EnginePlayer::kIgnitionOn : tee::EnginePlayer::kIgnitionStart;
                    b.player().process(l.data(), r.data(), 512);
                    got[set].insert(got[set].end(), l.begin(), l.end());
                }
            }
            const double added = loudest(got[0], &got[1]), crank = loudest(got[1], nullptr);
            std::printf("truck sounds: %s, sound.model %.0f, started with the parking brake off from the first: it adds %.0f dB to the starter's %.0f\n",
                        build, listener, added, crank);
            CHECK(crank > -60.0);
            CHECK(added < crank - 60.0);
        }
    // an idling engine, its brake off, the air system switched on, off, and on again with both brakes let off meanwhile:
    // the same second to the bit as without it (a compressor makes no sound of its own here)
    std::vector<float> idle, fitted;
    for (bool fit : {false, true})
    {
        Bench b("first");
        b.ctl().handbrake = 1.0f;
        b.start(2.0);
        std::vector<float>& out = fit ? fitted : idle;
        std::vector<float> l(512), r(512);
        for (int i = 0; i < 94; ++i)
        {
            if (fit && (i == 5 || i == 20 || i == 40))
                b.write("spec.car.truckAir", i == 20 ? 0 : 1);
            b.ctl().handbrake = i < 30 ? 1.0f : 0.0f;
            b.ctl().brake = i < 25 ? 1.0f : 0.0f;       // (and the pedal let up while it is out)
            b.player().process(l.data(), r.data(), 512);
            out.insert(out.end(), l.begin(), l.end());
        }
    }
    const double added = loudest(fitted, &idle), floor = loudest(idle, nullptr);
    std::printf("truck sounds: the air system fitted to an idling engine: %.0f dB against the idle's %.0f\n", added, floor);
    CHECK(added < floor - 60.0);
}

// The two the brakes make besides the spring brakes' release: the service pedal let up, a hiss at the relay valve; the
// parking brake set, its chambers' exhaust. Each over the idle by the newer listener, read straight as above, as on 31 Dec
// within 3 dB (lost, or at half, is red: VER-E's breaks)
TEST_CASE("truck sounds: the pedal let up and the parking brake set are heard", "[vehicle][clutch][trucksounds][nightly]")
{
    // (standing, idling, the pedal down: two thirds of a second in which nothing moves, or one of the two does)
    auto play = [](bool parked, bool moves) {
        Bench b("truck-15l-six", {{"sound.model", 1.0}});
        b.write("spec.sound.level", -50.0);
        std::string error;
        for (const tee::HeldValue& h : tee::warmEngine())
            b.player().instance().write(b.player().schema(), h.path, h.value, error);
        b.ctl().mode = tee::EnginePlayer::kModeDrive;
        b.ctl().brake = 1.0f;
        b.ctl().handbrake = parked ? 1.0f : 0.0f;
        b.start(10.0);
        if (moves && parked)
            b.ctl().brake = 0.0f;
        if (moves && !parked)
            b.ctl().handbrake = 1.0f;
        std::vector<float> l(512), r(512), out;
        for (int i = 0; i < 60; ++i)
        {
            b.player().process(l.data(), r.data(), 512);
            for (std::size_t k = 0; k < 512; ++k)
            {
                out.push_back(l[k]);
                out.push_back(r[k]);
            }
        }
        return out;
    };
    const char* names[2] = {"the parking brake set", "the pedal let up"};
    const double pinned[2] = {8.0, 1.6};
    for (int k = 0; k < 2; ++k)
    {
        const std::vector<float> still = play(k == 1, false), moved = play(k == 1, true);
        const double over = loudest(moved, &still) - loudest(still, nullptr);
        std::printf("truck sounds: truck-15l-six, %s: over the idle %+.1f dB by the newer listener\n", names[k], over);
        INFO(names[k]);
        CHECK(std::fabs(over - pinned[k]) < 3.0);
    }
}
