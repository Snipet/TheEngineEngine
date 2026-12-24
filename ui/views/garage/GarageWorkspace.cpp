// ui/views/garage/GarageWorkspace.cpp: see GarageWorkspace.h.
#include "views/garage/GarageWorkspace.h"

#include "app/PeakWords.h"
#include "views/garage/DemoLibrary.h"
#include "views/garage/ServicesLibrary.h"
#include "views/scope/Layout.h"

#include "kit/gui/Style.h"                // FG5: the notes in the prose face (style::prose, prose::proseText)

#include <funkgui/widgets/Scroll.h>

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <limits>

namespace tee::ui
{
    namespace
    {
        using funkgui::Canvas;
        using funkgui::Col;
        using funkgui::Rect;
        using garage::BuildSummary;
        using garage::Part;

        constexpr double kPi = 3.14159265358979323846;
        constexpr double kRpmPerRad = 30.0 / kPi;
        constexpr float kGap = 10.0f, kBarH = 44.0f, kCardW = 232.0f, kCardH = 164.0f, kButtonH = 26.0f;
        // The wheel as everything scrolls (funkgui::scroll::wheelPx: the delta in JUCE's units, a trackpad's point a
        // px, a notch three rows): a notch 48 px of the cards, 40 of the differences.
        constexpr float kCardsWheelRow = 16.0f, kDiffWheelRow = 40.0f / 3.0f;
        constexpr uint32_t kFoundA11y = 0x00F80000u;  // what was found as the build was loaded, a line each
        constexpr uint32_t kMessageA11y = 0x00F7FFFFu;
        constexpr uint32_t kCardA11y = 0x00F00000u;   // the cards' accessibility ids (below the Board's items')
        constexpr funkgui::TextStyle kName{ 14.0f, 0.2f, 0.0f, false };


        // Text cut to a width, with "..." when cut.
        std::string fit(Canvas& c, const std::string& s, const funkgui::TextStyle& st, float w)
        {
            if (c.textWidth(s.c_str(), st) <= w)
                return s;
            std::string t = s;
            while (!t.empty() && c.textWidth((t + "...").c_str(), st) > w)
                t.pop_back();
            while (!t.empty() && t.back() == ' ')
                t.pop_back();
            return t + "...";
        }

        // Words wrapped to a width, at most `maxLines` (the last cut with "...").
        std::vector<std::string> wrap(Canvas& c, const std::string& text, const funkgui::TextStyle& st, float w, int maxLines)
        {
            std::vector<std::string> lines;
            std::string line;
            std::size_t at = 0;
            while (at < text.size())
            {
                std::size_t sp = text.find(' ', at);
                if (sp == std::string::npos)
                    sp = text.size();
                const std::string word = text.substr(at, sp - at);
                const std::string tried = line.empty() ? word : line + " " + word;
                if (!line.empty() && c.textWidth(tried.c_str(), st) > w)
                {
                    lines.push_back(line);
                    line = word;
                }
                else
                    line = tried;
                at = sp + 1;
            }
            if (!line.empty())
                lines.push_back(line);
            if (static_cast<int>(lines.size()) > maxLines && maxLines > 0)
            {
                lines.resize(static_cast<std::size_t>(maxLines));
                lines.back() = fit(c, lines.back() + " ...", st, w);
                if (lines.back().size() < 3 || lines.back().compare(lines.back().size() - 3, 3, "...") != 0)
                    lines.back() += "...";
            }
            return lines;
        }

        double peakPower(const BuildSummary& b) { return b.curve.peakPower().value; }
    }

    GarageWorkspace::GarageWorkspace(WorkspaceContext& c, garage::Library* library) : Workspace(c), lib_(library)
    {
        if (lib_ == nullptr)
            lib_ = ctx_.library;   // the application's (the shell's, over its files)
        if (lib_ == nullptr)
        {
            // The frame's own services when they list builds (the application today); else made-up builds.
            if (garage::ServicesLibrary::usable(ctx_))
                own_ = std::make_unique<garage::ServicesLibrary>(ctx_);
            else
            {
                own_ = std::make_unique<garage::DemoLibrary>(ctx_.doc);
                demo_ = true;
            }
            lib_ = own_.get();
        }
        search_ = &make<TextField>("Search", [this] { return query_; },
                                   [this](const std::string& s) { setSearch(s); return true; }, 40);
        const char* const* sorts = garage::kSortWords;
        for (int i = 0; i < 4; ++i)
        {
            sorts_[static_cast<std::size_t>(i)] = &make<Button>(sorts[i], [this, i] { setSort(static_cast<Sort>(i)); });
            sorts_[static_cast<std::size_t>(i)]->setLit([this, i] { return sort_ == static_cast<Sort>(i); });
        }
        const char* const* filters = garage::kFilterWords;
        for (int i = 0; i < 5; ++i)
        {
            filters_[static_cast<std::size_t>(i)] = &make<Button>(filters[i], [this, i] { setFilter(static_cast<Filter>(i)); });
            filters_[static_cast<std::size_t>(i)]->setLit([this, i] { return filter_ == static_cast<Filter>(i); });
        }
        back_ = &make<Button>("BACK TO BUILDS", [this] { compareWith({}); });

        std::string error;
        loadWhole_ = &make<Button>("LOAD BUILD", [this] { loadChosen(); });
        loadEngine_ = &make<Button>("ITS ENGINE", [this] {
            std::string e;
            act("Put its engine in this car:", lib_->load(chosen_, Part::engine, e), e);
        });
        loadCar_ = &make<Button>("ITS CAR", [this] {
            std::string e;
            act("Put this engine in its car:", lib_->load(chosen_, Part::car, e), e);
        });
        loadTune_ = &make<Button>("ITS TUNE", [this] {
            std::string e;
            act("Tried its tune on this engine:", lib_->load(chosen_, Part::tune, e), e);
        });
        compare_ = &make<Button>("COMPARE", [this] { compareWith(chosen_); });
        duplicate_ = &make<Button>("DUPLICATE", [this] {
            std::string e, id;
            const bool ok = lib_->duplicate(chosen_, id, e);
            act("Duplicated", ok, e);
            if (ok)
                choose(id);
        });
        delete_ = &make<Button>("DELETE", [this] {
            if (armed_ != chosen_)
            {
                armed_ = chosen_;   // the first press asks; the second deletes
                relayout();
                return;
            }
            std::string e;
            const std::string name = find(chosen_) != nullptr ? find(chosen_)->name : std::string();
            const bool ok = lib_->remove(chosen_, e);
            armed_.clear();
            act(("Deleted " + name).c_str(), ok, e);
            if (ok)
                chosen_.clear();
            relayout();
        });
        keep_ = &make<Button>("KEEP IT", [this] {
            armed_.clear();
            relayout();
        });
        save_ = &make<Button>("SAVE", [this] {
            if (!saveAsked_.ask(ctx_, *lib_, {}))
                saveNow({});
        });
        revert_ = &make<Button>("REVERT", [this] {
            std::string e;
            act("Reverted to the saved", lib_->revert(e), e);
        });
        saveAs_ = &make<TextField>("Save as", [] { return std::string(); },
                                   [this](const std::string& name) {
                                       return saveAsked_.ask(ctx_, *lib_, name) || saveNow(name);
                                   },
                                   40);
        notes_ = &make<TextField>("Notes", [this] { return lib_->notes(); },
                                  [this](const std::string& text) {
                                      lib_->setNotes(text);
                                      return true;
                                  },
                                  400);
        (void) error;

        curves_ = &make<ScopePlot>("Torque and power");
        using Style = ScopePlot::Style;
        using Ink = ScopePlot::Ink;
        curves_->setTraces({ { "TQ", Style{ Ink::value, false, false, 2.5f } },
                             { "PWR", Style{ Ink::value, false, false, 1.25f } },
                             { "TQ", Style{ Ink::selected, true, false, 2.5f } },
                             { "PWR", Style{ Ink::selected, true, false, 1.25f } } });
        curves_->xAxis().label = "rpm";
        curves_->xAxis().format = [](double v) { return look::num(v); };
        curves_->setOverlay({}, [this](Canvas& cv, const look::Palette& p, const ScopePlot& pl) {
            if (pl.cursorOn())
                return;
            // The legend, under the title: which line is which, in words as well as ink and dash.
            const BuildSummary* a = currentBuild();
            const BuildSummary* b = find(compareId_);
            const Rect area = pl.plotArea();
            float x = area.x + 8.0f;
            const float y = area.y + 8.0f;
            const std::string an = a != nullptr ? a->name : std::string("this build");
            const std::string bn = b != nullptr ? b->name : std::string("-");
            cv.rrect(area.x + 2.0f, area.y + 2.0f, std::min(area.w - 4.0f, 520.0f), 40.0f, 4.0f, p.panel);
            x += legendEntry(cv, p, x, y, an + " TORQUE", p.value, 2.5f, false);
            legendEntry(cv, p, x, y, "POWER", p.value, 1.25f, false);
            x = area.x + 8.0f;
            x += legendEntry(cv, p, x, y + 16.0f, bn + " TORQUE", p.selected, 2.5f, true);
            legendEntry(cv, p, x, y + 16.0f, "POWER", p.selected, 1.25f, true);
        });
        chosen_ = currentBuild() != nullptr ? currentBuild()->id : std::string();
        refilter();
        // Hover help (the owner's ask, 25 Nov): what each control does.
        search_->setHelp("Show only the builds whose name, description or notes hold this text, as it is typed");
        for (int i = 0; i < 4; ++i)
            sorts_[static_cast<std::size_t>(i)]->setHelp(garage::kSortHelp[i]);
        for (int i = 0; i < 5; ++i)
            filters_[static_cast<std::size_t>(i)]->setHelp(garage::kFilterHelp[i]);
        back_->setHelp("Leave the comparison and go back to the list of builds");
        loadWhole_->setHelp("Load the chosen build: its engine, car and tune replace this one's; one step of undo");
        loadEngine_->setHelp("Put the chosen build's engine in this car, keeping this car and its tune");
        loadCar_->setHelp("Put this engine in the chosen build's car, keeping this engine and its tune");
        loadTune_->setHelp("Try the chosen build's tune on this engine, keeping this engine and car");
        compare_->setHelp("Compare the chosen build with this one: both curves overlaid, the differing fields listed");
        duplicate_->setHelp("Make a copy of the chosen build among your own, to change without touching the original");
        delete_->setHelp("Delete the chosen build from your own; asks once more before it is gone");
        keep_->setHelp("Do not delete it after all");
        save_->setHelp("Save this build over its file");
        revert_->setHelp("Drop the changes since this build was last saved");
        saveAs_->setHelp("Type a name and press Enter to save this build as a new file of your own");
        notes_->setHelp("Your notes on this build, kept with it when it is saved");
        curves_->setHelp("Torque and power against engine speed: this build's solid, the compared build's dashed");
    }

    GarageWorkspace::~GarageWorkspace() = default;

    std::unique_ptr<Workspace> makeGarageWorkspace(WorkspaceContext& c) { return std::make_unique<GarageWorkspace>(c); }

    // ---- state ------------------------------------------------------------------------------------------------------
    const BuildSummary* GarageWorkspace::find(const std::string& id) const
    {
        for (const BuildSummary& b : lib_->builds())
            if (b.id == id)
                return &b;
        return nullptr;
    }

    const BuildSummary* GarageWorkspace::currentBuild() const
    {
        for (const BuildSummary& b : lib_->builds())
            if (b.current)
                return &b;
        return nullptr;
    }

    void GarageWorkspace::choose(const std::string& id)
    {
        if (id != chosen_)
        {
            chosen_ = id;
            armed_.clear();
            message_.clear();
            if (lib_ != nullptr)
                lib_->prefer(id);   // its curve first
            relayout();
        }
    }

    void GarageWorkspace::setSearch(const std::string& text)
    {
        query_ = text;
        scroll_ = 0.0f;
        refilter();
    }

    void GarageWorkspace::setSort(Sort s)
    {
        sort_ = s;
        refilter();
    }

    void GarageWorkspace::setFilter(Filter f)
    {
        filter_ = f;
        scroll_ = 0.0f;
        refilter();
    }

    void GarageWorkspace::compareWith(const std::string& id)
    {
        comparing_ = !id.empty() && find(id) != nullptr;
        compareId_ = comparing_ ? id : std::string();
        diffScroll_ = 0.0f;
        refreshCompare();
        relayout();
    }

    void GarageWorkspace::loadChosen()
    {
        const BuildSummary* b = find(chosen_);
        const Part part = b != nullptr ? b->part : Part::whole;
        if (part == Part::whole && lib_->unsaved() && ctx_.ask)
        {
            loadAsked_.ask(ctx_, *lib_, chosen_, b != nullptr ? b->name : chosen_);   // (one question at a time)
            return;
        }
        loadNow(chosen_, part);
    }

    void GarageWorkspace::takeLoadAnswer()
    {
        // LOAD loads the build it was asked of, in place of the build as it was then; anything else keeps this one
        const garage::LoadQuestion::Answer answer = loadAsked_.take();
        if (answer == garage::LoadQuestion::Answer::none)
            return;
        if (answer == garage::LoadQuestion::Answer::load)
        {
            chosen_ = loadAsked_.id();
            loadNow(chosen_, Part::whole);
            return;
        }
        message_ = garage::LoadQuestion::words(answer);
        messageBad_ = false;
        relayout();
    }

    bool GarageWorkspace::saveNow(const std::string& name)
    {
        std::string e;
        const bool ok = name.empty() ? lib_->save(e) : lib_->saveAs(name, e);
        act(name.empty() ? "Saved" : "Saved as", ok, e);
        if (ok && !name.empty() && currentBuild() != nullptr)
            choose(currentBuild()->id);
        return ok;
    }

    void GarageWorkspace::takeSaveAnswer()
    {
        const garage::SaveQuestion::Answer answer = saveAsked_.take();
        if (answer == garage::SaveQuestion::Answer::none)
            return;
        if (answer == garage::SaveQuestion::Answer::save)
        {
            saveNow(saveAsked_.name());
            return;
        }
        message_ = garage::SaveQuestion::words(answer);
        messageBad_ = false;
        relayout();
    }

    void GarageWorkspace::shownChanged(bool shown)
    {
        if (shown)
            return;
        // GARAGE takes its answers on its own frames, and it has no more: one given already is done now, not when a
        // person next comes back; one still to come is asked for nothing
        takeLoadAnswer();
        loadAsked_.forget();
        takeSaveAnswer();
        saveAsked_.forget();
    }

    void GarageWorkspace::loadNow(const std::string& id, Part part)
    {
        std::string e;
        const bool ok = lib_->load(id, part, e);
        act(garage::loadWords(part), ok, e);
    }

    void GarageWorkspace::act(const char* what, bool ok, const std::string& error)
    {
        const BuildSummary* b = find(chosen_);
        if (ok)
            message_ = std::string(what) + (b != nullptr ? " " + b->name : std::string());
        else
            message_ = error.empty() ? std::string("That did not work.") : error;
        messageBad_ = !ok;
        refilter();
        relayout();
    }

    void GarageWorkspace::refilter()
    {
        libSeen_ = lib_->revision();
        shown_ = garage::listing(lib_->builds(), ctx_.doc, query_, filter_, sort_);
        if (find(chosen_) == nullptr)
            chosen_ = currentBuild() != nullptr ? currentBuild()->id : std::string();
        if (comparing_)
            refreshCompare();
        scroll_ = std::clamp(scroll_, 0.0f, std::max(0.0f, contentHeight() - grid_.h));
        ++revision_;
    }

    void GarageWorkspace::refreshCompare()
    {
        diffs_.clear();
        const BuildSummary* a = currentBuild();
        const BuildSummary* b = find(compareId_);
        for (auto& s : curves_->series())
        {
            s.x.clear();
            s.y.clear();
        }
        if (a == nullptr || b == nullptr)
            return;
        diffs_ = garage::differences(*a, *b, ctx_.doc, ctx_.units);
        // The curves in the user's units: torque and power on one axis, each its own number (N m and kW read alike).
        const Units& u = ctx_.units;
        double top = 1.0, rpm1 = 1000.0;
        const BuildSummary* both[2] = { a, b };
        for (int k = 0; k < 2; ++k)
        {
            const DynoTrace& t = both[k]->curve;
            PlotSeries& tq = curves_->series()[static_cast<std::size_t>(k * 2)];
            PlotSeries& pw = curves_->series()[static_cast<std::size_t>(k * 2 + 1)];
            for (std::size_t i = 0; i < t.speed.size(); ++i)
            {
                const double rpm = t.speed[i] * kRpmPerRad;
                const double q = u.toUser(Quantity::torque, t.torque[i]), w = u.toUser(Quantity::power, t.power[i]);
                tq.x.push_back(rpm);
                tq.y.push_back(q);
                pw.x.push_back(rpm);
                pw.y.push_back(w);
                top = std::max({ top, q, w });
                rpm1 = std::max(rpm1, rpm);
            }
        }
        curves_->yAxis().label = std::string(u.unit(Quantity::torque).name) + " / " + u.unit(Quantity::power).name;
        const double step = top > 500.0 ? 100.0 : 50.0;
        curves_->setAxes(0.0, std::ceil(rpm1 / 1000.0) * 1000.0, false, 0.0, std::ceil(top * 1.2 / step) * step, false);
        curves_->setNote(curves_->hasData() ? "" : "no curves for these yet");
        curves_->touched();
    }

    // ---- time -------------------------------------------------------------------------------------------------------
    void GarageWorkspace::step(float dt)
    {
        // shown: the library may make curves, the cards in view after the chosen one (step runs only while shown)
        if (lib_ != nullptr)
        {
            std::vector<std::string> inView;
            for (int k = 0; k < static_cast<int>(shown_.size()); ++k)
            {
                const Rect r = cardRect(k);
                if (!r.isEmpty() && r.bottom() > grid_.y && r.y < grid_.bottom())
                    inView.push_back(lib_->builds()[static_cast<std::size_t>(shown_[static_cast<std::size_t>(k)])].id);
            }
            lib_->wanted(inView);
        }
        takeLoadAnswer();
        takeSaveAnswer();
        if (ctx_.services != nullptr && ctx_.services->loads && ctx_.services->loads() != foundLoads_)
        {
            foundLoads_ = ctx_.services->loads();
            foundScroll_ = 0.0f;
            ++revision_;
        }
        // The application's library, once the frame has been given it (AppFrame::setLibrary comes after the
        // workspaces are made): it takes the place of our own from then on. The frame ticks it.
        if (ctx_.library != nullptr && lib_ != ctx_.library)
        {
            lib_ = ctx_.library;
            own_.reset();
            demo_ = false;
            chosen_.clear();
            compareId_.clear();
            comparing_ = false;
            libSeen_ = ~lib_->revision();
        }
        if (own_ != nullptr)
            own_->tick(dt);
        if (lib_->revision() != libSeen_)
        {
            refilter();
            relayout();
        }
        // Live search: the field's text as it is typed.
        if (search_->editing() && search_->buffer() != query_)
        {
            query_ = search_->buffer();
            scroll_ = 0.0f;
            refilter();
        }
        // The scroll eases to where it was asked.
        if (scrollShown_ != scroll_)
        {
            scrollShown_ += (scroll_ - scrollShown_) * std::min(1.0f, dt * 16.0f);
            if (std::fabs(scroll_ - scrollShown_) < 0.5f)
                scrollShown_ = scroll_;
            ++revision_;
        }
    }

    bool GarageWorkspace::moving() const { return scrollShown_ != scroll_ || wantsFullRate(); }

    std::uint64_t GarageWorkspace::drawKey() const
    {
        return DrawKey{}
            .mix(revision_)
            .mix(lib_->revision())
            .mix(ctx_.doc.revision())
            .mix(ctx_.units.revision())
            .mix(scrollShown_)
            .mix(chosen_)
            .mix(message_)
            .h;
    }

    // ---- layout -----------------------------------------------------------------------------------------------------
    int GarageWorkspace::columns() const noexcept
    {
        return std::max(1, static_cast<int>((grid_.w + kGap) / (kCardW + kGap)));
    }

    float GarageWorkspace::contentHeight() const noexcept
    {
        const int cols = columns();
        const int rows = (static_cast<int>(shown_.size()) + cols - 1) / cols;
        return rows * (kCardH + kGap) - kGap;
    }

    Rect GarageWorkspace::cardRect(int k) const noexcept
    {
        if (comparing_ || k < 0 || k >= static_cast<int>(shown_.size()))
            return {};
        const int cols = columns();
        const float w = (grid_.w - (cols - 1) * kGap) / cols;
        const int row = k / cols, col = k % cols;
        return { grid_.x + col * (w + kGap), grid_.y + row * (kCardH + kGap) - scrollShown_, w, kCardH };
    }

    void GarageWorkspace::relayout()
    {
        if (!stage_.isEmpty())
            layout(stage_);
        bump();
        ++revision_;
    }

    void GarageWorkspace::layout(const Rect& s)
    {
        // The bar: search, sort, show (the cards), each a group kept whole, on as many lines as the width needs;
        // or the way back (compare).
        const float right = s.right() - kGap - look::kPad;
        const float x0 = s.x + kGap + look::kPad;
        const auto groupWidth = [&](auto& buttons, float lead) {
            float w = lead;
            for (Button* bt : buttons)
                w += garage::wordsWidth(bt->title()) + 4.0f;
            return w;
        };
        const float searchW = std::min(230.0f, s.w - 2 * kGap - 2 * look::kPad);
        const float wSort = groupWidth(sorts_, 40.0f), wShow = groupWidth(filters_, 42.0f);
        float x = x0, line = 0.0f;
        const auto place = [&](float w) {
            if (x > x0 && x + w > right)
            {
                x = x0;
                line += 1.0f;
            }
            const float at = x;
            x += w + 18.0f;
            return at;
        };
        const float sx = place(searchW), sl = line;
        const float ox = place(wSort), ol = line;
        const float fx = place(wShow), fl = line;
        const float lines = comparing_ ? 1.0f : line + 1.0f;
        bar_ = { s.x + kGap, s.y + kGap, s.w - 2 * kGap, kBarH + (lines - 1.0f) * (kButtonH + 8.0f) };
        const float by = bar_.y + (kBarH - kButtonH) * 0.5f, step = kButtonH + 8.0f;
        search_->setPlace({ sx, by + sl * step, searchW, kButtonH }, !comparing_);
        x = ox + 40.0f;                // "SORT" is drawn before them
        for (Button* bt : sorts_)
        {
            const float w = garage::wordsWidth(bt->title());
            bt->setPlace({ x, by + ol * step, w, kButtonH }, !comparing_);
            x += w + 4.0f;
        }
        x = fx + 42.0f;                // "SHOW"
        for (Button* bt : filters_)
        {
            const float w = garage::wordsWidth(bt->title());
            bt->setPlace({ x, by + fl * step, w, kButtonH }, !comparing_);
            x += w + 4.0f;
        }
        back_->setPlace({ bar_.x + look::kPad, by, garage::wordsWidth(back_->title()), kButtonH }, comparing_);

        const float top = bar_.bottom() + kGap;
        const float dw = comparing_ ? 0.0f : std::clamp(s.w * 0.28f, 280.0f, 360.0f);
        detail_ = comparing_ ? Rect{} : Rect{ s.right() - kGap - dw, top, dw, s.bottom() - kGap - top };
        grid_ = { s.x + kGap, top, s.w - 2 * kGap - (comparing_ ? 0.0f : dw + kGap), s.bottom() - kGap - top };
        if (comparing_)
        {
            const float pw = std::floor(grid_.w * 0.56f);
            curves_->setPlace({ grid_.x + 10.0f, grid_.y + 10.0f, pw - 20.0f, grid_.h - 18.0f }, true);
            diffRect_ = { grid_.x + pw + kGap, grid_.y, grid_.w - pw - kGap, grid_.h };
        }
        else
        {
            curves_->setPlace({}, false);
            diffRect_ = {};
        }

        // The card's column: its actions from the bottom up.
        const BuildSummary* b = find(chosen_);
        const bool current = b != nullptr && b->current;
        const bool whole = b != nullptr && b->part == Part::whole;
        const float ix = detail_.x + look::kPad, iw = detail_.w - 2 * look::kPad;
        const float half = (iw - 6.0f) * 0.5f, third = (iw - 12.0f) / 3.0f;
        float y = detail_.bottom() - look::kPad - kButtonH;
        const auto row = [&](float h = kButtonH) {
            const float at = y;
            y -= h + 6.0f;
            return at;
        };
        const bool shown = !comparing_ && b != nullptr;
        for (Button* w : { loadWhole_, loadEngine_, loadCar_, loadTune_, compare_, duplicate_, delete_, keep_, save_, revert_ })
            w->setPlace({}, false);
        saveAs_->setPlace({}, false);
        notes_->setPlace({}, false);
        if (shown)
        {
            // Delete (yours, not the current), with its confirmation.
            if (b->user && !current)
            {
                const float ry = row();
                if (armed_ == chosen_)
                {
                    delete_->setTitle("CONFIRM DELETE");
                    delete_->setHelp("Delete the chosen build for good");
                    delete_->setPlace({ ix, ry, half, kButtonH }, true);
                    keep_->setPlace({ ix + half + 6.0f, ry, half, kButtonH }, true);
                }
                else
                {
                    delete_->setTitle("DELETE");
                    delete_->setHelp("Delete the chosen build from your own; asks once more before it is gone");
                    delete_->setPlace({ ix, ry, iw, kButtonH }, true);
                }
            }
            if (current)
            {
                const float ry = row();
                duplicate_->setPlace({ ix, ry, iw, kButtonH }, true);
                notes_->setPlace({ ix, row(), iw, kButtonH }, true);
                saveAs_->setPlace({ ix, row(), iw, kButtonH }, true);
                const float sy = row();
                save_->setPlace({ ix, sy, half, kButtonH }, b->user);
                revert_->setPlace({ ix + (b->user ? half + 6.0f : 0.0f), sy, b->user ? half : iw, kButtonH }, true);
            }
            else
            {
                const float ry = row();
                compare_->setPlace({ ix, ry, half, kButtonH }, true);
                duplicate_->setPlace({ ix + half + 6.0f, ry, half, kButtonH }, true);
                if (whole)
                {
                    const float py = row();
                    loadEngine_->setPlace({ ix, py, third, kButtonH }, true);
                    loadCar_->setPlace({ ix + third + 6.0f, py, third, kButtonH }, true);
                    loadTune_->setPlace({ ix + 2 * (third + 6.0f), py, third, kButtonH }, true);
                }
                loadWhole_->setTitle(garage::loadButtonWords(b->part));
                loadWhole_->setHelp(garage::loadButtonHelp(b->part));
                loadWhole_->setPlace({ ix, row(), iw, kButtonH }, true);
            }
        }
        actions_ = { detail_.x, y + kButtonH + 6.0f, detail_.w, detail_.bottom() - (y + kButtonH + 6.0f) };
    }

    // ---- input ------------------------------------------------------------------------------------------------------
    void GarageWorkspace::pointerDown(const funkgui::PointerEvent& e)
    {
        if (!comparing_ && grid_.contains({ e.x, e.y }))
        {
            for (int k = 0; k < static_cast<int>(shown_.size()); ++k)
            {
                const Rect r = cardRect(k);
                if (r.contains({ e.x, e.y }) && e.y >= grid_.y && e.y <= grid_.bottom())
                {
                    choose(lib_->builds()[static_cast<std::size_t>(shown_[static_cast<std::size_t>(k)])].id);
                    return;
                }
            }
            return;
        }
        Board::pointerDown(e);
    }

    bool GarageWorkspace::wheel(const funkgui::WheelEvent& e)
    {
        if (!comparing_ && grid_.contains({ e.x, e.y }))
        {
            const float most = std::max(0.0f, contentHeight() - grid_.h);
            scroll_ = std::clamp(scroll_ - funkgui::scroll::wheelPx(e.dy, e.smooth, kCardsWheelRow), 0.0f, most);
            ++revision_;
            return true;
        }
        if (!comparing_ && foundRect_.contains({ e.x, e.y }))
        {
            foundScroll_ = std::clamp(foundScroll_ - funkgui::scroll::wheelPx(e.dy, e.smooth, kDiffWheelRow), 0.0f,
                                      std::max(0.0f, foundHeight_ - foundRect_.h));
            ++revision_;
            return true;
        }
        if (comparing_ && diffRect_.contains({ e.x, e.y }))
        {
            diffScroll_ = std::max(0.0f, diffScroll_ - funkgui::scroll::wheelPx(e.dy, e.smooth, kDiffWheelRow));
            ++revision_;
            return true;
        }
        return Board::wheel(e);
    }

    void GarageWorkspace::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        Board::accessibility(out);
        // Each card: a button whose words are the build's name, part and sentence.
        for (int k = 0; k < static_cast<int>(shown_.size()); ++k)
        {
            const BuildSummary& b = lib_->builds()[static_cast<std::size_t>(shown_[static_cast<std::size_t>(k)])];
            funkgui::A11yItem it;
            it.id = kCardA11y + static_cast<uint32_t>(k);
            it.role = funkgui::A11yRole::listItem;
            it.bounds = cardRect(k);
            it.title = b.name;
            it.description = std::string(garage::partWord(b.part)) + ". " + garage::sentence(b, ctx_.doc)
                           + (b.current ? ". The current build" : "");
            if (const std::string source = garage::curveSource(b, b.current && lib_->unsaved()); !source.empty())
                it.description += ". Its power: " + source
                                  + (garage::peakAtTop(b.curve) ? ", its peak at the top of the range" : "");
            it.checkable = true;
            it.checked = b.id == chosen_;
            it.visible = !it.bounds.isEmpty() && it.bounds.bottom() > grid_.y && it.bounds.y < grid_.bottom();
            out.push_back(std::move(it));
        }
        if (comparing_)
            return;
        const auto say = [&out](uint32_t id, const std::string& words, const Rect& r) {
            funkgui::A11yItem it;
            it.id = id;
            it.role = funkgui::A11yRole::staticText;
            it.bounds = r;
            it.title = words;
            it.readOnly = true;
            out.push_back(std::move(it));
        };
        // What was found as the build was loaded, all of it, whatever of it is scrolled into view; then what the last
        // action did
        if (const std::vector<std::string> found = lib_->loadNotes(); !found.empty())
        {
            say(kFoundA11y, garage::loadNotesHead(find(chosen_)), foundRect_);
            for (std::size_t i = 0; i < found.size(); ++i)
                say(kFoundA11y + 1 + static_cast<uint32_t>(i), found[i], foundRect_);
        }
        if (!message_.empty())
            say(kMessageA11y, message_, { detail_.x + look::kPad, actions_.y - 22.0f, detail_.w - 2.0f * look::kPad, 16.0f });
    }

    // ---- drawing ----------------------------------------------------------------------------------------------------
    GarageWorkspace::CardFoot GarageWorkspace::cardFoot(const Rect& r)
    {
        // The source line's box (kUnit: 10 px on a 1.4 line, 14 px) ends 3 px over the curve's box, which the curve
        // never leaves (its points are clamped into it): no curve reaches the words, at any density (U5's lines).
        const float x = r.x + look::kPad, w = r.w - 2 * look::kPad;
        CardFoot f;
        f.source = { x, r.bottom() - 47.0f, w, 14.0f };
        f.curve = { x, f.source.bottom() + 3.0f, w, r.bottom() - 10.0f - (f.source.bottom() + 3.0f) };
        return f;
    }

    void GarageWorkspace::drawCard(Canvas& c, const look::Palette& p, const BuildSummary& b, const Rect& r) const
    {
        const bool chosen = b.id == chosen_;
        c.rrect(r.x, r.y, r.w, r.h, look::kRadius, b.current ? p.raised : p.panel, 1.0f, p.edge);
        if (chosen)
            look::selectRing(c, p, r);
        const float x = r.x + look::kPad, w = r.w - 2 * look::kPad;
        float y = r.y + 10.0f;
        // The current build: a bar down its left edge and the word.
        if (b.current)
            c.rrect(r.x + 1.0f, r.y + 8.0f, 3.0f, r.h - 16.0f, 1.5f, p.selected);
        // What part it is: a word in a frame at the top right.
        const std::string part = garage::partWord(b.part);
        const float pw = c.textWidth(part.c_str(), look::kCaps) + 12.0f;
        c.rrect(r.right() - look::kPad - pw, y - 2.0f, pw, 16.0f, 3.0f, kClear, 1.0f, b.part == Part::whole ? p.dim : p.label);
        c.text(part.c_str(), r.right() - look::kPad - pw * 0.5f, y + 1.0f, look::kCaps, p.label, funkgui::Align::centre);
        c.text(fit(c, b.name, kName, w - pw - 8.0f).c_str(), x, y, kName, p.value);
        y += 22.0f;
        const std::string tag = garage::cardTag(b, lib_->unsaved());
        c.text(tag.c_str(), x, y, look::kCaps, b.current ? p.selected : p.dim);
        y += 16.0f;
        // The engine in a sentence, or what a car or a tune sets.
        const std::string line = garage::cardLine(b, ctx_.doc, ctx_.units);
        c.text(fit(c, line.empty() ? std::string("-") : line, look::kBody, w).c_str(), x, y, look::kBody, p.text);
        y += 22.0f;
        // Peak torque and power, with their speeds.
        const DynoTrace::Peak tq = b.curve.peakTorque(), pw2 = b.curve.peakPower();
        const Units& u = ctx_.units;
        const auto peak = [&](float at, const char* label, Quantity q, const DynoTrace::Peak& pk, const std::vector<double>& v) {
            look::readout(c, p, at, y, label, std::isfinite(pk.value) ? u.number(q, pk.value, 0) : "-", u.unit(q).name,
                          look::kNumberS);
            const std::string sp = !std::isfinite(pk.speed) ? std::string()
                                   : q == Quantity::power && garage::peakAtTop(b.curve)
                                       ? std::string("top of the range")   // the curve cut short, still rising (the
                                                                            // half card holds no more; the a11y says it whole)
                                       : peakWordsWithin(peakSpeedWords(b.curve, v, u), w * 0.5f - 4.0f, [&c](const std::string& s) {
                                             return c.textWidth(s.c_str(), look::kUnit);
                                         });
            c.text(fit(c, sp, look::kUnit, w * 0.5f - 4.0f).c_str(), at, y + 32.0f, look::kUnit, p.label);
        };
        if (b.part == Part::whole || b.part == Part::engine)
        {
            peak(x, "TORQUE", Quantity::torque, tq, b.curve.torque);
            peak(x + w * 0.5f, "POWER", Quantity::power, pw2, b.curve.power);
        }
        // A small power curve, on a scale common to every card (so cards compare): 0 to 8000 rpm, 0 to the most power;
        // over it, what the curve is ("predicted, to 6,500 rpm": the owner's 5.1, every figure says its source).
        // The source line's box (kUnit: 10 px on a 1.4 line, 14 px) ends 3 px over the curve's box, which the curve
        // never leaves (its points are clamped into it; the stroke's half width and the edge's softening are under
        // 2 px): no curve reaches the words, at any density (the card's height is the same on every stage).
        const CardFoot foot = cardFoot(r);
        const Rect sl = foot.curve;
        if (const std::string source = garage::curveSource(b, b.current && lib_->unsaved()); !source.empty())
            c.text(fit(c, source, look::kUnit, w).c_str(), x, foot.source.y, look::kUnit, p.dim);
        double most = 1.0;
        for (const BuildSummary& o : lib_->builds())
            most = std::max(most, std::isfinite(peakPower(o)) ? peakPower(o) : 0.0);
        c.hairlineH(sl.x, c.snapY(sl.bottom()), sl.w, p.grid);
        if (!b.curve.empty())
        {
            std::vector<float> xs, ys;
            for (std::size_t i = 0; i < b.curve.speed.size(); ++i)
            {
                const double rpm = b.curve.speed[i] * kRpmPerRad;
                xs.push_back(sl.x + static_cast<float>(std::clamp(rpm / 8000.0, 0.0, 1.0)) * sl.w);
                ys.push_back(sl.bottom() - static_cast<float>(std::clamp(b.curve.power[i] / most, 0.0, 1.0)) * sl.h);
            }
            c.areaStrip(xs.data(), static_cast<int>(xs.size()), ys.data(), nullptr, sl.bottom(), p.over(p.value, 0.1f));
            c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), 1.5f, b.current ? p.selected : p.text);
        }
        else if (b.part == Part::whole || b.part == Part::engine)
            c.text("curve not made yet", sl.x, sl.y + 8.0f, look::kUnit, p.dim);
    }

    // What was found as the open build was loaded, at the foot of the column over the actions and not above `top`: its own
    // height where there is room, else scrolled. Says where the room over it ends.
    float GarageWorkspace::drawFound(Canvas& c, const look::Palette& p, const Rect& in, float top) const
    {
        const std::vector<std::string> found = lib_->loadNotes();
        const float bottom = actions_.y - 34.0f;
        const funkgui::TextStyle foundStyle = style::prose({ look::kBody.px, 0.0f, look::kBody.weight, false });
        std::vector<std::pair<std::string, bool>> foundLines;   // the text, and whether it begins an entry
        for (const std::string& f : found)
        {
            bool first = true;
            for (std::string& l : wrap(c, prose::proseText(f), foundStyle, in.w - 14.0f, 0))
                foundLines.emplace_back(std::move(l), std::exchange(first, false));
        }
        foundHeight_ = static_cast<float>(foundLines.size()) * 16.0f;
        const float foundShown = found.empty() ? 0.0f : std::max(32.0f, std::min(foundHeight_, std::floor((bottom - top - 24.0f) / 16.0f) * 16.0f));
        foundRect_ = found.empty() ? Rect{} : Rect{ in.x, bottom - foundShown, in.w, foundShown };
        if (!found.empty())
        {
            c.text(garage::loadNotesHead(find(chosen_)), in.x, foundRect_.y - 18.0f, look::kCaps, p.label);
            const float over = std::max(0.0f, foundHeight_ - foundRect_.h), at = std::min(foundScroll_, over);
            const Canvas::ClipScope clip(c, foundRect_);
            float fy = foundRect_.y - at;
            for (const auto& [text, begins] : foundLines)
            {
                if (begins)
                    c.rrect(in.x, fy + 7.0f, 3.0f, 3.0f, 1.5f, p.label);
                c.text(text.c_str(), in.x + 8.0f, fy, foundStyle, p.text);
                fy += 16.0f;
            }
            if (over > 0.0f)
            {
                const float h = std::max(12.0f, foundRect_.h * foundRect_.h / foundHeight_);
                c.rrect(foundRect_.right() - 3.0f, foundRect_.y + at / over * (foundRect_.h - h), 3.0f, h, 1.5f, p.dim);
            }
        }
        return found.empty() ? bottom : foundRect_.y - 24.0f;
    }

    void GarageWorkspace::drawDetail(Canvas& c, const look::Palette& p) const
    {
        const BuildSummary* b = find(chosen_);
        const Rect in = look::region(c, p, detail_, b != nullptr && b->current ? "THE CURRENT BUILD" : "THE CARD CHOSEN");
        if (b == nullptr)
        {
            c.text("Choose a card.", in.x, in.y, look::kBody, p.label);
            drawFound(c, p, in, in.y + 24.0f);
            return;
        }
        float y = in.y + 2.0f;
        for (const std::string& l : wrap(c, b->name, look::kNumberM, in.w, 2))
        {
            c.text(l.c_str(), in.x, y, look::kNumberM, p.value);
            y += 24.0f;
        }
        c.text((std::string(garage::partWord(b->part)) + (b->user ? "   YOURS" : "   SHIPPED")).c_str(), in.x, y, look::kCaps,
               p.label);
        y += 18.0f;
        const std::string sent = garage::sentence(*b, ctx_.doc);
        if (!sent.empty())
        {
            for (const std::string& l : wrap(c, sent, look::kBody, in.w, 2))
            {
                c.text(l.c_str(), in.x, y, look::kBody, p.text);
                y += 16.0f;
            }
        }
        y += 8.0f;
        // The notes, as many lines as there is room for above the actions.
        c.text("NOTES", in.x, y, look::kCaps, p.label);
        y += 16.0f;
        const float room = drawFound(c, p, in, y + 48.0f) - y;   // (three lines of the notes at the least)
        const int lines = std::max(1, static_cast<int>(room / 16.0f));
        const std::string notes = b->current ? lib_->notes() : b->notes;
        {
            // FG5: the owner's notes are prose: the prose face (ui/kit/gui/ProseFace.h; set solid, the 0.4 px of
            // tracking was the monospaced face's), UTF-8 kept whole (what no face draws marked), wrapped by measure;
            // the last line that fits is cut at a codepoint with an ellipsis (fitEllipsis), never inside a character
            const funkgui::TextStyle notesStyle = style::prose({ look::kBody.px, 0.0f, look::kBody.weight, false });
            std::string text = notes.empty() ? std::string("None.") : prose::proseText(notes);
            std::replace(text.begin(), text.end(), '\t', ' ');   // no face draws a tab
            std::vector<std::string> all = wrap(c, text, notesStyle, in.w, 0);
            if (static_cast<int>(all.size()) > lines)
            {
                const std::string rest = all[static_cast<std::size_t>(lines) - 1] + " " + all[static_cast<std::size_t>(lines)];
                all.resize(static_cast<std::size_t>(lines));
                all.back() = prose::fitEllipsis(rest, notesStyle, in.w);   // never inside a mark "[U+XXXX]"
            }
            for (const std::string& l : all)
            {
                c.text(l.c_str(), in.x, y, notesStyle, notes.empty() ? p.dim : p.text);
                y += 16.0f;
            }
        }
        // What the last action did, over the actions.
        if (!message_.empty())
        {
            const float my = actions_.y - 22.0f;
            const Col ink = messageBad_ ? p.warning : p.ok;
            c.rrect(in.x, my + 2.0f, 3.0f, 12.0f, 1.5f, ink);
            c.text(fit(c, message_, look::kBody, in.w - 10.0f).c_str(), in.x + 9.0f, my, look::kBody, messageBad_ ? p.warning : p.text);
        }
    }

    void GarageWorkspace::drawDiffs(Canvas& c, const look::Palette& p) const
    {
        const BuildSummary* a = currentBuild();
        const BuildSummary* b = find(compareId_);
        const Rect in = look::region(c, p, diffRect_, "WHAT DIFFERS");
        const float colA = in.x + in.w * 0.46f, colB = in.x + in.w * 0.73f;
        const Canvas::ClipScope clip(c, { in.x - 4.0f, in.y, in.w + 8.0f, in.h });
        float y = in.y - diffScroll_;
        // The heads: each build's name over its column, in its ink and line.
        c.text(fit(c, a != nullptr ? a->name : std::string("-"), look::kCaps, colB - colA - 8.0f).c_str(), colA, y, look::kCaps,
               p.value);
        c.text(fit(c, b != nullptr ? b->name : std::string("-"), look::kCaps, in.right() - colB).c_str(), colB, y, look::kCaps,
               p.selected);
        c.segment(colA, y + 15.0f, colA + 30.0f, y + 15.0f, 2.0f, p.value);
        const float xs[2] = { colB, colB + 30.0f }, ys[2] = { y + 15.0f, y + 15.0f };
        dashedPolyline(c, xs, ys, 2, 2.0f, p.selected, 6.0f, 3.0f);
        y += 26.0f;
        if (diffs_.empty())
        {
            c.text("They are the same build.", in.x, y, look::kBody, p.label);
            return;
        }
        std::string section;
        for (const garage::Difference& d : diffs_)
        {
            if (d.section != section)
            {
                section = d.section;
                y += 6.0f;
                c.text(garage::sectionWord(section).c_str(), in.x, y, look::kCaps, p.label);
                c.hairlineH(in.x, c.snapY(y + 15.0f), in.w, p.grid);
                y += 20.0f;
            }
            if (y > in.y - 20.0f && y < in.bottom())
            {
                c.text(fit(c, d.label, look::kBody, colA - in.x - 8.0f).c_str(), in.x, y, look::kBody, p.text);
                c.text(fit(c, d.a, look::kBody, colB - colA - 8.0f).c_str(), colA, y, look::kBody, p.value);
                c.text(fit(c, d.b, look::kBody, in.right() - colB).c_str(), colB, y, look::kBody, p.value);
            }
            y += 17.0f;
        }
    }

    void GarageWorkspace::drawStage(Canvas& c, const funkgui::Theme& th) const
    {
        const look::Palette p = look::Palette::of(th);
        c.rrect(bar_.x, bar_.y, bar_.w, bar_.h, look::kRadius, p.panel, 1.0f, p.edge);
        const float cy = c.capCentreTop(bar_.y + kBarH * 0.5f, look::kCaps);
        if (comparing_)
        {
            const BuildSummary* a = currentBuild();
            const BuildSummary* b = find(compareId_);
            const float x = back_->bounds().right() + 20.0f;
            const std::string t = "COMPARING   " + (a != nullptr ? a->name : std::string("-")) + "   WITH   "
                                + (b != nullptr ? b->name : std::string("-"));
            c.text(t.c_str(), x, cy, look::kCaps, p.text);
            c.rrect(grid_.x, grid_.y, std::floor(grid_.w * 0.56f), grid_.h, look::kRadius, p.panel, 1.0f, p.edge);
            drawDiffs(c, p);
            return;
        }
        c.text("SORT", sorts_[0]->bounds().x - 40.0f, c.capCentreTop(sorts_[0]->bounds().centreY(), look::kCaps), look::kCaps,
               p.label);
        c.text("SHOW", filters_[0]->bounds().x - 42.0f, c.capCentreTop(filters_[0]->bounds().centreY(), look::kCaps),
               look::kCaps, p.label);
        // The cards.
        {
            const Canvas::ClipScope clip(c, { grid_.x - 6.0f, grid_.y - 6.0f, grid_.w + 12.0f, grid_.h + 12.0f });
            for (int k = 0; k < static_cast<int>(shown_.size()); ++k)
            {
                const Rect r = cardRect(k);
                if (r.bottom() < grid_.y - 6.0f || r.y > grid_.bottom() + 6.0f)
                    continue;
                drawCard(c, p, lib_->builds()[static_cast<std::size_t>(shown_[static_cast<std::size_t>(k)])], r);
            }
        }
        if (shown_.empty())
            c.text(query_.empty() ? "No builds of that part." : ("Nothing matches \"" + query_ + "\".").c_str(), grid_.x + 4.0f,
                   grid_.y + 8.0f, look::kBody, p.label);
        // A scroll bar when there are more cards than room.
        const float total = contentHeight();
        if (total > grid_.h + 1.0f)
        {
            const float h = std::max(30.0f, grid_.h * grid_.h / total);
            const float t = scrollShown_ / (total - grid_.h);
            c.rrect(grid_.right() + 3.0f, grid_.y + t * (grid_.h - h), 3.0f, h, 1.5f, p.dim);
        }
        drawDetail(c, p);
        if (demo_)
        {
            // Said plainly: these are not the user's files.
            const float x = bar_.right() - look::kPad;
            if (x - c.textWidth("DEMO LIBRARY", look::kCaps) > filters_[4]->bounds().right() + 12.0f
                && filters_[4]->bounds().centreY() < bar_.y + kBarH)
                c.text("DEMO LIBRARY", x, cy, look::kCaps, p.warning, funkgui::Align::right);
            else
                c.text("DEMO LIBRARY", detail_.right() - look::kPad, detail_.y + 9.0f, look::kCaps, p.warning,
                       funkgui::Align::right);
        }
    }
}
