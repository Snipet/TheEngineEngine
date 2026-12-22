// tests/ui/build/DynoLimiterTests.cpp: DYNO's runs at the rev limiter (U4; B's finding of 10 Dec) on the real Spec and
// the host's runner (ServiceDyno over card C's): the engine dyno's sweep obeys the limiter, so a run swept past it reads
// the cut's torque at its top. The runner marks the points the limiter held (C's DynoPoint::limited, FLAG_LIMITER), and
// DYNO draws them as the predictor's are: out of the curve and of the peaks, a dim ring. (DYNO's own speed rule, from
// the limiter the build had at the run's start, stands only for a runner that marks nothing: ui.dyno.limiter's demo.)
#include "build/BuildKit.h"

#include "app/host/HostSources.h"
#include "views/dyno/Chart.h"
#include "views/dyno/Dyno.h"
#include "views/engine/EngineModel.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <regex>
#include <sstream>
#include <vector>
#include <chrono>
#include <thread>

namespace
{
    BUILD_TEST(dynoLimiter, "build.dyno.limiter")
    {
        std::vector<std::string> warnings;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "first.json", tee::BuildPart::Whole, warnings, error), error);
        // Maps, its limiter at 5,000 rpm: a sweep to 7,000 crosses it.
        const int model = rig.doc->find("ecu.model"), speed = rig.doc->find("ecu.limiter.speed");
        CHECK(model >= 0 && speed >= 0);
        if (model < 0 || speed < 0)
            return 0;
        rig.doc->beginGesture();
        rig.doc->set(model, 1.0);
        rig.doc->set(speed, 5000.0 * tee::ui::chart::kRpm);
        rig.doc->endGesture();
        const tee::ui::engine::RevLimit lim = tee::ui::engine::revLimitOf(*rig.doc);
        CHECK_MSG(lim.known() && std::fabs(lim.rpm - 5000.0) < 1.0, std::to_string(lim.rpm));
        tee::ui::ServiceDyno dyno(rig.sim, *rig.build);
        tee::ui::FrameServices services = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
        tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services, &dyno, nullptr, tee::ui::defaultSlots(), 1280, 800);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        host.tick(5);
        const int d = frame.find("dyno");
        CHECK(d >= 0);
        if (d < 0)
            return 0;
        frame.show(d);
        host.tick(5);
        tee::ui::Workspace& ws = frame.workspace(d);
        const funkgui::Rect start = tee::ui::dynoControl(ws, "start");
        CHECK(!start.isEmpty());
        host.click(start.centreX(), start.centreY());
        const auto t0 = std::chrono::steady_clock::now();
        while (dyno.runCount() == 0 && std::chrono::steady_clock::now() - t0 < std::chrono::seconds(240))
        {
            host.tick(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        host.tick(5);
        std::printf("  the run in after %.1f s\n", std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
        CHECK(dyno.runCount() == 1);
        if (dyno.runCount() != 1)
            return 0;
        // The runner marks (C's DynoPoint::limited, from FLAG_LIMITER over each point's span): an entry a point, and DYNO
        // shows exactly its marks (DYNO's own speed rule yields to them).
        const tee::ui::DynoTrace& raw = dyno.run(0);
        CHECK(raw.limited.size() == raw.speed.size());
        const tee::ui::DynoTrace* t = tee::ui::dynoRowTrace(ws, 0);
        CHECK(t != nullptr);
        if (t == nullptr)
            return 0;
        const double cut = lim.rpm * tee::ui::chart::kRpm;
        CHECK_MSG(!t->speed.empty() && t->speed.back() > cut + 100.0 * tee::ui::chart::kRpm,
                  std::to_string(t->speed.empty() ? 0.0 : t->speed.back() / tee::ui::chart::kRpm));
        // Every point at or over the cut is marked. Under it, a point may be marked only within the limiter's hysteresis
        // below the cut plus one bin, and none further below (the lead's ruling, 22 Dec, on G's item17-pair page,
        // section 7.2). The cut fires at the limiter's speed and its fuel cut drops the crank some 120 to 140 rpm within
        // some 10 ms; the limiter stays on until the speed falls under the cut less its hysteresis. So a sweep's bin
        // just under the cut holds the cut's own cycles for some 28 ms, and its mark is right. Whether one of the
        // runner's 512-sample block ends lands in those milliseconds is the block's phase: the old premise here ("4,844
        // never is, wherever the bins fall") held by that phase alone. The hysteresis is read from the program's own
        // limiter (sim/ecu/limiter.fm: "rpm < limit - N"), not typed here.
        double hysteresis = std::nan("");
        {
            std::ifstream in(std::string(TEE_UI_SIM_DIR) + "/ecu/limiter.fm");
            std::stringstream text;
            text << in.rdbuf();
            std::smatch m;
            const std::string src = text.str();
            if (std::regex_search(src, m, std::regex(R"(rpm\s*<\s*limit\s*-\s*([0-9]+(\.[0-9]*)?)f?\s*\))")))
                hysteresis = std::stod(m[1].str());
        }
        CHECK_MSG(std::isfinite(hysteresis) && hysteresis > 0.0, "the limiter's hysteresis not found in sim/ecu/limiter.fm");
        if (!std::isfinite(hysteresis))
            return 0;
        double bin = 0.0;   // the sweep's spacing: its median step
        {
            std::vector<double> steps;
            for (std::size_t i = 1; i < t->speed.size(); ++i)
                steps.push_back(t->speed[i] - t->speed[i - 1]);
            std::sort(steps.begin(), steps.end());
            bin = steps.empty() ? 0.0 : steps[steps.size() / 2];
        }
        const double lowest = cut - hysteresis * tee::ui::chart::kRpm - bin;   // a mark under this is a fault
        int past = 0;
        for (std::size_t i = 0; i < t->speed.size(); ++i)
        {
            const std::string at = std::to_string(t->speed[i] / tee::ui::chart::kRpm) + " rpm";
            CHECK_MSG(t->limitedAt(i) == raw.limitedAt(i), at);
            if (t->speed[i] >= cut)
            {
                ++past;
                CHECK_MSG(t->limitedAt(i), "unmarked at or over the cut: " + at);
            }
            else if (t->speed[i] < lowest)
                CHECK_MSG(!t->limitedAt(i), "marked under the cut, past its hysteresis and a bin: " + at);
        }
        CHECK(past > 0);
        CHECK(t->peakTorque().speed < cut && t->peakPower().speed < cut);
        // What the runner measured there, printed: the cut's torque against the last measured point's.
        for (std::size_t i = 0; i < raw.speed.size(); ++i)
            if (raw.speed[i] > cut - 600.0 * tee::ui::chart::kRpm)
                std::printf("  %5.0f rpm  %6.1f N m  %s\n", raw.speed[i] / tee::ui::chart::kRpm, raw.torque[i],
                            t->limitedAt(i) ? "limited (the runner's mark)" : "");
        const std::string shot = std::string(TEE_UI_OUT_DIR) + "/build.dyno.limiter.png";
        TEE_DRAW(host);
        if (!host.writePng(shot.c_str(), 1))
            std::printf("  (no picture %s)\n", shot.c_str());
        return 0;
    }

    // A governed diesel's sweep (diesel-v8-truck: an electronic governor, rated 1,900 rpm, 6 % droop): FLAG_LIMITER is
    // the governor's droop too (engine.fm), so the runner marks the top of the sweep where the governor holds the fuel
    // back. DYNO leaves those points out of the curve and its peaks as for a petrol's cut, and says so in a diesel's
    // words: "GOVERNOR, FUEL HELD BACK", not "LIMITER, NOT MEASURED" (that top end is the engine's own).
    BUILD_TEST(dynoGovernor, "build.dyno.governor")
    {
        std::vector<std::string> warnings;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "diesel-v8-truck.json", tee::BuildPart::Whole, warnings, error), error);
        const int kind = rig.doc->find("fuel.kind");
        CHECK(kind >= 0 && rig.doc->info(kind).choices.at(static_cast<std::size_t>(std::lround(rig.doc->get(kind)))) == "Diesel");
        tee::ui::ServiceDyno dyno(rig.sim, *rig.build);
        tee::ui::FrameServices services = tee::ui::buildServices(*rig.build, TEE_UI_BUILDS_DIR, rig.user, {});
        tee::ui::AppFrame frame(*rig.doc, rig.units, rig.telemetry, services, &dyno, nullptr, tee::ui::defaultSlots(), 1280, 800);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        host.tick(5);
        const int d = frame.find("dyno");
        CHECK(d >= 0);
        if (d < 0)
            return 0;
        frame.show(d);
        host.tick(5);
        tee::ui::Workspace& ws = frame.workspace(d);
        CHECK_MSG(tee::ui::dynoLimitedWords(ws) == "GOVERNOR, FUEL HELD BACK", tee::ui::dynoLimitedWords(ws));
        // A sweep through the governor's droop: 1,000 to 2,600 rpm at 300 rpm/s, full pedal.
        tee::ui::DynoRequest r;
        r.from = 1000.0 * tee::ui::chart::kRpm;
        r.to = 2600.0 * tee::ui::chart::kRpm;
        r.rate = 300.0 * tee::ui::chart::kRpm;
        r.name = "Governor sweep";
        CHECK(dyno.startRun(r));
        const auto t0 = std::chrono::steady_clock::now();
        while (dyno.runCount() == 0 && std::chrono::steady_clock::now() - t0 < std::chrono::seconds(240))
        {
            host.tick(1);
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
        host.tick(5);
        std::printf("  the run in after %.1f s\n", std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
        CHECK(dyno.runCount() == 1);
        if (dyno.runCount() != 1)
            return 0;
        const tee::ui::DynoTrace& raw = dyno.run(0);
        const tee::ui::DynoTrace* t = tee::ui::dynoRowTrace(ws, 0);
        CHECK(t != nullptr && raw.limited.size() == raw.speed.size());
        if (t == nullptr)
            return 0;
        // The governor marks the sweep's top, not its bottom; DYNO shows exactly the runner's marks; the peaks are of
        // the unmarked points.
        int marked = 0;
        double firstMarked = 0.0;
        for (std::size_t i = 0; i < t->speed.size(); ++i)
        {
            CHECK(t->limitedAt(i) == raw.limitedAt(i));
            if (t->limitedAt(i))
            {
                if (marked++ == 0)
                    firstMarked = t->speed[i];
            }
            std::printf("  %5.0f rpm  %6.1f N m  %s\n", t->speed[i] / tee::ui::chart::kRpm, t->torque[i],
                        t->limitedAt(i) ? "governor" : "");
        }
        CHECK(marked > 0);
        CHECK_MSG(firstMarked > 1500.0 * tee::ui::chart::kRpm, std::to_string(firstMarked / tee::ui::chart::kRpm));
        CHECK(!t->limitedAt(0));
        CHECK(t->peakTorque().speed < firstMarked && t->peakPower().speed < firstMarked);
        const std::string shot = std::string(TEE_UI_OUT_DIR) + "/build.dyno.governor.png";
        TEE_DRAW(host);
        if (!host.writePng(shot.c_str(), 1))
            std::printf("  (no picture %s)\n", shot.c_str());
        return 0;
    }
}

