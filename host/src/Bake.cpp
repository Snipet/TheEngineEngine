// host/src/Bake.cpp: the intake cam baked by a sweep of the fast dyno (Bake.h).
#include "tee/Bake.h"
#include "tee/FullRateProgram.h"
#include "tee/ThreadPriority.h"
#include "tee/PathText.h"

#include <nlohmann/json.hpp>
#include "tee/SimHost.h"
#include "tee/Timeline.h"
#include "tee/Warm.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <cstring>
#include <limits>

namespace tee
{
    namespace
    {
        // The fields that move the intake cam's best advance (Bake.h, intakeCamKey): the valvetrain whole (lobes,
        // centres, phaser ranges, the stages and their lobes), the intake, the exhaust, the boost, the engine's
        // geometry, the fuel. Hidden fields never (the heat-settle counters the dynos bump, the keys); the ECU's maps
        // never (the cam map is the result; the spark is carried by knockLimitBaseKey). Over-including costs a bake,
        // never a wrong map
        // The fuel's octane as a free number (N1's, the owner's "a free number": 0 the grade's own, else the pump's AKI).
        // In both keys, but only when not 0, so a build at the grade's own octane keys as it did before the field.
        constexpr const char* kOctaneField = "spec.fuel.octane";
        bool zeroOptional(const Build& build, const std::string& path, int field)
        {
            if (path != kOctaneField)
                return false;
            for (const double v : build.values(field))
                if (v != 0.0)
                    return false;
            return true;
        }

        bool movesCam(const FieldInfo& f)
        {
            if (f.hidden || f.block != "spec")
                return false;
            for (const char* prefix : {"spec.valve.", "spec.intake.", "spec.exhaust.", "spec.boost.", "spec.engine."})
                if (f.path.rfind(prefix, 0) == 0)
                    return true;
            return f.path == "spec.fuel.kind" || f.path == "spec.fuel.grade" || f.path == kOctaneField;
        }

        // The baked knock-limit table's retard at a speed (rad/s) and a manifold pressure (Pa), as the simulator reads
        // it (sim/combustion/combustion.fm: only with the spark on its formula, ecu.maps.sparkAuto, and the table
        // baked, knockLimitAuto 0; sim/spec/tables.fm Map16::at, bilinear, the edges outside the grid; never below 0).
        // 0 when there is none
        struct SparkTable
        {
            bool on = false;
            std::vector<double> x, y;
            std::vector<std::vector<double>> z;

            explicit SparkTable(const Build& build)
            {
                const int fi = build.fieldOf("ecu.maps.knockLimit");
                if (fi < 0 || build.fieldOf("ecu.maps.knockLimitAuto") < 0 || build.fieldOf("ecu.maps.sparkAuto") < 0)
                    return;
                if (build.get("ecu.maps.knockLimitAuto") != 0.0 || !(build.get("ecu.maps.sparkAuto") > 0.5))
                    return;
                const FieldInfo& f = build.fields().all()[static_cast<std::size_t>(fi)];
                const std::vector<double>& v = build.values(fi);
                auto leaf = [&](const char* name) {
                    std::size_t at = 0;
                    for (const FieldInfo::Leaf& l : f.leaves)
                    {
                        if (l.name == name)
                            return at;
                        at += l.count;
                    }
                    return static_cast<std::size_t>(-1);
                };
                const std::size_t ox = leaf("x"), oy = leaf("y"), oz = leaf("z"), onx = leaf("nx"), ony = leaf("ny");
                if (ox == std::size_t(-1) || oy == std::size_t(-1) || oz == std::size_t(-1) || onx == std::size_t(-1)
                    || ony == std::size_t(-1) || onx >= v.size() || ony >= v.size())
                    return;
                const int nx = std::clamp(static_cast<int>(v[onx]), 0, 16), ny = std::clamp(static_cast<int>(v[ony]), 0, 16);
                if (nx <= 0 || ny <= 0)
                    return;
                x.assign(v.begin() + static_cast<std::ptrdiff_t>(ox), v.begin() + static_cast<std::ptrdiff_t>(ox + nx));
                y.assign(v.begin() + static_cast<std::ptrdiff_t>(oy), v.begin() + static_cast<std::ptrdiff_t>(oy + ny));
                z.assign(static_cast<std::size_t>(nx), std::vector<double>(static_cast<std::size_t>(ny), 0.0));
                for (int i = 0; i < nx; ++i)
                    for (int j = 0; j < ny; ++j)
                        z[i][j] = v[oz + static_cast<std::size_t>(i) * 16 + static_cast<std::size_t>(j)];
                on = true;
            }

            static int cell(const std::vector<double>& axis, double u, double& frac)
            {
                frac = 0.0;
                const int k = static_cast<int>(axis.size());
                if (k <= 1 || u <= axis[0])
                    return 0;
                if (u >= axis[k - 1])
                {
                    frac = 1.0;
                    return k - 2;
                }
                int i = 0;
                while (i < k - 2 && u >= axis[i + 1])
                    ++i;
                const double span = axis[i + 1] - axis[i];
                frac = span > 0.0 ? (u - axis[i]) / span : 0.0;
                return i;
            }

            double at(double speed, double manifold) const
            {
                if (!on || !std::isfinite(manifold))
                    return 0.0;
                double fx = 0.0, fy = 0.0;
                const int i = cell(x, speed, fx), j = cell(y, manifold / 101325.0, fy);
                const int i1 = x.size() > 1 ? i + 1 : i, j1 = y.size() > 1 ? j + 1 : j;
                const double a = z[i][j] * (1.0 - fy) + z[i][j1] * fy;
                const double b = z[i1][j] * (1.0 - fy) + z[i1][j1] * fy;
                return std::fmax(a * (1.0 - fx) + b * fx, 0.0);
            }
        };
    } // namespace

    namespace
    {
        // intakeCamKey, or with no program (`sim` null) intakeCamFieldsKey: the same fields, the program left out
        std::int64_t camKeyOf(const Build& build, const Sim* sim)
        {
        std::uint64_t h = 1469598103934665603ull;
        const auto mixIn = [&h](const void* data, std::size_t n) {
            const unsigned char* b = static_cast<const unsigned char*>(data);
            for (std::size_t i = 0; i < n; ++i)
            {
                h ^= b[i];
                h *= 1099511628211ull;
            }
        };
        const std::uint64_t program = sim != nullptr ? sim->bakeHash() : 0x6669656c64730000ull;   // ("fields")
        mixIn(&program, sizeof program);
        const int version = kCamBakeVersion;   // (the bake's own rules: a map baked by older rules reads stale)
        mixIn(&version, sizeof version);
        const auto& all = build.fields().all();
        for (std::size_t i = 0; i < all.size(); ++i)
        {
            if (!movesCam(all[i]) || zeroOptional(build, all[i].path, static_cast<int>(i)))
                continue;
            mixIn(all[i].path.data(), all[i].path.size());
            for (const double v : build.values(static_cast<int>(i)))
                mixIn(&v, sizeof v);
        }
        // the spark the cam was chosen on (C's: the knock key without the cam maps, so a re-spark after the cam leaves
        // the cam current and the two bakes end)
        const std::int64_t spark = sim != nullptr ? knockLimitBaseKey(build, *sim) : knockLimitBaseFieldsKey(build);
        mixIn(&spark, sizeof spark);
        return static_cast<std::int64_t>(h & 0x7fffffffull);
        }
    } // namespace

    std::int64_t intakeCamKey(const Build& build, const Sim& sim)
    {
        return camKeyOf(build, &sim);
    }

    std::int64_t intakeCamFieldsKey(const Build& build)
    {
        return camKeyOf(build, nullptr);
    }

    bool intakeCamCurrent(const Build& build, const Sim& sim)
    {
        if (build.fieldOf("ecu.maps.camIn") < 0 || build.fieldOf("ecu.maps.camInAuto") < 0
            || build.fieldOf("ecu.maps.camInKey") < 0)
            return false;
        return build.get("ecu.maps.camInAuto") == 0.0
               && static_cast<std::int64_t>(build.get("ecu.maps.camInKey")) == intakeCamKey(build, sim);
    }

    namespace
    {
        // The air every bake measures in, whatever the build states (the lead's ruling, 26 Nov: the standard day every
        // shipped build states already; docs/handoffs/c-host-tools.md, the X-046 note): a table read by absolute load
        // serves every stated air, and a hot day is the knock control's to hear, as on a car mapped at standard
        // conditions. spec.env is in no key, so the keys do not move. A copy of `build` at that air.
        constexpr double kBakeAirPressure = 101325.0;   // Pa
        constexpr double kBakeAirTemperature = 288.15;  // K, 15 C
        bool atBakeAir(const Build& build, Build& out, std::string& error)
        {
            std::vector<std::string> warnings;
            if (!out.load(build.save(), BuildPart::Whole, warnings, error))
                return false;
            if (out.fieldOf("env.pressure") >= 0)
                out.set("env.pressure", kBakeAirPressure);
            if (out.fieldOf("env.temperature") >= 0)
                out.set("env.temperature", kBakeAirTemperature);
            return true;
        }
    } // namespace

    namespace
    {
        bool bakeIntakeCamAt(const std::shared_ptr<Sim>& sim, const Build& build, const CamBakeOptions& options,
                             CamBakeResult& result, std::string& error, const std::atomic<bool>* cancel);
        bool bakeKnockLimitAt(const std::shared_ptr<Sim>& sim, const Build& build, const KnockBakeOptions& options,
                              KnockBakeResult& result, std::string& error, const std::atomic<bool>* cancel);
        bool checkIdleAt(const std::shared_ptr<Sim>& sim, const Build& build, const std::filesystem::path& scenarios,
                         IdleCheck& result, std::string& error);
    } // namespace

    bool bakeIntakeCam(const std::shared_ptr<Sim>& sim, const Build& build, const CamBakeOptions& options,
                       CamBakeResult& result, std::string& error, const std::atomic<bool>* cancel)
    {
        Build atAir(build.fields());
        return atBakeAir(build, atAir, error) && bakeIntakeCamAt(sim, atAir, options, result, error, cancel);
    }

    bool bakeKnockLimit(const std::shared_ptr<Sim>& sim, const Build& build, const KnockBakeOptions& options,
                        KnockBakeResult& result, std::string& error, const std::atomic<bool>* cancel)
    {
        Build atAir(build.fields());
        return atBakeAir(build, atAir, error) && bakeKnockLimitAt(sim, atAir, options, result, error, cancel);
    }

    bool checkIdle(const std::shared_ptr<Sim>& sim, const Build& build, const std::filesystem::path& scenarios,
                   IdleCheck& result, std::string& error)
    {
        Build atAir(build.fields());
        return atBakeAir(build, atAir, error) && checkIdleAt(sim, atAir, scenarios, result, error);
    }

    namespace
    {
    bool bakeIntakeCamAt(const std::shared_ptr<Sim>& sim, const Build& build, const CamBakeOptions& options,
                         CamBakeResult& result, std::string& error, const std::atomic<bool>* cancel)
    {
        const auto t0 = std::chrono::steady_clock::now();
        result = CamBakeResult{};
        result.key = intakeCamKey(build, *sim);
        if (build.fieldOf("valve.inCentre") < 0 || build.fieldOf("valve.inPhaseRange") < 0)
        {
            error = "the program has no intake phaser to hold (spec.valve.inCentre, inPhaseRange)";
            return false;
        }
        const double range = build.get("valve.inPhaseRange");
        if (!(range > 0.0))
        {
            error = "the build's intake phaser has no range (spec.valve.inPhaseRange 0): nothing to sweep";
            return false;
        }
        result.parkedCentre = build.get("valve.inCentre");
        // The phaser turns the whole camshaft: a two-stage cam's second intake lobe with the first (valvetrain/lab.fm:
        // shiftOf, both intake lobes by -phase), so an advance moves both centrelines. Moved alone, the first lobe's
        // left every row above the stage speed on the same second lobe: the turbo four's rows flat to 0.5 % from 3131
        // rpm (its stage at 3100), the map's choice a coin there, and the map then moved the second lobe for real (P's
        // held steps at 6500 rpm: 284 / 240 / 207 N m at 6 / 36.7 / 50 degrees, where the bake read 280 to 286 at all)
        const bool secondLobe = build.fieldOf("valve.inCentreB") >= 0;
        const double parkedB = secondLobe ? build.get("valve.inCentreB") : 0.0;
        const auto centreAt = [&](Build& b, double advance) {
            b.set("valve.inCentre", result.parkedCentre - advance);
            if (secondLobe)
                b.set("valve.inCentreB", parkedB - advance);
        };
        // The spark a cell gives up, reported (CamBakeResult::knock): knock control's retard plus the baked knock-limit
        // table's cell at the point, read at its speed and manifold as the simulator reads it. Not a gate (the lead's
        // ruling, 25 Nov, from C's trace of P's knock-limit pass): each cell's torque is already measured at the spark
        // the engine can run there, so the bake chooses on knock-limited torque, as a calibrator does. The gate it
        // replaced (a cell set aside when control's retard rose 2 degrees over parked's) was fooled by a spark table:
        // the table does the retarding, control reads 0, and the table's cell knows the speed and load, not the cam
        // (the economy four at 1786 rpm gave up 7.2 degrees at every advance on its table; alone the gate stopped it at
        // 10 to 15 degrees, 123 N m, where 30 to 35 made 129.6 knock-limited)
        const SparkTable table(build);
        const double nan = std::numeric_limits<double>::quiet_NaN();
        PredictOptions base = options.predict;
        base.topPointRpm = 0.0;   // the grid is the bake's own (its rows' speeds; no top point)
        const std::size_t manAt = base.fields.size();
        if (table.on)
            base.fields.push_back("engine.manifold");
        auto givenUp = [&](const PredictPoint& p) {
            const double m = manAt < p.fields.size() ? p.fields[manAt] : nan;
            return p.knockRetard + (table.on ? table.at(p.speed, m) : 0.0);
        };
        // A cell's torque and its standard error (the lead's ruling, 25 Nov, card N1's measure): an unknocked point is
        // reported as the mean of its last two cycles, and the cycle-to-cycle scatter (the heat's sigma, 0.5 to 0.8 % a
        // cycle on the economy four at 4786 rpm) gives that mean some +-0.5 %, so neighbouring cells zigzagged by up to
        // 2 % and the peak hopped (30 / 35 / 40 degrees 135.0 / 134.0 / 136.8). The mean of its last `cycles` counted
        // cycles (PredictPoint::history) is smooth there (134.7 to 138.0 over 25 to 45 degrees); its standard error is the
        // cell's own floor. A knock-limited or boost-hunting point keeps the predictor's mean over whole windows (no
        // error: the row's constant floor stands). A fault or a limiter point is missing
        const auto cellOf = [&](const PredictPoint& p, double& se) {
            se = nan;
            if (!p.valid || p.limited)
                return nan;
            const std::size_t n = static_cast<std::size_t>(std::max(options.cycles, 0));
            if (p.knockLimited || p.boostHunting || n < 3 || p.history.size() < n + 2)
                return p.torque;
            double sum = 0.0, sq = 0.0;
            for (std::size_t i = p.history.size() - n; i < p.history.size(); ++i)
                sum += p.history[i];
            const double mean = sum / static_cast<double>(n);
            for (std::size_t i = p.history.size() - n; i < p.history.size(); ++i)
                sq += (p.history[i] - mean) * (p.history[i] - mean);
            se = std::sqrt(sq / static_cast<double>(n - 1) / static_cast<double>(n));
            return mean;
        };
        // (a point on the rev limiter, PredictPoint::limited, card C's: its torque is no measure, so a missing cell,
        // as a fault's, wherever the bake reads one)
        const double step = std::max(options.step, 1.0);
        for (double a = 0.0; a <= range + 1e-9; a += step)
            result.advances.push_back(a);
        // A curve must be whole: a row the rest index by speed. predictCurve says a cancel by returning false; this is
        // the bake's own guard besides (a curve of another number of points is an error, never a row to index)
        const auto whole = [&](const PredictCurve& curve, std::size_t want) {
            if (curve.points.size() == want)
                return true;
            error = cancel != nullptr && cancel->load() ? "cancelled"
                                                         : "a cam bake's curve came back with " + std::to_string(curve.points.size())
                                                               + " of its " + std::to_string(want) + " points";
            return false;
        };

        // the points still to measure as now known, said before each phase (CamBakeOptions::onPlan): the grid's; the
        // stage rows', the rows between rows', the half steps' and the acceptance's are known when each begins
        const auto plan = [&](std::size_t points) {
            if (options.onPlan)
                options.onPlan(static_cast<int>(points));
        };
        // A curve with the phaser held still at `advance`, at `speeds` (empty: the options' own): no range, both lobes'
        // centrelines moved earlier by it (centreAt). Every cell of the bake is measured through it, the grid's, the
        // stage's rows and the refine passes' alike (VER, 24 Dec: the third site could be put back to the first lobe
        // alone and no case saw it; one function, one line)
        auto heldCurve = [&](double advance, const std::vector<double>& speeds, PredictCurve& curve) {
            Build held(build.fields());   // (a copy by its file: never the original's link to a host)
            std::vector<std::string> warnings;
            if (!held.load(build.save(), BuildPart::Whole, warnings, error))
                return false;
            held.set("valve.inPhaseRange", 0.0);
            centreAt(held, advance);
            PredictOptions po = base;
            if (!speeds.empty())
                po.speeds = speeds;
            return predictCurve(sim, held, po, curve, error, cancel);
        };
        plan(result.advances.size()
             * (base.speeds.empty() ? static_cast<std::size_t>(std::max(base.points, 2)) : base.speeds.size()));
        for (const double advance : result.advances)
        {
            if (cancel != nullptr && cancel->load())
            {
                error = "cancelled";
                return false;
            }
            PredictCurve curve;
            if (!heldCurve(advance, {}, curve))
                return false;
            // the grid's length from the options, not from the first curve (the lead's nit: a first curve taken on trust
            // would make its own length the rows'): every curve of the sweep exactly the grid's speeds
            const std::size_t gridPoints =
                base.speeds.empty() ? static_cast<std::size_t>(std::max(base.points, 2)) : base.speeds.size();
            if (!whole(curve, gridPoints))
                return false;
            if (result.speeds.empty())
                for (const PredictPoint& p : curve.points)
                    result.speeds.push_back(p.speed);
            std::vector<double> torque, knock, se;
            for (const PredictPoint& p : curve.points)
            {
                double e = 0.0;
                torque.push_back(cellOf(p, e));
                se.push_back(e);
                knock.push_back(givenUp(p));
            }
            result.torque.push_back(std::move(torque));
            result.torqueSe.push_back(std::move(se));
            result.knock.push_back(std::move(knock));
        }

        // a row at `speed` measured at every advance, inserted in order (the stage's rows)
        auto insertRows = [&](const std::vector<double>& at) {
            plan(result.advances.size() * at.size());
            std::vector<std::vector<double>> tAt(result.advances.size()), kAt(result.advances.size()),
                sAt(result.advances.size());
            for (std::size_t a = 0; a < result.advances.size(); ++a)
            {
                if (cancel != nullptr && cancel->load())
                {
                    error = "cancelled";
                    return false;
                }
                PredictCurve curve;
                if (!heldCurve(result.advances[a], at, curve) || !whole(curve, at.size()))
                    return false;
                for (const PredictPoint& p : curve.points)
                {
                    double e = 0.0;
                    tAt[a].push_back(cellOf(p, e));
                    sAt[a].push_back(e);
                    kAt[a].push_back(givenUp(p));
                }
            }
            for (std::size_t k = 0; k < at.size() && k < tAt.front().size(); ++k)
            {
                std::size_t pos = 0;
                while (pos < result.speeds.size() && result.speeds[pos] < at[k])
                    ++pos;
                result.speeds.insert(result.speeds.begin() + static_cast<std::ptrdiff_t>(pos), at[k]);
                for (std::size_t a = 0; a < result.advances.size(); ++a)
                {
                    result.torque[a].insert(result.torque[a].begin() + static_cast<std::ptrdiff_t>(pos), tAt[a][k]);
                    result.torqueSe[a].insert(result.torqueSe[a].begin() + static_cast<std::ptrdiff_t>(pos), sAt[a][k]);
                    result.knock[a].insert(result.knock[a].begin() + static_cast<std::ptrdiff_t>(pos), kAt[a][k]);
                }
            }
            return true;
        };
        // A build with two-stage cams (spec.valve.stages): each steady point already runs on the lobe the engine runs
        // at that speed (the stage switches itself in the predictor as on the road), but two rows either side of the
        // change would let the map blend the two lobes' advances across it: a row just below the change back down
        // (stageSpeed less its hysteresis) and one just above the change up, so the map steps there (N3, causes.md
        // B-3: the turbo four's advance on its short lobe and on its long one differ; baked on one, run on the other,
        // -6 %)
        if (options.stageRows && build.fieldOf("valve.stages") >= 0 && build.get("valve.stages") > 0.5
            && build.fieldOf("valve.stageSpeed") >= 0 && result.speeds.size() >= 2 && result.speeds.size() <= 14)
        {
            const double up = build.get("valve.stageSpeed");
            const double hyst = build.fieldOf("valve.stageHyst") >= 0 ? build.get("valve.stageHyst") : 0.0;
            std::vector<double> at;
            for (const double w : {(up - hyst) * 0.99, up * 1.01})
                if (w > result.speeds.front() && w < result.speeds.back())
                    at.push_back(w);
            if (!at.empty())
            {
                if (!insertRows(at))
                    return false;
                result.stageRows = static_cast<int>(at.size());
            }
        }

        // at each speed the most torque (each cell measured at the spark the engine can run there: knock-limited torque;
        // the lead's ruling, 25 Nov: no knock gate, see below)
        for (std::size_t s = 0; s < result.speeds.size(); ++s)
        {
            double bestT = -std::numeric_limits<double>::infinity(), bestA = 0.0;
            for (std::size_t a = 0; a < result.advances.size(); ++a)
            {
                const double t = result.torque[a][s];
                if (!std::isfinite(t))
                    continue;
                if (t > bestT)
                {
                    bestT = t;
                    bestA = result.advances[a];
                }
            }
            result.best.push_back(bestA);
            result.bestTorque.push_back(std::isfinite(bestT) ? bestT : std::numeric_limits<double>::quiet_NaN());
        }
        // between the rows: the map's interpolated advance against the better of its two neighbours' (above), at each
        // interval's quarter points (a tooth narrower than the grid's spacing falls anywhere between two rows: the V12's
        // at 2000 to 2100 rpm lay between its 1165 and 2256 rpm rows, the midpoint 1710 clear of it). Every cell is swept
        // there once (one curve a cell, as the grid's); the interpolated advance's torque is read between the two cells
        // about it. Where it loses more than midLoss, the point becomes a row with its own best cell, the worst first,
        // to the map's 16 rows
        for (int pass = 0; options.refine && pass < 3 && result.speeds.size() >= 2 && result.speeds.size() < 16; ++pass)
        {
            const int addedBefore = result.added;
            struct Probe
            {
                double speed, frac;
                std::size_t lo;
            };
            std::vector<Probe> probes;
            std::vector<double> at;
            for (std::size_t s = 0; s + 1 < result.speeds.size(); ++s)
                for (const double f : {0.25, 0.5, 0.75})
                {
                    probes.push_back({result.speeds[s] + f * (result.speeds[s + 1] - result.speeds[s]), f, s});
                    at.push_back(probes.back().speed);
                }
            plan(result.advances.size() * at.size());
            std::vector<std::vector<double>> tAt(result.advances.size()), kAt(result.advances.size()),
                sAt(result.advances.size());
            for (std::size_t a = 0; a < result.advances.size(); ++a)
            {
                if (cancel != nullptr && cancel->load())
                {
                    error = "cancelled";
                    return false;
                }
                PredictCurve curve;
                if (!heldCurve(result.advances[a], at, curve) || !whole(curve, at.size()))
                    return false;
                for (const PredictPoint& p : curve.points)
                {
                    double e = 0.0;
                    tAt[a].push_back(cellOf(p, e));
                    sAt[a].push_back(e);
                    kAt[a].push_back(givenUp(p));
                }
            }
            // the torque at advance adv at probe k: between the two cells about it
            auto torqueAt = [&](double adv, std::size_t k) {
                std::size_t i = 0;
                while (i + 1 < result.advances.size() && result.advances[i + 1] < adv)
                    ++i;
                if (i + 1 >= result.advances.size())
                    return tAt[i][k];
                const double f = (adv - result.advances[i]) / (result.advances[i + 1] - result.advances[i]);
                return tAt[i][k] + std::clamp(f, 0.0, 1.0) * (tAt[i + 1][k] - tAt[i][k]);
            };
            struct Add
            {
                double speed, loss, best, bestT;
                std::size_t k;
            };
            std::vector<Add> adds;
            const std::vector<double> gridBest = result.best;
            for (std::size_t k = 0; k < probes.size() && k < tAt.front().size(); ++k)
            {
                const Probe& pr = probes[k];
                const double aI = gridBest[pr.lo] + pr.frac * (gridBest[pr.lo + 1] - gridBest[pr.lo]);
                const double tI = torqueAt(aI, k);
                const double better = std::fmax(torqueAt(gridBest[pr.lo], k), torqueAt(gridBest[pr.lo + 1], k));
                double bestT = -std::numeric_limits<double>::infinity(), bestA = 0.0;
                for (std::size_t a = 0; a < result.advances.size(); ++a)
                {
                    const double t = tAt[a][k];
                    if (!std::isfinite(t))
                        continue;
                    if (t > bestT)
                        bestT = t, bestA = result.advances[a];
                }
                const double ref = std::fmax(better, bestT);
                if (std::isfinite(tI) && std::isfinite(ref) && tI < (1.0 - options.midLoss) * ref && std::isfinite(bestT))
                    adds.push_back({pr.speed, 1.0 - tI / ref, bestA, bestT, k});
            }
            std::sort(adds.begin(), adds.end(), [](const Add& x, const Add& y) { return x.loss > y.loss; });
            for (const Add& ad : adds)
            {
                if (result.speeds.size() >= 16)
                    break;
                std::size_t pos = 0;
                while (pos < result.speeds.size() && result.speeds[pos] < ad.speed)
                    ++pos;
                result.speeds.insert(result.speeds.begin() + static_cast<std::ptrdiff_t>(pos), ad.speed);
                for (std::size_t a = 0; a < result.advances.size(); ++a)
                {
                    result.torque[a].insert(result.torque[a].begin() + static_cast<std::ptrdiff_t>(pos), tAt[a][ad.k]);
                    result.torqueSe[a].insert(result.torqueSe[a].begin() + static_cast<std::ptrdiff_t>(pos), sAt[a][ad.k]);
                    result.knock[a].insert(result.knock[a].begin() + static_cast<std::ptrdiff_t>(pos), kAt[a][ad.k]);
                }
                result.best.insert(result.best.begin() + static_cast<std::ptrdiff_t>(pos), ad.best);
                result.bestTorque.insert(result.bestTorque.begin() + static_cast<std::ptrdiff_t>(pos), ad.bestT);
                result.added += 1;
            }
            if (result.added == addedBefore)
                break;   // (again over the intervals the new rows made, to three passes: a row can spoil its neighbours')
        }
        // The optimum can be narrower than the grid (N3's turbo four at 1800 rpm on its short exhaust lobe: 28 degrees
        // 302 N m, 35 degrees 319, 50 degrees 220): at each speed the half steps either side of its best cell measured
        // too, a curve for each such advance over just the speeds whose best is beside it, and the best taken again
        // over all
        if (options.halfSteps && result.advances.size() >= 2)
        {
            const double h = 0.5 * step;
            std::vector<double> extra;
            for (std::size_t sp = 0; sp < result.speeds.size(); ++sp)
                for (const double c : {result.best[sp] - h, result.best[sp] + h})
                    if (c > 0.0 && c < range && std::find(extra.begin(), extra.end(), c) == extra.end())
                        extra.push_back(c);
            std::sort(extra.begin(), extra.end());
            std::size_t halfPoints = 0;
            for (const double c : extra)
                for (std::size_t sp = 0; sp < result.speeds.size(); ++sp)
                    if (std::fabs(result.best[sp] - c) < h + 1e-9)
                        ++halfPoints;
            plan(halfPoints);
            for (const double c : extra)
            {
                if (cancel != nullptr && cancel->load())
                {
                    error = "cancelled";
                    return false;
                }
                std::vector<double> at;
                std::vector<std::size_t> where;
                for (std::size_t sp = 0; sp < result.speeds.size(); ++sp)
                    if (std::fabs(result.best[sp] - c) < h + 1e-9)
                    {
                        at.push_back(result.speeds[sp]);
                        where.push_back(sp);
                    }
                PredictCurve curve;
                if (!heldCurve(c, at, curve) || !whole(curve, at.size()))
                    return false;
                std::vector<double> torque(result.speeds.size(), nan), knock(result.speeds.size(), nan),
                    se(result.speeds.size(), nan);
                for (std::size_t k = 0; k < curve.points.size() && k < where.size(); ++k)
                {
                    torque[where[k]] = cellOf(curve.points[k], se[where[k]]);
                    knock[where[k]] = givenUp(curve.points[k]);
                }
                std::size_t pos = 0;
                while (pos < result.advances.size() && result.advances[pos] < c)
                    ++pos;
                result.advances.insert(result.advances.begin() + static_cast<std::ptrdiff_t>(pos), c);
                result.torque.insert(result.torque.begin() + static_cast<std::ptrdiff_t>(pos), std::move(torque));
                result.torqueSe.insert(result.torqueSe.begin() + static_cast<std::ptrdiff_t>(pos), std::move(se));
                result.knock.insert(result.knock.begin() + static_cast<std::ptrdiff_t>(pos), std::move(knock));
                result.halfSteps += static_cast<int>(at.size());
            }
            for (std::size_t sp = 0; sp < result.speeds.size(); ++sp)
            {
                for (std::size_t a = 0; a < result.advances.size(); ++a)
                {
                    const double t = result.torque[a][sp];
                    if (!std::isfinite(t))
                        continue;
                    if (t > result.bestTorque[sp] || !std::isfinite(result.bestTorque[sp]))
                    {
                        result.bestTorque[sp] = t;
                        result.best[sp] = result.advances[a];
                    }
                }
            }
        }

        // smooth across speed: the advances chosen together, the most torque less a cost for each step between
        // neighbouring rows (stepCost of the best torque per 10 degrees: judgement), so the map does not swing back and
        // forth between cells chasing the waves' teeth (a turbo four's grid bake read 20, 20, 0, 30, 0, 20, 30, 20; the
        // lead's 22:35). Ties (the lead's C, 25 Nov): a single predicted point
        // carries a floor of about 0.5 % (its cycle averaging's stop rule: flow-sheets-vs-seat.md, measured), and above
        // some 25 degrees full load is flat to 0.2 to 0.5 % (the economy four at 2571 rpm: 137.9 / 138.3 / 138.6 at 30 /
        // 35 / 40 degrees one way, 138.6 / 138.7 / 138.6 the other), so the choice flipped between neighbours: the cells
        // within `floor` of a speed's best count as its best, and among them the path takes the one nearest its
        // neighbours' (the step's cost, and with none a vanishing one, so the nearest still wins; a whole tie, the
        // least advance)
        if ((options.stepCost > 0.0 || options.floor > 0.0) && result.speeds.size() >= 2)
        {
            const std::size_t ns = result.speeds.size(), na = result.advances.size();
            double tMax = 0.0;
            for (std::size_t s = 0; s < ns; ++s)
                if (std::isfinite(result.bestTorque[s]))
                    tMax = std::fmax(tMax, result.bestTorque[s]);
            const double cost = options.stepCost * tMax / 10.0 + 1e-9 * tMax;
            const double bad = -std::numeric_limits<double>::infinity();
            auto ok = [&](std::size_t a, std::size_t s) {
                return std::isfinite(result.torque[a][s]);
            };
            // each speed's best among the cells allowed and its floor: twice the best cell's standard error where it
            // has one (its own cycles' scatter), else `floor` of it. A cell's torque as the path weighs it: the best's,
            // inside the floor of it. And no row gives up more than capLoss of its own best for the smoothing (the
            // lead's ruling, 25 Nov: at 1757 rpm the step cost took 25 degrees' 124.1 down to 35 degrees' 123.1 on knock
            // control, 20 degrees' 124.3 to 40's 122.1 on the table; the cost had no ceiling)
            std::vector<double> rowBest(ns, bad), rowFloor(ns, 0.0);
            for (std::size_t s = 0; s < ns; ++s)
            {
                std::size_t at = na;
                for (std::size_t a = 0; a < na; ++a)
                    if (ok(a, s) && (at == na || result.torque[a][s] > rowBest[s]))
                        rowBest[s] = result.torque[a][s], at = a;
                if (at == na)
                    continue;
                const double se = at < result.torqueSe.size() && s < result.torqueSe[at].size() ? result.torqueSe[at][s]
                                                                                                    : std::nan("");
                rowFloor[s] = std::isfinite(se) ? 2.0 * se : options.floor * rowBest[s];
            }
            auto allowed = [&](std::size_t a, std::size_t s) {
                return ok(a, s) && (options.capLoss <= 0.0 || result.torque[a][s] >= (1.0 - options.capLoss) * rowBest[s]);
            };
            auto weigh = [&](std::size_t a, std::size_t s) {
                const double t = result.torque[a][s];
                return t >= rowBest[s] - rowFloor[s] ? rowBest[s] : t;
            };
            std::vector<std::vector<double>> score(ns, std::vector<double>(na, bad));
            std::vector<std::vector<std::size_t>> from(ns, std::vector<std::size_t>(na, 0));
            for (std::size_t a = 0; a < na; ++a)
                if (allowed(a, 0))
                    score[0][a] = weigh(a, 0);
            for (std::size_t s = 1; s < ns; ++s)
                for (std::size_t a = 0; a < na; ++a)
                {
                    if (!allowed(a, s))
                        continue;
                    for (std::size_t b = 0; b < na; ++b)
                    {
                        if (score[s - 1][b] == bad)
                            continue;
                        const double v = score[s - 1][b] + weigh(a, s)
                                         - cost * std::fabs(result.advances[a] - result.advances[b]);
                        if (v > score[s][a])
                            score[s][a] = v, from[s][a] = b;
                    }
                }
            std::size_t last = 0;
            for (std::size_t a = 1; a < na; ++a)
                if (score[ns - 1][a] > score[ns - 1][last])
                    last = a;
            if (score[ns - 1][last] != bad)
                for (std::size_t s = ns; s-- > 0;)
                {
                    result.best[s] = result.advances[last];
                    result.bestTorque[s] = result.torque[last][s];
                    last = from[s][last];
                }
        }
        // acceptance: the map applied against the auto schedule at full load, at the map's own speeds; where it makes more
        // than acceptLoss less (the knock control's state moves a settled point by up to some 3 %: card N1), that row
        // takes the auto schedule's own phase there. The idle and light load are parked by the map's load axis
        // (applyIntakeCam), as the auto schedule is at idle (the lead's 22:35: the bake's own acceptance before it writes)
        if (options.accept && !result.speeds.empty() && build.fieldOf("ecu.maps.camInAuto") >= 0)
        {
            Build autoB(build.fields());
            std::vector<std::string> warnings;
            if (!autoB.load(build.save(), BuildPart::Whole, warnings, error))
                return false;
            autoB.set("ecu.maps.camInAuto", 1.0);
            Build mapB(build.fields());
            if (!mapB.load(build.save(), BuildPart::Whole, warnings, error) || !applyIntakeCam(mapB, result, error))
                return false;
            PredictOptions po = options.predict;
            po.speeds = result.speeds;
            po.fields = {"valve.inPhaseTarget"};
            PredictCurve autoC, mapC;
            plan(2 * result.speeds.size());
            if (!predictCurve(sim, autoB, po, autoC, error, cancel) || !predictCurve(sim, mapB, po, mapC, error, cancel)
                || !whole(autoC, result.speeds.size()) || !whole(mapC, result.speeds.size()))
                return false;
            for (std::size_t s = 0; s < result.speeds.size() && s < autoC.points.size() && s < mapC.points.size(); ++s)
            {
                const PredictPoint& pa = autoC.points[s];
                const PredictPoint& pm = mapC.points[s];
                if (!pa.valid || !pm.valid || pa.limited || pm.limited || pa.torque <= 0.0)
                    continue;
                if (pm.torque < (1.0 - options.acceptLoss) * pa.torque && !pa.fields.empty())
                {
                    result.best[s] = pa.fields[0];
                    result.bestTorque[s] = pa.torque;
                    result.fellBack += 1;
                }
            }
        }
        plan(0);
        result.wallSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        return true;
    }
    } // namespace

    bool applyIntakeCam(Build& build, const CamBakeResult& result, std::string& error)
    {
        if (result.speeds.empty() || result.speeds.size() != result.best.size())
        {
            error = "no baked cam to apply";
            return false;
        }
        if (build.fieldOf("ecu.maps.camIn") < 0 || build.fieldOf("ecu.maps.camInAuto") < 0)
        {
            error = "the program has no ecu.maps.camIn to bake into";
            return false;
        }
        // speeds as the map's x (at most 16)
        std::vector<double> x = result.speeds, best = result.best;
        if (x.size() > 16)
        {
            x.resize(16);
            best.resize(16);
        }
        // the load axis (the manifold over the air's): the bake measures full load only, so the map asks its advance at
        // full load and none (parked: the least overlap, as the auto schedule and a maker's map at idle and light load;
        // idle is the most throttled condition and the most residual, the burn's least stable: SAE 2004-01-1356 counts it
        // stable under 3 % CoV of IMEP) up to 0.75, the advance coming in by 0.95. Before: one row for every load asked
        // the full-load phase at idle, and a flat-plane V8 idled at 95 kPa, sd 108 rpm (the lead's 22:35)
        const std::vector<double> y = {0.0, 0.75, 0.95, 3.0};
        std::vector<std::vector<double>> z(x.size(), std::vector<double>{0.0, 0.0, 0.0, 0.0});
        for (std::size_t i = 0; i < x.size(); ++i)
            z[i] = {0.0, 0.0, best[i], best[i]};
        build.beginGesture();
        const bool ok = build.setMap("ecu.maps.camIn", x, y, z) && build.set("ecu.maps.camInAuto", 0.0)
                        && (build.fieldOf("ecu.maps.camInKey") < 0
                            || build.set("ecu.maps.camInKey", static_cast<double>(result.key)));
        build.endGesture();
        if (!ok)
            error = "the baked cam does not fit ecu.maps.camIn";
        return ok;
    }

    namespace
    {
    bool checkIdleAt(const std::shared_ptr<Sim>& sim, const Build& build, const std::filesystem::path& scenarios,
                     IdleCheck& result, std::string& error)
    {
        constexpr double kRpm = 60.0 / (2.0 * 3.14159265358979323846);
        result = IdleCheck{};
        if (build.fieldOf("ecu.idle.speed") < 0)
        {
            error = "the program has no ecu.idle.speed";
            return false;
        }
        result.asked = build.get("ecu.idle.speed") * kRpm;
        struct Case
        {
            const char* name;
            double from, to;
        };
        for (const Case& c : {Case{"p-idle-warm", 8.0, 14.0}, Case{"p-cold-start", 8.0, 11.5}})
        {
            Timeline timeline;
            if (!loadTimeline(scenarios / (std::string(c.name) + ".json"), timeline, error))
                return false;
            SimHost host;
            LoadOptions load;
            load.sim = sim->options();
            load.sampleRate = timeline.rate;
            load.maxBlock = std::max(16, timeline.block);
            load.worker = false;
            if (timeline.warm)
                load.hold = warmEngine();
            if (!host.attach(sim, load, error))
                return false;
            Build copy(sim->fields());
            std::vector<std::string> warnings;
            if (!copy.load(build.save(), BuildPart::Whole, warnings, error))
                return false;
            copy.attach(&host);
            RunOptions options;
            options.keepAudio = false;
            options.telemetry = {"engine.speed", "engine.state"};
            RunResult run;
            if (!runTimeline(host, copy, timeline, options, run, error))
                return false;
            const int speed = run.column("engine.speed"), state = run.column("engine.state");
            if (speed < 0 || state < 0)
            {
                error = "the idle check cannot read engine.speed and engine.state";
                return false;
            }
            double sum = 0.0, squares = 0.0, lowest = 1e9;
            std::size_t n = 0;
            for (std::size_t r = 0; r < run.rowCount(); ++r)
                if (run.rowTime[r] >= c.from && run.rowTime[r] <= c.to)
                {
                    const double rpm = run.at(r, static_cast<std::size_t>(speed)) * kRpm;
                    sum += rpm;
                    squares += rpm * rpm;
                    lowest = std::min(lowest, static_cast<double>(run.at(r, static_cast<std::size_t>(state))));
                    ++n;
                }
            const double mean = n > 0 ? sum / static_cast<double>(n) : 0.0;
            const double sd = n > 0 ? std::sqrt(std::max(0.0, squares / static_cast<double>(n) - mean * mean)) : 0.0;
            char line[160];
            if (c.from == 8.0 && c.to == 14.0)
            {
                result.warmMean = mean;
                result.warmSd = sd;
                if (n == 0 || std::fabs(mean - result.asked) > 100.0 || sd > 25.0)
                {
                    std::snprintf(line, sizeof line, "warm idle %.0f rpm (asked %.0f), sd %.0f", mean, result.asked, sd);
                    result.failures.push_back(line);
                }
            }
            else
            {
                result.coldMean = mean;
                result.coldSd = sd;
                result.coldRunning = n > 0 && lowest >= 2.0;
                if (!result.coldRunning || sd > 60.0)
                {
                    std::snprintf(line, sizeof line, "cold idle %.0f rpm, sd %.0f, %s", mean, sd,
                                  result.coldRunning ? "running" : "NOT running");
                    result.failures.push_back(line);
                }
            }
        }
        result.pass = result.failures.empty();
        return true;
    }
    } // namespace

    // ---- the knock limit ----------------------------------------------------------------------------------------------

    namespace
    {
        // The fields that move the knock limit (Bake.h): whole paths, and the boost's and the valves' sections whole
        const char* const kKnockFields[] = {
            "spec.engine.compression", "spec.engine.displacement", "spec.engine.boreStroke", "spec.engine.cylinders",
            "spec.engine.layout",      "spec.fuel.kind",           "spec.fuel.grade",       "spec.fuel.model",
            "spec.exhaust.model",      "spec.intake.model",        "spec.ecu.maps.boost",   "spec.ecu.maps.boostAuto",
            "spec.ecu.maps.lambda",    "spec.ecu.maps.lambdaAuto", "spec.ecu.maps.camIn",   "spec.ecu.maps.camInAuto",
            "spec.ecu.maps.camEx",     "spec.ecu.maps.camExAuto",  "spec.ecu.maps.spark",   "spec.ecu.maps.sparkAuto",
            // an engine of one's own: the bore and stroke it states (the two dials above are not read then), and what
            // places its redline, so the table's last row
            "spec.engine.custom",      "spec.engine.bore",         "spec.engine.stroke",    "spec.engine.redlineSpeed",
            "spec.engine.redlineTrim", "spec.ecu.limiter.speed",
            kOctaneField};

        // The intake and exhaust cam maps: in the knock limit's key, not in its base key (Bake.h)
        bool camMap(const std::string& path)
        {
            return path == "spec.ecu.maps.camIn" || path == "spec.ecu.maps.camInAuto" || path == "spec.ecu.maps.camEx"
                   || path == "spec.ecu.maps.camExAuto";
        }

        bool movesKnock(const FieldInfo& f)
        {
            if (f.hidden)
                return false;
            // (the valves' whole: an intake that shuts sooner traps more, and the supercharged V8 with its cam a tenth
            // shorter knocked on its old table where it did not on its own: H2, 22 Dec)
            if (f.path.rfind("spec.boost.", 0) == 0 || f.path.rfind("spec.valve.", 0) == 0)
                return true;
            for (const char* k : kKnockFields)
                if (f.path == k)
                    return true;
            return false;
        }
    } // namespace

    namespace
    {
        // knockLimitKey (with the cams) or knockLimitBaseKey; with no program (`sim` null) their fields keys
        std::int64_t knockKeyOf(const Build& build, const Sim* sim, bool withCams)
        {
            std::uint64_t h = 1469598103934665603ull;
            const auto mixIn = [&h](const void* data, std::size_t n) {
                const unsigned char* b = static_cast<const unsigned char*>(data);
                for (std::size_t i = 0; i < n; ++i)
                {
                    h ^= b[i];
                    h *= 1099511628211ull;
                }
            };
            const std::uint64_t program = sim != nullptr ? sim->bakeHash() : 0x6669656c64730000ull;   // ("fields")
            mixIn(&program, sizeof program);
            const int version = kKnockBakeVersion;
            mixIn(&version, sizeof version);
            const auto& all = build.fields().all();
            for (std::size_t i = 0; i < all.size(); ++i)
            {
                if (all[i].block != "spec" || !movesKnock(all[i]) || (!withCams && camMap(all[i].path))
                    || zeroOptional(build, all[i].path, static_cast<int>(i)))
                    continue;
                mixIn(all[i].path.data(), all[i].path.size());
                // the fields key leaves out a cam map whose Auto switch is on: unused, and the service sets a baked map
                // aside so (its values stay), where its first spark stage was keyed on the map it then had
                if (sim == nullptr && (all[i].path == "spec.ecu.maps.camIn" || all[i].path == "spec.ecu.maps.camEx")
                    && build.fieldOf(all[i].path.substr(5) + "Auto") >= 0
                    && build.get(all[i].path.substr(5) + "Auto") != 0.0)
                    continue;
                for (const double v : build.values(static_cast<int>(i)))
                    mixIn(&v, sizeof v);
            }
            return static_cast<std::int64_t>(h & 0x7fffffffull);
        }
    } // namespace

    std::int64_t knockLimitKey(const Build& build, const Sim& sim)
    {
        return knockKeyOf(build, &sim, true);
    }

    std::int64_t knockLimitBaseKey(const Build& build, const Sim& sim)
    {
        return knockKeyOf(build, &sim, false);
    }

    std::int64_t knockLimitFieldsKey(const Build& build)
    {
        return knockKeyOf(build, nullptr, true);
    }

    std::int64_t knockLimitBaseFieldsKey(const Build& build)
    {
        return knockKeyOf(build, nullptr, false);
    }

    bool knockLimitCurrent(const Build& build, const Sim& sim)
    {
        if (build.fieldOf("ecu.maps.knockLimit") < 0 || build.fieldOf("ecu.maps.knockLimitAuto") < 0
            || build.fieldOf("ecu.maps.knockLimitKey") < 0)
            return false;
        return build.get("ecu.maps.knockLimitAuto") == 0.0
               && static_cast<std::int64_t>(build.get("ecu.maps.knockLimitKey")) == knockLimitKey(build, sim);
    }

    namespace
    {
    bool bakeKnockLimitAt(const std::shared_ptr<Sim>& sim, const Build& build, const KnockBakeOptions& options,
                          KnockBakeResult& result, std::string& error, const std::atomic<bool>* cancel)
    {
        const auto t0 = std::chrono::steady_clock::now();
        result = KnockBakeResult{};
        if (options.pedals.empty() || options.speeds < 2)
        {
            error = "a knock-limit bake wants a pedal and two speeds at least";
            return false;
        }
        PredictOptions predict = options.predict;
        predict.topPointRpm = 0.0;   // the grid is the bake's own (its cells' speeds; no top point)
        predict.fields.insert(predict.fields.begin(), "engine.manifold");   // the load
        predict.points = predict.coarse = std::min(options.speeds, 16);

        // the steps, from the most load down: a turbo's boost targets at full pedal, then the pedals under full
        struct Step
        {
            double pedal, boost;   // boost: spec.boost.target, Pa over the air; < 0: as built
        };
        std::vector<Step> steps;
        const double kind = build.fieldOf("boost.kind") >= 0 ? build.get("boost.kind") : 0.0;
        const bool turbo = kind >= 1.0 && kind <= 3.0 && options.boostSteps > 0 && build.fieldOf("boost.target") >= 0
                           && build.fieldOf("boost.gateSpring") >= 0 && build.fieldOf("ecu.maps.boostAuto") >= 0;
        if (turbo)
        {
            const double spring = build.get("boost.gateSpring");
            double top = std::max(build.get("boost.target"), spring);
            // a build with its own boost map (boostAuto off): its map's most, which the bake's targets must reach
            if (build.get("ecu.maps.boostAuto") == 0.0)
                if (const int m = build.fieldOf("ecu.maps.boost"); m >= 0)
                {
                    const FieldInfo& f = build.fields().all()[static_cast<std::size_t>(m)];
                    const std::vector<double>& v = build.values(m);
                    std::size_t z = 0, at = 0, nx = 0, ny = 0;
                    for (const FieldInfo::Leaf& leaf : f.leaves)
                    {
                        if (leaf.name == "z")
                            z = at;
                        else if (leaf.name == "nx" && at < v.size())
                            nx = static_cast<std::size_t>(v[at]);
                        else if (leaf.name == "ny" && at < v.size())
                            ny = static_cast<std::size_t>(v[at]);
                        at += leaf.count;
                    }
                    for (std::size_t i = 0; i < nx && i < 16; ++i)
                        for (std::size_t j = 0; j < ny && j < 16; ++j)
                            if (z + i * 16 + j < v.size())
                                top = std::max(top, v[z + i * 16 + j]);
                }
            const int n = std::max(options.boostSteps, 1);
            for (int i = 0; i < n; ++i)
                steps.push_back({1.0, n == 1 ? top : top - (top - spring) * i / (n - 1)});
            for (const double p : options.pedals)
                if (p < 1.0)
                    steps.push_back({p, spring});   // under the spring's boost: the loads below the targets'
            char text[160];
            std::snprintf(text, sizeof text,
                          "a turbo: boost targets %.0f to %.0f kPa over the air at full pedal (boostAuto on), then pedals at the spring's",
                          top / 1000.0, spring / 1000.0);
            result.notes = text;
        }
        else
        {
            for (const double p : options.pedals)
                steps.push_back({p, -1.0});
            result.notes = kind >= 4.0 ? "a supercharger: pedals alone (its boost is its pulley's, no loop to command)"
                                       : "pedals";
        }

        // a build at step k: its pedal's predict options aside, the boost target, and a table when one is given
        const auto stepBuildOf = [&](std::size_t k, const KnockBakeResult* table, Build& out) {
            std::vector<std::string> said;
            if (!out.load(build.save(), BuildPart::Whole, said, error))
                return false;
            if (steps[k].boost >= 0.0)
            {
                out.set("ecu.maps.boostAuto", 1.0);
                out.set("boost.target", steps[k].boost);
            }
            // a step is measured with no table, whatever table the build carries (combustion.fm takes the table off the
            // spark only with knockLimitAuto off): measured over one, knock control read 0 wherever that table already
            // covered, and the bake wrote 0 there. The calibration's "spark map again" baked on the first stage's table
            // so (P and VER, 24 Dec: the hot vee's full-boost cells 19.6 / 15.0 at 2571 / 3357 rpm written 0.0 / 0.0;
            // 160 cells of the 14 phased builds short by more than 2 degrees). Only the corrections apply a table
            if (table == nullptr)
                return out.fieldOf("ecu.maps.knockLimitAuto") < 0 || out.set("ecu.maps.knockLimitAuto", 1.0);
            return applyKnockLimit(out, *table, error);
        };
        const auto speedIndex = [&](double w) {
            std::size_t at = 0;
            while (at + 1 < result.speeds.size() && std::fabs(result.speeds[at] - w) > 1e-6)
                ++at;
            return at;
        };

        // the points still to measure as now known, said before each phase (KnockBakeOptions::onPlan): every step at
        // every speed at most (a lower step measures only the speeds still knocking above it)
        const auto plan = [&](std::size_t points) {
            if (options.onPlan)
                options.onPlan(static_cast<int>(points));
        };
        plan(steps.size() * static_cast<std::size_t>(predict.points));
        std::vector<double> active;   // the speeds still knocking at the step above
        for (std::size_t k = 0; k < steps.size(); ++k)
        {
            if (cancel != nullptr && cancel->load())
            {
                error = "cancelled";
                return false;
            }
            predict.pedal = steps[k].pedal;
            Build stepBuild(build.fields());
            if (!stepBuildOf(k, nullptr, stepBuild))
                return false;
            if (k > 0)
            {
                if (active.empty())
                    break;
                plan(active.size() * (steps.size() - k));
                predict.speeds = active;
                predict.points = predict.coarse = static_cast<int>(active.size());
            }
            PredictCurve curve;
            if (!predictCurve(sim, stepBuild, predict, curve, error, cancel))
                return false;
            // (a curve is whole or predictCurve says why not; the bake's own guard besides, as the cam bake's: the first
            // step exactly the grid's speeds too, never a point past it, such as a top point: topPointRpm is 0 here)
            const std::size_t want = k > 0                  ? active.size()
                                     : !predict.speeds.empty() ? predict.speeds.size()
                                                               : static_cast<std::size_t>(std::max(predict.points, 2));
            if (curve.points.size() != want)
            {
                error = "a knock bake's curve came back with " + std::to_string(curve.points.size()) + " of its "
                        + std::to_string(want) + " points";
                return false;
            }
            result.points += static_cast<int>(curve.points.size());
            result.simulatedSeconds += curve.simulatedSeconds;
            if (k == 0)
            {
                for (const PredictPoint& p : curve.points)
                    result.speeds.push_back(p.speed);
                result.measured.assign(result.speeds.size(), {});
            }
            std::vector<double> next;
            for (const PredictPoint& p : curve.points)
            {
                KnockBakeCell cell;
                cell.pedal = predict.pedal;
                cell.boostTarget = std::max(steps[k].boost, 0.0);
                cell.load = p.fields.empty() ? 0.0 : p.fields[0] / 101325.0;
                cell.retardMean = p.retardMean;
                cell.retardTooth = std::max(p.retardMax - p.retardMean, 0.0);
                cell.torque = p.torque;
                cell.knockLimited = p.knockLimited;
                cell.valid = p.valid && !p.limited;   // the limiter acted: no measure, as missing
                cell.limit = p.retardMean >= options.knockLimit ? p.retardMean + options.margin : 0.0;
                cell.step = static_cast<int>(k);
                result.measured[speedIndex(p.speed)].push_back(cell);
                if (p.valid && p.retardMean >= options.knockLimit)
                    next.push_back(p.speed);   // still knocking: the next pedal down is run here
            }
            active = next;
        }

        // the table's loads, and each speed's cells put on them
        double most = 0.3;
        for (const auto& column : result.measured)
            for (const KnockBakeCell& c : column)
                if (c.valid)
                    most = std::max(most, c.load);
        const int ny = std::clamp(options.loads, 2, 16);
        for (int j = 0; j < ny; ++j)
            result.loads.push_back(0.2 + (most - 0.2) * j / (ny - 1));
        const auto tabulate = [&] {
            result.limit.clear();
            result.extrapolated.clear();
            result.stillKnocking.clear();
            for (const auto& column : result.measured)
            {
                struct At
                {
                    double load, limit;
                    bool knocking;
                };
                std::vector<At> at;
                for (const KnockBakeCell& c : column)
                    if (c.valid)
                        at.push_back({c.load, c.limit, c.stillKnocking});
                std::sort(at.begin(), at.end(), [](const At& a, const At& b) { return a.load < b.load; });
                std::vector<double> row;
                std::vector<bool> flat, knocking;
                for (const double y : result.loads)
                {
                    if (at.empty())
                    {
                        row.push_back(0.0);
                        flat.push_back(true);
                        knocking.push_back(false);
                    }
                    else if (y <= at.front().load)
                    {
                        row.push_back(at.front().limit);
                        flat.push_back(at.front().limit != 0.0 && y < at.front().load);   // under a 0: 0 by the rule
                        knocking.push_back(at.front().knocking);
                    }
                    else if (y >= at.back().load)
                    {
                        row.push_back(at.back().limit);
                        flat.push_back(y > at.back().load);
                        knocking.push_back(at.back().knocking);
                    }
                    else
                    {
                        std::size_t i = 1;
                        while (at[i].load < y)
                            ++i;
                        const double u = (y - at[i - 1].load) / std::max(at[i].load - at[i - 1].load, 1e-9);
                        row.push_back(at[i - 1].limit + u * (at[i].limit - at[i - 1].limit));
                        flat.push_back(false);
                        knocking.push_back(at[i - 1].knocking || at[i].knocking);
                    }
                }
                result.limit.push_back(std::move(row));
                result.extrapolated.push_back(std::move(flat));
                result.stillKnocking.push_back(std::move(knocking));
            }
        };
        tabulate();

        // the corrections: a cell whose mean was over correctAbove measured again with the table applied, its residual
        // added, at most `corrections` times (a program without the table: none)
        const bool canApply = build.fieldOf("ecu.maps.knockLimit") >= 0 && build.fieldOf("ecu.maps.knockLimitAuto") >= 0
                              && build.fieldOf("ecu.maps.knockLimitKey") >= 0;
        for (int pass = 0; canApply && pass < options.corrections; ++pass)
        {
            // the cells to measure again, by step: their speeds
            std::vector<std::vector<double>> again(steps.size());
            for (std::size_t s2 = 0; s2 < result.measured.size(); ++s2)
                for (const KnockBakeCell& c : result.measured[s2])
                    if (c.valid && c.retardMean > options.correctAbove
                        && (c.corrections == 0 || c.residual >= options.knockLimit))
                        again[static_cast<std::size_t>(c.step)].push_back(result.speeds[s2]);
            std::size_t passPoints = 0;
            for (const auto& speeds : again)
                passPoints += speeds.size();
            plan(passPoints);   // this pass's (a next one is said when it begins)
            bool any = false;
            for (std::size_t k = 0; k < steps.size(); ++k)
            {
                if (again[k].empty())
                    continue;
                if (cancel != nullptr && cancel->load())
                {
                    error = "cancelled";
                    return false;
                }
                any = true;
                Build stepBuild(build.fields());
                if (!stepBuildOf(k, &result, stepBuild))
                    return false;
                predict.pedal = steps[k].pedal;
                predict.speeds = again[k];
                predict.points = predict.coarse = static_cast<int>(again[k].size());
                PredictCurve curve;
                if (!predictCurve(sim, stepBuild, predict, curve, error, cancel))
                    return false;
                if (curve.points.size() != again[k].size())
                {
                    error = "a knock bake's correction curve came back with " + std::to_string(curve.points.size())
                            + " of its " + std::to_string(again[k].size()) + " points";
                    return false;
                }
                result.points += static_cast<int>(curve.points.size());
                result.simulatedSeconds += curve.simulatedSeconds;
                for (const PredictPoint& p : curve.points)
                    for (KnockBakeCell& c : result.measured[speedIndex(p.speed)])
                        if (c.step == static_cast<int>(k))
                        {
                            ++c.corrections;
                            c.residual = p.valid && !p.limited ? p.retardMean : 0.0;
                            if (c.residual >= options.knockLimit)
                                c.limit += c.residual;
                        }
            }
            if (!any)
                break;
            tabulate();
        }
        for (auto& column : result.measured)
            for (KnockBakeCell& c : column)
                c.stillKnocking = c.corrections > 0 ? c.residual >= options.knockLimit
                                                    : (canApply ? false : c.retardMean > options.correctAbove);
        // (a cell measured again whose last residual still knocks; a program without the table could not correct)
        tabulate();
        plan(0);

        result.key = knockLimitKey(build, *sim);
        result.wallSeconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        return true;
    }
    } // namespace

    bool applyKnockLimit(Build& build, const KnockBakeResult& result, std::string& error)
    {
        if (build.fieldOf("ecu.maps.knockLimit") < 0 || build.fieldOf("ecu.maps.knockLimitAuto") < 0
            || build.fieldOf("ecu.maps.knockLimitKey") < 0)
        {
            error = "the program has no knock-limit table (spec.ecu.maps.knockLimit, knockLimitAuto, knockLimitKey)";
            return false;
        }
        if (result.speeds.empty() || result.limit.size() != result.speeds.size())
        {
            error = "no baked knock limit to apply";
            return false;
        }
        std::vector<double> x = result.speeds, y = result.loads;
        std::vector<std::vector<double>> z = result.limit;
        if (x.size() > 16)
        {
            x.resize(16);
            z.resize(16);
        }
        build.beginGesture();
        const bool ok = build.setMap("ecu.maps.knockLimit", x, y, z) && build.set("ecu.maps.knockLimitAuto", 0.0)
                        && build.set("ecu.maps.knockLimitKey", static_cast<double>(result.key));
        build.endGesture();
        if (!ok)
            error = "the baked knock limit does not fit ecu.maps.knockLimit";
        else
            build.rememberKnocking(result.stillKnocking);
        return ok;
    }

    // ---- the background bake ------------------------------------------------------------------------------------------

    const char* knockBakeStateName(KnockBakeState state) noexcept
    {
        switch (state)
        {
            case KnockBakeState::NoTable: return "no table";
            case KnockBakeState::Current: return "baked";
            case KnockBakeState::Waiting: return "waiting to bake";
            case KnockBakeState::Baking: return "baking";
            case KnockBakeState::Checking: return "checking calibration";
            case KnockBakeState::Ready: return "baked, to apply";
            case KnockBakeState::Failed: return "bake failed";
        }
        return "no table";
    }

    namespace
    {
        const char* const kSparkFields[] = {"ecu.maps.knockLimit", "ecu.maps.knockLimitAuto", "ecu.maps.knockLimitKey"};
        const char* const kCamFields[] = {"ecu.maps.camIn", "ecu.maps.camInAuto", "ecu.maps.camInKey"};

        // The fields an apply wrote, as the build now holds them
        template <std::size_t N>
        BakedFields capture(const Build& build, const char* const (&paths)[N], std::int64_t key)
        {
            BakedFields out;
            out.key = key;
            for (const char* path : paths)
                if (const int f = build.fieldOf(path); f >= 0)
                    out.fields.emplace_back(path, build.values(f));
            return out;
        }

        // Written outside the build's undo journal (Build::setValuesOutside): a table the owner never set is not
        // theirs to undo, and the write leaves their redo as it was (the lead's ruling, 30 Nov, from B's measure: as
        // a step of its own, undo took back the table and not the owner's edit, and each apply emptied redo)
        bool applyFields(Build& build, const BakedFields& baked, std::string& error)
        {
            bool ok = true;
            for (const auto& [path, values] : baked.fields)
            {
                const int f = build.fieldOf(path);
                ok = ok && f >= 0 && build.setValuesOutside(f, values);
            }
            if (!ok)
                error = "a baked table does not fit this program's fields";
            else if (!baked.stillKnocking.empty())   // (a spark's: the cam's has none to say)
                build.rememberKnocking(baked.stillKnocking);
            return ok;
        }

        // ---- the cache: <dir>/<kind>-<key>.json, the fields and (a spark's) the cells still knocking
        std::filesystem::path cachePath(const std::filesystem::path& dir, const char* kind, std::int64_t key)
        {
            return dir / (std::string(kind) + "-" + std::to_string(key) + ".json");
        }

        // An entry's contents (false: not one, or damaged: then it is as if absent)
        bool parseEntry(const nlohmann::json& j, BakedFields& out)
        {
            if (j.is_discarded() || !j.is_object() || !j.contains("key") || !j["key"].is_number_integer()
                || !j.contains("fields") || !j["fields"].is_array())
                return false;
            out = BakedFields{};
            out.key = j["key"].get<std::int64_t>();
            out.cached = true;
            for (const auto& f : j["fields"])
                if (f.is_array() && f.size() == 2 && f[0].is_string() && f[1].is_array())
                    out.fields.emplace_back(f[0].get<std::string>(), f[1].get<std::vector<double>>());
            if (j.contains("stillKnocking") && j["stillKnocking"].is_array())
                for (const auto& row : j["stillKnocking"])
                    if (row.is_array())
                        out.stillKnocking.push_back(row.get<std::vector<bool>>());
            if (j.contains("fieldsKey") && j["fieldsKey"].is_number_integer())
                out.fieldsKey = j["fieldsKey"].get<std::int64_t>();
            if (j.contains("check") && j["check"].is_object())
            {
                const nlohmann::json& c = j["check"];
                const auto list = [&c](const char* name, auto& into) {
                    if (c.contains(name) && c[name].is_array())
                        into = c[name].get<std::decay_t<decltype(into)>>();
                };
                list("speeds", out.check.speeds);
                list("torque", out.check.torque);
                list("retard", out.check.retard);
                list("valid", out.check.valid);
                const std::size_t n = out.check.speeds.size();
                if (out.check.torque.size() != n || out.check.retard.size() != n || out.check.valid.size() != n)
                    out.check = BakeCheck{};   // damaged: no check, so never reused
            }
            return !out.fields.empty();
        }

        bool cacheRead(const std::filesystem::path& dir, const char* kind, std::int64_t key, BakedFields& out)
        {
            if (dir.empty())
                return false;
            const std::filesystem::path file = cachePath(dir, kind, key);
            std::ifstream in(file, std::ios::binary);
            if (!in)
                return false;
            if (!parseEntry(nlohmann::json::parse(in, nullptr, false), out) || out.key != key)
                return false;
            std::error_code ec;
            std::filesystem::last_write_time(file, std::filesystem::file_time_type::clock::now(), ec);   // used: kept
            return true;
        }

        // The newest entry of `kind` baked for these fields under any program, with a check set: a candidate
        bool cacheFindFields(const std::filesystem::path& dir, const char* kind, std::int64_t fieldsKey, BakedFields& out)
        {
            if (dir.empty() || fieldsKey < 0)
                return false;
            const std::string prefix = std::string(kind) + "-";
            std::error_code ec;
            std::filesystem::file_time_type newest{};
            bool found = false;
            for (std::filesystem::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec))
            {
                const std::string name = tee::pathText(it->path().filename());
                if (it->path().extension() != ".json" || name.rfind(prefix, 0) != 0)
                    continue;
                const auto when = std::filesystem::last_write_time(it->path(), ec);
                if (found && when <= newest)
                    continue;
                std::ifstream in(it->path(), std::ios::binary);
                BakedFields entry;
                if (!in || !parseEntry(nlohmann::json::parse(in, nullptr, false), entry) || entry.fieldsKey != fieldsKey
                    || entry.check.speeds.empty())
                    continue;
                out = std::move(entry);
                newest = when;
                found = true;
            }
            return found;
        }

        void cacheWrite(const std::filesystem::path& dir, std::size_t most, const char* kind, const BakedFields& baked)
        {
            if (dir.empty())
                return;
            std::error_code ec;
            std::filesystem::create_directories(dir, ec);
            nlohmann::json j;
            j["format"] = "tee-bake-cache";
            j["key"] = baked.key;
            j["fields"] = nlohmann::json::array();
            for (const auto& [path, values] : baked.fields)
                j["fields"].push_back(nlohmann::json::array({path, values}));
            j["stillKnocking"] = baked.stillKnocking;
            j["fieldsKey"] = baked.fieldsKey;
            if (!baked.check.speeds.empty())
                j["check"] = {{"speeds", baked.check.speeds}, {"torque", baked.check.torque},
                              {"retard", baked.check.retard}, {"valid", baked.check.valid}};
            const std::filesystem::path file = cachePath(dir, kind, baked.key);
            const std::filesystem::path temp = tee::withSuffix(file, ".part");   // as a path: a profile outside the code page
            {
                std::ofstream out(temp, std::ios::binary);
                out << j.dump();
                if (!out)
                    return;
            }
            std::filesystem::rename(temp, file, ec);   // whole or not at all
            // the newest `most` kept
            std::vector<std::pair<std::filesystem::file_time_type, std::filesystem::path>> entries;
            for (std::filesystem::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec))
                if (it->path().extension() == ".json")
                    entries.emplace_back(std::filesystem::last_write_time(it->path(), ec), it->path());
            if (entries.size() > most)
            {
                std::sort(entries.begin(), entries.end());
                for (std::size_t i = 0; i + most < entries.size(); ++i)
                    std::filesystem::remove(entries[i].second, ec);
            }
        }

        // The check set: the full-load row at `speeds` on `build` as it stands (its tables applied)
        bool measureCheck(const std::shared_ptr<Sim>& sim, const Build& stated, const std::vector<double>& speeds,
                          PredictOptions predict, BakeCheck& out, std::string& error, const std::atomic<bool>* cancel)
        {
            out = BakeCheck{};
            if (speeds.empty())
                return true;
            // at the air the tables were baked in (atBakeAir), so a check compares like with like
            Build build(stated.fields());
            if (!atBakeAir(stated, build, error))
                return false;
            predict.speeds = speeds;
            predict.pedal = 1.0;
            predict.fields.clear();
            PredictCurve curve;
            if (!predictCurve(sim, build, predict, curve, error, cancel))
                return false;
            if (curve.points.size() != speeds.size())
            {
                error = "the check set's curve has another number of points";
                return false;
            }
            for (const PredictPoint& p : curve.points)
            {
                out.speeds.push_back(p.speed);
                out.torque.push_back(p.valid ? p.torque : 0.0);
                out.retard.push_back(p.valid ? p.retardMean : 0.0);
                out.valid.push_back(p.valid && !p.limited);
            }
            return true;
        }

        // Whether `now` is `stored` within the floor (torque a share, retard degrees; the retard ignored with
        // retard < 0); the first disagreement said in `why`
        bool checkAgrees(const BakeCheck& stored, const BakeCheck& now, double torque, double retard, std::string& why)
        {
            if (stored.speeds.size() != now.speeds.size())
            {
                why = "another number of points";
                return false;
            }
            constexpr double kRpm = 60.0 / (2.0 * 3.14159265358979323846);
            char line[200];
            for (std::size_t i = 0; i < stored.speeds.size(); ++i)
            {
                if (stored.valid[i] != now.valid[i])
                {
                    std::snprintf(line, sizeof line, "at %.0f rpm the point was %s and is %s", stored.speeds[i] * kRpm,
                                  stored.valid[i] ? "a measure" : "not", now.valid[i] ? "a measure" : "not");
                    why = line;
                    return false;
                }
                if (!stored.valid[i])
                    continue;
                if (std::fabs(now.torque[i] - stored.torque[i]) > torque * std::max(std::fabs(stored.torque[i]), 1.0))
                {
                    std::snprintf(line, sizeof line, "at %.0f rpm the torque was %.2f N m and is %.2f",
                                  stored.speeds[i] * kRpm, stored.torque[i], now.torque[i]);
                    why = line;
                    return false;
                }
                if (retard >= 0.0 && std::fabs(now.retard[i] - stored.retard[i]) > retard)
                {
                    std::snprintf(line, sizeof line, "at %.0f rpm the mean retard was %.2f deg and is %.2f",
                                  stored.speeds[i] * kRpm, stored.retard[i], now.retard[i]);
                    why = line;
                    return false;
                }
            }
            return true;
        }

        bool hasTable(const Build& build)
        {
            return build.fieldOf("ecu.maps.knockLimit") >= 0 && build.fieldOf("ecu.maps.knockLimitAuto") >= 0
                   && build.fieldOf("ecu.maps.knockLimitKey") >= 0;
        }

        CalibrationBakeOptions sparkOnly(KnockBakeOptions spark, double debounce, bool lowered)
        {
            CalibrationBakeOptions o;
            o.spark = std::move(spark);
            o.bakeCam = false;
            o.debounceSeconds = debounce;
            o.lowered = lowered;
            return o;
        }
    } // namespace

    CalibrationBakeService::CalibrationBakeService(std::shared_ptr<Sim> sim, CalibrationBakeOptions options)
        : sim_(std::move(sim)), options_(std::move(options))
    {
        options_.debounceSeconds = std::max(options_.debounceSeconds, 0.0);
        secondsPerPoint_ = std::max(options_.secondsPerPoint, 0.0);
        thread_ = std::thread([this] { coordinator(); });
    }

    KnockBakeService::KnockBakeService(std::shared_ptr<Sim> sim, KnockBakeOptions options, double debounceSeconds,
                                       bool lowered)
        : CalibrationBakeService(std::move(sim), sparkOnly(std::move(options), debounceSeconds, lowered))
    {
    }

    CalibrationBakeService::~CalibrationBakeService()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }
        cancel_ = true;
        wake_.notify_all();
        if (thread_.joinable())
            thread_.join();
    }

    void CalibrationBakeService::setState(KnockBakeState s)
    {
        if (state_ != s)
        {
            state_ = s;
            ++revision_;
        }
    }

    bool CalibrationBakeService::sparkWanted(const Build& build)
    {
        return hasTable(build) && !(build.fieldOf("fuel.kind") >= 0 && build.get("fuel.kind") == 1.0);   // 1: Diesel
    }

    bool CalibrationBakeService::camWanted(const Build& build) const
    {
        return options_.bakeCam && build.fieldOf("ecu.maps.camInKey") >= 0 && build.fieldOf("ecu.maps.camIn") >= 0
               && build.fieldOf("valve.inPhaseRange") >= 0 && build.get("valve.inPhaseRange") > 0.0;
    }

    std::string unfitBy(const Build& then, const Build& now)
    {
        const auto get = [](const Build& b, const char* f) { return b.fieldOf(f) >= 0 ? b.get(f) : 0.0; };
        const auto differs = [&](const char* f) { return get(then, f) != get(now, f); };
        for (const char* f : {"engine.cylinders", "engine.layout", "engine.cycle", "engine.redlineSpeed",
                              "engine.redlineTrim"})
            if (differs(f))
                return std::string("spec.") + f;
        // a redline the program derives from the stroke (redlineSpeed 0) follows the displacement and the bore-stroke
        if (get(then, "engine.redlineSpeed") == 0.0 || get(now, "engine.redlineSpeed") == 0.0)
            for (const char* f : {"engine.displacement", "engine.boreStroke"})
                if (differs(f))
                    return std::string("spec.") + f;
        if (differs("ecu.idle.speed"))
            return "spec.ecu.idle.speed";
        // the boost's class: none (0), a turbine (Turbo, Twin, Quad: 1 to 3), a supercharger (4)
        const auto boostClass = [&](const Build& b) {
            const double k = get(b, "boost.kind");
            return k < 0.5 ? 0 : k < 3.5 ? 1 : 2;
        };
        if (boostClass(then) != boostClass(now))
            return "spec.boost.kind";
        for (const char* f : {"boost.layout", "fuel.kind", "valve.model", "intake.model", "boost.model",
                              "exhaust.model", "fuel.model", "ecu.model"})
            if (differs(f))
                return std::string("spec.") + f;
        return {};
    }

    namespace
    {
        // a table's values and its key's, as a build holds them ("ecu.maps.knockLimit", "ecu.maps.knockLimitKey")
        std::vector<double> tableOf(const Build& build, const char* map, const char* key)
        {
            std::vector<double> v;
            if (build.fieldOf(map) >= 0)
                v = build.values(build.fieldOf(map));
            v.push_back(build.fieldOf(key) >= 0 ? build.get(key) : 0.0);
            return v;
        }

        // the first Spec field a table's key holds whose value differs between the two builds, or ""
        std::string firstKeyFieldMoved(const Build& then, const Build& now)
        {
            const auto& all = now.fields().all();
            for (std::size_t i = 0; i < all.size(); ++i)
            {
                const FieldInfo& f = all[i];
                if (f.block != "spec" || f.hidden || !(movesKnock(f) || movesCam(f)))
                    continue;
                if (then.values(static_cast<int>(i)) != now.values(static_cast<int>(i)))
                    return f.path;
            }
            return {};
        }
    } // namespace

    void CalibrationBakeService::see(const Build& build)
    {
        if (sparkWanted(build) && knockLimitCurrent(build, *sim_))
            seenSpark_ = {true, tableOf(build, "ecu.maps.knockLimit", "ecu.maps.knockLimitKey"), build.save()};
        if (camWanted(build) && intakeCamCurrent(build, *sim_))
            seenCam_ = {true, tableOf(build, "ecu.maps.camIn", "ecu.maps.camInKey"), build.save()};
    }

    KnockBakeState CalibrationBakeService::consider(Build& build)
    {
        const bool wantSpark = sparkWanted(build);
        const bool wantCam = camWanted(build);
        if (!hasTable(build))
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            setState(KnockBakeState::NoTable);
            return state_;
        }
        const bool camCurrent = !wantCam || intakeCamCurrent(build, *sim_);
        const bool sparkCurrent = !wantSpark || knockLimitCurrent(build, *sim_);
        if (sparkCurrent && camCurrent)
        {
            // seen current here, the whole build (a table current beside a stale one is not recorded: the edit that made
            // the other stale would become its own baseline)
            see(build);
            const std::lock_guard<std::mutex> lock(mutex_);
            if (asked_ || state_ == KnockBakeState::Waiting || state_ == KnockBakeState::Baking
                || state_ == KnockBakeState::Checking)
                cancel_ = true;   // what runs is for another build: not wanted
            preparing_ = false;   // (a compile for that bake is not this build's: never said past its bake, FP's)
            asked_ = false;
            ready_ = false;
            sparkStale_ = camStale_ = false;
            sparkSetAsideBy_.clear();
            camSetAsideBy_.clear();
            restarted_ = false;
            restartedBy_.clear();
            setState(KnockBakeState::Current);
            return state_;
        }
        // Stale. A stale table this service saw current here, and still those values, whose fields the edit since did
        // not move (unfitBy), plays on while the new one bakes (option 1); any other is set aside now, as before (the
        // engine on its knock control or its auto cam). The bake's own copy has every stale table set aside either way,
        // so what it measures is what it measured before (its tables the same bytes).
        Build copy(build.fields());
        {
            std::vector<std::string> warnings;
            std::string error;
            if (!copy.load(build.save(), BuildPart::Whole, warnings, error))
                return state();
        }
        bool sparkStale = false, camStale = false;
        std::string sparkAside, camAside;
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            sparkAside = sparkSetAsideBy_;
            camAside = camSetAsideBy_;
        }
        const auto judge = [&](bool want, bool current, const char* map, const char* keyField, const char* autoField,
                               const Seen& seen, bool& stale, std::string& aside) {
            if (!want || current)
            {
                aside.clear();
                return;
            }
            if (build.get(autoField) != 0.0)
                return;   // set aside already (by an earlier edit, or never baked): as it was said
            std::string why;
            if (!seen.valid || tableOf(build, map, keyField) != seen.values)
                why = "not seen current here";
            else
            {
                Build then(build.fields());
                std::vector<std::string> warnings;
                std::string error;
                why = then.load(seen.build, BuildPart::Whole, warnings, error) ? unfitBy(then, build)
                                                                               : std::string("not seen current here");
            }
            copy.set(autoField, 1.0);
            if (why.empty())
            {
                stale = true;   // fit: it plays on
                aside.clear();
            }
            else
            {
                build.setValuesOutside(build.fieldOf(autoField), {1.0});   // the service's, not an undo step (above)
                aside = why;
            }
        };
        // the cam first: its Auto switch is in the spark's key, so a cam set aside makes the spark stale too, and the
        // spark is judged after it on what the build then is
        judge(wantCam, camCurrent, "ecu.maps.camIn", "ecu.maps.camInKey", "ecu.maps.camInAuto", seenCam_, camStale,
              camAside);
        const bool sparkNow = !wantSpark || knockLimitCurrent(build, *sim_);
        judge(wantSpark, sparkNow, "ecu.maps.knockLimit", "ecu.maps.knockLimitKey", "ecu.maps.knockLimitAuto",
              seenSpark_, sparkStale, sparkAside);
        // a table still playing from an earlier consider of this same stale build stays playing
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            if (wantSpark && !sparkNow && build.get("ecu.maps.knockLimitAuto") == 0.0)
                sparkStale = true;
            if (wantCam && !camCurrent && build.get("ecu.maps.camInAuto") == 0.0)
                camStale = true;
        }
        if (sparkStale)
            copy.set("ecu.maps.knockLimitAuto", 1.0);
        if (camStale)
            copy.set("ecu.maps.camInAuto", 1.0);
        const std::int64_t sparkKey = wantSpark ? knockLimitKey(copy, *sim_) : 0;
        const std::int64_t camKey = wantCam ? intakeCamKey(copy, *sim_) : 0;
        // the wait: the larger of the floor and a share of the expected bake at this machine's rate, at most the
        // ceiling; the floor alone with no rate yet, or when nothing plays meanwhile (every stale table set aside)
        const std::lock_guard<std::mutex> lock(mutex_);
        sparkStale_ = sparkStale;
        camStale_ = camStale;
        sparkSetAsideBy_ = sparkAside;
        camSetAsideBy_ = camAside;
        if (sparkKey == sparkKey_ && camKey == camKey_ && state_ != KnockBakeState::Failed
            && state_ != KnockBakeState::Current)
            return state_;   // asked already (waiting, baking, or ready to take)
        // an edit that sets aside a bake asked or running: which field moved the keys
        const bool inFlight = asked_ || state_ == KnockBakeState::Waiting || state_ == KnockBakeState::Baking
                              || state_ == KnockBakeState::Checking;
        restarted_ = false;
        restartedBy_.clear();
        if (inFlight && !askedBuild_.empty())
        {
            Build then(build.fields());
            std::vector<std::string> warnings;
            std::string error;
            if (then.load(askedBuild_, BuildPart::Whole, warnings, error))
            {
                restarted_ = true;
                restartedBy_ = firstKeyFieldMoved(then, build);
            }
        }
        double wait = std::max(options_.debounceSeconds, 0.0);
        if ((sparkStale || camStale) && secondsPerPoint_ > 0.0)
        {
            const int points = (wantSpark && !sparkNow ? sparkPointsOf(copy) : 0)
                               + (wantCam && !camCurrent ? camPointsOf(copy) + (wantSpark ? sparkPointsOf(copy) : 0) : 0);
            const double share = options_.debounceShare * points * secondsPerPoint_;
            wait = std::min(std::max(wait, share), std::max(wait, options_.debounceMostSeconds));
        }
        sparkKey_ = sparkKey;
        camKey_ = camKey;
        json_ = copy.save();
        askedBuild_ = build.save();
        asked_ = true;
        ready_ = false;
        kept_.clear();
        waitSeconds_ = wait;
        due_ = std::chrono::steady_clock::now()
               + std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(wait));
        cancel_ = true;   // a bake running is of an older build
        preparing_ = false;
        setState(KnockBakeState::Waiting);
        wake_.notify_all();
        return state_;
    }

    int CalibrationBakeService::sparkPointsOf(const Build& b) const
    {
        const bool turbo = b.fieldOf("boost.kind") >= 0 && b.get("boost.kind") >= 1.0 && b.get("boost.kind") <= 3.0;
        return options_.spark.speeds
               * (static_cast<int>(options_.spark.pedals.size()) + (turbo ? options_.spark.boostSteps : 0));
    }

    int CalibrationBakeService::camPointsOf(const Build& b) const
    {
        const double range = b.fieldOf("valve.inPhaseRange") >= 0 ? b.get("valve.inPhaseRange") : 0.0;
        return (static_cast<int>(range / std::max(options_.cam.step, 1.0)) + 1) * std::max(options_.cam.predict.points, 2);
    }

    BakeStatus CalibrationBakeService::status() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        BakeStatus s;
        s.state = state_;
        s.sparkStale = sparkStale_;
        s.camStale = camStale_;
        s.sparkSetAsideBy = sparkSetAsideBy_;
        s.preparing = preparing_;
        s.camSetAsideBy = camSetAsideBy_;
        s.waiting = state_ == KnockBakeState::Waiting && asked_;
        s.waitSeconds = waitSeconds_;
        if (s.waiting)
            s.secondsLeft = std::max(0.0, std::chrono::duration<double>(due_ - std::chrono::steady_clock::now()).count());
        if (state_ == KnockBakeState::Baking || state_ == KnockBakeState::Checking)
        {
            s.stage = stage_;
            s.done = done_points_.load();
            s.total = total_points_.load();
        }
        s.restarted = restarted_;
        s.restartedBy = restartedBy_;
        s.kept = kept_;
        s.bakesStarted = bakesStarted_;
        s.secondsPerPoint = secondsPerPoint_;
        return s;
    }

    bool CalibrationBakeService::take(CalibrationBakeResult& out)
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!ready_)
            return false;
        out = done_;
        ready_ = false;
        return true;
    }

    bool CalibrationBakeService::take(KnockBakeResult& out)
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!ready_ || done_.hasCam || !done_.hasSpark || done_.spark.cached)
            return false;
        out = done_.sparkMeasured;
        ready_ = false;
        return true;
    }

    bool CalibrationBakeService::takeAndApply(Build& build, std::string& error)
    {
        CalibrationBakeResult r;
        if (!take(r))
            return false;
        bool applied = false;
        bool anyChecked = false, anyBaked = false;
        const auto note = [&](const BakedFields& f) {
            anyChecked = anyChecked || f.checked;
            anyBaked = anyBaked || (!f.checked && !f.cached);
        };
        if (r.hasCam && intakeCamKey(build, *sim_) == r.cam.key)
        {
            if (!applyFields(build, r.cam, error))
                return false;
            applied = true;
            note(r.cam);
        }
        if (r.hasSpark && knockLimitKey(build, *sim_) == r.spark.key)
        {
            if (!applyFields(build, r.spark, error))
                return false;
            applied = true;
            note(r.spark);
            const std::lock_guard<std::mutex> lock(mutex_);
            last_ = r.spark;
            haveLast_ = true;
        }
        if (applied)
        {
            see(build);   // what is current now is what a later edit may play on
            const std::lock_guard<std::mutex> lock(mutex_);
            lastChecked_ = anyChecked && !anyBaked;
            if (knockLimitCurrent(build, *sim_))
                sparkStale_ = false, sparkSetAsideBy_.clear();
            if (intakeCamCurrent(build, *sim_))
                camStale_ = false, camSetAsideBy_.clear();
        }
        // both current now: so it says (consider() need not be called for it)
        if (applied && (!sparkWanted(build) || knockLimitCurrent(build, *sim_))
            && (!camWanted(build) || intakeCamCurrent(build, *sim_)))
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            if (!asked_)
                setState(KnockBakeState::Current);
        }
        return applied;
    }

    KnockBakeState CalibrationBakeService::state() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return state_;
    }

    std::string CalibrationBakeService::stage() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return state_ == KnockBakeState::Baking || state_ == KnockBakeState::Checking ? stage_ : std::string();
    }

    CalibrationBakeService::Progress CalibrationBakeService::progress() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (state_ != KnockBakeState::Baking && state_ != KnockBakeState::Checking)
            return {};
        return {done_points_.load(), total_points_.load()};
    }

    void CalibrationBakeService::yieldTo(const PredictService& predict)
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        yieldTo_ = predict.busyFlag();
    }

    void CalibrationBakeService::stopYielding()
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        yieldTo_.reset();
    }

    bool CalibrationBakeService::lastSpark(BakedFields& out) const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        if (!haveLast_)
            return false;
        out = last_;
        return true;
    }

    bool CalibrationBakeService::lastWasChecked() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return lastChecked_;
    }

    int CalibrationBakeService::stillKnockingCells() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        int n = 0;
        if (haveLast_)
            for (const auto& row : last_.stillKnocking)
                for (const bool k : row)
                    n += k ? 1 : 0;
        return n;
    }

    std::string CalibrationBakeService::error() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return error_;
    }

    void CalibrationBakeService::coordinator()
    {
        if (options_.lowered)   // below our audio and frame, with the workers it starts (ThreadPriority.h)
            lowerThisThread(Background::Bake);
        std::unique_lock<std::mutex> lock(mutex_);
        while (!stop_)
        {
            if (!asked_)
            {
                // idle: the full-rate program a bake measured on is kept a while (CalibrationBakeOptions::
                // keepFullRateSeconds: a person who edits edits again, and its compile is 7 to 9 s), then let go
                // (freed here unless another holds it), a compile still running with it
                if (!idle_)   // the first look since a job: its keep runs from here
                {
                    idle_ = true;
                    idleSince_ = std::chrono::steady_clock::now();
                }
                if (fullRate_)
                {
                    const auto until = idleSince_ + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                                                        std::chrono::duration<double>(options_.keepFullRateSeconds));
                    if (options_.keepFullRateSeconds > 0.0 && std::chrono::steady_clock::now() < until)
                    {
                        wake_.wait_until(lock, until);
                        continue;
                    }
                    std::shared_ptr<FullRateProgram> freed = std::move(fullRate_);
                    lock.unlock();
                    freed.reset();
                    lock.lock();
                    continue;
                }
                wake_.wait(lock);
                continue;
            }
            if (std::chrono::steady_clock::now() < due_)
            {
                wake_.wait_until(lock, due_);   // an edit within the debounce moves due_ and wakes it
                continue;
            }
            asked_ = false;
            idle_ = false;
            const std::string json = json_;
            const std::int64_t sparkKey = sparkKey_, camKey = camKey_;
            cancel_ = false;
            stage_.clear();
            ++bakesStarted_;
            ++revision_;
            // (the state stays Waiting until a stage says whether it checks or bakes: a table taken from the cache by
            // its key does neither, and the status line never says "baking" for a check)
            lock.unlock();

            // What the worker says of its bake while it runs is said only while the bake is wanted. consider() gives one up
            // under the lock (cancel_ raised, the state its own: Current, or Waiting for the next) and the worker comes to
            // it later: a word said after that stood for a bake that was no more, and Checking stood for good, with
            // nothing running to end it (FP, 23 Dec: docs/handoffs/fp-stamps.md, row 3).

            // The program the bake measures on: the engine's own at its full rate, whatever quality the engine plays
            // at (the lead's ruling, 24 Dec: a table is a function of the build, not of a preference; Economy's own
            // bakes are the worse, N3's measures). At Economy that is a program of its own, compiled here when a bake
            // first wants it (seconds; BakeStatus::preparing meanwhile) and let go once the service has been idle
            // keepFullRateSeconds; the keys are the same either way (Sim::bakeHash). The bake runs on the options' own
            // workers, lowered (below).
            std::shared_ptr<Sim> m = sim_;
            const bool economy = sim_->rateDefined();
            std::string prepareError;
            if (economy)
            {
                if (!fullRate_)   // the full-rate program: this program's, shared (one compile in flight for it)
                    fullRate_ = FullRateProgram::of(sim_, options_.lowered);
                if (!fullRate_->ready())
                {
                    {
                        // (said only while the bake is wanted, as every word below: FP's, 24 Dec)
                        const std::lock_guard<std::mutex> guard(mutex_);
                        if (!cancel_.load())
                        {
                            preparing_ = true;
                            setState(KnockBakeState::Baking);
                            ++revision_;
                        }
                    }
                    // waited for in steps, left at once on cancel_ (an edit, or the service's end): the compile goes
                    // on alone, and the next asker (this service's next job, or another service) takes it
                    while (!fullRate_->waitFor(std::chrono::milliseconds(20)) && !cancel_.load())
                    {
                    }
                    {
                        const std::lock_guard<std::mutex> guard(mutex_);
                        if (preparing_)
                        {
                            preparing_ = false;
                            ++revision_;
                        }
                    }
                    if (!fullRate_->ready())
                    {
                        lock.lock();   // given up: its giver has said so (consider(), or the end)
                        continue;
                    }
                }
                m = fullRate_->program();
                if (m == nullptr)   // failed: asked afresh by the next job
                {
                    prepareError = fullRate_->error();
                    fullRate_.reset();
                }
            }
            if (m == nullptr)   // the full-rate program would not compile: no bake at another rate in its place
            {
                lock.lock();
                if (stop_ || asked_ || sparkKey != sparkKey_ || camKey != camKey_ || cancel_)
                    continue;
                error_ = "the bake's full-rate program: " + prepareError;
                setState(KnockBakeState::Failed);
                ++revision_;
                continue;
            }

            // a stage taken without a measure (from the cache, or current already), for the status
            const auto keep = [&](const std::string& stage) {
                const std::lock_guard<std::mutex> guard(mutex_);
                if (cancel_.load())
                    return;
                kept_.push_back(stage);
                ++revision_;
            };
            const auto at = [&](const char* stage, int total) {
                const std::lock_guard<std::mutex> guard(mutex_);
                if (cancel_.load())
                    return;
                stage_ = stage;
                done_points_ = 0;
                total_points_ = total;
                ++revision_;
            };
            // each point counted, and the bake waiting between points while the ribbon's curve is wanted
            std::atomic<int> measured{0};   // this bake's points, for the machine's rate
            const auto bakeStart = std::chrono::steady_clock::now();
            const auto onPoint = [this, &measured] {
                ++measured;
                ++done_points_;
                ++revision_;
                std::shared_ptr<const std::atomic<bool>> busy;
                {
                    const std::lock_guard<std::mutex> guard(mutex_);
                    busy = yieldTo_;
                }
                while (busy && !cancel_.load() && busy->load())
                    std::this_thread::sleep_for(std::chrono::milliseconds(20));
            };
            // the stage's total as the bake says it before each phase: the points counted so far and those it will
            // still measure (its corrections, a cam's later rows, known as each begins), so the count is never over
            // it (it read "the cam 58 of 40": later phases' points counted against the first plan)
            const auto onPlan = [this](int points) {
                const std::lock_guard<std::mutex> guard(mutex_);
                if (cancel_.load())
                    return;
                total_points_ = done_points_.load() + points;
                ++revision_;
            };
            // the check set measured after a stage, its own points
            const auto planCheck = [&](const std::vector<double>& speeds) {
                onPlan(static_cast<int>(speeds.size()));
            };
            KnockBakeOptions spark = options_.spark;
            spark.predict.onPoint = onPoint;
            spark.onPlan = onPlan;
            CamBakeOptions cam = options_.cam;
            cam.predict.onPoint = onPoint;
            cam.onPlan = onPlan;
            // At Economy the bake runs on the options' own workers (the cores this process may use less one), lowered with
            // its coordinator: on 4 cores 42 s to the tables against 80 on one worker, the player beside it 0 blocks late
            // in three runs. On 2 cores that count is ONE worker, as the round's: some 60 to 67 s, the player's worst
            // block 4.2 ms. Three there were weighed and not taken (the lead's, 31 Dec): 45 s, but the worst block 7.3 ms;
            // on a two-core machine the sound comes before the bake's seconds (docs/handoffs/c-economy-threads.md). The
            // workers decide only how many shares run at once: the same points, the same tables, to the bit (EngineTest:
            // "an Economy bake's tables are the same to the bit on one worker and on several").
            const auto sparkPoints = [&](const Build& b) {
                const bool turbo = b.fieldOf("boost.kind") >= 0 && b.get("boost.kind") >= 1.0 && b.get("boost.kind") <= 3.0;
                return spark.speeds * (static_cast<int>(spark.pedals.size()) + (turbo ? spark.boostSteps : 0));
            };
            const auto camPoints = [&](const Build& b) {
                const double range = b.fieldOf("valve.inPhaseRange") >= 0 ? b.get("valve.inPhaseRange") : 0.0;
                return (static_cast<int>(range / std::max(cam.step, 1.0)) + 1) * std::max(cam.predict.points, 2);
            };
            CalibrationBakeResult result;
            std::string error;
            Build build(m->fields());
            std::vector<std::string> warnings;
            bool ok = build.load(json, BuildPart::Whole, warnings, error);
            // a stage: taken from the cache by its key, else baked, applied to the copy, and kept
            const std::filesystem::path& cache = options_.cacheDirectory;
            // the stage running is a check (Checking) or a bake (Baking)
            const auto doing = [&](KnockBakeState s) {
                const std::lock_guard<std::mutex> guard(mutex_);
                if (!cancel_.load())
                    setState(s);
            };
            // a candidate baked for these fields under another program, checked on this one: true when it agreed and
            // `build` has it now, re-keyed (`keyField` set to `key`), in `out`; false to bake (or with cancel_, stop)
            const auto verified = [&](const char* kind, const char* const* fields, std::size_t nFields,
                                      const char* keyField, std::int64_t key, std::int64_t fieldsKey, const char* name,
                                      bool idle, BakedFields& out) {
                BakedFields candidate;
                if (!options_.verifiedReuse || !cacheFindFields(cache, kind, fieldsKey, candidate))
                    return false;
                if (idle && options_.idleScenarios.empty())
                    return false;   // a cam is not reused with its idle unchecked
                doing(KnockBakeState::Checking);
                at(name, static_cast<int>(candidate.check.speeds.size()));
                Build trial(m->fields());
                std::vector<std::string> w;
                std::string e;
                if (!trial.load(build.save(), BuildPart::Whole, w, e) || !applyFields(trial, candidate, e)
                    || !trial.set(keyField, static_cast<double>(key)))
                    return false;
                BakeCheck now;
                std::string why;
                bool agrees = measureCheck(m, trial, candidate.check.speeds, spark.predict, now, e, &cancel_)
                              && !cancel_.load()
                              && checkAgrees(candidate.check, now, options_.checkTorque,
                                             idle ? -1.0 : options_.checkRetard, why);
                if (agrees && idle)
                {
                    IdleCheck ic;
                    agrees = checkIdle(m, trial, options_.idleScenarios, ic, e)
                             && std::fabs(ic.warmMean - ic.asked) <= 100.0 && ic.warmSd < 25.0;
                }
                if (!agrees)
                    return false;
                if (!applyFields(build, candidate, error) || !build.set(keyField, static_cast<double>(key)))
                    return false;
                out = BakedFields{};
                out.key = key;
                for (std::size_t i = 0; i < nFields; ++i)
                    if (const int f = build.fieldOf(fields[i]); f >= 0)
                        out.fields.emplace_back(fields[i], build.values(f));
                out.stillKnocking = candidate.stillKnocking;
                out.checked = true;
                out.fieldsKey = fieldsKey;
                out.check = now;
                cacheWrite(cache, options_.cacheEntries, kind, out);
                return true;
            };
            const auto sparkStage = [&](const char* name) {
                const std::int64_t key = knockLimitKey(build, *m);
                if (cacheRead(cache, "spark", key, result.spark))
                {
                    keep(name);
                    return applyFields(build, result.spark, error);
                }
                const std::int64_t fieldsKey = knockLimitFieldsKey(build);
                if (verified("spark", kSparkFields, std::size(kSparkFields), "ecu.maps.knockLimitKey", key, fieldsKey,
                             name, false, result.spark))
                {
                    keep(name);
                    return true;
                }
                if (cancel_.load())
                    return false;
                doing(KnockBakeState::Baking);
                at(name, sparkPoints(build));
                if (!bakeKnockLimit(m, build, spark, result.sparkMeasured, error, &cancel_)
                    || !applyKnockLimit(build, result.sparkMeasured, error))
                    return false;
                result.spark = capture(build, kSparkFields, result.sparkMeasured.key);
                result.spark.stillKnocking = result.sparkMeasured.stillKnocking;
                result.spark.fieldsKey = fieldsKey;
                // its check set, measured now with it applied: what a later program is checked against
                if (!cache.empty() && options_.verifiedReuse)
                {
                    planCheck(result.sparkMeasured.speeds);
                    if (!measureCheck(m, build, result.sparkMeasured.speeds, spark.predict, result.spark.check, error,
                                      &cancel_))
                        return false;
                }
                if (!cancel_.load())
                    cacheWrite(cache, options_.cacheEntries, "spark", result.spark);
                return true;
            };
            const auto camStage = [&] {
                const std::int64_t key = intakeCamKey(build, *m);
                if (cacheRead(cache, "cam", key, result.cam))
                {
                    keep("cam");
                    return applyFields(build, result.cam, error);
                }
                const std::int64_t fieldsKey = intakeCamFieldsKey(build);
                if (verified("cam", kCamFields, std::size(kCamFields), "ecu.maps.camInKey", key, fieldsKey, "cam", true,
                             result.cam))
                {
                    keep("cam");
                    return true;
                }
                if (cancel_.load())
                    return false;
                doing(KnockBakeState::Baking);
                at("cam", camPoints(build));
                if (!bakeIntakeCam(m, build, cam, result.camMeasured, error, &cancel_)
                    || !applyIntakeCam(build, result.camMeasured, error))
                    return false;
                result.cam = capture(build, kCamFields, result.camMeasured.key);
                result.cam.fieldsKey = fieldsKey;
                if (!cache.empty() && options_.verifiedReuse)
                {
                    planCheck(result.camMeasured.speeds);
                    if (!measureCheck(m, build, result.camMeasured.speeds, spark.predict, result.cam.check, error,
                                      &cancel_))
                        return false;
                }
                if (!cancel_.load())
                    cacheWrite(cache, options_.cacheEntries, "cam", result.cam);
                return true;
            };
            // the spark, if wanted and stale, applied to the copy
            if (ok && sparkWanted(build) && !knockLimitCurrent(build, *m))
            {
                ok = sparkStage("spark map");
                result.hasSpark = ok;
            }
            else if (ok && sparkWanted(build))
                keep("spark map");   // current already: the edit moved the cam alone
            // the cam on that spark, if wanted and stale, applied to the copy; the spark again if that made it stale
            if (ok && camWanted(build) && !intakeCamCurrent(build, *m))
            {
                ok = camStage();
                result.hasCam = ok;
                if (ok && sparkWanted(build) && !knockLimitCurrent(build, *m))
                {
                    ok = sparkStage("spark map again");
                    result.hasSpark = ok;
                }
            }

            lock.lock();
            // this machine's rate, from a bake that measured (what the next wait is reckoned from)
            if (ok && !cancel_ && measured.load() > 0)
                secondsPerPoint_ = std::chrono::duration<double>(std::chrono::steady_clock::now() - bakeStart).count()
                                   / measured.load();
            if (stop_ || asked_ || sparkKey != sparkKey_ || camKey != camKey_ || cancel_)
                continue;   // a newer build was asked meanwhile, or this one was set aside: dropped
            stage_.clear();
            if (ok)
            {
                done_ = std::move(result);
                ready_ = true;
                error_.clear();
                setState(KnockBakeState::Ready);
            }
            else
            {
                error_ = error;
                setState(KnockBakeState::Failed);
            }
            ++revision_;
        }
    }
} // namespace tee
