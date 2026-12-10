// Item 20 (card N2, on D2's sources, docs/handoffs/d2-x059-sources.md): a governed diesel's reference turbo is matched at
// its rated speed, so its torque at the low end of its plateau stands with its peak. The class: the Scania DC16 16.4 L
// V8, rated 1900 rpm, whose published full-load torque is flat from 925-1000 to 1325-1450 rpm (SCA0837, 2022: "Max.
// torque: 2800 Nm at 925-1325 r/min", the 590's "3050 Nm at 925-1350"), so 1200 rpm makes its peak. diesel-v8-truck is
// built in that class (16.35 L V8, rated 1900 rpm). Matched at the reference's redline (idle + 1500, 2343 rpm, 23 % past
// rated) its turbo spooled late and 1200 rpm made 0.86 of the peak; matched at rated, 0.99 (D2's scratch, 10 Dec).
#include "Bench.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstdio>
#include <memory>
#include <string>
#include <vector>

TEST_CASE("calibration boost: a governed diesel's reference turbo is matched at its rated speed (the V8 truck's plateau)",
          "[calibration][boost][warn]")
{
    std::string errors;
    const std::shared_ptr<tee::Sim> sim = tee::calib::compileSim(errors);
    INFO(errors);
    REQUIRE(sim != nullptr);
    std::vector<tee::calib::Row> rows;
    std::string error;
    // (full pedal on the engine dyno: 4 s warm-up at 1200 rpm (the throttle open for its last 2 s), then each speed 2 s
    // and read over 0.5 s: the spool's lag is what the match moves, and the share at 1200 is against the most of the two
    // speeds, the plateau's 1600. Measured by harness on this protocol, 10 Dec: matched at the reference's redline 0.841,
    // at item 19's high idle 0.944, at the rated speed 0.987)
    REQUIRE(tee::calib::dyno(sim, "content/builds/diesel-v8-truck.json", {1200.0, 1600.0}, {}, {"engine.torque", "boost.pressure"},
                             rows, error, 2.0, 0.5, 4.0));
    INFO(error);
    const double low = rows[0].at("engine.torque");
    const double peak = std::max(low, rows[1].at("engine.torque"));
    std::printf("diesel-v8-truck, full pedal: 1200 rpm %.0f N m (%.1f kPa), 1600 rpm %.0f N m (%.1f kPa): share %.3f\n", low,
                rows[0].at("boost.pressure") / 1000.0, rows[1].at("engine.torque"), rows[1].at("boost.pressure") / 1000.0,
                low / peak);
    // (the class makes 1.00 there; 0.95 its least, a reasoned margin: matched at the redline it read 0.841 here)
    CHECK(low / peak > 0.95);
}
