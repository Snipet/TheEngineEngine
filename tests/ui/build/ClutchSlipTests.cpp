// tests/ui/build/ClutchSlipTests.cpp: the clutch's slip on the rev bar over the real engine (docs/handoffs/fp-clutch-light.md;
// the owner's, 31 Dec): what the frame shows of a pull from rest through the gears.
#include "build/EngineRig.h"

#include <cmath>

namespace
{
    using namespace tee::test::build;

    // The build pulled flat out from rest, up a gear at 95 % of the redline (a box with a lever: in drive), for `seconds`: how long the bar shows the
    // slip, s, and the most it shows, rpm; the most the simulator says of any slip, rpm; what the bar shows held against the road's speed and the gear by `seen`.
    struct Shown { double seconds = 0.0, most = 0.0, any = 0.0; int gears = 0; double kmh = 0.0; };
    template <class Seen>
    Shown pull(Rig& rig, const char* name, double seconds, Seen&& seen)
    {
        Shown out;
        std::vector<std::string> notes;
        std::string error;
        CHECK_MSG(rig.build->loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / (std::string(name) + ".json"), tee::BuildPart::Whole, notes, error), error);
        PlayedEngine e(rig);
        CHECK(e.player != nullptr && e.follow(*rig.build, name));
        tee::ui::AppFrame frame(*rig.doc, rig.units, e.telemetry, rig.servicesOf(*rig.build), nullptr, nullptr, tee::ui::defaultSlots(), 1100, 700);
        funkgui::HeadlessHost host(frame, 0, 1.0f);
        frame.show(frame.find("drive"));
        const auto tel = [&](const char* p) { double v = 0.0; CHECK_MSG(e.player->read(std::string("tel.") + p, v, error), error); return v; };
        auto& c = e.player->controls();
        c.mode = tee::EnginePlayer::kModeDrive;
        c.ignition = tee::EnginePlayer::kIgnitionStart;
        for (int i = 0; i < 3000 && std::lround(tel("engine.state")) != 2; ++i)
            e.run(1);
        c.ignition = tee::EnginePlayer::kIgnitionOn;
        e.run(188);
        const bool lever = rig.build->get("car.model") > 0.5 && rig.build->get("car.gearbox") >= 3.0;
        if (lever)
            c.lever = 1;
        else
            ++c.shiftUp;
        e.run(94);
        c.throttle = 1.0f;
        const double red = tel("engine.redline"), step = 4 * 256.0 / 48000.0;
        for (int i = 0, since = 0; i * step < seconds; ++i, ++since)
        {
            e.run(4);
            host.tick(1);
            if (!lever && since * step > 0.6 && tel("engine.speed") > 0.95 * red)
                ++c.shiftUp, since = 0;
            out.gears = std::max(out.gears, static_cast<int>(std::lround(tel("car.gear"))));
            out.any = std::max(out.any, std::fabs(tel("car.clutchSlip")) * 9.549296585513721);
            const tee::ui::RpmBar& bar = frame.rpmBar();
            if (std::isfinite(bar.heldRpm()))
            {
                out.seconds += step;
                out.most = std::max(out.most, tel("engine.speed") * 9.549296585513721 - bar.heldRpm());
                seen(bar.heldRpm(), tel("car.speed"), static_cast<int>(std::lround(tel("car.gear"))));
            }
        }
        out.kmh = tel("car.speed") * 3.6;
        return out;
    }

    // Fails under: AppFrame's setSlip gone; asked of any state but 3; the slip in rad/s, or of the other sign; asked of a
    // converter's slip; the simulator calling a shift's closing a slip.
    BUILD_TEST(clutchSlips, "build.car.slip")
    {
        // The four-rotor on the reference's car slips for most of its pull: the gearbox's end of the hatching is the road's
        // speed in that gear.
        std::vector<std::string> notes;
        std::string error;
        tee::Build rotary(rig.sim->fields());
        CHECK_MSG(rotary.loadFile(std::filesystem::path(TEE_UI_BUILDS_DIR) / "engines/rotary-4.json", tee::BuildPart::Whole, notes, error), error);
        const tee::ui::PlayedCar car = rig.car.of(rig.sim, rotary);
        CHECK(!car.overall.empty());
        double off = 0.0;
        int last = 0, held = 0;
        const Shown four = pull(rig, "engines/rotary-4", 8.0, [&](double rpm, double v, int g) {
            held = g == last ? held + 1 : 0;   // (not over a shift: the gear in the block is the one asked for)
            last = g;
            if (held > 12 && v > 8.0 && g >= 1 && g <= static_cast<int>(car.overall.size()))
                off = std::max(off, std::fabs(rpm / (v / car.radius * car.overall[static_cast<std::size_t>(g - 1)] * 9.549296585513721) - 1.0));
        });
        std::printf("  engines/rotary-4: %.2f s of 8.00 slipping, %.0f rpm at most, the road's end %.1f %% off, %d gears\n", four.seconds, four.most, 100.0 * off, four.gears);
        CHECK_MSG(four.seconds > 3.0 && four.most > 1000.0 && off > 0.0 && off < 0.2, "the slip shown");
        // Clutches that hold, on both cars, through the pull-away and the shifts near the redline, which take the hot hatch's
        // and the roadster's up to 1.6 s to close (VER-E's find: the simulator's first word for it had them slipping there);
        // and a converter, which slips by design: never.
        for (const char* const name : { "default", "archetypes/hot-hatch-16-16v", "archetypes/twin-cam-roadster-18", "archetypes/big-block-74-pushrod-v8" })
        {
            const Shown s = pull(rig, name, 10.0, [](double, double, int) {});
            std::printf("  %s: %.2f s, %d gears, %.0f km/h, %.0f rpm of slip not shown\n", name, s.seconds, s.gears, s.kmh, s.any);
            CHECK_MSG(s.seconds == 0.0 && s.gears >= 2 && s.kmh > 80.0 && s.any > 500.0, name);
        }
        return 0;
    }
}
