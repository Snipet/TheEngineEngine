// ui/views/tune/TuneWorkspace.cpp: the TUNE workspace (docs/plan/ui-design.md section 3; docs/ui/tune.md). The ECU's
// maps, one at a time, as a heat map and a table of numbers at once (the kit's MapEdit), the cell the engine is in lit
// and trailed; a block of cells nudged, smoothed or filled between its corners, every edit one step of undo through the
// document (so the dyno ribbon answers); the map cut through the live cell along each axis; under it the traces that
// say whether the tune is right (lambda against its target, knock and the retard it pulled, the advance) and the
// limiter, launch control, the overrun cut, traction control and knock control as lamps with words.
//
// Fields are read by path through one table (kMaps, kTel below): a rename in the Spec is a change of one line, and a
// path that is not in the build yet draws as absent, never as a made-up value.
#include "app/Look.h"
#include "app/Workspace.h"
#include "kit/widgets/Basic.h"
#include "kit/widgets/Plot.h"
#include "kit/widgets/Tables.h"
#include "views/dyno/Chart.h"
#include "views/engine/EngineModel.h"
#include "views/engine/EngineOf.h"
#include "views/tune/Fuel.h"
#include "views/tune/Tune.h"
#include "views/tune/TuneRows.h"

#include <funkgui/params/ParamPort.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <string>
#include <vector>

namespace tee::ui
{
    namespace
    {
        using funkgui::Canvas;
        using funkgui::Col;
        using funkgui::Rect;

        // The maps, by path: the integrated Spec's first (sim/ecu/settings.fm's EcuMapsSpec), then older or demo paths.
        // `step`: a nudge, in the map's own units (SI). `live`: what its y axis is read from.
        enum class LiveY
        {
            load,      // the manifold over the air outside (a ratio), or the manifold itself on a pressure axis
            gear,
            pedal,
        };
        struct MapBind
        {
            const char* name;
            const char* paths[2];
            const char* autoPath;
            double step;
            LiveY y;
        };
        const MapBind kMaps[] = {
            { "Spark advance", { "ecu.maps.spark", "ecu.spark" }, "ecu.maps.sparkAuto", 0.5, LiveY::load },
            { "Lambda", { "ecu.maps.lambda", "fuel.lambda" }, "ecu.maps.lambdaAuto", 0.01, LiveY::load },
            { "Boost target", { "ecu.maps.boost", nullptr }, "ecu.maps.boostAuto", 5000.0, LiveY::gear },
            { "Intake cam", { "ecu.maps.camIn", nullptr }, "ecu.maps.camInAuto", 1.0, LiveY::load },
            { "Exhaust cam", { "ecu.maps.camEx", nullptr }, "ecu.maps.camExAuto", 1.0, LiveY::load },
            { "Pedal to plate", { "ecu.maps.pedal", nullptr }, "ecu.maps.pedalAuto", 0.02, LiveY::pedal },
            { "Lift command", { "ecu.maps.lift", nullptr }, "ecu.maps.liftAuto", 0.02, LiveY::load },
            // Card N2's knock-limit table: baked once for a build by a dyno sweep (card C's), not by the ECU's formulas;
            // its switch on means "no table yet".
            { "Knock limit", { "ecu.maps.knockLimit", nullptr }, "ecu.maps.knockLimitAuto", 0.5, LiveY::load },
            { "Wastegate duty", { "boost.duty", nullptr }, nullptr, 0.02, LiveY::load },
        };
        constexpr int kMapCount = static_cast<int>(std::size(kMaps));
        constexpr int kKnockLimit = 7;   // kMaps' knock-limit table (its own words and its own bake)
        constexpr int kCamIn = 3;        // kMaps' intake cam (set aside while the calibration bakes)

        // Telemetry, by name (ui/app/Workspace.h: NaN while absent).
        struct Tel
        {
            const char* speed = "engine.speed";
            const char* manifold = "engine.manifold";
            const char* throttle = "engine.throttle";
            const char* state = "engine.state";
            const char* gear = "car.gear";
            const char* load = "ecu.load";               // the maps' y axis (the manifold over the air outside)
            const char* pedal = "ctl.throttle";          // the pedal map's y axis (else the controls as sent)
            const char* lambdaAsked = "ecu.lambdaTarget";
            const char* lambdaMeasured = "ecu.lambda";   // the sensor
            const char* knock = "ecu.knock";             // a count: the knocks so far
            const char* knockByCylinder = "ecu.knockByCylinder";   // [16], each cylinder's retard
            const char* retard = "ecu.knockRetard";
            const char* advance = "ecu.advance";
            const char* ecuFlags = "ecu.flags";     // sim/ecu/ecu1.fm's ECU_FLAG_*
            const char* engineFlags = "engine.flags";
        };
        constexpr Tel kTel{};
        enum : int
        {
            kFlagLimiter = 1, kFlagFuelCut = 2, kFlagSparkCut = 4, kFlagOverrun = 8, kFlagLaunch = 16, kFlagTraction = 256,
            kFlagKnock = 1024,
        };
        constexpr double kAmbient = 101325.0;
        constexpr double kHistory = 6.0, kSampleEvery = 0.05;   // the traces' seconds, and their sampling

        // A map field of the document as the MapEdit's source; an edit is a gesture.
        struct DocMap final : MapSource
        {
            DocMap(FieldDoc& d, int f) : doc(d), field(f) {}
            Map16 map() const override { return doc.map(field); }
            void setMap(const Map16& m) override { doc.setMap(field, m); }
            void beginEdit() override { doc.beginGesture(); }
            void endEdit() override { doc.endGesture(); }
            FieldDoc& doc;
            int field;
        };

        // A switch field, chosen by a getter (the map shown), as a port.
        class SwitchPort final : public funkgui::ParamPort
        {
        public:
            // `offInstead`: asked when the switch is turned off; true: it is done another way (TUNE bakes a map with no
            // table: the bake turns the switch off with the table in), and the port writes nothing
            SwitchPort(FieldDoc& d, std::function<int()> field, std::function<bool()> offInstead = {})
                : doc_(d), field_(std::move(field)), offInstead_(std::move(offInstead))
            {
            }
            float value01() const override
            {
                const int f = field_();
                return f >= 0 && doc_.get(f) >= 0.5 ? 1.0f : 0.0f;
            }
            float default01() const override { return 1.0f; }
            int numSteps() const override { return 1; }
            void beginGesture() override { doc_.beginGesture(); }
            void setValue01(float v) override
            {
                const int f = field_();
                if (f < 0)
                    return;
                if (v < 0.5f && doc_.get(f) >= 0.5 && offInstead_ && offInstead_())
                    return;
                doc_.set(f, v >= 0.5f ? 1.0 : 0.0);
            }
            void endGesture() override { doc_.endGesture(); }
            const char* id() const override { return "tune.auto"; }
            void* native() const override { return nullptr; }

        private:
            FieldDoc& doc_;
            std::function<int()> field_;
            std::function<bool()> offInstead_;
        };

        struct Sample
        {
            double lambda, target, knock, retard, advance;
            int flags;
        };

        std::string quantityUnit(const FieldInfo& f, const Units& u)
        {
            if (f.quantity != Quantity::none)
                return u.unit(f.quantity).name;
            return f.unit;
        }
        // A field's quantity, read from its fixed unit when it names one of ours ("deg", "Pa").
        Quantity zQuantity(const FieldInfo& f)
        {
            if (f.quantity != Quantity::none)
                return f.quantity;
            if (f.unit == "Pa")
                return Quantity::pressure;
            if (f.unit == "deg")
                return Quantity::angle;
            return Quantity::none;
        }
    }

    class TuneWorkspace final : public Workspace
    {
    public:
        explicit TuneWorkspace(WorkspaceContext& c) : Workspace(c)
        {
            FieldDoc& doc = ctx_.doc;
            for (int i = 0; i < kMapCount; ++i)
            {
                Slot& s = slots_[static_cast<std::size_t>(i)];
                for (const char* p : kMaps[i].paths)
                    if (p != nullptr && s.field < 0)
                    {
                        const int f = doc.find(p);
                        if (f >= 0 && doc.info(f).kind == FieldKind::map)
                            s.field = f;
                    }
                s.autoField = kMaps[i].autoPath != nullptr ? doc.find(kMaps[i].autoPath) : -1;
                if (s.field < 0)
                    continue;
                const FieldInfo& info = doc.info(s.field);
                const Units& u = ctx_.units;
                const auto text = [&u](Quantity q, int decimals) {
                    TableText t;
                    t.format = [&u, q, decimals](double si) { return u.number(q, si, decimals); };
                    t.parse = [&u, q](std::string_view v, double& si) { return u.parse(q, v, si); };
                    return t;
                };
                const auto axisName = [&u](Quantity q, const char* none) {
                    const std::string n = q == Quantity::none ? std::string() : std::string(u.unit(q).name);
                    return n.empty() ? std::string(none) : n;
                };
                const Quantity zq = zQuantity(info);
                s.source = std::make_unique<DocMap>(doc, s.field);
                MapEdit::Axis x{ axisName(info.axes[0], "x"), info.axisLo[0], info.axisHi[0], text(info.axes[0], 0) };
                MapEdit::Axis y{ axisName(info.axes[1], kMaps[i].y == LiveY::gear ? "gear" : "load"), info.axisLo[1],
                                 info.axisHi[1], text(info.axes[1], -1) };
                MapEdit::Axis z{ quantityUnit(info, u).empty() ? std::string("value") : quantityUnit(info, u), info.min,
                                 info.max, text(zq, info.decimals >= 0 ? info.decimals : (kMaps[i].step < 0.1 ? 2 : 1)) };
                s.edit = &make<MapEdit>(std::string(), *s.source, std::move(x), std::move(y), std::move(z));
                s.edit->setLive([this, i](double& lx, double& ly) { return livePoint(i, lx, ly); });
                s.edit->setPlace({}, false);
            }
            // Over the table: the trail of the live cell, and the note while the formula has the map.
            trail_ = &make<chart::Layer>([this](Canvas& cv, const funkgui::Theme& th) { drawOverMap(cv, th); },
                                         [this] { return overKey(); });
            // The formula switch turned off on a map with no table (no axes: never baked) asks the bake for that map
            // instead (sim/ecu/maps.fm's design: turning a formula off gives the tuner the table; the lead's ruling, 10
            // Dec): the bake copies the shown map's formula in at its breakpoints and turns its switch off in one
            // gesture (copyBake), so the engine does not move at the switch. No bake to be had: nothing is written, and
            // the page says why (message_).
            autoPort_ = std::make_unique<SwitchPort>(doc, [this] { return slot().autoField; }, [this] {
                const Slot& s = slot();
                if (s.field < 0 || shown_ >= 7 || tune::mapTableRead(ctx_.doc, s.field, -1))
                    return false;   // a table already (or the knock limit, the wastegate: not the ECU's formula to bake)
                bake();
                return true;
            });
            auto_ = &make<Toggle>(*autoPort_, "Formula (auto)");
            bake_ = &make<Button>("Bake", [this] { bake(); });
            down_ = &make<Button>("-  step", [this] { nudge(-1.0); });
            up_ = &make<Button>("+  step", [this] { nudge(1.0); });
            smooth_ = &make<Button>("Smooth", [this] { smooth(); });
            fill_ = &make<Button>("Fill between corners", [this] { interpolate(); });
            sliceX_ = &make<Plot>("Along speed");
            sliceY_ = &make<Plot>("Along load");
            prev_ = &make<Button>("Prev", [this] { showMap((shown_ + kMapCount - 1) % kMapCount); });
            next_ = &make<Button>("Next", [this] { showMap((shown_ + 1) % kMapCount); });
            // The fuel: its grade stepped among the spark-lit fuels (a diesel's own is shown, not stepped).
            gradeField_ = doc.find("fuel.grade");
            if (gradeField_ >= 0 && doc.info(gradeField_).kind != FieldKind::choice)
                gradeField_ = -1;
            modelField_ = doc.find("fuel.model");
            fuelPrev_ = &make<Button>("Prev fuel", [this] { stepGrade(-1); });
            fuelNext_ = &make<Button>("Next fuel", [this] { stepGrade(1); });
            // The octane as a number (spec.fuel.octane, the pump's AKI; 0: the grade's own), typed; one press back to
            // the grade's own; over the field while it is 0, the grade's own AKI in a quieter weight.
            octaneField_ = doc.find("fuel.octane");
            if (octaneField_ >= 0 && doc.info(octaneField_).kind != FieldKind::number)
                octaneField_ = -1;
            octane_ = &make<TextField>(std::string(), [this] { return octaneText(); },
                                       [this](const std::string& t) { return typeOctane(t); }, 6);
            ownOctane_ = &make<Button>("Grade's own", [this] { setOctane(0.0); });
            octane_->setHelp("The pump number (AKI) this build burns; empty or 0: the grade's own, shown dim. It moves the "
                             "knock only, read as research octane by the grade's own sensitivity");
            ownOctane_->setHelp("Back to the grade's own octane");
            octaneOver_ = &make<chart::Layer>([this](Canvas& cv, const funkgui::Theme& th) { drawOctaneOver(cv, th); },
                                              [this] { return DrawKey{}.mix(octane()).mix(octane_->editing()).mix(octane_->shown())
                                                                  .mix(gradeAki()).h; });
            // Hover help (the owner's ask, 25 Nov).
            for (Slot& sl : slots_)
                if (sl.edit != nullptr)
                    sl.edit->setHelp("The map: each cell's value at an engine speed and a load, the cell the engine is "
                                     "in lit. Type a number or drag up and down to set a cell; Shift and a click "
                                     "choose a block");
            auto_->setHelp("On: the ECU's formula makes this map and the table is not used; off: the table as written");
            bake_->setHelp("Bake the formula's values into this table and turn the formula off, to tune by hand "
                           "from there; one step of undo");
            down_->setHelp("Lower the chosen cells by one step of this map");
            up_->setHelp("Raise the chosen cells by one step of this map");
            smooth_->setHelp("Smooth the chosen block toward its neighbours; with one cell chosen, the whole map");
            fill_->setHelp("Fill the chosen block evenly between its four corner cells");
            sliceX_->setHelp("The map cut along engine speed at the load the engine is at, its cell marked");
            sliceY_->setHelp("The map cut along load at the engine speed the engine is at, its cell marked");
            prev_->setHelp("Show the map before this one");
            next_->setHelp("Show the next map");
            fuelPrev_->setHelp("The fuel before this one in the list (Regular, Midgrade, Premium, Race, E85, "
                               "Methanol...)");
            fuelNext_->setHelp("The fuel after this one in the list (Regular, Midgrade, Premium, Race, E85, "
                               "Methanol...)");
            for (int i = 0; i < kMapCount; ++i)
                if (slots_[static_cast<std::size_t>(i)].field >= 0)
                {
                    shown_ = i;
                    break;
                }
            showMap(shown_);
        }

        const char* id() const override { return "tune"; }
        const char* title() const override { return "TUNE"; }
        std::vector<std::string> sections() const override { return { "ecu", "fuel" }; }
        bool moving() const override { return engineOn() || wantsFullRate(); }

        std::string inspectorPage() const override
        {
            // A map chosen: its formula switch and the map, named by their paths. Anything else: the generated pages
            // of the selected prefix (the limiter's, launch's, ...).
            const Slot& s = slot();
            if (s.field < 0 || !ctx_.selection.is(ctx_.doc.info(s.field).path))
                return {};
            std::string page = "section \"" + upper(kMaps[shown_].name) + "\" layout=column {\n";
            if (s.autoField >= 0)
                page += "  switch " + ctx_.doc.info(s.autoField).path + " \"TABLE\" \"FORMULA\"\n";
            page += "  map " + ctx_.doc.info(s.field).path + "\n}\n";
            return page;
        }
        Outline inspectorOutline() const override
        {
            const Slot& s = slot();
            if (s.field < 0 || !ctx_.selection.is(ctx_.doc.info(s.field).path))
                return {};
            Outline page{ outline::heading(upper(kMaps[shown_].name)) };
            if (s.autoField >= 0)
                page.push_back(outline::field(s.autoField));
            page.push_back(outline::table(ctx_.doc, s.field));
            return outline::page(std::move(page));
        }

        // The limiter's speed and the redline, said together (docs/handoffs/u2-rev-limits.md, ENGINE's one rule): under
        // the reference ECU its row goes (the search answers it) and the words say where the engine cuts; under Maps the
        // words say what the speed is to the engine.
        std::vector<std::string> sectionOmits(const std::string& section) const override
        {
            // the rows the engine does not read now (tune::ecuRowsNotRead: the ECU model, the fuel's kind and model;
            // docs/handoffs/u2-tune-dead-rows.md): the limiter's speed under the reference ECU among them
            if (section == "ecu")
                return tune::ecuRowsNotRead(ctx_.doc);
            return {};
        }
        std::vector<std::string> sectionNotes(const std::string& section) const override
        {
            if (section != "ecu")
                return {};
            // where the engine cuts (ENGINE's one rule), then why each left-out kind of row is out
            std::vector<std::string> notes;
            if (const engine::RevLimit r = engine::revLimitOf(ctx_.doc); r.known())
            {
                const std::string red = ctx_.units.format(Quantity::rotation, r.rpm / 9.5492966, 0);
                // a diesel's governor holds it under the redline (item 19): its high idle is where it stops
                if (r.capped)
                    notes.push_back("THE DIESEL GOVERNOR HOLDS IT AT ITS HIGH IDLE, " + red + ": THE REDLINE, "
                                    + ctx_.units.format(Quantity::rotation, r.uncapped / 9.5492966, 0) + ", IS NEVER REACHED.");
                else if (ecuModel() == 0)
                    notes.push_back("THE REFERENCE ECU CUTS AT THE REDLINE, " + red + " (ENGINE). SET MAPS FOR A LIMITER.");
                else if (r.source == engine::RevSource::limiter)
                    notes.push_back("LIMITER SPEED IS THE REDLINE, " + red + ": ENGINE'S REDLINE AND TRIM UNUSED.");
                else
                    notes.push_back("LIMITER SPEED 0: AT THE REDLINE, " + red + " (ENGINE).");
            }
            for (std::string& n : tune::ecuRowsNotes(ctx_.doc))
                notes.push_back(std::move(n));
            return notes;
        }
        // The page is made again when the ECU model or the redline moves (its notes and its omitted row follow them).
        std::uint64_t inspectorKey() const override
        {
            const engine::RevLimit r = engine::revLimitOf(ctx_.doc);
            DrawKey k;
            k.mix(ecuModel()).mix(static_cast<int>(r.source)).mix(r.capped).mix(std::isfinite(r.rpm) ? static_cast<std::int64_t>(std::llround(r.rpm)) : -1);
            // the rows left out follow the ECU model, the fuel's kind and model (and the pops note the exhaust's model)
            const tune::RowsState rs = tune::rowsState(ctx_.doc);
            const int ex = ctx_.doc.find("exhaust.model");
            k.mix(rs.diesel).mix(rs.burn1).mix(ex >= 0 ? static_cast<std::int64_t>(std::lround(ctx_.doc.get(ex))) : -1);
            return k.h;
        }
        // ecu.model: 0 the reference's, 1 Maps; -1: no such field
        int ecuModel() const
        {
            const int f = ctx_.doc.find("ecu.model");
            return f < 0 ? -1 : static_cast<int>(std::lround(ctx_.doc.get(f)));
        }

        std::uint64_t drawKey() const override
        {
            DrawKey k;
            k.mix(shown_).mix(ctx_.selection.revision()).mix(ctx_.units.revision()).mix(ctx_.doc.revision()).mix(message_);
            k.mix(historyRevision_).mix(bakeWords());
            const FuelWords fw = fuelWords();
            k.mix(fw.name).mix(fw.octane).mix(fw.effect).mix(static_cast<int>(fuelTable_.rows.size()));
            return k.h;
        }

        bool key(const funkgui::KeyEvent& e) override
        {
            if (Board::key(e))
                return true;
            using funkgui::Key;
            if (e.key == Key::pageUp || e.key == Key::pageDown)
            {
                nudge((e.key == Key::pageUp ? 1.0 : -1.0) * (e.mods.shift ? 5.0 : 1.0));
                return true;
            }
            if (e.key == Key::character && (e.ch == '+' || e.ch == '='))
            {
                nudge(1.0);
                return true;
            }
            if (e.key == Key::character && (e.ch == 's' || e.ch == 'S'))
            {
                smooth();
                return true;
            }
            if (e.key == Key::character && (e.ch == 'i' || e.ch == 'I'))
            {
                interpolate();
                return true;
            }
            return false;
        }

        void pointerDown(const funkgui::PointerEvent& e) override
        {
            for (int i = 0; i < kMapCount && !narrow_; ++i)
                if (listRow(i).contains({ e.x, e.y }))
                {
                    showMap(i);
                    if (slots_[static_cast<std::size_t>(i)].field >= 0)
                        ctx_.selection.select(ctx_.doc.info(slots_[static_cast<std::size_t>(i)].field).path);
                    else
                        ctx_.selection.select("ecu.maps");
                    return;
                }
            if (fuel_.contains({ e.x, e.y }) && !fuelButton(-1).contains({ e.x, e.y }) && !fuelButton(1).contains({ e.x, e.y })
                && !fuelButton(2).contains({ e.x, e.y }) && !fuelButton(3).contains({ e.x, e.y }))
            {
                ctx_.selection.select("fuel.grade");
                return;
            }
            for (const Hit& h : lampHits())
                if (h.rect.contains({ e.x, e.y }))
                {
                    ctx_.selection.select(h.path);
                    return;
                }
            if (lanes_.contains({ e.x, e.y }))
            {
                const int lane = static_cast<int>((e.y - lanes_.y) / (lanes_.h / 3.0f));
                ctx_.selection.select(lane == 0 ? "fuel" : lane == 1 ? "ecu.knock" : "ecu.maps.spark");
                return;
            }
            Board::pointerDown(e);
        }

        // For tests.
        MapEdit* mapEdit() const { return slot().edit; }
        int shownMap() const noexcept { return shown_; }
        void choose(int i) { showMap(i); }
        int samples() const noexcept { return static_cast<int>(history_.size()); }
        funkgui::Rect bakeRect() const { return bake_->shown() ? bake_->bounds() : funkgui::Rect{}; }
        funkgui::Rect fuelButton(int dir) const
        {
            const Widget* b = dir < 0 ? static_cast<const Widget*>(fuelPrev_) : dir == 1 ? fuelNext_ : dir == 2 ? static_cast<const Widget*>(octane_) : ownOctane_;
            return b->shown() ? b->bounds() : funkgui::Rect{};
        }
        std::string bakeWordsProbe() const { return bakeWords(); }
        std::string fuelText() const
        {
            const FuelWords w = fuelWords();
            return w.name + " | " + w.octane + " | " + (w.mark.empty() ? std::string() : w.mark + " | ") + w.effect;
        }

    protected:
        void step(float dt) override
        {
            if (engineOn())
                since_ += dt;
            while (since_ >= kSampleEvery)
            {
                since_ -= kSampleEvery;
                const Live& l = ctx_.live;
                double flags = l.get(kTel.ecuFlags);
                if (!std::isfinite(flags))
                {
                    const double ef = l.get(kTel.engineFlags);   // the reference's: bit 0 the limiter, bit 1 the fuel cut
                    flags = std::isfinite(ef) ? ((static_cast<int>(ef) & 1) ? kFlagLimiter : 0) | ((static_cast<int>(ef) & 2) ? kFlagFuelCut : 0)
                                              : -1.0;
                }
                // Knocks: the count's rise since the last sample (a reset counts from 0).
                const double count = l.get(kTel.knock);
                const double knocks = !std::isfinite(count) ? count : !std::isfinite(lastCount_) || count < lastCount_ ? 0.0 : count - lastCount_;
                lastCount_ = count;
                // Each cylinder's retard, now.
                // (of the engine that runs: engine.cylinders is a custom one's alone, and 8 in every other build)
                const int n = engine::engineOf(ctx_.doc).chambers;
                cylinders_ = n > 0 ? std::min(n, 16) : 8;
                for (int k = 0; k < 16; ++k)
                    byCylinder_[static_cast<std::size_t>(k)] = l.get(std::string(kTel.knockByCylinder) + "[" + std::to_string(k) + "]");
                history_.push_back({ l.get(kTel.lambdaMeasured), l.get(kTel.lambdaAsked), knocks, l.get(kTel.retard),
                                     l.get(kTel.advance), std::isfinite(flags) ? static_cast<int>(flags) : -1 });
                while (static_cast<double>(history_.size()) > kHistory / kSampleEvery)
                    history_.pop_front();
                ++historyRevision_;
                // The trail: the live cell's place across the table, newest last.
                double lx = 0.0, ly = 0.0;
                const Slot& s = slot();
                if (s.edit != nullptr && livePoint(shown_, lx, ly))
                    trailPts_.push_back({ lx, ly });
                else
                    trailPts_.push_back({ std::nan(""), std::nan("") });
                while (trailPts_.size() > 40)
                    trailPts_.pop_front();
            }
            watchFuel();
            // A bake asked for: in when the Scope's count moves (the map it was asked for, even if another is shown).
            if (const float n = bakeCount(); bakeWanted_ >= 0 && n >= 1.0f && n > bakeSeen_)
            {
                const int shown = shown_;
                shown_ = bakeWanted_;
                copyBake();
                shown_ = shown;
                bakeWanted_ = -1;
            }
            // The slices follow the map and the live point.
            double lx = 0.0, ly = 0.0;
            const bool live = slot().field >= 0 && livePoint(shown_, lx, ly);
            const std::uint64_t key = DrawKey{}.mix(shown_).mix(ctx_.doc.revision()).mix(live).mix(static_cast<float>(lx))
                                          .mix(static_cast<float>(ly)).mix(ctx_.units.revision()).h;
            if (key != slicesKey_)
            {
                slicesKey_ = key;
                updateSlices();
            }
        }

        void layout(const Rect& s) override
        {
            // A narrow stage folds the list of maps into PREV and NEXT on the map's title row, and drops the slices: the
            // table keeps the room its numbers need.
            narrow_ = s.w < 900.0f;
            stage_ = s;
            const float pad = 16.0f, listW = narrow_ ? 0.0f : std::clamp(s.w * 0.16f, 160.0f, 210.0f);
            const float sliceW = narrow_ ? 0.0f : std::clamp(s.w * 0.24f, 230.0f, 340.0f);
            const float traceH = std::clamp(s.h * 0.30f, 180.0f, 300.0f);
            // The fuel's band across the top, when the build has a grade.
            numbersBelow_ = octaneField_ >= 0 && s.w < 900.0f;   // a narrow band: the octane's numbers on a row of their own
            const float fuelH = gradeField_ >= 0 ? kFuelH + (numbersBelow_ ? 18.0f : 0.0f) : 0.0f, top = s.y + pad + (fuelH > 0.0f ? fuelH + 10.0f : 0.0f);
            fuel_ = fuelH > 0.0f ? Rect{ s.x + pad, s.y + pad, s.w - 2.0f * pad, fuelH } : Rect{};
            const float topH = s.y + s.h - 2.0f * pad - traceH - top;
            list_ = narrow_ ? Rect{} : Rect{ s.x + pad, top, listW, topH };
            const float mx = s.x + pad + (narrow_ ? 0.0f : listW + pad);
            mapBox_ = { mx, top, s.x + s.w - pad - (narrow_ ? 0.0f : sliceW + pad) - mx, topH };
            slices_ = { mapBox_.right() + pad, top, sliceW, topH };
            traces_ = { s.x + pad, top + topH + pad, s.w - 2.0f * pad, traceH };
            const bool stepped = fuelH > 0.0f && !compressionLit();
            fuelPrev_->setPlace({ fuel_.x + 52.0f, fuel_.y + 6.0f, kFuelButtonW, 20.0f }, stepped);
            fuelNext_->setPlace({ fuel_.x + 52.0f + kFuelButtonW + kFuelNameW + 12.0f, fuel_.y + 6.0f, kFuelButtonW, 20.0f }, stepped);
            const bool octaneShown = fuelH > 0.0f && octaneField_ >= 0 && !compressionLit();
            octaneX_ = fuelNext_->bounds().right() + 16.0f;
            octane_->setPlace({ octaneX_ + kOctaneLabelW, fuel_.y + 4.0f, 52.0f, 24.0f }, octaneShown);
            ownOctane_->setPlace({ octane_->bounds().right() + 6.0f, fuel_.y + 6.0f, 96.0f, 20.0f }, octaneShown);
            octaneOver_->setPlace(octane_->bounds(), octaneShown);
            prev_->setPlace({ mapBox_.right() - look::kPad - 116.0f, mapBox_.y + 4.0f, 56.0f, 20.0f }, narrow_);
            next_->setPlace({ mapBox_.right() - look::kPad - 56.0f, mapBox_.y + 4.0f, 56.0f, 20.0f }, narrow_);
            fill_->setTitle(narrow_ ? "Fill" : "Fill between corners");
            const float lampW = std::clamp(traces_.w * 0.2f, 130.0f, 190.0f);
            lanes_ = { traces_.x + look::kPad + 100.0f, traces_.y + 30.0f, traces_.w - 2.0f * look::kPad - 100.0f - lampW - 80.0f,
                       traces_.h - 30.0f - 26.0f };
            lamps_ = { traces_.right() - look::kPad - lampW, traces_.y + 30.0f, lampW, traces_.h - 30.0f - 30.0f };
            // The map's tools: the formula switch and bake at the top, the edits under the table.
            const float ix = mapBox_.x + look::kPad, iw = mapBox_.w - 2.0f * look::kPad;
            auto_->setPlace({ ix, mapBox_.y + 30.0f, std::min(230.0f, iw * 0.45f), 24.0f }, true);
            bake_->setPlace({ ix + std::min(230.0f, iw * 0.45f) + 12.0f, mapBox_.y + 30.0f, 70.0f, 24.0f }, true);
            const float ty = mapBox_.bottom() - look::kPad - 24.0f;
            float bx = ix;
            for (Button* b : { down_, up_, smooth_, fill_ })
            {
                const float w = b == fill_ ? (narrow_ ? 56.0f : 150.0f) : b == smooth_ ? 74.0f : 66.0f;
                b->setPlace({ bx, ty, w, 24.0f }, true);
                bx += w + 6.0f;
            }
            tableRect_ = { ix, mapBox_.y + 64.0f, iw, ty - 10.0f - (mapBox_.y + 64.0f) };
            for (int i = 0; i < kMapCount; ++i)
                if (MapEdit* m = slots_[static_cast<std::size_t>(i)].edit)
                    m->setPlace(tableRect_, i == shown_);
            trail_->setPlace(tableRect_, true);
            const float sh = (slices_.h - 10.0f) * 0.5f;
            sliceX_->setPlace({ slices_.x, slices_.y, slices_.w, sh }, true);
            sliceY_->setPlace({ slices_.x, slices_.y + sh + 10.0f, slices_.w, sh }, true);
            showMap(shown_);   // what the map shown has (a formula, a table) decides what is shown
        }

        void drawStage(Canvas& c, const funkgui::Theme& th) const override
        {
            const look::Palette p = look::Palette::of(th);
            drawFuel(c, p);
            drawList(c, p);
            drawMapFrame(c, p);
            drawTraces(c, p);
            drawLamps(c, p);
        }

    private:
        struct Slot
        {
            int field = -1, autoField = -1;
            std::unique_ptr<DocMap> source;
            MapEdit* edit = nullptr;
        };
        struct Hit
        {
            Rect rect;
            std::string path;
        };
        struct Pt
        {
            double x, y;
        };

        const Slot& slot() const { return slots_[static_cast<std::size_t>(shown_)]; }
        bool engineOn() const
        {
            const double st = ctx_.live.get(kTel.state);
            return !std::isfinite(st) || st >= 0.5;
        }
        bool isAuto(int i) const
        {
            const int f = slots_[static_cast<std::size_t>(i)].autoField;
            return f >= 0 && ctx_.doc.get(f) >= 0.5;
        }
        // The switch off and still no table (no axes: never baked): the ECU reads the formula all the same
        // (sim/ecu/maps.fm:131-136); the page says so rather than "table" (the lead's question, 10 Dec)
        bool noTable(int i) const
        {
            const Slot& s = slots_[static_cast<std::size_t>(i)];
            return s.field >= 0 && !isAuto(i) && !tune::mapTableRead(ctx_.doc, s.field, s.autoField);
        }

        // The engine's operating point on map i's axes (false: none: stopped, or a value absent).
        bool livePoint(int i, double& x, double& y) const
        {
            const Live& l = ctx_.live;
            const double st = l.get(kTel.state);
            if (std::isfinite(st) && st < 0.5)
                return false;
            x = l.get(kTel.speed);
            const Slot& s = slots_[static_cast<std::size_t>(i)];
            const Quantity yq = s.field >= 0 ? ctx_.doc.info(s.field).axes[1] : Quantity::none;
            switch (kMaps[i].y)
            {
                case LiveY::gear: y = l.get(kTel.gear); break;
                case LiveY::pedal:
                    y = l.get(kTel.pedal);
                    if (!std::isfinite(y) && ctx_.app.controls)
                        y = ctx_.app.controls().throttle;
                    break;
                case LiveY::load:
                {
                    const double m = l.get(kTel.manifold), ld = l.get(kTel.load);
                    y = yq == Quantity::pressure ? m : std::isfinite(ld) ? ld : m / kAmbient;
                    break;
                }
            }
            return std::isfinite(x) && std::isfinite(y);
        }

        void showMap(int i)
        {
            shown_ = std::clamp(i, 0, kMapCount - 1);
            for (int k = 0; k < kMapCount; ++k)
                if (MapEdit* m = slots_[static_cast<std::size_t>(k)].edit)
                    m->setPlace(tableRect_, k == shown_ && !tableRect_.isEmpty());
            const Slot& s = slot();
            auto_->setPlace(auto_->bounds(), s.autoField >= 0);
            auto_->setTitle(shown_ == kKnockLimit ? "Not baked (no table)" : "Formula (auto)");
            bake_->setPlace(bake_->bounds(), s.autoField >= 0 && shown_ != kKnockLimit);   // card C bakes the knock limit
            for (Button* b : { down_, up_, smooth_, fill_ })
                b->setPlace(b->bounds(), s.field >= 0);
            sliceX_->setPlace(sliceX_->bounds(), s.field >= 0 && !narrow_);
            sliceY_->setPlace(sliceY_->bounds(), s.field >= 0 && !narrow_);
            trailPts_.clear();
            message_.clear();
            updateSlices();
            bump();
        }

        // ---- edits: each one gesture of the document, one step of undo -----------------------------------------------
        bool blockOf(int& c0, int& r0, int& c1, int& r1) const
        {
            const Slot& s = slot();
            return s.edit != nullptr && s.edit->block(c0, r0, c1, r1);
        }
        void write(const Map16& m, std::string what)
        {
            const Slot& s = slot();
            ctx_.doc.beginGesture();
            ctx_.doc.setMap(s.field, m);
            ctx_.doc.endGesture();
            message_ = std::move(what);
        }
        void nudge(double times)
        {
            int c0 = 0, r0 = 0, c1 = 0, r1 = 0;
            if (!blockOf(c0, r0, c1, r1))
                return;
            const Slot& s = slot();
            const FieldInfo& info = ctx_.doc.info(s.field);
            Map16 m = ctx_.doc.map(s.field);
            const double d = kMaps[shown_].step * times;
            for (int j = r0; j <= r1; ++j)
                for (int i = c0; i <= c1; ++i)
                {
                    double& z = m.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)];
                    z = std::clamp(z + d, info.min, info.max);
                }
            const Quantity q = zQuantity(info);
            write(m, std::string(d > 0 ? "Raised " : "Lowered ") + cellsWords(c0, r0, c1, r1) + " by " +
                         ctx_.units.format(q, std::fabs(d), kMaps[shown_].step < 0.1 ? 2 : 1));
        }
        void smooth()
        {
            int c0 = 0, r0 = 0, c1 = 0, r1 = 0;
            if (!blockOf(c0, r0, c1, r1))
                return;
            const Slot& s = slot();
            if (c0 == c1 && r0 == r1)   // one cell: smooth the whole map
            {
                c0 = r0 = 0;
                const Map16 now = ctx_.doc.map(s.field);
                c1 = now.nx - 1;
                r1 = now.ny - 1;
            }
            const Map16 a = ctx_.doc.map(s.field);
            Map16 m = a;
            // Each cell halfway to the mean of its neighbours (up, down, left, right, inside the map).
            for (int j = r0; j <= r1; ++j)
                for (int i = c0; i <= c1; ++i)
                {
                    double sum = 0.0;
                    int n = 0;
                    const int dx[] = { -1, 1, 0, 0 }, dy[] = { 0, 0, -1, 1 };
                    for (int k = 0; k < 4; ++k)
                    {
                        const int x = i + dx[k], y = j + dy[k];
                        if (x >= 0 && y >= 0 && x < a.nx && y < a.ny)
                        {
                            sum += a.z[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
                            ++n;
                        }
                    }
                    if (n > 0)
                        m.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)] =
                            0.5 * a.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)] + 0.5 * sum / n;
                }
            write(m, "Smoothed " + cellsWords(c0, r0, c1, r1));
        }
        void interpolate()
        {
            int c0 = 0, r0 = 0, c1 = 0, r1 = 0;
            if (!blockOf(c0, r0, c1, r1) || (c0 == c1 && r0 == r1))
            {
                message_ = "Choose a block (Shift and a click) to fill between its corners.";
                return;
            }
            Map16 m = ctx_.doc.map(slot().field);
            const auto z = [&m](int i, int j) { return m.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)]; };
            const double a = z(c0, r0), b = z(c1, r0), cc = z(c0, r1), d = z(c1, r1);
            Map16 out = m;
            for (int j = r0; j <= r1; ++j)
                for (int i = c0; i <= c1; ++i)
                {
                    // Bilinear in the axes' own values, so uneven breakpoints are filled as the ECU reads between them.
                    const double tx = c1 > c0 ? (m.x[static_cast<std::size_t>(i)] - m.x[static_cast<std::size_t>(c0)]) /
                                                    (m.x[static_cast<std::size_t>(c1)] - m.x[static_cast<std::size_t>(c0)])
                                              : 0.0;
                    const double ty = r1 > r0 ? (m.y[static_cast<std::size_t>(j)] - m.y[static_cast<std::size_t>(r0)]) /
                                                    (m.y[static_cast<std::size_t>(r1)] - m.y[static_cast<std::size_t>(r0)])
                                              : 0.0;
                    out.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)] =
                        (a * (1.0 - tx) + b * tx) * (1.0 - ty) + (cc * (1.0 - tx) + d * tx) * ty;
                }
            write(out, "Filled " + cellsWords(c0, r0, c1, r1) + " between its corners");
        }
        static std::string cellsWords(int c0, int r0, int c1, int r1)
        {
            const int n = (c1 - c0 + 1) * (r1 - r0 + 1);
            return n == 1 ? std::string("1 cell") : std::to_string(n) + " cells";
        }
        // Bake: the formula's values at the breakpoints, as the simulator baked them (scope.fm's baked arrays), into
        // the table, and the switch to the table. Without a bake in the Scope it says what is missing.
        // BAKE: ask the simulator for a bake (FrameServices::bakeMaps, ctl.bakeMaps) and copy it in when its count
        // moves; with no way to ask, copy the newest bake there is.
        float bakeCount() const
        {
            const int h = ctx_.scope.find("bakeCount");
            float n = -1.0f;
            if (h < 0 || ctx_.scope.read(h, &n, 1) < 1)
                return -1.0f;
            return n;
        }
        void bake()
        {
            if (ctx_.services != nullptr && ctx_.services->bakeMaps)
            {
                bakeSeen_ = bakeCount();
                bakeWanted_ = shown_;
                ctx_.services->bakeMaps();
                message_ = "Baking: the formula's values come into the table in a moment.";
                return;
            }
            copyBake();
        }
        void copyBake()
        {
            ScopeSource& sc = ctx_.scope;
            const int hCount = sc.find("bakeCount"), hNx = sc.find("bakedNx"), hNy = sc.find("bakedNy");
            const int hX = sc.find("bakedX"), hY = sc.find("bakedY"), hZ = sc.find("baked");
            // The ECU's order of maps (sim/ecu/maps.fm's MAP_*) is kMaps' first seven.
            if (shown_ >= 7 || hCount < 0 || hNx < 0 || hNy < 0 || hX < 0 || hY < 0 || hZ < 0)
            {
                message_ = "Bake needs the simulator's baked maps, which this program does not give yet.";
                return;
            }
            float count = 0.0f;
            std::vector<float> nx(7), ny(7), xs(7 * 16), ys(7 * 16), zs(7 * 256);
            if (sc.read(hCount, &count, 1) < 1 || count < 1.0f || sc.read(hNx, nx.data(), 7) < 7 || sc.read(hNy, ny.data(), 7) < 7 ||
                sc.read(hX, xs.data(), 7 * 16) < 7 * 16 || sc.read(hY, ys.data(), 7 * 16) < 7 * 16 ||
                sc.read(hZ, zs.data(), 7 * 256) < 7 * 256)
            {
                message_ = "No bake has come in yet.";
                return;
            }
            const std::size_t k = static_cast<std::size_t>(shown_);
            Map16 m;
            m.nx = std::clamp(static_cast<int>(nx[k]), 1, 16);
            m.ny = std::clamp(static_cast<int>(ny[k]), 1, 16);
            for (int i = 0; i < 16; ++i)
            {
                m.x[static_cast<std::size_t>(i)] = xs[k * 16 + static_cast<std::size_t>(i)];
                m.y[static_cast<std::size_t>(i)] = ys[k * 16 + static_cast<std::size_t>(i)];
            }
            for (int i = 0; i < m.nx; ++i)   // z[i * 16 + j] at x[i], y[j]: the table's rows are y
                for (int j = 0; j < m.ny; ++j)
                    m.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)] = zs[k * 256 + static_cast<std::size_t>(i * 16 + j)];
            const Slot& s = slot();
            ctx_.doc.beginGesture();
            ctx_.doc.setMap(s.field, m);
            ctx_.doc.set(s.autoField, 0.0);
            ctx_.doc.endGesture();
            message_ = "Baked: the formula's values are now the table, and the table is in use.";
        }

        // ---- slices ------------------------------------------------------------------------------------------------
        void updateSlices()
        {
            const Slot& s = slot();
            if (s.field < 0)
                return;
            const FieldInfo& info = ctx_.doc.info(s.field);
            const Map16 m = ctx_.doc.map(s.field);
            if (m.nx < 1 || m.ny < 1)
                return;
            double lx = 0.0, ly = 0.0;
            const bool live = livePoint(shown_, lx, ly);
            if (!live)
            {
                lx = m.x[static_cast<std::size_t>(m.nx / 2)];
                ly = m.y[static_cast<std::size_t>(m.ny / 2)];
            }
            const Units& u = ctx_.units;
            const Quantity zq = zQuantity(info);
            const auto place = [](const std::array<double, kTableMax>& a, int n, double v, int& i0, double& t) {
                i0 = 0;
                t = 0.0;
                if (n <= 1 || v <= a[0])
                    return;
                for (int i = 1; i < n; ++i)
                    if (v <= a[static_cast<std::size_t>(i)])
                    {
                        i0 = i - 1;
                        t = (v - a[static_cast<std::size_t>(i - 1)]) / (a[static_cast<std::size_t>(i)] - a[static_cast<std::size_t>(i - 1)]);
                        return;
                    }
                i0 = n - 2;
                t = 1.0;
            };
            int jy = 0, ix = 0;
            double ty = 0.0, tx = 0.0;
            place(m.y, m.ny, ly, jy, ty);
            place(m.x, m.nx, lx, ix, tx);
            const auto zAt = [&m](int i, int j) { return m.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)]; };
            const auto rowAt = [&](int i) { return m.ny > 1 ? zAt(i, jy) * (1.0 - ty) + zAt(i, jy + 1) * ty : zAt(i, 0); };
            const auto colAt = [&](int j) { return m.nx > 1 ? zAt(ix, j) * (1.0 - tx) + zAt(ix + 1, j) * tx : zAt(0, j); };
            const auto fill = [&](Plot& pl, Quantity aq, const std::array<double, kTableMax>& axis, int n, double at, bool alongX,
                                  const std::string& title) {
                double lo = 1e30, hi = -1e30;
                PlotSeries line;
                line.name = "map";
                line.points = true;
                line.width = 1.75f;
                for (int i = 0; i < n; ++i)
                {
                    const double z = u.toUser(zq, alongX ? rowAt(i) : colAt(i));
                    line.x.push_back(u.toUser(aq, axis[static_cast<std::size_t>(i)]));
                    line.y.push_back(z);
                    lo = std::min(lo, z);
                    hi = std::max(hi, z);
                }
                PlotSeries here;
                here.name = "now";
                here.points = true;
                here.width = 0.0f;
                if (live)
                {
                    here.x = { u.toUser(aq, at) };
                    here.y = { chart::at(line.x, line.y, u.toUser(aq, at)) };
                }
                const double span = std::max(hi - lo, std::fabs(hi) * 0.05 + 1e-6);
                pl.setTitle(title);
                PlotAxis& ax = pl.xAxis();
                ax.lo = line.x.front();
                ax.hi = n > 1 ? line.x.back() : line.x.front() + 1.0;
                ax.label = aq == Quantity::none ? std::string() : upper(u.unit(aq).name);
                ax.format = {};
                PlotAxis& ay = pl.yAxis();
                ay.lo = lo - span * 0.15;
                ay.hi = hi + span * 0.15;
                ay.label = upper(quantityUnit(info, u));
                ay.format = {};
                pl.series() = { line, here };
                pl.resetView();
                pl.touched();
            };
            const std::string atY = !live ? "THROUGH THE MIDDLE"
                                  : info.axes[1] == Quantity::ratio || info.axes[1] == Quantity::none
                                      ? "AT LOAD " + look::num(ly, "%.2f") : "AT " + u.format(info.axes[1], ly, -1);
            const std::string atX = live ? "AT " + u.format(info.axes[0], lx, 0) : "THROUGH THE MIDDLE";
            fill(*sliceX_, info.axes[0], m.x, m.nx, lx, true, "Along speed, " + atY);
            fill(*sliceY_, info.axes[1], m.y, m.ny, ly, false, "Along load, " + atX);
        }

        // ---- the fuel ----------------------------------------------------------------------------------------------
        static constexpr float kFuelH = 56.0f, kFuelNameW = 128.0f, kFuelButtonW = 84.0f, kOctaneLabelW = 56.0f;

        // The stated octane (AKI; 0: the grade's own, and none for a fuel lit by compression).
        double octane() const
        {
            if (octaneField_ < 0 || compressionLit())
                return 0.0;
            const double v = ctx_.doc.get(octaneField_);
            return std::isfinite(v) && v > 0.0 ? v : 0.0;
        }
        double gradeAki() const { return gradeField_ >= 0 ? fuelTable_.aki(grade()) : std::nan(""); }
        static std::string octaneNumber(double v)
        {
            return chart::fixed(v, std::fabs(v - std::round(v)) < 0.05 ? 0 : 1);
        }
        std::string octaneText() const { return octane() > 0.0 ? octaneNumber(octane()) : std::string(); }
        // A grade and a stated number as words: "Premium (91)", "Premium (91) at 95".
        std::string fuelLabel(int g, double aki) const
        {
            return gradeName(g) + (aki > 0.0 ? " at " + octaneNumber(aki) : std::string());
        }
        void setOctane(double v)
        {
            if (octaneField_ < 0)
                return;
            ctx_.doc.beginGesture();
            ctx_.doc.set(octaneField_, v);
            ctx_.doc.endGesture();
        }
        // Typed: a number in the field's range (0 or empty: the grade's own); anything else refused (the field stays open).
        bool typeOctane(const std::string& typed)
        {
            std::size_t a = typed.find_first_not_of(" \t"), b = typed.find_last_not_of(" \t");
            const std::string t = a == std::string::npos ? std::string() : typed.substr(a, b - a + 1);
            if (t.empty())
            {
                setOctane(0.0);
                return true;
            }
            char* end = nullptr;
            const double v = std::strtod(t.c_str(), &end);
            const FieldInfo& f = ctx_.doc.info(octaneField_);
            if (end != t.c_str() + t.size() || !std::isfinite(v) || v < f.min || v > f.max)
                return false;
            setOctane(v);
            return true;
        }
        // While the number is the grade's own: the grade's AKI in the field, dim, with words; nothing while typing.
        void drawOctaneOver(Canvas& c, const funkgui::Theme& th) const
        {
            if (!octane_->shown() || octane_->editing() || octane() > 0.0)
                return;
            const look::Palette p = look::Palette::of(th);
            const Rect r = octane_->bounds();
            const double own = gradeAki();
            c.text(std::isfinite(own) ? octaneNumber(own).c_str() : "-", r.x + 7.0f, r.centreY() - 6.0f, look::kBody, p.dim);
        }

        int grade() const { return gradeField_ >= 0 ? static_cast<int>(std::lround(ctx_.doc.get(gradeField_))) : -1; }
        std::string gradeName(int g) const
        {
            const FieldInfo& f = ctx_.doc.info(gradeField_);
            return g >= 0 && g < static_cast<int>(f.choices.size()) ? f.choices[static_cast<std::size_t>(g)] : std::string("-");
        }
        // Lit by compression (the table's word; unread, the choice's name).
        bool compressionLit(int g) const
        {
            if (fuelTable_.has(g))
                return fuelTable_.rows[static_cast<std::size_t>(g)].compression;
            return gradeName(g).rfind("Diesel", 0) == 0;
        }
        bool compressionLit() const { return gradeField_ >= 0 && compressionLit(grade()); }
        bool untested(int g) const
        {
            return fuelTable_.has(g) ? fuelTable_.rows[static_cast<std::size_t>(g)].untested
                                     : gradeName(g).find("untested") != std::string::npos;
        }
        bool referenceBurn() const { return modelField_ >= 0 && ctx_.doc.get(modelField_) < 0.5; }

        // The next spark-lit grade up or down (none past the ends): one gesture of the document.
        void stepGrade(int dir)
        {
            if (gradeField_ < 0 || compressionLit())
                return;
            // In the order of their octane (the table's AKI), the index where the table has none (after those it has).
            const FieldInfo& f = ctx_.doc.info(gradeField_);
            std::vector<std::pair<double, int>> order;
            for (int g = static_cast<int>(f.min); g <= static_cast<int>(f.max); ++g)
                if (!compressionLit(g))
                {
                    const double a = fuelTable_.aki(g);
                    order.push_back({ std::isfinite(a) ? a : 1000.0 + g, g });
                }
            std::stable_sort(order.begin(), order.end());
            const int now = grade();
            for (std::size_t i = 0; i < order.size(); ++i)
                if (order[i].second == now)
                {
                    const long j = static_cast<long>(i) + dir;
                    if (j < 0 || j >= static_cast<long>(order.size()))
                        return;
                    ctx_.doc.beginGesture();
                    ctx_.doc.set(gradeField_, static_cast<double>(order[static_cast<std::size_t>(j)].second));
                    ctx_.doc.endGesture();
                    return;
                }
        }

        // Once a frame: the table read when the host serves the simulator's source; a change of grade (here, in the
        // inspector, an undo) remembered with the knock-limit table as it was, and that table shown, where the change
        // lands (its bake, its cells).
        void watchFuel()
        {
            if (!fuelRead_ && ctx_.services != nullptr && ctx_.services->simSource)
            {
                fuelRead_ = true;
                fuelTable_ = fuel::parse(ctx_.services->simSource("combustion/fuels.fm"), ctx_.services->simSource("combustion/knock.fm"));
                layout(stage_);
            }
            const int g = grade();
            const double o = octane();
            if (g == gradeSeen_ && o == octaneSeen_)
                return;
            const Slot& k = slots_[static_cast<std::size_t>(kKnockLimit)];
            if (gradeSeen_ >= 0 && g >= 0)
            {
                gradeFrom_ = gradeSeen_;
                octaneFrom_ = octaneSeen_;
                knockFrom_ = k.field >= 0 ? ctx_.doc.map(k.field) : Map16{};
                knockFromBaked_ = k.field >= 0 && k.autoField >= 0 && ctx_.doc.get(k.autoField) < 0.5;
                // (the knock-limit table is the Maps ECU's alone, sim/combustion/combustion.fm under e1: under the
                // reference ECU there is no table for the change to land in)
                if (k.field >= 0 && !compressionLit(g) && ecuModel() != 0)
                    showMap(kKnockLimit);
            }
            gradeSeen_ = g;
            octaneSeen_ = o;
            layout(stage_);
        }

        // A Map16 read bilinearly at (x, y), the edges held outside its grid (as the simulator reads it).
        static double mapAt(const Map16& m, double x, double y)
        {
            if (m.nx < 1 || m.ny < 1)
                return 0.0;
            const auto index = [](const auto& axis, int n, double v, int& i0, double& t) {
                i0 = 0;
                t = 0.0;
                if (n < 2 || v <= axis[0])
                    return;
                if (v >= axis[static_cast<std::size_t>(n - 1)])
                {
                    i0 = n - 2;
                    t = 1.0;
                    return;
                }
                while (i0 < n - 2 && v > axis[static_cast<std::size_t>(i0 + 1)])
                    ++i0;
                const double a = axis[static_cast<std::size_t>(i0)], b = axis[static_cast<std::size_t>(i0 + 1)];
                t = b > a ? (v - a) / (b - a) : 0.0;
            };
            int i = 0, j = 0;
            double tx = 0.0, ty = 0.0;
            index(m.x, m.nx, x, i, tx);
            index(m.y, m.ny, y, j, ty);
            const auto z = [&m](int jj, int ii) {
                return m.z[static_cast<std::size_t>(std::min(jj, m.ny - 1))][static_cast<std::size_t>(std::min(ii, m.nx - 1))];
            };
            const double lo = z(j, i) + (z(j, i + 1) - z(j, i)) * tx, hi = z(j + 1, i) + (z(j + 1, i + 1) - z(j + 1, i)) * tx;
            return lo + (hi - lo) * ty;
        }
        static bool sameMap(const Map16& a, const Map16& b)
        {
            if (a.nx != b.nx || a.ny != b.ny)
                return false;
            for (int i = 0; i < a.nx; ++i)
                if (a.x[static_cast<std::size_t>(i)] != b.x[static_cast<std::size_t>(i)])
                    return false;
            for (int j = 0; j < a.ny; ++j)
            {
                if (a.y[static_cast<std::size_t>(j)] != b.y[static_cast<std::size_t>(j)])
                    return false;
                for (int i = 0; i < a.nx; ++i)
                    if (a.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)] != b.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)])
                        return false;
            }
            return true;
        }

        struct FuelWords
        {
            std::string name, octane, mark, effect;
            bool warn = false;   // untested: the name in amber (and its word)
            bool own = true;     // the octane is the grade's own (its numbers in a quieter weight)
        };
        // The band's words: the grade's name; its octane numbers from the simulator's table (a dash where the table has
        // none); and one line of what it changes: after a change of grade, the bake's state and then what the
        // re-baked knock limit gives in degrees off boost and on it; else what the knock model's delay says.
        FuelWords fuelWords() const
        {
            FuelWords w;
            if (gradeField_ < 0)
                return w;
            const int g = grade();
            w.name = gradeName(g);
            w.warn = untested(g);
            const auto num = [](double v) { return std::isfinite(v) ? chart::fixed(v, std::fabs(v - std::round(v)) < 0.05 ? 0 : 1) : std::string("-"); };
            const fuel::Table& t = fuelTable_;
            if (compressionLit(g))
                w.octane = "No octane: lit by compression";
            else
            {
                // A stated number: its RON and MON as the simulator derives them (fuels.fm fuelOctaneAt); past the knock
                // law's fit, said in words.
                const double aki = octane();
                w.own = !(aki > 0.0);
                w.octane = "AKI " + num(w.own ? t.aki(g) : aki) + "   RON " + num(t.ronAt(g, aki)) + "   MON " + num(t.monAt(g, aki));
                if (t.has(g) && std::isfinite(t.indexAt(g, aki)) && std::fabs(t.indexAt(g, aki) - t.ronAt(g, aki)) > 0.05)
                    w.octane += "   knock model reads " + num(t.indexAt(g, aki));
                if (t.extrapolated(g, aki))
                    w.mark = "EXTRAPOLATED: the knock fit is RON " + num(t.fitLo) + " to " + num(t.fitHi);
            }
            const std::string untestedWords = w.warn ? " Untested: nothing has run this fuel through an engine." : "";
            if (referenceBurn())
            {
                w.effect = "The reference burn does not read the grade: set Combustion model to Fuels for it to count.";
                return w;
            }
            if (compressionLit(g))
            {
                w.effect = "A diesel's knock is its premixed burn, not octane: no knock-limit table to bake for it.";
                return w;
            }
            if (!t.has(g))
            {
                w.effect = "The simulator's fuel table was not read: no octane shown." + untestedWords;
                return w;
            }
            // After a change under the reference ECU: no knock-limit table is read (combustion.fm reads it under the Maps
            // ECU alone): the octane moves the knock model itself, and the line says so in place of a bake.
            if (ecuModel() == 0 && gradeFrom_ >= 0)
            {
                w.effect = fuelLabel(gradeFrom_, octaneFrom_) + " to " + fuelLabel(g, octane()) + ": "
                           + "the reference ECU reads no knock-limit table; the octane moves the knock itself. Set the ECU model "
                             "to Maps for the table." + untestedWords;
                return w;
            }
            // After a change: the bake as the host says it, then the table it baked against the one before.
            const Slot& k = slots_[static_cast<std::size_t>(kKnockLimit)];
            const std::string state = ctx_.services != nullptr && ctx_.services->sparkMap ? ctx_.services->sparkMap() : std::string();
            if (gradeFrom_ >= 0 && k.field >= 0)
            {
                const std::string from = fuelLabel(gradeFrom_, octaneFrom_) + " to " + fuelLabel(g, octane()) + ": ";
                const Map16 now = ctx_.doc.map(k.field);
                const bool baked = k.autoField >= 0 && ctx_.doc.get(k.autoField) < 0.5;
                const bool done = baked && !sameMap(now, knockFrom_) && (state.empty() || state.rfind("baked", 0) == 0 || state == "calibration checked");
                if (!done)
                {
                    // the bake in the frame's words (BakeStatus.h; U1 for U4, 27 Nov), else the host's own ("no table")
                    const std::string said = bakeState(bakeStatusOf(ctx_.services));
                    w.effect = from + "the knock-limit table re-bakes ("
                               + (!said.empty() ? said : state.empty() ? std::string("-") : state) + ")." + untestedWords;
                    return w;
                }
                double sum[2] = { 0.0, 0.0 };
                int n[2] = { 0, 0 };
                for (int j = 0; j < now.ny; ++j)
                    for (int i = 0; i < now.nx; ++i)
                    {
                        const double x = now.x[static_cast<std::size_t>(i)], y = now.y[static_cast<std::size_t>(j)];
                        const double was = knockFromBaked_ ? std::max(0.0, mapAt(knockFrom_, x, y)) : 0.0;
                        const int b = y > 1.0 ? 1 : 0;
                        sum[b] += std::max(0.0, now.z[static_cast<std::size_t>(j)][static_cast<std::size_t>(i)]) - was;
                        ++n[b];
                    }
                const auto part = [&](int b, const char* where) {
                    if (n[b] == 0)
                        return std::string(where) + " -";
                    const double d = sum[b] / n[b];
                    if (!knockFromBaked_)
                        return chart::fixed(d, 1) + " deg off the best spark " + where;
                    return std::fabs(d) < 0.05 ? std::string("no change ") + where
                                               : chart::fixed(std::fabs(d), 1) + (d < 0.0 ? " deg more advance " : " deg less advance ") + where;
                };
                w.effect = from + part(0, "off boost") + ", " + part(1, "on boost") + " (knock limit, mean of its cells)." + untestedWords;
                return w;
            }
            // Before any change: what the knock model's delay says against the lowest grade.
            const double ratio = t.delayRatioAt(g, octane(), 0);
            if ((g == 0 && !(octane() > 0.0)) || !std::isfinite(ratio))
                w.effect = "Its octane sets how much advance and boost fit before knock; a change re-bakes the knock-limit table." + untestedWords;
            else
                w.effect = "Against " + gradeName(0) + ", the end gas waits " + chart::fixed(ratio, 2) +
                           " times as long before it lights: more advance and boost before knock." + untestedWords;
            return w;
        }

        void drawFuel(Canvas& c, const look::Palette& p) const
        {
            if (fuel_.isEmpty())
                return;
            const bool sel = ctx_.selection.is("fuel.grade") || ctx_.selection.is("fuel");
            c.rrect(fuel_.x, fuel_.y, fuel_.w, fuel_.h, 6.0f, p.panel, sel ? 1.5f : 1.0f, sel ? p.selected : p.edge);
            const FuelWords w = fuelWords();
            c.text("FUEL", fuel_.x + look::kPad, fuel_.y + 11.0f, look::kCaps, sel ? p.selected : p.label);
            const bool stepped = fuelPrev_->shown();
            const float nx = stepped ? fuelPrev_->bounds().right() + 6.0f : fuel_.x + 52.0f;
            c.text(w.name.c_str(), nx + (stepped ? kFuelNameW * 0.5f : 0.0f), fuel_.y + 9.0f, look::kBody, w.warn ? p.warning : p.value,
                   stepped ? funkgui::Align::centre : funkgui::Align::left);
            // The octane: its label before the field (the field, its button and the dim own number are widgets).
            const bool typed = octane_->shown();
            if (typed)
                c.text(upper(ctx_.doc.info(octaneField_).label).c_str(), octaneX_, fuel_.y + 11.0f, look::kCaps, p.label);
            // Its numbers: after the controls, or on a row of their own in a narrow band; the grade's own quieter.
            const float ox = typed ? (numbersBelow_ ? fuel_.x + look::kPad : ownOctane_->bounds().right() + 16.0f)
                           : stepped ? fuelNext_->bounds().right() + 16.0f
                                     : nx + std::max(kFuelNameW, c.textWidth(w.name.c_str(), look::kBody)) + 16.0f;
            const float oy = typed && numbersBelow_ ? fuel_.y + 30.0f : fuel_.y + 9.0f;
            c.text(w.octane.c_str(), ox, oy, look::kBody, w.octane.rfind("AKI -", 0) == 0 ? p.dim : w.own ? p.label : p.value);
            // The mark past the knock law's fit after them (amber, and in words); then the line of what it changes.
            if (!w.mark.empty())
                c.text(w.mark.c_str(), ox + c.textWidth(w.octane.c_str(), look::kBody) + 16.0f, oy, look::kBody, p.warning);
            const float ey = fuel_.y + 30.0f + (typed && numbersBelow_ ? 18.0f : 0.0f);
            chart::wrap(c, w.effect, fuel_.x + look::kPad, ey, fuel_.w - 2.0f * look::kPad, look::kBody, p.label, 12.0f, 2);
        }

        // ---- drawing -----------------------------------------------------------------------------------------------
        // The list: the maps the build has, a row each; then one line for those it has not (not rows of their own).
        int listSlot(int i) const
        {
            if (slots_[static_cast<std::size_t>(i)].field < 0)
                return -1;
            int k = 0;
            for (int j = 0; j < i; ++j)
                k += slots_[static_cast<std::size_t>(j)].field >= 0 ? 1 : 0;
            return k;
        }
        Rect listRow(int i) const
        {
            const int k = listSlot(i);
            return k < 0 ? Rect{} : Rect{ list_.x + 6.0f, list_.y + 30.0f + 40.0f * static_cast<float>(k), list_.w - 12.0f, 36.0f };
        }

        void drawList(Canvas& c, const look::Palette& p) const
        {
            if (narrow_)
                return;
            look::region(c, p, list_, "MAPS", ctx_.selection.is("ecu.maps"));
            int absent = 0, present = 0;
            for (int i = 0; i < kMapCount; ++i)
                (slots_[static_cast<std::size_t>(i)].field >= 0 ? present : absent) += 1;
            // The feet, at the list's foot, and the rows stop above them (U4's finding, 10 Dec: on a short list they
            // overlapped the last rows): under the reference ECU the maps it does not read; the maps not in this build.
            // A map row's own state says when its map is one of them.
            const tune::RowsState rs = tune::rowsState(ctx_.doc);
            bool unreadShown = false;
            for (int i = 0; i < kMapCount; ++i)
                if (const Slot& s = slots_[static_cast<std::size_t>(i)]; s.field >= 0 && !tune::ecuRowRead(rs, ctx_.doc.info(s.field).path))
                    unreadShown = true;
            float foot = list_.bottom() - 4.0f;
            const float unreadY = unreadShown ? foot - 43.0f : foot;
            foot = unreadY;
            const float absentY = absent > 0 ? foot - 30.0f : foot;
            foot = absentY;
            for (int i = 0; i < kMapCount; ++i)
            {
                const Rect r = listRow(i);
                if (r.isEmpty() || r.bottom() > foot)
                    continue;
                const Slot& s = slots_[static_cast<std::size_t>(i)];
                const bool sel = i == shown_, there = s.field >= 0;
                const bool read = !there || tune::ecuRowRead(rs, ctx_.doc.info(s.field).path);
                if (sel)
                    c.rrect(r.x, r.y, r.w, r.h, 5.0f, p.over(p.selected, 0.12f), 1.5f, p.selected);
                c.text(kMaps[i].name, r.x + 8.0f, r.y + 5.0f, look::kBody, there ? p.value : p.dim);
                const char* state = !there ? "not in this build" : !read ? "not read (reference ECU)" : s.autoField < 0 ? "table"
                                  : i == kKnockLimit ? (isAuto(i) || noTable(i) ? "not baked" : "baked table")
                                  : isAuto(i) ? "formula (auto)" : noTable(i) ? "formula: no table yet" : "table";
                c.text(state, r.x + 8.0f, r.y + 21.0f, look::kUnit, !read ? p.warning : there && (isAuto(i) || noTable(i)) ? p.selected : p.label);
            }
            if (absent > 0)
            {
                const std::string w = std::to_string(absent) + (absent == 1 ? " more map" : " more maps") + " not in this build";
                chart::wrap(c, w, list_.x + 14.0f, absentY + 4.0f, list_.w - 28.0f, look::kUnit, p.dim, 13.0f, 2);
            }
            // under the reference ECU the maps are not the engine's (the lead's ruling, 10 Dec: one line, the editor kept)
            if (unreadShown)
                chart::wrap(c, "NOT READ BY THE REFERENCE ECU: SET THE ECU MODEL TO MAPS", list_.x + 14.0f, unreadY + 4.0f,
                            list_.w - 28.0f, look::kUnit, p.warning, 13.0f, 3);
        }

        void drawMapFrame(Canvas& c, const look::Palette& p) const
        {
            const Slot& s = slot();
            const bool sel = s.field >= 0 && ctx_.selection.is(ctx_.doc.info(s.field).path);
            // (narrow: no map list to carry the reference ECU's line, so the title does)
            // (the shown map's own path: Wastegate duty, boost.duty, is read under either ECU; U4's finding, 10 Dec)
            const tune::RowsState rs = tune::rowsState(ctx_.doc);
            const std::string unread = narrow_ && s.field >= 0 && !tune::ecuRowRead(rs, ctx_.doc.info(s.field).path)
                                           ? "   NOT READ BY THE REFERENCE ECU" : "";
            look::region(c, p, mapBox_, upper(kMaps[shown_].name) + (narrow_ ? "   " + std::to_string(shown_ + 1) + " OF " +
                                                                             std::to_string(kMapCount) : std::string()) + unread, sel);
            if (s.field < 0)
            {
                look::placeholder(c, p, mapBox_, upper(kMaps[shown_].name),
                                  std::string("This build has no ") + kMaps[shown_].paths[0] +
                                      " yet. It appears here when the ECU's maps are in the Spec.");
                return;
            }
            // At the top: the formula's switch and bake (drawn as widgets), or the words that the map has no formula;
            // at the right, the words of the last edit, or how to edit.
            float left = mapBox_.x + look::kPad;
            if (s.autoField < 0)
            {
                const char* none = "No formula: this map is always its table.";
                c.text(none, left, mapBox_.y + 36.0f, look::kBody, p.label);
                left += c.textWidth(none, look::kBody) + 16.0f;
            }
            else
                left = (bake_->shown() ? bake_->bounds().right() : auto_->bounds().right()) + 16.0f;
            const std::string words = !message_.empty() ? message_
                                    : !bakeWords().empty() ? bakeWords()
                                    : "Shift-click a block; Page Up, Page Down nudge it.";
            // Whole, at the top right; else under the table after the tools; else (a hint) not at all.
            const float right = mapBox_.right() - look::kPad, ww = c.textWidth(words.c_str(), look::kBody);
            const Col ink = message_.empty() && bakeWords().empty() ? p.dim : p.text;   // a hint dim; a state or an edit, text
            if (ww <= right - left)
                c.text(words.c_str(), right, mapBox_.y + 36.0f, look::kBody, ink, funkgui::Align::right);
            else if (ww <= right - fill_->bounds().right() - 12.0f)
                c.text(words.c_str(), right, fill_->bounds().y + 6.0f, look::kBody, ink, funkgui::Align::right);
            else if (!message_.empty())
            {
                const Canvas::ClipScope clip(c, { left, mapBox_.y, std::max(0.0f, right - left), mapBox_.h });
                c.text(words.c_str(), left, mapBox_.y + 36.0f, look::kBody, ink);
            }
        }

        // The calibration's bake as the host says it (FrameServices::sparkMap: "baking cam", "baking spark map", "waiting
        // to bake", "baked, to apply", "baked", "bake failed"), and whether the program uses the table it concerns: on the
        // spark map and the knock limit, the knock-limit table (tel ecu.knockTable 1: in use); on the intake cam, the cam
        // table (ecu.maps.camInAuto 1: set aside while the calibration bakes). "" for other maps, or when neither is said.
        std::string bakeWords() const
        {
            const bool knock = shown_ == 0 || shown_ == kKnockLimit, cam = shown_ == kCamIn;
            if (!knock && !cam)
                return {};
            const std::string state = ctx_.services != nullptr && ctx_.services->sparkMap ? ctx_.services->sparkMap() : std::string();
            double inUse = std::nan("");
            if (knock)
                inUse = ctx_.live.get("ecu.knockTable");
            else if (const int f = slots_[static_cast<std::size_t>(kCamIn)].autoField; f >= 0 && (!state.empty() || bakeStatusOf(ctx_.services).phase != BakeStatus::Phase::none))
                inUse = ctx_.doc.get(f) >= 0.5 ? 0.0 : 1.0;
            if (state.empty() && bakeStatusOf(ctx_.services).phase == BakeStatus::Phase::none && !std::isfinite(inUse))
                return {};
            // The bake in the frame's words (BakeStatus.h; U1 for U4, 27 Nov), else the host's own ("no table"); a table
            // in use from before an edit while the new one bakes (card C's bake across edits) says so: information, the
            // label's ink, not a warning.
            const BakeStatus b = bakeStatusOf(ctx_.services);
            const std::string said = bakeState(b);
            const bool stale = !b.setAside && (knock ? b.staleSpark : b.staleCam);
            // No telemetry to say it (no engine running): the service's own word that the old table plays is enough.
            if (!std::isfinite(inUse) && stale)
                inUse = 1.0;
            std::string w = std::string(knock ? "Knock limit: " : "Intake cam: ")
                            + (!said.empty() ? said : state.empty() ? std::string("-") : state);
            if (std::isfinite(inUse))
                w += inUse >= 0.5 ? (stale ? "; old table in use" : "; in use") : "; not in use";
            if (knock)
            {
                const int n = stillKnockingCount();
                if (n > 0)
                    w += "; " + std::to_string(n) + " still knock";
            }
            return w;
        }

        // The knock-limit cells that still knock after the bake's corrections (FrameServices::stillKnocking, [speed][load]
        // on the table's own grid); empty when none or not served.
        std::vector<std::vector<bool>> stillKnocking() const
        {
            return ctx_.services != nullptr && ctx_.services->stillKnocking ? ctx_.services->stillKnocking()
                                                                            : std::vector<std::vector<bool>>{};
        }
        int stillKnockingCount() const
        {
            int n = 0;
            for (const auto& col : stillKnocking())
                for (const bool k : col)
                    n += k ? 1 : 0;
            return n;
        }

        // Over the table: the trail of the live point, and the formula's note while auto has the map.
        void drawOverMap(Canvas& c, const funkgui::Theme& th) const
        {
            const Slot& s = slot();
            if (s.edit == nullptr || !s.edit->shown())
                return;
            const look::Palette p = look::Palette::of(th);
            const Map16& m = s.edit->shownMap();
            if (m.nx > 0 && m.ny > 0)
            {
                const Rect a = s.edit->cellRect(0, 0);
                const auto place = [](const std::array<double, kTableMax>& ax, int n, double v) {
                    if (n <= 1 || v <= ax[0])
                        return 0.0;
                    for (int i = 1; i < n; ++i)
                        if (v <= ax[static_cast<std::size_t>(i)])
                            return (i - 1) + (v - ax[static_cast<std::size_t>(i - 1)]) / (ax[static_cast<std::size_t>(i)] - ax[static_cast<std::size_t>(i - 1)]);
                    return static_cast<double>(n - 1);
                };
                std::vector<float> xs, ys;
                for (const Pt& q : trailPts_)
                {
                    if (!std::isfinite(q.x))
                    {
                        xs.push_back(std::nanf(""));
                        ys.push_back(std::nanf(""));
                        continue;
                    }
                    xs.push_back(a.x + (static_cast<float>(place(m.x, m.nx, q.x)) + 0.5f) * a.w);
                    ys.push_back(a.y + (static_cast<float>(place(m.y, m.ny, q.y)) + 0.5f) * a.h);
                }
                const Canvas::ClipScope clip(c, s.edit->bounds());
                // Older is fainter: three stretches, each a shade.
                const std::size_t n = xs.size();
                for (int part = 0; part < 3; ++part)
                {
                    const std::size_t i0 = n * static_cast<std::size_t>(part) / 3, i1 = std::min(n, n * static_cast<std::size_t>(part + 1) / 3 + 1);
                    if (i1 <= i0 + 1)
                        continue;
                    const std::vector<float> px(xs.begin() + static_cast<long>(i0), xs.begin() + static_cast<long>(i1));
                    const std::vector<float> py(ys.begin() + static_cast<long>(i0), ys.begin() + static_cast<long>(i1));
                    chart::stroke(c, px, py, 1.5f, p.mix(p.ground, p.value, 0.25f + 0.25f * static_cast<float>(part)));
                }
            }
            // On the knock limit: each cell that still knocks, ringed in amber with a hatch in its corner (a shape, not
            // colour alone); the count is in the words at the top right.
            if (shown_ == kKnockLimit)
            {
                const auto still = stillKnocking();
                for (std::size_t i = 0; i < still.size() && i < static_cast<std::size_t>(m.nx); ++i)
                    for (std::size_t j = 0; j < still[i].size() && j < static_cast<std::size_t>(m.ny); ++j)
                        if (still[i][j])
                        {
                            const Rect r = s.edit->cellRect(static_cast<int>(i), static_cast<int>(j));
                            c.rrect(r.x + 1.5f, r.y + 1.5f, r.w - 3.0f, r.h - 3.0f, 2.0f, kClear, 2.0f, p.warning);
                            const float h = std::min(8.0f, r.h * 0.45f);
                            c.segment(r.right() - h - 2.0f, r.y + 2.0f, r.right() - 2.0f, r.y + h + 2.0f, 1.5f, p.warning);
                            c.segment(r.right() - h * 0.5f - 2.0f, r.y + 2.0f, r.right() - 2.0f, r.y + h * 0.5f + 2.0f, 1.5f, p.warning);
                        }
            }
            if (isAuto(shown_) || noTable(shown_))
            {
                const Rect b = s.edit->bounds();
                const std::string words = noTable(shown_) && shown_ != kKnockLimit
                                              ? "NO TABLE YET: the ECU reads its formula until BAKE makes the table."
                                          : shown_ == kKnockLimit
                                              ? "NOT BAKED: best-torque spark, the knock control does the work. A dyno sweep bakes "
                                                "this table for the build (its state is over the map)."
                                              : "FORMULA IN USE: the ECU makes this map itself; the table is kept, not read. "
                                                "Bake copies the formula in.";
                const float w = b.w - 54.0f;
                // (as many lines as its words need: at 1360 wide two of them left out the last word)
                const std::vector<std::string> lines = chart::phraseLinesOf(c, words, w - 20.0f, look::kBody);
                const float h = 12.0f + 15.0f * static_cast<float>(lines.size());
                const Rect note{ b.x + 54.0f, b.bottom() - h, w, h };
                c.rrect(note.x, note.y, note.w, note.h, 4.0f, p.raised, 1.5f, p.selected);
                for (std::size_t i = 0; i < lines.size(); ++i)
                    c.text(lines[i].c_str(), note.x + 10.0f, note.y + 6.0f + 15.0f * static_cast<float>(i), look::kBody, p.value);
            }
        }
        std::uint64_t overKey() const
        {
            DrawKey k;
            k.mix(shown_).mix(static_cast<int>(trailPts_.size())).mix(historyRevision_).mix(ctx_.doc.revision());
            k.mix(stillKnockingCount());
            return k.h;
        }

        void drawTraces(Canvas& c, const look::Palette& p) const
        {
            look::region(c, p, traces_, "IS THE TUNE RIGHT?  THE LAST 6 SECONDS");
            const float laneH = lanes_.h / 3.0f;
            const int n = static_cast<int>(history_.size());
            const auto xOf = [&](int i) {
                return lanes_.x + lanes_.w * static_cast<float>(i + static_cast<int>(kHistory / kSampleEvery) - n) /
                                      static_cast<float>(kHistory / kSampleEvery - 1.0);
            };
            const Sample* last = n > 0 ? &history_.back() : nullptr;
            const auto lane = [&](int k, const char* label, const char* sel, double lo, double hi,
                                  const std::function<void(const chart::Scale&)>& body, const std::string& now,
                                  const std::string& unit) {
                const Rect r{ lanes_.x, lanes_.y + laneH * static_cast<float>(k) + 4.0f, lanes_.w, laneH - 8.0f };
                const bool isSel = ctx_.selection.is(sel);
                c.text(label, traces_.x + look::kPad, r.y + 2.0f, look::kCaps, isSel ? p.selected : p.label);
                c.rrect(r.x, r.y, r.w, r.h, 3.0f, p.ground);
                const chart::Scale ys{ lo, hi, r.bottom() - 2.0f, r.y + 2.0f };
                c.text(chart::fixed(hi, hi < 3.0 ? 2 : 0).c_str(), r.x - 6.0f, r.y, look::kUnit, p.dim, funkgui::Align::right);
                c.text(chart::fixed(lo, hi < 3.0 ? 2 : 0).c_str(), r.x - 6.0f, r.bottom() - 11.0f, look::kUnit, p.dim,
                       funkgui::Align::right);
                {
                    const Canvas::ClipScope clip(c, r);
                    body(ys);
                }
                c.text(now.c_str(), r.right() + 62.0f, r.y + 2.0f, look::kNumberS, now == "-" ? p.dim : p.value, funkgui::Align::right);
                c.text(unit.c_str(), r.right() + 62.0f, r.y + 18.0f, look::kUnit, p.label, funkgui::Align::right);
            };
            const auto series = [&](double Sample::*field, const chart::Scale& ys, float w, Col ink, chart::Dash d) {
                std::vector<float> xs, yv;
                for (int i = 0; i < n; ++i)
                {
                    const double v = history_[static_cast<std::size_t>(i)].*field;
                    xs.push_back(xOf(i));
                    yv.push_back(std::isfinite(v) ? ys.px(v) : std::nanf(""));
                }
                chart::stroke(c, xs, yv, w, ink, d);
            };
            // Lambda: the sensor's (solid) against what was asked (dashed); the gap is what is wrong.
            lane(0, "LAMBDA", "fuel", 0.7, 1.2, [&](const chart::Scale& ys) {
                c.hairlineH(lanes_.x, ys.px(1.0), lanes_.w, p.grid);
                series(&Sample::target, ys, 1.5f, p.label, { 5.0f, 4.0f });
                series(&Sample::lambda, ys, 1.75f, p.cold, {});
            }, last != nullptr ? look::num(last->lambda, "%.2f") : "-",
                 last != nullptr ? "asked " + look::num(last->target, "%.2f") : "asked -");
            // Knock: its intensity as bars, the retard pulled as a line (degrees).
            double most = 5.0;
            for (const Sample& s : history_)
                if (std::isfinite(s.retard))
                    most = std::max(most, s.retard * 1.2);
            lane(1, "KNOCK", "ecu.knock", 0.0, most, [&](const chart::Scale& ys) {
                for (int i = 0; i < n; ++i)
                {
                    const double k = history_[static_cast<std::size_t>(i)].knock;
                    if (std::isfinite(k) && k > 0.0)
                    {
                        const float x = xOf(i);
                        c.segment(x, ys.px(0.0), x, ys.px(0.0) - static_cast<float>(std::min(1.0, k / 3.0)) * (ys.p0 - ys.p1), 2.0f, p.warning);
                    }
                }
                series(&Sample::retard, ys, 1.75f, p.hot, {});
            }, last != nullptr ? look::num(last->retard, "%.1f") : "-", "deg pulled");
            // Advance.
            double lo = 1e9, hi = -1e9;
            for (const Sample& s : history_)
                if (std::isfinite(s.advance))
                {
                    lo = std::min(lo, s.advance);
                    hi = std::max(hi, s.advance);
                }
            if (hi < lo)
            {
                lo = 0.0;
                hi = 40.0;
            }
            lo = std::floor(lo / 5.0) * 5.0 - 5.0;
            hi = std::ceil(hi / 5.0) * 5.0 + 5.0;
            lane(2, "ADVANCE", "ecu.maps.spark", lo, hi, [&](const chart::Scale& ys) { series(&Sample::advance, ys, 1.75f, p.selected, {}); },
                 last != nullptr ? look::num(last->advance, "%.1f") : "-", "deg BTDC");
            // The key: what each stroke is.
            float kx = lanes_.x;
            const float ky = traces_.bottom() - 18.0f;
            const auto key = [&](const char* word, float w, Col ink, chart::Dash d, bool bar) {
                if (bar)
                    c.segment(kx + 6.0f, ky + 9.0f, kx + 6.0f, ky + 1.0f, 2.0f, ink);
                else
                    chart::sample(c, kx, kx + 22.0f, ky + 5.0f, w, ink, d);
                c.text(word, kx + 28.0f, ky, look::kCaps, p.label);
                kx += 34.0f + c.textWidth(word, look::kCaps) + 14.0f;
            };
            key("LAMBDA SENSED", 1.75f, p.cold, {}, false);
            key("ASKED", 1.5f, p.label, { 5.0f, 4.0f }, false);
            key("KNOCK", 2.0f, p.warning, {}, true);
            key("RETARD", 1.75f, p.hot, {}, false);
            key("ADVANCE", 1.75f, p.selected, {}, false);
            if (n == 0 || (last != nullptr && !std::isfinite(last->lambda) && !std::isfinite(last->knock) && !std::isfinite(last->advance)))
            {
                const char* w = "-  THE ECU'S LIVE VALUES ARE NOT IN THIS PROGRAM YET";
                c.text(w, traces_.right() - look::kPad, traces_.y + 9.0f, look::kCaps, p.dim, funkgui::Align::right);
            }
        }

        std::vector<Hit> lampHits() const
        {
            static const char* const paths[] = { "ecu.limiter", "ecu.launch", "ecu.overrun", "ecu.traction", "ecu.knock" };
            std::vector<Hit> out;
            const float top = lamps_.y + kCylinderH, h = std::min(30.0f, (lamps_.h - kCylinderH) / 5.0f);
            for (int i = 0; i < 5; ++i)
                out.push_back({ { lamps_.x, top + h * static_cast<float>(i), lamps_.w, h }, paths[i] });
            return out;
        }

        // Over the lamps: each cylinder's knock retard as a small bar, numbered (what a tuner reads first).
        static constexpr float kCylinderH = 46.0f;
        void drawCylinders(Canvas& c, const look::Palette& p) const
        {
            const bool sel = ctx_.selection.is("ecu.knock");
            c.text("KNOCK BY CYLINDER", lamps_.x + 6.0f, lamps_.y - 2.0f, look::kCaps, sel ? p.selected : p.label);
            bool any = false;
            double most = 3.0;
            for (int k = 0; k < cylinders_; ++k)
                if (std::isfinite(byCylinder_[static_cast<std::size_t>(k)]))
                {
                    any = true;
                    most = std::max(most, byCylinder_[static_cast<std::size_t>(k)]);
                }
            if (!any)
            {
                chart::wrap(c, "-  not in this program yet", lamps_.x + 6.0f, lamps_.y + 16.0f, lamps_.w - 12.0f, look::kUnit, p.dim, 13.0f, 2);
                return;
            }
            const float x0 = lamps_.x + 6.0f, w = lamps_.w - 12.0f, gap = 2.0f;
            const float bw = (w - gap * static_cast<float>(cylinders_ - 1)) / static_cast<float>(cylinders_);
            const float base = lamps_.y + 30.0f, hh = 16.0f;
            const bool numbers = bw >= 12.0f || cylinders_ <= 9;
            for (int k = 0; k < cylinders_; ++k)
            {
                const double v = byCylinder_[static_cast<std::size_t>(k)];
                const float x = x0 + static_cast<float>(k) * (bw + gap);
                c.rrect(x, base - hh, bw, hh, 1.5f, p.ground);
                if (std::isfinite(v) && v > 0.0)
                {
                    const float bh = std::max(1.5f, hh * static_cast<float>(std::min(1.0, v / most)));
                    c.rrect(x, base - bh, bw, bh, 1.5f, v > 0.5 ? p.warning : p.label);
                }
                if (numbers || k == 0 || k == cylinders_ - 1)
                    c.text(std::to_string(k + 1).c_str(), x + bw * 0.5f, base + 2.0f, look::kUnit, p.dim, funkgui::Align::centre);
            }
        }

        void drawLamps(Canvas& c, const look::Palette& p) const
        {
            drawCylinders(c, p);
            const int flags = history_.empty() ? -1 : history_.back().flags;
            const bool known = flags >= 0;
            // where it cuts: the redline the engine runs to, by ENGINE's one rule (the limiter's speed only under ECU
            // model Maps: docs/handoffs/u2-rev-limits.md), rad/s
            const double limiter = [&] {
                if (const engine::RevLimit r = engine::revLimitOf(ctx_.doc); r.known())
                    return r.rpm / 9.5492966;
                // a document that cannot answer it (a view's stand-in): its limiter field, as before
                const int f = ctx_.doc.find("ecu.limiter.speed");
                const int g = f >= 0 ? f : ctx_.doc.find("ecu.limiter");
                return g >= 0 && ctx_.doc.info(g).kind == FieldKind::number ? ctx_.doc.get(g) : std::nan("");
            }();
            struct L
            {
                const char* word;
                bool on;
                Col ink;
                std::string active, shorter;   // what it is doing while alight, and where that has no room; else "on" (190 px at most)
            };
            const bool cut = known && (flags & kFlagFuelCut) != 0, spark = known && (flags & kFlagSparkCut) != 0;
            const std::string limiting = spark ? "spark cut" : cut ? "fuel cut" : "holding";
            const L lamps[] = {
                { "LIMITER", known && (flags & kFlagLimiter) != 0, p.warning,
                  limiting + (std::isfinite(limiter) && limiter > 0.0 ? " " + ctx_.units.number(Quantity::rotation, limiter, 0) : ""),
                  limiting },
                { "LAUNCH", known && (flags & kFlagLaunch) != 0, p.selected, "holding the speed", "holding" },
                { "OVERRUN CUT", known && (flags & kFlagOverrun) != 0, p.hot, "fuel off", "" },
                { "TRACTION", known && (flags & kFlagTraction) != 0, p.warning, "pulling power", "" },
                { "KNOCK", known && (flags & kFlagKnock) != 0, p.warning, "retarding", "" },
            };
            const std::vector<Hit> hits = lampHits();
            for (std::size_t i = 0; i < hits.size(); ++i)
            {
                const L& l = lamps[i];
                const Rect& r = hits[i].rect;
                const bool sel = ctx_.selection.is(hits[i].path);
                if (sel)
                    look::selectRing(c, p, { r.x + 2.0f, r.y + 3.0f, r.w - 4.0f, r.h - 6.0f }, 4.0f);
                const float name = r.x + 6.0f + look::lamp(c, p, r.x + 6.0f, r.centreY(), l.word, l.on, l.ink);
                const auto fits = [&](const std::string& t) {
                    return !t.empty() && r.right() - 6.0f - c.textWidth(t.c_str(), look::kUnit) >= name + 8.0f;
                };
                const std::string w = !known ? "-" : !l.on ? "off" : fits(l.active) ? l.active : fits(l.shorter) ? l.shorter : "on";
                c.text(w.c_str(), r.right() - 6.0f, r.centreY() - 5.0f, look::kUnit, l.on ? p.value : p.dim, funkgui::Align::right);
            }
        }

        std::array<Slot, kMapCount> slots_{};
        int shown_ = 0;
        chart::Layer* trail_ = nullptr;
        std::unique_ptr<SwitchPort> autoPort_;
        Toggle* auto_ = nullptr;
        Button *bake_ = nullptr, *down_ = nullptr, *up_ = nullptr, *smooth_ = nullptr, *fill_ = nullptr;
        Plot *sliceX_ = nullptr, *sliceY_ = nullptr;
        Button *prev_ = nullptr, *next_ = nullptr;
        // The fuel: its fields, the simulator's table (read once served), the grade last seen, and what a change of
        // grade left to compare: the grade before, and the knock-limit table (and whether it was in use) then.
        Button *fuelPrev_ = nullptr, *fuelNext_ = nullptr;
        int gradeField_ = -1, modelField_ = -1, octaneField_ = -1;
        TextField* octane_ = nullptr;
        Button* ownOctane_ = nullptr;
        chart::Layer* octaneOver_ = nullptr;
        float octaneX_ = 0.0f;
        bool numbersBelow_ = false;
        double octaneSeen_ = 0.0, octaneFrom_ = 0.0;
        fuel::Table fuelTable_;
        bool fuelRead_ = false;
        int gradeSeen_ = -1, gradeFrom_ = -1;
        Map16 knockFrom_{};
        bool knockFromBaked_ = false;
        Rect fuel_{}, stage_{};
        bool narrow_ = false;
        std::deque<Sample> history_;
        std::deque<Pt> trailPts_;
        std::uint64_t historyRevision_ = 0;
        double since_ = 0.0, lastCount_ = std::nan("");
        int cylinders_ = 8;
        std::array<double, 16> byCylinder_{};
        int bakeWanted_ = -1;
        float bakeSeen_ = -1.0f;
        std::uint64_t slicesKey_ = 0;
        std::string message_;
        Rect list_{}, mapBox_{}, slices_{}, traces_{}, lanes_{}, lamps_{}, tableRect_{};
    };

    std::unique_ptr<Workspace> makeTuneWorkspace(WorkspaceContext& c) { return std::make_unique<TuneWorkspace>(c); }
}

namespace tee::ui
{
    MapEdit* tuneMapEdit(Workspace& w)
    {
        auto* t = dynamic_cast<TuneWorkspace*>(&w);
        return t != nullptr ? t->mapEdit() : nullptr;
    }
    void tuneChoose(Workspace& w, int map)
    {
        if (auto* t = dynamic_cast<TuneWorkspace*>(&w))
            t->choose(map);
    }
    funkgui::Rect tuneBakeButton(Workspace& w)
    {
        auto* t = dynamic_cast<TuneWorkspace*>(&w);
        return t != nullptr ? t->bakeRect() : funkgui::Rect{};
    }
    funkgui::Rect tuneFuelButton(Workspace& w, int dir)
    {
        auto* t = dynamic_cast<TuneWorkspace*>(&w);
        return t != nullptr ? t->fuelButton(dir) : funkgui::Rect{};
    }
    std::string tuneFuelText(Workspace& w)
    {
        auto* t = dynamic_cast<TuneWorkspace*>(&w);
        return t != nullptr ? t->fuelText() : std::string();
    }
    std::string tuneBakeWords(Workspace& w)
    {
        auto* t = dynamic_cast<TuneWorkspace*>(&w);
        return t != nullptr ? t->bakeWordsProbe() : std::string();
    }
    int tuneShownMap(Workspace& w)
    {
        auto* t = dynamic_cast<TuneWorkspace*>(&w);
        return t != nullptr ? t->shownMap() : -1;
    }
}
