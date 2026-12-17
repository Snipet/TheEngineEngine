// tests/ui/KeyTests.inc: card FG4 (FunkGui 0.29.0's keys): a key's release (Panel::keyUp), a held key's repeats
// (KeyEvent::repeat) and F1, on the kit's GuiPanel and Board. Included by Tests.cpp, inside its namespace.
//
// FunkGui's HeadlessHost sends no release, no repeat and no F1 to F12 (its keys() grammar names none: a finding of
// FG4's, M1 in docs/handoffs/fg4-keys.md), so these cases call the Panel as a desktop host does: Panel::key with the
// event it would build, Panel::keyUp at the release. pressKey below is that stand-in, in one place.

    funkgui::KeyEvent keyOf(funkgui::Key k, bool repeat = false)
    {
        funkgui::KeyEvent e;
        e.key = k;
        e.repeat = repeat;
        if (k == funkgui::Key::space)
            e.ch = U' ';
        return e;
    }

    // A desktop host's press of a key held for `repeats` repeats `gap` seconds apart (the first after `delay`), then let
    // go: key(), key(repeat) ..., keyUp(); the host ticked between. `release` false: the key still held at the end.
    void pressKey(funkgui::HeadlessHost& host, funkgui::Panel& panel, funkgui::Key k, int repeats = 0, float delay = 0.5f,
                  float gap = 0.033f, bool release = true)
    {
        panel.key(keyOf(k));
        for (int i = 0; i < repeats; ++i)
        {
            host.tick(std::max(1, static_cast<int>(std::lround((i == 0 ? delay : gap) * 60.0f))));
            panel.key(keyOf(k, true));
        }
        if (release)
            panel.keyUp(keyOf(k));
    }

    // The DISPLAYS page's box with down=hold, its rect.
    funkgui::Rect holdBox(Rig& rig)
    {
        const auto& nodes = rig.panel.spec().gui.nodes;
        for (std::size_t i = 0; i < nodes.size(); ++i)
            if (nodes[i].kind == GuiKind::box && nodes[i].pointer.any())
                return rig.panel.view().places().rects[i];
        return {};
    }

    // Space on an element with down= presses it until the key's release, on a host that sends releases (a desktop
    // window: GuiPanel::Options::keyReleases on): held past the system's repeat delay and through its repeats it stays
    // down, written once, and the release lets it go; Return the same, and another key's release does not.
    // Fails under: the press ended by the 0.3 s timer alone (FunkGui <= 0.28.0's way).
    TEST(testPointerKeyRelease, "pointer.key.release")
    {
        Rig rig;
        rig.panel.setKeyReleases(true);
        CHECK(rig.page("DISPLAYS"));
        const funkgui::Rect b = holdBox(rig);
        CHECK(b.w > 0.0f);
        rig.host.click(b.centreX(), b.centreY());        // the focus (a click presses and lets go)
        CHECK_NEAR(rig.player.plain("hold"), 0.0, 0.0);
        const int sets = rig.player.sets;
        pressKey(rig.host, rig.panel, funkgui::Key::space, 20, 0.5f, 0.033f, false);
        rig.host.tick(30);                               // held, the repeats over: still down
        CHECK_NEAR(rig.player.plain("hold"), 1.0, 0.0);
        CHECK(rig.player.sets == sets + 1);              // written once: no let-go and press again between repeats
        rig.panel.keyUp(keyOf(funkgui::Key::space));
        CHECK_NEAR(rig.player.plain("hold"), 0.0, 0.0);
        CHECK(rig.player.sets == sets + 2);
        pressKey(rig.host, rig.panel, funkgui::Key::enter, 0, 0.0f, 0.0f, false);
        rig.panel.keyUp(keyOf(funkgui::Key::up));
        rig.host.tick(60);
        CHECK_NEAR(rig.player.plain("hold"), 1.0, 0.0);
        rig.panel.keyUp(keyOf(funkgui::Key::enter));
        CHECK_NEAR(rig.player.plain("hold"), 0.0, 0.0);
        return 0;
    }

    // A key's press never sticks when its release is lost (the lead's rule: it may be START's crank): with releases on,
    // it also ends at a pointer press, when its element loses the focus, when hidden, at closeGestures, and as a net
    // PointerSink::kKeyNet after the last press or repeat with no release (FunkGui's D-4: a release that reaches
    // nobody), while repeats keep it as long as the key is held. Fails under: any of those ways out removed.
    TEST(testPointerKeyEnds, "pointer.key.ends")
    {
        Rig rig;
        rig.panel.setKeyReleases(true);
        CHECK(rig.page("DISPLAYS"));
        const funkgui::Rect b = holdBox(rig);
        const auto focusBox = [&] { rig.host.click(b.centreX(), b.centreY()); };
        const auto down = [&] { return rig.player.plain("hold"); };
        const auto hold = [&] { pressKey(rig.host, rig.panel, funkgui::Key::space, 0, 0.0f, 0.0f, false); };
        // the net: a release that reaches nobody
        focusBox();
        hold();
        rig.host.tick(144);                              // 2.4 s
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.host.tick(12);                               // 2.6 s: the net (kKeyNet, 2.5 s: REV's finding 12)
        CHECK_NEAR(down(), 0.0, 0.0);
        // repeats keep it past the net while the key is held
        pressKey(rig.host, rig.panel, funkgui::Key::space, 100, 0.5f, 0.033f, false);   // about 3.8 s
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.panel.keyUp(keyOf(funkgui::Key::space));
        CHECK_NEAR(down(), 0.0, 0.0);
        // a pointer press (the pointer's own press takes over, and its release lets go)
        hold();
        rig.host.press(b.centreX(), b.centreY());
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.host.release();
        CHECK_NEAR(down(), 0.0, 0.0);
        rig.host.tick(120);
        CHECK_NEAR(down(), 0.0, 0.0);
        // the focus lost (Tab to the next stop)
        focusBox();
        hold();
        PRESS_KEYS(rig.host, "tab");
        CHECK(rig.host.log.keysIgnored == 0);
        CHECK_NEAR(down(), 0.0, 0.0);
        // hidden (another page)
        focusBox();
        hold();
        CHECK_NEAR(down(), 1.0, 0.0);
        CHECK(rig.page("SWITCHES"));
        CHECK_NEAR(down(), 0.0, 0.0);
        CHECK(rig.page("DISPLAYS"));
        // closeGestures (the host going)
        focusBox();
        hold();
        rig.panel.closeGestures();
        CHECK_NEAR(down(), 0.0, 0.0);
        return 0;
    }

    // Releases off (the default: HeadlessHost, a browser): Space presses down= for PointerSink::kKeyHold and a repeat
    // renews it, exactly as before 0.29.0; a release is not trusted.
    TEST(testPointerKeyTimer, "pointer.key.timer")
    {
        Rig rig;
        CHECK(rig.page("DISPLAYS"));
        const funkgui::Rect b = holdBox(rig);
        rig.host.click(b.centreX(), b.centreY());
        PRESS_KEYS(rig.host, "space");
        CHECK(rig.host.log.keysIgnored == 0);
        CHECK_NEAR(rig.player.plain("hold"), 1.0, 0.0);
        rig.panel.keyUp(keyOf(funkgui::Key::space));     // off: not trusted
        CHECK_NEAR(rig.player.plain("hold"), 1.0, 0.0);
        rig.host.tick(12);                               // 0.2 s
        CHECK_NEAR(rig.player.plain("hold"), 1.0, 0.0);
        rig.panel.key(keyOf(funkgui::Key::space, true)); // a repeat renews it
        rig.host.tick(12);
        CHECK_NEAR(rig.player.plain("hold"), 1.0, 0.0);
        rig.host.tick(12);                               // 0.4 s after the repeat: run out
        CHECK_NEAR(rig.player.plain("hold"), 0.0, 0.0);
        return 0;
    }

    // A held key's repeats: what acts once acts once (a switch, a button, a toggle, a field's Return, a dialog's answer);
    // what steps steps on (a stepper's arrows). Fails under: KeyEvent::repeat not read (each repeat flips, presses,
    // begins and commits, answers).
    TEST(testKeysRepeatOnce, "keys.repeat.once")
    {
        {
            Rig rig;                                     // a GuiPanel switch
            CHECK(rig.page("SWITCHES"));
            const funkgui::Point p = rig.centreOf("sync");
            rig.host.click(p.x, p.y);
            CHECK_NEAR(rig.player.plain("sync"), 1.0, 0.0);
            pressKey(rig.host, rig.panel, funkgui::Key::space, 5);
            CHECK_NEAR(rig.player.plain("sync"), 0.0, 0.0);
        }
        {
            BoardRig rig;                                // a Board's button, toggle and field
            int pressed = 0;
            rig.place<tee::ui::Button>({ 20, 20, 120, 30 }, std::string("Go"), [&] { ++pressed; });
            rig.place<tee::ui::Toggle>({ 20, 60, 200, 28 }, rig.port("boost.blowOff"), std::string("Blow-off"));
            std::string name = "Stock V8";
            auto& f = rig.place<tee::ui::TextField>({ 20, 100, 360, 28 }, std::string("Name"), [&] { return name; },
                                                     [&](const std::string& s) { name = s; return true; });
            PRESS_KEYS(rig.host, "tab");
            pressKey(rig.host, rig.board, funkgui::Key::enter, 5);
            CHECK(pressed == 1);
            PRESS_KEYS(rig.host, "tab");
            const double before = rig.value("boost.blowOff");
            pressKey(rig.host, rig.board, funkgui::Key::space, 5);
            CHECK(rig.value("boost.blowOff") == 1.0 - before);
            PRESS_KEYS(rig.host, "tab");
            pressKey(rig.host, rig.board, funkgui::Key::enter, 5);   // the press that opens the field, held
            CHECK(f.editing());
            TYPE_TEXT(rig.host, "x");
            pressKey(rig.host, rig.board, funkgui::Key::enter);
            CHECK(!f.editing() && name == "x");
        }
        {
            tee::ui::AskDialog ask(7);                   // a Return still held from before answers nothing
            int answers = 0;
            ask.open("Load it?", "LOAD", "KEEP", [&](bool) { ++answers; });
            CHECK(ask.type(keyOf(funkgui::Key::enter, true)));
            CHECK(ask.type(keyOf(funkgui::Key::space, true)));
            CHECK(ask.isOpen() && answers == 0);
            CHECK(ask.type(keyOf(funkgui::Key::enter)));
            CHECK(!ask.isOpen() && answers == 1);
        }
        {
            BoardRig rig;                                // a stepper steps on with the repeats
            tee::ui::FieldPort& level = rig.port("boost.level");
            rig.place<tee::ui::Stepper>({ 20, 20, 320, 28 }, level, std::string("Boost"),
                                        [&](float v) { return level.text(v); }, 0.05f);
            PRESS_KEYS(rig.host, "tab");
            pressKey(rig.host, rig.board, funkgui::Key::up, 2);
            CHECK_NEAR(rig.value("boost.level"), 110e3, 1.0);   // 80 kPa and three steps of 10
        }
        return 0;
    }

    // F1 shows the help of what has the keyboard's focus at once (no dwell), on a Board and on a GuiPanel, and it stays
    // while the focus does; nothing focused: F1 is not taken. Fails under: F1 not handled (the help after a dwell only,
    // and on a Board a key sends it away).
    TEST(testKeysF1Help, "keys.f1.help")
    {
        {
            BoardRig rig;
            auto& b = rig.place<tee::ui::Button>({ 20, 20, 120, 30 }, std::string("Go"), [] {});
            b.setHelp("Starts the engine.");
            CHECK(!rig.board.key(keyOf(funkgui::Key::f1)));   // no focus: not taken
            rig.host.click(80, 35);                          // the focus by a click: no ring, no help by itself
            rig.host.move(600, 500);
            rig.host.tick(60);
            CHECK(!rig.board.tooltip().shown());
            CHECK(rig.board.key(keyOf(funkgui::Key::f1)));
            CHECK(rig.board.tooltip().shown());
            CHECK(rig.board.tooltip().text().find("Starts the engine.") != std::string::npos);
            rig.host.tick(60);
            CHECK(rig.board.tooltip().shown());
            CHECK(rig.board.key(keyOf(funkgui::Key::escape)));   // a key sends it away
            CHECK(!rig.board.tooltip().shown());
        }
        {
            Rig rig;
            const funkgui::Point p = rig.centreOf("cutoff");
            rig.host.click(p.x, p.y);
            rig.panel.pointerExit();                     // the pointer gone: the help is the keyboard's
            rig.host.tick(60);
            CHECK(!rig.panel.tooltip().shown());
            CHECK(rig.panel.key(keyOf(funkgui::Key::f1)));
            CHECK(rig.panel.tooltip().shown());
            CHECK(rig.panel.tooltip().text().find("cutoff") != std::string::npos);
            rig.host.tick(60);
            CHECK(rig.panel.tooltip().shown());
        }
        return 0;
    }

    // The reference strip's START by Space (the lead's rule, FG4: the same release rule as down=): held until the key's
    // release where the host sends releases, by kKeyHold (1.5 s, renewed by repeats) as the net for a release that is
    // lost, and as before (the timer alone, a release not heard) where it sends none; the shift buttons act once a
    // press, whatever the repeats. Fails under: StripButton::keyUp removed, or a repeat shifting again.
    TEST(testRefStripKeys, "ref.strip.keys")
    {
        for (const bool releases : { true, false })
        {
            MockPlayer player;
            Services app;
            RefPanel panel(Sources{ { "panel.gui", kWithKeys } }, player, app.make(), { 0, 0, {}, false });
            panel.setKeyReleases(releases);
            funkgui::HeadlessHost host(panel, 0, 2.0f);
            host.tick(2);
            const funkgui::Rect start = panel.startRect();
            host.click(start.centreX(), start.centreY());   // the focus
            CHECK(!app.asked.startHeld);
            pressKey(host, panel, funkgui::Key::space, 10, 0.5f, 0.033f, false);
            CHECK(app.asked.startHeld);
            panel.keyUp(keyOf(funkgui::Key::space));
            CHECK(app.asked.startHeld == !releases);     // let go at once only where releases are heard
            host.tick(96);                                // 1.6 s: the net (or the old timer)
            CHECK(!app.asked.startHeld);
            const funkgui::Rect up = panel.shiftRect(true);
            host.click(up.centreX(), up.centreY());
            CHECK(app.asked.shiftUp == 1);
            pressKey(host, panel, funkgui::Key::space, 6);
            CHECK(app.asked.shiftUp == 2);
        }
        return 0;
    }

    // F1 on the inspector's rows (the lead's ask: where F1 pays most): the focused row's help at once (its field's
    // label, its ui::help), whatever row the pointer rests on; it stays while nothing moves. Fails under: RowsPage::key
    // not setting the hover aside (the hovered row's help shows), or Board::key's F1 removed (nothing shows).
    TEST(testInspectF1, "inspect.f1")
    {
        tee::ui::MemoryDoc doc{ tee::test::mockFields() };
        tee::ui::Units units;
        std::vector<int> fields;
        for (const char* s : { "engine", "boost" })
            for (const int f : tee::ui::sectionFields(doc, s))
                fields.push_back(f);
        tee::ui::RowsPage page(doc, units, tee::ui::outlineOf(doc, fields), 600, 900);
        page.place(600, 900, { 20, 20, 340, 820 });
        funkgui::HeadlessHost host(page, 0, 2.0f);
        host.tick(10);
        tee::ui::FieldInspector& rows = page.rows();
        CHECK(page.focusFirst());
        rows.edit(tee::ui::EditCommand::rowDown, false);
        host.tick(1);
        const int focused = rows.focusedField();
        CHECK(focused >= 0);
        // the pointer on another field's row
        int other = -1;
        for (std::size_t i = 0; i < rows.rows().size() && other < 0; ++i)
            if (rows.rows()[i].kind == tee::ui::FieldInspector::Row::Kind::field && static_cast<int>(i) != rows.focusedRow())
                other = static_cast<int>(i);
        CHECK(other >= 0);
        const funkgui::Rect r = rows.rowRect(other);
        host.move(r.x + 12.0f, r.centreY());
        host.tick(1);
        CHECK(!page.tooltip().shown());
        CHECK(page.key(keyOf(funkgui::Key::f1)));
        CHECK(page.tooltip().shown());
        const std::string label = doc.info(focused).label;
        CHECK_MSG(page.tooltip().text().find(label) != std::string::npos, page.tooltip().text() + " / wanted " + label);
        host.tick(60);
        CHECK(page.tooltip().shown());
        return 0;
    }

    // REV's finding 9 (17 Dec): F1's help stays on the focus while the pointer RESTS on another control (a person's
    // pointer nearly always rests on one); a key, a press, or the pointer MOVING lets it go, and the hover help comes
    // back as before. Fails under: tick's hover taking the help over the next frame (F1's help "flashes").
    TEST(testKeysF1Pinned, "keys.f1.pinned")
    {
        {
            BoardRig rig;
            auto& a = rig.place<tee::ui::Button>({ 20, 20, 120, 30 }, std::string("Go"), [] {});
            auto& b = rig.place<tee::ui::Button>({ 20, 80, 120, 30 }, std::string("Stop"), [] {});
            a.setHelp("Starts the engine.");
            b.setHelp("Stops the engine.");
            PRESS_KEYS(rig.host, "tab");                     // the focus on Go
            rig.host.move(80, 95);                           // the pointer rests on Stop
            rig.host.tick(60);
            CHECK(rig.board.tooltip().text().find("Stops") != std::string::npos);
            CHECK(rig.board.key(keyOf(funkgui::Key::f1)));
            rig.host.tick(1);
            CHECK(rig.board.tooltip().shown());
            CHECK_MSG(rig.board.tooltip().text().find("Starts") != std::string::npos, rig.board.tooltip().text());
            rig.host.tick(60);                               // resting, a second: still the focus's
            CHECK_MSG(rig.board.tooltip().text().find("Starts") != std::string::npos, rig.board.tooltip().text());
            rig.host.move(82, 96);                           // the pointer moves: the hover's again, after its dwell
            rig.host.tick(60);
            CHECK_MSG(rig.board.tooltip().text().find("Stops") != std::string::npos, rig.board.tooltip().text());
            CHECK(rig.board.key(keyOf(funkgui::Key::f1)));   // pinned again; a key lets it go
            rig.host.tick(5);
            CHECK(rig.board.tooltip().text().find("Starts") != std::string::npos);
            PRESS_KEYS(rig.host, "escape");
            rig.host.tick(60);
            CHECK(!rig.board.tooltip().shown() || rig.board.tooltip().text().find("Starts") == std::string::npos);
        }
        {
            Rig rig;
            const funkgui::Point p = rig.centreOf("cutoff"), q = rig.centreOf("resonance");
            rig.host.click(p.x, p.y);                        // the focus on cutoff
            rig.host.move(q.x, q.y);                         // the pointer rests on resonance
            rig.host.tick(60);
            CHECK(rig.panel.key(keyOf(funkgui::Key::f1)));
            rig.host.tick(1);
            CHECK(rig.panel.tooltip().shown());
            CHECK_MSG(rig.panel.tooltip().text().find("cutoff") != std::string::npos, rig.panel.tooltip().text());
            rig.host.tick(60);
            CHECK_MSG(rig.panel.tooltip().text().find("cutoff") != std::string::npos, rig.panel.tooltip().text());
            rig.host.click(q.x, q.y);                        // a press lets it go
            rig.host.tick(60);
            CHECK(!rig.panel.tooltip().shown() || rig.panel.tooltip().text().find("cutoff") == std::string::npos);
        }
        return 0;
    }

    // REV's finding 15 (17 Dec): the repeats of the key whose press opened a field are swallowed: Space held on a closed
    // TextField opens it (its text all selected) and does not then type spaces over the text; a space bar held in an
    // open field still types spaces. Fails under: the first repeat reaching the editing branch (the name wiped).
    TEST(testKeysRepeatOpenField, "keys.repeat.field")
    {
        BoardRig rig;
        std::string name = "Stock V8";
        auto& f = rig.place<tee::ui::TextField>({ 20, 20, 360, 28 }, std::string("Name"), [&] { return name; },
                                                 [&](const std::string& s) { name = s; return true; });
        PRESS_KEYS(rig.host, "tab");
        pressKey(rig.host, rig.board, funkgui::Key::space, 8);   // held: opens, then repeats
        CHECK(f.editing());
        CHECK_MSG(f.buffer() == "Stock V8", f.buffer());
        PRESS_KEYS(rig.host, "end");
        pressKey(rig.host, rig.board, funkgui::Key::space, 2);   // held in the open field: three spaces
        CHECK_MSG(f.buffer() == "Stock V8   ", f.buffer());
        PRESS_KEYS(rig.host, "escape");
        CHECK(name == "Stock V8");
        return 0;
    }

    // REV's finding 15, the inspector's rows: a held Enter or Space acts once a press: a toggle flips once (one undo
    // step), a heading folds once, the Enter that opened a value for typing does not commit it. Fails under: a row acting
    // on every repeat (each an undo entry).
    TEST(testInspectRepeatOnce, "inspect.repeat")
    {
        InspectRig rig(tee::ui::FieldInspector::Style::rows);
        tee::ui::FieldInspector& col = *rig.col;
        PRESS_KEYS(rig.host, "tab");                     // the board's keys on the rows
        const auto rowOf = [&](tee::ui::FieldInspector::Row::Kind kind, int field) {
            for (std::size_t i = 0; i < col.rows().size(); ++i)
                if (col.rows()[i].kind == kind && (field < 0 || col.rows()[i].field == field))
                    return static_cast<int>(i);
            return -1;
        };
        const auto focusOn = [&](int row) {
            CHECK(col.focusFirst());
            for (int k = 0; k < 400 && col.focusedRow() < row; ++k)
                col.edit(tee::ui::EditCommand::rowDown, false);
            for (int k = 0; k < 400 && col.focusedRow() > row; ++k)
                col.edit(tee::ui::EditCommand::rowUp, false);
            CHECK(col.focusedRow() == row);
        };
        // a toggle
        const int blowOff = rig.f("boost.blowOff");
        focusOn(rowOf(tee::ui::FieldInspector::Row::Kind::field, blowOff));
        const double before = rig.value("boost.blowOff");
        const int steps = rig.doc.steps();
        pressKey(rig.host, rig.board, funkgui::Key::space, 6);
        CHECK(rig.value("boost.blowOff") == 1.0 - before);
        CHECK(rig.doc.steps() == steps + 1);
        pressKey(rig.host, rig.board, funkgui::Key::enter, 6);
        CHECK(rig.value("boost.blowOff") == before);
        CHECK(rig.doc.steps() == steps + 2);
        // a number: the Enter that opens it for typing, held, does not commit it
        const int level = rig.f("boost.level");
        focusOn(rowOf(tee::ui::FieldInspector::Row::Kind::field, level));
        pressKey(rig.host, rig.board, funkgui::Key::enter, 6);
        CHECK(col.typing() && col.typedField() == level);
        PRESS_KEYS(rig.host, "escape");
        // a heading folds once
        const int heading = rowOf(tee::ui::FieldInspector::Row::Kind::heading, -1);
        focusOn(heading);
        const bool folded = col.rows()[static_cast<std::size_t>(heading)].folded;
        pressKey(rig.host, rig.board, funkgui::Key::space, 5);
        CHECK(col.rows()[static_cast<std::size_t>(heading)].folded == !folded);
        return 0;
    }

    // REV's finding 12 (the lead's restated rule, 17 Dec): with releases on, the net is PointerSink::kKeyNet (2.5 s) of
    // the host's clock after the last press or repeat: a first repeat as late as macOS's longest delay (1.8 s) finds the
    // press still held; with no repeat and no release the net lets go, and a repeat after that presses nothing again;
    // the Panel losing the keyboard (keysLost: focus lost, minimised, hidden) lets go at once. (HeadlessHost's clock moves
    // only as it ticks, so wall time against frame time is not separable here: the code reads HostServices::nowSeconds.)
    // Fails under: the net at 1.5 s, a late repeat pressing again, or keysLost doing nothing.
    TEST(testPointerKeyNet, "pointer.key.net")
    {
        Rig rig;
        rig.panel.setKeyReleases(true);
        CHECK(rig.page("DISPLAYS"));
        const funkgui::Rect b = holdBox(rig);
        rig.host.click(b.centreX(), b.centreY());
        const auto down = [&] { return rig.player.plain("hold"); };
        // a late first repeat (1.8 s), then the system's rate: held throughout, written once
        int sets = rig.player.sets;
        pressKey(rig.host, rig.panel, funkgui::Key::space, 30, 1.8f, 0.033f, false);
        CHECK_NEAR(down(), 1.0, 0.0);
        CHECK(rig.player.sets == sets + 1);
        rig.panel.keyUp(keyOf(funkgui::Key::space));
        CHECK_NEAR(down(), 0.0, 0.0);
        // no repeat, no release: held at 2.4 s, let go by 2.6 s; a repeat after the net presses nothing
        pressKey(rig.host, rig.panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        rig.host.tick(144);
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.host.tick(12);
        CHECK_NEAR(down(), 0.0, 0.0);
        sets = rig.player.sets;
        rig.panel.key(keyOf(funkgui::Key::space, true));
        rig.host.tick(2);
        CHECK_NEAR(down(), 0.0, 0.0);
        CHECK(rig.player.sets == sets);
        // the keyboard lost by the Panel
        pressKey(rig.host, rig.panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.panel.keysLost();
        CHECK_NEAR(down(), 0.0, 0.0);
        return 0;
    }

    // The same for START (REV's finding 12): with releases on a first repeat at 1.8 s finds the starter still held;
    // the net lets go after 2.5 s with no repeat; a repeat after that never engages it again (the net made a second
    // engagement of the starter); keysLost lets go. Off (no releases): a repeat after START's 1.5 s timer has run out
    // engages nothing either. Fails under: the 1.5 s net, a repeat that press()es, or keysLost doing nothing.
    TEST(testRefStripNet, "ref.strip.net")
    {
        for (const bool releases : { true, false })
        {
            MockPlayer player;
            Services app;
            RefPanel panel(Sources{ { "panel.gui", kWithKeys } }, player, app.make(), { 0, 0, {}, false });
            panel.setKeyReleases(releases);
            funkgui::HeadlessHost host(panel, 0, 2.0f);
            host.tick(2);
            const funkgui::Rect start = panel.startRect();
            host.click(start.centreX(), start.centreY());   // the focus
            if (releases)
            {
                pressKey(host, panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
                host.tick(108);                            // 1.8 s, no repeat yet: still held (the net is 2.5 s)
                CHECK(app.asked.startHeld);
                panel.keyUp(keyOf(funkgui::Key::space));
                CHECK(!app.asked.startHeld);
                pressKey(host, panel, funkgui::Key::space, 10, 1.8f, 0.033f, false);
                CHECK(app.asked.startHeld);
                panel.keyUp(keyOf(funkgui::Key::space));
                CHECK(!app.asked.startHeld);
            }
            pressKey(host, panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
            host.tick(156);                                // 2.6 s: the net (or, off, the 1.5 s timer)
            CHECK(!app.asked.startHeld);
            const int calls = app.calls;
            panel.key(keyOf(funkgui::Key::space, true));   // a late repeat
            host.tick(2);
            CHECK(!app.asked.startHeld);
            CHECK(app.calls == calls);
            pressKey(host, panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
            CHECK(app.asked.startHeld);
            panel.keysLost();
            CHECK(!app.asked.startHeld);
        }
        return 0;
    }

    // REV's finding 17 and the lead's (B), 17 Dec, on a down=: a hold belongs to the key that began it until THAT key's
    // release (a second key tapped meanwhile does not take it over); after the net, a late repeat writes nothing, the
    // release after it is taken quietly, and a fresh press works; closeGestures lets go of a key's hold. Fails under:
    // heldBy_ taken by each press, a late repeat pressing, or closeGestures leaving the hold.
    TEST(testPointerKeyOwner, "pointer.key.owner")
    {
        Rig rig;
        rig.panel.setKeyReleases(true);
        CHECK(rig.page("DISPLAYS"));
        const funkgui::Rect b = holdBox(rig);
        rig.host.click(b.centreX(), b.centreY());
        const auto down = [&] { return rig.player.plain("hold"); };
        // Space holds; Return tapped meanwhile; Space still down and its repeats keep it; Space's release lets go
        pressKey(rig.host, rig.panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        pressKey(rig.host, rig.panel, funkgui::Key::enter);
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.host.tick(60);
        rig.panel.key(keyOf(funkgui::Key::space, true));
        rig.host.tick(30);
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.panel.keyUp(keyOf(funkgui::Key::space));
        CHECK_NEAR(down(), 0.0, 0.0);
        // (B): after the net, a late repeat writes nothing; the release after it is quiet; a fresh press works
        pressKey(rig.host, rig.panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        rig.host.tick(156);
        CHECK_NEAR(down(), 0.0, 0.0);
        const int sets = rig.player.sets;
        rig.panel.key(keyOf(funkgui::Key::space, true));
        rig.host.tick(2);
        rig.panel.keyUp(keyOf(funkgui::Key::space));
        rig.host.tick(2);
        CHECK(rig.player.sets == sets);
        CHECK_NEAR(down(), 0.0, 0.0);
        pressKey(rig.host, rig.panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        CHECK_NEAR(down(), 1.0, 0.0);
        // closeGestures (the window going) while the key holds
        rig.panel.closeGestures();
        CHECK_NEAR(down(), 0.0, 0.0);
        return 0;
    }

    // REV's finding 17 on START: a hold belongs to the key that began it (Return tapped while Space holds does not
    // end it at Return's release); a screen reader's press is not ended by a keyboard release; closeGestures (the
    // window closed while Space holds START) lets the starter go; after the net, a late repeat and its release do
    // nothing, and a fresh press engages. Fails under: heldBy_ taken by each press, keyUp ending an accessibility
    // press, or closeGestures leaving model_.out.startHeld on.
    TEST(testRefStripOwner, "ref.strip.owner")
    {
        MockPlayer player;
        Services app;
        RefPanel panel(Sources{ { "panel.gui", kWithKeys } }, player, app.make(), { 0, 0, {}, false });
        panel.setKeyReleases(true);
        funkgui::HeadlessHost host(panel, 0, 2.0f);
        host.tick(2);
        const funkgui::Rect start = panel.startRect();
        host.click(start.centreX(), start.centreY());   // the focus
        pressKey(host, panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        pressKey(host, panel, funkgui::Key::enter);
        CHECK(app.asked.startHeld);
        panel.keyUp(keyOf(funkgui::Key::space));
        CHECK(!app.asked.startHeld);
        // a screen reader's press, then some Space released
        uint32_t id = 0;
        for (const funkgui::A11yItem& it : host.accessibility())
            if (it.title == "Start")
                id = it.id;
        CHECK(id != 0);
        panel.a11yAction(id, funkgui::A11yAction::press, 0.0);
        CHECK(app.asked.startHeld);
        panel.keyUp(keyOf(funkgui::Key::space));
        CHECK(app.asked.startHeld);
        host.tick(120);                                   // its own 1.5 s
        CHECK(!app.asked.startHeld);
        // after the net: a late repeat and its release do nothing; a fresh press engages
        pressKey(host, panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        host.tick(156);
        CHECK(!app.asked.startHeld);
        const int calls = app.calls;
        panel.key(keyOf(funkgui::Key::space, true));
        panel.keyUp(keyOf(funkgui::Key::space));
        host.tick(2);
        CHECK(!app.asked.startHeld && app.calls == calls);
        pressKey(host, panel, funkgui::Key::space, 0, 0.0f, 0.0f, false);
        CHECK(app.asked.startHeld);
        // the window closed while Space holds START
        panel.closeGestures();
        CHECK(!app.asked.startHeld);
        return 0;
    }

    // A host parameter for an item built alone (REV's method below): its value and whether a gesture is open.
    struct LonePort final : funkgui::ParamPort
    {
        float v = 0.0f;
        int open = 0;
        float value01() const override { return v; }
        float default01() const override { return 0.0f; }
        int numSteps() const override { return 1; }
        void beginGesture() override { ++open; }
        void setValue01(float x) override { v = x; }
        void endGesture() override { --open; }
        const char* id() const override { return "lone"; }
        void* native() const override { return nullptr; }
    };

    // REV's method for finding 12's WALL TIME (the lead, 21:24): the item driven OUTSIDE the host's Panel. HeadlessHost::
    // tick moves the host's clock and ticks only its own Panel (an empty Board here); a PointerSink and a StripButton
    // built alone hold Space with releases on; the host's clock runs 3 s with the item NOT ticked (a minimised window);
    // then ONE tick of 16 ms: a net on the host's clock lets go there, a net counting tick dt would not.
    // Fails under: the net counting dt again (PointerSink::tick, StripButton::tick).
    TEST(testKeyNetWallTime, "key.net.walltime")
    {
        tee::ui::Board empty(200, 100);
        funkgui::HeadlessHost host(empty, 0, 1.0f);
        funkgui::GestureController g(host);
        host.tick(2);
        // a down= held by Space
        LonePort port;
        GuiValue value(port);
        PointerSink sink;
        PanelPointer pointer;
        pointer.down = 0;
        sink.bind(pointer, { nullptr, nullptr, &value, nullptr, nullptr }, {});
        sink.setKeyReleases(true);
        CHECK(sink.key(keyOf(funkgui::Key::space), g));
        CHECK(port.v == 1.0f && sink.pressed());
        // START held by Space
        StripModel model;
        StripButton start(1, StripButton::What::start, model);
        start.place({ 0, 0, 80, 30 }, true);
        start.setKeyReleases(true);
        CHECK(start.key(keyOf(funkgui::Key::space), g));
        CHECK(model.out.startHeld);
        host.tick(180);                                  // 3 s of the host's clock; neither item ticked
        CHECK(port.v == 1.0f && model.out.startHeld);
        sink.tick(0.016f, false);                        // one frame after the window comes back
        start.tick(0.016f, false, false, {});
        CHECK(port.v == 0.0f && !sink.pressed() && port.open == 0);
        CHECK(!model.out.startHeld);
        return 0;
    }
