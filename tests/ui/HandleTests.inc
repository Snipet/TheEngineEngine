// tests/ui/HandleTests.inc: the handles on a drawing (package IE-2; ui/kit/handles/, docs/handoffs/ie2-handle.md) on a
// Board, with scripted pointer, wheel and keys. Included by InspectTests.inc, inside Tests.cpp's namespace.

    // A made-up cylinder: its fields, a view of it (k px a metre) and four handles as a stage would place them.
    struct HandleRig
    {
        static std::vector<tee::ui::FieldInfo> fields()
        {
            using tee::ui::Quantity;
            std::vector<tee::ui::FieldInfo> out;
            const auto add = [&out](const char* path, const char* label, double lo, double hi, double def, Quantity q, int decimals) {
                tee::ui::FieldInfo f;
                f.path = path;
                f.label = label;
                f.min = lo;
                f.max = hi;
                f.def = def;
                f.quantity = q;
                f.decimals = decimals;
                f.help = std::string(label) + " of the made-up engine.";
                out.push_back(f);
            };
            add("engine.bore", "Bore", 0.0, 0.25, 0.0833, Quantity::length, 1);
            add("engine.stroke", "Stroke", 0.0, 0.25, 0.085, Quantity::length, 1);
            add("valve.centre", "Centreline", 60, 160, 110, Quantity::angle, 0);
            add("valve.lift", "Lift", 0.002, 0.020, 0.010, Quantity::length, 2);
            add("intake.runner", "Runner length", 0.0, 1.2, 0.0, Quantity::length, 1);
            add("engine.compression", "Compression", 6, 25, 10, Quantity::ratio, 1);
            return out;
        }

        tee::ui::MemoryDoc doc{ fields() };
        tee::ui::Units units;
        tee::ui::Board board{ 800, 600 };
        tee::test::GestureWatch watch{ board, doc, [](const std::string& w) { CHECK_MSG(false, w); } };
        funkgui::HeadlessHost host;
        tee::ui::HandleSet* set = nullptr;
        int bore = -1, peak = -1, runner = -1, taken = 0;
        double boreMost = 1.0;                           // a stop that moves (m)
        std::string doubt;
        tee::test::GestureWatch::End end;                // last: no script leaves a gesture open (GestureWatch.h)

        explicit HandleRig(int theme = 0) : host(watch, theme, 2.0f)
        {
            using namespace tee::ui;
            set = &board.make<HandleSet>(doc, units);
            HandleDef b;
            b.name = "Bore";
            b.x = fieldValue(doc, "engine.bore");
            b.x.stops = [this] { return Stops{ -1.0, boreMost, "", "the block's end" }; };
            b.pair = fieldValue(doc, "engine.stroke");
            b.taken = [this] { ++taken; };
            b.doubt = [this] { return doubt; };
            b.readout = [] { return std::vector<std::pair<std::string, std::string>>{ { "Size", "2.00 L" } }; };
            bore = set->add(b);
            HandleDef p;
            p.name = "Intake cam";
            p.x = fieldValue(doc, "valve.centre");
            p.y = fieldValue(doc, "valve.lift");
            p.y.step = 0.0005;
            p.grip = GripShape::ring;
            peak = set->add(p);
            HandleDef r;
            r.name = "Runner";
            r.x = fieldValue(doc, "intake.runner");
            r.x.derived = [] { return 0.333; };
            runner = set->add(r);
            set->setPlace({ 0, 0, 800, 600 }, true);
            place();
            host.tick(3);
            end.of(watch);
        }
        void place()
        {
            using tee::ui::HandlePlace;
            HandlePlace b;
            b.grip = { 300, 200 };
            b.xPerPx = 0.001;                            // a millimetre a px
            b.number = { 230, 260 };
            b.a = { 160, 260 };
            b.b = { 300, 260 };
            b.fromA = { 160, 240 };
            b.fromB = { 300, 240 };
            set->place(bore, b);
            HandlePlace p;
            p.grip = { 500, 150 };
            p.xPerPx = 1.0;
            p.yPerPx = -0.0001;
            p.number = { 500, 120 };
            set->place(peak, p);
            HandlePlace r;
            r.grip = { 300, 400 };
            r.xPerPx = 0.001;
            r.number = { 230, 430 };
            set->place(runner, r);
        }
        double get(const char* path) const { return doc.get(doc.find(path)); }
        void put(const char* path, double v) { doc.set(doc.find(path), v); }
    };

    // A drag: the value follows from where it was, on whole steps of the unit; one undo step; the ghost while it is held.
    TEST(testHandleDrag, "handle.drag")
    {
        HandleRig r;
        const int steps = r.doc.steps();
        r.host.press(302, 203);                          // off the grip's middle: taking hold moves nothing
        CHECK(r.taken == 1 && r.set->held() < 0);
        r.host.moveTo(304, 203);
        CHECK(r.set->held() < 0 && r.doc.depth() == 1);  // 2 px: not yet a drag, its gesture open since the press
        r.host.moveTo(307, 203);
        CHECK(r.set->held() == r.bore && r.doc.depth() == 1);
        CHECK_NEAR(r.get("engine.bore"), 0.088, 0.0);    // 83.3 + 5, on the millimetre, to the bit
        CHECK_NEAR(r.set->before(r.bore), 0.0833, 0.0);
        r.host.moveTo(305, 203);
        CHECK_NEAR(r.get("engine.bore"), 0.086, 0.0);
        r.host.moveTo(302, 203);
        CHECK_NEAR(r.get("engine.bore"), 0.0833, 0.0);   // back where it was taken: where it was, not a round 83
        r.host.moveTo(305, 203);
        r.host.release();
        CHECK(r.set->held() < 0 && r.doc.depth() == 0 && std::isnan(r.set->before(r.bore)));
        CHECK(r.doc.steps() == steps + 1);
        r.doc.undo();
        CHECK_NEAR(r.get("engine.bore"), 0.0833, 0.0);
        // in inches the step is a round one there: 0.05 in
        r.units.choose(tee::ui::Quantity::length, "in");
        CHECK_NEAR(r.set->stepOf(r.bore, false), 0.05 * 0.0254, 1e-12);
        CHECK_NEAR(r.set->stepOf(r.bore, true), 0.005 * 0.0254, 1e-12);
        return 0;
    }

    // Shift gears the travel ten to one, on tenths; pressed or let go in mid-drag, what is there stays.
    TEST(testHandleShift, "handle.shift")
    {
        HandleRig r;
        funkgui::Mods shift;
        shift.shift = true;
        r.host.drag(300, 200, 327, 200, 9, shift);
        CHECK_NEAR(r.get("engine.bore"), 0.086, 0.0);    // 83.3 + 2.7
        r.put("engine.bore", 0.080);
        r.host.press(300, 200);
        r.host.moveTo(305, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.085, 0.0);
        funkgui::PointerEvent e;
        e.x = 305;
        e.y = 200;
        e.mods.shift = true;
        r.board.pointerDrag(e);                          // (the host's moveTo sends no modifier)
        CHECK_NEAR(r.get("engine.bore"), 0.085, 0.0);
        e.x = 312;
        r.board.pointerDrag(e);
        CHECK_NEAR(r.get("engine.bore"), 0.0857, 0.0);
        e.mods.shift = false;                            // let go of: what is there stays, and from there on whole ones
        r.board.pointerDrag(e);
        CHECK_NEAR(r.get("engine.bore"), 0.0857, 0.0);
        e.x = 314;
        r.board.pointerDrag(e);
        CHECK_NEAR(r.get("engine.bore"), 0.088, 0.0);    // 85.7 + 2
        r.host.release();
        return 0;
    }

    // The gesture opens at the press (the lead's ruling, 22 Dec 11:16: a Shift pressed then is the drag's, not the driver's
    // clutch), closes empty when nothing moved and before the typing opens, and a Shift that came before the first move gears
    // all of the travel.
    TEST(testHandlePress, "handle.press")
    {
        HandleRig r;
        r.put("engine.stroke", 0.090);
        r.doc.undo();
        const int steps = r.doc.steps();
        r.host.press(300, 200);
        CHECK(r.doc.gestureOpen() && r.doc.depth() == 1 && r.set->held() < 0);
        r.host.release();
        CHECK(!r.doc.gestureOpen() && r.set->typing());
        CHECK(r.doc.steps() == steps && r.doc.canRedo());   // an empty gesture is no step, and drops no redo
        r.host.press(300, 200);                          // on the grip while its number is typed: a drag may begin there too
        CHECK(r.doc.depth() == 1 && !r.set->typing());
        PRESS_KEYS(r.host, "escape");                    // let go of before it moved: nothing opens
        CHECK(r.doc.depth() == 0);
        r.host.moveTo(330, 200);
        r.host.release();
        CHECK(!r.set->typing() && r.doc.depth() == 0 && r.doc.steps() == steps && r.doc.canRedo());
        CHECK_NEAR(r.get("engine.bore"), 0.0833, 0.0);
        // press, Shift, then move: 10 px are a millimetre from the first of them
        r.host.press(300, 200);
        funkgui::PointerEvent e;
        e.x = 310;
        e.y = 200;
        e.mods.shift = true;
        r.board.pointerDrag(e);
        CHECK_NEAR(r.get("engine.bore"), 0.0843, 0.0);
        r.board.pointerUp(e);                            // (the host's own release is where its last move was)
        CHECK(r.doc.steps() == steps + 1 && r.doc.depth() == 0);
        // a handle that goes while it is pressed leaves no gesture open, and its release types nothing
        r.host.press(300, 200);
        tee::ui::HandlePlace gone;
        gone.shown = false;
        r.set->place(r.bore, gone);
        r.host.tick(1);
        CHECK(r.doc.depth() == 0);
        r.host.release();
        CHECK(!r.set->typing() && r.doc.depth() == 0);
        return 0;
    }

    // Where the hand lets go is written, in the same step, though no move reported it; a press the window takes away
    // (Board::closeGestures: an empty event at (0, 0)) is no place, and types nothing.
    TEST(testHandleRelease, "handle.release")
    {
        HandleRig r;
        const auto let = [&r](float x, float y, bool shift = false) {
            funkgui::PointerEvent e;
            e.x = x;
            e.y = y;
            e.mods.shift = shift;
            r.board.pointerUp(e);
        };
        int steps = r.doc.steps();
        r.host.press(300, 200);
        r.host.moveTo(308, 200);
        let(320, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.103, 0.0);    // 83.3 + 20
        CHECK(r.doc.steps() == steps + 1 && r.doc.depth() == 0 && !r.set->typing());
        r.put("engine.bore", 0.080);
        steps = r.doc.steps();
        r.host.press(300, 200);                          // and with no move at all
        let(320, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.100, 0.0);
        CHECK(r.doc.steps() == steps + 1 && r.doc.depth() == 0 && !r.set->typing());
        r.put("engine.bore", 0.080);
        steps = r.doc.steps();
        r.host.press(300, 200);
        r.host.moveTo(310, 200);
        r.board.closeGestures();                         // the window lost the pointer: the last real move's value
        CHECK_NEAR(r.get("engine.bore"), 0.090, 0.0);
        CHECK(r.doc.steps() == steps + 1 && r.doc.depth() == 0 && r.set->held() < 0);
        steps = r.doc.steps();
        r.host.press(300, 200);
        r.board.closeGestures();
        CHECK_NEAR(r.get("engine.bore"), 0.090, 0.0);
        CHECK(r.doc.steps() == steps && r.doc.depth() == 0 && !r.set->typing());
        // brought back to where it was taken: what was there, to the bit, past a stop or derived
        r.put("engine.bore", 0.0951234567891234);
        r.boreMost = 0.090;
        steps = r.doc.steps();
        r.host.press(300, 200);
        r.host.moveTo(304, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.090, 0.0);     // the hand has moved it: the stop holds
        CHECK(!r.set->said().empty());
        r.host.moveTo(300, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.0951234567891234, 0.0);
        CHECK(r.set->said().empty());
        r.host.release();
        CHECK(r.doc.steps() == steps && !r.set->typing());
        r.boreMost = 1.0;
        r.put("engine.bore", 0.090);
        r.host.press(300, 400);
        r.host.moveTo(310, 400);
        CHECK(!r.set->derivedNow(r.runner));
        r.host.moveTo(300, 400);
        r.host.release();
        CHECK(r.set->derivedNow(r.runner) && r.doc.depth() == 0);
        // a tenth found under Shift stays when Shift is let go before the hand
        r.host.press(300, 200);
        funkgui::PointerEvent e;
        e.x = 307;
        e.y = 200;
        e.mods.shift = true;
        r.board.pointerDrag(e);
        CHECK_NEAR(r.get("engine.bore"), 0.0907, 0.0);
        let(307, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.0907, 0.0);
        // and one under half a whole step is no return to the start
        steps = r.doc.steps();
        r.host.press(300, 200);
        e.x = 303;
        r.board.pointerDrag(e);
        CHECK_NEAR(r.get("engine.bore"), 0.091, 0.0);     // 90.7 + 0.3
        let(303, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.091, 0.0);
        CHECK(r.doc.steps() == steps + 1);
        return 0;
    }

    // The other half of each input: down as well as up, the second value as well as the first, and what is not a handle's.
    TEST(testHandleInputs, "handle.inputs")
    {
        using tee::ui::EditCommand;
        HandleRig r;
        // the reach: 11 px from the edge, no more
        const funkgui::Rect g = r.set->gripRect(r.bore);
        CHECK(r.set->contains({ g.right() + 10.0f, g.centreY() }) && !r.set->contains({ g.right() + 12.0f, g.centreY() }));
        // the wheel turned down goes down
        r.put("engine.bore", 0.086);
        r.host.wheel(300, 200, -1.0f);
        CHECK_NEAR(r.get("engine.bore"), 0.085, 0.0);
        r.host.tick(40);
        // a right press, and one that asks for a menu, take nothing
        for (const bool popup : { false, true })
        {
            funkgui::PointerEvent e;
            e.x = 300;
            e.y = 200;
            e.button = popup ? funkgui::Button::left : funkgui::Button::right;
            e.popup = popup;
            r.board.pointerDown(e);
            CHECK(r.doc.depth() == 0 && r.taken == 0);
            e.x = 330;
            r.board.pointerDrag(e);
            r.board.pointerUp(e);
            CHECK_NEAR(r.get("engine.bore"), 0.085, 0.0);
            CHECK(!r.set->typing() && r.doc.depth() == 0);
        }
        // a press on the second number types the second value
        const funkgui::Rect n = r.set->numberRect(r.peak);
        r.host.click(n.right() - 10.0f, n.centreY());
        CHECK_MSG(r.set->typing() && r.set->typed() == "10", r.set->typed());
        PRESS_KEYS(r.host, "escape");
        r.host.click(n.x + 10.0f, n.centreY());
        CHECK_MSG(r.set->typing() && r.set->typed() == "110", r.set->typed());
        PRESS_KEYS(r.host, "escape");
        // a press whose release never came leaves no gesture open behind the next
        {
            funkgui::PointerEvent e;
            e.x = 300;
            e.y = 200;
            r.board.pointerDown(e);
            r.board.pointerDown(e);
            CHECK(r.doc.depth() == 1);
            r.board.closeGestures();
            CHECK(r.doc.depth() == 0);
        }

        HandleRig k;
        PRESS_KEYS(k.host, "tab");
        k.host.tick(1);
        CHECK(k.taken == 1);                             // Tab takes the part as a press does
        PRESS_KEYS(k.host, "tab");
        PRESS_KEYS(k.host, "shift+tab");
        k.host.tick(1);
        CHECK(k.set->focused() == k.bore && k.taken == 2);
        k.put("engine.bore", 0.086);
        PRESS_KEYS(k.host, "down,left");
        CHECK_NEAR(k.get("engine.bore"), 0.084, 0.0);
        PRESS_KEYS(k.host, "cmd+5");                     // a chord is the frame's
        CHECK(!k.set->typing());
        CHECK_NEAR(k.get("engine.bore"), 0.084, 0.0);
        CHECK(k.set->edit(EditCommand::valueUpCoarse, false));       // a controller's: ten steps, and back
        CHECK_NEAR(k.get("engine.bore"), 0.094, 0.0);
        CHECK(k.set->edit(EditCommand::valueDownCoarse, false) && k.set->edit(EditCommand::valueDown, false));
        CHECK_NEAR(k.get("engine.bore"), 0.083, 0.0);
        CHECK(k.doc.depth() == 1);
        k.host.click(700, 550);                          // a press beside every handle: the focus gone, the burst over
        CHECK(k.doc.depth() == 0);

        PRESS_KEYS(k.host, "tab");
        PRESS_KEYS(k.host, "tab");
        CHECK(k.set->focused() == k.peak);
        PRESS_KEYS(k.host, "down");
        CHECK_NEAR(k.get("valve.lift"), 0.0095, 1e-12);
        CHECK_NEAR(k.get("valve.centre"), 110.0, 0.0);
        PRESS_KEYS(k.host, "left");
        CHECK_NEAR(k.get("valve.centre"), 109.0, 0.0);
        PRESS_KEYS(k.host, "delete");                    // both values back
        CHECK_NEAR(k.get("valve.lift"), 0.010, 0.0);
        CHECK_NEAR(k.get("valve.centre"), 110.0, 0.0);
        return 0;
    }

    // The document's own rule, beyond the range, holds in a drag: what it refuses is not written, and it says why.
    TEST(testHandleRefused, "handle.refused")
    {
        HandleRig r;
        tee::ui::HandleDef d;
        d.name = "Bore";
        d.x = tee::ui::fieldValue(r.doc, "engine.bore");
        d.x.accepts = [](double si, std::string* why) {
            if (si > 0.0865 && why != nullptr)
                *why = "the block has no room";
            return si <= 0.0865;
        };
        const int own = r.set->add(d);
        tee::ui::HandlePlace p;
        p.grip = { 650, 400 };
        p.xPerPx = 0.001;
        p.number = { 650, 440 };
        r.set->place(own, p);
        r.host.press(650, 400);
        r.host.moveTo(653, 400);
        CHECK_NEAR(r.get("engine.bore"), 0.086, 0.0);
        r.host.moveTo(670, 400);
        CHECK_NEAR(r.get("engine.bore"), 0.086, 0.0);
        CHECK_MSG(r.set->said() == "Out of range: the block has no room", r.set->said());
        r.host.release();
        CHECK(r.doc.depth() == 0);
        return 0;
    }

    // Destroyed with a burst or a drag open, the set ends the gesture it began, whoever forgot to ask: what was done is a
    // step, and undo takes it back.
    TEST(testHandleOwner, "handle.owner")
    {
        for (const char* how : { "a burst", "a drag", "a press" })   // a press: not moved yet, its gesture open
        {
            tee::ui::MemoryDoc doc{ HandleRig::fields() };
            tee::ui::Units units;
            const int bore = doc.find("engine.bore");
            const double was = doc.get(bore);
            {
                Doomed gone;
                auto board = std::make_unique<tee::ui::Board>(800, 600);
                auto& set = board->make<tee::ui::HandleSet>(doc, units);
                tee::ui::HandleDef d;
                d.name = "Bore";
                d.x = tee::ui::fieldValue(doc, "engine.bore");
                const int h = set.add(d);
                tee::ui::HandlePlace p;
                p.grip = { 300, 200 };
                p.xPerPx = 0.001;
                p.number = { 230, 260 };
                set.place(h, p);
                set.setPlace({ 0, 0, 800, 600 }, true);
                gone.open(std::move(board));
                const bool press = how == std::string("a press");
                if (press || how == std::string("a drag"))
                    gone.drag(300, 200, press ? 0.0f : 10.0f, 0);
                else
                    gone.wheel(300, 200);
                CHECK(doc.gestureOpen() && (doc.get(bore) == was) == press);
                gone.panel.reset();
                CHECK_MSG(!doc.gestureOpen(), how);
                CHECK(doc.steps() == (press ? 0 : 1));
            }
            doc.undo();
            CHECK_NEAR(doc.get(bore), was, 0.0);
        }
        return 0;
    }

    // Three handles between two buttons: Tab goes in at the first and out after the last, Shift+Tab in at the last and out
    // before the first; one that is not shown or fixed is passed over at either end. The part of the handle reached is taken.
    TEST(testHandleTabWays, "handle.tabways")
    {
        tee::ui::MemoryDoc doc{ HandleRig::fields() };
        tee::ui::Units units;
        struct Stage final : tee::ui::Board
        {
            using Board::Board, Board::focusByKey;
        } board{ 800, 600 };
        tee::test::GestureWatch watch{ board, doc, [](const std::string& w) { CHECK_MSG(false, w); } };
        funkgui::HeadlessHost host{ watch, 0, 2.0f };
        auto& before = board.make<tee::ui::Button>("Before");
        auto& set = board.make<tee::ui::HandleSet>(doc, units);
        auto& after = board.make<tee::ui::Button>("After");
        std::string taken;
        for (const char* path : { "engine.bore", "engine.stroke", "engine.compression" })
        {
            tee::ui::HandleDef d;
            d.name = path;
            d.x = tee::ui::fieldValue(doc, path);
            d.taken = [&taken, path] { taken = path; };
            set.add(d);
        }
        const auto place = [&](int i, bool shown, bool fixed) {
            tee::ui::HandlePlace p;
            p.grip = { 200.0f + 150.0f * static_cast<float>(i), 200.0f };
            p.xPerPx = 0.001;
            p.number = { p.grip.x, 240.0f };
            p.shown = shown;
            p.fixed = fixed;
            set.place(i, p);
        };
        for (int i = 0; i < 3; ++i)
            place(i, true, false);
        before.setPlace({ 10, 10, 80, 24 }, true);
        after.setPlace({ 700, 10, 80, 24 }, true);
        set.setPlace({ 0, 0, 800, 600 }, true);
        host.tick(2);
        // the stop the keys are at: 0 the button before, 1 to 3 the handles, 4 the button after
        const auto at = [&] { return board.focus() == 0 ? 0 : board.focus() == 2 ? 4 : board.focus() == 1 ? set.focused() + 1 : -1; };
        const auto go = [&](const char* key) {
            PRESS_KEYS(host, key);
            host.tick(1);
            return at();
        };
        for (const int want : { 0, 1, 2, 3, 4 })
            CHECK_MSG(go("tab") == want, "Tab to " + std::to_string(want) + ": " + std::to_string(at()));
        for (const int want : { 3, 2, 1, 0 })
        {
            CHECK_MSG(go("shift+tab") == want, "Shift+Tab to " + std::to_string(want) + ": " + std::to_string(at()));
            if (want == 3)
                CHECK_MSG(taken == "engine.compression" && set.takesAllKeys(), taken);
        }
        place(0, false, false);
        place(2, true, true);
        CHECK(go("tab") == 2 && go("tab") == 4);
        CHECK(go("shift+tab") == 2 && go("shift+tab") == 0);
        // a stage that keeps an order of its own says which way too (Board::focusByKey)
        place(0, true, false);
        CHECK(board.focusByKey(1, -1) && at() == 2 && board.focusByKey(0) && board.focusByKey(1) && at() == 1);
        return 0;
    }

    // What an ink says, on graphite and on paper (a fingerprint and a golden record no colour): a doubt and a stop are amber,
    // their words and the hatched edge, and nothing else is; what is refused is in the error's ink; a derived size is dim
    // and a stated one is not; the name is the label's and the number the value's.
    TEST(testHandleInks, "handle.inks")
    {
        const auto pack = [](funkgui::Col c) {
            return static_cast<std::uint32_t>(c.r) | static_cast<std::uint32_t>(c.g) << 8 | static_cast<std::uint32_t>(c.b) << 16;
        };
        const auto lettersOf = [](const std::string& s) {
            return static_cast<int>(std::count_if(s.begin(), s.end(), [](char c) { return c != ' '; }));
        };
        for (const int theme : { 0, 1 })
        {
            const tee::ui::Look l = tee::ui::Look::of(funkgui::Theme::byIndex(theme));
            const bool paper = l.ground.r > 128;
            CHECK(paper == (theme == 1));
            const std::uint32_t amber = pack(paper ? funkgui::Col{ 0x9A, 0x62, 0x00, 0xFF } : funkgui::Col{ 0xF2, 0xB3, 0x3D, 0xFF });
            const std::string on = paper ? "on paper: " : "on graphite: ";
            HandleRig r(theme);
            // the marks of a kind drawn in an ink, within a box (all of it when empty)
            const auto drawn = [&](funkgui::PrimKind kind, std::uint32_t ink, const funkgui::Rect& in, bool edge = false) {
                int n = 0;
                for (const funkgui::Prim& p : TEE_DRAW(r.host).prims)
                    if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(kind) && ((edge ? p.c1 : p.c0) & 0xFFFFFFu) == ink
                        && (in.isEmpty() || in.contains({ (p.x0 + p.x1) * 0.5f, (p.y0 + p.y1) * 0.5f })))
                        ++n;
                return n;
            };
            const auto letters = [&](std::uint32_t ink, const funkgui::Rect& in = {}) { return drawn(funkgui::PrimKind::text, ink, in); };
            const auto lines = [&](std::uint32_t ink) { return drawn(funkgui::PrimKind::segment, ink, {}); };
            const funkgui::Rect n = r.set->numberRect(r.bore), d = r.set->numberRect(r.runner);
            // at rest: a stated size in the text's ink, a derived one dim, its word too; no amber, no error
            CHECK_MSG(letters(pack(l.text), n) == lettersOf("83.3 mm") && letters(pack(l.dim), n) == 0, on + "the stated number");
            CHECK_MSG(letters(pack(l.dim), d) == lettersOf("333.0 mm derived") && letters(pack(l.text), d) == 0, on + "the derived number");
            CHECK_MSG(letters(amber) == 0 && lines(amber) == 0 && letters(pack(l.error)) == 0, on + "at rest");
            // under the pointer, in doubt: the doubt's words amber, the number not
            r.doubt = "A wide one";
            r.host.move(300, 200);
            r.host.tick(1);
            CHECK_MSG(letters(amber) == lettersOf(r.doubt), on + "a doubt: " + std::to_string(letters(amber)));
            CHECK_MSG(letters(pack(l.value), n) == lettersOf("83.3 mm") && lines(amber) == 0, on + "the number in doubt");
            r.doubt.clear();
            // held: the name in the label's ink, its number in the value's; well, so nothing amber
            r.boreMost = 0.090;
            r.host.press(300, 200);
            r.host.moveTo(304, 200);
            const funkgui::Rect words{ 320, 205, 260, 200 };
            CHECK_MSG(letters(pack(l.label), words) == lettersOf("Bore was 83.3 mm Size") && letters(pack(l.value), words) == lettersOf("87.0 mm"),
                      on + "the words while it is held");
            CHECK(letters(amber) == 0 && lines(amber) == 0);
            // at the stop: the reason's words and the hatched edge (five strokes and the edge they stand on)
            r.host.moveTo(340, 200);
            const std::string said = r.set->said();
            CHECK_MSG(said == "Bore stops at 90.0 mm: the block's end", said);
            CHECK_MSG(letters(amber) == lettersOf(said), on + "a stop's words: " + std::to_string(letters(amber)));
            CHECK_MSG(lines(amber) == 6, on + "the hatched edge: " + std::to_string(lines(amber)));
            CHECK_MSG(letters(pack(l.error)) == 0, on + "a stop is no error");
            // a doubt with it: both amber
            r.doubt = "A wide one";
            CHECK_MSG(letters(amber) == lettersOf(said + r.doubt), on + "a stop and a doubt");
            r.doubt.clear();
            r.host.moveTo(300, 200);
            r.host.release();
            // typed and refused: the reason and the box's edge in the error's ink, no amber
            r.host.click(300, 200);
            TYPE_TEXT(r.host, "95\n");
            CHECK_MSG(r.set->typing() && letters(pack(l.error)) == lettersOf(r.set->said()), on + "a refusal: " + r.set->said());
            CHECK_MSG(drawn(funkgui::PrimKind::rrect, pack(l.error), r.set->numberRect(r.bore), true) == 1, on + "the refused box's edge");
            CHECK_MSG(letters(amber) == 0 && lines(amber) == 0, on + "a refusal is no stop");
            PRESS_KEYS(r.host, "escape");
        }
        return 0;
    }

    // busy(): the held handle, and the one a burst is open on until it rests: the view keeps its scale as long.
    TEST(testHandleBusy, "handle.busy")
    {
        HandleRig r;
        CHECK(r.set->busy() < 0);
        r.host.press(300, 200);
        r.host.moveTo(310, 200);
        CHECK(r.set->busy() == r.bore);
        r.host.release();
        CHECK(r.set->busy() < 0);
        r.host.wheel(300, 400, 1.0f);
        CHECK(r.set->held() < 0 && r.set->busy() == r.runner);
        r.host.tick(40);
        CHECK(r.set->busy() < 0 && r.doc.depth() == 0);
        // a trackpad's small events add up, a step for each whole notch; what is left over goes when the burst rests
        {
            const double had = r.get("engine.bore"), was = 0.0833;
            r.put("engine.bore", was);
            const auto tenths = [&](int n, float sign = 1.0f) {
                for (int i = 0; i < n; ++i)
                    r.host.wheel(300, 200, sign * 0.1f * funkgui::scroll::kWheelNotch, true);
            };
            const double first = 0.084;                  // from 83.3 a step up
            tenths(9);
            CHECK(r.get("engine.bore") == was && r.set->busy() == r.bore);
            tenths(1);
            CHECK_NEAR(r.get("engine.bore"), first, 0.0);
            tenths(20);
            CHECK_NEAR(r.get("engine.bore"), first + 0.002, 1e-12);   // 30 of them: three steps
            tenths(10, -1.0f);
            CHECK_NEAR(r.get("engine.bore"), first + 0.001, 1e-12);
            tenths(9);
            r.host.tick(40);
            CHECK(r.set->busy() < 0);
            tenths(9);
            CHECK_NEAR(r.get("engine.bore"), first + 0.001, 1e-12);
            r.host.tick(40);
            r.put("engine.bore", had);
        }
        // an undo or a redo ends the burst, focused or not, and is still the frame's; a drag goes on
        for (const auto cmd : { tee::ui::EditCommand::undo, tee::ui::EditCommand::redo })
        {
            const int steps = r.doc.steps();
            const double was = r.get("engine.bore");
            r.host.wheel(300, 200, 1.0f);
            CHECK(r.set->focused() != r.bore || !r.set->takesAllKeys());
            CHECK(r.doc.depth() == 1 && r.doc.steps() == steps);
            CHECK(!r.set->edit(cmd, false));
            CHECK(r.set->busy() < 0 && r.doc.depth() == 0 && r.doc.steps() == steps + 1);
            r.doc.undo();
            CHECK_NEAR(r.get("engine.bore"), was, 0.0);
            r.host.press(300, 200);
            r.host.moveTo(310, 200);
            CHECK(!r.set->edit(cmd, false));
            CHECK(r.set->held() == r.bore && r.doc.depth() == 1);
            r.host.release();
            r.doc.undo();
        }
        // the keys lost with no pointer held (the frame's closeBursts goes through Board::closeGestures): the burst ends, and
        // the focus, the keys and the typing stay as they were
        {
            HandleRig k;
            PRESS_KEYS(k.host, "tab");
            const int steps = k.doc.steps();
            PRESS_KEYS(k.host, "right");
            CHECK(k.set->busy() == k.bore && k.doc.depth() == 1);
            k.board.closeGestures();
            CHECK(k.set->busy() < 0 && k.doc.depth() == 0 && k.doc.steps() == steps + 1);
            CHECK(k.set->focused() == k.bore && k.set->takesAllKeys());
            TYPE_TEXT(k.host, "9");
            k.board.closeGestures();
            CHECK_MSG(k.set->typing() && k.set->typed() == "9", k.set->typed());
        }
        // the wheel over one handle, then a drag of another at once: two steps, and Escape takes back the drag alone
        {
            const int steps = r.doc.steps();
            const double was = r.get("intake.runner");
            r.host.wheel(300, 400, 1.0f);
            const double stepped = r.get("intake.runner");
            CHECK(stepped != was);
            r.host.press(300, 200);
            r.host.moveTo(310, 200);
            PRESS_KEYS(r.host, "escape");
            CHECK_NEAR(r.get("intake.runner"), stepped, 0.0);
            CHECK(r.doc.steps() == steps + 1);
            r.host.release();
        }
        r.doubt = "A wide one";
        CHECK(r.set->doubted(r.bore) == "A wide one" && r.set->doubted(r.peak).empty() && r.set->doubted(-1).empty());
        return 0;
    }

    // A pair whose limits hang on both numbers: judged together before anything is written, and written at once.
    TEST(testHandlePair, "handle.pair")
    {
        HandleRig r;
        double bore = 0.100, stroke = 0.0505;
        int alone = 0, both = 0, stopsAsked = 0;
        tee::ui::HandleDef d;
        d.name = "Bore";
        d.x = tee::ui::fieldValue(r.doc, "engine.bore");
        d.x.get = [&] { return bore; };
        d.x.set = [&](double v) { bore = v; ++alone; };
        d.x.stops = [&] {                                // against the stroke as it is: right for a drag, wrong for a pair
            ++stopsAsked;
            return tee::ui::Stops{ 0.5 * stroke, 2.0 * stroke, "half the stroke", "twice the stroke" };
        };
        d.pair = tee::ui::fieldValue(r.doc, "engine.stroke");
        d.pair->get = [&] { return stroke; };
        d.pair->set = [&](double v) { stroke = v; ++alone; };
        d.pairRefused = [](double b, double s) { return b > 2.0 * s ? std::string("Out of range: a bore over twice the stroke") : std::string(); };
        d.setPair = [&](double b, double s) {
            CHECK(r.doc.depth() == 1);                   // inside the set's gesture
            bore = b;
            stroke = s;
            ++both;
            return 0;
        };
        const int own = r.set->add(d);
        tee::ui::HandlePlace p;
        p.grip = { 650, 400 };
        p.number = { 650, 440 };
        r.set->place(own, p);
        r.host.click(650, 400);
        TYPE_TEXT(r.host, "103 x 52\n");                 // 1.98; against the old stroke it would be 2.04
        CHECK_MSG(!r.set->typing(), r.set->said());
        CHECK_NEAR(bore, 0.103, 0.0);
        CHECK_NEAR(stroke, 0.052, 0.0);
        CHECK(both == 1 && alone == 0 && stopsAsked == 0 && r.doc.depth() == 0);
        r.host.click(650, 400);
        TYPE_TEXT(r.host, "110 x 52\n");
        CHECK_MSG(r.set->typing() && r.set->said() == "Out of range: a bore over twice the stroke", r.set->said());
        CHECK(both == 1 && alone == 0 && r.doc.depth() == 0);
        PRESS_KEYS(r.host, "escape");
        r.host.click(650, 400);
        TYPE_TEXT(r.host, "103 x 900\n");                // each number's own range still holds
        CHECK(r.set->typing() && !r.set->said().empty() && both == 1);
        PRESS_KEYS(r.host, "escape");
        r.host.click(650, 400);
        TYPE_TEXT(r.host, "110\n");                      // one number alone: its own stop
        CHECK_MSG(r.set->typing() && r.set->said() == "Out of range: at most 104.0 mm: twice the stroke", r.set->said());
        CHECK(alone == 0);
        return 0;
    }

    // A fixed place: the dimension and the number are drawn, and nothing takes it.
    TEST(testHandleFixed, "handle.fixed")
    {
        HandleRig r;
        tee::ui::HandlePlace p;
        p.grip = { 300, 200 };
        p.xPerPx = 0.001;
        p.number = { 230, 260 };
        p.fixed = true;
        r.set->place(r.bore, p);
        const funkgui::Rect n = r.set->numberRect(r.bore);
        CHECK(!n.isEmpty() && r.set->gripRect(r.bore).isEmpty());
        CHECK(!r.set->contains({ 300, 200 }) && !r.set->contains({ n.centreX(), n.centreY() }));
        r.host.drag(300, 200, 330, 200);
        r.host.click(n.centreX(), n.centreY());
        r.host.wheel(n.centreX(), n.centreY(), 1.0f);
        CHECK(!r.set->typing() && r.doc.depth() == 0);
        CHECK_NEAR(r.get("engine.bore"), 0.0833, 0.0);
        PRESS_KEYS(r.host, "tab");
        CHECK(r.set->focused() == r.peak);               // Tab goes past it
        std::vector<funkgui::A11yItem> items;
        r.board.accessibility(items);
        CHECK(items.size() == 4 && items[0].role == funkgui::A11yRole::staticText && items[0].value == "83.3 mm");
        r.board.a11yAction(items[0].id, funkgui::A11yAction::increment, 0);
        CHECK_NEAR(r.get("engine.bore"), 0.0833, 0.0);
        TEE_DRAW(r.host);
        // it becomes fixed while the keys are on it (a listed engine chosen): they go back to the driver
        r.place();
        r.board.a11yAction(items[0].id, funkgui::A11yAction::focus, 0);
        PRESS_KEYS(r.host, "right");
        CHECK(r.set->takesAllKeys() && r.doc.depth() == 1);
        r.set->place(r.bore, p);
        r.host.tick(1);
        CHECK(!r.set->takesAllKeys() && r.doc.depth() == 0);
        return 0;
    }

    // Escape in mid-drag: everything back, no undo step, the redo steps kept, and the rest of that press does nothing.
    TEST(testHandleEscape, "handle.escape")
    {
        HandleRig r;
        r.put("engine.stroke", 0.090);
        r.doc.undo();
        CHECK(r.doc.canRedo());
        const int steps = r.doc.steps();
        r.host.press(300, 200);
        r.host.moveTo(320, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.103, 0.0);
        PRESS_KEYS(r.host, "escape");
        CHECK_NEAR(r.get("engine.bore"), 0.0833, 0.0);
        CHECK(r.set->held() < 0 && r.doc.depth() == 0);
        r.host.moveTo(340, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.0833, 0.0);
        r.host.release();
        CHECK(!r.set->typing());                         // nor is it a press that types
        CHECK(r.doc.steps() == steps && r.doc.depth() == 0);
        CHECK(r.doc.canRedo());
        r.host.drag(300, 200, 310, 200);                 // and the next drag is a drag again
        CHECK_NEAR(r.get("engine.bore"), 0.093, 0.0);
        return 0;
    }

    // Typed at the handle: "86 x 86" in one step, units, a refusal that keeps the typing, both values or neither, and
    // nothing written by a press and an Enter.
    TEST(testHandleType, "handle.type")
    {
        HandleRig r;
        int steps = r.doc.steps();
        r.host.click(300, 200);                          // a press that does not move
        CHECK_MSG(r.set->typing() && r.set->typed() == "83.3", r.set->typed());
        TYPE_TEXT(r.host, "\n");
        CHECK(!r.set->typing() && r.doc.steps() == steps);
        const double odd = 0.0871234567891234;           // more figures than the typing shows: left alone, to the bit
        r.put("engine.bore", odd);
        r.host.click(300, 200);
        TYPE_TEXT(r.host, "\n");
        CHECK_NEAR(r.get("engine.bore"), odd, 0.0);
        r.host.click(300, 400);                          // nor does looking at a derived size state it
        CHECK_MSG(r.set->typed() == "333", r.set->typed());
        TYPE_TEXT(r.host, "\n");
        CHECK(r.set->derivedNow(r.runner));
        steps = r.doc.steps();
        const funkgui::Rect n = r.set->numberRect(r.bore);
        r.host.click(n.centreX(), n.centreY());
        CHECK(r.set->typing());
        TYPE_TEXT(r.host, "86 x 86\n");
        CHECK_NEAR(r.get("engine.bore"), 0.086, 0.0);
        CHECK_NEAR(r.get("engine.stroke"), 0.086, 0.0);
        CHECK(!r.set->typing() && r.doc.steps() == steps + 1);
        steps = r.doc.steps();
        r.host.click(300, 200);
        TYPE_TEXT(r.host, "87mmX3.386in\n");
        CHECK_NEAR(r.get("engine.bore"), 0.087, 0.0);
        CHECK_NEAR(r.get("engine.stroke"), 3.386 * 0.0254, 1e-9);
        // refused: out of the field's range, no number, half a pair, the second out of range: nothing moves
        for (const char* bad : { "300", "wide", "86 x", "86 x 900" })
        {
            const int before = r.doc.steps();
            r.host.click(300, 200);
            TYPE_TEXT(r.host, std::string(bad) + "\n");
            CHECK_MSG(r.set->typing() && !r.set->said().empty(), bad);
            CHECK_NEAR(r.get("engine.bore"), 0.087, 0.0);
            CHECK(r.doc.steps() == before && r.doc.depth() == 0);
            PRESS_KEYS(r.host, "escape");
            CHECK(!r.set->typing() && r.set->said().empty());
        }
        // a stop refuses with its reason, alone and in a pair (both taken back)
        r.boreMost = 0.090;
        for (const char* bad : { "95", "95 x 80" })
        {
            const int before = r.doc.steps();
            r.host.click(300, 200);
            TYPE_TEXT(r.host, std::string(bad) + "\n");
            CHECK_MSG(r.set->said() == "Out of range: at most 90.0 mm: the block's end", r.set->said());
            CHECK_NEAR(r.get("engine.bore"), 0.087, 0.0);
            CHECK_NEAR(r.get("engine.stroke"), 3.386 * 0.0254, 1e-9);
            CHECK(r.doc.steps() == before && r.doc.depth() == 0);
            PRESS_KEYS(r.host, "escape");
        }
        return 0;
    }

    // By keyboard alone: Tab to it, "86 x 86", the arrows, Shift, Delete, the second value, the next handle, Escape. And a
    // press does not take the driver's keys.
    TEST(testHandleKeys, "handle.keys")
    {
        HandleRig r;
        r.host.click(300, 200);
        PRESS_KEYS(r.host, "escape");
        CHECK(r.set->focused() == r.bore && !r.set->takesAllKeys());
        const double was = r.get("engine.bore");
        PRESS_KEYS(r.host, "up,right,5");
        CHECK_NEAR(r.get("engine.bore"), was, 0.0);
        CHECK(!r.set->typing());

        HandleRig k;
        PRESS_KEYS(k.host, "tab");
        CHECK(k.set->focused() == k.bore && k.set->takesAllKeys() && k.set->hot() == k.bore);
        const int steps = k.doc.steps();
        TYPE_TEXT(k.host, "86 x 86\n");                  // a digit begins it
        CHECK_NEAR(k.get("engine.bore"), 0.086, 0.0);
        CHECK_NEAR(k.get("engine.stroke"), 0.086, 0.0);
        CHECK(k.doc.steps() == steps + 1 && k.set->takesAllKeys());
        PRESS_KEYS(k.host, "right,right,up,shift+left");
        CHECK_NEAR(k.get("engine.bore"), 0.0889, 0.0);   // either pair of arrows moves a handle of one value
        k.host.tick(40);                                 // the burst rests: one undo step for the four
        CHECK(k.doc.steps() == steps + 2 && k.doc.depth() == 0);
        PRESS_KEYS(k.host, "delete");
        CHECK_NEAR(k.get("engine.bore"), 0.0833, 0.0);
        PRESS_KEYS(k.host, "tab");
        CHECK(k.set->focused() == k.peak);
        PRESS_KEYS(k.host, "right,up,shift+up");
        CHECK_NEAR(k.get("valve.centre"), 111.0, 0.0);
        CHECK_NEAR(k.get("valve.lift"), 0.01055, 1e-12);
        PRESS_KEYS(k.host, "return");
        CHECK_MSG(k.set->typing() && k.set->typed() == "111", k.set->typed());
        TYPE_TEXT(k.host, "105\t");                       // kept, and on to its second value
        CHECK_NEAR(k.get("valve.centre"), 105.0, 0.0);
        CHECK_MSG(k.set->typing() && k.set->typed() == "10.55", k.set->typed());
        TYPE_TEXT(k.host, "9.5\t");                       // and on to the next handle
        CHECK_NEAR(k.get("valve.lift"), 0.0095, 0.0);
        CHECK(!k.set->typing() && k.set->focused() == k.runner && k.set->takesAllKeys());
        PRESS_KEYS(k.host, "shift+tab");
        CHECK(k.set->focused() == k.peak);
        PRESS_KEYS(k.host, "escape");
        CHECK(!k.set->takesAllKeys() && k.board.focus() < 0);
        return 0;
    }

    // A stop: the drag, the arrows and the wheel stay on it and say why; the pointer back, it follows at once. A field's
    // own end is a stop too. A doubt stops nothing.
    TEST(testHandleStops, "handle.stops")
    {
        HandleRig r;
        r.boreMost = 0.0905;
        r.host.press(300, 200);
        r.host.moveTo(340, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.0905, 0.0);
        CHECK_MSG(r.set->said() == "Bore stops at 90.5 mm: the block's end", r.set->said());
        r.host.moveTo(305, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.088, 0.0);
        CHECK(r.set->said().empty());
        r.host.moveTo(340, 200);
        r.host.release();
        PRESS_KEYS(r.host, "tab");                       // (from a press Tab leaves the set)
        r.host.wheel(300, 200, 1.0f);
        CHECK_NEAR(r.get("engine.bore"), 0.0905, 0.0);
        r.boreMost = 1.0;
        r.doubt = "A wide one";
        r.host.press(300, 200);
        r.host.moveTo(700, 200);
        CHECK_NEAR(r.get("engine.bore"), 0.25, 0.0);
        CHECK_MSG(r.set->said() == "Bore stops at 250.0 mm: the most it takes", r.set->said());
        TEE_DRAW(r.host);                                // the hatched edge, the words and the doubt
        r.host.release();
        return 0;
    }

    // 0 is the simulator's own: shown as derived at the size in use, a drag starts from there and states it, Delete gives it back.
    TEST(testHandleDerived, "handle.derived")
    {
        HandleRig r;
        CHECK(r.set->derivedNow(r.runner) && r.get("intake.runner") == 0.0);
        CHECK_MSG(r.set->numberText(r.runner) == "333.0 mm", r.set->numberText(r.runner));
        r.host.press(300, 400);
        r.host.moveTo(304, 400);
        r.host.moveTo(300, 400);
        r.host.release();
        CHECK(r.set->derivedNow(r.runner) || r.get("intake.runner") == 0.333);
        r.host.drag(300, 400, 317, 400);
        CHECK_NEAR(r.get("intake.runner"), 0.350, 0.0);
        CHECK(!r.set->derivedNow(r.runner));
        r.host.drag(300, 400, 0, 400);                   // never dragged down to 0, which would mean the other thing
        r.host.drag(300, 400, 0, 400);
        CHECK_NEAR(r.get("intake.runner"), 0.0001, 1e-12);
        CHECK(!r.set->derivedNow(r.runner));
        CHECK(!r.set->takesAllKeys());
        PRESS_KEYS(r.host, "tab");                       // round to the handle last pressed: now it has the keys
        r.host.tick(1);
        CHECK(r.set->takesAllKeys() && r.set->focused() == r.runner);
        const int steps = r.doc.steps();
        PRESS_KEYS(r.host, "delete");
        CHECK(r.set->derivedNow(r.runner) && r.doc.steps() == steps + 1);
        return 0;
    }

    // Two ways at once; the nearest of two grips close together; the wheel's burst is one step; a value of the view's own
    // that writes two fields is one step; a pointer read another way.
    TEST(testHandleWays, "handle.ways")
    {
        HandleRig r;
        r.host.press(500, 150);
        r.host.moveTo(495, 140);
        CHECK_NEAR(r.get("valve.centre"), 105.0, 0.0);
        CHECK_NEAR(r.get("valve.lift"), 0.011, 0.0);
        CHECK(r.host.cursor() == funkgui::Cursor::resizeAll);
        r.host.release();
        CHECK(r.doc.steps() == 1);

        tee::ui::HandlePlace near;
        near.grip = { 512, 150 };
        near.xPerPx = 0.001;
        near.numberShown = false;
        r.set->place(r.runner, near);
        r.host.press(504, 150);
        r.host.release();
        CHECK(r.set->focused() == r.peak);
        PRESS_KEYS(r.host, "escape");
        r.host.press(509, 150);
        r.host.release();
        CHECK(r.set->focused() == r.runner);
        PRESS_KEYS(r.host, "escape");
        r.place();

        const int steps = r.doc.steps();
        r.host.wheel(300, 200, 1.0f);
        r.host.wheel(300, 200, 1.0f);
        CHECK_NEAR(r.get("engine.bore"), 0.085, 0.0);    // 83.3: 84, then 85
        CHECK(r.doc.steps() == steps);
        r.host.tick(40);
        CHECK(r.doc.steps() == steps + 1 && r.doc.depth() == 0);

        using namespace tee::ui;
        HandleDef both;
        both.name = "Both";
        both.x = fieldValue(r.doc, "engine.bore");
        both.x.set = [&r](double v) {
            r.put("engine.bore", v);
            r.put("engine.stroke", 2.0 * v);
        };
        const int b = r.set->add(both);
        HandleDef geared;
        geared.name = "Compression";
        geared.y = fieldValue(r.doc, "engine.compression");
        geared.read = [](double from, funkgui::Point a, funkgui::Point now) { return from + (a.y - now.y) / 20.0; };
        const int g = r.set->add(geared);
        CHECK(r.set->add({}) < 0);                       // a handle of nothing is none
        HandlePlace p;
        p.grip = { 100, 500 };
        p.xPerPx = 0.001;
        r.set->place(b, p);
        p.grip = { 200, 500 };
        r.set->place(g, p);
        const int before = r.doc.steps();
        r.host.drag(100, 500, 105, 500);
        CHECK_NEAR(r.get("engine.bore"), 0.090, 0.0);
        CHECK_NEAR(r.get("engine.stroke"), 0.180, 1e-12);
        CHECK(r.doc.steps() == before + 1);
        r.host.drag(200, 500, 200, 470);
        CHECK_NEAR(r.get("engine.compression"), 11.5, 0.0);
        return 0;
    }

    // Read aloud: a slider a value, named, with its unit; it steps, takes a value, and opens the typing. Help names it.
    TEST(testHandleA11y, "handle.a11y")
    {
        HandleRig r;
        std::vector<funkgui::A11yItem> items;
        r.board.accessibility(items);
        CHECK(items.size() == 4);
        if (items.size() != 4)
            return 0;
        CHECK_MSG(items[0].title == "Bore" && items[0].value == "83.3 mm", items[0].title + " " + items[0].value);
        CHECK(items[0].role == funkgui::A11yRole::slider && !items[0].help.empty());
        CHECK_NEAR(items[0].v, 83.3, 1e-9);
        CHECK_NEAR(items[0].hi, 250.0, 1e-9);
        CHECK_NEAR(items[0].step, 1.0, 1e-9);
        CHECK_MSG(items[2].title == "Intake cam, Lift", items[2].title);
        CHECK_MSG(items[3].value == "333.0 mm, the simulator's own", items[3].value);
        r.board.a11yAction(items[0].id, funkgui::A11yAction::increment, 0);
        CHECK_NEAR(r.get("engine.bore"), 0.084, 0.0);
        r.board.a11yAction(items[0].id, funkgui::A11yAction::setValue, 86.0);
        CHECK_NEAR(r.get("engine.bore"), 0.086, 1e-15);
        PRESS_KEYS(r.host, "tab");
        r.board.a11yAction(items[2].id, funkgui::A11yAction::press, 0);
        CHECK(r.set->typing() && r.set->typed() == "10");
        PRESS_KEYS(r.host, "escape");
        PRESS_KEYS(r.host, "escape");
        r.host.move(300, 200);
        r.host.tick(60);
        CHECK(r.board.tooltip().shown());
        return 0;
    }

    // The states side by side, a picture to look at (out/ui/handles.png; no golden): at rest, held with its words and a doubt
    // at its stop, typed and refused, reached by the keyboard.
    TEST(testHandlePicture, "handle.picture")
    {
        funkgui::Image sheet;
        const auto shot = [&sheet](HandleRig& r) {
            r.host.tick(20);
            const funkgui::Image one = funkgui::rasterise(TEE_DRAW(r.host), funkgui::FontService::get().atlas(), 1);
            sheet.w = one.w;
            sheet.h += one.h;
            sheet.rgba.insert(sheet.rgba.end(), one.rgba.begin(), one.rgba.end());
        };
        HandleRig rest;
        shot(rest);
        HandleRig held;
        held.boreMost = 0.0905;
        held.doubt = "Stroke over bore under 0.5 to 2: wider than any production engine's";
        held.host.press(300, 200);
        held.host.moveTo(340, 200);
        shot(held);
        held.host.release();
        HandleRig typed;
        typed.host.click(300, 200);
        TYPE_TEXT(typed.host, "86 x 900\n");
        shot(typed);
        HandleRig keys;
        PRESS_KEYS(keys.host, "tab,tab");
        shot(keys);
        std::filesystem::create_directories(kOutDir);
        CHECK(tee::test::writePng(sheet, (kOutDir / "handles.png").string()));
        return 0;
    }

    // Laid over a whole stage, it takes a press on a grip or a number and nowhere else; at rest nothing moves and its key
    // stands still; every state draws with no call refused; a handle hidden while it is held ends its drag.
    TEST(testHandleRest, "handle.rest")
    {
        HandleRig r;
        CHECK(!r.set->contains({ 230, 200 }) && !r.set->contains({ 700, 500 }));
        CHECK(r.set->contains({ 300, 205 }) && r.set->contains({ 230, 260 }));
        CHECK(!r.set->contains({ 200, 260 }));           // nor on its dimension line
        r.host.tick(60);
        const uint64_t key = r.set->drawKey();
        CHECK(r.set->settled());
        for (int i = 0; i < 30; ++i)
        {
            r.place();
            r.host.tick(1);
        }
        CHECK(r.set->drawKey() == key && r.set->settled());
        TEE_DRAW(r.host);
        r.host.move(300, 200);
        r.host.tick(20);
        TEE_DRAW(r.host);
        CHECK(r.set->drawKey() != key);
        r.host.press(300, 200);
        r.host.moveTo(310, 200);
        TEE_DRAW(r.host);
        CHECK(r.doc.depth() == 1);
        tee::ui::HandlePlace gone;
        gone.shown = false;
        r.set->place(r.bore, gone);
        r.host.tick(1);
        CHECK(r.doc.depth() == 0 && r.set->held() < 0);
        r.host.release();
        CHECK(r.doc.depth() == 0 && !r.set->typing());
        r.place();
        PRESS_KEYS(r.host, "tab,8");
        TEE_DRAW(r.host);
        return 0;
    }
