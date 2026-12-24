// ui/views/dyno/DynoWorkspace.cpp: the DYNO workspace (docs/plan/ui-design.md section 3; docs/ui/dyno.md). The big
// version of the dyno ribbon: torque and power against engine speed on two axes with their units, the peaks marked
// with their numbers, a cursor that reads every trace at the pointer's speed, a third quantity (boost, lambda,
// advance) in a band under it; the runs listed, shown or hidden, renamed, copied out as CSV, overlaid in strokes that
// differ by dash and weight as well as colour; a run planned, started, watched and stopped.
//
// Everything comes through DynoSource (U1's, over card C's runner): predicted() (the build as it stands), before()
// (the curve before the newest edit) and the runs. What a run is planned with is this workspace's own (DynoRequest):
// it is not a Spec field, so it is set on the stage, not in the inspector.
#include "app/Look.h"
#include "app/PeakWords.h"
#include "app/Workspace.h"
#include "kit/widgets/Basic.h"
#include "views/dyno/Chart.h"
#include "views/dyno/Dyno.h"
#include "views/engine/EngineModel.h"

#include <funkgui/params/ParamPort.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <deque>
#include <functional>
#include <string>
#include <vector>

namespace tee::ui
{
    namespace
    {
        using funkgui::Canvas;
        using funkgui::Col;
        using funkgui::Rect;
        using chart::Dash;

        // The quantities a run may carry besides torque and power, by their telemetry names (one line each: a rename
        // in the Spec is a change here). Shown in the band under the plot.
        struct Extra
        {
            const char* field;
            const char* label;
            Quantity quantity;
            double scale;   // a value from the trace times this is SI for `quantity` (1 for most)
        };
        const Extra kExtras[] = {
            { "boost.pressure", "Boost", Quantity::pressure, 1.0 },
            { "ecu.lambda", "Lambda", Quantity::none, 1.0 },
            { "ecu.spark", "Advance", Quantity::angle, 1.0 },
        };
        constexpr int kExtraCount = static_cast<int>(std::size(kExtras));

        // A value of the plan, as a ParamPort over a getter and a setter, in `steps` even steps from lo to hi.
        class PlanPort final : public funkgui::ParamPort
        {
        public:
            PlanPort(const char* id, std::function<double()> get, std::function<void(double)> set, double lo, double hi,
                     int steps, double def)
                : id_(id), get_(std::move(get)), set_(std::move(set)), lo_(lo), hi_(hi), steps_(steps), def_(def)
            {
            }
            float value01() const override { return to01(get_()); }
            float default01() const override { return to01(def_); }
            int numSteps() const override { return steps_; }
            void beginGesture() override {}
            void setValue01(float v) override
            {
                const double s = std::round(std::clamp(static_cast<double>(v), 0.0, 1.0) * steps_) / steps_;
                set_(lo_ + s * (hi_ - lo_));
            }
            void endGesture() override {}
            const char* id() const override { return id_; }
            void* native() const override { return nullptr; }
            double at01(float v) const { return lo_ + std::round(static_cast<double>(v) * steps_) / steps_ * (hi_ - lo_); }

        private:
            float to01(double v) const { return static_cast<float>(std::clamp((v - lo_) / (hi_ - lo_), 0.0, 1.0)); }
            const char* id_;
            std::function<double()> get_;
            std::function<void(double)> set_;
            double lo_, hi_;
            int steps_;
            double def_;
        };

        // A row's stroke: its colour and dash. Torque is drawn heavier than power whatever the row.
        struct Stroke
        {
            Col ink;
            Dash dash;
        };
        constexpr float kTorqueW = 2.25f, kPowerW = 1.4f;
        // A point the program itself distrusts (DynoTrace::distrustAt; U1 for U4, 26 Nov): a hollow dashed ring, wider
        // than the knock's solid amber one (4.5 px), so both read on one point and the curve's line runs on through.
        constexpr float kUnsteadyR = 7.5f;
        // Knock-limited on most of a curve is a state of the build, truly said, not a warning at a point (C, 26 Nov:
        // first.json is knock-limited at all sixteen): at three quarters of its measured points or more (and four at the
        // least) the curve's knock is said by the amber ticks under the plot alone, no ring on each point.
        bool knockIsState(const DynoTrace& t)
        {
            int measured = 0, knocked = 0;
            for (std::size_t i = 0; i < t.speed.size(); ++i)
                if (!t.limitedAt(i))
                {
                    ++measured;
                    knocked += t.knockLimited(i) ? 1 : 0;
                }
            return measured >= 4 && 4 * knocked >= 3 * measured;
        }
        void dashedRing(funkgui::Canvas& c, float x, float y, float r, funkgui::Col col)
        {
            constexpr int kDashes = 8;
            constexpr float kStep = 6.28318531f / static_cast<float>(kDashes);
            for (int k = 0; k < kDashes; ++k)
                c.arc({ x, y }, r, k * kStep, k * kStep + kStep * 0.55f, 1.5f, col);
        }
    }

    class DynoWorkspace final : public Workspace
    {
    public:
        explicit DynoWorkspace(WorkspaceContext& c) : Workspace(c)
        {
            engineBtn_ = &make<Button>("Engine", [this] { plan_.chassis = false; });
            engineBtn_->setLit([this] { return !plan_.chassis; });
            chassisBtn_ = &make<Button>("Chassis", [this] { plan_.chassis = true; });
            chassisBtn_->setLit([this] { return plan_.chassis; });
            const auto rpmText = [this](PlanPort* port) {
                return [this, port](float v) { return ctx_.units.format(Quantity::rotation, port->at01(v), 0); };
            };
            fromPort_ = std::make_unique<PlanPort>("dyno.from", [this] { return plan_.from; },
                                                   [this](double v) { plan_.from = std::min(v, plan_.to - 500.0 * chart::kRpm); },
                                                   500.0 * chart::kRpm, 9000.0 * chart::kRpm, 34, 1500.0 * chart::kRpm);
            toPort_ = std::make_unique<PlanPort>("dyno.to", [this] { return plan_.to; },
                                                 [this](double v) { plan_.to = std::max(v, plan_.from + 500.0 * chart::kRpm); },
                                                 500.0 * chart::kRpm, 9000.0 * chart::kRpm, 34, 7000.0 * chart::kRpm);
            ratePort_ = std::make_unique<PlanPort>("dyno.rate", [this] { return plan_.rate; },
                                                   [this](double v) { plan_.rate = v; }, 100.0 * chart::kRpm,
                                                   3000.0 * chart::kRpm, 29, 600.0 * chart::kRpm);
            pedalPort_ = std::make_unique<PlanPort>("dyno.pedal", [this] { return plan_.pedal; },
                                                    [this](double v) { plan_.pedal = v; }, 0.0, 1.0, 20, 1.0);
            gearPort_ = std::make_unique<PlanPort>("dyno.gear", [this] { return static_cast<double>(gear_); },
                                                   [this](double v) { gear_ = static_cast<int>(std::lround(v)); }, 1.0,
                                                   6.0, 5, 4.0);
            from_ = &make<Stepper>(*fromPort_, "From", rpmText(fromPort_.get()));
            to_ = &make<Stepper>(*toPort_, "To", rpmText(toPort_.get()));
            rate_ = &make<Stepper>(*ratePort_, "Rate", [this](float v) {
                return ctx_.units.number(Quantity::rotation, ratePort_->at01(v), 0) + " " +
                       ctx_.units.unit(Quantity::rotation).name + "/s";
            });
            sweepBtn_ = &make<Button>("Sweep", [this] { stepped_ = false; });
            sweepBtn_->setLit([this] { return !stepped_; });
            stepsBtn_ = &make<Button>("Steps", [this] { stepped_ = true; });
            stepsBtn_->setLit([this] { return stepped_; });
            // A stepped run: settle the exhaust's walls at each step (lit), or take cold-wall steps (card C's default: on).
            settleBtn_ = &make<Button>("Settle", [this] { plan_.settleExhaust = !plan_.settleExhaust; });
            settleBtn_->setLit([this] { return plan_.settleExhaust; });
            dwellPort_ = std::make_unique<PlanPort>("dyno.dwell", [this] { return plan_.dwell; }, [this](double v) { plan_.dwell = v; },
                                                    0.2, 3.0, 14, 0.6);
            dwell_ = &make<Stepper>(*dwellPort_, "Dwell", [this](float v) { return look::num(dwellPort_->at01(v), "%.1f") + " s"; });
            pedal_ = &make<Stepper>(*pedalPort_, "Pedal", [this](float v) { return look::num(pedalPort_->at01(v) * 100.0) + " %"; });
            gearStep_ = &make<Stepper>(*gearPort_, "Gear", [this](float v) { return look::num(gearPort_->at01(v)); });
            start_ = &make<Button>("Start run", [this] { startRun(); });
            stop_ = &make<Button>("Stop", [this] {
                if (ctx_.dyno.running())
                {
                    ctx_.dyno.stopRun();
                    message_ = "Stopped: the runner keeps what it measured, if it keeps anything.";
                }
            });
            name_ = &make<TextField>("Name", [this] { return rowName(selected_); },
                                     [this](const std::string& s) { return rename(selected_, s); }, 24);
            copy_ = &make<Button>(canSave() ? "Save CSV" : "Copy CSV", [this] { copyCsv(); });
            const char* extraNames[] = { "None", kExtras[0].label, kExtras[1].label, kExtras[2].label };
            for (int i = 0; i <= kExtraCount; ++i)
            {
                extraBtn_[static_cast<std::size_t>(i)] = &make<Button>(extraNames[i], [this, i] { extra_ = i - 1; });
                extraBtn_[static_cast<std::size_t>(i)]->setLit([this, i] { return extra_ == i - 1; });
            }
            // Hover help (the owner's ask, 25 Nov): what each control of the plan and the runs does.
            engineBtn_->setHelp("Plan an engine run: the engine alone on the brake, its torque and power at the crank");
            chassisBtn_->setHelp("Plan a chassis run: the car on rollers in one gear, its power at the wheels");
            from_->setHelp("The engine speed the run starts at");
            to_->setHelp("The engine speed the run ends at");
            rate_->setHelp("How fast a sweep raises the engine speed, per second; slower reads closer to steady");
            sweepBtn_->setHelp("Run as one sweep: the speed raised steadily from start to end");
            stepsBtn_->setHelp("Run in steps: the speed held every 500 rpm and read once it is steady");
            settleBtn_->setHelp("Lit: each step waits for the exhaust's walls to reach their heat; off: cold walls, "
                                "which read low");
            dwell_->setHelp("How long each step is held before it is read, in seconds");
            pedal_->setHelp("The accelerator through the run, in percent of full");
            gearStep_->setHelp("The gear a chassis run is made in");
            start_->setHelp("Start the planned run; it is drawn as it goes and kept in the list");
            stop_->setHelp("Stop the run now; what was read so far is kept");
            name_->setHelp("The chosen run's name in the list; type to rename it");
            copy_->setHelp(canSave() ? "Save the chosen run as a CSV file: speed, torque, power and the rest"
                                     : "Copy the chosen run to the clipboard as CSV: speed, torque, power and the rest");
            extraBtn_[0]->setHelp("No third quantity in the band under the plot");
            extraBtn_[1]->setHelp("The boost pressure along each run, in the band under the plot");
            extraBtn_[2]->setHelp("The air-fuel ratio as lambda (1 is stoichiometric) along each run, in the band "
                                  "under the plot");
            extraBtn_[3]->setHelp("The spark advance along each run, in degrees before top dead centre, in the band "
                                  "under the plot");
        }

        const std::string& message() const noexcept { return message_; }

        const char* id() const override { return "dyno"; }
        const char* title() const override { return "DYNO"; }
        std::vector<std::string> sections() const override { return {}; }
        bool ribbon() const override { return false; }
        bool moving() const override { return ctx_.dyno.running() || ctx_.dyno.busy() || wantsFullRate(); }

        std::uint64_t drawKey() const override
        {
            DrawKey k;
            k.mix(ctx_.dyno.revision()).mix(ctx_.dyno.running()).mix(ctx_.dyno.runCount()).mix(selected_).mix(extra_);
            k.mix(cursorPx_).mix(ctx_.units.revision()).mix(static_cast<int>(runTime_ * 10.0f)).mix(plan_.chassis);
            k.mix(static_cast<float>(plan_.from)).mix(static_cast<float>(plan_.to)).mix(static_cast<float>(plan_.pedal));
            for (const RowView& r : rows_)
                k.mix(r.shown).mix(r.name).mix(r.hasMarked);
            k.mix(showPredicted_).mix(showBefore_).mix(message_).mix(stepped_).mix(beforeFuel_).mix(predictedFuel_);
            if (const DynoTrace* so = ctx_.dyno.runSoFar())
                k.mix(static_cast<int>(so->speed.size()));
            return k.h;
        }

        // ---- input -------------------------------------------------------------------------------------------------
        void pointerMove(const funkgui::PointerEvent& e) override
        {
            cursorPx_ = plotArea_.contains({ e.x, e.y }) || bandArea_.contains({ e.x, e.y })
                            ? static_cast<int>(std::lround(e.x))
                            : -1;
            Board::pointerMove(e);
        }
        void pointerExit() override
        {
            cursorPx_ = -1;
            Board::pointerExit();
        }
        void pointerDown(const funkgui::PointerEvent& e) override
        {
            for (const RowHit& h : rowLayout())
                if (h.rect.contains({ e.x, e.y }))
                {
                    if (h.box.contains({ e.x, e.y }))
                        setShown(h.row, !isShown(h.row));
                    else
                        selected_ = h.row;
                    return;
                }
            Board::pointerDown(e);
        }

        funkgui::Rect control(std::string_view which) const
        {
            const Widget* w = which == "start" ? static_cast<const Widget*>(start_) : which == "stop" ? stop_
                            : which == "name" ? static_cast<const Widget*>(name_) : which == "copy" ? copy_
                            : which == "engine" ? engineBtn_ : which == "chassis" ? chassisBtn_
                            : which == "steps" ? stepsBtn_ : which == "sweep" ? sweepBtn_ : which == "settle" ? settleBtn_ : nullptr;
            const char* names[] = { "none", "boost", "lambda", "advance" };
            for (int i = 0; i <= kExtraCount && w == nullptr; ++i)
                if (which == names[i])
                    w = extraBtn_[static_cast<std::size_t>(i)];
            return w != nullptr ? w->bounds() : funkgui::Rect{};
        }

        // For tests: the rows (-2 predicted, -1 before, 0.. runs), and the cursor's speed (rad/s; NaN: none).
        int selectedRow() const noexcept { return selected_; }
        std::string nameOfRow(int row) const { return rowName(row); }
        // The words for a marked (limited) point: the petrol's rev limiter cut it, no measure of the engine; a diesel's
        // governor held its fuel back there (FLAG_LIMITER is the governor's droop too, engine.fm), which is the engine's
        // own top end, so not "not measured". The mark and what DYNO does with it (out of the curve and the peaks) are
        // the same for both.
        std::string limitedWords() const
        {
            const int k = ctx_.doc.find("fuel.kind");
            if (k >= 0)
            {
                const FieldInfo& f = ctx_.doc.info(k);
                const long v = std::lround(ctx_.doc.get(k));
                if (v >= 0 && v < static_cast<long>(f.choices.size()) && f.choices[static_cast<std::size_t>(v)].rfind("Diesel", 0) == 0)
                    return "GOVERNOR, FUEL HELD BACK";
            }
            return "LIMITER, NOT MEASURED";
        }
        const DynoTrace* traceOfRow(int row) const
        {
            return row >= -2 && row < static_cast<int>(rows_.size()) ? &trace(row) : nullptr;
        }
        std::string sourceOfRow(int row) const { return rowSource(row); }
        // The words the cursor says of a curve at a speed (SI): its knock's and the program's doubt, at the point nearest
        // it when within six tenths of a step (else none).
        static void wordsNear(const DynoTrace& t, double si, std::string& knock, std::string& unsteady, std::string& ripple)
        {
            knock.clear();
            unsteady.clear();
            ripple.clear();
            if ((t.knockCount() == 0 && t.pointFlags.empty()) || t.speed.size() < 2)
                return;
            std::size_t near = 0;
            for (std::size_t i = 1; i < t.speed.size(); ++i)
                if (std::fabs(t.speed[i] - si) < std::fabs(t.speed[near] - si))
                    near = i;
            const double gap = std::fabs(t.speed[1] - t.speed[0]);
            if (std::fabs(t.speed[near] - si) <= gap * 0.6)
            {
                knock = t.knockText(near);
                unsteady = t.distrustText(near);
                ripple = t.rippleText(near);
            }
        }
        std::string wordsAt(int row, double si) const
        {
            std::string knock, unsteady, ripple, out;
            wordsNear(trace(row), si, knock, unsteady, ripple);
            for (const std::string* w : { &knock, &unsteady, &ripple })
                if (!w->empty())
                    out += (out.empty() ? "" : "\n") + *w;
            return out;
        }
        int unsteadyDrawn() const noexcept { return unsteadyDrawn_; }
        bool readoutClipped() const noexcept { return readoutClipped_; }   // the last draw cut a name in the cursor's card
        std::string readoutName(int row) const
        {
            if (row == -1)
                return "Before";
            const std::string n = rowName(row);
            return n.substr(0, n.find(','));
        }
        float plotX(double si) const { return xScale_.px(ctx_.units.toUser(Quantity::rotation, si)); }
        double cursorSpeed() const noexcept
        {
            computeScales();
            return cursorPx_ < 0 ? std::nan("") : xScale_.data(static_cast<float>(cursorPx_)) * xToSi_;
        }

    protected:
        void step(float dt) override
        {
            watchFuel();
            // Runs that came in: a row each, the newest chosen.
            const int n = ctx_.dyno.runCount();
            while (static_cast<int>(rows_.size()) < n)
            {
                const int i = static_cast<int>(rows_.size());
                RowView row;
                row.name = ctx_.dyno.run(i).name;
                rows_.push_back(std::move(row));
                if (std::isfinite(pendingLimit_) && ctx_.dyno.run(i).name == pendingName_)
                    markLimited(rows_.back(), ctx_.dyno.run(i), pendingLimit_);
                pendingLimit_ = std::nan("");
                selected_ = i;
                const DynoTrace& t = trace(i);
                // (the fuel in the run's name is said by its row beside this; the shorter words for a narrow plan box)
                const std::string in = rows_.back().name.substr(0, rows_.back().name.find(',')) + " is in: ";
                message_ = in + peakWords(t, false);
                landed_ = { message_, in + peakWords(t, true) };
            }
            // A run that failed gives no row: said, with why where there is room for it.
            if (const std::string why = ctx_.dyno.runError(); why != runErrorSeen_)
            {
                runErrorSeen_ = why;
                if (!why.empty())
                {
                    const std::string run = runName_.substr(0, runName_.find(','));
                    message_ = run + " gave no curve: " + why + ".";
                    landed_ = { message_, run + " gave no curve: it failed on the dyno." };
                }
            }
            if (gearStep_->shown() != plan_.chassis)
                gearStep_->setPlace(gearStep_->bounds(), plan_.chassis);
            if (settleBtn_->shown() != stepped_)
                settleBtn_->setPlace(settleBtn_->bounds(), stepped_);
            if (rate_->shown() == stepped_)
            {
                rate_->setPlace(rate_->bounds(), !stepped_);
                dwell_->setPlace(rate_->bounds(), stepped_);
            }
            if (ctx_.dyno.running())
                runTime_ += dt;
            else if (runTime_ > 0.0f)
                runTime_ = 0.0f;
        }

        void layout(const Rect& s) override
        {
            const float pad = 16.0f, header = 52.0f;
            const float sideW = std::clamp(s.w * 0.3f, 220.0f, 330.0f);
            const Rect plotBox{ s.x + pad, s.y + pad + header, s.w - 3.0f * pad - sideW, s.h - 2.0f * pad - header };
            const float bandH = std::clamp(plotBox.h * 0.26f, 96.0f, 170.0f);
            plotBox_ = { plotBox.x, plotBox.y, plotBox.w, plotBox.h - bandH - 10.0f };
            bandBox_ = { plotBox.x, plotBox_.bottom() + 10.0f, plotBox.w, bandH };
            const float ml = 62.0f, mr = 62.0f;
            plotArea_ = { plotBox_.x + ml, plotBox_.y + 40.0f, plotBox_.w - ml - mr, plotBox_.h - 40.0f - 40.0f };
            bandArea_ = { bandBox_.x + ml, bandBox_.y + 34.0f, bandBox_.w - ml - mr, bandBox_.h - 34.0f - 26.0f };
            header_ = { s.x + pad, s.y + pad, s.w - 2.0f * pad, header - 8.0f };

            // The band's choice of quantity: small buttons in its title row, at the right.
            float bx = bandBox_.right() - look::kPad;
            const float bw = std::clamp((bandBox_.w - 2.0f * look::kPad - 120.0f) / static_cast<float>(kExtraCount + 1), 60.0f, 68.0f);
            for (int i = kExtraCount; i >= 0; --i)
            {
                const float w = bw;
                bx -= w;
                extraBtn_[static_cast<std::size_t>(i)]->setPlace({ bx, bandBox_.y + 6.0f, w - 4.0f, 20.0f }, true);
            }

            // The side: the plan at the bottom, the runs above it.
            const float sx = plotBox.right() + pad;
            const float planH = 306.0f;
            planBox_ = { sx, s.bottom() - pad - planH, sideW, planH };
            runsBox_ = { sx, plotBox.y, sideW, planBox_.y - 10.0f - plotBox.y };
            const float ix = sx + look::kPad, iw = sideW - 2.0f * look::kPad;
            float y = planBox_.y + 30.0f;
            engineBtn_->setPlace({ ix, y, iw * 0.5f - 3.0f, 26.0f }, true);
            chassisBtn_->setPlace({ ix + iw * 0.5f + 3.0f, y, iw * 0.5f - 3.0f, 26.0f }, true);
            y += 30.0f;
            sweepBtn_->setPlace({ ix, y, iw / 3.0f - 4.0f, 22.0f }, true);
            stepsBtn_->setPlace({ ix + iw / 3.0f + 2.0f, y, iw / 3.0f - 4.0f, 22.0f }, true);
            settleBtn_->setPlace({ ix + iw * 2.0f / 3.0f + 4.0f, y, iw / 3.0f - 4.0f, 22.0f }, stepped_);
            y += 30.0f;
            for (Stepper* st : { from_, to_, rate_, pedal_, gearStep_ })
            {
                st->setPlace({ ix, y, iw, 24.0f }, true);
                if (st == rate_)
                    dwell_->setPlace({ ix, y, iw, 24.0f }, false);   // the same row: a sweep's rate or a step's dwell
                y += 27.0f;
            }
            y += 4.0f;
            start_->setPlace({ ix, y, iw * 0.62f - 3.0f, 28.0f }, true);
            stop_->setPlace({ ix + iw * 0.62f + 3.0f, y, iw * 0.38f - 3.0f, 28.0f }, true);
            wordsY_ = y + 36.0f;

            // Under the runs' rows: the selected run's name, and its CSV.
            const float fy = runsBox_.bottom() - look::kPad - 28.0f;
            name_->setPlace({ ix, fy, iw * 0.6f - 3.0f, 28.0f }, true);
            copy_->setPlace({ ix + iw * 0.6f + 3.0f, fy, iw * 0.4f - 3.0f, 28.0f }, true);
            rowsArea_ = { ix, runsBox_.y + 30.0f, iw, fy - 8.0f - (runsBox_.y + 30.0f) };
        }

        void drawStage(Canvas& c, const funkgui::Theme& th) const override
        {
            const look::Palette p = look::Palette::of(th);
            computeScales();
            drawHeader(c, p);
            drawPlot(c, p);
            drawWalls(c, p);
            drawBand(c, p);
            drawRuns(c, p);
            drawPlan(c, p);
        }

    private:
        mutable int unsteadyDrawn_ = 0;   // the dashed rings the last draw made (for tests)
        mutable bool readoutClipped_ = false;   // the last draw cut a name in the cursor's card (for tests)
        struct RowView
        {
            std::string name;
            bool shown = true;
            // A run's points at or past the rev limiter the build had when DYNO started it (engine::revLimitOf; the
            // runner's DynoPoint carries no `limited` mark, the predictor's does): the run as drawn, those points marked
            // as the predictor's are (a dim ring, out of the curve and of its peaks). `limit` NaN: not known (a run
            // started elsewhere, or a document without the rule), and the run is drawn as it came.
            double limit = std::nan("");   // rad/s
            DynoTrace marked;
            bool hasMarked = false;
        };
        struct RowHit
        {
            Rect rect, box;
            int row;
        };

        // ---- the fuel: the grade (sim/spec/fuel.fm) a curve was for -----------------------------------------------
        int grade() const
        {
            const int f = ctx_.doc.find("fuel.grade");
            const int m = ctx_.doc.find("fuel.model");
            if (f < 0 || ctx_.doc.info(f).kind != FieldKind::choice || (m >= 0 && ctx_.doc.get(m) < 0.5))
                return -1;   // none, or the reference burn (which does not read it)
            return static_cast<int>(std::lround(ctx_.doc.get(f)));
        }
        std::string gradeName(int g) const
        {
            const int f = ctx_.doc.find("fuel.grade");
            if (f < 0 || g < 0 || g >= static_cast<int>(ctx_.doc.info(f).choices.size()))
                return {};
            return ctx_.doc.info(f).choices[static_cast<std::size_t>(g)];
        }
        // The fuel in words: the grade, and the pump number when one is stated (spec.fuel.octane, AKI; not for a fuel
        // lit by compression, which ignores it): "Premium (91) at 95". "": none, or the reference burn.
        std::string fuelName() const
        {
            const int g = grade();
            std::string name = gradeName(g);
            const int o = ctx_.doc.find("fuel.octane");
            if (name.empty() || o < 0 || ctx_.doc.info(o).kind != FieldKind::number || name.rfind("Diesel", 0) == 0)
                return name;
            const double v = ctx_.doc.get(o);
            if (std::isfinite(v) && v > 0.0)
                name += " at " + chart::fixed(v, std::fabs(v - std::round(v)) < 0.05 ? 0 : 1);
            return name;
        }
        static std::uint64_t print(const DynoTrace& t)
        {
            if (t.empty())
                return 0;
            DrawKey k;
            k.mix(static_cast<int>(t.speed.size()));
            for (std::size_t i = 0; i < t.torque.size(); ++i)
                k.mix(static_cast<float>(t.torque[i])).mix(static_cast<float>(t.speed[i]));
            return k.h;
        }
        // Once a frame: a new predicted curve is for the grade now; the curve before the last edit is one of those.
        void watchFuel()
        {
            if (ctx_.dyno.revision() == fuelRevision_)
                return;
            fuelRevision_ = ctx_.dyno.revision();
            if (const std::uint64_t p = print(ctx_.dyno.predicted()); p != predictedPrint_)
            {
                predictedPrint_ = p;
                predictedFuel_ = p != 0 ? fuelName() : std::string();
                if (p != 0)
                    fuelOf_.push_back({ p, predictedFuel_ });
                while (fuelOf_.size() > 8)
                    fuelOf_.pop_front();
            }
            if (const std::uint64_t b = print(ctx_.dyno.before()); b != beforePrint_)
            {
                beforePrint_ = b;
                beforeFuel_.clear();
                for (const auto& [pr, g] : fuelOf_)
                    if (pr == b)
                        beforeFuel_ = g;
            }
        }
        std::uint64_t fuelRevision_ = ~0ull;
        double pendingLimit_ = std::nan("");   // the limiter (rad/s) of the run DYNO started, until it lands
        std::string pendingName_;

        // ---- rows: -2 predicted, -1 before the last edit, 0.. the runs ----------------------------------------------
        const DynoTrace& trace(int row) const
        {
            if (row >= 0 && row < static_cast<int>(rows_.size()) && rows_[static_cast<std::size_t>(row)].hasMarked)
                return rows_[static_cast<std::size_t>(row)].marked;
            return row == -2 ? ctx_.dyno.predicted() : row == -1 ? ctx_.dyno.before() : ctx_.dyno.run(row);
        }
        // A run's points at or past `limit` (rad/s) marked limited, unless the runner already says which are (then its
        // own marks stand). Within a sweep's step of the limiter: a point 1 rpm short of it counts as at it.
        static void markLimited(RowView& r, const DynoTrace& run, double limit)
        {
            r.limit = limit;
            if (!run.limited.empty() || run.speed.empty())
                return;
            r.marked = run;
            r.marked.limited.assign(run.speed.size(), 0);
            bool any = false;
            for (std::size_t i = 0; i < run.speed.size(); ++i)
                if (run.speed[i] >= limit - chart::kRpm)
                {
                    r.marked.limited[i] = 1;
                    any = true;
                }
            r.hasMarked = any;
            if (!any)
                r.marked = DynoTrace{};
        }
        // What made a row's curve (DynoTrace::source: fixed, never typed over): "measured: sweep ...", "predicted: ...".
        std::string rowSource(int row) const { return trace(row).source; }
        // `text` cut at a whole word with "..." to `room` (never mid-word or mid-number).
        static std::string cutAtWord(Canvas& c, const std::string& text, const funkgui::TextStyle& font, float room)
        {
            if (c.textWidth(text.c_str(), font) <= room)
                return text;
            std::string t = text;
            while (!t.empty())
            {
                const std::size_t sp = t.find_last_of(' ', t.size() - 1);   // a space: never inside "1,500"
                if (sp == std::string::npos || sp == 0)
                    break;
                t = t.substr(0, sp);
                while (!t.empty() && (t.back() == ' ' || t.back() == ','))
                    t.pop_back();
                if (c.textWidth((t + "...").c_str(), font) <= room)
                    return t + "...";
            }
            return t.empty() ? std::string() : t + "...";
        }
        std::string rowName(int row) const
        {
            // A change of fuel between the two curves: each named with its own.
            const bool fuels = !beforeFuel_.empty() && !predictedFuel_.empty() && beforeFuel_ != predictedFuel_;
            if (row == -2)
                return fuels ? "Predicted, " + predictedFuel_ : std::string("Predicted");
            if (row == -1)
                return fuels ? "Before, " + beforeFuel_ : std::string("Before last edit");
            return row >= 0 && row < static_cast<int>(rows_.size()) ? rows_[static_cast<std::size_t>(row)].name : "-";
        }
        bool isShown(int row) const
        {
            if (row == -2)
                return showPredicted_;
            if (row == -1)
                return showBefore_;
            return row >= 0 && row < static_cast<int>(rows_.size()) && rows_[static_cast<std::size_t>(row)].shown;
        }
        void setShown(int row, bool on)
        {
            if (row == -2)
                showPredicted_ = on;
            else if (row == -1)
                showBefore_ = on;
            else if (row >= 0 && row < static_cast<int>(rows_.size()))
                rows_[static_cast<std::size_t>(row)].shown = on;
        }
        bool rename(int row, const std::string& s)
        {
            if (row < 0 || row >= static_cast<int>(rows_.size()) || s.empty())
            {
                message_ = row < 0 ? "Only a run can be renamed." : message_;
                return row < 0;   // nothing to do: close the field
            }
            rows_[static_cast<std::size_t>(row)].name = s;
            return true;
        }
        Stroke strokeOf(const look::Palette& p, int row) const
        {
            if (row == -2)
                return { p.selected, {} };
            if (row == -1)
                return { p.label, { 3.0f, 3.5f } };
            static const Dash dashes[] = { { 11.0f, 5.0f }, { 2.0f, 4.0f, 10.0f, 4.0f }, { 6.0f, 3.0f }, { 1.5f, 3.5f } };
            const Col inks[] = { p.cold, p.ok, p.warning, p.hot, p.text };
            return { inks[static_cast<std::size_t>(row) % std::size(inks)], dashes[static_cast<std::size_t>(row) % std::size(dashes)] };
        }
        std::vector<int> allRows() const
        {
            std::vector<int> r{ -2, -1 };
            for (int i = 0; i < static_cast<int>(rows_.size()); ++i)
                r.push_back(i);
            return r;
        }
        // The row whose peaks the header reads: the selected one when it has a curve, else the predicted.
        int leadRow() const
        {
            return !trace(selected_).empty() ? selected_ : -2;
        }

        // ---- actions -----------------------------------------------------------------------------------------------
        void startRun()
        {
            if (ctx_.dyno.running())
                return;
            DynoRequest r = plan_;
            r.gear = plan_.chassis ? gear_ : 0;
            r.steps.clear();
            if (stepped_)   // every 500 rpm from `from` to `to`
                for (double w = plan_.from; w <= plan_.to + 1e-6; w += 500.0 * chart::kRpm)
                    r.steps.push_back(w);
            r.name = std::string(plan_.chassis ? "Chassis " : "Engine ") + std::to_string(rows_.size() + 1);
            if (const std::string f = fuelName(); !f.empty())
                r.name += ", " + f;   // a run held per fuel: the grade it ran on in its name
            // (what it measured is the trace's source, filled from this request: never in the name, which is the
            // person's to rename)
            runTime_ = 0.0f;
            // the limiter the build has now, kept with the run (a later edit does not move a run's marks)
            const engine::RevLimit lim = engine::revLimitOf(ctx_.doc);
            if (ctx_.dyno.startRun(r))
            {
                pendingLimit_ = lim.known() ? lim.rpm / 9.5492965855 : std::nan("");
                pendingName_ = r.name;
                runName_ = r.name;
                message_.clear();
                runErrorSeen_.clear();
            }
            else
                message_ = "This engine cannot run the dyno yet: no runner is connected.";
        }
        std::string csvOf(const DynoTrace& t) const
        {
            // A run says whether its exhaust walls were settled (docs/formats.md): a line before the header when known.
            // and what made it, so a file kept away from the app still says it ("# source: measured: sweep ...")
            std::string out = !t.source.empty() ? "# source: " + t.source + "\n" : std::string();
            out += *t.wallsWord() != '\0' ? std::string("# exhaust ") + t.wallsWord() + "\n" : std::string();
            out += "speed_rad_s,rpm,torque_N_m,power_kW";
            for (const std::string& f : t.fields)
                out += "," + f;
            const bool knock = !t.knock.empty(), cut = !t.limited.empty();
            if (knock)
                out += ",knock_limited,retard_min_deg,retard_max_deg";
            if (cut)
                out += ",rev_limited";
            out += "\n";
            char b[64];
            for (std::size_t i = 0; i < t.speed.size(); ++i)
            {
                std::snprintf(b, sizeof b, "%.3f,%.1f,%.2f,%.3f", t.speed[i], t.speed[i] / chart::kRpm,
                              i < t.torque.size() ? t.torque[i] : std::nan(""), i < t.power.size() ? t.power[i] / 1000.0 : std::nan(""));
                out += b;
                for (std::size_t f = 0; f < t.fields.size(); ++f)
                {
                    const double v = f < t.values.size() && i < t.values[f].size() ? t.values[f][i] : std::nan("");
                    std::snprintf(b, sizeof b, ",%.6g", v);
                    out += b;
                }
                if (knock)
                {
                    std::snprintf(b, sizeof b, ",%d,%.2f,%.2f", t.knockLimited(i) ? 1 : 0,
                                  i < t.retardMin.size() ? t.retardMin[i] : std::nan(""), i < t.retardMax.size() ? t.retardMax[i] : std::nan(""));
                    out += b;
                }
                if (cut)
                    out += t.limitedAt(i) ? ",1" : ",0";
                out += "\n";
            }
            return out;
        }
        void copyCsv()
        {
            const DynoTrace& t = trace(selected_);
            if (t.empty())
            {
                message_ = rowName(selected_) + " has no points to copy.";
                return;
            }
            if (canSave())
            {
                std::string error;
                const bool saved = ctx_.services->saveText(rowName(selected_) + ".csv", csvOf(t), error);
                message_ = saved ? rowName(selected_) + " saved as CSV, " + std::to_string(t.speed.size()) + " rows."
                                 : "Not saved: " + (error.empty() ? std::string("cancelled") : error);
                return;
            }
            const bool ok = host() != nullptr && host()->copyText(csvOf(t));
            message_ = ok ? rowName(selected_) + " copied as CSV, " + std::to_string(t.speed.size()) + " rows."
                          : "This window cannot reach the clipboard.";
        }
        // How far the run in progress has come (rad/s): the runner's newest point, else what the plan's rate says.
        double runSpeedNow() const
        {
            if (const DynoTrace* so = ctx_.dyno.runSoFar(); so != nullptr && !so->speed.empty())
                return so->speed.back();
            return stepped_ ? plan_.from : std::min(plan_.to, plan_.from + plan_.rate * runTime_);
        }
        bool canSave() const { return ctx_.services != nullptr && static_cast<bool>(ctx_.services->saveText); }
        // Both peaks and their places (PeakWords.h) in a sentence; `brief`: the shortest words of each place.
        std::string peakWords(const DynoTrace& t, bool brief) const
        {
            const auto phrase = [&](Quantity q, double value, const std::vector<double>& v) {
                const std::vector<std::string> words = peakSpeedWords(t, v, ctx_.units);
                return peakPhrase(ctx_.units.format(q, value), words.empty() ? std::string() : brief ? words.back() : words.front());
            };
            return phrase(Quantity::torque, t.peakTorque().value, t.torque) + "; "
                 + phrase(Quantity::power, t.peakPower().value, t.power);
        }

        // ---- scales ------------------------------------------------------------------------------------------------
        void computeScales() const
        {
            const Units& u = ctx_.units;
            double x0 = 1e30, x1 = -1e30, tq = 0.0, pw = 0.0;
            for (int row : allRows())
            {
                const DynoTrace& t = trace(row);
                if (!isShown(row) || t.empty())
                    continue;
                for (std::size_t i = 0; i < t.speed.size(); ++i)
                {
                    x0 = std::min(x0, t.speed[i]);
                    x1 = std::max(x1, t.speed[i]);
                    if (i < t.torque.size() && std::isfinite(t.torque[i]))
                        tq = std::max(tq, t.torque[i]);
                    if (i < t.power.size() && std::isfinite(t.power[i]))
                        pw = std::max(pw, t.power[i]);
                }
            }
            if (x1 <= x0)
            {
                x0 = plan_.from;
                x1 = plan_.to;
            }
            if (plan_.chassis || ctx_.dyno.running())
            {
                x0 = std::min(x0, plan_.from);
                x1 = std::max(x1, plan_.to);
            }
            xToSi_ = 1.0 / u.toUser(Quantity::rotation, 1.0);
            const double ux0 = u.toUser(Quantity::rotation, x0), ux1 = u.toUser(Quantity::rotation, x1);
            xStep_ = chart::niceStep(ux1 - ux0, 8);
            xScale_ = { std::floor(ux0 / xStep_) * xStep_, std::ceil(ux1 / xStep_) * xStep_, plotArea_.x, plotArea_.right() };
            const double utq = u.toUser(Quantity::torque, tq > 0.0 ? tq : 500.0);
            const double upw = u.toUser(Quantity::power, pw > 0.0 ? pw : 300e3);
            // Five divisions shared by both axes, each axis's step the round one that holds its peak.
            divisions_ = 5;
            tqStep_ = chart::niceStep(utq * 1.06, divisions_);
            pwStep_ = chart::niceStep(upw * 1.06, divisions_);
            tqScale_ = { 0.0, tqStep_ * divisions_, plotArea_.bottom(), plotArea_.y };
            pwScale_ = { 0.0, pwStep_ * divisions_, plotArea_.bottom(), plotArea_.y };
        }

        // ---- drawing -----------------------------------------------------------------------------------------------
        void drawHeader(Canvas& c, const look::Palette& p) const
        {
            const int lead = leadRow();
            const DynoTrace& t = trace(lead);
            const auto tq = t.peakTorque(), pw = t.peakPower();
            const Units& u = ctx_.units;
            float x = header_.right();
            const auto block = [&](const char* label, double si, Quantity q, const std::vector<double>& v) {
                const std::string n = look::num(u.toUser(q, si), u.toUser(q, si) < 10.0 ? "%.2f" : "%.0f");
                const std::vector<std::string> words = peakSpeedWords(t, v, u);
                const std::string unit = std::string(u.unit(q).name) + "  "
                                       + (words.empty() ? "at " + u.format(Quantity::rotation, std::nan(""), 0) : words.front());
                const float w = c.textWidth(n.c_str(), look::kNumberL) + 6.0f + c.textWidth(unit.c_str(), look::kUnit);
                x -= std::max(w, c.textWidth(label, look::kCaps));
                look::readout(c, p, x, header_.y, label, n, unit, look::kNumberL);
                x -= 28.0f;
            };
            block("PEAK POWER", pw.value, Quantity::power, t.power);
            block("PEAK TORQUE", tq.value, Quantity::torque, t.torque);
            const std::string whose = upper(rowName(lead));
            const Stroke s = strokeOf(p, lead);
            float ww = c.textWidth(whose.c_str(), look::kCaps);
            c.text(whose.c_str(), x - ww, header_.y + 2.0f, look::kCaps, p.label);
            chart::sample(c, x - ww, x, header_.y + 22.0f, kTorqueW, s.ink, s.dash);
            // what made it, whole, under its name where the header has room for it beside the title (the owner's 5.1)
            if (const std::string src = rowSource(lead); !src.empty())
            {
                const float sw = c.textWidth(src.c_str(), look::kUnit);
                const float title = c.textWidth("TORQUE AND POWER AT THE CRANK", look::kTitle);
                if (x - std::max(ww, sw) - 20.0f - header_.x >= title)
                {
                    c.text(src.c_str(), x - sw, header_.y + 28.0f, look::kUnit, p.dim);
                    ww = std::max(ww, sw);
                }
            }
            // The title and a sentence in what is left at the left (the sentence only where it fits whole).
            const float room = x - ww - 20.0f - header_.x;
            const Canvas::ClipScope clip(c, { header_.x, header_.y - 4.0f, std::max(0.0f, room), header_.h + 8.0f });
            // (the peaks' places in words may leave less than the whole title: then its first half, whole)
            const char* title = c.textWidth("TORQUE AND POWER AT THE CRANK", look::kTitle) <= room ? "TORQUE AND POWER AT THE CRANK"
                                                                                                   : "TORQUE AND POWER";
            c.text(title, header_.x, header_.y + 2.0f, look::kTitle, p.text);
            const std::string sub = ctx_.dyno.busy()
                                        ? "Predicting the build as it stands: " + look::num(ctx_.dyno.progress() * 100.0) + " %"
                                        : !ctx_.dyno.error().empty() ? "No prediction: " + ctx_.dyno.error()
                                        : "The predicted curve follows every edit; the runs you make are kept here.";
            if (c.textWidth(sub.c_str(), look::kBody) <= room || ctx_.dyno.busy())
                c.text(sub.c_str(), header_.x, header_.y + 24.0f, look::kBody, p.label);
        }

        // Runs of both kinds shown together: their difference is partly the walls', not the engine's. Said in words, over
        // the plot (drawn after it).
        void drawWalls(Canvas& c, const look::Palette& p) const
        {
            {
                bool cold = false, settled = false;
                for (int row : allRows())
                    if (isShown(row) && !trace(row).empty())
                    {
                        cold = cold || trace(row).settled == 0;
                        settled = settled || trace(row).settled > 0;
                    }
                if (cold && settled)
                {
                    // Inside the plot's top left (the curves start low), on a backing, as long as fits.
                    const char* longer = "MIXED: COLD-WALL AND SETTLED RUNS - NOT ALL THE DIFFERENCE IS THE ENGINE'S";
                    const char* w = c.textWidth(longer, look::kCaps) + 30.0f < plotArea_.w ? longer : "MIXED: COLD AND SETTLED WALLS";
                    const float tw = c.textWidth(w, look::kCaps), x = plotArea_.x + 8.0f, y = plotArea_.y + 6.0f;
                    c.rrect(x - 4.0f, y - 3.0f, tw + 24.0f, 16.0f, 3.0f, p.raised, 1.0f, p.warning);
                    c.disc(x + 4.0f, y + 5.0f, 3.5f, p.warning);
                    c.text(w, x + 14.0f, y, look::kCaps, p.warning);
                }
            }
        }

        void drawPlot(Canvas& c, const look::Palette& p) const
        {
            look::region(c, p, plotBox_);
            const Rect& a = plotArea_;
            const Units& u = ctx_.units;
            // The legend: what weight is which quantity (each row's colour and dash are in the list at the right).
            float lx = plotBox_.x + look::kPad;
            const float ly = plotBox_.y + 16.0f;
            chart::sample(c, lx, lx + 26.0f, ly, kTorqueW, p.text);
            lx += 32.0f;
            c.text("TORQUE (HEAVY)", lx, ly - 5.0f, look::kCaps, p.label);
            lx += c.textWidth("TORQUE (HEAVY)", look::kCaps) + 18.0f;
            chart::sample(c, lx, lx + 26.0f, ly, kPowerW, p.text);
            lx += 32.0f;
            c.text("POWER (LIGHT)", lx, ly - 5.0f, look::kCaps, p.label);
            lx += c.textWidth("POWER (LIGHT)", look::kCaps) + 18.0f;
            // What the amber rings are, when a shown curve has any.
            {
                bool knock = false, ringed = false;
                for (int row : allRows())
                    if (isShown(row) && trace(row).knockCount() > 0)
                    {
                        knock = true;
                        ringed = ringed || !knockIsState(trace(row));
                    }
                if (knock && lx + 14.0f + c.textWidth("KNOCK-LIMITED", look::kCaps) < plotBox_.right() - look::kPad)
                {
                    if (ringed)
                        c.disc(lx + 5.0f, ly, 4.5f, kClear, 1.75f, p.warning);
                    else   // the ticks under the plot say it (a state of the curve)
                        c.segment(lx + 5.0f, ly - 4.0f, lx + 5.0f, ly + 3.0f, 2.0f, p.warning);
                    c.text("KNOCK-LIMITED", lx + 14.0f, ly - 5.0f, look::kCaps, p.warning);
                    lx += 14.0f + c.textWidth("KNOCK-LIMITED", look::kCaps) + 18.0f;
                }
                // What the dashed rings are (U1 for U4, 26 Nov): points the program itself distrusts.
                bool unsteady = false;
                for (int row : allRows())
                    if (isShown(row))
                        for (std::size_t i = 0; i < trace(row).speed.size(); ++i)
                            unsteady = unsteady || trace(row).distrustAt(i);
                if (unsteady && lx + 22.0f + c.textWidth("NOT SETTLED", look::kCaps) < plotBox_.right() - look::kPad)
                {
                    dashedRing(c, lx + kUnsteadyR, ly, kUnsteadyR, p.text);
                    c.text("NOT SETTLED", lx + 2.0f * kUnsteadyR + 6.0f, ly - 5.0f, look::kCaps, p.text);
                    lx += 2.0f * kUnsteadyR + 6.0f + c.textWidth("NOT SETTLED", look::kCaps) + 18.0f;
                }
                // The dim rings: points the rev limiter cut (no measure of the engine), or a diesel's governor held back.
                bool cut = false;
                for (int row : allRows())
                    if (isShown(row))
                        for (const char l : trace(row).limited)
                            cut = cut || l != 0;
                // On the legend's line where it fits, else on the axis titles' line between them (centred there).
                const std::string cutWords = limitedWords();
                const char* cutWord = cutWords.c_str();
                const float cw = 14.0f + c.textWidth(cutWord, look::kCaps);
                if (cut && lx + cw < plotBox_.right() - look::kPad)
                {
                    c.disc(lx + 5.0f, ly, 3.5f, kClear, 1.25f, p.dim);
                    c.text(cutWord, lx + 14.0f, ly - 5.0f, look::kCaps, p.label);
                }
                else if (cut)
                {
                    const float l0 = plotArea_.x + c.textWidth(("TORQUE  " + std::string(ctx_.units.unit(Quantity::torque).name)).c_str(), look::kCaps) + 16.0f;
                    const float l1 = plotArea_.right() - c.textWidth(("POWER  " + std::string(ctx_.units.unit(Quantity::power).name)).c_str(), look::kCaps) - 16.0f;
                    if (l1 - l0 >= cw)
                    {
                        const float x0 = (l0 + l1 - cw) * 0.5f, y0 = plotArea_.y - 16.0f;
                        c.disc(x0 + 5.0f, y0 + 5.0f, 3.5f, kClear, 1.25f, p.dim);
                        c.text(cutWord, x0 + 14.0f, y0, look::kCaps, p.label);
                    }
                }
            }
            // The grid, from the left axis; the right axis numbers the same lines.
            for (int i = 0; i <= divisions_; ++i)
            {
                const float y = tqScale_.px(tqStep_ * i);
                c.hairlineH(a.x, y, a.w, i == 0 ? p.edge : p.grid);
                c.text(chart::fixed(tqStep_ * i, chart::decimalsFor(tqStep_)).c_str(), a.x - 8.0f, y - 5.0f, look::kUnit,
                       p.label, funkgui::Align::right);
                c.text(chart::fixed(pwStep_ * i, chart::decimalsFor(pwStep_)).c_str(), a.right() + 8.0f, y - 5.0f, look::kUnit,
                       p.label);
            }
            for (double v = xScale_.d0; v <= xScale_.d1 + xStep_ * 0.01; v += xStep_)
            {
                const float x = xScale_.px(v);
                c.hairlineV(x, a.y, a.h, p.grid);
                c.text(chart::fixed(v, chart::decimalsFor(xStep_)).c_str(), x, a.bottom() + 6.0f, look::kUnit, p.label,
                       funkgui::Align::centre);
            }
            const std::string xl = "ENGINE SPEED  " + upper(u.unit(Quantity::rotation).name);
            c.text(xl.c_str(), a.centreX(), a.bottom() + 22.0f, look::kCaps, p.label, funkgui::Align::centre);
            const std::string tl = "TORQUE  " + std::string(u.unit(Quantity::torque).name);
            const std::string pl = "POWER  " + std::string(u.unit(Quantity::power).name);
            c.text(tl.c_str(), a.x, a.y - 16.0f, look::kCaps, p.text);
            c.text(pl.c_str(), a.right(), a.y - 16.0f, look::kCaps, p.text, funkgui::Align::right);

            // The run in progress: the span it sweeps, shaded up to where it should be by now.
            if (ctx_.dyno.running())
            {
                const double x0 = u.toUser(Quantity::rotation, plan_.from);
                const double now = runSpeedNow();
                const float px0 = xScale_.px(x0), px1 = xScale_.px(u.toUser(Quantity::rotation, now));
                c.rrect(px0, a.y, std::max(0.0f, px1 - px0), a.h, 0.0f, p.over(p.selected, 0.08f));
                c.segment(px1, a.y, px1, a.bottom(), 1.5f, p.selected);
            }

            // The traces: the selected row last, so it is on top.
            unsteadyDrawn_ = 0;
            readoutClipped_ = false;
            bool any = false;
            std::vector<int> order;
            for (int row : allRows())
                if (row != selected_)
                    order.push_back(row);
            order.push_back(selected_);
            for (int row : order)
            {
                const DynoTrace& t = trace(row);
                if (!isShown(row) || t.empty())
                    continue;
                any = true;
                const Stroke s = strokeOf(p, row);
                std::vector<float> xs, yt, yp;
                // A point the rev limiter acted on (card C's PredictPoint::limited) is the cut's torque, no measure of the
                // engine: left out of the curve (it breaks there) and drawn as a dim ring alone.
                std::vector<std::pair<float, float>> cutT, cutP;
                for (std::size_t i = 0; i < t.speed.size(); ++i)
                {
                    const float x = xScale_.px(u.toUser(Quantity::rotation, t.speed[i]));
                    const float ty = i < t.torque.size() ? tqScale_.px(u.toUser(Quantity::torque, t.torque[i])) : std::nanf("");
                    const float py = i < t.power.size() ? pwScale_.px(u.toUser(Quantity::power, t.power[i])) : std::nanf("");
                    xs.push_back(x);
                    if (t.limitedAt(i))
                    {
                        cutT.push_back({ x, ty });
                        cutP.push_back({ x, py });
                        yt.push_back(std::nanf(""));
                        yp.push_back(std::nanf(""));
                    }
                    else
                    {
                        yt.push_back(ty);
                        yp.push_back(py);
                    }
                }
                const Canvas::ClipScope clip(c, { a.x - 4.0f, a.y - 4.0f, a.w + 8.0f, a.h + 8.0f });
                for (const auto& q : cutT)
                    if (std::isfinite(q.second))
                        c.disc(q.first, q.second, 3.5f, kClear, 1.25f, p.dim);
                for (const auto& q : cutP)
                    if (std::isfinite(q.second))
                        c.disc(q.first, q.second, 3.0f, kClear, 1.25f, p.dim);
                chart::stroke(c, xs, yt, kTorqueW, s.ink, s.dash);
                chart::stroke(c, xs, yp, kPowerW, s.ink, s.dash);
                // Knock-limited points (card C's): a tick under the plot, amber, at each; a ring on the torque curve too
                // unless the knock is the curve's state (knockIsState: the ticks alone then); the words are the cursor's
                // (knockText). The rings are drawn after the peaks' discs, so a peak shows its own.
                const bool knockState = knockIsState(t);
                for (std::size_t i = 0; i < xs.size(); ++i)
                    if (t.knockLimited(i) && std::isfinite(yt[i]))
                        c.segment(xs[i], a.bottom() - 7.0f, xs[i], a.bottom() - 1.0f, 2.0f, p.warning);
                // The peaks: a disc on each; the lead's with its number.
                const auto tq = t.peakTorque(), pw = t.peakPower();
                const bool lead = row == leadRow();
                const auto mark = [&](double sx, double sy, const Chart& ch, Quantity q) {
                    if (!std::isfinite(sx))
                        return;
                    const float x = xScale_.px(u.toUser(Quantity::rotation, sx));
                    const float y = (ch == Chart::torque ? tqScale_ : pwScale_).px(u.toUser(q, sy));
                    c.disc(x, y, lead ? 4.5f : 3.0f, lead ? s.ink : p.panel, 1.5f, s.ink);
                    if (lead)
                    {
                        const std::string n = u.format(q, sy);
                        c.text(n.c_str(), x, y - 20.0f, look::kNumberS, p.value, funkgui::Align::centre);
                    }
                };
                mark(tq.speed, tq.value, Chart::torque, Quantity::torque);
                mark(pw.speed, pw.value, Chart::power, Quantity::power);
                if (!knockState)
                    for (std::size_t i = 0; i < xs.size(); ++i)
                        if (t.knockLimited(i) && std::isfinite(yt[i]))
                            c.disc(xs[i], yt[i], 4.5f, kClear, 1.75f, p.warning);
                // Points the program itself distrusts (not settled, forced, spooling: DynoTrace::distrustAt; U1 for U4,
                // 26 Nov): a dashed ring wider than the knock's, hollow, round the torque curve's point, so the line runs
                // on through it; the words are the cursor's (distrustText). A settled point whose boost ripples has none.
                for (std::size_t i = 0; i < xs.size(); ++i)
                    if (t.distrustAt(i) && std::isfinite(yt[i]))
                    {
                        dashedRing(c, xs[i], yt[i], kUnsteadyR, p.text);
                        ++unsteadyDrawn_;
                    }
            }
            // The run as it draws: its points so far in the stroke it will have, a disc at its newest.
            if (const DynoTrace* so = ctx_.dyno.runSoFar(); so != nullptr && !so->empty())
            {
                any = true;
                const Stroke st = strokeOf(p, static_cast<int>(rows_.size()));
                std::vector<float> xs, yt, yp;
                for (std::size_t i = 0; i < so->speed.size(); ++i)
                {
                    xs.push_back(xScale_.px(u.toUser(Quantity::rotation, so->speed[i])));
                    yt.push_back(i < so->torque.size() ? tqScale_.px(u.toUser(Quantity::torque, so->torque[i])) : std::nanf(""));
                    yp.push_back(i < so->power.size() ? pwScale_.px(u.toUser(Quantity::power, so->power[i])) : std::nanf(""));
                }
                const Canvas::ClipScope clip(c, { a.x - 4.0f, a.y - 4.0f, a.w + 8.0f, a.h + 8.0f });
                chart::stroke(c, xs, yt, kTorqueW, st.ink, st.dash);
                chart::stroke(c, xs, yp, kPowerW, st.ink, st.dash);
                if (!xs.empty())
                {
                    c.disc(xs.back(), yt.back(), 4.5f, st.ink, 1.5f, p.panel);
                    c.disc(xs.back(), yp.back(), 3.5f, st.ink, 1.5f, p.panel);
                }
            }
            if (!any)
            {
                const std::string why = ctx_.dyno.busy() ? "The predicted curve is being made."
                                      : !ctx_.dyno.error().empty() ? ctx_.dyno.error()
                                      : "No curve shown: the predicted curve comes a moment after the build loads, "
                                        "and runs appear here when they finish.";
                look::placeholder(c, p, a, "NO CURVE", why);
            }
            drawCursor(c, p);
        }

        enum class Chart
        {
            torque,
            power
        };

        void drawBand(Canvas& c, const look::Palette& p) const
        {
            const Units& u = ctx_.units;
            const Rect& a = bandArea_;
            if (extra_ < 0)
            {
                look::region(c, p, bandBox_, "THIRD TRACE");
                chart::wrap(c, "Choose a quantity recorded with the runs to draw it here against the same speed.", bandBox_.x + look::kPad,
                            bandBox_.y + 40.0f, bandBox_.w - 2.0f * look::kPad, look::kBody, p.dim, 15.0f, 2);
                return;
            }
            const Extra& ex = kExtras[static_cast<std::size_t>(extra_)];
            const std::string unit = ex.quantity == Quantity::none ? std::string() : std::string(u.unit(ex.quantity).name);
            const std::string title = upper(ex.label) + (unit.empty() ? "" : "  " + unit);
            look::region(c, p, bandBox_, title);
            // The range over every shown row that recorded it.
            double lo = 1e30, hi = -1e30;
            bool any = false;
            for (int row : allRows())
            {
                const DynoTrace& t = trace(row);
                const int f = fieldIndex(t, ex.field);
                if (!isShown(row) || f < 0)
                    continue;
                for (double v : t.values[static_cast<std::size_t>(f)])
                    if (std::isfinite(v))
                    {
                        const double uv = toUser(ex, v);
                        lo = std::min(lo, uv);
                        hi = std::max(hi, uv);
                        any = true;
                    }
            }
            for (double v = xScale_.d0; v <= xScale_.d1 + xStep_ * 0.01; v += xStep_)
                c.hairlineV(xScale_.px(v), a.y, a.h, p.grid);
            if (!any)
            {
                c.hairlineH(a.x, a.bottom(), a.w, p.edge);
                const std::string why = "-   no run shown recorded " + std::string(ex.field);
                c.text(why.c_str(), a.centreX(), a.centreY() - 6.0f, look::kBody, p.dim, funkgui::Align::centre);
                return;
            }
            if (hi - lo < 1e-9)
            {
                lo -= 1.0;
                hi += 1.0;
            }
            const double step = chart::niceStep(hi - lo, 3);
            const double y0 = std::floor(lo / step) * step, y1 = std::ceil(hi / step) * step;
            const chart::Scale ys{ y0, y1, a.bottom(), a.y };
            for (double v = y0; v <= y1 + step * 0.01; v += step)
            {
                const float y = ys.px(v);
                c.hairlineH(a.x, y, a.w, std::fabs(v - y0) < step * 0.01 ? p.edge : p.grid);
                c.text(chart::fixed(v, chart::decimalsFor(step)).c_str(), a.x - 8.0f, y - 5.0f, look::kUnit, p.label,
                       funkgui::Align::right);
            }
            std::vector<int> order;
            for (int row : allRows())
                if (row != selected_)
                    order.push_back(row);
            order.push_back(selected_);
            for (int row : order)
            {
                const DynoTrace& t = trace(row);
                const int f = fieldIndex(t, ex.field);
                if (!isShown(row) || f < 0)
                    continue;
                const Stroke s = strokeOf(p, row);
                std::vector<float> xs, yv;
                const std::vector<double>& vals = t.values[static_cast<std::size_t>(f)];
                for (std::size_t i = 0; i < t.speed.size() && i < vals.size(); ++i)
                {
                    xs.push_back(xScale_.px(u.toUser(Quantity::rotation, t.speed[i])));
                    yv.push_back(std::isfinite(vals[i]) ? ys.px(toUser(ex, vals[i])) : std::nanf(""));
                }
                chart::stroke(c, xs, yv, 1.75f, s.ink, s.dash);
            }
            // The cursor carried down through the band (the lead, 26 Nov): its line, and a dot on each curve where it
            // stands, so the quantity reads there without the card.
            if (cursorPx_ >= 0)
            {
                const float x = static_cast<float>(cursorPx_);
                const double si = xScale_.data(x) * xToSi_;
                c.segment(x, a.y, x, a.bottom(), 1.0f, p.text);
                for (int row : order)
                {
                    const DynoTrace& t = trace(row);
                    const int f = fieldIndex(t, ex.field);
                    if (!isShown(row) || f < 0)
                        continue;
                    const double v = chart::at(t.speed, t.values[static_cast<std::size_t>(f)], si);
                    if (std::isfinite(v))
                        c.disc(x, ys.px(toUser(ex, v)), 3.0f, strokeOf(p, row).ink, 1.5f, p.panel);
                }
            }
        }

        static int fieldIndex(const DynoTrace& t, const char* field)
        {
            for (std::size_t i = 0; i < t.fields.size(); ++i)
                if (t.fields[i] == field && i < t.values.size())
                    return static_cast<int>(i);
            return -1;
        }
        double toUser(const Extra& ex, double v) const
        {
            return ex.quantity == Quantity::none ? v * ex.scale : ctx_.units.toUser(ex.quantity, v * ex.scale);
        }

        void drawCursor(Canvas& c, const look::Palette& p) const
        {
            if (cursorPx_ < 0)
                return;
            const Units& u = ctx_.units;
            const float x = static_cast<float>(cursorPx_);
            const double ux = xScale_.data(x);
            const double si = ux * xToSi_;
            c.segment(x, plotArea_.y, x, plotArea_.bottom(), 1.0f, p.text);
            c.segment(x, bandArea_.y, x, bandArea_.bottom(), 1.0f, p.text);
            struct Line
            {
                int row;
                double tq, pw, ex;
                std::string knock;   // knockText at the point nearest the cursor, if it is knock-limited
                std::string unsteady;   // distrustText there, if the program distrusts it (U1 for U4, 26 Nov)
                std::string ripple;     // rippleText there: said, not distrusted
            };
            std::vector<Line> lines;
            const Extra* ex = extra_ >= 0 ? &kExtras[static_cast<std::size_t>(extra_)] : nullptr;
            for (int row : allRows())
            {
                const DynoTrace& t = trace(row);
                if (!isShown(row) || t.empty())
                    continue;
                Line l{ row, chart::at(t.speed, t.torque, si), chart::at(t.speed, t.power, si), std::nan(""), {}, {}, {} };
                wordsNear(t, si, l.knock, l.unsteady, l.ripple);
                if (ex != nullptr)
                {
                    const int f = fieldIndex(t, ex->field);
                    if (f >= 0)
                        l.ex = chart::at(t.speed, t.values[static_cast<std::size_t>(f)], si);
                }
                if (std::isfinite(l.tq))
                {
                    const Stroke s = strokeOf(p, row);
                    c.disc(x, tqScale_.px(u.toUser(Quantity::torque, l.tq)), 3.5f, s.ink, 1.5f, p.panel);
                    c.disc(x, pwScale_.px(u.toUser(Quantity::power, l.pw)), 3.0f, s.ink, 1.5f, p.panel);
                }
                lines.push_back(l);
            }
            // The card: at the right of the cursor, or at its left near the right edge.
            // Its columns: the name, torque, power and the third quantity; on a narrow plot the third goes, then the
            // name narrows.
            if (ex != nullptr && plotArea_.w < 360.0f)
                ex = nullptr;
            const float nameW = std::clamp(plotArea_.w - 176.0f - (ex != nullptr ? 64.0f : 0.0f), 64.0f, 110.0f);
            const float w = nameW + 166.0f + (ex != nullptr ? 64.0f : 0.0f), rowH = 18.0f;
            // The program's doubt in whole words, wrapped to the card (never cut: its words are the point).
            const auto wrap = [&c](const std::string& text, float width) {
                std::vector<std::string> out;
                std::string line;
                std::size_t i = 0;
                while (i < text.size())
                {
                    const std::size_t sp = text.find(' ', i);
                    const std::string word = text.substr(i, sp == std::string::npos ? std::string::npos : sp - i);
                    const std::string tried = line.empty() ? word : line + " " + word;
                    if (!line.empty() && c.textWidth(tried.c_str(), look::kUnit) > width)
                    {
                        out.push_back(line);
                        line = word;
                    }
                    else
                        line = tried;
                    i = sp == std::string::npos ? text.size() : sp + 1;
                }
                if (!line.empty())
                    out.push_back(line);
                return out;
            };
            int knocks = 0;
            for (const Line& l : lines)
                knocks += (l.knock.empty() ? 0 : 1) + static_cast<int>(wrap(l.unsteady, w - 46.0f).size())
                          + static_cast<int>(wrap(l.ripple, w - 46.0f).size());
            const float h = 30.0f + rowH * static_cast<float>(lines.size() + static_cast<std::size_t>(knocks));
            float cx = x + 14.0f;
            if (cx + w > plotArea_.right())
                cx = x - 14.0f - w;
            cx = std::clamp(cx, plotArea_.x + 2.0f, std::max(plotArea_.x + 2.0f, plotArea_.right() - w - 2.0f));
            const float cy = plotArea_.bottom() - 8.0f - h;   // low, where the curves leave room
            c.rrect(cx, cy, w, h, 5.0f, p.raised, 1.0f, p.edge);
            const std::string head = u.format(Quantity::rotation, si, 0);
            c.text(head.c_str(), cx + 10.0f, cy + 8.0f, look::kNumberS, p.value);
            c.text("TORQUE", cx + nameW + 58.0f, cy + 10.0f, look::kCaps, p.label, funkgui::Align::right);
            c.text("POWER", cx + nameW + 124.0f, cy + 10.0f, look::kCaps, p.label, funkgui::Align::right);
            if (ex != nullptr)
                c.text(upper(ex->label).c_str(), cx + w - 10.0f, cy + 10.0f, look::kCaps, p.label, funkgui::Align::right);
            float y = cy + 28.0f;
            for (const Line& l : lines)
            {
                const Stroke s = strokeOf(p, l.row);
                chart::sample(c, cx + 10.0f, cx + 26.0f, y + 6.0f, 2.0f, s.ink, s.dash);
                // the short name (the words before the first comma: "Predicted", "Engine 1"; "Before" for the curve
                // before the last edit): the list beside the plot keeps the long one
                std::string nm = readoutName(l.row);
                while (nm.size() > 3 && c.textWidth(nm.c_str(), look::kUnit) > nameW - 34.0f)
                {
                    readoutClipped_ = true;
                    nm = nm.substr(0, nm.size() - 2);
                    while (!nm.empty() && nm.back() == ' ')
                        nm.pop_back();
                    nm += ".";
                }
                c.text(nm.c_str(), cx + 32.0f, y, look::kUnit, p.text);
                c.text(look::num(u.toUser(Quantity::torque, l.tq)).c_str(), cx + nameW + 58.0f, y, look::kUnit, p.value,
                       funkgui::Align::right);
                c.text(look::num(u.toUser(Quantity::power, l.pw)).c_str(), cx + nameW + 124.0f, y, look::kUnit, p.value,
                       funkgui::Align::right);
                if (ex != nullptr)
                    c.text(look::num(std::isfinite(l.ex) ? toUser(*ex, l.ex) : l.ex, ex->quantity == Quantity::none ? "%.2f" : "%.1f").c_str(),
                           cx + w - 10.0f, y, look::kUnit, p.value, funkgui::Align::right);
                y += rowH;
                if (!l.knock.empty())   // under its line: the knock's words, amber, with its mark (a ring, or the state's tick)
                {
                    if (knockIsState(trace(l.row)))
                        c.segment(cx + 29.0f, y + 1.5f, cx + 29.0f, y + 8.5f, 2.0f, p.warning);
                    else
                        c.disc(cx + 29.0f, y + 5.0f, 3.5f, kClear, 1.5f, p.warning);
                    const Canvas::ClipScope clip(c, { cx, y - 2.0f, w - 8.0f, rowH });
                    c.text(l.knock.c_str(), cx + 38.0f, y, look::kUnit, p.warning);
                    y += rowH;
                }
                if (!l.unsteady.empty())   // and the program's own doubt, with its dashed ring
                {
                    dashedRing(c, cx + 29.0f, y + 5.0f, 4.5f, p.text);
                    for (const std::string& part : wrap(l.unsteady, w - 46.0f))
                    {
                        c.text(part.c_str(), cx + 38.0f, y, look::kUnit, p.text);
                        y += rowH;
                    }
                }
                // A ripple on its boost: said, as the knock's retard range is, without a mark (a fact, not a doubt).
                for (const std::string& part : wrap(l.ripple, w - 46.0f))
                {
                    c.text(part.c_str(), cx + 38.0f, y, look::kUnit, p.label);
                    y += rowH;
                }
            }
        }

        // The rows listed and where: predicted and before always, then as many of the newest runs as fit.
        std::vector<RowHit> rowLayout() const
        {
            std::vector<RowHit> out;
            const Rect& a = rowsArea_;
            const float rowH = 30.0f;
            const int fit = std::max(2, static_cast<int>(a.h / rowH));
            // Predicted always; before the last edit when it has a curve or there is room; then the newest runs.
            const int runs = static_cast<int>(rows_.size());
            const bool before = !ctx_.dyno.before().empty() || fit >= 2 + runs;
            std::vector<int> list{ -2 };
            if (before)
                list.push_back(-1);
            for (int i = std::max(0, runs - (fit - static_cast<int>(list.size()))); i < runs; ++i)
                list.push_back(i);
            float y = a.y;
            for (int row : list)
            {
                if (y + rowH > a.bottom() + 4.0f)
                    break;
                const Rect r{ a.x - 4.0f, y, a.w + 8.0f, rowH - 4.0f };
                out.push_back({ r, { r.x, r.y, 34.0f, r.h }, row });
                y += rowH;
            }
            return out;
        }

        void drawRuns(Canvas& c, const look::Palette& p) const
        {
            look::region(c, p, runsBox_, "CURVES AND RUNS");
            const std::vector<RowHit> hits = rowLayout();
            int listedRuns = 0;
            std::string sourceUnder;   // the selected row's source, when its row had no room for it
            for (const RowHit& h : hits)
            {
                const int row = h.row;
                const Rect& r = h.rect;
                listedRuns += row >= 0 ? 1 : 0;
                const bool sel = row == selected_, shown = isShown(row);
                const DynoTrace& t = trace(row);
                if (sel)
                    c.rrect(r.x, r.y, r.w, r.h, 5.0f, p.over(p.selected, 0.12f), 1.5f, p.selected);
                const Rect box{ r.x + 8.0f, r.y + 6.0f, 14.0f, 14.0f };
                c.rrect(box.x, box.y, box.w, box.h, 3.0f, shown ? p.raised : p.panel, 1.25f, shown ? p.text : p.dim);
                if (shown)
                {
                    c.segment(box.x + 3.0f, box.y + 7.5f, box.x + 6.0f, box.y + 10.5f, 1.75f, p.value);
                    c.segment(box.x + 6.0f, box.y + 10.5f, box.x + 11.0f, box.y + 3.5f, 1.75f, p.value);
                }
                const Stroke s = strokeOf(p, row);
                chart::sample(c, r.x + 30.0f, r.x + 58.0f, r.y + 8.0f, kTorqueW, shown ? s.ink : p.dim, s.dash);
                chart::sample(c, r.x + 30.0f, r.x + 58.0f, r.y + 18.0f, kPowerW, shown ? s.ink : p.dim, s.dash);
                // The run's exhaust walls, in words at the right of its name (cold in amber too); the name cut to what
                // is left.
                float nameRoom = r.right() - 6.0f - (r.x + 66.0f);
                if (*t.wallsWord() != '\0')
                {
                    const float ww = c.textWidth(t.wallsWord(), look::kUnit);
                    c.text(t.wallsWord(), r.right() - 6.0f, r.y + 3.0f, look::kUnit,
                           !shown ? p.dim : t.settled == 0 ? p.warning : p.label, funkgui::Align::right);
                    nameRoom -= ww + 8.0f;
                }
                c.text(cutAtWord(c, rowName(row), look::kBody, std::max(0.0f, nameRoom)).c_str(), r.x + 66.0f, r.y + 1.0f,
                       look::kBody, shown ? p.value : p.dim);
                std::string sub;
                if (t.empty())
                    sub = row == -1 ? "none yet: edit the build" : row == -2 ? "being made" : "no points";
                else
                {
                    const auto tq = t.peakTorque(), pw = t.peakPower();
                    sub = ctx_.units.format(Quantity::torque, tq.value) + "   " + ctx_.units.format(Quantity::power, pw.value);
                }
                c.text(sub.c_str(), r.x + 66.0f, r.y + 14.0f, look::kUnit, shown ? p.label : p.dim);
                // what made it, after the peaks in dim words where it fits whole; else said under the list for the
                // selected row
                if (const std::string src = rowSource(row); !src.empty())
                {
                    const float at = r.x + 66.0f + c.textWidth(sub.c_str(), look::kUnit) + 12.0f;
                    if (at + c.textWidth(src.c_str(), look::kUnit) <= r.right() - 6.0f)
                        c.text(src.c_str(), at, r.y + 14.0f, look::kUnit, p.dim);
                    else if (row == selected_)
                        sourceUnder = src;
                }
            }
            const int older = static_cast<int>(rows_.size()) - listedRuns;
            float olderW = 0.0f;
            if (older > 0)
            {
                const std::string ol = std::to_string(older) + " older runs not listed";
                olderW = c.textWidth(ol.c_str(), look::kUnit) + 10.0f;
                c.text(ol.c_str(), rowsArea_.right(), rowsArea_.bottom() - 10.0f, look::kUnit, p.dim, funkgui::Align::right);
            }
            // the selected row's source, whole, when its row had no room for it (a narrow list): on two lines at the
            // list's foot where the rows leave them free, else one line cut at a word
            if (!sourceUnder.empty())
            {
                const float room = rowsArea_.w - olderW;
                std::vector<std::string> lines(1);
                std::size_t at = 0;
                while (at < sourceUnder.size())
                {
                    const std::size_t sp = sourceUnder.find(' ', at);
                    const std::string word = sourceUnder.substr(at, sp == std::string::npos ? std::string::npos : sp - at);
                    const std::string tried = lines.back().empty() ? word : lines.back() + " " + word;
                    if (lines.back().empty() || c.textWidth(tried.c_str(), look::kUnit) <= room)
                        lines.back() = tried;
                    else
                        lines.push_back(word);
                    at = sp == std::string::npos ? sourceUnder.size() : sp + 1;
                }
                const float lastRow = hits.empty() ? rowsArea_.y : hits.back().rect.bottom();
                if (lines.size() == 2 && lastRow + 4.0f <= rowsArea_.bottom() - 24.0f)
                {
                    c.text(lines[0].c_str(), rowsArea_.x, rowsArea_.bottom() - 22.0f, look::kUnit, p.label);
                    c.text(lines[1].c_str(), rowsArea_.x, rowsArea_.bottom() - 10.0f, look::kUnit, p.label);
                }
                else
                    c.text(cutAtWord(c, sourceUnder, look::kUnit, room).c_str(), rowsArea_.x, rowsArea_.bottom() - 10.0f,
                           look::kUnit, p.label);
            }
        }

        void drawPlan(Canvas& c, const look::Palette& p) const
        {
            look::region(c, p, planBox_, ctx_.dyno.running() ? "RUN IN PROGRESS" : "RUN PLAN", ctx_.dyno.running());
            const Units& u = ctx_.units;
            const float x = planBox_.x + look::kPad, w = planBox_.w - 2.0f * look::kPad;
            std::string words;
            if (ctx_.dyno.running())
            {
                const double now = runSpeedNow();
                const double done = std::clamp((now - plan_.from) / std::max(1e-6, plan_.to - plan_.from), 0.0, 1.0);
                words = runName_ + (stepped_ ? ": holding " : ": sweeping ") + u.format(Quantity::rotation, now, 0) + ", " +
                        look::num(done * 100.0) + " % of the way to " + u.format(Quantity::rotation, plan_.to, 0);
                look::level(c, p, { x, wordsY_ + 32.0f, w, 4.0f }, done, p.selected);
            }
            else if (!message_.empty())
                words = message_;
            else
                words = std::string(plan_.chassis ? "A chassis run: the car's own speed on rollers, in gear " + std::to_string(gear_)
                                    : stepped_ ? std::string(plan_.settleExhaust ? "An engine run in steps, walls settled at each"
                                                                                 : "An engine run in steps, cold walls (reads low)")
                                               : "An engine run: the crank held and swept") +
                        " at " + look::num(plan_.pedal * 100.0) + " % pedal.";
            // Two lines at most, cut at a space; a landed run's shorter words where the whole ones need more.
            std::string a, b;
            const auto split = [&] {
                a = words;
                b.clear();
                if (c.textWidth(a.c_str(), look::kBody) <= w)
                    return;
                std::size_t cut = a.size();
                while (cut > 0 && (a[cut - 1] != ' ' || c.textWidth(a.substr(0, cut - 1).c_str(), look::kBody) > w))
                    --cut;
                if (cut > 0)
                {
                    b = a.substr(cut);
                    a = a.substr(0, cut - 1);
                }
            };
            split();
            if (words == landed_.first && c.textWidth(b.c_str(), look::kBody) > w)
            {
                words = landed_.second;
                split();
            }
            c.text(a.c_str(), x, wordsY_, look::kBody, p.text);
            if (!b.empty())
                c.text(b.c_str(), x, wordsY_ + 15.0f, look::kBody, p.text);
        }

        // ---- state -------------------------------------------------------------------------------------------------
        DynoRequest plan_{ false, 1500.0 * chart::kRpm, 7000.0 * chart::kRpm, 600.0 * chart::kRpm, 1.0, {}, {}, 0.6, 0, true };
        int gear_ = 4;
        bool stepped_ = false;
        std::vector<RowView> rows_;
        bool showPredicted_ = true, showBefore_ = true;
        // The fuel each predicted curve was for (the grade when it came in), by the curve's print, the newest last; the
        // fuel of the curve shown as predicted, and of the one before the last edit ("": not known).
        std::deque<std::pair<std::uint64_t, std::string>> fuelOf_;
        std::uint64_t predictedPrint_ = 0, beforePrint_ = 0;
        std::string predictedFuel_, beforeFuel_;
        int selected_ = -2, extra_ = 0, cursorPx_ = -1;
        float runTime_ = 0.0f;
        std::string runName_, message_, runErrorSeen_;
        std::pair<std::string, std::string> landed_;   // the last run's message, whole and brief (drawPlan takes what fits)

        std::unique_ptr<PlanPort> fromPort_, toPort_, ratePort_, pedalPort_, gearPort_, dwellPort_;
        Button *sweepBtn_ = nullptr, *stepsBtn_ = nullptr, *settleBtn_ = nullptr;
        Stepper* dwell_ = nullptr;
        Button *engineBtn_ = nullptr, *chassisBtn_ = nullptr, *start_ = nullptr, *stop_ = nullptr, *copy_ = nullptr;
        Stepper *from_ = nullptr, *to_ = nullptr, *rate_ = nullptr, *pedal_ = nullptr, *gearStep_ = nullptr;
        TextField* name_ = nullptr;
        std::array<Button*, kExtraCount + 1> extraBtn_{};

        Rect header_{}, plotBox_{}, bandBox_{}, plotArea_{}, bandArea_{}, runsBox_{}, planBox_{}, rowsArea_{};
        float wordsY_ = 0.0f;
        // What drawing works out (not state: remade every frame from the above).
        mutable chart::Scale xScale_, tqScale_, pwScale_;
        mutable double xStep_ = 1.0, tqStep_ = 1.0, pwStep_ = 1.0, xToSi_ = 1.0;
        mutable int divisions_ = 5;
    };

    std::unique_ptr<Workspace> makeDynoWorkspace(WorkspaceContext& c) { return std::make_unique<DynoWorkspace>(c); }
}

namespace tee::ui
{
    funkgui::Rect dynoControl(Workspace& w, const char* which)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->control(which) : funkgui::Rect{};
    }
    std::string dynoWordsAt(Workspace& w, int row, double si)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->wordsAt(row, si) : std::string();
    }
    bool dynoKnockIsState(const DynoTrace& t) { return knockIsState(t); }

    float dynoPlotX(Workspace& w, double si)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->plotX(si) : std::nanf("");
    }
    int dynoUnsteadyDrawn(Workspace& w)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->unsteadyDrawn() : 0;
    }
    std::string dynoMessage(Workspace& w)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->message() : std::string();
    }
    std::string dynoLimitedWords(Workspace& w)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->limitedWords() : std::string();
    }
    std::string dynoRowName(Workspace& w, int row)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->nameOfRow(row) : std::string();
    }
    const DynoTrace* dynoRowTrace(Workspace& w, int row)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->traceOfRow(row) : nullptr;
    }
    std::string dynoRowSource(Workspace& w, int row)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr ? d->sourceOfRow(row) : std::string();
    }
    bool dynoReadoutClipped(Workspace& w)
    {
        auto* d = dynamic_cast<DynoWorkspace*>(&w);
        return d != nullptr && d->readoutClipped();
    }
}
