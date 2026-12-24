// ui/app/host/HostSources.cpp: see HostSources.h.
#include "app/host/HostSources.h"

#include "tee/Fields.h"

#include <algorithm>
#include <cmath>

namespace tee::ui
{
    // ---- the dyno ---------------------------------------------------------------------------------------------------
    namespace
    {
        // The predicted curve reads the runs' telemetry too (the lead, 26 Nov: the boost at a point beside its marks),
        // each at the point's end (PredictPoint::fields): boost.pressure and engine.manifold, which every build has.
        tee::PredictOptions withFields(tee::PredictOptions o)
        {
            if (o.fields.empty())
                o.fields = { "boost.pressure", "engine.manifold" };
            return o;
        }
    }

    ServiceDyno::ServiceDyno(std::shared_ptr<tee::Sim> sim, const tee::Build& build, tee::DynoPlan plan,
                             tee::PredictOptions predict)
        : build_(build), plan_(std::move(plan)), sim_(sim), predict_(std::move(sim), withFields(std::move(predict)))
    {
        if (plan_.fields.empty())
            plan_.fields = { "boost.pressure", "engine.manifold" };
    }

    DynoTrace ServiceDyno::traceOf(const tee::DynoCurve& c, std::string name)
    {
        DynoTrace t;
        t.name = std::move(name);
        t.fields = c.fields;
        t.settled = c.settled ? 1 : 0;   // a sweep's is said -1 by startRun's caller (runStepped_)
        t.values.assign(c.fields.size(), {});
        for (const tee::DynoPoint& p : c.points)
        {
            t.speed.push_back(p.speed);
            t.torque.push_back(p.torque);
            t.power.push_back(p.power);
            t.knock.push_back(p.knockLimited ? 1 : 0);
            t.retardMin.push_back(p.retardMin);
            t.retardMax.push_back(p.retardMax);
            t.limited.push_back(p.limited ? 1 : 0);   // the runner's word (U4's DYNO yields to it)
            for (std::size_t f = 0; f < t.values.size(); ++f)
                t.values[f].push_back(f < p.fields.size() ? p.fields[f] : 0.0);
        }
        return t;
    }

    DynoTrace ServiceDyno::traceOf(const tee::PredictCurve& c, std::string name, const std::vector<std::string>& fields)
    {
        DynoTrace t;
        t.name = std::move(name);
        t.fields = fields;
        t.values.assign(fields.size(), {});
        for (const tee::PredictPoint& p : c.points)
        {
            t.speed.push_back(p.speed);
            t.torque.push_back(p.torque);
            t.power.push_back(p.power);
            t.limited.push_back(p.limited ? 1 : 0);
            t.knock.push_back(p.knockLimited ? 1 : 0);
            t.torqueSe.push_back(p.torqueSe);
            t.settledCycles.push_back(p.settledCycles);
            t.retardMin.push_back(p.retardMin);
            t.retardMax.push_back(p.retardMax);
            for (std::size_t f = 0; f < t.values.size(); ++f)
                t.values[f].push_back(f < p.fields.size() ? p.fields[f] : std::nan(""));
            t.pointFlags.push_back(static_cast<char>((!p.settled ? DynoTrace::kNotSettled : 0)
                                                     | (p.approachForced ? DynoTrace::kForced : 0)
                                                     | (p.boostHunting ? DynoTrace::kBoostRipple : 0)));
        }
        return t;
    }

    void ServiceDyno::tick(float dt)
    {
        // An edit (any change of the build's hash, an undo and a load too): wait for a quiet, then ask. The first
        // build is asked for at once.
        const std::uint64_t h = build_.hash();
        before_.watch(h, build_.gestureOpen());
        if (h != seen_)
        {
            seen_ = h;
            quiet_ = first_ ? 1e-6 : kQuiet;
            first_ = false;
            ++revision_;
        }
        if (quiet_ > 0.0 && (quiet_ -= dt) <= 0.0)
        {
            quiet_ = 0.0;
            request_ = predict_.request(build_);
            requestedHash_ = build_.hash();
            before_.asked(requestedHash_);
            ++requests_;
            ++revision_;
        }
        // Each curve for the newest request: the coarse one at once, then filled in, then refined. The first curve of
        // a new build brings its ghost with it (BeforeCurve).
        tee::PredictCurve curve;
        while (predict_.take(curve))
        {
            if (curve.request != request_)
                continue;
            predicted_ = traceOf(curve, "predicted", predict_.options().fields);
            predicted_.source = dynoPredictedSource(predicted_);
            predictedFor_ = requestedHash_;
            refined_ = curve.refined;
            before_.arrived(predicted_, refined_);
            ++revision_;
        }
        if (predict_.revision() != predictRevision_)
        {
            predictRevision_ = predict_.revision();   // its progress, busy or error moved
            ++revision_;
        }
        if (runner_ != nullptr)
        {
            tee::DynoCurve run;
            if (runner_->take(run))
            {
                running_ = false;
                if (!run.cancelled)
                {
                    runs_.push_back(traceOf(run, runName_));
                    runs_.back().source = runSource_;
                    if (!runStepped_)
                        runs_.back().settled = -1;   // a sweep: its walls are not said
                }
                ++revision_;
            }
            else if (running_)
                if (std::string why = runner_->error(); !why.empty())
                {
                    // It failed: no curve comes of it. The service goes too, the next run's own then with no error of
                    // this one's to say (it keeps its last until a run succeeds).
                    runError_ = std::move(why);
                    runner_.reset();
                    running_ = false;
                    ++revision_;
                }
        }
    }

    bool ServiceDyno::startRun(const DynoRequest& r)
    {
        if (running_)
            return false;   // its curve is still to come, and would land under this one's name
        runError_.clear();
        if (runner_ == nullptr)
            runner_ = std::make_unique<tee::DynoService>(sim_);
        tee::DynoPlan p = plan_;
        p.chassis = r.chassis;
        p.from = r.from;
        p.to = r.to;
        p.rate = r.rate;
        p.pedal = r.pedal;
        if (!r.steps.empty())
        {
            p.steps = r.steps;
            p.settle = r.dwell;
            p.settleExhaust = r.settleExhaust;
        }
        runStepped_ = !r.steps.empty();
        // r.gear: DynoPlan has no gear yet (card C); a chassis run is in the car's gear.
        runName_ = r.name.empty() ? "Run " + std::to_string(runs_.size() + 1) : r.name;
        runSource_ = dynoMeasuredSource(r);   // what it measured, fixed: the name is the person's
        tee::DynoCurve cached;
        if (runner_->request(build_, p, cached))
        {
            runs_.push_back(traceOf(cached, runName_));
            runs_.back().source = runSource_;
            if (!runStepped_)
                runs_.back().settled = -1;
            running_ = false;
        }
        else
            running_ = true;
        ++revision_;
        return true;
    }

    void ServiceDyno::stopRun()
    {
        // A request for nothing new cancels the one running; its curve, cancelled, is not kept.
        runner_.reset();
        runError_.clear();
        running_ = false;
        ++revision_;
    }

    // ---- the Scope --------------------------------------------------------------------------------------------------
    SimScope::SimScope(tee::SimHost& host) : host_(host) {}

    int SimScope::find(std::string_view name) const
    {
        if (!host_.loaded())
            return -1;
        const tee::FieldInfo* f = host_.fields().find("scope." + std::string(name));
        if (f == nullptr)
            return -1;
        auto& fields = const_cast<std::vector<const tee::FieldInfo*>&>(fields_);
        const auto it = std::find(fields.begin(), fields.end(), f);
        if (it != fields.end())
            return static_cast<int>(it - fields.begin());
        fields.push_back(f);
        return static_cast<int>(fields.size()) - 1;
    }

    double SimScope::scalar(std::string_view name) const
    {
        const tee::FieldInfo* f = host_.fields().find("scope." + std::string(name));
        return f != nullptr && have_ ? frame_.get(*f) : 0.0;
    }

    void SimScope::poll() const
    {
        // Asking keeps the host copying for about half a second; the newest copy is kept.
        if (!host_.loaded())
            return;
        tee::ScopeFrame f;
        if (host_.scope(f) && (!have_ || f.block != lastBlock_))
        {
            ++generation_;
            frame_ = std::move(f);
            lastBlock_ = frame_.block;
            have_ = true;
        }
    }

    std::uint64_t SimScope::generation() const
    {
        poll();
        return generation_;
    }

    int SimScope::read(int handle, float* out, int max)
    {
        if (handle < 0 || handle >= static_cast<int>(fields_.size()) || max <= 0)
            return 0;
        poll();
        if (!have_)
            return 0;
        const tee::FieldInfo& field = *fields_[static_cast<std::size_t>(handle)];
        std::size_t n = field.count;
        // The per-degree arrays hold a cycle of `degrees`; the pipe's `pipePoints`.
        if (field.path == "scope.pipePressure")
            n = std::min(n, static_cast<std::size_t>(std::max(0.0, scalar("pipePoints"))));
        else if (n > 1 && field.extents.size() == 1)
        {
            const double d = scalar("degrees");
            if (d > 0.0 && static_cast<std::size_t>(d) <= n)
                n = static_cast<std::size_t>(d);
        }
        n = std::min(n, static_cast<std::size_t>(max));
        for (std::size_t i = 0; i < n; ++i)
            out[i] = static_cast<float>(frame_.get(field, i));
        return static_cast<int>(n);
    }

    // ---- ServiceBake ------------------------------------------------------------------------------------------------
    ServiceBake::ServiceBake(std::shared_ptr<tee::Sim> sim, tee::Build& build, tee::CalibrationBakeOptions options)
        : sim_(sim), build_(build), bakes_(std::move(sim), std::move(options))
    {
    }

    void ServiceBake::tick()
    {
        // A change of the build (or the first frame): consider it; its own write (the table set aside) is seen here
        // and not considered again.
        if (first_ || build_.hash() != seen_)
        {
            first_ = false;
            const std::uint64_t considered = build_.hash();
            bakes_.consider(build_);
            seen_ = build_.hash();
            if (seen_ != considered && wrote)
                wrote(considered, seen_);   // its own write too (a stale table set aside)
        }
        // What finished, applied while still the build's (the cam, then the spark: the service keeps the order).
        std::string error;
        const std::uint64_t before = build_.hash();
        const bool applied = bakes_.takeAndApply(build_, error);
        if (applied || !error.empty())
        {
            applyError_ = applied ? std::string() : error;
            ++applied_;
            if (applied)
                appliedTables_ = tables();
        }
        if (build_.hash() != before)
        {
            // The tables written: the service asked again, so it says "baked" (left alone it stays "baked, to apply";
            // found in a real run on first.json), and these writes are not taken for an edit to bake for.
            bakes_.consider(build_);
            seen_ = build_.hash();
            if (wrote)
                wrote(before, seen_);
        }
    }

    std::string ServiceBake::state() const
    {
        if (!applyError_.empty())
            return "bake failed";
        const std::string s = tee::knockBakeStateName(bakes_.state());
        // Done: "calibration checked" when the tables taken were a cached bake checked on this program (card C's
        // verified reuse), else "baked".
        if (s == "baked")
            return checked() ? "calibration checked" : s;
        const bool checking = s == "checking calibration";
        if (s != "baking" && !checking)
            return s;
        // Working: its stage and its count ("baking cam 23 of 42", "checking spark map 3 of 9"); none chosen yet: the
        // word alone ("baking", "checking calibration").
        const std::string stage = bakes_.stage();
        if (stage.empty())
            return s;
        const auto p = bakes_.progress();
        return (checking ? "checking " : "baking ") + stage
            + (p.total > 0 ? " " + std::to_string(p.done) + " of " + std::to_string(p.total) : std::string());
    }

    BakeStatus::Phase bakePhaseOf(tee::KnockBakeState state, bool lastWasChecked) noexcept
    {
        switch (state)
        {
            case tee::KnockBakeState::NoTable: return BakeStatus::Phase::none;
            case tee::KnockBakeState::Current: return lastWasChecked ? BakeStatus::Phase::checked : BakeStatus::Phase::baked;
            case tee::KnockBakeState::Ready: return BakeStatus::Phase::applying;   // done, not yet written: tick() takes it in
            case tee::KnockBakeState::Waiting: return BakeStatus::Phase::resting;
            case tee::KnockBakeState::Baking: return BakeStatus::Phase::baking;
            case tee::KnockBakeState::Checking: return BakeStatus::Phase::checking;
            case tee::KnockBakeState::Failed: return BakeStatus::Phase::failed;
        }
        return BakeStatus::Phase::none;
    }

    BakeStatus ServiceBake::status() const
    {
        BakeStatus b;
        if (!applyError_.empty())
        {
            b.phase = BakeStatus::Phase::failed;
            b.error = applyError_;
            return b;
        }
        const tee::BakeStatus h = bakes_.status();
        b.phase = bakePhaseOf(h.state, checked());
        if (b.phase == BakeStatus::Phase::failed)
            b.error = bakes_.error();
        if (h.waiting)
            b.phase = BakeStatus::Phase::resting;
        if (b.phase == BakeStatus::Phase::baking || b.phase == BakeStatus::Phase::checking)
        {
            b.stage = h.stage;
            b.done = h.done;
            b.total = h.total;
        }
        // A table plays while stale and not set aside; set aside (today's behaviour: the Auto switch, the formula) said
        // only when no stale table plays.
        b.staleSpark = h.sparkStale && h.sparkSetAsideBy.empty();
        b.staleCam = h.camStale && h.camSetAsideBy.empty();
        b.setAside = (!h.sparkSetAsideBy.empty() || !h.camSetAsideBy.empty()) && !b.staleSpark && !b.staleCam;
        // The field that restarted it by its label as the inspector names it ("Compression" -> "compression").
        if (h.restarted && !h.restartedBy.empty())
        {
            const tee::FieldInfo* f = build_.fields().find(h.restartedBy);
            std::string name = f != nullptr && !f->label.empty() ? f->label : h.restartedBy.substr(h.restartedBy.rfind('.') + 1);
            if (name.size() > 1 && name[0] >= 'A' && name[0] <= 'Z' && !(name[1] >= 'A' && name[1] <= 'Z'))
                name[0] = static_cast<char>(name[0] - 'A' + 'a');   // "Compression" -> "compression"; "ECU" stays
            b.restartedBy = name;
        }
        for (const std::string& k : h.kept)
            b.kept += (b.kept.empty() ? "" : " and ") + k;
        return b;
    }

    std::vector<std::vector<bool>> ServiceBake::stillKnocking() const
    {
        tee::BakedFields last;
        if (!bakes_.lastSpark(last))
            return {};
        // the build has that table now (its values, its key, not set aside), not another build's or one of its own
        for (const auto& [path, values] : last.fields)
            if (const int f = build_.fieldOf(path); f < 0 || build_.values(f) != values)
                return {};
        return last.stillKnocking;
    }

    int ServiceBake::stillKnockingCells() const
    {
        int n = 0;
        for (const auto& speed : stillKnocking())
            n += static_cast<int>(std::count(speed.begin(), speed.end(), true));
        return n;
    }

    std::vector<std::vector<double>> ServiceBake::tables() const
    {
        std::vector<std::vector<double>> out;
        for (const char* path : { "ecu.maps.knockLimit", "ecu.maps.knockLimitKey", "ecu.maps.camIn", "ecu.maps.camInKey" })
            if (const int f = build_.fieldOf(path); f >= 0)
                out.push_back(build_.values(f));
        return out;
    }

    std::string ServiceBake::error() const { return applyError_.empty() ? bakes_.error() : applyError_; }
}
