// ui/views/engine/EngineWorkspace.cpp: the ENGINE workspace (EngineWorkspace.h; docs/ui/engine.md).
//
// Everything on the stage is drawn from the build (EngineModel.h reads it by path) and moved by one angle: cylinder
// 1's place in its cycle, from the crank in telemetry (LIVE) or from the stage's own clock playing the Scope's last
// cycle slowly (SLOW). The block, the firing ring, the section and the loop's marker all follow that one angle, so
// they always agree. Time comes only from step(dt); drawing changes nothing.
#include "views/engine/EngineWorkspace.h"

#include "views/engine/CylinderEdit.h"
#include "views/engine/EngineModel.h"
#include "views/engine/EngineSidebar.h"
#include "views/engine/FrameDoc.h"
#include "views/engine/PageText.h"
#include "views/engine/SectionValves.h"
#include "views/engine/StageDraw.h"
#include "views/engine/TwoStroke.h"
#include "views/valves/ValvesModel.h"

#include "app/Look.h"
#include "kit/handles/Handles.h"
#include "kit/widgets/Basic.h"

#include <algorithm>
#include <functional>
#include <initializer_list>
#include <cmath>
#include <cstdio>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace tee::ui
{
    namespace
    {
        using funkgui::Align;
        using funkgui::Canvas;
        using funkgui::Col;
        using funkgui::Point;
        using funkgui::Rect;
        using namespace engine;
        namespace lk = look;
        using stage::arcAngle;
        using stage::polar;
        using stage::put;
        using stage::putCentred;

        constexpr float kGap = 12.0f;
        constexpr double kPaces[] = { 2.0, 4.0, 8.0 };   // SLOW: seconds a cycle

        std::string fmt(double v, const char* f)
        {
            return lk::num(v, f);
        }

        // The stroke a cylinder is on at its own angle (0: the top where it fires).
        const char* strokeName(double deg, bool rotary)
        {
            if (!std::isfinite(deg))
                return "-";
            if (rotary)
                return deg < 270.0 ? "POWER" : deg < 540.0 ? "EXHAUST" : deg < 810.0 ? "INTAKE" : "COMPRESSION";
            return deg < 180.0 ? "POWER" : deg < 360.0 ? "EXHAUST" : deg < 540.0 ? "INTAKE" : "COMPRESSION";
        }

        std::string bankName(int b)
        {
            return std::string("BANK ") + static_cast<char>('A' + b);
        }

        // Things in a row (their middles ascending, each as long as `size` says) moved as little as parts them, inside lo to hi.
        // A row with nothing over anything is left as it is, to the bit. False: they do not all fit, and none is moved.
        bool partRow(std::vector<float>& at, const std::vector<float>& size, float lo, float hi)
        {
            const std::size_t n = at.size();
            std::vector<double> off(n, 0.0);   // each one's least distance from the first
            bool clear = true;
            for (std::size_t i = 1; i < n; ++i)
            {
                off[i] = off[i - 1] + 0.5 * (size[i - 1] + size[i]);
                clear = clear && at[i] - at[i - 1] >= 0.5f * (size[i - 1] + size[i]);
            }
            if (clear)
                return true;
            const double least = lo + 0.5 * size.front(), most = hi - 0.5 * size.back() - off.back();
            if (least > most)
                return false;
            // those that meet stand together about the middle of where they were
            std::vector<std::pair<double, int>> groups;
            for (std::size_t i = 0; i < n; ++i)
            {
                groups.push_back({ at[i] - off[i], 1 });
                while (groups.size() > 1 && groups[groups.size() - 2].first > groups.back().first)
                {
                    const auto b = groups.back();
                    groups.pop_back();
                    auto& a = groups.back();
                    a.first = (a.first * a.second + b.first * b.second) / (a.second + b.second);
                    a.second += b.second;
                }
            }
            std::size_t i = 0;
            for (const auto& [x, count] : groups)
                for (int k = 0; k < count; ++k, ++i)
                    at[i] = static_cast<float>(std::clamp(x, least, most) + off[i]);
            return true;
        }
    }

    namespace
    {
        // A place that says something when the pointer rests on it, and does nothing else: a press there is the stage's.
        class HelpSpot final : public Widget
        {
        public:
            using Widget::Widget;
            bool focusable() const override { return false; }
            void draw(Canvas&, const funkgui::Theme&, bool) const override {}
            void accessibility(std::vector<funkgui::A11yItem>&) const override {}   // (the handles read it aloud)
            bool a11yAction(uint32_t, funkgui::A11yAction, double, funkgui::GestureController&) override { return false; }

        protected:
            const char* kind() const override { return "help"; }
        };
        constexpr const char* kListedRod = "A listed engine's rod is the layout's: 3.3 times the crank's radius. Make it your own engine to change it.";
    }

    // (a base before the stage, so that it outlives the stage's items: a handle closes what it holds when it goes)
    struct EngineFrameDoc
    {
        explicit EngineFrameDoc(FieldDoc& doc) : frameDoc_(doc) {}
        FrameDoc frameDoc_;
    };

    class EngineWorkspace final : private EngineFrameDoc, public Workspace
    {
    public:
        explicit EngineWorkspace(WorkspaceContext& c, bool pilot = false) : EngineFrameDoc(c.doc), Workspace(c), pilot_(pilot)
        {
            live_ = &make<Button>("Live", [this] { slow_ = false; });
            slowBtn_ = &make<Button>("Slow", [this] { slow_ = true; });
            pace_ = &make<Button>(paceText(), [this] {
                paceIndex_ = (paceIndex_ + 1) % static_cast<int>(std::size(kPaces));
                pace_->setTitle(paceText());
            });
            linear_ = &make<Button>("Linear", [this] { log_ = false; });
            logLog_ = &make<Button>("Log-log", [this] { log_ = true; });
            live_->setLit([this] { return !slow_; });
            slowBtn_->setLit([this] { return slow_; });
            linear_->setLit([this] { return !log_; });
            logLog_->setLit([this] { return log_; });
            // on a small stage the firing ring, the loop and the numbers share one panel, chosen by these
            const char* names[3] = { "Firing", "P-V loop", "Derived" };
            for (int t = 0; t < 3; ++t)
            {
                tabs_[t] = &make<Button>(names[t], [this, t] {
                    tab_ = t;
                    arrange();
                });
                tabs_[t]->setLit([this, t] { return tab_ == t; });
            }
            // Hover help (the owner's ask, 25 Nov).
            live_->setHelp("Move the drawings with the running engine's own crank");
            slowBtn_->setHelp("Play the last measured cycle slowly, at the pace beside it");
            pace_->setHelp("How slowly SLOW plays a cycle: 2, 4 or 8 seconds a cycle; click for the next");
            linear_->setHelp("The P-V loop on linear axes: pressure against volume");
            logLog_->setHelp("The P-V loop on logarithmic axes, where compression and expansion are straight lines");
            tabs_[0]->setHelp("Show the firing ring: each cylinder's place in its cycle, in firing order");
            tabs_[1]->setHelp("Show the P-V loop: cylinder 1's pressure against its volume over a cycle");
            tabs_[2]->setHelp("Show the numbers derived from the build: displacement, bore and stroke, ratios");
            if (pilot_)
                addHandles();
        }

        // The panels drawn now (for tests: no text may cross one's edge).
        std::vector<Rect> panels() const
        {
            std::vector<Rect> v{ block_, section_ };
            if (!compact_)
                v.insert(v.end(), { ring_, pv_, derived_ });
            else
                v.push_back(ring_);   // the shared panel
            return v;
        }
        bool compact() const noexcept { return compact_; }
        // The layout the block shows (the dial's while a custom one is refused).
        std::string runningLayout() const { frameDoc_.lookAgain(); return model().layout.name; }
        int modelsMade() const noexcept { return modelsMade_; }
        // The lifts the Scope's shares are scaled to (m): the intake's, the exhaust's.
        std::pair<double, double> fullLifts() const { frameDoc_.lookAgain(); return { model().liftIn, model().liftEx }; }

        const char* id() const override { return "engine"; }
        const char* title() const override { return "ENGINE"; }
        std::vector<std::string> sections() const override { return { "engine" }; }
        bool moving() const override { return slow_ || Workspace::moving(); }

        std::uint64_t drawKey() const override
        {
            const double a = stageAngle();
            DrawKey k;
            k.mix(frameDoc_.revision()).mix(ctx_.selection.revision()).mix(ctx_.units.revision());
            k.mix(std::isfinite(a) ? static_cast<std::int64_t>(std::lround(a * 4.0)) : -1);
            k.mix(slow_).mix(log_).mix(paceIndex_).mix(scopeVersion_).mix(tab_).mix(compact_);
            k.mix(ctx_.live.get(kTelLayoutRefused) >= 0.5);
            {
                const Stages st = stagesNow();
                k.mix(std::hash<std::string>{}(st.text + "|" + st.why));
            }
            const double reason = ctx_.live.get(kTelLayoutReason);
            k.mix(std::isfinite(reason) ? static_cast<std::int64_t>(std::lround(reason)) : -1);
            if (model(); limiterFromTelemetry_)
                k.mix(static_cast<float>(ctx_.live.get(kTelRedline)));
            if (handles_ != nullptr)
                k.mix(holding_).mix(handles_->hot() == compH_);
            k.mix(static_cast<float>(ctx_.live.get(kTelSpeed)));
            k.mix(static_cast<float>(ctx_.live.get(kTelIvo))).mix(static_cast<float>(ctx_.live.get(kTelEvo)));
            for (const char* n : { kTelPowerValve, kTelCrankcase, kTelReed })
                k.mix(static_cast<float>(ctx_.live.get(n)));
            return k.h;
        }

        bool onHandle(Point p) const override { return handles_ != nullptr && handles_->contains(p); }

        // Pressing a part selects it: a cylinder, the block (the layout), the ring (the layout), the section (the
        // cylinder's geometry). Elsewhere: the widgets'.
        void pointerDown(const funkgui::PointerEvent& e) override
        {
            if (handles_ != nullptr)
            {
                // The pilot: a handle's press is the handle's (it selects the section: the column shows its fields, and the
                // frame opens no card over the drawing, onHandle). Any other press ends the typing at one, then does what it
                // does today.
                const bool taking = onHandle({ e.x, e.y });
                Board::pointerDown(e);
                if (taking)
                    return;
            }
            const std::string hit = hitAt({ e.x, e.y });
            if (!hit.empty())
                ctx_.selection.select(hit);
            else if (handles_ == nullptr)
                Board::pointerDown(e);
        }
        void pointerMove(const funkgui::PointerEvent& e) override
        {
            ctx_.selection.hover(onHandle({ e.x, e.y }) ? std::string() : hitAt({ e.x, e.y }));
            Board::pointerMove(e);
        }

        // The inspector for what is selected: the layout (and its presets), one cylinder's place on the crank, or the
        // cylinder's geometry with its masses and friction; nothing selected: the generated pages of `engine`.
        std::string inspectorPage() const override
        {
            frameDoc_.lookAgain();
            const std::string& s = ctx_.selection.path();
            // the sidebar (EngineSidebar.h; docs/handoffs/u2-engine-sidebar.md): only what the engine reads, the size as
            // a result, the two kinds of engine as two buttons; the build's oddities in amber under it
            const Model& md = model();
            std::vector<std::string> amber;
            if (md.refused)
                amber.push_back(std::string(md.rotaryKept ? "THIS TWO-STROKE WAS REFUSED: THE ROTARY RUNS AS ITSELF, A FOUR-STROKE-EQUIVALENT ROTARY"
                                                          : "THIS CUSTOM LAYOUT WAS REFUSED: THE ENGINE IS RUNNING THE LAYOUT DIAL'S INSTEAD")
                                + (md.why.empty() ? std::string() : " (" + md.why + ")"));
            std::vector<std::string> geometry;
            for (const Warning& w : geometryWarnings(ctx_.doc, md.layout, md.cyl, md.derived))
                geometry.push_back(w.text);
            const auto withAmber = [](std::string gui, const std::vector<std::string>& lines) {
                std::string add;
                for (const std::string& w : lines)
                    for (const std::string& line : outline::lines(w))
                        add += " label " + pages::quoted(line) + " size=small color=yellow ;";
                const std::size_t open = gui.find('{');
                return open == std::string::npos || add.empty() ? gui : gui.insert(open + 1, add);
            };
            if (s.empty())
            {
                std::vector<std::string> all = amber;
                if (!refusal_.empty())
                    all.insert(all.begin(), refusal_);
                all.insert(all.end(), geometry.begin(), geometry.end());
                return withAmber(sidebarPage(ctx_.doc, ctx_.units, SidebarPart::all), all);
            }
            if (s == "engine.layout")
                return withAmber(sidebarPage(ctx_.doc, ctx_.units, SidebarPart::layout), amber);
            if (const int k = selectedCylinder(); k >= 0)
                return sidebarPage(ctx_.doc, ctx_.units, SidebarPart::cylinder, k);
            if (s == "engine.bore")
                return withAmber(sidebarPage(ctx_.doc, ctx_.units, SidebarPart::size), geometry);
            return {};
        }

        // The page moves with the build's kind and size (its results, its buttons' lit one and words) and the refusal.
        std::uint64_t inspectorKey() const override
        {
            return sidebarKey(ctx_.doc) ^ (model().refused ? 0x9e3779b97f4a7c15ull : 0ull)
                 ^ (std::hash<std::string>{}(refusal_) * 0x100000001b3ull);
        }

        // A button of the page pressed (U1's Workspace::inspectorAction, called inside the frame's one gesture: one undo
        // step). A refusal writes nothing and says why on the page until the next press.
        bool inspectorAction(const std::string& id) override
        {
            std::string why;
            const bool done = sidebarAction(ctx_.doc, id, &why);
            refusal_ = done ? std::string() : (why.empty() ? std::string("NOT DONE") : why);
            return done;
        }

        // The selected cylinder (0-based), -1: none.
        int selectedCylinder() const
        {
            const std::string& s = ctx_.selection.path();
            static const std::string kPre = "engine.cylinder[";
            if (s.compare(0, kPre.size(), kPre) != 0)
                return -1;
            return std::atoi(s.c_str() + kPre.size());
        }

    protected:
        void layout(const Rect& s) override
        {
            const float pad = 16.0f;
            const Rect in{ s.x + pad, s.y + pad, s.w - 2 * pad, s.h - 2 * pad };
            // a small stage (the frame's at its smallest window, some 700 x 570): the block over a panel of tabs, the
            // section beside them, tall; a large one: every panel at once
            compact_ = in.w < 980.0f;
            if (compact_)
            {
                const float wL = std::floor(in.w * 0.56f), hB = std::floor(in.h * 0.5f);
                block_ = { in.x, in.y, wL, hB };
                ring_ = pv_ = derived_ = { in.x, in.y + hB + kGap, wL, in.h - hB - kGap };
                section_ = { in.x + wL + kGap, in.y, in.w - wL - kGap, in.h };
            }
            else
            {
                // BLOCK over FIRING at the left, the section in the middle, the loop over the numbers at the right
                const float wA = std::floor(in.w * 0.36f), wB = std::floor(in.w * 0.29f);
                const float wC = in.w - wA - wB - 2 * kGap;
                const float hBlock = std::floor(in.h * 0.48f);
                block_ = { in.x, in.y, wA, hBlock };
                ring_ = { in.x, in.y + hBlock + kGap, wA, in.h - hBlock - kGap };
                section_ = { in.x + wA + kGap, in.y, wB, in.h };
                const float hDer = std::clamp(std::floor(in.h * 0.26f), 170.0f, 210.0f);
                pv_ = { section_.right() + kGap, in.y, wC, in.h - hDer - kGap };
                derived_ = { pv_.x, pv_.bottom() + kGap, wC, hDer };
            }
            if (handles_ != nullptr)
            {
                handles_->setPlace(s, true);   // (the whole stage: its words may stand beside the section)
                placeHandles();
            }
            const float tw = std::min(84.0f, (ring_.w - 2 * lk::kPad - 8.0f) / 3.0f);
            for (int t = 0; t < 3; ++t)
                tabs_[t]->setPlace({ ring_.x + lk::kPad + (tw + 4.0f) * static_cast<float>(t), ring_.y + 6.0f, tw, 20.0f }, compact_);

            // LIVE, SLOW and the pace across the section's top; the pace's words shorten to fit
            const float bx = section_.x + lk::kPad, bwAll = section_.w - 2 * lk::kPad;
            const float by = section_.y + 30.0f, bw = std::min(64.0f, std::floor(bwAll / 4.0f));
            live_->setPlace({ bx, by, bw, 22.0f }, true);
            slowBtn_->setPlace({ bx + bw + 4.0f, by, bw, 22.0f }, true);
            const float px = bx + 2 * bw + 10.0f;
            paceShort_ = section_.right() - lk::kPad - px < 112.0f;
            pace_->setTitle(paceText());
            pace_->setPlace({ px, by, section_.right() - lk::kPad - px, 22.0f }, true);
            // LINEAR and LOG-LOG on the loop's axis line, at its right
            const Rect pc = inner(pv_);
            const float lw = 58.0f;
            const bool pvShown = !compact_ || tab_ == 1;
            logLog_->setPlace({ pc.right() - lw, pc.y - 4.0f, lw, 18.0f }, pvShown);
            linear_->setPlace({ pc.right() - 2 * lw - 4.0f, pc.y - 4.0f, lw, 18.0f }, pvShown);
        }

        void step(float dt) override
        {
            frameDoc_.lookAgain();
            if (handles_ != nullptr)
            {
                if (holding_ && handles_->busy() < 0)   // let go: the drawing fits its room again
                    holding_ = false;
                placeHandles();
            }
            // the Scope, read while shown, again only when a newer copy is in
            const std::uint64_t g = ctx_.scope.generation();
            if (g != seenGeneration_ || !scopeRead_)
            {
                seenGeneration_ = g;
                scopeRead_ = true;
                readScope();
            }
            if (slow_)
            {
                const double cyc = model().layout.cyc;
                slowAngle_ = wrap(slowAngle_ + static_cast<double>(dt) * cyc / kPaces[paceIndex_], cyc);
            }
            else
            {
                // SLOW starts where LIVE was
                const double a = liveAngle();
                if (std::isfinite(a))
                    slowAngle_ = a;
            }
        }

        void drawStage(Canvas& c, const funkgui::Theme& th) const override
        {
            frameDoc_.lookAgain();   // (what is drawn is the document as it is, whoever wrote it since the step)
            const lk::Palette p = lk::Palette::of(th);
            const Model& m = model();
            const double a1 = stageAngle();
            drawBlock(c, p, m, a1);
            drawSection(c, p, m, a1);
            if (!compact_ || tab_ == 0)
                drawRing(c, p, m, a1);
            if (!compact_ || tab_ == 1)
                drawPv(c, p, m, a1);
            if (!compact_ || tab_ == 2)
                drawDerived(c, p, m);
        }

    private:
        struct Model
        {
            Layout layout;
            Cylinder cyl;
            Derived derived;
            SectionValves valves;                  // the section's two, by the build's own sizes
            EngineSize size;                       // as the model works it out (sizeOf): every size shown is this
            double liftIn = kNaN, liftEx = kNaN;   // m, the valves' full lifts when the build says
            // The Reference valvetrain (valve.model 0) has no lift in metres, only a share of full lift over its events
            // (N1, 26 Nov, X-050: sim/core/cylinder.fm); the lab's inLift/exLift are not its, so none is given.
            bool referenceLift = false;
            // A custom layout the simulator refused (D's tel.engine.layoutRefused): `layout` is then the dial's, which is
            // what runs; `asked` what the build asked for, and why it makes no engine when that can be said
            bool refused = false;
            bool rotaryKept = false;   // the refusal is of a two-stroke rotary: the rotary runs, as itself
            Layout asked;
            std::string why;
        };
        // The build's engine, made again when the document moves.
        const Model& model() const
        {
            const bool refused = ctx_.live.get(kTelLayoutRefused) >= 0.5;
            const auto moved = [](double a, double b) { return !(a == b || (std::isnan(a) && std::isnan(b))); };
            const double redlineNow = ctx_.live.get(kTelRedline);
            const double reasonNow = refused ? ctx_.live.get(kTelLayoutReason) : 0.0;
            if (modelRevision_ != frameDoc_.revision() || !modelMade_ || unitsSeen_ != ctx_.units.revision() || refused != model_.refused
                || moved(reasonNow, reasonSeen_) || (limiterFromTelemetry_ && moved(redlineNow, redlineSeen_)))
            {
                modelMade_ = true;
                ++modelsMade_;
                modelRevision_ = frameDoc_.revision();
                model_.refused = refused;
                reasonSeen_ = reasonNow;
                redlineSeen_ = redlineNow;
                model_.asked = layoutOf(ctx_.doc);
                const double code = ctx_.live.get(kTelLayoutReason);
                const int reason = refused && std::isfinite(code) ? static_cast<int>(std::lround(code)) : 0;
                // D's reason 4: a two-stroke asked of a custom rotary, which runs as itself (four-stroke-equivalent);
                // any other refusal runs the layout dial's
                model_.rotaryKept = reason == 4;
                model_.layout = model_.rotaryKept                      ? layoutOf(ctx_.doc, false)
                                : refused && model_.asked.custom ? dialLayoutOf(ctx_.doc)
                                                                 : model_.asked;
                model_.why.clear();
                if (reason == 4)
                    model_.why = "A ROTARY HAS NO TWO-STROKE";
                else if (reason == 1)
                    model_.why = "TWO OF ITS CYLINDERS FIRE TOGETHER";
                else if (reason == 2)
                    model_.why = "ITS ROTORS FIRE TOGETHER";
                else if (reason == 3)
                    model_.why = "A CYLINDER'S BANK IS OUTSIDE THE BANKS";
                else if (refused && model_.asked.custom && !model_.asked.ok)
                {
                    bool together = false;
                    for (int i = 0; i + 1 < model_.asked.n; ++i)
                        together = together || model_.asked.interval[static_cast<std::size_t>(i)] < 0.5;
                    model_.why = together ? (model_.asked.rotors > 0 ? "ITS ROTORS FIRE TOGETHER" : "TWO OF ITS CYLINDERS FIRE TOGETHER")
                                          : "A CYLINDER STANDS IN A BANK WITH NO ANGLE";
                }
                model_.cyl = cylinderOf(ctx_.doc, model_.layout);
                double lim = fieldValue(ctx_.doc, EF::limiter);
                limiterFromTelemetry_ = false;
                if (!std::isfinite(lim) || lim <= 0.0)
                {
                    lim = ctx_.live.get(kTelRedline);
                    limiterFromTelemetry_ = true;
                }
                if (taken(model_))   // (the build's own redline, at once: telemetry has the engine's before the change)
                    lim = runsTo(ctx_.doc, lim);
                model_.derived = derive(model_.layout, model_.cyl, lim);
                model_.size = sizeOf(ctx_.doc);
                model_.valves = sectionValves(ctx_.doc, model_.cyl.bore, ctx_.units);
                unitsSeen_ = ctx_.units.revision();
                model_.derived.displacement = model_.size.total;
                model_.liftIn = fieldValue(ctx_.doc, FieldPath{ "valve.inLift", "valve.intakeLift" });
                model_.liftEx = fieldValue(ctx_.doc, FieldPath{ "valve.exLift", "valve.exhaustLift" });
                // The lab's Scope gives a lift as a share of the taller of the two stages' cams (valvetrain.fm
                // liftIn: over max(A, B)), whichever stage is in: so the full lift it scales to is that taller one,
                // and stage B's taller lift is drawn taller (A's alone drew A short and B as A).
                const double labModel = fieldValue(ctx_.doc, FieldPath{ "valve.model", "" });
                if (!(std::isfinite(labModel) && labModel < 0.5))
                {
                    const double inB = fieldValue(ctx_.doc, FieldPath{ "valve.inLiftB", "" });
                    const double exB = fieldValue(ctx_.doc, FieldPath{ "valve.exLiftB", "" });
                    if (std::isfinite(inB) && (!std::isfinite(model_.liftIn) || inB > model_.liftIn))
                        model_.liftIn = inB;
                    if (std::isfinite(exB) && (!std::isfinite(model_.liftEx) || exB > model_.liftEx))
                        model_.liftEx = exB;
                }
                model_.referenceLift = std::isfinite(labModel) && labModel < 0.5;
                if (model_.referenceLift)
                    model_.liftIn = model_.liftEx = kNaN;
            }
            return model_;
        }

        void readScope()
        {
            auto get = [&](const char* name, std::vector<float>& out) {
                out.assign(1080, 0.0f);
                const int h = ctx_.scope.find(name);
                const int n = h < 0 ? 0 : ctx_.scope.read(h, out.data(), 1080);
                out.resize(static_cast<std::size_t>(std::max(0, n)));
                return n;
            };
            const int np = get(kScopePressure, sp_), nv = get(kScopeVolume, sv_);
            get(kScopeLiftIn, sli_);
            get(kScopeLiftEx, sle_);
            get("portIntake", spi_);   // a two-stroke's crankcase pressure (card T)
            scopeN_ = std::min(np, nv);
            // where each lift peaks (the cams' noses point down there)
            const auto peak = [](const std::vector<float>& v) {
                if (v.empty())
                    return kNaN;
                const auto it = std::max_element(v.begin(), v.end());
                return *it > 0.0f ? static_cast<double>(it - v.begin()) : kNaN;
            };
            inPeak_ = peak(sli_);
            exPeak_ = peak(sle_);
            // where each lift leaves its seat (the first degree above 0 after one at 0)
            const auto opens = [](const std::vector<float>& v) {
                const int n = static_cast<int>(v.size());
                for (int i = 0; i < n; ++i)
                    if (v[static_cast<std::size_t>(i)] > 0.0f && v[static_cast<std::size_t>((i + n - 1) % n)] <= 0.0f)
                        return static_cast<double>(i);
                return kNaN;
            };
            inOpens_ = opens(sli_);
            exOpens_ = opens(sle_);
            ++scopeVersion_;
        }
        // Scope array at a cylinder's angle (NaN when it has none)
        static double at(const std::vector<float>& v, double deg)
        {
            if (v.empty() || !std::isfinite(deg))
                return kNaN;
            const int n = static_cast<int>(v.size());
            const int i = static_cast<int>(std::floor(wrap(deg, static_cast<double>(n))));
            return v[static_cast<std::size_t>(std::clamp(i, 0, n - 1))];
        }

        double liveAngle() const
        {
            const double crank = ctx_.live.get(kTelCrank);
            if (!std::isfinite(crank))
                return kNaN;
            return wrap(crank, model().layout.cyc);
        }
        // Cylinder 1's angle into its cycle (0: its firing top dead centre), as the stage shows it.
        double stageAngle() const { return slow_ ? slowAngle_ : liveAngle(); }

        std::string paceText() const
        {
            char b[32];
            std::snprintf(b, sizeof b, paceShort_ ? "%.0f s" : "%.0f s a cycle", kPaces[paceIndex_]);
            return b;
        }

        // ---- the block from above ----------------------------------------------------------------------------------
        struct Bore
        {
            Point at;
            float r;
        };
        struct Throw
        {
            float x;
            double pin;
            std::string label;
        };
        struct BlockGeo
        {
            std::vector<Bore> bores;
            std::vector<Rect> decks;          // a bank's casting
            std::vector<float> rowY;          // each bank's row
            Rect area{}, pins{};
            std::vector<Throw> throws;
            float throwR = 12.0f;
            float d = 0.0f;
        };
        BlockGeo blockGeo(const Layout& l) const
        {
            BlockGeo g;
            const Rect in = inner(block_);
            // the block takes the panel's width (or its height), the crank's pins right under it, the two together
            // in the middle of the room under the panel's header line
            const float head = model().refused ? 46.0f : 22.0f, avail = in.h - head;
            const float pinsH = l.rotors > 0 ? 0.0f : std::min(84.0f, avail * 0.32f);
            g.area = { in.x, in.y + head, in.w, avail - pinsH };
            g.pins = { in.x, g.area.bottom(), in.w, pinsH };
            if (l.empty())
                return g;
            const float left = 46.0f, right = l.banks > 1 ? 52.0f : 8.0f;
            double span = 0.0;
            for (int c = 0; c < l.n; ++c)
                span = std::max(span, l.along[static_cast<std::size_t>(c)]);
            // the rows' offsets across, in bores (a bank leaning the crank's way is below: the engine's right)
            std::vector<double> f(static_cast<std::size_t>(l.banks), 0.0);
            double lo = 0.0, hi = 0.0;
            for (int b = 0; b < l.banks; ++b)
            {
                f[static_cast<std::size_t>(b)] = std::sin(l.bankAngle[static_cast<std::size_t>(b)] * kPi / 180.0) * 1.15;
                lo = std::min(lo, f[static_cast<std::size_t>(b)]);
                hi = std::max(hi, f[static_cast<std::size_t>(b)]);
            }
            const float rows = static_cast<float>(hi - lo) + 1.3f;   // the block's height in bores
            const float pitchRoom = (g.area.w - left - right) / static_cast<float>(span + 1.0);
            const float sizeH = (avail - pinsH - 8.0f) / rows;
            const float pitch = std::min(pitchRoom, sizeH / 0.84f);
            g.d = std::min(pitch * 0.84f, sizeH);
            if (l.rotors > 0)
                g.d = std::min(pitch * 0.8f, avail * 0.6f);
            const float blockH = l.rotors > 0 ? g.d * 1.5f : rows * g.d;
            const float groupH = blockH + (pinsH > 0.0f ? 8.0f + pinsH : 0.0f);
            const float top0 = in.y + head + std::max(0.0f, (avail - groupH) * 0.5f);
            g.area = { in.x, top0, in.w, blockH };
            g.pins = { in.x, g.area.bottom() + 8.0f, in.w, pinsH };
            const float x0 = g.area.x + left + (g.area.w - left - right - pitch * static_cast<float>(span + 1.0)) * 0.5f
                + pitch * 0.5f;
            const float cy = l.rotors > 0 ? g.area.centreY() - g.d * 0.15f : top0 + 0.65f * g.d - static_cast<float>(lo) * g.d;
            g.rowY.resize(static_cast<std::size_t>(l.banks));
            for (int b = 0; b < l.banks; ++b)
                g.rowY[static_cast<std::size_t>(b)] = cy + static_cast<float>(f[static_cast<std::size_t>(b)]) * g.d;
            for (int c = 0; c < l.n; ++c)
            {
                const auto i = static_cast<std::size_t>(c);
                const float x = x0 + static_cast<float>(l.along[i]) * pitch;
                const int b = std::clamp(l.bank[i], 0, l.banks - 1);
                g.bores.push_back({ { x, g.rowY[static_cast<std::size_t>(b)] }, g.d * 0.5f });
            }
            for (int b = 0; b < l.banks && l.rotors == 0; ++b)
            {
                float a = 1e9f, z = -1e9f;
                for (int c = 0; c < l.n; ++c)
                    if (l.bank[static_cast<std::size_t>(c)] == b)
                    {
                        a = std::min(a, g.bores[static_cast<std::size_t>(c)].at.x);
                        z = std::max(z, g.bores[static_cast<std::size_t>(c)].at.x);
                    }
                if (a > z)
                    continue;
                const float m = g.d * 0.62f, y = g.rowY[static_cast<std::size_t>(b)];
                g.decks.push_back({ a - m, y - m, z - a + 2 * m, 2 * m });
            }
            // the crank's throws: cylinders side by side on one pin share a throw
            if (l.rotors == 0)
            {
                std::vector<int> throwOf(static_cast<std::size_t>(l.n), -1);
                for (int c = 0; c < l.n; ++c)
                {
                    const auto i = static_cast<std::size_t>(c);
                    for (std::size_t t = 0; t < g.throws.size(); ++t)
                    {
                        const double dp = std::fabs(wrap(g.throws[t].pin - l.pin[i] + 180.0, 360.0) - 180.0);
                        const int first = [&] { for (int k = 0; k < c; ++k) if (throwOf[static_cast<std::size_t>(k)] == static_cast<int>(t)) return k; return -1; }();
                        if (dp < 0.5 && first >= 0 && std::fabs(l.along[static_cast<std::size_t>(first)] - l.along[i]) < 0.6)
                        {
                            throwOf[i] = static_cast<int>(t);
                            g.throws[t].x = (g.throws[t].x + g.bores[i].at.x) * 0.5f;
                            g.throws[t].label += " " + std::to_string(c + 1);
                            break;
                        }
                    }
                    if (throwOf[i] < 0)
                    {
                        throwOf[i] = static_cast<int>(g.throws.size());
                        g.throws.push_back({ g.bores[i].at.x, l.pin[i], std::to_string(c + 1) });
                    }
                }
                std::sort(g.throws.begin(), g.throws.end(), [](const Throw& a, const Throw& b) { return a.x < b.x; });
                // two at one place along the crank (a V4's, each cylinder its own pin) share the room of one, side by side
                float gap = pitch;
                int here = 1, most = 1;
                for (std::size_t t = 1; t < g.throws.size(); ++t)
                {
                    const float d = g.throws[t].x - g.throws[t - 1].x;
                    here = d < 12.0f ? here + 1 : 1;
                    most = std::max(most, here);
                    gap = d < 12.0f ? gap : std::min(gap, d);
                }
                g.throwR = std::clamp(gap * 0.4f / static_cast<float>(most), 6.0f, std::min(24.0f, g.pins.h * 0.26f));
                std::vector<float> at, size;
                for (const Throw& t : g.throws)
                {
                    at.push_back(t.x);
                    size.push_back(std::max(2.0f * g.throwR + 2.0f, 6.0f * static_cast<float>(t.label.size()) + 1.0f));
                }
                if (partRow(at, size, g.pins.x, g.pins.right()))
                    for (std::size_t t = 0; t < at.size(); ++t)
                        g.throws[t].x = at[t];
            }
            return g;
        }

        // How lit a cylinder is: 1 as it fires, falling to 0 a third of the way down its power stroke.
        static double glowOf(const Layout& l, int c, double a1)
        {
            if (!std::isfinite(a1))
                return 0.0;
            const double ca = l.cylinderAngle(c, a1);
            const double span = l.rotors > 0 ? 180.0 : 120.0;
            return ca < span ? 1.0 - ca / span : 0.0;
        }
        // The cylinder that fired last (-1: no angle).
        static int firingNow(const Layout& l, double a1)
        {
            if (!std::isfinite(a1) || l.empty())
                return -1;
            int best = 0;
            for (int c = 1; c < l.n; ++c)
                if (l.cylinderAngle(c, a1) < l.cylinderAngle(best, a1))
                    best = c;
            return best;
        }

        static Rect inner(const Rect& r) { return { r.x + lk::kPad, r.y + 26.0f, r.w - 2 * lk::kPad, r.h - 26.0f - lk::kPad }; }

        void drawBlock(Canvas& c, const lk::Palette& p, const Model& m, double a1) const
        {
            const Layout& l = m.layout;
            const bool sel = ctx_.selection.path() == "engine.layout";
            lk::region(c, p, block_, "BLOCK FROM ABOVE", sel);
            const Rect in = inner(block_);
            if (l.empty())
            {
                lk::placeholder(c, p, in, "NO LAYOUT", "This build has no engine.layout field yet, and no custom "
                                                       "cylinders: the block is drawn once it has.");
                return;
            }
            // the layout in words, and which cylinder fires now
            char head[96];
            std::snprintf(head, sizeof head, "%s, %d %s", l.name.c_str(), l.rotors > 0 ? l.rotors : l.n,
                          l.rotors > 0 ? (l.rotors == 1 ? "rotor" : "rotors") : (l.n == 1 ? "cylinder" : "cylinders"));
            // the displacement beside it, as the model works it out (sizeOf), in litres and cc; shorter where the line
            // would reach FIRING (the cc, then the litres, left out)
            const int nowFiring = firingNow(l, a1);
            std::string firesText = nowFiring < 0 ? "-" : std::to_string(nowFiring + 1);
            if (l.rotors > 0 && nowFiring >= 0)
                firesText = "rotor " + std::to_string(nowFiring / 3 + 1) + ", face " + std::to_string(nowFiring % 3 + 1);
            const float room = in.w - c.textWidth(firesText.c_str(), lk::kNumberS) - c.textWidth("FIRING", lk::kCaps) - 20.0f;
            std::string headText = head;
            if (m.size.known())
            {
                char full[48], litres[24];
                std::snprintf(full, sizeof full, " . %.2f L (%.0f cc)", m.size.total * 1000.0, m.size.total * 1.0e6);
                std::snprintf(litres, sizeof litres, " . %.2f L", m.size.total * 1000.0);
                for (const char* add : { full, litres })
                    if (c.textWidth((std::string(head) + add).c_str(), lk::kNumberS) <= room)
                    {
                        headText += add;
                        break;
                    }
            }
            put(c, headText, in.x, in.y - 2.0f, lk::kNumberS, p.value);
            const int now = firingNow(l, a1);
            std::string fires = now < 0 ? "-" : std::to_string(now + 1);
            if (l.rotors > 0 && now >= 0)
                fires = "rotor " + std::to_string(now / 3 + 1) + ", face " + std::to_string(now % 3 + 1);
            const float fw = c.textWidth(fires.c_str(), lk::kNumberS);
            put(c, fires, in.right(), in.y - 2.0f, lk::kNumberS, now < 0 ? p.dim : p.hot, Align::right);
            put(c, "FIRING", in.right() - fw - 6.0f, in.y + 1.0f, lk::kCaps, p.label, Align::right);
            if (m.refused)
            {
                // the simulator refused the custom layout: the block shows the dial's, which is what runs
                put(c, m.rotaryKept ? "TWO-STROKE REFUSED: THE ROTARY RUNS" : "CUSTOM LAYOUT REFUSED: THE DIAL'S RUNS", in.x, in.y + 14.0f,
                    lk::kCaps, p.warning);
                if (!m.why.empty())
                    put(c, m.why, in.x, in.y + 27.0f, lk::kCaps, p.warning);
            }
            else if (!l.ok)
                put(c, "TWO CYLINDERS FIRE TOGETHER", in.x, in.y + 14.0f, lk::kCaps, p.warning);

            const BlockGeo g = blockGeo(l);
            // the front, and the crank's line under the block
            put(c, "FRONT", g.area.x, c.capCentreTop(g.area.centreY(), lk::kCaps), lk::kCaps, p.label);
            if (!g.bores.empty())
            {
                const float y = g.rowY.empty() ? g.area.centreY() : (g.rowY.front() + g.rowY.back()) * 0.5f;
                c.segment(g.area.x + 40.0f, y, g.bores.back().at.x + g.d, y, 1.0f, p.faint);
            }
            for (const Rect& d : g.decks)
                c.rrect(d.x, d.y, d.w, d.h, std::min(10.0f, d.h * 0.3f), p.raised, 1.0f, p.edge);
            if (l.banks > 1)
                drawBanks(c, p, l, g, { in.x, in.y + 22.0f, in.w, g.pins.y - in.y - 22.0f });
            const int selCyl = selectedCylinder();
            const std::string& hov = ctx_.selection.hovered();
            if (l.rotors > 0)
            {
                // a rotary: each rotor a housing, its three faces round it, turning a third as fast as the shaft
                for (int r = 0; r < l.rotors; ++r)
                {
                    const Bore& b0 = g.bores[static_cast<std::size_t>(3 * r)];
                    const float R = g.d * 0.5f;
                    c.rrect(b0.at.x - R, b0.at.y - R * 0.86f, 2 * R, 1.72f * R, R * 0.7f, p.raised, 1.0f, p.edge);
                    put(c, "ROTOR " + std::to_string(r + 1), b0.at.x, b0.at.y + R + 6.0f, lk::kCaps, p.label, Align::centre);
                    for (int f = 0; f < 3; ++f)
                    {
                        const int cyl = 3 * r + f;
                        const double turn = std::isfinite(a1) ? (a1 + l.fire[static_cast<std::size_t>(3 * r)]) / 3.0 : 0.0;
                        const Point at = polar(b0.at, turn + 120.0 * f, R * 0.5);
                        const double gl = glowOf(l, cyl, a1);
                        const float fr = R * 0.3f;
                        c.disc(at.x, at.y, fr, Palette_mix(p, gl), 1.25f, gl > 0.0 ? p.hot : p.edge);
                        putCentred(c, std::to_string(f + 1), at.x, at.y, lk::kCaps, gl > 0.5 ? p.value : p.text);
                    }
                }
                return;
            }
            for (int cyl = 0; cyl < l.n; ++cyl)
            {
                const Bore& b = g.bores[static_cast<std::size_t>(cyl)];
                const double gl = glowOf(l, cyl, a1);
                const Col fill = Palette_mix(p, gl);
                c.disc(b.at.x, b.at.y, b.r, fill, gl > 0.0 ? 2.0f : 1.25f, gl > 0.0 ? p.hot : p.edge);
                if (b.r > 9.0f)
                    putCentred(c, std::to_string(cyl + 1), b.at.x, b.at.y, b.r > 15.0f ? lk::kNumberS : lk::kCaps,
                               gl > 0.4 ? p.value : p.text);
                const bool isSel = cyl == selCyl, isHov = hov == cylinderPath(cyl);
                if (isSel || isHov)
                    c.disc(b.at.x, b.at.y, b.r + 4.0f, kClear, isSel ? lk::kDiagram.selectRing : 1.0f,
                           isSel ? p.selected : p.dim);
            }
            // the crank's pins, from the front: each throw's circle, its pin where the crank has it now
            if (g.pins.h > 30.0f && !g.throws.empty())
            {
                put(c, std::isfinite(a1) ? "CRANK PINS, FROM THE FRONT" : "CRANK PINS AT CRANK 0: NO ANGLE", g.pins.x, g.pins.y + 2.0f,
                    lk::kCaps, p.label);
                const double theta = (std::isfinite(a1) ? a1 : 0.0) + l.bankAngle[static_cast<std::size_t>(l.bank[0])];
                const float cy = g.pins.y + 18.0f + g.throwR;
                for (const Throw& t : g.throws)
                {
                    const Point ctr{ t.x, cy };
                    c.disc(ctr.x, ctr.y, g.throwR, kClear, 1.0f, p.edge);
                    const Point pin = polar(ctr, t.pin + theta, g.throwR * 0.72);
                    c.segment(ctr.x, ctr.y, pin.x, pin.y, std::max(2.0f, g.throwR * 0.28f), p.dim);
                    c.disc(ctr.x, ctr.y, std::max(1.5f, g.throwR * 0.16f), p.label);
                    c.disc(pin.x, pin.y, std::max(2.0f, g.throwR * 0.26f), p.value);
                    put(c, t.label, ctr.x, cy + g.throwR + 4.0f, lk::kUnit, p.text, Align::centre);
                }
            }
        }

        // Each bank's name and lean at the right of its row. Rows too close for that part them (a narrow angle, a W); more than
        // the room holds so are a line each, the letter and the degrees.
        static void drawBanks(Canvas& c, const lk::Palette& p, const Layout& l, const BlockGeo& g, const Rect& room)
        {
            std::vector<int> order(static_cast<std::size_t>(l.banks));
            for (int b = 0; b < l.banks; ++b)
                order[static_cast<std::size_t>(b)] = b;
            std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return g.rowY[static_cast<std::size_t>(a)] < g.rowY[static_cast<std::size_t>(b)]; });
            std::vector<float> at;
            for (const int b : order)
                at.push_back(g.rowY[static_cast<std::size_t>(b)]);
            const bool two = partRow(at, std::vector<float>(at.size(), 29.0f), room.y, room.bottom());
            if (!two && !partRow(at, std::vector<float>(at.size(), 12.0f), room.y, room.bottom()))
                return;
            const float x = g.area.right() - 48.0f;
            for (int b = 0; b < l.banks; ++b)
            {
                const float y = at[static_cast<std::size_t>(std::find(order.begin(), order.end(), b) - order.begin())];
                char ang[24];
                std::snprintf(ang, sizeof ang, "%+.1f", l.bankAngle[static_cast<std::size_t>(b)]);
                std::string s(ang);
                if (s.size() > 2 && s.compare(s.size() - 2, 2, ".0") == 0)
                    s.erase(s.size() - 2);
                if (two)
                {
                    put(c, bankName(b), x, y - 11.0f, lk::kCaps, p.label);
                    put(c, s + " deg", x, y + 2.0f, lk::kUnit, p.dim);
                }
                else
                    put(c, bankName(b).substr(5) + " " + s, x, y - 5.0f, lk::kUnit, p.dim);
            }
        }

        static std::string pistonSpeedText(double ms, bool imperial)
        {
            return std::isfinite(ms) ? fmt(imperial ? ms * 196.850394 : ms, imperial ? "%.0f" : "%.1f") : std::string("-");
        }

        static Col Palette_mix(const lk::Palette& p, double glow)
        {
            return glow > 0.0 ? lk::Palette::mix(p.raised, p.hot, static_cast<float>(0.25 + 0.75 * glow)) : p.panel;
        }
        static std::string cylinderPath(int c) { return "engine.cylinder[" + std::to_string(c) + "]"; }

        // ---- derived numbers ---------------------------------------------------------------------------------------
        void drawDerived(Canvas& c, const lk::Palette& p, const Model& m) const
        {
            lk::region(c, p, derived_, compact_ ? "" : "DERIVED FROM THE BUILD");
            const Rect in = inner(derived_);
            const Derived& d = m.derived;
            const Units& u = ctx_.units;
            // a piston's speed is quoted in m/s, or ft/min where road speeds are in mph
            const bool imperial = std::string_view(u.unit(Quantity::speed).name) == "mph";
            const auto number = [&](Quantity q, double si) { return std::isfinite(si) ? u.number(q, si) : std::string("-"); };
            // (how each is worked out: the first of its wordings that its column holds)
            std::vector<std::string> lim{ "at the limiter" };
            if (std::isfinite(d.limiter))
            {
                const std::string at = "at " + u.format(Quantity::rotation, d.limiter, 0), of = limiterFromTelemetry_ ? " (redline)" : "";
                lim = { "2 S N, " + at + of, at + of, at };
            }
            struct Cell
            {
                const char* label;
                std::string value;
                std::string unit;
                std::vector<std::string> how;
            };
            const Cell cells[] = {
                { "DISPLACEMENT", number(Quantity::volume, d.displacement), u.unit(Quantity::volume).name,
                  { m.size.kind == SizeKind::rotary ? std::to_string(m.size.count) + " rotors x a chamber"
                                                    : std::to_string(m.size.count) + " x pi/4 B^2 S" } },
                { "BORE / STROKE", fmt(d.boreStroke, "%.2f"), "", { d.boreStroke > 1.0 ? "oversquare" : d.boreStroke < 1.0 ? "undersquare" : "B / S" } },
                { "ROD / STROKE", fmt(d.rodRatio, "%.2f"), "", m.cyl.rodDerived ? std::vector<std::string>{ "rod 3.3 r, the reference's", "rod 3.3 r" } : std::vector<std::string>{ "L / S" } },
                { "MEAN PISTON SPEED", pistonSpeedText(d.pistonSpeed, imperial), imperial ? "ft/min" : "m/s", lim },
                { "COMPRESSION", fmt(d.compression, "%.1f"), ": 1", { "the build's ratio" } },
                { m.size.kind == SizeKind::rotary ? "A CHAMBER" : "SWEPT A CYLINDER", number(Quantity::volume, m.size.swept),
                  u.unit(Quantity::volume).name,
                  { m.size.kind == SizeKind::rotary ? "the size dial over two" : m.size.byBoreStroke ? "pi/4 B^2 S" : "from size and B / S" } },
            };
            const int cols = in.w > 420.0f ? 3 : 2;
            const int rows = (static_cast<int>(std::size(cells)) + cols - 1) / cols;
            const float cw = in.w / static_cast<float>(cols), rh = std::min(64.0f, in.h / static_cast<float>(rows));
            for (int i = 0; i < static_cast<int>(std::size(cells)); ++i)
            {
                const float x = in.x + cw * static_cast<float>(i % cols), y = in.y + 4.0f + rh * static_cast<float>(i / cols);
                const Cell& k = cells[i];
                stage::readout(c, p, x, y, k.label, k.value, k.unit, lk::kNumberM);
                const float room = i % cols == cols - 1 ? cw : cw - 6.0f;
                const auto how = std::find_if(k.how.begin(), k.how.end(), [&](const std::string& w) { return c.textWidth(w.c_str(), lk::kUnit) <= room; });
                if (rh > 52.0f && how != k.how.end())
                    put(c, *how, x, y + 38.0f, lk::kUnit, p.dim);
            }
        }

        // ---- one cylinder in section -------------------------------------------------------------------------------
        void drawSection(Canvas& c, const lk::Palette& p, const Model& m, double a1) const
        {
            const Layout& l = m.layout;
            const int cylSel = selectedCylinder();
            const int cyl = cylSel >= 0 && cylSel < l.n ? cylSel : 0;
            const bool sel = ctx_.selection.path() == "engine.bore";
            char title[48];
            std::snprintf(title, sizeof title, "CYLINDER %d IN SECTION", cyl + 1);
            lk::region(c, p, section_, title, sel);
            const Rect in = inner(section_);
            // what drives it, in words
            const char* mode = slow_ ? "SLOW: THE SCOPE'S LAST CYCLE" : "LIVE: THE CRANK AS IT TURNS";
            put(c, mode, in.x, in.y + 30.0f, lk::kCaps, slow_ ? p.selected : p.label);
            if (!slow_ && !std::isfinite(liveAngle()))
                put(c, "NO CRANK ANGLE: AT REST AT TDC", in.x, in.y + 43.0f, lk::kCaps, p.dim);
            else if (cyl != 0)
                put(c, "CYLINDER 1'S SCOPE, AT ITS ANGLE", in.x, in.y + 43.0f, lk::kCaps, p.dim);

            // (a line more under the readouts for stage B's reason, when the build has two stages)
            const Stages stg = stagesNow();
            const bool byHand = taken(m);   // the pilot's: dimensioned, to be taken by hand
            const Rect draw = sectionRoom(m, stg.on);
            const Cylinder& cy = m.cyl;
            // the valves' sizes, under the words above when there are any
            if (float x = in.x; valvesSaid(m))
                for (const SectionValves::Word& w : m.valves.words)
                {
                    using Ink = SectionValves::Word::Ink;
                    put(c, w.text, x, in.y + 43.0f + secondLine(), lk::kCaps,
                        w.ink == Ink::stated ? p.text : w.ink == Ink::own ? p.dim : w.ink == Ink::doubt ? p.warning : p.label);
                    x += c.textWidth(w.text.c_str(), lk::kCaps);
                }
            if (l.rotors > 0 || !cy.known())
            {
                lk::placeholder(c, p, draw, l.rotors > 0 ? "A ROTARY" : "NO CYLINDER YET",
                                l.rotors > 0 ? "A rotary has no piston to cut through: its faces are on the block."
                                             : "The bore and stroke are not in this build yet.");
                return;
            }
            if (l.twoStroke)
            {
                drawTwoStrokeSection(c, p, m, a1, cyl, in, draw);
                return;
            }
            const double ca = std::isfinite(a1) ? l.cylinderAngle(cyl, a1) : 0.0;   // at rest: top dead centre
            const Proportions pr = proportionsOf(cy);
            const double B = pr.B, r = pr.r, L = pr.L, clear = pr.clear;
            const double stems = pr.stems, head = pr.head, pinDown = pr.pinDown, skirt = pr.skirt;
            const Fit fit = byHand ? (holding_ ? fit_ : fitNow(m)) : fitOf(pr, draw, 30.0, 78.0);
            const double k = fit.k;
            const float cx = fit.cx;
            // (held: top dead centre stands still, and what is above it moves)
            const float top = byHand && holding_ ? fit.tdc - static_cast<float>((stems + head + clear) * k) : fit.top;
            const float headTop = top + static_cast<float>(stems * k), headBot = headTop + static_cast<float>(head * k);
            const float crownTdc = headBot + static_cast<float>(clear * k);
            const float crown = crownTdc + static_cast<float>(pistonDrop(ca, r, L) * k);
            const float crankY = crownTdc + static_cast<float>((pinDown + L + r) * k);
            const float hb = static_cast<float>(B * 0.5 * k), wall = std::max(4.0f, static_cast<float>(0.16 * B * k));
            const float linerBot = crownTdc + static_cast<float>((2.0 * r + skirt) * k);

            if (byHand)
                c.pushClip({ in.x, draw.y - 4.0f, in.w, draw.h + 8.0f });   // (held, a part may outgrow the room until it is let go)
            // the block's walls and the head
            c.rrect(cx - hb - wall, headBot, wall, linerBot - headBot, 2.0f, p.raised, 1.0f, p.edge);
            c.rrect(cx + hb, headBot, wall, linerBot - headBot, 2.0f, p.raised, 1.0f, p.edge);
            c.rrect(cx - hb - wall, headTop, 2 * (hb + wall), headBot - headTop, 3.0f, p.raised, 1.0f, p.edge);
            // the gas, tinted by its pressure (the number beside it)
            const bool turning = std::isfinite(a1);   // no angle: drawn at rest at TDC, nothing read
            const double pa = turning && scopeFits(m) ? at(sp_, ca) : kNaN;
            const Col gas = std::isfinite(pa) ? p.over(p.pressure(pa, 101325.0, 5.0e6), 0.55f) : p.panel;
            c.rrect(cx - hb + 1.0f, headBot, 2 * hb - 2.0f, std::max(1.0f, crown - headBot), 0.0f, gas);
            // the ports through the head, each in its gas's ink, faintly
            const Col inInk = p.cold, exInk = p.hot;
            const SectionValves& sv = m.valves;
            const float vxIn = cx - static_cast<float>(sv.xIn * k), vxEx = cx + static_cast<float>(sv.xEx * k);
            const float portY = headTop + (headBot - headTop) * 0.3f, portH = headBot - portY - 1.0f;
            c.rrect(cx - hb - wall + 1.0f, portY, vxIn - (cx - hb - wall) + 4.0f, portH, 3.0f, p.over(inInk, 0.25f));
            c.rrect(vxEx - 4.0f, portY, cx + hb + wall - vxEx + 3.0f, portH, 3.0f, p.over(exInk, 0.25f));
            // the valves: intake at the left (cold), exhaust at the right (hot), each lifted by the Scope's curve, its
            // head opening into the chamber; over each stem its cam, turning at half the crank's speed
            const double inSlide = eventShift(kTelIvo, inOpens_), exSlide = eventShift(kTelEvo, exOpens_);
            const bool fits = scopeFits(m);
            const double li = turning && fits ? at(sli_, ca - inSlide) : kNaN, le = turning && fits ? at(sle_, ca - exSlide) : kNaN;
            const float rb = std::max(4.0f, static_cast<float>(0.09 * B * k));
            const auto valve = [&](float vx, double dia, double lift01, double fullLift, double peakDeg, Col ink) {
                const double full = std::isfinite(fullLift) ? fullLift : 0.26 * dia;   // to scale when the build says
                const float fullPx = static_cast<float>(full * k);
                const float lift = std::isfinite(lift01) ? static_cast<float>(lift01) * fullPx : 0.0f;
                const float hw = static_cast<float>(dia * 0.5 * k), face = std::max(3.0f, static_cast<float>(0.05 * B * k));
                const float faceY = headBot - face + lift, neckY = faceY - static_cast<float>(0.1 * B * k);
                const float camY = top + rb + 2.0f;
                c.segment(vx, camY + rb + lift, vx, faceY, std::max(2.0f, static_cast<float>(0.06 * B * k)), ink);
                c.segment(vx, neckY, vx - hw * 0.8f, faceY, 2.0f, ink);
                c.segment(vx, neckY, vx + hw * 0.8f, faceY, 2.0f, ink);
                c.rrect(vx - hw, faceY, 2 * hw, face, std::min(2.0f, face * 0.5f), ink);
                // the lobe: its base circle and its nose, pointing down at full lift
                if (std::isfinite(peakDeg))
                {
                    const double phi = 180.0 + (ca - peakDeg) * 0.5;
                    const Point nose = polar({ vx, camY }, phi, rb + fullPx - rb * 0.45f);
                    c.segment(vx, camY, nose.x, nose.y, rb * 0.9f, p.label);
                }
                c.disc(vx, camY, rb, p.label);
                c.disc(vx, camY, std::max(1.5f, rb * 0.25f), p.panel);
            };
            valve(vxIn, sv.dIn, li, m.liftIn, inPeak_ + inSlide, inInk);
            valve(vxEx, sv.dEx, le, m.liftEx, exPeak_ + exSlide, exInk);
            // each valve's name in its port, or over the cams when the port is too narrow for it
            const float inRoom = vxIn - static_cast<float>(0.5 * sv.dIn * k) - (cx - hb - wall) - 6.0f;
            const float exRoom = (cx + hb + wall) - (vxEx + static_cast<float>(0.5 * sv.dEx * k)) - 6.0f;
            const float nameY = portH >= 12.0f ? c.capCentreTop(portY + portH * 0.5f, lk::kCaps) : top - 14.0f;
            const bool inPort = portH >= 12.0f && inRoom >= c.textWidth("INTAKE", lk::kCaps);
            const bool exPort = portH >= 12.0f && exRoom >= c.textWidth("EXHAUST", lk::kCaps);
            // (over a bore narrower than the two of them, each from the middle out)
            const float inWide = c.textWidth("INTAKE", lk::kCaps), exWide = c.textWidth("EXHAUST", lk::kCaps);
            float inX = cx - hb - wall + 4.0f, exX = cx + hb + wall - 4.0f;
            if (inPort == exPort && inX + inWide + 2.0f > exX - exWide)
            {
                inX = cx - 3.0f - inWide;
                exX = cx + 3.0f + exWide;
            }
            put(c, "INTAKE", inX, inPort ? nameY : top - 14.0f, lk::kCaps, inInk);
            put(c, "EXHAUST", exX, exPort ? nameY : top - 14.0f, lk::kCaps, exInk, Align::right);
            // the spark plug, and the spark at the ECU's advance (a burst and a word)
            const float plugW = std::max(3.0f, static_cast<float>(0.05 * B * k)), plugX = cx + static_cast<float>(sv.plug * k);
            c.segment(plugX, headTop - static_cast<float>(0.06 * B * k), plugX, headBot + 1.0f, plugW, p.label);
            const double adv = ctx_.live.get(kTelAdvance);
            const double fromSpark = std::isfinite(adv) ? wrap(ca - (l.cyc - adv), l.cyc) : kNaN;
            if (turning && std::isfinite(fromSpark) && fromSpark < 14.0)
            {
                const float sp = std::max(5.0f, static_cast<float>(0.07 * B * k));
                for (int i = 0; i < 6; ++i)
                {
                    const Point a = polar({ plugX, headBot + 3.0f }, 90.0 + i * 36.0, sp * 0.4);
                    const Point b = polar({ plugX, headBot + 3.0f }, 90.0 + i * 36.0, sp * 1.3);
                    c.segment(a.x, a.y, b.x, b.y, 1.5f, p.warning);
                }
                put(c, "SPARK", plugX + 6.0f, headBot + 4.0f + sp, lk::kCaps, p.warning);
            }
            // TDC and BDC beside the bore: the stroke
            const float crownBdc = crownTdc + static_cast<float>(2.0 * r * k);
            for (const auto& [y, word] : { std::pair{ crownTdc, "TDC" }, std::pair{ crownBdc, "BDC" } })
            {
                c.segment(cx - hb - wall - 8.0f, y, cx - hb - wall - 2.0f, y, 1.0f, p.label);
                // (dimensioned, the words stand clear of the line out to the stroke's)
                const float wordY = c.capCentreTop(y, lk::kCaps) + (!byHand ? 0.0f : y == crownTdc ? -8.0f : 11.0f);
                put(c, word, cx - hb - wall - 10.0f, wordY, lk::kCaps, p.label, Align::right);
            }
            // the piston, its rings and pin; the rod; the crank
            const float pinY = crown + static_cast<float>(pinDown * k);
            const double th = ca * kPi / 180.0;
            const Point crankPin{ cx + static_cast<float>(r * k * std::sin(th)), crankY - static_cast<float>(r * k * std::cos(th)) };
            const float web = static_cast<float>(r * k);
            c.arc({ cx, crankY }, web * 0.78f, arcAngle(ca + 180.0 - 60.0), arcAngle(ca + 180.0 + 60.0),
                  std::max(4.0f, web * 0.55f), p.raised);
            c.disc(cx, crankY, web, kClear, 1.0f, p.edge);
            c.segment(cx, crankY, crankPin.x, crankPin.y, std::max(4.0f, static_cast<float>(0.2 * B * k)), p.dim);
            c.disc(cx, crankY, std::max(3.0f, web * 0.3f), p.label);
            c.segment(cx, pinY, crankPin.x, crankPin.y, std::max(4.0f, static_cast<float>(0.13 * B * k)),
                      lk::Palette::mix(p.raised, p.text, 0.55f));
            c.disc(crankPin.x, crankPin.y, std::max(3.0f, static_cast<float>(0.11 * B * k)), p.text);
            c.rrect(cx - hb + 2.0f, crown, 2 * hb - 4.0f, static_cast<float>(skirt * k), 3.0f, p.raised, 1.0f, p.edge);
            for (int i = 1; i <= 2; ++i)
                c.hairlineH(cx - hb + 3.0f, crown + static_cast<float>(0.05 * B * k) * static_cast<float>(i) + 1.0f, 2 * hb - 6.0f, p.dim);
            c.disc(cx, pinY, std::max(2.5f, static_cast<float>(0.09 * B * k)), p.label);
            if (byHand)
            {
                if (holding_)
                    drawGhost(c, p, fit);
                c.popClip();   // (the dimensions, their numbers and the grips are the handles', drawn over the stage)
                if (const Rect n = handles_->numberRect(compH_); !n.isEmpty() && handles_->hot() != compH_ && n.right() + 2.0f + c.textWidth(": 1", lk::kUnit) <= section_.right() - 4.0f)
                    put(c, ": 1", n.right() + 2.0f, c.capCentreTop(n.centreY(), lk::kUnit), lk::kUnit, p.label);
            }

            // beside the bore: the gas's pressure and the valves' lifts, each in its valve's ink
            const Units& u = ctx_.units;
            const float rx = std::max(cx + hb + wall + 10.0f, byHand ? exX + 8.0f : 0.0f);   // (by hand it is level with EXHAUST, which a narrow bore puts past the wall)
            const float gy = byHand ? top - 10.0f : std::max(headTop, (headBot + crown) * 0.5f - 16.0f);   // (the rod's line is there)
            const std::string pv = std::isfinite(pa) ? u.number(Quantity::pressure, pa) : "-";
            const std::string pvUnit = std::isfinite(pa) ? u.unit(Quantity::pressure).name : "";
            if (const Rect n = byHand ? handles_->numberRect(compH_) : Rect{}; !n.isEmpty() && gy + 30.0f > n.y)
            {
                // (by hand, over a small head: a line of its own, clear of the compression's number under it)
                const float ly = std::min(gy, n.y - 13.0f), vx = rx + c.textWidth("GAS", lk::kCaps) + 6.0f;
                put(c, "GAS", rx, ly, lk::kCaps, p.label);
                put(c, pv, vx, ly - 2.0f, lk::kNumberS, p.value);
                put(c, pvUnit, vx + c.textWidth(pv.c_str(), lk::kNumberS) + 4.0f, ly, lk::kUnit, p.label);
            }
            else
                stage::readout(c, p, rx, gy, "GAS", pv, pvUnit, lk::kNumberS);
            const auto liftText = [&](double f, double full) -> std::pair<std::string, std::string> {
                if (!std::isfinite(f))
                    return { "-", "" };
                if (std::isfinite(full))
                    return { u.number(Quantity::length, f * full), u.unit(Quantity::length).name };
                return { fmt(f * 100.0, "%.0f"), "%" };
            };
            const auto [lin, lunit] = liftText(li, m.liftIn);
            const auto [lex, eunit] = liftText(le, m.liftEx);

            // where in the cycle and which stroke; the geometry it is drawn from (to scale with each other)
            const float ry = draw.bottom() + 6.0f;
            const float colW = in.w / 3.0f;
            const std::string ang = std::isfinite(a1) ? fmt(ca, "%.0f") : "-";
            stage::readout(c, p, in.x, ry, "ANGLE", ang, "deg", lk::kNumberS);
            stage::readout(c, p, in.x + colW, ry, "STROKE", std::isfinite(a1) ? strokeName(ca, false) : "-", "", lk::kNumberS);
            stage::readout(c, p, in.x + 2 * colW, ry, "SPARK", std::isfinite(adv) ? fmt(adv, "%.0f") : "-", "BTDC", lk::kNumberS);
            // Under the Reference model no lift figure: the valves move by the simulator's share at a nominal height,
            // and the words say there is no number (the lead, 26 Nov, X-050: not the lab's lift, not the bare shape).
            if (m.referenceLift)
                put(c, "NO LIFT FIGURE UNDER THE REFERENCE MODEL", in.x, ry + 36.0f, lk::kCaps, p.label);
            else
            {
                stage::readout(c, p, in.x, ry + 36.0f, "IN LIFT", lin, lunit, lk::kNumberS, lin == "-" ? kClear : inInk);
                stage::readout(c, p, in.x + colW, ry + 36.0f, "EX LIFT", lex, eunit, lk::kNumberS, lex == "-" ? kClear : exInk);
            }
            // two-stage cams: the stage in use, in words, as VALVES names it; and why B is not in when the speed
            // asks for it, in VALVES' words
            if (stg.on)
            {
                stage::readout(c, p, in.x + 2 * colW, ry + 36.0f, "CAM", stg.text, "", lk::kNumberS);
                if (!stg.why.empty())
                    put(c, stg.why, in.x, ry + (byHand ? 110.0f : 92.0f), lk::kCaps, p.warning);
            }
            if (byHand)
            {
                drawFigures(c, m, p, in, ry + 72.0f);
                return;
            }
            const std::string geo = u.number(Quantity::length, B) + " x " + u.number(Quantity::length, 2.0 * r) + ", rod "
                + u.number(Quantity::length, L) + " " + u.unit(Quantity::length).name;
            put(c, "BORE X STROKE", in.x, ry + 76.0f, lk::kCaps, p.label);
            put(c, geo, in.x + c.textWidth("BORE X STROKE", lk::kCaps) + 10.0f, ry + 75.0f, lk::kBody, p.value);
        }

        // ---- the section's proportions and scale ------------------------------------------------------------------
        // The parts drawn, m: the cylinder's own sizes, the rest in shares of its bore.
        struct Proportions
        {
            double B = 0, r = 0, L = 0, clear = 0;
            double stems = 0, head = 0, pinDown = 0, skirt = 0;
            double total = 0, wide = 0;
        };
        static Proportions proportionsOf(const Cylinder& cy)
        {
            Proportions g;
            g.B = cy.bore;
            g.r = cy.radius();
            g.L = std::isfinite(cy.rod) ? cy.rod : 3.3 * g.r;
            const double cr = std::isfinite(cy.compression) && cy.compression > 1.05 ? cy.compression : 10.0;
            g.clear = 2.0 * g.r / (cr - 1.0);   // the clearance volume as a height in the bore
            g.stems = 0.42 * g.B;
            g.head = 0.22 * g.B;
            g.pinDown = 0.38 * g.B;
            g.skirt = 0.62 * g.B;
            const double below = 0.2 * g.B;
            g.total = g.stems + g.head + g.clear + g.pinDown + g.L + 2.0 * g.r + below;
            g.wide = g.B * 1.40;
            return g;
        }
        struct Fit
        {
            double k = 0.0;                          // px a metre, the same both ways
            float cx = 0.0f, top = 0.0f, tdc = 0.0f;   // the bore's axis, the drawing's top, the crown at top dead centre
        };
        // As large as the panel allows, with `left` px beside it for TDC (and the stroke's dimension), `right` for the
        // gas's number (and the rod's), and the valves' names over the cams.
        static Fit fitOf(const Proportions& g, const Rect& draw, double left, double right)
        {
            Fit f;
            f.k = std::min((draw.w - left - right) / g.wide, (draw.h - 16.0) / g.total);
            const float l = static_cast<float>(left), r = static_cast<float>(right);
            f.cx = std::floor(draw.x + l + (draw.w - l - r) * 0.5f);
            f.top = draw.y + 16.0f + static_cast<float>((draw.h - 16.0 - g.total * f.k) * 0.5);
            f.tdc = f.top + static_cast<float>((g.stems + g.head + g.clear) * f.k);
            return f;
        }
        // The drawing's room in the section: under it the readouts, a line more for stage B's reason; the pilot's
        // figures are taller than the line of sizes they stand in for.
        Rect sectionRoom(const Model& m, bool stages) const
        {
            const Rect in = inner(section_);
            const float under = (stages && !m.layout.twoStroke ? 114.0f : 98.0f) + (taken(m) ? 14.0f : 0.0f);
            const float over = 56.0f + (valvesSaid(m) ? secondLine() : 0.0f);
            return { in.x, in.y + over, in.w, in.h - over - under };
        }
        // Whether the section says its valves' sizes, and how far under their usual line: another line has it when there is no crank
        // angle or a cylinder other than the first is shown (drawSection).
        static bool valvesSaid(const Model& m) { return m.layout.rotors == 0 && !m.layout.twoStroke && m.cyl.known() && !m.valves.words.empty(); }
        float secondLine() const
        {
            const int cyl = selectedCylinder();
            return (!slow_ && !std::isfinite(liveAngle())) || (cyl > 0 && cyl < model().layout.n) ? 13.0f : 0.0f;
        }

        // ---- the cylinder taken by hand (the pilot, docs/handoffs/ie3.md) ------------------------------------------
        // Whether this section is dimensioned: the pilot's, of a four-stroke piston engine.
        bool taken(const Model& m) const
        {
            return pilot_ && m.layout.rotors == 0 && !m.layout.twoStroke && m.cyl.known();
        }
        Fit fitNow(const Model& m) const { return fitOf(proportionsOf(m.cyl), sectionRoom(m, stagesNow().on), 68.0, 78.0); }

        // ---- its handles (ui/kit/handles/Handles.h) ----
        // Before anything a handle writes: the scale and the size as they are now, held until it is let go.
        void grab()
        {
            if (holding_ || !taken(model()))
                return;
            fit_ = fitNow(model());
            before_ = model().cyl;
            holding_ = true;
        }
        HandleValue length(const char* label, EF field, const char* says, std::function<double()> get, std::function<void(double)> set, Reach (*reach)(const FieldDoc&)) const
        {
            HandleValue v;
            v.info.label = label;
            v.info.quantity = Quantity::length;
            v.info.help = says;
            const int f = findField(ctx_.doc, kEngineFields[static_cast<int>(field)]);
            v.info.max = f >= 0 ? ctx_.doc.info(f).max : 1.0;   // (the reach holds it closer)
            v.get = std::move(get);
            v.set = std::move(set);
            v.stops = [this, reach] {
                const Reach r = reach(ctx_.doc);
                return Stops{ r.lo, r.hi, r.loWhy, r.hiWhy };
            };
            return v;
        }
        // The build's oddities that concern any of `fields`, as the inspector says them.
        std::string doubt(std::initializer_list<EF> fields) const
        {
            const Model& m = model();
            std::string out;
            for (const Warning& w : geometryWarnings(ctx_.doc, m.layout, m.cyl, m.derived))
                if (std::any_of(fields.begin(), fields.end(), [&](EF f) { return std::find(w.fields.begin(), w.fields.end(), f) != w.fields.end(); }))
                {
                    std::string t = w.text;
                    std::transform(t.begin() + 1, t.end(), t.begin() + 1, [](char ch) { return ch >= 'A' && ch <= 'Z' ? static_cast<char>(ch - 'A' + 'a') : ch; });
                    out += (out.empty() ? "" : ". ") + t;
                }
            return out;
        }
        void addHandles()
        {
            rodSays_ = &make<HelpSpot>();
            rodSays_->setTitle("Rod");
            rodSays_->setHelp(kListedRod);
            handles_ = &make<HandleSet>(frameDoc_, ctx_.units);
            FieldDoc& doc = frameDoc_;
            // the bore and the stroke: a size stated, or (your own engine, unset) the dials', which the first write states
            const auto stated = [&doc] { return sizeIn(doc) != SizeIn::ownUnset; };
            HandleValue bore = length("Bore", EF::bore, "The cylinder's width. Type two numbers, 86 x 86, to set the stroke too.",
                                      [&doc, stated] { return stated() ? sizeNow(doc).bore : 0.0; },
                                      [this, &doc](double v) { grab(); writeSize(doc, v, sizeNow(doc).stroke); }, &boreReach);
            HandleValue stroke = length("Stroke", EF::stroke, "How far the piston travels.",
                                        [&doc, stated] { return stated() ? sizeNow(doc).stroke : 0.0; },
                                        [this, &doc](double v) { grab(); writeSize(doc, sizeNow(doc).bore, v); }, &strokeReach);
            bore.derived = [&doc] { return sizeNow(doc).bore; };
            stroke.derived = [&doc] { return sizeNow(doc).stroke; };
            bore.toDefault = stroke.toDefault = [&doc] { clearSize(doc); };
            // the rod: the simulator's 3.3 crank radii until one is stated
            const auto rodField = [&doc] { return findField(doc, kEngineFields[static_cast<int>(EF::rod)]); };
            HandleValue rod = length("Rod", EF::rod, "The connecting rod, from pin to pin.",
                                     [&doc, rodField] { return rodTaken(doc) ? doc.get(rodField()) : 0.0; },
                                     [this, &doc, rodField](double v) { grab(); if (rodTaken(doc)) doc.set(rodField(), v); }, &rodReach);
            rod.derived = [this] { return model().cyl.rod; };
            rod.toDefault = [&doc, rodField] { if (rodTaken(doc)) doc.set(rodField(), 0.0); };
            HandleValue comp = tee::ui::fieldValue(doc, fieldPath(doc, EF::compression));
            if (comp.valid())
                comp.set = [this, write = comp.set](double v) { grab(); write(v); };

            const auto select = [this] { ctx_.selection.select("engine.bore"); };
            const auto size = [this] {
                return std::vector<std::pair<std::string, std::string>>{ { "Size", ctx_.units.format(Quantity::volume, model().size.total) } };
            };
            HandleDef b;
            b.name = "Bore";
            b.x = bore;
            b.pair = stroke;
            b.pairRefused = [&doc](double x, double y) { return refusal(doc, x, y); };
            b.setPair = [this, &doc](double x, double y) { grab(); writeSize(doc, x, y); };
            b.doubt = [this] { return doubt({ EF::bore }); };
            b.readout = size;
            b.taken = select;
            boreH_ = handles_->add(std::move(b));
            HandleDef s;
            s.name = "Stroke";
            s.y = stroke;
            s.doubt = [this] { return doubt({ EF::stroke }); };
            s.readout = size;
            s.taken = select;
            strokeH_ = handles_->add(std::move(s));
            HandleDef l;
            l.name = "Rod";
            l.y = rod;
            l.doubt = [this] { return doubt({ EF::rod }); };
            l.taken = select;
            rodH_ = handles_->add(std::move(l));
            HandleDef c;
            c.name = "Compression";
            c.y = comp;
            // the deck comes down a quarter of what the hand does: the clearance is some 9 mm
            c.read = [this](double from, Point at, Point now) {
                const double stroke2 = 2.0 * model().cyl.radius(), k = holding_ ? fit_.k : fitNow(model()).k;
                const double clear = stroke2 / (from - 1.0) - 0.25 * static_cast<double>(now.y - at.y) / k;
                return 1.0 + stroke2 / std::max(clear, 1e-4 * stroke2);
            };
            c.taken = select;
            compH_ = handles_->add(std::move(c));
        }
        // Where each is now: its dimension's line and level number, its grip on something that stands still.
        void placeHandles()
        {
            const Model& m = model();
            const bool on = taken(m);
            HandlePlace off;
            off.shown = false;
            if (!on)
            {
                for (const int h : { boreH_, strokeH_, rodH_, compH_ })
                    handles_->place(h, off);
                rodSays_->setPlace({}, false);
                return;
            }
            const Fit f = holding_ ? fit_ : fitNow(m);
            const Proportions g = proportionsOf(m.cyl);
            const Rect room = sectionRoom(m, stagesNow().on);
            const double k = f.k;
            const auto px = [k](double metres) { return static_cast<float>(metres * k); };
            // (held, a part may outgrow the room: its grip and its line stay at the edge)
            const auto kept = [&room](float y) { return std::clamp(y, room.y, room.bottom() + 2.0f); };
            const float hb = px(0.5 * g.B), wall = std::max(4.0f, px(0.16 * g.B));
            const float left = f.cx - hb - wall, right = f.cx + hb + wall;
            const float bdc = kept(f.tdc + px(2.0 * g.r)), skirtEnd = kept(f.tdc + px(2.0 * g.r + g.skirt)), deck = f.tdc - px(g.clear);
            const float pinTop = f.tdc + px(g.pinDown), throwTop = kept(pinTop + px(g.L)), crankY = kept(pinTop + px(g.L + g.r));
            const float sx = left - 38.0f, rx = right + 42.0f, by = skirtEnd + 10.0f;
            // (a number wider than the room beside the cylinder, as a derived one's, stands inside the panel)
            const auto inPanel = [&](int handle, float x) {
                const float half = 0.5f * handles_->numberRect(handle).w + 4.0f;
                return std::clamp(x, section_.x + half, std::max(section_.x + half, section_.right() - half));
            };
            HandlePlace b;
            b.grip = { f.cx + hb, (bdc + skirtEnd) * 0.5f };
            b.xPerPx = 2.0 / k;   // both walls move
            b.a = { f.cx - hb, by };
            b.b = { f.cx + hb, by };
            b.fromA = { f.cx - hb, skirtEnd };
            b.fromB = { f.cx + hb, skirtEnd };
            b.number = { inPanel(boreH_, sx), by };
            if (b.number.x > sx && by + 16.0f < room.bottom() - 10.0f)   // (moved in, it would hide its line's end: under it)
                b.number.y = by + 16.0f;
            handles_->place(boreH_, b);
            HandlePlace s;
            s.grip = { left - 14.0f, bdc };
            s.yPerPx = 1.0 / k;
            s.a = { sx, f.tdc };
            s.b = { sx, bdc };
            s.fromA = { left - 2.0f, f.tdc };
            s.fromB = { left - 2.0f, bdc };
            s.number = { inPanel(strokeH_, sx), (f.tdc + bdc) * 0.5f };
            s.wordsSide = -1;
            handles_->place(strokeH_, s);
            HandlePlace l;
            l.grip = { f.cx, crankY };
            l.yPerPx = 1.0 / k;
            l.fixed = !rodTaken(ctx_.doc);   // a listed engine's rod is the simulator's own
            l.a = { rx, pinTop };
            l.b = { rx, throwTop };
            l.fromA = { f.cx + px(0.1 * g.B), pinTop };
            l.fromB = { f.cx + px(0.1 * g.B), throwTop };
            l.number = { inPanel(rodH_, rx), (pinTop + throwTop) * 0.5f };
            if (m.cyl.rodDerived)   // the longer words of a derived size, under the line and inside the panel
                l.number.y = throwTop + 14.0f;
            l.wordsSide = -1;
            handles_->place(rodH_, l);
            rodSays_->setPlace(handles_->numberRect(rodH_), l.fixed);
            HandlePlace c;
            c.grip = { right + 13.0f, deck };
            c.yPerPx = 1.0;   // (which way it goes; `read` says how far)
            c.number = { inPanel(compH_, rx + 6.0f), deck };
            handles_->place(compH_, c);   // (its words to the right: at the left they cover the chamber)
        }

        // The cylinder as it was when the hand took it, at the scale held: its walls, its crown at both ends of the
        // stroke, its deck and its crank's circle, in short strokes.
        void drawGhost(Canvas& c, const lk::Palette& p, const Fit& f) const
        {
            const Proportions g = proportionsOf(before_);
            const auto px = [&](double metres) { return static_cast<float>(metres * f.k); };
            const auto dashes = [&](Point a, Point b) {
                const float dx = b.x - a.x, dy = b.y - a.y, n = std::sqrt(dx * dx + dy * dy);
                for (float s = 0.0f; s < n; s += 7.0f)
                {
                    const float e = std::min(s + 4.0f, n);
                    c.segment(a.x + dx * s / n, a.y + dy * s / n, a.x + dx * e / n, a.y + dy * e / n, 1.0f, p.label);
                }
            };
            const float hb = px(0.5 * g.B), bdc = f.tdc + px(2.0 * g.r), deck = f.tdc - px(g.clear), end = bdc + px(g.skirt);
            const float crankY = f.tdc + px(g.pinDown + g.L + g.r), web = px(g.r);
            dashes({ f.cx - hb, deck }, { f.cx - hb, end });
            dashes({ f.cx + hb, deck }, { f.cx + hb, end });
            for (const float y : { deck, f.tdc, bdc })
                dashes({ f.cx - hb, y }, { f.cx + hb, y });
            const int n = std::clamp(static_cast<int>(web * 2.0f * static_cast<float>(kPi) / 7.0f), 8, 120);
            for (int i = 0; i < n; ++i)
            {
                const Point a = polar({ f.cx, crankY }, 360.0 * i / n, web), b = polar({ f.cx, crankY }, 360.0 * (i + 0.57) / n, web);
                c.segment(a.x, a.y, b.x, b.y, 1.0f, p.label);
            }
        }

        // What follows from the size, under the drawing: the whole engine's, bore and rod over stroke, the mean piston
        // speed at the speed this build runs to. All from the document, so it moves with the hand.
        void drawFigures(Canvas& c, const Model& m, const lk::Palette& p, const Rect& in, float y) const
        {
            const Units& u = ctx_.units;
            const bool imperial = std::string_view(u.unit(Quantity::speed).name) == "mph";
            const double speed = m.derived.pistonSpeed;
            const double bs = m.cyl.bore / m.cyl.stroke, sb = m.cyl.stroke / m.cyl.bore;
            const float w = in.w / 4.0f;
            const bool sized = std::isfinite(m.size.total);
            stage::readout(c, p, in.x, y, "SIZE", sized ? u.number(Quantity::volume, m.size.total) : "-", u.unit(Quantity::volume).name, lk::kNumberS);
            stage::readout(c, p, in.x + w * 1.1f, y, "B / S", fmt(bs, "%.2f"), "", lk::kNumberS, sb < 0.5 || sb > 2.0 ? p.warning : lk::kClear);
            stage::readout(c, p, in.x + w * 1.95f, y, "ROD / S", fmt(m.derived.rodRatio, "%.2f"), "", lk::kNumberS,
                           m.derived.rodRatio < 1.4 && !m.cyl.rodDerived ? p.warning : lk::kClear);
            stage::readout(c, p, in.x + w * 2.8f, y, "PISTON SPEED", pistonSpeedText(speed, imperial), imperial ? "ft/min" : "m/s", lk::kNumberS,
                           speed > 30.0 ? p.warning : lk::kClear);
        }

    public:
        HandleSet* handles() const noexcept { return handles_; }
        EngineSectionPlaces section() const
        {
            const Model& m = model();
            EngineSectionPlaces s;
            if (!taken(m))
                return s;
            const Fit f = holding_ ? fit_ : fitNow(m);
            const Proportions g = proportionsOf(m.cyl);
            const auto px = [&](double metres) { return static_cast<float>(metres * f.k); };
            s.scale = f.k;
            s.centreX = f.cx;
            s.tdcY = f.tdc;
            s.deckY = f.tdc - px(g.clear);
            s.bdcY = f.tdc + px(2.0 * g.r);
            s.crankY = f.tdc + px(g.pinDown + g.L + g.r);
            s.wallX = f.cx + px(0.5 * g.B);
            s.held = holding_;
            return s;
        }

    private:
        // Two-stage cams (the lab's valve.stages): the stage in use ("STAGE A", "STAGE B", "-"), and while the speed is
        // past the stage speed with A still in, the oil's reason in VALVES' words ("" : none to give).
        struct Stages
        {
            bool on = false;
            std::string text = "-";
            std::string why;
        };
        Stages stagesNow() const
        {
            Stages s;
            const double on = fieldValue(ctx_.doc, FieldPath{ "valve.stages", "" });
            const double labModel = fieldValue(ctx_.doc, FieldPath{ "valve.model", "" });
            s.on = std::isfinite(on) && on >= 0.5 && !(std::isfinite(labModel) && labModel < 0.5) && !model().layout.twoStroke;
            if (!s.on)
                return s;
            const double st = ctx_.live.get(valves::kTelStage);
            s.text = !std::isfinite(st) ? "-" : st >= 0.5 ? "STAGE B" : "STAGE A";
            const double speed = ctx_.live.get(kTelSpeed), at = fieldValue(ctx_.doc, FieldPath{ "valve.stageSpeed", "" });
            if (std::isfinite(st) && st < 0.5 && std::isfinite(speed) && std::isfinite(at) && speed > at)
                s.why = valves::stageWaitWords(ctx_.live, ctx_.units);
            return s;
        }
    public:
        // For tests: the stage named in the section and the reason B is held ("STAGE B", "" ...).
        std::pair<std::string, std::string> stageWords() const
        {
            const Stages s = stagesNow();
            return { s.on ? s.text : std::string(), s.why };
        }
    private:

        // ---- a two-stroke in section -------------------------------------------------------------------------------
        // The cylinder with its ports in the wall (the exhaust's at the right, the transfers' at the left, each window
        // open where the crown has passed its top edge), the crankcase under the piston as a volume tinted by its own
        // pressure, the inlet by its kind, no valves: the head is a plug and its spark at tsSpark.
        void drawTwoStrokeSection(Canvas& c, const lk::Palette& p, const Model& m, double a1, int cyl, const Rect& in,
                                  const Rect& draw) const
        {
            const Layout& l = m.layout;
            const Cylinder& cy = m.cyl;
            const TwoStroke ts = twoStrokeOf(ctx_.doc);
            const bool turning = std::isfinite(a1), fits = scopeFits(m);
            const double ca = turning ? l.cylinderAngle(cyl, a1) : 0.0;
            const double B = cy.bore, r = cy.radius(), L = std::isfinite(cy.rod) ? cy.rod : 3.3 * r;
            const double cr = std::isfinite(cy.compression) && cy.compression > 1.05 ? cy.compression : 10.0;
            const double clear = 2.0 * r / (cr - 1.0);
            const double plug = 0.14 * B, head = 0.22 * B, pinDown = 0.38 * B, skirt = 0.62 * B, below = 0.42 * B;
            const double total = plug + head + clear + pinDown + L + 2.0 * r + below;
            const double wide = std::max(B * 1.40, 2.0 * r + 0.9 * B);
            const double k = std::min((draw.w - 30.0 - 78.0) / wide, (draw.h - 4.0) / total);
            const float cx = std::floor(draw.x + 30.0f + (draw.w - 30.0f - 78.0f) * 0.5f);
            const float top = draw.y + 4.0f + static_cast<float>((draw.h - 4.0 - total * k) * 0.5);
            const float headTop = top + static_cast<float>(plug * k), headBot = headTop + static_cast<float>(head * k);
            const float crownTdc = headBot + static_cast<float>(clear * k);
            const float crownBdc = crownTdc + static_cast<float>(2.0 * r * k);
            const float crown = crownTdc + static_cast<float>(pistonDrop(ca, r, L) * k);
            const float crankY = crownTdc + static_cast<float>((pinDown + L + r) * k);
            const float hb = static_cast<float>(B * 0.5 * k), wall = std::max(5.0f, static_cast<float>(0.18 * B * k));
            const float linerBot = crownBdc + static_cast<float>(skirt * 0.6 * k);
            const float web = static_cast<float>(r * k);
            const Units& u = ctx_.units;

            // the crankcase: a volume round the crank, tinted by its pressure (the number under the drawing)
            // the crankcase's pressure: the Scope's at this angle, else (cylinder 1, live) the simulator's now
            const bool liveNow = turning && !slow_ && cyl == 0;
            double pcc = turning && fits ? at(spi_, ca) : kNaN;
            if (!std::isfinite(pcc) && liveNow)
                if (const double v = ctx_.live.get(kTelCrankcase); std::isfinite(v) && v > 0.0)
                    pcc = v;
            const Col caseInk = std::isfinite(pcc) ? p.over(p.pressure(pcc, 101325.0, 180000.0), 0.45f) : p.panel;
            const float caseW = std::max(2.0f * (hb + wall), 2.0f * web + static_cast<float>(0.5 * B * k));
            const float caseBot = crankY + web + static_cast<float>(0.3 * B * k);
            c.rrect(cx - caseW * 0.5f, linerBot - 2.0f, caseW, caseBot - linerBot + 2.0f, 8.0f, caseInk, 1.5f, p.edge);
            // the walls, the head and its plug
            c.rrect(cx - hb - wall, headBot, wall, linerBot - headBot, 2.0f, p.raised, 1.0f, p.edge);
            c.rrect(cx + hb, headBot, wall, linerBot - headBot, 2.0f, p.raised, 1.0f, p.edge);
            c.rrect(cx - hb - wall, headTop, 2 * (hb + wall), headBot - headTop, 6.0f, p.raised, 1.0f, p.edge);
            // the ports, as windows in the walls: open (bright) from the top edge down to the crown, covered below it
            const double exNow = exhaustDurationNow(ts, ctx_.live);
            const auto port = [&](bool right, double dur, Col ink) {
                const double h = portHeight(dur, r, L);
                if (!(h > 0.0))
                    return;
                const float y0 = crownBdc - static_cast<float>(h * k), y1 = crownBdc + 2.0f;
                const float x = right ? cx + hb : cx - hb - wall;
                c.rrect(x + 1.0f, y0, wall - 2.0f, y1 - y0, 2.0f, p.over(ink, 0.22f));
                if (crown > y0)
                    c.rrect(x + 1.0f, y0, wall - 2.0f, std::min(crown, y1) - y0, 2.0f, ink);
                // its passage: the exhaust's out to the right, the transfers' down beside the wall to the crankcase
                if (right)
                    c.rrect(cx + hb + wall, y0, static_cast<float>(0.22 * B * k), y1 - y0, 3.0f, p.over(ink, 0.3f));
                else
                    c.rrect(cx - hb - wall - static_cast<float>(0.1 * B * k), y0, static_cast<float>(0.1 * B * k), linerBot - y0, 2.0f,
                            p.over(ink, 0.3f));
            };
            port(true, exNow, p.hot);
            port(false, ts.trDur, p.cold);
            if (ts.hasValve() && exNow < ts.exDur - 0.5)
            {
                // the power valve's blade over the port's top: how much of it is shut now
                const float yFull = crownBdc - static_cast<float>(portHeight(ts.exDur, r, L) * k);
                const float yNow = crownBdc - static_cast<float>(portHeight(exNow, r, L) * k);
                c.rrect(cx + hb + 1.0f, yFull, wall - 2.0f, yNow - yFull, 1.0f, p.label);
            }
            // the gas over the crown, tinted by its pressure
            const double pa = turning && fits ? at(sp_, ca) : kNaN;
            const Col gas = std::isfinite(pa) ? p.over(p.pressure(pa, 101325.0, 5.0e6), 0.55f) : p.panel;
            c.rrect(cx - hb + 1.0f, headBot, 2 * hb - 2.0f, std::max(1.0f, crown - headBot), 0.0f, gas);
            // the inlet into the crankcase, at its left, by kind
            const float inY = caseBot - static_cast<float>(0.32 * B * k), inX = cx - caseW * 0.5f;
            const float duct = static_cast<float>(0.16 * B * k);
            bool inletOpen = false;
            double from = 0.0, dur = 0.0;
            if (ts.inletWindow(from, dur))
                inletOpen = turning && wrap(ca - from, 360.0) < dur;
            c.rrect(inX - static_cast<float>(0.3 * B * k), inY - duct * 0.5f, static_cast<float>(0.3 * B * k), duct, 2.0f,
                    inletOpen || ts.inlet == Inlet::reed ? p.over(p.cold, 0.45f) : p.over(p.cold, 0.18f));
            if (ts.inlet == Inlet::reed)
            {
                // the reed's petals, opened by the crankcase's pull below the air outside
                // the simulator's own opening when live, else from the crankcase's pull against tsReedFull
                const double reedNow = liveNow ? ctx_.live.get(kTelReed) : kNaN;
                const double open = std::isfinite(reedNow) ? std::clamp(reedNow, 0.0, 1.0)
                    : std::isfinite(pcc) && std::isfinite(ts.reedFull) && ts.reedFull > 0.0
                    ? std::clamp((101325.0 - pcc) / ts.reedFull, 0.0, 1.0) : 0.0;
                const float len = duct * 1.1f;
                for (const float side : { -1.0f, 1.0f })
                {
                    const Point hinge{ inX, inY + side * duct * 0.5f };
                    const Point tip = polar(hinge, 90.0 + side * (90.0 - 70.0 * open), len);
                    c.segment(hinge.x, hinge.y, tip.x, tip.y, 1.75f, p.cold);
                }
            }
            // the spark plug, and its spark at tsSpark before the top
            const float plugW = std::max(3.0f, static_cast<float>(0.05 * B * k));
            c.segment(cx, top, cx, headBot + 1.0f, plugW, p.label);
            const double fromSpark = std::isfinite(ts.spark) ? wrap(ca - (360.0 - ts.spark), 360.0) : kNaN;
            if (turning && std::isfinite(fromSpark) && fromSpark < 14.0)
            {
                const float sp = std::max(5.0f, static_cast<float>(0.07 * B * k));
                for (int i = 0; i < 6; ++i)
                {
                    const Point a = polar({ cx, headBot + 3.0f }, 90.0 + i * 36.0, sp * 0.4);
                    const Point b = polar({ cx, headBot + 3.0f }, 90.0 + i * 36.0, sp * 1.3);
                    c.segment(a.x, a.y, b.x, b.y, 1.5f, p.warning);
                }
                put(c, "SPARK", cx + 6.0f, headBot + 4.0f + sp, lk::kCaps, p.warning);
            }
            for (const auto& [y, word] : { std::pair{ crownTdc, "TDC" }, std::pair{ crownBdc, "BDC" } })
            {
                c.segment(cx - hb - wall - 8.0f - static_cast<float>(0.1 * B * k), y, cx - hb - wall - 2.0f - static_cast<float>(0.1 * B * k), y,
                          1.0f, p.label);
                put(c, word, cx - hb - wall - 10.0f - static_cast<float>(0.1 * B * k), c.capCentreTop(y, lk::kCaps), lk::kCaps, p.label,
                    Align::right);
            }
            // the piston, the rod, the crank
            const float pinY = crown + static_cast<float>(pinDown * k);
            const double th = ca * kPi / 180.0;
            const Point crankPin{ cx + static_cast<float>(r * k * std::sin(th)), crankY - static_cast<float>(r * k * std::cos(th)) };
            c.arc({ cx, crankY }, web * 0.78f, arcAngle(ca + 120.0), arcAngle(ca + 240.0), std::max(4.0f, web * 0.55f), p.raised);
            c.disc(cx, crankY, web, kClear, 1.0f, p.edge);
            c.segment(cx, crankY, crankPin.x, crankPin.y, std::max(4.0f, static_cast<float>(0.2 * B * k)), p.dim);
            c.disc(cx, crankY, std::max(3.0f, web * 0.3f), p.label);
            c.segment(cx, pinY, crankPin.x, crankPin.y, std::max(4.0f, static_cast<float>(0.13 * B * k)),
                      lk::Palette::mix(p.raised, p.text, 0.55f));
            c.disc(crankPin.x, crankPin.y, std::max(3.0f, static_cast<float>(0.11 * B * k)), p.text);
            c.rrect(cx - hb + 2.0f, crown, 2 * hb - 4.0f, static_cast<float>(skirt * k), 3.0f, p.raised, 1.0f, p.edge);
            for (int i = 1; i <= 2; ++i)
                c.hairlineH(cx - hb + 3.0f, crown + static_cast<float>(0.05 * B * k) * static_cast<float>(i) + 1.0f, 2 * hb - 6.0f, p.dim);
            c.disc(cx, pinY, std::max(2.5f, static_cast<float>(0.09 * B * k)), p.label);

            // beside the bore: the gas's pressure
            const float rx = cx + hb + wall + static_cast<float>(0.22 * B * k) + 8.0f;
            const float gy = std::max(headTop, (headBot + crown) * 0.5f - 16.0f);
            stage::readout(c, p, rx, gy, "GAS", std::isfinite(pa) ? u.number(Quantity::pressure, pa) : "-",
                           u.unit(Quantity::pressure).name, lk::kNumberS);
            // under it: where in the cycle, the ports' shares (the Scope's, else from the geometry), the crankcase
            const double exShare = turning ? (fits && !sle_.empty() ? at(sle_, ca) : portShare(ca, exNow, r, L)) : kNaN;
            const double trShare = turning ? (fits && !sli_.empty() ? at(sli_, ca) : portShare(ca, ts.trDur, r, L)) : kNaN;
            const float ry = draw.bottom() + 6.0f, colW = in.w / 3.0f;
            stage::readout(c, p, in.x, ry, "ANGLE", turning ? fmt(ca, "%.0f") : "-", "deg", lk::kNumberS);
            stage::readout(c, p, in.x + colW, ry, "PHASE", turning ? twoStrokePhase(ca, ts) : "-", "", lk::kNumberS);
            stage::readout(c, p, in.x + 2 * colW, ry, "SPARK", fmt(ts.spark, "%.0f"), "BTDC", lk::kNumberS);
            stage::readout(c, p, in.x, ry + 36.0f, "EXHAUST", fmt(exShare * 100.0, "%.0f"), "% open", lk::kNumberS,
                           std::isfinite(exShare) ? p.hot : kClear);
            stage::readout(c, p, in.x + colW, ry + 36.0f, "TRANSFERS", fmt(trShare * 100.0, "%.0f"), "% open", lk::kNumberS,
                           std::isfinite(trShare) ? p.cold : kClear);
            stage::readout(c, p, in.x + 2 * colW, ry + 36.0f, "CRANKCASE", std::isfinite(pcc) ? u.number(Quantity::pressure, pcc) : "-",
                           u.unit(Quantity::pressure).name, lk::kNumberS);
            const std::string geo = u.number(Quantity::length, B) + " x " + u.number(Quantity::length, 2.0 * r) + ", "
                + ts.inletName();
            put(c, "BORE X STROKE", in.x, ry + 76.0f, lk::kCaps, p.label);
            put(c, geo, in.x + c.textWidth("BORE X STROKE", lk::kCaps) + 10.0f, ry + 75.0f, lk::kBody, p.value);
        }

        // ---- the firing ring ---------------------------------------------------------------------------------------
        void drawRing(Canvas& c, const lk::Palette& p, const Model& m, double a1) const
        {
            const Layout& l = m.layout;
            lk::region(c, p, ring_, compact_ ? "" : "FIRING, " + fmt(l.cyc, "%.0f") + " DEGREES",
                       ctx_.selection.path() == "engine.layout");
            const Rect in = inner(ring_);
            if (l.empty())
            {
                lk::placeholder(c, p, in, "NO LAYOUT", "Firing angles come from the layout.");
                return;
            }
            const int banks = l.rotors > 0 ? 1 : l.banks;
            const float legend = 16.0f * static_cast<float>(banks > 1 ? banks + 1 : 1) + 4.0f;
            const float R = std::max(20.0f, std::min(in.w, in.h - legend) * 0.5f - 26.0f);
            const Point ctr{ in.centreX(), in.y + (in.h - legend) * 0.5f };
            c.arc(ctr, R, 0.0f, static_cast<float>(2.0 * kPi), 1.5f, p.edge);
            // the cycle's quarters, faintly: each 90 degrees of crank
            for (double d = 0.0; d < l.cyc; d += 90.0)
            {
                const Point a = polar(ctr, d / l.cyc * 360.0, R - 3.0f), b = polar(ctr, d / l.cyc * 360.0, R + 3.0f);
                c.segment(a.x, a.y, b.x, b.y, 1.0f, p.dim);
            }
            const int now = firingNow(l, a1);
            // one tick an angle: cylinders that fire together share it, their numbers together ("1,4")
            const auto together = [&](int x, int y) {
                return std::fabs(l.fire[static_cast<std::size_t>(x)] - l.fire[static_cast<std::size_t>(y)]) < 0.5;
            };
            for (int cyl = 0; cyl < l.n; ++cyl)
            {
                bool first = true;
                for (int o = 0; o < cyl && first; ++o)
                    first = !together(o, cyl);
                if (!first)
                    continue;
                std::string label;
                bool lit = false;
                for (int o = cyl; o < l.n; ++o)
                    if (together(o, cyl))
                    {
                        label += (label.empty() ? "" : ",") + std::to_string(o + 1);
                        lit = lit || (o == now && glowOf(l, o, a1) > 0.0);
                    }
                const double ang = l.fire[static_cast<std::size_t>(cyl)] / l.cyc * 360.0;
                const Point a = polar(ctr, ang, R - 9.0f), b = polar(ctr, ang, R + 9.0f);
                c.segment(a.x, a.y, b.x, b.y, lit ? 3.0f : 2.0f, lit ? p.hot : p.value);
                // a longer label stands further out only to the sides, where its width would reach the ring
                const float wide = 3.0f * static_cast<float>(label.size() - 1) * static_cast<float>(std::fabs(std::sin(ang * kPi / 180.0)));
                const Point t = polar(ctr, ang, R + 18.0f + wide);
                putCentred(c, label, t.x, t.y, lk::kNumberS, lit ? p.hot : p.text);
            }
            // a ring for each bank inside: its own intervals (a crossplane V8's 180-90-180-270 a bank)
            for (int b = 0; b < banks && banks > 1; ++b)
            {
                const float rb = R * (0.72f - 0.17f * static_cast<float>(b));
                c.arc(ctr, rb, 0.0f, static_cast<float>(2.0 * kPi), 1.0f, p.faint);
                for (int cyl = 0; cyl < l.n; ++cyl)
                {
                    if (l.bank[static_cast<std::size_t>(cyl)] != b)
                        continue;
                    const double ang = l.fire[static_cast<std::size_t>(cyl)] / l.cyc * 360.0;
                    const Point a = polar(ctr, ang, rb - 5.0f), z = polar(ctr, ang, rb + 5.0f);
                    c.segment(a.x, a.y, z.x, z.y, 1.75f, cyl == now ? p.hot : p.label);
                }
            }
            // the intervals in words, in the middle
            const float inner = banks > 1 ? R * (0.72f - 0.17f * static_cast<float>(banks - 1)) - 6.0f : R - 14.0f;
            if (inner > 34.0f)
            {
                putCentred(c, "INTERVALS", ctr.x, ctr.y - 10.0f, lk::kCaps, p.label);
                std::string iv = l.intervalText();
                const funkgui::TextStyle& st = c.textWidth(iv.c_str(), lk::kNumberS) < inner * 2.0f - 8.0f ? lk::kNumberS : lk::kUnit;
                putCentred(c, iv, ctr.x, ctr.y + 6.0f, st, p.value);
            }
            // the crank, now
            if (std::isfinite(a1))
            {
                const double ang = a1 / l.cyc * 360.0;
                const Point b = polar(ctr, ang, R - 2.0f);
                const Point s = polar(ctr, ang, inner > 34.0f ? inner + 2.0f : 4.0f);
                c.segment(s.x, s.y, b.x, b.y, lk::kNeedle, p.value);
                c.disc(b.x, b.y, 4.0f, p.value);
            }
            // the legend: the order, the banks
            float ly = in.bottom() - legend + 2.0f;
            if (banks > 1)
                for (int b = 0; b < banks; ++b, ly += 16.0f)
                {
                    std::vector<double> f;
                    for (int cyl = 0; cyl < l.n; ++cyl)
                        if (l.bank[static_cast<std::size_t>(cyl)] == b)
                            f.push_back(l.fire[static_cast<std::size_t>(cyl)]);
                    std::sort(f.begin(), f.end());
                    std::string s;
                    for (std::size_t i = 0; i < f.size(); ++i)
                    {
                        const double next = i + 1 < f.size() ? f[i + 1] : f[0] + l.cyc;
                        s += (i ? "-" : "") + fmt(next - f[i], "%.0f");
                    }
                    put(c, std::string(b == 0 ? "OUTER " : "INNER ") + bankName(b), in.x, ly, lk::kCaps, p.label);
                    put(c, s, in.x + 96.0f, ly - 1.0f, lk::kBody, p.text);
                }
            put(c, "ORDER", in.x, ly, lk::kCaps, p.label);
            put(c, l.orderText(), in.x + 96.0f, ly - 1.0f, lk::kBody, p.text);
        }

        // ---- the pressure-volume loop ------------------------------------------------------------------------------
        void drawPv(Canvas& c, const lk::Palette& p, const Model& m, double a1) const
        {
            lk::region(c, p, pv_, compact_ ? "" : "PRESSURE AGAINST VOLUME");
            const Rect in = inner(pv_);
            const Rect plot{ in.x + 46.0f, in.y + 18.0f, in.w - 50.0f, in.h - 18.0f - 30.0f };
            const Units& u = ctx_.units;
            const int n = scopeN_;
            if (n < 8 || !scopeFits(m) || plot.w < 40.0f || plot.h < 30.0f)
            {
                c.rrect(plot.x, plot.y, plot.w, plot.h, 0.0f, kClear, 1.0f, p.grid);
                putCentred(c, n < 8 ? "NO SCOPE YET" : "NO SCOPE OF THIS CYCLE YET", plot.centreX(), plot.centreY(), lk::kCaps, p.dim);
                put(c, "VOLUME", plot.right(), plot.bottom() + 16.0f, lk::kCaps, p.label, Align::right);
                return;
            }
            double v0 = 1e30, v1 = 0.0, p0 = 1e30, p1 = 0.0;
            for (int i = 0; i < n; ++i)
            {
                const double v = sv_[static_cast<std::size_t>(i)], pr = sp_[static_cast<std::size_t>(i)];
                v0 = std::min(v0, v);
                v1 = std::max(v1, v);
                p0 = std::min(p0, pr);
                p1 = std::max(p1, pr);
            }
            const Quantity qv = Quantity::volume, qp = Quantity::pressure;
            // the view, in the user's units (both are absolute, above 0)
            double x0, x1, y0, y1;
            if (log_)
            {
                x0 = std::log10(std::max(1e-12, u.toUser(qv, v0 * 0.85)));
                x1 = std::log10(std::max(1e-12, u.toUser(qv, v1 * 1.15)));
                y0 = std::log10(std::max(1e-12, u.toUser(qp, p0 * 0.7)));
                y1 = std::log10(std::max(1e-12, u.toUser(qp, p1 * 1.4)));
            }
            else
            {
                x0 = 0.0;
                x1 = u.toUser(qv, v1 * 1.06);
                y0 = 0.0;
                y1 = u.toUser(qp, p1 * 1.08);
            }
            if (!(x1 > x0) || !(y1 > y0))
                return;
            const auto X = [&](double si) {
                const double uv = u.toUser(qv, si);
                const double v = log_ ? std::log10(std::max(1e-12, uv)) : uv;
                return plot.x + static_cast<float>((v - x0) / (x1 - x0)) * plot.w;
            };
            const auto Y = [&](double si) {
                const double up = u.toUser(qp, si);
                const double v = log_ ? std::log10(std::max(1e-12, up)) : up;
                return plot.bottom() - static_cast<float>((v - y0) / (y1 - y0)) * plot.h;
            };
            // grid and labels: 1-2-5 steps (linear), decades with 2 and 5 (log)
            const auto ticks = [&](double lo, double hi, bool lg, auto&& emit) {
                if (lg)
                {
                    for (int dcd = static_cast<int>(std::floor(lo)); dcd <= static_cast<int>(std::ceil(hi)); ++dcd)
                        for (double mlt : { 1.0, 2.0, 5.0 })
                        {
                            const double v = std::log10(mlt) + dcd;
                            if (v >= lo && v <= hi)
                                emit(v, std::pow(10.0, v), mlt == 1.0);
                        }
                    return;
                }
                const double raw = (hi - lo) / 5.0, mag = std::pow(10.0, std::floor(std::log10(raw)));
                const double st = raw / mag < 1.5 ? mag : raw / mag < 3.5 ? 2.0 * mag : raw / mag < 7.5 ? 5.0 * mag : 10.0 * mag;
                for (double v = std::ceil(lo / st) * st; v <= hi + 1e-9; v += st)
                    emit(v, v, true);
            };
            c.rrect(plot.x, plot.y, plot.w, plot.h, 0.0f, kClear, 1.0f, p.grid);
            const auto label = [](double v) {
                char b[24];
                const double a = std::fabs(v);
                std::snprintf(b, sizeof b, a >= 100.0 || a == 0.0 ? "%.0f" : a >= 10.0 ? "%.0f" : a >= 1.0 ? "%.1f" : a >= 0.1 ? "%.2f" : "%.3f", v);
                return std::string(b);
            };
            ticks(x0, x1, log_, [&](double pos, double val, bool major) {
                const float x = plot.x + static_cast<float>((pos - x0) / (x1 - x0)) * plot.w;
                c.hairlineV(x, plot.y, plot.h, major ? p.grid : p.over(p.grid, 0.5f));
                if (major || !log_)
                    put(c, label(val), x, plot.bottom() + 4.0f, lk::kUnit, p.label, Align::centre);
            });
            ticks(y0, y1, log_, [&](double pos, double val, bool major) {
                const float y = plot.bottom() - static_cast<float>((pos - y0) / (y1 - y0)) * plot.h;
                c.hairlineH(plot.x, y, plot.w, major ? p.grid : p.over(p.grid, 0.5f));
                if (major || !log_)
                    put(c, label(val), plot.x - 5.0f, c.capCentreTop(y, lk::kUnit), lk::kUnit, p.label, Align::right);
            });
            put(c, std::string("VOLUME, ") + u.unit(qv).name, plot.right(), plot.bottom() + 16.0f, lk::kCaps, p.label, Align::right);
            put(c, std::string("PRESSURE, ") + u.unit(qp).name, plot.x - 46.0f, in.y + 2.0f, lk::kCaps, p.label);

            // the loop, each stroke in its ink (and named in the key)
            // the loop by its phases, each in its ink and named in the key: a four-stroke's strokes; a two-stroke's power,
            // its ports open (blowdown, scavenge, trapping) and its compression
            std::vector<double> bounds;
            std::vector<const char*> words;
            std::vector<Col> inks;
            const TwoStroke ts = twoStrokeOf(ctx_.doc);
            if (m.layout.twoStroke && std::isfinite(ts.exDur))
            {
                bounds = { 0.0, ts.exOpens(), ts.exCloses(), 360.0 };
                words = { "POWER", "PORTS OPEN", "COMPRESSION" };
                inks = { p.hot, lk::Palette::mix(p.hot, p.text, 0.45f), p.value };
            }
            else
            {
                const double q = n / 4.0;
                bounds = { 0.0, q, 2 * q, 3 * q, 4 * q };
                words = { "POWER", "EXHAUST", "INTAKE", "COMPRESSION" };
                inks = { p.hot, lk::Palette::mix(p.hot, p.text, 0.45f), p.cold, p.value };
            }
            const funkgui::Canvas::ClipScope clip(c, plot);
            for (std::size_t s = 0; s + 1 < bounds.size(); ++s)
            {
                std::vector<float> xs, ys;
                const int i0 = static_cast<int>(std::floor(bounds[s])), i1 = static_cast<int>(std::ceil(bounds[s + 1]));
                for (int i = i0; i <= i1; ++i)
                {
                    const int j = i % n;
                    xs.push_back(X(sv_[static_cast<std::size_t>(j)]));
                    ys.push_back(Y(sp_[static_cast<std::size_t>(j)]));
                }
                c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), lk::kTrace, inks[s]);
            }
            // the key: a word a phase, stacked at the top right (where the loop never goes)
            for (std::size_t s = 0; s < words.size(); ++s)
                put(c, words[s], plot.right() - 8.0f, plot.y + 6.0f + 14.0f * static_cast<float>(s), lk::kCaps, inks[s], Align::right);
            if (std::isfinite(a1) && m.layout.rotors == 0)
            {
                const int cylSel = selectedCylinder();
                const int cyl = cylSel >= 0 && cylSel < m.layout.n ? cylSel : 0;
                const double ca = m.layout.cylinderAngle(cyl, a1);
                const float x = X(at(sv_, ca)), y = Y(at(sp_, ca));
                c.disc(x, y, 4.5f, p.selected, 1.5f, p.ground);
            }
        }

        // ---- presses -----------------------------------------------------------------------------------------------
        std::string hitAt(Point pt) const
        {
            const Model& m = model();
            if (block_.contains(pt))
            {
                const BlockGeo g = blockGeo(m.layout);
                for (std::size_t i = 0; i < g.bores.size() && m.layout.rotors == 0; ++i)
                {
                    const float dx = pt.x - g.bores[i].at.x, dy = pt.y - g.bores[i].at.y;
                    if (dx * dx + dy * dy <= (g.bores[i].r + 2.0f) * (g.bores[i].r + 2.0f))
                        return cylinderPath(static_cast<int>(i));
                }
                return "engine.layout";
            }
            if (ring_.contains(pt) && (!compact_ || tab_ == 0) && pt.y > ring_.y + 30.0f)
                return "engine.layout";
            if (section_.contains(pt) && pt.y > section_.y + 60.0f)
                return "engine.bore";
            return {};
        }

        Button *live_ = nullptr, *slowBtn_ = nullptr, *pace_ = nullptr, *linear_ = nullptr, *logLog_ = nullptr;
        bool slow_ = false, log_ = false, compact_ = false, paceShort_ = false;
        int tab_ = 0;
        Button* tabs_[3] = {};
        int paceIndex_ = 1;
        double slowAngle_ = 0.0;
        Rect block_{}, derived_{}, section_{}, ring_{}, pv_{};
        // the Scope as last read
        std::vector<float> sp_, sv_, sli_, sle_;
        int scopeN_ = 0;
        double inPeak_ = kNaN, exPeak_ = kNaN, inOpens_ = kNaN, exOpens_ = kNaN;
        std::vector<float> spi_;
        // The Scope is of this engine's cycle (720 degrees, a two-stroke's 360, a rotary's 1080): another's is not drawn.
        bool scopeFits(const Model& m) const { return scopeN_ > 0 && scopeN_ == static_cast<int>(std::lround(m.layout.cyc)); }
        // The Scope's lift slid to open where the simulator says it opens now (valve.ivo, valve.evo: the cycle's
        // degrees, the phasers' included), so the section and VALVES' ring agree; 0 when either is absent.
        double eventShift(const char* tel, double scopeOpens) const
        {
            const double now = ctx_.live.get(tel);
            if (!std::isfinite(now) || !std::isfinite(scopeOpens))
                return 0.0;
            return wrap(now - scopeOpens + 360.0, 720.0) - 360.0;
        }
        std::uint64_t seenGeneration_ = 0;
        bool scopeRead_ = false;
        std::uint32_t scopeVersion_ = 0;
        // the build's engine, by the document's revision
        // the pilot (makeEnginePilotWorkspace): the section's scale, held while a hand is on a handle, and the size then
        const bool pilot_ = false;
        HandleSet* handles_ = nullptr;
        HelpSpot* rodSays_ = nullptr;   // why a listed engine's rod cannot be taken
        int boreH_ = -1, strokeH_ = -1, rodH_ = -1, compH_ = -1;
        bool holding_ = false;
        Fit fit_{};
        Cylinder before_{};
        std::string refusal_;   // why the last press of a page button was refused ("": it was done)
        mutable Model model_;
        mutable std::uint64_t modelRevision_ = 0;
        mutable bool modelMade_ = false, limiterFromTelemetry_ = false;
        mutable int modelsMade_ = 0;
        mutable double reasonSeen_ = 0.0;   // D's refusal reason the model was made with
        mutable std::uint32_t unitsSeen_ = 0;   // (the valves' line is in the person's unit)
        mutable double redlineSeen_ = 0.0;  // telemetry's redline then: the engine answers a new stroke after the document
    };

    std::unique_ptr<Workspace> makeEngineWorkspace(WorkspaceContext& c) { return std::make_unique<EngineWorkspace>(c); }
    std::unique_ptr<Workspace> makeEnginePilotWorkspace(WorkspaceContext& c) { return std::make_unique<EngineWorkspace>(c, true); }

    EngineSectionPlaces engineSection(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr ? e->section() : EngineSectionPlaces{};
    }
    const HandleSet* engineHandles(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr ? e->handles() : nullptr;
    }

    std::vector<funkgui::Rect> enginePanels(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr ? e->panels() : std::vector<funkgui::Rect>{};
    }
    std::pair<std::string, std::string> engineStageWords(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr ? e->stageWords() : std::pair<std::string, std::string>{};
    }
    std::pair<double, double> engineFullLifts(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr ? e->fullLifts() : std::pair<double, double>{ kNaN, kNaN };
    }
    int engineModelsMade(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr ? e->modelsMade() : 0;
    }
    std::string engineRunningLayout(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr ? e->runningLayout() : std::string();
    }
    bool engineCompact(const Workspace& w)
    {
        const auto* e = dynamic_cast<const EngineWorkspace*>(&w);
        return e != nullptr && e->compact();
    }
}
