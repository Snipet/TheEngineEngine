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
        rig.host.tick(84);                               // 1.4 s
        CHECK_NEAR(down(), 1.0, 0.0);
        rig.host.tick(12);                               // 1.6 s: the net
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
