// ui/kit/inspect/FieldInspector.cpp: see FieldInspector.h.
#include "kit/inspect/FieldInspector.h"

#include <funkgui/text/FontService.h>
#include <funkgui/text/TextFit.h>
#include <funkgui/widgets/Scroll.h>

#include "kit/bind/Binding.h"
#include "kit/widgets/Gauge.h"

#include <funkgui/panel/HostServices.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <set>
#include <utility>

namespace tee::ui
{
    namespace
    {
        using funkgui::Align;
        using funkgui::Canvas;
        using funkgui::Col;
        using funkgui::Rect;

        constexpr float kPad = 10.0f;
        constexpr funkgui::TextStyle kLabelText{ 12.0f, 0.3f, 0.03f, false };   // a field's name
        constexpr funkgui::TextStyle kValueText{ 12.0f, 0.0f, 0.0f, false };    // its value
        constexpr funkgui::TextStyle kHeadText{ 10.0f, 2.0f, 0.08f, false };    // a heading
        constexpr float kRefusalLineH = 12.0f;                                   // a refusal's lines, apart
        constexpr float kWrap = 0.62f;                                           // the face's advance, of its px

        std::string lower(std::string s)
        {
            for (char& ch : s)
                ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            return s;
        }

        void textAt(Canvas& c, const std::string& s, float x, float cy, const funkgui::TextStyle& st, Col col, Align a = Align::left)
        {
            c.text(s.c_str(), x, c.capCentreTop(cy, st), st, col, a);
        }

        // `s` broken into lines of at most `chars` characters at spaces.
        std::vector<std::string> wrap(const std::string& s, std::size_t chars)
        {
            std::vector<std::string> out;
            std::string line;
            std::size_t i = 0;
            chars = std::max<std::size_t>(chars, 8);
            while (i < s.size())
            {
                const std::size_t sp = std::min(s.find(' ', i), s.size());
                const std::string word = s.substr(i, sp - i);
                if (!line.empty() && line.size() + 1 + word.size() > chars)
                {
                    out.push_back(line);
                    line.clear();
                }
                line += (line.empty() ? "" : " ") + word;
                i = sp + 1;
            }
            if (!line.empty())
                out.push_back(line);
            return out;
        }

        bool numberKind(const FieldInfo& f) noexcept { return f.kind == FieldKind::number || f.kind == FieldKind::integer; }
        constexpr int kIds = 62;

        // J2 (29 Nov): a page's results, actions and the search's answers for an absent field.
        constexpr funkgui::TextStyle kActionText{ 11.0f, 0.6f, 0.05f, false };   // an action's label (caps, as written)
        constexpr float kResultLineH = 15.0f;                                    // a result's lines, apart
        constexpr float kActionGap = 6.0f;                                       // between the actions of a row

        float widthOf(const std::string& s, const funkgui::TextStyle& st)
        {
            return funkgui::text::width(funkgui::FontService::get().atlas(), s.c_str(), st);
        }

        // `s` broken at spaces into lines no wider than `width` px as drawn in `st` (every word kept).
        std::vector<std::string> measuredLines(const std::string& s, float width, const funkgui::TextStyle& st)
        {
            std::vector<std::string> out;
            std::string line;
            std::size_t i = 0;
            while (i < s.size())
            {
                const std::size_t sp = std::min(s.find(' ', i), s.size());
                const std::string word = s.substr(i, sp - i);
                const std::string tried = line.empty() ? word : line + " " + word;
                if (!line.empty() && widthOf(tried, st) > width)
                {
                    out.push_back(line);
                    line = word;
                }
                else
                    line = tried;
                i = sp + 1;
            }
            if (!line.empty())
                out.push_back(line);
            return out;
        }

        // An action's share of its row's width.
        float actionW(float w, int n) { return (w - 2.0f * kPad - kActionGap * static_cast<float>(n - 1)) / static_cast<float>(std::max(1, n)); }

        // The search's answer for a field the page leaves out: its label (its path when the document has none) and why.
        std::string absentLine(const FieldDoc& doc, const OutlineEntry& e)
        {
            std::string name = e.value;
            if (e.field >= 0)
            {
                const FieldInfo& f = doc.info(e.field);
                name = f.label.empty() ? f.path : f.label;
            }
            return name + ": " + e.text;
        }
    }

    FieldInspector::FieldInspector(uint32_t id, FieldDoc& doc, const Units& units, Style style)
        : Widget(id), doc_(doc), units_(units), style_(style)
    {
    }

    // ---- what it shows -----------------------------------------------------------------------------------------------
    void FieldInspector::setOutline(Outline outline)
    {
        outline_ = std::move(outline);
        headingsOf_.clear();
        for (const OutlineEntry& e : outline_)
            if (e.kind == OutlineEntry::Kind::heading)
                headingsOf_.push_back({ e.text, {} });
            else if (!headingsOf_.empty() && (e.kind == OutlineEntry::Kind::field || e.kind == OutlineEntry::Kind::table))
            {
                auto& under = headingsOf_.back().second;
                if (e.field >= 0)
                    under.push_back(e.field);
                under.insert(under.end(), e.fields.begin(), e.fields.end());
            }
        rebuild();
    }

    void FieldInspector::setSearchable(std::vector<int> fields)
    {
        searchable_ = std::move(fields);
        rebuild();
    }

    void FieldInspector::setCard(std::string title, std::string more)
    {
        card_ = true;
        cardTitle_ = std::move(title);
        cardMore_ = std::move(more);
        layout();
    }

    void FieldInspector::setFilter(std::string text)
    {
        filter_.buffer = std::move(text);
        filter_.caret = static_cast<int>(filter_.buffer.size());
        filter_.allSelected = false;
        scroll_ = shownScroll_ = 0.0f;
        rebuild();
    }

    void FieldInspector::setChangedOnly(bool on)
    {
        changedOnly_ = on;
        scroll_ = shownScroll_ = 0.0f;
        rebuild();
    }

    void FieldInspector::fold(const std::string& heading, bool folded)
    {
        std::erase(folded_, heading);
        std::erase(opened_, heading);
        (folded ? folded_ : opened_).push_back(heading);
        layout();
    }

    bool FieldInspector::matches(int field) const
    {
        const FieldInfo& f = doc_.info(field);
        std::string hay = f.label + " " + f.path + " " + f.group + " " + f.arrayLabel;
        // A heading of the page's own that the field sits under (the lead's ruling, item 8 (4d)): typing a section's
        // name shows its fields, whatever its fields' groups are called.
        for (const auto& [heading, under] : headingsOf_)
            if (std::find(under.begin(), under.end(), field) != under.end())
                hay += " " + heading;
        return wordsIn(hay);
    }

    bool FieldInspector::wordsIn(const std::string& text) const
    {
        const std::string hay = lower(text);
        std::string words = lower(filter_.buffer);
        std::size_t i = 0;
        while (i < words.size())
        {
            const std::size_t sp = std::min(words.find(' ', i), words.size());
            if (sp > i && hay.find(words.substr(i, sp - i)) == std::string::npos)
                return false;
            i = sp + 1;
        }
        return true;
    }

    bool FieldInspector::changed(int field) const
    {
        const FieldInfo& f = doc_.info(field);
        if (f.table())
            return false;
        const double v = doc_.get(field), d = clampTo(f, f.def);
        return std::fabs(v - d) > 1e-9 * (1.0 + std::fabs(d));
    }

    void FieldInspector::rebuild()
    {
        if (!filter_.buffer.empty())
        {
            std::vector<int> found;
            for (const int f : searchable_.empty() ? fieldsOf(outline_) : searchable_)
                if (!doc_.info(f).hidden && matches(f))
                    found.push_back(f);
            filtered_ = outlineOf(doc_, found);
            // A field left out in this state that the search finds and no page shows: its label and why, under NOT
            // SHOWN (a search answers with a reason, never with nothing).
            Outline answers;
            std::set<std::string> said;
            const auto consider = [&](const OutlineEntry& a) {
                if (a.kind != OutlineEntry::Kind::absent || said.count(a.value) != 0)
                    return;
                if (a.field >= 0 && std::find(found.begin(), found.end(), a.field) != found.end())
                    return;                  // a page shows it: found as itself
                bool hit = a.field >= 0 && matches(a.field);
                if (a.field < 0)
                {
                    const std::string hay = lower(a.value), words = lower(filter_.buffer);
                    hit = true;
                    for (std::size_t i = 0; i < words.size();)
                    {
                        const std::size_t sp = std::min(words.find(' ', i), words.size());
                        if (sp > i && hay.find(words.substr(i, sp - i)) == std::string::npos)
                            hit = false;
                        i = sp + 1;
                    }
                }
                if (hit)
                {
                    said.insert(a.value);
                    answers.push_back(a);
                }
            };
            for (const OutlineEntry& a : outline_)
                consider(a);
            for (const OutlineEntry& a : absent_)
                consider(a);
            if (!answers.empty())
            {
                filtered_.push_back({ OutlineEntry::Kind::heading, "NOT SHOWN", -1, {}, {}, {}, {}, false });
                filtered_.insert(filtered_.end(), answers.begin(), answers.end());
            }
        }
        else
        {
            filtered_.clear();               // the page as written; an absent field makes no row
            for (const OutlineEntry& e : outline_)
                if (e.kind != OutlineEntry::Kind::absent)
                    filtered_.push_back(e);
        }
        if (changedOnly_)
        {
            Outline kept;
            for (const OutlineEntry& e : filtered_)
            {
                if (e.kind == OutlineEntry::Kind::field && !changed(e.field))
                    continue;
                if (e.kind == OutlineEntry::Kind::table
                    && std::none_of(e.fields.begin(), e.fields.end(), [&](int f) { return changed(f); }))
                    continue;
                if (e.kind == OutlineEntry::Kind::note || e.kind == OutlineEntry::Kind::result
                    || e.kind == OutlineEntry::Kind::action || e.kind == OutlineEntry::Kind::absent)
                    continue;
                kept.push_back(e);
            }
            Outline tidy;
            for (std::size_t i = 0; i < kept.size(); ++i)
                if (kept[i].kind != OutlineEntry::Kind::heading
                    || (i + 1 < kept.size() && kept[i + 1].kind != OutlineEntry::Kind::heading))
                    tidy.push_back(kept[i]);
            filtered_ = std::move(tidy);
        }
        docSeen_ = doc_.revision();
        layout();
    }

    // ---- layout ------------------------------------------------------------------------------------------------------
    float FieldInspector::headerH() const noexcept
    {
        if (card_)
            return 34.0f;
        return 56.0f;
    }

    Rect FieldInspector::contentRect() const noexcept
    {
        const float top = headerH(), bottom = card_ ? 26.0f : 0.0f;
        return { bounds_.x, bounds_.y + top, bounds_.w, std::max(0.0f, bounds_.h - top - bottom) };
    }

    int FieldInspector::pinnedHeading(Rect& at) const noexcept
    {
        int top = -1;
        for (std::size_t i = 0; i < rows_.size(); ++i)
            if (rows_[i].kind == Row::Kind::heading && rows_[i].rect.y <= shownScroll_ + 0.5f)
                top = static_cast<int>(i);
        if (top < 0 || shownScroll_ <= 0.5f)
            return -1;
        const Row& h = rows_[static_cast<std::size_t>(top)];
        float y = contentRect().y;
        for (std::size_t k = static_cast<std::size_t>(top) + 1; k < rows_.size(); ++k)
            if (rows_[k].kind == Row::Kind::heading)
            {
                y = std::min(y, onScreen(rows_[k].rect).y - h.rect.h);
                break;
            }
        at = { h.rect.x, y, h.rect.w, h.rect.h };
        return top;
    }

    Rect FieldInspector::viewRect() const noexcept
    {
        const Rect c = contentRect();
        Rect pin;
        const float top = pinnedHeading(pin) >= 0 ? std::clamp(pin.bottom(), c.y, c.bottom()) : c.y;
        return { c.x, top, c.w, c.bottom() - top };
    }

    Rect FieldInspector::filterRect() const noexcept
    {
        if (card_)
            return {};
        const float sections = headingsOf_.size() >= 2 ? 36.0f : 0.0f;
        return { bounds_.x + kPad, bounds_.y + 8.0f, bounds_.w - 2.0f * kPad - 96.0f - sections, 26.0f };
    }

    Rect FieldInspector::sectionsRect() const noexcept
    {
        if (card_ || headingsOf_.size() < 2)
            return {};
        return { changedRect().x - 36.0f, bounds_.y + 8.0f, 30.0f, 26.0f };
    }

    std::vector<std::string> FieldInspector::sections() const
    {
        std::vector<std::string> out;
        for (const auto& h : headingsOf_)
            out.push_back(h.first);
        return out;
    }

    bool FieldInspector::goToSection(const std::string& heading)
    {
        if (editing_ >= 0)
        {
            commit();
            if (editing_ >= 0)
                return false;
        }
        filtering_ = false;
        if (!filter_.buffer.empty())
            setFilter({});
        if (changedOnly_)
            setChangedOnly(false);
        fold(heading, false);
        for (std::size_t i = 0; i < rows_.size(); ++i)
            if (rows_[i].kind == Row::Kind::heading && filtered_[static_cast<std::size_t>(rows_[i].entry)].text == heading)
            {
                focus_ = static_cast<int>(i);
                scrollTo(rows_[i].rect.y);   // the heading at the top (it clamps at the content's end)
                return true;
            }
        return false;
    }

    Rect FieldInspector::changedRect() const noexcept
    {
        if (card_)
            return {};
        return { bounds_.right() - kPad - 88.0f, bounds_.y + 8.0f, 88.0f, 26.0f };
    }

    void FieldInspector::setPlace(const Rect& r, bool shown)
    {
        const bool moved = r.w != bounds_.w || r.h != bounds_.h || r.x != bounds_.x || r.y != bounds_.y;
        Widget::setPlace(r, shown);
        if (moved)
            layout();
    }

    void FieldInspector::layout()
    {
        rows_.clear();
        const float x0 = bounds_.x + (card_ ? 4.0f : 0.0f), w = bounds_.w - (card_ ? 8.0f : 0.0f);
        const bool compact = style_ == Style::list;
        float y = 4.0f;
        bool folded = false;
        for (std::size_t i = 0; i < filtered_.size(); ++i)
        {
            const OutlineEntry& e = filtered_[i];
            Row r;
            r.entry = static_cast<int>(i);
            switch (e.kind)
            {
                case OutlineEntry::Kind::heading:
                {
                    const auto in = [&](const std::vector<std::string>& of) { return std::find(of.begin(), of.end(), e.text) != of.end(); };
                    folded = (in(folded_) || (e.folded && !in(opened_))) && filter_.buffer.empty();
                    r.kind = Row::Kind::heading;
                    r.folded = folded;
                    const float h = compact ? 26.0f : 30.0f;
                    r.rect = { x0, y, w, h };
                    y += h;
                    rows_.push_back(r);
                    continue;
                }
                case OutlineEntry::Kind::note:
                {
                    if (folded)
                        continue;
                    r.kind = Row::Kind::note;
                    const std::size_t chars = static_cast<std::size_t>((w - 2.0f * kPad) / (10.0f * kWrap));
                    const float h = 8.0f + 13.0f * static_cast<float>(wrap(e.text, chars).size());
                    r.rect = { x0, y, w, h };
                    y += h;
                    rows_.push_back(r);
                    continue;
                }
                case OutlineEntry::Kind::table:
                {
                    if (folded)
                        continue;
                    r.kind = Row::Kind::table;
                    const float h = compact ? 30.0f : 40.0f;
                    r.rect = { x0, y, w, h };
                    r.value = { x0 + w - kPad - 70.0f, y + (h - 24.0f) * 0.5f, 70.0f, 24.0f };
                    y += h;
                    rows_.push_back(r);
                    continue;
                }
                case OutlineEntry::Kind::result:
                {
                    // Label-less results written one after another (a sentence a page wrote line by line) are one
                    // paragraph: one row, each its own line(s) at the result's leading, not a row's height apart (the
                    // lead's mend, 29 Nov: ENGINE's note under its buttons read as two lines a blank line apart).
                    if (e.text.empty() && i + 1 < filtered_.size() && filtered_[i + 1].kind == OutlineEntry::Kind::result
                        && filtered_[i + 1].text.empty())
                    {
                        std::size_t j = i;
                        while (j + 1 < filtered_.size() && filtered_[j + 1].kind == OutlineEntry::Kind::result && filtered_[j + 1].text.empty())
                            ++j;
                        const std::size_t first = i;
                        i = j;
                        if (folded)
                            continue;
                        r.kind = Row::Kind::result;
                        r.entry = static_cast<int>(first);
                        r.count = static_cast<int>(j - first + 1);
                        float lines = 0.0f;
                        for (std::size_t k = first; k <= j; ++k)
                            lines += static_cast<float>(measuredLines(filtered_[k].value, w - 2.0f * kPad, kValueText).size());
                        const float h = (compact ? 24.0f : 28.0f) + (lines - 1.0f) * kResultLineH;
                        r.rect = { x0, y, w, h };
                        y += h;
                        rows_.push_back(r);
                        continue;
                    }
                    if (folded)
                        continue;
                    r.kind = Row::Kind::result;
                    // One line, the label at the left and the value at the right, when both fit; else the value's lines
                    // under the label.
                    const float inner = w - 2.0f * kPad;
                    const float lw = e.text.empty() ? 0.0f : widthOf(e.text, kLabelText) + 16.0f;
                    float lines = 1.0f;
                    if (lw + widthOf(e.value, kValueText) > inner)
                        lines = (e.text.empty() ? 0.0f : 1.0f)
                                + static_cast<float>(measuredLines(e.value, inner - (e.text.empty() ? 0.0f : kPad), kValueText).size());
                    const float h = (compact ? 24.0f : 28.0f) + (lines - 1.0f) * kResultLineH;
                    r.rect = { x0, y, w, h };
                    y += h;
                    rows_.push_back(r);
                    continue;
                }
                case OutlineEntry::Kind::action:
                {
                    // Actions written one after another share a row.
                    std::size_t j = i;
                    while (j + 1 < filtered_.size() && filtered_[j + 1].kind == OutlineEntry::Kind::action)
                        ++j;
                    const std::size_t first = i;
                    i = j;
                    if (folded)
                        continue;
                    r.kind = Row::Kind::action;
                    r.entry = static_cast<int>(first);
                    r.count = static_cast<int>(j - first + 1);
                    const float bw = actionW(w, r.count);
                    bool two = false;              // a label that does not fit its button takes two lines (never cut)
                    for (std::size_t k = first; k <= j; ++k)
                        two = two || widthOf(filtered_[k].text, kActionText) > bw - 12.0f;
                    const float bh = two ? 38.0f : (compact ? 26.0f : 30.0f);
                    r.rect = { x0, y, w, bh + 10.0f };
                    y += r.rect.h;
                    rows_.push_back(r);
                    continue;
                }
                case OutlineEntry::Kind::absent:
                {
                    if (folded)
                        continue;
                    r.kind = Row::Kind::absent;  // the search's answer (absent entries are in the shown outline only then)
                    const float h = 8.0f + 13.0f * static_cast<float>(measuredLines(absentLine(doc_, e), w - 2.0f * kPad, kWidgetSmall).size());
                    r.rect = { x0, y, w, h };
                    y += h;
                    rows_.push_back(r);
                    continue;
                }
                case OutlineEntry::Kind::field: break;
            }
            if (folded)
                continue;
            r.kind = Row::Kind::field;
            r.field = e.field;
            const FieldInfo& f = doc_.info(e.field);
            const float h = compact ? 30.0f : (numberKind(f) ? 42.0f : 36.0f);
            if (refusedField_ == e.field && !refusal_.empty())
            {
                // The sentence wraps, never cut: a number's first line stands where its bar was, the rest below.
                const float n = static_cast<float>(refusalLines(w - 28.0f).size());
                r.said = !compact && numberKind(f) ? (n - 1.0f) * kRefusalLineH : n * kRefusalLineH + 4.0f;
            }
            r.rect = { x0, y, w, h + r.said };
            const float bw = compact ? 112.0f : 122.0f, bh = compact ? 22.0f : 24.0f;
            if (f.kind == FieldKind::toggle)
                r.value = { x0 + w - kPad - 40.0f, y + (h - 20.0f) * 0.5f, 40.0f, 20.0f };
            else
                r.value = { x0 + w - kPad - bw, y + (compact ? (h - bh) * 0.5f : 5.0f), bw, bh };
            y += h + r.said;
            rows_.push_back(r);
        }
        contentH_ = y + 8.0f;
        refusalLaidField_ = refusedField_;
        refusalLaid_ = refusal_;
        scrollTo(scroll_);
        if (focus_ >= static_cast<int>(rows_.size()))
            focus_ = -1;
    }

    Rect FieldInspector::onScreen(const Rect& r) const noexcept
    {
        const Rect c = contentRect();
        return { r.x, c.y + r.y - shownScroll_, r.w, r.h };
    }

    void FieldInspector::scrollTo(float s)
    {
        const float most = std::max(0.0f, contentH_ - contentRect().h);
        scroll_ = std::clamp(s, 0.0f, most);
    }

    void FieldInspector::keepInView(int row)
    {
        if (row < 0 || row >= static_cast<int>(rows_.size()))
            return;
        // Half a row of the pane kept beyond the focused row at either end (the owner's seat: a row flush on the pane's
        // edge reads as cut); scrollTo clamps at the content's ends.
        const Rect& r = rows_[static_cast<std::size_t>(row)].rect;
        const float h = contentRect().h, sticky = 30.0f, margin = kWheelRowH * 0.5f;
        if (r.y - sticky - margin < scroll_)
            scrollTo(r.y - sticky - margin);
        else if (r.bottom() + margin > scroll_ + h)
            scrollTo(r.bottom() + margin - h);
    }

    int FieldInspector::rowAt(funkgui::Point p) const
    {
        const Rect c = contentRect();
        if (!c.contains(p))
            return -1;
        // The heading pinned at the top while scrolled is drawn over the rows under it: a point on it is the heading's
        // (a press folds it, the pointer over it shows its help), never the row drawn under it (the lead's GO, 10 Dec).
        Rect pin;
        if (const int top = pinnedHeading(pin); top >= 0 && pin.contains(p))
            return top;
        for (std::size_t i = 0; i < rows_.size(); ++i)
            if (onScreen(rows_[i].rect).contains(p))
                return static_cast<int>(i);
        return -1;
    }

    bool FieldInspector::fieldRect(int field, Rect& row, Rect& value) const
    {
        const Rect c = contentRect();
        for (const Row& r : rows_)
            if (r.kind == Row::Kind::field && r.field == field)
            {
                row = onScreen(r.rect);
                value = onScreen(r.value);
                return row.bottom() > c.y && row.y < c.bottom();
            }
        return false;
    }

    int FieldInspector::fieldAt(funkgui::Point p) const
    {
        const int i = rowAt(p);
        return i >= 0 ? rows_[static_cast<std::size_t>(i)].field : -1;
    }

    void FieldInspector::pointerAt(funkgui::Point p)
    {
        if (p.x != pointer_.x || p.y != pointer_.y)
            under_ = fieldAt(p);
        pointer_ = p;
    }

    FieldInspector::Stand FieldInspector::stand() const
    {
        Stand s;
        s.filter = filter_;
        s.changedOnly = changedOnly_;
        s.folded = folded_;
        s.opened = opened_;
        s.focus = focusedField();
        s.action = focusedAction();
        s.pointer = pointer_;
        s.under = under_;
        s.swipeRest = swipeRest_;
        s.searching = filtering_;
        s.typed = editing_;
        s.edit = edit_;
        s.refusal = refusedField_ == editing_ ? refusal_ : std::string();
        const Rect c = contentRect();
        for (const Row& r : rows_)
            if (const Rect at = onScreen(r.rect); r.field >= 0 && at.bottom() > c.y && at.y < c.bottom())
                s.seen.emplace_back(r.field, at.y);
        const float from = c.contains(pointer_) ? pointer_.y : c.y;
        std::stable_sort(s.seen.begin(), s.seen.end(),
                         [&](const auto& a, const auto& b) { return std::fabs(a.second - from) < std::fabs(b.second - from); });
        // (the row under the pointer first of all: its top may be farther than the next row's)
        std::stable_partition(s.seen.begin(), s.seen.end(), [now = fieldAt(pointer_)](const auto& a) { return a.first == now; });
        return s;
    }

    void FieldInspector::standAs(const Stand& was)
    {
        filter_ = was.filter;
        changedOnly_ = was.changedOnly;
        folded_ = was.folded;
        opened_ = was.opened;
        rebuild();
        const auto rowOf = [&](int field) {
            const auto it = std::find_if(rows_.begin(), rows_.end(), [&](const Row& r) { return field >= 0 && r.field == field; });
            return it == rows_.end() ? -1 : static_cast<int>(it - rows_.begin());
        };
        focus_ = rowOf(was.focus);
        if (!was.action.empty())
            focusAction(was.action);
        if (was.typed >= 0 && rowOf(was.typed) >= 0)
        {
            editing_ = was.typed;
            edit_ = was.edit;
            refusal_ = was.refusal;
            refusedField_ = refusal_.empty() ? -1 : editing_;
            layout();                        // (a refused row holds its sentence)
        }
        filtering_ = was.searching;
        for (const auto& [field, top] : was.atTop ? std::vector<std::pair<int, float>>{} : was.seen)
            if (const int i = rowOf(field); i >= 0)
            {
                scrollTo(contentRect().y + rows_[static_cast<std::size_t>(i)].rect.y - top);
                shownScroll_ = scroll_;
                break;
            }
        pointer_ = was.pointer;
        under_ = was.under;
        swipeRest_ = was.swipeRest;
    }

    int FieldInspector::focusedField() const noexcept
    {
        return focus_ >= 0 && focus_ < static_cast<int>(rows_.size()) ? rows_[static_cast<std::size_t>(focus_)].field : -1;
    }

    int FieldInspector::shownFields() const noexcept
    {
        int n = 0;
        for (const OutlineEntry& e : filtered_)
            n += e.kind == OutlineEntry::Kind::field ? 1 : static_cast<int>(e.fields.size());
        return n;
    }

    std::vector<std::string> FieldInspector::refusalLines(float width) const { return measuredLines(refusal_, width, kWidgetSmall); }

    Rect FieldInspector::changedDot(const Row& r, const Rect& at) const
    {
        const bool middle = style_ == Style::list || !numberKind(doc_.info(r.field));
        const float cy = middle ? at.y + (at.h - r.said) * 0.5f : at.y + 16.0f;
        return { at.x + 8.0f - 2.6f, cy - 2.6f, 5.2f, 5.2f };
    }

    // The changed dot's press area on screen: the dot is small; its press is the strip left of the label, the row's
    // first line high (none when the field is at its default: no dot, nothing to press).
    Rect FieldInspector::dotHit(int row) const
    {
        if (row < 0 || row >= static_cast<int>(rows_.size()))
            return {};
        const Row& r = rows_[static_cast<std::size_t>(row)];
        if (r.kind != Row::Kind::field || !changed(r.field))
            return {};
        const Rect dot = changedDot(r, onScreen(r.rect));
        return { dot.x - 5.0f, dot.centreY() - 9.0f, 16.0f, 18.0f };
    }

    bool FieldInspector::focusMarkRect(Rect& mark) const
    {
        if (focus_ < 0 || focus_ >= static_cast<int>(rows_.size()))
            return false;
        const Row& fr = rows_[static_cast<std::size_t>(focus_)];
        const Rect at = onScreen(fr.rect), content = contentRect();
        if (at.bottom() < content.y || at.y > content.bottom())
            return false;
        if (fr.kind == Row::Kind::action)    // the action focused, not its row
        {
            const Rect b = actionRect(focus_, focusPart_);
            mark = { b.x - 2.0f, b.y - 2.0f, b.w + 4.0f, b.h + 4.0f };
            return true;
        }
        mark = { at.x + 1.0f, at.y + 1.0f, at.w - 2.0f, at.h - 2.0f };   // the stroke's centre line
        return true;
    }

    bool FieldInspector::changedDotRect(int field, Rect& dot) const
    {
        for (const Row& r : rows_)
            if (r.kind == Row::Kind::field && r.field == field)
            {
                if (!changed(field))
                    return false;
                dot = changedDot(r, onScreen(r.rect));
                return true;
            }
        return false;
    }

    std::vector<std::string> FieldInspector::refusalShown() const
    {
        for (const Row& r : rows_)
            if (r.kind == Row::Kind::field && r.field == refusedField_)
                return refusalLines(r.rect.w - 28.0f);
        return {};
    }

    void FieldInspector::focusRow(int row)
    {
        focus_ = row;
        keepInView(row);
    }

    bool FieldInspector::moveFocus(int dir)
    {
        int i = focus_;
        for (int k = 0; k < static_cast<int>(rows_.size()); ++k)
        {
            i = i < 0 ? (dir > 0 ? 0 : static_cast<int>(rows_.size()) - 1) : i + dir;
            if (i < 0 || i >= static_cast<int>(rows_.size()))
                return false;
            const Row::Kind kind = rows_[static_cast<std::size_t>(i)].kind;
            if (kind == Row::Kind::field || kind == Row::Kind::table || kind == Row::Kind::heading || kind == Row::Kind::action)
            {
                focusPart_ = 0;              // an action row: the one in force, else its first
                if (kind == Row::Kind::action)
                    for (int part = 0; part < rows_[static_cast<std::size_t>(i)].count; ++part)
                        if (const OutlineEntry* a = actionOf(i, part); a != nullptr && a->lit)
                            focusPart_ = part;
                focusRow(i);
                return true;
            }
        }
        return false;
    }

    bool FieldInspector::focusTable(int field)
    {
        for (std::size_t i = 0; i < rows_.size(); ++i)
            if (rows_[i].kind == Row::Kind::table)
            {
                const std::vector<int>& fs = filtered_[static_cast<std::size_t>(rows_[i].entry)].fields;
                if (std::find(fs.begin(), fs.end(), field) != fs.end())
                {
                    focusRow(static_cast<int>(i));
                    return true;
                }
            }
        return false;
    }

    bool FieldInspector::focusFirst()
    {
        for (std::size_t i = 0; i < rows_.size(); ++i)
            if (rows_[i].kind == Row::Kind::field || rows_[i].kind == Row::Kind::table || rows_[i].kind == Row::Kind::action)
            {
                focus_ = static_cast<int>(i) - 1;   // moveFocus from the row before: an action row's lit action
                return moveFocus(1);
            }
        return false;
    }

    // ---- actions -----------------------------------------------------------------------------------------------------
    const OutlineEntry* FieldInspector::actionOf(int row, int k) const
    {
        if (row < 0 || row >= static_cast<int>(rows_.size()))
            return nullptr;
        const Row& r = rows_[static_cast<std::size_t>(row)];
        if (r.kind != Row::Kind::action || k < 0 || k >= r.count)
            return nullptr;
        return &filtered_[static_cast<std::size_t>(r.entry + k)];
    }

    Rect FieldInspector::rowRect(int row) const
    {
        if (row < 0 || row >= static_cast<int>(rows_.size()))
            return {};
        return onScreen(rows_[static_cast<std::size_t>(row)].rect);
    }

    Rect FieldInspector::actionRect(int row, int k) const
    {
        if (actionOf(row, k) == nullptr)
            return {};
        const Row& r = rows_[static_cast<std::size_t>(row)];
        const float bw = actionW(r.rect.w, r.count);
        return onScreen({ r.rect.x + kPad + static_cast<float>(k) * (bw + kActionGap), r.rect.y + 5.0f, bw, r.rect.h - 10.0f });
    }

    int FieldInspector::actionAt(int row, funkgui::Point p) const
    {
        if (row < 0 || row >= static_cast<int>(rows_.size()) || rows_[static_cast<std::size_t>(row)].kind != Row::Kind::action)
            return -1;
        for (int k = 0; k < rows_[static_cast<std::size_t>(row)].count; ++k)
            if (actionRect(row, k).contains(p))
                return k;
        return -1;
    }

    bool FieldInspector::focusAction(const std::string& id)
    {
        for (std::size_t i = 0; i < rows_.size(); ++i)
            for (int k = 0; k < rows_[i].count; ++k)
                if (const OutlineEntry* a = actionOf(static_cast<int>(i), k); a != nullptr && a->value == id)
                {
                    focusPart_ = k;
                    focusRow(static_cast<int>(i));
                    return true;
                }
        return false;
    }

    std::string FieldInspector::focusedAction() const
    {
        const OutlineEntry* a = actionOf(focus_, focusPart_);
        return a != nullptr ? a->value : std::string();
    }

    // The workspace answers (and the frame may remake the page): the entry is copied first, and nothing of this widget
    // is touched after the call.
    void FieldInspector::press(const OutlineEntry& action)
    {
        if (!onAction_)
            return;
        const OutlineEntry copy = action;
        const std::function<void(const OutlineEntry&)> call = onAction_;
        call(copy);
    }

    // ---- values ------------------------------------------------------------------------------------------------------
    std::string FieldInspector::numberText(int field, double si) const { return valueNumber(doc_.info(field), si, units_); }

    std::string FieldInspector::storedText(int field) const
    {
        const FieldInfo& f = doc_.info(field);
        return f.kind == FieldKind::number ? storedNumber(f, doc_.get(field), units_) : valueText(field);
    }

    std::string FieldInspector::valueText(int field) const
    {
        const FieldInfo& f = doc_.info(field);
        const double v = doc_.get(field);
        if (numberKind(f))
            return numberText(field, v);
        return fieldText(f, v, units_);
    }

    std::string FieldInspector::unitText(int field) const { return valueUnit(doc_.info(field), units_); }

    std::string FieldInspector::rangeText(int field) const { return valueRange(doc_.info(field), units_); }

    void FieldInspector::setValue(int field, double si)
    {
        doc_.beginGesture();
        doc_.set(field, si);
        doc_.endGesture();
    }

    void FieldInspector::toDefault(int field)
    {
        const FieldInfo& f = doc_.info(field);
        setValue(field, clampTo(f, f.def));
    }

    bool FieldInspector::nudge(int field, int dir, bool fine)
    {
        const FieldInfo& f = doc_.info(field);
        const double v = doc_.get(field);
        double to = v;
        switch (f.kind)
        {
            case FieldKind::toggle: to = v >= 0.5 ? 0.0 : 1.0; break;
            case FieldKind::choice:
            case FieldKind::integer: to = clampTo(f, v + dir); break;
            case FieldKind::number: to = plainOf01(f, norm01(f, v) + static_cast<float>(dir) * (fine ? 0.001f : 0.01f)); break;
            default: return false;
        }
        if (to == v)
            return false;
        // The document's own rule (BuildDoc: the host's least stated bore): refused as typing is, its reason said.
        std::string why;
        if (!doc_.accepts(field, to, &why))
        {
            refusal_ = "Out of range: " + why;
            refusedField_ = field;
            return false;
        }
        if (refusedField_ == field)
        {
            refusal_.clear();
            refusedField_ = -1;
        }
        move(field, to);
        return true;
    }

    void FieldInspector::move(int field, double to)
    {
        const double was = doc_.get(field);
        doc_.beginGesture();                 // (nests in the move's own: one step with what goes along)
        doc_.set(field, to);
        if (onMoved_ && doc_.get(field) != was)
            onMoved_(field, was);
        doc_.endGesture();
    }

    bool FieldInspector::beginTyping(int field)
    {
        const FieldInfo& f = doc_.info(field);
        if (f.kind == FieldKind::toggle || f.table())
            return false;
        for (std::size_t i = 0; i < rows_.size(); ++i)
            if (rows_[i].field == field)
            {
                focusRow(static_cast<int>(i));
                editing_ = field;
                // The stored figure, not the rounded one shown at rest, all of it selected (set() selects it): a
                // click and a click away, or Enter, on it untouched writes nothing (commit()).
                edit_.begin(storedText(field));
                refusal_.clear();
                refusedField_ = -1;
                filtering_ = false;
                return true;
            }
        return false;
    }

    // The typed text kept when it is a value within the field's range; else refused, the range said, the typing kept.
    void FieldInspector::commit()
    {
        if (editing_ < 0)
            return;
        const int field = editing_;
        const FieldInfo& f = doc_.info(field);
        // Left as it began: nothing is written, no undo step (the owner's report, 29 Nov: a click on a value and a
        // click away rounded the stored 3.308 to the 3.31 shown).
        if (!edit_.untouched())
        {
            double si = 0.0;
            const ValueRule rule = [this, field](double v, std::string* why) { return doc_.accepts(field, v, why); };
            if (!readValue(f, edit_.text(), units_, rule, si, refusal_))
            {
                refusedField_ = field;
                return;
            }
            move(field, si);
        }
        editing_ = -1;
        refusal_.clear();
        refusedField_ = -1;
    }

    void FieldInspector::openMenu(int field, const Rect& at, funkgui::HostServices& h)
    {
        const FieldInfo& f = doc_.info(field);
        funkgui::MenuRequest m;
        const long now = std::lround(doc_.get(field) - f.min);
        for (std::size_t k = 0; k < f.choices.size(); ++k)
        {
            funkgui::MenuItem it;
            it.id = static_cast<int>(k) + 1;
            it.label = f.choices[k];
            it.radio = true;
            it.checked = static_cast<long>(k) == now;
            m.items.push_back(std::move(it));
        }
        m.anchor = at;
        m.selectedId = static_cast<int>(now) + 1;
        m.minWidth = at.w;
        h.showMenu(m, [this, field](int id) {
            if (id > 0)
                setValue(field, doc_.info(field).min + static_cast<double>(id - 1));
        });
    }

    // ---- time --------------------------------------------------------------------------------------------------------
    void FieldInspector::step(float dt)
    {
        if (doc_.revision() != docSeen_ && changedOnly_ && editing_ < 0 && !scrubbing_ && wheelField_ < 0)
            rebuild();                       // CHANGED holds what is changed now
        docSeen_ = doc_.revision();
        if (refusedField_ != refusalLaidField_ || refusal_ != refusalLaid_)
            layout();                        // a refused row grows to hold its sentence, and shrinks after
        shownScroll_ = funkgui::ease::toward(shownScroll_, scroll_, dt, 0.06f, 0.25f);
        if (wheelField_ >= 0 && (wheelRest_ += std::max(dt, 0.0f)) >= 0.5f)
            closeWheel();                    // the wheel rested: its burst is one undo step
        swipeRest_ = std::min(swipeRest_ + std::max(dt, 0.0f), 1.0f);
    }

    // ---- input -------------------------------------------------------------------------------------------------------
    void FieldInspector::pointerMove(const funkgui::PointerEvent& e)
    {
        pointerAt({ e.x, e.y });
        hoverRow_ = rowAt({ e.x, e.y });
        hoverPart_ = actionAt(hoverRow_, { e.x, e.y });
        hoverDot_ = dotHit(hoverRow_).contains({ e.x, e.y });
        hoverSections_ = sectionsRect().contains({ e.x, e.y });
    }

    funkgui::Cursor FieldInspector::cursorAt(funkgui::Point p) const
    {
        if (scrubbing_)
            return funkgui::Cursor::leftRight;
        if (filterRect().contains(p))
            return funkgui::Cursor::normal;
        if (sectionsRect().contains(p) || changedRect().contains(p))
            return funkgui::Cursor::pointingHand;
        const int i = rowAt(p);
        if (i < 0)
            return funkgui::Cursor::normal;
        const Row& r = rows_[static_cast<std::size_t>(i)];
        if (r.kind == Row::Kind::heading || r.kind == Row::Kind::table || (r.kind == Row::Kind::action && actionAt(i, p) >= 0))
            return funkgui::Cursor::pointingHand;
        if (r.kind != Row::Kind::field)
            return funkgui::Cursor::normal;
        if (dotHit(i).contains(p))           // the changed dot: a press puts the default back
            return funkgui::Cursor::pointingHand;
        const FieldInfo& f = doc_.info(r.field);
        if (numberKind(f) && onScreen(r.value).contains(p))
            return funkgui::Cursor::leftRight;
        return onScreen(r.value).contains(p) ? funkgui::Cursor::pointingHand : funkgui::Cursor::normal;
    }

    FieldInspector::~FieldInspector()
    {
        closePress();
        closeWheel();
    }

    void FieldInspector::closeWheel()
    {
        wheel_.rest();
        if (std::exchange(wheelField_, -1) >= 0)
            doc_.endGesture();
    }

    void FieldInspector::closePress()
    {
        if (std::exchange(pressOpen_, false))
            doc_.endGesture();
    }

    void FieldInspector::pointerDown(const funkgui::PointerEvent& e, funkgui::GestureController&, funkgui::HostServices& h)
    {
        closePress();                        // one whose release never came
        closeWheel();                        // a drag begun now is a step of its own
        const funkgui::Point p{ e.x, e.y };
        pointerAt(p);
        under_ = fieldAt(p);                 // (a press is the hand's own word for where it is)
        pressRow_ = -1;
        scrubbing_ = false;
        if (e.popup)
            return;
        if (filterRect().contains(p))
        {
            if (editing_ >= 0)
                commit();
            filtering_ = true;
            filter_.caret = static_cast<int>(filter_.buffer.size());
            return;
        }
        if (changedRect().contains(p))
        {
            setChangedOnly(!changedOnly_);
            return;
        }
        if (sectionsRect().contains(p))
        {
            funkgui::MenuRequest m;
            const std::vector<std::string> names = sections();
            for (std::size_t k = 0; k < names.size(); ++k)
            {
                funkgui::MenuItem it;
                it.id = static_cast<int>(k) + 1;
                it.label = names[k];
                m.items.push_back(std::move(it));
            }
            m.anchor = sectionsRect();
            m.minWidth = 160.0f;
            h.showMenu(m, [this, names](int id) {
                if (id > 0 && id <= static_cast<int>(names.size()))
                    goToSection(names[static_cast<std::size_t>(id - 1)]);
            });
            return;
        }
        const int i = rowAt(p);
        if (editing_ >= 0 && (i < 0 || rows_[static_cast<std::size_t>(i)].field != editing_))
        {
            commit();                        // a press elsewhere keeps what was typed (or leaves it, refused)
            if (editing_ >= 0)
                editing_ = -1;
        }
        filtering_ = false;
        if (i < 0)
            return;
        const Row& r = rows_[static_cast<std::size_t>(i)];
        if (r.kind == Row::Kind::heading)
        {
            const std::string& t = filtered_[static_cast<std::size_t>(r.entry)].text;
            fold(t, !r.folded);
            return;
        }
        if (r.kind == Row::Kind::table)
        {
            if (onTable_)
                onTable_(filtered_[static_cast<std::size_t>(r.entry)]);
            return;
        }
        if (r.kind == Row::Kind::action)     // pressed on its release over the same action (as a button is)
        {
            const int k = actionAt(i, p);
            if (k >= 0)
            {
                pressAction_ = i;
                pressPart_ = k;
                focus_ = i;
                focusPart_ = k;
            }
            return;
        }
        if (r.kind != Row::Kind::field)
            return;
        focus_ = i;
        if (dotHit(i).contains(p))           // the changed dot: the default back, one undo step
        {
            toDefault(r.field);
            return;
        }
        const FieldInfo& f = doc_.info(r.field);
        const Rect value = onScreen(r.value);
        if (f.kind == FieldKind::toggle)
        {
            setValue(r.field, doc_.get(r.field) >= 0.5 ? 0.0 : 1.0);
            return;
        }
        if (f.kind == FieldKind::choice)
        {
            if (value.contains(p))
                openMenu(r.field, value, h);
            return;
        }
        if (!numberKind(f))
            return;
        if (value.contains(p))
        {
            pressRow_ = i;
            pressAt_ = p;
            press01_ = start01_ = norm01(f, doc_.get(r.field));
            scrubMoved_ = false;
            doc_.beginGesture();             // the drag is one undo step, open at the press as a handle's is: a Shift from
            lost_ = false;
            pressOpen_ = true;               // now on is the scrub's, not the clutch. Empty (a click), it leaves no step
        }
    }

    void FieldInspector::pointerDrag(const funkgui::PointerEvent& e, funkgui::GestureController&)
    {
        if (pressRow_ < 0)
            return;
        lost_ = false;
        const Row& r = rows_[static_cast<std::size_t>(pressRow_)];
        const FieldInfo& f = doc_.info(r.field);
        const float dx = e.x - pressAt_.x;
        if (!scrubbing_)
        {
            if (std::fabs(dx) < 3.0f)
                return;
            if (editing_ >= 0)
                editing_ = -1;
            scrubbing_ = true;
            scrubFine_ = e.mods.shift;       // pressed before the first move, it gears all of the travel
        }
        const float v01 = press01_ + dx / 240.0f * (scrubFine_ ? 0.1f : 1.0f);
        if (e.mods.shift != scrubFine_)
        {
            press01_ = std::clamp(v01, 0.0f, 1.0f);   // in mid-scrub it gears what follows, and what is there stays
            pressAt_ = { e.x, e.y };
            scrubFine_ = e.mods.shift;
        }
        // Back within half a px of where it began: what was there, to the bit, and the field's source with it. Half a px of the
        // fine travel once Shift has left a value of its own: that small change is no return, and stays when Shift is let go of.
        const bool finely = scrubFine_ || press01_ != start01_;
        if (std::fabs(v01 - start01_) < 0.5f / 240.0f * (finely ? 0.1f : 1.0f))
        {
            if (std::exchange(scrubMoved_, false))
                doc_.abandonGesture();       // (the gesture stays open: the scrub may go on)
            return;
        }
        scrubMoved_ = true;
        move(r.field, plainOf01(f, std::clamp(v01, 0.0f, 1.0f)));
    }

    void FieldInspector::keysLost()
    {
        closeWheel();
        lost_ = pressOpen_;
    }

    void FieldInspector::pointerUp(const funkgui::PointerEvent& e, funkgui::GestureController& g)
    {
        if (pressAction_ >= 0)
        {
            const int row = pressAction_, k = pressPart_;
            pressAction_ = pressPart_ = -1;
            const OutlineEntry* a = actionOf(row, k);
            if (a != nullptr && rowAt({ e.x, e.y }) == row && actionAt(row, { e.x, e.y }) == k)
                press(*a);                   // nothing of this widget after it
            return;
        }
        if (pressOpen_ && !lost_)            // (Board::closeGestures ends a press with an empty event, at (0, 0))
            pointerDrag(e, g);               // where the hand let go, whether a move reported it or not
        closePress();                        // before the typing opens
        if (!scrubbing_ && pressRow_ >= 0)
        {
            const Row& r = rows_[static_cast<std::size_t>(pressRow_)];
            if (onScreen(r.value).contains({ e.x, e.y }))
                beginTyping(r.field);       // a click on a value types it
        }
        scrubbing_ = false;
        pressRow_ = -1;
    }

    void FieldInspector::doubleClick(const funkgui::PointerEvent& e, funkgui::GestureController&)
    {
        const int i = rowAt({ e.x, e.y });
        if (i < 0 || rows_[static_cast<std::size_t>(i)].kind != Row::Kind::field)
            return;
        const Row& r = rows_[static_cast<std::size_t>(i)];
        if (!onScreen(r.value).contains({ e.x, e.y }))
            return;
        if (doc_.info(r.field).kind == FieldKind::toggle)
            return;
        // A double-click selects (the lead's ruling, 29 Nov, the owner's report 4.3: "double-click means select
        // everywhere else"): the first click began typing; the second selects the whole value, never resets it. The
        // reset is the changed dot's (a click on it), Delete or Backspace on the row, and a controller's toDefault.
        pressRow_ = -1;                      // the second press's release begins nothing again
        if (editing_ != r.field)
            beginTyping(r.field);
        edit_.selectAll();
    }

    bool FieldInspector::wheel(const funkgui::WheelEvent& e, funkgui::GestureController&, double)
    {
        if (e.dy == 0.0f)
            return false;
        const funkgui::Point p{ e.x, e.y };
        pointerAt(p);
        const int i = rowAt(p);
        if (fieldAt(p) != under_)
            under_ = -1;                     // (another row came: nothing is the wheel's until the pointer moves, not the first come back)
        // A roll of the wheel, or a swipe, that began by scrolling the rows goes on scrolling them until it has rested, whatever
        // slides under it and however the hand trembles.
        const bool scrolling = swipeRest_ < 0.5f;
        if (i >= 0 && editing_ < 0 && !scrolling && rows_[static_cast<std::size_t>(i)].field == under_)
        {
            const Row& r = rows_[static_cast<std::size_t>(i)];
            const bool on = r.kind == Row::Kind::field
                         && onScreen(r.value).contains(p);
            if (on && doc_.info(r.field).kind != FieldKind::toggle)
            {
                if (wheelField_ != r.field)
                {
                    closeWheel();
                    doc_.beginGesture();
                    wheelField_ = r.field;
                }
                wheelRest_ = 0.0f;
                const int k = wheel_.take(e);
                for (int n = 0; n < std::abs(k); ++n)
                    nudge(r.field, k > 0 ? 1 : -1, e.mods.shift);
                return true;
            }
        }
        if (contentH_ > contentRect().h)     // (a list that is all in sight does not move: nothing can come under the pointer)
            swipeRest_ = 0.0f;
        const float before = scroll_;
        scrollTo(scroll_ - funkgui::scroll::wheelPx(e.dy, e.smooth, kWheelRowH));   // as every list scrolls (Scroll.h)
        return scroll_ != before;
    }

    bool FieldInspector::key(const funkgui::KeyEvent& e, funkgui::GestureController& g)
    {
        using funkgui::Key;
        // Cmd or Ctrl + A selects the whole text being typed, in the search box or a value (the owner's report 4.2, as
        // the kit's TextField does: funkgui's LineEdit leaves chords to its owner); the next character replaces it.
        const bool chord = e.key == Key::character && (e.mods.cmd || e.mods.ctrl);
        const bool selectAll = chord && (e.ch == U'a' || e.ch == U'A');
        // Cmd or Ctrl + F puts the keyboard in the search, its text selected (item 8 (4a)): from rest or from typing a
        // value (kept first; refused, it stays). While searching every key is the page's (takesAllKeys).
        if (chord && (e.ch == U'f' || e.ch == U'F') && !card_)
        {
            if (editing_ >= 0)
            {
                commit();
                if (editing_ >= 0)
                    return true;
            }
            filtering_ = true;
            filter_.allSelected = !filter_.buffer.empty();
            filter_.caret = static_cast<int>(filter_.buffer.size());
            return true;
        }
        if (selectAll && (filtering_ || editing_ >= 0))
        {
            if (!filtering_)
            {
                edit_.selectAll();
                return true;
            }
            filter_.allSelected = !filter_.buffer.empty();
            filter_.caret = static_cast<int>(filter_.buffer.size());
            return true;
        }
        if (filtering_)
        {
            if (e.key == Key::escape)
            {
                if (filter_.buffer.empty())
                    filtering_ = false;
                else
                    setFilter({});
                return true;
            }
            if (e.key == Key::enter || e.key == Key::down)
            {
                filtering_ = false;
                for (std::size_t i = 0; i < rows_.size(); ++i)
                    if (rows_[i].kind == Row::Kind::field || rows_[i].kind == Row::Kind::table)
                    {
                        focusRow(static_cast<int>(i));
                        break;
                    }
                return true;
            }
            if (e.key == Key::tab)
            {
                filtering_ = false;
                return false;
            }
            const std::string before = filter_.buffer;
            filter_.key(e, 40);
            if (filter_.buffer != before)
            {
                scroll_ = shownScroll_ = 0.0f;
                rebuild();
            }
            return true;
        }
        if (editing_ >= 0)
        {
            if (e.key == Key::enter)
            {
                if (!e.repeat)                   // FG4: the held Return that opened the value does not commit it
                    commit();
                return true;
            }
            if (e.key == Key::escape)
            {
                editing_ = -1;
                refusal_.clear();
                refusedField_ = -1;
                return true;
            }
            // Tab keeps the value and goes on to the next one typing (Shift+Tab: the one before), past toggles and
            // tables; after the last (or before the first) it goes out of the rows, to the next of the page's own (the
            // lead's ruling on the owner's report, item 9). Refused: it stays, the reason said.
            if (e.key == Key::tab)
            {
                const int from = editing_;
                commit();
                if (editing_ >= 0)
                    return true;
                const int dir = e.mods.shift ? -1 : 1;
                int i = -1;
                for (std::size_t k = 0; k < rows_.size(); ++k)
                    if (rows_[k].kind == Row::Kind::field && rows_[k].field == from)
                        i = static_cast<int>(k);
                for (i += dir; i >= 0 && i < static_cast<int>(rows_.size()); i += dir)
                {
                    const Row& r = rows_[static_cast<std::size_t>(i)];
                    if (r.kind == Row::Kind::field && r.field >= 0 && beginTyping(r.field))
                        return true;
                }
                return false;
            }
            refusal_.clear();
            edit_.key(e);
            return true;
        }
        const int field = focusedField();
        const auto move = [&](int dir) { moveFocus(dir); };
        // FG4 (REV's finding 15): a row acts once a press: a held Return or Space folds, flips, opens or presses once
        // (each act is an undo step or a page), its repeats taken and nothing done.
        if (e.repeat && (e.key == Key::enter || e.key == Key::space))
            return field >= 0 || (focus_ >= 0 && focus_ < static_cast<int>(rows_.size()));
        // A heading folds (Enter, Space, Left folds, Right opens); a table opens (Enter, Space).
        const Row* at = focus_ >= 0 && focus_ < static_cast<int>(rows_.size()) ? &rows_[static_cast<std::size_t>(focus_)] : nullptr;
        if (at != nullptr && at->kind == Row::Kind::heading)
        {
            const std::string heading = filtered_[static_cast<std::size_t>(at->entry)].text;
            const bool folded = at->folded;
            if (e.key == Key::enter || e.key == Key::space || (e.key == Key::left && !folded) || (e.key == Key::right && folded))
            {
                fold(heading, !folded);
                return true;
            }
        }
        if (at != nullptr && at->kind == Row::Kind::table && (e.key == Key::enter || e.key == Key::space))
        {
            if (onTable_)
                onTable_(filtered_[static_cast<std::size_t>(at->entry)]);
            return true;
        }
        // An action row: Left and Right between its actions, Enter or Space presses the one focused.
        if (at != nullptr && at->kind == Row::Kind::action)
        {
            if (e.key == Key::left || e.key == Key::right)
            {
                focusPart_ = std::clamp(focusPart_ + (e.key == Key::right ? 1 : -1), 0, at->count - 1);
                return true;
            }
            if (e.key == Key::enter || e.key == Key::space)
            {
                if (const OutlineEntry* a = actionOf(focus_, focusPart_))
                    press(*a);               // nothing of this widget after it
                return true;
            }
        }
        switch (e.key)
        {
            case Key::down: move(1); return true;
            case Key::up: move(-1); return true;
            case Key::enter:
                if (field < 0)
                    return false;
                if (doc_.info(field).kind == FieldKind::choice)
                {
                    Rect row, value;
                    fieldRect(field, row, value);
                    openMenu(field, value, g.host());
                }
                else if (doc_.info(field).kind == FieldKind::toggle)
                    setValue(field, doc_.get(field) >= 0.5 ? 0.0 : 1.0);
                else
                    beginTyping(field);
                return true;
            case Key::space:
                if (field >= 0 && doc_.info(field).kind == FieldKind::toggle)
                {
                    setValue(field, doc_.get(field) >= 0.5 ? 0.0 : 1.0);
                    return true;
                }
                return field >= 0;
            case Key::left:
            case Key::right:
                if (field < 0)
                    return false;
                doc_.beginGesture();
                nudge(field, e.key == Key::right ? 1 : -1, e.mods.shift);
                doc_.endGesture();
                return true;
            // Home and End: the first row and the last (item 8 (4b); at rest, as Page Up and Down are the driver's).
            case Key::home:
            case Key::end:
                focus_ = -1;
                return moveFocus(e.key == Key::home ? 1 : -1);
            case Key::del:
            case Key::backspace:
                if (field < 0)
                    return false;
                toDefault(field);
                return true;
            case Key::escape:
                if (!filter_.buffer.empty() || changedOnly_)
                {
                    setFilter({});
                    setChangedOnly(false);
                    return true;
                }
                return false;
            case Key::character:
                if (e.ch == '/' && !card_)
                {
                    filtering_ = true;
                    return true;
                }
                if (field >= 0 && ((e.ch >= '0' && e.ch <= '9') || e.ch == '-' || e.ch == '.') && beginTyping(field))
                {
                    edit_.key(e);            // the stored figure is all selected: the digit replaces it
                    return true;
                }
                return false;
            default: return false;
        }
    }

    bool FieldInspector::edit(EditCommand cmd, bool fine)
    {
        using C = EditCommand;
        if (cmd == C::undo || cmd == C::redo)
        {
            closeWheel();                    // so the frame's undo takes it
            return false;                    // the frame's
        }
        if (editing_ >= 0)
        {
            if (cmd == C::back)
            {
                editing_ = -1;               // typing left, as Escape leaves it
                refusal_.clear();
                refusedField_ = -1;
                return true;
            }
            commit();                        // a controller's command after typing: the typing kept, or refused (stays)
            if (editing_ >= 0)
                return true;
        }
        filtering_ = false;
        const Row* at = focus_ >= 0 && focus_ < static_cast<int>(rows_.size()) ? &rows_[static_cast<std::size_t>(focus_)] : nullptr;
        const int field = focusedField();
        switch (cmd)
        {
            case C::rowUp: return moveFocus(-1);
            case C::rowDown: return moveFocus(1);
            case C::valueDown:
            case C::valueUp:
            case C::valueDownCoarse:
            case C::valueUpCoarse:
            {
                if (at != nullptr && at->kind == Row::Kind::action)   // between the actions of the row
                {
                    const int to = std::clamp(focusPart_ + (cmd == C::valueUp || cmd == C::valueUpCoarse ? 1 : -1), 0, at->count - 1);
                    const bool moved = to != focusPart_;
                    focusPart_ = to;
                    return moved;
                }
                if (field < 0)
                    return false;
                const FieldInfo& f = doc_.info(field);
                const int dir = cmd == C::valueUp || cmd == C::valueUpCoarse ? 1 : -1;
                if (f.kind == FieldKind::toggle)   // a switch: up is on, down is off
                {
                    const double to = dir > 0 ? 1.0 : 0.0;
                    if (doc_.get(field) == to)
                        return false;
                    setValue(field, to);
                    return true;
                }
                // A burst is one undo step until it rests (step(): 0.5 s), as the mouse wheel's is.
                if (wheelField_ != field)
                {
                    if (wheelField_ >= 0)
                        doc_.endGesture();
                    doc_.beginGesture();
                    wheelField_ = field;
                }
                wheelRest_ = 0.0f;
                const int n = cmd == C::valueDownCoarse || cmd == C::valueUpCoarse ? 10 : 1;
                bool moved = false;
                for (int k = 0; k < n; ++k)
                    if (nudge(field, dir, fine))
                        moved = true;
                    else
                        break;               // at an end, or refused (said under the row)
                return moved || refusedField_ == field;
            }
            case C::activate:
            {
                if (at == nullptr)
                    return false;
                if (at->kind == Row::Kind::heading)
                {
                    fold(filtered_[static_cast<std::size_t>(at->entry)].text, !at->folded);
                    return true;
                }
                if (at->kind == Row::Kind::table)
                {
                    if (!onTable_)
                        return false;
                    onTable_(filtered_[static_cast<std::size_t>(at->entry)]);
                    return true;
                }
                if (at->kind == Row::Kind::action)
                {
                    const OutlineEntry* a = actionOf(focus_, focusPart_);
                    if (a == nullptr || !onAction_)
                        return false;
                    press(*a);               // nothing of this widget after it
                    return true;
                }
                if (field < 0)
                    return false;
                const FieldInfo& f = doc_.info(field);
                if (f.kind == FieldKind::toggle)
                {
                    setValue(field, doc_.get(field) >= 0.5 ? 0.0 : 1.0);
                    return true;
                }
                if (f.kind == FieldKind::choice)   // the next choice, round to the first after the last
                {
                    const double v = doc_.get(field), to = v + 1.0 > f.max + 1e-9 ? f.min : v + 1.0;
                    std::string why;
                    if (!doc_.accepts(field, to, &why))
                    {
                        refusal_ = "Out of range: " + why;
                        refusedField_ = field;
                        return true;
                    }
                    setValue(field, to);
                    return true;
                }
                return false;                // a number: nudged with value*, not typed from a controller
            }
            case C::back:
                if (focus_ < 0)
                    return false;
                focus_ = -1;
                return true;
            case C::toDefault:
            {
                if (field < 0)
                    return false;
                const FieldInfo& f = doc_.info(field);
                if (doc_.get(field) == clampTo(f, f.def))
                    return false;
                toDefault(field);
                return true;
            }
            case C::changedOnly:
            {
                setChangedOnly(!changedOnly_);
                focus_ = -1;
                if (field >= 0)              // the focus kept on its field where it is still shown
                    for (std::size_t i = 0; i < rows_.size(); ++i)
                        if (rows_[i].kind == Row::Kind::field && rows_[i].field == field)
                        {
                            focusRow(static_cast<int>(i));
                            break;
                        }
                return true;
            }
            default: return false;           // pages, workspaces, undo, redo: the frame's
        }
    }

    void FieldInspector::focusChanged(bool focused)
    {
        if (focused)
            return;
        if (editing_ >= 0)
        {
            commit();
            editing_ = -1;
        }
        filtering_ = false;
    }

    // ---- drawing -----------------------------------------------------------------------------------------------------
    void FieldInspector::drawHeader(Canvas& c, const Look& l) const
    {
        if (card_)
        {
            textAt(c, upper(cardTitle_), bounds_.x + kPad + 4.0f, bounds_.y + 17.0f, kHeadText, l.value);
            c.hairlineH(bounds_.x + 4.0f, c.snapY(bounds_.y + 33.0f), bounds_.w - 8.0f, l.edge);
            if (!cardMore_.empty())
                textAt(c, cardMore_, bounds_.x + kPad + 4.0f, bounds_.bottom() - 13.0f, kWidgetSmall, l.label);
            return;
        }
        const Rect fr = filterRect();
        c.rrect(fr.x, fr.y, fr.w, fr.h, 5.0f, filtering_ ? l.ground : l.face, 1.0f, filtering_ ? l.text : l.edge);
        // a magnifier
        const float mx = fr.x + 13.0f, my = fr.centreY() - 1.0f;
        c.disc(mx, my, 4.5f, kClear, 1.3f, l.label);
        c.segment(mx + 3.2f, my + 3.2f, mx + 6.5f, my + 6.5f, 1.5f, l.label);
        const float tx = fr.x + 26.0f;
        if (filter_.buffer.empty() && !filtering_)
            textAt(c, "Find a field", tx, fr.centreY(), kValueText, l.dim);
        else
        {
            textAt(c, filter_.buffer, tx, fr.centreY(), kValueText, l.value);
            if (filtering_)
            {
                const float cx = tx + c.textWidth(filter_.buffer.substr(0, static_cast<std::size_t>(filter_.caret)).c_str(), kValueText);
                c.segment(cx, fr.y + 6.0f, cx, fr.bottom() - 6.0f, 1.5f, l.accent);
            }
        }
        // SECTIONS: three short lines, a list
        if (const Rect sr = sectionsRect(); sr.w > 0.0f)
        {
            c.rrect(sr.x, sr.y, sr.w, sr.h, 5.0f, l.face, 1.0f, hoverSections_ ? l.text : l.edge);
            for (int k = -1; k <= 1; ++k)
            {
                const float y = sr.centreY() + 5.0f * static_cast<float>(k);
                c.disc(sr.x + 9.0f, y, 1.3f, l.label);
                c.segment(sr.x + 13.0f, y, sr.right() - 8.0f, y, 1.4f, l.label);
            }
        }
        const Rect cr = changedRect();
        int changedCount = 0;
        for (const int f : searchable_.empty() ? fieldsOf(outline_) : searchable_)
            changedCount += changed(f) ? 1 : 0;
        c.rrect(cr.x, cr.y, cr.w, cr.h, 5.0f, changedOnly_ ? l.accentDim : l.face, 1.0f, changedOnly_ ? l.accent : l.edge);
        c.disc(cr.x + 12.0f, cr.centreY(), 3.0f, changedCount > 0 ? l.accent : l.dim);
        textAt(c, "CHANGED " + std::to_string(changedCount), cr.x + 21.0f, cr.centreY(), kWidgetLabel,
               changedOnly_ ? l.value : l.text);
        std::string line;
        const int shown = shownFields();
        if (!filter_.buffer.empty())
            line = shown == 0 ? "NO FIELD MATCHES" : std::to_string(shown) + (shown == 1 ? " FIELD" : " FIELDS") + " MATCH, IN EVERY SECTION";
        else if (changedOnly_)
            line = std::to_string(shown) + " CHANGED FROM THEIR DEFAULTS";
        else
            line = std::to_string(shown) + " FIELDS   TYPE, DRAG OR WHEEL A VALUE";
        textAt(c, fitText(c, line, kWidgetSmall, bounds_.w - 2.0f * kPad), bounds_.x + kPad, bounds_.y + 45.0f, kWidgetSmall, l.dim);
    }

    void FieldInspector::drawHeading(Canvas& c, const Look& l, const Row& r, const Rect& at) const
    {
        const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry)];
        const float cy = at.centreY() + 1.0f, x = at.x + kPad;
        // a chevron: down when open, right when folded
        if (r.folded)
        {
            c.segment(x + 2.0f, cy - 4.0f, x + 6.0f, cy, 1.4f, l.label);
            c.segment(x + 6.0f, cy, x + 2.0f, cy + 4.0f, 1.4f, l.label);
        }
        else
        {
            c.segment(x, cy - 2.0f, x + 4.0f, cy + 2.0f, 1.4f, l.label);
            c.segment(x + 4.0f, cy + 2.0f, x + 8.0f, cy - 2.0f, 1.4f, l.label);
        }
        textAt(c, upper(e.text), x + 16.0f, cy, kHeadText, l.text);
        // how many under it are changed
        int changedHere = 0;
        for (std::size_t k = static_cast<std::size_t>(r.entry) + 1; k < filtered_.size(); ++k)
        {
            const OutlineEntry& o = filtered_[k];
            if (o.kind == OutlineEntry::Kind::heading)
                break;
            changedHere += o.kind == OutlineEntry::Kind::field && changed(o.field) ? 1 : 0;
        }
        if (changedHere > 0)
            textAt(c, std::to_string(changedHere) + " CHANGED", at.right() - kPad, cy, kWidgetSmall, l.accent, Align::right);
        c.hairlineH(at.x + kPad, c.snapY(at.bottom() - 1.0f), at.w - 2.0f * kPad, l.edge);
    }

    void FieldInspector::drawValueBox(Canvas& c, const Look& l, const Row& r, const Rect& box, bool hot) const
    {
        const FieldInfo& f = doc_.info(r.field);
        const bool typing = editing_ == r.field;
        const bool refused = refusedField_ == r.field && !refusal_.empty();
        if (f.kind == FieldKind::toggle)
        {
            const bool on = doc_.get(r.field) >= 0.5;
            c.rrect(box.x, box.y, box.w, box.h, box.h * 0.5f, on ? l.accentDim : l.face, 1.0f, on ? l.accent : l.edge);
            const float k = box.h - 6.0f;
            c.disc(on ? box.right() - 3.0f - k * 0.5f : box.x + 3.0f + k * 0.5f, box.centreY(), k * 0.5f, on ? l.value : l.text);
            return;
        }
        const Col edge = refused ? l.error : typing ? l.text : hot ? l.dim : l.edge;
        c.rrect(box.x, box.y, box.w, box.h, 4.0f, typing ? l.ground : (hot ? l.faceHi : l.face), 1.0f, edge);
        const Canvas::ClipScope clip(c, box.reduced(1.0f));
        if (typing)
        {
            const funkgui::text::LineEdit& line = edit_.line();
            const std::string& s = line.buffer;
            const float tx = box.x + 8.0f;
            if (line.allSelected && !s.empty())
                c.rrect(tx - 2.0f, box.y + 4.0f, c.textWidth(s.c_str(), kValueText) + 4.0f, box.h - 8.0f, 2.0f, l.accentDim);
            textAt(c, s, tx, box.centreY(), kValueText, l.value);
            const float cx = tx + c.textWidth(s.substr(0, static_cast<std::size_t>(std::clamp<int>(line.caret, 0, static_cast<int>(s.size())))).c_str(), kValueText);
            c.segment(cx, box.y + 5.0f, cx, box.bottom() - 5.0f, 1.5f, l.accent);
            return;
        }
        if (f.kind == FieldKind::choice)
        {
            textAt(c, fitText(c, valueText(r.field), kValueText, box.w - 28.0f), box.x + 8.0f, box.centreY(), kValueText, l.value);
            const float cx = box.right() - 11.0f, cy = box.centreY();
            c.segment(cx - 3.5f, cy - 1.5f, cx, cy + 2.0f, 1.3f, l.label);
            c.segment(cx, cy + 2.0f, cx + 3.5f, cy - 1.5f, 1.3f, l.label);
            return;
        }
        // a number, right-aligned, its unit after it in the label's ink
        const std::string unit = unitText(r.field);
        const float uw = unit.empty() ? 0.0f : c.textWidth(unit.c_str(), kWidgetSmall) + 6.0f;
        textAt(c, valueText(r.field), box.right() - 8.0f - uw, box.centreY(), kValueText, l.value, Align::right);
        if (!unit.empty())
            textAt(c, unit, box.right() - 8.0f, box.centreY(), kWidgetSmall, l.label, Align::right);
    }

    void FieldInspector::drawRows(Canvas& c, const Look& l) const
    {
        const Rect content = contentRect();
        const bool compact = style_ == Style::list;
        for (std::size_t i = 0; i < rows_.size(); ++i)
        {
            const Row& r = rows_[i];
            const Rect at = onScreen(r.rect);
            if (at.bottom() < content.y || at.y > content.bottom())
                continue;
            const bool hot = static_cast<int>(i) == hoverRow_;
            switch (r.kind)
            {
                case Row::Kind::heading:
                    if (static_cast<int>(i) == focus_)
                        c.rrect(at.x + 4.0f, at.y + 1.0f, at.w - 8.0f, at.h - 2.0f, 4.0f, l.over(l.edge, 0.55f));
                    drawHeading(c, l, r, at);
                    break;
                case Row::Kind::note:
                {
                    const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry)];
                    const std::size_t chars = static_cast<std::size_t>((at.w - 2.0f * kPad) / (10.0f * kWrap));
                    float y = at.y + 4.0f;
                    for (const std::string& line : wrap(e.text, chars))
                    {
                        c.text(line.c_str(), at.x + kPad, y, kWidgetSmall, l.accent);
                        y += 13.0f;
                    }
                    break;
                }
                case Row::Kind::table:
                {
                    const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry)];
                    if (hot || static_cast<int>(i) == focus_)
                        c.rrect(at.x + 4.0f, at.y + 1.0f, at.w - 8.0f, at.h - 2.0f, 4.0f,
                                static_cast<int>(i) == focus_ ? l.over(l.edge, 0.55f) : l.over(l.edge, 0.35f));
                    std::string what;
                    if (e.widget == "array")
                        what = std::to_string(e.fields.size()) + " VALUES";
                    else if (e.widget == "map" && !e.fields.empty())
                    {
                        const Map16 m = doc_.map(e.fields[0]);
                        what = "MAP " + std::to_string(m.nx) + " X " + std::to_string(m.ny);
                    }
                    else if (!e.fields.empty())
                        what = "CURVE " + std::to_string(doc_.curve(e.fields[0]).n) + " POINTS";
                    textAt(c, fitText(c, e.text, kLabelText, at.w - 190.0f), at.x + 14.0f, at.centreY(), kLabelText, l.text);
                    const Rect v = onScreen(r.value);
                    textAt(c, what, v.x - 10.0f, at.centreY(), kWidgetSmall, l.label, Align::right);
                    c.rrect(v.x, v.y, v.w, v.h, 4.0f, hot ? l.faceHi : l.face, 1.0f, l.edge);
                    textAt(c, "OPEN", v.centreX(), v.centreY(), kWidgetLabel, l.text, Align::centre);
                    break;
                }
                case Row::Kind::field:
                {
                    const FieldInfo& f = doc_.info(r.field);
                    const bool focused = static_cast<int>(i) == focus_;
                    if (focused || hot)
                        c.rrect(at.x + 4.0f, at.y + 1.0f, at.w - 8.0f, at.h - 2.0f, 4.0f,
                                focused ? l.over(l.edge, 0.55f) : l.over(l.edge, 0.3f));
                    if (changed(r.field))
                    {
                        const Rect dot = changedDot(r, at);
                        c.disc(dot.centreX(), dot.centreY(), dot.w * 0.5f, l.accent);
                    }
                    const Rect v = onScreen(r.value);
                    const float labelY = compact || !numberKind(f) ? at.y + (at.h - r.said) * 0.5f : at.y + 16.0f;
                    const std::string label = f.label.empty() ? f.path : f.label;
                    textAt(c, fitText(c, label, kLabelText, v.x - at.x - 26.0f), at.x + 14.0f, labelY, kLabelText,
                           changed(r.field) ? l.value : l.text);
                    drawValueBox(c, l, r, v, hot);
                    if (!compact && numberKind(f))
                    {
                        // where it sits in its range, a tick at its default; or what a refusal said
                        const float x0 = at.x + 14.0f, x1 = v.x - 16.0f, y = at.y + 32.0f;
                        if (refusedField_ == r.field && !refusal_.empty())
                        {
                            float ly = y;
                            for (const std::string& line : refusalLines(at.w - 28.0f))
                            {
                                textAt(c, line, x0, ly, kWidgetSmall, l.error);
                                ly += kRefusalLineH;
                            }
                        }
                        else if (x1 > x0 + 20.0f)
                        {
                            const float t = norm01(f, doc_.get(r.field)), td = norm01(f, clampTo(f, f.def));
                            c.segment(x0, y, x1, y, 2.0f, l.edge);
                            c.segment(x0, y, x0 + (x1 - x0) * t, y, 2.0f, l.dim);
                            const float dx = x0 + (x1 - x0) * td;
                            c.segment(dx, y - 4.0f, dx, y + 4.0f, 1.0f, l.label);
                            c.disc(x0 + (x1 - x0) * t, y, 3.2f, changed(r.field) ? l.value : l.text);
                        }
                    }
                    else if (refusedField_ == r.field && !refusal_.empty())
                    {
                        float ly = at.bottom() - r.said + 2.0f + kRefusalLineH * 0.5f;
                        for (const std::string& line : refusalLines(at.w - 28.0f))
                        {
                            textAt(c, line, at.x + 14.0f, ly, kWidgetSmall, l.error);
                            ly += kRefusalLineH;
                        }
                    }
                    break;
                }
                case Row::Kind::result:
                {
                    if (r.count > 1)                 // a paragraph: each entry's own lines, at the result's leading
                    {
                        float cy = at.y + (compact ? 24.0f : 28.0f) * 0.5f;
                        for (int k = 0; k < r.count; ++k)
                            for (const std::string& line :
                                 measuredLines(filtered_[static_cast<std::size_t>(r.entry + k)].value, at.w - 2.0f * kPad, kValueText))
                            {
                                textAt(c, line, at.x + kPad, cy, kValueText, l.value);
                                cy += kResultLineH;
                            }
                        break;
                    }
                    // Read-only, in the value's neutral ink (a result is not a warning: never the accent a note takes).
                    const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry)];
                    const float inner = at.w - 2.0f * kPad, firstH = compact ? 24.0f : 28.0f;
                    const float lw = e.text.empty() ? 0.0f : widthOf(e.text, kLabelText) + 16.0f;
                    float cy = at.y + firstH * 0.5f;
                    if (!e.text.empty())
                        textAt(c, e.text, at.x + kPad, cy, kLabelText, l.label);
                    if (lw + widthOf(e.value, kValueText) <= inner)
                        textAt(c, e.value, e.text.empty() ? at.x + kPad : at.right() - kPad, cy, kValueText, l.value,
                               e.text.empty() ? Align::left : Align::right);
                    else
                    {
                        const float x = at.x + kPad + (e.text.empty() ? 0.0f : kPad);
                        if (!e.text.empty())
                            cy += kResultLineH;
                        for (const std::string& line : measuredLines(e.value, inner - (e.text.empty() ? 0.0f : kPad), kValueText))
                        {
                            textAt(c, line, x, cy, kValueText, l.value);
                            cy += kResultLineH;
                        }
                    }
                    break;
                }
                case Row::Kind::action:
                {
                    for (int k = 0; k < r.count; ++k)
                    {
                        const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry + k)];
                        const Rect b = actionRect(static_cast<int>(i), k);
                        const bool over = hot && hoverPart_ == k;
                        const Col fill = e.lit ? l.accentDim : (over ? l.over(l.edge, 0.55f) : l.face);
                        c.rrect(b.x, b.y, b.w, b.h, 5.0f, fill, 1.0f, e.lit ? l.accent : l.edge);
                        const std::vector<std::string> lines = measuredLines(e.text, b.w - 12.0f, kActionText);
                        float cy = b.centreY() - 6.5f * static_cast<float>(lines.size() - 1);
                        for (const std::string& line : lines)
                        {
                            textAt(c, line, b.centreX(), cy, kActionText, e.lit ? l.text : l.value, Align::centre);
                            cy += 13.0f;
                        }
                    }
                    break;
                }
                case Row::Kind::absent:
                {
                    // The search's answer for a field left out here: its label and why, in the label's ink.
                    const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry)];
                    float y = at.y + 4.0f;
                    for (const std::string& line : measuredLines(absentLine(doc_, e), at.w - 2.0f * kPad, kWidgetSmall))
                    {
                        c.text(line.c_str(), at.x + kPad, y, kWidgetSmall, l.label);
                        y += 13.0f;
                    }
                    break;
                }
                case Row::Kind::empty: break;
            }
        }
        // The focused row, seen from a driving seat (a controller's): an accent outline round it, at the row's own edge so
        // the changed dot stands clear of it by more than the stroke (no bar at its left: the dot is there).
        Rect mark;
        if (focusMarkRect(mark))
            c.rrect(mark.x, mark.y, mark.w, mark.h, 5.0f, kClear, kFocusStroke, l.accent);
    }

    void FieldInspector::draw(Canvas& c, const funkgui::Theme& th, bool focusRing) const
    {
        const Look l = Look::of(th);
        if (card_)
        {
            // a card beside the part: a shadow, a face, an edge
            c.rrect(bounds_.x + 3.0f, bounds_.y + 5.0f, bounds_.w, bounds_.h, 9.0f, l.over(funkgui::Col{ 0, 0, 0, 255 }, 0.5f));
            c.rrect(bounds_.x, bounds_.y, bounds_.w, bounds_.h, 8.0f, l.over(l.edge, 0.35f), 1.0f, l.dim);
        }
        drawHeader(c, l);
        const Rect content = contentRect();
        {
            const Canvas::ClipScope clip(c, { c.snapX(content.x), c.snapY(content.y), content.w, content.h });
            drawRows(c, l);
            // The heading of what is at the top stays there while its group scrolls under it (pushed up by the next).
            Rect at;
            if (const int top = pinnedHeading(at); top >= 0)
            {
                const Row& h = rows_[static_cast<std::size_t>(top)];
                c.rrect(at.x, at.y, at.w, at.h, 0.0f, card_ ? l.over(l.edge, 0.35f) : l.ground);
                drawHeading(c, l, h, at);
            }
        }
        // a thumb when it scrolls
        if (contentH_ > content.h + 1.0f && content.h > 0.0f)
        {
            const float th_ = std::max(24.0f, content.h * content.h / contentH_);
            const float ty = content.y + (content.h - th_) * (shownScroll_ / (contentH_ - content.h));
            c.rrect(bounds_.right() - 4.0f, ty + 2.0f, 3.0f, th_ - 4.0f, 1.5f, l.dim);
        }
        if (focusRing && focus_ < 0 && !filtering_)
            ring(c, l, bounds_.reduced(2.0f), 6.0f);
    }

    // ---- accessibility and help --------------------------------------------------------------------------------------
    void FieldInspector::accessibility(std::vector<funkgui::A11yItem>& out) const
    {
        funkgui::A11yItem list;
        list.id = id_;
        list.role = funkgui::a11yrole::list;
        list.bounds = bounds_;
        list.title = card_ ? cardTitle_ : "Fields";
        list.value = std::to_string(shownFields()) + " fields";
        // The list's own help, whatever row is hovered or focused (Board gives an item's hover help to its first node
        // where that node has none, and the rows' help() answers for one row: the lead's ruling, 10 Dec, on U5's
        // 2fb9da60). Each row's own sentence stays on its own node.
        list.help = card_ ? "The fields of the part chosen on the stage. A click on a value types it."
                          : "Every field of this page, grouped under its headings. A click on a value types it; Cmd or Ctrl+F "
                            "finds a field by name.";
        out.push_back(list);
        const Rect content = contentRect();
        int k = 0;
        for (std::size_t ri = 0; ri < rows_.size(); ++ri)
        {
            const Row& r = rows_[ri];
            if ((r.kind != Row::Kind::field && r.kind != Row::Kind::result && r.kind != Row::Kind::action
                 && r.kind != Row::Kind::absent)
                || k >= kIds)
                continue;
            const Rect at = onScreen(r.rect);
            if (at.bottom() <= content.y || at.y >= content.bottom())
                continue;
            if (r.kind == Row::Kind::result)   // read-only: its label and its value
            {
                const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry)];
                funkgui::A11yItem it;
                it.id = id_ + 1 + static_cast<uint32_t>(k++);
                it.parent = id_;
                it.bounds = at;
                it.role = funkgui::A11yRole::staticText;
                it.title = e.text;
                it.value = e.value;
                for (int more = 1; more < r.count; ++more)   // a paragraph's lines, read as one text
                    it.value += " " + filtered_[static_cast<std::size_t>(r.entry + more)].value;
                out.push_back(std::move(it));
                continue;
            }
            if (r.kind == Row::Kind::absent)   // the search's answer for a field left out here: what the screen says
            {
                const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry)];
                funkgui::A11yItem it;
                it.id = id_ + 1 + static_cast<uint32_t>(k++);
                it.parent = id_;
                it.bounds = at;
                it.role = funkgui::A11yRole::staticText;
                it.title = e.field >= 0 ? (doc_.info(e.field).label.empty() ? doc_.info(e.field).path : doc_.info(e.field).label)
                                        : e.value;
                it.value = "Not shown here: " + e.text;
                it.description = e.value;
                out.push_back(std::move(it));
                continue;
            }
            if (r.kind == Row::Kind::action)   // each a button, checked when in force
            {
                for (int a = 0; a < r.count && k < kIds; ++a)
                {
                    const OutlineEntry& e = filtered_[static_cast<std::size_t>(r.entry + a)];
                    funkgui::A11yItem it;
                    it.id = id_ + 1 + static_cast<uint32_t>(k++);
                    it.parent = id_;
                    it.bounds = actionRect(static_cast<int>(ri), a);
                    it.role = funkgui::A11yRole::button;
                    it.title = e.text;
                    it.help = e.help;
                    it.checkable = true;
                    it.checked = e.lit;
                    out.push_back(std::move(it));
                }
                continue;
            }
            const FieldInfo& f = doc_.info(r.field);
            funkgui::A11yItem it;
            it.id = id_ + 1 + static_cast<uint32_t>(k++);
            it.parent = id_;
            it.bounds = at;
            it.title = f.label.empty() ? f.path : f.label;
            it.help = f.help;
            it.value = valueText(r.field) + (unitText(r.field).empty() ? "" : " " + unitText(r.field));
            if (f.kind == FieldKind::toggle)
            {
                it.role = funkgui::A11yRole::toggleButton;
                it.checkable = true;
                it.checked = doc_.get(r.field) >= 0.5;
            }
            else if (f.kind == FieldKind::choice)
                it.role = funkgui::A11yRole::comboBox;
            else
            {
                it.role = funkgui::A11yRole::slider;
                it.v = norm01(f, doc_.get(r.field));
                it.step = 0.01;
            }
            out.push_back(std::move(it));
        }
    }

    bool FieldInspector::a11yAction(uint32_t id, funkgui::A11yAction a, double v, funkgui::GestureController&)
    {
        if (id <= id_)
            return false;
        const Rect content = contentRect();
        int k = 0;
        for (std::size_t ri = 0; ri < rows_.size(); ++ri)
        {
            const Row& r = rows_[ri];
            if (r.kind != Row::Kind::field && r.kind != Row::Kind::result && r.kind != Row::Kind::action)
                continue;
            const Rect at = onScreen(r.rect);
            if (at.bottom() <= content.y || at.y >= content.bottom())
                continue;
            if (r.kind == Row::Kind::result)   // as accessibility() numbers them
            {
                ++k;
                continue;
            }
            if (r.kind == Row::Kind::action)
            {
                for (int part = 0; part < r.count; ++part)
                    if (id_ + 1 + static_cast<uint32_t>(k++) == id)
                    {
                        if (a != funkgui::A11yAction::press && a != funkgui::A11yAction::toggle)
                            return false;
                        const OutlineEntry* e = actionOf(static_cast<int>(ri), part);
                        if (e == nullptr || !onAction_)
                            return false;
                        press(*e);           // nothing of this widget after it
                        return true;
                    }
                continue;
            }
            if (id_ + 1 + static_cast<uint32_t>(k++) != id)
                continue;
            const FieldInfo& f = doc_.info(r.field);
            switch (a)
            {
                case funkgui::A11yAction::increment:
                case funkgui::A11yAction::decrement:
                    doc_.beginGesture();
                    nudge(r.field, a == funkgui::A11yAction::increment ? 1 : -1, false);
                    doc_.endGesture();
                    return true;
                case funkgui::A11yAction::setValue: move(r.field, plainOf01(f, static_cast<float>(v))); return true;
                case funkgui::A11yAction::toggle:
                case funkgui::A11yAction::press:
                    if (f.kind == FieldKind::toggle)
                        setValue(r.field, doc_.get(r.field) >= 0.5 ? 0.0 : 1.0);
                    else
                        beginTyping(r.field);
                    return true;
                default: return false;
            }
        }
        return false;
    }

    int FieldInspector::helpPart() const
    {
        if (hoverSections_)
            return 1 << 29;
        const int row = hoverRow_ >= 0 ? hoverRow_ : focus_;
        if (row < 0)
            return 0;
        const int part = hoverRow_ >= 0 ? hoverPart_ : focusPart_;
        const bool action = row < static_cast<int>(rows_.size()) && rows_[static_cast<std::size_t>(row)].kind == Row::Kind::action;
        if (hoverRow_ >= 0 && hoverDot_)    // the changed dot says the default
            return row * 8 + 7;
        return row * 8 + 1 + (action ? std::max(0, part) : 0);   // each action of a row its own help
    }

    bool FieldInspector::help(std::string& title, std::string& body, Rect& anchor) const
    {
        if (hoverSections_)
        {
            title = "SECTIONS";
            body = "Go to a section of this page: a menu of its headings. The pick shows the whole page and puts the "
                   "heading at the top.";
            anchor = sectionsRect();
            return true;
        }
        const int row = hoverRow_ >= 0 ? hoverRow_ : focus_;
        if (row < 0 || row >= static_cast<int>(rows_.size()) || editing_ >= 0)
            return false;
        // An action: what pressing it does (its help=, a full stop after it), as a field's help says what it is.
        if (rows_[static_cast<std::size_t>(row)].kind == Row::Kind::action)
        {
            const int k = hoverRow_ >= 0 ? hoverPart_ : focusPart_;
            const OutlineEntry* a = actionOf(row, k);
            if (a == nullptr || a->help.empty())
                return false;
            std::string said = a->help;
            while (!said.empty() && said.back() == ' ')
                said.pop_back();
            if (said.empty())                // a help= of spaces says nothing
                return false;
            if (said.back() != '.' && said.back() != '!' && said.back() != '?' && said.back() != ':')
                said += '.';
            title = a->text;
            body = said;
            anchor = actionRect(row, k);
            return true;
        }
        if (rows_[static_cast<std::size_t>(row)].kind != Row::Kind::field)
            return false;
        // The changed dot: what a press on it does, and that one Undo takes a slip back.
        if (hoverRow_ == row && hoverDot_)
        {
            const Row& dr = rows_[static_cast<std::size_t>(row)];
            const FieldInfo& df = doc_.info(dr.field);
            const std::string def = numberKind(df) ? numberText(dr.field, clampTo(df, df.def)) + (unitText(dr.field).empty() ? "" : " " + unitText(dr.field))
                                                   : fieldText(df, df.def, units_);
            title = df.label.empty() ? df.path : df.label;
            body = "Changed. A click here puts it back to the default, " + def + ". One Undo takes that back.";
            anchor = dotHit(row);
            return true;
        }
        const Row& r = rows_[static_cast<std::size_t>(row)];
        const FieldInfo& f = doc_.info(r.field);
        title = f.label.empty() ? f.path : f.label;
        std::string facts;
        if (f.kind == FieldKind::choice || numberKind(f))
            facts = "Range " + rangeText(r.field) + ", default " + (numberKind(f) ? numberText(r.field, clampTo(f, f.def)) + (unitText(r.field).empty() ? "" : " " + unitText(r.field))
                                                                                       : fieldText(f, f.def, units_)) + ".";
        else
            facts = std::string("Default ") + (f.def >= 0.5 ? "on." : "off.");
        // The help and the facts as two sentences: a full stop after the help when it has none.
        std::string help = f.help;
        while (!help.empty() && help.back() == ' ')
            help.pop_back();
        if (!help.empty() && help.back() != '.' && help.back() != '!' && help.back() != '?' && help.back() != ':')
            help += '.';
        body = help.empty() ? facts : help + " " + facts;
        // The stored figure when the row shows it rounded (3.31 for a stored 3.308): said, as typing begins with it.
        // A value may be typed in any unit of its quantity ("73 mm" into a field shown in inches): said, with the units.
        if (f.kind == FieldKind::number && f.quantity != Quantity::none && unitsOf(f.quantity).size() > 1)
        {
            std::string names;
            for (const Unit& u : unitsOf(f.quantity))
                names += (names.empty() ? "" : ", ") + std::string(u.name);
            body += " Type it in any of " + names + ".";
        }
        // Only when the rounding lost something: "10.00" for a stored 10 says it whole.
        if (f.kind == FieldKind::number)
        {
            double shownBack = 0.0;
            const std::string shown = valueText(r.field);
            const bool whole = f.quantity != Quantity::none ? units_.parse(f.quantity, shown, shownBack)
                                                           : (shownBack = std::strtod(shown.c_str(), nullptr), true);
            if (!whole || shownBack != doc_.get(r.field))
                body += " Stored: " + storedText(r.field) + (unitText(r.field).empty() ? "" : " " + unitText(r.field)) + ".";
        }
        anchor = onScreen(r.rect);
        return true;
    }

    uint64_t FieldInspector::drawKey() const
    {
        return DrawKey{}.mix(doc_.revision()).mix(scroll_).mix(focus_).mix(hoverRow_).mix(editing_).mix(edit_.text())
            .mix(edit_.line().caret).mix(filter_.buffer).mix(changedOnly_).mix(refusal_).mix(filtering_).mix(hoverPart_).mix(focusPart_).mix(hoverDot_).mix(hoverSections_).h;
    }
}
