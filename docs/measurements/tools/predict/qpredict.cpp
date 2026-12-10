// docs/measurements/tools/predict/qpredict.cpp: for q-window-costs.md. One predictor curve (tee::predictCurve) of a
// build on one thread with chosen PredictOptions, timed, its points' cycles counted, its peaks printed: where a GARAGE
// card's time goes, and whether fewer points or a looser settle keep the peaks within 1 %.
//   qpredict <build.json> [points=16] [coarse=6] [tolerance=0.01] [minCycles=3] [innerRate=0] [maxCycles=14]
#include "tee/Build.h"
#include "tee/Clock.h"
#include "tee/Predict.h"
#include "tee/Sim.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>

int main(int argc, char** argv)
{
    if (argc < 2)
        return 2;
    std::string errors;
    tee::Sim::Options so;
    auto sim = tee::Sim::compile(std::string(TEE_SOURCE_DIR) + "/sim", so, errors);
    if (!sim)
    {
        std::fprintf(stderr, "%s\n", errors.c_str());
        return 1;
    }
    tee::Build build(sim->fields());
    std::vector<std::string> warnings;
    if (!build.loadFile(argv[1], tee::BuildPart::Whole, warnings, errors))
    {
        std::fprintf(stderr, "%s\n", errors.c_str());
        return 1;
    }
    tee::PredictOptions o;
    o.threads = 1;
    if (argc > 2) o.points = std::atoi(argv[2]);
    if (argc > 3) o.coarse = std::atoi(argv[3]);
    if (argc > 4) o.tolerance = std::atof(argv[4]);
    if (argc > 5) o.minCycles = std::atoi(argv[5]);
    if (argc > 6) o.innerRate = std::atof(argv[6]);
    if (argc > 7) o.maxCycles = std::atoi(argv[7]);
    std::shared_ptr<tee::Sim> inner;
    if (o.innerRate > 0.0)
        inner = tee::simAtInnerRate(sim, o.innerRate, errors);
    tee::PredictCurve c;
    const double c0 = tee::threadCpuSeconds();
    const auto t0 = std::chrono::steady_clock::now();
    if (!tee::predictCurve(sim, build, o, c, errors, nullptr, inner))
    {
        std::fprintf(stderr, "%s\n", errors.c_str());
        return 1;
    }
    const double wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    double pt = 0, pp = 0, st = 0, sp = 0;
    int cyc = 0, uns = 0;
    for (const auto& p : c.points)
    {
        cyc += p.cycles;
        uns += p.settled ? 0 : 1;
        if (p.torque > pt) { pt = p.torque; st = p.speed; }
        if (p.power > pp) { pp = p.power; sp = p.speed; }
    }
    std::printf("points %zu coarse %d tol %.3f minCyc %d rate %.0f: wall %.2f s (this thread's cpu %.2f s), engine "
                "%.2f s simulated, cycles %d, unsettled %d; peak torque %.1f N m at %.0f rpm, peak power %.2f kW at %.0f "
                "rpm\n",
                c.points.size(), o.coarse, o.tolerance, o.minCycles, c.innerRate, wall, tee::threadCpuSeconds() - c0,
                c.simulatedSeconds, cyc, uns, pt, st * 9.5492966, pp / 1000.0, sp * 9.5492966);
    for (const auto& p : c.points)
        std::printf("  %6.0f rpm  %7.1f N m  %6.2f kW  cycles %2d%s\n", p.speed * 9.5492966, p.torque, p.power / 1000.0,
                    p.cycles, p.settled ? "" : " (unsettled)");
    return 0;
}
