// tests/ui/build/LobeLawTests.cpp: the lobe VALVES draws is the one the engine runs (package IE-C): Lobe::build
// (ui/views/valves/ValvesModel.cpp) against sim/valvetrain/cam.fm's CamShape, the simulator's own code compiled and called.
//
//   ui.build.lobe.law   lobes made as asked, and lobes whose ramps cannot be made (docs/handoffs/s1-seat-duration.md): the
//                       ramp's k, the span and the lift through the event, the same in both. A change to the one's solve
//                       without the other's fails here.
#include "build/BuildKit.h"

#include "views/valves/ValvesModel.h"

#include "tee/Instance.h"
#include "tee/Program.h"
#include "tee/Schema.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace
{
    BUILD_TEST(lobeLawTest, "build.lobe.law")
    {
        tee::Program& prog = rig.sim->program();
        std::string error;
        const auto schema = tee::Schema::of(prog.fminus(), "CamShape", error);
        CHECK_MSG(schema != nullptr, error);
        const auto* module = prog.fminus().module("CamShape");
        auto* request = prog.function<void(void*, float, float, float, float, float)>("CamShape::request", error);
        auto* build = prog.function<void(void*)>("CamShape::build", error);
        auto* lift01 = prog.function<float(void*, float)>("CamShape::lift01", error);
        CHECK_MSG(module != nullptr && request != nullptr && build != nullptr && lift01 != nullptr, error);
        if (schema == nullptr || module == nullptr || request == nullptr || build == nullptr || lift01 == nullptr)
            return 0;
        struct Cam
        {
            double seat, oneMm, lift, fat;
        };
        for (const Cam& m : { // as asked: the roadster, the big block, a race lobe, a full one
                              Cam{ 240, 204, 8.6, 0.5 }, Cam{ 275.9, 239.1, 11.7, 0.5 }, Cam{ 300, 268, 14, 0.7 }, Cam{ 240, 230, 10, 1 },
                              // ramps gentler than there are
                              Cam{ 264, 204, 8.6, 0.5 }, Cam{ 300, 204, 8.6, 0.5 }, Cam{ 240, 190, 10, 0 },
                              // steeper than there are: at the edge, past it, far past it; and a pointed lobe under its peak
                              Cam{ 240, 222.5, 8.6, 0.5 }, Cam{ 240, 223, 8.6, 0.5 }, Cam{ 240, 225, 8.6, 0.5 }, Cam{ 216, 204, 8.6, 0.5 },
                              Cam{ 240, 238, 8.6, 0.5 }, Cam{ 240, 209, 8.6, 0 }, Cam{ 240, 210, 10, 0 } })
        {
            tee::Instance cam(*module);
            request(cam.data(), static_cast<float>(m.seat), static_cast<float>(m.oneMm), static_cast<float>(m.lift * 1e-3), 470.0f, static_cast<float>(m.fat));
            build(cam.data());
            tee::ui::valves::Lobe drawn;
            drawn.durSeat = m.seat;
            drawn.dur1mm = m.oneMm;
            drawn.lift = m.lift * 1e-3;
            drawn.centre = 470.0;
            drawn.fat = m.fat;
            drawn.build();
            const std::string which = std::to_string(m.seat) + " / " + std::to_string(m.oneMm) + " at " + std::to_string(m.lift) + " mm, " + std::to_string(m.fat);
            double k = 0.0, span = 0.0;
            CHECK_MSG(cam.read(*schema, "k", k, error) && cam.read(*schema, "span", span, error), error);
            CHECK_MSG(std::fabs(drawn.span - span) < 0.1, which + ": a span of " + std::to_string(drawn.span) + " drawn, " + std::to_string(span) + " run");
            double worst = 0.0;
            for (double s = 0.0; s <= 0.5 * span; s += 0.5)
                worst = std::max(worst, std::fabs(drawn.lift01(drawn.centre - 0.5 * span + s) - static_cast<double>(lift01(cam.data(), static_cast<float>(s)))));
            CHECK_MSG(worst * m.lift < 0.005, which + ": the drawn lift is " + std::to_string(worst * m.lift) + " mm off the one run (k "
                                                  + std::to_string(drawn.k) + " drawn, " + std::to_string(k) + " run)");
        }
        // A lobe with no 1 mm duration stated is no cam of the simulator's to match (it always has one): it keeps the
        // reference's ramp as the solve leaves it, and is never the one made for ramps too short.
        for (const double fat : { 0.0, 0.5, 1.0 })
        {
            tee::ui::valves::Lobe none;
            none.durSeat = 60.0;
            none.lift = 0.002;
            none.centre = 470.0;
            none.fat = fat;
            none.build();
            tee::ui::valves::Lobe stated = none;
            stated.dur1mm = none.durSeat * 212.0 / 231.0;   // the same ratio, asked for: too short a ramp for this lobe
            stated.build();
            CHECK_MSG(stated.k < 10.0 && none.k > 50.0, "fatness " + std::to_string(fat) + ": k " + std::to_string(none.k) + " with none stated, " + std::to_string(stated.k) + " stated");
        }
        return 0;
    }
}
