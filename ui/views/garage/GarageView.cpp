// ui/views/garage/GarageView.cpp: see GarageView.h.
#include "views/garage/GarageView.h"

#include "app/Look.h"
#include "app/PeakWords.h"
#include "app/Sheet.h"
#include "kit/gui/ProseFace.h"
#include "views/garage/DemoLibrary.h"
#include "views/garage/ServicesLibrary.h"
#include "views/scope/ScopePlot.h"

#include <funkgui/params/GestureController.h>
#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <utility>

namespace tee::ui
{
    namespace
    {
        namespace fu = funkgui::ui;
        using funkgui::Canvas;
        using funkgui::Col;
        using funkgui::Rect;
        using fu::Element;
        using garage::BuildSummary;
        using garage::Part;

        constexpr double kPi = 3.14159265358979323846;
        constexpr double kRpmPerRad = 30.0 / kPi;
        // Today's GARAGE's lengths (GarageWorkspace.cpp), so the two lay out alike.
        constexpr float kGap = 10.0f, kBarH = 44.0f, kCardW = 232.0f, kCardH = 164.0f, kButtonH = 26.0f;
        // The wheel as everything scrolls (funkgui::scroll::wheelPx, a row the scroll container's line height): a notch
        // (three rows) 48 px of the cards, 40 of the differences; a trackpad a px a point.
        constexpr float kCardsWheelRow = 16.0f, kDiffWheelRow = 40.0f / 3.0f;

        double peakPower(const BuildSummary& b) { return b.curve.peakPower().value; }

        // A colour of the shared sheet (ui/app/Sheet.h, the proposal's 6.1), today's constant when no sheet sets it.
        struct Inks
        {
            const fu::Tokens& t;
            look::Palette p;
            Col operator()(const char* token, Col fallback) const { return t.color(token, fallback); }
            Col panel() const { return (*this)(sheet::tok::panel, p.panel); }
            Col raised() const { return (*this)(sheet::tok::raised, p.raised); }
            Col edge() const { return (*this)(sheet::tok::edge, p.edge); }
            Col value() const { return (*this)(sheet::tok::value, p.value); }
            Col text() const { return (*this)(sheet::tok::text, p.text); }
            Col label() const { return (*this)(sheet::tok::label, p.label); }
            Col dim() const { return (*this)(sheet::tok::dim, p.dim); }
            Col selected() const { return (*this)(sheet::tok::selected, p.selected); }
            Col warning() const { return (*this)(sheet::tok::warning, p.warning); }
            Col ok() const { return (*this)(sheet::tok::ok, p.ok); }
        };
    }

    namespace garage_ids
    {
        std::string card(const std::string& buildId) { return "card:" + buildId; }
        std::string curve(const std::string& buildId) { return "curve:" + buildId; }
        std::string sort(garage::Sort s) { return "sort/" + garage::lower(garage::kSortWords[static_cast<int>(s)]); }
        std::string filter(garage::Filter f)
        {
            static const char* const names[5] = { "all", "whole", "engine", "car", "tune" };
            return std::string("filter/") + names[static_cast<int>(f)];
        }
    }

    GarageView::GarageView(WorkspaceContext& c, garage::Library* library)
        : StageView(funkgui::ui::ViewOptions().size(1100, 700)), ctx_(c), lib_(library)
    {
        if (lib_ == nullptr)
            lib_ = ctx_.library;
        if (lib_ == nullptr)
        {
            if (garage::ServicesLibrary::usable(ctx_))
                own_ = std::make_unique<garage::ServicesLibrary>(ctx_);
            else
            {
                own_ = std::make_unique<garage::DemoLibrary>(ctx_.doc);
                demo_ = true;
            }
            lib_ = own_.get();
        }
        // The comparison's plot: the present GARAGE's, drawn inside a canvas().
        curves_ = std::make_unique<ScopePlot>(1u, "Torque and power");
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
    }

    GarageView::~GarageView() = default;

    // ---- state (GarageWorkspace's, the same words) ---------------------------------------------------------------------
    const BuildSummary* GarageView::find(const std::string& id) const
    {
        for (const BuildSummary& b : lib_->builds())
            if (b.id == id)
                return &b;
        return nullptr;
    }

    const BuildSummary* GarageView::currentBuild() const
    {
        for (const BuildSummary& b : lib_->builds())
            if (b.current)
                return &b;
        return nullptr;
    }

    std::string GarageView::cardId(int k) const
    {
        if (k < 0 || k >= static_cast<int>(shown_.size()))
            return {};
        return garage_ids::card(lib_->builds()[static_cast<std::size_t>(shown_[static_cast<std::size_t>(k)])].id);
    }

    void GarageView::choose(const std::string& id)
    {
        if (id != chosen_)
        {
            chosen_ = id;
            armed_.clear();
            message_.clear();
        }
        invalidate();
    }

    void GarageView::setSearch(const std::string& text)
    {
        if (text == query_)
            return;
        query_ = text;
        refilter();
        scrollTo(garage_ids::kCards, 0.0f, 0.0f);
        invalidate();
    }

    void GarageView::setSort(Sort s)
    {
        sort_ = s;
        refilter();
        invalidate();
    }

    void GarageView::setFilter(Filter f)
    {
        filter_ = f;
        refilter();
        scrollTo(garage_ids::kCards, 0.0f, 0.0f);
        invalidate();
    }

    void GarageView::compareWith(const std::string& id)
    {
        comparing_ = !id.empty() && find(id) != nullptr;
        compareId_ = comparing_ ? id : std::string();
        refreshCompare();
        invalidate();
    }

    void GarageView::loadChosen()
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

    void GarageView::takeLoadAnswer()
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
        invalidate();
    }

    bool GarageView::saveNow(const std::string& name)
    {
        std::string e;
        const bool ok = name.empty() ? lib_->save(e) : lib_->saveAs(name, e);
        act(name.empty() ? "Saved" : "Saved as", ok, e);
        if (ok && !name.empty() && currentBuild() != nullptr)
            choose(currentBuild()->id);
        return ok;
    }

    void GarageView::takeSaveAnswer()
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
        invalidate();
    }

    void GarageView::shownChanged(bool shown)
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

    void GarageView::loadNow(const std::string& id, Part part)
    {
        std::string e;
        const bool ok = lib_->load(id, part, e);
        act(garage::loadWords(part), ok, e);
    }

    void GarageView::loadPart(Part part, const char* what)
    {
        std::string e;
        act(what, lib_->load(chosen_, part, e), e);
    }

    void GarageView::duplicateChosen()
    {
        std::string e, id;
        const bool ok = lib_->duplicate(chosen_, id, e);
        act("Duplicated", ok, e);
        if (ok)
            choose(id);
    }

    void GarageView::deleteChosen()
    {
        if (armed_ != chosen_)
        {
            armed_ = chosen_;   // the first press asks; the second deletes
            invalidate();
            return;
        }
        std::string e;
        const std::string name = find(chosen_) != nullptr ? find(chosen_)->name : std::string();
        const bool ok = lib_->remove(chosen_, e);
        armed_.clear();
        act(("Deleted " + name).c_str(), ok, e);
        if (ok)
            chosen_.clear();
    }

    void GarageView::act(const char* what, bool ok, const std::string& error)
    {
        const BuildSummary* b = find(chosen_);
        if (ok)
            message_ = std::string(what) + (b != nullptr ? " " + b->name : std::string());
        else
            message_ = error.empty() ? std::string("That did not work.") : error;
        messageBad_ = !ok;
        refilter();
        invalidate();
    }

    void GarageView::refilter()
    {
        // What a search looks in, made again only when the builds or the document moved (not at each key typed).
        if (hay_.size() != lib_->builds().size() || lib_->revision() != hayLib_ || ctx_.doc.revision() != hayDoc_
            || lib_ != hayOf_)
        {
            hay_ = garage::haystacks(lib_->builds(), ctx_.doc);
            hayLib_ = lib_->revision();
            hayDoc_ = ctx_.doc.revision();
            hayOf_ = lib_;
        }
        libSeen_ = lib_->revision();
        docSeen_ = ctx_.doc.revision();
        unitsSeen_ = ctx_.units.revision();
        shown_ = garage::listing(lib_->builds(), ctx_.doc, query_, filter_, sort_, &hay_);
        if (find(chosen_) == nullptr)
            chosen_ = currentBuild() != nullptr ? currentBuild()->id : std::string();
        mostPower_ = 1.0;
        for (const BuildSummary& o : lib_->builds())
            mostPower_ = std::max(mostPower_, std::isfinite(peakPower(o)) ? peakPower(o) : 0.0);
        if (comparing_)
            refreshCompare();
    }

    void GarageView::refreshCompare()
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

    // ---- time -----------------------------------------------------------------------------------------------------------
    std::uint64_t GarageView::paintKey() const { return comparing_ ? curves_->drawKey() : 0u; }

    void GarageView::update(float dt)
    {
        takeLoadAnswer();
        takeSaveAnswer();
        if (ctx_.services != nullptr && ctx_.services->loads && ctx_.services->loads() != foundLoads_)
        {
            foundLoads_ = ctx_.services->loads();
            scrollTo(garage_ids::kLoadNotes, 0.0f, 0.0f);
        }
        // The application's library once the frame has been given it: it takes the place of our own.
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
        // The model moved: build again. What only the canvases read moved: paint again, no rebuild.
        if (lib_->revision() != libSeen_ || ctx_.doc.revision() != docSeen_ || ctx_.units.revision() != unitsSeen_)
        {
            refilter();
            invalidate();
        }
        const std::uint64_t key = paintKey();
        if (key != paintSeen_)
        {
            paintSeen_ = key;
            requestFrame();
        }
    }

    void GarageView::onAttach() { gestures_ = std::make_unique<funkgui::GestureController>(*host()); }

    // ---- the tree -------------------------------------------------------------------------------------------------------
    // A text field that Escape leaves, as the kit's TextField's editing ends on Escape (the caret then stops blinking:
    // at rest the View draws nothing).
    Element GarageView::leavable(Element field)
    {
        return div().onKeyDown([this](const fu::KeyboardEvent& e) {
                   if (e.key == funkgui::Key::escape)
                   {
                       blur();
                       e.preventDefault();
                   }
               })
            .child(std::move(field));
    }

    Element GarageView::pressable(const std::string& id, const std::string& words, const std::string& help,
                                  std::function<void()> press)
    {
        // (dressed as the kit's buttons by the sheet's "tee-components": spaced capitals, the controlHeight token)
        return fu::button(words).id(id).tooltip(help).onClick(
            [p = std::move(press)] { p(); });
    }

    Element GarageView::buildStage(BuildContext& cx)
    {
        const Rect st = stage();
        // Cards a row, from the list's width: the stage less its gaps and the column (GarageWorkspace::layout's rule).
        const float dw = comparing_ ? 0.0f : std::clamp(st.w * 0.28f, 280.0f, 360.0f);
        const float listW = st.w - 2 * kGap - (comparing_ ? 0.0f : dw + kGap);
        columns_ = std::max(1, static_cast<int>((listW + kGap) / (kCardW + kGap)));
        // half a card's inside, less 4 px between its two peaks
        peakRoom_ = ((listW + kGap) / static_cast<float>(columns_) - kGap - 2 * look::kPad) * 0.5f - 4.0f;

        Element body = comparing_ ? compareBody(cx)
                                  : div().flex().flexRow().gap(kGap).flex1().minH(0)
                                        .child(cards(cx))
                                        .child(detail(cx).w(dw).shrink0());
        return div().id(garage_ids::kStage).sizeFull().p(kGap).flex().flexCol().gap(kGap)
            .child(bar(cx))
            .child(std::move(body));
    }

    Element GarageView::bar(BuildContext& cx)
    {
        const Inks ink{ cx.tokens(), look::Palette::of(cx.theme()) };
        Element b = div().id(garage_ids::kBar).flex().flexWrap().itemsCenter().gapX(18).gapY(8).px(look::kPad)
                        .py((kBarH - kButtonH) * 0.5f - 1.0f).minH(kBarH)   // (the 1-px edge inside the 44).shrink0().rounded(look::kRadius).bg(ink.panel())
                        .border(1, ink.edge());
        if (comparing_)
        {
            const BuildSummary* a = currentBuild();
            const BuildSummary* o = find(compareId_);
            b.child(pressable(garage_ids::kBack, "BACK TO BUILDS", "Leave the comparison and go back to the list of builds",
                              [this] { compareWith({}); })
                        .w(garage::wordsWidth("BACK TO BUILDS")));
            b.child(text("COMPARING   " + (a != nullptr ? a->name : std::string("-")) + "   WITH   "
                         + (o != nullptr ? o->name : std::string("-")))
                        .cls(sheet::cls::caps).textColor(ink.text()).whiteSpace(fu::WhiteSpace::pre).ellipsis().flex1().minW(0));
            return b;
        }
        // Today's caption beside the field (the kit's TextField draws its title at its left), the field after it.
        b.child(div().flex().itemsCenter().gap(8).w(230).maxW(fu::pct(100))
                    .child(text("SEARCH").cls(sheet::cls::caps).textColor(ink.label()).shrink0())
                    .child(leavable(fu::textInput(cx, garage_ids::kSearch, query_, [this](const std::string& s) { setSearch(s); },
                                                  { .label = "Search" })
                                        .wFull().h(kButtonH)
                                        .tooltip("Show only the builds whose name, description or notes hold this text, as "
                                                 "it is typed"))
                               .flex1().minW(0)));
        Element sorts = div().id(garage_ids::kSort).flex().itemsCenter().gap(4)
                            .child(text("SORT").cls(sheet::cls::caps).textColor(ink.label()).w(36));
        for (int i = 0; i < 4; ++i)
        {
            const Sort s = static_cast<Sort>(i);
            sorts.child(pressable(garage_ids::sort(s), garage::kSortWords[i], garage::kSortHelp[i], [this, s] { setSort(s); })
                            .w(garage::wordsWidth(garage::kSortWords[i]))
                            .selected(sort_ == s).checked(sort_ == s));
        }
        b.child(std::move(sorts));
        Element shows = div().id(garage_ids::kFilter).flex().itemsCenter().gap(4)
                            .child(text("SHOW").cls(sheet::cls::caps).textColor(ink.label()).w(38));
        for (int i = 0; i < 5; ++i)
        {
            const Filter f = static_cast<Filter>(i);
            shows.child(pressable(garage_ids::filter(f), garage::kFilterWords[i], garage::kFilterHelp[i],
                                  [this, f] { setFilter(f); })
                            .w(garage::wordsWidth(garage::kFilterWords[i]))
                            .selected(filter_ == f).checked(filter_ == f));
        }
        b.child(std::move(shows));
        return b;
    }

    Element GarageView::cards(BuildContext& cx)
    {
        const Inks ink{ cx.tokens(), look::Palette::of(cx.theme()) };
        if (shown_.empty())
            return div().id(garage_ids::kCards).flex1().minW(0).p(4).child(
                text(query_.empty() ? std::string("No builds of that part.") : "Nothing matches \"" + query_ + "\".")
                    .cls(sheet::cls::body).textColor(ink.label()));
        const int cols = columns_;
        const int n = static_cast<int>(shown_.size());
        const int rows = (n + cols - 1) / cols;
        // Packed rows (the proposal's 3.5): a virtualList row holds `cols` cards, so only the rows in view are built.
        return fu::virtualList(cx, garage_ids::kCards, rows, kCardH + kGap,
                               [this, cols, n](int r) {
                                   Element row = div().flex().flexRow().gap(kGap).h(kCardH);
                                   for (int c = 0; c < cols; ++c)
                                   {
                                       const int k = r * cols + c;
                                       if (k < n)
                                           row.child(card(lib_->builds()[static_cast<std::size_t>(shown_[static_cast<std::size_t>(k)])]));
                                       else
                                           row.child(div().flex1().basis(0));
                                   }
                                   return row;
                               },
                               1)   // one row of overscan each way: a row is 174 px, a wheel's notch 48 (FunkGui's 4
                                    // rows of five cards built 40 cards more than a frame shows: 1.0 to 1.5 ms a build
                                    // at 1600 x 1000)
            .flex1().minW(0).lineHeightPx(kCardsWheelRow);
    }

    Element GarageView::card(const BuildSummary& b)
    {
        const funkgui::Theme& th = theme();
        const Inks ink{ tokens(), look::Palette::of(th) };
        const bool chosen = b.id == chosen_;
        const std::string id = b.id;
        Element e = div().id(garage_ids::card(b.id)).flex1().basis(0).minW(0).h(kCardH).relative().flex().flexCol()
                        .px(look::kPad).pt(10).pb(10).lineHeightNormal().rounded(look::kRadius)
                        .bg(b.current ? ink.raised() : ink.panel()).border(1, ink.edge())
                        .role(funkgui::A11yRole::listItem).label(b.name).checked(chosen).focusable()
                        .onClick([this, id] { choose(id); });
        // The chosen card's ring, drawn inside its own box: an outline paints over its layer only while its element has
        // the focus (View.h, "Painting"), else the list's clip cuts it; today's ring (look::selectRing) is never cut.
        if (chosen)
            e.child(div().id(garage_ids::kRing).absolute().inset(0).rounded(look::kRadius).border(2, ink.selected())
                        .pointerEventsNone());
        // The current build: a bar down its left edge.
        if (b.current)
            e.child(div().absolute().left(1).top(8).bottom(8).w(3).rounded(1.5f).bg(ink.selected()));
        // The name, and what part it is in a frame at the top right.
        e.child(div().flex().itemsStart().gap(8).h(22).shrink0()
                    .child(text(b.name).textSize(14).tracking(0.2f).textColor(ink.value()).nowrap().ellipsis().flex1().minW(0))
                    .child(div().px(6).h(16).rounded(3).border(1, b.part == Part::whole ? ink.dim() : ink.label()).flex()
                               .itemsCenter().child(text(garage::partWord(b.part)).cls(sheet::cls::caps).textColor(ink.label()))));
        e.child(text(garage::cardTag(b, lib_->unsaved())).cls(sheet::cls::caps).h(16).shrink0()
                    .textColor(b.current ? ink.selected() : ink.dim()));
        const std::string line = garage::cardLine(b, ctx_.doc, ctx_.units);
        e.child(text(line.empty() ? std::string("-") : line).cls(sheet::cls::body).textColor(ink.text()).nowrap().ellipsis().h(22)
                    .shrink0());
        // Peak torque and power, with their speeds.
        if (b.part == Part::whole || b.part == Part::engine)
        {
            const Units& u = ctx_.units;
            const auto peak = [&](const char* word, Quantity q, const DynoTrace::Peak& pk, const std::vector<double>& v) {
                const bool has = std::isfinite(pk.value);
                return div().flex1().basis(0).minW(0).flex().flexCol()
                    .child(text(word).cls(sheet::cls::caps).textColor(ink.label()))
                    .child(div().flex().itemsEnd().gap(4)
                               .child(text(has ? u.number(q, pk.value, 0) : std::string("-")).cls(sheet::cls::numS)
                                          .textColor(has ? ink.value() : ink.dim()))
                               .child(text(u.unit(q).name).cls(sheet::cls::unit).textColor(ink.label())))
                    .child(text(peakWordsWithin(peakSpeedWords(b.curve, v, u), peakRoom_, [](const std::string& s) {
                               return funkgui::text::width(funkgui::FontService::get().atlas(), s.c_str(), look::kUnit);
                           })).cls(sheet::cls::unit).textColor(ink.label()).nowrap());
            };
            e.child(div().flex().flexRow().shrink0()
                        .child(peak("TORQUE", Quantity::torque, b.curve.peakTorque(), b.curve.torque))
                        .child(peak("POWER", Quantity::power, b.curve.peakPower(), b.curve.power)));
        }
        // A small power curve, on a scale common to every card (so cards compare): 0 to 8000 rpm, 0 to the most power.
        const auto speed = std::make_shared<std::vector<double>>(b.curve.speed);
        const auto power = std::make_shared<std::vector<double>>(b.curve.power);
        const bool current = b.current, engine = b.part == Part::whole || b.part == Part::engine;
        const double most = mostPower_;
        e.child(canvas([speed, power, current, engine, most](Canvas& c, const Rect& sl, const fu::PaintInfo& info) {
                    const look::Palette p = look::Palette::of(*info.theme);
                    c.hairlineH(sl.x, c.snapY(sl.bottom()), sl.w, p.grid);
                    if (!speed->empty())
                    {
                        std::vector<float> xs, ys;
                        for (std::size_t i = 0; i < speed->size() && i < power->size(); ++i)
                        {
                            const double rpm = (*speed)[i] * kRpmPerRad;
                            xs.push_back(sl.x + static_cast<float>(std::clamp(rpm / 8000.0, 0.0, 1.0)) * sl.w);
                            ys.push_back(sl.bottom() - static_cast<float>(std::clamp((*power)[i] / most, 0.0, 1.0)) * sl.h);
                        }
                        c.areaStrip(xs.data(), static_cast<int>(xs.size()), ys.data(), nullptr, sl.bottom(),
                                    p.over(p.value, 0.1f));
                        c.polyline(xs.data(), ys.data(), static_cast<int>(xs.size()), 1.5f, current ? p.selected : p.text);
                    }
                    else if (engine)
                        c.text("curve not made yet", sl.x, sl.y + 8.0f, look::kUnit, p.dim);
                })
                    .id(garage_ids::curve(b.id)).h(24).shrink0().mtAuto());
        return e;
    }

    // What was found as the open build was loaded, under the notes; more than there is room for scrolls
    void GarageView::addLoadNotes(Element& d, const BuildSummary* chosen, const Col& ink, const Col& head) const
    {
        const std::vector<std::string> found = lib_->loadNotes();
        if (found.empty())
            return;
        Element list = div().id(garage_ids::kLoadNotes).flex().flexCol().gap(3).mt(4).pr(10).minH(48).overflowYScroll();
        for (std::size_t i = 0; i < found.size(); ++i)
            list.child(text(prose::proseText(found[i])).id("load-note:" + std::to_string(i)).cls(sheet::cls::prose)
                           .textColor(ink).role(funkgui::A11yRole::staticText).label(found[i]).shrink0());
        d.child(text(garage::loadNotesHead(chosen)).cls(sheet::cls::caps).textColor(head).mt(8).shrink0());
        d.child(std::move(list));
    }

    Element GarageView::detail(BuildContext& cx)
    {
        const Inks ink{ cx.tokens(), look::Palette::of(cx.theme()) };
        const BuildSummary* b = find(chosen_);
        Element d = div().id(garage_ids::kDetail).flex().flexCol().minH(0).p(look::kPad).pt(9).rounded(look::kRadius)
                        .bg(ink.panel()).border(1, ink.edge());
        // The column's head; DEMO LIBRARY at its right, said plainly (these are not the user's files), where today's
        // GARAGE puts it whenever the bar has no room on its first line (both frame sizes)
        Element head = div().flex().itemsStart().h(17).shrink0()
                           .child(text(b != nullptr && b->current ? "THE CURRENT BUILD" : "THE CARD CHOSEN")
                                      .cls(sheet::cls::caps).textColor(ink.label()).flex1().minW(0));
        if (demo_)
            head.child(text("DEMO LIBRARY").cls(sheet::cls::caps).textColor(ink.warning()).shrink0());
        d.child(std::move(head));
        if (b == nullptr)
        {
            d.child(text("Choose a card.").cls(sheet::cls::body).textColor(ink.label()));
            addLoadNotes(d, b, ink.text(), ink.label());
            return d;
        }
        d.child(text(b->name).cls(sheet::cls::numM).textColor(ink.value()).maxH(48).overflowHidden().shrink0());
        d.child(text(std::string(garage::partWord(b->part)) + (b->user ? "   YOURS" : "   SHIPPED")).cls(sheet::cls::caps)
                    .whiteSpace(fu::WhiteSpace::pre).textColor(ink.label()).mt(2).shrink0());
        const std::string sent = garage::sentence(*b, ctx_.doc);
        if (!sent.empty())
            d.child(text(sent).cls(sheet::cls::body).textColor(ink.text()).maxH(32).overflowHidden().mt(4).shrink0());
        d.child(text("NOTES").cls(sheet::cls::caps).textColor(ink.label()).mt(8).shrink0());
        // The notes: the current build's to edit (a textArea: UTF-8 kept whole), another's to read; in the prose face
        // at today's notes' size (the sheet's .prose: style::prose of the body, set solid).
        if (b->current)
            d.child(leavable(fu::textArea(cx, garage_ids::kNotes, lib_->notes(),
                                          [this](const std::string& s) { lib_->setNotes(s); },
                                          { .placeholder = "None.", .label = "Notes", .maxLength = 400, .rows = 3 })
                                 .cls(sheet::cls::prose)
                                 .tooltip("Your notes on this build, kept with it when it is saved")
                                 .flex1().minH(0))
                        .flex().flexCol().flex1().minH(40).mt(4));
        else
            d.child(text(b->notes.empty() ? std::string("None.") : b->notes).cls(sheet::cls::prose)
                        .textColor(b->notes.empty() ? ink.dim() : ink.text()).flex1().minH(0).overflowHidden().mt(4));
        addLoadNotes(d, b, ink.text(), ink.label());
        // What the last action did, over the actions.
        if (!message_.empty())
        {
            const Col mark = messageBad_ ? ink.warning() : ink.ok();
            d.child(div().id(garage_ids::kMessage).flex().itemsCenter().gap(6).mt(6).shrink0()
                        .role(funkgui::A11yRole::staticText).label(message_)
                        .child(div().w(3).h(12).rounded(1.5f).bg(mark).shrink0())
                        .child(text(message_).cls(sheet::cls::body).textColor(messageBad_ ? ink.warning() : ink.text()).nowrap()
                                   .ellipsis().flex1().minW(0)));
        }
        d.child(actions(cx, *b).mt(8).shrink0());
        return d;
    }

    Element GarageView::actions(BuildContext& cx, const BuildSummary& b)
    {
        const bool current = b.current, whole = b.part == Part::whole;
        const Inks ink{ cx.tokens(), look::Palette::of(cx.theme()) };
        Element col = div().flex().flexCol().gap(6);
        const auto row = [&] { return div().flex().flexRow().gap(6); };
        const auto grow = [](Element e) { return std::move(e).flex1().basis(0).minW(0); };
        if (current)
        {
            Element r = row();
            if (b.user)
                r.child(grow(pressable(garage_ids::kSave, "SAVE", "Save this build over its file", [this] {
                    if (!saveAsked_.ask(ctx_, *lib_, {}))
                        saveNow({});
                })));
            r.child(grow(pressable(garage_ids::kRevert, "REVERT", "Drop the changes since this build was last saved", [this] {
                std::string e;
                act("Reverted to the saved", lib_->revert(e), e);
            })));
            col.child(std::move(r));
            col.child(div().flex().itemsCenter().gap(8).child(text("SAVE AS").cls(sheet::cls::caps).textColor(ink.label()).shrink0())
                          .child(leavable(fu::textInput(cx, garage_ids::kSaveAs, saveAsText_, [this](const std::string& s) { saveAsText_ = s; },
                                    { .onSubmit =
                                          [this](const std::string& name) {
                                              if (saveAsked_.ask(ctx_, *lib_, name) || saveNow(name))
                                              {
                                                  blur();   // the field closes, as the kit's does on Enter
                                                  saveAsText_.clear();
                                              }
                                          },
                                      .label = "Save as" })
                          .h(kButtonH).wFull()
                          .tooltip("Type a name and press Enter to save this build as a new file of your own"))
                                     .flex1().minW(0)));
            col.child(pressable(garage_ids::kDuplicate, "DUPLICATE",
                                "Make a copy of the chosen build among your own, to change without touching the original",
                                [this] { duplicateChosen(); }));
            return col;
        }
        col.child(pressable(garage_ids::kLoad, garage::loadButtonWords(b.part), garage::loadButtonHelp(b.part),
                            [this] { loadChosen(); }));
        if (whole)
            col.child(row()
                          .child(grow(pressable(garage_ids::kItsEngine, "ITS ENGINE",
                                                "Put the chosen build's engine in this car, keeping this car and its tune",
                                                [this] { loadPart(Part::engine, "Put its engine in this car:"); })))
                          .child(grow(pressable(garage_ids::kItsCar, "ITS CAR",
                                                "Put this engine in the chosen build's car, keeping this engine and its tune",
                                                [this] { loadPart(Part::car, "Put this engine in its car:"); })))
                          .child(grow(pressable(garage_ids::kItsTune, "ITS TUNE",
                                                "Try the chosen build's tune on this engine, keeping this engine and car",
                                                [this] { loadPart(Part::tune, "Tried its tune on this engine:"); }))));
        col.child(row()
                      .child(grow(pressable(garage_ids::kCompare, "COMPARE",
                                            "Compare the chosen build with this one: both curves overlaid, the differing "
                                            "fields listed",
                                            [this] { compareWith(chosen_); })))
                      .child(grow(pressable(garage_ids::kDuplicate, "DUPLICATE",
                                            "Make a copy of the chosen build among your own, to change without touching "
                                            "the original",
                                            [this] { duplicateChosen(); }))));
        // Delete (yours, not the current), with its confirmation.
        if (b.user)
        {
            if (armed_ == chosen_)
                col.child(row()
                              .child(grow(pressable(garage_ids::kDelete, "CONFIRM DELETE", "Delete the chosen build for good",
                                                    [this] { deleteChosen(); }).cls("danger")))
                              .child(grow(pressable(garage_ids::kKeep, "KEEP IT", "Do not delete it after all", [this] {
                                  armed_.clear();
                              }))));
            else
                col.child(pressable(garage_ids::kDelete, "DELETE",
                                    "Delete the chosen build from your own; asks once more before it is gone",
                                    [this] { deleteChosen(); }));
        }
        return col;
    }

    Element GarageView::compareBody(BuildContext& cx)
    {
        const Inks ink{ cx.tokens(), look::Palette::of(cx.theme()) };
        const BuildSummary* a = currentBuild();
        const BuildSummary* b = find(compareId_);
        ScopePlot* plot = curves_.get();
        // The plot: the present ScopePlot, placed in the canvas's box and drawn there.
        Element plotPanel = div().flex().basis(fu::pct(56)).shrink0().p(10).pb(8).rounded(look::kRadius).bg(ink.panel())
                                .border(1, ink.edge())
                                .child(canvas([plot](Canvas& c, const Rect& r, const fu::PaintInfo& info) {
                                           plot->setPlace(r, true);
                                           plot->draw(c, *info.theme, false);
                                       })
                                           .id(garage_ids::kCurves).flex1().hFull()
                                           // the plot's own gestures, as the Board gives them today: the cursor and
                                           // its readout under the pointer, the wheel's zoom (Shift: the y axis)
                                           .onMouseMove([plot](const fu::MouseEvent& e) { plot->tick(1.0f, true, false, e.view); })
                                           .onMouseLeave([plot] { plot->tick(1.0f, false, false, {}); })
                                           .onWheel([this, plot](const fu::MouseWheelEvent& w) {
                                               funkgui::WheelEvent we;
                                               we.x = w.view.x;
                                               we.y = w.view.y;
                                               we.dx = w.dx;
                                               we.dy = w.dy;
                                               we.smooth = w.smooth;
                                               we.mods = w.mods;
                                               if (gestures_ != nullptr && plot->wheel(we, *gestures_, 0.0))
                                                   w.preventDefault();
                                           })
                                           .role(funkgui::A11yRole::image).label("Torque and power")
                                           .tooltip("Torque and power against engine speed: this build's solid, the "
                                                    "compared build's dashed"));
        // What differs: the heads, then the rows by section, scrolled.
        const look::Palette pal = look::Palette::of(cx.theme());
        Element heads = div().flex().flexRow().h(26).shrink0()
                            .child(div().basis(fu::pct(46)).shrink0())
                            .child(div().basis(fu::pct(27)).shrink0().flex().flexCol().gap(4)
                                       .child(text(a != nullptr ? a->name : std::string("-")).cls(sheet::cls::caps)
                                                  .textColor(ink.value()).nowrap().ellipsis())
                                       .child(div().w(30).h(2).bg(ink.value())))
                            .child(div().flex1().minW(0).flex().flexCol().gap(4)
                                       .child(text(b != nullptr ? b->name : std::string("-")).cls(sheet::cls::caps)
                                                  .textColor(ink.selected()).nowrap().ellipsis())
                                       .child(canvas([](Canvas& c, const Rect& r, const fu::PaintInfo& info) {
                                                  const look::Palette p = look::Palette::of(*info.theme);
                                                  const float xs[2] = { r.x, r.x + 30.0f }, ys[2] = { r.y + 1.0f, r.y + 1.0f };
                                                  dashedPolyline(c, xs, ys, 2, 2.0f, p.selected, 6.0f, 3.0f);
                                              }).h(2).w(30)));
        (void) pal;
        Element list = div().id(garage_ids::kDiffs).flex1().minH(0).overflowYScroll().lineHeightPx(kDiffWheelRow);
        if (diffs_.empty())
            list.child(text("They are the same build.").cls(sheet::cls::body).textColor(ink.label()).lineHeightNormal());
        std::string section;
        for (const garage::Difference& d : diffs_)
        {
            if (d.section != section)
            {
                section = d.section;
                list.child(text(garage::sectionWord(section)).cls(sheet::cls::caps).textColor(ink.label()).lineHeightNormal().mt(6)
                               .pb(4).mb(4).borderB(1, ink(sheet::tok::grid, pal.grid)));
            }
            list.child(div().flex().flexRow().h(17).shrink0().lineHeightNormal()
                           .child(text(d.label).cls(sheet::cls::body).textColor(ink.text()).nowrap().ellipsis().basis(fu::pct(46)).shrink0()
                                      .pr(8))
                           .child(text(d.a).cls(sheet::cls::body).textColor(ink.value()).nowrap().ellipsis().basis(fu::pct(27)).shrink0()
                                      .pr(8))
                           .child(text(d.b).cls(sheet::cls::body).textColor(ink.value()).nowrap().ellipsis().flex1().minW(0)));
        }
        Element diffPanel = div().flex1().minW(0).flex().flexCol().p(look::kPad).pt(9).rounded(look::kRadius)
                                .bg(ink.panel()).border(1, ink.edge())
                                .child(text("WHAT DIFFERS").cls(sheet::cls::caps).textColor(ink.label()).h(17).shrink0())
                                .child(std::move(heads))
                                .child(std::move(list));
        return div().flex().flexRow().gap(kGap).flex1().minH(0).child(std::move(plotPanel)).child(std::move(diffPanel));
    }

    // ---- contract C -----------------------------------------------------------------------------------------------------
    std::unique_ptr<Workspace> makeGarageViewWorkspace(WorkspaceContext& c)
    {
        // the slot's names; ribbon() as GarageWorkspace's (the Workspace's default)
        class Host final : public ViewWorkspace
        {
        public:
            using ViewWorkspace::ViewWorkspace;
            void shownChanged(bool shown) override { static_cast<GarageView&>(view()).shownChanged(shown); }
        };
        return std::make_unique<Host>(c, ViewWorkspace::Names{ "garage", "GARAGE", {}, true }, std::make_unique<GarageView>(c));
    }

    GarageView* garageViewOf(Workspace& ws)
    {
        auto* host = dynamic_cast<ViewWorkspace*>(&ws);
        return host != nullptr ? dynamic_cast<GarageView*>(&host->view()) : nullptr;
    }
}
