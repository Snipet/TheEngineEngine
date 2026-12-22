// tests/host/alone/PeakPlaceAlone.cpp: tee/PeakPlace.h included alone, in a program that does not link the host
// (tee_host): it must compile and link with the standard library and Catch2 only, as the interface's views include it.
// And its bridge's count from a curve's own step (peakBridge).
#include "tee/PeakPlace.h"

#include <catch2/catch_test_macros.hpp>

#include <vector>

namespace
{
    std::vector<double> gridOf(double fromRpm, double stepRpm, int n)
    {
        std::vector<double> speeds;
        for (int i = 0; i < n; ++i)
            speeds.push_back((fromRpm + stepRpm * i) * 3.14159265358979323846 / 30.0);
        return speeds;
    }
}

TEST_CASE("PeakPlace.h alone: peakPlace on plain lists, no host linked", "[peak]")
{
    const tee::PeakPlace p = tee::peakPlace({100.0, 200.0, 300.0, 400.0}, {5.0, 6.0, 5.95, 4.0});
    REQUIRE(p.found);
    CHECK(p.speed == 200.0);
    REQUIRE(p.spans.size() == 1);
    CHECK(p.spans[0].from == 200.0);
    CHECK(p.spans[0].to == 300.0);
}

TEST_CASE("peakBridge: the bridge's width (540 rpm) as a count of points on a curve's own step, held to 0..2", "[peak]")
{
    CHECK(tee::peakBridge(gridOf(5000.0, 145.0, 12)) == 2);
    CHECK(tee::peakBridge(gridOf(5000.0, 176.0, 12)) == 2);
    CHECK(tee::peakBridge(gridOf(5000.0, 530.0 / 3.0, 12)) == 2);   // 176.67: the reason for 540, not 530
    CHECK(tee::peakBridge(gridOf(5000.0, 180.0, 12)) == 2);         // exactly three steps
    CHECK(tee::peakBridge(gridOf(5000.0, 181.0, 12)) == 1);
    CHECK(tee::peakBridge(gridOf(5000.0, 333.0, 12)) == 0);
    CHECK(tee::peakBridge(gridOf(5000.0, 650.0, 12)) == 0);
    CHECK(tee::peakBridge(gridOf(1000.0, 100.0, 12)) == 2);   // a fine grid: held to the ruled two
    CHECK(tee::peakBridge({}) == 0);
    CHECK(tee::peakBridge({500.0}) == 0);
    // the median step: one odd gap does not move it
    std::vector<double> g = gridOf(5000.0, 176.0, 12);
    g.erase(g.begin() + 5);
    CHECK(tee::peakBridge(g) == 2);
}
