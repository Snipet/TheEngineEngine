// tests/ui/InspectTests.inc: J2's inspector designs (25 Nov; ui/kit/inspect/) over the made-up Spec, on a Board: what
// each does with the pointer, the wheel and the keys. Their pictures on the real Spec, in the real frame, are
// tee-ui-build-tests build.inspect.pictures (out/ui/inspect/). Included by Tests.cpp.

    // A FieldInspector of `style` over the made-up document's sections, on a board.
    struct InspectRig
    {
        tee::ui::MemoryDoc doc{ tee::test::mockFields() };
        tee::ui::Units units;
        tee::ui::Board board{ 600, 900 };
        tee::test::GestureWatch watch{ board, doc, [](const std::string& w) { CHECK_MSG(false, w); } };
        funkgui::HeadlessHost host{ watch, 0, 2.0f };
        tee::ui::FieldInspector* col = nullptr;
        tee::test::GestureWatch::End end;                // last: no script leaves a gesture open (GestureWatch.h)

        explicit InspectRig(tee::ui::FieldInspector::Style style, std::vector<std::string> sections = { "engine", "boost" })
        {
            col = &board.make<tee::ui::FieldInspector>(doc, units, style);
            std::vector<int> fields;
            for (const std::string& s : sections)
                for (const int f : tee::ui::sectionFields(doc, s))
                    fields.push_back(f);
            col->setOutline(tee::ui::outlineOf(doc, fields));
            std::vector<int> all;
            for (int f = 0; f < doc.count(); ++f)
                all.push_back(f);
            col->setSearchable(all);
            col->setPlace({ 20, 20, 340, 820 }, true);
            host.tick(10);
            end.of(watch);
        }
        int f(const char* path) const { return doc.find(path); }
        double value(const char* path) const { return doc.get(doc.find(path)); }
        funkgui::Rect valueBox(const char* path) const
        {
            funkgui::Rect row, value;
            col->fieldRect(f(path), row, value);
            return value;
        }
    };

    // Design 1: a value typed within its range is kept (one undo step), in another unit too; out of its range it is
    // refused, the range said, and nothing moves; a choice is typed by its name.
    TEST(testInspectType, "inspect.type")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        const funkgui::Rect b = rig.valueBox("boost.level");
        CHECK(b.w > 0.0f);
        const int steps = rig.doc.steps();
        rig.host.click(b.centreX(), b.centreY());
        CHECK_MSG(rig.col->typing() && rig.col->typed() == "80", rig.col->typed());   // the stored figure, not "80.0"
        TYPE_TEXT(rig.host, "125\n");
        CHECK_NEAR(rig.value("boost.level"), 125e3, 1e-6);
        CHECK(!rig.col->typing() && rig.doc.steps() == steps + 1);
        rig.host.click(b.centreX(), b.centreY());
        TYPE_TEXT(rig.host, "1 bar\n");                 // another unit of the quantity, named
        CHECK_NEAR(rig.value("boost.level"), 100e3, 1e-6);
        rig.host.click(b.centreX(), b.centreY());
        TYPE_TEXT(rig.host, "900\n");                    // past 200 kPa: refused, not clamped
        CHECK(rig.col->typing());
        CHECK_MSG(rig.col->refusal() == "Out of range: 0.0 to 200.0 kPa", rig.col->refusal());
        CHECK_NEAR(rig.value("boost.level"), 100e3, 1e-6);
        PRESS_KEYS(rig.host, "escape");
        CHECK(!rig.col->typing() && rig.col->refusal().empty());
        // An integer refuses a fraction; a choice takes its name.
        const funkgui::Rect cyl = rig.valueBox("engine.cylinders");
        rig.host.click(cyl.centreX(), cyl.centreY());
        TYPE_TEXT(rig.host, "6.5\n");
        CHECK(rig.col->refusal().find("A whole number") == 0 && rig.value("engine.cylinders") == 8.0);
        PRESS_KEYS(rig.host, "backspace,backspace,return");
        CHECK(rig.value("engine.cylinders") == 6.0);
        CHECK(rig.col->beginTyping(rig.f("engine.layout")));
        TYPE_TEXT(rig.host, "v12\n");
        CHECK(rig.value("engine.layout") == 5.0);
        rig.doc.undo();
        CHECK(rig.value("engine.layout") == 3.0);
        // A document's own rule beyond the range (FieldDoc::accepts; BuildDoc's: the host's least stated bore): refused as
        // a value out of range is, its reason said under the row, the typing kept; another value taken.
        {
            struct Refusing final : tee::ui::FieldDoc
            {
                tee::ui::MemoryDoc& m;
                explicit Refusing(tee::ui::MemoryDoc& d) : m(d) {}
                int count() const override { return m.count(); }
                const tee::ui::FieldInfo& info(int i) const override { return m.info(i); }
                double get(int i) const override { return m.get(i); }
                void set(int i, double si) override { m.set(i, si); }
                tee::ui::Curve16 curve(int i) const override { return m.curve(i); }
                void setCurve(int i, const tee::ui::Curve16& c) override { m.setCurve(i, c); }
                tee::ui::Map16 map(int i) const override { return m.map(i); }
                void setMap(int i, const tee::ui::Map16& v) override { m.setMap(i, v); }
                void beginGesture() override { m.beginGesture(); }
                void endGesture() override { m.endGesture(); }
                bool gestureOpen() const override { return m.gestureOpen(); }
                bool abandonGesture() override { return m.abandonGesture(); }
                std::uint64_t revision() const override { return m.revision(); }
                bool accepts(int i, double si, std::string* why) const override
                {
                    if (m.info(i).path != "boost.level" || std::fabs(si - 150e3) > 1.0)
                        return true;
                    if (why != nullptr)
                        *why = "not 150 kPa, for the test";
                    return false;
                }
            };
            tee::ui::MemoryDoc mem(tee::test::mockFields());
            Refusing doc(mem);
            tee::ui::Board board{ 600, 900 };
            funkgui::HeadlessHost host{ board, 0, 1.0f };
            tee::ui::FieldInspector& col = board.make<tee::ui::FieldInspector>(doc, rig.units, tee::ui::FieldInspector::Style::rows);
            col.setOutline(tee::ui::outlineOf(doc, tee::ui::sectionFields(doc, "boost")));
            col.setPlace({ 20, 20, 340, 820 }, true);
            host.tick(2);
            const int boost = doc.find("boost.level");
            funkgui::Rect r, v;
            CHECK(col.fieldRect(boost, r, v));
            const double was = doc.get(boost);
            host.click(v.centreX(), v.centreY());
            PRESS_KEYS(host, "backspace,backspace,backspace,backspace,backspace,1,5,0,return");
            CHECK(col.typing() && col.typed() == "150");
            CHECK_MSG(col.refusal() == "Out of range: not 150 kPa, for the test", col.refusal());
            CHECK(doc.get(boost) == was);
            PRESS_KEYS(host, "backspace,1,return");
            CHECK(!col.typing() && col.refusal().empty());
            CHECK_NEAR(doc.get(boost), 151e3, 1e-6);
        }
        return 0;
    }

    // A drag sideways scrubs (one step), the wheel nudges (a burst one step), a double-click selects, never resets.
    TEST(testInspectScrub, "inspect.scrub")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        const funkgui::Rect b = rig.valueBox("boost.level");
        int steps = rig.doc.steps();
        rig.host.drag(b.centreX(), b.centreY(), b.centreX() + 60.0f, b.centreY(), 10);   // a quarter of 240 px
        CHECK_NEAR(rig.value("boost.level"), 80e3 + 0.25 * 200e3, 1.0);
        CHECK(rig.doc.steps() == steps + 1 && !rig.col->typing());
        steps = rig.doc.steps();
        for (int i = 0; i < 3; ++i)
            rig.host.wheel(b.centreX(), b.centreY(), 1.0f);
        CHECK_NEAR(rig.value("boost.level"), 130e3 + 3 * 2e3, 1.0);   // a hundredth of the travel a notch
        rig.host.tick(60);                                // the wheel rests: its burst closes
        CHECK(rig.doc.steps() == steps + 1);
        // A double-click selects the value (it no longer resets: the lead's ruling, 29 Nov; the reset is inspect.reset's).
        const double before = rig.value("boost.level");
        rig.host.doubleClick(b.centreX(), b.centreY());
        CHECK(rig.value("boost.level") == before && rig.col->typing() && rig.doc.steps() == steps + 1);
        PRESS_KEYS(rig.host, "escape");
        // The scrub's gesture opens at the press (a Shift pressed then is the scrub's, not the clutch) and closes empty on a click.
        steps = rig.doc.steps();
        rig.host.press(b.centreX(), b.centreY());
        CHECK(rig.doc.depth() == 1);
        rig.host.release();
        CHECK(rig.doc.depth() == 0 && rig.col->typing() && rig.doc.steps() == steps);
        PRESS_KEYS(rig.host, "escape");
        rig.host.doubleClick(b.centreX(), b.centreY());
        CHECK(rig.doc.depth() == 0 && rig.col->typing());
        PRESS_KEYS(rig.host, "escape");
        // Shift gears ten to one what follows it: in mid-scrub the value there stays, both ways.
        {
            const auto to = [&](float dx, bool shift) {
                funkgui::PointerEvent e;
                e.x = b.centreX() + dx;
                e.y = b.centreY();
                e.mods.shift = shift;
                rig.board.pointerDrag(e);
            };
            const double at = rig.value("boost.level");
            rig.host.press(b.centreX(), b.centreY());
            to(24, false);                                // a tenth of the travel: 20 kPa
            CHECK_NEAR(rig.value("boost.level"), at + 20e3, 1.0);
            to(24, true);
            CHECK_NEAR(rig.value("boost.level"), at + 20e3, 1.0);
            to(48, true);
            CHECK_NEAR(rig.value("boost.level"), at + 22e3, 1.0);
            to(48, false);
            CHECK_NEAR(rig.value("boost.level"), at + 22e3, 1.0);
            to(36, false);
            CHECK_NEAR(rig.value("boost.level"), at + 12e3, 1.0);
            funkgui::PointerEvent up;                     // (the host's own release is where its last move was)
            up.x = b.centreX() + 36;
            up.y = b.centreY();
            rig.board.pointerUp(up);
            rig.host.press(b.centreX(), b.centreY());
            to(24, true);                                 // before the first move: all of the travel
            CHECK_NEAR(rig.value("boost.level"), at + 14e3, 1.0);
            to(0, true);
            CHECK_NEAR(rig.value("boost.level"), at + 12e3, 1.0);
            rig.host.release();
        }
        // "Back where it began" is judged by the hand's own step now, half a px: a small change made with Shift is no return, not
        // while Shift is down and not when it is let go of before the hand. And a scrub that has been back once knows, out
        // again, that it has written.
        {
            const auto to = [&](float dx, bool shift, bool up = false) {
                funkgui::PointerEvent e;
                e.x = b.centreX() + dx;
                e.y = b.centreY();
                e.mods.shift = shift;
                up ? rig.board.pointerUp(e) : rig.board.pointerDrag(e);
            };
            const double px = 200e3 / 240.0;              // a px of the hand's travel, Pa
            double was = rig.value("boost.level");
            for (const bool shiftFirst : { false, true })   // which is let go of first
            {
                steps = rig.doc.steps();
                rig.host.press(b.centreX(), b.centreY());
                to(-6, true);
                to(-3, true);                             // three px, a tenth each: under a coarse half px
                CHECK_NEAR(rig.value("boost.level"), was - 0.3 * px, 1.0);
                if (shiftFirst)
                    to(-3, false);
                CHECK_MSG(std::fabs(rig.value("boost.level") - (was - 0.3 * px)) < 1.0, "Shift let go of took a small change back");
                to(-3, !shiftFirst, true);
                CHECK_NEAR(rig.value("boost.level"), was - 0.3 * px, 1.0);
                CHECK(rig.doc.steps() == steps + 1 && rig.doc.depth() == 0);
                was = rig.value("boost.level");
            }
            steps = rig.doc.steps();
            rig.host.press(b.centreX(), b.centreY());
            for (const float out : { -20.0f, -30.0f })
            {
                to(out, false);
                CHECK(rig.value("boost.level") != was);
                to(0, false);
                CHECK_MSG(rig.value("boost.level") == was, "back at the start it is not what was there");
            }
            to(0, false, true);
            CHECK(rig.doc.steps() == steps && rig.doc.depth() == 0);
        }
        // Where the hand lets go is written, in the same step, with a move before it or none; a press the window takes away
        // (Board::closeGestures: an empty event at (0, 0)) keeps the last real move's value, and types nothing.
        {
            const auto at = [&](float dx) {
                funkgui::PointerEvent e;
                e.x = b.centreX() + dx;
                e.y = b.centreY();
                return e;
            };
            for (const bool moved : { true, false })
            {
                const double was = rig.value("boost.level");
                steps = rig.doc.steps();
                rig.host.press(b.centreX(), b.centreY());
                if (moved)
                    rig.board.pointerDrag(at(12));
                rig.board.pointerUp(at(24));
                CHECK_NEAR(rig.value("boost.level"), was + 20e3, 1.0);
                CHECK(rig.doc.steps() == steps + 1 && rig.doc.depth() == 0 && !rig.col->typing());
            }
            const double was = rig.value("boost.level");
            steps = rig.doc.steps();
            rig.host.press(b.centreX(), b.centreY());
            rig.board.pointerDrag(at(12));
            rig.board.closeGestures();
            CHECK_NEAR(rig.value("boost.level"), was + 10e3, 1.0);
            CHECK(rig.doc.steps() == steps + 1 && rig.doc.depth() == 0);
            rig.host.press(b.centreX(), b.centreY());
            rig.board.closeGestures();
            CHECK_NEAR(rig.value("boost.level"), was + 10e3, 1.0);
            CHECK(rig.doc.depth() == 0 && !rig.col->typing());
        }
        // A press whose release never came leaves no gesture open behind the next.
        {
            funkgui::PointerEvent e;
            e.x = b.centreX();
            e.y = b.centreY();
            rig.board.pointerDown(e);
            rig.board.pointerDown(e);
            CHECK(rig.doc.depth() == 1);
            rig.board.closeGestures();
            CHECK(rig.doc.depth() == 0);
        }
        // The wheel, then a scrub before the wheel has rested: two steps.
        {
            const double was = rig.value("boost.level");
            steps = rig.doc.steps();
            rig.host.wheel(b.centreX(), b.centreY(), 1.0f);
            const double stepped = rig.value("boost.level");
            CHECK(stepped != was && rig.doc.depth() == 1);
            rig.host.drag(b.centreX(), b.centreY(), b.centreX() - 24.0f, b.centreY(), 4);
            CHECK(rig.doc.steps() == steps + 2 && rig.doc.depth() == 0);
            rig.doc.undo();
            CHECK_NEAR(rig.value("boost.level"), stepped, 1e-6);
        }
        // A switch flips on a click.
        const funkgui::Rect sw = rig.valueBox("boost.blowOff");
        rig.host.click(sw.centreX(), sw.centreY());
        CHECK(rig.value("boost.blowOff") == 0.0);
        return 0;
    }

    // The filter finds across the workspace (every section); CHANGED shows what is off its default; a heading folds.
    TEST(testInspectFilter, "inspect.filter")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        const int all = rig.col->shownFields();
        CHECK(all == static_cast<int>(tee::ui::sectionFields(rig.doc, "engine").size() + tee::ui::sectionFields(rig.doc, "boost").size()));
        rig.host.click(rig.col->filterRect().centreX(), rig.col->filterRect().centreY());
        TYPE_TEXT(rig.host, "temp");
        CHECK(rig.col->filter() == "temp" && rig.col->shownFields() == 1);   // env.temperature: not on this page
        funkgui::Rect row, value;
        CHECK(rig.col->fieldRect(rig.f("env.temperature"), row, value));
        PRESS_KEYS(rig.host, "escape");
        CHECK(rig.col->filter().empty() && rig.col->shownFields() == all);
        rig.doc.set(rig.f("engine.compression"), 12.0);
        rig.doc.set(rig.f("boost.size"), 0.7);
        rig.host.click(rig.col->changedRect().centreX(), rig.col->changedRect().centreY());
        CHECK(rig.col->changedOnly() && rig.col->shownFields() == 2);
        rig.host.click(rig.col->changedRect().centreX(), rig.col->changedRect().centreY());
        CHECK(!rig.col->changedOnly());
        // Fold the first heading: its fields go, the others stay.
        const auto& rows = rig.col->rows();
        CHECK(!rows.empty() && rows.front().kind == tee::ui::FieldInspector::Row::Kind::heading);
        const std::size_t before = rows.size();
        funkgui::Rect h{ rows.front().rect.x, rig.col->bounds().y + 56.0f + rows.front().rect.y, rows.front().rect.w, rows.front().rect.h };
        rig.host.click(h.centreX(), h.centreY());
        CHECK(rig.col->rows().size() < before);
        CHECK(!rig.col->fieldRect(rig.f("engine.layout"), row, value));
        return 0;
    }

    // Keys: Down moves, a digit types, Left and Right nudge, Delete is the default; hover help is each row's.
    TEST(testInspectKeys, "inspect.keys")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        PRESS_KEYS(rig.host, "tab,down,down,down");      // the heading ENGINE, engine.layout, engine.cylinders
        CHECK(rig.col->focusedField() == rig.f("engine.cylinders"));
        TYPE_TEXT(rig.host, "4\n");
        CHECK(rig.value("engine.cylinders") == 4.0);
        PRESS_KEYS(rig.host, "right,right");
        CHECK(rig.value("engine.cylinders") == 6.0);
        PRESS_KEYS(rig.host, "delete");
        CHECK(rig.value("engine.cylinders") == 8.0);
        // hover help: the row's field, its help and its range; another row, another tip
        funkgui::Rect row, value;
        rig.col->fieldRect(rig.f("boost.level"), row, value);
        rig.host.move(row.x + 30.0f, row.centreY());
        rig.host.tick(60);
        std::string title, body;
        funkgui::Rect anchor;
        CHECK(rig.col->help(title, body, anchor) && title == "Boost" && body.find("Range 0.0 to 200.0 kPa") != std::string::npos);
        // A field's help without a full stop and its facts: two sentences.
        {
            std::vector<tee::ui::FieldInfo> fields = tee::test::mockFields();
            for (tee::ui::FieldInfo& fi : fields)
                if (fi.path == "boost.level")
                    fi.help = "How far the turbo pushes over the air at the top ";
            tee::ui::MemoryDoc doc(std::move(fields));
            tee::ui::Board board{ 600, 900 };
            funkgui::HeadlessHost host{ board, 0, 1.0f };
            tee::ui::FieldInspector& col = board.make<tee::ui::FieldInspector>(doc, rig.units, tee::ui::FieldInspector::Style::rows);
            col.setOutline(tee::ui::outlineOf(doc, tee::ui::sectionFields(doc, "boost")));
            col.setPlace({ 20, 20, 340, 820 }, true);
            host.tick(2);
            funkgui::Rect r, v;
            CHECK(col.fieldRect(doc.find("boost.level"), r, v));
            host.move(r.x + 30.0f, r.centreY());
            std::string t, b;
            funkgui::Rect at;
            CHECK(col.help(t, b, at));
            CHECK_MSG(b.rfind("How far the turbo pushes over the air at the top. Range 0.0 to 200.0 kPa", 0) == 0, b);
        }
        const int part = rig.col->helpPart();
        rig.col->fieldRect(rig.f("boost.size"), row, value);
        rig.host.move(row.x + 30.0f, row.centreY());
        CHECK(rig.col->helpPart() != part);
        const auto items = rig.host.accessibility();
        bool slider = false;
        for (const auto& it : items)
            slider = slider || (it.title == "Boost" && it.role == funkgui::A11yRole::slider && it.value == "80.0 kPa");
        CHECK(slider);
        return 0;
    }

    // A panel destroyed under a host that lives on, as the frame destroys a page of its own: nothing asks it to close what it
    // holds first (~HeadlessHost asks its own panel).
    struct Doomed
    {
        tee::ui::Board none{ 10, 10 };
        funkgui::HeadlessHost host{ none, 0, 2.0f };
        std::unique_ptr<funkgui::Panel> panel;

        void open(std::unique_ptr<funkgui::Panel> p)
        {
            panel = std::move(p);
            panel->attach(host);
            tick(3);
        }
        void tick(int n)
        {
            while (n-- > 0)
                panel->tick(1.0f / 60.0f);
        }
        void wheel(float x, float y)
        {
            funkgui::WheelEvent e;
            e.x = x;
            e.y = y;
            e.dy = funkgui::scroll::kWheelNotch;
            panel->wheel(e);
            tick(1);
        }
        void drag(float x, float y, float dx, float dy)  // and does not let go
        {
            funkgui::PointerEvent e;
            e.x = x;
            e.y = y;
            panel->pointerMove(e);
            panel->pointerDown(e);
            e.x += dx;
            e.y += dy;
            panel->pointerDrag(e);
            tick(1);
        }
    };

    // Destroyed with a burst or a scrub open (a notch over a row that remakes its page), or told that the keys are lost, the
    // rows end the gesture they began: what was done is a step, and undo takes it back. So does a table of a page.
    TEST(testInspectOwner, "inspect.owner")
    {
        for (const char* how : { "burst", "scrub", "keys", "press" })
        {
            tee::ui::MemoryDoc doc{ tee::test::mockFields() };
            tee::ui::Units units;
            const int f = doc.find("boost.level");
            const double was = doc.get(f);
            {
                Doomed d;
                auto made = std::make_unique<tee::ui::Board>(600, 900);
                tee::ui::Board& board = *made;
                auto& col = board.make<tee::ui::FieldInspector>(doc, units, tee::ui::FieldInspector::Style::rows);
                col.setOutline(tee::ui::outlineOf(doc, { f }));
                col.setPlace({ 20, 20, 340, 820 }, true);
                d.open(std::move(made));
                funkgui::Rect row, v;
                CHECK(col.fieldRect(f, row, v));
                if (how == std::string("press"))         // not moved yet: the gesture is open since the press
                    d.drag(v.centreX(), v.centreY(), 0.0f, 0.0f);
                else if (how == std::string("scrub"))
                    d.drag(v.centreX(), v.centreY(), 30.0f, 0.0f);
                else
                    d.wheel(v.centreX(), v.centreY());
                CHECK(doc.gestureOpen() && (doc.get(f) != was || how == std::string("press")));
                if (how == std::string("keys"))
                {
                    board.closeGestures();
                    CHECK_MSG(!doc.gestureOpen(), "the keys lost, the burst stayed open");
                }
                d.panel.reset();
                CHECK_MSG(!doc.gestureOpen(), how);
            }
            CHECK(doc.steps() == (how == std::string("press") ? 0 : 1));
            doc.undo();
            CHECK_NEAR(doc.get(f), was, 0.0);
        }
        // a map's table and an array's, as a page makes them: a controller's nudge, or a cell's drag
        for (const bool array : { false, true })
            for (const char* how : { "burst", "drag", "keys" })
            {
                tee::ui::MemoryDoc doc(array ? mockArrayFields() : tee::test::mockFields());
                tee::ui::Units units;
                MockPlayer player;
                GuiPanel::Options o;
                o.width = 1400;
                o.height = 900;
                auto made = std::make_unique<tee::ui::FieldPage>(
                    doc, units, player,
                    Sources{ { "page.gui", array ? tee::ui::pageGui(doc, tee::ui::sectionFields(doc, "cyl"), "cyl")
                                                 : tee::ui::pageGui(doc, { doc.find("boost.duty") }, {}) } }, o);
                auto& map = static_cast<tee::ui::MapEdit&>(*made->items()[static_cast<std::size_t>(made->widgets()[0].item)]);
                Doomed d;
                d.open(std::move(made));
                const std::string where = std::string(array ? "an array's " : "a map's ") + how;
                CHECK(map.focusFirstCell());
                const double was = map.shownMap().z[0][0];
                if (how == std::string("drag"))
                {
                    const funkgui::Rect c = map.cellRect(0, 0);
                    d.drag(c.centreX(), c.centreY(), 0.0f, -150.0f);
                }
                else
                    CHECK(map.edit(tee::ui::EditCommand::valueUp, false));
                CHECK_MSG(doc.gestureOpen() && map.shownMap().z[0][0] != was, where);
                if (how == std::string("keys"))
                {
                    d.panel->closeGestures();
                    CHECK_MSG(!doc.gestureOpen(), where);
                }
                d.panel.reset();
                CHECK_MSG(!doc.gestureOpen(), where);
                CHECK_MSG(doc.steps() == 1, where);
            }
        // a curve's point in mid-drag
        {
            tee::ui::MemoryDoc doc{ tee::test::mockFields() };
            tee::ui::Units units;
            MockPlayer player;
            GuiPanel::Options o;
            o.width = 1200;
            o.height = 700;
            const int f = doc.find("valve.lift");
            auto made = std::make_unique<tee::ui::FieldPage>(doc, units, player,
                                                             Sources{ { "page.gui", tee::ui::pageGui(doc, { f }, {}) } }, o);
            auto* curve = dynamic_cast<tee::ui::CurveEdit*>(made->items()[static_cast<std::size_t>(made->widgets()[0].item)].get());
            CHECK(curve != nullptr);
            if (curve == nullptr)
                return 0;
            Doomed d;
            d.open(std::move(made));
            const tee::ui::Curve16 was = curve->shownCurve();
            d.drag(curve->pxX(was.x[3]), curve->pxY(was.y[3]), 0.0f, -30.0f);
            CHECK(doc.gestureOpen() && doc.curve(f).y[3] != was.y[3]);
            d.panel.reset();
            CHECK_MSG(!doc.gestureOpen() && doc.steps() == 1, "a curve's point");
            doc.undo();
            CHECK(doc.curve(f).y[3] == was.y[3]);
        }
        return 0;
    }

    // The wheel scrolls as every list does (funkgui::scroll::wheelPx; the owner on a Mac, 26 Nov: "it scrolls
    // slowly"): a trackpad's point (a smooth delta of 1/512) one px, a notch of a notched wheel three rows; over a value
    // box the wheel nudges the value and does not scroll.
    TEST(testInspectWheel, "inspect.wheel")
    {
        // A trackpad's small events add up over a value, a step for each whole notch, as three real notches do; and a swipe
        // that began by scrolling the rows changes nothing that slides under the pointer, until it has rested.
        {
            InspectRig rig(tee::ui::FieldInspector::Style::rows);
            const funkgui::Rect v = rig.valueBox("boost.level");
            for (int i = 0; i < 30; ++i)
                rig.host.wheel(v.centreX(), v.centreY(), 0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK_NEAR(rig.value("boost.level"), 80e3 + 3 * 2e3, 1.0);
            CHECK(rig.doc.depth() == 1);
            for (int i = 0; i < 9; ++i)
                rig.host.wheel(v.centreX(), v.centreY(), 0.1f * funkgui::scroll::kWheelNotch, true);
            rig.host.tick(60);                            // rested: the nine tenths are gone
            CHECK(rig.doc.depth() == 0);
            for (int i = 0; i < 9; ++i)
                rig.host.wheel(v.centreX(), v.centreY(), 0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK_NEAR(rig.value("boost.level"), 80e3 + 3 * 2e3, 1.0);
            rig.host.tick(60);

            rig.col->setPlace({ 20, 20, 340, 300 }, true);
            rig.host.tick(60);
            std::vector<double> was, is;
            for (int i = 0; i < rig.doc.count(); ++i)
                was.push_back(rig.doc.get(i));
            const float x = rig.valueBox("boost.level").centreX(), y = rig.col->bounds().y + 200.0f, at = rig.col->scroll();
            for (int i = 0; i < 60; ++i)                  // 300 points, over the column of the values
            {
                rig.host.wheel(x, y, -5.0f / funkgui::scroll::kWheelPxPerUnit, true);
                rig.host.tick(1);
            }
            for (int i = 0; i < rig.doc.count(); ++i)
                is.push_back(rig.doc.get(i));
            CHECK_MSG(is == was, "a two-finger scroll of the rows changed a value");
            CHECK_MSG(std::fabs(rig.col->scroll() - at - 300.0f) < 0.5f, std::to_string(rig.col->scroll() - at));
        }
        // One rule for a trackpad and a notched wheel: a notch straight after a scroll scrolls on, and writes once it has rested;
        // but where the whole list is in sight nothing scrolls, and it writes at once. And what is left over of a turn over one value
        // is not carried to the next one.
        {
            InspectRig rig(tee::ui::FieldInspector::Style::rows);
            const funkgui::Rect level = rig.valueBox("boost.level"), idle = rig.valueBox("engine.idleTrim");
            CHECK(!level.isEmpty() && !idle.isEmpty());
            const funkgui::Rect b = rig.col->bounds();
            const auto scrollThenNotch = [&] {
                rig.host.wheel(b.x + 30.0f, rig.valueBox("boost.level").centreY(), -1.0f / funkgui::scroll::kWheelPxPerUnit, true);   // over its name
                rig.host.tick(1);
                const funkgui::Rect v = rig.valueBox("boost.level");
                rig.host.wheel(v.centreX(), v.centreY(), funkgui::scroll::kWheelNotch, false);
            };
            double was = rig.value("boost.level");
            scrollThenNotch();
            CHECK_MSG(rig.value("boost.level") != was, "a notch over a list all in sight was ignored");
            rig.host.tick(60);

            rig.col->setPlace({ 20, 20, 340, 700 }, true);   // too short for its rows, both values in sight
            rig.host.tick(60);
            CHECK(rig.col->contentHeight() > rig.col->contentRect().h + 20.0f);
            was = rig.value("boost.level");
            scrollThenNotch();
            CHECK_MSG(rig.value("boost.level") == was, "a notch right after a trackpad's scroll wrote to the value it was over");
            rig.host.tick(60);
            const funkgui::Rect rested = rig.valueBox("boost.level");
            rig.host.wheel(rested.centreX(), rested.centreY(), funkgui::scroll::kWheelNotch, false);
            CHECK_MSG(rig.value("boost.level") != was, "a notch after a rest was ignored");
            rig.host.tick(60);

            const double at = rig.value("engine.idleTrim");
            for (int i = 0; i < 9; ++i)
                rig.host.wheel(rig.valueBox("boost.level").centreX(), rig.valueBox("boost.level").centreY(), 0.1f * funkgui::scroll::kWheelNotch, true);
            for (int i = 0; i < 9; ++i)
                rig.host.wheel(rig.valueBox("engine.idleTrim").centreX(), rig.valueBox("engine.idleTrim").centreY(), 0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK_MSG(rig.value("engine.idleTrim") == at, "nine tenths over one value counted for the next");
            rig.host.wheel(rig.valueBox("engine.idleTrim").centreX(), rig.valueBox("engine.idleTrim").centreY(), 0.1f * funkgui::scroll::kWheelNotch, true);
            CHECK(rig.value("engine.idleTrim") != at);
            rig.host.tick(60);
        }
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        rig.col->setPlace({ 20, 20, 340, 300 }, true);   // short: the rows overflow
        rig.host.tick(2);
        CHECK(rig.col->contentHeight() > 600.0f);
        const funkgui::Rect b = rig.col->bounds();
        const float x = b.x + 30.0f, y = b.y + 200.0f;  // over a row's label, not its value
        float before = rig.col->scroll();
        rig.host.wheel(x, y, -1.0f / funkgui::scroll::kWheelPxPerUnit, true);
        CHECK_MSG(std::fabs(rig.col->scroll() - before - 1.0f) < 0.01f, std::to_string(rig.col->scroll() - before));
        before = rig.col->scroll();
        rig.host.wheel(x, y, -funkgui::scroll::kWheelNotch, false);
        const float row = tee::ui::FieldInspector::kWheelRowH;
        CHECK_MSG(std::fabs(rig.col->scroll() - before - 3.0f * row) < 0.01f, std::to_string(rig.col->scroll() - before));
        rig.host.wheel(x, y, funkgui::scroll::kWheelNotch, false);   // and back up
        CHECK(std::fabs(rig.col->scroll() - before) < 0.01f);
        // Over a value box: the value moves, the rows do not.
        rig.host.tick(30);
        funkgui::Rect r, v;
        int field = -1;
        for (const auto& row2 : rig.col->rows())
            if (row2.kind == tee::ui::FieldInspector::Row::Kind::field && rig.doc.info(row2.field).kind == tee::ui::FieldKind::number
                && rig.col->fieldRect(row2.field, r, v) && v.y > b.y + 60.0f && v.bottom() < b.bottom())
            {
                field = row2.field;
                break;
            }
        CHECK(field >= 0);
        const double was = rig.doc.get(field);
        before = rig.col->scroll();
        rig.host.wheel(v.centreX(), v.centreY(), funkgui::scroll::kWheelNotch, false);
        CHECK(rig.doc.get(field) != was && rig.col->scroll() == before);
        return 0;
    }

    // The card (Style::list, setCard): a few fields under a title, no filter, its height from what it holds; a value
    // typed in it is kept or refused as in the rows.
    TEST(testInspectCard, "inspect.card")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows, { "boost" });
        tee::ui::FieldInspector& card = rig.board.make<tee::ui::FieldInspector>(rig.doc, rig.units, tee::ui::FieldInspector::Style::list);
        card.setOutline(tee::ui::outlineOf(rig.doc, { rig.f("boost.level"), rig.f("boost.size"), rig.f("boost.blowOff") }));
        card.setCard("Turbo", "4 FIELDS HERE; ALL IN THE LIST");
        card.setPlace({ 380, 40, 300, 2000 }, true);
        CHECK(card.contentHeight() < 200.0f && card.shownFields() == 3);
        CHECK(card.filterRect().isEmpty() && card.changedRect().isEmpty());
        card.setPlace({ 380, 40, 300, 34.0f + 26.0f + card.contentHeight() }, true);
        rig.host.tick(2);
        funkgui::Rect row, value;
        CHECK(card.fieldRect(rig.f("boost.size"), row, value));
        rig.host.click(value.centreX(), value.centreY());
        CHECK(card.typing());
        TYPE_TEXT(rig.host, "40\n");                     // a fraction typed in percent
        CHECK_NEAR(rig.value("boost.size"), 0.40, 1e-9);
        rig.host.click(value.centreX(), value.centreY());
        TYPE_TEXT(rig.host, "140\n");
        CHECK(card.typing() && card.refusal().find("Out of range") == 0);
        CHECK_NEAR(rig.value("boost.size"), 0.40, 1e-9);
        PRESS_KEYS(rig.host, "escape,/");                // the card has no filter
        CHECK(card.filter().empty());
        return 0;
    }

    // RowsPage, the frame's pane: over a page the frame built (a page of a table alone stays as it is); its fields and
    // tables; the keyboard through headings, fields and tables (Enter on a table asks the frame to open its page); the
    // filter across the workspace; Tab past it leaves (the frame's turn).
    TEST(testInspectPage, "inspect.page")
    {
        const tee::ui::MemoryDoc spec{ tee::test::mockFields() };
        PageRig rig(tee::ui::pageGui(spec, tee::ui::sectionFields(spec, "boost"), "boost"), 1100, 700);
        PageRig table(tee::ui::pageGui(spec, { spec.find("boost.duty") }, {}), 1100, 700);
        CHECK(tee::ui::RowsPage::over(*table.page, table.doc, table.units) == nullptr);
        std::unique_ptr<tee::ui::RowsPage> rows = tee::ui::RowsPage::over(*rig.page, rig.doc, rig.units);
        CHECK(rows != nullptr);
        CHECK(rows->width() == 1100 && rows->height() == 700);
        CHECK(rows->fields().size() == tee::ui::sectionFields(rig.doc, "boost").size());
        CHECK(rows->tables().size() == 1 && rows->tables()[0].fields == std::vector<int>{ rig.doc.find("boost.duty") });
        std::vector<int> all;
        for (int f = 0; f < rig.doc.count(); ++f)
            all.push_back(f);
        rows->setSearchable(all);
        std::vector<std::string> opened;
        rows->setOnTable([&](const tee::ui::RowsPage::Table& t) { opened.push_back(t.title); });
        funkgui::HeadlessHost host(*rows, 0, 1.0f);
        rows->place(1100, 700, { 760, 100, 340, 560 });
        host.tick(2);
        tee::ui::FieldInspector& col = rows->rows();
        CHECK(col.bounds().x == 760.0f && col.bounds().w == 340.0f && col.shown());
        // The keyboard: Tab to the rows, Down through a heading, its fields and the table; Enter on the table opens it.
        PRESS_KEYS(host, "tab");
        CHECK(rows->focus() == 0);
        using Kind = tee::ui::FieldInspector::Row::Kind;
        const auto kindAt = [&] { return col.rows()[static_cast<std::size_t>(col.focusedRow())].kind; };
        int fieldsSeen = 0;
        for (int i = 0; i < 40 && (col.focusedRow() < 0 || kindAt() != Kind::table); ++i)
        {
            PRESS_KEYS(host, "down");
            fieldsSeen += col.focusedField() >= 0 ? 1 : 0;
        }
        CHECK(col.focusedRow() >= 0 && kindAt() == Kind::table && fieldsSeen >= 3);
        PRESS_KEYS(host, "return");
        CHECK_MSG(opened.size() == 1 && opened[0] == "Duty", std::to_string(opened.size()));
        // Back from the table's page: the focus on its row again (by the table's first field); none for another field.
        PRESS_KEYS(host, "up,up");
        CHECK(rows->focusTable(rig.doc.find("boost.duty")) && kindAt() == Kind::table && rows->focus() == 0);
        CHECK(!rows->focusTable(rig.doc.find("boost.level")));
        // A heading folds on Enter, and opens again.
        const std::size_t before = col.rows().size();
        for (int i = 0; i < 40 && kindAt() != Kind::heading; ++i)
            PRESS_KEYS(host, "up");
        CHECK(kindAt() == Kind::heading);
        PRESS_KEYS(host, "return");
        CHECK(col.rows().size() < before);
        PRESS_KEYS(host, "return");
        CHECK(col.rows().size() == before);
        // The filter: '/' and a word finds a field of another page (another section); Down goes to it.
        TYPE_TEXT(host, "/spark");
        CHECK(col.filter() == "spark");
        bool spark = false;
        for (const auto& r : col.rows())
            spark = spark || r.kind == tee::ui::FieldInspector::Row::Kind::table;
        CHECK(spark);                                    // ecu.spark: a table, on no page of this one's
        PRESS_KEYS(host, "return,return");
        CHECK(opened.size() == 2 && opened[1] == "Spark advance");
        PRESS_KEYS(host, "escape");
        CHECK(col.filter().empty() && col.rows().size() == before);
        // A value typed is refused out of range, the range said; the draw key moves with it.
        const std::uint64_t key = rows->drawKey();
        funkgui::Rect row, value;
        CHECK(col.fieldRect(rig.doc.find("boost.level"), row, value));
        host.click(value.centreX(), value.centreY());
        TYPE_TEXT(host, "900\n");
        CHECK(col.refusal() == "Out of range: 0.0 to 200.0 kPa" && rows->drawKey() != key);
        PRESS_KEYS(host, "escape");
        // Tab past the rows leaves the board (a pane: the frame's turn).
        funkgui::KeyEvent tab;
        tab.key = funkgui::Key::tab;
        CHECK(!rows->key(tab));
        return 0;
    }

    // The card on the picture (PartCard): a press that chooses a part opens the card beside it with the part's first
    // fields, inside the stage; a press on nothing closes it, as does another selection; the part pressed again opens
    // it again; its title from the path.
    TEST(testInspectPartCard, "inspect.partcard")
    {
        CHECK(tee::ui::PartCard::titleOf("engine.cylinder[2]") == "CYLINDER 3");
        CHECK(tee::ui::PartCard::titleOf("exhaust.header") == "HEADER");
        CHECK(tee::ui::PartCard::titleOf("exhaust.tailPipe") == "TAIL PIPE");
        tee::ui::MemoryDoc doc{ tee::test::mockFields() };
        tee::ui::Units units;
        tee::ui::Board board{ 1100, 700 };
        funkgui::HeadlessHost host{ board, 0, 1.0f };
        tee::ui::FieldInspector& item = board.make<tee::ui::FieldInspector>(doc, units, tee::ui::FieldInspector::Style::list);
        tee::ui::PartCard card(item);
        CHECK(!item.shown() && !card.isOpen());
        const funkgui::Rect stage{ 64, 48, 696, 574 };
        const tee::ui::Outline engine = tee::ui::outlineOf(doc, tee::ui::sectionFields(doc, "engine"));
        const std::size_t all = tee::ui::fieldsOf(engine).size();
        CHECK(all > static_cast<std::size_t>(tee::ui::PartCard::kFields));
        // A part chosen at (200, 300): the card to its right, inside the stage, six fields, the rest counted.
        card.afterPress("", "engine", "engine", { 200, 300 });
        CHECK(!card.isOpen());                           // not until the pages are made
        card.update("engine", &engine, stage);
        CHECK(card.isOpen() && item.shown() && item.shownFields() == tee::ui::PartCard::kFields);
        const funkgui::Rect r = item.bounds();
        CHECK(r.x >= 256.0f && r.right() == stage.right() - 8.0f && r.y >= stage.y && r.bottom() <= stage.bottom());
        CHECK(r.h < 400.0f);
        host.tick(2);
        funkgui::Rect row, value;
        const int first = tee::ui::fieldsOf(engine).front();
        CHECK(item.fieldRect(first, row, value) && r.contains({ value.centreX(), value.centreY() }));
        // Near the stage's right edge: to the part's left.
        card.afterPress("engine", "engine", "engine", { 700, 600 });   // the part already selected, pressed again
        card.update("engine", &engine, stage);
        CHECK(card.isOpen() && item.bounds().x == stage.x + 8.0f && item.bounds().bottom() <= stage.bottom());
        // A press on nothing (the selection kept, no part under the pointer) closes it.
        card.afterPress("engine", "engine", "", { 400, 400 });
        CHECK(!card.isOpen() && !item.shown());
        // Another selection than the card's closes it.
        card.afterPress("", "engine", "engine", { 200, 300 });
        card.update("engine", &engine, stage);
        CHECK(card.isOpen());
        card.update("boost", nullptr, stage);
        CHECK(!card.isOpen());
        // A part with no fields: no card.
        card.afterPress("", "engine", "engine", { 200, 300 });
        const tee::ui::Outline none;
        card.update("engine", &none, stage);
        CHECK(!card.isOpen());
        return 0;
    }

    // A document that refuses Boost over 100 kPa (its own rule beyond the range, as BuildDoc's least stated bore).
    struct CappedDoc final : tee::ui::FieldDoc
    {
        tee::ui::MemoryDoc& m;
        explicit CappedDoc(tee::ui::MemoryDoc& d) : m(d) {}
        int count() const override { return m.count(); }
        const tee::ui::FieldInfo& info(int i) const override { return m.info(i); }
        double get(int i) const override { return m.get(i); }
        void set(int i, double si) override { m.set(i, si); }
        tee::ui::Curve16 curve(int i) const override { return m.curve(i); }
        void setCurve(int i, const tee::ui::Curve16& c) override { m.setCurve(i, c); }
        tee::ui::Map16 map(int i) const override { return m.map(i); }
        void setMap(int i, const tee::ui::Map16& v) override { m.setMap(i, v); }
        void beginGesture() override { m.beginGesture(); }
        void endGesture() override { m.endGesture(); }
        bool gestureOpen() const override { return m.gestureOpen(); }
        bool abandonGesture() override { return m.abandonGesture(); }
        std::uint64_t revision() const override { return m.revision(); }
        bool accepts(int i, double si, std::string* why) const override
        {
            if (m.info(i).path != "boost.level" || si <= 100e3 + 1.0)
                return true;
            if (why != nullptr)
                *why = "not over 100 kPa, for the test";
            return false;
        }
    };

    // A controller's commands (the G29's buttons; EditCommand.h): rows (the view following), values (a burst one undo
    // step, Coarse ten nudges, fine a tenth, a refusal said), activate, toDefault, changedOnly, back; false where
    // nothing takes a command.
    TEST(testInspectEdit, "inspect.edit")
    {
        using C = tee::ui::EditCommand;
        using Kind = tee::ui::FieldInspector::Row::Kind;
        tee::ui::MemoryDoc mem{ tee::test::mockFields() };
        CappedDoc doc(mem);
        tee::ui::Units units;
        tee::ui::Board board{ 600, 900 };
        funkgui::HeadlessHost host{ board, 0, 1.0f };
        tee::ui::FieldInspector& col = board.make<tee::ui::FieldInspector>(doc, units, tee::ui::FieldInspector::Style::rows);
        std::vector<int> fields;
        for (const char* s : { "engine", "boost" })
            for (const int f : tee::ui::sectionFields(mem, s))
                fields.push_back(f);
        col.setOutline(tee::ui::outlineOf(mem, fields));
        std::vector<std::string> opened;
        col.setOnTable([&](const tee::ui::OutlineEntry& e) { opened.push_back(e.text); });
        col.setPlace({ 20, 20, 340, 300 }, true);         // short: the view has to follow
        host.tick(2);
        const auto kindAt = [&] { return col.rows()[static_cast<std::size_t>(col.focusedRow())].kind; };
        // On the pane, with half a row of it beyond the row at the bottom (unless the content ends there).
        const auto onScreen = [&] {
            funkgui::Rect row, value;
            if (col.focusedField() < 0)
                return true;
            if (!col.fieldRect(col.focusedField(), row, value) || row.y < col.bounds().y + 56.0f - 0.5f)
                return false;
            const float pane = col.bounds().h - 56.0f, end = col.contentHeight() - pane;
            const float room = tee::ui::FieldInspector::kWheelRowH * 0.5f;
            return row.bottom() <= col.bounds().bottom() - room + 0.5f || col.scroll() >= end - 0.5f;
        };
        const auto focusOn = [&](const char* path) {
            for (int k = 0; k < 80 && col.focusedField() != mem.find(path); ++k)
                if (!col.edit(C::rowDown, false) && !col.edit(C::rowUp, false))
                    break;
            if (col.focusedField() != mem.find(path))
            {
                while (col.edit(C::rowUp, false)) {}
                for (int k = 0; k < 80 && col.focusedField() != mem.find(path); ++k)
                    col.edit(C::rowDown, false);
            }
            host.tick(30);                                // the scroll eases to where it was set
            return col.focusedField() == mem.find(path);
        };
        // Rows: down from nothing to the first row (a heading), down to the end (false there), the view following
        // all the way; up to the top (false there).
        CHECK(col.focusedRow() < 0 && col.edit(C::rowDown, false) && kindAt() == Kind::heading);
        int moves = 0;
        bool table = false;
        while (col.edit(C::rowDown, false))
        {
            ++moves;
            host.tick(30);
            CHECK_MSG(onScreen(), "row " + std::to_string(col.focusedRow()) + " off the pane");
            table = table || kindAt() == Kind::table;
        }
        CHECK(moves > 10 && table && col.scroll() > 0.0f);
        while (col.edit(C::rowUp, false))
            host.tick(30);
        CHECK(col.focusedRow() == 0 && !col.edit(C::rowUp, false));
        // Values: a nudge is the wheel's (a hundredth of 0..200 kPa: 2 kPa), Coarse ten, fine a tenth; the burst is one
        // undo step once it rests.
        CHECK(focusOn("boost.level"));
        const int f = mem.find("boost.level");
        int steps = mem.steps();
        CHECK(col.edit(C::valueUp, false));
        CHECK_NEAR(mem.get(f), 82e3, 1.0);
        CHECK(col.edit(C::valueUpCoarse, false));
        CHECK_NEAR(mem.get(f), 102e3 - 2e3, 1.0);         // ten nudges asked; the tenth (102) refused: stops at 100
        CHECK_MSG(col.refusal() == "Out of range: not over 100 kPa, for the test", col.refusal());
        CHECK(col.edit(C::valueDown, true));              // fine: 0.2 kPa
        CHECK_NEAR(mem.get(f), 99.8e3, 1.0);
        CHECK(col.refusal().empty());                     // a value taken: the sentence goes
        CHECK(col.edit(C::valueDownCoarse, true));        // fine and coarse: ten tenths, 2 kPa
        CHECK_NEAR(mem.get(f), 97.8e3, 1.0);
        host.tick(60);                                    // the burst rests: one step
        CHECK_MSG(mem.steps() == steps + 1, std::to_string(mem.steps() - steps));
        // Undo pressed inside a burst (before its rest): the burst is closed first, so the frame's undo takes it.
        CHECK(col.edit(C::valueUp, false));
        CHECK_NEAR(mem.get(f), 99.8e3, 1.0);
        CHECK(!col.edit(C::undo, false));                 // the frame's, after the burst is closed
        mem.undo();                                       // as the frame's undo does
        CHECK_NEAR(mem.get(f), 97.8e3, 1.0);
        mem.redo();
        CHECK_NEAR(mem.get(f), 99.8e3, 1.0);
        mem.undo();
        // toDefault: back to 80 kPa (one step); again: nothing to do.
        steps = mem.steps();
        CHECK(col.edit(C::toDefault, false) && mem.get(f) == 80e3 && mem.steps() == steps + 1);
        CHECK(!col.edit(C::toDefault, false));
        // activate: a number takes none; a switch flips; a choice steps (round to the first); a heading folds; a table
        // opens.
        CHECK(!col.edit(C::activate, false));
        CHECK(focusOn("boost.blowOff"));
        const int sw = mem.find("boost.blowOff");
        const double on = mem.get(sw);
        CHECK(col.edit(C::activate, false) && mem.get(sw) != on);
        CHECK(col.edit(on >= 0.5 ? C::valueUp : C::valueDown, false) && mem.get(sw) == on);
        CHECK(!col.edit(on >= 0.5 ? C::valueUp : C::valueDown, false));   // already there
        CHECK(focusOn("engine.layout"));
        const int lay = mem.find("engine.layout");
        const tee::ui::FieldInfo& li = mem.info(lay);
        mem.set(lay, li.max);
        CHECK(col.edit(C::activate, false) && mem.get(lay) == li.min);
        CHECK(col.edit(C::activate, false) && mem.get(lay) == li.min + 1.0);
        while (col.edit(C::rowUp, false)) {}
        const std::size_t before = col.rows().size();
        CHECK(kindAt() == Kind::heading && col.edit(C::activate, false) && col.rows().size() < before);
        CHECK(col.edit(C::activate, false) && col.rows().size() == before);
        while (col.edit(C::rowDown, false) && kindAt() != Kind::table) {}
        CHECK(kindAt() == Kind::table && col.edit(C::activate, false) && opened.size() == 1);
        // changedOnly: the focus stays on its field; back lets it go, then nothing to let go.
        CHECK(focusOn("engine.compression"));
        col.edit(C::valueUp, false);
        CHECK(col.edit(C::changedOnly, false) && col.changedOnly());
        CHECK(col.focusedField() == mem.find("engine.compression"));
        // The focused row's outline and its changed dot do not meet: the dot stands clear of the stroke by more than the
        // stroke's own width (the lead, 26 Nov: a mark against a mark).
        {
            funkgui::Rect mark, dot;
            CHECK(col.focusMarkRect(mark) && col.changedDotRect(mem.find("engine.compression"), dot));
            const float stroke = tee::ui::FieldInspector::kFocusStroke;
            CHECK_MSG(dot.x - (mark.x + stroke * 0.5f) >= stroke, std::to_string(dot.x - (mark.x + stroke * 0.5f)));
            CHECK(dot.y > mark.y + stroke && dot.bottom() < mark.bottom() - stroke);
        }
        CHECK(col.edit(C::changedOnly, false) && !col.changedOnly() && col.focusedField() == mem.find("engine.compression"));
        CHECK(col.edit(C::back, false) && col.focusedRow() < 0 && !col.edit(C::back, false));
        // The frame's: pages, workspaces, undo, redo.
        for (const C c : { C::pagePrev, C::pageNext, C::workspacePrev, C::workspaceNext, C::undo, C::redo })
            CHECK(!col.edit(c, false));
        return 0;
    }

    // A refusal's sentence wraps in a narrow column, never cut: every word drawn, the row grown by its lines, the rows
    // under it moved down; gone with the refusal, the row as it was.
    TEST(testInspectRefusalWraps, "inspect.refusal.wraps")
    {
        using C = tee::ui::EditCommand;
        tee::ui::MemoryDoc mem{ tee::test::mockFields() };
        CappedDoc doc(mem);
        tee::ui::Units units;
        tee::ui::Board board{ 400, 900 };
        funkgui::HeadlessHost host{ board, 0, 1.0f };
        tee::ui::FieldInspector& col = board.make<tee::ui::FieldInspector>(doc, units, tee::ui::FieldInspector::Style::rows);
        col.setOutline(tee::ui::outlineOf(mem, tee::ui::sectionFields(mem, "boost")));
        col.setPlace({ 10, 10, 220, 800 }, true);         // narrower than the inspector's column
        host.tick(2);
        const int f = mem.find("boost.level");
        const auto rowOf = [&](int field) {
            for (const auto& r : col.rows())
                if (r.kind == tee::ui::FieldInspector::Row::Kind::field && r.field == field)
                    return r.rect;
            return funkgui::Rect{};
        };
        const funkgui::Rect before = rowOf(f);
        int next = -1;
        for (const auto& r : col.rows())
            if (r.kind == tee::ui::FieldInspector::Row::Kind::field && r.rect.y > before.y && next < 0)
                next = r.field;
        CHECK(next >= 0);
        const float nextY = rowOf(next).y;
        mem.set(f, 98e3);
        funkgui::Rect row, value;
        CHECK(col.fieldRect(f, row, value));
        host.click(value.centreX(), value.centreY());   // a click types it (and gives the column the keys)
        PRESS_KEYS(host, "backspace,backspace,backspace,backspace,backspace,backspace,1,5,0,return");
        host.tick(2);
        CHECK(col.typing() && col.refusal() == "Out of range: not over 100 kPa, for the test");
        const std::vector<std::string> lines = col.refusalShown();
        std::string joined;
        for (const std::string& l : lines)
            joined += (joined.empty() ? "" : " ") + l;
        CHECK_MSG(lines.size() >= 2 && joined == col.refusal(), std::to_string(lines.size()) + ": " + joined);
        const funkgui::Rect grown = rowOf(f);
        CHECK_NEAR(grown.h - before.h, 12.0f * static_cast<float>(lines.size() - 1), 0.01f);
        CHECK_NEAR(rowOf(next).y - nextY, grown.h - before.h, 0.01f);
        PRESS_KEYS(host, "escape");
        host.tick(2);
        CHECK(col.refusal().empty() && rowOf(f).h == before.h && rowOf(next).y == nextY);
        (void)C::back;
        return 0;
    }

    // ---- a page's results, actions and absent fields (J2, 29 Nov: U2's ENGINE sidebar, docs/handoffs/u2-engine-sidebar.md
    // section 6). A made-up page over the made-up Spec, in RowsPage at the frame's inspector room of its two sizes (one
    // page, the ribbon under it: AppFrame::inspectorRect, 1600 x 1000 and 1100 x 700) at both densities.
    const char* const kRowKindsPage =
        "column gap=12 pad=4 {"
        " section \"THE ENGINE\" layout=column gap=10 {"
        "  action \"toList\" \"FROM THE LAYOUT LIST\" lit=1 help=\"One of the layouts the reference has, sized by its displacement\" ;"
        "  action \"toCustom\" \"MY OWN ENGINE\" help=\"Your own cylinders, banks and crank, from this layout\" ;"
        "  label \"From the layout list: one of 17 layouts.\" size=small ;"
        " } ;"
        " section \"SIZE\" layout=column gap=10 {"
        "  row wrap gap=12 { knob engine.displacement ; knob engine.boreStroke ; } ;"
        "  result \"\" \"= 1.98 L . 1984 cc . 496 cc a cylinder\" ;"
        "  result \"\" \"= bore 86.0 x stroke 86.0 mm\" ;"
        "  result \"Bore x stroke\" \"86.0 x 86.0 mm\" ;"
        "  result \"Rod and stroke\" \"141.9 mm, 3.3 crank radii as the reference's own\" ;"
        "  action \"toBore\" \"SET BORE AND STROKE INSTEAD\" ;"
        "  absent \"engine.cylinders\" \"Your own engine's: press MY OWN ENGINE to set them\" ;"
        "  absent \"engine.nope\" \"Not in this build\" ;"
        " } ;"
        "}";

    struct RoomCase
    {
        int w, h;
        funkgui::Rect room;
        float dpi;
        const char* name;
    };
    constexpr RoomCase kRooms[] = {
        { 1600, 1000, { 1240, 82, 360, 630 }, 2.0f, "1600" },
        { 1600, 1000, { 1240, 82, 360, 630 }, 1.0f, "1600.dpi1" },
        { 1100, 700, { 760, 82, 340, 330 }, 2.0f, "1100" },
        { 1100, 700, { 760, 82, 340, 330 }, 1.0f, "1100.dpi1" },
    };

    uint32_t packedInk(funkgui::Col c)
    {
        return static_cast<uint32_t>(c.r) | static_cast<uint32_t>(c.g) << 8 | static_cast<uint32_t>(c.b) << 16 | static_cast<uint32_t>(c.a) << 24;
    }

    // The colours of the glyphs drawn inside `r`, and the glyphs that cross its edge.
    std::set<uint32_t> inksIn(const funkgui::PrimList& list, const funkgui::Rect& r, int* crossing = nullptr)
    {
        std::set<uint32_t> out;
        for (const funkgui::Prim& p : list.prims)
        {
            if (static_cast<int>(p.d2[2] + 0.5f) != static_cast<int>(funkgui::PrimKind::text))
                continue;
            const float cx = (p.x0 + p.x1) * 0.5f, cy = (p.y0 + p.y1) * 0.5f;
            if (!r.contains({ cx, cy }))
                continue;
            out.insert(p.c0);
            if (crossing != nullptr && (p.x0 + 1.0f < r.x || p.x1 - 1.0f > r.right()))
                ++*crossing;
        }
        return out;
    }

    void kitPicture(funkgui::HeadlessHost& host, const std::string& name)
    {
        const std::filesystem::path dir = std::filesystem::path(TEE_UI_OUT_DIR) / "inspect";
        TEE_DRAW(host);
        TEE_PICTURE(host, (dir / (name + ".png")).string());
    }

    // A RESULT: a label and a value, read-only, in the value's neutral ink and the label's, never the accent a note
    // takes; the value at the right when both fit one line, under the label when not, every glyph inside its row; no
    // field, no keyboard stop, no value typed by a click. Fails under: the result's value drawn in l.accent (the note's
    // ink) in FieldInspector::drawRows.
    TEST(testInspectResult, "inspect.result")
    {
        using Kind = tee::ui::FieldInspector::Row::Kind;
        const tee::ui::Look l = tee::ui::Look::of(funkgui::Theme::byIndex(0));
        for (const RoomCase& rc : kRooms)
        {
            PageRig rig(kRowKindsPage, rc.w, rc.h);
            CHECK_MSG(rig.page->notes().empty(), rig.page->notes());
            std::unique_ptr<tee::ui::RowsPage> rows = tee::ui::RowsPage::over(*rig.page, rig.doc, rig.units);
            CHECK(rows != nullptr);
            if (rows == nullptr)
                return 0;
            funkgui::HeadlessHost host(*rows, 0, rc.dpi);
            rows->place(rc.w, rc.h, rc.room);
            host.tick(2);
            tee::ui::FieldInspector& col = rows->rows();
            const funkgui::PrimList& drawn = TEE_DRAW(host);
            int results = 0, wrapped = 0, crossing = 0;
            for (std::size_t ri = 0; ri < col.rows().size(); ++ri)
            {
                const auto& r = col.rows()[ri];
                if (r.kind != Kind::result)
                    continue;
                ++results;
                if (r.count == 1)
                    wrapped += r.rect.h > 30.0f ? 1 : 0;   // the layout's: whether drawn in the room or not
                const funkgui::Rect at = col.rowRect(static_cast<int>(ri));
                if (at.y < rc.room.y + 56.0f || at.bottom() > rc.room.bottom())
                    continue;                // below the room (1100): nothing of it drawn to judge
                const std::set<uint32_t> inks = inksIn(drawn, at, &crossing);
                CHECK_MSG(!inks.empty(), rc.name);
                for (const uint32_t ink : inks)
                    CHECK_MSG(ink == packedInk(l.value) || ink == packedInk(l.label), std::string(rc.name) + ": a result in another ink");
                CHECK_MSG(inks.count(packedInk(l.accent)) == 0, std::string(rc.name) + ": a result in the accent (a note's ink)");
                if (r.count > 1)
                {
                    // The two label-less results are one paragraph: its lines one result's leading apart (15 px), not
                    // two rows' (28 px), and the row exactly as tall as that.
                    CHECK_MSG(r.count == 2 && std::fabs(r.rect.h - (28.0f + 15.0f)) < 0.5f, std::string(rc.name) + ": " + std::to_string(r.rect.h));
                    std::vector<float> ys;
                    for (const funkgui::Prim& p : drawn.prims)
                        if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && at.contains({ (p.x0 + p.x1) * 0.5f, (p.y0 + p.y1) * 0.5f }))
                            if (std::none_of(ys.begin(), ys.end(), [&](float y) { return std::fabs(y - p.y1) < 3.0f; }))
                                ys.push_back(p.y1);
                    std::sort(ys.begin(), ys.end());
                    CHECK_MSG(ys.size() >= 2 && std::fabs((ys.back() - ys.front()) - 15.0f) < 2.0f,
                              std::string(rc.name) + ": the paragraph's lines " + (ys.size() >= 2 ? std::to_string(ys.back() - ys.front()) : std::string("?")) + " px apart");
                }
            }
            CHECK_MSG(results == 3, std::to_string(results));
            CHECK_MSG(crossing == 0, std::string(rc.name) + ": " + std::to_string(crossing) + " glyphs cross a result's edge");
            // The long one wraps under its label at these widths; the two short ones stand on one line.
            CHECK_MSG(wrapped == 1, std::string(rc.name) + ": " + std::to_string(wrapped) + " results wrapped");
            // The note keeps the accent (only the role changed, not the notes).
            bool noteInAccent = false;
            for (std::size_t ri = 0; ri < col.rows().size(); ++ri)
                if (col.rows()[ri].kind == Kind::note)
                    noteInAccent = noteInAccent || inksIn(drawn, col.rowRect(static_cast<int>(ri))).count(packedInk(l.accent)) != 0;
            CHECK(noteInAccent);
            // A click on a result types nothing and moves nothing; Up and Down pass over it.
            const std::uint64_t rev = rig.doc.revision();
            for (std::size_t ri = 0; ri < col.rows().size(); ++ri)
                if (col.rows()[ri].kind == Kind::result)
                {
                    const funkgui::Rect at = col.rowRect(static_cast<int>(ri));
                    host.click(at.centreX(), at.centreY());
                    break;
                }
            CHECK(!col.typing() && rig.doc.revision() == rev);
            for (int i = 0; i < 30; ++i)
            {
                CHECK(col.edit(tee::ui::EditCommand::rowDown, false) || i > 0);
                if (col.focusedRow() >= 0)
                    CHECK(col.rows()[static_cast<std::size_t>(col.focusedRow())].kind != Kind::result);
            }
            kitPicture(host, std::string("rows.kinds.") + rc.name);
        }
        return 0;
    }

    // An ACTION: actions written one after another share a row, each an equal share of it, the one in force (lit) filled;
    // a click presses one (its press and its release on it: a release elsewhere presses nothing); Up and Down stop on its
    // row, at the lit one; Left and Right between the row's actions; Enter, Space, a controller's activate, an
    // accessibility press each press it once; its hover help is its help= with a full stop, and none without help=;
    // focusAction puts the focus back on one by its id. Fails under: pressing on the pointer's down in
    // FieldInspector::pointerDown (the release-elsewhere check), or dropping the full stop in help().
    TEST(testInspectAction, "inspect.action")
    {
        using Kind = tee::ui::FieldInspector::Row::Kind;
        for (const RoomCase& rc : kRooms)
        {
            PageRig rig(kRowKindsPage, rc.w, rc.h);
            std::unique_ptr<tee::ui::RowsPage> rows = tee::ui::RowsPage::over(*rig.page, rig.doc, rig.units);
            CHECK(rows != nullptr);
            if (rows == nullptr)
                return 0;
            std::vector<std::string> pressed;
            rows->setOnAction([&](const std::string& id) { pressed.push_back(id); });
            funkgui::HeadlessHost host(*rows, 0, rc.dpi);
            rows->place(rc.w, rc.h, rc.room);
            host.tick(2);
            tee::ui::FieldInspector& col = rows->rows();
            std::vector<int> actionRows;
            for (std::size_t i = 0; i < col.rows().size(); ++i)
                if (col.rows()[i].kind == Kind::action)
                    actionRows.push_back(static_cast<int>(i));
            CHECK_MSG(actionRows.size() == 2, std::to_string(actionRows.size()));
            if (actionRows.size() != 2)
                return 0;
            const int pair = actionRows[0], lone = actionRows[1];
            CHECK(col.rows()[static_cast<std::size_t>(pair)].count == 2 && col.rows()[static_cast<std::size_t>(lone)].count == 1);
            const funkgui::Rect a0 = col.actionRect(pair, 0), a1 = col.actionRect(pair, 1);
            CHECK(std::fabs(a0.w - a1.w) < 0.5f && a0.right() < a1.x && a1.right() <= rc.room.right());
            // A click on MY OWN ENGINE presses it once; a press on it released on the other presses nothing.
            host.click(a1.centreX(), a1.centreY());
            CHECK_MSG(pressed == std::vector<std::string>{ "toCustom" }, std::string(rc.name) + ": " + std::to_string(pressed.size()));
            host.press(a1.centreX(), a1.centreY());
            host.moveTo(a0.centreX(), a0.centreY(), 3);
            host.release();
            host.tick(1);
            CHECK_MSG(pressed.size() == 1, std::string(rc.name) + ": a release elsewhere pressed it");
            // The keyboard: Tab to the rows, the first stop is the pair at its lit one; Right, Enter presses the other.
            pressed.clear();
            CHECK(rows->focusFirst());
            CHECK_MSG(col.focusedRow() == pair && col.focusedAction() == "toList", col.focusedAction());
            PRESS_KEYS(host, "right");
            CHECK(col.focusedAction() == "toCustom");
            PRESS_KEYS(host, "right");                   // at the row's end it stays
            CHECK(col.focusedAction() == "toCustom");
            PRESS_KEYS(host, "return");
            PRESS_KEYS(host, "left,space");
            CHECK_MSG((pressed == std::vector<std::string>{ "toCustom", "toList" }), std::to_string(pressed.size()));
            // A controller: activate presses it; value* move between the row's actions.
            CHECK(col.edit(tee::ui::EditCommand::valueUp, false) && col.focusedAction() == "toCustom");
            CHECK(col.edit(tee::ui::EditCommand::activate, false) && pressed.back() == "toCustom");
            // Down reaches the lone action (results pass), and focusAction finds one by its id.
            for (int i = 0; i < 20 && col.focusedRow() != lone; ++i)
                col.edit(tee::ui::EditCommand::rowDown, false);
            CHECK(col.focusedRow() == lone && col.focusedAction() == "toBore");
            CHECK(rows->focusAction("toList") && col.focusedRow() == pair && col.focusedAction() == "toList");
            CHECK(!rows->focusAction("nothing"));
            // Accessibility: each a button (the pair on screen; the lone one below the room at 1100), checked when in
            // force; its press presses it.
            std::vector<funkgui::A11yItem> items;
            col.accessibility(items);
            const funkgui::A11yItem* custom = nullptr;
            int buttons = 0;
            for (const funkgui::A11yItem& it : items)
                if (it.role == funkgui::A11yRole::button)
                {
                    ++buttons;
                    if (it.title == "FROM THE LAYOUT LIST")
                        CHECK(it.checked);
                    if (it.title == "MY OWN ENGINE")
                        custom = &it;
                }
            CHECK(buttons >= 2 && custom != nullptr && !custom->checked);
            if (custom != nullptr)
            {
                pressed.clear();
                rows->a11yAction(custom->id, funkgui::A11yAction::press, 0.0);
                CHECK(pressed == std::vector<std::string>{ "toCustom" });
            }
            // Hover help: the action's help= with its full stop, keyed apart from its neighbour; none without help=.
            host.move(a0.centreX(), a0.centreY());
            const int part0 = col.helpPart();
            std::string title, body;
            funkgui::Rect anchor;
            CHECK(col.help(title, body, anchor) && title == "FROM THE LAYOUT LIST"
                  && body == "One of the layouts the reference has, sized by its displacement." && anchor.contains({ a0.centreX(), a0.centreY() }));
            host.move(a1.centreX(), a1.centreY());
            CHECK(col.helpPart() != part0);
            CHECK(rows->focusAction("toBore"));          // scrolled into the room
            host.tick(30);
            const funkgui::Rect lr = col.actionRect(lone, 0);
            CHECK(lr.y >= rc.room.y && lr.bottom() <= rc.room.bottom());
            host.move(lr.centreX(), lr.centreY());
            CHECK(!col.help(title, body, anchor));
            kitPicture(host, std::string("rows.kinds.action.") + rc.name);
        }
        return 0;
    }

    // An ABSENT field: no row while nothing is searched (and not among the page's fields); a search that finds it
    // answers with its label and the reason under NOT SHOWN, one line, never with nothing; a path the document lacks is
    // found by its path; a field the search finds on a page is found as itself, not as absent; CHANGED leaves the answer
    // out. Fails under: keeping absent entries in the shown outline with no filter (FieldInspector::rebuild), which
    // gives the page a row of it.
    TEST(testInspectAbsent, "inspect.absent")
    {
        using Kind = tee::ui::FieldInspector::Row::Kind;
        PageRig rig(kRowKindsPage, 1100, 700);
        std::unique_ptr<tee::ui::RowsPage> rows = tee::ui::RowsPage::over(*rig.page, rig.doc, rig.units);
        CHECK(rows != nullptr);
        if (rows == nullptr)
            return 0;
        funkgui::HeadlessHost host(*rows, 0, 2.0f);
        rows->place(1100, 700, { 760, 82, 340, 330 });
        host.tick(2);
        tee::ui::FieldInspector& col = rows->rows();
        const auto count = [&](Kind k) {
            return static_cast<int>(std::count_if(col.rows().begin(), col.rows().end(), [&](const auto& r) { return r.kind == k; }));
        };
        CHECK(count(Kind::absent) == 0);
        const int cylinders = rig.doc.find("engine.cylinders");
        CHECK(std::find(rows->fields().begin(), rows->fields().end(), cylinders) == rows->fields().end());
        CHECK(rows->absent().size() == 2);
        // Searched (the page's own fields only): the answer, its label and its reason.
        col.setFilter("cylinders");
        host.tick(1);
        CHECK_MSG(count(Kind::absent) == 1, std::to_string(count(Kind::absent)));
        CHECK(count(Kind::heading) == 1);            // NOT SHOWN, alone: no page field found
        kitPicture(host, "rows.kinds.absent");
        // A path the document lacks: found by its path.
        col.setFilter("nope");
        host.tick(1);
        CHECK(count(Kind::absent) == 1);
        // Shown on another page of the workspace (searchable): found as itself, no reason.
        rows->setSearchable({ cylinders, rig.doc.find("engine.displacement") });
        col.setFilter("cylinders");
        host.tick(1);
        CHECK(count(Kind::absent) == 0 && count(Kind::field) == 1);
        // CHANGED leaves the answer out.
        rows->setSearchable({});
        col.setFilter("cylinders");
        col.setChangedOnly(true);
        host.tick(1);
        CHECK(count(Kind::absent) == 0);
        // The path unquoted is read the same, and the page binds no control of it; the elements' wrong forms are said.
        PageRig bare("column { knob engine.displacement ; absent engine.cylinders \"why\" ; }", 1100, 700);
        CHECK_MSG(bare.page->params().count() == 1, std::to_string(bare.page->params().count()));   // displacement's alone
        const tee::ui::Outline o = tee::ui::outlineOf(*bare.page, bare.doc);
        CHECK(tee::ui::fieldsOf(o) == std::vector<int>{ bare.doc.find("engine.displacement") });
        CHECK(!o.empty() && o.back().kind == tee::ui::OutlineEntry::Kind::absent && o.back().field == bare.doc.find("engine.cylinders"));
        PageRig wrong("column { knob engine.displacement ; action \"x\" ; result \"a\" \"b\" lit=1 ; absent \"engine.cylinders\" ; }", 1100, 700);
        const std::string notes = wrong.page->notes();
        CHECK_MSG(notes.find("action takes two texts") != std::string::npos && notes.find("lit") != std::string::npos
                      && notes.find("absent takes two texts") != std::string::npos, notes);
        return 0;
    }

    // The search's absent answers in the accessibility tree (J2, 10 Dec; U1's find, the lead's order): a reader that
    // searches for a field left out here hears the answer the screen shows, never nothing. Each answer is a static
    // text node: its title the field's label (a path the document lacks: the path), its value "Not shown here:" and the
    // reason, its description the path. With no search there is none. Fails (today's tree) at the first CHECK_MSG: no
    // node answers the search.
    TEST(testInspectAbsentA11y, "inspect.absent.a11y")
    {
        PageRig rig(kRowKindsPage, 1100, 700);
        std::unique_ptr<tee::ui::RowsPage> rows = tee::ui::RowsPage::over(*rig.page, rig.doc, rig.units);
        CHECK(rows != nullptr);
        if (rows == nullptr)
            return 0;
        funkgui::HeadlessHost host(*rows, 0, 2.0f);
        rows->place(1100, 700, { 760, 82, 340, 330 });
        host.tick(2);
        tee::ui::FieldInspector& col = rows->rows();
        const auto answers = [&]() {
            std::vector<funkgui::A11yItem> out;
            for (const funkgui::A11yItem& it : host.accessibility())
                if (it.value.rfind("Not shown here: ", 0) == 0)
                    out.push_back(it);
            return out;
        };
        CHECK(answers().empty());                        // nothing searched: no answer
        col.setFilter("cylinders");
        host.tick(1);
        std::vector<funkgui::A11yItem> a = answers();
        CHECK_MSG(a.size() == 1, std::to_string(a.size()) + " answers");
        if (a.size() == 1)
        {
            const tee::ui::FieldInfo& f = rig.doc.info(rig.doc.find("engine.cylinders"));
            CHECK_MSG(a[0].title == f.label && a[0].role == funkgui::A11yRole::staticText, a[0].title);
            CHECK_MSG(a[0].value == "Not shown here: Your own engine's: press MY OWN ENGINE to set them", a[0].value);
            CHECK(a[0].description == "engine.cylinders" && a[0].bounds.w > 0.0f);
        }
        // A path the document lacks: titled by its path.
        col.setFilter("nope");
        host.tick(1);
        a = answers();
        CHECK_MSG(a.size() == 1 && a[0].title == "engine.nope" && a[0].value == "Not shown here: Not in this build",
                  a.empty() ? std::string("none") : a[0].title + " / " + a[0].value);
        col.setFilter({});
        host.tick(1);
        CHECK(answers().empty());
        return 0;
    }

    // The stored figure (J2, 29 Nov: the owner's report 7.8, and a defect it showed): typing begins with the stored
    // value at full precision, all of it selected, not the rounded figure the row shows at rest; a click on the value
    // and a press away, or Enter, with the text unchanged writes nothing and makes no undo step, so the stored value
    // stays bit for bit, through a unit change too (a length stored in metres, shown in inches); the hover help says
    // the stored figure when the row shows it rounded. Fails under: removing commit()'s unchanged-text return
    // (FieldInspector::commit), which wrote the rounded or re-read figure back.
    TEST(testInspectStored, "inspect.stored")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows, { "engine", "exhaust" });
        tee::ui::FieldInspector& col = *rig.col;
        const auto away = [&] { rig.host.click(30.0f, 880.0f); rig.host.tick(1); };   // the board, off the rows
        // A plain number shown to two decimals.
        const int bs = rig.f("engine.boreStroke");
        rig.doc.set(bs, 0.893);
        rig.host.tick(2);
        CHECK(col.valueText(bs) == "0.89" && col.storedText(bs) == "0.893");
        int steps = rig.doc.steps();
        funkgui::Rect b = rig.valueBox("engine.boreStroke");
        rig.host.click(b.centreX(), b.centreY());
        CHECK_MSG(col.typing() && col.typed() == "0.893", col.typed());
        away();
        CHECK(!col.typing() && rig.doc.get(bs) == 0.893 && rig.doc.steps() == steps);
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "return");
        CHECK(!col.typing() && rig.doc.get(bs) == 0.893 && rig.doc.steps() == steps);
        // Hover help says the stored figure.
        rig.host.move(b.centreX(), b.centreY());
        std::string title, body;
        funkgui::Rect anchor;
        CHECK_MSG(col.help(title, body, anchor) && body.find("Stored: 0.893.") != std::string::npos, body);
        // A length in metres, shown in inches: a click and a press away, Enter, each leave the SI figure bit for bit.
        rig.units.choose(tee::ui::Quantity::length, "in");
        const int pipe = rig.f("exhaust.pipe");
        const double si = 0.0731;                        // 2.8779527... in
        rig.doc.set(pipe, si);
        rig.host.tick(2);
        steps = rig.doc.steps();
        b = rig.valueBox("exhaust.pipe");
        CHECK(b.w > 0.0f);
        rig.host.click(b.centreX(), b.centreY());
        CHECK_MSG(col.typing() && col.typed() != col.valueText(pipe), col.typed() + " / " + col.valueText(pipe));
        away();
        CHECK_MSG(rig.doc.get(pipe) == si && rig.doc.steps() == steps, std::to_string(rig.doc.get(pipe) - si));
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "return");
        CHECK_MSG(rig.doc.get(pipe) == si && rig.doc.steps() == steps, std::to_string(rig.doc.get(pipe) - si));
        // A changed text still writes, one undo step.
        rig.host.click(b.centreX(), b.centreY());
        TYPE_TEXT(rig.host, "3\n");
        CHECK_NEAR(rig.doc.get(pipe), 3.0 * 0.0254, 1e-12);
        CHECK(rig.doc.steps() == steps + 1);
        return 0;
    }

    // The reset (J2, 29 Nov, the lead's ruling on the owner's report 4.3): a double-click on a value box selects the
    // whole value being typed, and the next character replaces it; it never puts the default back. The default comes
    // back by a press on the changed dot beside the label (drawn only while the value is off its default; a pointer
    // cursor over it; its help names the default and says one Undo takes it back), by Delete on the row, or by a
    // controller's toDefault: each one undo step, and one Undo takes a slip back. Fails under: the default put back in
    // FieldInspector::doubleClick (as before), or the dot's press removed from pointerDown.
    TEST(testInspectReset, "inspect.reset")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const int bs = rig.f("engine.boreStroke");
        rig.doc.set(bs, 0.893);
        rig.host.tick(2);
        int steps = rig.doc.steps();
        const funkgui::Rect b = rig.valueBox("engine.boreStroke");
        // A double-click selects; a character then replaces the whole value.
        rig.host.doubleClick(b.centreX(), b.centreY());
        CHECK_MSG(rig.doc.get(bs) == 0.893 && col.typing() && col.typed() == "0.893" && rig.doc.steps() == steps,
                  col.typed());
        TYPE_TEXT(rig.host, "1\n");
        CHECK(rig.doc.get(bs) == 1.0 && rig.doc.steps() == steps + 1);
        rig.doc.set(bs, 0.893);
        rig.host.tick(2);
        steps = rig.doc.steps();
        // The changed dot: its help, its cursor, its press (one step), and one Undo.
        funkgui::Rect row, value, dot;
        CHECK(col.fieldRect(bs, row, value) && col.changedDotRect(bs, dot));
        rig.host.move(dot.centreX(), dot.centreY());
        rig.host.tick(1);
        std::string title, body;
        funkgui::Rect anchor;
        CHECK_MSG(col.help(title, body, anchor) && body.find("default, 1.00") != std::string::npos
                      && body.find("One Undo takes that back") != std::string::npos, body);
        CHECK(col.cursorAt({ dot.centreX(), dot.centreY() }) == funkgui::Cursor::pointingHand);
        rig.host.click(dot.centreX(), dot.centreY());
        CHECK_MSG(rig.doc.get(bs) == 1.0 && rig.doc.steps() == steps + 1 && !col.typing(), std::to_string(rig.doc.get(bs)));
        rig.doc.undo();
        CHECK(rig.doc.get(bs) == 0.893);
        // At its default there is no dot, and a press there does nothing.
        rig.doc.set(bs, 1.0);
        rig.host.tick(2);
        steps = rig.doc.steps();
        CHECK(!col.changedDotRect(bs, dot));
        rig.host.click(row.x + 8.0f, row.y + 16.0f);
        CHECK(rig.doc.get(bs) == 1.0 && rig.doc.steps() == steps);
        // Delete on the focused row puts the default back too.
        rig.doc.set(bs, 0.893);
        rig.host.tick(2);
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "escape,delete");
        CHECK(rig.doc.get(bs) == 1.0);
        return 0;
    }

    // Units in Rows (J2, 29 Nov, the lead's ruling on the owner's report, item 3): a value takes any unit of its quantity,
    // named, with or without the space; a unit of another quantity is refused in words, the typing kept, nothing
    // written; and the value's help names the units it takes. Fails under: Units::parse taking a bare number only, a
    // unit of another quantity accepted, or the hint removed from FieldInspector::help.
    TEST(testInspectUnits, "inspect.units")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows, { "engine", "exhaust" });
        tee::ui::FieldInspector& col = *rig.col;
        rig.units.choose(tee::ui::Quantity::length, "in");
        rig.units.choose(tee::ui::Quantity::volume, "cc");
        rig.host.tick(2);
        const int pipe = rig.f("exhaust.pipe");
        const int disp = rig.f("engine.displacement");
        int steps = rig.doc.steps();
        // Millimetres into a length shown in inches.
        const funkgui::Rect p = rig.valueBox("exhaust.pipe");
        CHECK(p.w > 0.0f);
        rig.host.click(p.centreX(), p.centreY());
        TYPE_TEXT(rig.host, "73 mm\n");
        CHECK_NEAR(rig.doc.get(pipe), 0.073, 1e-12);
        CHECK(!col.typing() && rig.doc.steps() == steps + 1);
        rig.host.click(p.centreX(), p.centreY());
        TYPE_TEXT(rig.host, "65mm\n");                   // no space
        CHECK_NEAR(rig.doc.get(pipe), 0.065, 1e-12);
        CHECK(rig.doc.steps() == steps + 2);
        // Litres into a volume shown in cc.
        const funkgui::Rect d = rig.valueBox("engine.displacement");
        CHECK(d.w > 0.0f);
        rig.host.click(d.centreX(), d.centreY());
        TYPE_TEXT(rig.host, "6.2 L\n");
        CHECK_NEAR(rig.doc.get(disp), 0.0062, 1e-12);
        CHECK(rig.doc.steps() == steps + 3);
        // A unit of another quantity: refused in words, nothing written, the typing kept.
        steps = rig.doc.steps();
        rig.host.click(p.centreX(), p.centreY());
        TYPE_TEXT(rig.host, "73 psi\n");
        CHECK(col.typing() && col.typed() == "73 psi");
        CHECK_MSG(col.refusal().find("Not a number of in") == 0, col.refusal());
        CHECK_NEAR(rig.doc.get(pipe), 0.065, 1e-12);
        CHECK(rig.doc.steps() == steps);
        PRESS_KEYS(rig.host, "escape");
        // The hint in the value's help.
        rig.host.move(p.centreX(), p.centreY());
        rig.host.tick(1);
        std::string title, body;
        funkgui::Rect anchor;
        CHECK_MSG(col.help(title, body, anchor) && body.find("Type it in any of ") != std::string::npos
                      && body.find("mm") != std::string::npos && body.find("in") != std::string::npos, body);
        // A number without a quantity has no hint.
        const funkgui::Rect b = rig.valueBox("engine.boreStroke");
        rig.host.move(b.centreX(), b.centreY());
        rig.host.tick(1);
        CHECK_MSG(col.help(title, body, anchor) && body.find("Type it in any of") == std::string::npos, body);
        return 0;
    }

    // Select all (J2, 29 Nov, the same ruling): Cmd+A or Ctrl+A while typing a value, or in the search, selects the whole
    // text, and the next character replaces it; outside typing it is not taken. Fails under: the select-all branch
    // removed from FieldInspector::key.
    TEST(testInspectSelectAll, "inspect.selectall")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const funkgui::Rect b = rig.valueBox("boost.level");
        rig.host.click(b.centreX(), b.centreY());
        TYPE_TEXT(rig.host, "12");                        // the click selected "80": "1" replaced it
        CHECK_MSG(col.typed() == "12", col.typed());
        PRESS_KEYS(rig.host, "cmd+a,9");
        CHECK_MSG(col.typing() && col.typed() == "9", col.typed());
        PRESS_KEYS(rig.host, "5,ctrl+a,7,0,return");
        CHECK_NEAR(rig.value("boost.level"), 70e3, 1e-6);
        // In the search.
        rig.host.click(col.filterRect().centreX(), col.filterRect().centreY());
        PRESS_KEYS(rig.host, "t,e,m,p,cmd+a,b,o");
        CHECK_MSG(col.filter() == "bo", col.filter());
        PRESS_KEYS(rig.host, "ctrl+a,l");
        CHECK_MSG(col.filter() == "l", col.filter());
        PRESS_KEYS(rig.host, "escape");
        CHECK(col.filter().empty());
        return 0;
    }

    // Tab in a typed value (J2, 29 Nov, the lead's ruling on the owner's report, item 9): the value is kept and the next
    // value is typed (Shift+Tab: the one before), past a toggle; refused, it stays; after the last value Tab goes out
    // of the rows (not taken: the page's focus goes on). Fails under: Tab only committing in FieldInspector::key (as
    // before).
    TEST(testInspectTab, "inspect.tab")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const funkgui::Rect b = rig.valueBox("engine.boreStroke");
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "1,.,1,tab");
        CHECK(rig.value("engine.boreStroke") == 1.1);
        CHECK_MSG(col.typing() && col.typedField() == rig.f("engine.compression"), std::to_string(col.typedField()));
        PRESS_KEYS(rig.host, "9,9,tab");                 // out of range: refused, stays
        CHECK(col.typing() && col.typedField() == rig.f("engine.compression") && !col.refusal().empty());
        PRESS_KEYS(rig.host, "escape");
        CHECK(rig.value("engine.compression") == 10.5);
        col.beginTyping(rig.f("engine.compression"));
        const int steps = rig.doc.steps();
        PRESS_KEYS(rig.host, "shift+tab");               // untouched: nothing written, the one before typed
        CHECK(col.typedField() == rig.f("engine.boreStroke") && rig.doc.steps() == steps);
        PRESS_KEYS(rig.host, "tab,tab");                  // forward through two untouched: still nothing written
        CHECK_MSG(col.typing() && rig.doc.steps() == steps && rig.value("engine.boreStroke") == 1.1
                      && rig.value("engine.compression") == 10.5, std::to_string(rig.doc.steps() - steps));
        // Past a toggle.
        col.beginTyping(rig.f("boost.size"));
        PRESS_KEYS(rig.host, "tab");
        CHECK_MSG(col.typedField() == rig.f("boost.wastegateSpring"), std::to_string(col.typedField()));
        // After the last value typed, out of the rows.
        int last = -1;
        for (const auto& r : col.rows())
            if (r.kind == tee::ui::FieldInspector::Row::Kind::field && r.field >= 0
                && rig.doc.info(r.field).kind != tee::ui::FieldKind::toggle && !rig.doc.info(r.field).table())
                last = r.field;
        CHECK(last >= 0 && col.beginTyping(last));
        PRESS_KEYS(rig.host, "tab");
        CHECK(!col.typing());
        return 0;
    }

    // Reaching a field without the driver's keys (J2, 29 Nov, the lead's ruling on item 8 (4)): Cmd or Ctrl + F puts
    // the keyboard in the search with its text selected (from rest, and from typing a value, kept first); Home and End
    // go to the first row and the last at rest; the search matches a heading of the page's own and shows the fields
    // under it. Fails under: the Cmd/Ctrl+F branch removed from FieldInspector::key, Home and End removed from its
    // switch, or the headings left out of FieldInspector::matches.
    TEST(testInspectFind, "inspect.find")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const funkgui::Rect b = rig.valueBox("engine.boreStroke");
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "escape,cmd+f");
        CHECK(col.takesAllKeys() && !col.typing());
        TYPE_TEXT(rig.host, "temp");
        CHECK_MSG(col.filter() == "temp", col.filter());
        PRESS_KEYS(rig.host, "return,ctrl+f,b,o");       // the text there selected: replaced
        CHECK_MSG(col.filter() == "bo", col.filter());
        PRESS_KEYS(rig.host, "escape,escape");
        CHECK(col.filter().empty() && !col.takesAllKeys());
        // From typing a value: the value kept first.
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "1,.,2,cmd+f");
        CHECK(rig.value("engine.boreStroke") == 1.2 && !col.typing() && col.takesAllKeys());
        PRESS_KEYS(rig.host, "escape");
        // Home and End at rest.
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "escape,end");
        const auto& rows = col.rows();
        int lastStop = -1;
        for (std::size_t i = 0; i < rows.size(); ++i)
            if (rows[i].kind != tee::ui::FieldInspector::Row::Kind::note && rows[i].kind != tee::ui::FieldInspector::Row::Kind::result)
                lastStop = static_cast<int>(i);
        CHECK_MSG(col.focusedRow() == lastStop && lastStop > 0, std::to_string(col.focusedRow()) + " / " + std::to_string(lastStop));
        PRESS_KEYS(rig.host, "home");
        CHECK_MSG(col.focusedRow() == 0, std::to_string(col.focusedRow()));
        // A heading of the page's own, named in no field: the search finds the fields under it.
        tee::ui::Outline o;
        const auto entry = [&](tee::ui::OutlineEntry::Kind kind, const char* text, int field) {
            tee::ui::OutlineEntry e;
            e.kind = kind;
            e.text = text;
            e.field = field;
            o.push_back(e);
        };
        using K = tee::ui::OutlineEntry::Kind;
        entry(K::heading, "Breathing", -1);
        entry(K::field, "", rig.f("boost.level"));
        entry(K::field, "", rig.f("boost.size"));
        entry(K::heading, "Spark", -1);
        entry(K::field, "", rig.f("engine.compression"));
        col.setOutline(o);
        col.setFilter("breath");
        rig.host.tick(2);
        funkgui::Rect row, value;
        CHECK_MSG(col.shownFields() == 2 && col.fieldRect(rig.f("boost.size"), row, value)
                      && !col.fieldRect(rig.f("engine.compression"), row, value), std::to_string(col.shownFields()));
        col.setFilter("spark comp");                    // every word: the heading's and the label's
        rig.host.tick(2);
        CHECK(col.shownFields() == 1 && col.fieldRect(rig.f("engine.compression"), row, value));
        return 0;
    }

    // SECTIONS (J2, 29 Nov, the lead's ruling on item 8 (4c)): beside the filter on a page of two headings or more, a
    // menu of the page's headings; a pick clears the filter and CHANGED, opens the heading if folded, and puts it at
    // the top, focused. A page of one heading has no button, its filter the width it had. Fails under: the menu's
    // answer not calling goToSection, or the button drawn for one heading.
    TEST(testInspectSections, "inspect.sections")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const std::vector<std::string> names = col.sections();
        CHECK_MSG(names.size() >= 3, std::to_string(names.size()));
        const funkgui::Rect sr = col.sectionsRect(), fr = col.filterRect(), cr = col.changedRect();
        CHECK(sr.w > 0.0f && sr.x >= fr.right() && sr.right() <= cr.x);
        col.setFilter("temp");
        col.fold(names.back(), true);
        rig.host.tick(2);
        rig.host.click(sr.centreX(), sr.centreY());
        const funkgui::MenuRequest* m = rig.host.pendingMenu();
        CHECK(m != nullptr && m->items.size() == names.size() && m->items.back().label == names.back());
        CHECK(rig.host.chooseMenuItem(names.back()));
        rig.host.tick(2);
        CHECK(col.filter().empty() && col.focusedRow() >= 0);
        const auto& row = col.rows()[static_cast<std::size_t>(col.focusedRow())];
        CHECK(row.kind == tee::ui::FieldInspector::Row::Kind::heading && !row.folded);
        const funkgui::Rect at = col.rowRect(col.focusedRow());   // shown, under the header
        CHECK_MSG(at.y >= col.bounds().y + 56.0f && at.bottom() <= col.bounds().bottom(), std::to_string(at.y));
        // One heading: no button, the filter its old width.
        InspectRig one(tee::ui::FieldInspector::Style::rows, { "exhaust" });
        CHECK(one.col->sections().size() == 1 && one.col->sectionsRect().w == 0.0f);
        CHECK(one.col->filterRect().right() + 10.0f >= one.col->changedRect().x);
        return 0;
    }

    // A VALUE MOVED FROM WHERE IT STOOD says so, with what it was, and what is written there goes with it in one step of undo (IE-3,
    // 31 Dec: a bank's angle and its cylinders' revolutions): dragged, wheeled, typed, stepped by the keys. One set to its default is
    // stated and says nothing; nor does a move that moved nothing. Fails under: move() without its gesture; commit(), toDefault(), a11yAction()
    // or the drag on the other of the two roads.
    TEST(testInspectMoved, "inspect.moved")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const int level = rig.f("boost.level"), along = rig.f("engine.compression");
        std::vector<double> was;
        const double other = rig.doc.get(along);
        col.setOnMoved([&](int field, double from) {
            CHECK(field == level && rig.doc.get(level) != from);
            was.push_back(from);
            rig.doc.set(along, other + 0.1 * static_cast<double>(was.size()));
        });
        const double start = rig.doc.get(level);
        const auto undone = [&](const char* what) {
            CHECK_MSG(!was.empty() && was.front() == start && rig.doc.get(along) != other, std::string(what) + " did not say so");
            rig.host.tick(60);
            rig.doc.undo();
            CHECK_MSG(rig.doc.get(level) == start && rig.doc.get(along) == other, std::string(what) + ": not one step of undo");
            was.clear();
            rig.host.tick(5);
        };
        const funkgui::Rect b = rig.valueBox("boost.level");
        rig.host.moveTo(b.centreX(), b.centreY());
        rig.host.wheel(b.centreX(), b.centreY(), 1.0f);
        undone("the wheel");
        rig.host.press(b.centreX(), b.centreY());
        rig.host.moveTo(b.centreX() + 30.0f, b.centreY(), 5);
        rig.host.release();
        CHECK_MSG(was.size() == 5 || was.size() == 4, std::to_string(was.size()) + " moves of a drag");
        undone("a drag");
        rig.host.click(b.centreX(), b.centreY());
        CHECK(col.typing());
        PRESS_KEYS(rig.host, "9,0,return");
        CHECK_MSG(was.size() == 1, std::to_string(was.size()) + " moves of a number typed");
        undone("a number typed");
        // the accessibility: a step, and a place of the travel
        std::vector<funkgui::A11yItem> items;
        col.accessibility(items);
        const auto it = std::find_if(items.begin(), items.end(), [&](const funkgui::A11yItem& i) { return i.title.find(rig.doc.info(level).label) != std::string::npos; });
        CHECK(it != items.end());
        if (it != items.end())
            for (const auto& [action, to] : { std::pair{ funkgui::A11yAction::increment, 0.0 }, std::pair{ funkgui::A11yAction::setValue, 0.9 } })
            {
                rig.board.a11yAction(it->id, action, to);
                CHECK_MSG(was.size() == 1, std::to_string(was.size()) + " moves told of one by the accessibility");
                undone(action == funkgui::A11yAction::increment ? "a step of the accessibility" : "a value set by the accessibility");
            }
        // stated: its default
        col.setOnMoved({});
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "9,0,return");
        CHECK(rig.doc.get(level) != start);
        col.setOnMoved([&](int, double from) { was.push_back(from); });
        funkgui::Rect dot;
        rig.host.tick(5);
        CHECK(col.changedDotRect(level, dot));
        rig.host.click(dot.centreX(), dot.centreY());
        rig.host.tick(5);
        CHECK(rig.doc.get(level) == rig.doc.info(level).def);
        CHECK_MSG(was.empty() && rig.doc.get(along) == other, "a value set to its default said it was moved");
        return 0;
    }

    // A HEADING THAT STARTS FOLDED (IE-3, 31 Dec: ENGINE's BY HAND; OutlineEntry::folded): its rows are away until a press opens it, as
    // any fold's; a search finds them all the same, and leaves it folded; opened, it is so on the page that takes this one's place, and
    // folds again. Another heading is not touched. Fails under: the flag not read in layout(); fold() without `opened_`; a
    // heading folded by hand folded in the search too; a stand without `opened`.
    TEST(testInspectStartsFolded, "inspect.startsfolded")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const int level = rig.f("boost.level"), compression = rig.f("engine.compression");
        namespace o = tee::ui::outline;
        const std::string group = tee::ui::outlineOf(rig.doc, { level }).front().text;   // (named as the search names it)
        const auto outline = [&](bool folded) { return o::page({ o::heading("FIRST"), o::field(compression), o::heading(group, folded), o::field(level) }); };
        const auto laid = [&](const tee::ui::FieldInspector& of, int field) {
            return std::any_of(of.rows().begin(), of.rows().end(), [&](const auto& r) { return r.field == field; });
        };
        const auto pressLater = [&] {
            for (std::size_t i = 0; i < col.rows().size(); ++i)
                if (col.rows()[i].kind == tee::ui::FieldInspector::Row::Kind::heading && col.rows()[i].entry > 0)
                {
                    const funkgui::Rect at = col.rowRect(static_cast<int>(i));
                    rig.host.click(at.x + 60.0f, at.centreY());
                    rig.host.tick(2);
                    return;
                }
            CHECK_MSG(false, "no second heading");
        };
        col.setOutline(outline(false));
        rig.host.tick(2);
        CHECK_MSG(laid(col, level), "a heading of no word starts folded");
        col.setOutline(outline(true));
        rig.host.tick(2);
        CHECK_MSG(!laid(col, level) && laid(col, compression) && col.rows().back().folded, "it does not start folded");
        // the search: its row, a value a press types into; then folded as it was
        col.setFilter("level");
        rig.host.tick(2);
        const funkgui::Rect b = rig.valueBox("boost.level");
        CHECK_MSG(laid(col, level) && b.w > 0.0f, "the search does not find a folded row");
        rig.host.click(b.centreX(), b.centreY());
        CHECK(col.typing());
        PRESS_KEYS(rig.host, "escape");
        col.setFilter({});
        rig.host.tick(2);
        CHECK_MSG(!laid(col, level), "a search left it open");
        // opened by a press; the page made again keeps it; folded by another
        pressLater();
        CHECK_MSG(laid(col, level), "a press does not open it");
        const tee::ui::FieldInspector::Stand stand = col.stand();
        InspectRig other(tee::ui::FieldInspector::Style::rows);
        other.col->setOutline(outline(true));
        CHECK(!laid(*other.col, level));
        other.col->standAs(stand);
        CHECK_MSG(laid(*other.col, level), "the page made again folded it");
        pressLater();
        CHECK_MSG(!laid(col, level), "a press does not fold it again");
        col.setFilter("level");
        rig.host.tick(2);
        CHECK_MSG(laid(col, level), "the search does not find a row folded by hand");
        return 0;
    }

    // The list's own help in the accessibility tree (J2, 10 Dec, the lead's ruling on U5's 2fb9da60): Board gives an
    // item's hover help to its first node where that node has none; the rows' first node is the list, and the rows'
    // help() answers for the row hovered or focused, so the list read one row's sentence and changed as the pointer
    // moved. The list now says what it is, the same whatever row is hovered or focused. Fails (today's tree) at the
    // first CHECK_MSG inside the hover loop: the list's help is the hovered row's.
    TEST(testInspectListHelp, "inspect.listhelp")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        const auto listHelp = [&]() {
            for (const funkgui::A11yItem& it : rig.host.accessibility())
                if (it.role == funkgui::a11yrole::list)
                    return it.help;
            return std::string("(no list node)");
        };
        rig.host.move(10.0f, 880.0f);                    // nothing hovered, nothing focused
        rig.host.tick(2);
        const std::string at = listHelp();
        CHECK_MSG(!at.empty() && at != "(no list node)", at);
        int seen = 0;
        for (std::size_t i = 0; i < col.rows().size() && seen < 6; ++i)
            if (col.rows()[i].kind == tee::ui::FieldInspector::Row::Kind::field)
            {
                const funkgui::Rect r = col.rowRect(static_cast<int>(i));
                rig.host.move(r.x + 12.0f, r.centreY());
                rig.host.tick(1);
                CHECK_MSG(listHelp() == at, listHelp());
                ++seen;
            }
        CHECK(seen >= 3);
        rig.host.move(10.0f, 880.0f);
        CHECK(col.focusFirst());
        for (int k = 0; k < 4; ++k)
        {
            col.edit(tee::ui::EditCommand::rowDown, false);
            rig.host.tick(1);
            CHECK_MSG(listHelp() == at, listHelp());
        }
        return 0;
    }

    // A press on the pinned heading (J2, 10 Dec, the lead's GO): while the rows are scrolled, the heading of what is at
    // the top is drawn pinned over the rows under it; a press there is the heading's (it folds), never the row drawn
    // under it. rowAt answers pinnedHeading()'s row inside its rectangle. Fails (today's tree) at the CHECK_MSG on
    // `folded`: the press lands on the field row under the pin.
    TEST(testInspectPinned, "inspect.pinned")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows, { "engine", "boost", "exhaust" });
        tee::ui::FieldInspector& col = *rig.col;
        col.setPlace({ 20, 20, 340, 360 }, true);        // short: the rows scroll
        rig.host.tick(5);
        const funkgui::Rect content = col.contentRect();
        for (int k = 0; k < 6; ++k)
            rig.host.wheel(content.x + 20.0f, content.centreY(), -1.0f);
        rig.host.tick(60);                               // the scroll settled
        CHECK_MSG(col.scroll() > 40.0f, std::to_string(col.scroll()));
        const funkgui::Rect view = col.viewRect();
        CHECK_MSG(view.y > content.y + 4.0f, std::to_string(view.y - content.y));   // a heading is pinned
        int pinned = -1;
        for (std::size_t i = 0; i < col.rows().size(); ++i)
            if (col.rows()[i].kind == tee::ui::FieldInspector::Row::Kind::heading && col.rows()[i].rect.y <= col.scroll() + 0.5f)
                pinned = static_cast<int>(i);
        CHECK(pinned >= 0);
        if (pinned < 0)
            return 0;
        const std::size_t before = col.rows().size();
        rig.host.click(content.x + 40.0f, (content.y + view.y) * 0.5f);
        rig.host.tick(5);
        bool folded = false;
        for (const auto& r : col.rows())
            folded = folded || (r.kind == tee::ui::FieldInspector::Row::Kind::heading && r.folded);
        CHECK_MSG(folded && col.rows().size() < before && !col.typing(),
                  std::to_string(col.rows().size()) + " of " + std::to_string(before) + " rows, typing " + std::to_string(col.typing()));
        return 0;
    }

    // IE-2: the handles on a drawing
#include "HandleTests.inc"
