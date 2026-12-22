// ui/kit/handles/Handles.cpp: see Handles.h.
#include "kit/handles/Handles.h"

#include "kit/bind/Binding.h"

#include <funkgui/text/FontAtlasSdf.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace tee::ui
{
    using funkgui::Align;
    using funkgui::Canvas;
    using funkgui::Col;
    using funkgui::Point;
    using funkgui::Rect;

    namespace
    {
        constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
        constexpr funkgui::TextStyle kNumber{ 12.0f, 0.0f, 0.0f, false };
        constexpr float kNumberH = 20.0f, kPad = 6.0f, kTypeW = 92.0f;
        constexpr float kWordsLine = 16.0f, kWordsPad = 8.0f, kBurstRest = 0.5f;
        constexpr const char* kDerived = " derived";

        float widthOf(const std::string& s, const funkgui::TextStyle& st)
        {
            return funkgui::text::width(funkgui::FontService::get().atlas(), s.c_str(), st);
        }
        void textAt(Canvas& c, const std::string& s, float x, float cy, const funkgui::TextStyle& st, Col col, Align a = Align::left)
        {
            c.text(s.c_str(), x, c.capCentreTop(cy, st), st, col, a);
        }
        // Doubts: amber, as the stages draw theirs (ui/app/Look.h), a deeper one on paper.
        Col amberOn(const Look& l) noexcept
        {
            return l.ground.r + l.ground.g + l.ground.b > 3 * 128 ? Col{ 0x9A, 0x62, 0x00, 0xFF } : Col{ 0xF2, 0xB3, 0x3D, 0xFF };
        }
        // 1, 2 or 5 times a power of ten, the nearest at or over `v`; `decimals`: what writes it exactly.
        double roundStep(double v, int& decimals)
        {
            if (!(v > 0.0) || !std::isfinite(v))
                v = 1.0;
            int e = static_cast<int>(std::floor(std::log10(v)));
            double m = v / std::pow(10.0, e);
            m = m <= 1.0 + 1e-9 ? 1.0 : m <= 2.0 + 1e-9 ? 2.0 : m <= 5.0 + 1e-9 ? 5.0 : 10.0;
            if (m == 10.0)
            {
                m = 1.0;
                ++e;
            }
            decimals = std::max(0, -e);
            return m * std::pow(10.0, e);
        }
        double plainStep(const HandleValue& v)
        {
            if (v.step > 0.0)
                return v.step;
            switch (v.info.quantity)
            {
                case Quantity::length: return 0.001;
                case Quantity::angle: return 1.0;
                case Quantity::ratio: return 0.1;
                default: return std::fabs(v.info.max - v.info.min) * 0.01;
            }
        }
        double scaleOf(const FieldInfo& f, const Units& u) { return f.quantity != Quantity::none ? u.unit(f.quantity).scale : 1.0; }
        double toUser(const FieldInfo& f, double si, const Units& u) { return f.quantity != Quantity::none ? u.toUser(f.quantity, si) : si; }
        double toSi(const FieldInfo& f, double user, const Units& u) { return f.quantity != Quantity::none ? u.toSi(f.quantity, user) : user; }
        bool isPoint(Point a, Point b) noexcept { return a.x == b.x && a.y == b.y; }
    }

    HandleValue fieldValue(FieldDoc& doc, std::string_view path)
    {
        HandleValue v;
        const int at = doc.find(path);
        if (at < 0)
            return v;
        v.info = doc.info(at);
        // by index, found again if the document's fields were made anew (a program reloaded)
        const auto index = [&doc, at, p = std::string(path)] {
            return at < doc.count() && doc.info(at).path == p ? at : doc.find(p);
        };
        v.get = [&doc, index] { const int i = index(); return i >= 0 ? doc.get(i) : kNaN; };
        v.set = [&doc, index](double si) { if (const int i = index(); i >= 0) doc.set(i, si); };
        v.accepts = [&doc, index](double si, std::string* why) { const int i = index(); return i >= 0 && doc.accepts(i, si, why); };
        return v;
    }

    HandleSet::HandleSet(uint32_t id, FieldDoc& doc, const Units& units) : Widget(id), doc_(doc), units_(units) {}

    HandleSet::~HandleSet()
    {
        closeBurst();
        if (mode_ == Mode::pressed || mode_ == Mode::held)
            doc_.endGesture();
    }

    // ---- what the view says ------------------------------------------------------------------------------------------
    int HandleSet::add(HandleDef def)
    {
        if (count() >= kMost || (!def.x.valid() && !def.y.valid()))
            return -1;
        if (def.pair && !def.pair->valid())
            def.pair.reset();
        if (!def.pair && def.x.valid() && def.y.valid())
            def.pair = def.y;
        handles_.push_back({ std::move(def), {}, false });
        return count() - 1;
    }

    void HandleSet::place(int handle, const HandlePlace& where)
    {
        if (handle < 0 || handle >= count())
            return;
        Handle& h = handles_[static_cast<std::size_t>(handle)];
        h.at = where;
        h.placed = std::isfinite(where.grip.x) && std::isfinite(where.grip.y);
    }

    int HandleSet::count() const noexcept { return static_cast<int>(handles_.size()); }

    // ---- values --------------------------------------------------------------------------------------------------------
    const HandleValue& HandleSet::value(int handle, bool y) const
    {
        const HandleDef& d = handles_[static_cast<std::size_t>(handle)].def;
        return y ? d.y : d.x;
    }
    bool HandleSet::has(int handle, bool y) const { return handle >= 0 && handle < count() && value(handle, y).valid(); }
    bool HandleSet::shownNow(int handle) const
    {
        if (!shown() || handle < 0 || handle >= count())
            return false;
        const Handle& h = handles_[static_cast<std::size_t>(handle)];
        return h.placed && h.at.shown;
    }
    bool HandleSet::takes(int handle) const { return shownNow(handle) && !handles_[static_cast<std::size_t>(handle)].at.fixed; }

    double HandleSet::inUse(int handle, bool y) const
    {
        const HandleValue& v = value(handle, y);
        const double s = v.get();
        if (s == 0.0 && v.derived)
            if (const double d = v.derived(); std::isfinite(d))
                return d;
        return s;
    }
    bool HandleSet::derivedNow(int handle, bool y) const
    {
        return has(handle, y) && value(handle, y).derived && value(handle, y).get() == 0.0;
    }

    double HandleSet::stepOf(int handle, bool fine, bool y) const
    {
        const HandleValue& v = value(handle, y);
        if (v.info.kind != FieldKind::number)
            return 1.0;
        int decimals = 0;
        const double k = scaleOf(v.info, units_);
        return roundStep(plainStep(v) * k, decimals) * (fine ? 0.1 : 1.0) / k;
    }

    // `si` on the grid of round steps in the unit shown, through the text a person would type: so 86 mm dragged to and 86
    // typed are the same number to the bit.
    double HandleSet::onStep(int handle, bool y, double si, bool fine) const
    {
        const HandleValue& v = value(handle, y);
        if (!std::isfinite(si))
            return si;
        if (v.info.kind != FieldKind::number)
            return std::round(si);
        int decimals = 0;
        double st = roundStep(plainStep(v) * scaleOf(v.info, units_), decimals);
        if (fine)
        {
            st *= 0.1;
            ++decimals;
        }
        char buf[64];
        std::snprintf(buf, sizeof buf, "%.*f", std::min(decimals, 12), std::round(toUser(v.info, si, units_) / st) * st);
        return toSi(v.info, std::strtod(buf, nullptr), units_);
    }

    bool HandleSet::write(int handle, bool y, double to)
    {
        const HandleValue& v = value(handle, y);
        if (!std::isfinite(to))
            return false;
        double lo = v.info.min, hi = v.info.max;
        std::string loWhy = "the least it takes", hiWhy = "the most it takes";
        if (v.derived)                                   // 0 is no size: a drag stops a fine step over it
            lo = std::max(lo, stepOf(handle, true, y));
        if (v.stops)
        {
            Stops s = v.stops();
            if (s.lo > lo)
            {
                lo = s.lo;
                loWhy = std::move(s.loWhy);
            }
            if (s.hi < hi)
            {
                hi = s.hi;
                hiWhy = std::move(s.hiWhy);
            }
        }
        stopped_ = 0;
        said_.clear();
        saidOf_ = -1;
        const auto stop = [&](double at, const std::string& why, int side) {
            to = at;
            stopped_ = side;
            stoppedY_ = y;
            saidOf_ = handle;
            const std::string unit = valueUnit(v.info, units_);
            said_ = (v.info.label.empty() ? handles_[static_cast<std::size_t>(handle)].def.name : v.info.label) + " stops at "
                  + valueNumber(v.info, at, units_) + (unit.empty() ? "" : " " + unit) + ": " + why;
        };
        if (to > hi)
            stop(hi, hiWhy, 1);
        if (to < lo)
            stop(lo, loWhy, -1);
        if (to == inUse(handle, y))
            return false;
        std::string why;
        if (v.accepts && !v.accepts(to, &why))
        {
            said_ = "Out of range: " + why;
            saidOf_ = handle;
            return false;
        }
        v.set(to);
        return true;
    }

    // ---- where a point is ------------------------------------------------------------------------------------------------
    int HandleSet::held() const noexcept { return mode_ == Mode::held ? held_ : -1; }
    int HandleSet::busy() const noexcept { return held() >= 0 ? held_ : burst_; }
    double HandleSet::before(int handle, bool y) const
    {
        return handle >= 0 && held() == handle && has(handle, y) ? from_[y ? 1 : 0] : kNaN;
    }
    int HandleSet::hot() const noexcept
    {
        return held_ >= 0 && mode_ != Mode::spent ? held_ : typing_ >= 0 ? typing_ : over_ >= 0 ? over_ : keyed_ ? focus_ : -1;
    }
    int HandleSet::focused() const noexcept { return focus_; }
    bool HandleSet::typing() const noexcept { return typing_ >= 0; }
    const std::string& HandleSet::typed() const noexcept { return edit_.text(); }
    std::string HandleSet::said() const { return said_; }
    std::string HandleSet::doubted(int handle) const
    {
        if (!shownNow(handle))
            return {};
        const HandleDef& d = handles_[static_cast<std::size_t>(handle)].def;
        return d.doubt ? d.doubt() : std::string();
    }

    std::string HandleSet::numberText(int handle) const
    {
        std::string out;
        for (const bool y : { false, true })
            if (has(handle, y))
            {
                const HandleValue& v = value(handle, y);
                const std::string unit = valueUnit(v.info, units_);
                out += (out.empty() ? "" : "  ") + valueNumber(v.info, inUse(handle, y), units_) + (unit.empty() ? "" : " " + unit);
            }
        return out;
    }

    Rect HandleSet::gripRect(int handle) const
    {
        if (!takes(handle))
            return {};
        const Handle& h = handles_[static_cast<std::size_t>(handle)];
        const bool x = h.def.x.valid(), y = h.def.y.valid();
        const Point g = h.at.grip;
        switch (h.def.grip)
        {
            case GripShape::bar: return x && !y ? Rect{ g.x - 3.0f, g.y - 11.0f, 6.0f, 22.0f } : Rect{ g.x - 11.0f, g.y - 3.0f, 22.0f, 6.0f };
            case GripShape::ring: return { g.x - 6.0f, g.y - 6.0f, 12.0f, 12.0f };
            case GripShape::tab: return { g.x - 4.0f, g.y - 5.0f, 8.0f, 10.0f };
            case GripShape::none: break;
        }
        return {};
    }

    Rect HandleSet::numberRect(int handle) const
    {
        if (!shownNow(handle))
            return {};
        const Handle& h = handles_[static_cast<std::size_t>(handle)];
        if (!h.at.numberShown)
            return {};
        float w = widthOf(numberText(handle), kNumber);
        if (derivedNow(handle) || derivedNow(handle, true))
            w += widthOf(kDerived, kWidgetSmall);
        if (typing_ == handle)
            w = std::max({ w, kTypeW, widthOf(edit_.text(), kNumber) + 4.0f });
        w = std::ceil(w + 2.0f * kPad);
        return { std::round(h.at.number.x - w * 0.5f), std::round(h.at.number.y - kNumberH * 0.5f), w, kNumberH };
    }

    int HandleSet::at(Point p, bool& onNumber) const
    {
        onNumber = false;
        int best = -1;
        float least = kReach * kReach;
        for (int i = 0; i < count(); ++i)
        {
            const Rect r = gripRect(i);
            if (r.isEmpty())
                continue;
            // from the grip's nearest point: a bar is taken along its whole length
            const float dx = std::max({ r.x - p.x, 0.0f, p.x - r.right() }), dy = std::max({ r.y - p.y, 0.0f, p.y - r.bottom() });
            const float cx = p.x - r.centreX(), cy = p.y - r.centreY();
            const float d = std::max(dx, dy) > 0.0f ? dx * dx + dy * dy + 1.0f : std::min(1.0f, (cx * cx + cy * cy) * 0.001f);
            if (d < least)
            {
                least = d;
                best = i;
            }
        }
        if (best >= 0)
            return best;
        for (int i = count() - 1; i >= 0; --i)
            if (takes(i) && numberRect(i).contains(p))
            {
                onNumber = true;
                return i;
            }
        return -1;
    }

    bool HandleSet::contains(Point p) const
    {
        bool number = false;
        return shown() && at(p, number) >= 0;
    }
    Point HandleSet::centre() const
    {
        const int i = focus_ >= 0 && takes(focus_) ? focus_ : -1;
        return i >= 0 ? handles_[static_cast<std::size_t>(i)].at.grip : Widget::centre();
    }

    funkgui::Cursor HandleSet::cursorAt(Point p) const
    {
        using funkgui::Cursor;
        bool number = false;
        const int i = held() >= 0 ? held_ : at(p, number);
        if (i < 0)
            return Cursor::normal;
        if (number)
            return typing_ == i ? Cursor::text : Cursor::pointingHand;
        const HandleDef& d = handles_[static_cast<std::size_t>(i)].def;
        if (d.read)
            return held() >= 0 ? Cursor::grabbing : Cursor::grab;
        return d.x.valid() && d.y.valid() ? Cursor::resizeAll : d.x.valid() ? Cursor::leftRight : Cursor::upDown;
    }

    // ---- the pointer -------------------------------------------------------------------------------------------------------
    void HandleSet::pointerMove(const funkgui::PointerEvent& e)
    {
        bool number = false;
        over_ = at({ e.x, e.y }, number);
    }
    void HandleSet::pointerExit() { over_ = -1; }

    void HandleSet::pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController&, funkgui::HostServices&)
    {
        closeBurst();
        if (mode_ == Mode::pressed || mode_ == Mode::held)
            doc_.endGesture();                           // a press whose release never came
        const Point p{ e.x, e.y };
        const int i = at(p, pressNumber_);
        if (typing_ >= 0)
        {
            if (i == typing_ && pressNumber_)
                return;                                  // in the box being typed
            if (!keep())
            {
                typing_ = -1;                            // refused and left: dropped, as the rows drop it
                edit_.end();
            }
        }
        said_.clear();
        saidOf_ = -1;
        stopped_ = 0;
        mode_ = Mode::rest;
        held_ = -1;
        keyed_ = tell_ = false;                          // a press leaves the driver's keys alone
        if (i < 0 || e.popup || e.button != funkgui::Button::left)
            return;
        focus_ = held_ = i;
        mode_ = Mode::pressed;
        lost_ = moved_ = false;
        doc_.beginGesture();                             // at the press: a Shift from now on is this drag's
        taken_ = p;
        Handle& h = handles_[static_cast<std::size_t>(i)];
        perPx_[0] = h.at.xPerPx;
        perPx_[1] = h.at.yPerPx;
        for (const bool y : { false, true })
            from_[y ? 1 : 0] = rest_[y ? 1 : 0] = base_[y ? 1 : 0] = has(i, y) ? inUse(i, y) : kNaN;
        for (const bool y : { false, true })
            stored_[y ? 1 : 0] = has(i, y) ? value(i, y).get() : kNaN;
        anchor_ = p;
        fine_ = e.mods.shift;
        if (h.def.taken)
            h.def.taken();
    }

    void HandleSet::pointerDrag(const funkgui::PointerEvent& e, funkgui::GestureController&)
    {
        const Point p{ e.x, e.y };
        lost_ = false;
        if (mode_ == Mode::pressed)
        {
            if (std::fabs(p.x - taken_.x) < kTakes && std::fabs(p.y - taken_.y) < kTakes)
                return;
            mode_ = Mode::held;
            fine_ = e.mods.shift;                        // pressed before the first move, it gears all of the travel
        }
        if (mode_ != Mode::held || held_ < 0)
            return;
        const HandleDef& d = handles_[static_cast<std::size_t>(held_)].def;
        const auto raw = [&](bool y, bool fine) {
            const int k = y ? 1 : 0;
            const double to = d.read ? d.read(base_[k], anchor_, p)
                                     : base_[k] + static_cast<double>(y ? p.y - anchor_.y : p.x - anchor_.x) * perPx_[k];
            return fine ? base_[k] + 0.1 * (to - base_[k]) : to;
        };
        // Shift pressed or let go in mid-drag gears what follows, and what is there stays
        if (e.mods.shift != fine_)
        {
            const double x = has(held_, false) ? raw(false, fine_) : kNaN;
            const double y = has(held_, true) ? raw(true, fine_) : kNaN;
            base_[0] = x;
            base_[1] = y;
            for (const bool v : { false, true })
                if (has(held_, v))
                    rest_[v ? 1 : 0] = inUse(held_, v);
            anchor_ = p;
            fine_ = e.mods.shift;
        }
        std::string told;
        bool home = true;                                // every value is back where it began
        int toldStop = 0;
        bool toldY = false;
        for (const bool y : { false, true })
        {
            if (!has(held_, y) || (d.read && y && has(held_, false)))
                continue;
            const double to = raw(y, fine_), half = 0.5 * stepOf(held_, fine_, y), was = from_[y ? 1 : 0], at = rest_[y ? 1 : 0];
            // taking hold never moves it: within half a step of where it was, it is what was there, past a stop or not; nor
            // does Shift let go of
            const bool near = std::fabs(to - at) < half;
            if (std::fabs(to - was) < half && (!near || at == was))
            {
                said_.clear();
                stopped_ = 0;
                if (const HandleValue& v = value(held_, y); v.get() != stored_[y ? 1 : 0])
                    v.set(stored_[y ? 1 : 0]);
            }
            else
            {
                home = false;
                moved_ = write(held_, y, near ? at : onStep(held_, y, to, fine_)) || moved_;
            }
            if (!said_.empty())
            {
                told = said_;
                toldStop = stopped_;
                toldY = y;
            }
        }
        // Taken back whole, not only written back: a field's source, which the first write removed, is there again too
        if (home && std::exchange(moved_, false))
            doc_.abandonGesture();                       // (the gesture stays open: the drag may go on)
        said_ = told;
        saidOf_ = told.empty() ? -1 : held_;
        stopped_ = toldStop;
        stoppedY_ = toldY;
    }

    void HandleSet::pointerUp(const funkgui::PointerEvent& e, funkgui::GestureController& g)
    {
        const bool lost = lost_;                         // Board::closeGestures ends a press with an empty event, at (0, 0)
        if (!lost)
            pointerDrag(e, g);                           // where the hand let go, whether a move reported it or not
        const Mode was = std::exchange(mode_, Mode::rest);
        const int h = std::exchange(held_, -1);
        if (was == Mode::pressed || was == Mode::held)
            doc_.endGesture();                           // before the typing opens; empty, it leaves no step
        if (was == Mode::pressed && !lost && takes(h))
        {
            // a press on the second value's part of the number types that one
            bool y = !has(h, false);
            if (pressNumber_ && has(h, false) && has(h, true))
            {
                const HandleValue& v = value(h, false);
                const std::string unit = valueUnit(v.info, units_);
                const float first = widthOf(valueNumber(v.info, inUse(h, false), units_) + (unit.empty() ? "" : " " + unit), kNumber);
                y = taken_.x > numberRect(h).x + kPad + first + 3.0f;
            }
            beginTyping(h, y);
        }
    }

    void HandleSet::takeBack()
    {
        doc_.abandonGesture();
        doc_.endGesture();
        mode_ = Mode::spent;
        said_.clear();
        saidOf_ = -1;
        stopped_ = 0;
    }

    bool HandleSet::wheel(const funkgui::WheelEvent& e, funkgui::GestureController&, double)
    {
        bool number = false;
        const int i = at({ e.x, e.y }, number);
        if (i < 0 || e.dy == 0.0f)
            return false;
        if (mode_ == Mode::rest && typing_ < 0)
        {
            openBurst(i);                                // (a part of a notch keeps it open too)
            const int k = wheel_.take(e);
            for (int n = 0; n < std::abs(k); ++n)
                nudge(i, !has(i, false), k > 0 ? 1 : -1, e.mods.shift);
        }
        return true;
    }

    // ---- steps ----------------------------------------------------------------------------------------------------------------
    void HandleSet::openBurst(int handle)
    {
        if (burst_ != handle)
        {
            closeBurst();
            doc_.beginGesture();
            burst_ = handle;
        }
        burstRest_ = 0.0f;
    }
    void HandleSet::closeBurst()
    {
        if (burst_ < 0)
            return;
        burst_ = -1;
        wheel_.rest();
        doc_.endGesture();
    }
    void HandleSet::nudge(int handle, bool y, int dir, bool fine)
    {
        if (!has(handle, y))
            y = !y;
        openBurst(handle);
        const double st = stepOf(handle, fine, y), at = inUse(handle, y);
        double to = onStep(handle, y, at + dir * st, fine);
        if ((to - at) * dir <= 1e-6 * st)                // off the grid, rounded back onto itself
            to = onStep(handle, y, at + 1.5 * dir * st, fine);
        write(handle, y, to);
    }

    void HandleSet::giveBack(int handle, bool y)
    {
        const HandleValue& v = value(handle, y);
        if (v.toDefault)
            v.toDefault();
        else
            v.set(clampTo(v.info, v.info.def));
    }

    void HandleSet::step(float dt)
    {
        // The owner shows the focus ring (it came by Tab): a Tab that came round to the handle last pressed
        if (focused_ && !keyed_ && focus_ >= 0 && mode_ == Mode::rest)
            keyed_ = true;
        if (focused_ && std::exchange(tell_, false) && takes(focus_))
            if (const auto& t = handles_[static_cast<std::size_t>(focus_)].def.taken)
                t();
        if (burst_ >= 0 && (burstRest_ += std::max(dt, 0.0f)) >= kBurstRest)
            closeBurst();
        // a handle that went while it was held or typed: what it did is kept
        if ((mode_ == Mode::pressed || mode_ == Mode::held) && !takes(held_))
        {
            doc_.endGesture();
            mode_ = Mode::spent;
        }
        if (burst_ >= 0 && !takes(burst_))
            closeBurst();
        if (typing_ >= 0 && !takes(typing_))
        {
            typing_ = -1;
            edit_.end();
        }
        if (over_ >= 0 && !takes(over_))
            over_ = -1;
    }
    bool HandleSet::settled() const { return Widget::settled() && burst_ < 0; }

    // ---- typing ------------------------------------------------------------------------------------------------------------------
    void HandleSet::beginTyping(int handle, bool y)
    {
        closeBurst();
        focus_ = typing_ = handle;
        typingY_ = y;
        said_.clear();
        saidOf_ = -1;
        stopped_ = 0;
        edit_.begin(storedNumber(value(handle, y).info, inUse(handle, y), units_));
    }

    bool HandleSet::keep()
    {
        if (typing_ < 0)
            return true;
        const int h = typing_;
        const HandleDef& d = handles_[static_cast<std::size_t>(h)].def;
        const auto done = [&] {
            typing_ = -1;
            edit_.end();
            said_.clear();
            saidOf_ = -1;
            stopped_ = 0;
            return true;
        };
        if (edit_.untouched())
            return done();
        // "86 x 86": the value and its pair. Only where there is a pair, and something on both sides of the x (a unit may be
        // written x, and a half typed pair is a mistake to say, not a value).
        std::string first = edit_.text(), second;
        const HandleValue* other = !typingY_ && d.pair ? &*d.pair : nullptr;
        if (other != nullptr)
            if (const std::size_t x = first.find_first_of("xX"); x != std::string::npos && x > 0
                && first.find_first_not_of(' ', x + 1) != std::string::npos)
            {
                second = first.substr(first.find_first_not_of(' ', x + 1));
                first.resize(x);
            }
        const auto refused = [&](std::string why) {
            said_ = std::move(why);
            saidOf_ = h;
            return false;
        };
        // a stop refuses a typed value with the reason a drag would say
        const auto stopped = [&](const HandleValue& v, double si) -> std::string {
            if (!v.stops)
                return {};
            const Stops s = v.stops();
            const bool low = si < s.lo;
            if (!low && !(si > s.hi))
                return {};
            const std::string unit = valueUnit(v.info, units_);
            return "Out of range: " + std::string(low ? "at least " : "at most ") + valueNumber(v.info, low ? s.lo : s.hi, units_)
                 + (unit.empty() ? "" : " " + unit) + ": " + (low ? s.loWhy : s.hiWhy);
        };
        const HandleValue& v = value(h, typingY_);
        double a = 0.0, b = 0.0;
        std::string why;
        if (!readValue(v.info, first, units_, v.accepts, a, why))
            return refused(why);
        if (!second.empty() && !readValue(other->info, second, units_, other->accepts, b, why))
            return refused((other->info.label.empty() ? std::string() : other->info.label + ": ") + why);
        const bool joint = !second.empty() && !typingY_ && static_cast<bool>(d.pairRefused);
        if (joint)
            if (why = d.pairRefused(a, b); !why.empty())
                return refused(why);                     // before anything is sent
        // Written in one gesture; a stop is asked with the other value in place, and one refused takes both back.
        if (second.empty())
            if (why = stopped(v, a); !why.empty())
                return refused(why);                     // before anything is sent
        doc_.beginGesture();
        if (!second.empty() && d.setPair)
            d.setPair(a, b);
        else
        {
            v.set(a);
            if (!second.empty())
                other->set(b);
        }
        if (!second.empty() && !joint)
        {
            why = stopped(v, a);
            if (why.empty())
                if (why = stopped(*other, b); !why.empty() && !other->info.label.empty())
                    why = other->info.label + ": " + why;
        }
        if (!why.empty())
            doc_.abandonGesture();
        doc_.endGesture();
        return why.empty() ? done() : refused(why);
    }

    // ---- keys ----------------------------------------------------------------------------------------------------------------------
    bool HandleSet::takesAllKeys() const { return typing_ >= 0 || (keyed_ && focus_ >= 0 && takes(focus_)); }

    bool HandleSet::move(int dir)
    {
        closeBurst();
        for (int i = focus_ + dir; i >= 0 && i < count(); i += dir)
            if (takes(i))
            {
                focus_ = i;
                keyed_ = true;
                said_.clear();
                saidOf_ = -1;
                stopped_ = 0;
                if (const auto& t = handles_[static_cast<std::size_t>(i)].def.taken)
                    t();
                return true;
            }
        return false;
    }

    void HandleSet::focusChanged(bool focused)
    {
        if (focused)
        {
            // by the keyboard until a press says otherwise (pointerDown comes after this)
            focus_ = -1;
            keyed_ = tell_ = true;
            for (int i = 0; i < count() && focus_ < 0; ++i)
                if (takes(i))
                    focus_ = i;
            return;
        }
        if (typing_ >= 0 && !keep())
        {
            typing_ = -1;
            edit_.end();
            said_.clear();
            saidOf_ = -1;
        }
        closeBurst();
        keyed_ = false;
    }

    void HandleSet::focusCame(int step)
    {
        if (step > 0 || !tell_)                          // (not new: round to the set that has it already)
            return;
        for (int i = 0; i < count(); ++i)
            if (takes(i))
                focus_ = i;
    }

    void HandleSet::keysLost()
    {
        closeBurst();
        lost_ = mode_ == Mode::pressed || mode_ == Mode::held;
    }

    bool HandleSet::key(const funkgui::KeyEvent& e, funkgui::GestureController&)
    {
        using funkgui::Key;
        if (mode_ == Mode::pressed || mode_ == Mode::held)
        {
            if (e.key != Key::escape)
                return false;
            takeBack();
            return true;
        }
        if (typing_ >= 0)
        {
            const int h = typing_;
            if (e.key == Key::enter)
            {
                if (!e.repeat)                           // the held Return that opened it does not keep it
                    keep();
                return true;
            }
            if (e.key == Key::escape)
            {
                typing_ = -1;
                edit_.end();
                said_.clear();
                saidOf_ = -1;
                return true;
            }
            if (e.key == Key::tab)
            {
                const bool y = typingY_;
                if (!keep())
                    return true;
                keyed_ = true;
                if (!e.mods.shift && !y && has(h, true))
                {
                    beginTyping(h, true);
                    return true;
                }
                if (e.mods.shift && y && has(h, false))
                {
                    beginTyping(h, false);
                    return true;
                }
                return move(e.mods.shift ? -1 : 1);
            }
            said_.clear();
            saidOf_ = -1;
            return edit_.key(e);
        }
        if (!keyed_ || focus_ < 0 || !takes(focus_))
            return false;
        const bool chord = e.mods.cmd || e.mods.ctrl || e.mods.alt;
        switch (e.key)
        {
            case Key::tab: return move(e.mods.shift ? -1 : 1);
            case Key::left:
            case Key::right: nudge(focus_, false, e.key == Key::right ? 1 : -1, e.mods.shift); return true;
            case Key::up:
            case Key::down: nudge(focus_, true, e.key == Key::up ? 1 : -1, e.mods.shift); return true;
            case Key::enter:
                if (!e.repeat)
                    beginTyping(focus_, !has(focus_, false));
                return true;
            case Key::del:
            case Key::backspace:
                if (!e.repeat)
                {
                    closeBurst();
                    doc_.beginGesture();
                    for (const bool y : { false, true })
                        if (has(focus_, y))
                            giveBack(focus_, y);
                    doc_.endGesture();
                }
                return true;
            case Key::character:
                if (!chord && ((e.ch >= '0' && e.ch <= '9') || e.ch == '-' || e.ch == '.'))
                {
                    beginTyping(focus_, !has(focus_, false));
                    return edit_.key(e);                 // the stored figure is all selected: the digit replaces it
                }
                return false;                            // a chord (undo, save) is the frame's; a letter nobody's
            default: return false;
        }
    }

    bool HandleSet::edit(EditCommand cmd, bool fine)
    {
        if (cmd == EditCommand::undo || cmd == EditCommand::redo)
        {
            closeBurst();
            return false;                                // the frame's
        }
        if (typing_ >= 0 && cmd == EditCommand::back)
        {
            typing_ = -1;
            edit_.end();
            return true;
        }
        if (focus_ < 0 || !takes(focus_) || mode_ != Mode::rest)
            return false;
        const auto steps = [&](int n) {
            const bool y = !has(focus_, false);
            for (int i = 0; i < std::abs(n); ++i)
                nudge(focus_, y, n > 0 ? 1 : -1, fine);
            return true;
        };
        switch (cmd)
        {
            case EditCommand::rowUp: return move(-1);
            case EditCommand::rowDown: return move(1);
            case EditCommand::valueUp: return steps(1);
            case EditCommand::valueDown: return steps(-1);
            case EditCommand::valueUpCoarse: return steps(10);
            case EditCommand::valueDownCoarse: return steps(-10);
            case EditCommand::toDefault:
                closeBurst();
                doc_.beginGesture();
                for (const bool y : { false, true })
                    if (has(focus_, y))
                        giveBack(focus_, y);
                doc_.endGesture();
                return true;
            default: return false;
        }
    }

    // ---- drawing --------------------------------------------------------------------------------------------------------------------
    void HandleSet::draw(Canvas& c, const funkgui::Theme& th, bool) const
    {
        const Look l = Look::of(th);
        const int now = hot();
        for (int i = 0; i < count(); ++i)
            if (i != now)
                drawHandle(c, l, i, false);
        if (shownNow(now))                               // over the others
        {
            drawHandle(c, l, now, true);
            drawWords(c, l, now);
        }
    }

    void HandleSet::drawHandle(Canvas& c, const Look& l, int i, bool hotNow) const
    {
        if (!shownNow(i))
            return;
        const Handle& h = handles_[static_cast<std::size_t>(i)];
        const Col line = hotNow || h.at.lit ? l.accent : l.dim;
        const Rect n = numberRect(i);
        if (!isPoint(h.at.a, h.at.b))
        {
            const Point a = h.at.a, b = h.at.b;
            if (!isPoint(h.at.fromA, a) && !isPoint(h.at.fromA, {}))
                c.segment(h.at.fromA.x, h.at.fromA.y, a.x, a.y, 1.0f, l.edge);
            if (!isPoint(h.at.fromB, b) && !isPoint(h.at.fromB, {}))
                c.segment(h.at.fromB.x, h.at.fromB.y, b.x, b.y, 1.0f, l.edge);
            c.segment(a.x, a.y, b.x, b.y, 1.0f, line);
            const float len = std::hypot(b.x - a.x, b.y - a.y);
            const float ux = (b.x - a.x) / len, uy = (b.y - a.y) / len;
            for (const auto& [p, s] : { std::pair{ a, 1.0f }, std::pair{ b, -1.0f } })
                for (const float side : { 2.5f, -2.5f })
                    c.segment(p.x, p.y, p.x + s * ux * 6.0f - uy * side, p.y + s * uy * 6.0f + ux * side, 1.0f, line);
        }
        if (!n.isEmpty())
        {
            const bool typingHere = typing_ == i, refused = typingHere && saidOf_ == i && !said_.empty();
            c.rrect(n.x, n.y, n.w, n.h, 4.0f, hotNow && !typingHere ? l.face : l.ground, 1.0f,
                    refused ? l.error : hotNow ? l.accent : l.ground);
            const Canvas::ClipScope clip(c, n.reduced(1.0f));
            float x = n.x + kPad;
            if (typingHere)
            {
                const funkgui::text::LineEdit& t = edit_.line();
                if (t.allSelected && !t.buffer.empty())
                    c.rrect(x - 2.0f, n.y + 3.0f, c.textWidth(t.buffer.c_str(), kNumber) + 4.0f, n.h - 6.0f, 2.0f, l.accentDim);
                textAt(c, t.buffer, x, n.centreY(), kNumber, l.value);
                const std::size_t caret = static_cast<std::size_t>(std::clamp<int>(t.caret, 0, static_cast<int>(t.buffer.size())));
                const float cx = x + c.textWidth(t.buffer.substr(0, caret).c_str(), kNumber);
                c.segment(cx, n.y + 4.0f, cx, n.bottom() - 4.0f, 1.5f, l.accent);
            }
            else
            {
                const bool own = derivedNow(i) || derivedNow(i, true);
                const std::string t = numberText(i);
                textAt(c, t, x, n.centreY(), kNumber, own ? l.dim : hotNow ? l.value : l.text);
                if (own)
                    textAt(c, kDerived, x + c.textWidth(t.c_str(), kNumber), n.centreY(), kWidgetSmall, l.dim);
            }
        }
        const Rect g = gripRect(i);
        if (g.isEmpty())
            return;
        const bool holding = held() == i;
        const Col fill = holding || hotNow ? l.accent : l.ground, edge = hotNow || h.at.lit ? l.accent : l.label;
        if (keyed_ && focus_ == i)
            ring(c, l, g, std::min(g.w, g.h) * 0.5f);
        if (h.def.grip == GripShape::ring)
            c.disc(g.centreX(), g.centreY(), g.w * 0.5f, fill, 2.0f, edge);
        else
            c.rrect(g.x, g.y, g.w, g.h, h.def.grip == GripShape::tab ? 1.5f : 3.0f, fill, 1.5f, edge);
        if (stopped_ != 0 && saidOf_ == i)
        {
            // the edge it stands at, hatched on the far side
            const double per = stoppedY_ ? h.at.yPerPx : h.at.xPerPx;
            const float out = static_cast<float>(stopped_) * (per < 0.0 ? -1.0f : 1.0f);
            const Col amber = amberOn(l);
            for (int k = 0; k < 5; ++k)
            {
                const float along = -14.0f + 7.0f * static_cast<float>(k);
                if (stoppedY_)
                    c.segment(g.centreX() + along, g.centreY() + out * 7.0f, g.centreX() + along + 4.0f, g.centreY() + out * 13.0f, 1.0f, amber);
                else
                    c.segment(g.centreX() + out * 7.0f, g.centreY() + along, g.centreX() + out * 13.0f, g.centreY() + along + 4.0f, 1.0f, amber);
            }
            if (stoppedY_)
                c.segment(g.centreX() - 16.0f, g.centreY() + out * 7.0f, g.centreX() + 20.0f, g.centreY() + out * 7.0f, 1.5f, amber);
            else
                c.segment(g.centreX() + out * 7.0f, g.centreY() - 16.0f, g.centreX() + out * 7.0f, g.centreY() + 20.0f, 1.5f, amber);
        }
    }

    // While it is held: its name and number, what it was, what else follows. A doubt and what was said, held or not.
    void HandleSet::drawWords(Canvas& c, const Look& l, int i) const
    {
        const Handle& h = handles_[static_cast<std::size_t>(i)];
        struct Line { std::string left, right; Col ink; };
        std::vector<Line> lines;
        const auto text = [&](const HandleValue& v, double si) {
            const std::string unit = valueUnit(v.info, units_);
            return valueNumber(v.info, si, units_) + (unit.empty() ? "" : " " + unit);
        };
        if (held() == i)
        {
            const bool two = has(i, false) && has(i, true);
            for (const bool y : { false, true })
                if (has(i, y))
                {
                    const HandleValue& v = value(i, y);
                    lines.push_back({ two && !v.info.label.empty() ? v.info.label : h.def.name, text(v, inUse(i, y)), l.value });
                    lines.push_back({ "was", text(v, from_[y ? 1 : 0]), l.label });
                }
            if (h.def.readout)
                for (auto& [a, b] : h.def.readout())
                    lines.push_back({ std::move(a), std::move(b), l.text });
        }
        std::vector<std::pair<std::string, Col>> notes;
        if (saidOf_ == i && !said_.empty())
            notes.emplace_back(said_, stopped_ != 0 ? amberOn(l) : l.error);
        if (h.def.doubt)
            if (std::string d = h.def.doubt(); !d.empty())
                notes.emplace_back(std::move(d), amberOn(l));
        if (lines.empty() && notes.empty())
            return;
        float w = 0.0f;
        for (const Line& n : lines)
            w = std::max(w, widthOf(n.left, kNumber) + 14.0f + widthOf(n.right, kNumber));
        w = std::clamp(w, notes.empty() ? 120.0f : lines.empty() ? 180.0f : 200.0f, 240.0f);
        // the notes broken at spaces to the box
        std::vector<std::pair<std::string, Col>> broken;
        for (const auto& [s, ink] : notes)
        {
            if (lines.empty())
                w = std::clamp(widthOf(s, kWidgetSmall), w, 240.0f);
            std::string line;
            std::size_t k = 0;
            while (k < s.size())
            {
                const std::size_t sp = std::min(s.find(' ', k), s.size());
                const std::string word = s.substr(k, sp - k), tried = line.empty() ? word : line + " " + word;
                if (!line.empty() && widthOf(tried, kWidgetSmall) > w)
                {
                    broken.emplace_back(line, ink);
                    line = word;
                }
                else
                    line = tried;
                k = sp + 1;
            }
            broken.emplace_back(line, ink);
        }
        const float bw = std::ceil(w + 2.0f * kWordsPad);
        const float bh = 2.0f * kWordsPad + kWordsLine * static_cast<float>(lines.size()) + 13.0f * static_cast<float>(broken.size());
        const Point g = h.at.grip;
        float x = h.at.wordsSide >= 0 ? g.x + 22.0f : g.x - 22.0f - bw;
        x = std::clamp(x, bounds_.x + 4.0f, std::max(bounds_.x + 4.0f, bounds_.right() - 4.0f - bw));
        const float y = std::clamp(g.y + 14.0f, bounds_.y + 4.0f, std::max(bounds_.y + 4.0f, bounds_.bottom() - 4.0f - bh));
        c.rrect(x, y, bw, bh, 5.0f, l.face, 1.0f, l.accent);
        float cy = y + kWordsPad + kWordsLine * 0.5f;
        for (const Line& n : lines)
        {
            textAt(c, n.left, x + kWordsPad, cy, kNumber, l.label);
            textAt(c, n.right, x + bw - kWordsPad, cy, kNumber, n.ink, Align::right);
            cy += kWordsLine;
        }
        cy += 6.5f - kWordsLine * 0.5f;
        for (const auto& [s, ink] : broken)
        {
            textAt(c, s, x + kWordsPad, cy, kWidgetSmall, ink);
            cy += 13.0f;
        }
    }

    // ---- what is read aloud, and help ------------------------------------------------------------------------------------------------
    void HandleSet::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        for (int i = 0; i < count(); ++i)
            for (const bool y : { false, true })
            {
                if (!shownNow(i) || !has(i, y))
                    continue;
                const HandleDef& d = handles_[static_cast<std::size_t>(i)].def;
                const HandleValue& v = value(i, y);
                funkgui::A11yItem it;
                it.id = id_ + static_cast<uint32_t>(2 * i + (y ? 1 : 0));
                const bool fixed = !takes(i);
                it.role = fixed ? funkgui::A11yRole::staticText : funkgui::A11yRole::slider;
                it.bounds = gripRect(i).isEmpty() ? numberRect(i) : gripRect(i);
                it.title = has(i, !y) && !v.info.label.empty() ? d.name + ", " + v.info.label : d.name;
                const std::string unit = valueUnit(v.info, units_);
                it.value = valueNumber(v.info, inUse(i, y), units_) + (unit.empty() ? "" : " " + unit)
                         + (derivedNow(i, y) ? ", the simulator's own" : "");
                it.help = v.info.help;
                if (d.doubt)
                    if (const std::string s = d.doubt(); !s.empty())
                        it.help += (it.help.empty() ? "" : " ") + s;
                if (fixed)
                {
                    out.push_back(std::move(it));
                    continue;
                }
                it.v = toUser(v.info, inUse(i, y), units_);
                it.lo = toUser(v.info, v.info.min, units_);
                it.hi = toUser(v.info, v.info.max, units_);
                it.step = stepOf(i, false, y) * scaleOf(v.info, units_);
                out.push_back(std::move(it));
            }
    }

    bool HandleSet::a11yAction(uint32_t id, funkgui::A11yAction a, double to, funkgui::GestureController&)
    {
        using funkgui::A11yAction;
        const int k = static_cast<int>(id) - static_cast<int>(id_), i = k / 2;
        const bool y = k % 2 != 0;
        if (k < 0 || !has(i, y) || !takes(i) || mode_ != Mode::rest)
            return false;
        switch (a)
        {
            case A11yAction::increment: nudge(i, y, 1, false); return true;
            case A11yAction::decrement: nudge(i, y, -1, false); return true;
            case A11yAction::setValue:
                closeBurst();
                doc_.beginGesture();
                write(i, y, toSi(value(i, y).info, to, units_));
                doc_.endGesture();
                return true;
            case A11yAction::press: beginTyping(i, y); return true;
            case A11yAction::focus:
                focus_ = i;
                keyed_ = true;
                return true;
            default: return false;
        }
    }

    bool HandleSet::help(std::string& title, std::string& body, Rect& anchor) const
    {
        const int i = hot();
        if (!takes(i) || typing_ >= 0 || mode_ != Mode::rest)
            return false;
        const HandleValue& v = value(i, !has(i, false));
        title = handles_[static_cast<std::size_t>(i)].def.name;
        body = v.info.help + (v.info.help.empty() ? "" : " ") + "Drag it, or press the number to type. " + valueRange(v.info, units_) + ".";
        anchor = gripRect(i).isEmpty() ? numberRect(i) : gripRect(i);
        return true;
    }
    int HandleSet::helpPart() const { return hot() + 1; }

    uint64_t HandleSet::drawKey() const
    {
        DrawKey k;
        k.mix(doc_.revision()).mix(units_.revision()).mix(hot()).mix(focus_).mix(keyed_).mix(static_cast<int>(mode_));
        k.mix(typing_).mix(typingY_).mix(edit_.text()).mix(edit_.line().caret).mix(edit_.line().allSelected);
        k.mix(said_).mix(saidOf_).mix(stopped_);
        for (const Handle& h : handles_)
            k.mix(h.placed && h.at.shown).mix(h.at.fixed).mix(h.at.lit).mix(h.at.grip).mix(h.at.number).mix(h.at.numberShown).mix(h.at.a).mix(h.at.b)
                .mix(h.at.fromA).mix(h.at.fromB).mix(h.at.wordsSide);
        return k.h;
    }
}
