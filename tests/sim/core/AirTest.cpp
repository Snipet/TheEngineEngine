// tests/sim/core/AirTest.cpp: item 15 stage 1, the outside air's pressure (spec.env.pressure) handed to every part
// that reads it (Engine::airToParts, sim/engine.fm). At a stated 70 kPa, the engine running, each part holds the
// stated value. A part handed 0 reads the reference's 101325 through its guard (outside()), so each
// check below fails, by name, when that part's line in airToParts hands it 0. Whole-engine cases ([engine]): one
// process, the kept player (Engine.h).
#include "Engine.h"

#include <cstdio>
#include <string>

using tee::test::core::Bench;

namespace
{
constexpr double kThin = 70000.0;   // a stated outside, about 3000 m
}

TEST_CASE("item 15: every part that reads the outside air holds the stated pressure", "[core][engine][air]")
{
    Bench b("default");
    b.write("spec.env.pressure", kThin);
    b.start(0.5);   // (a stopped engine takes a pressure written while stopped only at the key: its 16-sample steps
                    // and their hand-off run once it turns)
    // the hand-off, one line of airToParts each: a part handed 0 fails here, the part named
    for (const char* part : {"cyl[0].pAmb", "cyl[0].vE.pAmb", "cyl[0].vI.pAmb", "wall.pAmb", "intk.pAmb", "exh.pAmb",
                             "exh.b.pAmb", "exh.b.vLaw.pAmb", "ecu.pAmb", "hd.pAmb", "air.pAmb"})
    {
        INFO(part);
        CHECK(b.field(part) == kThin);
    }
    // what Engine sets every 16 samples: the air box of a build with the reference's boost at zero is the outside
    std::printf("item 15 at %.0f Pa, running: the box %.1f Pa, the plenum %.1f Pa\n", kThin, b.field("intk.pBox"), b.field("intk.pPlenum"));
    CHECK(b.field("intk.pBox") == kThin);
}

TEST_CASE("item 15: a two-stroke's cylinders are handed the stated pressure", "[core][engine][air]")
{
    Bench b("engines/two-stroke-mx125");
    b.write("spec.env.pressure", kThin);
    b.start(0.5);
    std::printf("item 15 at %.0f Pa, the two-stroke running: the pressure its last step was handed %.1f Pa\n", kThin,
                b.field("two.pAirSeen"));
    CHECK(b.field("two.pAirSeen") == kThin);
}
