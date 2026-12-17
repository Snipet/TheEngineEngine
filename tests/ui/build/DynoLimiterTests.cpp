// tests/ui/build/DynoLimiterTests.cpp: DYNO's runs at the rev limiter (U4; B's finding of 10 Dec) on the real Spec and
// the host's runner (ServiceDyno over card C's): the engine dyno's sweep obeys the limiter and the runner marks none of
// a run's points (DynoPoint has no `limited`; the predictor's PredictPoint has), so a run swept past the limiter reads
// the cut's torque at its top as if measured. DYNO marks the points at or past the limiter the build had when the run
// started (engine::revLimitOf), as the predictor's are: out of the curve and of the peaks, a dim ring.
#include "build/BuildKit.h"

#include "app/host/HostSources.h"
#include "views/dyno/Chart.h"
#include "views/dyno/Dyno.h"
#include "views/engine/EngineModel.h"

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
        // The runner's own: no point marked (B's finding).
        const tee::ui::DynoTrace& raw = dyno.run(0);
        CHECK(raw.limited.empty());
        const tee::ui::DynoTrace* t = tee::ui::dynoRowTrace(ws, 0);
        CHECK(t != nullptr);
        if (t == nullptr)
            return 0;
        const double cut = lim.rpm * tee::ui::chart::kRpm;
        CHECK_MSG(!t->speed.empty() && t->speed.back() > cut + 100.0 * tee::ui::chart::kRpm,
                  std::to_string(t->speed.empty() ? 0.0 : t->speed.back() / tee::ui::chart::kRpm));
        int past = 0;
        for (std::size_t i = 0; i < t->speed.size(); ++i)
        {
            const bool beyond = t->speed[i] >= cut - tee::ui::chart::kRpm;
            past += beyond ? 1 : 0;
            CHECK_MSG(t->limitedAt(i) == beyond, std::to_string(t->speed[i] / tee::ui::chart::kRpm) + " rpm");
        }
        CHECK(past > 0);
        CHECK(t->peakTorque().speed < cut && t->peakPower().speed < cut);
        // What the runner measured there, printed: the cut's torque against the last measured point's.
        for (std::size_t i = 0; i < raw.speed.size(); ++i)
            if (raw.speed[i] > cut - 600.0 * tee::ui::chart::kRpm)
                std::printf("  %5.0f rpm  %6.1f N m  %s\n", raw.speed[i] / tee::ui::chart::kRpm, raw.torque[i],
                            t->limitedAt(i) ? "limited (marked by DYNO)" : "");
        const std::string shot = std::string(TEE_UI_OUT_DIR) + "/build.dyno.limiter.png";
        TEE_DRAW(host);
        if (!host.writePng(shot.c_str(), 1))
            std::printf("  (no picture %s)\n", shot.c_str());
        return 0;
    }
}
