// ui/views/valves/ValvesWorkspace.cpp: the VALVES workspace (docs/ui/valves.md).
//
// Its stage:
//   CAM EDITOR      both lifts against the crank's angle over the cycle, overlap shaded with its angle in degrees, TDC
//                   and BDC marked, the piston's room above it ghosted (how near a valve comes to it at overlap), the
//                   phasers' ranges as bands with their live place, a second stage ghosted behind. Handles: each
//                   cam's peak (drag across: its centreline; up and down: its lift) and its seat events (drag: its
//                   duration about the centreline). Each drag is one step of undo, written through the document.
//                   The pilot (`--pilot valves`; docs/plan/interactive-editing.md) has the shared handle (kit/handles/)
//                   in their place: the same six on each lobe, typed, stepped, taken back, reached by the keyboard.
//   TIMING          the classic diagram: each valve's open period as an arc round TDC and BDC, IVO, IVC, EVO, EVC.
//   FLOW BENCH      flow against lift for each valve's head (bench.fm), the lift now marked on each.
//   PHASERS AND STAGES   the ranges and where they are now; which stage is engaged; the continuous lift.
//   LIVE            valve float's margin; the cylinders resting.
// Time only from step(dt); drawing changes nothing.
#include "views/valves/ValvesWorkspace.h"

#include "views/engine/EngineModel.h"
#include "views/engine/PageText.h"
#include "views/engine/StageDraw.h"
#include "views/engine/TwoStroke.h"
#include "views/valves/HeadBelow.h"
#include "views/valves/ValvesModel.h"

#include "app/Look.h"
#include "kit/handles/Handles.h"
#include "kit/widgets/Basic.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <string>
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
        using namespace valves;
        using stage::put;
        using stage::putCentred;
        namespace lk = look;
        namespace en = engine;

        constexpr float kGap = 12.0f;
        constexpr double kCfm = 2118.88;   // m^3/s in cubic feet a minute

        Rect content(const Rect& r) { return { r.x + lk::kPad, r.y + 26.0f, r.w - 2 * lk::kPad, r.h - 26.0f - lk::kPad }; }
        std::string deg(double v) { return lk::num(v, "%.0f"); }

        enum Handle : int { inPeak, inOpen, inClose, exPeak, exOpen, exClose, handleCount };
    }

    class ValvesWorkspace final : public Workspace
    {
    public:
        // `pilot`: the shared handle on the cam editor in place of the editor's own marks.
        explicit ValvesWorkspace(WorkspaceContext& c, bool pilot = false) : Workspace(c)
        {
            // on a small stage the bench, the phasers and the springs share one panel, chosen by these
            const char* names[3] = { "Bench", "Phasers", "Springs" };
            for (int i = 0; i < 3; ++i)
            {
                tabs_[i] = &make<Button>(names[i], [this, i] { tab_ = i; });
                tabs_[i]->setLit([this, i] { return tab_ == i; });
            }
            // Hover help (the owner's ask, 25 Nov).
            tabs_[0]->setHelp("Show the flow bench: each valve's flow against its lift, the lift now marked");
            tabs_[1]->setHelp("Show the phasers and stages: each phaser's place in its range, which stage is engaged");
            tabs_[2]->setHelp("Show the springs and cylinders: the speed the valves float at, the cylinders resting");
            if (pilot)
            {
                tabs_[kHeadTab] = &make<Button>("Head", [this] { tab_ = kHeadTab; });
                tabs_[kHeadTab]->setLit([this] { return tab_ == kHeadTab; });
                tabs_[kHeadTab]->setHelp("Show the head from below: the bore and its valves to scale, each valve's rim to take hold of");
                makeHandles();
            }
            a11yBase_ = nextId();   // the amber lines (accessibility()): past every item's ids
        }

        // The amber lines are drawn, not items: to a screen reader each is a text, whole, in the order they stand, those the line has no
        // room for as well.
        void accessibility(std::vector<funkgui::A11yItem>& out) const override
        {
            for (std::size_t i = 0; i < said_.size(); ++i)
            {
                funkgui::A11yItem it;
                it.id = a11yBase_ + static_cast<std::uint32_t>(i);
                it.role = funkgui::A11yRole::staticText;
                it.bounds = { plot_.x + 40.0f, plot_.y - 18.0f, plot_.w - 40.0f, 14.0f };
                it.title = "Check: " + said_[i];
                it.readOnly = true;
                out.push_back(std::move(it));
            }
            Workspace::accessibility(out);
        }

        const char* id() const override { return "valves"; }
        const char* title() const override { return "VALVES"; }
        std::vector<std::string> sections() const override { return { "valve" }; }

        // What the reference's CAM DIAL (spec.valve.cam) does in this build (N1's finding, the lead's word, 26 Nov):
        // under the Reference model it is the engine's cams; under Lab a piston engine's cams are the intake and exhaust
        // pages and the dial is read by nothing, while a rotary's ports still run from it. A two-stroke: unknown, as its
        // VALVES shows its ports alone (N1: nothing reads spec.valve there). X-050.
        enum class Dial { unknown, reference, labDead, labPorts };
        Dial dial() const
        {
            const int f = en::findField(ctx_.doc, path(VF::model));
            const double m = f >= 0 ? ctx_.doc.get(f) : en::kNaN;
            if (!std::isfinite(m) || engine::twoStrokeOf(ctx_.doc).on)
                return Dial::unknown;
            if (m < 0.5)
                return Dial::reference;
            return en::layoutOf(ctx_.doc).rotors > 0 ? Dial::labPorts : Dial::labDead;
        }
        static constexpr const char* kLabOff = "THE LAB IS OFF: ITS FIELDS TAKE EFFECT WITH THE LAB MODEL; THE ENGINE RUNS THE CAM DIAL";

        // The frame's generated valve page (nothing selected) carries the lab-off words of the named pages on a Reference
        // build. A Lab piston build gets no line (the lead, 26 Nov): with the dial gone nothing is promised, and the cams
        // are the page's next sections; a line there would be warning-coloured words on every healthy build.
        std::vector<std::string> sectionNotes(const std::string& section) const override
        {
            if (section != "valve")
                return {};
            switch (dial())
            {
                case Dial::reference: return { kLabOff };
                default: return {};
            }
        }
        // ... and leaves out the dial where nothing reads it (the cams are the page's next sections), and what a free valve
        // leaves unread.
        std::vector<std::string> sectionOmits(const std::string& section) const override
        {
            std::vector<std::string> out;
            if (section != "valve")
                return out;
            std::vector<VF> unread = unreadByFree(ctx_.doc);
            if (dial() == Dial::labDead)
                unread.push_back(VF::cam);
            for (const VF x : unread)
                if (const int f = en::findField(ctx_.doc, path(x)); f >= 0)
                    out.push_back(ctx_.doc.info(f).path);
            return out;
        }
        std::string omitReason(const std::string& section, const std::string& omitted) const override
        {
            if (section == "valve")
                for (const VF x : unreadByFree(ctx_.doc))
                    if (en::fieldPath(ctx_.doc, path(x)) == omitted)
                        return whyUnread(x);
            return {};
        }
        // The model switched (or the engine became a rotary), a valve made free or a cam's: the pages say so at once, not at
        // the next selection.
        std::uint64_t inspectorKey() const override
        {
            const auto isFree = [this](VF kind) { return valves::fieldValue(ctx_.doc, kind) >= 0.5 ? std::uint64_t{ 1 } : std::uint64_t{ 0 }; };
            return 1 + static_cast<std::uint64_t>(dial()) + 8 * isFree(VF::inKind) + 16 * isFree(VF::exKind);
        }
        bool moving() const override { return drag_ >= 0 || Workspace::moving(); }
        HandleSet* handles() const noexcept { return handles_; }
        // A handle takes this press: the frame opens no card of the part over the drawing.
        bool onHandle(Point pt) const override { return handles_ != nullptr && handles_->shown() && handles_->contains(pt); }
        // Tab's order on the pilot: the handles, then the rest of the stage. The set lies over the other items, so it is the
        // board's last, and the board's own order would come to it after the small stage's buttons.
        bool key(const funkgui::KeyEvent& e) override
        {
            if (handles_ == nullptr || !handles_->shown() || e.key != funkgui::Key::tab || e.mods.cmd || e.mods.ctrl || e.mods.alt)
                return Board::key(e);
            std::vector<int> stops;
            for (int i = 0; i < count(); ++i)
                if (&item(i) == handles_)
                    stops.insert(stops.begin(), i);
                else if (item(i).shown() && item(i).focusable())
                    stops.push_back(i);
            const auto on = std::find(stops.begin(), stops.end(), focus());
            if (on == stops.begin() && handles_->key(e, *gestures()))
                return true;   // from handle to handle
            const int step = e.mods.shift ? -1 : 1, last = static_cast<int>(stops.size()) - 1;
            for (int at = on == stops.end() ? (step > 0 ? 0 : last) : static_cast<int>(on - stops.begin()) + step; at >= 0 && at <= last; at += step)
                if (focusByKey(stops[static_cast<std::size_t>(at)], step))
                    return true;
            setFocus(-1);
            return false;      // past the stage's last: the frame's turn
        }

        std::uint64_t drawKey() const override
        {
            DrawKey k;
            k.mix(ctx_.doc.revision()).mix(ctx_.selection.revision()).mix(ctx_.units.revision());
            const double a = crankAngle();
            k.mix(std::isfinite(a) ? static_cast<std::int64_t>(std::lround(a * 2.0)) : -1);
            for (const char* n : { en::kTelPurity, en::kTelDelivery, en::kTelTrapping, en::kTelPowerValve, en::kTelCrankcase,
                                   kTelInPhase, kTelExPhase, kTelInTarget, kTelExTarget, kTelStage, kTelLift, kTelFloat, kTelFloatEx, en::kTelRedline, kTelFloating,
                                   kTelActive, en::kTelSpeed, kTelEvents[0], kTelEvents[1], kTelEvents[2], kTelEvents[3], kTelEvents[4] })
                k.mix(static_cast<float>(ctx_.live.get(n)));
            k.mix(drag_).mix(hot_).mix(static_cast<float>(yMax_)).mix(two_).mix(scopeVersion_).mix(tab_);
            if (handles_ != nullptr)
                k.mix(handles_->drawKey());
            // the oil, as the words say it: whole degrees, and whether it holds the phasers or stage B
            const double oilT = ctx_.live.get(kTelOilTemp);
            k.mix(std::isfinite(oilT) ? static_cast<std::int64_t>(std::lround(oilT)) : -1);
            {
                const double dp = ctx_.live.get(kTelDpOverlap);   // as the ring says it: whole kPa
                k.mix(std::isfinite(dp) ? static_cast<std::int64_t>(std::lround(dp / 1000.0)) : -999999);
            }
            for (const char* n : { kTelWaiting, kTelWaitTemp, kTelCoolant })
            {
                const double v = ctx_.live.get(n);
                k.mix(std::isfinite(v) ? static_cast<std::int64_t>(std::lround(v)) : -1);
            }
            return k.h;
        }

        // The inspector for what is selected: a cam (both its stages and its phaser), the timing (both cams and the
        // model), the head (the bench's), the phasers and stages, the springs and deactivation. Nothing selected: the
        // generated pages of `valve`.
        std::string inspectorPage() const override { return pages::page(ctx_.doc, selectedPage()); }
        Outline inspectorOutline() const override { return pages::outline(ctx_.doc, selectedPage()); }
        pages::Page selectedPage() const
        {
            const std::string& s = ctx_.selection.path();
            const std::vector<VF> unread = unreadByFree(ctx_.doc);   // (no row for what the simulator reads nothing from)
            // the sections, each field's label short (its section names the valve): the order a cam card reads in
            Outline gone;
            const auto sec = [&](const char* title, std::initializer_list<VF> l, std::vector<std::string> labels) {
                pages::Section s;
                s.title = title;
                std::size_t k = 0;
                for (VF x : l)
                {
                    std::string q = en::fieldPath(ctx_.doc, path(x));
                    if (!q.empty() && std::find(unread.begin(), unread.end(), x) != unread.end())
                        gone.push_back(outline::absent(ctx_.doc, q, whyUnread(x)));   // (the search answers for it)
                    else if (!q.empty())
                    {
                        s.paths.push_back(std::move(q));
                        s.labels.push_back(k < labels.size() ? labels[k] : std::string());
                    }
                    ++k;
                }
                return s;
            };
            const std::vector<std::string> cam = { "ACTUATION", "DURATION, SEAT", "DURATION, 1 MM", "LIFT", "CENTRELINE", "FATNESS" };
            const std::vector<std::string> camB = { "DURATION, SEAT", "DURATION, 1 MM", "LIFT", "CENTRELINE" };
            // a free valve's: its own events in the lobe's place, and in a line what became of the lobe's rows
            const auto partOf = [&](bool intake) {
                const bool isFree = valves::fieldValue(ctx_.doc, intake ? VF::inKind : VF::exKind) >= 0.5;
                if (!isFree)
                    return intake ? sec("INTAKE CAM", { VF::inKind, VF::inDurSeat, VF::inDur1mm, VF::inLift, VF::inCentre, VF::inFat }, cam)
                                  : sec("EXHAUST CAM", { VF::exKind, VF::exDurSeat, VF::exDur1mm, VF::exLift, VF::exCentre, VF::exFat }, cam);
                const std::vector<std::string> own = { "ACTUATION", "OPENS", "CLOSES", "FLANKS", "LIFT" };
                pages::Section s = intake ? sec("FREE INTAKE", { VF::inKind, VF::freeInOpen, VF::freeInClose, VF::freeFlank, VF::inLift,
                                                                 VF::inDurSeat, VF::inDur1mm, VF::inCentre, VF::inFat }, own)
                                          : sec("FREE EXHAUST", { VF::exKind, VF::freeExOpen, VF::freeExClose, VF::freeFlank, VF::exLift,
                                                                  VF::exDurSeat, VF::exDur1mm, VF::exCentre, VF::exFat }, own);
                pages::add(s.after, pages::words("A free valve has its events, not a lobe: the cam's durations, centreline and fatness, on either "
                                               "stage, are kept in the build and do nothing. Its flanks are in crank degrees, not a time."));
                return s;
            };
            const pages::Section inA = partOf(true), exA = partOf(false);
            const pages::Section inB = sec("INTAKE, STAGE B", { VF::inDurSeatB, VF::inDur1mmB, VF::inLiftB, VF::inCentreB }, camB);
            const pages::Section exB = sec("EXHAUST, STAGE B", { VF::exDurSeatB, VF::exDur1mmB, VF::exLiftB, VF::exCentreB }, camB);
            // The dial where it is read (the Reference model; a rotary's ports under Lab), else left out, with no line.
            const Dial d = dial();
            pages::Section model = d == Dial::labDead ? sec("MODEL", { VF::model }, { "MODEL" })
                                                      : sec("MODEL", { VF::model, VF::cam }, { "MODEL", d == Dial::labPorts ? "PORT TIMING" : "CAM DIAL" });
            // The Rows show a field's own label ("Cam") and draw every note in the accent colour (no neutral one): the
            // dial's job on a rotary in words.
            if (d == Dial::labPorts)
                model.warnings.push_back("ON A ROTARY THE CAM DIAL TIMES THE PORTS");
            const pages::Section timing = sec("VARIABLE TIMING", { VF::inPhaseRange, VF::exPhaseRange, VF::phaseRate },
                                              { "INTAKE RANGE", "EXHAUST RANGE", "SPEED" });
            pages::Section stages = sec("TWO STAGES", { VF::stages, VF::stageSpeed, VF::stageHyst }, { "TWO STAGES", "CHANGE AT", "HYSTERESIS" });
            if (valves::fieldValue(ctx_.doc, VF::inKind) >= 0.5 && valves::fieldValue(ctx_.doc, VF::exKind) >= 0.5 && !gone.empty())
                pages::add(stages.after, pages::words(whyUnread(VF::stages)));
            const pages::Section lift = sec("LIFT CONTROL", { VF::liftControl, VF::liftMin, VF::liftThrottle },
                                            { "CONTINUOUS", "LEAST LIFT", "LOAD BY LIFT" });
            const pages::Section deac = sec("DEACTIVATION", { VF::deacMask, VF::deacLow, VF::deacHigh, VF::deacLoad },
                                            { "MAY REST", "FROM", "TO", "BELOW LOAD" });
            const pages::Section springs = sec("SPRINGS", { VF::train, VF::springRate, VF::springPreload, VF::valveMass },
                                               { "TRAIN", "RATE", "PRELOAD", "VALVE MASS" });
            pages::Section head = sec("HEAD", { VF::valves, VF::dIn, VF::dEx, VF::portIn, VF::portEx },
                                      { "VALVES", "INTAKE DIA", "EXHAUST DIA", "INTAKE PORT", "EXHAUST PORT" });
            // X-050's other side (N1, 26 Nov): the Reference model reads none of these; its valves' areas are the bore's
            // (valvetrain.fm: the curtain at full lift a share of the piston's area).
            if (dial() == Dial::reference)
                head.warnings.push_back("THE LAB IS OFF: THE REFERENCE MODEL SIZES ITS VALVES FROM THE BORE; THESE TAKE EFFECT WITH THE LAB MODEL");
            if (engine::twoStrokeOf(ctx_.doc).on)
            {
                const pages::Section ports{ "PORTS", { "engine.tsExhaustDur", "engine.tsExhaustWidth", "engine.tsExhaustRadius",
                                                       "engine.tsTransferDur", "engine.tsTransferWidth", "engine.tsTransferRadius",
                                                       "engine.tsPortCd" },
                                            { "EXHAUST OPEN", "EXHAUST WIDTH", "EXHAUST CORNERS", "TRANSFERS OPEN", "TRANSFER WIDTH",
                                              "TRANSFER CORNERS", "DISCHARGE" } };
                const pages::Section valve{ "POWER VALVE", { "engine.tsValveDur", "engine.tsValveFrom", "engine.tsValveTo" },
                                            { "SHUT: OPEN FOR", "OPENS FROM", "FULLY OPEN AT" } };
                const pages::Section cc{ "CRANKCASE", { "engine.tsCrankcaseRatio", "engine.tsInletKind", "engine.tsInletArea",
                                                        "engine.tsReedFull", "engine.tsReedHz", "engine.tsReedDamping",
                                                        "engine.tsDiscOpen", "engine.tsDiscDur", "engine.tsPistonDur", "engine.tsCarbArea" },
                                         { "COMPRESSION", "INLET", "INLET AREA", "REED FULL AT", "REED HZ", "REED DAMPING",
                                           "DISC OPENS", "DISC OPEN FOR", "PORT OPEN FOR", "CARB AREA" } };
                const pages::Section scav{ "SCAVENGING", { "engine.tsMixing", "engine.tsShortCircuit" }, { "MIXING", "SHORT-CIRCUITED" } };
                if (s == "valve.ports")
                    return { { ports, valve }, {}, {}, {} };
                if (s == "valve.powervalve")
                    return { { valve, ports }, {}, {}, {} };
                if (s == "valve.crankcase")
                    return { { cc }, {}, {}, {} };
                if (s == "valve.scavenging")
                    return { { scav }, {}, {}, {} };
                return { { ports, valve, cc, scav }, "A TWO-STROKE: PORTS IN PLACE OF VALVES", {}, {} };
            }
            const Train t = train();
            const std::string labNote = t.labOff ? "THE LAB IS OFF: THESE TAKE EFFECT WITH THE LAB MODEL" : "";
            if (s == "valve.intake")
                return { stageB(t) ? std::vector{ inB, inA, timing } : std::vector{ inA, inB, timing }, labNote, gone, {} };
            if (s == "valve.exhaust")
                return { stageB(t) ? std::vector{ exB, exA, timing } : std::vector{ exA, exB, timing }, labNote, gone, {} };
            if (s == "valve.timing")
                return { { model, inA, exA }, labNote, gone, {} };
            if (s == "valve.head")
                return { { head }, "THE BENCH IS FROM THESE AND THE BORE", {}, {} };
            if (s == "valve.phasers")
                return { { timing, stages, lift }, labNote, gone, {} };
            if (s == "valve.springs")
                return { { springs, deac }, labNote, {}, {} };
            return {};
        }

        void pointerDown(const funkgui::PointerEvent& e) override
        {
            const Point pt{ e.x, e.y };
            if (handles_ != nullptr)
            {
                if (onHandle(pt))
                {
                    Board::pointerDown(e);
                    return;
                }
                setFocus(-1);   // a press elsewhere on the stage lets go of the handle the keyboard had
            }
            const int h = handleAt(pt);
            if (h >= 0)
            {
                take(h, pt);
                ctx_.doc.beginGesture();
                ctx_.selection.select(h >= kPortHandle ? "valve.ports" : h < exPeak ? "valve.intake" : "valve.exhaust");
                return;
            }
            const std::string hit = regionAt(pt);
            if (!hit.empty())
                ctx_.selection.select(hit);
            else
                Board::pointerDown(e);
        }
        void pointerDrag(const funkgui::PointerEvent& e) override
        {
            if (drag_ >= 0)
                dragTo({ e.x, e.y });
            else
                Board::pointerDrag(e);
        }
        void pointerUp(const funkgui::PointerEvent& e) override
        {
            if (drag_ >= 0)
            {
                dragTo({ e.x, e.y });   // where it is let go, though no move said so (nothing when it was only a press)
                ctx_.doc.endGesture();
                drag_ = -1;
            }
            else
                Board::pointerUp(e);
        }
        void pointerMove(const funkgui::PointerEvent& e) override
        {
            if (handles_ != nullptr)
                Board::pointerMove(e);   // (first: the handles learn there which of them the pointer is on)
            hot_ = handleAt({ e.x, e.y });
            const int g = gripAt({ e.x, e.y });
            ctx_.selection.hover(g >= 0                  ? camOf(g)
                                 : onHandle({ e.x, e.y }) ? "valve.head"
                                 : hot_ >= kPortHandle   ? "valve.ports"
                                 : hot_ >= 0             ? (hot_ < exPeak ? "valve.intake" : "valve.exhaust")
                                                         : regionAt({ e.x, e.y }));
            if (handles_ == nullptr)
                Board::pointerMove(e);
        }
        void closeGestures() override
        {
            if (drag_ >= 0)
            {
                ctx_.doc.endGesture();
                drag_ = -1;
            }
            Board::closeGestures();
        }

    protected:
        void layout(const Rect& s) override
        {
            if (handles_ != nullptr)
                handles_->setPlace(s, true);
            const float pad = 16.0f;
            const Rect in{ s.x + pad, s.y + pad, s.w - 2 * pad, s.h - 2 * pad };
            compact_ = in.w < 980.0f;
            two_ = engine::twoStrokeOf(ctx_.doc).on;
            const char* four[3] = { "Bench", "Phasers", "Springs" };
            const char* twoNames[3] = { "Power valve", "Crankcase", "Scavenge" };
            for (int i = 0; i < 3; ++i)
                tabs_[i]->setTitle(two_ ? twoNames[i] : four[i]);
            hasPhasers_ = hasPhasers();
            hasLive_ = hasLive();
            head_ = {};
            const bool withHead = tabs_[kHeadTab] != nullptr && !two_;
            if (tab_ == kHeadTab && !withHead)
                tab_ = 0;
            // on a wide stage too low for a panel of its own the head shares the bench's
            shares_ = withHead && !compact_ && in.h < kHeadOwn;
            if (compact_)
            {
                // the editor across the stage; under it the timing ring, and a panel of tabs for the rest
                const float hE = std::floor(in.h * 0.56f), wRing = std::floor(std::min(in.w * 0.4f, 300.0f));
                editor_ = { in.x, in.y, in.w, hE };
                ring_ = { in.x, in.y + hE + kGap, wRing, in.h - hE - kGap };
                bench_ = phasers_ = live_ = { ring_.right() + kGap, ring_.y, in.w - wRing - kGap, ring_.h };
                for (int i = 0; i < 3; ++i)
                    tabs_[i]->setPlace(tabPlace(i), true);
                if (tabs_[kHeadTab] != nullptr)
                    tabs_[kHeadTab]->setPlace(tabPlace(kHeadTab), withHead);
                if (withHead)
                    head_ = bench_;
                const Rect e = content(editor_);
                plot_ = { e.x + 44.0f, e.y + 46.0f, e.w - 52.0f, e.h - 46.0f - 62.0f };
                return;
            }
            for (Button* b : tabs_)
                if (b != nullptr)
                    b->setPlace({}, false);
            // the editor takes what the lower panels leave: they fold to a line each when the build has nothing for them
            // (the head's words want 300 px)
            const float wR = compact_ ? std::floor(in.w * 0.38f)
                                      : std::clamp(std::floor(in.w * 0.3f), withHead ? kHeadW + 2.0f * lk::kPad : 280.0f, 460.0f);
            const float wL = in.w - wR - kGap;
            const float hP = hasPhasers_ ? 132.0f : 34.0f, hL = hasLive_ ? 150.0f : 34.0f;
            const float hB = std::max(hP, hL);
            editor_ = { in.x, in.y, wL, in.h - hB - kGap };
            const float wP = std::floor((wL - kGap) * 0.5f);
            phasers_ = { in.x, editor_.bottom() + kGap, wP, hB };
            live_ = { phasers_.right() + kGap, phasers_.y, wL - wP - kGap, hB };
            // the ring over the bench; the head, where it has a panel of its own, between them
            const float hH = withHead && !shares_ ? kHeadH + 26.0f + lk::kPad : 0.0f;
            const float hR = std::floor(hH > 0.0f ? (in.h - hH - 2.0f * kGap) * 0.56f : in.h * 0.5f);
            ring_ = { editor_.right() + kGap, in.y, wR, hR };
            if (hH > 0.0f)
                head_ = { ring_.x, ring_.bottom() + kGap, wR, hH };
            const float yB = (hH > 0.0f ? head_.bottom() : ring_.bottom()) + kGap;
            bench_ = { ring_.x, yB, wR, in.bottom() - yB };
            if (shares_)
            {
                head_ = bench_;
                tabs_[0]->setPlace(tabPlace(0), true);
                tabs_[kHeadTab]->setPlace(tabPlace(1), true);
            }
            const Rect e = content(editor_);
            plot_ = { e.x + 44.0f, e.y + 46.0f, e.w - 52.0f, e.h - 46.0f - 62.0f };
        }

        // A tab of the panel the bench is in.
        Rect tabPlace(int i) const { return { bench_.x + lk::kPad + 84.0f * static_cast<float>(i), bench_.y + 6.0f, 80.0f, 20.0f }; }
        // Whether the head is what its panel shows now, and the bench.
        bool headShown() const { return head_.w > 0.0f && ((!compact_ && !shares_) || tab_ == kHeadTab); }
        bool benchShown() const { return compact_ ? tab_ == 0 : !shares_ || tab_ != kHeadTab; }
        // The head's drawing in its panel (under the tabs where it has some: their row is the title's).
        Rect headAt() const { return content(head_); }

        bool hasPhasers() const
        {
            if (engine::twoStrokeOf(ctx_.doc).on)
                return true;
            for (VF f : { VF::inPhaseRange, VF::exPhaseRange, VF::stages, VF::liftControl })
                if (en::findField(ctx_.doc, path(f)) >= 0)
                    return true;
            return false;
        }
        bool hasLive() const
        {
            if (engine::twoStrokeOf(ctx_.doc).on)
                return true;
            return en::findField(ctx_.doc, path(VF::springRate)) >= 0 || en::findField(ctx_.doc, path(VF::deacMask)) >= 0
                || ctx_.live.has(kTelFloat) || ctx_.live.has(kTelActive);
        }

        void step(float) override
        {
            // a build that gains or loses the lower panels' fields lays out again
            if (hasPhasers() != hasPhasers_ || hasLive() != hasLive_ || engine::twoStrokeOf(ctx_.doc).on != two_)
                arrange();
            if (two_)
            {
                // the Scope's two-stroke arrays (the ports' shares, the crankcase's pressure), read while shown
                const std::uint64_t g = ctx_.scope.generation();
                if (g != scopeGen_ || !scopeRead_)
                {
                    scopeGen_ = g;
                    scopeRead_ = true;
                    readPortScope();
                }
            }
            // What a screen reader has of the amber lines, and that they changed. Made again only when what they are made of has moved: the
            // build, the units, and what the simulator says of the float (the cams' solve is half a millisecond: not for every frame).
            {
                DrawKey k;
                k.mix(ctx_.doc.revision()).mix(ctx_.units.revision()).mix(two_);
                for (const char* n : { kTelFloat, kTelFloatEx, en::kTelRedline })
                    k.mix(static_cast<float>(ctx_.live.get(n)));
                if (k.h != saidOf_)
                {
                    saidOf_ = k.h;
                    std::vector<std::string> now;
                    if (!two_)
                        for (const Warning& w : warnings(train()))
                            now.push_back(spoken(w.words));
                    if (now != said_)
                    {
                        said_ = std::move(now);
                        bump();
                    }
                }
            }
            // the lift axis: the larger lobe and a quarter, of the build as it is; held still while a handle is dragged
            if (drag_ < 0 && (handles_ == nullptr || (handles_->held() < 0 && handles_->busy() < 0)) && axisOf_ != ctx_.doc.revision())
            {
                axisOf_ = ctx_.doc.revision();
                const Train t = train();
                double most = 0.0;
                for (const Lobe* l : { &t.in, &t.ex, &t.inB, &t.exB })
                    if (l->known())
                        most = std::max(most, std::isfinite(l->lift) ? l->lift : 1.0);
                yMax_ = most > 0.0 ? most * 1.3 : 0.015;
            }
            placeHandles();
        }

        void drawStage(Canvas& c, const funkgui::Theme& th) const override
        {
            const lk::Palette p = lk::Palette::of(th);
            if (two_)
            {
                const engine::TwoStroke ts = engine::twoStrokeOf(ctx_.doc);
                drawPorts(c, p, ts);
                drawPortRing(c, p, ts);
                if (!compact_ || tab_ == 0)
                    drawPowerValve(c, p, ts);
                if (!compact_ || tab_ == 1)
                    drawCrankcase(c, p, ts);
                if (!compact_ || tab_ == 2)
                    drawScavenging(c, p, ts);
                return;
            }
            const Train t = train();
            drawEditor(c, p, t);
            drawRing(c, p, t);
            if (benchShown())
                drawBench(c, p, t);
            if (headShown())
                drawHeadPanel(c, p);
            if (!compact_ || tab_ == 1)
                drawPhasers(c, p, t);
            if (!compact_ || tab_ == 2)
                drawLive(c, p, t);
        }

    private:
        // ---- the editor's axes ---------------------------------------------------------------------------------------
        static constexpr double kA0 = 0.0;
        // the cycle across the plot: a four-stroke's 720 degrees, a two-stroke's 360
        double span() const { return two_ ? 360.0 : 720.0; }
        float X(double a) const { return plot_.x + static_cast<float>((a - kA0) / (span() - kA0)) * plot_.w; }
        double angleAt(float x) const { return kA0 + (x - plot_.x) / plot_.w * (span() - kA0); }
        bool metres(const Lobe& l) const { return std::isfinite(l.lift); }
        float Y(double lift) const { return plot_.bottom() - static_cast<float>(lift / yMax_) * plot_.h; }
        double liftAt(float y) const { return (plot_.bottom() - y) / plot_.h * yMax_; }

        double crankAngle() const
        {
            const double c = ctx_.live.get(en::kTelCrank);
            return std::isfinite(c) ? en::wrap(c, 720.0) : en::kNaN;
        }
        // A lobe as it runs now: shifted by its phaser (the intake's advances, the exhaust's retards).
        static double phaseShift(bool intake, double phase) { return std::isfinite(phase) ? (intake ? -phase : phase) : 0.0; }

        Train train() const { return trainOf(ctx_.doc); }

        // Stage B is what runs (and what the handles edit) while telemetry says it is engaged.
        // What holds the cams back, in the words the PHASERS AND STAGES panel shows ("" : nothing)
        // The overlap's pressure in words: { "-63 kPa", "BACK-FILLS" } or { "+12 kPa", "SCAVENGES" }; empty with no
        // reading (absent, or N1's 0)
        struct OverlapPressure
        {
            std::string number, unit, word;
            bool backfills = false;
        };
        OverlapPressure overlapPressure() const
        {
            OverlapPressure o;
            const double dp = ctx_.live.get(kTelDpOverlap);
            if (!std::isfinite(dp) || dp == 0.0)
                return o;
            o.backfills = dp < 0.0;
            o.number = (dp > 0.0 ? "+" : "-") + ctx_.units.number(Quantity::pressure, std::fabs(dp));
            o.unit = ctx_.units.unit(Quantity::pressure).name;
            o.word = o.backfills ? "BACK-FILLS" : "SCAVENGES";
            return o;
        }
    public:
        // A phaser band's words over the editor: "INTAKE PHASER 60 DEG", or why it waits
        std::string bandWords(bool intake, double range) const
        {
            const std::string wait = phaserWaitWords(ctx_.live, ctx_.units, intake, true);
            return std::string(intake ? "INTAKE PHASER " : "EXHAUST PHASER ") + (wait.empty() ? deg(range) + " DEG" : wait);
        }
        // The stage's speed in the PHASERS AND STAGES panel: "B from 3100 rpm"
        std::string stageFromWords(const Train& t) const
        {
            return "B from " + (std::isfinite(t.stageSpeed) ? ctx_.units.format(Quantity::rotation, t.stageSpeed, 0) : std::string("-"));
        }
        // For tests: the words as the page draws them now ("" where the build has none)
        std::string pageWords(int which) const
        {
            const Train t = train();
            if (which == 0)
                return t.inPhaseRange > 0.0 ? bandWords(true, t.inPhaseRange) : std::string();
            if (which == 1)
                return t.exPhaseRange > 0.0 ? bandWords(false, t.exPhaseRange) : std::string();
            return t.stages ? stageFromWords(t) : std::string();
        }
        std::string overlapWords() const
        {
            const OverlapPressure o = overlapPressure();
            return o.number.empty() ? std::string() : o.number + " " + o.unit + " " + o.word;
        }
    private:
        std::string phaserHeldText(bool intake = true) const { return phaserWaitWords(ctx_.live, ctx_.units, intake); }
        std::string stageHeldText() const { return stageWaitWords(ctx_.live, ctx_.units); }
    public:
        // For tests: the oil's words as drawn now (the phasers' and stage B's, where the build has them)
        std::string oilWords() const
        {
            const Train t = train();
            std::string w;
            if (t.inPhaseRange > 0.0)
                w += phaserHeldText(true);
            if (t.exPhaseRange > 0.0)
                w += (w.empty() ? "" : " | ") + phaserHeldText(false);
            if (t.stages)
                w += (w.empty() ? "" : " | ") + stageHeldText();
            return w;
        }
    private:
        bool stageB(const Train& t) const { return t.stages && t.inB.known() && t.exB.known() && ctx_.live.get(kTelStage) >= 0.5; }
        const Lobe& lobe(const Train& t, bool intake) const
        {
            return stageB(t) ? (intake ? t.inB : t.exB) : (intake ? t.in : t.ex);
        }
        const Lobe& ghost(const Train& t, bool intake) const
        {
            return stageB(t) ? (intake ? t.in : t.ex) : (intake ? t.inB : t.exB);
        }

        // The lobe the handles stand on and write: the engaged stage's; while one is held, the stage it was taken on.
        bool editsB(const Train& t) const { return drag_ >= 0 ? heldB_ && t.inB.known() && t.exB.known() : stageB(t); }
        const Lobe& edited(const Train& t, bool intake) const
        {
            return editsB(t) ? (intake ? t.inB : t.exB) : (intake ? t.in : t.ex);
        }
        Point handlePoint(int h, const Train& t) const
        {
            return lobePoint(edited(t, h < exPeak), h % 3);
        }
        // A two-stroke's handles: each port's opening and closing marks (the exhaust's, then the transfers').
        static constexpr int kPortHandle = 100;
        Point portHandle(int h, const engine::TwoStroke& t) const
        {
            const double dur = h < 2 ? t.exDur : t.trDur;
            return { X(h % 2 == 0 ? 180.0 - 0.5 * dur : 180.0 + 0.5 * dur), plot_.bottom() };
        }
        int handleAt(Point pt) const
        {
            if (two_)
            {
                const engine::TwoStroke t = engine::twoStrokeOf(ctx_.doc);
                for (int h = 0; h < 4; ++h)
                {
                    const Point q = portHandle(h, t);
                    if (std::isfinite(q.x) && std::fabs(pt.x - q.x) < 8.0f && std::fabs(pt.y - q.y) < 11.0f)
                        return kPortHandle + h;
                }
                return -1;
            }
            const Train t = train();
            if (!t.editable || handles_ != nullptr)   // the pilot's: the set's own hit test
                return -1;
            int best = -1;
            float bestD = 11.0f * 11.0f;
            for (int h = 0; h < handleCount; ++h)
            {
                const Point q = handlePoint(h, t);
                const float dx = pt.x - q.x, dy = pt.y - q.y, d = dx * dx + dy * dy;
                if (d < bestD)
                {
                    bestD = d;
                    best = h;
                }
            }
            return best;
        }

        // The events, the overlap as the cams run now: the simulator's when it says
        // (of the stage `engaged`), else the seat's moved by the phasers.
        Events eventsNow(const Lobe& li, const Lobe& le, bool engaged = true) const
        {
            Events ev = eventsOf(li, le);
            if (const double ov = ctx_.live.get(kTelEvents[4]); engaged && std::isfinite(ov))
                ev.overlap = ov;
            else if (std::isfinite(ev.overlap))
                ev.overlap = std::max(0.0, ev.overlap - phaseShift(true, ctx_.live.get(kTelInPhase)) + phaseShift(false, ctx_.live.get(kTelExPhase)));
            return ev;
        }

        // The piston's crown near the overlap's top: how far it stands below a closed valve (m) at the cycle's angle a (a
        // flat top, no pockets), and the least room a lobe leaves over it, and where.
        struct Crown
        {
            bool known = false;
            double clear = en::kNaN;
            en::Cylinder cyl;
            double room(double a) const { return clear + en::pistonDrop(a - 360.0, cyl.radius(), cyl.rod); }
            std::pair<double, double> least(const Lobe& l, double shift) const
            {
                if (!known)
                    return { en::kNaN, en::kNaN };
                double most = 1e9, at = en::kNaN;
                for (double a = 300.0; a <= 420.0; a += 0.5)
                    if (const double r = room(a) - l.liftAt(a - shift); r < most)
                    {
                        most = r;
                        at = a;
                    }
                return { most, at };
            }
        };
        Crown crownOf(const Train& t) const
        {
            Crown k;
            k.cyl = en::cylinderOf(ctx_.doc, en::layoutOf(ctx_.doc));
            k.known = k.cyl.known() && std::isfinite(k.cyl.compression) && k.cyl.compression > 1.05 && metres(t.in);
            if (k.known)
                k.clear = k.cyl.stroke / (k.cyl.compression - 1.0);
            return k;
        }

        // ---- the shared handles (the pilot's) ------------------------------------------------------------------------
        // Six to a lobe pair (Handle's order), three pairs: stage A's, stage B's, the free valves'. Each writes its own
        // pair's fields, whatever stage the engine engages meanwhile; placeHandles() shows the pair the editor edits.
        enum Pair : int { pairA, pairB, pairFree };
        static constexpr int kGrips = 3 * static_cast<int>(handleCount);
        static const char* camOf(int h) { return h % handleCount < exPeak ? "valve.intake" : "valve.exhaust"; }
        VF centreOf(bool intake, bool b) const { return intake ? (b ? VF::inCentreB : VF::inCentre) : (b ? VF::exCentreB : VF::exCentre); }
        VF seatOf(bool intake, bool b) const { return intake ? (b ? VF::inDurSeatB : VF::inDurSeat) : (b ? VF::exDurSeatB : VF::exDurSeat); }
        VF oneMmOf(bool intake, bool b) const { return intake ? (b ? VF::inDur1mmB : VF::inDur1mm) : (b ? VF::exDur1mmB : VF::exDur1mm); }
        VF liftOf(bool intake, bool b) const { return intake ? (b ? VF::inLiftB : VF::inLift) : (b ? VF::exLiftB : VF::exLift); }

        HandleValue valueOf(VF f) const { return tee::ui::fieldValue(ctx_.doc, en::fieldPath(ctx_.doc, path(f))); }
        HandleValue liftValue(bool intake, bool b) const
        {
            HandleValue v = valueOf(liftOf(intake, b));
            v.step = 0.0001;   // a cam card's tenth of a millimetre
            return v;
        }
        // The ramps' band for a lift and a fatness, kept for the last few asked (rampBand is not for every frame).
        RampBand bandOf(double lift, double fat) const
        {
            for (const Band& k : bands_)
                if (k.lift == lift && k.fat == fat)
                    return k.band;
            Band& k = bands_[bandNext_++ % bands_.size()];
            k = { lift, fat, rampBand(lift, fat) };
            return k.band;
        }
        // A seat mark's: the seat duration, the 1 mm duration the same distance under it. It stops where either would leave
        // its range, so the ramps are never squeezed, and where the lobe could no longer be made with them: their difference r
        // is kept, and what the generator can make is a share, so the seat goes from r / (1 - least) to r / (1 - most), in
        // whole degrees. A cam that comes from outside the band (a file's) may be moved towards it, and back where it was.
        HandleValue seatValue(int h, bool intake, bool b)
        {
            HandleValue v = valueOf(seatOf(intake, b));
            const int fs = en::findField(ctx_.doc, path(seatOf(intake, b))), f1 = en::findField(ctx_.doc, path(oneMmOf(intake, b)));
            if (fs < 0 || f1 < 0)
                return v;
            v.set = [this, fs, f1](double dur) {
                const double ramp = ctx_.doc.get(fs) - ctx_.doc.get(f1);
                ctx_.doc.set(fs, dur);
                ctx_.doc.set(f1, dur - ramp);
            };
            v.stops = [this, fs, f1, h, intake, b] {
                const double seat = ctx_.doc.get(fs), ramp = seat - ctx_.doc.get(f1);
                const FieldInfo& one = ctx_.doc.info(f1);
                const auto say = [&](double d) { return ctx_.units.format(one.quantity, d, 0); };
                Stops s;
                s.lo = one.min + ramp;
                s.hi = one.max + ramp;
                s.loWhy = "the 1 mm duration is " + say(one.min) + " at least";
                s.hiWhy = "the 1 mm duration is " + say(one.max) + " at most";
                const Train t = train();
                const Lobe& l = b ? (intake ? t.inB : t.exB) : (intake ? t.in : t.ex);
                if (!metres(l) || !(ramp > 0.0))
                    return s;
                const RampBand band = bandOf(l.lift, l.fat);
                const double lo = std::ceil(ramp / (1.0 - band.least)), hi = std::floor(ramp / (1.0 - band.most));
                if (lo > s.lo)
                {
                    s.lo = lo;
                    s.loWhy = "the gentlest ramps this lobe can have: " + say(lo) + " at the seat for " + say(lo - ramp) + " at 1 mm";
                }
                if (hi < s.hi)
                {
                    s.hi = hi;
                    s.hiWhy = "the steepest ramps this lobe can have: " + say(hi) + " at the seat for " + say(hi - ramp) + " at 1 mm";
                }
                // where it is, and where a hand took it, are no worse than they were
                const int g = grips_[static_cast<std::size_t>(h)];
                const double was = g >= 0 && handles_->held() == g ? handles_->before(g) : seat;
                if (const double from = std::min(seat, was); from < s.lo)
                {
                    s.lo = from;
                    s.loWhy = "already past " + s.loWhy;
                }
                if (const double from = std::max(seat, was); from > s.hi)
                {
                    s.hi = from;
                    s.hiWhy = "already past " + s.hiWhy;
                }
                return s;
            };
            v.toDefault = [this, fs, f1] {
                ctx_.doc.set(fs, ctx_.doc.info(fs).def);
                ctx_.doc.set(f1, ctx_.doc.info(f1).def);
            };
            return v;
        }
        // A free valve's peak: the middle of its event (the cycle's degrees), both ends moved with it.
        HandleValue freeCentre(bool intake)
        {
            const int fo = en::findField(ctx_.doc, path(intake ? VF::freeInOpen : VF::freeExOpen));
            const int fc = en::findField(ctx_.doc, path(intake ? VF::freeInClose : VF::freeExClose));
            HandleValue v;
            if (fo < 0 || fc < 0)
                return v;
            v.info = ctx_.doc.info(fo);
            v.info.label = intake ? "Free intake, middle" : "Free exhaust, middle";
            const auto middle = [](double o, double c) { return en::wrap(o + 0.5 * en::wrap(c - o, 720.0), 720.0); };
            v.info.def = middle(ctx_.doc.info(fo).def, ctx_.doc.info(fc).def);
            v.get = [this, fo, fc, middle] { return middle(ctx_.doc.get(fo), ctx_.doc.get(fc)); };
            v.set = [this, fo, fc](double to) {
                const double half = 0.5 * en::wrap(ctx_.doc.get(fc) - ctx_.doc.get(fo), 720.0);
                ctx_.doc.set(fo, en::wrap(to - half, 720.0));
                ctx_.doc.set(fc, en::wrap(to + half, 720.0));
            };
            return v;
        }

        void makeHandles()
        {
            handles_ = &make<HandleSet>(ctx_.doc, ctx_.units);
            for (int h = 0; h < kGrips; ++h)
            {
                const int pair = h / handleCount, k = h % 3;
                const bool intake = h % handleCount < exPeak, b = pair == pairB, freeValve = pair == pairFree;
                const std::string cam = std::string(intake ? "Intake" : "Exhaust") + (b ? " B" : "");
                HandleDef d;
                d.name = cam + (k == 0 ? (freeValve ? " valve" : " cam") : k == 1 ? " opening" : " closing");
                if (k == 0)
                {
                    d.x = freeValve ? freeCentre(intake) : valueOf(centreOf(intake, b));
                    d.y = liftValue(intake, b);
                    d.grip = GripShape::ring;
                }
                else
                {
                    d.x = freeValve ? valueOf(intake ? (k == 1 ? VF::freeInOpen : VF::freeInClose) : (k == 1 ? VF::freeExOpen : VF::freeExClose))
                                    : seatValue(h, intake, b);
                    d.grip = GripShape::tab;
                }
                d.taken = [this, h] { ctx_.selection.select(camOf(h)); };
                d.doubt = [this, h] { return roomDoubt(h); };
                d.readout = [this, h] { return follows(h); };
                grips_[static_cast<std::size_t>(h)] = handles_->add(std::move(d));
            }
            for (const bool intake : { true, false })
                headGrips_[intake ? 0 : 1] = handles_->add(headHandle(intake));
        }
        // A valve's rim in the head from below: its diameter. It stops at the bore, where the simulator uses a wider one, and
        // above 0, which asks for the simulator's own size (Delete's). Any size between is run as stated (area.fm, Head::setup),
        // so one too small for an engine is a doubt, and so are valves that touch: canted ones may have room.
        HandleDef headHandle(bool intake)
        {
            const auto kind = [this, intake] {
                const HeadSizes s = headOf(ctx_.doc);
                return intake ? s.in : s.ex;
            };
            HandleDef d;
            d.name = intake ? "Intake diameter" : "Exhaust diameter";
            d.x = valueOf(intake ? VF::dIn : VF::dEx);
            d.x.derived = [kind] { return kind().d; };
            d.x.stops = [this] {
                Stops s;
                s.lo = kLeastValve;
                s.loWhy = ctx_.units.format(Quantity::length, kLeastValve) + " at the least; Delete gives the simulator's own size";
                if (const HeadSizes h = headOf(ctx_.doc); h.bore > 0.0)   // (on a big bore the field's own range comes first)
                {
                    s.hi = h.bore;
                    s.hiWhy = "a valve is used at the bore, " + ctx_.units.format(Quantity::length, h.bore) + ", at most";
                }
                return s;
            };
            // The rim follows the hand across. The drawing is not even in the diameter (the ring moves the valves as one grows),
            // so the value is found from where the rim would stand: from where it stood at the size taken, by the hand's travel.
            d.read = [this, intake](double from, Point taken, Point now) {
                HeadSizes s = headOf(ctx_.doc);
                double& size = intake ? s.in.d : s.ex.d;
                size = std::min(from, s.bore);   // (one stated over the bore stands at it)
                (intake ? s.in.most : s.ex.most) = 1.0;   // past the field's range too, for the stop to say so
                const HeadPlaces at = placesOf(s, headAt());
                const Point rim = intake ? at.in.rim : at.ex.rim;
                return diameterAt(s, headAt(), intake, { rim.x + now.x - taken.x, rim.y });
            };
            d.grip = GripShape::bar;
            d.taken = [this] { ctx_.selection.select("valve.head"); };
            d.doubt = [this, kind] {
                if (planOf(headOf(ctx_.doc)).touching)
                    return std::string("valves touch, seen flat");
                const double size = kind().d;
                return size > 0.0 && size < kSmallValve ? "under " + ctx_.units.format(Quantity::length, kSmallValve) + ", very small: run as it is"
                                                        : std::string();
            };
            d.readout = [this, kind] {
                const HeadSizes s = headOf(ctx_.doc);
                return std::vector<std::pair<std::string, std::string>>{ { "Of the bore", lk::num(100.0 * kind().d / s.bore, "%.0f") + " %" } };
            };
            return d;
        }
        void placeHead()
        {
            const HeadPlaces h = headShown() ? placesOf(headOf(ctx_.doc), headAt()) : HeadPlaces{};
            for (const bool intake : { true, false })
            {
                const HeadPlaces::Grip& g = intake ? h.in : h.ex;
                HandlePlace at;
                at.shown = h.shown;
                at.grip = g.rim;
                at.number = g.number;
                at.numberShown = false;   // the drawing's words have both sizes beside the bore; typing opens here
                at.xPerPx = h.shown ? (intake ? 1.0 : -1.0) / h.pxPerM : 0.0;
                at.wordsSide = intake ? 1 : -1;   // over the other kind, never over the one in the hand
                if (const int i = headGrips_[intake ? 0 : 1]; i >= 0)
                    handles_->place(i, at);
            }
        }
        // The handle of the set (its place in Handle's order, by pairs) under pt; -1: none.
        int gripAt(Point pt) const
        {
            if (handles_ == nullptr || !handles_->shown())
                return -1;
            for (std::size_t h = 0; h < grips_.size(); ++h)
                if (grips_[h] >= 0 && grips_[h] == handles_->hot() && handles_->contains(pt))
                    return static_cast<int>(h);
            return -1;
        }
        const Lobe& pairLobe(const Train& t, int pair, bool intake) const { return pair == pairB ? (intake ? t.inB : t.exB) : (intake ? t.in : t.ex); }
        void placeHandles()
        {
            if (handles_ == nullptr)
                return;
            const Train t = train();
            const bool b = stageB(t);
            const double degPerPx = span() / static_cast<double>(plot_.w), liftPerPx = yMax_ / static_cast<double>(plot_.h);
            for (int h = 0; h < kGrips; ++h)
            {
                const int g = grips_[static_cast<std::size_t>(h)], pair = h / handleCount, k = h % 3;
                if (g < 0)
                    continue;
                const bool intake = h % handleCount < exPeak;
                const Lobe& l = pairLobe(t, pair, intake);
                const int now = lobe(t, intake).free ? pairFree : b ? pairB : pairA;
                // one in the hand or being typed stays, though the engine changes stage meanwhile
                const bool busy = handles_->held() == g || (handles_->typing() && handles_->focused() == g);
                HandlePlace at;
                at.shown = !two_ && t.editable && l.known() && (busy || pair == now);
                if (at.shown)
                {
                    at.grip = lobePoint(l, k);
                    const double sign = pair == pairFree ? 1.0 : k == 0 ? (intake ? 1.0 : -1.0) : k == 1 ? -2.0 : 2.0;
                    at.xPerPx = sign * degPerPx;
                    at.yPerPx = k == 0 ? -liftPerPx : 0.0;
                    numberPlace(at, g, k, intake);
                }
                handles_->place(g, at);
            }
            placeHead();
        }
        // A peak's numbers stand over its ring (beside it where a phaser's band is in the way), the lobe's name under it; a
        // seat mark's beside it, outside the lobe, clear of the curve.
        void numberPlace(HandlePlace& at, int g, int k, bool intake) const
        {
            constexpr float kOver = 20.0f, kHalfTwo = 56.0f, kHalfOne = 32.0f;   // half the width of two numbers, and of one
            if (k != 0)
                at.number = { at.grip.x + (k == 1 ? -1.0f : 1.0f) * (kHalfOne + 8.0f), at.grip.y - 20.0f };
            else if (at.grip.y - kOver - 12.0f < plot_.y + 20.0f)
                at.number = { at.grip.x + (intake ? 1.0f : -1.0f) * (kHalfTwo + 12.0f), at.grip.y };
            else
                at.number = { at.grip.x, at.grip.y - kOver };
            // the overlap's two marks stand some 40 px apart: the duration is said at the outer one. Held, the words say it.
            at.numberShown = (k == 0 || (k == 2) == intake) && handles_->held() != g;
        }
        // The lobe's marks: its peak, its opening, its closing.
        Point lobePoint(const Lobe& l, int k) const
        {
            if (k == 0)
                return { X(l.centre), Y(l.liftAt(l.centre)) };
            return { X(k == 1 ? l.centre - 0.5 * l.durSeat : l.centre + 0.5 * l.durSeat), plot_.bottom() };
        }

        // Words as a sentence and not in capitals, which a reader may spell out.
        static std::string spoken(const std::string& caps)
        {
            std::string out;
            bool start = true;
            for (const char ch : caps)
            {
                out += !start && ch >= 'A' && ch <= 'Z' ? static_cast<char>(ch - 'A' + 'a') : ch;
                start = ch == '.' || (start && ch == ' ');
            }
            return out;
        }
        // A lobe whose ramps cannot be the ones asked: what the engine runs in their place ("" : as asked).
        std::string remadeWords(const Lobe& l) const
        {
            if (l.known() && l.longer())
                return "runs " + deg(l.span) + " deg, not " + deg(l.durSeat) + ": its flanks need " + deg(l.flank) + " each";
            return l.known() && l.remade() ? "runs " + deg(l.made1mm) + " deg at 1 mm, not " + deg(l.dur1mm) : std::string();
        }
        // An amber line: its words, and fewer for where they have no room.
        struct Warning
        {
            std::string words, brief;
        };
        // The page's amber lines: on either stage a second exhaust event the engine does not start with, before all others; the pilot's,
        // a valve that floats under the redline and a lobe made other than asked.
        std::vector<Warning> warnings(const Train& t) const
        {
            std::vector<Warning> all;
            if (const AuxFault f = auxFault(ctx_.doc); f != AuxFault::none)
                all.push_back({ auxFaultWords(f).whole, auxFaultWords(f).brief });
            if (handles_ != nullptr)
                for (std::string& w : lobeWarnings(t))
                    all.push_back({ w, w });
            return all;
        }
        std::vector<std::string> lobeWarnings(const Train& t) const
        {
            std::vector<std::string> w;
            const double red = ctx_.live.get(en::kTelRedline);
            const auto floats = [&](const char* valves, const char* name) {
                if (const double from = ctx_.live.get(name); std::isfinite(from) && from > 0.0 && std::isfinite(red) && from < red)
                    w.push_back(std::string(valves) + " VALVES FLOAT FROM " + ctx_.units.format(Quantity::rotation, from, 0) + ", UNDER THE REDLINE");
            };
            floats("INTAKE", kTelFloat);
            floats("EXHAUST", kTelFloatEx);
            const auto lobes = [&](const char* cam, const Lobe& l) {
                if (l.known() && l.remade())
                    w.push_back(std::string(cam) + " RUNS " + deg(l.made1mm) + " DEG AT 1 MM, NOT " + deg(l.dur1mm));
            };
            const auto freeOnes = [&](const char* cam, const Lobe& l) {
                if (l.known() && l.longer())
                    w.push_back(std::string(cam) + " RUNS " + deg(l.span) + " DEG, NOT " + deg(l.durSeat) + ": ITS FLANKS NEED " + deg(l.flank) + " EACH");
            };
            freeOnes("FREE INTAKE", t.in);
            freeOnes("FREE EXHAUST", t.ex);
            lobes(t.stages ? "INTAKE A" : "INTAKE", t.in);
            lobes(t.stages ? "EXHAUST A" : "EXHAUST", t.ex);
            if (t.stages)
            {
                lobes("INTAKE B", t.inB);
                lobes("EXHAUST B", t.exB);
            }
            return w;
        }
        // The words at handle h speak of the lobe it holds, and of the other cam on the same stage: not of the stage the engine
        // has engaged meanwhile (a drag stays in the fields it took).
        const Lobe& ofHandle(const Train& t, int h, bool intake) const
        {
            return pairLobe(t, h / handleCount == pairB ? pairB : pairA, intake);
        }
        // Amber words: under 1 mm between the valve and the piston, where the phasers hold the cams now. It never stops the hand.
        std::string roomDoubt(int h) const
        {
            const Train t = train();
            const bool intake = h % handleCount < exPeak;
            const std::string other = remadeWords(ofHandle(t, h, intake));
            const double shift = phaseShift(intake, ctx_.live.get(intake ? kTelInPhase : kTelExPhase));
            const double least = crownOf(t).least(ofHandle(t, h, intake), shift).first;
            if (!std::isfinite(least) || least >= 0.001)
                return other;
            return (least <= 0.0 ? std::string("the valve meets the piston") : ctx_.units.format(Quantity::length, least) + " to the piston")
                 + (other.empty() ? "" : "; " + other);
        }
    public:
        // What else the drag changes, under the handle's own words.
        std::vector<std::pair<std::string, std::string>> follows(int h) const
        {
            const Train t = train();
            // the simulator's own overlap is the engaged stage's
            const bool engaged = (h / handleCount == pairB) == stageB(t);
            const Events ev = eventsNow(ofHandle(t, h, true), ofHandle(t, h, false), engaged);
            return { { "Overlap", deg(ev.overlap) + " deg" }, { "Lobe separation", lk::num(ev.lsa, "%.1f") + " deg" } };
        }
        std::vector<std::string> pageWarnings() const
        {
            std::vector<std::string> out;
            for (const Warning& w : warnings(train()))
                out.push_back(w.words);
            return out;
        }
        std::string followWords(int g) const
        {
            std::string w;
            for (std::size_t h = 0; h < grips_.size(); ++h)
                if (g >= 0 && grips_[h] == g)
                    for (const auto& [what, value] : follows(static_cast<int>(h)))
                        w += (w.empty() ? "" : ", ") + what + " " + value;
            return w;
        }

    private:
        // The lobe the hand took, as it was: its handle's numbers put back into the lobe as it is. Not known(): none held.
        std::pair<Lobe, bool> heldBefore(const Train& t) const
        {
            Lobe was;
            if (handles_ == nullptr || handles_->held() < 0)
                return { was, false };
            for (int h = 0; h < kGrips; ++h)
            {
                const int g = grips_[static_cast<std::size_t>(h)], pair = h / handleCount, k = h % 3;
                if (g < 0 || g != handles_->held())
                    continue;
                const bool intake = h % handleCount < exPeak;
                was = pairLobe(t, pair, intake);
                const double x = handles_->before(g);
                if (k == 0)
                {
                    was.centre = pair == pairFree ? x : intake ? 360.0 + x : 360.0 - x;
                    was.lift = handles_->before(g, true);
                }
                else if (pair == pairFree)
                {
                    const double open = k == 1 ? x : was.seatOpen(), close = k == 1 ? was.seatClose() : x;
                    was.durSeat = en::wrap(close - open, 720.0);
                    was.centre = en::wrap(open + 0.5 * was.durSeat, 720.0);
                }
                else
                {
                    was.dur1mm += x - was.durSeat;
                    was.durSeat = x;
                }
                was.build();
                return { was, intake };
            }
            return { was, false };
        }

        void write(VF f, double v)
        {
            const int i = en::findField(ctx_.doc, path(f));
            if (i >= 0)
                ctx_.doc.set(i, v);
        }
        // How far the hand goes before a press is a drag: the panel's rows' and the shared handle's 3 px. From there the mark has
        // gone all of the hand's way, those 3 px too.
        static constexpr float kTakes = 3.0f;
        // Handle h taken at pt: what the drag starts from. Each move writes the fields as they were then plus the hand's whole
        // travel, so what the hand has not moved is written as it was, to the bit (the document then sees no change of it,
        // and keeps the field's source), and a drag out and back gives back what it had.
        void take(int h, Point pt)
        {
            const Train t = train();
            heldB_ = stageB(t);
            taken_ = pt;
            moved_ = false;
            drag_ = h;   // from here edited() is the lobe this drag writes, whatever stage runs
            for (int f = 0; f < static_cast<int>(VF::count); ++f)
                kept_[static_cast<std::size_t>(f)] = valves::fieldValue(ctx_.doc, static_cast<VF>(f));
            const engine::TwoStroke two = engine::twoStrokeOf(ctx_.doc);
            const Lobe& l = edited(t, h < exPeak);
            const int k = h % 3, port = h - kPortHandle;
            keptPort_ = port < 0 ? en::kNaN : port < 2 ? two.exDur : two.trDur;
            markAt_ = port >= 0 ? 180.0 + (port % 2 == 0 ? -0.5 : 0.5) * keptPort_
                                : l.centre + (k == 0 ? 0.0 : k == 1 ? -0.5 : 0.5) * l.durSeat;
            keptLift_ = metres(l);
        }
        double kept(VF f) const { return kept_[static_cast<std::size_t>(f)]; }
        void dragTo(Point pt)
        {
            moved_ = moved_ || std::hypot(pt.x - taken_.x, pt.y - taken_.y) >= kTakes;
            if (!moved_)
                return;
            // the hand's travel in degrees, through the pixels the marks are drawn at; the mark kept on the plot
            const double across = pt.x == taken_.x ? 0.0 : angleAt(X(markAt_) + (pt.x - taken_.x)) - markAt_;
            const double turned = std::clamp(across, std::min(kA0 - markAt_, 0.0), std::max(span() - markAt_, 0.0));
            // a duration about its middle with one of its marks moved so; past the middle it grows again, the marks crossed
            const auto lasting = [&](double dur, bool opening) { return std::fabs(dur + (opening ? -2.0 : 2.0) * turned); };
            if (drag_ >= kPortHandle)
            {
                // a port's mark: its duration about bottom dead centre (the other mark moves with it)
                const int port = drag_ - kPortHandle, f = ctx_.doc.find(port < 2 ? "engine.tsExhaustDur" : "engine.tsTransferDur");
                if (f >= 0)
                    ctx_.doc.set(f, lasting(keptPort_, port % 2 == 0));
                return;
            }
            const bool intake = drag_ < exPeak, b = editsB(train());
            const bool freeValve = kept(intake ? VF::inKind : VF::exKind) >= 0.5;
            const int k = drag_ % 3;
            if (k == 0 && keptLift_)
            {
                const VF lift = intake ? (b && !freeValve ? VF::inLiftB : VF::inLift) : (b && !freeValve ? VF::exLiftB : VF::exLift);
                write(lift, kept(lift) + static_cast<double>(taken_.y - pt.y) / static_cast<double>(plot_.h) * yMax_);
            }
            if (freeValve)
            {
                // a free valve is where it opens and closes: the peak moves both, a seat mark its own
                const VF open = intake ? VF::freeInOpen : VF::freeExOpen, close = intake ? VF::freeInClose : VF::freeExClose;
                // (not moved: as it was, a 720 too, which wrapped would be the same place under another number)
                const auto turnedOn = [&](double event) { return turned == 0.0 ? event : en::wrap(event + turned, 720.0); };
                if (k != 2)
                    write(open, turnedOn(kept(open)));
                if (k != 1)
                    write(close, turnedOn(kept(close)));
            }
            else if (k == 0)
            {
                // the centreline as a cam card counts it: after the overlap's top for the intake, before it for the exhaust
                const VF centre = intake ? (b ? VF::inCentreB : VF::inCentre) : (b ? VF::exCentreB : VF::exCentre);
                write(centre, kept(centre) + (intake ? turned : -turned));
            }
            else
            {
                // a seat event: the duration about the centreline, in its range; the 1 mm duration moves by as much (the ramps),
                // so a drag past the range and back gives back both
                const VF seat = intake ? (b ? VF::inDurSeatB : VF::inDurSeat) : (b ? VF::exDurSeatB : VF::exDurSeat);
                const VF oneMm = intake ? (b ? VF::inDur1mmB : VF::inDur1mm) : (b ? VF::exDur1mmB : VF::exDur1mm);
                const int f = en::findField(ctx_.doc, path(seat));
                const double dur = f >= 0 ? clampTo(ctx_.doc.info(f), lasting(kept(seat), k == 1)) : lasting(kept(seat), k == 1);
                write(seat, dur);
                if (std::isfinite(kept(oneMm)))
                    write(oneMm, kept(oneMm) + (dur - kept(seat)));
            }
        }

        std::string regionAt(Point pt) const
        {
            if (two_)
            {
                if (editor_.contains(pt) || ring_.contains(pt))
                    return "valve.ports";
                if (compact_ && bench_.contains(pt))
                    return pt.y < bench_.y + 30.0f ? "" : tab_ == 0 ? "valve.powervalve" : tab_ == 1 ? "valve.crankcase" : "valve.scavenging";
                if (bench_.contains(pt))
                    return "valve.powervalve";
                if (phasers_.contains(pt))
                    return "valve.crankcase";
                if (live_.contains(pt))
                    return "valve.scavenging";
                return {};
            }
            if (plot_.contains(pt))
            {
                // the nearer lobe under the pointer
                const Train t = train();
                const double a = angleAt(pt.x);
                return t.in.lift01(a) >= t.ex.lift01(a) ? (t.in.lift01(a) > 0.0 ? "valve.intake" : "") : "valve.exhaust";
            }
            if (ring_.contains(pt))
                return "valve.timing";
            if (compact_ && bench_.contains(pt))
                return pt.y < bench_.y + 30.0f ? "" : tab_ == 0 || tab_ == kHeadTab ? "valve.head" : tab_ == 1 ? "valve.phasers" : "valve.springs";
            if (shares_ && bench_.contains(pt) && pt.y < bench_.y + 30.0f)
                return {};
            if (bench_.contains(pt) || head_.contains(pt))
                return "valve.head";
            if (phasers_.contains(pt))
                return "valve.phasers";
            if (live_.contains(pt))
                return "valve.springs";
            return {};
        }

        // ---- the cam editor ------------------------------------------------------------------------------------------
        void fill(Canvas& c, const Lobe& l, double shift, Col fillInk) const
        {
            if (!l.known())
                return;
            std::vector<float> xs, ys;
            for (double a = kA0; a <= span() + 1e-9; a += 2.0)
            {
                xs.push_back(X(a));
                ys.push_back(Y(l.liftAt(a - shift)));
            }
            c.areaStrip(xs.data(), static_cast<int>(xs.size()), ys.data(), nullptr, plot_.bottom(), fillInk);
        }
        void curve(Canvas& c, const Lobe& l, double shift, Col ink, Col fill, float width) const
        {
            if (!l.known())
                return;
            std::vector<float> xs, ys;
            for (double a = kA0; a <= span() + 1e-9; a += 2.0)
            {
                xs.push_back(X(a));
                ys.push_back(Y(l.liftAt(a - shift)));
            }
            if (fill.a != 0)
                c.areaStrip(xs.data(), static_cast<int>(xs.size()), ys.data(), nullptr, plot_.bottom(), fill);
            c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), width, ink);
        }

        void drawEditor(Canvas& c, const lk::Palette& p, const Train& t) const
        {
            const bool sel = ctx_.selection.is("valve.intake") || ctx_.selection.is("valve.exhaust");
            lk::region(c, p, editor_, "CAM EDITOR", sel);
            const Rect e = content(editor_);
            const Units& u = ctx_.units;
            const Lobe& li = lobe(t, true);
            const Lobe& le = lobe(t, false);
            // the cams as they run now: each phaser's shift, and the overlap that makes (the simulator's when it says)
            const double inPh = ctx_.live.get(kTelInPhase), exPh = ctx_.live.get(kTelExPhase);
            const double inShift = phaseShift(true, inPh), exShift = phaseShift(false, exPh);
            const Events ev = eventsNow(li, le);
            // the piston's room: the least between each valve and the crown near the overlap's top, and where
            const Crown crown = crownOf(t);
            const bool piston = crown.known;
            const auto room = [&](double a) { return crown.room(a); };
            const auto [leastIn, atIn] = crown.least(li, inShift);
            const auto [leastEx, atEx] = crown.least(le, exShift);
            const auto len = [&](double m) { return std::isfinite(m) ? u.number(Quantity::length, m) : std::string("-"); };
            const std::string lu = u.unit(Quantity::length).name;
            // the numbers that matter at a glance, over the plot, as many as fit
            struct Stat
            {
                const char* label;
                std::string value;
                std::string unit;
                Col ink;
            };
            std::vector<Stat> stats = {
                { "OVERLAP", deg(ev.overlap), "deg", kClear },
                { "ROOM, INTAKE", len(leastIn), lu, std::isfinite(leastIn) && leastIn < 0.001 ? p.warning : kClear },
                { "ROOM, EXHAUST", len(leastEx), lu, std::isfinite(leastEx) && leastEx < 0.001 ? p.warning : kClear },
                { "LOBE SEPARATION", lk::num(ev.lsa, "%.1f"), "deg", kClear },
            };
            // what the overlap does now (N1's tel.valve.dpOverlap): scavenges (the intake's ink) or back-fills (amber)
            if (const OverlapPressure op = overlapPressure(); !op.number.empty())
                stats.push_back({ "OVERLAP PRESSURE", op.number, op.unit + " " + op.word, op.backfills ? p.warning : p.cold });
            float x = e.x;
            for (const Stat& st : stats)
            {
                const float w = std::max(c.textWidth(st.label, lk::kCaps),
                                         c.textWidth(st.value.c_str(), lk::kNumberS) + 8.0f + c.textWidth(st.unit.c_str(), lk::kCaps));
                if (x + w > e.right())
                    break;
                stage::readout(c, p, x, e.y - 4.0f, st.label, st.value, st.unit, lk::kNumberS, st.ink);
                x += w + 20.0f;
            }
            // what drives it, in words, on the title's line at the right
            const char* note = t.reference ? "THE REFERENCE'S CAM DIAL"
                             : t.labOff    ? "LAB OFF: THE ENGINE RUNS THE DIAL"
                             : t.editable  ? (handles_ != nullptr ? "DRAG A MARK, OR PRESS IT AND TYPE" : "DRAG A PEAK OR A SEAT MARK")
                                           : "";
            put(c, note, editor_.right() - lk::kPad, editor_.y + 9.0f, lk::kCaps, t.labOff ? p.warning : p.label, Align::right);

            // the axes: TDC and BDC through the cycle, lift up the side
            c.rrect(plot_.x, plot_.y, plot_.w, plot_.h, 0.0f, kClear, 1.0f, p.grid);
            const char* marks[5] = { "TDC", "BDC", "TDC", "BDC", "TDC" };
            const char* under[5] = { "FIRING", "", "OVERLAP", "", "FIRING" };
            for (int i = 0; i < 5; ++i)
            {
                const float mx = X(180.0 * i);
                c.hairlineV(mx, plot_.y, plot_.h, i % 2 == 0 ? p.dim : p.grid);
                put(c, marks[i], mx, plot_.bottom() + 6.0f, lk::kCaps, p.text, i == 0 ? Align::left : i == 4 ? Align::right : Align::centre);
                if (*under[i])
                    put(c, under[i], mx, plot_.bottom() + 19.0f, lk::kCaps, p.dim, i == 0 ? Align::left : i == 4 ? Align::right : Align::centre);
            }
            for (int d = 90; d < 720; d += 180)
                put(c, std::to_string(d), X(d), plot_.bottom() + 6.0f, lk::kUnit, p.dim, Align::centre);
            const bool inM = metres(t.in);
            // lift ticks at 1, 2 or 5 of the user's unit (a share's 10, 20 or 50 %)
            const double top = inM ? u.toUser(Quantity::length, yMax_) : yMax_ * 100.0;
            const double raw = top / 5.0, mag = std::pow(10.0, std::floor(std::log10(raw)));
            const double tick = raw / mag < 1.5 ? mag : raw / mag < 3.5 ? 2.0 * mag : raw / mag < 7.5 ? 5.0 * mag : 10.0 * mag;
            for (double tv = tick; tv < top - 1e-9; tv += tick)
            {
                const double v = inM ? u.toSi(Quantity::length, tv) : tv / 100.0;
                const float y = Y(v);
                c.hairlineH(plot_.x, y, plot_.w, p.over(p.grid, 0.6f));
                put(c, inM ? u.number(Quantity::length, v) : lk::num(v * 100.0, "%.0f"), plot_.x - 6.0f,
                    c.capCentreTop(y, lk::kUnit), lk::kUnit, p.label, Align::right);
            }
            put(c, inM ? std::string("LIFT, ") + u.unit(Quantity::length).name : "LIFT, %", plot_.x - 44.0f, plot_.y - 16.0f,
                lk::kCaps, p.label);
            {
                // over the plot's right, on the lift's line: as many as fit from the first, in fewer words where the whole has no room,
                // the rest counted
                const std::vector<Warning> all = warnings(t);
                float right = plot_.right();
                const float left = plot_.x + 40.0f;
                for (std::size_t i = 0; i < all.size(); ++i)
                {
                    const std::string more = "+" + std::to_string(all.size() - i) + " MORE";
                    const float wMore = i + 1 < all.size() ? 16.0f + c.textWidth(more.c_str(), lk::kCaps) : 0.0f;
                    const auto roomFor = [&](const std::string& s) { return right - c.textWidth(s.c_str(), lk::kCaps) - wMore >= left; };
                    const std::string& words = roomFor(all[i].words) ? all[i].words : all[i].brief;
                    const float w = c.textWidth(words.c_str(), lk::kCaps);
                    const bool fits = roomFor(words);
                    put(c, fits ? words : more, right, plot_.y - 16.0f, lk::kCaps, p.warning, Align::right);
                    if (!fits)
                        break;
                    right -= w + 16.0f;
                }
            }
            if (!t.in.known() && !t.ex.known())
            {
                putCentred(c, "NO CAMS IN THIS BUILD YET", plot_.centreX(), plot_.centreY(), lk::kCaps, p.dim);
                return;
            }
            const funkgui::Canvas::ClipScope clip(c, { plot_.x, plot_.y, plot_.w, plot_.h + 62.0f });   // the plot and its key
            // under everything: each lobe's area as it runs now, and the overlap (the area under both)
            fill(c, le, exShift, p.over(p.hot, 0.12f));
            fill(c, li, inShift, p.over(p.cold, 0.12f));
            {
                std::vector<float> xs, ys;
                for (double a = 240.0; a <= 480.0; a += 1.0)
                {
                    xs.push_back(X(a));
                    ys.push_back(Y(std::min(li.liftAt(a - inShift), le.liftAt(a - exShift))));
                }
                c.areaStrip(xs.data(), static_cast<int>(xs.size()), ys.data(), nullptr, plot_.bottom(), p.over(p.value, 0.32f));
            }
            // the piston's room above its crown, ghosted: where a valve comes near it
            if (piston)
            {
                std::vector<float> xs, ys;
                for (double a = 240.0; a <= 480.0; a += 2.0)
                {
                    const double r = room(a);
                    if (r > yMax_ * 1.05)
                        continue;
                    xs.push_back(X(a));
                    ys.push_back(Y(r));
                }
                if (xs.size() > 1)
                {
                    c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), 1.25f, p.label);
                }
            }
            // the other stage behind, ghosted and named
            if (t.stages)
            {
                const Lobe& gi = ghost(t, true);
                const Lobe& ge = ghost(t, false);
                curve(c, gi, 0.0, p.over(p.cold, 0.5f), kClear, 1.25f);
                curve(c, ge, 0.0, p.over(p.hot, 0.5f), kClear, 1.25f);

            }
            // the lobe in the hand as it was when it was taken
            if (const auto [was, intake] = heldBefore(t); was.known())
                curve(c, was, 0.0, p.over(intake ? p.cold : p.hot, 0.6f), kClear, 1.0f);
            // the lobes parked, ghosted when a phaser has moved them; then as they run now
            if (inShift != 0.0)
                curve(c, li, 0.0, p.over(p.cold, 0.4f), kClear, 1.0f);
            if (exShift != 0.0)
                curve(c, le, 0.0, p.over(p.hot, 0.4f), kClear, 1.0f);
            curve(c, le, exShift, p.hot, kClear, lk::kTrace);
            curve(c, li, inShift, p.cold, kClear, lk::kTrace);
            // the second exhaust event (a compression brake's small lobe), when on
            if (t.aux.known())
                curve(c, t.aux, exShift, p.hot, p.over(p.hot, 0.2f), 1.5f);
            // Words that would stand on others of these a line lower: two phasers' on a small stage, two lobes' names where their
            // peaks stand together.
            std::vector<Rect> said;
            const auto apart = [&](const std::string& w, float x, float y, Align al, Col ink) {
                constexpr float kLine = 13.0f, kClearOf = 5.0f;
                const float width = c.textWidth(w.c_str(), lk::kCaps);
                Rect at{ al == Align::right ? x - width : al == Align::centre ? x - 0.5f * width : x, y, width, kLine };
                const auto meets = [&](const Rect& r) {
                    return at.x < r.right() + kClearOf && r.x < at.right() + kClearOf && at.y < r.bottom() && r.y < at.bottom();
                };
                for (std::size_t n = 0; n < said.size(); ++n)
                    if (const auto on = std::find_if(said.begin(), said.end(), meets); on != said.end())
                        at.y = on->bottom();
                said.push_back(at);
                put(c, w, x, at.y, lk::kCaps, ink, al);
            };
            // the phasers: their ranges as bands along the top, where each is now
            const auto band = [&](const Lobe& l, double range, double now, bool intake, float y) {
                if (!(range > 0.0) || !l.known())
                    return;
                const double a0 = intake ? l.centre - range : l.centre, a1 = intake ? l.centre : l.centre + range;
                const Col ink = intake ? p.cold : p.hot;
                c.rrect(X(a0), y, X(a1) - X(a0), 8.0f, 4.0f, p.over(ink, 0.3f), 1.0f, p.over(ink, 0.7f));
                c.segment(X(l.centre), y - 2.0f, X(l.centre), y + 10.0f, 1.0f, p.label);
                // where it is asked to go (a ring), and where it is (a disc)
                const double target = ctx_.live.get(intake ? kTelInTarget : kTelExTarget);
                if (std::isfinite(target))
                    c.disc(X(l.centre + phaseShift(intake, target)), y + 4.0f, 6.5f, kClear, 1.5f, p.value);
                if (std::isfinite(now))
                {
                    const float nx = X(l.centre + phaseShift(intake, now));
                    c.disc(nx, y + 4.0f, 5.0f, ink, 1.5f, p.ground);
                }
                // parked or slowed (the simulator's tel.valve.waiting): said, so a still phaser does not look dead
                const std::string wait = phaserWaitWords(ctx_.live, ctx_.units, intake, true);
                std::string w = bandWords(intake, range);
                // on the band's outer side (the exhaust's at its left, the intake's at its right), so the two never
                // meet between the cams; the inner side where the outer would leave the plot. Clear of the target's ring,
                // which stands at the band's end when it asks the whole range.
                const auto fits = [&](bool atLeft) {
                    const float tw = c.textWidth(w.c_str(), lk::kCaps);
                    return atLeft ? X(a0) - 12.0f - tw >= plot_.x + 4.0f : X(a1) + 12.0f + tw <= plot_.right() - 4.0f;
                };
                // a waiting phaser's words where its own side is too short for them: the cam and the reason alone
                if (const std::size_t why = wait.find(": "); why != std::string::npos && !fits(!intake))
                    w = std::string(intake ? "INTAKE: " : "EXHAUST: ") + wait.substr(why + 2);
                const bool leftFits = fits(true), rightFits = fits(false);
                const bool left = intake ? !rightFits && leftFits : leftFits || !rightFits;
                apart(w, left ? X(a0) - 12.0f : X(a1) + 12.0f, y - 1.0f, left ? Align::right : Align::left, ink);
            };
            // (each phaser's band, with the rings at its ends, is no place for the other's words)
            for (const bool intake : { true, false })
                if (const double range = intake ? t.inPhaseRange : t.exPhaseRange; range > 0.0 && (intake ? li : le).known())
                {
                    const double at = (intake ? li : le).centre;
                    const float x0 = X(intake ? at - range : at) - 6.0f, x1 = X(intake ? at : at + range) + 6.0f;
                    said.push_back({ x0, plot_.y + 5.0f, x1 - x0, 14.0f });
                }
            band(li, t.inPhaseRange, inPh, true, plot_.y + 8.0f);
            band(le, t.exPhaseRange, exPh, false, plot_.y + 8.0f);
            const char* st = t.stages ? (stageB(t) ? " B" : " A") : "";
            // each lobe's name over its peak; beside it where a peak stands so tall the name would meet the phaser's band
            const auto lobeName = [&](const std::string& name, double centre, double peakLift, Col ink) {
                const float px = X(centre), py = Y(peakLift);
                if (handles_ != nullptr)
                {
                    // the numbers stand over the peak: the name under it, where the lobe is wide enough
                    apart(name, px, py + std::max(14.0f, 0.1f * plot_.h), Align::centre, ink);
                    return;
                }
                if (py - 24.0f < plot_.y + 22.0f)
                    apart(name, px + 12.0f, py + 4.0f, Align::left, ink);
                else
                    apart(name, px, py - 24.0f, Align::centre, ink);
            };
            lobeName(std::string("EXHAUST") + st, le.centre + exShift, le.liftAt(le.centre), p.hot);
            lobeName(std::string("INTAKE") + st, li.centre + inShift, li.liftAt(li.centre), p.cold);
            if (std::isfinite(ev.overlap) && ev.overlap > 0.0)
                put(c, "OVERLAP", X(360.0), plot_.bottom() - 30.0f, lk::kCaps, p.value, Align::centre);
            // the key to what is faint, under the axis: as many to a line as fit
            {
                std::vector<std::string> keys;
                if (t.stages && ghost(t, true).known())
                    keys.push_back(stageB(t) ? "FAINT: STAGE A" : "FAINT: STAGE B");
                if (inShift != 0.0 || exShift != 0.0)
                    keys.push_back("FAINTER: PARKED");
                if (t.aux.known())
                    keys.push_back("SMALL LOBE: THE SECOND EXHAUST EVENT");
                if (piston)
                {
                    keys.push_back("GREY: THE PISTON'S CROWN, IN " + lu);
                    keys.push_back("BARS: WHERE A VALVE IS NEAREST IT");
                }
                float kx = plot_.x, ky = plot_.bottom() + 34.0f;
                for (const std::string& k : keys)
                {
                    const float w = c.textWidth(k.c_str(), lk::kCaps);
                    if (kx > plot_.x && kx + w > plot_.right())
                    {
                        kx = plot_.x;
                        ky += 14.0f;
                    }
                    put(c, k, kx, ky, lk::kCaps, p.label);
                    kx += w + 18.0f;
                }
            }
            // where each valve comes nearest the crown: a bar from the valve to the crown (the stats row has the numbers)
            const auto mark = [&](double a, const Lobe& l, double shift, Col ink) {
                if (!std::isfinite(a))
                    return;
                const float mx = X(a), y0 = Y(l.liftAt(a - shift)), y1 = Y(room(a));
                c.segment(mx, y0, mx, y1, 1.5f, ink);
                c.disc(mx, y0, 2.5f, ink);
                c.disc(mx, y1, 2.5f, ink);
            };
            if (piston)
            {
                mark(atEx, le, exShift, p.hot);
                mark(atIn, li, inShift, p.cold);
            }
            // the crank now
            const double a = crankAngle();
            if (std::isfinite(a))
            {
                c.segment(X(a), plot_.y, X(a), plot_.bottom(), 1.5f, p.value);
                c.disc(X(a), plot_.y, 3.5f, p.value);
            }
            // the handles: a ring at each peak, a tab at each seat event
            if (t.editable && handles_ == nullptr)
                for (int h = 0; h < handleCount; ++h)
                {
                    const Point q = handlePoint(h, t);
                    const Col ink = h < exPeak ? p.cold : p.hot;
                    const bool on = h == drag_ || h == hot_;
                    if (h % 3 == 0)
                        c.disc(q.x, q.y, on ? 7.0f : 5.5f, p.ground, 2.0f, on ? p.selected : ink);
                    else
                        c.rrect(q.x - 4.0f, q.y - 9.0f, 8.0f, 12.0f, 2.0f, on ? p.selected : ink, 1.0f, p.ground);
                }
        }

        // ---- the timing ring -----------------------------------------------------------------------------------------
        void drawRing(Canvas& c, const lk::Palette& p, const Train& t) const
        {
            // the simulator's events now (cylinder 1's, phased: the cycle's degrees) when telemetry has them, else the
            // cams' at the seat
            Events ev = eventsOf(lobe(t, true), lobe(t, false));
            double now[5];
            bool live = true;
            for (int i = 0; i < 5; ++i)
                live = std::isfinite(now[i] = ctx_.live.get(kTelEvents[i])) && live;
            if (live)
            {
                ev.ivo = 360.0 - now[0];
                ev.ivc = now[1] - 540.0;
                ev.evo = 180.0 - now[2];
                ev.evc = now[3] - 360.0;
                ev.overlap = now[4];
            }
            const char* ringTitle = live ? "TIMING, LIVE" : "TIMING, AT THE SEAT";
            lk::region(c, p, ring_, ringTitle, ctx_.selection.is("valve.timing"));
            const float titleEnd = ring_.x + lk::kPad + c.textWidth(ringTitle, lk::kCaps);
            const Rect in = content(ring_);
            const float R = std::max(20.0f, std::min(in.w * 0.5f - 24.0f, (in.h - 84.0f) * 0.5f));
            const Point ctr{ in.centreX(), in.y + 18.0f + R };
            c.arc(ctr, R + 10.0f, 0.0f, static_cast<float>(2.0 * stage::kPi), 1.0f, p.grid);
            // TDC up, BDC down
            // TDC over its tick, on the title's line: moved right of a title long enough to reach it
            const float tdcW = c.textWidth("TDC", lk::kCaps);
            put(c, "TDC", std::max(ctr.x, titleEnd + 10.0f + tdcW * 0.5f), ctr.y - R - 30.0f, lk::kCaps, p.text, Align::centre);
            put(c, "BDC", ctr.x, ctr.y + R + 18.0f, lk::kCaps, p.text, Align::centre);
            c.segment(ctr.x, ctr.y - R - 16.0f, ctr.x, ctr.y + R + 16.0f, 1.0f, p.dim);
            if (t.ex.known())
            {
                // the exhaust: from EVO before BDC round through TDC to EVC (clockwise on the outer arc)
                const double a0 = 180.0 - ev.evo, a1 = 360.0 + ev.evc;
                c.arc(ctr, R, stage::arcAngle(a0), stage::arcAngle(a1), 7.0f, p.hot);
            }
            if (t.in.known())
            {
                // the intake: from IVO before TDC through BDC to IVC (the inner arc)
                const double a0 = -ev.ivo, a1 = 180.0 + ev.ivc;
                c.arc(ctr, R - 13.0f, stage::arcAngle(a0), stage::arcAngle(a1), 7.0f, p.cold);
            }
            // the four events in the four corners, each by its quadrant
            const auto corner = [&](float x, float y, Align al, const char* name, double v, const char* ref, Col ink) {
                put(c, name, x, y, lk::kCaps, ink, al);
                put(c, std::isfinite(v) ? deg(v) + " " + ref : "-", x, y + 13.0f, lk::kBody, p.value, al);
            };
            corner(in.x, in.y, Align::left, "IVO", ev.ivo, "BTDC", p.cold);
            corner(in.right(), in.y, Align::right, "EVC", ev.evc, "ATDC", p.hot);
            corner(in.x, in.bottom() - 26.0f, Align::left, "IVC", ev.ivc, "ABDC", p.cold);
            corner(in.right(), in.bottom() - 26.0f, Align::right, "EVO", ev.evo, "BBDC", p.hot);
            putCentred(c, "OVERLAP", ctr.x, ctr.y - 8.0f, lk::kCaps, p.label);
            putCentred(c, deg(ev.overlap) + " deg", ctr.x, ctr.y + 8.0f, lk::kNumberS, p.value);
            put(c, "OUTSIDE: EXHAUST", ctr.x, in.bottom() - 24.0f, lk::kCaps, p.hot, Align::centre);
            put(c, "INSIDE: INTAKE", ctr.x, in.bottom() - 10.0f, lk::kCaps, p.cold, Align::centre);
        }

        // ---- the head from below (the pilot's; HeadBelow.h draws it) ---------------------------------------------------
        void drawHeadPanel(Canvas& c, const lk::Palette& p) const
        {
            lk::region(c, p, head_, compact_ || shares_ ? "" : "HEAD, FROM BELOW", ctx_.selection.is("valve.head"));
            const HeadSizes s = headOf(ctx_.doc);
            // the rims as they were when a hand took one
            HeadSizes was = s;
            bool held = false;
            for (const bool intake : { true, false })
                if (const int g = headGrips_[intake ? 0 : 1]; g >= 0 && handles_->held() == g)
                {
                    (intake ? was.in : was.ex).d = std::min(handles_->before(g), s.bore);
                    held = true;
                }
            drawHead(c, headAt(), s, ctx_.units, p, held ? &was : nullptr);
        }

        // ---- the flow bench ------------------------------------------------------------------------------------------
        void drawBench(Canvas& c, const lk::Palette& p, const Train& t) const
        {
            const bool tabbed = compact_ || shares_;
            lk::region(c, p, bench_, tabbed ? "" : "FLOW BENCH, 28 IN OF WATER", ctx_.selection.is("valve.head"));
            const Rect in = content(bench_);
            const float down = tabbed ? 10.0f : 0.0f;   // under the tabs
            const Rect plot{ in.x + 40.0f, in.y + 14.0f + down, in.w - 44.0f, in.h - 14.0f - down - 30.0f };
            const Units& u = ctx_.units;
            const en::Layout lay = en::layoutOf(ctx_.doc);
            const en::Cylinder cyl = en::cylinderOf(ctx_.doc, lay);
            const Bench b = benchOf(ctx_.doc, cyl.bore, ctx_.live);
            c.rrect(plot.x, plot.y, plot.w, plot.h, 0.0f, kClear, 1.0f, p.grid);
            if (b.known)
                put(c, b.simulated ? "THE SIMULATOR'S" : "FROM THE HEAD'S FIELDS", plot.right(), in.y - 2.0f + down, lk::kCaps, p.dim,
                    Align::right);
            put(c, "CFM", plot.x - 40.0f, in.y - 2.0f + down, lk::kCaps, p.label);
            put(c, std::string("LIFT, ") + u.unit(Quantity::length).name, plot.right(), plot.bottom() + 16.0f, lk::kCaps,
                p.label, Align::right);
            if (!b.known)
            {
                putCentred(c, "NO HEAD IN THIS BUILD YET", plot.centreX(), plot.centreY(), lk::kCaps, p.dim);
                return;
            }
            const double lmax = b.lift[15], fmax = std::max(b.flowIn[15], b.flowEx[15]) * kCfm * 1.12;
            const auto X = [&](double l) { return plot.x + static_cast<float>(l / lmax) * plot.w; };
            const auto Y = [&](double q) { return plot.bottom() - static_cast<float>(q * kCfm / fmax) * plot.h; };
            const double step = fmax > 400.0 ? 100.0 : fmax > 160.0 ? 50.0 : 20.0;
            for (double f = step; f < fmax; f += step)
            {
                c.hairlineH(plot.x, Y(f / kCfm), plot.w, p.over(p.grid, 0.6f));
                put(c, lk::num(f), plot.x - 5.0f, c.capCentreTop(Y(f / kCfm), lk::kUnit), lk::kUnit, p.label, Align::right);
            }
            for (int i = 0; i <= 4; ++i)
            {
                const double l = lmax * i / 4.0;
                put(c, u.number(Quantity::length, l), X(l), plot.bottom() + 4.0f, lk::kUnit, p.label, Align::centre);
            }
            // the two D/4 words, each over its mark; nearly of a size, they stand apart about the marks' middle
            float wordIn = X(b.dIn * 0.25), wordEx = X(b.dEx * 0.25);
            const float apart = c.textWidth("D/4", lk::kUnit) + 6.0f;
            if (std::max(b.dIn, b.dEx) * 0.25 < lmax && std::fabs(wordIn - wordEx) < apart)
            {
                const float mid = 0.5f * (wordIn + wordEx), side = b.dIn < b.dEx ? -0.5f : 0.5f;
                wordIn = mid + side * apart;
                wordEx = mid - side * apart;
            }
            const auto trace = [&](const std::array<double, 16>& q, double d, float d4, Col ink, const char* word, float ky) {
                float xs[17], ys[17];
                xs[0] = plot.x;
                ys[0] = plot.bottom();
                for (int i = 0; i < 16; ++i)
                {
                    xs[i + 1] = X(b.lift[static_cast<std::size_t>(i)]);
                    ys[i + 1] = Y(q[static_cast<std::size_t>(i)]);
                }
                c.polyline(xs, ys, 17, lk::kTrace, ink);
                // a quarter of the diameter: past it, more lift buys little
                if (d * 0.25 < lmax)
                {
                    c.segment(X(d * 0.25), plot.bottom() - 6.0f, X(d * 0.25), plot.bottom(), 1.5f, ink);
                    put(c, "D/4", d4, plot.bottom() - 18.0f, lk::kUnit, ink, Align::centre);
                }
                put(c, word, plot.x + 8.0f, ky, lk::kCaps, ink);
            };
            trace(b.flowIn, b.dIn, wordIn, p.cold, b.nIn > 1 ? "INTAKE VALVES" : "INTAKE VALVE", plot.y + 6.0f);
            trace(b.flowEx, b.dEx, wordEx, p.hot, b.nEx > 1 ? "EXHAUST VALVES" : "EXHAUST VALVE", plot.y + 20.0f);
            // the lift now on each, from the cam and the crank
            const double a = crankAngle();
            if (std::isfinite(a) && metres(t.in))
            {
                const double li = lobe(t, true).liftAt(a - phaseShift(true, ctx_.live.get(kTelInPhase)));
                const double le = lobe(t, false).liftAt(a - phaseShift(false, ctx_.live.get(kTelExPhase)));
                // on the curve drawn: between its points (the first from 0)
                const auto mark = [&](double l, const std::array<double, 16>& q, Col ink) {
                    if (!(l > 0.0))
                        return;
                    const double lc = std::min(l, lmax);
                    double l0 = 0.0, q0 = 0.0, f = q[15];
                    for (int i = 0; i < 16; ++i)
                    {
                        const double l1 = b.lift[static_cast<std::size_t>(i)], q1 = q[static_cast<std::size_t>(i)];
                        if (lc <= l1)
                        {
                            f = q0 + (q1 - q0) * (lc - l0) / std::max(1e-9, l1 - l0);
                            break;
                        }
                        l0 = l1;
                        q0 = q1;
                    }
                    c.disc(X(lc), Y(f), 4.5f, ink, 1.5f, p.ground);
                };
                mark(li, b.flowIn, p.cold);
                mark(le, b.flowEx, p.hot);
            }
        }

        // ---- phasers and stages ----------------------------------------------------------------------------------------
        void drawPhasers(Canvas& c, const lk::Palette& p, const Train& t) const
        {
            if (!hasPhasers_)
            {
                lk::region(c, p, phasers_, compact_ ? "" : "PHASERS AND STAGES: NONE HERE YET", ctx_.selection.is("valve.phasers"));
                if (compact_)
                    putCentred(c, "NO PHASERS OR STAGES IN THIS BUILD YET", phasers_.centreX(), phasers_.centreY(), lk::kCaps, p.dim);
                return;
            }
            lk::region(c, p, phasers_, compact_ ? "" : "PHASERS AND STAGES", ctx_.selection.is("valve.phasers"));
            const Rect in = content(phasers_);
            // four cells, two by two: each a label, its value, and a bar or a lamp under it
            const float cw = std::floor(in.w * 0.5f), ch = std::floor(in.h * 0.5f);
            const auto cell = [&](int i) { return Point{ in.x + cw * static_cast<float>(i % 2), in.y + ch * static_cast<float>(i / 2) }; };
            const auto phaser = [&](int i, const char* name, double range, double now, double target, Col ink) {
                const Point at = cell(i);
                put(c, name, at.x, at.y, lk::kCaps, p.label);
                if (!(range > 0.0))
                {
                    put(c, std::isfinite(range) ? "none" : "-", at.x, at.y + 14.0f, lk::kBody, p.dim);
                    return;
                }
                std::string txt = (std::isfinite(now) ? deg(now) : std::string("-")) + " of " + deg(range) + " deg";
                if (std::isfinite(target) && std::isfinite(now) && std::fabs(target - now) >= 0.5)
                    txt += ", to " + deg(target);
                put(c, txt, at.x, at.y + 14.0f, lk::kBody, p.value);
                lk::level(c, p, { at.x, at.y + 31.0f, cw - 14.0f, 4.0f }, std::isfinite(now) ? now / range : en::kNaN, ink);
                // parked or slowed, in words (tel.valve.waiting)
                if (const std::string held = phaserHeldText(i == 0); !held.empty())
                    put(c, held, at.x, at.y + 40.0f, lk::kCaps, p.warning);
            };
            phaser(0, "INTAKE PHASER", t.inPhaseRange, ctx_.live.get(kTelInPhase), ctx_.live.get(kTelInTarget), p.cold);
            phaser(1, "EXHAUST PHASER", t.exPhaseRange, ctx_.live.get(kTelExPhase), ctx_.live.get(kTelExTarget), p.hot);
            // the stages: which is engaged now, in words
            {
                const Point at = cell(2);
                put(c, "STAGES", at.x, at.y, lk::kCaps, p.label);
                if (!t.stages)
                    put(c, std::isfinite(fieldValue(ctx_.doc, VF::stages)) ? "one" : "-", at.x, at.y + 14.0f, lk::kBody, p.dim);
                else
                {
                    const double st = ctx_.live.get(kTelStage);
                    put(c, stageFromWords(t), at.x, at.y + 14.0f, lk::kBody, p.value);
                    const std::string now = !std::isfinite(st) ? "ENGAGED -" : st >= 0.5 ? "B ENGAGED" : "A ENGAGED";
                    lk::lamp(c, p, at.x, at.y + 36.0f, now, std::isfinite(st) && st >= 0.5, p.selected);
                    // B waits for warm oil with pressure (the lab's rule: 333 K and 100 kPa), in words
                    if (const std::string held = stageHeldText(); !held.empty())
                        put(c, held, at.x, at.y + 52.0f, lk::kCaps, p.warning);
                }
            }
            // continuous lift
            {
                const Point at = cell(3);
                put(c, "CONTINUOUS LIFT", at.x, at.y, lk::kCaps, p.label);
                const double lc = fieldValue(ctx_.doc, VF::liftControl), lnow = ctx_.live.get(kTelLift);
                if (!(lc >= 0.5))
                    put(c, std::isfinite(lc) ? "off" : "-", at.x, at.y + 14.0f, lk::kBody, p.dim);
                else
                    put(c, (std::isfinite(lnow) ? lk::num(lnow * 100.0) + " %" : std::string("-")) + " of the lift", at.x,
                        at.y + 14.0f, lk::kBody, p.value);
            }
        }

        // Why the valves never float (sim/valvetrain/float.fm, speedFor); "" when the build does not say.
        const char* neverWords() const
        {
            if (valves::fieldValue(ctx_.doc, VF::inKind) >= 0.5 && valves::fieldValue(ctx_.doc, VF::exKind) >= 0.5)
                return "FREE VALVES: NO CAM TO LEAVE";
            if (fieldValue(ctx_.doc, VF::train) >= 3.5)
                return "AIR SPRINGS: NO FLOAT";
            const double rate = fieldValue(ctx_.doc, VF::springRate);
            return dial() == Dial::reference                 ? "THE CAM DIAL: NO FLOAT"   // (the lab's springs are not run)
                   : std::isfinite(rate) && rate <= 0.0 ? "SPRING RATE 0: NO FLOAT"
                                                        : "";
        }

        // ---- live: float and deactivation --------------------------------------------------------------------------------
        void drawLive(Canvas& c, const lk::Palette& p, const Train&) const
        {
            if (!hasLive_)
            {
                lk::region(c, p, live_, compact_ ? "" : "SPRINGS AND CYLINDERS: NONE HERE YET", ctx_.selection.is("valve.springs"));
                if (compact_)
                    putCentred(c, "NO SPRINGS OR CYLINDERS TO SHOW YET", live_.centreX(), live_.centreY(), lk::kCaps, p.dim);
                return;
            }
            lk::region(c, p, live_, compact_ ? "" : "SPRINGS AND CYLINDERS, LIVE", ctx_.selection.is("valve.springs"));
            const Rect in = content(live_);
            const Units& u = ctx_.units;
            // valve float: the speed it would float at, and how far below it the engine is
            // (of the two kinds the one that floats first; one at 0 never does: a free valve has no cam to leave)
            const double flIn = ctx_.live.get(kTelFloat), flEx = ctx_.live.get(kTelFloatEx), w = ctx_.live.get(en::kTelSpeed);
            const bool byExhaust = std::isfinite(flEx) && flEx > 0.0 && !(flIn > 0.0 && flIn <= flEx);
            const double fl = byExhaust ? flEx : flIn;
            // (0 from the simulator: they never float, and there is no margin to it. The words take the margin's place)
            const bool floating = ctx_.live.get(kTelFloating) >= 0.5;
            const bool never = !floating && (std::isfinite(fl) ? fl <= 0.0 : *neverWords() != 0);
            const double margin = std::isfinite(fl) && std::isfinite(w) && !never ? fl - w : en::kNaN;
            const bool near = floating || (std::isfinite(margin) && margin < 500.0 * stage::kPi / 30.0);
            const float wa = stage::readout(c, p, in.x, in.y, byExhaust ? "EXHAUST FLOATS AT" : "FLOATS AT", never ? "never" : std::isfinite(fl) ? u.number(Quantity::rotation, fl) : "-",
                                         never ? "" : u.unit(Quantity::rotation).name, lk::kNumberS);
            const float xMargin = in.x + std::max(96.0f, wa + 24.0f);
            if (never)
                put(c, neverWords(), xMargin, in.y + 17.0f, lk::kCaps, p.dim);
            else
                stage::readout(c, p, xMargin, in.y, floating ? "FLOATING NOW" : near ? "NEAR FLOAT" : "MARGIN",
                        std::isfinite(margin) ? u.number(Quantity::rotation, margin) : "-", u.unit(Quantity::rotation).name,
                        lk::kNumberS, near ? p.warning : kClear);
            // deactivation: each cylinder, those that can rest outlined, those resting now hatched and named
            const en::Layout lay = en::layoutOf(ctx_.doc);
            const double mask = fieldValue(ctx_.doc, VF::deacMask), act = ctx_.live.get(kTelActive);
            const float y = in.y + 44.0f;
            put(c, "CYLINDERS", in.x, y, lk::kCaps, p.label);
            if (lay.empty() || !std::isfinite(mask))
            {
                put(c, "-", in.x + 90.0f, y - 1.0f, lk::kBody, p.dim);
                return;
            }
            const auto can = static_cast<unsigned>(std::lround(mask));
            const auto on = std::isfinite(act) ? static_cast<unsigned>(std::lround(act)) : ~0u;
            const float bw = std::min(30.0f, (in.w - 8.0f) / static_cast<float>(lay.n) - 4.0f);
            int resting = 0;
            for (int i = 0; i < lay.n; ++i)
            {
                const float bx = in.x + static_cast<float>(i) * (bw + 4.0f), by = y + 16.0f;
                const bool may = (can >> i) & 1u, rest = std::isfinite(act) && !((on >> i) & 1u);
                resting += rest ? 1 : 0;
                c.rrect(bx, by, bw, 26.0f, 4.0f, rest ? p.panel : p.raised, may ? 1.5f : 1.0f, may ? p.warning : p.edge);
                if (rest)
                    for (float hx = bx + 4.0f; hx < bx + bw - 2.0f; hx += 6.0f)
                        c.segment(hx, by + 22.0f, std::min(hx + 5.0f, bx + bw - 2.0f), by + 4.0f, 1.0f, p.dim);
                putCentred(c, std::to_string(i + 1), bx + bw * 0.5f, by + 13.0f, lk::kCaps, rest ? p.dim : p.value);
            }
            std::string s = std::isfinite(act) ? std::to_string(resting) + " RESTING" : "RESTING: -";
            put(c, s, in.x, y + 48.0f, lk::kCaps, resting > 0 ? p.warning : p.label);
            put(c, "OUTLINED: MAY REST", in.right(), y + 48.0f, lk::kCaps, p.dim, Align::right);
        }

        // ==== a two-stroke: PORT TIMING ====================================================================================
        void readPortScope()
        {
            auto get = [&](const char* name, std::vector<float>& out) {
                out.assign(1080, 0.0f);
                const int h = ctx_.scope.find(name);
                const int n = h < 0 ? 0 : ctx_.scope.read(h, out.data(), 1080);
                out.resize(static_cast<std::size_t>(std::max(0, n)));
                return n;
            };
            const int e = get("liftExhaust", shareEx_);
            get("liftIntake", shareTr_);
            get("portIntake", crankcase_);
            get("inletOpen", inlet_);   // the inlet's measured opening by degree (card T; 0 to 1)
            portDeg_ = e;
            ++scopeVersion_;
        }
        // The Scope's arrays are a two-stroke's (360 degrees) and so can be drawn here.
        bool portScope() const { return portDeg_ == 360; }
        // The Scope has the inlet's measured opening over this turn (a two-stroke's, not all shut).
        bool inletMeasured() const
        {
            return portScope() && inlet_.size() >= 360 && *std::max_element(inlet_.begin(), inlet_.end()) > 0.0f;
        }

        // The ports' open shares against the crank's angle over one turn: the exhaust's (with the power valve shut,
        // ghosted), the transfers', a timed inlet's window; the crankcase's pressure on its own scale at the right.
        void drawPorts(Canvas& c, const lk::Palette& p, const engine::TwoStroke& t) const
        {
            lk::region(c, p, editor_, "PORTS: OPEN AGAINST CRANK ANGLE", ctx_.selection.is("valve.ports"));
            const Rect e = content(editor_);
            const en::Layout lay = en::layoutOf(ctx_.doc);
            const en::Cylinder cyl = en::cylinderOf(ctx_.doc, lay);
            const bool geo = cyl.known() && std::isfinite(t.exDur);
            const double r = cyl.radius(), L = std::isfinite(cyl.rod) ? cyl.rod : 3.3 * r;
            const Units& u = ctx_.units;
            const double exNow = en::exhaustDurationNow(t, ctx_.live);
            // the numbers a tuner quotes
            const auto len = [&](double m) { return std::isfinite(m) ? u.number(Quantity::length, m) : std::string("-"); };
            const std::string lu = u.unit(Quantity::length).name;
            struct Stat
            {
                const char* label;
                std::string value, unit;
            };
            const Stat stats[] = {
                { "EXHAUST OPEN", deg(exNow), "deg" },
                { "TRANSFERS OPEN", deg(t.trDur), "deg" },
                { "BLOWDOWN", deg(0.5 * (exNow - t.trDur)), "deg" },
                { "EXHAUST HEIGHT", len(geo ? en::portHeight(exNow, r, L) : en::kNaN), lu },
                { "TRANSFER HEIGHT", len(geo ? en::portHeight(t.trDur, r, L) : en::kNaN), lu },
            };
            float x = e.x;
            for (const Stat& st : stats)
            {
                const float w = std::max(c.textWidth(st.label, lk::kCaps), c.textWidth(st.value.c_str(), lk::kNumberS) + 30.0f);
                if (x + w > e.right())
                    break;
                stage::readout(c, p, x, e.y - 4.0f, st.label, st.value, st.unit, lk::kNumberS);
                x += w + 20.0f;
            }
            put(c, "DRAG A PORT'S MARK", editor_.right() - lk::kPad, editor_.y + 9.0f, lk::kCaps, p.label, Align::right);
            // the axes: top, bottom and top again; the share open up the side
            c.rrect(plot_.x, plot_.y, plot_.w, plot_.h, 0.0f, kClear, 1.0f, p.grid);
            const char* marks[3] = { "TDC", "BDC", "TDC" };
            for (int i = 0; i < 3; ++i)
            {
                const float mx = X(180.0 * i);
                c.hairlineV(mx, plot_.y, plot_.h, p.dim);
                put(c, marks[i], mx, plot_.bottom() + 6.0f, lk::kCaps, p.text, i == 0 ? Align::left : i == 2 ? Align::right : Align::centre);
            }
            for (int d = 90; d < 360; d += 180)
                put(c, std::to_string(d), X(d), plot_.bottom() + 6.0f, lk::kUnit, p.dim, Align::centre);
            const auto Ys = [&](double share) { return plot_.bottom() - static_cast<float>(std::clamp(share, 0.0, 1.0) * 0.82) * plot_.h; };
            for (int i = 1; i <= 4; ++i)
            {
                const float y = Ys(i * 0.25);
                c.hairlineH(plot_.x, y, plot_.w, p.over(p.grid, 0.6f));
                put(c, std::to_string(i * 25), plot_.x - 6.0f, c.capCentreTop(y, lk::kUnit), lk::kUnit, p.label, Align::right);
            }
            put(c, "OPEN, %", plot_.x - 44.0f, plot_.y - 16.0f, lk::kCaps, p.label);
            if (!geo)
            {
                putCentred(c, "NO BORE AND STROKE IN THIS BUILD YET", plot_.centreX(), plot_.centreY(), lk::kCaps, p.dim);
                return;
            }
            const funkgui::Canvas::ClipScope clip(c, { plot_.x, plot_.y, plot_.w, plot_.h + 62.0f });
            // a timed inlet's window, shaded behind
            double from = 0.0, dur = 0.0;
            const bool timed = t.inletWindow(from, dur);
            const bool measured = inletMeasured();
            if (timed && !measured)
            {
                const auto band = [&](double a0, double a1) {
                    if (a1 > a0)
                        c.rrect(X(a0), plot_.y + 1.0f, X(a1) - X(a0), plot_.h - 2.0f, 0.0f, p.over(p.cold, 0.1f));
                };
                const double a0 = en::wrap(from, 360.0), a1 = a0 + dur;
                band(a0, std::min(a1, 360.0));
                if (a1 > 360.0)
                    band(0.0, a1 - 360.0);
            }
            // a share's curve over the turn: the Scope's when it is a two-stroke's, else from the geometry
            const auto shareCurve = [&](double d, const std::vector<float>* fromScope, Col ink, float width, bool fillUnder) {
                std::vector<float> xs, ys;
                for (double a = 0.0; a <= 360.0 + 1e-9; a += 1.0)
                {
                    const double v = fromScope != nullptr && portScope()
                        ? (*fromScope)[static_cast<std::size_t>(std::min(359, static_cast<int>(a)))]
                        : en::portShare(a, d, r, L);
                    xs.push_back(X(a));
                    ys.push_back(Ys(v));
                }
                if (fillUnder)
                    c.areaStrip(xs.data(), static_cast<int>(xs.size()), ys.data(), nullptr, plot_.bottom(), p.over(ink, 0.14f));
                c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), width, ink);
            };
            if (t.hasValve() && std::fabs(exNow - t.valveDur) > 0.5)
                shareCurve(t.valveDur, nullptr, p.over(p.hot, 0.45f), 1.25f, false);    // the valve shut
            if (t.hasValve() && std::fabs(exNow - t.exDur) > 0.5)
                shareCurve(t.exDur, nullptr, p.over(p.hot, 0.45f), 1.25f, false);       // the valve open
            shareCurve(exNow, &shareEx_, p.hot, lk::kTrace, true);
            shareCurve(t.trDur, &shareTr_, p.cold, lk::kTrace, true);
            // the inlet's opening as the simulator measured it (a reed's by the crankcase's pull, a disc's or port's by
            // its window), in place of the window drawn from the fields
            if (measured)
            {
                std::vector<float> xs, ys;
                for (int i = 0; i <= 360; ++i)
                {
                    xs.push_back(X(i));
                    ys.push_back(Ys(inlet_[static_cast<std::size_t>(i % 360)]));
                }
                c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), 1.5f, lk::Palette::mix(p.cold, p.value, 0.45f));
            }
            // the crankcase's pressure, when the Scope has it, on its own scale (kPa at the right)
            if (portScope() && crankcase_.size() >= 360)
            {
                double lo = 1e9, hi = 0.0;
                for (float v : crankcase_)
                {
                    lo = std::min(lo, static_cast<double>(v));
                    hi = std::max(hi, static_cast<double>(v));
                }
                lo = std::min(lo, 101325.0) - 5e3;
                hi = std::max(hi, 101325.0) + 5e3;
                const auto Yp = [&](double pa) { return plot_.bottom() - static_cast<float>((pa - lo) / (hi - lo) * 0.82) * plot_.h; };
                std::vector<float> xs, ys;
                for (int i = 0; i <= 360; ++i)
                {
                    xs.push_back(X(i));
                    ys.push_back(Yp(crankcase_[static_cast<std::size_t>(i % 360)]));
                }
                c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), 1.25f, p.label);
                c.segment(plot_.right() - 6.0f, Yp(101325.0), plot_.right(), Yp(101325.0), 1.0f, p.label);
            }
            // labels at each curve, the crank now, the marks to drag
            put(c, "EXHAUST", X(180.0), Ys(1.0) - 14.0f, lk::kCaps, p.hot, Align::centre);
            put(c, "TRANSFERS", X(180.0), Ys(0.35), lk::kCaps, p.cold, Align::centre);
            const double a = crankAngle360();
            if (std::isfinite(a))
            {
                c.segment(X(a), plot_.y, X(a), plot_.bottom(), 1.5f, p.value);
                c.disc(X(a), plot_.y, 3.5f, p.value);
            }
            for (int h = 0; h < 4; ++h)
            {
                const Point q = portHandle(h, t);
                const bool on = kPortHandle + h == drag_ || kPortHandle + h == hot_;
                c.rrect(q.x - 4.0f, q.y - 9.0f, 8.0f, 12.0f, 2.0f, on ? p.selected : (h < 2 ? p.hot : p.cold), 1.0f, p.ground);
            }
            // the key, under the axis
            std::vector<std::string> keys;
            if (t.hasValve())
                keys.push_back("FAINT: THE EXHAUST WITH THE POWER VALVE SHUT AND OPEN");
            if (measured)
                keys.push_back(std::string("PALE: THE ") + t.inletName() + "'S OPENING, MEASURED");
            else if (timed)
                keys.push_back(std::string("SHADED: THE ") + t.inletName() + " OPEN");
            else
                keys.push_back("THE REED OPENS BY THE CRANKCASE'S PULL: NO FIXED TIMING");
            if (portScope() && crankcase_.size() >= 360)
                keys.push_back("GREY: THE CRANKCASE'S PRESSURE, THE TICK AT THE AIR OUTSIDE");
            float kx = plot_.x, ky = plot_.bottom() + 22.0f;
            for (const std::string& k : keys)
            {
                const float w = c.textWidth(k.c_str(), lk::kCaps);
                if (kx > plot_.x && kx + w > plot_.right())
                {
                    kx = plot_.x;
                    ky += 14.0f;
                }
                put(c, k, kx, ky, lk::kCaps, p.label);
                kx += w + 18.0f;
            }
        }

        double crankAngle360() const
        {
            const double c = ctx_.live.get(en::kTelCrank);
            return std::isfinite(c) ? en::wrap(c, 360.0) : en::kNaN;
        }

        // The classic port-timing diagram: one turn, top up, bottom down; the exhaust's open period the outer arc, the
        // transfers' inside it, a timed inlet's innermost; each about bottom dead centre.
        void drawPortRing(Canvas& c, const lk::Palette& p, const engine::TwoStroke& t) const
        {
            lk::region(c, p, ring_, "PORT TIMING", ctx_.selection.is("valve.ports"));
            const Rect in = content(ring_);
            const double exNow = en::exhaustDurationNow(t, ctx_.live);
            const float R = std::max(20.0f, std::min(in.w * 0.5f - 24.0f, (in.h - 84.0f) * 0.5f));
            const Point ctr{ in.centreX(), in.y + 18.0f + R };
            c.arc(ctr, R + 10.0f, 0.0f, static_cast<float>(2.0 * stage::kPi), 1.0f, p.grid);
            put(c, "TDC", ctr.x, ctr.y - R - 30.0f, lk::kCaps, p.text, Align::centre);
            put(c, "BDC", ctr.x, ctr.y + R + 18.0f, lk::kCaps, p.text, Align::centre);
            c.segment(ctr.x, ctr.y - R - 16.0f, ctr.x, ctr.y + R + 16.0f, 1.0f, p.dim);
            if (std::isfinite(exNow))
                c.arc(ctr, R, stage::arcAngle(180.0 - 0.5 * exNow), stage::arcAngle(180.0 + 0.5 * exNow), 7.0f, p.hot);
            if (std::isfinite(t.trDur))
                c.arc(ctr, R - 13.0f, stage::arcAngle(180.0 - 0.5 * t.trDur), stage::arcAngle(180.0 + 0.5 * t.trDur), 7.0f, p.cold);
            double from = 0.0, dur = 0.0;
            bool inletKnown = t.inletWindow(from, dur);
            if (inletMeasured())
            {
                // the measured opening's span: from where it rises above a twentieth to where it falls back
                int start = -1, len = 0, bestStart = -1, bestLen = 0;
                for (int i = 0; i < 720; ++i)
                {
                    const bool open = inlet_[static_cast<std::size_t>(i % 360)] > 0.05f;
                    if (open)
                    {
                        if (start < 0)
                            start = i;
                        ++len;
                        if (len > bestLen && len <= 360)
                        {
                            bestLen = len;
                            bestStart = start;
                        }
                    }
                    else
                    {
                        start = -1;
                        len = 0;
                    }
                }
                inletKnown = bestLen > 0;
                from = bestStart % 360;
                dur = bestLen;
            }
            if (inletKnown)
                c.arc(ctr, R - 26.0f, stage::arcAngle(from), stage::arcAngle(from + dur), 5.0f, p.over(p.cold, 0.6f));
            const auto corner = [&](float x, float y, Align al, const char* name, const std::string& v, Col ink) {
                put(c, name, x, y, lk::kCaps, ink, al);
                put(c, v, x, y + 13.0f, lk::kBody, p.value, al);
            };
            corner(in.x, in.y, Align::left, "EXHAUST", deg(exNow) + " deg", p.hot);
            corner(in.right(), in.y, Align::right, "TRANSFERS", deg(t.trDur) + " deg", p.cold);
            corner(in.x, in.bottom() - 26.0f, Align::left, "BLOWDOWN", deg(0.5 * (exNow - t.trDur)) + " deg", p.label);
            corner(in.right(), in.bottom() - 26.0f, Align::right, "INLET",
                   inletKnown ? deg(dur) + " deg" : std::string("reed"), p.label);
            putCentred(c, "EXHAUST OPENS", ctr.x, ctr.y - 8.0f, lk::kCaps, p.label);
            putCentred(c, deg(180.0 - 0.5 * exNow) + " ATDC", ctr.x, ctr.y + 8.0f, lk::kNumberS, p.value);
        }

        // The power valve: the exhaust's duration (and its port's height) against the engine's speed, the speed now.
        void drawPowerValve(Canvas& c, const lk::Palette& p, const engine::TwoStroke& t) const
        {
            lk::region(c, p, bench_, compact_ ? "" : "POWER VALVE", ctx_.selection.is("valve.powervalve"));
            const Rect in = content(bench_);
            const float down = compact_ ? 10.0f : 0.0f;
            if (!t.hasValve())
            {
                const std::string none = "NO POWER VALVE:", opens = "THE EXHAUST OPENS " + deg(t.exDur) + " DEG AT EVERY SPEED";
                if (c.textWidth((none + " " + opens).c_str(), lk::kCaps) <= in.w)
                    putCentred(c, none + " " + opens, bench_.centreX(), bench_.centreY(), lk::kCaps, p.dim);
                else   // (in two lines, inside the card)
                {
                    putCentred(c, none, bench_.centreX(), bench_.centreY() - 8.0f, lk::kCaps, p.dim);
                    putCentred(c, opens, bench_.centreX(), bench_.centreY() + 8.0f, lk::kCaps, p.dim);
                }
                return;
            }
            const Rect plot{ in.x + 40.0f, in.y + 14.0f + down, in.w - 44.0f, in.h - 14.0f - down - 30.0f };
            const Units& u = ctx_.units;
            const double w1 = std::max(t.valveTo, t.valveFrom) * 1.4;
            const double d0 = std::min(t.valveDur, t.exDur) - 6.0, d1 = std::max(t.valveDur, t.exDur) + 6.0;
            const auto Xs = [&](double w) { return plot.x + static_cast<float>(w / w1) * plot.w; };
            const auto Yd = [&](double d) { return plot.bottom() - static_cast<float>((d - d0) / (d1 - d0)) * plot.h; };
            c.rrect(plot.x, plot.y, plot.w, plot.h, 0.0f, kClear, 1.0f, p.grid);
            put(c, "EXHAUST OPEN, DEG", plot.x - 40.0f, in.y - 2.0f + down, lk::kCaps, p.label);
            for (const double d : { t.valveDur, t.exDur })
                put(c, deg(d), plot.x - 5.0f, c.capCentreTop(Yd(d), lk::kUnit), lk::kUnit, p.label, Align::right);
            // the speed axis ticked where the valve starts and ends its travel
            for (const double w : { t.valveFrom, t.valveTo })
            {
                c.hairlineV(Xs(w), plot.y, plot.h, p.over(p.grid, 0.6f));
                put(c, u.number(Quantity::rotation, w, 0), Xs(w), plot.bottom() + 4.0f, lk::kUnit, p.label,
                    w == t.valveFrom ? Align::right : Align::left);
            }
            put(c, "0", plot.x, plot.bottom() + 4.0f, lk::kUnit, p.label);
            put(c, std::string("SPEED, ") + u.unit(Quantity::rotation).name, plot.right(), plot.bottom() + 16.0f, lk::kCaps, p.label,
                Align::right);
            const float xs[4] = { plot.x, Xs(t.valveFrom), Xs(t.valveTo), plot.right() };
            const float ys[4] = { Yd(t.valveDur), Yd(t.valveDur), Yd(t.exDur), Yd(t.exDur) };
            c.polyline(xs, ys, 4, lk::kTrace, p.hot);
            put(c, "SHUT", plot.x + 6.0f, Yd(t.valveDur) - 16.0f, lk::kCaps, p.hot);
            put(c, "OPEN", plot.right() - 6.0f, Yd(t.exDur) - 16.0f, lk::kCaps, p.hot, Align::right);
            const double speed = ctx_.live.get(en::kTelSpeed);
            if (std::isfinite(speed))
            {
                const float sx = Xs(std::clamp(speed, 0.0, w1));
                c.segment(sx, plot.y, sx, plot.bottom(), 1.5f, p.value);
                c.disc(sx, Yd(en::exhaustDurationNow(t, ctx_.live)), 4.5f, p.hot, 1.5f, p.ground);
            }
        }

        // The crankcase: its compression, the inlet, the areas, its pressure over the turn.
        void drawCrankcase(Canvas& c, const lk::Palette& p, const engine::TwoStroke& t) const
        {
            lk::region(c, p, phasers_, compact_ ? "" : "CRANKCASE", ctx_.selection.is("valve.crankcase"));
            const Rect in = content(phasers_);
            const Units& u = ctx_.units;
            const float cw = std::floor(in.w * 0.5f), ch = std::floor(in.h * 0.5f);
            const float top = in.y + (compact_ ? 10.0f : 0.0f);
            const auto cell = [&](int i) { return Point{ in.x + cw * static_cast<float>(i % 2), top + ch * static_cast<float>(i / 2) }; };
            const auto item = [&](int i, const char* label, const std::string& value, Col ink) {
                const Point at = cell(i);
                put(c, label, at.x, at.y, lk::kCaps, p.label);
                put(c, value, at.x, at.y + 14.0f, lk::kBody, ink);
            };
            item(0, "COMPRESSION", lk::num(t.crankcaseRatio, "%.2f") + " : 1", p.value);
            item(1, "INLET", t.inletName(), p.value);
            item(2, "INLET AREA", std::isfinite(t.inletArea) ? u.format(Quantity::area, t.inletArea) : "-", p.value);
            double lo = en::kNaN, hi = en::kNaN;
            if (portScope() && !crankcase_.empty())
            {
                lo = *std::min_element(crankcase_.begin(), crankcase_.end());
                hi = *std::max_element(crankcase_.begin(), crankcase_.end());
            }
            if (const double now = ctx_.live.get(en::kTelCrankcase); std::isfinite(now) && now > 0.0)
                put(c, "NOW " + u.format(Quantity::pressure, now), cell(3).x, cell(3).y + 30.0f, lk::kCaps, p.label);
            item(3, "PRESSURE, A TURN",
                 std::isfinite(lo) ? u.number(Quantity::pressure, lo) + " to " + u.format(Quantity::pressure, hi) : std::string("-"),
                 std::isfinite(lo) ? p.value : p.dim);
        }

        // Scavenging: how the fresh charge meets the burnt (the fields; the simulator's measures when telemetry has them).
        void drawScavenging(Canvas& c, const lk::Palette& p, const engine::TwoStroke&) const
        {
            lk::region(c, p, live_, compact_ ? "" : "SCAVENGING", ctx_.selection.is("valve.scavenging"));
            const Rect in = content(live_);
            const float cw = std::floor(in.w * 0.5f);
            const float top = in.y + (compact_ ? 10.0f : 0.0f);
            const auto field = [&](const char* path) {
                const int f = ctx_.doc.find(path);
                return f < 0 ? en::kNaN : ctx_.doc.get(f);
            };
            // live, the simulator's: how much fresh charge stays, how much was sent, how pure what stays is
            const float c3 = std::floor(in.w / 3.0f);
            const auto pct = [&](const char* name) {
                const double v = ctx_.live.get(name);
                return std::isfinite(v) ? lk::num(v * 100.0, "%.0f") : std::string("-");
            };
            stage::readout(c, p, in.x, top, "PURITY", pct(en::kTelPurity), "%", lk::kNumberS);
            stage::readout(c, p, in.x + c3, top, "DELIVERY", pct(en::kTelDelivery), "%", lk::kNumberS);
            stage::readout(c, p, in.x + 2 * c3, top, "TRAPPING", pct(en::kTelTrapping), "%", lk::kNumberS);
            // the build's: how the fresh charge meets the burnt
            const double mix = field("engine.tsMixing"), shortc = field("engine.tsShortCircuit");
            stage::readout(c, p, in.x, top + 42.0f, "MIXING", lk::num(mix * 100.0, "%.0f"), "%", lk::kNumberS);
            stage::readout(c, p, in.x + cw, top + 42.0f, "SHORT-CIRCUITED", lk::num(shortc * 100.0, "%.0f"), "%", lk::kNumberS);
            if (in.h > 110.0f)
                put(c, "MIXING 0 %: THE FRESH CHARGE PUSHES THE BURNT OUT", in.x, top + 84.0f, lk::kUnit, p.dim);
        }

        int drag_ = -1, hot_ = -1;
        std::vector<std::string> said_;        // the amber lines as a screen reader has them (step())
        std::uint32_t a11yBase_ = 0;
        std::uint64_t saidOf_ = 0, axisOf_ = ~std::uint64_t{ 0 };   // what those lines, and the lift's axis, were made of
        // the drag's: the press, whether it has moved since; the stage it was taken on, where the mark stood (degrees) and
        // the fields as they were
        Point taken_{};
        bool moved_ = false, heldB_ = false, keptLift_ = false;
        double markAt_ = 0.0, keptPort_ = en::kNaN;
        std::array<double, static_cast<std::size_t>(VF::count)> kept_{};
        double yMax_ = 0.015;
        Rect editor_{}, plot_{}, ring_{}, bench_{}, phasers_{}, live_{}, head_{};
        // The pilot's head from below: a tab on the small stage; a panel of its own between the ring and the bench on a wide one
        // of kHeadOwn px or more in height, else a tab of the bench's (shares_). Its drawing is made for 300 x 180 px or more.
        static constexpr int kHeadTab = 3;
        static constexpr float kHeadW = 300.0f, kHeadH = 180.0f, kHeadOwn = 760.0f;
        static constexpr double kLeastValve = 0.001;   // m: the least a hand gives a valve, a step above 0
        static constexpr double kSmallValve = 0.010;   // m: under it, amber
        bool shares_ = false;
        int headGrips_[2] = { -1, -1 };        // in the set: the intakes' rim, the exhausts'
        bool compact_ = false, hasPhasers_ = false, hasLive_ = false, two_ = false;
        // a two-stroke's Scope: the cycle's length, the exhaust's and transfers' shares, the crankcase's pressure
        int portDeg_ = 0;
        std::vector<float> shareEx_, shareTr_, crankcase_, inlet_;
        std::uint64_t scopeGen_ = 0;
        bool scopeRead_ = false;
        std::uint32_t scopeVersion_ = 0;
        int tab_ = 0;
        Button* tabs_[4] = {};                 // the bench's, the phasers', the springs', and the pilot's: the head's (kHeadTab)
        HandleSet* handles_ = nullptr;                              // the pilot's; none: the editor's own marks
        struct Band
        {
            double lift = en::kNaN, fat = en::kNaN;
            RampBand band;
        };
        mutable std::array<Band, 8> bands_{};
        mutable std::size_t bandNext_ = 0;
        std::array<int, kGrips> grips_{};          // each one's index in the set, -1: no field

    public:
        std::vector<Rect> panels() const
        {
            std::vector<Rect> all{ editor_, ring_, bench_, phasers_, live_ };
            if (head_.w > 0.0f)
                all.push_back(head_);
            return all;
        }
        Rect headPlace() const { return headShown() ? headAt() : Rect{}; }
        // Where handle h is now (0..2 the intake's peak, opening, closing; 3..5 the exhaust's); {-1, -1}: no handles.
        Point handle(int h) const
        {
            if (two_)
                return h >= kPortHandle && h < kPortHandle + 4 ? portHandle(h - kPortHandle, engine::twoStrokeOf(ctx_.doc))
                                                              : Point{ -1.0f, -1.0f };
            const Train t = train();
            return t.editable && h >= 0 && h < handleCount ? handlePoint(h, t) : Point{ -1.0f, -1.0f };
        }
        bool compact() const noexcept { return compact_; }
    };

    std::unique_ptr<Workspace> makeValvesWorkspace(WorkspaceContext& c) { return std::make_unique<ValvesWorkspace>(c); }
    std::unique_ptr<Workspace> makeValvesPilotWorkspace(WorkspaceContext& c) { return std::make_unique<ValvesWorkspace>(c, true); }

    funkgui::Rect valvesHeadPlace(const Workspace& w)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->headPlace() : funkgui::Rect{};
    }

    HandleSet* valvesHandles(const Workspace& w)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->handles() : nullptr;
    }

    std::vector<std::string> valvesWarnings(const Workspace& w)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->pageWarnings() : std::vector<std::string>{};
    }

    std::string valvesFollowWords(const Workspace& w, int handle)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->followWords(handle) : std::string();
    }

    std::string valvesPageWords(const Workspace& w, int which)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->pageWords(which) : std::string();
    }

    std::string valvesOverlapWords(const Workspace& w)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->overlapWords() : std::string();
    }

    std::string valvesOilWords(const Workspace& w)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->oilWords() : std::string();
    }

    funkgui::Point valvesHandle(const Workspace& w, int h)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->handle(h) : funkgui::Point{ -1.0f, -1.0f };
    }

    std::vector<funkgui::Rect> valvesPanels(const Workspace& w)
    {
        const auto* v = dynamic_cast<const ValvesWorkspace*>(&w);
        return v != nullptr ? v->panels() : std::vector<funkgui::Rect>{};
    }
}
