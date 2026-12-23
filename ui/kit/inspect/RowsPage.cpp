// ui/kit/inspect/RowsPage.cpp: see RowsPage.h.
#include "kit/inspect/RowsPage.h"

#include <algorithm>

namespace tee::ui
{
    std::unique_ptr<RowsPage> RowsPage::over(const Outline& outline, FieldDoc& doc, const Units& units, int width, int height)
    {
        int tables = 0, rest = 0;
        for (const OutlineEntry& e : outline)
            if (e.kind == OutlineEntry::Kind::table)
                ++tables;
            else if (e.kind == OutlineEntry::Kind::field || e.kind == OutlineEntry::Kind::result || e.kind == OutlineEntry::Kind::action)
                ++rest;
        if (rest == 0 && tables <= 1)
            return nullptr;                  // a table alone (or nothing of the Spec): the page stays as it is
        return std::make_unique<RowsPage>(doc, units, outline, width, height);
    }

    std::unique_ptr<RowsPage> RowsPage::over(const FieldPage& page, FieldDoc& doc, const Units& units)
    {
        return over(outlineOf(page, doc), doc, units, page.width(), page.height());
    }

    RowsPage::RowsPage(FieldDoc& doc, const Units& units, Outline outline, int width, int height)
        : Board(width, height, 1, 1)
    {
        setTabWraps(false);                  // Tab past the rows: the frame's turn
        for (const OutlineEntry& e : outline)
            if (e.kind == OutlineEntry::Kind::table)
                tables_.push_back({ e.text, e.fields });
            else if (e.kind == OutlineEntry::Kind::absent)
                absent_.push_back(e);
        fields_ = fieldsOf(outline);
        rows_ = &make<FieldInspector>(doc, units, FieldInspector::Style::rows);
        rows_->setOutline(std::move(outline));
        rows_->setOnTable([this](const OutlineEntry& e) {
            if (onTable_)
                onTable_({ e.text, e.fields });
        });
        // A copy of the callback and the id first: the frame may let this page go once the workspace has answered.
        rows_->setOnAction([this](const OutlineEntry& e) {
            if (!onAction_)
                return;
            const std::function<void(const std::string&)> call = onAction_;
            const std::string id = e.value;
            call(id);
        });
    }

    void RowsPage::place(int width, int height, const funkgui::Rect& room)
    {
        room_ = room;
        if (width != this->width() || height != this->height())
            resize(width, height);           // arrange() places the rows
        else
            arrange();
    }

    void RowsPage::arrange()
    {
        rows_->setPlace(room_, !room_.isEmpty());
        bump();
    }

    bool RowsPage::focusFirst()
    {
        setFocus(0);
        return rows_->focusFirst();
    }

    bool RowsPage::focusTable(int field)
    {
        setFocus(0);
        return rows_->focusTable(field);
    }

    bool RowsPage::focusAction(const std::string& id)
    {
        setFocus(0);
        return rows_->focusAction(id);
    }

    void RowsPage::standAs(const FieldInspector::Stand& was, bool focused)
    {
        if (focused)
            setFocus(0);
        rows_->standAs(was);
    }

    bool RowsPage::focusSearch()
    {
        setFocus(0);
        funkgui::KeyEvent e;
        e.key = funkgui::Key::character;
        e.ch = U'f';
        e.mods.ctrl = true;
        return Board::key(e);
    }

    bool RowsPage::key(const funkgui::KeyEvent& e)
    {
        // FG4: F1 on the rows shows the focused row's help (the field's ui::help, its range and default) at once, through
        // the board's F1 (Board::key), whatever row the pointer rests on.
        if (e.key == funkgui::Key::f1 && focus() >= 0)
            rows_->helpOfFocus();
        if (e.key == funkgui::Key::escape && focus() >= 0 && gestures() != nullptr && rows_->key(e, *gestures()))
            return true;
        return Board::key(e);
    }

    uint64_t RowsPage::drawKey() const { return DrawKey{}.mix(rows_->drawKey()).mix(tooltip().drawKey()).h; }
}
