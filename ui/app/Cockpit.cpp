// ui/app/Cockpit.cpp: see Cockpit.h.
#include "app/Cockpit.h"

#include "app/PeakWords.h"
#include "views/engine/EngineOf.h"

#include <funkgui/core/Ease.h>

#include <algorithm>
#include <cmath>

namespace tee::ui
{
    namespace
    {
        using look::Palette;
        constexpr double kPi = 3.14159265358979323846;

        funkgui::A11yItem a11yOf(uint32_t id, funkgui::A11yRole role, const funkgui::Rect& r, std::string title,
                                 std::string value)
        {
            funkgui::A11yItem it;
            it.id = id;
            it.role = role;
            it.bounds = r;
            it.title = std::move(title);
            it.value = std::move(value);
            it.readOnly = true;
            return it;
        }

        double finiteOr(double v, double fallback) { return std::isfinite(v) ? v : fallback; }
    }

    // ---- RpmBar -----------------------------------------------------------------------------------------------------
    RpmBar::RpmBar(uint32_t id, std::function<double()> rpm, std::function<double()> redline, std::function<bool()> limiter)
        : Widget(id), rpm_(std::move(rpm)), redline_(std::move(redline)), limiter_(std::move(limiter))
    {
        title_ = "Engine speed";
    }

    double RpmBar::scaleTop() const noexcept { return look::rpmScale(red_).top; }

    int RpmBar::lightsLit() const noexcept
    {
        if (!std::isfinite(target_))
            return 0;
        int n = 0;
        for (int i = 0; i < 5; ++i)
            n += target_ >= red_ - look::shiftLightBefore(red_, i) ? 1 : 0;
        return n;
    }

    void RpmBar::step(float dt)
    {
        target_ = rpm_ ? rpm_() : std::nan("");
        red_ = finiteOr(redline_ ? redline_() : std::nan(""), 7000.0);
        limiting_ = limiter_ && limiter_();
        lost_ = slip_ ? slip_() : std::nan("");
        // A little inertia, as a needle's (Look: motion eased, never stepped).
        shown_ = funkgui::ease::toward(shown_, static_cast<float>(finiteOr(target_, 0.0)), dt, 0.05f, 0.5f);
    }

    bool RpmBar::still() const { return shown_ == static_cast<float>(finiteOr(target_, 0.0)); }

    uint64_t RpmBar::drawKey() const
    {
        return DrawKey{}.mix(static_cast<float>(finiteOr(rpm_ ? rpm_() : 0.0, -1.0))).mix(limiter_ && limiter_() ? 1 : 0)
            .mix(static_cast<float>(finiteOr(slip_ ? slip_() : std::nan(""), 0.0))).h;
    }

    void RpmBar::draw(funkgui::Canvas& c, const funkgui::Theme& th, bool) const
    {
        const Palette p = Palette::of(th);
        const funkgui::Rect b = bounds_;
        const float digitsW = 92.0f, lightsH = 14.0f;
        const funkgui::Rect bar{ b.x, b.y + lightsH + 6.0f, std::max(40.0f, b.w - digitsW - 10.0f), 14.0f };
        const look::RpmScale sc = look::rpmScale(red_);
        const double top = sc.top;
        const auto xOf = [&](double rpm) { return bar.x + bar.w * static_cast<float>(std::clamp(rpm / top, 0.0, 1.0)); };
        // The track, the redline zone (red, hatched), the fill.
        c.rrect(bar.x, bar.y, bar.w, bar.h, 3.0f, p.over(p.faint, 0.9f));
        const float rx = xOf(red_);
        c.rrect(rx, bar.y, bar.right() - rx, bar.h, 0.0f, p.over(p.hotter, 0.35f));
        for (float hx = rx + 3.0f; hx < bar.right() - 2.0f; hx += 6.0f)
            c.segment(hx, bar.bottom() - 2.0f, std::min(hx + 4.0f, bar.right() - 1.0f), bar.y + 2.0f, 1.0f, p.over(p.hotter, 0.7f));
        const float fx = xOf(shown_);
        if (fx > bar.x + 0.5f)
            c.rrect(bar.x, bar.y + 3.0f, fx - bar.x, bar.h - 6.0f, 2.0f, shown_ >= red_ ? p.hotter : p.value);
        const bool slips = std::isfinite(heldRpm());
        if (slips)
        {
            // The revs the clutch loses, hatched: from where the gearbox would hold the engine to where it is. (On the
            // overrun the road's end is the higher one, and the hatching goes on past the needle.)
            const float hx = xOf(heldRpm()), x0 = std::min(hx, fx), x1 = std::max(hx, fx);
            c.rrect(x0, bar.y + 1.0f, x1 - x0, bar.h - 2.0f, 2.0f, p.panel);
            c.rrect(x0, bar.y + 1.0f, x1 - x0, bar.h - 2.0f, 2.0f, p.over(p.warning, 0.28f), 1.25f, p.warning);
            for (float x = x0 + 4.0f; x < x1 - 3.0f; x += 7.0f)
                c.segment(x, bar.bottom() - 3.0f, std::min(x + 5.0f, x1 - 1.0f), bar.y + 3.0f, 1.25f, p.warning);
            c.segment(hx, bar.y - 3.0f, hx, bar.bottom() + 3.0f, look::kNeedle, p.warning);
        }
        c.segment(fx, bar.y - 3.0f, fx, bar.bottom() + 3.0f, look::kNeedle, shown_ >= red_ ? p.hotter : p.selected);
        // Numerals every step (thousands, or hundreds under a 4000 rpm redline), ticks every half step.
        for (int k = 0; k * sc.step * 0.5 <= top + 1e-9; ++k)
        {
            const double rpm = k * sc.step * 0.5;
            const float x = xOf(rpm);
            const bool major = k % 2 == 0;
            const funkgui::Col ink = rpm >= red_ ? p.hotter : (major ? p.text : p.dim);
            c.segment(x, bar.bottom() + 1.0f, x, bar.bottom() + (major ? 6.0f : 3.5f), 1.0f, ink);
            if (major)
            {
                const std::string n = std::to_string(static_cast<int>(std::lround(rpm / sc.divisor)));
                c.text(n.c_str(), x, bar.bottom() + 7.0f, look::kUnit, ink, funkgui::Align::centre);
            }
        }
        // The shift lights, right-aligned over the bar's end: green, green, amber, amber, red.
        const int lit = lightsLit();
        const funkgui::Col inks[5] = { p.ok, p.ok, p.warning, p.warning, p.hotter };
        for (int i = 0; i < 5; ++i)
        {
            const float cx = bar.right() - 8.0f - static_cast<float>(4 - i) * 16.0f, cy = b.y + 6.0f;
            if (i < lit)
                c.disc(cx, cy, 5.0f, inks[i]);
            else
                c.disc(cx, cy, 5.0f, look::kClear, 1.25f, p.dim);
        }
        // The scale's unit, and while the clutch slips its words after it, in the longest form that stops short of the lights
        // (judged at five digits, so that they do not change with the number). A truck's bar in the smallest window has room
        // for one of the two: the words take the unit's place while the slip lasts, the digits still saying RPM.
        const auto wide = [&](const char* text) { return c.textWidth(text, look::kCaps); };
        const float lightsX = bar.right() - 8.0f - 4.0f * 16.0f - 12.0f, afterUnit = bar.x + wide(sc.unit) + 14.0f;
        const bool unitGoes = slips && afterUnit + wide("CLUTCH") > lightsX;
        float leftEnd = bar.x + wide(sc.unit);
        if (!unitGoes)
            c.text(sc.unit, bar.x, b.y, look::kCaps, p.label);
        if (slips)
        {
            const float x = unitGoes ? bar.x : afterUnit;
            const std::string said = x + wide("CLUTCH SLIPS 00000 RPM") <= lightsX ? "CLUTCH SLIPS " + look::num(std::fabs(lost_), "%.0f") + " RPM"
                                   : x + wide("CLUTCH SLIPS") <= lightsX           ? std::string("CLUTCH SLIPS")
                                                                                   : std::string("CLUTCH");
            c.text(said.c_str(), x, b.y, look::kCaps, p.warning);
            leftEnd = x + wide(said.c_str()) + 6.0f;
        }
        // LIMITER, or SHIFT, beside them; where the words on the left leave no room (a truck's bar in a small window), under the
        // digits in RPM's place: the scale still says rpm.
        const float wordX = bar.right() - 8.0f - 4.0f * 16.0f - 14.0f;
        const char* const word = limiting_ ? "LIMITER" : lit == 5 ? "SHIFT" : nullptr;
        const bool beside = word != nullptr
                         && wordX - c.textWidth(word, look::kCaps) >= leftEnd + 8.0f;
        if (beside)
            c.text(word, wordX, b.y, look::kCaps, limiting_ ? p.warning : p.hotter, funkgui::Align::right);
        // The digits.
        const std::string digits = look::num(target_, "%.0f");
        c.text(digits.c_str(), b.right(), b.y + 6.0f, look::kNumberL, std::isfinite(target_) ? p.value : p.dim, funkgui::Align::right);
        if (word != nullptr && !beside)
            c.text(word, b.right(), b.y + 34.0f, look::kCaps, limiting_ ? p.warning : p.hotter, funkgui::Align::right);
        else
            c.text("RPM", b.right(), b.y + 34.0f, look::kUnit, p.label, funkgui::Align::right);
    }

    void RpmBar::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        const std::string slip = std::isfinite(heldRpm()) ? ", the clutch slips " + look::num(std::fabs(lost_), "%.0f") + " rpm" : std::string();
        funkgui::A11yItem it = a11yOf(id_, funkgui::A11yRole::progressBar, bounds_, title_, look::num(target_) + " rpm" + slip);
        it.v = finiteOr(target_, 0.0);
        it.hi = scaleTop();
        out.push_back(std::move(it));
    }

    // ---- Readout ----------------------------------------------------------------------------------------------------
    Readout::Readout(uint32_t id, std::string label, std::function<std::string()> number, std::function<std::string()> unit,
                     funkgui::TextStyle style)
        : Widget(id), numberOf_(std::move(number)), unitOf_(std::move(unit)), style_(style)
    {
        title_ = std::move(label);
    }

    void Readout::step(float)
    {
        number_ = numberOf_ ? numberOf_() : std::string("-");
        unit_ = unitOf_ ? unitOf_() : std::string();
    }

    uint64_t Readout::drawKey() const
    {
        return DrawKey{}.mix(numberOf_ ? numberOf_() : std::string()).mix(unitOf_ ? unitOf_() : std::string()).h;
    }

    void Readout::draw(funkgui::Canvas& c, const funkgui::Theme& th, bool) const
    {
        const Palette p = Palette::of(th);
        const funkgui::Col ink = ink_ ? ink_(p) : look::kClear;
        look::readout(c, p, bounds_.x, bounds_.y, upper(title_), number_, unit_, style_, ink);
    }

    void Readout::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        out.push_back(a11yOf(id_, funkgui::A11yRole::staticText, bounds_, title_, number_ + (unit_.empty() ? "" : " " + unit_)));
    }

    // ---- The engine brake ---------------------------------------------------------------------------------------------
    EngineBrakeState engineBrakeState(const WorkspaceContext& ctx)
    {
        EngineBrakeState s;
        const auto field = [&](const char* path, double fallback) {
            const int f = ctx.doc.find(path);
            return f >= 0 ? ctx.doc.get(f) : fallback;
        };
        bool truck = false;
        if (const int f = ctx.doc.find("car.kind"); f >= 0 && ctx.doc.info(f).kind == FieldKind::choice)
        {
            const auto k = static_cast<std::size_t>(std::lround(ctx.doc.get(f)));
            truck = k < ctx.doc.info(f).choices.size() && ctx.doc.info(f).choices[k] == "Truck";
        }
        s.compression = field("ecu.engineBrake", 0.0) > 0.5;
        s.exhaust = field("ecu.exhaustBrake", 0.0) > 0.5;
        s.shown = truck || s.compression || s.exhaust;
        if (!s.shown)
            return s;
        s.armed = std::clamp(static_cast<int>(std::lround(field("ecu.brakeSwitch", 0.0))), 0, 3);
        const double braking = ctx.live.get("ecu.brakeCylinders");
        // (the engine that runs: engine.cylinders is a custom one's alone, and 8 in every other build)
        const double cylinders = std::max(1, engine::engineOf(ctx.doc).chambers);
        if (std::isfinite(braking) && braking > 0.5)
            s.stage = std::clamp(static_cast<int>(std::lround(3.0 * braking / cylinders)), 1, 3);
        const double flap = ctx.live.get("exhaust.flap"), back = ctx.live.get("ecu.backPressure");
        s.exhaustOn = std::isfinite(flap) ? flap > 0.05 || (std::isfinite(back) && back > 1000.0) : std::isfinite(back) && back > 1000.0;
        return s;
    }

    const char* engineBrakeStageWord(int stage)
    {
        static const char* const kWords[4] = { "OFF", "LOW", "MEDIUM", "HIGH" };
        return kWords[std::clamp(stage, 0, 3)];
    }

    float drawEngineBrake(funkgui::Canvas& c, const Palette& p, float x, float y, const EngineBrakeState& s, bool words)
    {
        const bool on = s.stage > 0;
        float w = look::lamp(c, p, x, y + 7.0f, "ENGINE BRAKE", on, p.ok) + 8.0f;
        for (int k = 0; k < 3; ++k)   // the stage as segments: one, two, three lit
        {
            const float sx = x + w + static_cast<float>(k) * 12.0f;
            if (k < s.stage)
                c.rrect(sx, y + 3.0f, 9.0f, 8.0f, 1.5f, p.ok);
            else
                c.rrect(sx, y + 3.0f, 9.0f, 8.0f, 1.5f, look::kClear, 1.0f, p.dim);
        }
        w += 36.0f;
        if (words)
        {
            // Acting: its stage; else the switch's setting, dim ("SET LOW"), so an armed brake that waits says so.
            const std::string word = on ? engineBrakeStageWord(s.stage) : s.armed > 0 ? std::string("SET ") + engineBrakeStageWord(s.armed) : "OFF";
            c.text(word.c_str(), x + w + 6.0f, y + 2.0f, look::kCaps, on ? p.value : p.dim);
            w += 6.0f + c.textWidth(word.c_str(), look::kCaps);
        }
        if (s.exhaust || !s.compression)
            w = std::max(w, look::lamp(c, p, x, y + 27.0f, "EXHAUST BRAKE", s.exhaustOn, p.ok));
        return w;
    }

    BrakeLamp::BrakeLamp(uint32_t id, const WorkspaceContext& ctx) : Widget(id), ctx_(ctx)
    {
        title_ = "Engine brake";
    }

    void BrakeLamp::step(float)
    {
        state_ = engineBrakeState(ctx_);
    }

    uint64_t BrakeLamp::drawKey() const
    {
        const EngineBrakeState s = engineBrakeState(ctx_);
        return DrawKey{}.mix(s.stage).mix(s.exhaustOn ? 1 : 0).mix(s.exhaust ? 1 : 0).mix(s.compression ? 1 : 0).h;
    }

    void BrakeLamp::draw(funkgui::Canvas& c, const funkgui::Theme& th, bool) const
    {
        drawEngineBrake(c, Palette::of(th), bounds_.x, bounds_.y + 2.0f, state_, false);
    }

    void BrakeLamp::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        std::string v = state_.stage > 0 ? std::string("on, ") + engineBrakeStageWord(state_.stage) : std::string("off");
        if (state_.exhaust || !state_.compression)
            v += state_.exhaustOn ? "; exhaust brake on" : "; exhaust brake off";
        out.push_back(a11yOf(id_, funkgui::A11yRole::staticText, bounds_, title_, v));
    }

    // ---- PedalBar ---------------------------------------------------------------------------------------------------
    PedalBar::PedalBar(uint32_t id, std::string name, std::function<float()> sent, std::function<void(bool, float)> onHold,
                       funkgui::Col (*ink)(const look::Palette&))
        : Widget(id), sent_(std::move(sent)), onHold_(std::move(onHold)), ink_(ink)
    {
        title_ = std::move(name);
    }

    funkgui::Rect PedalBar::track() const noexcept
    {
        return { bounds_.centreX() - 7.0f, bounds_.y + 14.0f, 14.0f, std::max(8.0f, bounds_.h - 30.0f) };
    }

    float PedalBar::at(float y) const noexcept
    {
        const funkgui::Rect t = track();
        return std::clamp(1.0f - (y - t.y) / t.h, 0.0f, 1.0f);
    }

    void PedalBar::step(float dt)
    {
        target_ = held_ ? hold_ : std::clamp(sent_ ? sent_() : 0.0f, 0.0f, 1.0f);
        shown_ = funkgui::ease::toward(shown_, target_, dt, 0.04f, 1e-3f);
    }

    void PedalBar::pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController&, funkgui::HostServices&)
    {
        held_ = true;
        hold_ = at(e.y);
        if (onHold_)
            onHold_(true, hold_);
    }

    void PedalBar::pointerDrag(const funkgui::PointerEvent& e, funkgui::GestureController&)
    {
        if (!held_)
            return;
        hold_ = at(e.y);
        if (onHold_)
            onHold_(true, hold_);
    }

    void PedalBar::pointerUp(const funkgui::PointerEvent&, funkgui::GestureController&)
    {
        if (!held_)
            return;
        held_ = false;
        if (onHold_)
            onHold_(false, 0.0f);
    }

    uint64_t PedalBar::drawKey() const { return DrawKey{}.mix(sent_ ? sent_() : 0.0f).mix(held_ ? hold_ : -1.0f).h; }

    void PedalBar::draw(funkgui::Canvas& c, const funkgui::Theme& th, bool) const
    {
        const Palette p = Palette::of(th);
        const funkgui::Rect t = track();
        const std::string pct = std::to_string(static_cast<int>(std::lround(shown_ * 100.0f)));
        c.text(pct.c_str(), t.centreX(), bounds_.y, look::kUnit, shown_ > 0.005f ? p.value : p.dim, funkgui::Align::centre);
        c.rrect(t.x, t.y, t.w, t.h, 3.0f, p.over(p.faint, 0.9f), held_ || hover_ > 0.5f ? 1.25f : 0.0f, p.selected);
        const float h = t.h * shown_;
        if (h > 0.5f)
            c.rrect(t.x + 2.0f, t.bottom() - h, t.w - 4.0f, h, 2.0f, ink_ != nullptr ? ink_(p) : p.value);
        c.text(upper(title_).c_str(), t.centreX(), t.bottom() + 4.0f, look::kCaps, held_ ? p.selected : p.label,
               funkgui::Align::centre);
    }

    void PedalBar::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        funkgui::A11yItem it = a11yOf(id_, funkgui::A11yRole::progressBar, bounds_, title_,
                                      std::to_string(static_cast<int>(std::lround(target_ * 100.0f))) + " %");
        it.v = target_;
        out.push_back(std::move(it));
    }

    // ---- DynoRibbon -------------------------------------------------------------------------------------------------
    DynoRibbon::DynoRibbon(uint32_t id, const DynoSource& dyno, const Units& units) : Widget(id), dyno_(dyno), units_(units)
    {
        title_ = "Dyno";
    }

    uint64_t DynoRibbon::drawKey() const
    {
        return DrawKey{}.mix(dyno_.revision()).mix(static_cast<float>(dyno_.progress())).mix(units_.revision()).h;
    }

    std::string DynoRibbon::peaksText() const
    {
        const DynoTrace& d = dyno_.predicted();
        if (d.empty())
            return dyno_.error().empty() ? "no curve yet" : dyno_.error();
        const DynoTrace::Peak t = d.peakTorque(), w = d.peakPower();
        const auto phrase = [&](Quantity q, double value, const std::vector<double>& v) {
            const std::vector<std::string> words = peakSpeedWords(d, v, units_, PeakStyle::plot);
            return peakPhrase(units_.format(q, value, 0), words.empty() ? std::string("@ -") : words.front());
        };
        return phrase(Quantity::torque, t.value, d.torque) + "   " + phrase(Quantity::power, w.value, d.power);
    }

    void DynoRibbon::draw(funkgui::Canvas& c, const funkgui::Theme& th, bool) const
    {
        const Palette p = Palette::of(th);
        const funkgui::Rect b = bounds_;
        const DynoTrace& now = dyno_.predicted();
        const DynoTrace& was = dyno_.before();
        // The peaks, over the plot: torque in the value's ink, power in the text's, each with its word.
        const DynoTrace::Peak tq = now.peakTorque(), pw = now.peakPower();
        const auto place = [&](const std::vector<double>& v) {
            const std::vector<std::string> words = peakSpeedWords(now, v, units_, PeakStyle::plot);
            return words.empty() ? std::string("@ -") : peakWordsWithin(words, b.w * 0.5f - 4.0f, [&c](const std::string& t) {
                return c.textWidth(t.c_str(), look::kUnit);
            });
        };
        look::readout(c, p, b.x, b.y, "TORQUE", units_.number(Quantity::torque, tq.value, 0), units_.unit(Quantity::torque).name,
                      look::kNumberM);
        c.text(place(now.torque).c_str(), b.x, b.y + 37.0f, look::kUnit, p.label);
        look::readout(c, p, b.x + b.w * 0.5f, b.y, "POWER", units_.number(Quantity::power, pw.value, 0), units_.unit(Quantity::power).name,
                      look::kNumberM, p.text);
        c.text(place(now.power).c_str(), b.x + b.w * 0.5f, b.y + 37.0f, look::kUnit, p.label);
        if (dyno_.busy())
        {
            const funkgui::Rect pr{ b.right() - 60.0f, b.y + 2.0f, 60.0f, 4.0f };
            look::level(c, p, pr, dyno_.progress(), p.selected);
            c.text("RUNNING", b.right(), b.y + 9.0f, look::kCaps, p.label, funkgui::Align::right);
        }
        // The plot: rpm across, torque on the left scale, power on the right.
        const funkgui::Rect a{ b.x + 30.0f, b.y + 56.0f, std::max(20.0f, b.w - 60.0f), std::max(20.0f, b.h - 74.0f) };
        if (now.empty() && was.empty())
        {
            c.text(fitText(c, peaksText(), look::kBody, a.w + 40.0f).c_str(), a.centreX(), a.centreY() - 6.0f, look::kBody, p.dim,
                   funkgui::Align::centre);
            return;
        }
        double x0 = 1e9, x1 = -1e9, t1 = 1.0, w1 = 1.0;
        for (const DynoTrace* d : { &now, &was })
            for (std::size_t i = 0; i < d->speed.size(); ++i)
            {
                x0 = std::min(x0, d->speed[i]);
                x1 = std::max(x1, d->speed[i]);
                t1 = std::max(t1, d->torque[i]);
                w1 = std::max(w1, d->power[i]);
            }
        t1 *= 1.1;
        w1 *= 1.1;
        if (!(x1 > x0))
            x1 = x0 + 1.0;
        c.rrect(a.x, a.y, a.w, a.h, 0.0f, look::kClear, 1.0f, p.grid);
        // Grid every 1000 rpm, with the thousands under it.
        for (double r = std::ceil(x0 * 30.0 / kPi / 1000.0) * 1000.0; r <= x1 * 30.0 / kPi + 1e-6; r += 1000.0)
        {
            const float x = a.x + a.w * static_cast<float>((r * kPi / 30.0 - x0) / (x1 - x0));
            c.hairlineV(c.snapX(x), a.y, a.h, p.grid);
            c.text(std::to_string(static_cast<int>(r / 1000.0)).c_str(), x, a.bottom() + 3.0f, look::kUnit, p.label, funkgui::Align::centre);
        }
        c.text("NM", a.x - 4.0f, a.y - 1.0f, look::kUnit, p.label, funkgui::Align::right);
        c.text("KW", a.right() + 4.0f, a.y - 1.0f, look::kUnit, p.label);
        c.text(units_.number(Quantity::torque, t1 / 1.1, 0).c_str(), a.x - 4.0f, a.y + 10.0f, look::kUnit, p.label, funkgui::Align::right);
        c.text(units_.number(Quantity::power, w1 / 1.1, 0).c_str(), a.right() + 4.0f, a.y + 10.0f, look::kUnit, p.label);
        std::vector<float> xs, ys;
        // Power also has a dot every fourth point: its shape, besides its ink and its scale's word.
        const auto trace = [&](const DynoTrace& d, const std::vector<double>& v, double top, funkgui::Col ink, float width,
                               bool dots) {
            xs.clear();
            ys.clear();
            // The limiter's points (the cut's torque, no measure) are not joined: a dim ring each, the line between the
            // others only.
            const auto flush = [&] {
                if (xs.size() >= 2)
                    c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), width, ink);
                xs.clear();
                ys.clear();
            };
            for (std::size_t i = 0; i < d.speed.size() && i < v.size(); ++i)
            {
                const float px = a.x + a.w * static_cast<float>((d.speed[i] - x0) / (x1 - x0));
                const float py = a.bottom() - a.h * static_cast<float>(std::clamp(v[i] / top, 0.0, 1.0));
                if (d.limitedAt(i))
                {
                    flush();
                    c.disc(px, py, 2.5f, look::kClear, 1.0f, p.dim);
                    continue;
                }
                xs.push_back(px);
                ys.push_back(py);
                if (dots && i % 4 == 0)   // power's dot every fourth point (by the curve's own count)
                    c.disc(px, py, 2.5f, ink);
            }
            flush();
        };
        const funkgui::Canvas::ClipScope clip(c, a.expanded(2.0f));
        if (!was.empty())
        {
            trace(was, was.torque, t1, p.over(p.value, look::kPlot.ghostAlpha), look::kPlot.ghost, false);
            trace(was, was.power, w1, p.over(p.text, look::kPlot.ghostAlpha), look::kPlot.ghost, true);
        }
        if (!now.empty())
        {
            trace(now, now.torque, t1, p.value, look::kPlot.trace, false);
            trace(now, now.power, w1, p.text, look::kPlot.trace, true);
            // Knock-limited points: an amber ring on the torque curve and a tick under the plot (shape and place, not
            // colour alone); the count in the title row (DynoRibbon::knockText).
            for (std::size_t i = 0; i < now.speed.size() && i < now.torque.size(); ++i)
                if (now.knockLimited(i))
                {
                    const float x = a.x + a.w * static_cast<float>((now.speed[i] - x0) / (x1 - x0));
                    const float y = a.bottom() - a.h * static_cast<float>(std::clamp(now.torque[i] / t1, 0.0, 1.0));
                    c.disc(x, y, 4.0f, look::kClear, 1.5f, p.warning);
                    c.segment(x, a.bottom() - 6.0f, x, a.bottom(), 2.0f, p.warning);
                }
            // Unsettled points (DynoTrace::unsettledAt): an open square on the torque curve, the shape its own sign; the
            // speeds in the plot's accessible text ("unsettled at 6500 rpm").
            for (std::size_t i = 0; i < now.speed.size() && i < now.torque.size(); ++i)
                if (now.unsettledAt(i))
                {
                    const float x = a.x + a.w * static_cast<float>((now.speed[i] - x0) / (x1 - x0));
                    const float y = a.bottom() - a.h * static_cast<float>(std::clamp(now.torque[i] / t1, 0.0, 1.0));
                    c.rrect(x - 4.0f, y - 4.0f, 8.0f, 8.0f, 0.0f, look::kClear, 1.5f, p.value);
                }
        }
    }

    std::string DynoRibbon::knockText(bool shortly) const
    {
        // "KNOCK-LIMITED 4500-7000 RPM, RETARD 1 TO 11 DEG", or empty.
        const DynoTrace& d = dyno_.predicted();
        double s0 = 1e18, s1 = -1.0, r0 = 1e18, r1 = -1e18;
        for (std::size_t i = 0; i < d.speed.size(); ++i)
            if (d.knockLimited(i))
            {
                s0 = std::min(s0, d.speed[i]);
                s1 = std::max(s1, d.speed[i]);
                r0 = std::min(r0, i < d.retardMin.size() ? d.retardMin[i] : 0.0);
                r1 = std::max(r1, i < d.retardMax.size() ? d.retardMax[i] : 0.0);
            }
        if (s1 < 0.0)
            return {};
        const auto rpm = [](double s) { return std::to_string(static_cast<int>(std::lround(s * 30.0 / kPi))); };
        const auto deg = [](double v) { return std::to_string(static_cast<int>(std::lround(v))); };
        if (shortly)
            return "KNOCK-LIMITED, RETARD " + deg(r0) + "-" + deg(r1) + " DEG";
        return "KNOCK-LIMITED " + rpm(s0) + (s1 > s0 ? "-" + rpm(s1) : std::string()) + " RPM, RETARD " + deg(r0) + " TO " + deg(r1) + " DEG";
    }

    void DynoRibbon::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        const std::string k = knockText();
        std::string unsettled;
        const DynoTrace& d = dyno_.predicted();
        for (std::size_t i = 0; i < d.speed.size(); ++i)
            if (d.unsettledAt(i))
                unsettled += "; unsettled at " + std::to_string(static_cast<int>(std::lround(d.speed[i] * 30.0 / kPi))) + " rpm";
        out.push_back(a11yOf(id_, funkgui::A11yRole::image, bounds_, "Predicted torque and power",
                             peaksText() + (k.empty() ? std::string() : "; " + k) + unsettled));
    }
}
