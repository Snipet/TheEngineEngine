// tests/sim/exhaust/BangFlameTest.cpp: the pipe's flame in a slug past Metghalchi and Keck's burned-share fit (N1's
// mend (iii) of docs/handoffs/n1-overrun-bangs.md, G's): a slug already burning keeps the fit's edge, one lit does not
#include "Rig.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdio>
#include <string>

TEST_CASE("a slug that left its cylinder alight burns in the pipe past the fit's burned share; one lit there does not (N1's (iii))",
          "[exhaust][bang]")
{
    tee::Program& p = tee::test::exhaust::program();
    std::string error;
    const auto* module = p.fminus().module("XTest");
    REQUIRE(module != nullptr);
    static tee::Instance* inst = new tee::Instance(*module);
    auto fn = p.function<float(void*, float, int)>("XTest::slugBurn", error);
    INFO(error);
    REQUIRE(fn != nullptr);
    const float alight60 = fn(inst->data(), 0.6f, 1);
    const float alight30 = fn(inst->data(), 0.3f, 1);
    const float lit60 = fn(inst->data(), 0.6f, 0);
    const float lit20 = fn(inst->data(), 0.2f, 0);
    const float alight20 = fn(inst->data(), 0.2f, 1);
    std::printf("slug burn (s): alight at 0.6 %.5f, at 0.3 %.5f; lit at 0.6 %.5f; at 0.2 lit %.5f, alight %.5f\n", alight60,
                alight30, lit60, lit20, alight20);
    CHECK(alight60 > 0.0f);          // before: -1, its heat swept unburned
    CHECK(alight60 == alight30);     // the fit's edge, held
    CHECK(lit60 == -1.0f);           // a kernel past the dilution's limit: none
    CHECK(lit20 > 0.0f);             // inside the fit, both alike in speed (a slug alight has two fronts: shorter)
    CHECK(alight20 > 0.0f);
}
